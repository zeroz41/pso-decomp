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
  RELS movie.rel
  REL_SYMBOLS ${CMAKE_CURRENT_SOURCE_DIR}/recomp/rel_symbols
  FPS 60
  IMAGE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../orig/GPOE8P
)

if(GCN_IOS AND GCN_HAVE_GAME_ISO)
  option(PSO_BUNDLE_ISO "Embed the disc image inside pso_ios.app for self-contained personal builds" ON)
  set(PSO_BUNDLE_ID "com.psodecomp.psoios" CACHE STRING "iOS application bundle identifier")
  set(PSO_DEVELOPMENT_TEAM "" CACHE STRING "Apple Developer Team ID for physical iOS device signing")
  set(IOS_APP_DIR ${CMAKE_CURRENT_SOURCE_DIR}/app)
  set(IOS_SOURCES
    ${GCN_CORE_SOURCES}
    ${GCN_AUDIO_SOURCES}
    ${GCN_RT}/gx/render_metal.mm
    ${GCN_RT}/gx/shadergen_metal.mm
    ${GCN_RT}/png.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/gcn-recomp/visionos/audio_coreaudio.mm
    ${IOS_APP_DIR}/PSOBridge.mm
    ${IOS_APP_DIR}/PSOMetalView.swift
    ${IOS_APP_DIR}/PSOTouchOverlayView.swift
    ${IOS_APP_DIR}/PSOViewController.swift
    ${IOS_APP_DIR}/AppDelegate.swift
  )
  list(REMOVE_ITEM IOS_SOURCES ${GCN_RT}/audio_stub.cpp)

  set(IOS_BUNDLE_RESOURCES)
  if(PSO_BUNDLE_ISO AND EXISTS "${GAME_ISO}")
    get_filename_component(_pso_iso_ext "${GAME_ISO}" LAST_EXT)
    set(_pso_bundled_iso "${CMAKE_CURRENT_BINARY_DIR}/bundle_assets/game${_pso_iso_ext}")
    file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bundle_assets")
    add_custom_command(
      OUTPUT "${_pso_bundled_iso}"
      COMMAND /bin/sh -c "rm -f \"$2\" && (/bin/cp -c \"$1\" \"$2\" 2>/dev/null || /bin/cp -f \"$1\" \"$2\")" -- "${GAME_ISO}" "${_pso_bundled_iso}"
      DEPENDS "${GAME_ISO}"
      COMMENT "Staging disc image into app bundle (${_pso_bundled_iso})"
      VERBATIM
    )
    set_source_files_properties("${_pso_bundled_iso}" PROPERTIES MACOSX_PACKAGE_LOCATION ".")
    list(APPEND IOS_BUNDLE_RESOURCES "${_pso_bundled_iso}")
  endif()

  add_executable(pso_ios MACOSX_BUNDLE ${IOS_SOURCES} ${IOS_BUNDLE_RESOURCES})
  if(IOS_BUNDLE_RESOURCES)
    set_property(TARGET pso_ios APPEND PROPERTY RESOURCE ${IOS_BUNDLE_RESOURCES})
  endif()
  set_target_properties(pso_ios PROPERTIES C_STANDARD 11 CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON)
  target_include_directories(pso_ios PRIVATE
    ${IOS_APP_DIR}
    ${GCN_RT}
    ${GCN_GEN_DIR}
  )
  target_link_libraries(pso_ios PRIVATE
    game_recomp
    "-framework Metal"
    "-framework QuartzCore"
    "-framework UIKit"
    "-framework GameController"
    "-framework AudioToolbox"
    "-framework AVFAudio"
    "-framework Foundation"
  )

  set(IOS_DEFS ${GCN_GAME_DEFS})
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
    XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER "${PSO_BUNDLE_ID}"
    XCODE_ATTRIBUTE_SWIFT_OBJC_BRIDGING_HEADER "${IOS_APP_DIR}/PSOBridge.h"
    XCODE_ATTRIBUTE_SWIFT_VERSION "5.0"
    XCODE_ATTRIBUTE_CLANG_ENABLE_OBJC_ARC "YES"
    XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
    XCODE_ATTRIBUTE_IPHONEOS_DEPLOYMENT_TARGET "16.0"
    XCODE_ATTRIBUTE_ENABLE_BITCODE "NO"
  )
  if(PSO_DEVELOPMENT_TEAM)
    set_target_properties(pso_ios PROPERTIES
      XCODE_ATTRIBUTE_DEVELOPMENT_TEAM "${PSO_DEVELOPMENT_TEAM}"
      XCODE_ATTRIBUTE_CODE_SIGN_STYLE "Automatic"
    )
  endif()
endif()
