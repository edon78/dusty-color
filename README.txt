Dusty Color - lo-fi colour plugin (VST3 + standalone)

WHAT IT DOES
  Wobble and flutter, drive, tone, bitcrush, sample-rate reduce, mix, output.
  100 built-in noises in two layers, 50 presets, and noise ducking.

HOW TO GET THE WINDOWS PLUGIN

Option A - let GitHub build it (no tools to install)
  1. Put this folder in a GitHub repository.
  2. Open the repository's "Actions" tab and wait for "Build Dusty Color" to finish.
  3. Download "DustyColor-Setup" from that run and unzip it.
  4. Run DustyColor-Setup.exe on the PC. If Windows shows "Windows protected your PC",
     click "More info" then "Run anyway" (the installer is not digitally signed).
  5. Rescan plugins in your DAW. "Dusty Color" is also in the Start menu as an app.

Option B - build it on the Windows PC
  1. Install Visual Studio 2022 (workload: Desktop development with C++), CMake and Git.
  2. In this folder run:
       cmake -B build -G "Visual Studio 17 2022"
       cmake --build build --config Release
  3. The plugin is in build\DustyColor_artefacts\Release\VST3\Dusty Color.vst3
     Copy it to C:\Program Files\Common Files\VST3\ and rescan in your DAW.
     The standalone .exe is in build\DustyColor_artefacts\Release\Standalone\

BEFORE RELEASING
  In CMakeLists.txt replace COMPANY_NAME "YourName" and PLUGIN_MANUFACTURER_CODE Yrnm
  with your own.
