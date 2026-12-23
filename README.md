# upload

A small command-line tool for uploading images to [ImageKit](https://imagekit.io), with optional AVIF conversion.

## Requirements

- A C++17 compiler and `make`
- libcurl development files
- [argparse](https://github.com/p-ranav/argparse)
- [nlohmann/json](https://github.com/nlohmann/json)
- `avifenc`, only for `--optimise`

On Fedora:

```sh
sudo dnf install gcc-c++ make git libcurl-devel json-devel libavif-tools
```

## Build

If `src/argparse` doesn't exist yet, fetch it:

```sh
git clone https://github.com/p-ranav/argparse.git src/argparse
```

Then build:

```sh
make
```

The binary is written to `bin/upload`. Run `make clean` to remove `bin/` and `build/`.

## Install

To make `upload` available everywhere, build first, then install to `/usr/local/bin`:

```sh
make
sudo make install
```

To install for your user only, without `sudo`:

```sh
make install PREFIX="$HOME/.local"
```

This needs `~/.local/bin` on your `PATH`.

To remove it, run `sudo make uninstall`, or `make uninstall PREFIX="$HOME/.local"` for a user install.

The config file is per user, so run `upload` itself without `sudo`.

## Configuration

Create `~/.config/upload/upload.conf` (or `$XDG_CONFIG_HOME/upload/upload.conf`):

```ini
API_KEY=your_private_api_key
upload_path=/photos
quality=60
```

| Key | Required | Meaning |
|---|---|---|
| `API_KEY` | Yes | Your ImageKit private API key |
| `upload_path` | No | Destination folder. Empty means the root |
| `quality` | No | AVIF quality for `--optimise`, 0 to 100 (default 60) |

A `#` starts a comment at the beginning of a line or after a space.

Keep the key private:

```sh
chmod 600 ~/.config/upload/upload.conf
```

## Usage

```
upload [options] files...
```

| Option | Meaning |
|---|---|
| `-p`, `--path <folder>` | Override `upload_path`. Use `-p ""` for the root |
| `-n`, `--name <name>` | Set the uploaded file name |
| `-o`, `--optimise` | Convert JPEG and PNG files to AVIF before upload |
| `-h`, `--help` | Show help |
| `-v`, `--version` | Show the version |

### Examples

If you haven’t installed it, use `bin/upload` instead of `upload`.

```sh
upload photo.png
upload -p /blog cover.jpg diagram.png
upload -n hero photo.jpg
upload --optimise holiday/*.jpg
```

## Behaviour

- **File types:** `jpg`, `jpeg`, `png`, `webp`, `avif`, `bmp` and `raw`, checked by extension.
- **Naming:** with `--name` and several files, `_1`, `_2` and so on are added. ImageKit also adds a unique suffix by default.
- **Optimising:** other formats are uploaded unchanged, as is the original when the AVIF isn't smaller. A file that fails to convert isn't uploaded.
- **Output:** progress goes to stderr and uploaded URLs to stdout, so `url=$(upload photo.png)` captures just the URL. Set `NO_COLOR` to turn colours off.
- **Exit status:** `0` if every file was uploaded, `1` otherwise.

## Project layout

| Path | Responsibility |
|---|---|
| `src/main.cpp` | Wires the parts together |
| `src/cli.*` | Command-line arguments |
| `src/config.*` | Config file |
| `src/naming.*` | File type check and upload names |
| `src/optimiser.*` | AVIF conversion |
| `src/uploader.*` | ImageKit request |
| `src/console.*` | Terminal output |
| `src/batch.*` | Processes the file list |