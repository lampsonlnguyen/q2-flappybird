# Flappy Bird for Q2 Pod

A standalone, SD-card-installable Flappy Bird-style game for the Shanling Q2 with [Q2 Pod custom firmware](https://github.com/DiamondBond/q2-pod). Inspired by [alxyng/flappybird](https://github.com/alxyng/flappybird), but implemented independently using the portable [Q2 Arcade game framework](https://github.com/lampsonlnguyen/q2-arcade).

<!-- q2-readme-screenshots -->
## Screenshots

Actual game renderer output at 375 × 320 (host capture).

<p align="center">
  <img src="docs/screenshots/ready.png" width="300" alt="Flappy Bird start screen">
  <img src="docs/screenshots/gameplay.png" width="300" alt="Flappy Bird during play">
</p>

<!-- /q2-readme-screenshots -->

## Features
- Single-button flapping, scrolling pipe pairs, collision detection, score and persisted best score.
- Fixed-step, allocation-free C gameplay using `Q2GameRunner` from Q2 Arcade.
- Native Q2 375x320 landscape framebuffer, procedural graphics (no SDL or artwork).
- Centre button press (without waiting for release) or touchscreen tap to flap; Return pauses, Centre or tap resumes, Return again exits; Centre or tap restarts after collision. Wheel rotation is ignored.
- Native MIPS32 binary with SD-card game manifest, no firmware modification.
- GitHub Actions runs portable tests and builds the device ZIP using a pinned Q2 firmware sysroot by default. A configured trusted Q2_SYSROOT_URL can override it.

## Install
Download `q2-flappybird.zip` from a successful Actions build artifact (extract its outer Actions ZIP first) or a tagged GitHub release. Extract it to the microSD root so the hidden directory is `.flappybird/`, containing `q2app`, `q2-flappybird`, and `LICENSE.txt`. Reopen Library → Games to refresh. Requires Q2 Pod firmware supporting SD-card games.

## Controls

- **Centre click:** start, flap, and retry immediately on button down; key release does not flap again.
- **Tap screen:** start, flap, resume, or retry (on touch-down, as in Dino Runner).
- **Return while playing:** pause; press Return again to exit.
- **Return on Game Over:** open an options box; press Return again to exit.
- **Centre or tap on Game Over:** retry, including when the options box is displayed.
- **Centre while paused:** resume without an accidental flap.
- Touch-down immediately flaps, using Dino Runner's coordinate parser. Touch-up, movement, and wheel rotation are ignored.

## Build
Ubuntu/WSL: install `clang lld make gcc zip`, then `make check && make`. Output: `dist/q2-flappybird.zip`. For a direct GitHub release, push a version tag, e.g. `v1.0.0`.

## Sound effects

The game plays `sfx_wing.wav` on flaps, `sfx_point.wav` after a pipe, `sfx_die.wav` on collision, and `sfx_swooshing.wav` when starting/restarting. Audio runs on an ALSA worker thread and does not block button handling. The `q2app` manifest requests the firmware audio handoff (`audio=1`). The WAV files must be 16-bit PCM mono/stereo; playback may be unavailable if the firmware cannot open its audio device. Verify sound asset redistribution permissions before publishing releases.

## Credits
Mechanics and gameplay structure informed by alxyng's SDL Flappy Bird clone; no original code, sprites, or audio were copied. Q2 framework and platform adaptation from q2-arcade, GPL-3.0-or-later. See LICENSE.

## Languages

The game shows the language Q2 Pod is set to, in 33 languages, and carries its own translations. See [lang/README.md](lang/README.md) to correct one.
