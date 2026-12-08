#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include <array>
#include <memory>
#include <vector>

namespace ui {

struct ColorPreset {
    juce::String name;

    // live9 风格核心色
    juce::Colour green_bg;       // #99a196 主背景
    juce::Colour light_green_bg; // #c1cac2 下拉框/滑块背景
    juce::Colour black_bg;       // #161820 图表黑色背景/文字
    juce::Colour line_fore;      // #d64800 图表线
    juce::Colour dial_fore;      // #cc5100 旋钮
    juce::Colour active_bg;      // #c6cd00 开关开/选中
    juce::Colour inactive_bg;    // #778592 开关关/未选中
    juce::Colour orange_fore;    // #f5b126 滑块前景

    // 语义色（散落硬编码归一化）
    juce::Colour white_fore;     // 深色背景上的文字/图形
    juce::Colour curve_bg;       // 曲线编辑器背景
    juce::Colour curve_fore;     // 曲线主描边
    juce::Colour curve_fore_alt; // 曲线内描边
    juce::Colour grid_fore;      // 网格/刻度线
    juce::Colour marker_fore;    // 范围标记线
    juce::Colour warning_fore;   // 警告色
};

namespace detail {
inline const ColorPreset& MakeDefaultPreset() {
    static const ColorPreset preset = [] {
        ColorPreset p;
        p.name = "default";
        p.green_bg = {153, 161, 150};
        p.light_green_bg = {193, 202, 194};
        p.black_bg = {22, 27, 32};
        p.line_fore = {214, 72, 0};
        p.dial_fore = {204, 81, 0};
        p.active_bg = {198, 205, 0};
        p.inactive_bg = {119, 133, 146};
        p.orange_fore = {0xf5, 0xb1, 0x26};
        p.white_fore = juce::Colours::white;
        p.curve_bg = juce::Colours::darkgrey;
        p.curve_fore = juce::Colours::darkgreen;
        p.curve_fore_alt = juce::Colours::lightgreen;
        p.grid_fore = juce::Colours::grey;
        p.marker_fore = juce::Colours::lightblue;
        p.warning_fore = juce::Colours::red;
        return p;
    }();
    return preset;
}

inline const ColorPreset& MakeLive10Preset() {
    static const ColorPreset preset = [] {
        ColorPreset p;
        p.name = "Live10";
        p.green_bg = {168, 168, 168};
        p.light_green_bg = {229, 229, 229};
        p.black_bg = {13, 13, 13};
        p.line_fore = {3, 181, 194};
        p.dial_fore = {0, 238, 255};
        p.active_bg = {255, 185, 1};
        p.inactive_bg = {214, 214, 214};
        p.orange_fore = {0, 202, 219};
        p.white_fore = {255, 255, 255};
        p.curve_bg = {13, 13, 13};
        p.curve_fore = {3, 181, 194};
        p.curve_fore_alt = {3, 181, 194};
        p.grid_fore = {52, 52, 52};
        p.marker_fore = {52, 52, 52};
        p.warning_fore = {255, 0, 0};
        return p;
    }();
    return preset;
}

inline const ColorPreset& MakeLive9Preset() {
    static const ColorPreset preset = [] {
        ColorPreset p;
        p.name = "Live9";
        p.green_bg = {141, 141, 141};
        p.light_green_bg = {191, 192, 192};
        p.black_bg = {24, 30, 34};
        p.line_fore = {247, 107, 2};
        p.dial_fore = {225, 100, 17};
        p.active_bg = {255, 207, 7};
        p.inactive_bg = {153, 153, 153};
        p.orange_fore = {224, 125, 57};
        p.white_fore = {255, 255, 255};
        p.curve_bg = {13, 13, 13};
        p.curve_fore = {3, 181, 194};
        p.curve_fore_alt = {3, 181, 194};
        p.grid_fore = {52, 52, 52};
        p.marker_fore = {52, 52, 52};
        p.warning_fore = {255, 0, 0};
        return p;
    }();
    return preset;
}
} // namespace detail

// ---------------------------------------------------------------------------
// 运行时色板
// ---------------------------------------------------------------------------
inline juce::Colour green_bg = detail::MakeDefaultPreset().green_bg;
inline juce::Colour light_green_bg = detail::MakeDefaultPreset().light_green_bg;
inline juce::Colour black_bg = detail::MakeDefaultPreset().black_bg;
inline juce::Colour line_fore = detail::MakeDefaultPreset().line_fore;
inline juce::Colour dial_fore = detail::MakeDefaultPreset().dial_fore;
inline juce::Colour active_bg = detail::MakeDefaultPreset().active_bg;
inline juce::Colour inactive_bg = detail::MakeDefaultPreset().inactive_bg;
inline juce::Colour orange_fore = detail::MakeDefaultPreset().orange_fore;
inline juce::Colour white_fore = detail::MakeDefaultPreset().white_fore;
inline juce::Colour curve_bg = detail::MakeDefaultPreset().curve_bg;
inline juce::Colour curve_fore = detail::MakeDefaultPreset().curve_fore;
inline juce::Colour curve_fore_alt = detail::MakeDefaultPreset().curve_fore_alt;
inline juce::Colour grid_fore = detail::MakeDefaultPreset().grid_fore;
inline juce::Colour marker_fore = detail::MakeDefaultPreset().marker_fore;
inline juce::Colour warning_fore = detail::MakeDefaultPreset().warning_fore;

class ColorPresetManager {
public:
    struct ColorField {
        const char* key;
        const char* label;
        juce::Colour ColorPreset::* member;
        juce::Colour* current;
    };

    inline static constexpr std::array<ColorField, 15> kColorFields{{
        {"green_bg", "Main background", &ColorPreset::green_bg, &ui::green_bg},
        {"light_green_bg", "Control background", &ColorPreset::light_green_bg, &ui::light_green_bg},
        {"black_bg", "Chart background / text", &ColorPreset::black_bg, &ui::black_bg},
        {"line_fore", "Chart line", &ColorPreset::line_fore, &ui::line_fore},
        {"dial_fore", "Dial", &ColorPreset::dial_fore, &ui::dial_fore},
        {"active_bg", "Active control", &ColorPreset::active_bg, &ui::active_bg},
        {"inactive_bg", "Inactive control", &ColorPreset::inactive_bg, &ui::inactive_bg},
        {"orange_fore", "Slider fill", &ColorPreset::orange_fore, &ui::orange_fore},
        {"white_fore", "Light foreground", &ColorPreset::white_fore, &ui::white_fore},
        {"curve_bg", "Curve background", &ColorPreset::curve_bg, &ui::curve_bg},
        {"curve_fore", "Curve line", &ColorPreset::curve_fore, &ui::curve_fore},
        {"curve_fore_alt", "Alternate curve line", &ColorPreset::curve_fore_alt, &ui::curve_fore_alt},
        {"grid_fore", "Grid", &ColorPreset::grid_fore, &ui::grid_fore},
        {"marker_fore", "Range markers", &ColorPreset::marker_fore, &ui::marker_fore},
        {"warning_fore", "Warning", &ColorPreset::warning_fore, &ui::warning_fore},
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
        auto file = MakeConfigFile();
        auto& props = file->getAllProperties();
        for (const auto& field : kColorFields) {
            props.set(field.key, (preset.*(field.member)).toString().paddedLeft('0', 8));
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

            auto file = MakeConfigFile();
            for (const auto& field : kColorFields) {
                ApplyOverride(*file, field);
            }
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

    static void ApplyOverride(const juce::PropertiesFile& file, const ColorField& field) {
        auto hex = file.getValue(field.key).trim();
        if (hex.startsWithChar('#')) {
            hex = hex.substring(1);
        }
        if ((hex.length() == 6 || hex.length() == 8) && hex.containsOnly("0123456789abcdefABCDEF")) {
            *field.current = juce::Colour::fromString(hex);
        }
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
