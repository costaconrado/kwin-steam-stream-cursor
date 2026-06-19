# Troubleshooting

## KWin Does Not See The Effect

Check support:

```bash
qdbus org.kde.KWin /Effects org.kde.kwin.Effects.isEffectSupported steamstreamcursor
```

If it returns `false`, check these items:

- The plugin is installed under `~/.local/lib64/plugins/kwin/effects/plugins/steamstreamcursor.so` or your distro's equivalent path.
- `QT_PLUGIN_PATH` includes `~/.local/lib64/plugins` before KWin starts.
- The plugin was built against the same KWin ABI as the running session.
- The plugin binary contains Qt metadata.

Verify Qt metadata:

```bash
readelf -S ~/.local/lib64/plugins/kwin/effects/plugins/steamstreamcursor.so
```

Look for a section similar to:

```text
.note.qt.metadata
```

## KWin Loads The Effect But Cursor Still Looks Wrong

If the cursor remains a fixed large arrow after rebuilding, KWin may still have an old plugin build loaded in memory.

Try:

```bash
qdbus org.kde.KWin /Effects org.kde.kwin.Effects.unloadEffect steamstreamcursor
qdbus org.kde.KWin /Effects org.kde.kwin.Effects.loadEffect steamstreamcursor
```

If that does not change behavior, log out and back in. Avoid restarting `plasma-kwin_wayland.service` from inside an active graphical session unless you are prepared for the session to be disrupted.

## Stream Still Has No Cursor

Confirm the effect is loaded:

```bash
qdbus org.kde.KWin /Effects org.kde.kwin.Effects.isEffectLoaded steamstreamcursor
```

Confirm Steam is using PipeWire capture and that the KDE screen-share portal was approved.

Check Steam logs for PipeWire capture messages. On typical Steam installs:

```bash
less ~/.local/share/Steam/logs/streaming_log.txt
```

The exact log path may differ by distro or packaging.

## Cursor Is Duplicated

If Steam or your capture tool starts rendering its own cursor correctly, this plugin may cause a duplicate cursor. Unload the effect in that case:

```bash
qdbus org.kde.KWin /Effects org.kde.kwin.Effects.unloadEffect steamstreamcursor
```

## KWin Logs

Recent KWin user-session logs:

```bash
journalctl --user -u plasma-kwin_wayland.service --since "15 minutes ago" --no-pager
```

Look for plugin loading errors, missing symbols, or ABI mismatch messages.

## Rebuild After KWin Updates

If the effect used to work and then stops after a system update, rebuild it:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$HOME/.local"
cmake --build build --parallel
cmake --install build
```

Then log out and back in before testing again.
