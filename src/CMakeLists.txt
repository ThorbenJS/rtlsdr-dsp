# The one program. Add each new .cc file to this list.
add_executable(dsp
        main.cpp
        device.cpp
        sample_stream.cpp
        miniaudio.cpp
        sample_radio.cpp
        sample_radio.h
        iq_converter.cpp
        iq_converter.h
        frequency_shifter.cpp
        frequency_shifter.h
        signal_visualizer.cpp
        signal_visualizer.h
        filter.cpp
        filter.h
        utility.cpp
        utility.h
        buffer_queue.cpp
        buffer_queue.h
        options.h
        options.cpp
        demodulator.cpp
        demodulator.h
)

# Headers are included by their path from the repo root: #include "src/device.h"
target_include_directories(dsp PRIVATE ${PROJECT_SOURCE_DIR})

# Third-party headers copied into the repo: #include "miniaudio.h"
# SYSTEM hides their warnings so -Wall/-Wpedantic only report on our code.
target_include_directories(dsp SYSTEM PRIVATE ${PROJECT_SOURCE_DIR}/external)

# Threads: std::thread/jthread and miniaudio's audio thread.
# CMAKE_DL_LIBS + m: miniaudio loads audio backends with dlopen and uses libm.
find_package(Threads REQUIRED)

# imgui: Dear ImGui + ImPlot + GLFW/OpenGL3 backends (brings GLFW and OpenGL along).
# Add PkgConfig::FFTW (single-precision fftw3f) once the code needs FFTs.
target_link_libraries(dsp PRIVATE
        dsp_options
        imgui
        PkgConfig::RTLSDR
        Threads::Threads
        ${CMAKE_DL_LIBS}
        m)

# Put the binary at build/<preset>/dsp.
set_target_properties(dsp PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
