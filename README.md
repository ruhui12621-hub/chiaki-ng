## Xbox haptics via PadForge

In Gran Turismo 7, hitting a kerb with only the left wheels can make both Xbox motors rumble, making left and right kerbs hard to tell apart. This happens when chiaki-ng reads adjacent samples from the same side as a left/right pair.

This fork checks for a repeating block of 17 active sample positions followed by 15 silent ones. Once the pattern is confirmed across four frames, chiaki-ng sends the first 16 samples to the left channel and holds the 17th on the right for the same duration. The alignment survives silent frames. Four consecutive packets with the same isolated right slot or full left span can also establish alignment without a two-sided effect. Processing happens before resampling.

**Xbox haptic separation (virtual DualSense)** is on by default unless you previously switched it off. Turn it off in Settings when using a physical DualSense.

---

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
