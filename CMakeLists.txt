cmake_minimum_required(VERSION 3.20)
project(Project1)
set(APPLICATION_LIBRARY GameLib)

set(CMAKE_CXX_STANDARD 17)

# Request the required wxWidgets libs
# Turn off wxWidgets own precompiled header system, since
# it doesn't seem to work. The CMake version works much better.
set(wxBUILD_PRECOMP OFF)
find_package(wxWidgets COMPONENTS core base xrc html xml REQUIRED)

# Include the wxWidgets use file to initialize various settings
include(${wxWidgets_USE_FILE})


# Fetch spartanhero-resources from GitHub
include(FetchContent)
FetchContent_Declare(
        spartanhero-resources
        GIT_REPOSITORY https://github.com/charles-owen/spartanhero-resources.git
        GIT_TAG origin/main

)

FetchContent_MakeAvailable(spartanhero-resources)

include(FetchContent)
FetchContent_Declare(
        spartanhero_lvl3_resources
        GIT_REPOSITORY https://github.com/sink1848/Spartan-hero-lvl3.git
        GIT_TAG main # or use a specific commit or tag if you want to lock to a version
)

FetchContent_MakeAvailable(spartanhero_lvl3_resources)

# Assuming that your images and mp3 are in a directory named ImagMp in the repository
# You may need to adjust the path based on your repository structure

# Copy images
file(COPY ${spartanhero_lvl3_resources_SOURCE_DIR}/ImagMp/ DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/images/)

# Copy audio file into specific directory
file(COPY ${spartanhero_lvl3_resources_SOURCE_DIR}/ImagMp/5-minutes-of-silence.mp3 DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/audio/fight-song/)

# Copy other resources into output directory if needed
file(COPY ${spartanhero-resources_SOURCE_DIR}/resources/ DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/)



# Fetch miniaudio from GitHub
include(FetchContent)
FetchContent_Declare(
        miniaudio
        GIT_REPOSITORY https://github.com/mackron/miniaudio.git
        GIT_TAG 0.11.21
)

FetchContent_MakeAvailable(miniaudio)
include_directories(${miniaudio_SOURCE_DIR})


# Level files copied to cmake-build-debug
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/levels/ DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/levels/)


add_subdirectory(${APPLICATION_LIBRARY})
include_directories(${APPLICATION_LIBRARY})

# Define a variable containing a list of source files for the project
# Add GameApp.cpp and .h to the list of source files
# Also will eventually e
set(SOURCE_FILES main.cpp pch.h
        GameApp.h
        GameApp.cpp)

add_executable(${PROJECT_NAME} WIN32 MACOSX_BUNDLE ${SOURCE_FILES})

# Link required libraries to the executable
target_link_libraries(${PROJECT_NAME} ${wxWidgets_LIBRARIES} ${APPLICATION_LIBRARY})

target_precompile_headers(${PROJECT_NAME} PRIVATE pch.h)

add_subdirectory(Tests)