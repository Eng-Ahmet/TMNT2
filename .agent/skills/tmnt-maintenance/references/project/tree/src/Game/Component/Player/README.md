# Playable actors and state transitions

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/player-system.md)

`src/Game/Component/Player`

## Responsibility

PlayerID selects playable implementations. PlayerCharacter, PlayerStateMachine and PlayerStatus coordinate input, actions and recovery. CarryConfig stores actor-dependent placement choices.

## Where to start

Trace one command from Manipulator to the active status and motion request. For a roster change check the ID tables and factory before changing character-specific logic.

## What to check

Compare a basic attack, a missed attack, guard and landing. With a borrowed rig, ensure a looping fallback animation cannot trap the actor in an action.

For Training pursuit, compare both characters at their feet. The body center depends on the actor and can cause jumps on flat ground. Check Follow and Attack on a Warehouse crate, then confirm that Idle, Defend and Dummy stay stationary. Native Training entities must respect their own jump and recovery rules.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/Component/Player)

## Inside this directory

- [Character input translation](ConcreteManipulator/README.md) · `ConcreteManipulator`
- [Fighter implementations and borrowing rigs](ConcretePlayerCharacter/README.md) · `ConcretePlayerCharacter`
- [Attack, defense and movement states](ConcretePlayerStatus/README.md) · `ConcretePlayerStatus`

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [CarryConfig.hpp](../../../../../../../../../../src/Game/Component/Player/CarryConfig.hpp) | `CarryConfig` · `ENTRY` |
| [Manipulator.cpp](../../../../../../../../../../src/Game/Component/Player/Manipulator.cpp) | `CManipulator::New` · `CManipulator::Delete` · `CManipulator::~CManipulator` |
| [Manipulator.hpp](../../../../../../../../../../src/Game/Component/Player/Manipulator.hpp) | `CPlayerCharacter` · `CTrainingEntity` · `CManipulator` |
| [Player.cpp](../../../../../../../../../../src/Game/Component/Player/Player.cpp) | `CPlayer::New` · `CPlayer::Delete` · `CPlayer::~CPlayer` |
| [Player.hpp](../../../../../../../../../../src/Game/Component/Player/Player.hpp) | `CPlayerCharacter` · `CManipulator` · `CPlayer` |
| [PlayerCharacter.cpp](../../../../../../../../../../src/Game/Component/Player/PlayerCharacter.cpp) | `CPlayerCharacter::New` · `CPlayerCharacter::Delete` · `CGameData::Option` |
| [PlayerCharacter.hpp](../../../../../../../../../../src/Game/Component/Player/PlayerCharacter.hpp) | `CPlayerStateMachine` · `CPlayerCharacter` · `PARAMETER` |
| [PlayerID.cpp](../../../../../../../../../../src/Game/Component/Player/PlayerID.cpp) | 3,004 bytes |
| [PlayerID.hpp](../../../../../../../../../../src/Game/Component/Player/PlayerID.hpp) | `PLAYERID` · `VALUE` |
| [PlayerStateMachine.cpp](../../../../../../../../../../src/Game/Component/Player/PlayerStateMachine.cpp) | `CPlayerStateMachine::~CPlayerStateMachine` · `CPlayerStateMachine::Run` · `CPlayerStateMachine::RegistStatus` |
| [PlayerStateMachine.hpp](../../../../../../../../../../src/Game/Component/Player/PlayerStateMachine.hpp) | `CStatus` · `CPlayerCharacter` · `CPlayerStateMachine` |
| [PlayerStatus.cpp](../../../../../../../../../../src/Game/Component/Player/PlayerStatus.cpp) | `CStatus::RegistDefaultForStateMachine` |
| [PlayerStatus.hpp](../../../../../../../../../../src/Game/Component/Player/PlayerStatus.hpp) | `CPlayerStateMachine` · `CPlayerCharacter` · `CStatus` |
| [PlayerTracer.cpp](../../../../../../../../../../src/Game/Component/Player/PlayerTracer.cpp) | `CPlayerTracer::~CPlayerTracer` · `CPlayerTargetTracer::~CPlayerTargetTracer` |
| [PlayerTracer.hpp](../../../../../../../../../../src/Game/Component/Player/PlayerTracer.hpp) | `CPlayerCharacter` · `CPlayerTracer` · `CPlayerTargetTracer` |
| [PlayerTypes.hpp](../../../../../../../../../../src/Game/Component/Player/PlayerTypes.hpp) | `PLAYERTYPES` · `MOTIONNAMES` · `EFFECTNAMES` |
| [PlayerUtil.cpp](../../../../../../../../../../src/Game/Component/Player/PlayerUtil.cpp) | `EFFECT_GENERIC::IsNeedWaterEffect` |
| [PlayerUtil.hpp](../../../../../../../../../../src/Game/Component/Player/PlayerUtil.hpp) | `CPlayerCharacter` · `PlayerUtil` |
