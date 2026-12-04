# conway

> **AI-assisted project.** This codebase was created with [Claude](https://claude.com/claude-code)
> (Anthropic), directed and reviewed by a human author. In Resolume on macOS it's only been
> driven through Arena's REST API: v0.1.1 loads in Arena 7.29, which read both plugins' controls,
> and its twelve presets are listed, recalled exactly and drawn there as stills over a test
> picture. It hasn't been used in a show or looked at in Arena's own window. On macOS it's also
> loaded by [oxbow](https://github.com/stoatworks-labs/oxbow), a proper FFGL host that isn't
> Resolume. On Windows v0.1.0's plugins pass the fleet's Arena gate in Resolume Arena 7.27.1 on
> software rendering; v0.1.1 on Windows: Arena 7.27.1 on win-lab (Mesa llvmpipe) loaded both plugins with every control as declared and listed and recalled all 12 presets exactly; the gate passed 15 checks and failed none (2 skipped). Everything else is measured by an
> offline harness that drives the plugin classes themselves in a headless GL context, on this
> Mac's GPU at two rasters and again on Apple's software renderer. It asks the plugin for the
> published facts of Life and gets them, and every wrong model and one-character mutant I've
> thrown at the checks gets caught. The full rundown is under [Status](#status).

Conway's Game of Life for Resolume Arena and Avenue, as two FFGL plugins: **SW
Conway**, a source that plays Life (and twelve of its relatives) from a soup or a
famous pattern, and **SW Conway Over**, an effect whose clip seeds the field and
keeps feeding it. Route some audio to it and Life steps on the beat.

![The Game of Life after ten seconds: a soup burning down to ash, white newborn cells at the active edges, green still lifes and blinkers, dim trails where cells just died](docs/hero.png)

<sub>The source's defaults after ten seconds (generation 149): a 35% soup burning
down, newborn cells white, cells that have lived forty generations green, the
just-dead trailing. Rendered by the plugin's offline harness (`cwtest`) rather than
captured from Resolume.</sub>

<!-- downloads:start -->

## Download

**[v0.1.0](https://github.com/stoatworks-labs/conway/releases/tag/v0.1.0)** — prebuilt for macOS and Windows. Pick your platform:

<details>
<summary><b>macOS</b> — Universal (Apple Silicon + Intel)</summary>

| Build | Download | Size |
| --- | --- | --- |
| Universal (Apple Silicon + Intel) · .dmg disk image | [`conway-0.1.0-macos-universal.dmg`](https://github.com/stoatworks-labs/conway/releases/download/v0.1.0/conway-0.1.0-macos-universal.dmg) | 462 KB |
| Universal (Apple Silicon + Intel) · .zip archive | [`conway-macos-universal.zip`](https://github.com/stoatworks-labs/conway/releases/latest/download/conway-macos-universal.zip) | 408 KB |

</details>

<details>
<summary><b>Windows</b> — x64</summary>

| Build | Download | Size |
| --- | --- | --- |
| x64 · .exe installer | [`conway-0.1.0-windows-x86_64-setup.exe`](https://github.com/stoatworks-labs/conway/releases/download/v0.1.0/conway-0.1.0-windows-x86_64-setup.exe) | 239 KB |
| x64 · .zip archive | [`conway-windows-x86_64.zip`](https://github.com/stoatworks-labs/conway/releases/latest/download/conway-windows-x86_64.zip) | 245 KB |

</details>

All builds, checksums and release notes: [github.com/stoatworks-labs/conway/releases](https://github.com/stoatworks-labs/conway/releases).

macOS builds are signed and notarised and open normally. The Windows builds are unsigned, so SmartScreen warns once.

<!-- downloads:end -->

## Video

[![Conway: the Game of Life, as a source and an effect for Resolume](docs/video-thumb.png)](https://www.youtube.com/watch?v=GOdiQPrVwPA)

## The one idea

**A grid of cells, each alive or dead, all updated at once by one rule that looks
only at the eight neighbours.** Conway's rule is B3/S23: a dead cell with exactly
three live neighbours is born, a live one with two or three survives, and every
other cell dies or stays dead. None of it is a picture drawn to look like Life. The
field is an integer texture, one generation is one pass, and everything you'd recognise
falls out of the rule:

- **gliders** crawl diagonally, one cell every four generations, and **spaceships**
  run at twice that;
- **oscillators** blink at their periods: blinkers and beacons at 2, pulsars at 3,
  the pentadecathlon at 15;
- **Gosper's gun** fires a glider every 30 generations;
- **methuselahs** boil for a thousand generations from five cells (the R-pentomino)
  or seven (the acorn);
- a random **soup settles into ash**: still lifes, blinkers, and gliders wandering
  the torus until they hit something.

The same machinery runs the rest of the family by changing the rule: HighLife's
replicators, Day & Night's blobs, Seeds' explosions, Maze's corridors, Diamoeba's
amoebas, Anneal's slow melting, and two **Generations** rules (Brian's Brain, Star
Wars) whose dying cells take a generation or two to clear before anything can be born
there.

The look is the state. A cell's colour is its **age**, newborn to elder, so still
lifes (old) and the boiling front (young) read apart at a glance, and a cell that's just
died glows for a few generations. The field also **reseeds itself** once it's settled:
the plugin counts every generation's live cells exactly and notices when the count has
been repeating.

In **SW Conway Over** the clip is the seed. Its bright cells are the live ones when the
field is seeded, and **Feed** keeps breeding cells wherever the clip stays bright, so
Life spills out of the picture's highlights and the rule takes it from there.

![The Over effect on the harness's night-street card: Life breeding out of a lit skyline, a ring and a blue sign, the card dimmed behind](docs/over.png)

<sub>SW Conway Over on the harness's test card (a lit skyline, a ring, a saturated blue
sign) after ten seconds. Rendered by `cwtest`.</sub>

## Controls

- **Automaton:** Rule (*Conway*, *HighLife*, *Day & Night*, *Seeds*, *Life without
  Death*, *Maze*, *Replicator*, *Diamoeba*, *2x2*, *Morley*, *Anneal*, *Brian's Brain*,
  *Star Wars*), Edges (*Torus*: the field wraps; *Dead*: nothing past the edge).
- **Time:** Speed (0 pauses; 0.5–500 generations a second), Smooth (a crossfade from
  one generation into the next, as a share of its period), Step (one generation, by
  hand).
- **Seeding:** Pattern (*Soup*, *R-pentomino*, *Acorn*, *Diehard*, *Gosper Gun*,
  *Gliders*; the Over adds *Clip*), Density, Seed, Reseed, Auto Reseed (reseed when the
  field has settled), Noise (spontaneous births); the Over adds Threshold (how bright a
  part of the clip must be to be alive) and Feed (how often a bright cell is reborn,
  every generation).
- **Audio:** Audio (Resolume's FFT buffer), Audio Steps (generations per onset, 0–8:
  Life on the beat), Audio Seeds (a patch of soup per onset).
- **Look:** Cell Size (16 rows to a cell per pixel at 1080p; the field keeps its cells
  when you change it), Gap (dark space round each cell), Palette (*Phosphor*, *Heat*,
  *Ice*, *Mono*, *Spectrum*), Age Span (generations from newborn to elder colour),
  Trail (how long the just-dead glow); the Over adds Clip Colour (cells take the clip's
  colour), Backdrop (the clip behind the cells) and Mix.

The source is transparent where nothing lives, so it layers over the composition below
it. It writes straight alpha, which is how Resolume reads a source.

## Presets in Resolume's preset menu

From v0.1.1, Resolume's own preset menu (the dropdown at the top of the panel) has twelve
presets: six for SW Conway and six for SW Conway Over. Neither plugin has a Preset control of
its own, so all twelve are Arena-only. Each sets Rule, Edges, Speed, Smooth, Pattern, Density,
Auto Reseed, Noise, Cell Size, Gap, Palette, Age Span and Trail; the Over's also set Feed, Clip
Colour and Backdrop. All but Gosper Gun run on the torus with Auto Reseed on, and none adds
Noise.

SW Conway:

- **Gosper Gun**: Conway's rule and Gosper's gun on 58 rows at 20 generations a second,
  Phosphor. Dead edges, so its gliders fly off rather than wrap round and wreck the gun, and
  Auto Reseed off, so it runs on.
- **Brian's Brain**: the Brian's Brain rule on a soup, 180 rows at 20 generations a second, Ice,
  with a ten-generation trail.
- **Maze Bloom**: Maze grown from the R-pentomino, 180 rows at 30 generations a second, Heat over
  an Age Span of 200 generations: corridors spreading out from the middle.
- **Day and Night**: the Day & Night rule on a 50% soup, 135 rows at 20 generations a second,
  Spectrum over 100 generations. (An ampersand can't go in Arena's preset file name.)
- **Star Wars Streaks**: Star Wars on a soup, 180 rows at 20 generations a second, Heat over 20
  generations, a ten-generation trail.
- **Glider Fleet**: Conway on Pattern *Gliders*, 180 rows at 20 generations a second, Smooth 0.5
  and a twenty-generation trail: gliders crossing the torus until they hit something.

SW Conway Over, all six seeded from the clip (Pattern *Clip*):

- **Living Mosaic**: Conway on 90 rows at 15 generations a second, Feed 0.6, Clip Colour 1, no
  Backdrop and no trail: the live cells are windows onto the clip, kept crowded where it's
  bright.
- **Brian's Brain**: Brian's Brain on 180 rows at 20 a second, Feed 0.5, Ice, the clip at 0.6
  behind.
- **Clip Stencil**: Day & Night with Feed 1, so every bright cell is alive every generation;
  Mono on 180 rows, no Backdrop.
- **Ghost Trails**: Conway on 135 rows at 15 a second, Smooth 0.6 and a thirty-generation trail,
  the clip at 0.2 behind.
- **Star Wars Burn**: Star Wars on 180 rows at 20 a second, Feed 0.4, Heat over 20 generations,
  the clip at 0.5 behind.
- **Spectrum Bloom**: Life without Death (nothing ever dies) on 180 rows at 10 a second, Feed
  0.1, Spectrum over 100 generations, the clip at 0.35 behind.

`presets/arena.json` has the exact names and values; the
[user guide](docs/USER-GUIDE.md) says what each control does. A preset whose Pattern differs from
the one you're on reseeds the field at once. One that only changes the Rule carries the field on
under the new rule, as changing Rule by hand does (the Over's default Pattern is *Clip*, as all
six of its presets are), so press Reseed to see it from a fresh start. Density only matters for
Soup and Gliders.

There's nothing to install: the first time Arena or Avenue loads either plugin, it writes all
twelve into `Documents/Resolume Arena/Presets/Sources/SW Conway/` and
`Documents/Resolume Arena/Presets/Video Effects/SW Conway Over/` (Avenue's own folders in
Avenue) before Resolume reads them. Loaded anywhere but Resolume, it writes nothing. No preset
touches Seed (which soup), Audio (the FFT source), Audio Steps or Audio Seeds (they only act
once audio is routed); the Over's also leave Threshold (it depends on the clip), Mix and Arena's
Opacity alone. Step and Reseed are buttons, never in a preset. Conway only replaces a preset it
wrote and you haven't changed: edit one and yours stays, delete one and it stays gone. Delete
the `SW Conway` or `SW Conway Over` folder to get that plugin's back, or set
`STOATWORKS_ARENA_PRESETS=off` to stop it writing anything.

## Status

**v0.1.1, and still early days.** v0.1.0 came out on 4 October 2026. There's a
[user guide](https://stoatworks-labs.com/software/conway/guide/)
([PDF](docs/USER-GUIDE.pdf)), a [project page](https://stoatworks-labs.com/software/conway/)
and a [browser demo](https://conway-demo.stoatworks-labs.com/) (below). v0.1.1 adds the
presets above, and:

- **Each frame steps the field once, and every view agrees.** Resolume draws each frame more
  than once: for the output, the preview and the thumbnails. Conway counted every draw, so the
  field ran up to about 1.8 times Speed, onsets fired nearly four times as often, and the
  output, the preview and the thumbnails showed different generations. Now the extra draws of a
  frame change nothing, and every view shows the same generation.
- **Audio Steps and Audio Seeds follow the beat.** A draw with no time in it snapped every one
  of the onset detector's filters to its target, so the next small rise in the music fired an
  onset. Now no time passing means nothing moves.
- **No dark fringes on SW Conway over other layers.** Cell edges, the gaps, Smooth's
  crossfades and fading trails came out dark over the layers below, because the alpha was
  applied twice: Resolume reads a source as straight alpha, and Conway wrote it premultiplied.
  It now writes straight alpha.
- **SW Conway Over seeds properly from a keyed clip.** Half-transparent parts of a clip seeded
  far too weakly (white at 50% alpha seeded nothing at Threshold 0.4): Resolume hands an effect
  its clip premultiplied, and Conway multiplied by the alpha again. Opaque clips look the same
  as before.
- **Both plugins give Resolume's drawing state back exactly as they found it**, when they load,
  on every draw and when they unload. Before, only the draw was covered.
- **The log works whatever your home folder is called.** Its folder was made through a shell,
  and an apostrophe in the path stopped it.

**macOS, v0.1.1 in Resolume Arena 7.29**: Resolume has only driven it through its REST API.
Arena loaded both plugins and read their controls; every one of the twelve presets is listed
under SW Conway or SW Conway Over and recalls exactly the values `presets/arena.json` asks for,
read back through the API; and each was drawn there as a still over a test picture. Neither
plugin has been used in a show or looked at in Arena's own window, so the fixes above are
proven by the harness, not in Resolume.

On macOS `oxbow probe` also reads the bundles as a host does (`SW Conway` / `LF01` / source,
`SW Conway Over` / `LF02` / effect) and `oxbow selftest` renders 120 frames through each.
There's no OpenFX port. It was built and measured on macOS (Apple Silicon, M4 Max).

### In Resolume Arena, on Windows

v0.1.1 on Windows: Arena 7.27.1 on win-lab (Mesa llvmpipe) loaded both plugins with every control as declared and listed and recalled all 12 presets exactly; the gate passed 15 checks and failed none (2 skipped).

For v0.1.0, on Windows both plugins have been loaded: the DLLs release.yml built from the tagged tree
load, register and render in Resolume Arena 7.27.1 on software rendering (win-lab, Mesa
llvmpipe, no GPU, no sound device), with every control matching what the plugins declare
(24 and 30 host controls, Arena's own Opacity included), Arena's log clean and Arena alive
at the end, in the fleet's Arena gate: 15 of 15 checks, with the audio rows skipped. On
the source, all 14 valued controls were confirmed live one at a time. On the Over, 7 were
(Speed, Feed, Cell Size, Clip Colour, Backdrop, Mix, Opacity) and 13 read inconclusive,
none dead. The field changes every generation, so no two grabs of the picture are alike
and the gate's noise floor is high (44 levels). The harness's own sweep (every one of the
41 parameters moves the picture) covers the rest. Software rendering tells you nothing
about a GPU or about speed.

### What filming the release video found

The video is rendered through `cwtest --pipe` (the source) and `cwtest --over --pipe`
(Resolume's demo clips, resampled to 60 fps). Filming it didn't turn up any defects, but it
did show up a few things worth knowing. At the default 135 rows the Gosper gun and the
R-pentomino are specks (the video uses 58 and 106 rows). Much faster than 25 generations a
second on a 58-row torus, the gun's first glider comes round the torus and hits it within a
few seconds. And a Rule change carries the last rule's field on, so each rule in the video
starts from a fresh soup. The guide says so too.

What's measured, on this Mac, at 1280x720 and 320x180 on the GPU and at 320x180 on
Apple's software renderer (for v0.1.1, `tools/verify.sh` passes against a fresh universal
build, its oxbow step and its Arena presets step included):

| | |
| --- | --- |
| the literature | the harness's own stepper, on an unbounded plane under the shipped rule table's Conway, reproduces every published number first: R-pentomino 118 cells at 1102, 116 from 1103 to 1200; acorn 635 at 5205, 633 from 5206; Diehard 2 at 129, gone at 130; the gun +5 cells every 30 generations for 10 periods |
| the patterns, through the plugin | five still lifes still for 10 generations; blinker, toad, beacon p2, pulsar p3, pentadecathlon p15, each back at its period and not before; the glider translated (1,1) and the LWSS 2 cells after 4 generations, and the glider home on a 24x24 torus at exactly 96; the gun +5 every 30; Diehard gone at 130 on a torus and with dead edges; the R-pentomino 118 at 1102 and 116 at every generation 1103–1200 on a 640x640 torus |
| the family | Day & Night and Anneal: step( not x ) = not step( x ), 0 cells disagree in 20 generations; Life without Death: 0 deaths; Seeds: 0 survivals; Replicator: a 7x7 pattern is 8 copies at ±8 after 8 generations, 0 cells wrong; Brian's Brain: 0 survivals, 0 births straight after a death |
| every rule | 13 rules × torus and dead edges × 64 generations of soup on a 157x93 grid: identical to the harness's stepper, every cell's age and time since death included |
| population | the occlusion query's count equals the state's for every one of 301 generations |
| Auto Reseed | ash with a population period of 30 settles at generation 149 (window 120 + 30 − 1), period 30, exactly; an empty field at 7 (8 empty generations, counting from 0); the R-pentomino boils 1000 generations without settling |
| clock | from a host clock at 499,000,000 ms (a float resolves 32 ms there) every frame's dt is within 6×10⁻¹¹ s, and the generation count is floor( Speed × elapsed ) at every checkpoint; the clock law holds over 36,000 frames at 60, 23.976 and jittered rates |
| coverage | each pixel is the lit area it covers, in its alpha and, from v0.1.1, in its colour as Resolume shows a straight-alpha source over black: worst 2.9×10⁻⁵ at 8-px cells with a gap, 1.7×10⁻⁴ at 7.42-px cells, 0 at half-pixel cells, each inside its bound from float edges (v0.1.0's colour was out by up to 0.25) |
| Over | Reseed from the clip makes exactly the cells whose centres are bright (2393 cells, 0 wrong, a saturated blue counted), not mirrored; Mix 0 returns the clip bit for bit; Feed 1 keeps every bright cell alive |
| resize | a resize of the same shape keeps the field bit-identical; 16:9 → 4:3 → 16:9 keeps the middle cell for cell and empties the margins |
| audio | the first frame after a clip trigger, loud, fires nothing; the next beat does (Audio Steps 2: two generations per onset) |
| repeat draws | from v0.1.1, each instant drawn three times (in Resolume's milliseconds, music driving the onsets) is the instant drawn once: 12 onsets and 83 generations either way over 240 frames, 0 cells and 0 output values different, both plugins, both rasters (v0.1.0: 44 onsets and 147 generations, 3,634,290 of 3,686,400 values different); before the clock's unit is settled a repeat runs 0 generations (v0.1.0: 24); `verify.sh` films 240 frames of each plugin drawn once and three times and gets the same 55,296,000 bytes (v0.1.0: 19,365,046 and 18,525,376 differed) |
| audio follower | from v0.1.1, 600 frames of music with every frame fed twice more with no time passed: 23 onsets, the same 23 as fed once (v0.1.0: 113, and 122 frames fired differently) |
| alpha | from v0.1.1, the source's antialiased rims and fading trails (109,862 and 184,457 pixels at 1280x720) all carry their cell's own colour, straight, and no transparent pixel carries colour (v0.1.0: 336,913 wrong); the Over at Threshold 0.4 seeds 1215 of 1215 cells from white at alpha 0.5 (v0.1.0: 0), 1170 of 1170 from an opaque mid-grey and none from a clear clip, and no output channel exceeds its alpha |
| log | from v0.1.1, the first constructor takes 10–46 µs (bound 1 ms) and leaves the log folder alone; InitGL writes the log under a folder with an apostrophe in its name (v0.1.0 wrote nothing there) |
| GL state | from v0.1.1, a host with its own everything bound (program, vertex array, array and unpack buffers, separate draw and read framebuffers, a texture on each of ten units with unit 5 active, blending with its own equation, a scissor, depth test and culling, odd pixel alignments) gets every item back from InitGL, six draws and DeInitGL, no call fails, and 30 frames drawn on it are a clean host's to the value, both plugins. v0.1.0 lost the vertex array, the array buffer, unit 5's texture and the read framebuffer, failed 36 calls with the unpack buffer bound, and the Over's picture differed everywhere |
| negative controls | **17** deliberately wrong models, **all 17** detected |
| mutants | **9** one-character changes (four GLSL, five C++), **all 9** caught |
| dead controls | **41** parameters over both plugins, all live |
| Arena presets | from v0.1.1, the preset XML compiled into both plugins is what `presets/arena.json` says (the preset kit's `build . --check`) |

The software renderer skips the two 640x640 methuselah runs (they take minutes each
there; `CWTEST_HEAVY=1` runs them) and says so. They repeat the step and count passes that
`--reference` and `--count` already hold bit for bit on it. `--redraw` and `--follower` run on
the GPU only: what they check is the C++ clock's and the onset detector's, whatever draws the
pixels, and `--redraw` takes over a minute on the software renderer.

Render cost (`cwtest --bench`, the median frame, v0.1.1, on a machine shared with other
builds): **SW Conway 0.36 ms at 720p, 0.37 at 1080p, 0.45 at 4K; SW Conway Over 0.23,
0.27 and 0.69 ms**; at Cell Size 0 (1080 rows, two million cells) 0.18, 0.22 and 0.45
ms, which is 1–4% of a 60 fps frame. At 15 generations a second most frames don't run a
generation at all, so the cost is the composite.

What **isn't** verified yet:

- **In Resolume on macOS, only driven through Arena's REST API** (controls read, presets
  listed, recalled and drawn as stills), and on Windows only v0.1.0 on software rendering with
  no sound device (v0.1.1 on Windows: Arena 7.27.1 on win-lab (Mesa llvmpipe) loaded both plugins with every control as declared and listed and recalled all 12 presets exactly; the gate passed 15 checks and failed none (2 skipped)). So the repeat guard, the clock over a
  session, the FFT bins and real audio haven't been tested in a host, only by the harness.
- **Auto Reseed is a heuristic.** It looks for a population that repeats exactly with a
  period of 30 or less for 120 generations. Ash, oscillators and gliders on a torus all
  do; a field with Noise never does, and a large field can take minutes to settle.
- **Counts arrive a frame or two late**, so in Resolume a reseed lands a generation or
  so after the field settled. The harness reads them at once to check the law exactly.
- **Threshold reads the brightest channel × alpha** (the clip arrives premultiplied, so
  from v0.1.1 that's its channel as it comes, alpha counted once), so a dim grey clip
  (Resolume's Beat 003) seeds almost nothing at the default 0.5, and a bright one
  (IntoTheGlow_02) fills the field: lower or raise it for the clip.
- **At 500 generations a second below 16 fps** the automaton runs slower than Speed: a
  frame runs at most 32 generations and drops the rest rather than bursting.
- I picked the colours and palettes by eye.

No OpenFX port yet.

## Browser demo

**<https://conway-demo.stoatworks-labs.com/>** has both plugins, with their own
controls and defaults. The seed, copy, step, count and composite passes are the
plugin's own GLSL, spliced unedited into `demo/shaders.js`
(`demo/tools/check_shaders.py`, run by `tools/verify.sh`, fails on a changed
character). The CPU half (the generation clock, the buttons, the rule table
parsed from its notation, the RLE stamps, the grid and its centred re-grid, the
salts, Smooth's phase, the palettes and the settle law) is a JavaScript port in
`demo/plugin.js` that nothing checks but somebody reading it. I compared it once with
`cwtest` and it agreed cell for cell. WebGL2 has no exact occlusion query, so the
page counts the population by reading the plugin's count pass back. There's no
audio in a browser, so Audio, Audio Steps and Audio Seeds are absent; Step and
Reseed are toggles the page releases; Seed is a dropdown (0–99). The Over runs
on the page's generated clips. It's still a demo, not the plugin, and the page says
what it doesn't reproduce.

## Build

C++17 + GLSL 4.10, CMake, FFGL 2.1 (SDK vendored as a submodule). macOS builds are
universal (arm64 + x86_64); Windows needs GLEW via vcpkg.

    git clone --recursive https://github.com/stoatworks-labs/conway
    cmake -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build
    cmake --install build          # both bundles into Resolume's Extra Effects

## Building and testing

The offline harness renders the plugin classes themselves, headless:

    ./build/cwtest --out /tmp/life.png --frames 600     the source
    ./build/cwtest --over --out /tmp/over.png           the effect, on a night-street card
    ./build/cwtest --literature   the published numbers on an unbounded plane (no GL)
    ./build/cwtest --patterns     the same numbers, asked of the plugin
    ./build/cwtest --rules        the family's symmetries and laws
    ./build/cwtest --reference    every rule, both edges, bit for bit
    ./build/cwtest --count        the query's population is the population
    ./build/cwtest --settle       Auto Reseed when the law says
    ./build/cwtest --clock        Resolume's 499 million ms clock, in double
    ./build/cwtest --coverage     each pixel is the live area it covers
    ./build/cwtest --over-check   the clip's bright cells, not mirrored; Mix 0; Feed 1
    ./build/cwtest --prime        no audio event on the trigger frame
    ./build/cwtest --resize       the field survives a resize
    ./build/cwtest --state        a dirty host's GL state handed back, its picture a clean host's
    ./build/cwtest --redraw       each instant drawn three times is the instant drawn once
    ./build/cwtest --alpha        the source straight, the Over premultiplied in and out
    ./build/cwtest --diag         a quick constructor; the log under a folder with a quote
    ./build/cwtest --settle-law --clock-law --cues --names --follower   (no GL)
    ./build/cwtest --negative     every check above, against a wrong model (17)
    ./build/cwtest --offline      the no-GL subset and its negative controls (what CI runs)
    tools/mutate.sh               one character changed, a check must fail (9)
    python3 tools/sweep.py        no control is silently dead
    ./build/cwtest --bench        720p through 4K, both plugins
    tools/verify.sh               all of it, the software renderer too, in about two and a half minutes

CI runs only `--offline` (which from v0.1.1 includes `--follower`) and glslc. The other checks
new or rewritten in v0.1.1 (`--redraw`, `--alpha`, `--diag`, `--state`), verify.sh's "Repeat
draws" films, its `--set` refusal and its Arena presets step run in `tools/verify.sh` only.
Any render takes `--repeat N` (draw every instant N times, as Resolume does) and `--music`
(a beat with every bin moving between hits). `--set` takes numbers only: an option takes its
index, and a word is refused (exit 2).

The presets in Resolume's menu are written by hand in `presets/arena.json`.
`arena_presets.py build .`, from the fleet's preset kit
(stoatworks-backend/resolume-presets), turns that into the XML under `presets/arena/`, which is
committed and compiled into both plugins, and `tools/verify.sh` checks it is current.

Filming uses the fleet's frame format and cue sheets:

    ./build/cwtest --pipe --frames 1800 --size 1280x720 --script cues.txt \
      | ffmpeg -f rawvideo -pix_fmt rgba -s 1280x720 -r 60 -i - life.mp4
    ffmpeg -i clip.mov -vf fps=60 -f rawvideo -pix_fmt rgba -s 1280x720 - \
      | ./build/cwtest --over --pipe --size 1280x720 \
      | ffmpeg -f rawvideo -pix_fmt rgba -s 1280x720 -r 60 -i - over.mp4

<!-- attributions:start -->
This project is built on other people's work — see [ATTRIBUTIONS.md](ATTRIBUTIONS.md).
<!-- attributions:end -->

## Licence

MIT.

The Game of Life is John Horton Conway's (1970, published by Martin Gardner in
*Scientific American*); the patterns are the Life community's, in their standard RLE.
Nothing is copied from anyone's source.
