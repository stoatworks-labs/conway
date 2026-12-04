# Conway user guide

Conway is Conway's Game of Life for [Resolume](https://resolume.com) Arena and Avenue, as two
FFGL plugins in one download: **SW Conway**, a source that plays Life (and twelve of its
relatives) from a random soup or a famous pattern, and **SW Conway Over**, an effect whose clip
seeds the field and keeps feeding it.

None of it is a picture drawn to look like Life. A grid of cells runs the rule, one generation at
a time, and everything you'd recognise falls out of it: gliders crawling across the frame,
blinkers and pulsars, a gun firing gliders, a soup boiling and then settling into still shapes.

![The Game of Life after ten seconds: a soup burning down to ash, white newborn cells at the active edges, green still lifes and blinkers, dim trails where cells just died](hero.png)

*SW Conway at its defaults after ten seconds (generation 149), rendered by the offline harness
rather than captured from Resolume: a 35% soup burning down, newborn cells white, cells that
have lived forty generations green, the just-dead trailing.*

> **Before you rely on this:** this is **v0.1.1**, and still early days. The automaton is
> measured rather than asserted, by a harness that drives the plugin classes themselves headless, at
> two rasters and on a software renderer. It asks the plugin for the published facts of Life
> and gets them: the R-pentomino has 116 cells at generation 1103 (118 at 1102), Diehard is gone
> at 130, Gosper's gun adds a glider every 30 generations, the oscillators come back at periods
> 2, 3 and 15 and not before, the glider moves one cell diagonally every four generations and
> the lightweight spaceship two cells across. All thirteen rules match an independent stepper
> cell for cell for 64 generations, on a torus and with dead edges, every cell's age included;
> Day & Night and Anneal are symmetric under swapping live and dead, as published. Every pixel
> is the live area it covers, to within float rounding. Each frame steps the field once however
> many times Resolume draws it. Seventeen models that are wrong on purpose each fail their check,
> nine one-character mutations of the shipped shaders and C++ are caught, and all 41
> parameters over both plugins are shown to change the picture.
> On macOS, Resolume has only driven v0.1.1 through Arena's REST API: Arena 7.29 loaded both
> plugins and read their controls, and the twelve presets are listed, each recalls exactly, and
> each was drawn there as a still over a test picture. Neither plugin has been used in a show or
> looked at in Arena's own window. The fleet's own test host, `oxbow`, has run each for 120
> frames.
> On Windows both plugins of v0.1.0 have been loaded: a build of that source loads, registers and renders
> in Resolume Arena 7.27.1 on software rendering (win-lab, Mesa llvmpipe, no GPU, no sound
> device), with every control matching what the plugins declare (24 and 30 host controls) and
> Arena's log clean, in the fleet's Arena gate: 15 of 15 checks, with the audio rows skipped.
> Because the field changes every generation, no two grabs of the picture are alike, so the gate
> could only confirm some controls one at a time: all 14 of the source's valued controls and 7 of
> the effect's, with the rest inconclusive (none dead). The harness's own sweep (every one of the
> 41 parameters moves the picture) covers the rest. Software rendering tells you nothing about a
> GPU or about speed. v0.1.1 on Windows: Arena 7.27.1 on win-lab (Mesa llvmpipe) loaded both plugins with every control as declared and listed and recalled all 12 presets exactly; the gate passed 15 checks and failed none (2 skipped).
> Try it on a spare layer before you put it in a show.
>
> This codebase was created with AI assistance, directed and reviewed by a human author.

---

## Installing

Every download has both plugins in it: **SW Conway** (a source) and **SW Conway Over** (an
effect). Drop them into Resolume's effects folder and restart Resolume:

```
macOS    ~/Documents/Resolume Arena/Extra Effects/
Windows  %USERPROFILE%\Documents\Resolume Arena\Extra Effects\
```

Avenue uses the same layout under its own folder name. SW Conway shows up among the sources and
SW Conway Over in the effects browser.

The macOS download is a universal build (Apple silicon and Intel), as a `.dmg` or a `.zip`. It's
Developer ID-signed and notarised by the release pipeline after publication, so the bundles just
load. If macOS refuses a download, it's from before the signing, so download it again. The
Windows download is an x64 installer or a `.zip`. It isn't code-signed, so the installer trips
SmartScreen once: **More info** → **Run anyway**.

---

## One rule, and everything falls out of it

The field is a grid of cells, each alive or dead. Every generation, every cell looks at its eight
neighbours at once, and Conway's rule decides what it becomes:

- a **dead** cell with exactly **three** live neighbours is **born**;
- a **live** cell with **two or three** live neighbours **survives**;
- every other cell **dies**, or stays dead.

That's it. The rule is the same for every cell and every generation, and nobody draws the
shapes. They're just what the rule does:

| what you see | why |
| --- | --- |
| **gliders** crawling diagonally | a five-cell shape that rebuilds itself one cell over every four generations |
| **spaceships** running across | the lightweight spaceship rebuilds itself two cells over every four: twice a glider's speed |
| **blinkers, toads, beacons** | oscillators of period 2: three-in-a-row turning on its side and back |
| **pulsars, pentadecathlons** | oscillators of period 3 and 15 |
| **a gun** firing gliders | Bill Gosper's 1970 gun makes a new glider every 30 generations, for ever |
| **a methuselah** boiling | five cells (the R-pentomino) take 1103 generations to settle; seven (the acorn) 5206 |
| **ash** | a random soup burns down to still shapes (blocks, beehives, boats), blinkers, and gliders wandering until they hit something |

The look is the state. A cell's **colour is its age**, from newborn to elder, so the still
shapes (old) and the boiling front (young) read apart at a glance, and a cell that's just died
glows for a few generations before it's gone.

---

## Start here

1. Put **SW Conway** in a clip slot and trigger it. A random soup appears and starts to burn
   down: white where it's busy, green where it's settled.
2. Change **Rule**. The same field continues under a different rule: *Day & Night* grows blobs,
   *Seeds* explodes, *Maze* builds corridors, *Brian's Brain* sparks.
3. Pick **Pattern** *Gosper Gun* and turn **Cell Size** up: at the default 135 rows the gun is a
   speck. It fires a glider every 30 generations; on the wrapping field they come round again
   and eventually hit it, sooner the bigger the cells and the higher the Speed.
4. Turn **Speed** down to watch one generation at a time, or to 0 and press **Step**.
5. Leave it. When the soup has settled into ash, **Auto Reseed** starts a new one.
6. For your own footage: put **SW Conway Over** on a clip. Its bright parts are the seed, and
   **Feed** keeps breeding cells there, so Life spills out of the picture's highlights.

---

## The Automaton group

Resolume shows every slider as 0 to 1; the ranges below are what the ends of each slider mean.

**Rule** (default *Conway*). Which rule the cells obey. Changing it doesn't reseed: the field
carries on under the new rule, which at first looks like the old rule's leftovers. Press
**Reseed** to see the new rule from a soup.

| rule | notation | what it does |
| --- | --- | --- |
| *Conway* | B3/S23 | the Game of Life |
| *HighLife* | B36/S23 | Life plus a birth at six: a pattern that copies itself (Nathan Thompson, 1994) |
| *Day & Night* | B3678/S34678 | blobs of live and dead that behave the same way round (Nathan Thompson, 1997) |
| *Seeds* | B2/S | no cell ever survives: every pattern explodes |
| *Life without Death* | B3/S012345678 | nothing ever dies: growth and ladders |
| *Maze* | B3/S12345 | corridors |
| *Replicator* | B1357/S1357 | every pattern becomes copies of itself (Edward Fredkin) |
| *Diamoeba* | B35678/S5678 | diamond-shaped amoebas |
| *2x2* | B36/S125 | patterns of 2x2 blocks stay blocks |
| *Morley* | B368/S245 | slow, high-period spaceships |
| *Anneal* | B4678/S35678 | blobs that melt and smooth their edges |
| *Brian's Brain* | B2/S/C3 | every cell fires once, then is *dying* for a generation and cannot be born (Brian Silverman) |
| *Star Wars* | B2/S345/C4 | like Brian's Brain with two dying generations |

**B** lists the neighbour counts at which a dead cell is born, **S** those at which a live one
survives, and a **C** marks a *Generations* rule, whose cells spend C − 2 generations dying,
counting as nobody's neighbour and unable to be reborn.

**Edges** (*Torus*, *Dead*; default *Torus*). On the torus the field wraps: a glider leaving on
the right comes back on the left, and the top joins the bottom. With dead edges, everything past
the edge is dead, and gliders crash into it.

## The Time group

**Speed** (0; 0.5 to 500 generations a second, default 15). At 0 the field stands still and only
Step and Audio Steps advance it. A frame runs at most 32 generations, so at very high speeds on
a slow frame rate it runs slower than set rather than jumping.

Resolume draws each frame more than once, for its output, its preview and its thumbnails, at the
same moment. From v0.1.1 only the first draw of a frame moves the field; the others show the same
generation. Before, every draw counted, so the field ran up to about 1.8 times Speed, and the
output, the preview and the thumbnails showed different generations.

**Smooth** (0 to 1, default 0.35). A crossfade from the last generation into this one, as a
share of a generation's period. At 0 every generation is a hard cut; at 1 cells fade in and out
over the whole period, which reads well at low Speed.

**Step** (a button). One generation, by hand.

## The Seeding group

**Pattern** (default *Soup* in the source, *Clip* in the Over). What the field starts from, and
what Reseed lays down. *Soup* is random cells at Density over the whole field. *R-pentomino*,
*Acorn*, *Diehard* and *Gosper Gun* are single famous patterns in the middle: the R-pentomino
boils for 1103 generations, the acorn for 5206, Diehard vanishes completely at 130, and the gun
fires for ever. *Gliders* is a fleet: each 16 × 16 block of cells holds a glider with
probability Density, heading in one of the four diagonal directions. *Clip* (the Over only) is
the clip's bright cells. Choosing a pattern reseeds at once.

**Density** (0 to 1, default 0.35). The soup's fill, and the glider fleet's, and the audio
patches'.

**Seed** (0 to 9999, default 1). Which soup. The same Seed always gives the same first soup.

**Reseed** (a button). The next soup in the Seed's sequence (or the pattern again, or the clip
as it is now).

**Auto Reseed** (on by default). The plugin counts every generation's live cells exactly. When
the count has repeated exactly, with a period of 30 generations or less, for 120 generations,
the field has settled into ash and wandering gliders, and it reseeds. An empty field reseeds
once it has been empty for 8 generations. A large field can take minutes to settle. With
**Noise** above 0 the count never repeats exactly, so Auto Reseed never fires: Noise is the
other way to keep a field alive.

**Noise** (0; one in a million to one in a hundred per cell per generation, default 0).
Spontaneous births anywhere, outside the rule. A little keeps ash from ever going still.

The Over only:

**Threshold** (0 to 1, default 0.5). How bright a part of the clip must be to count as alive.
The clip's **brightest channel** is used, not its luma, so a saturated blue counts as well as a
white; the clip's alpha multiplies it. Each cell asks the one pixel under its centre. Resolume
hands an effect its clip with the alpha already multiplied in, and before v0.1.1 the plugin
multiplied by it again, so half-transparent parts of a keyed clip seeded far too weakly: white at
50% alpha seeded nothing at Threshold 0.4. Now the alpha counts once. Opaque clips seed as they
always did.

**Feed** (0 to 1, default 0.3). Every generation, each cell under a bright part of the clip is
reborn with this chance (squared, so the low end of the slider has room: 0.3 is a 9% chance).
At 0 the clip seeds the field and the rule takes it from there; at 1 every bright cell is alive
every generation and Life grows out from the edges of the bright shapes.

## The Audio group

**Audio** (Resolume's FFT input). **Audio Steps** (0 to 8 generations, default 0): each onset in
the sound advances the field that many generations, so with Speed at 0 the field moves only on
the beat. **Audio Seeds** (0 to 1, default 0): each onset drops a disc of soup somewhere new, up
to half the field's height across, at Density. The first frame after a clip trigger
fires nothing, even if the music is already loud.

From v0.1.1 both follow the beat. Before, Resolume's extra draws of a frame (for the preview and
the thumbnails) passed no time, and on a draw with no time in it the onset detector forgot the
music, so the next small rise fired an onset: onsets came nearly four times as often as they
should. Now no time passing means nothing moves.

## The Look group

**Cell Size** (default 135 rows: 8 pixels at 1080p). From a cell a pixel tall at 1080p (1080
rows) to sixteen rows. The columns follow the output's shape. The grid doesn't depend on the
output's size, so the field looks the same at any resolution, and a cell that's a fraction of
a pixel wide is drawn evenly, never as alternating 7- and 8-pixel columns. Changing Cell Size
keeps the cells: the field is cropped or extended around its middle, not reseeded.

**Gap** (0 to half a cell, default 0.12). Dark space round each lit cell.

**Palette** (*Phosphor*, *Heat*, *Ice*, *Mono*, *Spectrum*; default *Phosphor*). The colours
from newborn to elder and of the trail. *Spectrum* turns the hue with age, so oscillating and
growing regions come out as rainbow bands.

**Age Span** (1 to 1000 generations, default 40). How many generations a cell takes to go from
the newborn colour to the elder one (with Spectrum, one turn of the hue wheel).

**Trail** (off; 0.5 to 200 generations, default 3). How long a cell that's just died keeps
glowing: its brightness falls by e every Trail generations.

The Over only:

**Clip Colour** (0 to 1, default 0). The cells take the clip's colour under them. At 1, with
Backdrop 0, the live cells are windows onto the clip.

**Backdrop** (0 to 1, default 0.35). How much of the clip shows behind the cells.

**Mix** (0 to 1, default 1). The whole effect against the clip. At 1 the output is opaque
whatever the clip's alpha; at 0 the clip is returned exactly, alpha and all.

---

## SW Conway Over: your clip is the seed

The clip decides which cells are alive. When the field is seeded (on load, on Reseed, when
Auto Reseed fires), each cell looks at the pixel under its centre and is alive if that pixel is
brighter than Threshold. From then on the rule runs, and **Feed** keeps the clip in the picture:
every generation, cells under its bright parts are reborn at random. So bright shapes stay
crowded with newborn cells, and Life spreads out from their edges into the dark.

Point it at something with bright shapes against a dark ground: Resolume's Trinity (rings),
BattleWeapon Tank, OrganicMotions and Galactucity all read well. A clip that's bright almost
everywhere (IntoTheGlow) fills the field: raise Threshold. A dim grey clip (Beat 003) seeds
almost nothing at the default: lower Threshold to 0.25.

---

## The source is transparent where nothing lives

SW Conway's dead cells are transparent, so the field layers over whatever is below it in the
composition. Use it on Add or Screen for a glow, or Alpha to lay the cells over a picture.

From v0.1.1 it writes straight alpha, which is how Resolume reads a source: a cell's soft edge,
the rim of a gap, a Smooth crossfade and a fading trail keep their cell's own colour and fade
only in their transparency. Before, the alpha was applied twice, so all of those came out with
dark fringes over the layers below.

---

## Presets in Resolume's preset menu

From v0.1.1, Resolume's own preset menu, the dropdown at the top of the panel, has twelve
presets: six for SW Conway and six for SW Conway Over. Neither plugin has a Preset control of
its own, so all twelve are Arena-only. Each sets **Rule**, **Edges**, **Speed**, **Smooth**,
**Pattern**, **Density**, **Auto Reseed**, **Noise**, **Cell Size**, **Gap**, **Palette**,
**Age Span** and **Trail**; the Over's also set **Feed**, **Clip Colour** and **Backdrop**. All
but Gosper Gun run on the torus with Auto Reseed on, none adds Noise, and Gap is 0.1 to 0.24
(the default is 0.12).

For SW Conway:

- **Gosper Gun**: Conway's rule and Gosper's gun, 58 rows at 20 generations a second, Phosphor,
  Gap 0.24, a six-generation trail. Edges are *Dead*, so the gliders fly off the edge rather
  than wrap round and wreck the gun, and Auto Reseed is off, so it runs on.
- **Brian's Brain**: the Brian's Brain rule on a soup, 180 rows at 20 generations a second, Ice,
  a ten-generation trail.
- **Maze Bloom**: *Maze* grown from the R-pentomino, 180 rows at 30 generations a second, Smooth
  0.2, Heat over an Age Span of 200 generations, a two-generation trail: corridors spreading out
  from the middle.
- **Day and Night**: the *Day & Night* rule (an ampersand can't go in the name of Arena's preset
  file) on a 50% soup, 135 rows at 20 generations a second, Spectrum over 100 generations, Gap
  0.24.
- **Star Wars Streaks**: *Star Wars* on a soup, 180 rows at 20 generations a second, Heat over
  20 generations, a ten-generation trail.
- **Glider Fleet**: Conway with Pattern *Gliders* (a glider in about a third of the blocks),
  180 rows at 20 generations a second, Smooth 0.5, a twenty-generation trail: gliders crossing
  the torus until they hit something.

For SW Conway Over, all six seeded from the clip (Pattern *Clip*):

- **Living Mosaic**: Conway, 90 rows at 15 generations a second, Feed 0.6 (a 36% chance), Clip
  Colour 1, no Backdrop and no trail: the live cells are windows onto the clip, kept crowded
  where it's bright.
- **Brian's Brain**: Brian's Brain, 180 rows at 20 a second, Feed 0.5, Ice, a ten-generation
  trail, the clip at 0.6 behind.
- **Clip Stencil**: *Day & Night* with Feed 1, so every bright cell is alive every generation;
  Mono, 180 rows, a two-generation trail, no Backdrop.
- **Ghost Trails**: Conway, 135 rows at 15 a second, Smooth 0.6 and a thirty-generation trail,
  Feed 0.3, the clip at 0.2 behind.
- **Star Wars Burn**: *Star Wars*, 180 rows at 20 a second, Feed 0.4, Heat over 20
  generations, a ten-generation trail, the clip at 0.5 behind.
- **Spectrum Bloom**: *Life without Death* (nothing ever dies), 180 rows at 10 a second, Feed
  0.1, Spectrum over 100 generations, the clip at 0.35 behind.

`presets/arena.json`, in the source, has the exact names and values; the groups above say what
each value does.

A preset whose **Pattern** differs from the one you're on reseeds the field at once. One that
only changes the **Rule** carries the field on under the new rule, as changing Rule by hand
does, and at first it looks like the old rule's leftovers: press **Reseed** to see it from a
fresh start. All six of the Over's presets use *Clip*, the Over's default, so on the Over that's
the usual case. **Density** only matters for *Soup* and *Gliders*.

There's nothing to install. The first time Arena or Avenue loads either plugin, it writes all
twelve into `Documents/Resolume Arena/Presets/Sources/SW Conway/` and
`Documents/Resolume Arena/Presets/Video Effects/SW Conway Over/` (Avenue's own folders in
Avenue) before Resolume reads them, so they're there on the first launch. Loaded anywhere but
Resolume, it writes nothing. They leave **Seed** (which soup), **Audio** (the FFT source),
**Audio Steps** and **Audio Seeds** (which act only once audio is routed) alone; the Over's also
leave **Threshold** (tune it for each clip: see *SW Conway Over: your clip is the seed*), **Mix**
and Arena's own Opacity. **Step** and **Reseed** are buttons and never in a preset. Conway only
replaces a preset it wrote and you haven't changed: edit one and yours stays, delete one and it
stays gone. Delete the whole `SW Conway` or `SW Conway Over` folder to get that plugin's back,
or set the environment variable `STOATWORKS_ARENA_PRESETS=off` to stop it writing anything.

---

## How it works

- **The state** is an integer texture, one texel per cell, holding the cell's age (generations
  alive) and, once it dies, the generations since. Every generation is one pass that reads the
  eight neighbours and writes the next state, in integer arithmetic only, so the automaton is
  identical on every graphics card.
- **The rules** are written once, in the notation above, and parsed into the masks the pass
  uses.
- **Time** is Resolume's clock in double precision (it runs to hundreds of millions of
  milliseconds, where a single-precision float can't resolve a frame). Speed times the elapsed
  time is owed; whole generations run and the fraction carries, so the count is exact at any
  frame rate. A second draw of the same moment owes nothing and redraws what the first drew.
- **The population** of every generation is counted on the graphics card by an occlusion query
  over the live cells, exactly, and read back when it's ready, which drives Auto Reseed.
- **The picture** averages the grid over each pixel's footprint, weighting every cell by the
  exact area it covers.

---

## Performance

At the defaults, on an Apple M4 Max shared with other builds, v0.1.1's median frame is **0.36 ms
at 720p, 0.37 at 1080p and 0.45 at 4K** for SW Conway, and **0.23, 0.27 and 0.69 ms** for SW
Conway Over; with Cell Size at its smallest (1080 rows, two million cells) 0.18, 0.22 and 0.45 ms.
That's 1–4% of a 60 fps frame.

---

## If it looks wrong

**The field went still and nothing happens.** It's settled; Auto Reseed waits until the count
has repeated for 120 generations. Press Reseed, or turn on a little Noise.

**Auto Reseed never fires.** Noise is above 0, or the field is still busy somewhere. A large
field can take minutes to burn down.

**The Over shows almost no cells.** The clip is dimmer than Threshold: lower it, or raise Feed.

**The Over is a solid mass.** The clip is bright almost everywhere: raise Threshold, or lower
Feed.

**Cells look smeared between generations.** That's Smooth: set it to 0 for hard cuts.

**Changing Rule did nothing.** The field carries on under the new rule from where it was; some
rules change ash slowly. Press Reseed to start the new rule from a soup. The same goes for a
preset that keeps your Pattern.

**The field runs fast, or the preview and the output show different generations.** From v0.1.1
they shouldn't. Resolume draws the same frame again for the preview, the output and a thumbnail,
and each of those used to step the field. If you still see it, it's a bug worth reporting, with
the host and version.

**Dark fringes round the cells over another layer.** From v0.1.1 there shouldn't be: SW Conway
now writes straight alpha, which is what Resolume expects of a source. If you still see them,
it's a bug worth reporting.

**Neither plugin is in the browser.** Check the folder under Installing, and that Resolume was
restarted.

**It does nothing at all.** That's what a shader that won't compile looks like, and the actual
error is in the log:

```
macOS    ~/Library/Logs/conway/conway.YYYY-MM-DD.log
Windows  %LOCALAPPDATA%\conway\logs\conway.YYYY-MM-DD.log
```

It records the GL vendor, renderer and version at load, and which shader failed if one did. From
v0.1.1 an apostrophe in your home folder's name no longer stops the log being written (its folder
used to be made through a shell command, which a quote broke).

From v0.1.1 both plugins also give Resolume's drawing state back exactly as they found it when
they load, on every draw and when they unload, and set their own state while they work, so
whatever Resolume leaves bound can't change their picture. Before, only the draw was covered.

---

## Known limits

- **Auto Reseed is a heuristic.** It looks for a population that repeats exactly, with a period
  of 30 or less, for 120 generations. Ash, oscillators and gliders on a torus all do; a field
  with Noise never does.
- **Counts arrive a frame or two late** in a host, so a reseed lands a generation or so after the
  field settled.
- **At 500 generations a second below 16 frames a second**, the field runs slower than Speed: a
  frame runs at most 32 generations.
- **Threshold is one number for the whole clip**, read from one pixel per cell: a clip with a
  wide range of brightness may want it moved.
- **The colours are chosen by eye** (mine); the age and trail are a look, not a measurement of anything.
- **The literature was checked against Wikipedia** for this release (the LifeWiki, where the
  patterns are published, refuses automated reads), and every number is reproduced by the
  harness's own stepper before the plugin is asked for it.
- **In Resolume, only driven through Arena's REST API.** On macOS, Arena 7.29 loaded both plugins
  of v0.1.1 and read their controls, and the twelve presets are listed, recalled exactly and
  drawn as stills over a test picture; nobody has watched them moving in Arena's window or used
  them in a show. The v0.1.1 fixes are proven by the harness, not in Resolume. Everything numeric
  was compiled, rendered and measured offline against the plugin classes themselves in a headless
  GL context, plus an `oxbow` load. No real audio has reached it in a host: the audio controls
  were checked with a synthetic spectrum only. v0.1.1 on Windows: Arena 7.27.1 on win-lab (Mesa llvmpipe) loaded both plugins with every control as declared and listed and recalled all 12 presets exactly; the gate passed 15 checks and failed none (2 skipped).
- **Never seen on camera footage**, only on Resolume's bundled CG loops and the harness's card.
- **Only ever run on an Apple M4 Max**, although the macOS build contains an Intel slice. On
  Windows, see the note at the top of this guide.
- **No Preset control**: the twelve presets are only in Resolume's own menu. No OpenFX version.
- **There's a browser demo** at [conway-demo.stoatworks-labs.com](https://conway-demo.stoatworks-labs.com/).
  It's a port to a web page rather than the plugin: the shaders run unedited in WebGL2, and the
  generation clock, the buttons, the rules, the patterns, the grid and the settle law are
  rewritten in JavaScript. WebGL2 has no exact occlusion count, so the page reads its count
  pass back to find the population. It has no audio, so the audio controls are left off, and the
  page lists what else it doesn't reproduce.

---

## About

The last group, **About**, has the plugins' name, version, licence and maker, and buttons that
open this user guide ([stoatworks-labs.com/software/conway/guide/](https://stoatworks-labs.com/software/conway/guide/)),
the project page, the source on GitHub and the support page in your browser.
