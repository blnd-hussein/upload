#include "../inlcude/upload/cli.hpp"
#include "../argparse/include/argparse/argparse.hpp"

#include <stdexcept>
 
CliArgs parse_cli(int argc, char** argv) {
  argparse::ArgumentParser program("upload", "0.0.1");
  program.add_description(
    "Upload is a small utility to automate uploads to ImageKit"
  );
 
  program.add_argument("-p", "--path")
    .help("Override upload_path (folder on ImageKit)")
    .default_value(std::string{});
 
  program.add_argument("-n", "--name")
    .help("Override uploaded file name")
    .default_value(std::string{});
 
  program.add_argument("-o", "--optimise")
    .help("Convert JPEG and PNG files to AVIF with avifenc before upload")
    .default_value(false)
    .implicit_value(true);
 
  program.add_argument("files")
    .help("Path to each file on disk to be uploaded")
    .required()
    .nargs(argparse::nargs_pattern::at_least_one);
 
  try {
    program.parse_args(argc, argv);
 
    CliArgs args;
    args.files = program.get<std::vector<std::string>>("files");
    args.name = program.get<std::string>("--name");
    args.optimise = program.get<bool>("--optimise");
    
    if (program.is_used("--path")) {
      args.folder = program.get<std::string>("--path");
    }

    return args;
  } catch (const std::exception& err) {
    std::string message = std::string(err.what()) + "\n" + program.help().str();
    if (message.back() == '\n') message.pop_back();
    throw std::runtime_error(message);
  }
}