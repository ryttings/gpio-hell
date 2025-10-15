#include <gpiod.hpp>

using offset = gpiod::line::offset;
using value = gpiod::line::value;

void setPin(gpiod::chip& chip, offset line, value val) {
  auto request = chip.prepare_request(); // We're gonna do something. Just wait.
  auto config = gpiod::line_config();    // Ok this is the arguments (?) to the
                                         // thing we're gonna do just wait?
  auto pinSettings = gpiod::line_settings();

  // If we want to set every pin
  // for (const auto pin : gpiod::line::offsets()) {
  //   config.add_line_settings(pin, pinSettings);
  // }

  pinSettings.set_output_value(val);
  config.add_line_settings(line, pinSettings);

  request.set_line_config(config);
  request.do_request();
  std::cout << "Yay you did it\n";
  // fuck yeah
}

void doStuff(const std::filesystem::path &path) {

  constexpr static auto myPin = 22;

  auto chip = gpiod::chip(path); // open the chip. Stop. having it be closed.

  setPin(chip, offset(myPin), value::ACTIVE);
}

int main(int argc, char *argv[]) { 
  doStuff("/dev/gpiochip0");
  return 0; }
