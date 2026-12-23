#include "../inlcude/upload/naming.hpp"

#include <regex>

namespace fs = std::filesystem;

bool is_supported_image(const fs::path &path) {
  static const std::regex pattern("^\\.(jpg|jpeg|webp|avif|png|bmp|raw)$",
                                  std::regex::icase);
  return std::regex_match(path.extension().string(), pattern);
}

std::string build_upload_name(const fs::path &path,
                              const std::string &custom_name,
                              bool multiple_files, std::size_t index) {
  if (custom_name.empty()) {
    return path.filename().string();
  }

  const fs::path custom = fs::path(custom_name).filename();
  const bool has_ext = is_supported_image(custom);
  const std::string stem = has_ext ? custom.stem().string() : custom.string();
  const std::string ext =
      has_ext ? custom.extension().string() : path.extension().string();

  if (multiple_files) {
    return stem + "_" + std::to_string(index + 1) + ext;
  }
  return stem + ext;
}
