# Achmage GPU Recorder (experimental)

A native hotkey display recorder inspired by dec05eba's Linux GPU Screen Recorder.
This is an independent project, not an official upstream Windows/macOS port.
GPL-3.0-only. See LICENSE and UPSTREAM.md.

## Behavior

- Windows: Win + Left Alt + R starts/stops the display under the mouse.
- macOS: Cmd + Option + R (experimental, requires Screen Recording permission).
- Video with cursor, H.264 MP4,30fps, at most1920×1080 preserving aspect ratio.
- Windows: records PC playback from the default output device into an AAC track. No microphone is opened. macOS still records silent video.
- Saved locally in your actual Downloads folder as Video_DATE_TIME.mp4.
- No uploads, AI calls, subscriptions, replay buffer or automatic video deletion.
- The hotkey receiver stays idle; the recording worker exits after finalizing.
- Hardware encoder required. A software encoder is never silently substituted.

## Windows

Build using MSVC x64 C++ Build Tools:

```powershell
./windows/setup-sdk.ps1
./windows/build.ps1
./build/windows/AchmageRecorder.exe inspect
```

Commands: install, uninstall, toggle, stop, status, exit, inspect, verify FILE.
Install.cmd installs the executable for the current user and a Startup shortcut.
Uninstall.cmd stops the receiver normally and removes only its executable/shortcut.
Recordings remain. No administrator rights required for this application.

Use the Windows default playback device for the app you want to record (in Zoom, set Speaker to Same as System). A recording captures all sound sent to that device, not just one app. Keep the device unchanged during a take. If playback capture becomes unavailable, the recorder preserves video and reports an audio warning. Test a short recording before a long session.

The executable is not signed. This is an alpha release; runtime verification and
remaining native checks are in VALIDATION.md. If Windows retains a reserved
Game Bar hotkey, the broker handles only Win+LeftAlt+R through a local hook;
other keys pass through and no keyboard data is stored.

## macOS (experimental)

```sh
sh macos/build.sh
```

Requires macOS13+ and Xcode Command Line Tools. The build creates a Universal
Intel/Apple Silicon app and a drag-to-Applications DMG.
Ad-hoc signed only, not Developer-ID signed/notarized. Local Mac screen-capture,
timing, wake/sleep and repeated-exit tests are still required. Compilation is not
equivalent to runtime verification. The macOS backend is not a finished release.

## Platform/runtime limits

Protected content, secure desktops and hardware-encoding support vary by driver.
Display geometry change stops recording. Failed/incomplete files retain a
.partial.mp4 suffix. A complete MP4 rename happens only after finalization.
The2GiB free-space floor is a safety margin, not a reservation.

We do not ship the SDK, source checkout, personal videos or test recordings in
the application package. Measurements and known limitations live in VALIDATION.md.
