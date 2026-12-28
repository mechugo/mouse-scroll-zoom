![Mouse Scroll Zoom: wheel zoom, hand panning and a smooth timeline](assets/banner.png)

<p align="center">
  <img src="assets/before.gif" width="49%" alt="Before: the timeline jumps at every wheel click. 49 FPS scrolling, 33 FPS zooming">
  <img src="assets/after.gif" width="49%" alt="After: the timeline glides. 223 FPS scrolling, 192 FPS zooming">
</p>

*Same wheel clicks on both sides. These are animated illustrations, not screen recordings. FPS is how often the timeline changed on screen, measured on one PC with a 240 Hz monitor; yours will differ. [Watch the full video](assets/before-after.mp4).*

# Mouse Scroll Zoom

**An unofficial, open-source mod for Adobe Premiere Pro 2027 on Windows.** Zoom the timeline with the mouse wheel, drag it with the middle button, mark In and Out on the ruler, and see it all move at your monitor's refresh rate.

> [!WARNING]
> **Experimental. Work on a copy of your project.**
> This mod loads a DLL into Premiere Pro while it runs. It has been tested on one PC only. Cutting, undo, playback and long sessions have not been tested systematically.
> It is not made, supported or endorsed by Adobe, and changing how Premiere Pro behaves may go against [Adobe's terms](https://www.adobe.com/legal/terms.html). Using it is your own decision and risk.

## What it does

**Smooth motion.** Scrolling, zooming, panning, dragging the playhead and dragging the scrollbars glide at the refresh rate of the monitor Premiere Pro is on (60, 144, 240 Hz...). Premiere still redraws at its own pace; the mod slides the pictures it has already drawn.

**New mouse gestures.** All of them can be turned off, together or one by one.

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

## Requirements

- Windows 10 or 11, 64-bit
- Adobe Premiere Pro 2027 (version 27), your own licensed copy. Other versions are refused.
- Premiere Pro in English for marking In and Out on the ruler, because that uses the menu names
- To build it: Visual Studio 2022, or the free [Build Tools for Visual Studio 2022](https://visualstudio.microsoft.com/downloads/), with **Desktop development with C++**

## Install

There is no ready-made download. You build it from the source, so you can see exactly what runs.

```bat
git clone https://github.com/mechugo/mouse-scroll-zoom.git
cd mouse-scroll-zoom
build.bat
```

The programs are now in the `dist` folder. Keep the files together.

1. Open Premiere Pro and a **copy** of a project.
2. Run `dist\Smooth Timeline.exe`. Run it again to turn the mod off.
3. Run `dist\Mouse Scroll Zoom.exe` to switch between the new gestures and the standard ones.

The mod stays on until you close Premiere Pro. Repeat step 2 the next time you open it.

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

## Settings

Edit `dist\settings.ini`: `1` is on, `0` is off. Then turn Smooth Timeline off and on.

## Uninstall

Close Premiere Pro and delete the folder. The mod installs nothing, changes no Premiere Pro file, does not start with Windows and writes nothing outside its own folder.

## How it works

`Smooth Timeline.exe` finds the running Premiere Pro and loads `mouse_scroll_zoom.dll` into it with `CreateRemoteThread` and `LoadLibraryW`. The DLL redirects a few Windows functions (such as `DispatchMessage` and `InvalidateRect`) **in memory**, in Premiere's import table, to translate the gestures and to know when the timeline was drawn. A DirectComposition layer over the timeline shows the smooth motion.

- No Adobe file is changed, and none is included here. The loader only reads the version number of Premiere Pro.
- No network access, no telemetry, no administrator rights.
- It does not touch licensing, activation or any protection in Premiere Pro.

**Antivirus.** Loading a DLL into another program is also something malware does, so an antivirus may warn about it. If yours does, read the source and decide for yourself. Do not turn your protection off for this mod.

## Known limits

- Tested with 100% display scaling and the dark theme. With other settings, vertical scrolling and the scrollbars may move in Premiere's normal steps.
- The playhead still snaps to edits when Snap is on.
- After you let go of the middle button, the timeline settles on Premiere's next scroll step.
- The program monitor keeps Premiere's own speed.

## Source

| File | Contents |
|---|---|
| `src/main.cpp` | Hooks, redraw merging, message handling |
| `src/smooth.cpp`, `vert.inl`, `head.inl` | Smooth motion: sideways, up and down, playhead |
| `src/nav.inl`, `panels.inl` | Gestures, and finding the parts of the timeline |
| `src/cursor.inl` | The In/Out pointer |
| `src/switch.cpp` | The two small programs |

## License and trademarks

[MIT](LICENSE). Bug reports are welcome in Issues; for security problems see [SECURITY.md](SECURITY.md).

Adobe and Premiere Pro are either registered trademarks or trademarks of Adobe in the United States and/or other countries. This project is independent and is not affiliated with, sponsored by or endorsed by Adobe.
