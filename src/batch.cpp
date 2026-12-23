#include "../inlcude/upload/batch.hpp"

#include "../inlcude/upload/naming.hpp"
#include <filesystem>
#include <iostream>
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
    std::cout << "Not optimising " << original.file.filename()
              << ": only JPEG and PNG can be converted\n";
    return original;
  }

  const auto avif = optimiser.to_avif(original.file);
  if (!avif)
    return std::nullopt;

  const auto before = fs::file_size(original.file);
  const auto after = fs::file_size(*avif);
  if (after >= before) {
    std::cout << "AVIF is not smaller, keeping " << original.file.filename()
              << '\n';
    return original;
  }

  std::cout << "Optimised " << original.file.filename() << ": " << before
            << " -> " << after << " bytes\n";
  return Payload{*avif,
                 fs::path(original.name).replace_extension(".avif").string()};
}

} // namespace

std::size_t upload_all(Uploader &uploader,
                       const std::vector<std::string> &files,
                       const std::string &folder,
                       const std::string &custom_name, Optimiser *optimiser) {
  const bool multiple = files.size() > 1;
  if (multiple && !custom_name.empty()) {
    std::cerr << "Warning: --name passed with multiple files; appending _1, "
                 "_2, ...\n";
  }

  std::size_t failures = 0;
  std::size_t index = 0;
  for (const auto &raw_path : files) {
    const fs::path path(raw_path);
    std::error_code ec;
    if (!fs::is_regular_file(path, ec)) {
      std::cerr << "Skipping missing or non-regular file: " << path << '\n';
      ++failures;
      continue;
    }
    if (!is_supported_image(path)) {
      std::cerr << "Ignoring invalid file: " << path << '\n';
      ++failures;
      continue;
    }

    Payload payload{path,
                    build_upload_name(path, custom_name, multiple, index++)};
    if (optimiser) {
      const auto optimised = optimise(*optimiser, payload);
      if (!optimised) {
        std::cerr << "Optimising failed, not uploaded: " << path << '\n';
        ++failures;
        continue;
      }
      payload = *optimised;
    }

    std::cout << "Uploading " << path.filename() << " as " << payload.name;
    if (!folder.empty()) {
      std::cout << " -> " << folder;
    }
    std::cout << '\n';

    const UploadResult result =
        uploader.upload(payload.file, payload.name, folder);
    if (result.ok) {
      std::cout << result.message << '\n';
    } else {
      std::cerr << result.message << '\n';
      ++failures;
    }
  }
  return failures;
}