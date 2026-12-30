# Changelog

## 1.1.0

- Built with the plugin SDK headers of POEFixer 438. Nothing changes in what the plugin does.

## 1.0.9

- Choose which rare monsters are marked: "Alert for" lists every abyss modifier, the three Lichborn ones (Amanamu's Void, Kurgal's Last Gasp, Ulaman's Legion) and the fourteen Abyssal ones. All are ticked at first.
- Works at abysses, inside the Abyssal Depths, and on maps whose modifier gives every rare monster an Abyssal modifier.
- A monster that gains one of these modifiers later is marked within about a second.
- The label names every ticked modifier of the monster, as the game writes them. Kurgal's Last Gasp, Ulaman's Legion and the Abyssal modifiers have colours of their own under "Look".
- An abyss monster with another modifier that stands in the cloud of Amanamu's Void is no longer taken for Amanamu's.
- The text of an edge arrow that points up or down stands next to the arrow.

## 1.0.8

- A monster whose modifiers could not be read at first is marked after all.
- Turning off "Also find by Amanamu's Void buff", or turning on "Only rare and unique monsters", removes the markers that no longer fit at once.
- A monster that vanishes inside its cloud no longer turns to "Out of cloud".
- The two label lines no longer cover each other at the top of the screen.
- Settings that cannot be saved are named in the program log with the cause, and a power loss right after a change no longer empties them.

## 1.0.7

- Built with the current plugin SDK headers (desktop 398: Path of Exile 2 1.0). Nothing changes in what the plugin does.

## 1.0.6

- Built with the current plugin SDK headers (desktop 396: the Well of Souls offers; desktop 395: merchant tab listings and item granted skills). Nothing changes in what the plugin does.

## 1.0.5

- Built with the current plugin SDK: a controller that is not XInput reports no port (-1) even when ready.

## 1.0.4

- Follows the program language (ten languages).
- The buff option names the buff as the game does: "Amanamu's Void".

## 1.0.3

- Works with the separate menu window (POEFixer 366): the host hands the plugin the right drawing context for its settings tab and for its overlay.

## 1.0.2

- Rebuilt with the updated plugin SDK headers (POEFixer 365 adds optional calls for UI control names, stash objects and tabs, wider entity scans and the host automation flag). No change in what the plugin does.

## 1.0.1

- The "?" next to a section title now sits in its own gap instead of on the section's line.
- Diagnostics now looks the same as in the other POEFixer plugins.
- The bottom of the settings tab names the plugin's original author, as in the other plugins maintained by POEFixer.

## 1.0.0

- First release maintained by POEFixer.
- The label now sits above the monster and the ring around its body (before, both were drawn below its feet).
- The edge arrow now points the right way for monsters far off screen instead of falling back to an old
  direction.
- Much lighter on performance: monster modifiers are read once per monster and the search is spread over
  frames, so busy maps no longer slow the game down.
- New settings tab in the POEFixer style with explanations on every option, plus colour, scale and opacity
  settings. Text is outlined and sizes follow the POEFixer font size.
- The debug window no longer opens by default; it is in the Diagnostics section.
- Settings are saved safely and automatically; your old settings are taken over.
