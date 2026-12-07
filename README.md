# Bambu Studio – native Wayland fork

This is an unofficial fork of [Bambu Studio](https://github.com/bambulab/BambuStudio) that runs **natively on Wayland** on Linux. It's built with wxWidgets 3.3.2 and GLAD2. It is not affiliated with Bambu Lab.

It was made for KDE Plasma on Wayland with **fractional scaling**. On XWayland, Bambu Studio is blurry or wrongly scaled at scales like 1.25× or 1.75×; running natively fixes that.

## Download

Get the AppImage from the [releases page](https://github.com/EphraimSonnenberg/BambuStudio-Wayland/releases), then:

```sh
chmod +x Bambu_Studio_Wayland_*.AppImage
./Bambu_Studio_Wayland_*.AppImage
```

The AppImage uses native Wayland by default. To run it through XWayland instead, start it with `GDK_BACKEND=x11`.

## What's different from upstream

- **wxWidgets 3.3.2 with native Wayland and EGL**, and GLAD2 instead of GLEW. This is based on the port by [dmitrii-galantsev/BambuStudioWayland](https://github.com/dmitrii-galantsev/BambuStudioWayland), plus stability fixes from OrcaSlicer.
- **Correct fractional scaling**, including mixed-scale multi-monitor setups.
- **The 3D view works alongside GTK's GL compositing.** The 3D view now always switches back to its own GL context instead of using GTK's (`release_gdk_gl_context()` and `keep_gl_context_current()` in `GUI_Utils.cpp`). The 3D view renders correctly, and web-based tabs like Home and Filament Manager stay smooth.
- **No 3D flicker when switching tabs.** A small wxWidgets patch (`deps/wxWidgets/0002-wayland-keep-gl-subsurface.patch`) keeps the canvas' Wayland subsurface when a tab is only hidden, instead of destroying and recreating it.
- **The window can be dragged by the custom title bar** on Wayland, by handing the drag to the compositor.
- **Falls back to `en_US`** when the `en_GB` locale isn't installed, which is common on Arch.

## Known issues

- The first switch to **Prepare** takes about 1–2 seconds while the UI font atlas is built. Upstream on X11 has the same pause.
- **Home → MakerLab** crashes its web page process. This also happens on X11 and with upstream builds.
- Only Linux x86_64 is built and tested. Windows and macOS builds are not maintained in this fork.

## Building

GitHub Actions builds the AppImage with `.github/workflows/build_linux_wayland.yml` on every push to `master`. To build locally, follow the upstream [Linux compile guide](https://github.com/bambulab/BambuStudio/wiki/Linux-Compile-Guide) (`BuildLinux.sh`).

Issues with the Wayland port belong in [this fork's issue tracker](https://github.com/EphraimSonnenberg/BambuStudio-Wayland/issues). Everything else belongs upstream.

---

*The original Bambu Studio README follows.*

![image](https://user-images.githubusercontent.com/106916061/179006347-497d24c0-9bd6-45b7-8c49-d5cc8ecfe5d7.png)
# BambuStudio
Bambu Studio is a cutting-edge, feature-rich slicing software.  
It contains project-based workflows, systematically optimized slicing algorithms, and an easy-to-use graphic interface, bringing users an incredibly smooth printing experience.

Prebuilt Windows, macOS 64-bit and Linux releases are available through the [github releases page](https://github.com/bambulab/BambuStudio/releases/).

Bambu Studio is based on [PrusaSlicer](https://github.com/prusa3d/PrusaSlicer) by Prusa Research, which is from [Slic3r](https://github.com/Slic3r/Slic3r) by Alessandro Ranellucci and the RepRap community.

See the [wiki](https://github.com/bambulab/BambuStudio/wiki) and the [documentation directory](https://github.com/bambulab/BambuStudio/tree/master/doc) for more information.

# What are Bambu Studio's main features?
Key features are:
- Basic slicing features & GCode viewer
- Multiple plates management
- Remote control & monitoring
- Auto-arrange objects
- Auto-orient objects
- Hybrid/Tree/Normal support types, Customized support
- multi-material printing and rich painting tools
- multi-platform (Win/Mac/Linux) support
- Global/Object/Part level slicing parameters

Other major features are:
- Advanced cooling logic controlling fan speed and dynamic print speed
- Auto brim according to mechanical analysis
- Support arc path(G2/G3)
- Support STEP format
- Assembly & explosion view
- Flushing transition-filament into infill/object during filament change

# How to compile
Following platforms are currently supported to compile:
- Windows 64-bit, [Compile Guide](https://github.com/bambulab/BambuStudio/wiki/Windows-Compile-Guide)
- Mac 64-bit, [Compile Guide](https://github.com/bambulab/BambuStudio/wiki/Mac-Compile-Guide)
- Linux, [Compile Guide](https://github.com/bambulab/BambuStudio/wiki/Linux-Compile-Guide)
  - currently we only provide linux appimages on [github releases](https://github.com/bambulab/BambuStudio/releases) for Ubuntu/Fedora, and a [flathub version](https://flathub.org/apps/com.bambulab.BambuStudio) can be used for all the linux platforms

# Report issue
You can add an issue to the [github tracker](https://github.com/bambulab/BambuStudio/issues) if **it isn't already present.**

# License
Bambu Studio is licensed under the GNU Affero General Public License, version 3. Bambu Studio is based on PrusaSlicer by PrusaResearch.

PrusaSlicer is licensed under the GNU Affero General Public License, version 3. PrusaSlicer is owned by Prusa Research. PrusaSlicer is originally based on Slic3r by Alessandro Ranellucci.

Slic3r is licensed under the GNU Affero General Public License, version 3. Slic3r was created by Alessandro Ranellucci with the help of many other contributors.

The GNU Affero General Public License, version 3 ensures that if you use any part of this software in any way (even behind a web server), your software must be released under the same license.

The bambu networking plugin is based on non-free libraries. It is optional to the Bambu Studio and provides extended networking functionalities for users.
By default, after installing Bambu Studio without the networking plugin, you can initiate printing through the SD card after slicing is completed.

