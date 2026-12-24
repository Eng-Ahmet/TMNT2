#pragma once
#include "Training.hpp"
#include "StageID.hpp"

namespace Training
{
    // One entry per distinct map in the playable stage table. All forty
    // tournament scripts use the same Battle Nexus geometry.
    struct Venue { STAGEID::VALUE stage; const char* name; };
    inline const Venue& Map(int index)
    {
        static const Venue venues[] = {
            { STAGEID::ID_ST01T, "WAREHOUSE" },
            { STAGEID::ID_ST02NB, "ROOFTOP" },
            { STAGEID::ID_ST52FB, "COURTYARD" },
            { STAGEID::ID_ST02N, "CITY HEIGHTS" },
            { STAGEID::ID_ST03S, "TURTLE LAIR" },
            { STAGEID::ID_ST04N, "BURROW" },
            { STAGEID::ID_ST04NB, "DEEP CAVERN" },
            { STAGEID::ID_ST05N, "FLOODED ALLEY" },
            { STAGEID::ID_ST06R, "TUNNEL RUN" },
            { STAGEID::ID_ST09N, "BLUE HALL" },
            { STAGEID::ID_ST10N, "COMMAND DECK" },
            { STAGEID::ID_ST11J, "CONTROL ROOM" },
            { STAGEID::ID_ST12N, "SNOW FIELD" },
            { STAGEID::ID_ST13R, "ICE PASS" },
            { STAGEID::ID_ST14N, "FROZEN RIDGE" },
            { STAGEID::ID_ST15N, "CARGO BAY" },
            { STAGEID::ID_ST17N, "SPILLWAY" },
            { STAGEID::ID_ST18F, "TEMPLE GATE" },
            { STAGEID::ID_ST18FB, "SUN COURT" },
            { STAGEID::ID_ST19N, "LAVA CHANNEL" },
            { STAGEID::ID_ST20F, "FURNACE" },
            { STAGEID::ID_ST20FB, "HOT GRATE" },
            { STAGEID::ID_ST21N, "STONE WALK" },
            { STAGEID::ID_ST21NB, "MOSSY RUINS" },
            { STAGEID::ID_ST22R, "DESERT RUN" },
            { STAGEID::ID_ST23N, "SAND PIT" },
            { STAGEID::ID_ST24N, "ROCK PASS" },
            { STAGEID::ID_ST25J, "FREIGHT DOCK" },
            { STAGEID::ID_ST26N, "CATWALK" },
            { STAGEID::ID_ST27N, "PIPE WORKS" },
            { STAGEID::ID_ST28N, "DARK PASSAGE" },
            { STAGEID::ID_ST29N, "STEEL HALL" },
            { STAGEID::ID_ST30N, "ROCK CHAMBER" },
            { STAGEID::ID_ST30NB, "HANGAR" },
            { STAGEID::ID_ST31NB, "SAND ARENA" },
            { STAGEID::ID_ST32R, "SPACE RUN" },
            { STAGEID::ID_ST33J, "SHORELINE" },
            { STAGEID::ID_ST34N, "VILLAGE ROAD" },
            { STAGEID::ID_ST35N, "WOODEN HALL" },
            { STAGEID::ID_ST36N, "STOREHOUSE" },
            { STAGEID::ID_ST37N, "FOREST TRAIL" },
            { STAGEID::ID_ST38NB, "RIVER BANK" },
            { STAGEID::ID_ST39N, "FOUNTAIN" },
            { STAGEID::ID_ST40OB, "REACTOR" },
            { STAGEID::ID_ST41N, "STONE HALL" },
            { STAGEID::ID_ST42NB, "DRAINAGE" },
            { STAGEID::ID_ST43N, "CITY PARK" },
            { STAGEID::ID_ST44N, "HIGHWAY" },
            { STAGEID::ID_ST44NB, "SKYLINE" },
            { STAGEID::ID_ST45N, "DEPOT" },
            { STAGEID::ID_ST46R, "SEWER RUN" },
            { STAGEID::ID_ST47O, "PUMP STATION" },
            { STAGEID::ID_ST47OB, "RESERVOIR" },
            { STAGEID::ID_ST48N, "RAIL YARD" },
            { STAGEID::ID_ST49N, "NIGHT STREET" },
            { STAGEID::ID_ST50NB, "GOLDEN RING" },
            { STAGEID::ID_ST52F, "TRAINING HALL" },
            { STAGEID::ID_ST53F, "SIDE COURT" },
            { STAGEID::ID_ST53FB, "GREEN COURT" },
            { STAGEID::ID_ST54F, "LAB ENTRY" },
            { STAGEID::ID_ST54FB, "GREEN HALL" },
            { STAGEID::ID_ST55F, "UPPER DECK" },
            { STAGEID::ID_ST55FB, "STEEL RING" },
            { STAGEID::ID_ST56NB, "LANDING PAD" },
            { STAGEID::ID_ST57NB, "BRIDGE" },
            { STAGEID::ID_ST58OB1, "STEEL ARENA" },
            { STAGEID::ID_ST58OB2, "CORE PLATFORM" },
            { STAGEID::ID_ST60X_A01, "BATTLE NEXUS" },
        };
        static_assert(sizeof(venues) / sizeof(*venues) == ArenaCount, "Check training catalog");
        return venues[index];
    }
}
