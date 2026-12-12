cmake_minimum_required(VERSION 3.20)
project(pso C CXX)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()

add_subdirectory(gcn-recomp)
gcn_enable_languages()

gcn_add_game(
  NAME pso
  TITLE "Phantasy Star Online Episode I & II Plus"
  LABEL "PSO iOS"
  DISC_ID GPOE8P
  DOL_SHA1 5f74659ed8968974ad3d334c4f22843800357dfe
  DOL_FIXUP ${CMAKE_CURRENT_SOURCE_DIR}/recomp/extract_psov3.py
  BOOT_DOL_FST PsoV3.dol
  SYMBOLS ${CMAKE_CURRENT_SOURCE_DIR}/../config/GPOE8P/psov3/symbols.txt
  TABLES ${CMAKE_CURRENT_SOURCE_DIR}/recomp
  FPS 60
  IMAGE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../orig/GPOE8P
)

if(GCN_IOS AND GCN_HAVE_GAME_ISO)
  set(IOS_APP_DIR ${CMAKE_CURRENT_SOURCE_DIR}/app)
  set(IOS_SOURCES
    ${GCN_CORE_SOURCES}
    ${GCN_AUDIO_SOURCES}
    ${GCN_RENDER_SOURCES}
    ${GCN_GLAD_SOURCE}
    ${CMAKE_CURRENT_SOURCE_DIR}/gcn-recomp/visionos/audio_coreaudio.mm
    ${IOS_APP_DIR}/PSOBridge.mm
    ${IOS_APP_DIR}/PSOEAGLView.swift
    ${IOS_APP_DIR}/PSOTouchOverlayView.swift
    ${IOS_APP_DIR}/PSOViewController.swift
    ${IOS_APP_DIR}/AppDelegate.swift
  )
  list(REMOVE_ITEM IOS_SOURCES ${GCN_RT}/audio_stub.cpp)

  add_executable(pso_ios MACOSX_BUNDLE ${IOS_SOURCES})
  set_target_properties(pso_ios PROPERTIES C_STANDARD 11 CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON)
  target_include_directories(pso_ios PRIVATE
    ${IOS_APP_DIR}
    ${GCN_RT}
    ${GCN_GEN_DIR}
    ${GCN_GLAD_INCLUDE_DIR}
  )
  target_link_libraries(pso_ios PRIVATE
    game_recomp
    "-framework OpenGLES"
    "-framework QuartzCore"
    "-framework UIKit"
    "-framework GameController"
    "-framework AudioToolbox"
    "-framework AVFAudio"
    "-framework Foundation"
  )

  set(IOS_DEFS ${GCN_GAME_DEFS} ${GCN_GL_DEFS})
  list(FILTER IOS_DEFS EXCLUDE REGEX "^GCN_DEFAULT_ISO=")
  list(APPEND IOS_DEFS GCN_DEFAULT_ISO="")
  set(IOS_C_SOURCES ${IOS_SOURCES})
  list(FILTER IOS_C_SOURCES EXCLUDE REGEX "\\.swift$")
  set_source_files_properties(${IOS_C_SOURCES} PROPERTIES
    COMPILE_DEFINITIONS "${IOS_DEFS}"
    COMPILE_OPTIONS "${GCN_RUNTIME_WARNINGS}"
  )

  configure_file(${IOS_APP_DIR}/Info.plist.in ${CMAKE_CURRENT_BINARY_DIR}/ios/Info.plist @ONLY)
  set_target_properties(pso_ios PROPERTIES
    OUTPUT_NAME pso_ios
    XCODE_ATTRIBUTE_INFOPLIST_FILE "${CMAKE_CURRENT_BINARY_DIR}/ios/Info.plist"
    XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER "com.psodecomp.psoios"
    XCODE_ATTRIBUTE_SWIFT_OBJC_BRIDGING_HEADER "${IOS_APP_DIR}/PSOBridge.h"
    XCODE_ATTRIBUTE_SWIFT_VERSION "5.0"
    XCODE_ATTRIBUTE_CLANG_ENABLE_OBJC_ARC "YES"
    XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
    XCODE_ATTRIBUTE_IPHONEOS_DEPLOYMENT_TARGET "16.0"
    XCODE_ATTRIBUTE_ENABLE_BITCODE "NO"
  )
endif()
