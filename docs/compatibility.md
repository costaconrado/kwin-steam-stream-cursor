# Compatibility

## KWin ABI

KWin effect plugins are compiled against KWin's libraries and headers. Treat the plugin as tied to the KWin version it was built against.

Rebuild after:

- KDE Plasma updates.
- KWin package updates.
- Fedora/Bazzite rebases.
- Switching between distro packages and locally built KWin.

If KWin reports the effect unsupported or cannot load it after an update, rebuild the plugin against the new `kwin-devel` package.

## Tested Baseline

Initial development and testing happened on:

```text
Bazzite KDE Wayland
KWin 6.6.x
Steam Remote Play PipeWire capture
Fedora 44 build toolbox matching host KWin ABI
```

Other versions may work, but they are not guaranteed.

## Compositing Backend

The plugin currently reports support only when KWin uses OpenGL compositing:

```cpp
return effects->isOpenGLCompositing();
```

This matches the tested environment. Other compositing paths are not currently supported by this plugin.

## Cursor Shape Behavior

The plugin uses `KWin::CursorItem`, which follows the active KWin cursor source.

Expected cursor sources include:

- Theme shape cursors such as arrow, text, resize, and hand.
- Wayland surface cursors provided by applications.

If the stream still shows only an arrow, verify that KWin loaded the current plugin build and not an older cached `.so`.

## Multi-Monitor And Scaling

The plugin follows KWin's global mouse cursor position and draws in the overlay scene.

The initial use case was a multi-monitor Steam Remote Play setup with a dedicated 4K stream output and fractional scale. Other monitor topologies should be tested before relying on this in production.

## Portal Permissions

This plugin does not grant or bypass screen-share permissions. KDE's xdg-desktop-portal prompt must still be approved for Steam/PipeWire capture.
