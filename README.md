# TheCommander

FET compander: compressor and downward expander with FET-style character. An Umberfield plugin, built as a VST3 and a standalone app with JUCE 8.

## Presets
The bar at the top of the window lists the factory presets and **Your presets**. **<** and **>** step through them. **Save** asks for
a name and stores all the current settings in `Documents / Umberfield Presets / TheCommander` (a small `.ufxpreset` file, safe to copy to another
computer); **Delete** moves one of your presets to the trash, and **Open the presets folder** shows them. The same presets appear in
the TheCommander built into The Workshop.

## Build

```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

The VST3 and the standalone app end up in `build/TheCommander_artefacts/Release`. On every push, GitHub Actions builds Windows,
macOS and Linux, runs the DSP test and makes the Windows installer (`TheCommander-Setup.exe`, under the run's artifacts).
The installer always installs the VST3, optionally the standalone app, and can put a shortcut on the desktop.

## Installing (Windows, Mac and Linux)

Every push builds all three on GitHub. Open the run under **Actions** and download from its artifacts:

- **TheCommander-Windows** (from *Build*): run `TheCommander-Setup.exe`. The VST3 goes to `C:\Program Files\Common Files\VST3\Umberfield Audio`, the app to
  `C:\Program Files\Umberfield Audio`, with a Desktop shortcut if you want one.
  A copy from before the Umberfield Audio folder is removed. The bare VST3 is in the download too.
- **TheCommander-Mac** (from *Build Mac*): open `TheCommander-Mac.pkg`, for Intel and Apple Silicon, macOS 11 or later. It installs the VST3, the Audio
  Unit (Logic, GarageBand), and the app in *Applications / Umberfield Audio* with a Desktop shortcut if you want one. It is not signed with an Apple developer account, so the first time macOS
  blocks it: open *System Settings > Privacy & Security* and click *Open Anyway*.
- **TheCommander-Linux** (from *Build*): unpack `TheCommander-Linux.tar.gz` and run `./install.sh`. The VST3 goes to `~/.vst3/Umberfield Audio`, the app to
  the applications menu, with a Desktop shortcut if you want one.
  `./install.sh --uninstall` removes it. Built on Ubuntu 24.04 (needs glibc 2.39 or later).

## Bookends

The strip along the bottom puts the two amplifiers of Umberto's hand-built pedal around the whole plugin: a MOSFET booster with a
fixed 5k resistor in front and a Fetzer Valve JFET stage behind, with a volume knob ahead of the JFET. It is off by default and then a plain wire, so songs
saved before it sound the same. **Volume** at 0 dB is as loud as without Bookends; higher is louder and warmer. Switched on, the
two stages add about one sample of delay (0.02 ms), which is not reported to the host. Factory presets leave the strip as it is.
