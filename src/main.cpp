// Streams samples from the RTL-SDR and prints signal power.

#include <thread>
#include <GLFW/glfw3.h>

#include "buffer_queue.h"
#include "device.h"
#include "iq_converter.h"
#include "options.h"
#include "sample_stream.h"
#include "frequency_shifter.h"
#include "filter.h"
#include "demodulator.h"
#include "imgui/imgui.h"
#include "imgui/backends/imgui_impl_glfw.h"
#include "imgui/backends/imgui_impl_opengl3.h"
#include "implot/implot.h"


int main(int argc, char** argv) {
  // first parse program input.
  int exit_code = 0;
  auto options = ParseOptions(argc, argv, exit_code);
  if (!options) {
    return exit_code;
  }

  // after the parsing succeeds, set up the device.
  Device dongle{0};
  dongle.Open();
  std::cout << "Current device:\n" << dongle.GetProduct() << "\n";

  // get the options.
  auto center_hz = dongle.GetCenterFreq();
  auto source_hz = options->source_hz_;
  auto success = dongle.SetSampleRate(2'400'000);
  auto sample_rate = dongle.GetSampleRate();
  auto decimation_count = sample_rate / (sample_rate / options->kAudioRateHz);

  // init DSP chain.
  SampleStream stream{dongle};
  IqConverter iq_converter{};
  FrequencyShifter frequency_shifter{center_hz, source_hz, sample_rate};
  const auto taps = FIRfilter::MakeLowPass(199, 240'000, 2'400'000);
  FIRfilter filter1{taps};
  Demodulator demodulator;


  std::jthread thread_stream([&] { stream.Start(); });

  std::jthread thread_dsp([&] {
    // pop the newest raw sample buffer into a vector.
    std::vector<uint8_t> raw;
    while (stream.GetQueue().Pop(raw)) {
      auto converted = iq_converter.Process(raw);
      frequency_shifter.Process(converted); // doesn't return anything just overwrites.
      auto filtered = filter1.Process(converted);
      demodulator.Process(filtered);
      

    }

  });

  if (!glfwInit()) {
    return 1;
  }
  GLFWwindow* window = glfwCreateWindow(1280, 720, "dsp", nullptr, nullptr);
  if (window == nullptr) {
    glfwTerminate();
    return 1;
  }
  glfwMakeContextCurrent(window);
  glfwSwapInterval(1);

  ImGui::CreateContext();
  ImPlot::CreateContext();
  ImGui_ImplGlfw_InitForOpenGL(window, true);
  ImGui_ImplOpenGL3_Init("#version 130");

  while (!glfwWindowShouldClose(window)) {
    glfwPollEvents();
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    ImGui::Begin("filter");
    if (ImPlot::BeginPlot("taps")) {
      ImPlot::PlotStems("h[k]", taps.data(), static_cast<int>(taps.size()));
      ImPlot::EndPlot();
    }
    ImGui::End();

    ImGui::Render();
    int width = 0, height = 0;
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    glfwSwapBuffers(window);
  }

  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImPlot::DestroyContext();
  ImGui::DestroyContext();
  glfwDestroyWindow(window);
  glfwTerminate();

}
