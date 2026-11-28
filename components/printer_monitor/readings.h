#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <string>

namespace esphome::printer_monitor {

inline constexpr double missing = std::numeric_limits<double>::quiet_NaN();

inline double number(const char *state) {
  if (!state) return missing;
  char *end;
  const double value = std::strtod(state, &end);
  if (end == state || !std::isfinite(value)) return missing;
  while (std::isspace(static_cast<unsigned char>(*end))) ++end;
  return *end == '\0' ? value : missing;
}

inline double progress_percent(const char *state, const char *unit) {
  const double value = number(state);
  return (!*unit || std::strcmp(unit, "%") == 0) && value >= 0 && value <= 100 ? value : missing;
}

inline double remaining_minutes(const char *state, const char *unit) {
  const double value = number(state);
  if (!(value >= 0)) return missing;
  double minutes = missing;
  if (std::strcmp(unit, "s") == 0) minutes = value / 60;
  if (std::strcmp(unit, "min") == 0) minutes = value;
  if (std::strcmp(unit, "h") == 0) minutes = value * 60;
  return minutes <= 365 * 24 * 60 ? std::ceil(minutes) : missing;
}

inline double celsius(double value, const char *unit) {
  if (std::strcmp(unit, "°C") == 0) return value;
  if (std::strcmp(unit, "°F") == 0) return (value - 32) * 5 / 9;
  if (std::strcmp(unit, "K") == 0) return value - 273.15;
  return missing;
}

inline const char *status_key(const char *state, bool configured) {
  if (!configured) return "select_status";
  if (!state || !*state) return "unknown";
  std::string key(state);
  std::transform(key.begin(), key.end(), key.begin(), [](unsigned char c) { return std::tolower(c); });
  if (key == "unavailable" || key == "offline" || key == "disconnected") return "offline";
  if (key == "unknown") return "unknown";
  if (key == "printing" || key == "running" || key == "building") return "printing";
  if (key == "busy") return "busy";
  if (key == "calibrate_doing" || key == "calibrating") return "calibrating";
  if (key == "paused" || key == "pause") return "paused";
  if (key == "pausing") return "pausing";
  if (key == "idle" || key == "standby" || key == "operational") return "idle";
  if (key == "ready") return "ready";
  if (key == "completed" || key == "complete" || key == "finished") return "completed";
  if (key == "error" || key == "failed" || key == "fault") return "error";
  if (key == "heating" || key == "preheating") return "heating";
  if (key == "preparing" || key == "starting") return "preparing";
  if (key == "cancel" || key == "cancelled" || key == "canceled" || key == "aborted") return "cancelled";
  if (key == "canceling" || key == "cancelling") return "canceling";
  if (key == "loading" || key == "downloading" || key == "sending" || key == "unzipping") return "loading";
  if (key == "cloud_slicing" || key == "slicing") return "slicing";
  return nullptr;
}

}  // namespace esphome::printer_monitor
