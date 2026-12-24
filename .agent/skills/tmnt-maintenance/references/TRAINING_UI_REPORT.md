# Selection and network UI

[CharacterSelectSequence.cpp](../../../../src/Game/Sequence/Menu/CharacterSelectSequence.cpp) renders both the original selection panels and the extra catalog. The catalog reads the generated registry and a single texture atlas. The large card shows the actor, its class, source, movement, sample techniques and free-play or award state. Its filmstrip follows the current filter. Name input is local. The roster keys and choices use synchronized menu input in a network session.

The guest's controller can select a fighter during its own turn. An already selected family displays a warning and cannot be committed. The network replay first attempted the same ninja on both seats, then chose Foot Ninja Staff from the second controller. The ordinary party screen tracks the full fighter index across pages. Local and network games share that path.

The room list displays population and color-coded latency. The waiting room includes readiness segments, role, occupied seats and launch instructions. The [LAN guide](../../../rules/lan.md) covers the host and guest flow. Challenge is a two-player mode. Coin races retain the four-seat limit and their original rider restrictions.
