# Trails, cloth and particles

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/combat-display.md)

`src/Game/System/Particle`

## Responsibility

Particle sets and PefInfo describe particles. Cloth and Locus handle other moving visuals such as fabric and trails. These consume transforms supplied by gameplay.

## Where to start

Identify the emitter or attachment, then inspect the effect lifetime and cleanup. For a trail verify the correct animation marker and model attachment.

## What to check

Move, pause and interrupt the actor. Check for detached particles, an orphaned trail and any state that survives the next scene.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/System/Particle)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [Cloth.cpp](../../../../../../../../../../src/Game/System/Particle/Cloth.cpp) | `CCloth::~CCloth` · `CCloth::Create` · `CCloth::Update` |
| [Cloth.hpp](../../../../../../../../../../src/Game/System/Particle/Cloth.hpp) | `CCloth` · `SPRING` · `CLOTHPOINT` |
| [Locus.cpp](../../../../../../../../../../src/Game/System/Particle/Locus.cpp) | `CLocus::~CLocus` · `CLocus::Draw` · `CLocus::Reset` |
| [Locus.hpp](../../../../../../../../../../src/Game/System/Particle/Locus.hpp) | `CLocus` |
| [Particle.cpp](../../../../../../../../../../src/Game/System/Particle/Particle.cpp) | `CParticle::CParticle` · `CParticle::~CParticle` · `CParticle::Copy` |
| [Particle.hpp](../../../../../../../../../../src/Game/System/Particle/Particle.hpp) | `CParticle` · `TRANSITION` |
| [ParticleSet.cpp](../../../../../../../../../../src/Game/System/Particle/ParticleSet.cpp) | `CParticleSet::~CParticleSet` · `CParticleSet::Clone` · `CParticleSet::Initialize` |
| [ParticleSet.hpp](../../../../../../../../../../src/Game/System/Particle/ParticleSet.hpp) | `CParticle` · `CParticleSet` |
| [PefInfo.hpp](../../../../../../../../../../src/Game/System/Particle/PefInfo.hpp) | `PEFINFO` |
| [Sphere.cpp](../../../../../../../../../../src/Game/System/Particle/Sphere.cpp) | `CSphere::~CSphere` · `CSphere::Run` · `CSphere::Draw` |
| [Sphere.hpp](../../../../../../../../../../src/Game/System/Particle/Sphere.hpp) | `CSphere` |
