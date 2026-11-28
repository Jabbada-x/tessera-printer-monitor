#include "printer_monitor.h"
#include "readings.h"

#include <array>
#include <cstdio>

namespace esphome::printer_monitor {
using tessera::Font;
using tessera::Tone;
namespace ui = tessera::ui;

namespace {

constexpr std::array<const char *, 6> temperature_keys{
    "bed", "tool_1", "tool_2", "tool_3", "tool_4", "chamber"};

const char *unit(JsonVariantConst entity) {
  return entity["attributes"]["unit_of_measurement"] | "";
}

std::string fit(std::string text, Font font, int width) {
  if (!ui::covers(text, font)) return "—";
  if (ui::text_width(text, font) <= width) return text;
  do {
    size_t end = text.size() - 1;
    while (end && (static_cast<unsigned char>(text[end]) & 0xC0) == 0x80) --end;
    text.resize(end);
  } while (!text.empty() && ui::text_width(text + "…", font) > width);
  return text + "…";
}

void show(lv_obj_t *object, bool visible) {
  if (visible) lv_obj_clear_flag(object, LV_OBJ_FLAG_HIDDEN);
  else lv_obj_add_flag(object, LV_OBJ_FLAG_HIDDEN);
}

struct Bar {
  lv_obj_t *track{};
  lv_obj_t *fill{};

  void create(lv_obj_t *parent) {
    track = ui::block(parent, theme::TRACK);
    lv_obj_set_style_pad_all(track, 0, 0);
    fill = ui::block(track, theme::ACCENT);
  }

  void paint(int x, int y, int width, int height, double fraction, Tone tone) const {
    lv_obj_set_pos(track, x, y);
    lv_obj_set_size(track, width, height);
    const int active = std::isfinite(fraction)
        ? static_cast<int>(std::lround(width * std::clamp(fraction, 0.0, 1.0))) : 0;
    show(fill, active > 0);
    if (active > 0) lv_obj_set_size(fill, active, height);
    ui::set_fill(track, Tone::NORMAL, theme::TRACK);
    ui::set_fill(fill, tone, theme::ACCENT);
  }
};

struct Temperature {
  lv_obj_t *label{};
  Bar bar;
  tessera::Text reading;
  double fraction = missing;
};

class PrinterTile : public tessera::Tile {
 public:
  explicit PrinterTile(const tessera::Plugin *plugin) : plugin_(plugin) {}

  void create(const tessera::TileContext &context) override {
    width_ = context.width;
    height_ = context.height;
    configured_ = selected(context, "status");
    compact_ = context.columns == 1 && context.rows == 1;
    const int body = ui::line_height(Font::BODY);
    const int gap = ui::px(6);
    const int header = ui::line_height(Font::TITLE) +
        std::max(ui::line_height(Font::VALUE), ui::line_height(Font::TITLE)) + 2 * gap + ui::px(10);
    // Reserve room for all detail lines and three rows of temperatures before enlarging the header.
    const int details = 3 * (body + gap) + 3 * (body + gap + ui::px(3) + ui::px(7));
    large_ = !compact_ && thermal_columns() >= 2 && height_ >= header + details;
    status_ = ui::label(context.parent, Font::BODY, theme::INK);
    progress_ = ui::label(context.parent, Font::BODY, theme::INK);
    progress_bar_.create(context.parent);

    if (!compact_) {
      if (large_ && context.name && *context.name) {
        title_ = ui::label(context.parent, Font::TITLE, theme::INK);
        title_text_ = context.name;
      }
      if (selected(context, "remaining"))
        remaining_ = ui::label(context.parent, Font::BODY, theme::INK);
      if (selected(context, "file"))
        file_ = ui::label(context.parent, Font::BODY, theme::MUTED);
      if (selected(context, "layer"))
        layer_ = ui::label(context.parent, Font::BODY, theme::MUTED);
      for (size_t i = 0; i < temperatures_.size(); ++i) {
        if (!selected(context, temperature_keys[i])) continue;
        temperatures_[i].label = ui::label(context.parent, Font::BODY, theme::INK);
        temperatures_[i].bar.create(context.parent);
      }
    }
    paint();
  }

  void on_state(JsonObjectConst data) override {
    JsonVariantConst entities = data["entities"];
    const char *raw = entities["status"]["state"] | "";
    const char *key = status_key(raw, configured_);
    status_text_ = key ? plugin_->text(key) : raw;
    tone_ = Tone::NORMAL;
    if (key && std::strcmp(key, "completed") == 0) tone_ = Tone::GOOD;
    if (key && (std::strcmp(key, "paused") == 0 || std::strcmp(key, "heating") == 0)) tone_ = Tone::BUSY;
    if (key && std::strcmp(key, "error") == 0) tone_ = Tone::ALERT;
    progress_value_ = progress_percent(entities["progress"]["state"] | "", unit(entities["progress"]));

    if (remaining_) {
      remaining_text_.clear();
      const double minutes = remaining_minutes(entities["remaining"]["state"] | "", unit(entities["remaining"]));
      if (std::isfinite(minutes)) {
        const int total = static_cast<int>(minutes);
        char time[32];
        if (total >= 60) snprintf(time, sizeof(time), "%d h %02d min", total / 60, total % 60);
        else snprintf(time, sizeof(time), "%d min", total);
        remaining_text_ = std::string(plugin_->text("remaining")) + " " + time;
      }
    }
    if (file_) {
      const char *name = entities["file"]["state"] | "";
      file_text_ = std::strcmp(name, "unknown") && std::strcmp(name, "unavailable") ? name : "";
    }
    if (layer_) {
      layer_text_.clear();
      const double current = number(entities["layer"]["state"] | "");
      const double total = number(entities["layers"]["state"] | "");
      if (valid_layer(current)) {
        layer_text_ = std::string(plugin_->text("layer")) + " " + std::to_string(static_cast<int>(current));
        if (valid_layer(total) && total > 0 && total >= current)
          layer_text_ += " / " + std::to_string(static_cast<int>(total));
      }
    }
    for (size_t i = 0; i < temperatures_.size(); ++i) {
      auto &temperature = temperatures_[i];
      if (!temperature.label) continue;
      auto entity = entities[temperature_keys[i]];
      const double value = number(entity["state"] | "");
      const double degrees = celsius(value, unit(entity));
      temperature.reading = plugin_->text(temperature_keys[i]);
      temperature.reading += " ";
      temperature.fraction = degrees / 300;
      if (std::isfinite(degrees) && degrees >= -273.15 && degrees <= 1000) {
        char reading[32];
        snprintf(reading, sizeof(reading), "%.0f %s", value, unit(entity));
        temperature.reading += reading;
      } else {
        temperature.reading += "—";
        temperature.fraction = missing;
      }
    }
    paint();
  }

  void on_theme() override { paint(); }

 private:
  static bool selected(const tessera::TileContext &context, const char *key) {
    return *(context.options[key] | "") != '\0';
  }

  static bool valid_layer(double value) {
    return value >= 0 && value <= 1000000 && std::floor(value) == value;
  }

  int thermal_columns() const {
    const int gap = ui::px(10);
    int min_cell = ui::px(98);
    for (const char *key : temperature_keys) {
      const std::string sample = std::string(plugin_->text(key)) + " 1832 °F";
      min_cell = std::max(min_cell, ui::text_width(sample, Font::BODY) + ui::px(3));
    }
    return std::clamp((width_ + gap) / (min_cell + gap), 1, 3);
  }

  static void label(lv_obj_t *object, const std::string &text, Font font, int x, int y, int width,
                    bool centered = false) {
    ui::set_font(object, font);
    lv_obj_set_pos(object, x, y);
    lv_obj_set_size(object, width, ui::line_height(font));
    lv_obj_set_style_text_align(object, centered ? LV_TEXT_ALIGN_CENTER : LV_TEXT_ALIGN_LEFT, 0);
    ui::set_text(object, fit(text, font, width));
  }

  void paint() {
    const int line = ui::line_height(Font::BODY);
    const int gap = ui::px(large_ ? 6 : 3);
    const int bar_height = ui::px(compact_ ? 4 : large_ ? 10 : 7);
    const int title_height = title_ ? ui::line_height(Font::TITLE) + gap : 0;
    const auto status = status_text_.empty()
        ? std::string(plugin_->text(configured_ ? "unknown" : "select_status")) : std::string(status_text_.c_str());

    char percentage[16] = "—";
    if (std::isfinite(progress_value_)) {
      // Keep unfinished prints below 100% even when the last fraction is close to completion.
      const int whole = progress_value_ < 100 ? std::min(99, static_cast<int>(std::lround(progress_value_))) : 100;
      snprintf(percentage, sizeof(percentage), "%d%%", whole);
    }

    const bool inline_header = !compact_ && width_ >= ui::px(108);
    const int status_room = inline_header
        ? width_ - ui::text_width("100%", large_ ? Font::VALUE : Font::HEADLINE) - gap - ui::px(2)
        : width_;
    Font status_font = Font::BODY;
    for (auto candidate : {Font::TITLE, Font::BODY_LARGE}) {
      const int status_height = ui::line_height(candidate);
      const int header = inline_header ? std::max(status_height, line) : status_height + line;
      if (ui::text_width(status, candidate) <= status_room &&
          title_height + header + gap + bar_height <= height_) {
        status_font = candidate;
        break;
      }
    }
    const int status_line = ui::line_height(status_font);
    Font value_font = Font::BODY;
    if (compact_ || inline_header) {
      for (auto candidate : {large_ ? Font::VALUE : Font::HEADLINE, Font::TITLE, Font::BODY}) {
        const int text_room = inline_header ? width_ / 2 : width_;
        const int header = inline_header ? std::max(status_line, ui::line_height(candidate))
                                         : status_line + ui::line_height(candidate);
        if (ui::text_width("100%", candidate) <= text_room &&
            title_height + header + gap + bar_height <= height_) {
          value_font = candidate;
          break;
        }
      }
    }
    const int value_line = ui::line_height(value_font);
    const int header_height = inline_header ? std::max(status_line, value_line) : status_line + value_line;
    const int top = compact_ ? std::max(0, (height_ - header_height - gap - bar_height) / 2) : title_height;
    if (title_) {
      label(title_, title_text_.c_str(), Font::TITLE, 0, 0, width_);
      ui::set_color(title_, theme::INK);
    }
    if (inline_header) {
      const int percent_width = ui::text_width(percentage, value_font) + ui::px(2);
      label(status_, status, status_font, 0, top + (header_height - status_line) / 2,
            width_ - percent_width - gap);
      label(progress_, percentage, value_font, width_ - percent_width,
            top + (header_height - value_line) / 2, percent_width);
    } else {
      label(status_, status, status_font, 0, top, width_, compact_);
      label(progress_, percentage, value_font, 0, top + status_line, width_, compact_);
    }
    ui::set_color(status_, theme::INK);
    ui::set_color(progress_, theme::INK);
    int y = top + header_height + gap;
    progress_bar_.paint(0, y, width_, bar_height, progress_value_ / 100, tone_);
    y += bar_height;

    auto detail = [&](lv_obj_t *object, const tessera::Text &text, theme::Role role) {
      if (!object) return;
      const bool visible = !text.empty() && y + gap + line <= height_;
      show(object, visible);
      if (!visible) return;
      y += gap;
      label(object, text.c_str(), Font::BODY, 0, y, width_);
      ui::set_color(object, role);
      y += line;
    };
    detail(remaining_, remaining_text_, theme::INK);
    detail(file_, file_text_, theme::MUTED);
    detail(layer_, layer_text_, theme::MUTED);

    const int column_gap = ui::px(10);
    const int columns = thermal_columns();
    const int cell_width = (width_ - (columns - 1) * column_gap) / columns;
    const int track_height = ui::px(3);
    const int row_height = line + gap + track_height;
    const int row_gap = ui::px(7);
    int placed = 0;
    for (auto &temperature : temperatures_) {
      if (!temperature.label) continue;
      const int row_y = y + row_gap + placed / columns * (row_height + row_gap);
      const int x = (placed % columns) * (cell_width + column_gap);
      ++placed;
      const bool visible = !temperature.reading.empty() && row_y + row_height <= height_;
      show(temperature.label, visible);
      show(temperature.bar.track, visible);
      if (!visible) continue;
      label(temperature.label, temperature.reading.c_str(), Font::BODY, x, row_y, cell_width);
      ui::set_color(temperature.label, theme::INK);
      temperature.bar.paint(x, row_y + line + gap, cell_width, track_height, temperature.fraction, Tone::BUSY);
    }
  }

  const tessera::Plugin *plugin_;
  int width_{}, height_{};
  bool compact_{}, large_{}, configured_{};
  Tone tone_ = Tone::NORMAL;
  double progress_value_ = missing;
  tessera::Text title_text_, status_text_, remaining_text_, file_text_, layer_text_;
  lv_obj_t *title_{}, *status_{}, *progress_{}, *remaining_{}, *file_{}, *layer_{};
  Bar progress_bar_;
  std::array<Temperature, temperature_keys.size()> temperatures_;
};

}  // namespace

void PrinterMonitor::setup() {
  add_tile("printer", [this]() { return new PrinterTile(this); });
}

}  // namespace esphome::printer_monitor
