# Amanamu Void Alert

Current version: 1.1.0

Requires POE2Fixer 364 or newer.

A POEFixer plugin for Path of Exile 2 abyss encounters. It marks rare monsters that carry an abyss modifier, such as
Amanamu's Void, Kurgal's Last Gasp or Ulaman's Legion, with a ring and a label, and points to them with an arrow at
the screen edge when they are off screen. You choose the modifiers. For Amanamu's Void the colour also tells you at
a glance whether the monster is still in its void cloud or has left it.

## How to use

1. Install **Amanamu Void Alert** from the **Plugin Manager**, the first tab under POEFixer's **Plugins** tab. It is
   enabled right away, and the Plugin Manager keeps it up to date. The **Enabled** box at the top of the
   plugin's own tab turns it off and on.
2. Under **Alert for**, keep the modifiers you want to be told about. All of them are ticked at first.
3. Play a map with abyss content or go down into the Abyssal Depths. When a monster with a ticked modifier comes
   within range it gets a ring and the names of its ticked modifiers; off screen, an arrow at the screen edge points
   to it.
4. For Amanamu's Void, purple (default) means the monster is in its cloud; green means it has left it.

## Settings

### Alert for
- **Lichborn modifiers**: Amanamu's Void, Kurgal's Last Gasp, Ulaman's Legion.
- **Abyssal modifiers**: Kulemak's Desecration, Bubonic Trail, Crystalline Barrier, Eruption of Souls, Lifestealer
  Aura, Lithomantic Runes, Meteoric Demise, Shade Walker, Soul Eater, Soul Siphoner, Soulflame Geysers, Undying Will,
  Unstable Revenants, Volatile Souls.
- **All** and **None** tick or clear a whole group. A cleared modifier loses its markers at once.

The names are the ones the game shows under a rare monster's name. In the Abyssal Depths, and on a map with the
modifier "Natural Rare Monsters in Area have 1 extra Abyssal Modifier", every rare monster can carry one, so many
more are marked there: clear the modifiers you do not need.

### Detection
- **Only rare and unique monsters**: ignore normal and magic monsters.
- **Also find by Amanamu's Void buff**: also track monsters that carry the Amanamu's Void buff, even when their
  modifiers are not readable. Turn it off if other monsters standing in the cloud get marked too.
- **Tracking range**: how far from your character a monster is still picked up (game distance units).
- **Keep when out of range**: how long a monster stays marked after leaving the tracking range.
- **Forget when gone**: how long the marker stays at the last known spot after the monster disappears.

### When to show
- **Only while the game window is active**, **Hide while the POEFixer menu is open**. Never drawn in towns and
  hideouts, or while the game is paused.

### Marker on the monster
- **Ring**, **Modifier names and cloud state**, **Show distance** (also on the edge arrow). The label names every
  ticked modifier of the monster; the edge arrow names the first and says how many more there are ("+1").
- **Ring size**, **Label height** (pixels at Scale 100%).

### Edge arrow
- **Point to monsters off screen**; **Also while the monster is on screen**.
- **Distance from the edge**: raise it if the arrow hides behind the game's own UI.

### Look
- Colours, each with a sample of the in-game label: **In its cloud** and **Left its cloud** for Amanamu's Void, one
  each for Kurgal's Last Gasp and Ulaman's Legion, and one for all **Abyssal modifiers**. The ring and the arrow of a
  monster with several ticked modifiers take the colour of the one listed first.
- **Scale** (rings, arrows and text; also follows the POEFixer font size) and **Opacity**. **Default look** restores
  the colours and both.

### Diagnostics
Live numbers, **Show the debug window** (a list of tracked monsters with their abyss modifiers, and the buffs of
Amanamu's Void monsters; not saved),
**Write new finds to the POEFixer log**, and **Forget tracked monsters**.

## Known limits

- A monster is recognised by its abyss modifiers, and Amanamu's Void also by the `abyss_lightless_well` buffs. If a
  game patch renames them or adds new ones, the plugin needs an update.
- At most 24 monsters are marked at once: those with a Lichborn modifier first, then the nearest.
- The cloud state comes from the monster's `abyss_lightless_well_immune` buff and is refreshed ten times a
  second.
- Settings live in `config/AmanamuVoidAlert.json` next to the plugin. An older `config/settings.txt` is read
  once and moved to the new file automatically.

## Install

Install it from POE2Fixer → Plugins → Plugin Manager (one click, updates included), or download `AmanamuVoidAlert.zip` from [Releases](https://github.com/POEFixer/AmanamuVoidAlert/releases/latest) and extract it into the POE2Fixer folder (it creates `Plugins\AmanamuVoidAlert\`). Then enable the plugin in the Plugins tab.

## Build from source

This repository is the plugin folder from the POE2Fixer source tree (`Plugins/AmanamuVoidAlert/`) together with the host files it compiles against, kept at the same relative paths:

- `POEFixer/plugin_sdk/` - the POE2Fixer Plugin SDK v6 headers (`PluginAbi.h`, `PluginSDK.h`)
- `POEFixer/imgui/` - the Dear ImGui sources the DLL compiles against
- `tools/plugin_i18n/gen.py` - the translation tool: after editing `Plugins/AmanamuVoidAlert/lang/en.json` run `python tools/plugin_i18n/gen.py Plugins/AmanamuVoidAlert` (it rewrites the embedded English header); `--gate` checks every language file and the keys the sources use

1. Install Visual Studio 2022 with the "Desktop development with C++" workload (MSVC v143, Windows 10/11 SDK).
2. Open `AmanamuVoidAlert.sln`, select **Release | x64** and build the solution.
3. The plugin is written to `x64\Release\Plugins\AmanamuVoidAlert\AmanamuVoidAlert.dll` (Release builds carry no debug information, see `Directory.Build.targets`).
4. Copy `AmanamuVoidAlert.dll` into `Plugins\AmanamuVoidAlert\` next to the POE2Fixer executable, together with `Plugins\AmanamuVoidAlert\lang` from this repository (same folder names).

## Credits

Originally created by 1k4ru5g3 (https://github.com/1k4ru5g3/AmanamuVoidAlertPlugin). Maintained by POEFixer
since October 2026.
