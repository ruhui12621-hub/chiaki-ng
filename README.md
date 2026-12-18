# chiaki-ng for Windows · Remote Play haptics

This fork of [chiaki-ng](https://github.com/chiaki-ng/chiaki-ng) adds an optional fix for uneven left/right PS5 haptics, changes the video defaults and keeps the Windows display awake during controller use.

**[Download the latest Windows x64 portable ZIP](https://github.com/ruhui12621-hub/chiaki-ng/releases/download/latest/chiaki-ng-Windows-x64.zip)** · [Release and build details](https://github.com/ruhui12621-hub/chiaki-ng/releases/tag/latest)

Extract the entire ZIP and run `chiaki-ng-Win/chiaki.exe`. Keep the DLLs, `qml` folder and `qt.conf` alongside the executable. The upstream downloads further down this page do not include these changes.

## Remote Play Haptics Decoding Fix

In **Settings → Controllers**, find **Remote Play Haptics Decoding Fix** between **Rumble Haptics** and **True Haptics Intensity**. It defaults to **on** and preserves your previous choice if you upgraded. Turn it off to compare with upstream processing.

The fix runs on the native PS5 haptic audio path. It works with a physical DualSense over USB or a virtual DualSense, including one created by PadForge for an Xbox controller. A physical DualSense needs no adapter software. The switch does not change adaptive trigger resistance or the separate rumble emulation setting.

### Reproduce the left/right imbalance

1. On Windows, connect a DualSense over USB. Close any controller emulators and launch chiaki-ng directly. Start with the fix **off**, or use upstream v1.10.1.
2. Stream from a PS5 and open **ASTRO’s PLAYROOM → Controller Demo → Adaptive Triggers** (step 2). Hold R2 alone for 2–3 seconds, release fully and repeat for five presses. Repeat with L2 alone.
3. Compare the two grips. For a numerical check, capture channels 3 and 4 of the **DualSense playback device** using four-channel WASAPI loopback at 48 kHz. Exclude the first 300 ms and last 100 ms of each press. Compute RMS per channel for each hold, then average the five results.
4. Enable the fix and repeat with the same controller, game scene and haptic intensity. Check whether the active channel switches with the trigger, including after a pause.

These are measurements from one USB DualSense setup on Windows 11. They describe the audio sent to the playback endpoint. They do not measure individual actuator movement or establish what the console intended to send.

| Trigger | Upstream v1.10.1 · Ch 3 | Upstream · Ch 4 | Fix enabled · Ch 3 | Fix enabled · Ch 4 |
| --- | ---: | ---: | ---: | ---: |
| L2 only | 0.329 | 0.329 | 0.470 | 0.000 |
| R2 only | 0.112 | 0.000 | 0.000 | 0.461 |

In **Gran Turismo 7**, a similar symptom can make it hard to tell which wheels hit a kerb. For a second check, drive over a kerb with only the left wheels, then only the right wheels at a similar speed.

### What the fix does

The [detector](gui/include/xboxhaptics.h) looks for a repeating pattern in the [haptic samples before resampling](gui/src/streamsession.cpp). Treating adjacent values as a stereo pair can put nearly identical signals on both sides or leave one side silent. This fork uses an observed pattern as a compatibility heuristic. The underlying cause has not been confirmed.

- Across four active packets, the detector checks for a 32-position cycle with 17 active positions followed by 15 zeros. It also recognizes a full 16-position left span or an isolated right slot repeated in all four packets.
- Once aligned, it plays the first 16 values on the left and holds the 17th value on the right for the same duration. Silent packets preserve alignment. A gap of more than 100 ms between calls resets the detector.
- Initial samples can pass through before detection. Other signals with the same pattern can be misclassified. If an effect feels wrong, disable the fix and compare. [Regression tests](test/xboxhaptics.cpp) cover single-sided starts, silence and reacquisition.

## Other changes in this fork

| Area | Behavior |
| --- | --- |
| Video scaling | New settings use the **Custom** video preset with **FSR 1** upscaling. This scales the image locally and does not raise the stream resolution. Existing saved choices take precedence. |
| Local PS5 bitrate | At **1080p** on the local network, the default is **50 Mbps** when no nonzero bitrate is set. An explicit bitrate takes precedence. PS4 and internet streaming defaults are unchanged. |
| Windows display | During streaming, button presses, held controls, touchpad input and significant stick or trigger movement reset the display idle timer. Sensor reports and small axis fluctuations are ignored. Normal idle timing resumes when input stops. |
| Windows builds | Pushes to `main` trigger the [MSYS2 UCRT64 build](.github/workflows/build-msys2.yml). The [release workflow](.github/workflows/publish-windows.yml) checks the ZIP and Qt import path, then updates the rolling `latest` release with the portable ZIP. |

## License and source

This is an **unofficial fork** maintained by [ruhui12621-hub](https://github.com/ruhui12621-hub). It builds on [chiaki-ng](https://github.com/chiaki-ng/chiaki-ng) by Street Pea and contributors, based on Chiaki by Florian Markl and contributors. See [dated changes](MODIFICATIONS.txt). Neither the upstream maintainers nor Sony Interactive Entertainment endorse this build.

The program and this fork's modifications are distributed under the **GNU Affero General Public License, version 3 only**, with the additional OpenSSL permission in [COPYING](COPYING). The software comes without warranty. Bundled libraries retain their own licenses.

The [latest Windows release](https://github.com/ruhui12621-hub/chiaki-ng/releases/tag/latest) pairs `chiaki-ng-Windows-x64.zip` with [chiaki-ng-Windows-Source.zip](https://github.com/ruhui12621-hub/chiaki-ng/releases/download/latest/chiaki-ng-Windows-Source.zip). The two generic GitHub source downloads only contain the tagged repository snapshot.

For an older build, follow the link in `SOURCE.txt` inside its portable ZIP. If it points to a file that has moved from `latest`, find the same filename in the [Windows source archive](https://github.com/ruhui12621-hub/chiaki-ng/releases/tag/windows-source-archive). Each Windows source ZIP includes the application, Windows build scripts, submodules used on Windows and dependency sources. See `THIRD-PARTY-NOTICES.txt` and `LICENSES/` for component details, license texts and package source links.

---

## Upstream project

![chiaki-ng Logo](gui/res/chiaking-logo.svg)

# [chiaki-ng](https://chiaki-ng.github.io/chiaki-ng/)

An open source PlayStation remote play project serving as the next-generation of Chiaki with improvements and ongoing support now that the original Chiaki project is in maintenance mode only. [Click here to see the accompanying site for documentation, updates and more](https://chiaki-ng.github.io/chiaki-ng/).

## Discord
[chiaki-ng community Discord](https://discord.gg/tAMbRuwXDH)

## Official downloads
Only download chiaki-ng from these sources:

- [GitHub Releases](https://github.com/chiaki-ng/chiaki-ng/releases)
- [Flathub](https://flathub.org/apps/io.github.streetpea.Chiaki4deck)
- winget: `winget install --id=StreetPea.chiaki-ng -e`
- Homebrew: `brew install --cask streetpea/streetpea/chiaki-ng`

Other websites offering chiaki-ng downloads, such as chiaki-ng.com, are not run by this project, and we can't vouch for the files they serve.

## Disclaimer
This project is not endorsed or certified by Sony Interactive Entertainment LLC.

Chiaki is a Free and Open Source Software Client for PlayStation 4 and PlayStation 5 Remote Play
for Linux, FreeBSD, OpenBSD, Android, macOS, Windows, Nintendo Switch and potentially even more platforms.
