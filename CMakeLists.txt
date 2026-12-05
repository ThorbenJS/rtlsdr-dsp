cmake_minimum_required(VERSION 3.28)
project(dsp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(DSP_SANITIZE "Build with AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

# Common compile settings.
add_library(dsp_options INTERFACE)
target_compile_options(dsp_options INTERFACE -Wall -Wextra -Wpedantic -Wshadow)
if(DSP_SANITIZE)
  target_compile_options(dsp_options INTERFACE
    -fsanitize=address,undefined -fno-omit-frame-pointer)
  target_link_options(dsp_options INTERFACE -fsanitize=address,undefined)
endif()

# Third-party libraries. Link with PkgConfig::RTLSDR / PkgConfig::FFTW.
find_package(PkgConfig REQUIRED)
# Dear ImGui and ImPlot, copied into external/. Built without our warning flags.
pkg_check_modules(GLFW REQUIRED IMPORTED_TARGET glfw3)
find_package(OpenGL REQUIRED)
add_library(imgui STATIC
        external/imgui/imgui.cpp
        external/imgui/imgui_draw.cpp
        external/imgui/imgui_tables.cpp
        external/imgui/imgui_widgets.cpp
        external/imgui/backends/imgui_impl_glfw.cpp
        external/imgui/backends/imgui_impl_opengl3.cpp
        external/implot/implot.cpp
        external/implot/implot_items.cpp)
target_include_directories(imgui SYSTEM PUBLIC
        external/imgui
        external/imgui/backends
        external/implot)
target_link_libraries(imgui PUBLIC PkgConfig::GLFW OpenGL::GL)
pkg_check_modules(RTLSDR REQUIRED IMPORTED_TARGET librtlsdr)
pkg_check_modules(FFTW IMPORTED_TARGET fftw3f)

add_subdirectory(src)
