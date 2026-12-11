LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)

LOCAL_MODULE := libfontconfig
LOCAL_SRC_FILES := $(shell cat $(LOCAL_PATH)/android/sources.list)
LOCAL_CFLAGS := -std=gnu11 -DHAVE_CONFIG_H -D_GNU_SOURCE
LOCAL_C_INCLUDES := $(LOCAL_PATH) $(LOCAL_PATH)/android $(LOCAL_PATH)/android/generated \
                    $(LOCAL_PATH)/../libfreetype/include $(LOCAL_PATH)/../libfreetype/include/freetype/config \
                    $(LOCAL_PATH)/../libexpat/expat/lib
LOCAL_EXPORT_C_INCLUDES := $(LOCAL_PATH)
LOCAL_EXPORT_LDLIBS := -lm

# Legacy ndk-build clients link FreeType separately and expect Expat in this archive.
LOCAL_CFLAGS += -DXML_CONTEXT_BYTES=1024 -DXML_DTD=1 -DXML_NS=1 \
                -DXML_POOR_ENTROPY=1 -DXML_ENABLE_VISIBILITY=1 -DXML_BUILDING_EXPAT=1
LOCAL_SRC_FILES += ../libexpat/expat/lib/loadlibrary.c ../libexpat/expat/lib/xmlparse.c \
                   ../libexpat/expat/lib/xmlrole.c ../libexpat/expat/lib/xmltok.c
include $(BUILD_STATIC_LIBRARY)
