# custom-splashes

A Hyprland plugin that allows users to load custom splash texts from a specified file.

## Installation

### Hyprpm

```bash
hyprpm add https://github.com/BigBrainRobin29/hyprland-custom-splashes
hyprpm enable custom-splashes
```

### Manual

To build, have hyprland headers installed and run:

```bash
meson setup build
cd build && meson compile
```

Then use `hyprctl plugin load` with the absolute path to `./build/libcustom-splashes.so` to load the plugin.

## Usage

Add the following to your Hyprland config file:

```ini
plugin:custom-splashes:splash_file = "/path/to/your/splash_file.txt"
```