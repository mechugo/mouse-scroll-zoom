![Mouse Scroll Zoom: scroll the wheel, the timeline zooms](assets/banner.png)

# Mouse Scroll Zoom

> [!IMPORTANT]
> **This mod is now part of [Timeline Tweaks](https://github.com/mechugo/timeline-tweaks).** One program with everything from here, the smooth timeline, and support for Premiere Pro 2026 and 2027. **[Download Timeline Tweaks](https://github.com/mechugo/timeline-tweaks/releases/latest)**
>
> Version 1.0.0 stays here for reference and will not get updates. To move over, close Premiere Pro, delete the old folder and use the new program.

**Scroll the wheel and the timeline zooms, right where you point.** An unofficial, open-source mod for Adobe Premiere Pro 2027 on Windows.

By default, Premiere Pro needs Alt held down to zoom with the wheel. This mod does it with the mouse alone. It also adds a few more gestures: drag the timeline with the middle button, click anywhere to move the playhead, and mark In and Out on the ruler.

## Before and after

### Scroll to zoom, right where you point

<p align="center">
  <img src="assets/zoom.gif" width="100%" alt="Before: scrolling the wheel does not zoom. After: it zooms at the pointer, and back out to the whole timeline">
</p>

### Click anywhere, the playhead follows

<p align="center">
  <img src="assets/click.gif" width="100%" alt="Before: clicking a clip leaves the playhead where it was. After: the playhead follows">
</p>

### Drag on the ruler to mark In and Out

<p align="center">
  <img src="assets/inout.gif" width="100%" alt="Before: dragging on the ruler marks nothing. After: it marks In and Out">
</p>

### Hold the middle button to move around

<p align="center">
  <img src="assets/pan.gif" width="100%" alt="Before: dragging with the middle button does nothing. After: it moves the timeline">
</p>

> [!WARNING]
> **Experimental. Work on a copy of your project.**
> This mod loads a DLL into Premiere Pro while it runs. Version 1.0.0 was tested on one PC only: each mod alone, both together, turning them on and off, and hundreds of random gestures. Cutting, undo, long sessions and other PCs have not been tested yet.
> It is not made, supported or endorsed by Adobe, and changing how Premiere Pro behaves may go against [Adobe's terms](https://www.adobe.com/legal/terms.html). Using it is your own decision and risk.

## All gestures

Each one can be turned off in `settings.ini`.

![Where each gesture works on the timeline](assets/gestures.png)

| Where | Gesture | Result |
|---|---|---|
| Tracks | Wheel, or Alt + wheel | Zoom at the pointer |
| Tracks | Shift + wheel | Scroll the video or audio tracks up and down |
| Tracks | Ctrl + wheel, tilt wheel | Scroll sideways |
| Tracks | Ctrl + Shift + wheel | Height of all tracks in that half |
| Tracks | Click | Moves the playhead and selects the clip |
| Tracks | Middle button | Drags the timeline in any direction |
| Track names | Wheel | Scroll the tracks |
| Track names | Alt + wheel | Height of that track only |
| Ruler, upper half | Drag | Marks In and Out |
| Ruler, upper half | Double click | Clears In and Out |
| Ruler, near In or Out | Drag | Adjusts only that point |
| Ruler, lower half | Drag | Moves the playhead |
| Monitors | Wheel on the picture | Zoom |
| Monitors | Shift + wheel on the picture | Frame by frame |
| Effect Controls keyframes | Shift + wheel | Frame by frame |

On its own, this mod moves the timeline in Premiere's normal steps. For smooth motion, add [Smooth Timeline](https://github.com/mechugo/smooth-timeline).

## Requirements

- Windows 10 or 11, 64-bit
- Adobe Premiere Pro 2027 (version 27), your own licensed copy. Other versions are refused.
- Premiere Pro in English for marking In and Out on the ruler, because that uses the menu names
- To build it: Visual Studio 2022, or the free [Build Tools for Visual Studio 2022](https://visualstudio.microsoft.com/downloads/), with **Desktop development with C++**

## Install

1. Download `Mouse-Scroll-Zoom-v1.0.0.zip` from the [latest release](https://github.com/mechugo/mouse-scroll-zoom/releases/latest) and extract the **whole** folder. Keep the files together.
2. Open Premiere Pro and a **copy** of a project.
3. Run `Mouse Scroll Zoom.exe`. Run it again to turn the mod off.

The mod stays on until you close Premiere Pro. Repeat steps 2 and 3 the next time you open it.

The files are not signed, so Windows or your antivirus may warn about them. If you would rather not trust a download, build it yourself.

### Build it from the source

This way you can see exactly what runs.

```bat
git clone https://github.com/mechugo/mouse-scroll-zoom.git
cd mouse-scroll-zoom
build.bat
```

The program is now in the `dist` folder. Use it as in steps 2 and 3 above.

### Install with an AI assistant

If you use a coding assistant that can run commands on your PC, paste this:

```text
Help me install https://github.com/mechugo/mouse-scroll-zoom on this Windows PC.
Read README.md and AGENTS.md first. Before running anything, tell me in plain words
what the mod does and its risks, and check that I have Premiere Pro 2027 and the
Visual Studio 2022 C++ tools. Ask me before installing anything or changing any
security setting. Then build it with build.bat and show me how to turn it on and off.
```

[AGENTS.md](AGENTS.md) holds the steps and limits for the assistant.

## Using both mods

**Mouse Scroll Zoom** and **[Smooth Timeline](https://github.com/mechugo/smooth-timeline)** are separate. Install only the one you want, or both.

With both, start each program once, in any order. The second one finds the first already running in Premiere Pro and only adds its own part. Turning one off leaves the other on. If you update one, update the other too.

## Settings

Edit `settings.ini`, next to the program: `1` is on, `0` is off. Then turn the mod off and on.

## Uninstall

Close Premiere Pro and delete the folder. The mod installs nothing, changes no Premiere Pro file, does not start with Windows and writes nothing outside its own folder.

## How it works

`Mouse Scroll Zoom.exe` finds the running Premiere Pro and loads `mouse_scroll_zoom.dll` into it with `CreateRemoteThread` and `LoadLibraryW`. The DLL redirects a few Windows functions (such as `DispatchMessage` and `InvalidateRect`) **in memory**, in Premiere's import table, to translate the gestures into ones Premiere already understands.

- No Adobe file is changed, and none is included here. The loader only reads the version number of Premiere Pro.
- No network access, no telemetry, no administrator rights.
- It does not touch licensing, activation or any protection in Premiere Pro.

**Antivirus.** Loading a DLL into another program is also something malware does, so an antivirus may warn about it. If yours does, read the source and decide for yourself. Do not turn your protection off for this mod.

## Known limits

- Tested with 100% display scaling and the dark theme.
- The playhead still snaps to edits when Snap is on.
- After you let go of the middle button, the timeline settles on Premiere's next scroll step.


## Source

Both mods share one engine, so the `src` folder is the same in both repositories. Each `build.bat` builds only its own program.

| File | Contents |
|---|---|
| `src/main.cpp` | Hooks, redraw merging, message handling |
| `src/smooth.cpp`, `vert.inl`, `head.inl` | Smooth motion: sideways, up and down, playhead |
| `src/nav.inl`, `panels.inl` | Gestures, and finding the parts of the timeline |
| `src/cursor.inl` | The In/Out pointer |
| `src/switch.cpp` | The program that turns a mod on and off |

## License and trademarks

[MIT](LICENSE). Bug reports are welcome in Issues; for security problems see [SECURITY.md](SECURITY.md).

Adobe and Premiere Pro are either registered trademarks or trademarks of Adobe in the United States and/or other countries. This project is independent and is not affiliated with, sponsored by or endorsed by Adobe.
