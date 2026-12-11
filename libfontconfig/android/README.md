# Android build files

The CMake and ndk-build entry points use the library sources listed in
`android/sources.list`. They share a configuration for the Android NDK and
use pre-generated tables so an application build needs neither Python nor
gperf. The upstream Meson and Autotools build definitions remain available.

When importing another release, update the source list from `src/meson.build`.
Build the pristine tag with Meson and gperf (3.1 for the 2.14.2 import).
Copy the generated `fc-case/fccase.h` and `fc-lang/fclang.h` into the matching
source directories. Copy the four alias headers, `fcstdint.h`, and
`src/fcobjshash.h` from the Meson build tree to `android/generated/`.

DALi applications call `FcConfigPathInit` with their private font directory
and configuration file before using Fontconfig. The APK asset `fonts.conf`
resolves fonts relative to that file. If the app supplies no XDG cache
directory, Fontconfig writes its caches next to the private font directory.
