#pragma once
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>
#include "uploader.hpp"


namespace console {

void file(const std::filesystem::path& path);
void note(const std::string& text);
void optimised(std::uintmax_t before, std::uintmax_t after);
void uploading();
void result(const UploadResult& result);
void error(const std::string& text);
void summary(std::size_t uploaded, std::size_t failed);

} // namespace console
