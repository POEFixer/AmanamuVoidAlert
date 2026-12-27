// The abyss modifiers the plugin can alert for. No SDK or ImGui dependency.
//
// Every one is a monster modifier the game prints in its abyss colours under a monster's name
// (ArchnemesisMods). The first three are the Lichborn modifiers, the others the Abyssal ones. They come
// on abyss monsters, and on every rare monster in the Abyssal Depths and in a map whose own modifier says so.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace AmanamuVoid {

// The order is the order of the settings tab and of a marker's names, most important first.
enum class Kind : uint8_t {
    AmanamusVoid,
    KurgalsLastGasp,
    UlamansLegion,
    KulemaksDesecration,
    BubonicTrail,
    CrystallineBarrier,
    EruptionOfSouls,
    LifestealerAura,
    LithomanticRunes,
    MeteoricDemise,
    ShadeWalker,
    SoulEater,
    SoulSiphoner,
    SoulflameGeysers,
    UndyingWill,
    UnstableRevenants,
    VolatileSouls,
    Count
};

inline constexpr size_t kKindCount = static_cast<size_t>(Kind::Count);
inline constexpr size_t kLichbornCount = 3;

// A set of kinds, one bit each.
using KindSet = uint32_t;
static_assert(kKindCount <= 32);
constexpr KindSet Bit(Kind kind) { return KindSet{ 1 } << static_cast<unsigned>(kind); }
inline constexpr KindSet kAllKinds = (KindSet{ 1 } << kKindCount) - 1;
inline constexpr KindSet kLichbornKinds = (KindSet{ 1 } << kLichbornCount) - 1;

// Marks a text key for tools/plugin_i18n/gen.py --gate, as I18n::Key does (no SDK here).
constexpr const char* Key(const char* key) { return key; }

struct KindInfo {
    const char* textKey;    // "mod_<name>" of lang/en.json: the game's own name of the modifier
    const char* modId;      // Mods.dat Id
    uint32_t    hash32;     // Mods.dat Hash32
    const char* metadata;   // Mods.dat MonsterMetadata, nullptr where it does not tell the modifier
};

// Kulemak's Desecration shares its metadata with an essence modifier (MonsterEssenceAbyss), and
// Undying Will and Soul Eater have none.
inline constexpr KindInfo kKinds[kKindCount] = {
    { Key("mod_amanamus_void"), "MonsterAbyssLightlessFaction1", 0xBFDA2A36u,
      "Metadata/Monsters/MonsterMods/LeagueAbyss/LightlessWells" },
    { Key("mod_kurgals_last_gasp"), "MonsterAbyssLastGasp1", 0x47E10AE8u,
      "Metadata/Monsters/MonsterMods/LeagueAbyss/KurgalsGasp" },
    { Key("mod_ulamans_legion"), "MonsterAbyssPitSplitting", 0xC95B5B78u,
      "Metadata/Monsters/MonsterMods/LeagueAbyss/PitSplitting" },
    { Key("mod_kulemaks_desecration"), "MonsterAbyssApparitionBeamcaster", 0xDB166FC3u, nullptr },
    { Key("mod_bubonic_trail"), "MonsterAbyssPustuleGround1", 0x5C12967Bu,
      "Metadata/Monsters/MonsterMods/LeagueAbyss/PustuleGroundSpawner" },
    { Key("mod_crystalline_barrier"), "MonsterAbyssalCrystalMineWall1", 0x0549B3E0u,
      "Metadata/Monsters/MonsterMods/AbyssalCrystalWaller" },
    { Key("mod_eruption_of_souls"), "MonsterAbyssSoulcano1", 0x24A03D0Au,
      "Metadata/Monsters/MonsterMods/LeagueAbyss/SoulcanoSpawner" },
    { Key("mod_lifestealer_aura"), "MonsterAbyssLeechAura", 0xB51582DCu,
      "Metadata/Monsters/MonsterMods/LeagueAbyss/LeechAura" },
    { Key("mod_lithomantic_runes"), "MonsterAbyssFactionRunes", 0xC4204B8Bu,
      "Metadata/Monsters/MonsterMods/LeagueAbyss/AbyssalRunesSpawner" },
    { Key("mod_meteoric_demise"), "MonsterAbyssMeteor", 0x108719C6u,
      "Metadata/Monsters/MonsterMods/LeagueAbyss/DelayedMeteor" },
    { Key("mod_shade_walker"), "MonsterAbyssShadeWalker1", 0x9816C379u,
      "Metadata/Monsters/MonsterMods/LeagueAbyss/ShadeWalker" },
    { Key("mod_soul_eater"), "MonsterSoulEater1", 0x038ED8A4u, nullptr },
    { Key("mod_soul_siphoner"), "MonsterAbyssSiphonAura1", 0xD50D56F6u,
      "Metadata/Monsters/MonsterMods/LeagueAbyss/ManaSiphoner" },
    { Key("mod_soulflame_geysers"), "MonsterAbyssGeyserWalls1", 0x4801CAE3u,
      "Metadata/Monsters/MonsterMods/LeagueAbyss/GeyserSpawner" },
    { Key("mod_undying_will"), "MonsterAbyssImmuneAura1", 0x537D1068u, nullptr },
    { Key("mod_unstable_revenants"), "MonsterAbyssApparitionMirage1", 0x716AA089u,
      "Metadata/Monsters/MonsterMods/LeagueAbyss/ApparitionMirageSpawner" },
    { Key("mod_volatile_souls"), "MonsterAbyssVolatileRocks1", 0xD24BC7B8u,
      "Metadata/Monsters/MonsterMods/LeagueAbyss/VolatileRocks" },
};

constexpr const KindInfo& Info(Kind kind) { return kKinds[static_cast<size_t>(kind)]; }
// The kind's key in the settings file: its text key without "mod_".
constexpr const char* SettingsKey(Kind kind) { return Info(kind).textKey + 4; }

// The kind of a monster modifier as a set of one, or 0. Any one of the three names it: the hash follows
// from the Id, so the metadata is what still finds a modifier that a game patch renamed. The 16-bit hash
// is not used: too many modifiers share it. The "Player..." twins, modifiers of a player's own minions, match none of them.
constexpr KindSet KindOfMod(std::string_view id, std::string_view metadata, uint32_t hash32) {
    for (size_t i = 0; i < kKindCount; ++i) {
        const KindInfo& k = kKinds[i];
        if (id == k.modId || (hash32 != 0 && hash32 == k.hash32) || (k.metadata && metadata == k.metadata))
            return Bit(static_cast<Kind>(i));
    }
    return 0;
}

} // namespace AmanamuVoid
