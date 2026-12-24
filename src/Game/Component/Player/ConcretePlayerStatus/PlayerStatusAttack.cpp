#include "PlayerStatusAttack.hpp"
#include "Game/Component/GameMain/Training.hpp"

#include "Game/Component/GameData/GameData.hpp"
#include "Game/Component/GameMain/GameEvent.hpp"
#include "Game/Component/Module/AccumulateModule.hpp"
#include "Game/Component/Player/PlayerStateMachine.hpp"
#include "Game/Component/Player/PlayerCharacter.hpp"
#include "Game/Component/Player/PlayerTracer.hpp"
#include "Game/Component/Player/PlayerUtil.hpp"
#include "Game/Component/Player/ConcretePlayerCharacter/ExpansionCombatSystem.hpp"
#include "Game/Component/Effect/EffectManager.hpp"
#include "Game/System/Sound/GameSound.hpp"


namespace PlayerStatus
{
    void CAttackCommon::OnAttach(void)
    {
        Character().ClearPlayerFlag(PLAYERTYPES::FLAG_REQUEST_ATTACK_MASK);
        Character().SetPlayerFlag(PLAYERTYPES::FLAG_ENABLE_ATTACK_CONNECT);

        CGameSound::PlayAttackSE(m_pPlayerChr);
    };


    void CAttackCommon::OnRun(void)
    {
        // A looping attack has a duration limit, never an end-of-clip flag.
        const bool spin = Character().GetID() == PLAYERID::ID_ELITE_GUARD &&
                          std::strcmp(Character().GetMotionName(), "AAA") == 0;
        if (spin ? StateMachine().GetStatusDuration() >= 0.60f : Character().IsMotionEnd())
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };


    //
    // *********************************************************************************
    //


    DEFINE_ENABLED_STATUS_FOR(CAttackA, { PLAYERTYPES::STATUS_IDLE,
                                          PLAYERTYPES::STATUS_WALK,
                                          PLAYERTYPES::STATUS_RUN,
                                          PLAYERTYPES::STATUS_ATTACK_B });


    void CAttackA::OnAttach(void)
    {
        Character().ResetVelocity();
        Character().ResetAcceleration();

        Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::ATTACK_A);

        CAttackCommon::OnAttach();
        Character().BeginComboStep(false);
    };

    
    void CAttackA::OnDetach(void)
    {
        ;
    };

    
    void CAttackA::OnRun(void)
    {
        const bool bExpansion = (Character().GetID() >= PLAYERID::ID_HOMELANDER);
        uint32 mask = PLAYERTYPES::FLAG_REQUEST_ATTACK_A;
        if (bExpansion && ExpansionCombat::IsMixupComboUnlocked(Character().GetPlayerNo()))
            mask |= PLAYERTYPES::FLAG_REQUEST_ATTACK_B;
        uint32 result = Character().CheckAttackConnect(static_cast<PLAYERTYPES::FLAG>(mask));

        if (result == PLAYERTYPES::FLAG_REQUEST_ATTACK_A)
        {
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_ATTACK_AA);
        }
        else if (bExpansion && (result == PLAYERTYPES::FLAG_REQUEST_ATTACK_B))
        {
            // F -> D mixup combo (unlocked at Intermediate progression tier)
            if (ExpansionCombat::IsMixupComboUnlocked(Character().GetPlayerNo()))
                StateMachine().ChangeStatus(PLAYERTYPES::STATUS_ATTACK_AAC);
        };

        CAttackCommon::OnRun();
    };


    //
    // *********************************************************************************
    //


    DEFINE_ENABLED_STATUS_FOR(CAttackAA, { PLAYERTYPES::STATUS_ATTACK_A,
                                           PLAYERTYPES::STATUS_ATTACK_RUN });


    void CAttackAA::OnAttach(void)
    {
        Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::ATTACK_AA);

        CAttackCommon::OnAttach();
        Character().BeginComboStep(true);    
    };

    
    void CAttackAA::OnDetach(void)
    {
        ;
    };

    
    void CAttackAA::OnRun(void)
    {
        const bool bExpansion = (Character().GetID() >= PLAYERID::ID_HOMELANDER);
        uint32 mask = PLAYERTYPES::FLAG_REQUEST_ATTACK_MASK;
        if (bExpansion && !ExpansionCombat::IsMixupComboUnlocked(Character().GetPlayerNo()))
            mask &= ~PLAYERTYPES::FLAG_REQUEST_ATTACK_C;
        uint32 result = Character().CheckAttackConnect(static_cast<PLAYERTYPES::FLAG>(mask));

        if (bExpansion)
        {
            if (result == PLAYERTYPES::FLAG_REQUEST_ATTACK_A)
            {
                // F -> F -> F sequential 3-hit chain
                StateMachine().ChangeStatus(PLAYERTYPES::STATUS_ATTACK_AAB);
            }
            else if (result == PLAYERTYPES::FLAG_REQUEST_ATTACK_B)
            {
                // F -> F -> D distinct heavy branch
                StateMachine().ChangeStatus(PLAYERTYPES::STATUS_ATTACK_AAC);
            }
            else if (result == PLAYERTYPES::FLAG_REQUEST_ATTACK_C)
            {
                if (ExpansionCombat::IsMixupComboUnlocked(Character().GetPlayerNo()))
                    StateMachine().ChangeStatus(PLAYERTYPES::STATUS_ATTACK_AAC);
            };
        }
        else
        {
            if (result == PLAYERTYPES::FLAG_REQUEST_ATTACK_B)
            {
                StateMachine().ChangeStatus(PLAYERTYPES::STATUS_ATTACK_AAB);
            }
            else if (result == PLAYERTYPES::FLAG_REQUEST_ATTACK_C)
            {
                if (Training::Active() || CGameData::Record().Secret().GetAttackLevel() >= 1)
                    StateMachine().ChangeStatus(PLAYERTYPES::STATUS_ATTACK_AAC);
            };
        };

        CAttackCommon::OnRun();
    };


    //
    // *********************************************************************************
    //


    DEFINE_ENABLED_STATUS_FOR(CAttackAAB, { PLAYERTYPES::STATUS_ATTACK_AA,
                                            PLAYERTYPES::STATUS_ATTACK_AAC });

    
    void CAttackAAB::OnAttach(void)
    {
        Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::ATTACK_AAB);

        CAttackCommon::OnAttach();        
    };

    
    void CAttackAAB::OnDetach(void)
    {
        ;
    };

    
    void CAttackAAB::OnRun(void)
    {
        const bool bExpansion = (Character().GetID() >= PLAYERID::ID_HOMELANDER);
        uint32 mask = bExpansion
                    ? PLAYERTYPES::FLAG_REQUEST_ATTACK_MASK
                    : (PLAYERTYPES::FLAG_REQUEST_ATTACK_C | PLAYERTYPES::FLAG_REQUEST_ATTACK_B);
        uint32 result = Character().CheckAttackConnect(static_cast<PLAYERTYPES::FLAG>(mask));

        if (bExpansion)
        {
            const int32 nPlr = Character().GetPlayerNo();
            if (result == PLAYERTYPES::FLAG_REQUEST_ATTACK_B)
            {
                // F -> F -> F -> D : energy-empowered finisher when unlocked & energized,
                // otherwise heavy 4-hit chain (STATUS_ATTACK_AABB)
                if (ExpansionCombat::IsAdvancedFinisherUnlocked(nPlr) &&
                    (ExpansionCombat::GetAvailableEnergyLevel(nPlr) >= 1))
                {
                    StateMachine().ChangeStatus(PLAYERTYPES::STATUS_ATTACK_AABBC);
                }
                else if (ExpansionCombat::IsHeavyChainUnlocked(nPlr))
                {
                    StateMachine().ChangeStatus(PLAYERTYPES::STATUS_ATTACK_AABB);
                };
            }
            else if (result == PLAYERTYPES::FLAG_REQUEST_ATTACK_A)
            {
                if (ExpansionCombat::IsHeavyChainUnlocked(nPlr))
                    StateMachine().ChangeStatus(PLAYERTYPES::STATUS_ATTACK_AABB);
            }
            else if (result == PLAYERTYPES::FLAG_REQUEST_ATTACK_C)
            {
                if (ExpansionCombat::IsAdvancedFinisherUnlocked(nPlr))
                    StateMachine().ChangeStatus(PLAYERTYPES::STATUS_ATTACK_AABC);
            };
        }
        else
        {
            if (result == PLAYERTYPES::FLAG_REQUEST_ATTACK_B)
            {
                if (Training::Active() || CGameData::Record().Secret().GetAttackLevel() >= 2)
                    StateMachine().ChangeStatus(PLAYERTYPES::STATUS_ATTACK_AABB);
            }
            else if (result == PLAYERTYPES::FLAG_REQUEST_ATTACK_C)
            {
                if (CGameData::Record().Secret().GetDefenceLevel() >= 2)
                    StateMachine().ChangeStatus(PLAYERTYPES::STATUS_ATTACK_AABC);
            };
        };

        CAttackCommon::OnRun();
    };


    //
    // *********************************************************************************
    //


    DEFINE_ENABLED_STATUS_FOR(CAttackAAC, { PLAYERTYPES::STATUS_ATTACK_A,
                                            PLAYERTYPES::STATUS_ATTACK_AA,
                                            PLAYERTYPES::STATUS_ATTACK_RUN });

    
    void CAttackAAC::OnAttach(void)
    {
        if (Character().GetID() == PLAYERID::ID_ELITE_GUARD &&
            std::strcmp(Character().GetMotionName(), "AAC") == 0)
            Character().ChangeMotion("A", true);
        else
            Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::ATTACK_AAC);

        CAttackCommon::OnAttach();
    };

    
    void CAttackAAC::OnDetach(void)
    {
        ;
    };


    void CAttackAAC::OnRun(void)
    {
        if (Character().GetID() >= PLAYERID::ID_HOMELANDER)
        {
            const int32 nPlr = Character().GetPlayerNo();
            uint32 mask = PLAYERTYPES::FLAG_REQUEST_ATTACK_A | PLAYERTYPES::FLAG_REQUEST_ATTACK_B;
            uint32 result = Character().CheckAttackConnect(static_cast<PLAYERTYPES::FLAG>(mask));

            if ((result == PLAYERTYPES::FLAG_REQUEST_ATTACK_A) &&
                ExpansionCombat::IsMixupComboUnlocked(nPlr))
            {
                // F -> D -> F sequential follow-up
                StateMachine().ChangeStatus(PLAYERTYPES::STATUS_ATTACK_AAB);
            }
            else if ((result == PLAYERTYPES::FLAG_REQUEST_ATTACK_B) &&
                     ExpansionCombat::IsHeavyChainUnlocked(nPlr))
            {
                // F -> F -> D -> D heavy chain
                StateMachine().ChangeStatus(PLAYERTYPES::STATUS_ATTACK_AABB);
            };
        };

        CAttackCommon::OnRun();
    };


    //
    // *********************************************************************************
    //


    DEFINE_ENABLED_STATUS_FOR(CAttackAABB, { PLAYERTYPES::STATUS_ATTACK_AAB,
                                             PLAYERTYPES::STATUS_ATTACK_AAC });
    
    
    void CAttackAABB::OnAttach(void)
    {
        Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::ATTACK_AABB);

        CAttackCommon::OnAttach();    
    };

    
    void CAttackAABB::OnDetach(void)
    {
        ;
    };

    
    void CAttackAABB::OnRun(void)
    {
        const bool bExpansion = (Character().GetID() >= PLAYERID::ID_HOMELANDER);
        uint32 mask = bExpansion
                    ? PLAYERTYPES::FLAG_REQUEST_ATTACK_MASK
                    : (PLAYERTYPES::FLAG_REQUEST_ATTACK_C | PLAYERTYPES::FLAG_REQUEST_ATTACK_B);
        uint32 result = Character().CheckAttackConnect(static_cast<PLAYERTYPES::FLAG>(mask));

        if (bExpansion)
        {
            const int32 nPlr = Character().GetPlayerNo();
            if (ExpansionCombat::IsMasterFinisherUnlocked(nPlr))
            {
                if ((result == PLAYERTYPES::FLAG_REQUEST_ATTACK_B) ||
                    (result == PLAYERTYPES::FLAG_REQUEST_ATTACK_C))
                {
                    if (ExpansionCombat::GetAvailableEnergyLevel(nPlr) >= 1)
                        StateMachine().ChangeStatus(PLAYERTYPES::STATUS_ATTACK_AABBC);
                    else
                        StateMachine().ChangeStatus(PLAYERTYPES::STATUS_ATTACK_AABBB);
                }
                else if (result == PLAYERTYPES::FLAG_REQUEST_ATTACK_A)
                {
                    StateMachine().ChangeStatus(PLAYERTYPES::STATUS_ATTACK_AABBB);
                };
            };
        }
        else
        {
            if (result == PLAYERTYPES::FLAG_REQUEST_ATTACK_B)
            {
                if (Training::Active() || CGameData::Record().Secret().GetAerialLevel() >= 3)
                    StateMachine().ChangeStatus(PLAYERTYPES::STATUS_ATTACK_AABBB);
            }
            else if (result == PLAYERTYPES::FLAG_REQUEST_ATTACK_C)
            {
                if (Training::Active() || CGameData::Record().Secret().GetChargeLevel() >= 3)
                    StateMachine().ChangeStatus(PLAYERTYPES::STATUS_ATTACK_AABBC);
            };
        };

        CAttackCommon::OnRun();
    };


    //
    // *********************************************************************************
    //

    
    DEFINE_ENABLED_STATUS_FOR(CAttackAABC, { PLAYERTYPES::STATUS_ATTACK_AAB });

    
    void CAttackAABC::OnAttach(void)
    {
        Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::ATTACK_AABC);

        CAttackCommon::OnAttach();    
    };

    
    void CAttackAABC::OnDetach(void)
    {
        ;
    };


    //
    // *********************************************************************************
    //


    DEFINE_ENABLED_STATUS_FOR(CAttackAABBB, { PLAYERTYPES::STATUS_ATTACK_AABB });    

    
    void CAttackAABBB::OnAttach(void)
    {
        Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::ATTACK_AABBB);

        CAttackCommon::OnAttach();        
        
        RwV3d vPosBody = Math::VECTOR3_ZERO;
        Character().GetBodyPosition(&vPosBody);

        RwV3d vPosChr = Math::VECTOR3_ZERO;
        Character().GetPosition(&vPosChr);

        RwV3d vOffset = Math::VECTOR3_ZERO;
        Math::Vec3_Sub(&vOffset, &vPosBody, &vPosChr);
        
        if (Character().GetID() < PLAYERID::ID_HOMELANDER)
            CEffectManager::PlayTrace(EFFECTID::ID_ALL_TAME_FLASH, new CPlayerTracer(m_pPlayerChr), &vOffset);

        PlayerUtil::CallVoiceOfAABBB(m_pPlayerChr);
    };

    
    void CAttackAABBB::OnDetach(void)
    {
        ;
    };


    //
    // *********************************************************************************
    //


    DEFINE_ENABLED_STATUS_FOR(CAttackAABBC, { PLAYERTYPES::STATUS_ATTACK_AAB,
                                              PLAYERTYPES::STATUS_ATTACK_AABB });
    
    
    void CAttackAABBC::OnAttach(void)
    {
        Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::ATTACK_AABBC);

        CAttackCommon::OnAttach();        

        PlayerUtil::CallVoiceOfAABBC(m_pPlayerChr);
    };

    
    void CAttackAABBC::OnDetach(void)
    {
        ;
    };

    
    void CAttackAABBC::OnRun(void)
    {
        if (Character().TestCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING))
            OnDischargeWave();

        CAttackCommon::OnRun();
    };


    //
    // *********************************************************************************
    //


    DEFINE_ENABLED_STATUS_FOR(CAttackB, { PLAYERTYPES::STATUS_ATTACK_B_CHARGE });
    
    
    void CAttackB::OnAttach(void)
    {
        CAttackCommon::OnAttach();        

        CAccumulateModule* pModule = static_cast<CAccumulateModule*>(Character().GetModule(MODULETYPE::ACCUMULATE));
        if (pModule && (Character().GetChargePhase() != PLAYERTYPES::CHARGEPHASE_ZERO))
            pModule->SetDrawOn();

        if ((Character().GetChargePhase() == PLAYERTYPES::CHARGEPHASE_1ST) ||
            (Character().GetChargePhase() == PLAYERTYPES::CHARGEPHASE_2ND) ||
            (Character().GetChargePhase() == PLAYERTYPES::CHARGEPHASE_3RD))
        {
            PlayerUtil::CallVoiceOfChargeAttack(m_pPlayerChr);
        };
    };

    
    void CAttackB::OnDetach(void)
    {
        CAccumulateModule* pModule = static_cast<CAccumulateModule*>(Character().GetModule(MODULETYPE::ACCUMULATE));
        if (pModule)
            pModule->SetDrawOff();
        
        Character().ClearCharge();
    };

    
    void CAttackB::OnRun(void)
    {
        if (Character().TestCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING))
        {
            CallDischargeWave();

            CAccumulateModule* pModule = static_cast<CAccumulateModule*>(Character().GetModule(MODULETYPE::ACCUMULATE));
            if (pModule)
                pModule->SetDrawOff();
		};

        CAttackCommon::OnRun();
    };

    
    void CAttackB::CallDischargeWave(void)
    {
        switch (Character().GetChargePhase())
        {
        case PLAYERTYPES::CHARGEPHASE_1ST:
            OnDischargeWave(MAGIC_GENERIC::STEP_ONE);
            break;

        case PLAYERTYPES::CHARGEPHASE_2ND:
            OnDischargeWave(MAGIC_GENERIC::STEP_TWO);
            break;

        case PLAYERTYPES::CHARGEPHASE_3RD:
            OnDischargeWave(MAGIC_GENERIC::STEP_THREE);
            break;
            
        default:
            break;
        };
    };


    //
    // *********************************************************************************
    //


    DEFINE_ENABLED_STATUS_FOR(CAttackBCharge, { PLAYERTYPES::STATUS_IDLE,
                                                PLAYERTYPES::STATUS_WALK,
                                                PLAYERTYPES::STATUS_RUN, });

    
    void CAttackBCharge::OnAttach(void)
    {
        // The guard charges from the native guard stance, never a slowed aerial B strike.
        if (Character().GetID() == PLAYERID::ID_ELITE_GUARD)
            Character().ChangeMotion("G2", true);
        else
            Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::ATTACK_B);

        Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().SetMotionSpeed(Character().GetID() == PLAYERID::ID_ELITE_GUARD ? 1.0f : 0.05f);

        Character().ResetVelocity();
        Character().ResetAcceleration();

        CAccumulateModule* pModule = static_cast<CAccumulateModule*>(Character().GetModule(MODULETYPE::ACCUMULATE));
        if (pModule)
        {
            pModule->SetEffectOff();
            pModule->SetDrawOff();
        };

        m_bCallEffect = false;
    };

    
    void CAttackBCharge::OnDetach(void)
    {
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);

        if (m_bCallEffect)
        {
            CAccumulateModule* pModule = static_cast<CAccumulateModule*>(Character().GetModule(MODULETYPE::ACCUMULATE));
            if (pModule)
            {
                pModule->SetEffectOff();
                pModule->SetDrawOff();
            };
        };
    };

    
    void CAttackBCharge::OnRun(void)
    {
        CAccumulateModule* pModule = static_cast<CAccumulateModule*>(Character().GetModule(MODULETYPE::ACCUMULATE));
        
        if (!m_bCallEffect && (StateMachine().GetStatusDuration() >= 0.3f))
        {
            if (pModule)
            {
                pModule->SetStepZero();
                pModule->SetDrawOn();
            };
            
            m_bCallEffect = true;
        };

		PLAYERTYPES::CHARGEPHASE phasePrev = Character().GetChargePhase();
		PLAYERTYPES::CHARGEPHASE phaseNow = PLAYERTYPES::CHARGEPHASE_ZERO;
        
        bool bResult = Character().CheckChargeTime(StateMachine().GetStatusDuration(), &phaseNow);

        if (bResult)
        {
            if (pModule)
            {
                pModule->SetEffectOff();
                pModule->SetDrawOff();
            };
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_ATTACK_B);
            return;
        };

        if ((phaseNow != phasePrev) && pModule)
        {
            switch (phaseNow)
            {
            case PLAYERTYPES::CHARGEPHASE_1ST:
                pModule->SetStepOne();
                break;

            case PLAYERTYPES::CHARGEPHASE_2ND:
                pModule->SetStepTwo();
                break;

            case PLAYERTYPES::CHARGEPHASE_3RD:
                pModule->SetStepThree();
                break;

            default:
                break;
            };
        };
    };


    //
    // *********************************************************************************
    //


    DEFINE_ENABLED_STATUS_FOR(CAttackKnife, { PLAYERTYPES::STATUS_IDLE,
                                              PLAYERTYPES::STATUS_WALK,
                                              PLAYERTYPES::STATUS_RUN,
                                              PLAYERTYPES::STATUS_ATTACK_KNIFE });

    
    void CAttackKnife::OnAttach(void)
    {
        if (Character().GetStatusPrev() == m_status)
            Character().ReplayMotion();
        else
            Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::ATTACK_KNIFE);

        Character().ResetAcceleration();
        Character().ResetVelocity();

        Character().SetPlayerFlag(PLAYERTYPES::FLAG_DISABLE_THROW_KNIFE);
    };

    
    void CAttackKnife::OnDetach(void)
    {
        Character().ClearPlayerFlag(PLAYERTYPES::FLAG_DISABLE_THROW_KNIFE);
    };

    
    void CAttackKnife::OnRun(void)
    {
        if (Character().TestCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING))
        {
			CGameSound::PlayObjectSE(m_pPlayerChr, SDCODE_SE(0x1020));
            Character().ShootingKnife();
            CGameEvent::SetPlayerTechnicalAction(Character().GetPlayerNo(), GAMETYPES::TECACT_KNIFE);

            Character().ClearPlayerFlag(PLAYERTYPES::FLAG_DISABLE_THROW_KNIFE);
        };

        if (Character().IsMotionEnd())
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };


    //
    // *********************************************************************************
    //


    DEFINE_ENABLED_STATUS_FOR(CAttackKnifeJump, { PLAYERTYPES::STATUS_JUMP,
                                                  PLAYERTYPES::STATUS_JUMP_2ND,
                                                  PLAYERTYPES::STATUS_AERIAL,
                                                  PLAYERTYPES::STATUS_AERIAL_MOVE,
                                                  PLAYERTYPES::STATUS_ATTACK_KNIFE_JUMP });

    
    void CAttackKnifeJump::OnAttach(void)
    {
        if (Character().GetStatusPrev() == m_status)
            Character().ReplayMotion();
        else
            Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::ATTACK_KNIFE_JUMP);

        Character().SetPlayerFlag(PLAYERTYPES::FLAG_AERIAL_STATUS);
        Character().SetPlayerFlag(PLAYERTYPES::FLAG_DISABLE_THROW_KNIFE);

        Character().SetCharacterFlag(CHARACTERTYPES::FLAG_FIXED_DIRECTION);
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_FIXED_MODEL_ROTATION);
    };

    
    void CAttackKnifeJump::OnDetach(void)
    {
        Character().ClearPlayerFlag(PLAYERTYPES::FLAG_DISABLE_THROW_KNIFE);
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_FIXED_DIRECTION);
    };

    
    void CAttackKnifeJump::OnRun(void)
    {
        // Enemy clips lack the turtles' projectile marker. Release once per request.
        const bool expansion = Character().GetID() >= PLAYERID::ID_HOMELANDER;
        const bool release = Character().TestCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING) ||
            (expansion && StateMachine().GetStatusDuration() >= 0.12f);
        if (release && Character().TestPlayerFlag(PLAYERTYPES::FLAG_DISABLE_THROW_KNIFE))
        {
            CGameSound::PlayObjectSE(m_pPlayerChr, SDCODE_SE(4128));
            Character().ShootingKnife();
            CGameEvent::SetPlayerTechnicalAction(Character().GetPlayerNo(), GAMETYPES::TECACT_KNIFE_JUMP);

            Character().ClearPlayerFlag(PLAYERTYPES::FLAG_DISABLE_THROW_KNIFE);
        };
    };


    //
    // *********************************************************************************
    //


    DEFINE_ENABLED_STATUS_FOR(CAttackRun, { PLAYERTYPES::STATUS_RUN,
                                            PLAYERTYPES::STATUS_WALK });    

    
    void CAttackRun::OnAttach(void)
    {
        Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::ATTACK_RUN,
                                 (Character().GetID() >= PLAYERID::ID_HOMELANDER));
        Character().ResetAcceleration();

        if (Character().GetID() >= PLAYERID::ID_HOMELANDER)
        {
            // Keep smooth forward momentum in the exact movement direction during moving-F attack
            // and allow seamless combo chaining (Walk+F -> F -> F -> D)
            Character().ClearPlayerFlag(PLAYERTYPES::FLAG_REQUEST_ATTACK_MASK);
            Character().SetPlayerFlag(PLAYERTYPES::FLAG_ENABLE_ATTACK_CONNECT);

            Character().SetCharacterFlag(CHARACTERTYPES::FLAG_FIXED_DIRECTION);
            Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
            Character().SetMotionSpeed(1.15f);

            RwV3d vVel = { 0.0f, 0.0f, Character().Feature().m_fRunMoveSpeed * 0.85f };
            Character().RotateVectorByDirection(&vVel, &vVel);
            Character().SetVelocity(&vVel);
        }
        else
        {
            Character().ResetVelocity();
        };
        
        CGameSound::PlayAttackSE(&Character());
	};

    
    void CAttackRun::OnDetach(void)
    {
        if (Character().GetID() >= PLAYERID::ID_HOMELANDER)
        {
            Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_FIXED_DIRECTION);
            Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
            Character().ResetVelocity();
        };
    };


    void CAttackRun::OnRun(void)
    {
        if (Character().GetID() >= PLAYERID::ID_HOMELANDER)
        {
            uint32 mask = PLAYERTYPES::FLAG_REQUEST_ATTACK_A;
            if (ExpansionCombat::IsMixupComboUnlocked(Character().GetPlayerNo()))
                mask |= PLAYERTYPES::FLAG_REQUEST_ATTACK_B;
            uint32 result = Character().CheckAttackConnect(static_cast<PLAYERTYPES::FLAG>(mask));
            if (result == PLAYERTYPES::FLAG_REQUEST_ATTACK_A)
            {
                StateMachine().ChangeStatus(PLAYERTYPES::STATUS_ATTACK_AA);
                return;
            }
            else if ((result == PLAYERTYPES::FLAG_REQUEST_ATTACK_B) &&
                     ExpansionCombat::IsMixupComboUnlocked(Character().GetPlayerNo()))
            {
                StateMachine().ChangeStatus(PLAYERTYPES::STATUS_ATTACK_AAC);
                return;
            };

            const CCharacter::COLLISIONWALLINFO* pWallInfo = Character().GetCollisionWall();
            if (pWallInfo && pWallInfo->m_bHit)
            {
                Character().ResetVelocity();
            }
            else
            {
                const float fEnd = Character().GetMotionEndTime();
                const float fRatio = (fEnd > 0.05f) ? Clamp(1.0f - (Character().GetMotionTime() / fEnd), 0.25f, 1.0f) : 0.5f;
                RwV3d vVel = { 0.0f, 0.0f, Character().Feature().m_fRunMoveSpeed * 0.85f * fRatio };
                Character().RotateVectorByDirection(&vVel, &vVel);
                Character().SetVelocity(&vVel);
            };
        };

        CAttackCommon::OnRun();
    };
};