#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include <array>
#include <memory>
#include <optional>
#include <vector>

namespace ui {

struct ColorPreset {
    juce::String name;

    juce::Colour main_background;
    juce::Colour control_background;
    juce::Colour chart_background;
    juce::Colour text;
    juce::Colour chart_line;
    juce::Colour dial;
    juce::Colour active_control;
    juce::Colour inactive_control;
    juce::Colour slider_fill;
    juce::Colour light_foreground;
    juce::Colour curve_background;
    juce::Colour curve_line;
    juce::Colour alternate_curve_line;
    juce::Colour grid;
    juce::Colour range_markers;
    juce::Colour warning;
};

namespace detail {
inline const ColorPreset& MakeDefaultPreset() {
    static const ColorPreset preset = [] {
        ColorPreset p;
        p.name = "default";
        p.main_background = {153, 161, 150};
        p.control_background = {193, 202, 194};
        p.chart_background = {22, 27, 32};
        p.text = p.chart_background;
        p.chart_line = {214, 72, 0};
        p.dial = {204, 81, 0};
        p.active_control = {198, 205, 0};
        p.inactive_control = {119, 133, 146};
        p.slider_fill = {0xf5, 0xb1, 0x26};
        p.light_foreground = juce::Colours::white;
        p.curve_background = juce::Colours::darkgrey;
        p.curve_line = juce::Colours::darkgreen;
        p.alternate_curve_line = juce::Colours::lightgreen;
        p.grid = juce::Colours::grey;
        p.range_markers = juce::Colours::lightblue;
        p.warning = juce::Colours::red;
        return p;
    }();
    return preset;
}

inline const ColorPreset& MakeLive10Preset() {
    static const ColorPreset preset = [] {
        ColorPreset p;
        p.name = "Live10";
        p.main_background = {168, 168, 168};
        p.control_background = {229, 229, 229};
        p.chart_background = {13, 13, 13};
        p.text = p.chart_background;
        p.chart_line = {3, 181, 194};
        p.dial = {0, 238, 255};
        p.active_control = {255, 185, 1};
        p.inactive_control = {214, 214, 214};
        p.slider_fill = {0, 202, 219};
        p.light_foreground = {255, 255, 255};
        p.curve_background = {13, 13, 13};
        p.curve_line = {3, 181, 194};
        p.alternate_curve_line = {3, 181, 194};
        p.grid = {52, 52, 52};
        p.range_markers = {52, 52, 52};
        p.warning = {255, 0, 0};
        return p;
    }();
    return preset;
}

inline const ColorPreset& MakeLive9Preset() {
    static const ColorPreset preset = [] {
        ColorPreset p;
        p.name = "Live9";
        p.main_background = {141, 141, 141};
        p.control_background = {191, 192, 192};
        p.chart_background = {24, 30, 34};
        p.text = p.chart_background;
        p.chart_line = {247, 107, 2};
        p.dial = {225, 100, 17};
        p.active_control = {255, 207, 7};
        p.inactive_control = {153, 153, 153};
        p.slider_fill = {224, 125, 57};
        p.light_foreground = {255, 255, 255};
        p.curve_background = {13, 13, 13};
        p.curve_line = {3, 181, 194};
        p.alternate_curve_line = {3, 181, 194};
        p.grid = {52, 52, 52};
        p.range_markers = {52, 52, 52};
        p.warning = {255, 0, 0};
        return p;
    }();
    return preset;
}
} // namespace detail

inline juce::Colour main_background = detail::MakeDefaultPreset().main_background;
inline juce::Colour control_background = detail::MakeDefaultPreset().control_background;
inline juce::Colour chart_background = detail::MakeDefaultPreset().chart_background;
inline juce::Colour text = detail::MakeDefaultPreset().text;
inline juce::Colour chart_line = detail::MakeDefaultPreset().chart_line;
inline juce::Colour dial = detail::MakeDefaultPreset().dial;
inline juce::Colour active_control = detail::MakeDefaultPreset().active_control;
inline juce::Colour inactive_control = detail::MakeDefaultPreset().inactive_control;
inline juce::Colour slider_fill = detail::MakeDefaultPreset().slider_fill;
inline juce::Colour light_foreground = detail::MakeDefaultPreset().light_foreground;
inline juce::Colour curve_background = detail::MakeDefaultPreset().curve_background;
inline juce::Colour curve_line = detail::MakeDefaultPreset().curve_line;
inline juce::Colour alternate_curve_line = detail::MakeDefaultPreset().alternate_curve_line;
inline juce::Colour grid = detail::MakeDefaultPreset().grid;
inline juce::Colour range_markers = detail::MakeDefaultPreset().range_markers;
inline juce::Colour warning = detail::MakeDefaultPreset().warning;

class ColorPresetManager {
    static constexpr const char* kLegacyChartBackground = "black_bg";
    static constexpr const char* kCombinedChartAndText = "Chart background / text";

public:
    struct ColorField {
        const char* legacy_key;
        const char* label;
        juce::Colour ColorPreset::* member;
        juce::Colour* current;
        const char* previous_label;
    };

    inline static constexpr std::array<ColorField, 16> kColorFields{{
        {"green_bg", "Main background", &ColorPreset::main_background, &ui::main_background, nullptr},
        {"light_green_bg", "Control background", &ColorPreset::control_background, &ui::control_background, nullptr},
        {kLegacyChartBackground, "Chart background", &ColorPreset::chart_background, &ui::chart_background,
         kCombinedChartAndText},
        {kLegacyChartBackground, "Text", &ColorPreset::text, &ui::text, kCombinedChartAndText},
        {"line_fore", "Chart line", &ColorPreset::chart_line, &ui::chart_line, nullptr},
        {"dial_fore", "Dial", &ColorPreset::dial, &ui::dial, nullptr},
        {"active_bg", "Active control", &ColorPreset::active_control, &ui::active_control, nullptr},
        {"inactive_bg", "Inactive control", &ColorPreset::inactive_control, &ui::inactive_control, nullptr},
        {"orange_fore", "Slider fill", &ColorPreset::slider_fill, &ui::slider_fill, nullptr},
        {"white_fore", "Light foreground", &ColorPreset::light_foreground, &ui::light_foreground, nullptr},
        {"curve_bg", "Curve background", &ColorPreset::curve_background, &ui::curve_background, nullptr},
        {"curve_fore", "Curve line", &ColorPreset::curve_line, &ui::curve_line, nullptr},
        {"curve_fore_alt", "Alternate curve line", &ColorPreset::alternate_curve_line, &ui::alternate_curve_line, nullptr},
        {"grid_fore", "Grid", &ColorPreset::grid, &ui::grid, nullptr},
        {"marker_fore", "Range markers", &ColorPreset::range_markers, &ui::range_markers, nullptr},
        {"warning_fore", "Warning", &ColorPreset::warning, &ui::warning, nullptr},
    }};

    inline static const juce::String kDefaultPresetName = "default";

    static juce::StringArray GetPresetNames() {
        juce::StringArray names;
        for (const auto& p : GetBuiltInPresets()) {
            names.add(p.name);
        }
        return names;
    }

    /** 按名字取预设；不存在则回退 default */
    static const ColorPreset& GetPreset(const juce::String& name) {
        for (const auto& p : GetBuiltInPresets()) {
            if (p.name == name) {
                return p;
            }
        }
        return GetBuiltInPresets().front();
    }

    static ColorPreset GetCurrentColors() {
        ColorPreset preset;
        for (const auto& field : kColorFields) {
            preset.*(field.member) = *field.current;
        }
        return preset;
    }

    static void ApplyPreset(const ColorPreset& preset) {
        for (const auto& field : kColorFields) {
            *field.current = preset.*(field.member);
        }
    }

    static bool SavePresetToConfig(const ColorPreset& preset) {
        const juce::InterProcessLock::ScopedLockType lock(GetConfigLock());
        if (!lock.isLocked()) {
            return false;
        }
        auto file = MakeConfigFile();
        auto& props = file->getAllProperties();
        for (const auto& field : kColorFields) {
            props.set(field.label, EncodeColor(preset.*(field.member)));
            props.remove(field.legacy_key);
            if (field.previous_label != nullptr) {
                props.remove(field.previous_label);
            }
        }
        props.remove("activePreset");
        file->setNeedsToBeSaved(true);
        return file->saveIfNeeded();
    }

    static void SetPreviewActive(bool active) {
        preview_active_ = active;
    }

    static juce::AudioProcessor& PrepareEditor(juce::AudioProcessor& processor) {
        if (!preview_active_) {
            ApplyPreset(GetPreset(kDefaultPresetName));

            const juce::InterProcessLock::ScopedLockType lock(GetConfigLock());
            auto file = MakeConfigFile();
            LoadColorOverrides(*file, lock.isLocked());
        }
        return processor;
    }

private:
    inline static bool preview_active_ = false;

    static const std::vector<ColorPreset>& GetBuiltInPresets() {
        static const std::vector<ColorPreset> presets = {
            detail::MakeDefaultPreset(),
            detail::MakeLive10Preset(),
            detail::MakeLive9Preset(),
        };
        return presets;
    }

    static juce::String EncodeColor(juce::Colour color) {
        return color.toString().paddedLeft('0', 8);
    }

    static std::optional<juce::Colour> ParseColor(juce::String hex) {
        hex = hex.trim();
        if (hex.startsWithChar('#')) {
            hex = hex.substring(1);
        }
        if ((hex.length() == 6 || hex.length() == 8) && hex.containsOnly("0123456789abcdefABCDEF")) {
            return juce::Colour::fromString(hex);
        }
        return std::nullopt;
    }

    static void LoadColorOverrides(juce::PropertiesFile& file, bool can_migrate) {
        auto& props = file.getAllProperties();
        juce::StringArray migrated_keys;
        for (const auto& field : kColorFields) {
            const bool has_legacy_key = props.containsKey(field.legacy_key);
            const bool has_previous_label = field.previous_label != nullptr && props.containsKey(field.previous_label);
            auto color = ParseColor(props[field.label]);
            if (!color) {
                if (has_previous_label) {
                    color = ParseColor(props[field.previous_label]);
                }
                if (!color && has_legacy_key) {
                    color = ParseColor(props[field.legacy_key]);
                }
                if (color && can_migrate) {
                    props.set(field.label, EncodeColor(*color));
                }
            }
            if (color) {
                *field.current = *color;
                if (can_migrate && has_legacy_key) {
                    migrated_keys.addIfNotAlreadyThere(field.legacy_key);
                }
                if (can_migrate && has_previous_label) {
                    migrated_keys.addIfNotAlreadyThere(field.previous_label);
                }
            }
        }
        if (!migrated_keys.isEmpty()) {
            // Both split colors must read their shared legacy keys before either key is removed.
            for (const auto& key : migrated_keys) {
                props.remove(juce::StringRef{key});
            }
            file.setNeedsToBeSaved(true);
            file.saveIfNeeded();
        }
    }

    static juce::InterProcessLock& GetConfigLock() {
        static juce::InterProcessLock lock(JucePlugin_Manufacturer " color settings");
        return lock;
    }

    /** 厂商级共享配置：所有插件读到同一份文件；临时创建，用完即毁 */
    static std::unique_ptr<juce::PropertiesFile> MakeConfigFile() {
        juce::PropertiesFile::Options options{};
        options.applicationName = JucePlugin_Manufacturer;
        options.filenameSuffix = ".settings";
        options.millisecondsBeforeSaving = 0; // 立即写盘，且不启动 PropertiesFile 内部的 Timer
#if defined(JUCE_LINUX) || defined(JUCE_BSD)
        options.folderName = "~/.config/" JucePlugin_Manufacturer;
#elif defined(JUCE_MAC) || defined(JUCE_IOS)
        options.folderName = JucePlugin_Manufacturer;
#endif
        options.osxLibrarySubFolder = "Application Support";
        options.storageFormat = juce::PropertiesFile::storeAsXML;
        return std::make_unique<juce::PropertiesFile>(options);
    }
};

} // namespace ui
