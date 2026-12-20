# TheCommander

FET compander: compressor and downward expander with FET-style character. A uFx plugin, built as a VST3 and a standalone app with JUCE 8.

## Build

```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

The VST3 and the standalone app end up in `build/TheCommander_artefacts/Release`. On every push, GitHub Actions builds Windows,
macOS and Linux, runs the DSP test and makes the Windows installer (`TheCommander-Setup.exe`, under the run's artifacts).
The installer always installs the VST3, optionally the standalone app, and can put a shortcut on the desktop.
