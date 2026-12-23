#include "../inlcude/upload/batch.hpp"

#include "../inlcude/upload/naming.hpp"
#include "../inlcude/upload/console.hpp"
#include <filesystem>
#include <optional>
#include <system_error>

namespace fs = std::filesystem;

namespace {

struct Payload {
  fs::path file;
  std::string name;
};

std::optional<Payload> optimise(Optimiser &optimiser, const Payload &original) {
  if (!Optimiser::can_convert(original.file)) {
    console::note("not optimised: only JPEG and PNG can be converted");
    return original;
  }

  const auto avif = optimiser.to_avif(original.file);
  if (!avif)
    return std::nullopt;

  const auto before = fs::file_size(original.file);
  const auto after = fs::file_size(*avif);
  if (after >= before) {
    console::note("AVIF is not smaller, keeping the original");
    return original;
  }

  console::optimised(before, after);
  return Payload{*avif,
                 fs::path(original.name).replace_extension(".avif").string()};
}

} // namespace

std::size_t upload_all(Uploader &uploader,
                       const std::vector<std::string> &files,
                       const std::string &folder,
                       const std::string &custom_name, Optimiser *optimiser) {
  const bool multiple = files.size() > 1;

  std::size_t failures = 0;
  std::size_t index = 0;
  for (const auto &raw_path : files) {
    const fs::path path(raw_path);
    console::file(path);

    std::error_code ec; // a bad path must not abort the rest of the batch
    if (!fs::is_regular_file(path, ec)) {
      console::error("skipped: not found, or not a regular file");
      ++failures;
      continue;
    }
    if (!is_supported_image(path)) {
      console::error("skipped: not a supported image type");
      ++failures;
      continue;
    }

    Payload payload{path,
                    build_upload_name(path, custom_name, multiple, index++)};
    if (optimiser) {
      const auto optimised = optimise(*optimiser, payload);
      if (!optimised) {
        console::error("not uploaded: optimising failed");
        ++failures;
        continue;
      }
      payload = *optimised;
    }

    console::uploading();
    const UploadResult result =
        uploader.upload(payload.file, payload.name, folder);
    console::result(result);
    if (!result.ok)
      ++failures;
  }

  console::summary(files.size() - failures, failures);
  return failures;
}