# Numbered enemy implementations

[Handbook](../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/COMPLETE_ENTITY_REGISTRY.md)

`src/Game/Component/Enemy/ConcreteEnemyCharacter`

## Responsibility

These files contain native actor behaviors and variants. Their numeric prefixes correspond to source entities. Training pick numbers are a separate index.

## Where to start

Use the registry to resolve the rig before opening the numbered file. Compare 002FootNinja and 003FootNinja to see how related weapon variants differ.

## What to check

Observe the original encounter and the Training version. Check stance, equipment, movement restrictions, hit volumes and the animation after defeat.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [000Dummy.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/000Dummy.cpp) | `C000Dummy::~C000Dummy` |
| [000Dummy.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/000Dummy.hpp) | `C000Dummy` |
| [001PurpleDragonGang.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/001PurpleDragonGang.cpp) | `C001PurpleDragonGang::~C001PurpleDragonGang` |
| [001PurpleDragonGang.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/001PurpleDragonGang.hpp) | `C001PurpleDragonGang` · `CAttackGrenadeStatusObserver` |
| [002FootNinja.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/002FootNinja.cpp) | `C002FootNinja::~C002FootNinja` |
| [002FootNinja.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/002FootNinja.hpp) | `C002FootNinja` |
| [003FootNinja.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/003FootNinja.cpp) | `C003FootNinja::~C003FootNinja` |
| [003FootNinja.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/003FootNinja.hpp) | `C003FootNinja` |
| [004FeudalFootNinja.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/004FeudalFootNinja.cpp) | `C004FeudalFootNinja::~C004FeudalFootNinja` |
| [004FeudalFootNinja.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/004FeudalFootNinja.hpp) | `C004FeudalFootNinja` |
| [005FeudalFootNinja.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/005FeudalFootNinja.cpp) | `C005FeudalFootNinja::~C005FeudalFootNinja` |
| [005FeudalFootNinja.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/005FeudalFootNinja.hpp) | `C005FeudalFootNinja` |
| [006UtromsSecurityPatrol.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/006UtromsSecurityPatrol.cpp) | `C006UtromsSecurityPatrol::~C006UtromsSecurityPatrol` |
| [006UtromsSecurityPatrol.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/006UtromsSecurityPatrol.hpp) | `C006UtromsSecurityPatrol` |
| [007FederationSoldier.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/007FederationSoldier.cpp) | `C007FederationSoldier::~C007FederationSoldier` |
| [007FederationSoldier.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/007FederationSoldier.hpp) | `C007FederationSoldier` |
| [010Mobster.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/010Mobster.cpp) | `C010Mobster::~C010Mobster` |
| [010Mobster.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/010Mobster.hpp) | `C010Mobster` |
| [011FootArcherNinja.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/011FootArcherNinja.cpp) | `CFireArrowStatusObserver::SetArrowActive` · `C011FootArcherNinja::~C011FootArcherNinja` · `CEffectManager::IsEnd` |
| [011FootArcherNinja.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/011FootArcherNinja.hpp) | `C011FootArcherNinja` · `CFireArrowStatusObserver` |
| [012FeudalFootArcherNinja.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/012FeudalFootArcherNinja.cpp) | `CFireArrowStatusObserver::SetArrowActive` · `C012FeudalFootArcherNinja::~C012FeudalFootArcherNinja` · `CEffectManager::IsEnd` |
| [012FeudalFootArcherNinja.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/012FeudalFootArcherNinja.hpp) | `C012FeudalFootArcherNinja` · `CFireArrowStatusObserver` |
| [013FederationShooter.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/013FederationShooter.cpp) | `C013FederationShooter::~C013FederationShooter` |
| [013FederationShooter.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/013FederationShooter.hpp) | `C013FederationShooter` |
| [014ExoSuitedUtroms.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/014ExoSuitedUtroms.cpp) | `C014ExoSuitedUtroms::~C014ExoSuitedUtroms` |
| [014ExoSuitedUtroms.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/014ExoSuitedUtroms.hpp) | `C014ExoSuitedUtroms` |
| [015CaptainOfFederation.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/015CaptainOfFederation.cpp) | `C015CaptainOfFederation::~C015CaptainOfFederation` |
| [015CaptainOfFederation.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/015CaptainOfFederation.hpp) | `C015CaptainOfFederation` |
| [020LargeMobster.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/020LargeMobster.cpp) | `C020LargeMobster::~C020LargeMobster` |
| [020LargeMobster.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/020LargeMobster.hpp) | `C020LargeMobster` |
| [021LargeFootNinja.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/021LargeFootNinja.cpp) | `C021LargeFootNinja::~C021LargeFootNinja` |
| [021LargeFootNinja.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/021LargeFootNinja.hpp) | `C021LargeFootNinja` |
| [022FeudalLargeFootNinja.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/022FeudalLargeFootNinja.cpp) | `C022FeudalLargeFootNinja::~C022FeudalLargeFootNinja` |
| [022FeudalLargeFootNinja.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/022FeudalLargeFootNinja.hpp) | `C022FeudalLargeFootNinja` |
| [023LargeFederationSoldier.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/023LargeFederationSoldier.cpp) | `C023LargeFederationSoldier::~C023LargeFederationSoldier` |
| [023LargeFederationSoldier.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/023LargeFederationSoldier.hpp) | `C023LargeFederationSoldier` |
| [024LargeExoSuitedUtroms.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/024LargeExoSuitedUtroms.cpp) | `C024LargeExoSuitedUtroms::~C024LargeExoSuitedUtroms` |
| [024LargeExoSuitedUtroms.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/024LargeExoSuitedUtroms.hpp) | `C024LargeExoSuitedUtroms` |
| [030FootTechNinja.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/030FootTechNinja.cpp) | `C030FootTechNinja::~C030FootTechNinja` |
| [030FootTechNinja.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/030FootTechNinja.hpp) | `C030FootTechNinja` · `CWalkStatusObserver` · `CRunStatusObserver` |
| [031FootSumoNinja.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/031FootSumoNinja.cpp) | `CEffectManager::IsEnd` · `C031FootSumoNinja::~C031FootSumoNinja` |
| [031FootSumoNinja.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/031FootSumoNinja.hpp) | `C031FootSumoNinja` · `CWalkStatusObserver` · `CRunStatusObserver` |
| [032GunnerFootMech.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/032GunnerFootMech.cpp) | `C032GunnerFootMech::~C032GunnerFootMech` |
| [032GunnerFootMech.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/032GunnerFootMech.hpp) | `C032GunnerFootMech` |
| [033CaptainOfFeudalFootNinja.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/033CaptainOfFeudalFootNinja.cpp) | `C033CaptainOfFeudalFootNinja::~C033CaptainOfFeudalFootNinja` |
| [033CaptainOfFeudalFootNinja.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/033CaptainOfFeudalFootNinja.hpp) | `C033CaptainOfFeudalFootNinja` |
| [035TriceratonSoldier.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/035TriceratonSoldier.cpp) | `C035TriceratonSoldier::~C035TriceratonSoldier` |
| [035TriceratonSoldier.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/035TriceratonSoldier.hpp) | `C035TriceratonSoldier` · `CAttackCStatusObserver` |
| [036TriceratonShooter.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/036TriceratonShooter.cpp) | `C036TriceratonShooter::~C036TriceratonShooter` |
| [036TriceratonShooter.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/036TriceratonShooter.hpp) | `C036TriceratonShooter` |
| [037TriceratonFlyingHarness.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/037TriceratonFlyingHarness.cpp) | `CMoveStatusObserver::AltitudeNoise` · `CMoveStatusObserver::Direction` · `Math::FEqual` |
| [037TriceratonFlyingHarness.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/037TriceratonFlyingHarness.hpp) | `C037TriceratonFlyingHarness` · `CMoveStatusObserver` · `CFireStatusObserver` |
| [040StoneBiter.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/040StoneBiter.cpp) | `C040StoneBiter::~C040StoneBiter` |
| [040StoneBiter.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/040StoneBiter.hpp) | `C040StoneBiter` |
| [041Bergox.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/041Bergox.cpp) | `C041Bergox::~C041Bergox` |
| [041Bergox.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/041Bergox.hpp) | `C041Bergox` |
| [042SpiderMonster.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/042SpiderMonster.cpp) | `C042SpiderMonster::~C042SpiderMonster` |
| [042SpiderMonster.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/042SpiderMonster.hpp) | `C042SpiderMonster` |
| [043Redurian.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/043Redurian.cpp) | `C043Redurian::~C043Redurian` |
| [043Redurian.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/043Redurian.hpp) | `C043Redurian` |
| [044KingNail.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/044KingNail.cpp) | `C044KingNail::~C044KingNail` |
| [044KingNail.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/044KingNail.hpp) | `C044KingNail` |
| [045Greenpus.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/045Greenpus.cpp) | `C045Greenpus::~C045Greenpus` |
| [045Greenpus.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/045Greenpus.hpp) | `C045Greenpus` |
| [046Razorfist.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/046Razorfist.cpp) | `C046Razorfist::~C046Razorfist` |
| [046Razorfist.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/046Razorfist.hpp) | `C046Razorfist` |
| [047MadMuncher.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/047MadMuncher.cpp) | `C047MadMuncher::~C047MadMuncher` |
| [047MadMuncher.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/047MadMuncher.hpp) | `C047MadMuncher` |
| [048Rynokk.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/048Rynokk.cpp) | `C048Rynokk::~C048Rynokk` |
| [048Rynokk.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/048Rynokk.hpp) | `C048Rynokk` |
| [050BloodSucker.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/050BloodSucker.cpp) | `C050BloodSucker::~C050BloodSucker` |
| [050BloodSucker.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/050BloodSucker.hpp) | `C050BloodSucker` |
| [051PoisonBat.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/051PoisonBat.cpp) | `C051PoisonBat::~C051PoisonBat` |
| [051PoisonBat.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/051PoisonBat.hpp) | `C051PoisonBat` |
| [052HypnosisBat.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/052HypnosisBat.cpp) | `C052HypnosisBat::~C052HypnosisBat` |
| [052HypnosisBat.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/052HypnosisBat.hpp) | `C052HypnosisBat` · `CAttackSleepStatusObserver` |
| [053BombBatMech.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/053BombBatMech.cpp) | `CEffectManager::IsEnd` · `C053BombBatMech::~C053BombBatMech` |
| [053BombBatMech.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/053BombBatMech.hpp) | `C053BombBatMech` · `CBodyBlowStatusObserver` · `MOTIONID` |
| [055Kurage.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/055Kurage.cpp) | `CMoveStatusObserver::AltitudeNoise` · `CMoveStatusObserver::UpdateMotion` · `CMoveStatusObserver::UpdateDirection` |
| [055Kurage.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/055Kurage.hpp) | `C055Kurage` · `CMoveStatusObserver` · `MOTIONID` |
| [056Kabuto.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/056Kabuto.cpp) | `C056Kabuto::~C056Kabuto` |
| [056Kabuto.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/056Kabuto.hpp) | `C056Kabuto` · `CMoveStatusObserver` |
| [057UtromSaucer.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/057UtromSaucer.cpp) | `CFireStatusObserver::Fire` · `C057UtromSaucer::~C057UtromSaucer` |
| [057UtromSaucer.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/057UtromSaucer.hpp) | `C057UtromSaucer` · `CMoveStatusObserver` · `CFireStatusObserver` |
| [060MouserRobot.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/060MouserRobot.cpp) | `C060MouserRobot::~C060MouserRobot` |
| [060MouserRobot.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/060MouserRobot.hpp) | `C060MouserRobot` |
| [061MouserRobotB.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/061MouserRobotB.cpp) | `C061MouserRobotB::~C061MouserRobotB` |
| [061MouserRobotB.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/061MouserRobotB.hpp) | `C061MouserRobotB` |
| [062KrokodilMouser.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/062KrokodilMouser.cpp) | `C062KrokodilMouser::~C062KrokodilMouser` |
| [062KrokodilMouser.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/062KrokodilMouser.hpp) | `C062KrokodilMouser` |
| [063Raptor.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/063Raptor.cpp) | `C063Raptor::~C063Raptor` |
| [063Raptor.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/063Raptor.hpp) | `C063Raptor` |
| [065CarnivorousPlant.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/065CarnivorousPlant.cpp) | `C065CarnivorousPlant::~C065CarnivorousPlant` |
| [065CarnivorousPlant.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/065CarnivorousPlant.hpp) | `C065CarnivorousPlant` |
| [066MuralCarnivorousPlant.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/066MuralCarnivorousPlant.cpp) | `C066MuralCarnivorousPlant::~C066MuralCarnivorousPlant` |
| [066MuralCarnivorousPlant.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/066MuralCarnivorousPlant.hpp) | `C066MuralCarnivorousPlant` |
| [070NinjaRatsA.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/070NinjaRatsA.cpp) | `C070NinjaRatsA::~C070NinjaRatsA` |
| [070NinjaRatsA.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/070NinjaRatsA.hpp) | `C070NinjaRatsA` |
| [071NinjaRatsB.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/071NinjaRatsB.cpp) | `C071NinjaRatsB::~C071NinjaRatsB` |
| [071NinjaRatsB.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/071NinjaRatsB.hpp) | `C071NinjaRatsB` |
| [072NinjaRatsC.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/072NinjaRatsC.cpp) | `C072NinjaRatsC::~C072NinjaRatsC` |
| [072NinjaRatsC.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/072NinjaRatsC.hpp) | `C072NinjaRatsC` |
| [073NinjaRatsD.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/073NinjaRatsD.cpp) | `C073NinjaRatsD::~C073NinjaRatsD` |
| [073NinjaRatsD.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/073NinjaRatsD.hpp) | `C073NinjaRatsD` |
| [074Traximus.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/074Traximus.cpp) | `Utils6034::CBaseOneShotAttack` · `Math::RandRange` · `Utils6034::CBaseThrowObserver` |
| [074Traximus.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/074Traximus.hpp) | `C074Traximus` · `STATUS` · `CSharedData` |
| [075Leatherhead.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/075Leatherhead.cpp) | `C075Leatherhead::~C075Leatherhead` |
| [075Leatherhead.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/075Leatherhead.hpp) | `C075Leatherhead` |
| [076EliteFootA.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/076EliteFootA.cpp) | `C076EliteFootA::~C076EliteFootA` · `C076EliteFootDummyA::~C076EliteFootDummyA` |
| [076EliteFootA.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/076EliteFootA.hpp) | `C076EliteFootA` · `C076EliteFootDummyA` |
| [077EliteFootB.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/077EliteFootB.cpp) | `C077EliteFootB::~C077EliteFootB` · `C077EliteFootDummyB::~C077EliteFootDummyB` |
| [077EliteFootB.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/077EliteFootB.hpp) | `C077EliteFootB` · `C077EliteFootDummyB` |
| [078EliteFootC.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/078EliteFootC.cpp) | `CSpearStatusObserver::YariShot` · `C078EliteFootC::~C078EliteFootC` · `C078EliteFootDummyC::~C078EliteFootDummyC` |
| [078EliteFootC.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/078EliteFootC.hpp) | `C078EliteFootC` · `CSpearStatusObserver` · `C078EliteFootDummyC` |
| [079EliteFootD.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/079EliteFootD.cpp) | `C079EliteFootD::~C079EliteFootD` · `C079EliteFootDummyD::~C079EliteFootDummyD` |
| [079EliteFootD.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/079EliteFootD.hpp) | `C079EliteFootD` · `C079EliteFootDummyD` |
| [080UltimateNinja.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/080UltimateNinja.cpp) | `Utils6034::CBaseOneShotTurnAttack` · `Utils6034::CBaseOneShotAttack` · `CAttackDragonObserver::UpdateFlying` |
| [080UltimateNinja.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/080UltimateNinja.hpp) | `C080UltimateNinja` · `STATUS` · `CScatterKnifeMgr` |
| [080UltimateNinjaUtils.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/080UltimateNinjaUtils.cpp) | `CBodyPart::~CBodyPart` · `CBodyPart::Initialize` · `CBodyPart::Update` |
| [080UltimateNinjaUtils.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/080UltimateNinjaUtils.hpp) | `CModel` · `UltimateNinjaUtils` · `CBodyPart` |
| [081Spasmosaur.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/081Spasmosaur.cpp) | `STATE::CheckPlayerStatus` · `STATE::GetNextAttackStatus` · `STATE::GetFrontNearestPlayerNo` |
| [081Spasmosaur.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/081Spasmosaur.hpp) | `C081Spasmosaur` · `FREQUENCY` · `STATUS` |
| [082Hun.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/082Hun.cpp) | `C082Hun::~C082Hun` |
| [082Hun.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/082Hun.hpp) | `C082Hun` |
| [083Hun.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/083Hun.cpp) | `C083Hun::~C083Hun` |
| [083Hun.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/083Hun.hpp) | `C083Hun` |
| [084Karai.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/084Karai.cpp) | `C084Karai::~C084Karai` |
| [084Karai.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/084Karai.hpp) | `C084Karai` |
| [085MiyamotoUsagi.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/085MiyamotoUsagi.cpp) | `CAttackBStatusObserver::PlayEffectFlash` · `CAttackBStatusObserver::PlayMagicWindPress` · `CEnemyUtilsElite::IsCrashWallPossible` |
| [085MiyamotoUsagi.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/085MiyamotoUsagi.hpp) | `C085MiyamotoUsagi` · `STATUS` · `CThinkingStatusObserver` |
| [086FootMechSplinter.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/086FootMechSplinter.cpp) | `C086FootMechSplinter::~C086FootMechSplinter` |
| [086FootMechSplinter.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/086FootMechSplinter.hpp) | `C086FootMechSplinter` |
| [087Slashuur.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/087Slashuur.cpp) | `Math::Vec3_Equal` · `CWorldMap::CheckCollisionLine` · `std::sort` |
| [087Slashuur.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/087Slashuur.hpp) | `C087Slashuur` · `FREQUENCY` · `STATUS` |
| [088Shredder.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/088Shredder.cpp) | `CSpecialDamagedObserver::GetDownTime` · `Utils6034::CElecAttackObserver` · `C088Shredder::~C088Shredder` |
| [088Shredder.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/088Shredder.hpp) | `C088Shredder` · `CThinkingObserver` · `CSpecialDamagedObserver` |
| [089FeudalJapanShredder.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/089FeudalJapanShredder.cpp) | `Utils6034::CBaseThrowObserver` · `Utils6034::CElecAttackObserver` · `C089FeudalJapanShredder::~C089FeudalJapanShredder` |
| [089FeudalJapanShredder.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/089FeudalJapanShredder.hpp) | `C089FeudalJapanShredder` · `CThinkingObserver` · `CThrowObserver` |
| [090UltimateShredder.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/090UltimateShredder.cpp) | `Utils6034::CElecAttackObserver` · `Utils6034::CBaseThrowObserver` · `C090UltimateShredder::~C090UltimateShredder` |
| [090UltimateShredder.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/090UltimateShredder.hpp) | `C090UltimateShredder` · `STATUS` · `CSharedData` |
| [091Drako.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/091Drako.cpp) | `CBeamStatusObserver::IsLoopMotionEnd` · `CBeamStatusObserver::EndEffect` · `C091Drako::~C091Drako` |
| [091Drako.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/091Drako.hpp) | `C091Drako` · `FREQUENCY` · `STATUS` |
| [096Splinter.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/096Splinter.cpp) | `C096Splinter::~C096Splinter` |
| [096Splinter.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/096Splinter.hpp) | `C096Splinter` |
| [098Fugitoid.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/098Fugitoid.cpp) | `C098Fugitoid::~C098Fugitoid` |
| [098Fugitoid.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/098Fugitoid.hpp) | `C098Fugitoid` · `CCrashWallStatusObserver` · `CDeathStatusObserver` |
| [BaseBatChr.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseBatChr.cpp) | `CBaseBatChr::~CBaseBatChr` |
| [BaseBatChr.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseBatChr.hpp) | `CBaseBatChr` · `CMoveStatusObserver` |
| [BaseChr6045.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseChr6045.cpp) | `CJumpActionStatusObserver::SetJumpSetting` · `CJumpActionStatusObserver::SetTouchdownSetting` · `Math::FEqual` |
| [BaseChr6045.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseChr6045.hpp) | `CBaseAI6045` · `CBaseChr6045` · `CJumpActionStatusObserver` |
| [BaseEliteChr.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseEliteChr.cpp) | `CEnemyUtilsElite::IsCrashWallPossible` · `CDashStatusObserver::ProcDashTimer` · `CBaseEliteChr::CWarpBaseStatusObserver` |
| [BaseEliteChr.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseEliteChr.hpp) | `CBaseEliteAI` · `CBaseEliteChr` · `CAppearStatusObserver` |
| [BaseEliteFootChr.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseEliteFootChr.cpp) | `CBunshinStatusObserver::CreateEliteDummy` · `CBaseEliteFootChr::~CBaseEliteFootChr` · `std::strcmp` |
| [BaseEliteFootChr.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseEliteFootChr.hpp) | `CBaseEliteFootChr` · `STATUS` · `ELITETYPE` |
| [BaseFixedEnemyChr.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseFixedEnemyChr.cpp) | `CBaseChr6045::CNothingStatusObserver` · `CBaseChr6045::COneShotMotionForAttack` · `CBaseChr6045::CAttackSalivaShotStatusObserver` |
| [BaseFixedEnemyChr.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseFixedEnemyChr.hpp) | `CBaseFixedEnemyChr` · `CHideStatusObserver` · `CThinkingStatusObserver` |
| [BaseFlyingEnemyChr.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseFlyingEnemyChr.cpp) | `CBaseFlyingStatusObserver::GetAltitude` · `CBaseFlyingStatusObserver::GetAttackAltitude` · `CBaseFlyingStatusObserver::DoStoppingVelocity` |
| [BaseFlyingEnemyChr.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseFlyingEnemyChr.hpp) | `CBaseFlyingEnemyChr` · `CBaseFlyingStatusObserver` · `CAppearStatusObserver` |
| [BaseFootMechSplinter.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseFootMechSplinter.cpp) | `CAttackAStatusObserver::OnStepMotionA` · `CAttackAStatusObserver::OnStepMotionAA` · `CAttackAStatusObserver::OnStepMotionAAX` |
| [BaseFootMechSplinter.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseFootMechSplinter.hpp) | `CAccumulateModule` · `CBarrierModule` · `CBaseFootMechSplinter` |
| [BaseFootNinjaChr.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseFootNinjaChr.cpp) | `CBaseFootNinjaChr::~CBaseFootNinjaChr` |
| [BaseFootNinjaChr.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseFootNinjaChr.hpp) | `CBaseFootNinjaChr` · `CBackAwayStatusObserver` · `CJAttackStatusObserver` |
| [BaseGeneralEnemyChr.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseGeneralEnemyChr.cpp) | `Math::FEqual` · `CTurnStatusObserver::IsRotation` · `CBaseGeneralEnemyChr::GetMoveAt` |
| [BaseGeneralEnemyChr.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseGeneralEnemyChr.hpp) | `CPlayerCharacter` · `CBaseGeneralEnemyChr` · `MOVABLETYPE` |
| [BaseGrapplerEnemyChr.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseGrapplerEnemyChr.cpp) | `AIOT::Get` · `CBaseGrapplerEnemyChr::~CBaseGrapplerEnemyChr` |
| [BaseGrapplerEnemyChr.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseGrapplerEnemyChr.hpp) | `CBaseGrapplerEnemyChr` · `CMoveStatusObserver` · `CWalkStatusObserver` |
| [BaseGunnerEnemyChr.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseGunnerEnemyChr.cpp) | `CFireStatusObserver::Fire` · `CBaseGunnerEnemyChr::~CBaseGunnerEnemyChr` |
| [BaseGunnerEnemyChr.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseGunnerEnemyChr.hpp) | `CBaseGunnerEnemyChr` · `CHideStatusObserver` · `CFireStatusObserver` |
| [BaseHunChr.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseHunChr.cpp) | `CBaseChr6045::CNothingStatusObserver` · `CThinkingStatusObserver::~CThinkingStatusObserver` · `CThinkingStatusObserver::BurstAttackThinkWaitProc` |
| [BaseHunChr.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseHunChr.hpp) | `BASEHUN` · `MOTIONNAMES` · `STATUS` |
| [BaseKaraiChr.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseKaraiChr.cpp) | `std::sin` · `CAttackDStatusObserver::SetDashStart` · `CAttackDStatusObserver::SetDashEnd` |
| [BaseKaraiChr.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseKaraiChr.hpp) | `BASEKARAI` · `MOTIONNAMES` · `STATUS` |
| [BaseKingNailChr.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseKingNailChr.cpp) | `CBaseChr6045::CNothingStatusObserver` · `CBaseChr6045::CAttackSalivaShotStatusObserver` · `CBaseChr6045::COneShotMotionForAttackPlayerAim` |
| [BaseKingNailChr.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseKingNailChr.hpp) | `BASEKINGNAIL` · `MOTIONNAMES` · `STATUS` |
| [BaseLeatherheadChr.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseLeatherheadChr.cpp) | `CBaseChr6045::CNothingStatusObserver` · `COneShotMotionForAttackPlayerAim::Observing` · `CAttackAAAStatusObserver::CheckChainAttack` |
| [BaseLeatherheadChr.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseLeatherheadChr.hpp) | `BASELEATHERHEAD` · `MOTIONNAMES` · `STATUS` |
| [BaseMouserChr.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseMouserChr.cpp) | `CBaseChr6045::CNothingStatusObserver` · `CBaseChr6045::COneShotMotionForAttack` · `CAttackCStatusObserver::InitElecEffect` |
| [BaseMouserChr.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseMouserChr.hpp) | `BASEMOUSER` · `MOTIONNAMES` · `CBaseMouserChr` |
| [BaseNinjaRatsChr.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseNinjaRatsChr.cpp) | `Math::Vec3_Equal` · `CGetupStatusObserver::IsLoopMotionEnd` · `CAttackStatusObserver::SetVelocityProc` |
| [BaseNinjaRatsChr.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseNinjaRatsChr.hpp) | `CBaseNinjaRatsChr` · `FREQUENCY` · `STATUS` |
| [BaseRazorfistChr.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseRazorfistChr.cpp) | `CBaseChr6045::CNothingStatusObserver` · `CBaseChr6045::COneShotMotionForAttack` · `CBaseChr6045::COneShotMotionForAttackPlayerAim` |
| [BaseRazorfistChr.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseRazorfistChr.hpp) | `BASERAZORFIST` · `MOTIONNAMES` · `STATUS` |
| [BaseSpiderMonsterChr.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseSpiderMonsterChr.cpp) | `CBaseChr6045::COneShotMotionForAttackPlayerAim` · `CGuardStatusObserver::CGuardStatusObserver` · `CDeathStatusObserver::CDeathStatusObserver` |
| [BaseSpiderMonsterChr.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseSpiderMonsterChr.hpp) | `BASESPIDERMONSTER` · `MOTIONNAMES` · `STATUS` |
| [BaseStoneBiterChr.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseStoneBiterChr.cpp) | `CBaseChr6045::CNothingStatusObserver` · `CBaseChr6045::COneShotMotionForAttackPlayerAim` · `CBaseStoneBiterChr::~CBaseStoneBiterChr` |
| [BaseStoneBiterChr.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteEnemyCharacter/BaseStoneBiterChr.hpp) | `CBaseStoneBiterChr` · `CHideStatusObserver` · `CAppearStatusObserver` |
