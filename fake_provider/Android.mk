#
# Copyright (C) 2015 The Android Open Source Project
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#      http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
#

LOCAL_PATH := $(call my-dir)

peripheralprovider_CommonCFlags := -Wall -Werror -Wno-unused-parameter
peripheralprovider_CommonCIncludes := \
  $(LOCAL_PATH)/include \
  external/gtest/include \

# libfake_peripheral_provider static lib
# ========================================================

include $(CLEAR_VARS)
LOCAL_MODULE := libfake_peripheral_provider
LOCAL_CPP_EXTENSION := .cc
LOCAL_CFLAGS := $(peripheralprovider_CommonCFlags)
LOCAL_C_INCLUDES := $(peripheralprovider_CommonCIncludes)
LOCAL_EXPORT_C_INCLUDE_DIRS := \
  $(LOCAL_PATH)/include \
  $(LOCAL_PATH)/../peripheralprovider/include \

LOCAL_SRC_FILES := fake_provider.cc
LOCAL_STATIC_LIBRARIES := libperipheral_provider_interface

include $(BUILD_STATIC_LIBRARY)
