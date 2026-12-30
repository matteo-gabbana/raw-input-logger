# Raw Input Logger

A minimal Linux input event logger written in C. 
It reads raw hardware events directly from `/dev/input/event*` using POSIX system calls (`open`, `read`, `close`) and `<linux/input.h>`.

## Requirements

- Linux
- `gcc` and `make`
- Root privileges (`sudo`) to read `/dev/input/event*`

## Build

```bash
mkdir -p build
make
```

*Note: make sure the `build/` directory exists before running `make` so `gcc` can save the compiled binary inside it.*

To remove the compiled binary:

```bash
make clean
```

## Usage

Run the program with `sudo` and select one of the configured devices:

```bash
sudo ./build/logger
```

Press `Ctrl+C` to exit cleanly.

## Supported Devices (Hardcoded)

- `[4]` 2.4g wireless keyboard (`/dev/input/event4`)
- `[5]` 2.4g wireless mouse (`/dev/input/event5`) — tracks `EV_KEY` and `EV_REL`
- `[10]` Touchpad (`/dev/input/event10`) — tracks `EV_KEY` and `EV_ABS`
- `[19]` Pebble K380s Bluetooth keyboard (`/dev/input/event19`) — tracks `EV_KEY`

*Note: `/dev/input/event*` numbers may differ on your system. Check them with:*

```bash
cat /proc/bus/input/devices | grep -E "Name|Handlers"
```