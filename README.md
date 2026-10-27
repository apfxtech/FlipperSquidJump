<p align="center">
  <img src="Screenshots/Banner.png" width="70%"/>
</p>

A vertical jumping game for the Flipper Zero. A squid charges up and leaps from
platform to platform while poison rises from below, and the only way out of
each of the 25 levels is the Zapfish waiting at the top. Ice, swimming
jellyfish and conveyors get in the way, power-ups help, and a fast climb pays a
time bonus: it is a high score chase.

This is a port, not an original game. **Squid Jump** was written by **PrimmR**
for the [Arduboy](https://www.arduboy.com) as a demake of the Squid Jump
microgame from Splatoon, and released under the GPL-3.0. This repository
carries it over to the Flipper Zero: the Arduboy2 and ArduboyTones libraries
are gone, and the game now talks to the Flipper API directly, drawing into the
firmware's canvas buffer, playing its tones on the speaker and keeping its
records on the SD card.

## Jumping

Hold OK to charge and let go to jump. The longer the charge, the higher the
jump: a full charge takes just over a second and the squid shows three stages
of it, while a tap shorter than a third of that does not jump at all. Left and
Right steer only while the squid is in the air, and the screen scrolls up with
it. The poison never stops rising, so standing still is not an option.

| Platform | |
|---|---|
| **Regular** | Solid ground, you stop where you land |
| **Ice** | Slippery, whatever speed you land with keeps carrying you |
| **Jellyfish** | Swim from side to side and carry you with them |
| **Conveyor** | Pushes you along in its direction |

Each level is built anew from random platforms every time it starts, after a
miss as well. Level 1 is wide plain platforms; ice arrives at level 4,
jellyfish at 6 and conveyors at 11, and from level 13 most levels mix every
kind. From level 18 on the jellyfish and conveyors move faster, and several of
the later levels use platforms only two to four blocks wide.

## Power-ups

From level 3 on, most levels have power-ups floating between the platforms.

| Power-up | First seen | Effect |
|---|---|---|
| **Fish** | level 3 | Launches you straight up |
| **Jelly** | level 8 | For eleven seconds, charge faster and jump once more in mid-air |
| **Star** | level 10 | For eleven seconds, the squid charges, steers, rises and falls faster |

## Score and lives

| Levels | Stage bonus | Time bonus |
|---|---|---|
| 1 to 10 | 300 | up to 1200 |
| 11 to 20 | 600 | up to 2400 |
| 21 to 25 | 1000 | up to 3600 |

The time bonus is paid only for reaching the Zapfish within 40 seconds, and it
shrinks the longer the level takes. You start with three lives: the poison
takes one each time it catches you, and catching you with none left ends the
run. Every 10,000 points gives a life back, up to five, and the score stops at
99,999.

The high score and the furthest level reached are saved. On the title screen
you can start from level 1, 6, 11, 16 or 21, each one once you have reached it.

## Controls

In a level:

| Key | Action |
|---|---|
| OK held | charge a jump |
| OK released | jump |
| Left / Right | steer in the air |
| Back | pause and resume |
| Up held for four seconds while paused | give up the run; the records are still saved |
| Back long | exit the app |

While Up is held in the pause, the game beeps once a second as it counts down.

On the title screen, **Up** and **Down** move between Play, the sound switch and
the LED switch, **Left** and **Right** pick the starting level, and **OK**
confirms. After Game Over or Congratulations, **OK** returns to the title.
Sound starts off when the Flipper is in stealth mode.

## How it works

The game logic is PrimmR's original, kept close to the Arduboy code. The squid's
physics run in floating point, a level is rebuilt from the random generator
every time it starts, with room for 28 platforms and 6 power-ups, and the
camera scrolls only when the squid leaves the band between rows 20 and 40 of
the screen.

The port replaces everything under that logic. Drawing goes into the port's own
1 KB framebuffer: the Arduboy sprite sheets and masks are kept as they are and
inverted while they are drawn, so the finished frame is already in the
Flipper's polarity. Each frame is copied under a mutex into a second buffer,
and the draw callback copies that into the firmware's canvas buffer. Input
arrives as Flipper key events through a message queue and is folded into the
button bitmask the game expects, with OK as the Arduboy's A button and Back as
its B button: pressed together with another key Back acts at once, alone it
acts on release, and held for 800 ms it closes the app. The frame loop runs at
60 frames per second, and the original frequency and duration sequences are
played on the speaker by a small tone player timed from the main loop. The
random generator is seeded from the Flipper's hardware random number generator.
The Arduboy's RGB LED effects are not carried over, so the LED switch in the
menu has no effect. The best level and the high score live in a 16-byte file at
`/ext/apps_data/squidjump/eeprom.bin`, which keeps the original's EEPROM
addresses 500 to 506.

## Building

The easiest way is [qUnleashed Desktop](https://github.com/DarkFlippers/qUnleashed)
and its Flibler tool (Tools > Flibler): point it at this repository, either the
Git URL or a local folder, pick the firmware channel, and it builds the `.fap`
on your computer when the SDK and toolchain are ready, or on the build server
otherwise, and can install it straight onto the connected Flipper.

The manual way is the firmware's build tool. Put the repository in
`applications_user/` of an Unleashed (or compatible) firmware tree and run:

```
./fbt fap_squidjump
```

## License

Squid Jump is Copyright 2023 PrimmR and released under the
[GNU General Public License v3.0](LICENSE), and this repository is distributed
under the same licence.

## Credits

**Squid Jump** is the work of **PrimmR** (2023) -
[PrimmR/squid-jump](https://github.com/PrimmR/squid-jump). It is a demake of
the Squid Jump microgame from Splatoon, and the original was tested in the
[Ardens](https://github.com/tiberiusbrown/Ardens/) emulator. The banner, the
Arduboy captures in `Screenshots/` and the source art in `Textures/` come from
the original release.

The Flipper Zero port is by ApertureFox Technology.

## Donation

| Service | Remark | QR Code | Link |
|---|---|---|---|
| <img src="https://cdn.simpleicons.org/boosty" alt="Boosty" width="14"/> **Boosty** | Support the project | <div align="center"><a href="https://boosty.to/apfxtech/donate"><img src="https://api.qrserver.com/v1/create-qr-code/?size=180x180&data=https%3A%2F%2Fboosty.to%2Fapfxtech%2Fdonate" alt="Boosty donation QR code" width="140"/></a></div> | [boosty.to/apfxtech/donate](https://boosty.to/apfxtech/donate) |
| <img src="https://raw.githubusercontent.com/gist/PonomareVlad/55c8708f11702b4df629ae61129a9895/raw/1657350724dab66f2ad68ea034c480a2df2a1dfd/YooMoney.svg" alt="YooMoney" width="14"/> **YooMoney** | RU payments only | <div align="center"><a href="https://yoomoney.ru/fundraise/1IV33POM6H4.260711"><img src="https://api.qrserver.com/v1/create-qr-code/?size=180x180&data=https%3A%2F%2Fyoomoney.ru%2Ffundraise%2F1IV33POM6H4.260711" alt="YooMoney donation QR code" width="140"/></a></div> | [yoomoney.ru/fundraise/1IV33POM6H4.260711](https://yoomoney.ru/fundraise/1IV33POM6H4.260711) |
