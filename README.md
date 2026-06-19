# KWin Steam Stream Cursor

KWin Steam Stream Cursor is an experimental KWin effect for KDE Wayland streaming setups where Steam Remote Play captures the desktop through PipeWire but does not show the pointer cursor on the client.

The plugin hides KWin's normal cursor presentation and draws KWin's live cursor item into the compositor overlay scene. Because the cursor becomes part of the composited scene, it can be captured by Steam Remote Play as regular video pixels.

This is a practical workaround, not an upstream fix for Steam, KWin, PipeWire, or xdg-desktop-portal-kde.

## Status

- Experimental.
- Tested first on Bazzite KDE Wayland with KWin 6.6.x.
- Intended for Steam Remote Play / PipeWire capture sessions.
- KWin plugin ABI compatibility is not stable. Rebuild this plugin after KWin updates.

## What It Fixes

Some KDE Wayland streaming setups show the desktop and game correctly but the streamed cursor is invisible. This can happen when the capture path gets the scene pixels but not the compositor/hardware cursor plane.

This plugin works around that by making KWin draw the live cursor into the scene that Steam captures.

## What It Does Not Fix

- It does not change Steam's native cursor packet handling.
- It does not bypass KDE portal or PipeWire screen-share permissions.
- It does not create a virtual monitor or streaming desktop.
- It does not guarantee compatibility across KWin releases.
- It does not replace the proper long-term fix in the capture stack.

## How It Works

The plugin uses KWin's `CursorItem`, which follows KWin's active cursor source. That means it should follow normal arrow cursors, text cursors, resize cursors, and Wayland client-provided cursor surfaces.

This plugin draws KWin's live cursor item. The important behavior is:

```text
hide KWin's normal cursor presentation
create a KWin::CursorItem under the compositor overlay item
track KWin's mouse cursor position
show KWin's normal cursor again when the effect unloads
```


## Dependencies

On Fedora-like systems, install build dependencies matching your running KWin version:

```bash
sudo dnf install cmake extra-cmake-modules gcc-c++ kwin-devel kf6-kcoreaddons-devel qt6-qtbase-devel
```

Depending on your distro packaging, `kwin-devel` may require or pull additional dependencies such as `libepoxy-devel`, `libdrm-devel`, Wayland development files, and OpenGL headers.

On Bazzite or other immutable Fedora variants, prefer building inside a toolbox/container that matches the host Fedora release and KWin ABI.

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$HOME/.local"
cmake --build build --parallel
```

The build output should include:

```text
build/bin/kwin/effects/plugins/steamstreamcursor.so
```

## Install

Install to the user plugin path:

```bash
cmake --install build
```

On x86_64 Fedora/Bazzite this normally installs to:

```text
~/.local/lib64/plugins/kwin/effects/plugins/steamstreamcursor.so
```

Make sure KWin can discover user plugins. If needed, set this in your session environment before KWin starts:

```bash
QT_PLUGIN_PATH=$HOME/.local/lib64/plugins
```

For a persistent per-user environment on systemd-based KDE sessions:

```bash
mkdir -p ~/.config/environment.d
printf 'QT_PLUGIN_PATH=%s/.local/lib64/plugins\n' "$HOME" > ~/.config/environment.d/kwin-user-plugins.conf
```

Log out and back in after changing KWin's startup environment.

## Load And Unload

Check support:

```bash
qdbus org.kde.KWin /Effects org.kde.kwin.Effects.isEffectSupported steamstreamcursor
```

Load the effect:

```bash
qdbus org.kde.KWin /Effects org.kde.kwin.Effects.loadEffect steamstreamcursor
```

Check loaded state:

```bash
qdbus org.kde.KWin /Effects org.kde.kwin.Effects.isEffectLoaded steamstreamcursor
```

Unload the effect:

```bash
qdbus org.kde.KWin /Effects org.kde.kwin.Effects.unloadEffect steamstreamcursor
```

If you replace the `.so` while KWin is running, KWin may keep the old shared library mapped. For reliable testing after rebuilding, log out and back in. Restarting KWin directly can disrupt or kill your active desktop session.

## Steam Remote Play Usage

Recommended use is to load this effect only while a Steam Remote Play session is active, then unload it afterwards. The plugin intentionally does not include Steam-specific session detection; keep that in a small wrapper, user service, or watcher that fits your setup.

The generic state machine is:

```text
normal desktop -> active Remote Play stream detected -> load steamstreamcursor
active Remote Play stream ends -> unload steamstreamcursor -> normal desktop
```

Detect the actual streaming state, not just Steam running and not just a PipeWire portal request. Steam may create portal sessions before a real client stream begins.

Example wrapper logic:

```bash
qdbus org.kde.KWin /Effects org.kde.kwin.Effects.loadEffect steamstreamcursor

# Start or keep your Steam Remote Play session here.

qdbus org.kde.KWin /Effects org.kde.kwin.Effects.unloadEffect steamstreamcursor
```

If you use KDE Wayland and Steam Remote Play, you may also need Steam launched with PipeWire capture support, for example `steam -pipewire`, depending on your distro packaging.

See `docs/automation.md` for a generic watcher pattern.

## Compatibility Notes

See `docs/compatibility.md`.

## Troubleshooting

See `docs/troubleshooting.md`.

## License

GPL-2.0-or-later because this is using internal internal effect and scene APIs from Kwin so I need to keep it compactible. The implementation follows KWin effect plugin patterns and relies on KWin's `CursorItem` behavior.
