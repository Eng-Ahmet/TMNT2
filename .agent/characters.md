# Playable Characters Overview

## Full Roster (`PLAYERID::ID_MAX == 12`)

| ID | Enum | Display Name | Source LPAC | Model / Motion Set | Page |
|---|---|---|---|---|---|
| 0 | `ID_LEO` | Leonardo | `Common/Player/Leonardo/Leonardo.lpac` | `leonardo` | 0 |
| 1 | `ID_RAP` | Raphael | `Common/Player/Raphael/Raphael.lpac` | `raphael` | 0 |
| 2 | `ID_MIC` | Michelangelo | `Common/Player/Michelangero/Michelangero.lpac` | `michelangero` | 0 |
| 3 | `ID_DON` | Donatello | `Common/Player/Donatello/Donatello.lpac` | `donatello` | 0 |
| 4 | `ID_SLA` | Slashuur | `Common/Player/Slashuur/Slashuur.lpac` | `slashuur` | 1 |
| 5 | `ID_CAS` | Casey Jones | `Common/Player/Casey/Casey.lpac` | `casey` | 1 |
| 6 | `ID_KAR` | Karai | `Common/Player/Karai/Karai.lpac` | `karai` | 1 |
| 7 | `ID_SPL` | Splinter | `Common/Player/Splinter/Splinter.lpac` | `splinter` | 1 |
| 8 | `ID_HOMELANDER` | **SHREDDER** | `Common/Stage/ST58OB1.lpac` | `enemy090` | 2 |
| 9 | `ID_USAGI` | **USAGI** | `Common/Stage/ST60X_D09.lpac` | `enemy085` | 2 |
| 10 | `ID_ELITE_GUARD` | **ELITE GUARD** | `Common/Stage/ST52FB.lpac` | `enemy076` (+ `enemy092`) | 2 |
| 11 | `ID_HUN` | **HUN** | `Common/Stage/ST56NB.lpac` | `enemy083` | 2 |

## Character Select Integration (`CharacterSelectSequence.cpp`)
- Pressing **Up** or **Down** on any turtle cycles directly to Page 2 (the 4 expansion characters), and **Left / Right** switches between Shredder, Usagi, Elite Guard, and Hun.
- Portraits are rendered from embedded `128×256` transparent BGRA textures in `ShredderPortraitData.hpp` without turtle silhouette shadows behind them.
- Selected turn-slot ribbons (`1..4`, `128×256` per character) and top name plates (`128×16` per character) are rendered natively via `CSprite` from embedded Konami-matched BGRA textures in `CustomCharSelectData.hpp` (Purple Shredder, Blue Usagi, Orange Elite Guard, Red Hun).

## Motion Remapping (`src/Game/System/Character/Character.cpp`)
Enemy motion sets do not contain every player-specific motion name (such as `JWall`, `JDouble`, `NageIdle`, `Piyori`, `NagerareTag1`). `CCharacter::ChangeMotion()` remaps missing player motion names per character (`"shredder"`, `"usagi"`, `"eliteguard"`, `"hun"`) to each character's own closest native animation so no character ever T-poses or crashes.
