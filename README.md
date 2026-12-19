# BeatCam

Experimental Beat Saber spectator camera published through Meta's Virtual Camera Publisher.
The camera is created when a main camera becomes available after startup. It is
placed behind that initial view and then stays fixed in world position and
orientation, regardless of later head movement or scene camera changes. It renders
at any resolution, up to 60 FPS, only while a consumer is capturing it. It pauses frame
submission when the main camera is unavailable, and retries failed publisher
registration with a delay of 5–60 seconds.

## Requirements and limitations

* Horizon OS v81 or newer. Meta documents Android API level 32 or newer for the
	host app, plus the `horizonos.permission.CREATE_VIRTUAL_CAMERA` permission and
	Horizon OS SDK declaration in the **Beat Saber APK's** Android manifest. See
	[Meta's integration guide](https://github.com/oculus-samples/Unity-VirtualCameraPublisher/blob/52528d813f27c68c464572c04bce98a93d4bd2c4/com.meta.xr.virtualcamerapublisher/README.md).
	The QMOD does not modify the APK manifest; verify the installed APK separately.
* This prototype only attempts OpenGL ES 3. Vulkan requires Unity's native plugin
	interface, which is not yet initialized by this mod. Other graphics APIs are
	rejected with a log message.
* The publisher depends on the system library `libhzos.meta.so`; availability and
	Android linker namespace access from a mod-loaded library must be tested on-device.


If the publisher library cannot load or registration fails, check the system's
Horizon OS library access and the APK's manifest; no camera is published until a
registration attempt succeeds. The game may need restarting after an APK change.

## Building

For a full introduction to Quest modding, visit the [BSMG Wiki](https://bsmg.wiki/modding/quest/intro.html).

To just build, install [QPM](https://github.com/QuestPackageManager/QPM.CLI/releases/latest), [CMake](https://cmake.org/download/), [Ninja](https://github.com/ninja-build/ninja/releases/latest), the [Android NDK](https://developer.android.com/ndk/downloads), and [Python 3](https://www.python.org/downloads/), then run:

```sh
qpm ndk resolve
qpm restore
qpm qmod zip
```

The first build downloads a pinned, SHA-256-verified Meta publisher Android
archive and packages its ARM64 native library. It is subject to the
[Oculus SDK License](https://github.com/oculus-samples/Unity-VirtualCameraPublisher/blob/52528d813f27c68c464572c04bce98a93d4bd2c4/LICENSE);
review the applicable terms before using or distributing it.

## Credits

* [Metalit](https://github.com/Metalit), [Lauriethefish](https://github.com/Lauriethefish), [Fern](https://github.com/Fernthedev), [Bobby Shmurner](https://github.com/BobbyShmurner) for: [this template](https://github.com/Metalit/quest-mod-template)
* [Metalit](https://github.com/Metalit), [Sc2ad](https://github.com/Sc2ad), [zoller27osu](https://github.com/zoller27osu), [jakibaki](https://github.com/jakibaki) for: [beatsaber-hook](https://github.com/QuestPackageManager/beatsaber-hook)
* [Fern](https://github.com/Fernthedev) for: [QPM](https://github.com/QuestPackageManager/QPM.CLI), [bs-cordl](https://github.com/QuestPackageManager/bs-cordl), [paperlog](https://github.com/Fernthedev/paperlog)
