#include "../components/printer_monitor/readings.h"

#include <cassert>

using namespace esphome::printer_monitor;

int main() {
  assert(progress_percent("0", "%") == 0);
  assert(progress_percent("63.7", "%") == 63.7);
  assert(progress_percent("100", "") == 100);
  assert(std::isnan(progress_percent("unavailable", "%")));
  assert(std::isnan(progress_percent("99oops", "%")));
  assert(std::isnan(progress_percent("101", "%")));
  assert(std::isnan(progress_percent("0.6", "mm")));
  assert(std::isnan(number("nan")));
  assert(std::isnan(number("1e3000")));
  assert(remaining_minutes("5021", "s") == 84);
  assert(remaining_minutes("0", "s") == 0);
  assert(remaining_minutes("1", "s") == 1);
  assert(remaining_minutes("24", "min") == 24);
  assert(remaining_minutes("1.5", "h") == 90);
  assert(std::isnan(remaining_minutes("12", "")));
  assert(std::isnan(remaining_minutes("-1", "s")));
  assert(celsius(392, "°F") == 200);
  assert(celsius(213, "°C") == 213);
  assert(celsius(273.15, "K") == 0);
  assert(std::isnan(celsius(30, "")));
  assert(std::strcmp(status_key("PRINTING", true), "printing") == 0);
  assert(std::strcmp(status_key("busy", true), "busy") == 0);
  assert(std::strcmp(status_key("calibrate_doing", true), "calibrating") == 0);
  assert(std::strcmp(status_key("pause", true), "paused") == 0);
  assert(std::strcmp(status_key("cancel", true), "cancelled") == 0);
  assert(std::strcmp(status_key("unavailable", true), "offline") == 0);
  assert(std::strcmp(status_key("", false), "select_status") == 0);
  assert(!status_key("filament_check", true));
}
