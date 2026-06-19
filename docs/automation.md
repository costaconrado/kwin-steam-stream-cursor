# Automation

This plugin only provides the KWin effect. It does not decide when Steam Remote Play is active. Automatic loading should be handled by a small external watcher or wrapper that is specific to your machine.

## Recommended Model

Use a simple state machine:

```text
normal desktop
active Remote Play stream detected
load steamstreamcursor
keep it loaded while the stream is active
stream ends
unload steamstreamcursor
normal desktop
```

This keeps the workaround scoped to the capture session and avoids changing normal desktop cursor behavior when you are not streaming.

## What To Detect

Detect an actual active Remote Play stream, not just a broad Steam or portal event.

Good signals can include:

- A known Remote Play streaming process exists.
- Steam logs report an active stream state.
- Your launcher/wrapper knows it is starting and stopping a stream.
- A separate controller machine sends an explicit start/stop signal.
- A user service combines multiple signals and only triggers after a real client stream is active.

Weak signals should not be used alone:

- Steam is running.
- Big Picture Mode is open.
- A PipeWire or xdg-desktop-portal screen-cast session was created.
- A KDE screen-share prompt appeared.

Steam can open PipeWire portal sessions before a real Remote Play client starts streaming. Loading the effect on portal creation alone may affect normal desktop use unnecessarily.

## Load And Unload Commands

Load the effect:

```bash
qdbus org.kde.KWin /Effects org.kde.kwin.Effects.loadEffect steamstreamcursor
```

Unload the effect:

```bash
qdbus org.kde.KWin /Effects org.kde.kwin.Effects.unloadEffect steamstreamcursor
```

Check loaded state:

```bash
qdbus org.kde.KWin /Effects org.kde.kwin.Effects.isEffectLoaded steamstreamcursor
```

Check support:

```bash
qdbus org.kde.KWin /Effects org.kde.kwin.Effects.isEffectSupported steamstreamcursor
```

## Generic Watcher Skeleton

This is intentionally incomplete. Replace `stream_is_active` with detection logic for your environment.

```bash
#!/usr/bin/env bash
set -euo pipefail

effect=steamstreamcursor
loaded=0

effect_loaded() {
  qdbus org.kde.KWin /Effects org.kde.kwin.Effects.isEffectLoaded "$effect" 2>/dev/null | grep -qx true
}

effect_supported() {
  qdbus org.kde.KWin /Effects org.kde.kwin.Effects.isEffectSupported "$effect" 2>/dev/null | grep -qx true
}

load_effect() {
  effect_loaded && return 0
  effect_supported || return 0
  qdbus org.kde.KWin /Effects org.kde.kwin.Effects.loadEffect "$effect" >/dev/null 2>&1 || true
}

unload_effect() {
  qdbus org.kde.KWin /Effects org.kde.kwin.Effects.unloadEffect "$effect" >/dev/null 2>&1 || true
}

stream_is_active() {
  # Replace this with your own Remote Play detection.
  # Return 0 when an actual client stream is active.
  # Return 1 when no client stream is active.
  return 1
}

trap unload_effect EXIT INT TERM

while true; do
  if stream_is_active; then
    if [[ "$loaded" != 1 ]]; then
      load_effect
      loaded=1
    fi
  else
    if [[ "$loaded" == 1 ]]; then
      unload_effect
      loaded=0
    fi
  fi
  sleep 2
done
```

## Generic systemd User Service

If your watcher is saved as `~/.local/bin/steam-stream-cursor-watch`, a user service can run it for your graphical session:

```ini
[Unit]
Description=Load KWin stream cursor effect during Remote Play
After=graphical-session.target
PartOf=graphical-session.target

[Service]
Type=simple
ExecStart=%h/.local/bin/steam-stream-cursor-watch
Restart=on-failure
RestartSec=2s

[Install]
WantedBy=graphical-session.target
```

Enable it with:

```bash
systemctl --user daemon-reload
systemctl --user enable --now steam-stream-cursor-watch.service
```

## Display Layout Integration

Some setups also switch display layout for streaming. Keep that separate from the plugin itself, but run it on the same state transitions if needed:

```text
stream starts -> apply stream display layout -> load steamstreamcursor
stream ends -> unload steamstreamcursor -> restore normal display layout
```

Do not silently bypass KDE or xdg-desktop-portal screen-share permission prompts. The user should still approve the captured screen or monitor through the normal portal flow.
