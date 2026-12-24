#include "PlayerCharacter.hpp"
#include "ConcretePlayerCharacter/TrainingEntity.hpp"
#include "PlayerStateMachine.hpp"
#include "PlayerTracer.hpp"
#include "Player.hpp"
#include "PlayerUtil.hpp"
#include "CarryConfig.hpp"
#include "ConcretePlayerCharacter/CombatTiming.hpp"
#include "ConcretePlayerCharacter/ExpansionCombatSystem.hpp"
#include "rphanim.h"

#include "ConcretePlayerCharacter/Leonardo.hpp"
#include "ConcretePlayerCharacter/Raphael.hpp"
#include "ConcretePlayerCharacter/Michelangero.hpp"
#include "ConcretePlayerCharacter/Donatello.hpp"
#include "ConcretePlayerCharacter/Slashuur.hpp"
#include "ConcretePlayerCharacter/Casey.hpp"
#include "ConcretePlayerCharacter/Karai.hpp"
#include "ConcretePlayerCharacter/Splinter.hpp"
#include "ConcretePlayerCharacter/Shredder.hpp"
#include "ConcretePlayerCharacter/MiyamotoUsagi.hpp"
#include "ConcretePlayerCharacter/EliteGuard.hpp"
#include "ConcretePlayerCharacter/Hun.hpp"

#include "Game/Component/Effect/EffectManager.hpp"
#include "Game/Component/Effect/Tracer.hpp"
#include "Game/Component/Shot/ShotManager.hpp"
#include "Game/Component/GameMain/GameProperty.hpp"
#include "Game/Component/GameMain/GameEvent.hpp"
#include "Game/Component/GameMain/GamePlayer.hpp"
#include "Game/Component/GameData/GameData.hpp"
#include "Game/Component/Module/ModuleManager.hpp"
#include "Game/Component/Module/ToGimmickMessageModule.hpp"
#include "Game/Component/Module/FootprintsModule.hpp"
#include "Game/Component/Module/AccumulateModule.hpp"
#include "Game/Component/Module/FootfallModule.hpp"
#include "Game/Component/Module/BlinkCharacterModule.hpp"
#include "Game/Component/Module/WallJumpSignModule.hpp"
#include "Game/Component/Module/PlayerChangeVoiceModule.hpp"
#include "Game/Component/Module/DamageFloorModule.hpp"
#include "Game/Component/Module/PlayerAttributeControlModule.hpp"
#include "Game/Component/Module/CircleShadowModule.hpp"
#include "Game/Component/Module/BandanaModule.hpp"
#include "Game/Component/Module/LocusModule.hpp"
#include "Game/Component/Module/RippleEffectModule.hpp"
#include "Game/Component/Module/CharacterEffectModule.hpp"
#include "Game/Component/Module/AmbientLightModule.hpp"
#include "Game/System/Character/CharacterAttackCalculator.hpp"
#include "Game/System/Hit/HitAttackData.hpp"
#include "Game/System/Hit/HitCatchData.hpp"
#include "Game/System/Sound/MessageManager.hpp"
#include "Game/System/GameObject/GameObjectManager.hpp"
#include "Game/System/Model/Model.hpp"
#include "Game/System/Misc/Gamepad.hpp"
#include "System/Common/Controller.hpp"


#ifdef _DEBUG

static inline bool IsDuplicateCharacterExist(const char* pszName)
{
    CGameObject* pObj = CGameObjectManager::GetNext(GAMEOBJECTTYPE::CHARACTER);
    while (pObj)
    {
        const char* pszObjName = pObj->GetName();
        if (!std::strcmp(pszObjName, pszName))
            return true;

        pObj = CGameObjectManager::GetNext(GAMEOBJECTTYPE::CHARACTER, pObj);
    };

    return false;
};


static const char* CorrectNameFromDuplicate(const char* pszName)
{
    /*
     *  There is able to create multiple characters of same type but it should have different name
     *  to avoid broke some mechanics that relate on object find by name (e.g. party throw)
     */

    static char s_szNameCorrectionBuff[GAMEOBJECTTYPES::GO_NAME_MAX];
    s_szNameCorrectionBuff[0] = '\0';

    std::strcpy(s_szNameCorrectionBuff, pszName);

    int32 number = 0;
    while (true)
    {
        if (!IsDuplicateCharacterExist(s_szNameCorrectionBuff))
            break;
        
        std::sprintf(s_szNameCorrectionBuff, "%s_%" PRIi32, s_szNameCorrectionBuff, ++number);
    };

    return s_szNameCorrectionBuff;
};

#else /* _DEBUG */

static const char* CorrectNameFromDuplicate(const char* pszName)
{
    return pszName;
};

#endif /* _DEBUG */


/*static*/ CPlayerCharacter* CPlayerCharacter::New(PLAYERID::VALUE idChr, GAMETYPES::COSTUME costume)
{
    if (auto* e=Training::Entry(Training::Current().EntitySlot(int(idChr))))
        return new CTrainingEntity(idChr,*e);
    switch (idChr)
    {
    case PLAYERID::ID_LEO:
        return new CLeonardo(costume);

    case PLAYERID::ID_RAP:
        return new CRaphael(costume);
	
	case PLAYERID::ID_MIC:
		return new CMichelangero(costume);

    case PLAYERID::ID_DON:
        return new CDonatello(costume);

    case PLAYERID::ID_SLA:
        return new CSlashuur(costume);

    case PLAYERID::ID_CAS:
        return new CCasey(costume);

    case PLAYERID::ID_KAR:
        return new CKarai(costume);

    case PLAYERID::ID_SPL:
        return new CSplinter(costume);

    case PLAYERID::ID_HOMELANDER:
        return new CShredder(costume);

    case PLAYERID::ID_USAGI:
        return new CMiyamotoUsagi(costume);

    case PLAYERID::ID_ELITE_GUARD:
        return new CEliteGuard(costume);

    case PLAYERID::ID_HUN:
        return new CHun(costume);

    default:
        ASSERT(false);
        return nullptr;
    };
};


/*static*/ void CPlayerCharacter::Delete(CPlayerCharacter* pPlayerChr)
{
    ASSERT(pPlayerChr);
    delete pPlayerChr;
};


CPlayerCharacter::CPlayerCharacter(const char* pszName, PLAYERID::VALUE idPlayer, GAMETYPES::COSTUME costume)
: CCharacter(CorrectNameFromDuplicate(pszName), TYPE_PLAYER)
, m_idPlayer(idPlayer)
, m_costume(costume)
, m_nPlayerIndex(-1)
, m_nPlayerNo(-1)
, m_nPadID(-1)
, m_nNumWallJump(0)
, m_attackparameter({})
, m_attribute(PLAYERTYPES::ATTRIBUTE_NONE)
, m_pflag(PLAYERTYPES::FLAG_NONE)
, m_pStateMachine(nullptr)
, m_chargephase(PLAYERTYPES::CHARGEPHASE_ZERO)
, m_feature({})
, m_vReplacepoint(Math::VECTOR3_ZERO)
, m_bActive(false)
, m_bSimplifiedInput(CGameData::Option().Play().IsSimplifiedInput())
{
	;
};


CPlayerCharacter::~CPlayerCharacter(void)
{
    if (m_pStateMachine)
    {
        delete m_pStateMachine;
        m_pStateMachine = nullptr;
    };
};


void CPlayerCharacter::Run(void)
{
    const auto& training=Training::Current();
    if (training.Active() && (training.preview || training.Finished()) &&
        m_nPlayerNo>=0 && m_nPlayerNo<2 && !Training::Entry(training.Pick(m_nPlayerNo)))
    {
        // Use the native rig's guard entrance, hold and release as a victory salute.
        // During the viewer and finish, the combat state must not restart its idle.
        const char* pose="Idle";
        if (training.preview)
        {
            if (m_nPlayerNo==training.view && *training.playingClip) pose=training.playingClip;
        }
        else if (!training.hp[m_nPlayerNo]) pose="YFrontFuttobi3";
        else if (training.finishTime<.32f) pose="G1";
        else if (training.finishTime<1.6f) pose="G2";
        else if (training.finishTime<1.96f) pose="G3";
        ResetVelocity();
        const bool changed=std::strcmp(GetMotionName(),pose)!=0;
        if (changed || (IsMotionEnd() && (training.preview || training.hp[m_nPlayerNo])))
        {
            if (changed) OUTPUT("[Roster] presentation P%d %s\n",m_nPlayerNo+1,pose);
            ChangeMotion(pose,true);
            PlayMotion();
        }
        CCharacter::Run();
        return;
    }
    const auto movement = GetStatus();
    if (movement == PLAYERTYPES::STATUS_WALK || movement == PLAYERTYPES::STATUS_RUN)
    {
        if (m_strideTime == 0.0f)
            GetPosition(&m_strideOrigin);
        m_strideTime += CGameProperty::GetElapsedTime();
    }
    else
        m_strideTime = 0.0f;

    m_pStateMachine->Run();
    CCharacter::Run();

    //  ---- debug telemetry (visible only in -dbg builds of the log) ----
    {
        struct TRACE { int32 status; char motion[32]; uint32 reqflags; float snap; };
        static TRACE s_aTrace[4] = {};
        const int32 slot = (m_nPlayerNo >= 0 && m_nPlayerNo < 4) ? m_nPlayerNo : 0;
        TRACE& t = s_aTrace[slot];

        const int32 status = static_cast<int32>(m_pStateMachine->CurrentStatus());
        const char* pszMotion = GetMotionName();
        if (!pszMotion) pszMotion = "(null)";

        RwV3d vPos = Math::VECTOR3_ZERO;
        GetPosition(&vPos);

        if (status != t.status)
        {
            OUTPUT("[DBG][State] P%d %s status %d -> %d  motion=%s  pos=(%.2f,%.2f,%.2f) chargePhase=%d\n",
                   m_nPlayerNo + 1, GetName(), t.status, status, pszMotion, vPos.x, vPos.y, vPos.z,
                   static_cast<int>(GetChargePhase()));
            t.status = status;
        };

        if (std::strcmp(t.motion, pszMotion) != 0)
        {
            OUTPUT("[DBG][Motion] P%d %s motion=%s len=%.2f status=%d speedCtrl=%d\n",
                   m_nPlayerNo + 1, GetName(), pszMotion, GetMotionEndTime(), status,
                   TestCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL) ? 1 : 0);
            std::strncpy(t.motion, pszMotion, sizeof(t.motion) - 1);
        };

        const uint32 req = static_cast<uint32>(TestPlayerFlag(PLAYERTYPES::FLAG_REQUEST_ATTACK_A)       ? 1 : 0)
                         | static_cast<uint32>(TestPlayerFlag(PLAYERTYPES::FLAG_REQUEST_ATTACK_B)       ? 2 : 0)
                         | static_cast<uint32>(TestPlayerFlag(PLAYERTYPES::FLAG_REQUEST_ATTACK_C)       ? 4 : 0);
        if (req != t.reqflags)
        {
            OUTPUT("[DBG][Input] P%d %s attack request A=%d B(D key)=%d C=%d status=%d\n",
                   m_nPlayerNo + 1, GetName(), (req & 1) ? 1 : 0, (req & 2) ? 1 : 0, (req & 4) ? 1 : 0, status);
            t.reqflags = req;
        };

        if (TestCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING))
            OUTPUT("[DBG][Timing] P%d %s timing marker motion=%s t=%.2f/%.2f\n",
                   m_nPlayerNo + 1, GetName(), pszMotion, GetMotionTime(), GetMotionEndTime());

        t.snap += CGameProperty::GetElapsedTime();
        if (t.snap >= 2.0f)
        {
            t.snap = 0.0f;
            RwV3d vVel = Math::VECTOR3_ZERO;
            GetVelocity(&vVel);
            OUTPUT("[DBG][Snap] P%d %s status=%d motion=%s t=%.2f/%.2f pos=(%.2f,%.2f,%.2f) vel=(%.2f,%.2f,%.2f)\n",
                   m_nPlayerNo + 1, GetName(), status, pszMotion, GetMotionTime(), GetMotionEndTime(),
                   vPos.x, vPos.y, vPos.z, vVel.x, vVel.y, vVel.z);
        };
    }
};


void CPlayerCharacter::Draw(void) const
{
    CCharacter::Draw();
};


static bool IsBoneInSubtree(int32 nodeIdx, int32 rootIdx, const int32* paParent, int32 numNodes)
{
    int32 cur = nodeIdx;
    for (int32 guard = 0; (cur >= 0) && (cur < numNodes) && (guard < numNodes); ++guard)
    {
        if (cur == rootIdx)
            return true;
        cur = paParent[cur];
    };
    return false;
};


static int32 FindArmShoulderBone(int32 idxHand, int32 idxChest, const int32* paParent, const RwMatrix* pMatrices, int32 numNodes)
{
    if ((idxHand < 0) || (idxHand >= numNodes))
        return -1;

    // Skip zero-length attachment nodes at the hand if any
    int32 idxWrist = idxHand;
    for (int32 step = 0; step < 2; ++step)
    {
        int32 p = paParent[idxWrist];
        if ((p < 0) || (p == idxChest))
            break;
        RwV3d vDiff = Math::VECTOR3_ZERO;
        Math::Vec3_Sub(&vDiff, &pMatrices[idxWrist].pos, &pMatrices[p].pos);
        if (Math::Vec3_Length(&vDiff) < 0.04f)
            idxWrist = p;
        else
            break;
    };

    // Walk up wrist -> elbow -> shoulder, staying strictly below the shared chest/spine LCA
    int32 idxCur = idxWrist;
    for (int32 step = 0; step < 2; ++step)
    {
        int32 p = paParent[idxCur];
        if ((p < 0) || (p == idxChest))
            break;
        idxCur = p;
    };

    return (idxCur != idxChest) ? idxCur : -1;
};


static void RaiseArmSubtree(RpHAnimHierarchy* pHierarchy,
                            const int32* paParent,
                            int32 idxShoulder,
                            int32 idxHand,
                            const RwV3d& rvDirTarget,
                            const RwV3d& rvFallbackAxis,
                            float fBlend)
{
    const int32 numNodes = pHierarchy->numNodes;
    if ((idxShoulder < 0) || (idxShoulder >= numNodes) || (idxHand < 0) || (idxHand >= numNodes))
        return;

    RwMatrix* pMatrices = pHierarchy->pMatrixArray;
    const RwV3d vShoulder = pMatrices[idxShoulder].pos;
    const RwV3d vHand     = pMatrices[idxHand].pos;

    RwV3d vArmNow = Math::VECTOR3_ZERO;
    Math::Vec3_Sub(&vArmNow, &vHand, &vShoulder);
    const float fArmLen = Math::Vec3_Length(&vArmNow);
    if (fArmLen < 0.05f)
        return;

    RwV3d vDirNow = Math::VECTOR3_ZERO;
    Math::Vec3_Scale(&vDirNow, &vArmNow, 1.0f / fArmLen);

    const float fDot = Clamp(Math::Vec3_Dot(&vDirNow, &rvDirTarget), -1.0f, 1.0f);
    const float fAngle = Math::ACos(fDot) * fBlend;
    if (fAngle < 0.005f)
        return;

    RwV3d vAxis = Math::VECTOR3_ZERO;
    Math::Vec3_Cross(&vAxis, &vDirNow, &rvDirTarget);
    const float fAxisLen = Math::Vec3_Length(&vAxis);
    if (fAxisLen < 0.001f)
        vAxis = rvFallbackAxis;
    else
        Math::Vec3_Scale(&vAxis, &vAxis, 1.0f / fAxisLen);

    RwMatrix matRot;
    RwMatrixSetIdentity(&matRot);
    RwMatrixRotate(&matRot, &vAxis, MATH_RAD2DEG(fAngle), rwCOMBINEREPLACE);

    for (int32 k = 0; k < numNodes; ++k)
    {
        if (!IsBoneInSubtree(k, idxShoulder, paParent, numNodes))
            continue;

        RwMatrix& rMat = pMatrices[k];
        RwV3d vRel = Math::VECTOR3_ZERO;
        Math::Vec3_Sub(&vRel, &rMat.pos, &vShoulder);

        RwV3dTransformVector(&rMat.right, &rMat.right, &matRot);
        RwV3dTransformVector(&rMat.up,    &rMat.up,    &matRot);
        RwV3dTransformVector(&rMat.at,    &rMat.at,    &matRot);
        RwV3dTransformVector(&vRel,       &vRel,       &matRot);
        Math::Vec3_Add(&rMat.pos, &vRel, &vShoulder);
        RwMatrixUpdate(&rMat);

        if (pHierarchy->pNodeInfo[k].pFrame)
        {
            RwMatrix* pLTM = RwFrameGetLTM(pHierarchy->pNodeInfo[k].pFrame);
            if (pLTM)
                *pLTM = rMat;
        };
    };
};


void CPlayerCharacter::UpdateModel(void)
{
    CCharacter::UpdateModel();

    if (!m_pModel || !m_pStateMachine)
        return;

    const CarryConfig::ENTRY* pCarry = CarryConfig::Find(m_idPlayer);
    if (!pCarry)
        return;

    const PLAYERTYPES::STATUS status = GetStatus();
    float fBlend = 0.0f;
    enum { POSE_CARRY, POSE_REACH, POSE_THROW } ePose = POSE_CARRY;
    float fThrowProgress = 0.0f;

    switch (status)
    {
    case PLAYERTYPES::STATUS_LIFT_CHALLENGE:
        {
            ePose = POSE_REACH;
            float t = Clamp(GetStatusDuration() / 0.12f, 0.0f, 1.0f);
            float fOut = (GetStatusDuration() > 0.28f) ? Clamp(1.0f - ((GetStatusDuration() - 0.28f) / 0.14f), 0.0f, 1.0f) : 1.0f;
            fBlend = t * fOut;
        }
        break;

    case PLAYERTYPES::STATUS_LIFT_SUCCESS:
        {
            float t = Clamp(GetStatusDuration() / 0.18f, 0.0f, 1.0f);
            fBlend = t * t * (3.0f - 2.0f * t);
        }
        break;

    case PLAYERTYPES::STATUS_LIFT:
    case PLAYERTYPES::STATUS_LIFT_WALK:
        fBlend = 1.0f;
        break;

    case PLAYERTYPES::STATUS_THROW_BACK:
        if (GetStatusPrev() != PLAYERTYPES::STATUS_LIFT && GetStatusPrev() != PLAYERTYPES::STATUS_LIFT_WALK)
            return;
        // Fall through for the overhead release only.
    case PLAYERTYPES::STATUS_THROW:
        {
            ePose = POSE_THROW;
            fThrowProgress = Clamp(GetStatusDuration() / 0.35f, 0.0f, 1.0f);
            fBlend = (fThrowProgress < 0.55f) ? 1.0f : Clamp(1.0f - ((fThrowProgress - 0.55f) / 0.45f), 0.0f, 1.0f);
        }
        break;

    default:
        return;
    };

    if (fBlend <= 0.001f)
        return;

    RpHAnimHierarchy* pHierarchy = m_pModel->GetHierarchyCurrent();
    if (!pHierarchy || !pHierarchy->pMatrixArray || !pHierarchy->pNodeInfo)
        return;

    const int32 numNodes = pHierarchy->numNodes;
    if ((numNodes <= 4) || (numNodes > 128))
        return;

    int32 aParent[128];
    int32 aStack[128];
    int32 nTop = 0;
    int32 nCurParent = -1;
    for (int32 i = 0; i < numNodes; ++i)
    {
        aParent[i] = nCurParent;
        const RwInt32 flags = pHierarchy->pNodeInfo[i].flags;
        if (flags & rpHANIMPUSHPARENTMATRIX)
        {
            if (nTop < 128)
                aStack[nTop++] = nCurParent;
        };
        if (flags & rpHANIMPOPPARENTMATRIX)
            nCurParent = (nTop > 0) ? aStack[--nTop] : -1;
        else
            nCurParent = i;
    };

    const int32 idxHandR = RpHAnimIDGetIndex(pHierarchy, 3);
    const int32 idxHandL = RpHAnimIDGetIndex(pHierarchy, 4);
    const int32 idxHead  = RpHAnimIDGetIndex(pHierarchy, pCarry->m_idHeadBone);
    if ((idxHandR < 0) || (idxHandL < 0) || (idxHead < 0))
        return;

    // Lowest Common Ancestor of right & left hands = shared upper chest / spine
    bool abAncR[128] = {};
    for (int32 c = idxHandR, g = 0; (c >= 0) && (c < numNodes) && (g < numNodes); c = aParent[c], ++g)
        abAncR[c] = true;

    int32 idxChest = -1;
    for (int32 c = idxHandL, g = 0; (c >= 0) && (c < numNodes) && (g < numNodes); c = aParent[c], ++g)
    {
        if (abAncR[c])
        {
            idxChest = c;
            break;
        };
    };

    const int32 idxShoulderR = FindArmShoulderBone(idxHandR, idxChest, aParent, pHierarchy->pMatrixArray, numNodes);
    const int32 idxShoulderL = FindArmShoulderBone(idxHandL, idxChest, aParent, pHierarchy->pMatrixArray, numNodes);
    if ((idxShoulderR < 0) || (idxShoulderL < 0))
        return;

    RwV3d vForward = Math::VECTOR3_ZERO;
    RwV3d vRight   = Math::VECTOR3_ZERO;
    const RwV3d vLocalFwd   = {  0.0f, 0.0f, 1.0f };
    const RwV3d vLocalRight = { -1.0f, 0.0f, 0.0f };
    RotateVectorByDirection(&vForward, &vLocalFwd);
    RotateVectorByDirection(&vRight,   &vLocalRight);

    const RwV3d vHead = pHierarchy->pMatrixArray[idxHead].pos;

    for (int32 arm = 0; arm < 2; ++arm)
    {
        const int32 idxShoulder = (arm == 0) ? idxShoulderR : idxShoulderL;
        const int32 idxHand     = (arm == 0) ? idxHandR     : idxHandL;
        const float fSide       = (arm == 0) ? 1.0f         : -1.0f;

        RwV3d vDirTarget = Math::VECTOR3_ZERO;
        if (ePose == POSE_CARRY)
        {
            const float fGripY = pCarry->m_fGimmickAboveHead + 0.14f;
            const float fSpread = 0.36f * fSide;
            const float fFwdOfs = 0.14f;

            RwV3d vTarget =
            {
                vHead.x + (vRight.x * fSpread) + (vForward.x * fFwdOfs),
                vHead.y + fGripY,
                vHead.z + (vRight.z * fSpread) + (vForward.z * fFwdOfs),
            };

            const RwV3d vShoulder = pHierarchy->pMatrixArray[idxShoulder].pos;
            Math::Vec3_Sub(&vDirTarget, &vTarget, &vShoulder);
            if (Math::Vec3_Length(&vDirTarget) < 0.05f)
                vDirTarget = { 0.0f, 1.0f, 0.0f };
            else
                Math::Vec3_Normalize(&vDirTarget, &vDirTarget);
        }
        else if (ePose == POSE_REACH)
        {
            const float fSideW = 0.18f * fSide;
            vDirTarget.x = (vForward.x * 0.95f) + (vRight.x * fSideW);
            vDirTarget.y = 0.10f;
            vDirTarget.z = (vForward.z * 0.95f) + (vRight.z * fSideW);
            Math::Vec3_Normalize(&vDirTarget, &vDirTarget);
        }
        else
        {
            const float fFwd = GetStatus() == PLAYERTYPES::STATUS_THROW_BACK
                ? -0.95f * fThrowProgress : 0.35f + (0.70f * fThrowProgress);
            const float fUp   = 0.90f - (1.15f * fThrowProgress);
            const float fSideW = 0.22f * fSide;

            vDirTarget.x = (vForward.x * fFwd) + (vRight.x * fSideW);
            vDirTarget.y = fUp;
            vDirTarget.z = (vForward.z * fFwd) + (vRight.z * fSideW);
            Math::Vec3_Normalize(&vDirTarget, &vDirTarget);
        };

        RaiseArmSubtree(pHierarchy, aParent, idxShoulder, idxHand, vDirTarget, vRight, fBlend);
    };
};


void CPlayerCharacter::IncludeBasicModule(void)
{
    CCharacter::IncludeBasicModule();

	m_pModuleMan->Include(CAccumulateModule::New(this));
	m_pModuleMan->Include(CToGimmickMessageModule::New(this));
    m_pModuleMan->Include(new CBlinkCharacterModule(this));

    m_pModuleMan->Include(new CPlayerAttributeControlModule(MODULETYPE::PLAYERATTRCTRL_INVINCIBILITY,
                                                            PLAYERTYPES::ATTRIBUTE_INVINCIBILITY,
                                                            this));

    m_pModuleMan->Include(new CPlayerAttributeControlModule(MODULETYPE::PLAYERATTRCTRL_ATTACK_POWER_UP,
                                                            PLAYERTYPES::ATTRIBUTE_ATTACK_POWER_UP,
                                                            this));

    m_pModuleMan->Include(new CPlayerAttributeControlModule(MODULETYPE::PLAYERATTRCTRL_DEFENCE_POWER_UP,
                                                            PLAYERTYPES::ATTRIBUTE_DEFENCE_POWER_UP,
                                                            this));

    m_pModuleMan->Include(new CPlayerAttributeControlModule(MODULETYPE::PLAYERATTRCTRL_CHANGE_TIME_CUT,
                                                            PLAYERTYPES::ATTRIBUTE_CHARGE_TIME_CUT,
                                                            this));

    m_pModuleMan->Include(new CPlayerAttributeControlModule(MODULETYPE::PLAYERATTRCTRL_INNUMERABLE_KNIFE,
                                                            PLAYERTYPES::ATTRIBUTE_INNUMERABLE_KNIFE,
                                                            this));

    m_pModuleMan->Include(new CConfusionAttributeControlModule(MODULETYPE::PLAYERATTRCTRL_CONFUSION, this));

    m_pModuleMan->Include(CFootprintsModule::New(this));
    m_pModuleMan->Include(new CRippleEffectModule(this, 1.5f));
    m_pModuleMan->Include(new CWallJumpSignModule(this));
    m_pModuleMan->Include(new CDamageFloorModule(this));
    m_pModuleMan->Include(new CPlayerFootfallModule(this));
    m_pModuleMan->Include(new CPlayerChangeVoiceModule(this));
};


void CPlayerCharacter::CalcVelocityPerFrame(RwV3d& rvVelocityPerFrame)
{
    CCharacter::CalcVelocityPerFrame(rvVelocityPerFrame);
    
    RwV3d vecBeforePos = Math::VECTOR3_ZERO;
    GetFootPosition(&vecBeforePos);

    RwV3d vecAfterPos = Math::VECTOR3_ZERO;    
    Math::Vec3_Add(&vecAfterPos, &vecBeforePos, &rvVelocityPerFrame);

    if (CGameProperty::AdjustWithinMoveBoundary(&vecAfterPos, &vecAfterPos))
    {
        rvVelocityPerFrame.x = (vecAfterPos.x - vecBeforePos.x);
        rvVelocityPerFrame.z = (vecAfterPos.z - vecBeforePos.z);
    };
};


bool CPlayerCharacter::OnMessageCanChangingAerial(float fFieldHeight)
{
    const PLAYERTYPES::STATUS statusNow = m_pStateMachine->CurrentStatus();

    // Prevent ground melee / moving-F animations on expansion characters from aborting into
    // STATUS_AERIAL due to minor root-bone lifts on flat ground, while still allowing real ledge falls.
    if ((m_idPlayer >= PLAYERID::ID_HOMELANDER) &&
        ((statusNow >= PLAYERTYPES::STATUS_ATTACK_A && statusNow <= PLAYERTYPES::STATUS_ATTACK_RUN) ||
         statusNow == PLAYERTYPES::STATUS_ATTACK_KNIFE))
    {
        if ((m_vPosition.y - fFieldHeight) < 0.65f)
            return false;
    };

    switch (statusNow)
    {
    case PLAYERTYPES::STATUS_JUMP:
    case PLAYERTYPES::STATUS_JUMP_2ND:
    case PLAYERTYPES::STATUS_JUMP_WALL:
    case PLAYERTYPES::STATUS_JUMP_WALL_FAILURE:
    case PLAYERTYPES::STATUS_AERIAL:
    case PLAYERTYPES::STATUS_AERIAL_MOVE:
    case PLAYERTYPES::STATUS_ATTACK_JUMP:
    case PLAYERTYPES::STATUS_CAUGHT:
    case PLAYERTYPES::STATUS_LIFTED:
    case PLAYERTYPES::STATUS_LIFTED_WALK:
    case PLAYERTYPES::STATUS_THROWN:
    case PLAYERTYPES::STATUS_THROWN_BACK:
    case PLAYERTYPES::STATUS_THROWN_COMBINATION:
    case PLAYERTYPES::STATUS_FLYAWAY_BACK:
    case PLAYERTYPES::STATUS_FLYAWAY_FRONT:
        return false;

    case PLAYERTYPES::STATUS_FLYAWAY_BOUND_FRONT:
        ChangeStatus(PLAYERTYPES::STATUS_FLYAWAY_FRONT);
        return false;

    case PLAYERTYPES::STATUS_FLYAWAY_BOUND_BACK:
        ChangeStatus(PLAYERTYPES::STATUS_FLYAWAY_BACK);
        return false;

    default:
        return (!TestPlayerFlag(PLAYERTYPES::FLAG_AERIAL_STATUS));
    };
};


void CPlayerCharacter::OnMessageDoChangingAerial(void)
{
	ChangeStatus(PLAYERTYPES::STATUS_AERIAL);
};


void CPlayerCharacter::OnMessageTouchdown(float fFieldHeight)
{
    CCharacter::OnMessageTouchdown(fFieldHeight);

    switch (m_pStateMachine->CurrentStatus())
    {
    case PLAYERTYPES::STATUS_JUMP:
    case PLAYERTYPES::STATUS_JUMP_2ND:
    case PLAYERTYPES::STATUS_JUMP_WALL:
    case PLAYERTYPES::STATUS_JUMP_WALL_FAILURE:
    case PLAYERTYPES::STATUS_AERIAL:
    case PLAYERTYPES::STATUS_AERIAL_MOVE:
    case PLAYERTYPES::STATUS_ATTACK_JUMP:
    case PLAYERTYPES::STATUS_ATTACK_KNIFE_JUMP:   
        OUTPUT("[DBG][Touchdown] P%d %s status=%d motion=%s\n", m_nPlayerNo + 1, GetName(), static_cast<int>(GetStatus()), GetMotionName());
		m_nNumWallJump = 0;
		ChangeStatus(PLAYERTYPES::STATUS_TOUCHDOWN);
		break;

    case PLAYERTYPES::STATUS_THROWN:
    case PLAYERTYPES::STATUS_FLYAWAY_BACK:
        ChangeStatus(PLAYERTYPES::STATUS_FLYAWAY_BOUND_BACK);
        break;

    case PLAYERTYPES::STATUS_FLYAWAY_FRONT:
        ChangeStatus(PLAYERTYPES::STATUS_FLYAWAY_BOUND_FRONT);
        break;

    case PLAYERTYPES::STATUS_CRASH_WALL_FALL_FRONT:
        ChangeStatus(PLAYERTYPES::STATUS_CRASH_WALL_TOUCHDOWN_FRONT);
        break;

    case PLAYERTYPES::STATUS_CRASH_WALL_FALL_BACK:
        ChangeStatus(PLAYERTYPES::STATUS_CRASH_WALL_TOUCHDOWN_BACK);
        break;

    default:
        break;
    };

    if (GetStatus() != PLAYERTYPES::STATUS_CAUGHT)
    {
        if (m_iDamageRequest > 0)
        {
            CGameObjectManager::SendMessage(this,
                                            CHARACTERTYPES::MESSAGEID_RECVDMG,
                                            reinterpret_cast<void*>(m_iDamageRequest));
            m_iDamageRequest = 0;
        };
    };
};


void CPlayerCharacter::OnMessageAttackResult(CHitCatchData* pCatch)
{
    CHitCatchData::RESULT result = pCatch->GetResult();

    if (m_idPlayer >= PLAYERID::ID_HOMELANDER)
        OUTPUT("[DBG][Hit] player=%s status=%d motion=%s result=%d power=%d\n",
               GetName(), static_cast<int>(GetStatus()), GetMotionName(),
               static_cast<int>(result), static_cast<int>(pCatch->GetAttack()->GetPower()));

    if ((result == CHitCatchData::RESULT_THROWBACK) ||
        (result == CHitCatchData::RESULT_THROWFRONT))
    {
        if ((GetStatus() == PLAYERTYPES::STATUS_LIFT_CHALLENGE) ||
            ((m_idPlayer == PLAYERID::ID_RAP) && (GetStatus() == PLAYERTYPES::STATUS_ATTACK_AAC)))
        {
            CGameObject* pDefender = pCatch->GetObject();
            ASSERT(pDefender);
            
            m_liftinfo.m_bLiftSuccess = true;
            std::strcpy(m_liftinfo.m_szLiftObjectName, pDefender->GetName());
            m_liftinfo.m_iStatus = static_cast<int32>(result);

            if ((result == CHitCatchData::RESULT_THROWFRONT) &&
                (pDefender->GetType() == GAMEOBJECTTYPE::CHARACTER))
            {
                CCharacter* pDefenderChr = static_cast<CCharacter*>(pDefender);

                if (pDefenderChr->GetAttackCharacterType() == CCharacter::TYPE_ENEMY)
                    pDefenderChr->RequestDamage(pCatch->GetAttack()->GetPower());
            };
        };
    };

    if (result == CHitCatchData::RESULT_HIT)
    {
        if (m_idPlayer >= PLAYERID::ID_HOMELANDER)
        {
            const PLAYERTYPES::STATUS hitStatus = GetStatus();
            const float fGain = ((hitStatus == PLAYERTYPES::STATUS_ATTACK_AABBB) ||
                                 (hitStatus == PLAYERTYPES::STATUS_ATTACK_AABBC) ||
                                 (hitStatus == PLAYERTYPES::STATUS_ATTACK_RUN))
                              ? 12.0f : 8.0f;
            ExpansionCombat::AddEnergy(m_nPlayerNo, fGain);
        };

        switch (GetStatus())
        {
        case PLAYERTYPES::STATUS_DASH_CANCEL:
        case PLAYERTYPES::STATUS_DASH:
        case PLAYERTYPES::STATUS_DASH_FINISH:
            CGameEvent::SetPlayerTechnicalAction(m_nPlayerNo, GAMETYPES::TECACT_DASH);
            break;

        case PLAYERTYPES::STATUS_ATTACK_A:
            CGameEvent::SetPlayerTechnicalAction(m_nPlayerNo, GAMETYPES::TECACT_A);
            break;

        case PLAYERTYPES::STATUS_ATTACK_AA:
            CGameEvent::SetPlayerTechnicalAction(m_nPlayerNo, GAMETYPES::TECACT_AA);
            break;

        case PLAYERTYPES::STATUS_ATTACK_AAB:
            CGameEvent::SetPlayerTechnicalAction(m_nPlayerNo, GAMETYPES::TECACT_AAB);
            break;

        case PLAYERTYPES::STATUS_ATTACK_AAC:
            CGameEvent::SetPlayerTechnicalAction(m_nPlayerNo, GAMETYPES::TECACT_AAC);
            break;

        case PLAYERTYPES::STATUS_ATTACK_AABB:
            CGameEvent::SetPlayerTechnicalAction(m_nPlayerNo, GAMETYPES::TECACT_AABB);
            break;

        case PLAYERTYPES::STATUS_ATTACK_AABC:
            CGameEvent::SetPlayerTechnicalAction(m_nPlayerNo, GAMETYPES::TECACT_AABC);
            break;

        case PLAYERTYPES::STATUS_ATTACK_AABBB:
            CGameEvent::SetPlayerTechnicalAction(m_nPlayerNo, GAMETYPES::TECACT_AABBB);
            break;

        case PLAYERTYPES::STATUS_ATTACK_AABBC:
            CGameEvent::SetPlayerTechnicalAction(m_nPlayerNo, GAMETYPES::TECACT_AABBC);
            break;

        case PLAYERTYPES::STATUS_ATTACK_B:
            {
                switch (m_chargephase)
                {
                case PLAYERTYPES::CHARGEPHASE_ZERO:
                    CGameEvent::SetPlayerTechnicalAction(m_nPlayerNo, GAMETYPES::TECACT_B_PHASENONE);
                    break;

                case PLAYERTYPES::CHARGEPHASE_1ST:
                    CGameEvent::SetPlayerTechnicalAction(m_nPlayerNo, GAMETYPES::TECACT_B_PHASE1);
                    break;

                case PLAYERTYPES::CHARGEPHASE_2ND:
                    CGameEvent::SetPlayerTechnicalAction(m_nPlayerNo, GAMETYPES::TECACT_B_PHASE2);
                    break;

                case PLAYERTYPES::CHARGEPHASE_3RD:
                    CGameEvent::SetPlayerTechnicalAction(m_nPlayerNo, GAMETYPES::TECACT_B_PHASE3);
                    break;

                default:
                    break;
                };
            }
            break;

        case PLAYERTYPES::STATUS_ATTACK_RUN:
            CGameEvent::SetPlayerTechnicalAction(m_nPlayerNo, GAMETYPES::TECACT_RUN);
            break;

        case PLAYERTYPES::STATUS_ATTACK_JUMP:
            CGameEvent::SetPlayerTechnicalAction(m_nPlayerNo, GAMETYPES::TECACT_JUMP);
            break;

        case PLAYERTYPES::STATUS_ATTACK_KNIFE:
            CGameEvent::SetPlayerTechnicalAction(m_nPlayerNo, GAMETYPES::TECACT_KNIFE);
            break;

        case PLAYERTYPES::STATUS_ATTACK_KNIFE_JUMP:
            CGameEvent::SetPlayerTechnicalAction(m_nPlayerNo, GAMETYPES::TECACT_KNIFE_JUMP);
            break;

        case PLAYERTYPES::STATUS_THROW_BACK:
            CGameEvent::SetPlayerTechnicalAction(m_nPlayerNo, GAMETYPES::TECACT_THROW_BACK);
            break;

        default:
            break;
        };
    };

    if (result == CHitCatchData::RESULT_HIT)
    {
        if ((GetStatus() >= PLAYERTYPES::STATUS_ATTACK_AABBB) &&
            (GetStatus() <= PLAYERTYPES::STATUS_ATTACK_AABBC))
        {
            CPlayerChangeVoiceModule* pModule = static_cast<CPlayerChangeVoiceModule*>(GetModule(MODULETYPE::PLAYER_CHNG_VOICE));
            if (pModule)
                pModule->SetComboWall();                
        };
    };
};


void CPlayerCharacter::OnMessageReceivedDamage(int32 nDamage)
{
	OUTPUT("[DBG][Damage] P%d %s took %d dmg status=%d motion=%s\n", m_nPlayerNo + 1, GetName(), nDamage, static_cast<int>(GetStatus()), GetMotionName());
	CGameProperty::Player(m_nPlayerNo)->AddHP(-nDamage);
};


void CPlayerCharacter::CalcAttackPower(CHitAttackData& rAttack)
{
    int32 iPower = rAttack.GetPower();

    if (m_chargephase == PLAYERTYPES::CHARGEPHASE_3RD)
        iPower += iPower;

    if (TestAttribute(PLAYERTYPES::ATTRIBUTE_ATTACK_POWER_UP))
        iPower += iPower;

    if (CGameData::Record().Secret().GetAttackLevel() >= 3)
        iPower += iPower;

    float fAttackEnhance = CGameData::Record().Secret().GetAttackEnhanceValue();
    iPower = static_cast<int32>(fAttackEnhance * static_cast<float>(iPower));

    rAttack.SetPower(iPower);

    // Expansion characters reuse enemy-rig motion data whose hit spheres target PLAYERS.
    // Retarget them to enemies/gimmicks. Original turtles/unlockables are left untouched.
    if (m_idPlayer >= PLAYERID::ID_HOMELANDER)
    {
        PLAYERTYPES::STATUS status = GetStatus();

        // Pure carry/throw poses must never deal raw boss-motion damage; all four expansion characters use CLiftChallenge catch sphere.
        // enemy-rig "Nage1" THROW-type hit (Shredder/Hun) or a code-defined catch (Usagi/Elite).
        bool bSuppress = (status == PLAYERTYPES::STATUS_ATTACK_B_CHARGE) ||
                         (status == PLAYERTYPES::STATUS_ATTACK_KNIFE_JUMP) ||
                         (status == PLAYERTYPES::STATUS_LIFT_CHALLENGE) || (status == PLAYERTYPES::STATUS_THROW) ||
                         (status == PLAYERTYPES::STATUS_THROW_BACK) ||
                         (status == PLAYERTYPES::STATUS_LIFT_SUCCESS);

        if ((status == PLAYERTYPES::STATUS_LIFT_CHALLENGE) &&
            ((m_idPlayer == PLAYERID::ID_USAGI) || (m_idPlayer == PLAYERID::ID_ELITE_GUARD)))
            bSuppress = true;

        rAttack.SetTarget(bSuppress ? CHitAttackData::TARGET_NONE : CHitAttackData::TARGET_ENEMY_GIMMICK);
        if (!bSuppress && (rAttack.GetPower() <= 0))
            rAttack.SetPower(12);
    };
};


CHARACTERTYPES::ATTACKRESULTTYPE CPlayerCharacter::OnDamage(CCharacterAttackCalculator& calculator)
{
    CHARACTERTYPES::DEFENCERSTATUSFLAG defenceFlag = CheckDefenceStatusFlag(calculator.GetAttack());
    CHARACTERTYPES::ATTACKRESULTTYPE attackResult = calculator.CalcAtackParameter(m_attackparameter, defenceFlag);

    if (TestCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_INVINCIBILITY_TIMING) ||
        TestAttribute(PLAYERTYPES::ATTRIBUTE_INVINCIBILITY))
        return CHARACTERTYPES::ATTACKRESULTTYPE_INEFFECTIVE;

    switch (attackResult)
    {
    case CHARACTERTYPES::ATTACKRESULTTYPE_DAMAGE_KNOCK:
        ChangeKnockStatus();
        break;

    case CHARACTERTYPES::ATTACKRESULTTYPE_DAMAGE_FLYAWAY:
        ChangeFlyawayStatus();
        break;

    case CHARACTERTYPES::ATTACKRESULTTYPE_THROW:
        ChangeThrowStatus(calculator);
        break;

    case CHARACTERTYPES::ATTACKRESULTTYPE_DINDLE:
        ChangeStatus(PLAYERTYPES::STATUS_DINDLE);
        break;

    case CHARACTERTYPES::ATTACKRESULTTYPE_STUN:
        ChangeStatus(PLAYERTYPES::STATUS_STUN);
        break;

    case CHARACTERTYPES::ATTACKRESULTTYPE_SLEEP:
        ChangeStatus(PLAYERTYPES::STATUS_SLEEP);
        break;

    case CHARACTERTYPES::ATTACKRESULTTYPE_FREEZE:
        ChangeStatus(PLAYERTYPES::STATUS_FREEZE);
        break;

    case CHARACTERTYPES::ATTACKRESULTTYPE_BIND:
        ChangeStatus(PLAYERTYPES::STATUS_BIND);
        break;

    case CHARACTERTYPES::ATTACKRESULTTYPE_PARTY_ATTACK:
        CheckPartyAttack(calculator);
        break;

    case CHARACTERTYPES::ATTACKRESULTTYPE_GUARD:
        ChangeStatus(PLAYERTYPES::STATUS_GUARD_BACK);
        calculator.SetCatchResult(CHitCatchData::RESULT_GUARD);
        break;

    case CHARACTERTYPES::ATTACKRESULTTYPE_GUARD_IMPACT:
        ChangeStatus(PLAYERTYPES::STATUS_GUARD_IMPACT);
        calculator.SetCatchResult(CHitCatchData::RESULT_GUARDIMPACT);
        break;

    default:
        break;
    };

    if (!CGameData::Record().Secret().IsUnlockedSecret(SECRETID::ID_CHEATCODE_HEALTH) &&
        calculator.IsConfusionAttack() &&
        (attackResult != CHARACTERTYPES::ATTACKRESULTTYPE_GUARD) &&
        (attackResult != CHARACTERTYPES::ATTACKRESULTTYPE_GUARD_IMPACT))
    {
        SetConfusionEnable(true, 4.0f);
        IGamepad::StartVibration(GetPadID(), IGamepad::VIBRATIONTYPE_NORMAL, 0.2f);
    };

    if (attackResult &&
        (attackResult != CHARACTERTYPES::ATTACKRESULTTYPE_THROW) &&
        (attackResult != CHARACTERTYPES::ATTACKRESULTTYPE_PARTY_ATTACK))
    {
        CGameEvent::SetPlayerDamaged(m_nPlayerNo);
    };

    if (attackResult == CHARACTERTYPES::ATTACKRESULTTYPE_GUARD_IMPACT)
    {
        CGameEvent::SetPlayerTechnicalAction(m_nPlayerNo, GAMETYPES::TECACT_GUARD_IMPACT);
        PlayerUtil::CallVoiceOfGuardImpact(this);
    };

    return attackResult;
};


void CPlayerCharacter::OnMessageCatch(void* pParam)
{
    ChangeStatus(PLAYERTYPES::STATUS_CAUGHT);
};


void CPlayerCharacter::OnMessageLift(void* pParam)
{
    MSG_LIFT_INFO* pMsgLiftInfo = static_cast<MSG_LIFT_INFO*>(pParam);
    ASSERT(pMsgLiftInfo);
    OUTPUT("[DBG][Lift] P%d lifted by message status=%d\n", m_nPlayerNo + 1, pMsgLiftInfo->m_iStatus);

    SetCharacterFlag(CHARACTERTYPES::FLAG_CANCEL_GRAVITY);
    SetDirection(pMsgLiftInfo->m_fDirection + MATH_PI);

    RwV3d vPosition = Math::VECTOR3_ZERO;
    GetPosition(&vPosition);

    RwV3d vVelocity = Math::VECTOR3_ZERO;
    vVelocity.x = (pMsgLiftInfo->m_vPosition.x - vPosition.x) * (1.0f / CGameProperty::GetElapsedTime());
    vVelocity.y = (pMsgLiftInfo->m_vPosition.y - vPosition.y) * (1.0f / CGameProperty::GetElapsedTime());
    vVelocity.z = (pMsgLiftInfo->m_vPosition.z - vPosition.z) * (1.0f / CGameProperty::GetElapsedTime());

    SetVelocity(&vVelocity);
};


void CPlayerCharacter::OnMessageThrow(void* pParam)
{
    RwV3d* pvVelocity = static_cast<RwV3d*>(pParam);
    ASSERT(pvVelocity);

    ClearCharacterFlag(CHARACTERTYPES::FLAG_CANCEL_GRAVITY);
    SetVelocity(pvVelocity);
    ChangeStatus(PLAYERTYPES::STATUS_THROWN);
};


void CPlayerCharacter::OnMessageMissThrow(void* pParam)
{
    RwV3d* pvVelocity = static_cast<RwV3d*>(pParam);
    ASSERT(pvVelocity);

    ClearCharacterFlag(CHARACTERTYPES::FLAG_CANCEL_GRAVITY);
    SetVelocity(pvVelocity);
	RequestDamage(0);
	ChangeStatus(PLAYERTYPES::STATUS_THROWN_MISS);
};


void CPlayerCharacter::OnMessageCombination(void* pParam)
{
	ChangeStatus(PLAYERTYPES::STATUS_THROWN_COMBINATION);
};


void CPlayerCharacter::OnSteppedDeathFloor(void)
{
	IGamepad::StartVibration(GetPadID(), IGamepad::VIBRATIONTYPE_HARD, 0.2f);

    if (m_collisionGroundInfo.m_attribute == MAPTYPES::ATTRIBUTE_DOBON)
        CEffectManager::Play(EFFECTID::ID_ALL_W_DOBON, &m_vPosition);

    CGameEvent::SetPlayerFallen(m_nPlayerNo);
};


int32 CPlayerCharacter::GetPlayerIndex(void) const
{
	int32 nPlayerNum = CGameProperty::GetPlayerNum();
    for (int32 i = 0; i < nPlayerNum; ++i)
    {
		IGamePlayer* pGamePlayer = CGameProperty::Player(i);
		CPlayer* pPlayer = pGamePlayer->GetPlayer();

		if (pPlayer->IsIncludedCharacter(m_idPlayer))
			return i;
    };

    return -1;
};


void CPlayerCharacter::ShootingKnife(void)
{
    if (m_idPlayer >= PLAYERID::ID_HOMELANDER)
    {
        IGamePlayer* pGamePlr = CGameProperty::Player(m_nPlayerNo);
        if (!pGamePlr || (pGamePlr->GetShurikenNum() <= 0))
            return;
    };

    RwV3d vPosition = *m_pModel->GetBonePositionFromID(m_feature.m_nKnifeAttachBoneID);
    RwV3d vLocalPos = Math::VECTOR3_ZERO;
    
    Math::Vec3_Sub(&vLocalPos, &vPosition, &m_vPosition);
    float fBuffY = vLocalPos.y;
    vLocalPos.y = 0.0f;
    
    float fLen = Math::Vec3_Length(&vLocalPos);
    if(fLen > 0.6f)
    {
        vLocalPos.x *= 0.5f / fLen;
        vLocalPos.z *= 0.5f / fLen;
        vLocalPos.y = fBuffY;

        Math::Vec3_Add(&vPosition, &vLocalPos, &m_vPosition);
    };

    if (Training::Active() && CGameProperty::GetPlayerNum()==2 && GetStatus()==PLAYERTYPES::STATUS_ATTACK_KNIFE_JUMP)
    {
        // Original aim assist searches the enemy list. In a duel the other
        // player lives outside that list. Keep the horizontal facing cone.
        RwV3d target,dir;
        CGameProperty::Player(1-m_nPlayerNo)->GetCurrentCharacter()->GetBodyPosition(&target);
        Math::Vec3_Sub(&dir,&target,&vPosition);
        const float len=Math::Vec3_Length(&dir);
        if (len>.01f && (dir.x*std::sin(m_fDirection)+dir.z*std::cos(m_fDirection))>.45f*len)
        {
            Math::Vec3_Scale(&dir,&dir,1.f/len);
            CShotManager::Shot(SHOTID::ID_KNIFE_PLAYER,&vPosition,&dir,this,0.f,5.f);
        }
        else CShotManager::Shot(SHOTID::ID_KNIFE_PLAYER,&vPosition,m_fDirection,this,0.f,5.f);
    }
    else CShotManager::Shot(SHOTID::ID_KNIFE_PLAYER, &vPosition, m_fDirection, this, MATH_DEG2RAD(15.0f), 5.0f);

    if ((m_idPlayer >= PLAYERID::ID_HOMELANDER) || !TestAttribute(PLAYERTYPES::ATTRIBUTE_INNUMERABLE_KNIFE))
        CGameProperty::Player(m_nPlayerNo)->AddShurikenNum(-1);
};


PLAYERTYPES::STATUS CPlayerCharacter::RequestStatusMorphing(PLAYERTYPES::STATUS statusNext)
{
    PLAYERTYPES::STATUS statusCurr = GetStatus();

    switch (statusNext)
    {
	case PLAYERTYPES::STATUS_JUMP_WALL:
		++m_nNumWallJump;
		break;

    case PLAYERTYPES::STATUS_JUMP:
        if ((statusCurr == PLAYERTYPES::STATUS_IDLE) ||
            (statusCurr == PLAYERTYPES::STATUS_WALK) ||
            (statusCurr == PLAYERTYPES::STATUS_RUN))
        {
            return PLAYERTYPES::STATUS_JUMP_READY;
        };
        break;

    case PLAYERTYPES::STATUS_GUARD:
        if ((statusCurr == PLAYERTYPES::STATUS_IDLE) ||
            (statusCurr == PLAYERTYPES::STATUS_WALK) ||
            (statusCurr == PLAYERTYPES::STATUS_RUN))
        {
            return PLAYERTYPES::STATUS_GUARD_READY;
        };
        break;

    case PLAYERTYPES::STATUS_LIFT:
        if ((statusCurr == PLAYERTYPES::STATUS_GUARD) ||
            (statusCurr == PLAYERTYPES::STATUS_GUARD_READY))
        {
            return PLAYERTYPES::STATUS_LIFT_CHALLENGE;
        };
        break;

    default:
        break;
    };

    if ((statusCurr == PLAYERTYPES::STATUS_GUARD) && (statusNext == PLAYERTYPES::STATUS_IDLE))
        return PLAYERTYPES::STATUS_GUARD_FINISH;

    if ((statusNext == PLAYERTYPES::STATUS_ATTACK_A) ||
        (statusNext == PLAYERTYPES::STATUS_ATTACK_B))
    {
        if (m_idPlayer >= PLAYERID::ID_HOMELANDER)
        {
            // Walking into a wall or tapping a direction must not select a rush.
            if ((statusNext == PLAYERTYPES::STATUS_ATTACK_A) &&
                ((statusCurr == PLAYERTYPES::STATUS_WALK) || (statusCurr == PLAYERTYPES::STATUS_RUN)))
            {
                const float dx = m_vPosition.x - m_strideOrigin.x;
                const float dz = m_vPosition.z - m_strideOrigin.z;
                const bool rush = CombatTiming::RunningStrike(m_strideTime, dx*dx + dz*dz);
                OUTPUT("[DBG][Stride] %s time=%.2f distance=%.2f rush=%d\n",
                       GetName(), m_strideTime, std::sqrt(dx*dx + dz*dz), int(rush));
                return rush ? PLAYERTYPES::STATUS_ATTACK_RUN : PLAYERTYPES::STATUS_ATTACK_A;
            };
        }
        else if ((statusCurr == PLAYERTYPES::STATUS_RUN) &&
                 (m_pStateMachine->GetStatusDuration() >= 1.0f))
        {
            return PLAYERTYPES::STATUS_ATTACK_RUN;
        };

        if (statusNext == PLAYERTYPES::STATUS_ATTACK_B)
        {
            if (statusCurr != PLAYERTYPES::STATUS_ATTACK_B_CHARGE)
                return PLAYERTYPES::STATUS_ATTACK_B_CHARGE;
        };
    };

    return statusNext;
};


CHARACTERTYPES::DEFENCERSTATUSFLAG CPlayerCharacter::CheckDefenceStatusFlag(const CHitAttackData& rAttack)
{
    CHARACTERTYPES::DEFENCERSTATUSFLAG defenceFlag = CHARACTERTYPES::DEFENCERSTATUSFLAG_NONE;

    if (TestPlayerFlag(PLAYERTYPES::FLAG_AERIAL_STATUS))
        defenceFlag |= CHARACTERTYPES::DEFENCERSTATUSFLAG_AERIAL;

    if (CGameData::Record().Secret().GetDefenceLevel() >= 3)
        defenceFlag |= CHARACTERTYPES::DEFENCERSTATUSFLAG_DEFENCEPOWER_GROWUP;

    switch (GetStatus())
    {
    case PLAYERTYPES::STATUS_GUARD_READY:
        defenceFlag |= CHARACTERTYPES::DEFENCERSTATUSFLAG_GUARD;
        
        if (CGameData::Record().Secret().GetDefenceLevel() >= 1)
            defenceFlag |= CHARACTERTYPES::DEFENCERSTATUSFLAG_STATUS_SHIFT;
        break;

    case PLAYERTYPES::STATUS_GUARD:
    case PLAYERTYPES::STATUS_GUARD_BACK:
        defenceFlag |= CHARACTERTYPES::DEFENCERSTATUSFLAG_GUARD;
        break;

    case PLAYERTYPES::STATUS_DINDLE:
        defenceFlag |= CHARACTERTYPES::DEFENCERSTATUSFLAG_DINDLE;
        break;

    case PLAYERTYPES::STATUS_STUN:
        defenceFlag |= CHARACTERTYPES::DEFENCERSTATUSFLAG_STUN;
        break;

    case PLAYERTYPES::STATUS_SLEEP:
        defenceFlag |= CHARACTERTYPES::DEFENCERSTATUSFLAG_SLEEP;
        break;

    case PLAYERTYPES::STATUS_FREEZE:
        defenceFlag |= CHARACTERTYPES::DEFENCERSTATUSFLAG_FREEZE;
        break;

    default:
        break;
    };

    if (!IsThrowable())
        defenceFlag |= CHARACTERTYPES::DEFENCERSTATUSFLAG_DISABLE_THROW;

    if (TestAttribute(PLAYERTYPES::ATTRIBUTE_DEFENCE_POWER_UP))
        defenceFlag |= CHARACTERTYPES::DEFENCERSTATUSFLAG_DEFENCEPOWER_ITEMUP;

    if (CGameData::Record().Secret().IsUnlockedSecret(SECRETID::ID_CHEATCODE_HEALTH))
        defenceFlag |= CHARACTERTYPES::DEFENCERSTATUSFLAG_CHEATCODE_HEALTH;

    return defenceFlag;
};


void CPlayerCharacter::Initialize(PARAMETER* pParameter)
{
    ASSERT(pParameter);

    CCharacter::Initialize(&pParameter->m_chrparameter);

    std::memcpy(&m_feature, &pParameter->m_feature, sizeof(m_feature));

	m_pStateMachine = pParameter->m_pStateMachine;
	ASSERT(m_pStateMachine);

    SetDefaultFlags();
    
    m_attribute = PLAYERTYPES::ATTRIBUTE_NONE;
    SetEnableBodyHit(false);

    CCircleShadowModule* pModule = static_cast<CCircleShadowModule*>(GetModule(MODULETYPE::CIRCLE_SHADOW));
    if (pModule)
        pModule->SetEnable(false);
    
    m_bActive = false;
    ChangeStatus(PLAYERTYPES::STATUS_IDLE);
};


void CPlayerCharacter::OnAttach(CPlayerCharacter* pBeforeCharacter, bool bChangeEffectEnable)
{
    ASSERT(pBeforeCharacter);

    pBeforeCharacter->GetPosition(&m_vPosition);
	SetDirection(pBeforeCharacter->GetDirection());

    CToGimmickMessageModule* pToGimmickMod = static_cast<CToGimmickMessageModule*>(GetModule(MODULETYPE::TO_GIMMICK_MSG));
    if (pToGimmickMod)
    {
        const COLLISIONGROUNDINFO* pGroundInfo = pBeforeCharacter->GetCollisionGround();
        ASSERT(pGroundInfo);

        if (pGroundInfo->m_bHit && (pGroundInfo->m_hittype == MAPTYPES::HITTYPE_GIMMICK))
            pToGimmickMod->SetPrevGimmickObjName(pGroundInfo->m_gimmickinfo.m_szGimmickObjName);
        else
            pToGimmickMod->SetPrevGimmickObjName("");
    };

    PLAYERTYPES::ATTRIBUTETIME attributeTime = {};
    pBeforeCharacter->GetAttributeTime(&attributeTime);
    SetAttributeTime(&attributeTime);

    SetEnableBodyHit(true);

    CPlayerAttributeControlModule* pConfusionCtrlMod = static_cast<CPlayerAttributeControlModule*>(GetModule(MODULETYPE::PLAYERATTRCTRL_CONFUSION));
    if (pConfusionCtrlMod)
        pConfusionCtrlMod->Disable();

    SetEffectEnable(true);

    if (bChangeEffectEnable)
        CEffectManager::PlayTrace(EFFECTID::ID_BARRIER_START, new CPlayerTracer(this), &Math::VECTOR3_ZERO);

    CBandanaModule* pBandanaMod = static_cast<CBandanaModule*>(GetModule(MODULETYPE::BANDANA));
    if (pBandanaMod)
    {
        UpdateModel();

        RwV3d vPosition = *m_pModel->GetBonePositionFromID(10);
        pBandanaMod->Reset(&vPosition);
    };

    CCircleShadowModule* pCircleShadowMod = static_cast<CCircleShadowModule*>(GetModule(MODULETYPE::CIRCLE_SHADOW));
    if (pCircleShadowMod)
        pCircleShadowMod->SetEnable(true);

    CPlayerChangeVoiceModule* pPlayerChngVoiceMod = static_cast<CPlayerChangeVoiceModule*>(GetModule(MODULETYPE::PLAYER_CHNG_VOICE));
    if (pPlayerChngVoiceMod)
        pPlayerChngVoiceMod->Start();

    m_nPlayerNo = GetPlayerIndex();
    m_strideTime = 0.0f;
    m_bActive = true;
};


void CPlayerCharacter::OnDetach(CPlayerCharacter* pAfterCharacter)
{
    SetEnableBodyHit(false);

    if (pAfterCharacter)
    {
        pAfterCharacter->SetPosition(&m_vPosition);
        pAfterCharacter->SetDirection(m_fDirection);
    };

    SetEffectEnable(false);

    CCircleShadowModule* pCircleShadowMod = static_cast<CCircleShadowModule*>(GetModule(MODULETYPE::CIRCLE_SHADOW));
    if (pCircleShadowMod)
        pCircleShadowMod->SetEnable(false);

    CLocusModule* pLocusMod = static_cast<CLocusModule*>(GetModule(MODULETYPE::LOCUS));
    if (pLocusMod)
        pLocusMod->Reset();

    m_nPlayerIndex = -1;
    m_bActive = false;
};


void CPlayerCharacter::RotateDirection(float fDirection)
{
    float fRotateDirectionMax = CGameProperty::GetElapsedTime() * MATH_PI05;
    float fDirectionDiff = fDirection - m_fDirection;

    fDirectionDiff = Math::RadianCorrection(fDirectionDiff);
    ASSERT(std::fabs(fDirectionDiff) <= MATH_PI);
    
    fDirectionDiff = Clamp(fDirectionDiff, -fRotateDirectionMax, fRotateDirectionMax);

    SetDirection(m_fDirection + fDirectionDiff);
};


void CPlayerCharacter::Relocation(const RwV3d* pvPosition, float fDirection, bool bBlink)
{
    ASSERT(pvPosition);
    
    SetConfusionEnable(false, 0.0f);

    ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    ClearStatusParameter();
    SetPosition(pvPosition);
    SetDirection(fDirection);
    
    SetBlinkEnable((bBlink ? true : false), 3.0f);
    SetInvincibilityEnable(true, 3.0f);    
};


void CPlayerCharacter::GenerateItemEffect(ITEMID::VALUE idItem)
{
    RwV3d vOffset = Math::VECTOR3_ZERO;
    
    switch (idItem)
    {
    case ITEMID::ID_HEAL_SMALL:
        CEffectManager::PlayTrace(EFFECTID::ID_I_RECOVER_S, new CPlayerTracer(this), &vOffset);
        CMessageManager::Request(SEGROUPID::VALUE(35), m_idPlayer);
        break;
        
    case ITEMID::ID_HEAL_FULL:
        CEffectManager::PlayTrace(EFFECTID::ID_I_RECOVER_B, new CPlayerTracer(this), &vOffset);
        CMessageManager::Request(SEGROUPID::VALUE(36), m_idPlayer);
        break;
        
    case ITEMID::ID_MISSILE:
        CMessageManager::Request(SEGROUPID::VALUE(37), m_idPlayer);
        break;
        
    case ITEMID::ID_CRY_RED:
        SetAttackPowerupEnable(true, 15.0f);
        if (m_idPlayer >= PLAYERID::ID_HOMELANDER)
            ExpansionCombat::AddEnergy(m_nPlayerNo, 40.0f);
        m_pModuleMan->Include(CharacterItemEffectModule::CreateItemEffectModule(this, EFFECTID::ID_SETUP_ATTACK, 15.0f));
        CMessageManager::Request(SEGROUPID::VALUE(38), m_idPlayer);
        break;
        
    case ITEMID::ID_CRY_GREEN:
        SetDefencePowerupEnable(true, 15.0f);
        if (m_idPlayer >= PLAYERID::ID_HOMELANDER)
            ExpansionCombat::AddEnergy(m_nPlayerNo, 30.0f);
        m_pModuleMan->Include(CharacterItemEffectModule::CreateItemEffectModule(this, EFFECTID::ID_SETUP_DEFENCE, 15.0f));        
        CMessageManager::Request(SEGROUPID::VALUE(39), m_idPlayer);
        break;
        
    case ITEMID::ID_CRY_WHITE:
        SetKnifePowerupEnable(true, 15.0f);
        if (m_idPlayer >= PLAYERID::ID_HOMELANDER)
            ExpansionCombat::AddEnergy(m_nPlayerNo, 30.0f);
        m_pModuleMan->Include(CharacterItemEffectModule::CreateItemEffectModule(this, EFFECTID::ID_SETUP_KNIFE, 15.0f));
        CMessageManager::Request(SEGROUPID::VALUE(40), m_idPlayer);
        break;
        
    case ITEMID::ID_CRY_ORANGE:
        SetChargePowerupEnable(true, 15.0f);
        if (m_idPlayer >= PLAYERID::ID_HOMELANDER)
            ExpansionCombat::AddEnergy(m_nPlayerNo, ExpansionCombat::ENERGY_MAX);
        m_pModuleMan->Include(CharacterItemEffectModule::CreateItemEffectModule(this, EFFECTID::ID_SETUP_CHARGE, 15.0f));
        CMessageManager::Request(SEGROUPID::VALUE(41), m_idPlayer);
        break;
        
    case ITEMID::ID_ANTIQUE:
        CMessageManager::Request(SEGROUPID::VALUE(42), m_idPlayer);
        break;
        
    case ITEMID::ID_INVINCIBLE:
        SetInvincibilityEnable(true, 15.0f);
        m_pModuleMan->Include(CharacterItemEffectModule::CreateItemEffectModule(this, EFFECTID::ID_SETUP_METUKEI, 15.0f));
        CMessageManager::Request(SEGROUPID::VALUE(43), m_idPlayer);
        break;
        
    case ITEMID::ID_COMEBACK:
        SetBlinkEnable(true, 3.0f);
        SetInvincibilityEnable(true, 3.0f);
#ifdef _DEBUG        
        CMessageManager::Request(SEGROUPID::VALUE(44), m_idPlayer);
#endif /* _DEBUG */        
        break;

    default:
        break;
    };
};


void CPlayerCharacter::SetPlayerNo(int32 nPlayerNo)
{
    ASSERT(nPlayerNo >= 0);
    ASSERT(nPlayerNo < GAMETYPES::PLAYERS_MAX);

    m_nPlayerNo = nPlayerNo;
};


void CPlayerCharacter::SetPadID(int32 nPadID)
{
    m_nPadID = nPadID;
};


void CPlayerCharacter::SetBlinkEnable(bool bEnable, float fDuration)
{
    CBlinkCharacterModule* pBlinkCtrlMod = static_cast<CBlinkCharacterModule*>(GetModule(MODULETYPE::BLINK_CHARACTER));
    if (pBlinkCtrlMod)
    {
        if (bEnable)
            pBlinkCtrlMod->Start(fDuration);
        else
            pBlinkCtrlMod->End();
    };
};


void CPlayerCharacter::SetInvincibilityEnable(bool bEnable, float fDuration)
{
    CPlayerAttributeControlModule* pInvinCtrlMod = static_cast<CPlayerAttributeControlModule*>(GetModule(MODULETYPE::PLAYERATTRCTRL_INVINCIBILITY));
    if (pInvinCtrlMod)
    {
        if (bEnable)
            pInvinCtrlMod->Enable(fDuration);
        else
            pInvinCtrlMod->Disable();
    };
};


void CPlayerCharacter::SetAttackPowerupEnable(bool bEnable, float fDuration)
{
    CPlayerAttributeControlModule* pAttackCtrlMod = static_cast<CPlayerAttributeControlModule*>(GetModule(MODULETYPE::PLAYERATTRCTRL_ATTACK_POWER_UP));
    if (pAttackCtrlMod)
    {
        if (bEnable)
            pAttackCtrlMod->Enable(fDuration);
        else
            pAttackCtrlMod->Disable();
    };
};


void CPlayerCharacter::SetDefencePowerupEnable(bool bEnable, float fDuration)
{
    CPlayerAttributeControlModule* pDefenceCtrlMod = static_cast<CPlayerAttributeControlModule*>(GetModule(MODULETYPE::PLAYERATTRCTRL_DEFENCE_POWER_UP));
    if (pDefenceCtrlMod)
    {
        if (bEnable)
            pDefenceCtrlMod->Enable(fDuration);
        else
            pDefenceCtrlMod->Disable();
    };
};


void CPlayerCharacter::SetChargePowerupEnable(bool bEnable, float fDuration)
{
    CPlayerAttributeControlModule* pChargeCtrlMod = static_cast<CPlayerAttributeControlModule*>(GetModule(MODULETYPE::PLAYERATTRCTRL_CHANGE_TIME_CUT));
    if (pChargeCtrlMod)
    {
        if (bEnable)
            pChargeCtrlMod->Enable(fDuration);
        else
            pChargeCtrlMod->Disable();
    };
};


void CPlayerCharacter::SetKnifePowerupEnable(bool bEnable, float fDuration)
{
    CPlayerAttributeControlModule* pKnifeCtrlMod = static_cast<CPlayerAttributeControlModule*>(GetModule(MODULETYPE::PLAYERATTRCTRL_INNUMERABLE_KNIFE));
    if (pKnifeCtrlMod)
    {
        if (bEnable)
            pKnifeCtrlMod->Enable(fDuration);
        else
            pKnifeCtrlMod->Disable();
    };
};


void CPlayerCharacter::SetConfusionEnable(bool bEnable, float fDuration)
{
    CPlayerAttributeControlModule* pConfusionCtrlMod = static_cast<CPlayerAttributeControlModule*>(GetModule(MODULETYPE::PLAYERATTRCTRL_CONFUSION));
    if (pConfusionCtrlMod)
    {
        if (bEnable)
            pConfusionCtrlMod->Enable(fDuration);
        else
            pConfusionCtrlMod->Disable();            
    };
};


void CPlayerCharacter::SetAmbientLightEnable(bool bEnable)
{
    CAmbientLightModule* pAmbientLightMod = static_cast<CAmbientLightModule*>(GetModule(MODULETYPE::AMBIENT_LIGHT));
    if (pAmbientLightMod)
        pAmbientLightMod->SetEnable(bEnable);
};


void CPlayerCharacter::SetEffectEnable(bool bEnable)
{
    CRippleEffectModule* pRippleEffMod = static_cast<CRippleEffectModule*>(GetModule(MODULETYPE::RIPPLE));
    if (pRippleEffMod)
        pRippleEffMod->SetEnable(bEnable);

    MODULETYPE::VALUE aItemEffModule[4] =
    {
        MODULETYPE::ITEM_EFFECT_ATTACK,
        MODULETYPE::ITEM_EFFECT_CHARGE,
        MODULETYPE::ITEM_EFFECT_DEFENCE,
        MODULETYPE::ITEM_EFFECT_DART,
    };

    for (int32 i = 0; i < COUNT_OF(aItemEffModule); ++i)
        CharacterItemEffectModule::SetItemEffectModuleEnable(this, aItemEffModule[i], bEnable);
};


void CPlayerCharacter::SetLastGroundingStatus(PLAYERTYPES::STATUS status)
{
    m_lastGrondingStatus = status;
};


PLAYERTYPES::STATUS CPlayerCharacter::GetLastGroundingStatus(void) const
{
    return m_lastGrondingStatus;
};


PLAYERTYPES::STATUS CPlayerCharacter::ChangeStatus(PLAYERTYPES::STATUS status)
{
    status = RequestStatusMorphing(status);
    m_pStateMachine->ChangeStatus(status);
    
    return m_pStateMachine->CurrentStatus();
};


void CPlayerCharacter::ChangeKnockStatus(void)
{
    ChangeStatus(m_attackparameter.m_direction == CHARACTERTYPES::ATTACKDIRECTIONTYPE_FRONT ? PLAYERTYPES::STATUS_KNOCK_FRONT :
                                                                                              PLAYERTYPES::STATUS_KNOCK_BACK);
};


void CPlayerCharacter::ChangeFlyawayStatus(void)
{
    ChangeStatus(m_attackparameter.m_direction == CHARACTERTYPES::ATTACKDIRECTIONTYPE_FRONT ? PLAYERTYPES::STATUS_FLYAWAY_FRONT :
                                                                                              PLAYERTYPES::STATUS_FLYAWAY_BACK);
};


void CPlayerCharacter::ChangeThrowStatus(CCharacterAttackCalculator& calculator)
{
    CGameObject* pAttacker = calculator.GetAttacker();
    ASSERT(pAttacker);
    ASSERT(pAttacker->GetType() == GAMEOBJECTTYPE::CHARACTER);

    CCharacter* pAttackerChr = static_cast<CCharacter*>(pAttacker);

    float fDiff = m_fDirection - pAttackerChr->GetDirection();

    if ((fDiff <= -MATH_PI05) || (fDiff >= MATH_PI05))
        calculator.SetCatchResult(CHitCatchData::RESULT_THROWFRONT);
    else
        calculator.SetCatchResult(CHitCatchData::RESULT_THROWBACK);

    std::strcpy(m_liftinfo.m_szLiftObjectName, pAttackerChr->GetName());
};


void CPlayerCharacter::ApplyStatusEffect(void)
{
    switch (GetStatus())
    {
    case PLAYERTYPES::STATUS_FREEZE:
        m_pModuleMan->Include(CharacterEffectModule::CreateFreezeEffectModule(this));
        break;

    case PLAYERTYPES::STATUS_DINDLE:
        m_pModuleMan->Include(CharacterEffectModule::CreateDindleEffectModule(this));
        break;

    case PLAYERTYPES::STATUS_BIND:
        m_pModuleMan->Include(CharacterEffectModule::CreateBindEffectModule(this));
        break;

    case PLAYERTYPES::STATUS_SLEEP:
        m_pModuleMan->Include(CharacterEffectModule::CreateSleepEffectModule(this));
        break;

    case PLAYERTYPES::STATUS_STUN:
        m_pModuleMan->Include(CharacterEffectModule::CreateStunEffectModule(this));
        break;

    default:
        ASSERT(false);
        break;
    };
};


void CPlayerCharacter::CheckPartyAttack(CCharacterAttackCalculator& calculator)
{
    if ((GetStatus() >= PLAYERTYPES::STATUS_STUN) &&
        (GetStatus() <= PLAYERTYPES::STATUS_SLEEP))
    {
        ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    }
    else if (GetStatus() == PLAYERTYPES::STATUS_BIND)
    {
        if (calculator.IsSliceAttack())
            ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };
};


void CPlayerCharacter::RequestAttackA(void)
{
    // Manipulator passes the trigger edge, never the held key.
    if (m_idPlayer>=PLAYERID::ID_HOMELANDER && GetStatus()==PLAYERTYPES::STATUS_ATTACK_A &&
        TestPlayerFlag(PLAYERTYPES::FLAG_REQUEST_ATTACK_A))
        m_thirdTap=true;
    if (!CheckPlayerFlag(PLAYERTYPES::FLAG_REQUEST_ATTACK_MASK))
        SetPlayerFlag(PLAYERTYPES::FLAG_REQUEST_ATTACK_A);
};


void CPlayerCharacter::RequestAttackB(void)
{
    m_thirdTap=false;
    if (!TestPlayerFlag(PLAYERTYPES::FLAG_REQUEST_ATTACK_C))
    {
        ClearPlayerFlag(PLAYERTYPES::FLAG_REQUEST_ATTACK_A |
                        PLAYERTYPES::FLAG_REQUEST_ATTACK_C);

        SetPlayerFlag(PLAYERTYPES::FLAG_REQUEST_ATTACK_B);
    };
};


void CPlayerCharacter::RequestAttackC(void)
{
    m_thirdTap=false;
    if (!TestPlayerFlag(PLAYERTYPES::FLAG_REQUEST_ATTACK_C))
    {
        ClearPlayerFlag(PLAYERTYPES::FLAG_REQUEST_ATTACK_A |
                        PLAYERTYPES::FLAG_REQUEST_ATTACK_B);

        SetPlayerFlag(PLAYERTYPES::FLAG_REQUEST_ATTACK_C);
    };
};


PLAYERTYPES::FLAG CPlayerCharacter::CheckAttackConnect(PLAYERTYPES::FLAG mask)
{
    PLAYERTYPES::FLAG result = PLAYERTYPES::FLAG_NONE;

    if (TestPlayerFlag(PLAYERTYPES::FLAG_ENABLE_ATTACK_CONNECT))
    {
        const bool bExpansion = (m_idPlayer >= PLAYERID::ID_HOMELANDER);
        const float end = GetMotionEndTime();
        // Missing chain markers are returned as the clip end by CCharacter.
        // Follow playback, including speed changes, instead of wall time for boss attacks.
        float connect = CombatTiming::ConnectAt(GetNextChainMotionConnectTime(), end, bExpansion);
        if (bExpansion && (GetStatus()==PLAYERTYPES::STATUS_ATTACK_A ||
                           GetStatus()==PLAYERTYPES::STATUS_ATTACK_AA))
            connect=CombatTiming::ComboConnect(connect,end);
        // Keep early taps buffered through the moving strike's active frames.
        if (bExpansion && (GetStatus() == PLAYERTYPES::STATUS_ATTACK_RUN ||
            (m_idPlayer == PLAYERID::ID_ELITE_GUARD &&
             (GetStatus() == PLAYERTYPES::STATUS_ATTACK_AA || GetStatus() == PLAYERTYPES::STATUS_ATTACK_AAC))))
            connect = CombatTiming::MovingConnect(connect, end);

        const float elapsed = bExpansion ? GetMotionTime() : m_pStateMachine->GetStatusDuration();
        if (elapsed >= connect)
        {
            if (!bExpansion)
                ClearPlayerFlag(PLAYERTYPES::FLAG_ENABLE_ATTACK_CONNECT);

            //
            //  Simplify input for mobile device by converting:
            //      A -> A
            //      B -> A
            //      C -> B
            //

            if (TestPlayerFlag(PLAYERTYPES::FLAG_REQUEST_ATTACK_C))
            {
                result = PLAYERTYPES::FLAG_REQUEST_ATTACK_C;
            }
            else if (TestPlayerFlag(PLAYERTYPES::FLAG_REQUEST_ATTACK_B))
            {
                if (m_bSimplifiedInput)
                    result = PLAYERTYPES::FLAG_REQUEST_ATTACK_C;
                else
                    result = PLAYERTYPES::FLAG_REQUEST_ATTACK_B;
            }
            else if (TestPlayerFlag(PLAYERTYPES::FLAG_REQUEST_ATTACK_A))
            {
                if (m_bSimplifiedInput)
                {
                    if (GetStatus() == PLAYERTYPES::STATUS_ATTACK_A)
                        result = PLAYERTYPES::FLAG_REQUEST_ATTACK_A;
                    else
                        result = PLAYERTYPES::FLAG_REQUEST_ATTACK_B;
                }
                else
                {
                    result = PLAYERTYPES::FLAG_REQUEST_ATTACK_A;
                };
            };

            result &= mask;

            // Expansion characters keep the combo window open until a valid follow-up is pressed
            // (preventing dropped combos when pressing F/D naturally in the second half of a strike).
            if (bExpansion)
            {
                // A locked branch must not consume the next valid input.
                if (result == PLAYERTYPES::FLAG_NONE)
                    ClearPlayerFlag(PLAYERTYPES::FLAG_REQUEST_ATTACK_MASK);
                else
                    ClearPlayerFlag(PLAYERTYPES::FLAG_ENABLE_ATTACK_CONNECT);
            }
        };
    };

    return result;
};


bool CPlayerCharacter::CheckChargeTime(float fTime, PLAYERTYPES::CHARGEPHASE* chargephase)
{
    bool bResult = false;
    m_chargephase = PLAYERTYPES::CHARGEPHASE_ZERO;

    if (m_idPlayer >= PLAYERID::ID_HOMELANDER)
    {
        // Expansion energy charging: accumulate energy while holding D, synchronize with
        // real combat energy thresholds (30 / 65 / 100) and progressive tier unlocks.
        const float dt = CGameProperty::GetElapsedTime();
        const float fRate = TestAttribute(PLAYERTYPES::ATTRIBUTE_CHARGE_TIME_CUT) ? 120.0f : 38.0f;
        ExpansionCombat::AddEnergy(m_nPlayerNo, dt * fRate);

        const int32 nMaxLv   = ExpansionCombat::GetUnlockedMaxEnergyLevel(m_nPlayerNo);
        const int32 nAvailLv = ExpansionCombat::GetAvailableEnergyLevel(m_nPlayerNo);
        const bool bCut      = TestAttribute(PLAYERTYPES::ATTRIBUTE_CHARGE_TIME_CUT);

        if ((nMaxLv >= 3) && (nAvailLv >= 3) && (bCut || (fTime >= 1.35f)))
        {
            m_chargephase = PLAYERTYPES::CHARGEPHASE_3RD;
            bResult = true;
        }
        else if ((nMaxLv >= 2) && (nAvailLv >= 2) && (bCut || (fTime >= 0.90f)))
        {
            m_chargephase = PLAYERTYPES::CHARGEPHASE_2ND;
            bResult = (nMaxLv < 3);
        }
        else if ((nMaxLv >= 1) && (nAvailLv >= 1) && (bCut || (fTime >= 0.45f)))
        {
            m_chargephase = PLAYERTYPES::CHARGEPHASE_1ST;
            bResult = (nMaxLv < 2);
        };

        ASSERT(chargephase);
        *chargephase = m_chargephase;
        return bResult;
    };

    int32 chargeLevel = Training::Active()?2:CGameData::Record().Secret().GetChargeLevel();

    if (((fTime >= 3.0f) || TestAttribute(PLAYERTYPES::ATTRIBUTE_CHARGE_TIME_CUT)) && (chargeLevel >= 2))
    {
        m_chargephase = PLAYERTYPES::CHARGEPHASE_3RD;
        bResult = true;
    }
    else if (((fTime >= 2.0f) || TestAttribute(PLAYERTYPES::ATTRIBUTE_CHARGE_TIME_CUT)) && (chargeLevel >= 1))
    {
        m_chargephase = PLAYERTYPES::CHARGEPHASE_2ND;
		bResult = (chargeLevel < 2);
    }
    else if ((fTime >= 1.0f) || TestAttribute(PLAYERTYPES::ATTRIBUTE_CHARGE_TIME_CUT))
    {
        m_chargephase = PLAYERTYPES::CHARGEPHASE_1ST;
		bResult = (chargeLevel < 1);
    };

    ASSERT(chargephase);
    *chargephase = m_chargephase;
    
    return bResult;
};


void CPlayerCharacter::ClearCharge(void)
{
    m_chargephase = PLAYERTYPES::CHARGEPHASE_ZERO;
};


void CPlayerCharacter::ClearStatusParameter(void)
{
    SetDefaultFlags();
    m_vVelocity     = Math::VECTOR3_ZERO;
    m_vAcceleration = Math::VECTOR3_ZERO;
    m_nNumWallJump  = 0;
};


void CPlayerCharacter::SetDefaultFlags(void)
{
    m_pflag = PLAYERTYPES::FLAG_NONE;

    CHARACTERTYPES::FLAG cflag = CHARACTERTYPES::FLAG_FIXED_DIRECTION
                               | CHARACTERTYPES::FLAG_FIXED_MODEL_ROTATION
                               | CHARACTERTYPES::FLAG_CLAMP_VELOCITY_XZ
                               | CHARACTERTYPES::FLAG_CANCEL_GRAVITY;
    ClearCharacterFlag(cflag);
};


void CPlayerCharacter::ReplayMotion(void)
{
    SetMotionTime(0.0f);
    PlayMotion();
};


void CPlayerCharacter::SetAerialMotionTime(float fMaxSpeed)
{
    float fSpeedRatio = (m_vVelocity.y / fMaxSpeed);
    fSpeedRatio = Clamp(fSpeedRatio, -1.0f, 1.0f);

    float fMotionEndT = GetMotionEndTime();
    float fMotionT = fMotionEndT * (fSpeedRatio * -0.5f + 0.5f);

    SetMotionTime(fMotionT);
};


void CPlayerCharacter::SetAttributeTime(PLAYERTYPES::ATTRIBUTETIME* pAttributeTime)
{
    ASSERT(pAttributeTime);

    /* set attack remain time */
    CPlayerAttributeControlModule* pCtrlAttackMod = static_cast<CPlayerAttributeControlModule*>(GetModule(MODULETYPE::PLAYERATTRCTRL_ATTACK_POWER_UP));
    if (pCtrlAttackMod)
        pCtrlAttackMod->SetRemainTime(pAttributeTime->m_fAttackPowerup);

    if (pAttributeTime->m_fAttackPowerup > 0.0f)
    {
        m_pModuleMan->Include(CharacterItemEffectModule::CreateItemEffectModule(this,
                                                                                EFFECTID::ID_SETUP_ATTACK,
                                                                                pAttributeTime->m_fAttackPowerup));
    };

    /* set defence remain time */
    CPlayerAttributeControlModule* pCtrlDefenceMod = static_cast<CPlayerAttributeControlModule*>(GetModule(MODULETYPE::PLAYERATTRCTRL_DEFENCE_POWER_UP));
    if (pCtrlDefenceMod)
        pCtrlDefenceMod->SetRemainTime(pAttributeTime->m_fDefencePowerup);

    if (pAttributeTime->m_fDefencePowerup > 0.0f)
    {
        m_pModuleMan->Include(CharacterItemEffectModule::CreateItemEffectModule(this,
                                                                                EFFECTID::ID_SETUP_DEFENCE,
                                                                                pAttributeTime->m_fDefencePowerup));
    };

    /* set charge remain time */
    CPlayerAttributeControlModule* pCtrlChargeMod = static_cast<CPlayerAttributeControlModule*>(GetModule(MODULETYPE::PLAYERATTRCTRL_CHANGE_TIME_CUT));
    if (pCtrlChargeMod)
        pCtrlChargeMod->SetRemainTime(pAttributeTime->m_fChargePowerup);

    if (pAttributeTime->m_fChargePowerup > 0.0f)
    {
        m_pModuleMan->Include(CharacterItemEffectModule::CreateItemEffectModule(this,
                                                                                EFFECTID::ID_SETUP_CHARGE,
                                                                                pAttributeTime->m_fChargePowerup));
    };

    /* set invincibility remain time */
    CPlayerAttributeControlModule* pCtrlInvinMod = static_cast<CPlayerAttributeControlModule*>(GetModule(MODULETYPE::PLAYERATTRCTRL_INVINCIBILITY));
    if (pCtrlInvinMod)
        pCtrlInvinMod->SetRemainTime(pAttributeTime->m_fInvincibility);

    if ((pAttributeTime->m_fInvincibility > 0.0f) && pAttributeTime->m_bItemEffectExists)
    {
        m_pModuleMan->Include(CharacterItemEffectModule::CreateItemEffectModule(this,
                                                                                EFFECTID::ID_SETUP_METUKEI,
                                                                                pAttributeTime->m_fInvincibility));
    };

    /* set infinite knife remain time */
    CPlayerAttributeControlModule* pCtrlKnifeMod = static_cast<CPlayerAttributeControlModule*>(GetModule(MODULETYPE::PLAYERATTRCTRL_INNUMERABLE_KNIFE));
    if (pCtrlKnifeMod)
        pCtrlKnifeMod->SetRemainTime(pAttributeTime->m_fKnifePowerup);

    if (pAttributeTime->m_fKnifePowerup > 0.0f)
    {
        m_pModuleMan->Include(CharacterItemEffectModule::CreateItemEffectModule(this,
                                                                                EFFECTID::ID_SETUP_KNIFE,
                                                                                pAttributeTime->m_fKnifePowerup));
    };

    /* set blink remain time */
    CBlinkCharacterModule* pCtrlBlinkMod = static_cast<CBlinkCharacterModule*>(GetModule(MODULETYPE::BLINK_CHARACTER));
    if (pCtrlAttackMod)
        pCtrlBlinkMod->SetRemainTime(pAttributeTime->m_fBlink);
};


void CPlayerCharacter::GetAttributeTime(PLAYERTYPES::ATTRIBUTETIME* pAttributeTime)
{
    ASSERT(pAttributeTime);

    /* get attack power up remain time */
    CPlayerAttributeControlModule* pCtrlAttackMod = static_cast<CPlayerAttributeControlModule*>(GetModule(MODULETYPE::PLAYERATTRCTRL_ATTACK_POWER_UP));
    if (pCtrlAttackMod)
        pAttributeTime->m_fAttackPowerup = pCtrlAttackMod->GetRemainTime();

    /* get defence power up remain time */
    CPlayerAttributeControlModule* pCtrlDefenceMod = static_cast<CPlayerAttributeControlModule*>(GetModule(MODULETYPE::PLAYERATTRCTRL_DEFENCE_POWER_UP));
    if (pCtrlDefenceMod)
        pAttributeTime->m_fDefencePowerup = pCtrlDefenceMod->GetRemainTime();

    /* get charge time cut power up remain time */
    CPlayerAttributeControlModule* pCtrlChargeMod = static_cast<CPlayerAttributeControlModule*>(GetModule(MODULETYPE::PLAYERATTRCTRL_CHANGE_TIME_CUT));
    if (pCtrlChargeMod)
        pAttributeTime->m_fChargePowerup = pCtrlChargeMod->GetRemainTime();

    /* get invincibility remain time */
    CPlayerAttributeControlModule* pCtrlInvinMod = static_cast<CPlayerAttributeControlModule*>(GetModule(MODULETYPE::PLAYERATTRCTRL_INVINCIBILITY));
    if (pCtrlInvinMod)
        pAttributeTime->m_fInvincibility = pCtrlInvinMod->GetRemainTime();

    if (IsModuleIncluded(MODULETYPE::ITEM_EFFECT_INVINCIBLE))
    {
        pAttributeTime->m_bItemEffectExists = true;
        CharacterItemEffectModule::SetItemEffectModuleEnable(this, MODULETYPE::ITEM_EFFECT_INVINCIBLE, false);
    }
    else
    {
        pAttributeTime->m_bItemEffectExists = false;
    };

    /* get infinite knife power up remain time */
    CPlayerAttributeControlModule* pCtrlKnifeMod = static_cast<CPlayerAttributeControlModule*>(GetModule(MODULETYPE::PLAYERATTRCTRL_INNUMERABLE_KNIFE));
    if (pCtrlKnifeMod)
        pAttributeTime->m_fKnifePowerup = pCtrlKnifeMod->GetRemainTime();

    /* get blink remain time */
    CBlinkCharacterModule* pCtrlBlinkMod = static_cast<CBlinkCharacterModule*>(GetModule(MODULETYPE::BLINK_CHARACTER));
	if (pCtrlBlinkMod)
		pAttributeTime->m_fBlink = pCtrlBlinkMod->GetRemainTime();
};


PLAYERTYPES::STATUS CPlayerCharacter::GetStatus(void) const
{
    ASSERT(m_pStateMachine);
    return m_pStateMachine->CurrentStatus();
};


PLAYERTYPES::STATUS CPlayerCharacter::GetStatusPrev(void) const
{
    ASSERT(m_pStateMachine);
    return m_pStateMachine->PrevStatus();
};


float CPlayerCharacter::GetStatusDuration(void) const
{
    ASSERT(m_pStateMachine);
    return m_pStateMachine->GetStatusDuration();
};


PLAYERID::VALUE CPlayerCharacter::GetID(void) const
{
    return m_idPlayer;
};


int32 CPlayerCharacter::GetPadID(void) const
{
    return m_nPadID;
};


int32 CPlayerCharacter::GetPlayerNo(void) const
{
    return m_nPlayerNo;
};


void CPlayerCharacter::GetReplacePosition(RwV3d* pvPosition) const
{
    ASSERT(pvPosition);

    *pvPosition = m_vReplacepoint;
};


void CPlayerCharacter::SetReplacePosition(RwV3d* pvPosition)
{
    ASSERT(pvPosition);

    m_vReplacepoint = *pvPosition;
};


bool CPlayerCharacter::IsEnableCharacterChanging(void) const
{
    if (TestAttribute(PLAYERTYPES::ATTRIBUTE_CONFUSION))
        return false;

    if (GetStatus() != PLAYERTYPES::STATUS_IDLE)
        return false;

    return true;
};


bool CPlayerCharacter::IsEnableJump2nd(void) const
{
    return TestPlayerFlag(PLAYERTYPES::FLAG_JUMP_2ND);
};


bool CPlayerCharacter::IsEnableJumpWall(void) const
{
    if (m_collisionWallInfo.m_bJumpWallHit)
    {
        if ((m_collisionWallInfo.m_attribute == MAPTYPES::ATTRIBUTE_JUMP) ||
            (m_collisionWallInfo.m_attribute == MAPTYPES::ATTRIBUTE_MISSJUMP))
            return true;
    };

    return false;
};


bool CPlayerCharacter::IsEnableAttackJump(void) const
{
    return TestPlayerFlag(PLAYERTYPES::FLAG_AERIAL_STATUS);
};


bool CPlayerCharacter::IsEnableAttackKnife(void) const
{
    if (m_idPlayer >= PLAYERID::ID_HOMELANDER)
    {
        // Expansion characters strictly respect real limited ammunition on R (never unlimited).
        if (CGameProperty::Player(m_nPlayerNo)->GetShurikenNum() <= 0)
            return false;

        return !TestPlayerFlag(PLAYERTYPES::FLAG_DISABLE_THROW_KNIFE);
    };

    if (CGameData::Record().Secret().IsUnlockedSecret(SECRETID::ID_CHEATCODE_SHURIKEN))
        return true;

    if (TestAttribute(PLAYERTYPES::ATTRIBUTE_INNUMERABLE_KNIFE))
        return true;

    if (CGameProperty::Player(m_nPlayerNo)->GetShurikenNum() <= 0)
        return false;

    return !TestPlayerFlag(PLAYERTYPES::FLAG_DISABLE_THROW_KNIFE);
};


bool CPlayerCharacter::IsEnableAttackKnifeJump(void) const
{
    ASSERT(m_pStateMachine);
    
    if (!Training::Active() && CGameData::Record().Secret().GetAerialLevel() < 1)
        return false;

    if (!IsEnableAttackKnife())
        return false;

    if (!TestPlayerFlag(PLAYERTYPES::FLAG_AERIAL_STATUS))
        return false;

    return  (GetStatus() != PLAYERTYPES::STATUS_ATTACK_KNIFE_JUMP) ||
            (m_pStateMachine->GetStatusDuration() >= 0.15f);
};


bool CPlayerCharacter::IsThrowable(void) const
{
    switch (GetStatus())
    {
    case PLAYERTYPES::STATUS_IDLE:
    case PLAYERTYPES::STATUS_WALK:
    case PLAYERTYPES::STATUS_RUN:
    case PLAYERTYPES::STATUS_GUARD_READY:
    case PLAYERTYPES::STATUS_GUARD:
    case PLAYERTYPES::STATUS_GUARD_FINISH:
    case PLAYERTYPES::STATUS_ATTACK_A:
    case PLAYERTYPES::STATUS_ATTACK_AA:
    case PLAYERTYPES::STATUS_ATTACK_AAB:
    case PLAYERTYPES::STATUS_ATTACK_AAC:
    case PLAYERTYPES::STATUS_ATTACK_AABB:
    case PLAYERTYPES::STATUS_ATTACK_AABC:
    case PLAYERTYPES::STATUS_ATTACK_AABBB:
    case PLAYERTYPES::STATUS_ATTACK_AABBC:
    case PLAYERTYPES::STATUS_ATTACK_B:
    case PLAYERTYPES::STATUS_ATTACK_B_CHARGE:
    case PLAYERTYPES::STATUS_ATTACK_RUN:
    case PLAYERTYPES::STATUS_ATTACK_JUMP:
    case PLAYERTYPES::STATUS_ATTACK_KNIFE:
    case PLAYERTYPES::STATUS_KNOCK_FRONT:
    case PLAYERTYPES::STATUS_KNOCK_BACK:
    case PLAYERTYPES::STATUS_DINDLE:
    case PLAYERTYPES::STATUS_STUN:
    case PLAYERTYPES::STATUS_SLEEP:
    case PLAYERTYPES::STATUS_PUSH:
        return true;

    default:
        return false;
    };
};


const PLAYERTYPES::FEATURE& CPlayerCharacter::Feature(void) const
{
    return m_feature;
};


CHARACTERTYPES::ATTACKPARAMETER& CPlayerCharacter::AttackParameter(void)
{
    return m_attackparameter;
};


PLAYERTYPES::CHARGEPHASE CPlayerCharacter::GetChargePhase(void) const
{
    return m_chargephase;
};


bool CPlayerCharacter::IsEnableChangeStatus(PLAYERTYPES::STATUS status) const
{
    ASSERT(m_pStateMachine);
    return m_pStateMachine->IsEnableChangeStatus(status);
};


bool CPlayerCharacter::IsActive(void) const
{
    return m_bActive;
};