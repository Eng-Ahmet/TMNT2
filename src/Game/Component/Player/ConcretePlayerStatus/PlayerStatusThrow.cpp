#include "PlayerStatusThrow.hpp"

#include "Game/Component/GameData/GameData.hpp"
#include "Game/Component/GameMain/GameEvent.hpp"
#include "Game/Component/GameMain/GameProperty.hpp"
#include "Game/Component/Module/AccumulateModule.hpp"
#include "Game/Component/Player/PlayerStateMachine.hpp"
#include "Game/Component/Player/PlayerCharacter.hpp"
#include "Game/Component/Player/PlayerTracer.hpp"
#include "Game/Component/Player/PlayerUtil.hpp"
#include "Game/Component/Player/CarryConfig.hpp"
#include "Game/Component/Gimmick/ConcreteGimmick/ThrowingGimmick.hpp"
#include "Game/Component/Effect/EffectManager.hpp"
#include "Game/System/Hit/HitCatchData.hpp"
#include "Game/System/Hit/HitAttackData.hpp"
#include "Game/System/Hit/HitAttackManager.hpp"
#include "Game/System/GameObject/GameObjectManager.hpp"
#include "Game/System/Model/Model.hpp"
#include "Game/System/Sound/GameSound.hpp"
#include "Game/System/Misc/Gamepad.hpp"


namespace PlayerStatus
{
    DEFINE_ENABLED_STATUS_FOR(CLiftChallenge, { PLAYERTYPES::STATUS_GUARD_READY,
                                                PLAYERTYPES::STATUS_GUARD });


    void CLiftChallenge::OnAttach(void)
    {
        Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::LIFT_CHALLENGE);
        if (CarryConfig::Find(Character().GetID()))
        {
            Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
            Character().SetMotionSpeed(1.4f);
        };
    };


    void CLiftChallenge::OnDetach(void)
    {
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().LiftInfo().m_bLiftSuccess = false;
    };


    void CLiftChallenge::OnRun(void)
    {
        //  Expansion characters (Shredder, Usagi, Elite Guard, Hun): use a consistent, reliable
        //  front STATUS_THROW catch sphere targeting BOTH enemies/Fugitoid and throwable gimmicks,
        //  while raw boss-motion hit spheres are suppressed in CalcAttackPower().
        const CarryConfig::ENTRY* pCarry = CarryConfig::Find(Character().GetID());
        if (pCarry &&
            !Character().LiftInfo().m_bLiftSuccess &&
            (StateMachine().GetStatusDuration() <= 0.35f))
        {
            RwV3d vBody = Math::VECTOR3_ZERO;
            Character().GetBodyPosition(&vBody);

            RwV3d vOffset = { 0.0f, 0.0f, 0.9f };
            Character().RotateVectorByDirection(&vOffset, &vOffset);

            RwSphere sphere;
            Math::Vec3_Add(&sphere.center, &vBody, &vOffset);
            sphere.radius = 0.85f;

            CHitAttackData hitAttack;
            hitAttack.SetObject(Character().GetHandle());
            hitAttack.SetObjectPos(&vBody);
            hitAttack.SetShape(CHitAttackData::SHAPE_SPHERE);
            hitAttack.SetSphere(&sphere);
            hitAttack.SetPower(20);
            hitAttack.SetStatus(CHitAttackData::STATUS_THROW);
            hitAttack.SetTarget(CHitAttackData::TARGET_ENEMY_GIMMICK);
            CHitAttackManager::RegistAttack(&hitAttack);
        };

        if (Character().LiftInfo().m_bLiftSuccess)
        {
            CGameObject* pLiftObj = CGameObjectManager::GetObject(Character().LiftInfo().m_szLiftObjectName);
            if (pLiftObj)
            {
                switch (pLiftObj->GetType())
                {
                case GAMEOBJECTTYPE::CHARACTER:
                    {
                        CCharacter* pCharacter = static_cast<CCharacter*>(pLiftObj);
                        if (pCharacter->GetCharacterType() == CCharacter::TYPE_PLAYER)
                        {
                            CPlayerCharacter* pPlayerCharacter = static_cast<CPlayerCharacter*>(pCharacter);
                            if (IsCombinationPossible(m_pPlayerChr, pPlayerCharacter) && (pPlayerCharacter->GetID() != -1))
                                ChangeCombinationStep(pLiftObj);
                        }
                        else
                        {
                            ASSERT(pCharacter->GetCharacterType() == CCharacter::TYPE_ENEMY);

                            if (Character().LiftInfo().m_iStatus == CHitCatchData::RESULT_THROWBACK)
                                ChangeBackThrowStep(pLiftObj);
                            else
                                ChangeCatchStep(pLiftObj);
                        };
                    }
                    break;

                case GAMEOBJECTTYPE::GIMMICK:
                    {
                        ChangeCatchStep(pLiftObj);
                    }
                    break;

                default:
                    break;
                };
            };
        };

        if (Character().IsMotionEnd() || (pCarry && (StateMachine().GetStatusDuration() >= 0.42f)))
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };


    void CLiftChallenge::ChangeCatchStep(CGameObject* pObject)
    {
        StateMachine().ChangeStatus(PLAYERTYPES::STATUS_LIFT_SUCCESS);

        CGameObjectManager::SendMessage(pObject, CHARACTERTYPES::MESSAGEID_CATCH, &Character().LiftInfo().m_iStatus);
    };


    void CLiftChallenge::ChangeCombinationStep(CGameObject* pObject)
    {
        StateMachine().ChangeStatus(PLAYERTYPES::STATUS_THROW_COMBINATION);

        CGameObjectManager::SendMessage(pObject, CHARACTERTYPES::MESSAGEID_COMBINATION);
    };


    void CLiftChallenge::ChangeBackThrowStep(CGameObject* pObject)
    {
        StateMachine().ChangeStatus(PLAYERTYPES::STATUS_THROW_BACK);

        CGameObjectManager::SendMessage(pObject, CHARACTERTYPES::MESSAGEID_CATCH, &Character().LiftInfo().m_iStatus);
    };


    bool CLiftChallenge::IsCombinationPossible(CPlayerCharacter* pPlayerChrLifting, CPlayerCharacter* pPlayerChrLifted)
    {
        PLAYERID::VALUE playerIdA = pPlayerChrLifting->GetID();
        PLAYERID::VALUE playerIdB = pPlayerChrLifted->GetID();

        bool bIsTurtleA = (playerIdA >= PLAYERID::ID_LEO) && (playerIdA <= PLAYERID::ID_DON);
        bool bIsTurtleB = (playerIdB >= PLAYERID::ID_LEO) && (playerIdB <= PLAYERID::ID_DON);

        if (bIsTurtleA && bIsTurtleB)
            return true;

        return false;
    };
    

    //
    // *********************************************************************************
    //

    
    DEFINE_ENABLED_STATUS_FOR(CLiftSuccess, { PLAYERTYPES::STATUS_LIFT_CHALLENGE,
                                              PLAYERTYPES::STATUS_ATTACK_AAC });


    void CLiftSuccess::OnAttach(void)
    {
        Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::LIFT_SUCCESS);
        Character().LiftInfo().m_bMissThrow = true;
        Character().SetEnableBodyHit(false);
        PlayerUtil::CallVoiceOfLiftUp(m_pPlayerChr);
    };


    void CLiftSuccess::OnDetach(void)
    {
        Character().SetEnableBodyHit(true);

        if (Character().LiftInfo().m_bMissThrow)
            Throw::SendMissThrowCommon(Character());
    };


    void CLiftSuccess::OnRun(void)
    {
        if (Throw::SendPositionCommon(Character()))
        {
            const bool bExpansion = (CarryConfig::Find(Character().GetID()) != nullptr);
            const bool bDone = bExpansion
                             ? (StateMachine().GetStatusDuration() >= 0.18f)
                             : Character().IsMotionEnd();
            if (bDone)
            {
                Character().LiftInfo().m_bMissThrow = false;
                StateMachine().ChangeStatus(PLAYERTYPES::STATUS_LIFT);
            };
        };
    };


    //
    // *********************************************************************************
    //

    
    DEFINE_ENABLED_STATUS_FOR(CLift, { PLAYERTYPES::STATUS_LIFT_SUCCESS,
                                       PLAYERTYPES::STATUS_LIFT_WALK });


    void CLift::OnAttach(void)
    {
        Character().ResetVelocity();
        Character().ResetAcceleration();
        Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::LIFT);
        Character().LiftInfo().m_bMissThrow = true;
    };


    void CLift::OnDetach(void)
    {
        if (Character().LiftInfo().m_bMissThrow)
            Throw::SendMissThrowCommon(Character());
    };


    void CLift::OnRun(void)
    {
        Throw::SendPositionCommon(Character());
    };


    //
    // *********************************************************************************
    //


    DEFINE_ENABLED_STATUS_FOR(CLiftWalk, { PLAYERTYPES::STATUS_LIFT });


    void CLiftWalk::OnAttach(void)
    {
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_FIXED_DIRECTION);
        Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::LIFT_WALK);
        Character().LiftInfo().m_bMissThrow = true;
    };


    void CLiftWalk::OnDetach(void)
    {
        if (Character().LiftInfo().m_bMissThrow)
            Throw::SendMissThrowCommon(Character());
    };


    void CLiftWalk::OnRun(void)
    {
        RwV3d vVelocity = { 0.0f, 0.0f, Character().Feature().m_fLiftWalkMoveSpeed * 0.6f };
        Character().RotateVectorByDirection(&vVelocity, &vVelocity);
        Character().SetVelocity(&vVelocity);
        
        Throw::SendPositionCommon(Character());
    };

    
    //
    // *********************************************************************************
    //


    DEFINE_ENABLED_STATUS_FOR(CThrow, { PLAYERTYPES::STATUS_LIFT,
                                        PLAYERTYPES::STATUS_LIFT_WALK });


    void CThrow::OnAttach(void)
    {
        Character().ResetVelocity();
        Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::THROW, true);

        const CarryConfig::ENTRY* pCarry = CarryConfig::Find(Character().GetID());
        if (pCarry)
        {
            // Lock facing direction & model rotation during throw so character never rotates unexpectedly
            Character().SetCharacterFlag(CHARACTERTYPES::FLAG_FIXED_DIRECTION | CHARACTERTYPES::FLAG_FIXED_MODEL_ROTATION);
            Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
            Character().SetMotionSpeed(1.5f);
            CGameSound::PlayAttackSE(m_pPlayerChr);
        };

        CGameObject* pLiftObj = CGameObjectManager::GetObject(Character().LiftInfo().m_szLiftObjectName);
        ASSERT(pLiftObj);

        if (pCarry && pLiftObj && (pLiftObj->GetType() == GAMEOBJECTTYPE::GIMMICK))
        {
            // Center the gimmick's physics collision origin straight along the character's forward
            // facing axis before launching so thrown objects fly accurately along the aim line.
            CGimmick* pGimmick = static_cast<CGimmick*>(pLiftObj);
            if ((pGimmick->GetID() == GIMMICKID::ID_N_THROW) ||
                (pGimmick->GetID() == GIMMICKID::ID_N_ITEMBX))
            {
                RwV3d vOrigin = *Character().GetModel()->GetBonePositionFromID(pCarry->m_idHeadBone);
                RwV3d vFwd = { 0.0f, 0.0f, 0.45f };
                Character().RotateVectorByDirection(&vFwd, &vFwd);
                vOrigin.x += vFwd.x;
                vOrigin.y += pCarry->m_fGimmickAboveHead + 0.35f;
                vOrigin.z += vFwd.z;
                static_cast<CThrowingGimmick*>(pGimmick)->SetThrowOrigin(vOrigin);
            };
        };

        RwV3d vArc = { 0.0f, 1.0f, 1.0f };
        Character().RotateVectorByDirection(&vArc, &vArc);
		Math::Vec3_Normalize(&vArc, &vArc);

        CGameObjectManager::SendMessage(pLiftObj, CHARACTERTYPES::MESSAGEID_THROW, &vArc);

        CGameEvent::SetPlayerTechnicalAction(Character().GetPlayerNo(), GAMETYPES::TECACT_THROW);
    };


    void CThrow::OnDetach(void)
    {
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL |
                                       CHARACTERTYPES::FLAG_FIXED_DIRECTION |
                                       CHARACTERTYPES::FLAG_FIXED_MODEL_ROTATION);
    };


    void CThrow::OnRun(void)
    {
        const bool bExpansion = (CarryConfig::Find(Character().GetID()) != nullptr);
        if (Character().IsMotionEnd() || (bExpansion && (StateMachine().GetStatusDuration() >= 0.42f)))
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };

    
    //
    // *********************************************************************************
    //


    DEFINE_ENABLED_STATUS_FOR(CThrowBack, { PLAYERTYPES::STATUS_LIFT,
                                            PLAYERTYPES::STATUS_LIFT_WALK,
                                            PLAYERTYPES::STATUS_LIFT_CHALLENGE,
                                            PLAYERTYPES::STATUS_ATTACK_AAC });


    void CThrowBack::OnAttach(void)
    {
        Character().ResetVelocity();
        Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::THROW_BACK, true);
        // An already carried enemy needs an explicit release. Counters use CATCH instead.
        const auto previous = Character().GetStatusPrev();
        if (previous == PLAYERTYPES::STATUS_LIFT || previous == PLAYERTYPES::STATUS_LIFT_WALK)
        {
            CGameObject* held = CGameObjectManager::GetObject(Character().LiftInfo().m_szLiftObjectName);
            if (held)
            {
                RwV3d arc = { 0.0f, 0.8f, -1.0f };
                Character().RotateVectorByDirection(&arc, &arc);
                Math::Vec3_Normalize(&arc, &arc);
                CGameObjectManager::SendMessage(held, CHARACTERTYPES::MESSAGEID_THROW, &arc);
                CGameEvent::SetPlayerTechnicalAction(Character().GetPlayerNo(), GAMETYPES::TECACT_THROW);
                OUTPUT("[DBG][BackThrow] %s arc=(%.2f,%.2f,%.2f)\n", Character().GetName(), arc.x, arc.y, arc.z);
            }
        }
        else
            Character().SetEnableBodyHit(false);
        if (CarryConfig::Find(Character().GetID()))
        {
            Character().SetCharacterFlag(CHARACTERTYPES::FLAG_FIXED_DIRECTION | CHARACTERTYPES::FLAG_FIXED_MODEL_ROTATION);
            Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
            Character().SetMotionSpeed(1.4f);
        };

        PlayerUtil::CallVoiceOfBackThrow(m_pPlayerChr);
    };


    void CThrowBack::OnDetach(void)
    {
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL |
                                       CHARACTERTYPES::FLAG_FIXED_DIRECTION |
                                       CHARACTERTYPES::FLAG_FIXED_MODEL_ROTATION);
        Character().SetEnableBodyHit(true);
    };


    void CThrowBack::OnRun(void)
    {
        const bool bExpansion = (CarryConfig::Find(Character().GetID()) != nullptr);
        if (Character().IsMotionEnd() || (bExpansion && (StateMachine().GetStatusDuration() >= 0.50f)))
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };

    
    //
    // *********************************************************************************
    //


    DEFINE_EMPTY_ENABLED_STATUS_FOR(CThrowCombination, true);


    void CThrowCombination::OnAttach(void)
    {
        Character().ResetVelocity();
        Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::THROW_COMBINATION);
        Character().SetEnableCatchHit(false);
        Character().SetEnableBodyHit(false);
        
        m_iMotionStep = 0;
    };


    void CThrowCombination::OnDetach(void)
    {
        Character().SetEnableCatchHit(true);
        Character().SetEnableBodyHit(true);
    };


    void CThrowCombination::OnRun(void)
    {
        switch (m_iMotionStep)
        {
        case 0:
            {
                if (Character().IsMotionEnd())
                {
                    Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::THROW_COMBINATION);
                    m_iMotionStep = 1;
                };
            }
            break;

        case 1:
            {
                if (Character().IsMotionEnd())
                    StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
            }
            break;

        default:
            break;
        };
    };

    
    //
    // *********************************************************************************
    //


    DEFINE_EMPTY_ENABLED_STATUS_FOR(CCaught, true);


    void CCaught::OnAttach(void)
    {
        Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::CAUGHT);
        Character().SetEnableCatchHit(false);
        Character().SetEnableBodyHit(false);
        Character().ClearPlayerFlag(PLAYERTYPES::FLAG_AERIAL_STATUS);
        Character().ResetVelocity();
        Character().ResetAcceleration();

        IGamepad::StartVibration(Character().GetPadID(), IGamepad::VIBRATIONTYPE_NORMAL, 0.2f);
    };


    void CCaught::OnDetach(void)
    {
        Character().SetEnableCatchHit(true);
        Character().SetEnableBodyHit(true);
    };


    void CCaught::OnRun(void)
    {
        ;
    };

    
    //
    // *********************************************************************************
    //


    DEFINE_ENABLED_STATUS_FOR(CLifted, { PLAYERTYPES::STATUS_CAUGHT,
                                         PLAYERTYPES::STATUS_LIFTED_WALK });


    void CLifted::OnAttach(void)
    {
        Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::LIFTED);
    };


    void CLifted::OnDetach(void)
    {
        ;
    };


    void CLifted::OnRun(void)
    {
        ;
    };

    
    //
    // *********************************************************************************
    //


    DEFINE_ENABLED_STATUS_FOR(CLiftedWalk, { PLAYERTYPES::STATUS_LIFTED });
    

    void CLiftedWalk::OnAttach(void)
    {
        Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::LIFTED_WALK);
    };
    

    void CLiftedWalk::OnDetach(void)
    {
        ;
    };
    

    void CLiftedWalk::OnRun(void)
    {
        Character().ClearPlayerFlag(PLAYERTYPES::FLAG_AERIAL_STATUS);
    };
    
    
    //
    // *********************************************************************************
    //


    DEFINE_ENABLED_STATUS_FOR(CThrown, { PLAYERTYPES::STATUS_LIFTED,
                                         PLAYERTYPES::STATUS_LIFTED_WALK,
                                         PLAYERTYPES::STATUS_CAUGHT });


    void CThrown::OnAttach(void)
    {
        Character().SetEnableBodyHit(false);
        Character().SetEnableCatchHit(false);

        /* init direction */
        RwV3d vDirection = Math::VECTOR3_ZERO;
        Character().GetVelocity(&vDirection);
        vDirection.y = 0.0f;

        Math::Vec3_Normalize(&vDirection, &vDirection);
        Math::Vec3_Negate(&vDirection, &vDirection);

        Character().AttackParameter().m_vDirection = vDirection;
        Character().AttackParameter().m_direction = CHARACTERTYPES::ATTACKDIRECTIONTYPE_FRONT;

        /* init velocity */
        Character().GetVelocity(&Character().AttackParameter().m_vVelocity);

        /* init other */
        StateMachine().ChangeStatus(PLAYERTYPES::STATUS_FLYAWAY_FRONT);

        CGameEvent::SetPlayerDamaged(Character().GetPlayerNo());
    };


    void CThrown::OnDetach(void)
    {
        Character().ClearPlayerFlag(PLAYERTYPES::FLAG_AERIAL_STATUS);
        Character().SetEnableBodyHit(true);
        Character().SetEnableCatchHit(true);
        Character().SetPlayerFlag(PLAYERTYPES::FLAG_AERIAL_STATUS);
    };


    void CThrown::OnRun(void)
    {
        ;
    };

    
    //
    // *********************************************************************************
    //


    DEFINE_EMPTY_ENABLED_STATUS_FOR(CThrownBack, true);


    void CThrownBack::OnAttach(void)
    {
        Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::THROWN_BACK);
    };


    void CThrownBack::OnDetach(void)
    {
        ;
    };


    void CThrownBack::OnRun(void)
    {
        if (Character().IsMotionEnd())
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };

    
    //
    // *********************************************************************************
    //


    DEFINE_EMPTY_ENABLED_STATUS_FOR(CThrownCombination, true);


    void CThrownCombination::OnAttach(void)
    {
        Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::THROWN_COMBINATION1);
        Character().SetCharacterFlag(CHARACTERTYPES::FLAG_CANCEL_GRAVITY);
        Character().ClearPlayerFlag(PLAYERTYPES::FLAG_AERIAL_STATUS);
        Character().SetEnableCatchHit(false);

        CGameEvent::SetPlayerTechnicalAction(Character().GetPlayerNo(), GAMETYPES::TECACT_COMBINATION);

        IGamepad::StartVibration(Character().GetPadID(), IGamepad::VIBRATIONTYPE_NORMAL, 0.2f);

        m_fStartTimer = 0.0f;
        m_hEffect = 0;
        m_iMotionStep = 0;
    };


    void CThrownCombination::OnDetach(void)
    {
        if (m_hEffect)
        {
            CEffectManager::Finish(m_hEffect);
            m_hEffect = 0;
        };

        Character().SetEnableCatchHit(true);
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_CANCEL_GRAVITY);
    };


    void CThrownCombination::OnRun(void)
    {
        switch (m_iMotionStep)
        {
        case 0:
            {
                SetVelocity();
                if (Character().IsMotionEnd())
                {
                    Character().ResetVelocity();
                    Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_FIXED_DIRECTION);
                    Character().ChangeMotion(PLAYERTYPES::MOTIONNAMES::THROWN_COMBINATION2);

                    RwV3d vPosition = Math::VECTOR3_ZERO;
                    Character().GetPosition(&vPosition);

                    m_hEffect = CEffectManager::Play(PLAYERTYPES::EFFECTNAMES::THROW_COMBINATION, &vPosition);
                    ASSERT(m_hEffect);

                    m_iMotionStep = 1;
                    m_fStartTimer = CGameProperty::GetTotalElapsedTime();
                }
            };
            break;

        case 1:
            {
                ASSERT(m_hEffect);

                float fMoveSpeed = Character().Feature().m_fRunMoveSpeed;
                RwV3d vVelocity = { 0.0f, 0.0f, fMoveSpeed };

                Character().RotateVectorByDirection(&vVelocity, &vVelocity);
                Character().SetVelocity(&vVelocity);

                RwV3d vPosition = Math::VECTOR3_ZERO;
                Character().GetBodyPosition(&vPosition);

                CEffectManager::SetPosition(m_hEffect, &vPosition);
                CEffectManager::SetDirection(m_hEffect, Character().GetDirection());

                if ((CGameProperty::GetTotalElapsedTime() - m_fStartTimer) > 2.0f)
                {
                    CEffectManager::Finish(m_hEffect);
                    Character().ChangeStatus(PLAYERTYPES::STATUS_THROWN_COMBINATION_END);
                };
            }
            break;

        default:
            break;
        };
    };


    void CThrownCombination::SetVelocity(void)
    {
        CGameObject* pLiftObj = CGameObjectManager::GetObject(Character().LiftInfo().m_szLiftObjectName);
        if (pLiftObj && pLiftObj->GetType() == GAMEOBJECTTYPE::CHARACTER)
        {
            CPlayerCharacter* pCharacter = static_cast<CPlayerCharacter*>(pLiftObj);
            ASSERT(pCharacter->GetCharacterType() == CPlayerCharacter::TYPE_PLAYER);

            RwV3d vVelocity = Math::VECTOR3_AXIS_Z;
            pCharacter->RotateVectorByDirection(&vVelocity, &vVelocity);

            RwV3d vPositionMe = Math::VECTOR3_ZERO;
            Character().GetPosition(&vPositionMe);

            RwV3d vPositionLift = Math::VECTOR3_ZERO;
            pCharacter->GetPosition(&vPositionLift);

            Math::Vec3_Add(&vVelocity, &vVelocity, &vPositionLift);
            Math::Vec3_Sub(&vVelocity, &vVelocity, &vPositionMe);
            Math::Vec3_Scale(&vVelocity, &vVelocity, (1.0f / CGameProperty::GetElapsedTime()));

            Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_FIXED_DIRECTION);
            Character().SetDirection(pCharacter->GetDirection());
            Character().SetVelocity(&vVelocity);
            Character().SetCharacterFlag(CHARACTERTYPES::FLAG_FIXED_DIRECTION);
        };
    };

    
    //
    // *********************************************************************************
    //


    DEFINE_ENABLED_STATUS_FOR(CThrownCombinationEnd, { PLAYERTYPES::STATUS_THROWN_COMBINATION });


    void CThrownCombinationEnd::OnAttach(void)
    {
        StateMachine().ChangeStatus(PLAYERTYPES::STATUS_AERIAL);
    };


    void CThrownCombinationEnd::OnDetach(void)
    {
        ;
    };


    void CThrownCombinationEnd::OnRun(void)
    {
        ;
    };


    //
    // *********************************************************************************
    //


    DEFINE_ENABLED_STATUS_FOR(CThrownMiss, { PLAYERTYPES::STATUS_CAUGHT,
                                             PLAYERTYPES::STATUS_LIFTED,
                                             PLAYERTYPES::STATUS_LIFTED_WALK });


    void CThrownMiss::OnAttach(void)
    {
        Character().SetEnableBodyHit(true);
        Character().SetEnableCatchHit(true);
        StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };


    void CThrownMiss::OnDetach(void)
    {
        ;
    };


    void CThrownMiss::OnRun(void)
    {
        ;
    };


    //
    // *********************************************************************************
    //


    namespace Throw
    {
        void SendMissThrowCommon(CPlayerCharacter& rPlayerChr)
        {
            CGameObject* pLiftObj = CGameObjectManager::GetObject(rPlayerChr.LiftInfo().m_szLiftObjectName);
            if (pLiftObj)
            {
                RwMatrix matrix;
                RwMatrixSetIdentity(&matrix);
                Math::Matrix_RotateY(&matrix, rPlayerChr.GetDirection());

                RwV3d vVelocity = { 0.0f, -1.0f, 1.0f };
                RwV3dTransformVector(&vVelocity, &vVelocity, &matrix);

                Math::Vec3_Normalize(&vVelocity, &vVelocity);
                Math::Vec3_Scale(&vVelocity, &vVelocity, -0.2f);
                
                CGameObjectManager::SendMessage(pLiftObj, CHARACTERTYPES::MESSAGEID_MISSTHROW, &vVelocity);
            };
        };


        bool SendPositionCommon(CPlayerCharacter& rPlayerChr)
        {
            CGameObject* pLiftObj = CGameObjectManager::GetObject(rPlayerChr.LiftInfo().m_szLiftObjectName);
			if (!pLiftObj)
			{
				rPlayerChr.ChangeStatus(PLAYERTYPES::STATUS_IDLE);
                return false;
			};

            CModel* pModel = rPlayerChr.GetModel();
            ASSERT(pModel);

            CCharacter::MSG_LIFT_INFO liftinfo = {};
            const CarryConfig::ENTRY* pCarry = CarryConfig::Find(rPlayerChr.GetID());
            if (pCarry)
            {
                //  Expansion character: anchor over own head bone.
                //  CThrowingGimmick rotates carried objects -90 deg around Z so their +Y height
                //  extends along local +X (character LEFT) by ~2 * radius, and adds +fOffsetH to Y.
                //  Offsetting the anchor along local -X (character RIGHT) by the gimmick's radius
                //  replicates the Turtle right-hand (bone 3) anchor and centers every object overhead.
                RwV3d vLiftPos = *pModel->GetBonePositionFromID(pCarry->m_idHeadBone);
                if (pLiftObj->GetType() == GAMEOBJECTTYPE::GIMMICK)
                {
                    float fHalfLen = 0.70f;
                    CGimmick* pGimmick = static_cast<CGimmick*>(pLiftObj);
                    if ((pGimmick->GetID() == GIMMICKID::ID_N_THROW) ||
                        (pGimmick->GetID() == GIMMICKID::ID_N_ITEMBX))
                    {
                        fHalfLen = static_cast<CThrowingGimmick*>(pGimmick)->GetLiftRadius() * 0.90f;
                    };

                    RwV3d vRightLocal = { -fHalfLen, 0.0f, 0.0f };
                    RwV3d vRightWorld = Math::VECTOR3_ZERO;
                    rPlayerChr.RotateVectorByDirection(&vRightWorld, &vRightLocal);
                    vLiftPos.x += vRightWorld.x;
                    vLiftPos.z += vRightWorld.z;
                    vLiftPos.y += pCarry->m_fGimmickAboveHead;
                }
                else
                {
                    vLiftPos.y += pCarry->m_fAboveHeadBone;
                };
                liftinfo.m_vPosition = vLiftPos;
            }
            else
            {
                liftinfo.m_vPosition = *pModel->GetBonePositionFromID(3);
            };
            liftinfo.m_fDirection   = rPlayerChr.GetDirection();
            liftinfo.m_iStatus      = rPlayerChr.GetStatus();
            
            if (rPlayerChr.GetStatus() == PLAYERTYPES::STATUS_LIFT_SUCCESS)
            {
                CGameObjectManager::SendMessage(pLiftObj, CHARACTERTYPES::MESSAGEID_LIFT, &liftinfo);
                return true;
            };

            if (pLiftObj->GetType() != GAMEOBJECTTYPE::CHARACTER)
            {
                CGameObjectManager::SendMessage(pLiftObj, CHARACTERTYPES::MESSAGEID_LIFT, &liftinfo);
                return true;
            };
            
			RwV3d vTarPos = Math::VECTOR3_ZERO;
			static_cast<CCharacter*>(pLiftObj)->GetPosition(&vTarPos);

			RwV3d vMePos = Math::VECTOR3_ZERO;
			rPlayerChr.GetPosition(&vMePos);

			RwV3d vDltPos = Math::VECTOR3_ZERO;
			Math::Vec3_Sub(&vDltPos, &vTarPos, &vMePos);
			vDltPos.y = 0.0f;

			float fDist = Math::Vec3_Length(&vDltPos);
            const float fMaxLiftDist = pCarry ? 1.25f : 0.8f;
            if (fDist <= fMaxLiftDist)
            {
                CGameObjectManager::SendMessage(pLiftObj, CHARACTERTYPES::MESSAGEID_LIFT, &liftinfo);
                return true;
            };

            rPlayerChr.ChangeStatus(PLAYERTYPES::STATUS_IDLE);
            return false;
        }; 
    };
};