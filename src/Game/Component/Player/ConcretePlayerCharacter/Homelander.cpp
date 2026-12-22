#include "Homelander.hpp"

#include "Game/Component/Player/PlayerStateMachine.hpp"
#include "Game/Component/Player/PlayerStatus.hpp"
#include "Game/Component/Module/ModuleManager.hpp"
#include "Game/Component/Module/BandanaModule.hpp"
#include "Game/Component/Module/CircleShadowModule.hpp"
#include "Game/Component/Effect/MagicManager.hpp"
#include "Game/Component/Effect/MagicID.hpp"
#include "Game/Component/Effect/EffectManager.hpp"
#include "Game/System/Model/Model.hpp"
#include "Game/System/Sound/GameSound.hpp"


namespace Homelander
{
    DEFINE_ENABLED_STATUS_FOR(CAttackJump, { PLAYERTYPES::STATUS_JUMP,
                                             PLAYERTYPES::STATUS_JUMP_2ND,
                                             PLAYERTYPES::STATUS_JUMP_WALL,
                                             PLAYERTYPES::STATUS_AERIAL,
                                             PLAYERTYPES::STATUS_AERIAL_MOVE });


    void CAttackJump::OnAttach(void)
    {
        Character().ChangeMotion(Homelander::MOTIONNAMES::ATTACK_JUMP);

        RwV3d vVelocity = Math::VECTOR3_ZERO;
        Character().RotateVectorByDirection(&vVelocity, &Homelander::JUMPATTACK_VELOCITY);
        Character().SetVelocity(&vVelocity);

        CHARACTERTYPES::FLAG cflag = CHARACTERTYPES::FLAG_FIXED_MODEL_ROTATION
                                   | CHARACTERTYPES::FLAG_CLAMP_VELOCITY_XZ;
        Character().ClearCharacterFlag(cflag);

        CGameSound::PlayAttackSE(m_pPlayerChr);
    };


    void CAttackJump::OnDetach(void)
    {
        ;
    };


    void CAttackJump::OnRun(void)
    {
        const CCharacter::COLLISIONWALLINFO* pWallInfo = Character().GetCollisionWall();
        ASSERT(pWallInfo);

        if (pWallInfo->m_bHit)
        {
            RwV3d vVelocity = Math::VECTOR3_ZERO;

            Character().GetVelocity(&vVelocity);

            vVelocity.x = 0.0f;
            vVelocity.z = 0.0f;

            Character().SetVelocity(&vVelocity);
        };
    };


    //
    // *********************************************************************************
    //


    static void SpawnShredderProjectile(MAGICID::VALUE magicId,
                                        const RwV3d* pvPos,
                                        float fDir,
                                        CPlayerCharacter* pChr,
                                        float fSpeed,
                                        int32 nDamage)
    {
        CMagicManager::CParameter param;
        param.SetPositon(pvPos);
        param.SetDirection(fDir);
        param.SetObject(pChr);

        uint32 hMagic = CMagicManager::Play(magicId, &param);
        if (hMagic)
        {
            if (fSpeed > 0.0f)
                CMagicManager::SetSpeed(hMagic, fSpeed);
            CMagicManager::SetDamage(hMagic, nDamage);
        };
    };


    void CAttackAABBC::OnAttach(void)
    {
        m_bDischarged = false;
        PlayerStatus::CAttackAABBC::OnAttach();
        Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().SetMotionSpeed(Character().GetID() == PLAYERID::ID_USAGI ? 1.25f : 1.15f);
    };


    void CAttackAABBC::OnRun(void)
    {
        if (!m_bDischarged)
        {
            float fTime = Character().GetMotionTime();
            float fEnd  = Character().GetMotionEndTime();
            if (Character().TestCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING) ||
                (fEnd > 0.0f && fTime >= (fEnd * 0.35f)))
            {
                m_bDischarged = true;
                OnDischargeWave();
            };
        };

        if (Character().IsMotionEnd())
        {
            Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
        };
    };


    void CAttackAABBC::OnDischargeWave(void)
    {
        RwV3d vPos = Math::VECTOR3_ZERO;
        Character().GetFootPosition(&vPos);
        float fDir = Character().GetDirection();

        switch (Character().GetID())
        {
        case PLAYERID::ID_USAGI:
            // Usagi: Twin Crescent Wind Slashes + Shockwave
            SpawnShredderProjectile(MAGICID::ID_WINDPRESS, &vPos, fDir, m_pPlayerChr, 0.0f, 30);
            {
                RwV3d vBody = Math::VECTOR3_ZERO;
                Character().GetBodyPosition(&vBody);
                SpawnShredderProjectile(MAGICID::ID_SLA_SP, &vBody, fDir - 0.2f, m_pPlayerChr, 14.0f, 32);
                SpawnShredderProjectile(MAGICID::ID_SLA_SP, &vBody, fDir + 0.2f, m_pPlayerChr, 14.0f, 32);
            }
            break;

        case PLAYERID::ID_ELITE_GUARD:
            // Ultimate Ninja: Smoke Bomb + Triple Shadow Energy Waves
            SpawnShredderProjectile(MAGICID::ID_ULNIN_ENMAKU, &vPos, fDir, m_pPlayerChr, 0.0f, 25);
            {
                RwV3d vBody = Math::VECTOR3_ZERO;
                Character().GetBodyPosition(&vBody);
                SpawnShredderProjectile(MAGICID::ID_KAR_SP, &vBody, fDir, m_pPlayerChr, 13.0f, 34);
                SpawnShredderProjectile(MAGICID::ID_KAR_SP, &vBody, fDir - 0.3f, m_pPlayerChr, 13.0f, 28);
                SpawnShredderProjectile(MAGICID::ID_KAR_SP, &vBody, fDir + 0.3f, m_pPlayerChr, 13.0f, 28);
            }
            break;

        case PLAYERID::ID_HUN:
            // Hun: Massive Seismic Ground Shockwave + Explosion
            SpawnShredderProjectile(MAGICID::ID_WINDPRESS, &vPos, fDir, m_pPlayerChr, 0.0f, 45);
            SpawnShredderProjectile(MAGICID::ID_EXPL_B1_PLAYER, &vPos, fDir, m_pPlayerChr, 0.0f, 40);
            break;

        case PLAYERID::ID_HOMELANDER:
        default:
            // Ultimate Shredder ground slam shockwave + 3 forward lightning strikes
            SpawnShredderProjectile(MAGICID::ID_WINDPRESS, &vPos, fDir, m_pPlayerChr, 0.0f, 30);
            for (int32 i = 0; i < 3; ++i)
            {
                RwV3d vLocal = { (i - 1) * 1.8f, 0.0f, 2.8f + (i == 1 ? 1.2f : 0.0f) };
                RwV3d vWorld = Math::VECTOR3_ZERO;
                Character().RotateVectorByDirection(&vWorld, &vLocal);
                Math::Vec3_Add(&vWorld, &vWorld, &vPos);

                SpawnShredderProjectile(MAGICID::ID_THUNDER, &vWorld, fDir, m_pPlayerChr, 0.0f, 35);
            };
            break;
        };
    };


    //
    // *********************************************************************************
    //


    void CAttackB::OnAttach(void)
    {
        m_bDischarged = false;
        PlayerStatus::CAttackB::OnAttach();
        Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().SetMotionSpeed(Character().GetID() == PLAYERID::ID_USAGI ? 1.25f : 1.15f);
    };


    void CAttackB::OnRun(void)
    {
        if (!m_bDischarged)
        {
            float fTime = Character().GetMotionTime();
            float fEnd  = Character().GetMotionEndTime();
            if (Character().TestCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING) ||
                (fEnd > 0.0f && fTime >= (fEnd * 0.32f)))
            {
                m_bDischarged = true;

                MAGIC_GENERIC::STEP step = MAGIC_GENERIC::STEP_ONE;
                switch (Character().GetChargePhase())
                {
                case PLAYERTYPES::CHARGEPHASE_2ND:
                    step = MAGIC_GENERIC::STEP_TWO;
                    break;

                case PLAYERTYPES::CHARGEPHASE_3RD:
                    step = MAGIC_GENERIC::STEP_THREE;
                    break;

                default:
                    step = MAGIC_GENERIC::STEP_ONE;
                    break;
                };

                OnDischargeWave(step);
            };
        };

        if (Character().IsMotionEnd())
        {
            Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
        };
    };


    void CAttackB::OnDischargeWave(MAGIC_GENERIC::STEP step)
    {
        RwV3d vPos = Math::VECTOR3_ZERO;
        Character().GetBodyPosition(&vPos);

        RwV3d vOffset = Math::VECTOR3_ZERO;
        Character().RotateVectorByDirection(&vOffset, &Homelander::CHARGE_ATTACK_LOCAL_POSITION);
        Math::Vec3_Add(&vPos, &vPos, &vOffset);

        RwV3d vFoot = Math::VECTOR3_ZERO;
        Character().GetFootPosition(&vFoot);

        float fDir = Character().GetDirection();

        switch (Character().GetID())
        {
        case PLAYERID::ID_USAGI:
            // Usagi: Ultra-fast Crescent Katana Waves + Wind Pressure
            if (step == MAGIC_GENERIC::STEP_ONE)
            {
                SpawnShredderProjectile(MAGICID::ID_SLA_SP, &vPos, fDir, m_pPlayerChr, 14.0f, 24);
            }
            else if (step == MAGIC_GENERIC::STEP_TWO)
            {
                SpawnShredderProjectile(MAGICID::ID_SLA_SP, &vPos, fDir - 0.18f, m_pPlayerChr, 15.0f, 28);
                SpawnShredderProjectile(MAGICID::ID_SLA_SP, &vPos, fDir + 0.18f, m_pPlayerChr, 15.0f, 28);
                SpawnShredderProjectile(MAGICID::ID_WINDPRESS, &vFoot, fDir, m_pPlayerChr, 0.0f, 25);
            }
            else
            {
                SpawnShredderProjectile(MAGICID::ID_SLA_SP, &vPos, fDir, m_pPlayerChr, 17.0f, 38);
                SpawnShredderProjectile(MAGICID::ID_SLA_SP, &vPos, fDir - 0.30f, m_pPlayerChr, 16.0f, 32);
                SpawnShredderProjectile(MAGICID::ID_SLA_SP, &vPos, fDir + 0.30f, m_pPlayerChr, 16.0f, 32);
                SpawnShredderProjectile(MAGICID::ID_WINDPRESS, &vFoot, fDir, m_pPlayerChr, 0.0f, 35);
            };
            break;

        case PLAYERID::ID_ELITE_GUARD:
            // Ultimate Ninja: Shadow Smoke + Rapid Dark Ninja Blades
            if (step == MAGIC_GENERIC::STEP_ONE)
            {
                SpawnShredderProjectile(MAGICID::ID_KAR_SP, &vPos, fDir, m_pPlayerChr, 13.0f, 24);
            }
            else if (step == MAGIC_GENERIC::STEP_TWO)
            {
                SpawnShredderProjectile(MAGICID::ID_ULNIN_ENMAKU, &vFoot, fDir, m_pPlayerChr, 0.0f, 24);
                SpawnShredderProjectile(MAGICID::ID_KAR_SP, &vPos, fDir - 0.22f, m_pPlayerChr, 14.0f, 28);
                SpawnShredderProjectile(MAGICID::ID_KAR_SP, &vPos, fDir + 0.22f, m_pPlayerChr, 14.0f, 28);
            }
            else
            {
                SpawnShredderProjectile(MAGICID::ID_ULNIN_ENMAKU, &vFoot, fDir, m_pPlayerChr, 0.0f, 32);
                SpawnShredderProjectile(MAGICID::ID_KAR_SP, &vPos, fDir, m_pPlayerChr, 16.0f, 38);
                SpawnShredderProjectile(MAGICID::ID_KAR_SP, &vPos, fDir - 0.32f, m_pPlayerChr, 15.0f, 32);
                SpawnShredderProjectile(MAGICID::ID_KAR_SP, &vPos, fDir + 0.32f, m_pPlayerChr, 15.0f, 32);
                SpawnShredderProjectile(MAGICID::ID_RAP_SP, &vPos, fDir, m_pPlayerChr, 12.0f, 35);
            };
            break;

        case PLAYERID::ID_HUN:
            // Hun: Brutal Shockwaves & Explosive Brawler Blasts
            if (step == MAGIC_GENERIC::STEP_ONE)
            {
                SpawnShredderProjectile(MAGICID::ID_WINDPRESS, &vFoot, fDir, m_pPlayerChr, 0.0f, 28);
                SpawnShredderProjectile(MAGICID::ID_RAP_SP, &vPos, fDir, m_pPlayerChr, 10.0f, 26);
            }
            else if (step == MAGIC_GENERIC::STEP_TWO)
            {
                SpawnShredderProjectile(MAGICID::ID_WINDPRESS, &vFoot, fDir, m_pPlayerChr, 0.0f, 38);
                SpawnShredderProjectile(MAGICID::ID_EXPL_B1_PLAYER, &vPos, fDir, m_pPlayerChr, 0.0f, 35);
            }
            else
            {
                SpawnShredderProjectile(MAGICID::ID_WINDPRESS, &vFoot, fDir, m_pPlayerChr, 0.0f, 50);
                SpawnShredderProjectile(MAGICID::ID_EXPL_B1_PLAYER, &vPos, fDir, m_pPlayerChr, 0.0f, 45);
                SpawnShredderProjectile(MAGICID::ID_RAP_SP, &vPos, fDir - 0.25f, m_pPlayerChr, 12.0f, 35);
                SpawnShredderProjectile(MAGICID::ID_RAP_SP, &vPos, fDir + 0.25f, m_pPlayerChr, 12.0f, 35);
            };
            break;

        case PLAYERID::ID_HOMELANDER:
        default:
            switch (step)
            {
            case MAGIC_GENERIC::STEP_ONE:
                SpawnShredderProjectile(MAGICID::ID_TENGSWORD, &vPos, fDir, m_pPlayerChr, 10.0f, 22);
                break;

            case MAGIC_GENERIC::STEP_TWO:
                SpawnShredderProjectile(MAGICID::ID_TENGSWORD, &vPos, fDir, m_pPlayerChr, 12.0f, 30);
                SpawnShredderProjectile(MAGICID::ID_SHRD_ELBALL, &vPos, fDir - 0.25f, m_pPlayerChr, 11.0f, 25);
                SpawnShredderProjectile(MAGICID::ID_SHRD_ELBALL, &vPos, fDir + 0.25f, m_pPlayerChr, 11.0f, 25);
                break;

            case MAGIC_GENERIC::STEP_THREE:
            default:
                SpawnShredderProjectile(MAGICID::ID_TENGSWORD, &vPos, fDir, m_pPlayerChr, 14.0f, 40);
                SpawnShredderProjectile(MAGICID::ID_SHRD_ELBALL, &vPos, fDir, m_pPlayerChr, 12.0f, 35);
                SpawnShredderProjectile(MAGICID::ID_SHRD_ELBALL, &vPos, fDir - 0.35f, m_pPlayerChr, 12.0f, 30);
                SpawnShredderProjectile(MAGICID::ID_SHRD_ELBALL, &vPos, fDir + 0.35f, m_pPlayerChr, 12.0f, 30);
                {
                    RwV3d vFwd = { 0.0f, 0.0f, 3.5f };
                    RwV3d vThunderPos = Math::VECTOR3_ZERO;
                    Character().RotateVectorByDirection(&vThunderPos, &vFwd);
                    Math::Vec3_Add(&vThunderPos, &vThunderPos, &vFoot);
                    SpawnShredderProjectile(MAGICID::ID_THUNDER, &vThunderPos, fDir, m_pPlayerChr, 0.0f, 45);
                }
                break;
            };
            break;
        };
    };
}; /* namespace Homelander */


static const char* GetCustomBossInternalName(PLAYERID::VALUE idPlayer)
{
    switch (idPlayer)
    {
    case PLAYERID::ID_USAGI:          return "usagi";
    case PLAYERID::ID_ELITE_GUARD: return "ultninja";
    case PLAYERID::ID_HUN:            return "hun";
    case PLAYERID::ID_HOMELANDER:
    default:                          return "shredder";
    };
};


CHomelander::CHomelander(PLAYERID::VALUE idPlayer, GAMETYPES::COSTUME costume)
: CPlayerCharacter(GetCustomBossInternalName(idPlayer), idPlayer, costume)
{
    CPlayerCharacter::PARAMETER parameter = {};
    parameter.m_chrparameter.m_bToon = true;
    parameter.m_feature.m_nKnifeAttachBoneID = 3;

    float fShadowRadius = 2.0f;

    switch (idPlayer)
    {
    case PLAYERID::ID_USAGI:
        parameter.m_chrparameter.m_pszModelName     = "enemy085";
        parameter.m_chrparameter.m_pszMotionSetName = "enemy085";
        parameter.m_feature.m_fWalkMoveSpeed        = 3.6f;
        parameter.m_feature.m_fLiftWalkMoveSpeed    = 5.0f;
        parameter.m_feature.m_fRunMoveSpeed         = 8.6f;
        parameter.m_feature.m_fDashMoveSpeed        = 25.0f;
        parameter.m_feature.m_fDashTime             = 0.25f;
        parameter.m_feature.m_fJumpInitializeSpeed  = 9.8f;
        parameter.m_feature.m_fAerialMoveSpeed      = 8.2f;
        parameter.m_feature.m_fAerialAcceleration   = 18.0f;
        fShadowRadius = 1.6f;
        break;

    case PLAYERID::ID_ELITE_GUARD:
        parameter.m_chrparameter.m_pszModelName     = "enemy080";
        parameter.m_chrparameter.m_pszMotionSetName = "enemy080";
        parameter.m_feature.m_fWalkMoveSpeed        = 3.4f;
        parameter.m_feature.m_fLiftWalkMoveSpeed    = 4.8f;
        parameter.m_feature.m_fRunMoveSpeed         = 8.2f;
        parameter.m_feature.m_fDashMoveSpeed        = 24.0f;
        parameter.m_feature.m_fDashTime             = 0.25f;
        parameter.m_feature.m_fJumpInitializeSpeed  = 9.6f;
        parameter.m_feature.m_fAerialMoveSpeed      = 7.8f;
        parameter.m_feature.m_fAerialAcceleration   = 17.0f;
        fShadowRadius = 1.8f;
        break;

    case PLAYERID::ID_HUN:
        parameter.m_chrparameter.m_pszModelName     = "enemy083";
        parameter.m_chrparameter.m_pszMotionSetName = "enemy083";
        parameter.m_feature.m_fWalkMoveSpeed        = 3.0f;
        parameter.m_feature.m_fLiftWalkMoveSpeed    = 4.6f;
        parameter.m_feature.m_fRunMoveSpeed         = 7.2f;
        parameter.m_feature.m_fDashMoveSpeed        = 20.0f;
        parameter.m_feature.m_fDashTime             = 0.25f;
        parameter.m_feature.m_fJumpInitializeSpeed  = 9.0f;
        parameter.m_feature.m_fAerialMoveSpeed      = 7.0f;
        parameter.m_feature.m_fAerialAcceleration   = 15.0f;
        fShadowRadius = 2.3f;
        break;

    case PLAYERID::ID_HOMELANDER:
    default:
        parameter.m_chrparameter.m_pszModelName     = "enemy090";
        parameter.m_chrparameter.m_pszMotionSetName = "enemy090";
        parameter.m_feature.m_fWalkMoveSpeed        = 3.2f;
        parameter.m_feature.m_fLiftWalkMoveSpeed    = 4.6f;
        parameter.m_feature.m_fRunMoveSpeed         = 7.6f;
        parameter.m_feature.m_fDashMoveSpeed        = 22.0f;
        parameter.m_feature.m_fDashTime             = 0.25f;
        parameter.m_feature.m_fJumpInitializeSpeed  = 9.4f;
        parameter.m_feature.m_fAerialMoveSpeed      = 7.4f;
        parameter.m_feature.m_fAerialAcceleration   = 16.0f;
        fShadowRadius = 2.0f;
        break;
    };

    parameter.m_pStateMachine = new CPlayerStateMachine(this, PLAYERTYPES::STATUS::NORMALMAX);

    CStatus::RegistDefaultForStateMachine(*parameter.m_pStateMachine);

    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_JUMP,    new Homelander::CAttackJump);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_AABBC,   new Homelander::CAttackAABBC);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_B,       new Homelander::CAttackB);

    Initialize(&parameter);

    m_pModuleMan->Include(CCircleShadowModule::New(this, fShadowRadius, fShadowRadius, false));
};


CHomelander::~CHomelander(void)
{
    ;
};
