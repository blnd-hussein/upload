#include "../inlcude/upload/uploader.hpp"

#include <memory>
#include <stdexcept>

namespace {

size_t write_cb(void* contents, size_t size, size_t nmemb, void* userp) {
  auto* out = static_cast<std::string*>(userp);
  out->append(static_cast<char*>(contents), size * nmemb);
  return size * nmemb;
}

void add_field(curl_mime* mime, const char* name, const std::string& value) {
  curl_mimepart* part = curl_mime_addpart(mime);
  curl_mime_name(part, name);
  curl_mime_data(part, value.c_str(), CURL_ZERO_TERMINATED);
}

} // namespace

Uploader::Uploader(const std::string& api_key) {
  curl_global_init(CURL_GLOBAL_DEFAULT);
  curl_ = curl_easy_init();
  if (!curl_) {
    curl_global_cleanup();
    throw std::runtime_error("curl error: could not create a handle");
  }

  curl_easy_setopt(curl_, CURLOPT_URL, "https://upload.imagekit.io/api/v1/files/upload");
  curl_easy_setopt(curl_, CURLOPT_USERNAME, api_key.c_str());
  curl_easy_setopt(curl_, CURLOPT_PASSWORD, "");
  curl_easy_setopt(curl_, CURLOPT_HTTPAUTH, CURLAUTH_BASIC);
  curl_easy_setopt(curl_, CURLOPT_WRITEFUNCTION, write_cb);
  // Give up on a dead connection or a transfer stalled for 60 seconds.
  curl_easy_setopt(curl_, CURLOPT_CONNECTTIMEOUT, 30L);
  curl_easy_setopt(curl_, CURLOPT_LOW_SPEED_LIMIT, 1L);
  curl_easy_setopt(curl_, CURLOPT_LOW_SPEED_TIME, 60L);
}

Uploader::~Uploader() {
  curl_easy_cleanup(curl_);
  curl_global_cleanup();
}

UploadResult Uploader::upload(const std::filesystem::path& file,
                              const std::string& remote_name,
                              const std::string& folder) {
  const std::unique_ptr<curl_mime, decltype(&curl_mime_free)> mime(
      curl_mime_init(curl_), &curl_mime_free);

  curl_mimepart* part = curl_mime_addpart(mime.get());
  curl_mime_name(part, "file");
  curl_mime_filedata(part, file.c_str());

  add_field(mime.get(), "fileName", remote_name);
  if (!folder.empty()) {
    add_field(mime.get(), "folder", folder);
  }

  std::string response;
  curl_easy_setopt(curl_, CURLOPT_MIMEPOST, mime.get());
  curl_easy_setopt(curl_, CURLOPT_WRITEDATA, &response);

  const CURLcode res = curl_easy_perform(curl_);
  if (res != CURLE_OK) {
    return {false, std::string("curl error: ") + curl_easy_strerror(res)};
  }

  long status = 0;
  curl_easy_getinfo(curl_, CURLINFO_RESPONSE_CODE, &status);
  if (status < 200 || status >= 300) {
    return {false, "Upload failed (HTTP " + std::to_string(status) + "): " + response};
  }
  return {true, response};
}
