#pragma once
#include <cstddef>
#include <filesystem>
#include <string>

// Checks the extension only (case-insensitive).
bool is_supported_image(const std::filesystem::path& path);

// The fileName to request from ImageKit. index is zero-based.
std::string build_upload_name(const std::filesystem::path& path,
                              const std::string& custom_name,
                              bool multiple_files,
                              std::size_t index);
