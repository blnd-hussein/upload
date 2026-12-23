#pragma once
#include <filesystem>
#include <string>

struct Config {
  std::filesystem::path source; 
  std::string api_key;
  std::string upload_path;
  int quality=80;
};

Config load_config();
