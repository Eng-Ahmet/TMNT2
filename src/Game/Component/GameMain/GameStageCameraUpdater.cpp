#include "GameStageCameraUpdater.hpp"
#include "TrainingMaps.hpp"
#include "System/Common/TrainingQA.hpp"
#include "Game/Component/Player/PlayerCharacter.hpp"
#include "StageInfo.hpp"
#include "GameTypes.hpp"
#include "GameProperty.hpp"
#include "GamePlayer.hpp"
#ifdef _DEBUG
#include "GameStageDebug.hpp"
#endif /* _DEBUG */

#include "Game/Component/Enemy/CharacterCompositor.hpp"
#include "Game/Component/Enemy/EnemyCharacter.hpp"
#include "Game/System/Map/MapCamera.hpp"
#include "Game/System/GameObject/GameObject.hpp"
#include "Game/System/GameObject/GameObjectManager.hpp"


/*static*/ CDefaultCameraUpdater* CDefaultCameraUpdater::Instance(void)
{
    static CDefaultCameraUpdater s_DefaultCameraUpdt;
    return &s_DefaultCameraUpdt;
};


void CDefaultCameraUpdater::Update(CMapCamera* pMapCamera)
{
    ASSERT(pMapCamera);
    
    RwV3d avPosition[GAMETYPES::PLAYERS_MAX] = { Math::VECTOR3_ZERO };
    RwV3d vLookat = Math::VECTOR3_ZERO;

    int32 playerNum = CGameProperty::GetPlayerNum();
    for (int32 i = 0; i < playerNum; ++i)
    {
        RwV3d vTmp = Math::VECTOR3_ZERO;
        CGameProperty::Player(i)->GetPosition(&vTmp);

        avPosition[i] = vTmp;
        
        vLookat.x += vTmp.x;
        vLookat.y += vTmp.y;
        vLookat.z += vTmp.z;
    };

    if (playerNum > 0)
    {
        vLookat.x *= (1.0f / static_cast<float>(playerNum));
        vLookat.y *= (1.0f / static_cast<float>(playerNum));
        vLookat.z *= (1.0f / static_cast<float>(playerNum));
    };

    const auto& training=Training::Current();
    const bool victory=training.Active() && training.Finished() && training.finishTime>.35f;
    const bool preview=training.Active() && training.preview;
    if ((TrainingQA::Photo()>=0 || preview || victory) && playerNum==2)
    {
        int p=preview?training.view:victory?(training.hp[0]?0:1):TrainingQA::Photo();
        auto* ch=CGameProperty::Player(p)->GetCurrentCharacter();
        auto* e=Training::Entry(Training::Current().Pick(p));
        if (!ch) return;
        float body=e && e->flying?1.8f:e && e->enemy==81?2.45f:e && e->enemy==75?4.f:2.85f;
        vLookat=avPosition[p];
        vLookat.y+=e && e->enemy==81?.4f:e && e->flying?-.32f:body*.11f;
        if (victory && !training.gauntlet) vLookat.y-=.24f;
        const float dir=ch->GetDirection()+.38f+(preview?.35f*std::sin(training.elapsed):victory?.3f*Min(3.f,training.finishTime):0.f);
        const float dist=body*(preview?2.12f*training.zoom:victory?2.72f-Min(.5f,training.finishTime*.36f):3.1f);
        RwV3d eye={vLookat.x+std::sin(dir)*dist,vLookat.y+.22f*body,vLookat.z+std::cos(dir)*dist};
        pMapCamera->SetLookat(&eye,&vLookat);
        pMapCamera->PostUpdate();
        return;
    }
    float fZoom = pMapCamera->CalcNiceZoom(avPosition, playerNum);
#ifdef _DEBUG
    fZoom *= CGameStageDebug::CAMERA_ZOOM_SCALE;
#endif /* _DEBUG */
    if (Training::Active() && playerNum == 2)
    {
        if (training.gauntlet)
        {
            RwV3d spread;
            Math::Vec3_Sub(&spread,&avPosition[0],&avPosition[1]);
            const float wide=Max(1.f,Math::Vec3_Length(&spread)/8.f);
            const float z=Min(15.f,9.f*wide+Max(0.f,1.f-training.elapsed)*5.f);
            const float distance=std::sqrt(vLookat.x*vLookat.x+vLookat.z*vLookat.z);
            const float turn=distance>5.f?Math::ATan2(vLookat.x,-vLookat.z)*Min(1.f,(distance-5.f)/5.f):0.f;
            RwV3d eye={vLookat.x-z*std::sin(turn),vLookat.y+3.45f*wide,vLookat.z+z*std::cos(turn)};
            vLookat.y+=.45f;
            pMapCamera->SetLookat(&eye,&vLookat);
            pMapCamera->PostUpdate();
            return;
        }
        auto id = Training::Map(Training::Current().arena).stage;
        // Race paths and a few scripted flyovers never frame two foot fighters.
        if (CStageInfo::IsRideStage(id) || id == STAGEID::ID_ST27N ||
            id == STAGEID::ID_ST31NB || id == STAGEID::ID_ST04N || id == STAGEID::ID_ST28N)
        {
            RwV3d spread;
            Math::Vec3_Sub(&spread, &avPosition[0], &avPosition[1]);
            const float zoom = Max(1.f, Math::Vec3_Length(&spread) / 7.f);
            RwV3d eye = {vLookat.x, vLookat.y + 5.2f * zoom, vLookat.z + 7.5f * zoom};
            pMapCamera->SetLookat(&eye, &vLookat);
            pMapCamera->PostUpdate();
            return;
        }
    }
    pMapCamera->Update(&vLookat, fZoom);
};


//
// *********************************************************************************
//


/*static*/ CBossBattleCameraUpdater* CBossBattleCameraUpdater::Instance(void)
{
    static CBossBattleCameraUpdater s_BossBattleCameraUpdt;
    return &s_BossBattleCameraUpdt;
};


void CBossBattleCameraUpdater::Update(CMapCamera* pMapCamera)
{
    ASSERT(pMapCamera);

    RwV3d vLookat = Math::VECTOR3_ZERO;
    int32 enemyNum = 0;

    int32 playerNum = CGameProperty::GetPlayerNum();
    for (int32 i = 0; i < playerNum; ++i)
    {
        RwV3d vTmp = Math::VECTOR3_ZERO;
        CGameProperty::Player(i)->GetPosition(&vTmp);
        
        vLookat.x += vTmp.x;
        vLookat.y += vTmp.y;
        vLookat.z += vTmp.z;
    };    

    CGameObject* pGameObject = CGameObjectManager::GetNext(GAMEOBJECTTYPE::CHARACTER);
    while (pGameObject)
    {
        ASSERT(pGameObject->GetType() == GAMEOBJECTTYPE::CHARACTER);
        CCharacter* pChr = static_cast<CCharacter*>(pGameObject);

        if (pChr->GetAttackCharacterType() == CCharacter::TYPE_ENEMY)
        {
            CCharacterCompositor* pChrCompositor = static_cast<CCharacterCompositor*>(pChr);

            if (!pChrCompositor->EnemyChr().IsFriendlyAlly() &&
                (pChrCompositor->GetID() >= ENEMYID::BOSSBEGIN) &&
                (pChrCompositor->GetID() <  ENEMYID::BOSSEND))
            {
                ++enemyNum;

                RwV3d vTmp = Math::VECTOR3_ZERO;
                pChrCompositor->GetPosition(&vTmp);

                vLookat.x += vTmp.x;
                vLookat.y += vTmp.y;
                vLookat.z += vTmp.z;
            };
        };

        pGameObject = CGameObjectManager::GetNext(GAMEOBJECTTYPE::CHARACTER, pGameObject);
    };

    int32 totalNum = (playerNum + enemyNum);
    if (totalNum > 0)
    {
        vLookat.x *= (1.0f / static_cast<float>(totalNum));
        vLookat.y *= (1.0f / static_cast<float>(totalNum));
        vLookat.z *= (1.0f / static_cast<float>(totalNum));
    };

    pMapCamera->Update(&vLookat);
};