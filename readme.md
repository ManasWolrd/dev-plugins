# dev-plugins
plugins by manaswolrd  

website: https://manaswolrd.github.io/en/index.html  

[中文版 / Chinese](readme.zh.md)

## AI / LLM

This repository contains AI/LLM-assisted code and documentation.

If you prefer not to use projects involving AI, this repository probably isn't for you.

---

## plugins

Click the link of the plugin name to see a more detailed introduction  

| name | description |
|----------|------|
| `DeepPhaser` | barberpole FIR phaser |
| [`GreenVocoder`](docs/greenvocoder.md) | multiple algorithm vocoder |
| [`STTR`](docs/sttr.md) | aka [`short-time-time-reversal`](https://ccrma.stanford.edu/~hskim08/sttr/dev.html) |
| [`SteepFlanger`](docs/steepflanger.md) | barberpole FIR/IIR flanger |
| `VitalChorus` | port of vital synth's chorus |
| [`VitalReverb`](docs/vitalreverb.md) | port of vital synth's reverb |
| [`WarpCore`](docs/warpcore.md) | multiband spectral inversion |

### Unmaintained

The following plugins are no longer maintained. Their sources are kept in [`archived_plugins/`](archived_plugins/) for reference, and they are no longer built or released.

| name | description |
|----------|------|
| `AnalogSynth` | polyphonic analog-style subtractive synth |
| `DispersiveDelay` | massive allpass filter create dispersive delay |
| `Resonator` | inharmonic resonator with scatter matrix |

---

## Install Plugin

Download the compressed package for the corresponding operating system from Release. After extracting it, you will generally see a structure like this:  

```text
pluginName-win-vX.Y.Z.zip
  VST3/
    PluginName.vst3/

pluginName-macos-vX.Y.Z.zip
  AU/
    PluginName.component/
  VST3/
    PluginName.vst3/

pluginName-linux-vX.Y.Z.zip
  LV2/
    PluginName.lv2/
  VST3/
    PluginName.vst3/
```

When installing, copy one of these folders directly:

- `PluginName.vst3`
- `PluginName.component`
- `PluginName.lv2`

Common install locations:

- Windows VST3: `C:\Program Files\Common Files\VST3\`
- macOS VST3: `/Library/Audio/Plug-Ins/VST3/` or `~/Library/Audio/Plug-Ins/VST3/`
- macOS AU: `/Library/Audio/Plug-Ins/Components/` or `~/Library/Audio/Plug-Ins/Components/`
- Linux LV2: `~/.lv2/` or `/usr/lib/lv2/`
- Linux VST3: `~/.vst3/` or `/usr/lib/vst3/`

For example, on Windows, do not copy the `VST3` folder itself. Copy the whole `PluginName.vst3` folder inside it to `C:\Program Files\Common Files\VST3\`.

Additionally, macOS users may need to do the following:

```bash
sudo xattr -dr com.apple.quarantine /path/to/your/plugins/plugin_name.component
sudo xattr -dr com.apple.quarantine /path/to/your/plugins/plugin_name.vst3
sudo xattr -dr com.apple.quarantine /path/to/your/plugins/plugin_name.lv2
```

If macOS blocks a downloaded plugin, you can run the commands above on the plugin bundle to remove the quarantine attribute.

---

## Build

Requirements: Git, CMake 3.22+ and a C++20 compiler (CI uses Clang on Windows and Ninja everywhere).

Clone with submodules.

```bash
git clone --recursive https://github.com/ManasWolrd/dev-plugins.git
# or, in an existing checkout
git submodule update --init --recursive
```

Configure and build everything:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Build a single plugin by passing its folder name and building its target:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCI_PLUGIN_TARGET=warpcore
cmake --build build --target WarpCore_All --config Release
```

---

## for developers and agents
see [developer.md](docs/developer.md)

## thanks
sttr researchers, https://ccrma.stanford.edu/~hskim08/sttr/  
surge team for the sst-basic-blocks, https://github.com/surge-synthesizer  
vital, https://github.com/mtytel/vital  
