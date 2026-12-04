# conway

Conway's Game of Life for Resolume Arena/Avenue, as two FFGL plugins from one
core: `SW Conway` (`LF01`, source: a soup or a famous pattern) and `SW Conway
Over` (`LF02`, effect: the clip seeds and feeds the field). C++/GLSL, CMake
MODULE → two universal `.bundle`s (macOS) + Windows `.dll`s. MIT. Bundle ids
`com.stoatworks.ffgl.conway` and `com.stoatworks.ffgl.conway.over`.

Read `AGENTS.md` before touching the state's bit layout, the step shader, the
rule table (`Rules.h`), the settle law (`Settle.h`) or the parameter tables.

## Commands (CMake)
- Configure: `cmake -B build -DCMAKE_BUILD_TYPE=Release`
- Fast dev build: add `-DCMAKE_OSX_ARCHITECTURES=arm64`
- Build: `cmake --build build`
- Install to Resolume: `cmake --install build` (never from `~/Projects`)
- Render the source: `./build/cwtest --out /tmp/life.png --frames 600`
- Render the Over effect on the harness's card: `./build/cwtest --over --out /tmp/o.png`
- A frame of a real clip through it: `ffmpeg -i clip.mov -frames:v 1 -s 1280x720 -f rawvideo -pix_fmt rgba /tmp/c.rgba && ./build/cwtest --over --clip /tmp/c.rgba --out /tmp/o.png`
- List parameters: `./build/cwtest --list` (`--over` for the effect's)
- Set anything by name: `./build/cwtest --set "Rule=2" --set "Cell Size=0.7"` (numbers only:
  options by element index; a word, `"Palette=Ice"`, is refused with exit 2)
- As Resolume draws: `--repeat N` (every instant drawn N times at one SetTime, the last read);
  `--music` (the beat with every bin moving between hits); with any render, `--pipe` or `--film`
- The source as video: `./build/cwtest --pipe --frames 1800 --size 1280x720 --script cues.txt | ffmpeg -f rawvideo -pix_fmt rgba -s 1280x720 -r 60 -i - out.mp4`
- A clip through the effect: `ffmpeg -i in.mov -vf fps=60 -f rawvideo -pix_fmt rgba -s WxH - | ./build/cwtest --over --pipe --size WxH | ffmpeg …`
  (Resolume's demo clips are 30 fps; the harness clocks every frame at 1/60 s, so
  resample with `fps=60` or the automaton runs at half speed.)
  A cue line is `frame  Parameter Name  value` (`#` starts a comment), in the same
  units as `--set`. Held before the first key and after the last; a standard
  control is linear between keys, and an option, boolean, event or integer
  STEPS (holds each key until the next key's frame), so a press is three keys
  (0, 1, 0). Frame *n* is clocked at n / `--fps` (60). An unknown name exits 2
  before any frame; a partial frame at EOF ends the stream with exit 0; a reader
  that hangs up ends `--pipe`/`--film` with exit 1 (SIGPIPE is ignored), never a
  silent 141. The source's `--pipe` with no `--frames` runs until the reader
  hangs up, so it only ever ends with exit 1. The source's frames are written
  over black: it writes STRAIGHT alpha, transparent where nothing lives, and
  the harness multiplies its colour by its alpha as Resolume's compositing would.
- A draft of the fleet gate's expectation from what the plugins declare:
  `./build/cwtest --expect` (a draft only: its `note` fields are not the gate's).

## Verify
- Everything: `TMPDIR=… tools/verify.sh` (~2.5 min: reserved words, no unbounded trig in the
  GLSL, glslc, fresh universal build, both bundles through
  lipo/plist/codesign/oxbow probe+selftest, every check at 1280x720 and 320x180,
  the same checks on Apple's software renderer at 320x180 (not `--redraw` or
  `--follower`), "Repeat draws" (240 frames of music drawn once and three times,
  both plugins, byte for byte), the offline set, the `--pipe` contract and the
  `--set` refusal, the negative controls, the mutants, the sweep, the Arena
  presets, the bench). verify.sh and mutate.sh call `mktemp`: set `TMPDIR`.
- **The literature**: `--literature` (no GL: the harness's plane), `--patterns`
  (the plugin), `--rules` (the family's laws), `--reference` (bit for bit).
- **The machinery**: `--count` (the occlusion query), `--settle` (Auto Reseed),
  `--clock` (Resolume's 499 million ms), `--coverage` (the box filter, alpha and
  colour x alpha), `--over-check`, `--prime`, `--resize`; no GL: `--settle-law`,
  `--clock-law`, `--cues`, `--names`.
- **Resolume's habits** (v0.1.1): `--redraw` (each instant drawn three times, in
  ms with music, = drawn once; a pre-vote repeat runs nothing; a stopped clock
  counts again), `--state` (a dirty host with its own VAO, array and unpack
  buffers, ten units, through InitGL, frames drawn twice and DeInitGL: every
  item back, its picture a clean host's), `--alpha` (the source straight, the
  Over premultiplied in, once, and out), `--diag` (a quick constructor; the log
  under a folder with a quote); no GL: `--follower` (dt 0 moves no filter).
- One raster only: add `--size WxH`. The software renderer:
  `CWTEST_RENDERER=software ./build/cwtest --rules --size 320x180`
  (`CWTEST_HEAVY=1` also runs the two 640x640 methuselahs it skips there).
- **The checks can fail**: `--negative` (17 wrong models), `tools/mutate.sh`
  (9 mutants: one character of GLSL, Clock.h, Settle.h, Conway.cpp, Audio.cpp,
  GLState.h).
- What CI runs: `--offline` and `tools/glslc.sh`. From v0.1.1 `--offline`
  includes `--follower` and its negative control; nothing else new in v0.1.1
  runs in CI (`--redraw`, `--alpha`, `--diag`, `--state`, Repeat draws, the
  `--set` refusal, Arena presets are verify.sh only).
- The Arena presets are current: verify.sh's "Arena presets" step runs the kit's
  `arena_presets.py build . --check` (kit path overridable with `ARENA_PRESETS_KIT`;
  skipped loudly without the backend checkout)
- No dead controls: `python3 tools/sweep.py` (41 parameters over both plugins).
- Cost: `--bench` (720p/1080p/4K, both plugins, and 1080 rows).

## Arena presets
- Twelve, all Arena-only (no Preset control): SW Conway (`presets/arena/Sources/SW Conway/`)
  Gosper Gun, Brian's Brain, Maze Bloom, Day and Night, Star Wars Streaks, Glider Fleet;
  SW Conway Over (`presets/arena/Video Effects/SW Conway Over/`) Living Mosaic, Brian's
  Brain, Clip Stencil, Ghost Trails, Star Wars Burn, Spectrum Bloom. One ledger, `LF01`
  (`arena_presets_embed(conway_core … LF01)`): both bundles carry all twelve.
- **`presets/arena.json` is hand-written.** Edit it, then
  `python3 ~/Projects/infrastructure/stoatworks-backend/resolume-presets/arena_presets.py build <worktree>`
  for `presets/arena/**.xml`, compiled in by `cmake/ArenaPresets.cmake`. Commit both:
  the build only embeds the XML. Values are host 0..1 (AGENTS.md has the unit table);
  choices are by option NAME, looked up in `presets/arena-schema.json`. "Day and Night"
  sets Rule "Day & Night" (no ampersand in a preset file name).
- `keep`: Seed, Audio, Audio Steps, Audio Seeds; the Over also Threshold, Mix, Opacity.
  Step and Reseed (events) and the About block are never carried.
- `presets/arena-schema.json` is `arena_presets.py harvest <worktree>` against a
  running Arena; redo it when a control changes. `check` and `shots` need Arena
  restarted on the new build.
- `source/ArenaPresets.{h,cpp}` and `cmake/ArenaPresets.cmake` are vendored by the
  kit's `sync.sh`; edit the master. The constructor calls `installBundled`, which
  writes only inside Arena/Avenue, once per process, and never deletes: keep preset
  names stable once shipped.

## Notes
- **Repeat draws:** Resolume draws every instant 2+ times at one SetTime. In
  `UpdateClock` a step under `kRepeatSeconds` (0.0005 s; until the unit is known,
  exactly the same raw time; with no host time, the wall clock) is a repeat, for up to
  `kMaxRepeats` (8) in a row; more is a stopped clock. A repeat runs no generation, no
  onset, no press, no count, composites the last field, and moves neither
  `lastRawTime` nor `lastWallTime` (the unit vote is between counted frames only).
- **No time, no movement** in the analyser (`Audio.cpp`): dt 0 moves no filter; only
  the first frame after a reset snaps.
- **Alpha:** the source writes STRAIGHT (Resolume reads a source so); the Over reads its
  clip PREMULTIPLIED (the brightest channel as it comes, alpha once) and writes
  premultiplied, alpha `mix( clip alpha, 1, Mix )`.
- **`HostGLState` (`GLState.h`)** wraps InitGL, ProcessOpenGL and DeInitGL: viewport,
  scissor, clear colour, colour mask, blend function and equation, depth/cull/scissor/
  point-size, program, VAO, array and unpack buffers, draw and read framebuffers,
  pixel alignments, active unit, units 0-2 saved on entry and restored on every
  return; unit 0, no unpack buffer and blend/depth/scissor/cull off for the passes.
  A host's bound unpack buffer otherwise makes every allocation fail.
- **The `*ForTest` uniforms must also be set (to 0) in `demo/plugin.js`.**
- **The state is one R32UI texel per cell**: low 16 bits the AGE (0 = dead),
  high 16 the generations SINCE death (0 = never alive), both saturating.
  Every pass that reads it is `texelFetch` and integer arithmetic: bit-exact
  on any GLSL 4.10 implementation.
- **The grid follows Cell Size and the raster's ASPECT, not its size.** A
  re-grid copies the overlap, centred, into new buffers allocated before
  anything is bound; the old pair is freed after.
- **Rules are written once, as notation** (`Rules.h`), parsed into masks. A
  Generations rule's C sets the refractory generations (C − 2).
- **Probabilities are integer thresholds** (`ThresholdU32`): a PCG hash below
  p × 2³² fires, on both sides, never a float compare.
- **The population is an occlusion query** (`GL_SAMPLES_PASSED` round a pass
  that discards dead cells, colour writes off), read when ready, never waited
  for outside the harness. Queries from an older field (a reseed, a load, a
  re-grid) are dropped by epoch.
- **Host indices are not ParamIds.** Each plugin declares its own dense list
  (`HostOrder()`), About block LAST in both (radar's shape).
- Every host parameter is 0..1 except Seed and Audio Steps (real integers).
  An option reads back 0..1 whatever its count: map by element index.
- No sin/cos/atan in the GLSL (verify.sh greps): the hue wheel is clamped
  triangles. Randomness is PCG integer hashing, never `fract(sin(...))`.
- GLSL reserved words must not be identifiers (including `packed`, `smooth`);
  verify.sh greps for the 4.10 list. No `M_PI`, no `far`/`near`.
- `conway_core` is an OBJECT library: the registrations are file-scope
  constructors nothing references.
- Public at `github.com/stoatworks-labs/conway`, released v0.1.0 on 2026-10-04,
  registered on the website. Video: youtube.com/watch?v=GOdiQPrVwPA. v0.1.1 next
  (the Arena presets and the host fixes).

## Browser demo
- `demo/` is the page at https://conway-demo.stoatworks-labs.com (Cloudflare
  Worker `conway-demo`, a ROUTE on a proxied AAAA 100:: record -- the zone's
  custom domains are full; deleting the record takes the page dark with a green
  deploy). `deploy.yml` redeploys it on a push to main; by hand:
  `cf-run npx wrangler deploy`.
- `demo/shaders.js` is GENERATED: after changing `source/Shaders.cpp` run
  `python3 demo/tools/check_shaders.py --write`; verify.sh fails on drift.
- The CPU half in `demo/plugin.js` (Controls, Rules, Patterns, Clock, Settle,
  the buttons, the salts, the re-grid, the palettes) is a hand port nobody
  checks but a reader: change it with the C++.
- The page counts the population by reading the plugin's count pass back (an R8
  target, readPixels), not by an occlusion query: WebGL2 has none that counts.
- `demo/vendor/` is the shared kit: never edit it, re-vendor with
  `stoatworks-backend/resolume-demo/sync.sh`.

## Not done yet
- **In Resolume on macOS, only driven through REST**: v0.1.1 loaded in Arena 7.29,
  both plugins' controls harvested, all twelve presets listed and recalled exactly
  (`arena_presets.py check`) and drawn as stills (`shots`); never watched moving,
  looked at in Arena's window or used in a show. Plus oxbow probe + selftest. On
  Windows: v0.1.0 in the fleet's Arena gate, 15 of 15 (see AGENTS.md); v0.1.1 on
  Windows: Arena 7.27.1 on win-lab (Mesa llvmpipe) loaded both plugins with every control as declared and listed and recalled all 12 presets exactly; the gate passed 15 checks and failed none (2 skipped). No OpenFX port, no Preset control.
- `StoatworksAbout.h`, `ATTRIBUTIONS.md`, `.github/FUNDING.yml` and
  `.github/ISSUE_TEMPLATE/` are GENERATED by the backend's sync scripts; the
  user guide is `docs/USER-GUIDE.md` (the PDF and the site page are generated
  from it by the website's `build_guides.py`). The User guide button sits
  inside the About block, which is last, so no control moved: 24 and 29
  parameters.

## Diagnostics

`source/Diag.{h,cpp}` is a log file only, with no crash handler (this runs
inside Resolume). It records which shader failed to compile and the GL
vendor/renderer. InitGL opens it (or, inside Resolume, the preset installer's
logger, which can run first); the folder is made with mkdir(2), never a shell.
Outside Resolume the constructor touches no disk; inside Arena/Avenue the first
instance installs the presets.

    ~/Library/Logs/conway/conway.YYYY-MM-DD.log
