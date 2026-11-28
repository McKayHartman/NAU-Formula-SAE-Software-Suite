cmake_minimum_required(VERSION 3.21)

project(CHIMERA VERSION 0.0.2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)




# Slint cleanup
set(SLINT_FEATURE_BACKEND_LINUXKMS ON  CACHE BOOL "" FORCE)
set(SLINT_FEATURE_BACKEND_QT       OFF CACHE BOOL "" FORCE)
set(SLINT_FEATURE_BACKEND_WINIT    OFF CACHE BOOL "" FORCE)
set(SLINT_FEATURE_RENDERER_SOFTWARE ON CACHE BOOL "" FORCE)
set(SLINT_FEATURE_RENDERER_FEMTOVG OFF CACHE BOOL "" FORCE)
set(SLINT_FEATURE_RENDERER_SKIA    OFF CACHE BOOL "" FORCE)
set(SLINT_BUILD_TESTING  OFF CACHE BOOL "" FORCE)
set(SLINT_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    Slint
    GIT_REPOSITORY https://github.com/slint-ui/slint.git
    GIT_TAG v1.17.1          # pin an exact release instead of release/1
    GIT_SHALLOW TRUE
    SOURCE_SUBDIR api/cpp
)
FetchContent_MakeAvailable(Slint)



add_executable(CHIMERA 
    src/main.cpp
    src/SocketVCANSender.cpp
    src/SocketCANReceiver.cpp
    src/VehicleDataWrapper.cpp
    src/DashboardController.cpp
)

slint_target_sources(CHIMERA UI/dashboard_UI.slint)
target_link_libraries(CHIMERA PRIVATE Slint::Slint)

option(BUILD_TESTING "Build unit tests" ON)
if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()