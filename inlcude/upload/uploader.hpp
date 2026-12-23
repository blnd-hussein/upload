#pragma once
#include <curl/curl.h>
#include <filesystem>
#include <string>

struct UploadResult {
  bool ok = false;
  long status = 0;
  std::string body;
};

class Uploader {
public:
  explicit Uploader(const std::string &api_key);
  ~Uploader();

  Uploader(const Uploader &) = delete;
  Uploader &operator=(const Uploader &) = delete;

  UploadResult upload(const std::filesystem::path &file,
                      const std::string &remote_name,
                      const std::string &folder);

private:
  CURL *curl_ = nullptr;
};