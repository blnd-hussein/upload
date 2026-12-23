#pragma once
#include <filesystem>
#include <string>

struct Config {
  std::filesystem::path source; 
  std::string api_key;
  std::string upload_path;
};

Config load_config();
