#pragma once
#include "optimiser.hpp"
#include "uploader.hpp"
#include <cstddef>
#include <string>
#include <vector>

std::size_t upload_all(
  Uploader &uploader,
  const std::vector<std::string> &files,
  const std::string &folder,
  const std::string &custom_name, Optimiser *optimiser
);