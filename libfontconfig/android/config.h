#ifndef DALI_FONTCONFIG_CONFIG_H
#define DALI_FONTCONFIG_CONFIG_H

/* Configuration shared by the NDK CMake and ndk-build entry points. */
#ifndef FONTCONFIG_PATH
#define FONTCONFIG_PATH "fonts"
#endif
#define FC_DEFAULT_FONTS "<dir prefix=\"cwd\">" FONTCONFIG_PATH "</dir>"
#define FC_CACHEDIR FONTCONFIG_PATH "/.cache"
#define CONFIGDIR "conf.d"
#define FC_TEMPLATEDIR FONTCONFIG_PATH "/conf.avail"
#define FC_ANDROID_APP_CONFIG 1
#define FC_GPERF_SIZE_T size_t
#define FLEXIBLE_ARRAY_MEMBER
#define SIZEOF_VOID_P __SIZEOF_POINTER__
#define ALIGNOF_VOID_P __alignof__(void *)
/* The 32-bit x86 ABI aligns doubles in structures on a 4-byte boundary. */
#ifdef __i386__
#define ALIGNOF_DOUBLE 4
#else
#define ALIGNOF_DOUBLE 8
#endif

#define HAVE_DIRENT_H 1
#define HAVE_FCNTL_H 1
#define HAVE_UNISTD_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_SYS_STAT_H 1
#define HAVE_SYS_PARAM_H 1
#define HAVE_SYS_VFS_H 1
#define HAVE_FSTATFS 1
#define HAVE_LINK 1
#define HAVE_LSTAT 1
#define HAVE_MKSTEMP 1
#define HAVE_MMAP 1
#define HAVE_RAND 1
#define HAVE_READLINK 1
#define HAVE_STRUCT_DIRENT_D_TYPE 1
#define HAVE_PTHREAD 1
#define HAVE_INTEL_ATOMIC_PRIMITIVES 1
#define HAVE_FT_DONE_MM_VAR 1
#define HAVE_FT_GET_BDF_PROPERTY 1
#define HAVE_FT_GET_PS_FONT_INFO 1
#define HAVE_FT_GET_X11_FONT_FORMAT 1

#endif
