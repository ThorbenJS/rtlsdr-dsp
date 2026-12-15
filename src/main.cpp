// Streams samples from the RTL-SDR and prints signal power.

#include "options.h"


int main(int argc, char** argv) {
  int exit_code = 0;
  auto options = ParseOptions(argc, argv, exit_code);
  if (!options) {
    return exit_code;
  }
}
