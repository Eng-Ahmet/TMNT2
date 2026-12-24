#include "Game/Component/GameMain/Training.hpp"
#include "System/Common/TrainingQA.hpp"
#include "Game/Component/Player/PlayerCharacter.hpp"
#include "HitAttackManager.hpp"
#include "HitAttackData.hpp"
#include "HitCatchData.hpp"
#include "Intersection.hpp"
#ifdef _DEBUG
#include "HitDebug.hpp"
#endif /* _DEBUG */

#include "Game/System/GameObject/GameObject.hpp"
#include "Game/System/GameObject/GameObjectType.hpp"
#include "Game/System/GameObject/GameObjectManager.hpp"
#include "Game/System/Character/Character.hpp"
#include "Game/System/Misc/DebugShape.hpp"
#include "Game/Component/Enemy/CharacterCompositor.hpp"
#include "Game/Component/Enemy/EnemyCharacter.hpp"
#include "Game/Component/Effect/Magic.hpp"
#include "Game/Component/Shot/Shot.hpp"


#ifdef _DEBUG
#define DATA_POOL_SIZE (128)
#else /* _DEBUG */
#define DATA_POOL_SIZE (128)
#endif /* _DEBUG */


class CHitRecordContainer;


static CHitRecordContainer* s_pHitRecordContainer = nullptr;


static inline CHitRecordContainer& HitRecordContainer(void)
{
    ASSERT(s_pHitRecordContainer);
    return *s_pHitRecordContainer;
};


class CCatchDataRecord : public CListNode<CCatchDataRecord>
{
public:
    CCatchDataRecord(void);
    ~CCatchDataRecord(void);
    void Cleanup(void);
    void SetNewAllocated(bool bSet);
    bool IsNewAllocated(void) const;
    void SetRecord(const CHitCatchData* pHitCatchData);
    bool Equal(const CHitCatchData* pHitCatchData) const;
    
private:
    bool m_bIsNewAllocated;
    uint32 m_uObjHandle;
    int32 m_nCatchNo;
};


class CAttackDataRecord : public CListNode<CAttackDataRecord>
{
public:
    CAttackDataRecord(void);
    ~CAttackDataRecord(void);
    void Cleanup(void);
    void SetNewAllocated(bool bSet);
    bool IsNewAllocated(void) const;
    void SetAttackRecord(const CHitAttackData* pHitAttackData);
    void SetCatchRecord(CCatchDataRecord* pCatchDataRecord);
    bool Equal(const CHitAttackData* pHitAttackData) const;
    bool IsHit(const CHitCatchData* pHitCatchData) const;
    bool IsTroubleAttack(void) const;

private:
    bool m_bIsNewAllocated;
    uint32 m_uObjHandle;
    char m_szMotionName[16];
    int32 m_nAttackNo;
    bool m_bIsTroubleAttack;
    CList<CCatchDataRecord> m_listCatchDataRecord;
};


class CHitRecordContainer
{
public:
    CHitRecordContainer(void);
    ~CHitRecordContainer(void);
    void Cleanup(CList<CAttackDataRecord>* pList);
    void Period(void);
    void SetCurrentAttackData(const CHitAttackData* pHitAttackData);
    void SetHitRecord(const CHitCatchData* pHitCatchData);
    CCatchDataRecord* GetCatchRecord(void);
    CAttackDataRecord* GetAttackRecord(void);
    void RestoreAttackRecord(CAttackDataRecord* pAttackDataRecord);
    void RestoreCatchRecord(CCatchDataRecord* pCatchDataRecord);
    bool IsHit(const CHitCatchData* pHitCatchData);

private:
    CAttackDataRecord m_aAttackDataRecord[DATA_POOL_SIZE];
    CCatchDataRecord m_aCatchDataRecord[DATA_POOL_SIZE];
    CList<CAttackDataRecord> m_listAttackPool;
    CList<CCatchDataRecord> m_listCatchPool;
    CList<CAttackDataRecord>* m_pListOld;
    CList<CAttackDataRecord>* m_pListNew;
    CList<CAttackDataRecord> m_listPool;
    CList<CAttackDataRecord> m_listAlloc;
    CAttackDataRecord* m_pNowAttackRecord;
    CAttackDataRecord* m_pPrevAttackRecord;
};


class CHitAttackContainer
{
public:
    CHitAttackContainer(void);
    ~CHitAttackContainer(void);
    void Cleanup(void);
    void CleanupAttack(CList<CHitAttackData>* pList);
    void CleanupCatch(CList<CHitCatchData>* pList);
    void Period(void);
    void Dispatch(CHitAttackData* pAttack, CHitCatchData* pCatch);
    void RegistAttack(const CHitAttackData* pHitAttack);
    void RegistCatch(const CHitCatchData* pHitCatch);
    void SetPause(bool bPause);
    bool IsPaused(void) const;
    bool IsHitTarget(const CHitAttackData* pAttack, const CHitCatchData* pCatch) const;
    CHitCatchData* GetCatchData(void);
    void SetCatchData(CHitCatchData* pCatch);    
    CHitAttackData* GetAttackData(void);
    void SetAttackData(CHitAttackData* pAttack);

private:
    CHitAttackData m_aHitAttackData[DATA_POOL_SIZE];
    CHitCatchData m_aHitCatchData[DATA_POOL_SIZE];
    CList<CHitAttackData> m_listAttackPool;
    CList<CHitCatchData> m_listCatchPool;
    CList<CHitAttackData> m_listAttackAlloc;
    CList<CHitAttackData> m_listAttackShotAlloc;
    CList<CHitCatchData> m_listCatchAlloc;
    bool m_bPause;
};


CCatchDataRecord::CCatchDataRecord(void)
: m_bIsNewAllocated(true)
, m_uObjHandle(0)
, m_nCatchNo(0)
{
    Cleanup();
};


CCatchDataRecord::~CCatchDataRecord(void)
{
    Cleanup();
};


void CCatchDataRecord::Cleanup(void)
{
    m_uObjHandle = 0;
    m_nCatchNo = 0;
};


void CCatchDataRecord::SetNewAllocated(bool bSet)
{
    m_bIsNewAllocated = bSet;
};


bool CCatchDataRecord::IsNewAllocated(void) const
{
    return m_bIsNewAllocated;
};


void CCatchDataRecord::SetRecord(const CHitCatchData* pHitCatchData)
{
    m_nCatchNo = pHitCatchData->GetCatchNo();
    m_uObjHandle = pHitCatchData->GetObjectHandle();
};


bool CCatchDataRecord::Equal(const CHitCatchData* pHitCatchData) const
{
    return  (pHitCatchData->GetObjectHandle() == m_uObjHandle) &&
            (pHitCatchData->GetCatchNo() == m_nCatchNo);
};


//
// *********************************************************************************
//


CAttackDataRecord::CAttackDataRecord(void)
: m_bIsNewAllocated(true)
, m_uObjHandle(0)
, m_nAttackNo(0)
, m_bIsTroubleAttack(false)    
{
    m_szMotionName[0] = '\0';

    Cleanup();
};


CAttackDataRecord::~CAttackDataRecord(void)
{
    Cleanup();
};


void CAttackDataRecord::Cleanup(void)
{
    auto it = m_listCatchDataRecord.begin();
    auto itEnd = m_listCatchDataRecord.end();
    while (it != itEnd)
    {
        CCatchDataRecord* pCatchDataRecord = &(*it);
        it = m_listCatchDataRecord.erase(it);

        HitRecordContainer().RestoreCatchRecord(pCatchDataRecord);
    };

    m_uObjHandle = 0;
    m_nAttackNo = 0;
    m_bIsTroubleAttack = false;
    m_szMotionName[0] = '\0';
};


void CAttackDataRecord::SetNewAllocated(bool bSet)
{
    m_bIsNewAllocated = bSet;
};


bool CAttackDataRecord::IsNewAllocated(void) const
{
    return m_bIsNewAllocated;
};


void CAttackDataRecord::SetAttackRecord(const CHitAttackData* pHitAttackData)
{    
    m_uObjHandle = pHitAttackData->GetObjectHandle();
    m_nAttackNo = pHitAttackData->GetAttackNo();
    m_bIsTroubleAttack = pHitAttackData->IsTroubleAttack();
    std::strcpy(m_szMotionName, pHitAttackData->GetMotion());
};


void CAttackDataRecord::SetCatchRecord(CCatchDataRecord* pCatchDataRecord)
{
    m_listCatchDataRecord.push_back(pCatchDataRecord);
};


bool CAttackDataRecord::Equal(const CHitAttackData* pHitAttackData) const
{
    bool bIsSameObj = (pHitAttackData->GetObjectHandle() == m_uObjHandle);
    bool bIsSameAttack = (pHitAttackData->GetAttackNo() == m_nAttackNo);
    bool bIsSameMotion = (std::strcmp(pHitAttackData->GetMotion(), m_szMotionName) == 0);

    return (bIsSameObj && bIsSameAttack && bIsSameMotion);
};


bool CAttackDataRecord::IsHit(const CHitCatchData* pHitCatchData) const
{
    for (CCatchDataRecord& it : m_listCatchDataRecord)
    {
        if (it.Equal(pHitCatchData))
            return true;
    };

    return false;
};


bool CAttackDataRecord::IsTroubleAttack(void) const
{
    return m_bIsTroubleAttack;
};


//
// *********************************************************************************
//


CHitRecordContainer::CHitRecordContainer(void)
: m_pListOld(&m_listPool)
, m_pListNew(&m_listAlloc)
, m_pNowAttackRecord(nullptr)
, m_pPrevAttackRecord(nullptr)
{
    for (int32 i = 0; i < COUNT_OF(m_aAttackDataRecord); ++i)
    {
        m_aAttackDataRecord[i].SetNewAllocated(false);
        m_listAttackPool.push_back(&m_aAttackDataRecord[i]);
    };

    for (int32 i = 0; i < COUNT_OF(m_aCatchDataRecord); ++i)
    {
        m_aCatchDataRecord[i].SetNewAllocated(false);
        m_listCatchPool.push_back(&m_aCatchDataRecord[i]);
    };
};


CHitRecordContainer::~CHitRecordContainer(void)
{
    Cleanup(&m_listPool);
    Cleanup(&m_listAlloc);
};


void CHitRecordContainer::Cleanup(CList<CAttackDataRecord>* pList)
{
    ASSERT(pList);
    
    auto it = pList->begin();
    auto itEnd = pList->end();
    while (it != itEnd)
    {
        CAttackDataRecord* pAttack = &(*it);
        it = pList->erase(it);

        RestoreAttackRecord(pAttack);
    };
};


void CHitRecordContainer::Period(void)
{
    Cleanup(m_pListOld);

    if (m_pListOld == &m_listPool)
    {
        m_pListOld = m_pListNew;
        m_pListNew = &m_listPool;
    }
    else
    {
        m_pListOld = m_pListNew;
        m_pListNew = &m_listAlloc;
    };

    m_pNowAttackRecord = nullptr;
    m_pPrevAttackRecord = nullptr;
};


void CHitRecordContainer::SetCurrentAttackData(const CHitAttackData* pHitAttackData)
{
    if (m_pPrevAttackRecord && !m_pPrevAttackRecord->Equal(pHitAttackData))
    {
        m_pPrevAttackRecord->unlink();
        RestoreAttackRecord(m_pPrevAttackRecord);
        m_pPrevAttackRecord = nullptr;
    };

    if (!m_pPrevAttackRecord)
    {
        for (CAttackDataRecord& it : *m_pListOld)
        {
            if (it.Equal(pHitAttackData))
            {
                m_pPrevAttackRecord = &it;
                break;
            };
        };
    };

    if (!m_pNowAttackRecord || !m_pNowAttackRecord->Equal(pHitAttackData))
    {
        if (m_pPrevAttackRecord && m_pPrevAttackRecord->IsTroubleAttack())
        {
            m_pPrevAttackRecord->unlink();
            m_pNowAttackRecord = m_pPrevAttackRecord;
            m_pPrevAttackRecord = nullptr;
        }
        else
        {
            CAttackDataRecord* pAttackDataRecord = GetAttackRecord();
            m_pNowAttackRecord = pAttackDataRecord;
            m_pNowAttackRecord->SetAttackRecord(pHitAttackData);
        };

        m_pListNew->push_back(m_pNowAttackRecord);
    };
};


void CHitRecordContainer::SetHitRecord(const CHitCatchData* pHitCatchData)
{
    CCatchDataRecord* pCatchDataRecord = GetCatchRecord();
    pCatchDataRecord->SetRecord(pHitCatchData);

    m_pNowAttackRecord->SetCatchRecord(pCatchDataRecord);
};


CCatchDataRecord* CHitRecordContainer::GetCatchRecord(void)
{
    CCatchDataRecord* pRet = nullptr;

    if (!m_listCatchPool.empty())
    {
        CCatchDataRecord* pNode = m_listCatchPool.front();
        m_listCatchPool.erase(pNode);

        pRet = pNode;
    }
    else
    {
        pRet = new CCatchDataRecord;
    };

    return pRet;
};


CAttackDataRecord* CHitRecordContainer::GetAttackRecord(void)
{
    CAttackDataRecord* pRet = nullptr;

    if (!m_listAttackPool.empty())
    {
        CAttackDataRecord* pNode = m_listAttackPool.front();
        m_listAttackPool.erase(pNode);
        
        pRet = pNode;
    }
    else
    {
        pRet = new CAttackDataRecord;
    };
    
    return pRet;
};


void CHitRecordContainer::RestoreAttackRecord(CAttackDataRecord* pAttackDataRecord)
{
    ASSERT(pAttackDataRecord);
    
    if (pAttackDataRecord->IsNewAllocated())
    {
        delete pAttackDataRecord;
    }
    else
    {
        pAttackDataRecord->Cleanup();
        m_listAttackPool.push_back(pAttackDataRecord);
    };
};


void CHitRecordContainer::RestoreCatchRecord(CCatchDataRecord* pCatchDataRecord)
{
    ASSERT(pCatchDataRecord);
    
    if (pCatchDataRecord->IsNewAllocated())
    {
        delete pCatchDataRecord;
    }
    else
    {
        pCatchDataRecord->Cleanup();
        m_listCatchPool.push_back(pCatchDataRecord);
    };
};


bool CHitRecordContainer::IsHit(const CHitCatchData* pHitCatchData)
{
    ASSERT(m_pNowAttackRecord);

    if (m_pNowAttackRecord->IsHit(pHitCatchData))
        return true;

    SetHitRecord(pHitCatchData);

    if (m_pPrevAttackRecord && m_pPrevAttackRecord->IsHit(pHitCatchData))
        return true;

    return false;
};


//
// *********************************************************************************
//


CHitAttackContainer::CHitAttackContainer(void)
: m_bPause(false)
{
    for (int32 i = 0; i < COUNT_OF(m_aHitAttackData); ++i)
    {
        m_aHitAttackData[i].SetFlagAllocated(false);
        m_listAttackPool.push_back(&m_aHitAttackData[i]);
    };

    for (int32 i = 0; i < COUNT_OF(m_aHitCatchData); ++i)
    {
        m_aHitCatchData[i].SetFlagAllocated(false);
        m_listCatchPool.push_back(&m_aHitCatchData[i]);
    };
};


CHitAttackContainer::~CHitAttackContainer(void)
{
    Cleanup();
};


void CHitAttackContainer::Cleanup(void)
{
    CleanupCatch(&m_listCatchAlloc);
    CleanupAttack(&m_listAttackShotAlloc);
    CleanupAttack(&m_listAttackAlloc);
};


void CHitAttackContainer::CleanupAttack(CList<CHitAttackData>* pList)
{
    ASSERT(pList);
    
    auto it = pList->begin();
    auto itEnd = pList->end();
    while (it != itEnd)
    {
        CHitAttackData* pHitAttackData = &(*it);

        it = pList->erase(it);

        if (pHitAttackData->IsFlagAllocated())
        {
            delete pHitAttackData;
        }
        else
        {
            pHitAttackData->Cleanup();
            m_listAttackPool.push_back(pHitAttackData);
        };
    };
};


void CHitAttackContainer::CleanupCatch(CList<CHitCatchData>* pList)
{
    ASSERT(pList);

    auto it = pList->begin();
    auto itEnd = pList->end();
    while (it != itEnd)
    {
        CHitCatchData* pHitCatchData = &(*it);
        
        it = pList->erase(it);

        if (pHitCatchData->IsFlagAllocated())
        {
            delete pHitCatchData;
        }
        else
        {
            pHitCatchData->Cleanup();
            m_listCatchPool.push_back(pHitCatchData);
        };
    };
};


void CHitAttackContainer::Period(void)
{
    m_listAttackAlloc.merge(&m_listAttackShotAlloc);
    m_listAttackShotAlloc.clear();

    if (!m_bPause)
    {
        for (CHitAttackData& itAttack : m_listAttackAlloc)
        {
            if (!itAttack.GetObject() || !itAttack.IsFlagAlive())
                continue;

            HitRecordContainer().SetCurrentAttackData(&itAttack);

            for (CHitCatchData& itCatch : m_listCatchAlloc)
            {
                if (!itCatch.GetObject() || !itCatch.IsFlagAlive())
                    continue;

                if (!IsHitTarget(&itAttack, &itCatch))
                    continue;

                switch (itAttack.GetShape())
                {
                case CHitAttackData::SHAPE_SPHERE:
                    {
                        RwSphere sphereP = *itAttack.GetSphere();
                        RwSphere sphereQ = *itCatch.GetSphere();

                        bool bIntersection = Intersection::SphereAndSphere(&sphereP.center,
                                                                           sphereP.radius,
                                                                           &sphereQ.center,
                                                                           sphereQ.radius);
                        if (bIntersection)
                        {
                            if (!HitRecordContainer().IsHit(&itCatch))
                                Dispatch(&itAttack, &itCatch);
                        };
                    }
                    break;

                case CHitAttackData::SHAPE_LINE:
                    {
                        RwSphere sphere = *itCatch.GetSphere();
                        RwLine line = *itAttack.GetLine();
                        float fHitDist = 0.0f;

                        bool bIntersection = Intersection::LineAndSphere(&line, &sphere, &fHitDist);
                        if (bIntersection)
                        {
                            itAttack.SetHitDistance(fHitDist);
                            if (!HitRecordContainer().IsHit(&itCatch))
                                Dispatch(&itAttack, &itCatch);
                        };
                    }
                    break;

                default:
                    ASSERT(false);
                    break;
                };
            };
        };
    };

    Cleanup();
};


void CHitAttackContainer::Dispatch(CHitAttackData* pAttack, CHitCatchData* pCatch)
{
    ASSERT(pAttack);
    ASSERT(pCatch);

    CHitAttackData hitAttack;
    pAttack->CopyData(&hitAttack);

    CHitCatchData hitCatch;
    pCatch->CopyData(&hitCatch);
    
    hitAttack.SetCatch(&hitCatch);
    
    hitCatch.SetAttack(&hitAttack);
    hitCatch.SetFlagHitPosCalculated(false);

    if (TrainingQA::Sample().active && hitCatch.GetObject()->GetType()==GAMEOBJECTTYPE::CHARACTER &&
        static_cast<CCharacter*>(hitCatch.GetObject())->GetCharacterType()==CCharacter::TYPE_PLAYER &&
        static_cast<CPlayerCharacter*>(hitCatch.GetObject())->GetPlayerNo()==1)
        ++TrainingQA::Sample().contact;
    CGameObjectManager::SendMessage(hitCatch.GetObject(),
                                    GAMEOBJECTTYPES::MESSAGEID_CATCHATTACK,
                                    &hitAttack);

    CGameObjectManager::SendMessage(hitAttack.GetObject(),
                                    GAMEOBJECTTYPES::MESSAGEID_ATTACKRESULT,
                                    &hitCatch);

    if (pCatch->GetObjectType() == GAMEOBJECTTYPE::SHOT)
    {
        for (CHitAttackData& it : m_listAttackAlloc)
        {
            if (it.GetObjectHandle() == pCatch->GetObjectHandle())
                it.SetFlagAlive(false);
        };

        pCatch->SetFlagAlive(false);
    };
};


void CHitAttackContainer::RegistAttack(const CHitAttackData* pHitAttack)
{
    CHitAttackData* pAttack = GetAttackData();
    if (pAttack)
    {
        pHitAttack->CopyData(pAttack);
        SetAttackData(pAttack);
    };
};


void CHitAttackContainer::RegistCatch(const CHitCatchData* pHitCatch)
{
    CHitCatchData* pCatch = GetCatchData();
    if (pCatch)
    {
        pHitCatch->CopyData(pCatch);
        SetCatchData(pCatch);
    };
};


void CHitAttackContainer::SetPause(bool bPause)
{
    m_bPause = bPause;
};


bool CHitAttackContainer::IsPaused(void) const
{
    return m_bPause;
};


bool CHitAttackContainer::IsHitTarget(const CHitAttackData* pAttack, const CHitCatchData* pCatch) const
{
    ASSERT(pAttack);
    ASSERT(pCatch);
    ASSERT(pAttack->GetObject());
    ASSERT(pCatch->GetObject());

    if (Training::Active() && pCatch->GetObjectType() == GAMEOBJECTTYPE::CHARACTER &&
        static_cast<CCharacter*>(pCatch->GetObject())->GetCharacterType() == CCharacter::TYPE_PLAYER)
    {
        if (Training::Current().Finished() ||
            !(pAttack->GetTarget() & (CHitAttackData::TARGET_ENEMY | CHitAttackData::TARGET_PLAYER)))
            return false;

        // Follow projectiles back to their owner. Keep the attack's actual
        // contact geometry, timing, power and guard checks in the normal pipeline.
        CGameObject* owner = pAttack->GetObject();
        if (owner->GetType() == GAMEOBJECTTYPE::SHOT)
            owner = CGameObjectManager::GetObject(static_cast<CShot*>(owner)->GetParentHandle());
        else if (owner->GetType() == GAMEOBJECTTYPE::EFFECT)
            owner = CGameObjectManager::GetObject(static_cast<CMagic*>(owner)->GetParent());
        if (owner && owner->GetType() == GAMEOBJECTTYPE::CHARACTER &&
            static_cast<CCharacter*>(owner)->GetCharacterType() == CCharacter::TYPE_PLAYER)
            return owner != pCatch->GetObject();
        if (owner && owner->GetType() == GAMEOBJECTTYPE::CHARACTER &&
            static_cast<CCharacter*>(owner)->GetCharacterType() == CCharacter::TYPE_ENEMY &&
            static_cast<CCharacterCompositor*>(owner)->EnemyChr().IsFriendlyAlly())
            return static_cast<CPlayerCharacter*>(pCatch->GetObject())->GetPlayerNo() != static_cast<CCharacterCompositor*>(owner)->EnemyChr().AllyOwner();
        // A stage hazard or orphaned effect cannot score for either fighter.
        return false;
    }

    if (pAttack->GetObjectHandle() == pCatch->GetObjectHandle())
        return ((pAttack->GetTarget() & CHitAttackData::TARGET_SELF) != 0);

    bool bAttackerPlayerTeam = false;
    bool bAttackerIsPlayerChr = false;
    CGameObject* pAttackerObj = pAttack->GetObject();
    if (pAttackerObj)
    {
        switch (pAttackerObj->GetType())
        {
        case GAMEOBJECTTYPE::CHARACTER:
            {
                CCharacter* pAtkChr = static_cast<CCharacter*>(pAttackerObj);
                if (pAtkChr->GetCharacterType() == CCharacter::TYPE_PLAYER)
                {
                    bAttackerPlayerTeam = true;
                    bAttackerIsPlayerChr = true;
                }
                else if (pAtkChr->GetCharacterType() == CCharacter::TYPE_ENEMY)
                {
                    CCharacterCompositor* pAtkComp = static_cast<CCharacterCompositor*>(pAtkChr);
                    if (pAtkComp->EnemyChr().IsFriendlyAlly())
                        bAttackerPlayerTeam = true;
                };
            }
            break;

        case GAMEOBJECTTYPE::EFFECT:
            {
                const CMagic* pMagic = static_cast<const CMagic*>(pAttackerObj);
                if (pMagic->IsCastByPlayer())
                    bAttackerPlayerTeam = true;
            }
            break;

        case GAMEOBJECTTYPE::SHOT:
            {
                const CShot* pShot = static_cast<const CShot*>(pAttackerObj);
                CGameObject* pParent = CGameObjectManager::GetObject(pShot->GetParentHandle());
                if (pParent && (pParent->GetType() == GAMEOBJECTTYPE::CHARACTER))
                {
                    CCharacter* pParentChr = static_cast<CCharacter*>(pParent);
                    if (pParentChr->GetCharacterType() == CCharacter::TYPE_PLAYER)
                        bAttackerPlayerTeam = true;
                    else if (pParentChr->GetCharacterType() == CCharacter::TYPE_ENEMY)
                    {
                        CCharacterCompositor* pParentComp = static_cast<CCharacterCompositor*>(pParentChr);
                        if (pParentComp->EnemyChr().IsFriendlyAlly())
                            bAttackerPlayerTeam = true;
                    };
                };
            }
            break;

        default:
            break;
        };
    };

    switch (pCatch->GetObjectType())
    {
    case GAMEOBJECTTYPE::GIMMICK:
        return ((pAttack->GetTarget() & CHitAttackData::TARGET_GIMMICK) != 0);
        
    case GAMEOBJECTTYPE::CHARACTER:
        {
            CCharacter* pCharacter = static_cast<CCharacter*>(pCatch->GetObject());

            switch (pCharacter->GetCharacterType())
            {
            case CCharacter::TYPE_ENEMY:
                {
                    CCharacterCompositor* pDefComp = static_cast<CCharacterCompositor*>(pCharacter);
                    const bool bDefFriendlyAlly = pDefComp->EnemyChr().IsFriendlyAlly();
                    const bool bDefNeutral = (pDefComp->GetID() >= ENEMYID::NEUTRALBEGIN) &&
                                             (pDefComp->GetID() < ENEMYID::NEUTRALEND);

                    if (bDefFriendlyAlly)
                    {
                        // Player team (players, teammates, player magic/lightning, player shots, and
                        // other friendly shadow clones) must NEVER hit friendly shadow clones.
                        if (bAttackerPlayerTeam)
                            return false;

                        // Hostile enemies / bosses can fight and damage friendly shadow clones.
                        return ((pAttack->GetTarget() & (CHitAttackData::TARGET_PLAYER | CHitAttackData::TARGET_ENEMY)) != 0);
                    };

                    if (bDefNeutral && bAttackerPlayerTeam)
                    {
                        // Protect escort/neutral NPCs (e.g. Fugitoid) from player magic, lightning,
                        // shots, and friendly shadow clones; preserve direct player throw/carry.
                        if (bAttackerIsPlayerChr && (pAttack->GetStatus() == CHitAttackData::STATUS_THROW))
                            return ((pAttack->GetTarget() & CHitAttackData::TARGET_ENEMY) != 0);
                        return false;
                    };

                    return ((pAttack->GetTarget() & CHitAttackData::TARGET_ENEMY) != 0);
                }

            case CCharacter::TYPE_PLAYER:
                {
                    // Player-cast magic (lightning, energy balls, windpress, etc.), player shots,
                    // and friendly shadow clones must NEVER hit players or teammates.
                    if (bAttackerPlayerTeam && !bAttackerIsPlayerChr)
                        return false;

                    return ((pAttack->GetTarget() & CHitAttackData::TARGET_PLAYER) != 0);
                }

            default:
                ASSERT(false);
                break;
            };
        }
        return false;

    case GAMEOBJECTTYPE::EFFECT:
        return ((pAttack->GetTarget() & CHitAttackData::TARGET_ALL_EXCEPT_SELF) != 0);

    case GAMEOBJECTTYPE::SHOT:
        return ((pAttack->GetTarget() & CHitAttackData::TARGET_SHOT) != 0);

    default:
        ASSERT(false);
        break;
    };

    return false;
};


CHitCatchData* CHitAttackContainer::GetCatchData(void)
{
    if (m_listCatchPool.empty())
        return new CHitCatchData;

    CHitCatchData* pCatch = m_listCatchPool.front();
    m_listCatchPool.erase(pCatch);

    return pCatch;
};


void CHitAttackContainer::SetCatchData(CHitCatchData* pCatch)
{
    ASSERT(pCatch);

    m_listCatchAlloc.push_back(pCatch);
};


CHitAttackData* CHitAttackContainer::GetAttackData(void)
{
    if (m_listAttackPool.empty())
        return new CHitAttackData;

    CHitAttackData* pAttack = m_listAttackPool.front();
    m_listAttackPool.erase(pAttack);

    return pAttack;
};


void CHitAttackContainer::SetAttackData(CHitAttackData* pAttack)
{
    ASSERT(pAttack);
    ASSERT(pAttack->GetObject());

    if (pAttack->GetObject()->GetType() == GAMEOBJECTTYPE::SHOT)
        m_listAttackShotAlloc.push_back(pAttack);
    else
        m_listAttackAlloc.push_back(pAttack);
};


//
// *********************************************************************************
//


static CHitAttackContainer* s_pHitAttackContainer = nullptr;


static inline CHitAttackContainer& HitAttackContainer(void)
{
    ASSERT(s_pHitAttackContainer);
    return *s_pHitAttackContainer;
};


/*static*/ void CHitAttackManager::Initialize(void)
{
    if (!s_pHitAttackContainer)
    {
        s_pHitAttackContainer = new CHitAttackContainer;

        ASSERT(!s_pHitRecordContainer);
        s_pHitRecordContainer = new CHitRecordContainer;
    };
};


/*static*/ void CHitAttackManager::Terminate(void)
{
    if (s_pHitAttackContainer)
    {
        ASSERT(s_pHitRecordContainer);
        delete s_pHitRecordContainer;
        s_pHitRecordContainer = nullptr;
        
        delete s_pHitAttackContainer;
        s_pHitAttackContainer = nullptr;
    };
};


/*static*/ void CHitAttackManager::Period(void)
{
    HitAttackContainer().Period();
    
    if (!HitAttackContainer().IsPaused())
        HitRecordContainer().Period();
};


/*static*/ void CHitAttackManager::Pause(void)
{
    HitAttackContainer().SetPause(true);
};


/*static*/ void CHitAttackManager::Resume(void)
{
    HitAttackContainer().SetPause(false);
};


/*static*/ void CHitAttackManager::RegistAttack(const CHitAttackData* pHitAttack)
{
#ifdef _DEBUG
    if (CHitDebug::SHOW_HIT_ATTACK)
    {
        RwSphere sphere = {};
        
        switch (pHitAttack->GetShape())
        {
        case CHitAttackData::SHAPE_LINE:
            sphere.center = pHitAttack->GetLine()->start;
            break;

        case CHitAttackData::SHAPE_SPHERE:
            sphere = *pHitAttack->GetSphere();
            break;

        default:
            ASSERT(false);
            break;
        };

        CDebugShape::ShowSphere(&sphere, { 0xFF, 0xFF, 0x00, 0xFF });
    };
#endif /* _DEBUG */
    
    HitAttackContainer().RegistAttack(pHitAttack);
};


/*static*/ void CHitAttackManager::RegistCatch(const CHitCatchData* pHitCatch)
{
#ifdef _DEBUG
    if (CHitDebug::SHOW_HIT_CATCH)
    {
        RwSphere sphere = {};

        switch (pHitCatch->GetShape())
        {
        case CHitCatchData::SHAPE_SPHERE:
            sphere = *pHitCatch->GetSphere();
            break;

        default:
            ASSERT(false);
            break;
        };

        CDebugShape::ShowSphere(&sphere, { 0xFF, 0x00, 0xFF, 0xFF });

        if (CHitDebug::SHOW_HIT_CATCH_NO)
        {
            char szTmpBuff[16];
            szTmpBuff[0] = '\0';

            std::sprintf(szTmpBuff, "%" PRId32, pHitCatch->GetCatchNo());

            sphere.center.y += (sphere.radius * 1.0f);

            CDebugShape::m_fDuration = 0.0f;
            CDebugShape::m_fLabelHeight = 17.7f;
            CDebugShape::ShowLabel(&sphere.center, szTmpBuff, { 0xFF, 0xFF, 0xFF, 0xFF });
        };
    };
#endif /* _DEBUG */
    
    HitAttackContainer().RegistCatch(pHitCatch);
};