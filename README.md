# Dusty Color

A lo-fi effect plugin for Windows. It makes clean audio sound like old tape, vinyl, radio or cheap digital gear, and adds background noise such as crackle, hiss or rain.

- Wobble and flutter, drive, tone, bitcrush and sample-rate reduce
- 100 built-in noises in two layers
- 50 presets
- Ducking: the noise gets quieter while the music plays

It works as a VST3 plugin inside a music program (DAW) and as a separate app.

## Download

1. Open the **Actions** tab at the top of this page.
2. Click the newest run with a green check mark.
3. Under **Artifacts**, click **DustyColor-Setup**. It downloads as a zip file.
4. Unzip it to get `DustyColor-Setup.exe`.

## Install

1. Double-click `DustyColor-Setup.exe` on the Windows PC.
2. If Windows shows "Windows protected your PC", click **More info** and then **Run anyway**. This appears because the installer is not digitally signed.
3. Click **Next**, **Install** and **Finish**.

The installer puts the plugin in `C:\Program Files\Common Files\VST3\` and adds "Dusty Color" and "Dusty Color User Guide" to the Start menu.

To remove it, open Windows Settings, go to Apps, find Dusty Color and click Uninstall.

## Use

**In a music program (FL Studio, Ableton Live, Cubase, Reaper and others)**

1. Start the program and let it scan for new plugins, or use its "rescan plugins" button.
2. Add **Dusty Color** as an effect on a track. It is an effect, not an instrument.
3. Pick a **Preset** from the dropdown at the top, for example "Dusty Vinyl" or "Lo-Fi Hip Hop".
4. Turn **Mix** down if the effect is too strong. Turn **Noise Level dB** up if you cannot hear the noise.

**As a separate app**

Open "Dusty Color" from the Start menu, click **Options** and choose your audio input and output. Use headphones to avoid feedback.

## Controls in short

| Section | Controls | What it does |
| --- | --- | --- |
| Wobble | Wobble Depth, Wobble Rate Hz, Flutter | Tape-style pitch drift |
| Colour | Drive dB, Tone Hz, Bit Depth, Sample Rate Divide | Distortion, darker tone and digital grit |
| Noise bank | Noise 1 and Noise 2 Type and Level | Two layers, each any of the 100 noises |
| Classic noises | Eight "Noise:" sliders, Noise Density, Hum Frequency | Hiss, crackle, pops, dust, hum, rumble, static and rain |
| All noise | Noise Level dB, Noise Lowpass Hz | Master volume and brightness of the noise |
| Ducking | Duck On, Amount, Threshold, Attack, Release | Lowers the noise while music plays |
| Output | Mix, Output dB | Dry/wet balance and final volume |

The full guide with every control, tips and troubleshooting is in [UserGuide.html](UserGuide.html). It is also installed with the plugin.

## For developers

Built with JUCE and CMake. Every push builds the Windows plugin and installer through GitHub Actions. To build locally, see [README.txt](README.txt).
