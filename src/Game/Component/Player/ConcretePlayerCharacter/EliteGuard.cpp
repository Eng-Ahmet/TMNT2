#include "EliteGuard.hpp"
#include "BossAbilityUtil.hpp"

#include "Game/Component/Player/PlayerStateMachine.hpp"
#include "Game/Component/Player/PlayerStatus.hpp"
#include "Game/Component/Module/ModuleManager.hpp"
#include "Game/Component/Module/CircleShadowModule.hpp"
#include "Game/Component/Effect/EffectManager.hpp"
#include "Game/Component/Enemy/EnemyUtils.hpp"
#include "Game/System/Sound/GameSound.hpp"

using namespace BossAbilityUtil;


namespace EliteGuard
{
    DEFINE_ENABLED_STATUS_FOR(CAttackJump, { PLAYERTYPES::STATUS_JUMP,
                                             PLAYERTYPES::STATUS_JUMP_2ND,
                                             PLAYERTYPES::STATUS_JUMP_WALL,
                                             PLAYERTYPES::STATUS_AERIAL,
                                             PLAYERTYPES::STATUS_AERIAL_MOVE });


    void CAttackJump::OnAttach(void)
    {
        Character().ChangeMotion("B");

        RwV3d vVelocity = Math::VECTOR3_ZERO;
        Character().RotateVectorByDirection(&vVelocity, &EliteGuard::JUMPATTACK_VELOCITY);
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


    static void SummonShadowClones(CPlayerCharacter* pOwner, int32 nCount, const RwV3d& rvOrigin, float fDuration = 12.0f);


    void CAttackAABBC::OnAttach(void)
    {
        PlayerStatus::CAttackAABBC::OnAttach();
        // original CSpinAttackStatusObserver uses "AAA" (6 hit spheres, REPEAT) for 1.0s
        // The base finisher already selected AAA via the Elite Guard mapping.
        Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().SetMotionSpeed(1.10f);
        m_fSpinTimer  = 0.0f;
        m_bEmpowered  = (ExpansionCombat::ConsumeEnergyForLevel(Character().GetPlayerNo(), 1) >= 1);
        m_bCloneSplit = false;
    };


    void CAttackAABBC::OnDetach(void)
    {
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().ResetVelocity();
        PlayerStatus::CAttackAABBC::OnDetach();
    };


    void CAttackAABBC::OnRun(void)
    {
        m_fSpinTimer += CGameProperty::GetElapsedTime();

        // original spin: forward movement at run speed * 1.2 for the length of the spin
        RwV3d vVel = { 0.0f, 0.0f, Character().Feature().m_fRunMoveSpeed * 1.2f };
        Character().RotateVectorByDirection(&vVel, &vVel);
        Character().SetVelocity(&vVel);

        // Empowered AABBC finisher: peel 1 flanking shadow clone directly out of the spin (no light flash)
        if (m_bEmpowered && !m_bCloneSplit && (m_fSpinTimer >= 0.45f))
        {
            m_bCloneSplit = true;
            RwV3d vPos = Math::VECTOR3_ZERO;
            Character().GetPosition(&vPos);
            SummonShadowClones(m_pPlayerChr, 1, vPos, 10.0f);
            BOSSLOG("EliteGuard AABBC empowered shadow-split flank clone");
        };

        if (m_fSpinTimer >= 1.0f)
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };


    void CAttackAABBC::OnDischargeWave(void)
    {
        // The spin attack has no magic: damage comes from the motion hit spheres (and optional shadow split).
    };


    //
    // *********************************************************************************
    //


    static void SummonShadowClones(CPlayerCharacter* pOwner, int32 nCount, const RwV3d& rvOrigin, float fDuration)
    {
        const float fDir = pOwner->GetDirection();

        // Shadow clones emerge directly from inside Elite Guard's body and peel outward
        // (authentic CBunshinStatusObserver shadow-split, with NO warp light flash).
        static const RwV3d s_avLocalDir1[1] =
        {
            {  1.0f, 0.0f, 0.0f },
        };
        static const RwV3d s_avLocalDir2[2] =
        {
            { -1.0f, 0.0f, 0.0f },
            {  1.0f, 0.0f, 0.0f },
        };
        static const RwV3d s_avLocalDir3[3] =
        {
            { -1.0f, 0.0f, 0.0f },
            {  1.0f, 0.0f, 0.0f },
            {  0.0f, 0.0f, 1.0f },
        };

        const RwV3d* pavDirs = (nCount == 1) ? s_avLocalDir1
                             : (nCount == 2) ? s_avLocalDir2
                                             : s_avLocalDir3;

        const float fSpawnOffset = 0.08f;
        const float fSplitSpeed  = 4.8f;
        const float fSplitTime   = 0.32f;

        for (int32 i = 0; i < nCount; ++i)
        {
            const RwV3d& rvLocalDir = pavDirs[i];

            RwV3d vWorldDir = Math::VECTOR3_ZERO;
            pOwner->RotateVectorByDirection(&vWorldDir, &rvLocalDir);

            RwV3d vWorld =
            {
                rvOrigin.x + (vWorldDir.x * fSpawnOffset),
                rvOrigin.y,
                rvOrigin.z + (vWorldDir.z * fSpawnOffset),
            };

            RwV3d vSplitVel =
            {
                vWorldDir.x * fSplitSpeed,
                0.0f,
                vWorldDir.z * fSplitSpeed,
            };

            ENEMYTYPES::CREATEINFO createInfo;
            std::memset(&createInfo, 0, sizeof(createInfo));
            createInfo.m_idEnemy    = ENEMYID::ID_ELITE_FOOT_DUMMY_A;
            createInfo.m_vPosition  = vWorld;
            createInfo.m_fDirection = fDir;
            createInfo.m_status     = ENEMYTYPES::STATUS_IDLE;
            createInfo.m_iPattern   = 0;
            createInfo.m_fRadius    = 100.0f;

            CEnemy* pEnemy = CEnemy::New(&createInfo);
            if (!pEnemy)
            {
                BOSSLOG("EliteGuard clone #%d could not be created (enemy pool full?)", i + 1);
                continue;
            };

            pEnemy->Start();

            CEnemyCharacter& rDummy = pEnemy->Character();
            if (rDummy.Compositor().GetModel())
            {
                RwRGBA col = rDummy.Compositor().GetModel()->GetColor();
                col.red   = static_cast<RwUInt8>(static_cast<float>(col.red)   * 0.28f);
                col.green = static_cast<RwUInt8>(static_cast<float>(col.green) * 0.28f);
                col.blue  = static_cast<RwUInt8>(static_cast<float>(col.blue)  * 0.28f);
                rDummy.Compositor().GetModel()->SetColor(col);
            };

            CEnemyUtils::SetAmbientLightEnable(&rDummy.Compositor(), false);
            rDummy.Compositor().SetDirection(fDir);
            rDummy.Compositor().SetPosition(&vWorld);
            rDummy.Compositor().ChangeMotion("Idle", true);
            rDummy.SetFriendlyAlly(fDuration);
            rDummy.SetFriendlyAllySplit(vSplitVel, fSplitTime);
        };

        BOSSLOG("EliteGuard shadow-split %d clone(s) from body for %.1fs (no warp flash)", nCount, fDuration);
    };


    void CAttackB::OnAttach(void)
    {
        PlayerStatus::CAttackB::OnAttach();
        HideChargeAura(Character());

        int32 nRequestedClones = 0;
        switch (Character().GetChargePhase())
        {
        case PLAYERTYPES::CHARGEPHASE_1ST:  nRequestedClones = 1; break;
        case PLAYERTYPES::CHARGEPHASE_2ND:  nRequestedClones = 2; break;
        case PLAYERTYPES::CHARGEPHASE_3RD:  nRequestedClones = 3; break;
        default:                            nRequestedClones = 0; break; // Quick-tap spinning weapon strike
        };

        m_nClones        = ExpansionCombat::ConsumeEnergyForLevel(Character().GetPlayerNo(), nRequestedClones);
        m_fTimer         = 0.0f;
        m_bSummoned      = false;
        m_bFollowUp      = false;
        m_fFollowUpTimer = 0.0f;
        m_vAnchorPos     = Math::VECTOR3_ZERO;

        m_bChargeDenied=(nRequestedClones>0 && m_nClones==0);
        if (m_bChargeDenied)
        {
            // A charged release without energy must not become an advancing spin.
            Character().ResetVelocity();
            Character().ChangeMotion("Idle", true);
            BOSSLOG("EliteGuard D insufficient energy level=%d",nRequestedClones);
        }
        else if (m_nClones == 0)
        {
            // Quick-tap D: signature spinning weapon strike ("AAA", 6 hit spheres, REPEAT) — no clones
            Character().ChangeMotion("AAA", true);
            Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
            Character().SetMotionSpeed(1.10f);
            BOSSLOG("EliteGuard D quick-tap spin motion=AAA req=%d energyRem=%.0f",
                    nRequestedClones, ExpansionCombat::GetEnergy(Character().GetPlayerNo()));
        }
        else
        {
            // Charged D: authentic CBunshinStatusObserver — rapid silhouette vibration then dark shadows split out
            Character().GetPosition(&m_vAnchorPos);
            // Keep the guard stance through the split instead of flashing Idle.
            Character().ChangeMotion("G2", true);
            Character().ResetVelocity();
            Character().SetEnableBodyHit(false);

            CGameSound::PlayObjectSE(&Character(), SDCODE_SE(4371));
            CGameSound::PlayObjectSE(&Character(), SDCODE_SE(8449));

            BOSSLOG("EliteGuard D (bunshin shadow-split) req=%d clones=%d energyRem=%.0f",
                    nRequestedClones, m_nClones, ExpansionCombat::GetEnergy(Character().GetPlayerNo()));
        };

        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING);
    };


    void CAttackB::OnDetach(void)
    {
        LogMotion("D end", *m_pPlayerChr);
        if ((m_nClones > 0) && !m_bSummoned)
            Character().SetPosition(&m_vAnchorPos);
        Character().SetEnableBodyHit(true);
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().ResetVelocity();
        PlayerStatus::CAttackB::OnDetach();
    };


    void CAttackB::OnRun(void)
    {
        HideChargeAura(Character());
        const float dt = CGameProperty::GetElapsedTime();
        m_fTimer += dt;

        if (m_bChargeDenied)
        {
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
            return;
        }
        if (m_nClones == 0)
        {
            if (TryChainTapDToAttackA(Character(), StateMachine(), m_fTimer >= 0.28f))
                return;

            RwV3d vVel = { 0.0f, 0.0f, Character().Feature().m_fRunMoveSpeed * 0.9f };
            Character().RotateVectorByDirection(&vVel, &vVel);
            if (Character().GetCollisionWall()->m_bHit)
                Character().ResetVelocity();
            else
                Character().SetVelocity(&vVel);

            if (m_fTimer >= (2.0f * Character().GetMotionEndTime() / 1.10f))
                StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
            return;
        };

        if (!m_bSummoned)
        {
            if (m_fTimer < 0.32f)
            {
                // Sample the original lateral shake by time, independently of frame rate.
                // Keep the collision body on the ground and never integrate a lateral impulse.
                RwV3d offset = { 0.14f * std::sin(m_fTimer * MATH_PI2 * 12.5f), 0.0f, 0.0f };
                Character().RotateVectorByDirection(&offset, &offset);
                RwV3d pose = m_vAnchorPos;
                Math::Vec3_Add(&pose, &pose, &offset);
                RwV3d from = m_vAnchorPos, to = pose;
                from.y += 0.8f;
                to.y += 0.8f;
                if (std::fabs(offset.x) + std::fabs(offset.z) > 0.001f &&
                    !CWorldMap::CheckCollisionLine(&from, &to))
                    Character().SetPosition(&pose);
                else
                    Character().SetPosition(&m_vAnchorPos);
            }
            else
            {
                m_bSummoned = true;
                Character().SetPosition(&m_vAnchorPos);
                Character().ResetVelocity();
                Character().SetEnableBodyHit(true);

                const float fCloneDuration = (m_nClones >= 3) ? 15.0f : 12.0f;
                SummonShadowClones(m_pPlayerChr, m_nClones, m_vAnchorPos, fCloneDuration);

                // Distinct per-level follow-up combat actions after shadow split:
                // Lv1 (1 clone): clean tactical shadow decoy split
                // Lv2 (2 clones): immediate advancing "A" weapon strike with native hit spheres
                // Lv3 (3 clones): immediate advancing "AAA" shadow whirlwind spin alongside 3 clones
                if (m_nClones == 2)
                {
                    m_bFollowUp      = true;
                    m_fFollowUpTimer = 0.0f;
                    Character().ChangeMotion("A", true);
                    Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
                    Character().SetMotionSpeed(1.15f);
                    CGameSound::PlayAttackSE(m_pPlayerChr);
                }
                else if (m_nClones >= 3)
                {
                    m_bFollowUp      = true;
                    m_fFollowUpTimer = 0.0f;
                    Character().ChangeMotion("AAA", true);
                    Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
                    Character().SetMotionSpeed(1.15f);
                    CGameSound::PlayAttackSE(m_pPlayerChr);
                };
            };
            return;
        };

        if (m_bFollowUp)
        {
            m_fFollowUpTimer += dt;
            const CCharacter::COLLISIONWALLINFO* pWall = Character().GetCollisionWall();
            const float fSpeedMult = (m_nClones >= 3) ? 1.25f : 1.15f;
            if (!(pWall && pWall->m_bHit) && (m_nClones!=2 || m_fFollowUpTimer<0.40f))
            {
                RwV3d vVel = { 0.0f, 0.0f, Character().Feature().m_fRunMoveSpeed * fSpeedMult };
                Character().RotateVectorByDirection(&vVel, &vVel);
                Character().SetVelocity(&vVel);
            }
            else
            {
                Character().ResetVelocity();
            };

            if (m_nClones == 2)
            {
                if (Character().IsMotionEnd() || (m_fFollowUpTimer >= Character().GetMotionEndTime()/1.15f+0.12f))
                    StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
            }
            else
            {
                if (m_fFollowUpTimer >= (2.0f * Character().GetMotionEndTime() / 1.15f))
                    StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
            };
            return;
        };

        if (m_fTimer >= 0.50f)
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };


    void CAttackB::OnDischargeWave(MAGIC_GENERIC::STEP step)
    {
        // Intentionally empty: the summon is performed once from OnRun().
    };


    //
    //  R : fast, fluid shadow rush toward the nearest hostile enemy followed by the "A" blade strike.
    //      Smooth continuous velocity (no instant teleportation, no light flashes), consumes 1 R ammo.
    //
}; /* namespace EliteGuard */


CEliteGuard::CEliteGuard(GAMETYPES::COSTUME costume)
: CPlayerCharacter("eliteguard", PLAYERID::ID_ELITE_GUARD, costume)
{
    // Original Foot Elite A ("enemy076") from Common/Stage/ST52FB.lpac
    CPlayerCharacter::PARAMETER parameter = {};
    parameter.m_chrparameter.m_bToon            = true;
    parameter.m_chrparameter.m_pszModelName     = "enemy076";
    parameter.m_chrparameter.m_pszMotionSetName = "enemy076";
    ApplyEliteGuardMovementStandard(parameter.m_feature);
    parameter.m_feature.m_nKnifeAttachBoneID    = 3;

    parameter.m_pStateMachine = new CPlayerStateMachine(this, PLAYERTYPES::STATUS::NORMALMAX);

    CStatus::RegistDefaultForStateMachine(*parameter.m_pStateMachine);

    static const BOSSCHAINSTEP s_aRushChain[] =
    {
        { "Run", 18.0f, 0.0f,  0.0f },  // smooth high-speed rush straight to nearest enemy
        { "A",    0.0f, 0.0f, -1.0f },  // immediate blade strike on arrival
    };

    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_JUMP,
                                            new CExpansionAttackJump("B", 8.5f, 2.0f, 18, 1.15f));
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_AABBC, new EliteGuard::CAttackAABBC);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_B,     new EliteGuard::CAttackB);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_KNIFE,
                                            new CBossChainAttack(s_aRushChain, COUNT_OF(s_aRushChain), "EliteGuard-R", 1.15f));

    Initialize(&parameter);

    m_pModuleMan->Include(CCircleShadowModule::New(this, 2.0f, 2.0f, false));
};


CEliteGuard::~CEliteGuard(void)
{
    ;
};
