cmake_minimum_required(VERSION 3.21)

# Set your project name and its version.
project(TimedDialogueOptions VERSION 1.0.0)

# Generate Version.h and version.rc from templates.
set(VERSION_TEMPLATE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/cmake)
configure_file(
    "${VERSION_TEMPLATE_DIR}/version.h.in"
    "${CMAKE_CURRENT_BINARY_DIR}/include/Version.h"
    @ONLY
)
configure_file(
    "${VERSION_TEMPLATE_DIR}/version.rc.in"
    "${CMAKE_CURRENT_BINARY_DIR}/version.rc"
    @ONLY
)


#---------------------------------------------------------
# Output Folder Setup (Optional Deployment)
#---------------------------------------------------------
# (Your existing OUTPUT_FOLDER logic remains here unchanged)
# If you're not using a mod manager...
if(DEFINED ENV{SKYRIM_FOLDER} AND IS_DIRECTORY "$ENV{SKYRIM_FOLDER}/Data")
    set(OUTPUT_FOLDER "$ENV{SKYRIM_FOLDER}/Data")
endif()
# If you're using Mod Organizer 2 or Vortex...
if(DEFINED ENV{SKYRIM_MODS_FOLDER} AND IS_DIRECTORY "$ENV{SKYRIM_MODS_FOLDER}")
    set(OUTPUT_FOLDER "$ENV{SKYRIM_MODS_FOLDER}/${PROJECT_NAME}")
endif()
# Otherwise, you can set OUTPUT_FOLDER manually...
# set(OUTPUT_FOLDER "C:/path/to/any/folder")
#---------------------------------------------------------

# Add the CommonLibSSE-NG submodule.
set(BUILD_TESTS OFF)
add_subdirectory(extern/CommonLibSSE-NG)

# Include the main cmake script from the submodule.
include(${PROJECT_SOURCE_DIR}/extern/CommonLibSSE-NG/cmake/CommonLibSSE.cmake)

# Automatically find all .cpp files from the src directory.
file(GLOB_RECURSE PLUGIN_SOURCES "src/*.cpp")

# --- START OF FIX ---

# 1. Create your plugin target using the standard add_library command.
add_library(${PROJECT_NAME} SHARED
    ${PLUGIN_SOURCES}
    "${CMAKE_CURRENT_BINARY_DIR}/version.rc"
)

# 2. Call the library's internal helper to set required properties.
# This performs the "magic" needed to make the DLL load correctly.
target_commonlibsse_properties(${PROJECT_NAME}
    VERSION "${PROJECT_VERSION}"
    AUTHOR "Your Name Here"
)

# 3. Now that you own the target, you can modify it.
# Add your project's include directories.
target_include_directories(${PROJECT_NAME}
    PUBLIC
        "${PROJECT_SOURCE_DIR}/include"
        "${CMAKE_CURRENT_BINARY_DIR}/include"
)

# Set the precompiled header.
target_precompile_headers(${PROJECT_NAME}
    PRIVATE
        "include/PCH.h"
)

# --- END OF FIX ---
#---------------------------------------------------------
# Post-Build Copy Commands (Optional Deployment)
#---------------------------------------------------------
# (Your existing post-build copy logic remains here unchanged)
if(DEFINED OUTPUT_FOLDER)
    # ... (rest of your post-build copy commands) ...
    set(DLL_FOLDER "${OUTPUT_FOLDER}/SKSE/Plugins")
    message(STATUS "SKSE plugin output folder: ${DLL_FOLDER}")
    add_custom_command( # Copy DLL
        TARGET "${PROJECT_NAME}" POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${DLL_FOLDER}"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:${PROJECT_NAME}>" "${DLL_FOLDER}/$<TARGET_FILE_NAME:${PROJECT_NAME}>"
        VERBATIM
    )
    if(CMAKE_BUILD_TYPE STREQUAL "Debug") # Copy PDB
        add_custom_command(
            TARGET "${PROJECT_NAME}" POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_PDB_FILE:${PROJECT_NAME}>" "${DLL_FOLDER}/$<TARGET_PDB_FILE_NAME:${PROJECT_NAME}>"
            VERBATIM
        )
    endif()
endif()
#---------------------------------------------------------