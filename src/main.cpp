#include "../inlcude/upload/batch.hpp"
#include "../inlcude/upload/cli.hpp"
#include "../inlcude/upload/config.hpp"
#include "../inlcude/upload/optimiser.hpp"
#include "../inlcude/upload/uploader.hpp"

#include <iostream>
#include <optional>

int main(int argc, char **argv) {
  try {
    const CliArgs args = parse_cli(argc, argv);
    const Config cfg = load_config();
    if (cfg.api_key.empty()) {
      std::cerr << "Missing API_KEY in " << cfg.source << '\n';
      return 1;
    }

    std::optional<Optimiser> optimiser;
    if (args.optimise)
      optimiser.emplace(cfg.quality);

    Uploader uploader(cfg.api_key);
    const std::size_t failures = upload_all(
      uploader,
      args.files,
      args.folder.value_or(cfg.upload_path),
      args.name,
      optimiser ? &*optimiser : nullptr);

    if (failures > 0) {
      std::cerr << failures << " file(s) not uploaded\n";
      return 1;
    }
    
    return 0;
  } catch (const std::exception &err) {
    std::cerr << err.what() << '\n';
    return 1;
  }
}