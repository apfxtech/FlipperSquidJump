# Squid Jump

Climb or drown. A squid charges up and leaps from platform to platform while poison rises from below, and the only way out of each of the 25 levels is the Zapfish waiting at the top. The longer you charge, the higher you fly: steer in the air, ride the moving platforms, grab the power-ups, and get there before the poison catches up.

Squid Jump is a Flipper Zero port of the Arduboy demake by PrimmR of the Squid Jump microgame from Splatoon, released under the GPL-3.0. The port by ApertureFox Technology is native Flipper code: a one-bit framebuffer drawn onto the Flipper canvas at 60 frames per second, tone sequences on the speaker, and the best level and high score kept on the SD card.

## Jumping

Hold OK to charge and let go to jump. The longer the charge, the higher the jump, up to a full charge in just over a second, and the squid shows three stages of it; a tap shorter than a third of that does not jump at all. Left and Right steer only while the squid is in the air, and the screen scrolls up with it.

## Platforms

- **Regular** - solid ground, you stop where you land.
- **Ice** - slippery, whatever speed you land with keeps carrying you.
- **Jellyfish** - swim from side to side and carry you with them.
- **Conveyors** - push you along in their direction.

Each level is built anew from random platforms on every attempt. New kinds arrive as you climb, from level 18 on the jellyfish and conveyors move faster, and several of the later levels use platforms only two to four blocks wide.

## Power-ups

From level 3 on, most levels have power-ups floating between the platforms:

- **Fish** - launches you straight up.
- **Jelly** - for eleven seconds, charge faster and jump once more in mid-air.
- **Star** - for eleven seconds, the squid charges, steers, rises and falls faster.

## Scoring

- **Stage bonus** - 300 per level on levels 1 to 10, 600 on 11 to 20, 1000 on 21 to 25.
- **Time bonus** - reach the Zapfish within 40 seconds for up to 1200 more, shrinking the longer you take; doubled on levels 11 to 20 and tripled on 21 to 25.
- **Lives** - you start with three. The poison takes one each time it catches you, and catching you with none left ends the run. Every 10,000 points gives one back, up to five.

The high score and the furthest level reached are saved. On the title screen you can start from level 1, 6, 11, 16 or 21, each one once you have reached it.

## Controls

- **OK held** - charge a jump
- **OK released** - jump
- **Left / Right** - steer in the air
- **Back** - pause and resume
- **Up held for four seconds while paused** - give up the run, records are still saved
- **Back long** - exit the game

On the title screen **Up** and **Down** move between Play, the sound switch and the LED switch, which does nothing on the Flipper. **Left** and **Right** pick the starting level and **OK** confirms. After Game Over or Congratulations, **OK** returns to the title.

Sound starts switched off when the Flipper is in stealth mode.

## Credits

Original Arduboy game by **PrimmR** (2023) - [PrimmR/squid-jump](https://github.com/PrimmR/squid-jump), a demake of the Squid Jump microgame from Splatoon. Flipper Zero port by **ApertureFox Technology**. Released under the GPL-3.0.
