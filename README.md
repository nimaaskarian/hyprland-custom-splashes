# custom-splashes

A Hyprland plugin that allows users to load custom splash texts from a specified file.

## Installation

### Hyprpm

```bash
hyprpm add https://github.com/nimaaskarian/hyprland-custom-splashes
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

Add the following to your `~/.config/hypr/hyprland.lua`

```lua
local function plugin_loaded(name)
    for _, p in ipairs(hl.get_loaded_plugins()) do
        if p.name == name then
            return true
        end
    end
    return false
end

if plugin_loaded("custom-splashes") then
  hl.config {
      plugin = {
          custom_splashes = {
              splash_file = os.getenv("HOME") .. "/.config/hypr/splashes.txt",
          },
      },
  }
end
```

The specified file should contain one splash text per line. The plugin will randomly select one of these lines to display as the splash text when Hyprland starts.

### Examples

``` text
its a new dawn, its a new day, its a new life
```

