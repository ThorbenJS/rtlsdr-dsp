# The one program. Add each new .cc file to this list.
add_executable(dsp
  main.cc
  device.cc
  sample_stream.cc
        miniaudio.cc
        sample_radio.cc
        sample_radio.h
        iq_converter.cc
        iq_converter.h
        frequency_shifter.cc
        frequency_shifter.h
        signal_visualizer.cc
        signal_visualizer.h
        low_pass_filter.cc
        low_pass_filter.h
        utility.cc
        utility.h
)

# Headers are included by their path from the repo root: #include "src/device.h"
target_include_directories(dsp PRIVATE ${PROJECT_SOURCE_DIR})

# Third-party headers copied into the repo: #include "miniaudio.h"
# SYSTEM hides their warnings so -Wall/-Wpedantic only report on our code.
target_include_directories(dsp SYSTEM PRIVATE ${PROJECT_SOURCE_DIR}/external)

# Add PkgConfig::FFTW (single-precision fftw3f) once the code needs FFTs.
target_link_libraries(dsp PRIVATE dsp_options PkgConfig::RTLSDR)

# Put the binary at build/<preset>/dsp.
set_target_properties(dsp PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
