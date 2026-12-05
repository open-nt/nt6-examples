# Kellings

<p align="center"><img src="kellings-play.png" alt="Kellings, level 2: Kellys gliding down on cocktail umbrellas in a red-rock cave, with the toolbar and mini-map below" width="640"></p>

A puzzle game after *Lemmings* (DMA Design, 1991), with an Aussie twist. A mob of Kellys has wandered off. Each one walks straight ahead with total confidence until you step in. Hand out skills to get enough of them through the outback and Brisbane to the cellar door.

The same game runs as a desktop application built with **Nt** and in the **browser** as WebAssembly.

## Building

### Desktop (Nt)

With Nt installed (see the [top-level README](../README.md)), build Kellings on its own or with all the examples:

```sh
cmake -S kellings -B build-kellings && cmake --build build-kellings
build-kellings/kellings
```

| Option | What it does |
| --- | --- |
| `--level 4` | Start straight into level 4 |
| `--no-sound` | Play without sound |
| `--shot out.png --level 1 --frames 400` | Play a level offscreen with its demo solution and save a frame |

Medals are kept with `QSettings`. F11 or Alt+Enter toggles full screen.

### Browser (WebAssembly)

The browser build is the same Nt front end, running on Nt's `wasm` platform. It is built with [Emscripten](https://emscripten.org) against the source of Nt:

```sh
emcmake cmake -S kellings -B build-web -DKELLINGS_NT_SOURCE=$PWD/../Nt6 && cmake --build build-web
python3 -m http.server -d build-web      # then open http://localhost:8000/
```

This makes `index.html`, `index.js` and `index.wasm`, which can be served from any static host. The canvas of `web/shell.html` is Nt's screen, and its buttons press the game's keys. Only the sound and the medals differ: on the web the sound plays through Web Audio and the medals are kept in `localStorage` (`web/platform.cpp`), where the desktop uses Nt FM and `QSettings` (`desktop/platform.cpp`). `.github/workflows/kellings.yml` builds and plays it on every push, and `.github/workflows/pages.yml` publishes it from `main` at <https://open-nt.github.io/nt6-examples/kellings/>.

### On a DigitalOcean droplet

`kellings/deploy/` serves the web build from your own droplet with nginx. Once, as root on an Ubuntu droplet:

```sh
ssh root@<droplet> 'sh -s' < kellings/deploy/setup-droplet.sh
```

Then make an SSH key for the droplet's `deploy` user, put its public half in `/home/deploy/.ssh/authorized_keys`, its private half in the repository secret `DO_SSH_KEY`, and the droplet's address in the repository variable `DO_HOST`. Every push to `main` then copies the game to `/var/www/kellings` (the `droplet` job of `pages.yml`). For HTTPS, point a domain at the droplet and run `certbot --nginx -d <domain>` there.

### Test

```sh
cmake -S kellings -B build-core -DKELLINGS_DESKTOP=OFF && cmake --build build-core && ctest --test-dir build-core
```

`kellings_solve` plays every level with the demo solution the level planner writes for it. It checks that all the Kellys get home and that each level gives out enough skills. It needs neither Nt nor a display.

## Playing

Pick a skill on the toolbar, then click a Kelly to give it to her. Click a Blocker to stand her down; this is free. Get at least the quota home before time runs out.

| Control | What it does |
| --- | --- |
| Toolbar − / +, or `-` / `+` | Pour rate: how fast Kellys leave the hatch |
| `1`–`8` | Choose a skill |
| Arrow keys, mouse at the screen edge, drag, or the mini-map | Scroll the level |
| `P` / Space, or the Crocs button | Smoko (pause) |
| `F` | Hoon mode (×3 speed) |
| Wine-glass button, tapped twice | Last Drinks: ends the level |
| `R` / `Esc` / `M` | Restart / back to levels / sound on or off |

| Skill | Original | What she does |
| --- | --- | --- |
| Croc Grip | Climber | Climbs any wall (permanent) |
| Brolly Glide | Floater | Drifts down on her cocktail umbrella (permanent) |
| Bubbly Pop | Bomber | Blasts a crater with a champagne cork. Nobody gets hurt |
| Oi! Stop | Blocker | Turns other Kellys around |
| Crate Stacker | Builder | Lays 12 wine crates as a rising bridge |
| Bat Basher | Basher | Tunnels sideways with a cricket bat |
| Opal Miner | Miner | Tunnels diagonally down |
| Fossicker | Digger | Digs straight down |

Corrugated iron can't be dug. A Kelly who falls more than 60 px, lands in water or drops off the map is collected by the Flying Doctor. She's fine, but she isn't saved. Medals: **Cask** (quota met), **Bottle** (quota + 10%), **Magnum** (every Kelly home).

## How it fits together

```
core/canvas.h    a 32-bit pixel buffer: fill, blend, blit, scaled blit
core/gfx.*       palette, Kelly's 10x13 sprite, the 3x5 font, props
core/world.*     World: a level as a pixel mask, the Kellys, their skills, drawing, the camera
core/levels.*    the level planner and the twelve levels
core/game.*      screens, toolbar, input, ticking at 12.5 Hz, the big title Kelly
desktop/main.cpp the Nt front end, for the desktop and the browser
desktop/platform.* sound and medals on the desktop: Nt FM and QSettings
web/platform.cpp sound and medals in the browser: Web Audio and localStorage
web/shell.html   the page around the browser build; its canvas is Nt's screen
web/smoke.mjs    plays the browser build in headless Chrome (CI)
tests/solve.cpp  plays every level with its demo solution
```

The core draws everything into a 320×230 `kl::Canvas`. A front end only has to:
- show that canvas scaled up,
- pass on pointer and key events,
- call `tick()` every 80 ms,
- play the ten sound effects the core asks for.

### Making a level

Most levels are built by `plan()` in `core/levels.cpp` from a list of segments, each attached to the right of the one before:

```cpp
plan({180, 50, 40, Rock, Act::None, false, {run(160), dig(160), run(80), dig(140), exitSeg(150)}});
```

| Segment | Makes | Needs |
| --- | --- | --- |
| `run(len)` / `sky(len)` | A flat passage, closed or open to the sky | — |
| `drop(depth, len)` | A ledge down to a lower passage (keep it ≤ 56) | — |
| `glide(depth, len)` | A big drop | Brolly Glide |
| `wall(thickness, len)` | A wall across the passage | Bat Basher |
| `dig(len)` | A floor with a passage underneath | Fossicker |
| `mine(len)` | A dead end above a passage below and ahead | Opal Miner |
| `pit(width, len)` | A bottomless gap | Oi! Stop + Crate Stacker |
| `climb(height, len)` | A tall step up | Croc Grip |
| `surf(material)` | Resurfaces the last floor: road, timber, concrete | — |
| `exitSeg(len)` | The last passage, with the cellar door | — |

`plan()` also writes the demo solution that `kellings_solve` plays, so run the test after changing a level. The open-air levels (Nullarbor, Story Bridge, Mt Coot-tha) are drawn by hand with `isl`, `slab`, `box` and `hill`.

All the art and sound are made in code, with no image or sound files.
