# conway — for agents

The why behind the code. `CLAUDE.md` has the commands; this file has the
reasoning, the traps that were actually hit, and what is and is not known.
Built 2026-10-04 in one session, from Allan's one-line request ("a new
resolume plugin that plays conways game of life"). The spec is
`~/Projects/resolume/specs/SPEC-conway.md`; the briefs are
`~/Projects/resolume/specs/BRIEF.md` and `BRIEF-ADDENDUM.md`.

Public at github.com/stoatworks-labs/conway, released at **v0.1.0** on
2026-10-04. **v0.1.1** adds twelve Arena-native presets (below) and the fixes
under "Resolume's habits, found for v0.1.1" in the traps. On macOS Resolume has
only driven it through its REST API (Arena 7.29, 2026-11-29: both plugins
loaded, their controls harvested, the presets listed, recalled and drawn as
stills); v0.1.1 on Windows: Arena 7.27.1 on win-lab (Mesa llvmpipe) loaded both plugins with every control as declared and listed and recalled all 12 presets exactly; the gate passed 15 checks and failed none (2 skipped).

## The one idea

**A Life-like cellular automaton is a grid of cells, alive or dead, all
updated at once by one rule over the eight neighbours.** Conway's is B3/S23.
Nothing is drawn as a picture of Life: the field is an integer texture, a
generation is one pass, and the gliders, oscillators, guns, methuselahs and
the soup settling into ash fall out of the rule. The rest of the family
(twelve more rules) is the same pass with different masks.

The house-style claim is that the plugin IS Life, so the harness asks it for
the published facts (the R-pentomino's 116 cells at 1103, Diehard gone at
130, the gun's period 30, the oscillators' periods, the spaceships' speeds)
and for the family's laws (Day & Night's and Anneal's complement symmetry,
the Replicator's copies, Seeds' and Brian's Brain's no-survivors), and holds
every rule to an independent stepper bit for bit.

## How a frame goes

1. **Time** (`Conway.cpp`, `Clock.h`): first the repeat guard (from v0.1.1,
   the fleet's: see the traps): a draw of the instant already drawn returns
   at once, compositing the last field, with nothing below run. Otherwise
   the host's elapsed time, frame to frame, in double (the unit voted against
   the wall clock between counted frames, rosette's code via radar); a jump
   (backwards, or over 1 s) passes no time and resets the audio analyser.
   Speed x dt is owed; whole generations run, the fraction carries, at most
   32 a frame (the rest dropped, not banked).
2. **Counts**: the populations whose queries have come back go to the settle
   detector, which may ask for a reseed.
3. **Audio**: an onset owes Audio Steps generations and drops a patch of soup
   (Audio Seeds) at a hashed place. A frame with no time in it moves none of
   the analyser's filters (from v0.1.1); only the first frame after a reset
   snaps them.
4. **Presses**: Step owes one generation; Seed changes restart its sequence of
   soups; Reseed takes the next one; a Pattern change reseeds.
5. **The grid**: rows from Cell Size, columns from the raster's ASPECT. If the
   grid changed, the old buffers move aside, the new pair is allocated, the
   overlap is copied in centred, the old freed -- all before any pass binds.
6. **Seed, load or carry**: a reseed runs the seed pass into both buffers
   (soup, a stamped pattern, a glider fleet, or the clip); the harness's load
   uploads a state.
7. **Steps**: each generation is the step pass (current → the other buffer,
   swapped, so `previous` is the generation before), then the count pass
   under a `GL_SAMPLES_PASSED` query.
8. **Composite**: each output pixel box-filters the grid over its footprint,
   cells coloured by age and trail, `previous` crossfaded into `current` by
   Smooth's phase; the Over mixes the clip.

### The state

One R32UI texel per cell: **low 16 bits the age** (generations alive, 0 =
dead), **high 16 the generations since death** (0 = never alive). Both
saturate at 65535. The age is the look (newborn → elder); the time since death
is the trail AND the Generations rules' refractory period: a cell is born only
if it has never lived or died more than C − 2 generations ago. So Brian's
Brain (B2/S/C3) and Star Wars (B2/S345/C4) cost one comparison, and a
Life-like rule (C = 2, refractory 0) is unaffected.

Integer state and `texelFetch` everywhere the automaton is touched: GLSL 4.10
makes integer arithmetic exact, so the automaton is the same on every GPU and
on the software renderer. Floats appear only in the composite.

### The rules

Each rule is written once, as its notation (`Rules.h`), and parsed into the
birth and survive masks the shader uses. A typo is then a typo in a published
rule string, which the behavioural checks find (`--rules`, `--literature`)
rather than a second copy of a mask. `--literature` also holds the parser:
seven malformed notations are refused.

### The count and Auto Reseed

A pass over the new generation discards every dead cell, with colour writes
off, inside a `GL_SAMPLES_PASSED` query. With no multisampling a fragment is a
sample, so the result is the population exactly (GL 4.1 §4.1.7; the inexact
query is `_CONSERVATIVE`, 4.3). Results are polled with
`GL_QUERY_RESULT_AVAILABLE` at the next frame, never waited for, and tagged
with an epoch so a reseeded, loaded or re-gridded field's old counts are
dropped. `SettleDetector` (`Settle.h`) calls the field settled when the last
120 counts each equal the count p generations earlier for some p <= 30, or
after 8 empty generations. Ash on a torus repeats with a period dividing
lcm( 2, 3, 15 ) = 30: blinkers and beacons, pulsars, pentadecathlons; gliders
are five cells in every phase.

### The composite

The grid is box-filtered over each pixel's footprint: every cell the pixel
overlaps (at most 12 per axis) weighted by the exact area of overlap with the
cell's lit square (inset Gap/2 each side). So a whole-pixel cell is crisp, a
fractional one is evenly antialiased instead of alternating 7- and 8-pixel
columns, a cell smaller than a pixel averages, and the integral of the
picture is the lit area -- which `--coverage` measures per pixel.

A live cell's colour runs from Newborn to Elder over Age Span generations
(Spectrum: a hue that turns with age, clamped triangles, no trig); a dead
cell glows in the trail colour at exp( −since / Trail ), its alpha the same.
The colour is premultiplied while it is filtered and crossfaded. **The source
writes it STRAIGHT** (from v0.1.1: `min( rgb / a, 1 )`, 0 where a is 0),
because Resolume reads a source's output as straight alpha; it is transparent
where nothing lives. The harness's `--pipe`/`--film`/`--out` multiply its
colour by its alpha over black, as the host's compositing would. The Over:
`mix( clip, life + clip x Backdrop x ( 1 − life alpha ), Mix )`, alpha
`mix( clip alpha, 1, Mix )`; the clip is read with `texelFetch`, so Mix 0 is
the clip bit for bit.

### The Over

The clip decides a cell by its texel holding the cell's centre, found in
INTEGER arithmetic ( ( 2c + 1 ) x raster / ( 2 grid ) ), so which pixel
decides a cell is exact on any GPU; the cell is bright if the brightest
channel x alpha exceeds Threshold (radar's lesson: luma drops a saturated
blue). The clip arrives PREMULTIPLIED, so that is its brightest channel as
it comes; v0.1.0 multiplied by alpha again (alpha squared on a soft edge).
Pattern *Clip* (the Over's default) seeds from it; Feed, every
generation, rebirths each bright cell with probability Feed²
(squared so the slider's low end has room).

## Decisions taken without asking

- **Name and ids**: `conway`, `SW Conway` / `SW Conway Over` (9 and 14 bytes),
  `LF01` / `LF02` (Life; checked free against every `CFFGLPluginInfo` in the
  fleet and `~/dev` on 2026-10-04). "Conway" is what people search for; the
  Life-like family is in the Rule dropdown.
- **A source and an Over effect** (radar's, boreal's and flyback's shape), each
  declaring only its own controls, About block last in both, so a future User
  guide button moves no control.
- **The grid is raster-independent** (rows from Cell Size, columns from the
  aspect), so a composition resize or a thumbnail at another size runs the
  same field, and the resize trap (a reallocation clearing the state) cannot
  arise for a same-shape resize at all.
- **Cell Size is geometric in rows**, 1080 (a cell per pixel at 1080p) to 16;
  the default is 135 rows (8 px at 1080p). Not an integer pixel size, so the
  look is the same at any raster; the box filter keeps fractional cells even.
- **Defaults**: Conway on a torus, a 35% soup, 15 generations a second, Smooth
  0.35, Gap 0.12, Phosphor, Age Span 40, Trail 3, Auto Reseed on. The Over:
  Pattern *Clip*, Threshold 0.5, Feed 0.3 (p = 0.09), Backdrop 0.35. Surveyed on
  six of Resolume's bundled clips (Trinity_09, BattleWeapon_Tank_09,
  IntoTheGlow_02, OrganicMotions_06, Beat 003, Galactucity_21) through `--pipe`
  at 60 fps: Life grows out of the rings, the tank's lit edges, the rocks and
  the dancers. Beat 003 (mid grey: 0.5% of it over 0.3) seeds almost nothing,
  IntoTheGlow_02 (34% over 0.5, 84% over 0.25) fills the field; no single
  threshold suits both, so 0.5 stands and the docs say to move it.
- **Twelve rules beyond Conway**, by their usual names; credits checked on
  Wikipedia 2026-10-04 (the LifeWiki returns 403 to automated reads).
- **Patterns**: Soup, R-pentomino, Acorn, Diehard, Gosper Gun, Gliders (one
  per 16 x 16 block with probability Density, its heading from two hash bits),
  and Clip in the Over, LAST, so shared patterns keep their indices.
- **Probabilities are integer thresholds** compared with a PCG hash on both
  sides; the harness's soup and the plugin's are the same integers.
- **Smooth's phase** is the time since the last generation over Smooth x the
  generation period (1/Speed; 0.25 s when paused); the clock's fraction gives
  the exact time since a clock-driven generation.
- **Commit trailer** is this session's model, `Claude Opus 5.5`, not the
  brief's `Claude Fable 5.1` (the brief was written for Fable sub-agents).
- **v0.1.0 tags the gated commit** (b8c3ffb, the registered tree whose DLLs ran in
  Arena), not a later docs commit. It was tagged while the Over's control-by-control
  probing was still running, because the display sleeps after an hour idle and a
  locked screen stops notarisation; every hard check (load, register, params,
  render) had passed. The probing then passed too. Both macOS assets were signed and
  notarised within three minutes of Publish (`spctl`: Notarized Developer ID).

## The traps

**The sweep found a real bug: a Seed change swallowed a Reseed press in the
same frame.** The buttons were read Reseed first (serial + 1), then Seed
(a change resets the serial to 0). The first frame always reads as a Seed
change, so `Reseed=1` held from frame 0 did nothing, and in a host a Seed edit
and a press in one frame would lose the press. Now Seed is read first.

**A float clock's elapsed time telescopes.** `--clock`'s first negative
control (elapsed time from the host clock as a float) passed against the
generation count alone: the per-frame dts are 0 or 32 ms, but they sum to the
right elapsed time to ±32 ms, and floor( Speed x elapsed ) was right at all
ten checkpoints. The check now also bounds every frame's dt (1e-9 s), which
the float clock misses by 0.017 s. Radar's antenna caught it by its rate; a
counter needs the dt.

**The software renderer is slow at 640 x 640.** `--patterns` took 163 s and
`--settle` 123 s there, nearly all of it the two R-pentomino runs (1200 and
1000 generations of 409,600 cells, a count pass each). The software pass now
skips those two, printing a `skip` line (`CWTEST_HEAVY=1` runs them); the
rest of the pass is ~80 s. They repeat passes `--reference` and `--count`
hold bit for bit there.

**`mutate.sh` splits its table on `|`**, so a mutant whose text contains a
`|` (the first try was `& 1u` → `| 1u`) is cut in two and refused as "not one
character". It is `^` now (the survival test inverted).

**The colour mask is state.** The count pass turns colour writes off; a host
that found them off would draw nothing. `GLState.h` now captures and restores
`GL_COLOR_WRITEMASK`, and `--state` checks it.

**The demo clips are 30 fps**; `--pipe` clocks each frame at 1/60 s, so a clip
piped in raw runs the automaton at half speed against its picture. Resample
with `fps=60`.

**Filming (2026-10-04) found no defect**, and three things for the guide: at the
default 135 rows the gun and the R-pentomino are specks (the video uses 58 and 106
rows); faster than ~25 generations a second on a 58-row torus the gun's first glider
comes round into it within the beat; and a Rule change carries the last rule's field on,
which reads as the last rule, so the video reseeds on each rule change. The take is
`stoatworks-backend/video/projects/conway/`.

**`clamp( x, lo, hi )` is undefined for lo > hi** in GLSL; the composite's
cell range clamps the far corner to `min( grid − 1, c0 + span − 1 )`, which
is never below `c0`.

### Resolume's habits, found for v0.1.1

Each was a real defect, and each has a check that fails on v0.1.0's code
(numbers old → new; the full table is in the code commit's message).

**Every draw counted.** Resolume draws each instant two or more times
(output, preview, thumbnails) with SetTime repeating the time. Conway ran a
clock tick, an onset, a button read and a count on every one, so the field
ran up to ~1.8x Speed and onsets fired ~4x as often (`--redraw`, 240 frames
of music in Resolume's milliseconds drawn three times: 44 onsets and 147
generations against 12 and 83 drawn once; 3,634,290 of 3,686,400 floats
different), and output, preview and thumbnails showed different
generations. **The fleet's repeat guard is now in `UpdateClock`**:
`kRepeatSeconds` 0.0005, `kMaxRepeats` 8, and more repeats than that in a row
is a stopped clock, so every draw counts again (a Step press on a frozen
clock still runs). Before the unit is known a repeat is the exact same raw
time (the wall clock moves between two draws of one instant); with no host
time at all it is judged on the wall clock. A repeat runs no generation, no
onset, no button read and no count, composites the last field onto this
draw's framebuffer, and doesn't move `lastRawTime` or `lastWallTime`, so the
unit vote is taken between counted frames only. Before the vote, v0.1.0 ran
24 generations (the Over 22) on a repeat 40 ms of wall clock later at Speed
500; now 0. verify.sh's "Repeat draws" films 240 frames of each plugin
drawn once and three times, byte for byte (v0.1.0: 19,365,046 and 18,525,376
of 55,296,000 bytes differed). **The wall-to-host clock switch** was checked
for a sibling's quarter-second leap and is not a defect here (the switching
frame passes no time); only a stale comment changed.

**A frame with no time in it was a whole release.** The analyser's one-pole
`coefficient()` returned 1 (snap to target) for dt == 0, so a repeat draw
dropped the peak to the level, the adaptive flux floor to the repeat's zero
flux and the kick to nothing, and the next small rise fired an onset
(compander's bug). Now no time is no movement; only the first frame after a
reset snaps. `--follower` (no GL): 600 frames of music, every frame fed twice
more at dt 0, 23 onsets as fed once (v0.1.0: 113, 122 frames firing
differently).

**Alpha, both ways.** Resolume reads a SOURCE's output as straight alpha and
hands an EFFECT its input premultiplied. The source wrote premultiplied, so
the host multiplied twice: dark rims at every antialiased edge and gap,
crossfades and trails as the square of their glow (`--alpha`: 336,913 rim
and trail pixels wrong at 1280x720 → 0). The Over multiplied its
premultiplied clip by alpha again when seeding: white at alpha 0.5 seeded 0
of 1215 cells at Threshold 0.4 → 1215. Opaque clips are unchanged, and the
Over's output stays premultiplied with alpha `mix( clip alpha, 1, Mix )`.
`--coverage` now also scores colour x alpha (v0.1.0's colour was out by
~0.25).

**The host's GL state, at every entry point.** The old guard (radar's
`ScopedGLState`) covered ProcessOpenGL only. `--state`, rewritten for a host
with its own everything bound (its program, VAO, array and unpack buffers,
separate draw and read framebuffers, a texture on ten units with unit 5
active, blending with a MAX equation, a scissor, depth test and culling,
odd pixel alignments) through InitGL, three frames drawn twice each and
DeInitGL, found InitGL handing back array buffer 0, VAO 0 and unit 5's
texture 0 (ffglex's scoped bindings reset to 0), ProcessOpenGL handing the
read framebuffer back as the draw one, and 36 calls failing with the host's
unpack buffer bound (every allocation read from it, so the state buffers
never existed); the Over's picture on that host differed in 230,400 of
230,400 floats. **`HostGLState` (`GLState.h`) now wraps InitGL,
ProcessOpenGL and DeInitGL**: viewport, scissor box, clear colour, colour
mask, blend function and equation, the depth/cull/scissor/point-size
switches, program, VAO, array and unpack buffers, draw and read
framebuffers, pack and unpack alignment, the active unit and units 0-2; and
while the plugin works, unit 0 active, no unpack buffer, unpack alignment 4,
blend, depth, scissor and cull off. 0, 0, 0 now.

**The log folder was `std::system( "mkdir -p '…'" )`**: a forked shell
inside the host, and a quote in the path (a home folder called O'Brien)
ended the shell's quoting, so no folder and no log. It is mkdir(2) a folder
at a time now; `--diag` makes the log under `O'Brien's logs`. The
constructors take 10–46 µs and touch no disk OUTSIDE Resolume; inside Arena
or Avenue the first instance in a process also installs the bundled
presets (`installBundled`, whose logger `presetLog` opens the log itself, so
don't write that the constructor touches no disk).

**`cwtest --set "Palette=Ice"` set Palette to 0** without a word
(`strtof` of a word). `--set` takes numbers only and refuses anything else
with exit 2: an option takes its element index, as `--list` and the README
order them. verify.sh's Pipe section checks the refusal.

Harness traps from the same work:

- **The `*ForTest` uniforms must also be set in `demo/plugin.js`.** A new one
  in the shared GLSL (`AlphaTwiceForTest` this time) reaches the page through
  `check_shaders.py --write`; set it to 0 in `demo/plugin.js` everywhere the
  plugin sets it (seed, step and composite).
- **Run `tools/verify.sh` and `tools/mutate.sh` with `TMPDIR` set**: both
  call `mktemp` (verify.sh's "Repeat draws" films go there).
- `--redraw` is GPU-only in verify.sh: what it checks is the C++ clock's,
  and it takes 71 s on the software renderer.

Carried from the fleet and respected here: integer formats need an
integer-aware PassBuffer (stencil's); allocate before binding; units bound by
hand and released (`unbindTextureUnits`); a sampler on texture 0 is
"unloadable" (the source binds a 1x1 blank to its clip samplers, and samplers
of different types never share a unit); `SetTextParameter` for About; OBJECT
library; integer hashing only; the clock-unit vote and double time; primed
onsets; no `M_PI`, `<cmath>` included, no `far`/`near`; `packed`, `smooth` and
the 4.10 reserved-word list; an option reads back 0..1 whatever its count;
unique names as Arena addresses them; output alpha `mix( clip, 1, Mix )`.

## Would this hold on another rasteriser, at another raster?

Every check runs at 1280x720 and at 320x180 on this Mac's GPU, and at 320x180
on Apple's software renderer (`verify.sh`), except `--redraw` and `--follower`,
GPU list only. CI runs only `--offline` and glslc: a macOS runner has no
accelerated GL. From v0.1.1 `--offline` includes `--follower` and its
negative control (five offline negatives); nothing else new in v0.1.1 runs in
CI (`--redraw`, `--alpha`, `--diag`, the rewritten `--state`, the "Repeat
draws" films, the `--set` refusal, the Arena presets step). The workflows
were not changed.

| check | bound | why that number | raster / rasteriser |
| --- | --- | --- | --- |
| `--literature` | exact | integer counts on the harness's plane | CPU |
| `--patterns` | exact | integer state, `texelFetch`, integer arithmetic: GLSL 4.10 makes it exact | the grid is set by the test, so raster-free; both rasterisers (the 640x640 run GPU only, see the traps) |
| `--rules` | exact (0 cells) | the same | both rasterisers |
| `--reference` | bit for bit, ages included | the same | both rasterisers |
| `--count` | exact | a fragment per live cell, no multisampling: GL 4.1 §4.1.7 counts samples exactly | both rasterisers |
| `--settle` | the exact generation | integer counts through the stated law | both rasterisers (the 640x640 run GPU only) |
| `--settle-law`, `--clock-law` | exact | integer counts; the clock in double, and checkpoints within 1e-6 of a whole generation are not scored (6 and 3 of 36,000) | CPU |
| `--clock` | dt within 1e-9 s; the count exact | a double ulp at 4.99e8 ms is 6e-8 ms; measured 6.2e-11 s | raster-free |
| `--coverage` | 4 x ulp( max( cols, rows ) ) / min( cells per pixel ) + 4 x 2⁻²³ | every footprint edge is a float at up to the grid's size, four edges per pixel, over the pixel's width in cells | from v0.1.1 scored on alpha AND on colour x alpha (the straight source over black); measured 2.9e-5–1.7e-4 (GPU), 3.3e-5–3.8e-5 (software, 320x180), each inside its own bound; 0 at half-pixel cells |
| `--over-check` | exact cells; Mix 0 bit for bit | integer pixel mapping; `texelFetch` and `mix( a, b, 0 ) = a` | both rasters, both rasterisers |
| `--prime`, `--resize`, `--names`, `--cues` | exact | counts, integer state | raster-free; `--resize` crosses 1280x720 ↔ 320x180 ↔ 960x720 |
| `--state` | every item handed back exactly; 0 calls failed; 0 floats different from a clean host's picture | GL state is API, compared by value; the same 30 frames on a clean and a dirty context run identical integer passes | 320x180, both rasterisers; state is raster-free |
| `--redraw` | 0 cells, 0 output floats, equal onset and generation counts; 0 generations on a pre-vote repeat; 1 on a Step press on a stopped clock | the guard is on host time, not pixels: a repeat must change nothing | both rasters, GPU only (71 s on the software renderer) |
| `--follower` | 0 frames firing differently, 0 levels or kicks different | dt 0 must move no filter: equality, not a tolerance | CPU (no GL) |
| `--alpha` | source: alpha within 1e-3 and colour within 1e-4 of the expected premultiplied colour / alpha (pixels under alpha 1e-4 not scored), and exactly 0 in every channel where nothing is; Over: exact cell counts, no channel over its alpha + 1e-6 | one cell per pixel, so the straight colour is the cell's own and exact; the alpha carries `--coverage`'s float edges (1e-4 at most there); cells by integer mapping | both rasters, both rasterisers |
| `--diag` | first constructor under 1 ms, log folder untouched by it; the log written under a quoted folder | a fork and exec is milliseconds; the parameter table microseconds | raster-free, both rasterisers |

**Resize mid-run.** The grid is not raster-sized, so a same-shape resize does
not reallocate; a new aspect does, and the copy runs before the old buffers
are freed. `--resize` checks both, and its negative control (clear the state
on a resize) fails it.

## A check that cannot fail is not a check

`cwtest --negative` sets one wrong MODEL at a time -- a test hook in the plugin
where the model is the plugin's, so the shipped shader computes the wrong
thing -- and requires the check to fail. All 17 are detected (14 before
v0.1.1; five of them run in `--offline`, and so in CI):

| check | the wrong model |
| --- | --- |
| `--literature` | the plane stepped with HighLife's masks for Conway's |
| `--patterns` | the cell counts itself as a neighbour |
| `--rules` | Day & Night and Anneal without B6, the Replicator without B1, Conway for Life without Death and Seeds, Seeds for Brian's Brain |
| `--reference` | the torus wraps one cell short |
| `--count` | the query also counts the just-dead |
| `--settle-law` | the detector looks for a constant population only |
| `--settle` | the plugin's detector looks for a constant population only |
| `--clock-law` | the owed fraction carried in float |
| `--clock` | elapsed time from the host clock in float |
| `--coverage` | point-sample the cell under each pixel's centre |
| `--over-check` | the clip laid under the grid mirrored |
| `--prime` | the analyser unprimed |
| `--resize` | the state cleared on a resize |
| `--cues` | every control ramps between keys |
| `--follower` (v0.1.1) | every filter snaps on a frame with no time in it (a whole release) |
| `--redraw` (v0.1.1) | every draw counts as a frame, and the analyser snaps with no time in it |
| `--alpha` (v0.1.1) | the source written premultiplied, and the Over's clip alpha read twice |

`--clock-law`'s float model fails one of its four cases (13.37 generations a
second at 60 fps: 2 of 36,000 frames off floor( Speed x elapsed )); the others
happen to land right. It is a weak wrong model, and the check fails, which is
what is asked of it.

### The recorded mutation

`tools/mutate.sh` (run by verify.sh) changes one character of shipped code in a
copy of the tree and requires a named check to fail. **The GLSL mutation of
record**: in the step, `next = ( ( Survive >> n ) & 1u ) != 0u;` became
`( Survive >> n ) ^ 1u` -- the survival test inverted -- and **`--patterns`
caught it** (the block and the boat moved, the blinker, toad and beacon
never came back, both spaceships were lost). Nine mutants in all, all
caught (five before v0.1.1). The other GLSL three: the torus wrapping the
wrong way in x, caught by `--reference` on every torus rule; the lit square
growing past its cell, caught by `--coverage`; and (v0.1.1) the source writing
its colour premultiplied, `rgb / a` → `rgb * a`, caught by `--alpha`. The five
C++: the clock banking the generations it ran, caught by `--clock-law`; a
constant population never settled, caught by `--settle-law`; and from v0.1.1
a repeat draw counted as a new frame (`<` → `>` in `Conway.cpp`'s guard,
caught by `--redraw`), a frame with no time in it a whole release (`0` → `1`
in `Audio.cpp`, caught by `--follower`) and the host's texture on unit 0 not
put back (`0` → `1` in `GLState.h`'s restore loop, caught by `--state`). This
proves the harness drives the shaders the plugin ships, not a copy of them:
it has none.

## The browser demo (2026-10-04)

`demo/` is <https://conway-demo.stoatworks-labs.com>, built to the fleet's
`resolume-demo` kit rules (`~/Projects/resolume/specs/DEMO-BRIEF.md`) by a
sub-agent of the release session. What a reader of it must know:

- **The shaders are the plugin's**, all eight pieces plus kVersion, spliced by
  `demo/tools/check_shaders.py --write` into `demo/shaders.js` and compared
  character for character by the same script, which `tools/verify.sh` runs.
  Negative-controlled once: the step's survival test `& 1u` -> `^ 1u` in the
  copy fails it. **Every pass compiles in WebGL2 as spliced**: the kit's
  `port()` adds the ES precision lines (including `usampler2D`'s), and R32UI is
  a colour attachment WebGL2 renders to natively, so the kit's PassBuffer serves
  the state with `filter: 'nearest'` and no integer-texture helper was needed.
- **The CPU half is a port that only a reader checks**: Controls.cpp's
  conversions, `ThresholdU32` and `GridFor`; the rule table and Rules.cpp's
  parser; the RLE parser and the stamp the right way up; Clock.h; the buttons
  (Seed read before Reseed, as the sweep's fix has it); a Pattern change
  reseeding; the centred re-grid copy; the salts (Hash.h's PCG via
  `Math.imul`); Smooth's phase; `lookOf`; Settle.h and the epoch rule for stale
  counts.
- **Compared once with the plugin, and it agreed exactly.** A scratch script
  drove the page headlessly (SwiftShader) and `cwtest --pipe` (this Mac's GPU)
  on the same 240 x 135 grid: generation 0 cell for cell for Soup (11,248
  cells), Acorn, Gosper Gun and Gliders, 0 cells different (a vertically
  flipped page differs in 8 to 14,874, so orientation is tested); the
  population after 1, 10 and 40 generations of Conway, 10 with Noise 0.7, 10 of
  Brian's Brain, 25 of Star Wars with dead edges, 5 after Seed 37 + Reseed, 30
  of a dense glider fleet; and the Over, the page's bars clip piped into
  `cwtest --over`: generation 0 cell for cell (23,064) and 12 generations with
  Feed 0.6. Every number identical. Nothing repeats that comparison; a change
  to the C++ half needs the port changed by hand.
- **The population is a readback, decided without asking.** The plugin counts
  with `GL_SAMPLES_PASSED`; WebGL2 has only `ANY_SAMPLES_PASSED` (a yes or no).
  The page runs the plugin's own count pass with colour writes ON into the R8
  target the plugin allocates (cleared first), `readPixels` it (RED where the
  implementation offers it, else RGBA, `PACK_ALIGNMENT` 1) and counts the marks:
  the same cells, exactly. Counts are queued and handed to the settle law at
  the start of the next frame, as the plugin's polled queries come back.
  Readback costs, so a frame counts at most 2^21 cells (one generation at 1080
  rows, every generation at the default grid); past that a generation is not
  counted, the law's gap rule restarts the history, and Auto Reseed waits. The
  page says all of this. Checked: Diehard at 500 gen/s auto-reseeds at exactly
  generation 137 (gone at 130, then 8 empty counts).
- **Differences, all said on the page:** no audio (Audio, Audio Steps, Audio
  Seeds absent -- with no spectrum the analyser never fires, so nothing
  changes); Step and Reseed are toggles the page releases after one frame;
  Seed is a 0-99 dropdown (FF_TYPE_INTEGER 0-9999); no About block; the clock
  is the page's seconds, the unit vote not ported, Restart a jump (the field
  carries on); the Plugin switch is a new instance at that constructor's
  defaults; Pattern is two rows of the same name (six elements for the source,
  seven for the Over) because the kit's option rows have one fixed list; with
  the page paused, Smooth's crossfade after a Step press stays at its start
  (no frames run); the Over's clip is the kit's premultiplied one.
- **v0.1.1 on the page.** The repeat guard isn't ported (the page draws each
  frame once, so a repeat never arises), nor is the analyser fix (no audio).
  The source's straight output goes into the page's premultiplied canvas
  through a blend that multiplies its colour by its alpha
  (`blendFuncSeparate( SRC_ALPHA, ZERO, ONE, ZERO )`, the source only);
  `AlphaTwiceForTest` is set to 0 wherever the plugin sets it; the page notes
  say both. The Arena presets are Resolume's menu, not a control, so the page
  has none.
- **The Over's clips** are `spot` (default: lights on black, which Threshold
  0.5 reads as three seeds), `grid`, `scene`, `bars`, `alpha`.
- **Seen, not a fault:** headless Chrome logs ANGLE's "GPU stall due to
  ReadPixels" performance WARNING a few times per browser process. That is the
  page's own count readback, synchronous by design; it is not an error.
- **The live page logs one console error that is not the page's**: the zone
  injects an inline `/cdn-cgi/challenge-platform` script and the page's
  `script-src 'self'` CSP blocks it, as on every `*-demo` host (fleet-wide,
  recorded in the demo brief's sweep). Locally there are no errors.

## Shape of the code

    source/Controls.*      the ParamIds, HostOrder(), groups, names, every 0..1 -> units mapping
    source/Rules.*         the rule table as notation, and its parser
    source/Patterns.*      RLE, and the four famous seeds
    source/Clock.h         the generation clock (offline-checked)
    source/Settle.h        the settle law (offline-checked)
    source/Hash.h          PCG, the GLSL's twin
    source/Shaders.*       kCommon, kClipCommon + seed, copy, step, count, composite
    source/Conway.*        the plugin: parameters, clock and repeat guard, audio, presses, grid, passes, queries
    source/GLState.h       HostGLState: the host's GL state round InitGL, ProcessOpenGL and DeInitGL
    source/PassBuffer.*    stencil's integer-capable buffer
    source/SourcePlugin.cpp, EffectPlugin.cpp   the two registrations
    source/Audio.*         the primed analyser (no time, no movement)
    source/Diag.*          the log file: mkdir(2), opened by InitGL (or the preset installer's logger)
    source/ArenaPresets.*  the fleet kit's preset installer, VENDORED (fix the master)
    cmake/ArenaPresets.cmake   compiles presets/arena/**.xml in (vendored too)
    presets/arena.json     the twelve Arena presets, by hand; arena/ the built XML; arena-schema.json harvested
    tools/cwtest/          the harness: the rig, the CPU steppers, the checks
    tools/sweep.py, mutate.sh, verify.sh, glslc.sh
    demo/                  the browser demo: plugin.js (the port), shaders.js (generated), vendor/ (the kit)

## What is genuinely verified, and what is assumed

Verified on this machine (M4 Max, macOS 26), see the README's Status table for
the numbers: every check above on the GPU at two rasters and on the software
renderer at 320x180 (less the two skipped runs); both bundles universal; oxbow
probe reads `SW Conway` / `LF01` / source and `SW Conway Over` / `LF02` /
effect; oxbow selftest renders 120 frames through each; 41 parameters over both
plugins all move the picture.

Added for v0.1.1 (2026-11-29, same machine): `tools/verify.sh` green against a
fresh universal build, its oxbow step and its "Arena presets" step included;
`--redraw`, `--follower`, `--alpha`, `--diag` and the rewritten `--state` pass,
and each fails on v0.1.0's code (the traps above); 17 negative controls and 9
mutants, all caught. **In Arena 7.29 on macOS, through its REST API only**:
both plugins loaded, `arena_presets.py harvest` read their controls (17 on the
source, 23 on the Over with Arena's Opacity) into `presets/arena-schema.json`,
all twelve presets are listed and each recalls exactly (`check`), and each was
drawn there as a still over a test picture (`shots`, a contact sheet). None
was watched moving, looked at in Arena's own window or used in a show.

Assumed, or not done:

- **In Resolume on macOS, only driven through REST** (above). The repeat
  guard, the follower fix, the alpha and `HostGLState` are proven by the
  harness against what Resolume does, not watched in Arena. Unknown there:
  the clock unit as conway's vote meets it, the FFT bins, whether events
  arrive as 1 then 0.
- **v0.1.1 on Windows: Arena 7.27.1 on win-lab (Mesa llvmpipe) loaded both plugins with every control as declared and listed and recalled all 12 presets exactly; the gate passed 15 checks and failed none (2 skipped).**
- **Windows, in Resolume Arena 7.27.1, v0.1.0** (win-lab, Mesa llvmpipe, no GPU, no sound
  device, 2026-10-04): MSVC compiled it first time (ci.yml on the first push, then
  release.yml), and the DLLs release.yml built from the registered tree (b8c3ffb,
  the commit v0.1.0 tags) load from Extra Effects, register as `SW Conway` / `LF01`
  / source and `SW Conway Over` / `LF02` / effect, all 24 + 30 host controls match
  the declaration (`plugin-bench/arena/expect/conway.json`, seeded by
  `seed_expect.py` and annotated: probe values for the two integers, `requires:
  audio` on the three audio rows), both render, Arena's log stays clean and Arena
  survives: 15 of 15 checks, audio skipped, ONE run. Live on the source: all 14
  valued controls. Live on the Over: Speed, Feed, Cell Size, Clip Colour,
  Backdrop, Mix, Opacity; the other 13 INCONCLUSIVE, none dead -- the field changes
  every generation, so the single-grab noise floor is 44 levels (25 on the
  source), copperlist's and radar's class, the gate's blind spot.
- **Occlusion queries in Resolume**: exact by the spec and on both renderers
  here; how many frames late the results arrive inside Resolume is unknown
  (Auto Reseed only lags by them).
- **The literature** was checked against Wikipedia for this build (the
  LifeWiki refused the fetch), and reproduced by the harness's own stepper.
- **The palettes** are chosen by eye; the age and trail laws are a look, not a
  measurement of anything.
- **The bench** was taken while other builds may have shared the machine.

## Arena-native presets (v0.1.1)

Twelve presets in Resolume's own preset menu, written by the fleet kit
(`~/Projects/infrastructure/stoatworks-backend/resolume-presets/`). SW Conway
(`presets/arena/Sources/SW Conway/`): Gosper Gun, Brian's Brain, Maze Bloom,
Day and Night, Star Wars Streaks, Glider Fleet. SW Conway Over
(`presets/arena/Video Effects/SW Conway Over/`, all Pattern *Clip*): Living
Mosaic, Brian's Brain, Clip Stencil, Ghost Trails, Star Wars Burn, Spectrum
Bloom. Each sets Rule, Edges, Speed, Smooth, Pattern, Density, Auto Reseed,
Noise, Cell Size, Gap, Palette, Age Span and Trail; the Over's also Feed,
Clip Colour and Backdrop. One ledger, keyed `LF01`, for both plugins
(`arena_presets_embed(conway_core … LF01)`): `conway_core` is linked into both
bundles, so either one carries and installs all twelve.

- **There is no Preset control, so every preset is Arena-only and
  `presets/arena.json` is written by hand.** Edit it, then run
  `python3 ~/Projects/infrastructure/stoatworks-backend/resolume-presets/arena_presets.py build <worktree>`,
  which writes `presets/arena/**.xml`. `cmake/ArenaPresets.cmake` compiles that
  in, so commit both: the build needs nothing but CMake. verify.sh's "Arena
  presets" step runs the kit's `build . --check` and fails if the XML is
  stale; it is skipped loudly when the kit is missing (`ARENA_PRESETS_KIT`
  overrides the path).
- **Values are host 0..1, in real units by the `Controls.cpp` mappings**:
  Speed 0.4337 / 0.4924 / 0.534 / 0.5927 = 10 / 15 / 20 / 30 generations a
  second; Cell Size 0.6943 / 0.5899 / 0.4937 / 0.4254 = 58 / 90 / 135 / 180
  rows; Trail 0.2314 / 0.2991 / 0.4147 / 0.5 / 0.6157 / 0.6834 = 2 / 3 / 6 / 10
  / 20 / 30 generations (0 is off); Age Span 0.4337 / 0.534 / 0.6667 / 0.767 =
  20 / 40 / 100 / 200 generations. Gap and Feed are the slider (Gap is half a
  cell at 1, Feed is squared). Choices are written by option NAME ("Day &
  Night", "Gosper Gun", "Clip"), looked up in `presets/arena-schema.json`,
  never by position.
- **"Day and Night" is a file name**: it sets Rule "Day & Night"; an ampersand
  can't go in Arena's preset file name. Arena drops commas from a listed name
  too, and the kit's `build` refuses one.
- **Gosper Gun uses Dead edges and Auto Reseed off**: on the torus its gliders
  wrap round and wreck the gun (the filming trap above, here at 58 rows and
  20 generations a second), and with Auto Reseed off it runs on.
- **Recall semantics are the plugin's**: a changed Pattern reseeds; a changed
  Rule alone carries the field on under the new rule (so a preset that keeps
  the Pattern, every Over preset from the Over's default, doesn't reseed);
  Density acts only on Soup and Gliders (and on audio patches).
- **`keep` (no preset touches them):** Seed (which soup), Audio (the FFT
  source picker), Audio Steps and Audio Seeds (they act only once Audio is
  routed); the Over also Threshold (per clip, as the README says), Mix and
  Arena's Opacity. Step and Reseed are momentary events, never carried; nor
  is the About block.
- **Against a running Arena:** `arena_presets.py harvest <worktree>` re-reads
  the control list into `presets/arena-schema.json` (redo it when a control
  changes); `check` and `shots` need Arena restarted on the new build,
  because it reads the preset folder once, at startup.
- **The install:** the constructor calls `installBundled` once per process,
  only inside Arena or Avenue. It replaces only a preset it wrote and the user
  hasn't edited, and never deletes one, so a renamed or dropped preset stays
  on users' disks: keep the names stable. `STOATWORKS_ARENA_PRESETS=off` stops
  it. `source/ArenaPresets.{h,cpp}` and `cmake/ArenaPresets.cmake` are vendored
  by the kit's `sync.sh`: fix the master, never here.
- In Arena 7.29 on macOS all twelve were listed, recalled exactly and drawn as
  stills, never watched moving.

## Open design questions

- Should Auto Reseed also have a time limit (reseed after N seconds whatever
  the count)? A large Noise-free field can take minutes to settle; with Noise
  it never does.
- A **BPM-locked** clock (generations per beat from Resolume's transport) would
  suit a set better than generations per second; Audio Steps covers the beat
  from the FFT instead.
- Hexagonal and larger-than-Moore neighbourhoods (Larger than Life) would be
  new pieces in the step pass, not new rules.
- An Over mode where Life MASKS the clip (cells as windows) is reachable now
  with Clip Colour 1, Backdrop 0; it may deserve its own switch.
