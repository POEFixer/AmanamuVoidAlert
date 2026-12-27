// Amanamu Void Alert settings: defaults, ranges, JSON persistence and the
// one-time migration of the original plugin's settings.txt. No SDK or ImGui dependency.
#pragma once

#include "Kinds.h"

#include <filesystem>
#include <string>

namespace AmanamuVoid {

struct Color4 {
    float r = 1.0f, g = 1.0f, b = 1.0f, a = 1.0f;
};

namespace Limits {
constexpr float kDistanceMin = 500.0f,   kDistanceMax = 8000.0f;
constexpr float kKeepMin = 1.0f,         kKeepMax = 30.0f;
constexpr float kVanishMin = 0.2f,       kVanishMax = 5.0f;
constexpr float kRingMin = 12.0f,        kRingMax = 80.0f;
constexpr float kLabelMin = 20.0f,       kLabelMax = 140.0f;
constexpr float kMarginMin = 30.0f,      kMarginMax = 160.0f;
constexpr float kScaleMin = 0.6f,        kScaleMax = 2.0f;
constexpr float kOpacityMin = 0.2f,      kOpacityMax = 1.0f;
}

struct Settings {
    // The modifiers a monster is marked for. An unknown bit is never set (Clamp).
    KindSet alertFor = kAllKinds;

    // Detection
    bool  onlyRareOrUnique = true;
    bool  detectByBuff = true;            // Amanamu's Void also by its buff
    float maxDistance = 3500.0f;          // game distance units
    float keepOutOfRangeSeconds = 15.0f;  // since the last pass that found it within maxDistance
    float forgetVanishedSeconds = 1.25f;  // since the game last listed the monster

    // When to show
    bool onlyWhenForeground = true;
    bool hideWhenMenuVisible = false;

    // Marker on the monster
    bool  drawCircle = true;
    float circleRadius = 34.0f;           // pixels at scale 1
    bool  drawLabels = true;
    float labelOffset = 70.0f;            // pixels from the marker centre to the label bottom
    bool  showDistance = true;

    // Edge arrow
    bool  drawArrows = true;
    bool  arrowWhenOnScreen = false;
    float arrowEdgeMargin = 95.0f;        // pixels from the screen edge

    // Look
    Color4 insideColor{ 0.71f, 0.31f, 1.00f, 1.0f };   // Amanamu's Void, in its cloud
    Color4 outsideColor{ 0.31f, 1.00f, 0.47f, 1.0f };  // Amanamu's Void, left its cloud
    Color4 kurgalColor{ 0.31f, 0.78f, 1.00f, 1.0f };
    Color4 ulamanColor{ 1.00f, 0.43f, 0.35f, 1.0f };
    Color4 abyssalColor{ 1.00f, 0.82f, 0.31f, 1.0f };  // every Abyssal modifier
    float  scale = 1.0f;
    float  opacity = 1.0f;

    // Diagnostics
    bool logDetections = false;

    bool AlertsFor(Kind kind) const { return (alertFor & Bit(kind)) != 0; }
    // The kinds a monster is marked for, 0 for none. `mods` are the kinds among its modifiers.
    // `voidBuff` says that it carries the Amanamu's Void buff: that stands for the modifier only
    // when none of its own is an abyss one, since any monster in the cloud can carry it.
    KindSet Shown(KindSet mods, bool voidBuff) const {
        if (mods == 0 && voidBuff && detectByBuff) mods = Bit(Kind::AmanamusVoid);
        return mods & alertFor;
    }
    // Whether the buffs of a monster with these modifiers can change what is shown.
    bool NeedsBuffs(KindSet mods) const {
        return AlertsFor(Kind::AmanamusVoid) &&
               ((mods & Bit(Kind::AmanamusVoid)) != 0 || (mods == 0 && detectByBuff));
    }

    // The colour a kind is marked in; only Amanamu's Void has two.
    const Color4& ColorFor(Kind kind, bool insideCloud) const {
        switch (kind) {
        case Kind::AmanamusVoid:    return insideCloud ? insideColor : outsideColor;
        case Kind::KurgalsLastGasp: return kurgalColor;
        case Kind::UlamansLegion:   return ulamanColor;
        default:                    return abyssalColor;
        }
    }

    void Clamp();
};

bool ParseJson(const std::string& text, Settings& out);
bool ParseLegacy(const std::string& text, Settings& out);
std::string ToJson(const Settings& s);

// Unreadable: a settings file exists but could not be read (held open by another
// program, access denied, oversized). `out` holds the defaults; the caller must
// not write them over the file (see KeepUnreadableCopy).
enum class LoadSource { Json, Legacy, Defaults, CorruptJson, Unreadable };

LoadSource Load(const std::filesystem::path& pluginDir, Settings& out);
// `error` (optional) gets the Windows error (a DWORD) when the file could not be written.
bool Save(const std::filesystem::path& pluginDir, const std::string& json, unsigned long* error = nullptr);
// Best effort: copies an unreadable AmanamuVoidAlert.json to
// AmanamuVoidAlert.json.unreadable before the first save replaces it.
void KeepUnreadableCopy(const std::filesystem::path& pluginDir);

} // namespace AmanamuVoid
