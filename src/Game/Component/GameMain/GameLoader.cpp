#include "GameLoader.hpp"
#include "Training.hpp"
#include "StageInfo.hpp"

#include "Game/Component/Enemy/Enemy.hpp"
#include "Game/System/DataLoader/DataLoader.hpp"

#include "LoadInfo/PlayerLoadInfo.hpp"
#include "LoadInfo/RidePlayerLoadInfo.hpp"
#include "LoadInfo/StageLoadInfo.hpp"
#include "LoadInfo/EnbuLoadInfo.hpp"
#include "LoadInfo/EnemyLoadInfo.hpp"
#include "LoadInfo/EffectLoadInfo.hpp"
#include "LoadInfo/MapLoadInfo.hpp"


/*static*/ CGameLoader& CGameLoader::Instance(void)
{
    static CGameLoader s_TheGameloader;
    return s_TheGameloader;
};


CGameLoader::CGameLoader(void)
: m_mode(MODE_NORMAL)
, m_bInTheBlock(false)
{
    ;
};


CGameLoader::~CGameLoader(void)
{
    ;
};


void CGameLoader::loadObjectRecursive(CGameObjLoadInfo& rInfo, int32 nDepth)
{
    ASSERT(nDepth < LOAD_DEPTH_MAX);

    for (int32 i = 0; i < rInfo.GetDependObjInfoNum(); ++i)
        loadObjectRecursive(rInfo.GetDependObjInfo(i), nDepth + 1);

    FNAME fileID = rInfo.GetFileID();
    
    if (!FNAME_EQUAL(fileID, FNAME_INVALID))
        CDataLoader::Regist(fileID);
};


/*static*/ void CGameLoader::SetMode(MODE mode)
{
    Instance().m_mode = mode;
};


/*static*/ void CGameLoader::LoadStageCommonData(GAMETYPES::STAGEMODE stagemode)
{
    CStageCommonLoadInfo info(stagemode);
    Instance().loadObjectRecursive(info);
};


/*static*/ void CGameLoader::LoadStage(STAGEID::VALUE idStage)
{
    CStageLoadInfo info(idStage);
    Instance().loadObjectRecursive(info);
};


/*static*/ void CGameLoader::LoadPlayer(PLAYERID::VALUE idPlayer, GAMETYPES::COSTUME costume)
{
    const int pick=Training::Current().EntitySlot(int(idPlayer));
    if (const auto* entity=Training::Entry(pick))
    {
        static const STAGEID::VALUE source[]={
#include "EntityStages.inl"
        };
        static_assert(COUNT_OF(source)==Training::EntityCount,"Update roster sources");
        CDataLoader::RegistEntityOnly(CStageInfo::GetFileID(source[pick-Training::FighterCount]),entity->rig);
        OUTPUT("[Roster] registered %s from %s\n",entity->rig,entity->stage);
        return;
    }
    switch (idPlayer)
    {
    case PLAYERID::ID_HOMELANDER:
        OUTPUT("[DBG][GameLoader] Loading Shredder (enemy090) from ST58OB1.lpac\n");
        CDataLoader::RegistEntityOnly(FPATH("Common/Stage/ST58OB1.lpac"), "enemy090");
        return;

    case PLAYERID::ID_USAGI:
        OUTPUT("[DBG][GameLoader] Loading Miyamoto Usagi (enemy085) from ST60X_D09.lpac\n");
        CDataLoader::RegistEntityOnly(FPATH("Common/Stage/ST60X_D09.lpac"), "enemy085");
        return;

    case PLAYERID::ID_ELITE_GUARD:
        OUTPUT("[DBG][GameLoader] Loading Elite Guard (enemy076) from ST52FB.lpac\n");
        CDataLoader::RegistEntityOnly(FPATH("Common/Stage/ST52FB.lpac"), "enemy076");
        return;

    case PLAYERID::ID_HUN:
        OUTPUT("[DBG][GameLoader] Loading Hun (enemy083) from ST56NB.lpac\n");
        CDataLoader::RegistEntityOnly(FPATH("Common/Stage/ST56NB.lpac"), "enemy083");
        return;

    default:
        break;
    };

    CPlayerLoadInfo info(idPlayer, costume);
    Instance().loadObjectRecursive(info);
};


/*static*/ void CGameLoader::LoadRidePlayer(PLAYERID::VALUE idPlayer, GAMETYPES::COSTUME costume)
{
    CRidePlayerLoadInfo info(idPlayer, costume);
    Instance().loadObjectRecursive(info);
};


/*static*/ void CGameLoader::LoadEnbu(PLAYERID::VALUE idPlayer, GAMETYPES::COSTUME costume)
{
    CEnbuLoadInfo info(idPlayer, costume);
    Instance().loadObjectRecursive(info);

    switch (idPlayer)
    {
    case PLAYERID::ID_HOMELANDER:
        CDataLoader::RegistEntityOnly(FPATH("Common/Stage/ST58OB1.lpac"), "enemy090");
        break;

    case PLAYERID::ID_USAGI:
        CDataLoader::RegistEntityOnly(FPATH("Common/Stage/ST60X_D09.lpac"), "enemy085");
        break;

    case PLAYERID::ID_ELITE_GUARD:
        CDataLoader::RegistEntityOnly(FPATH("Common/Stage/ST52FB.lpac"), "enemy076");
        break;

    case PLAYERID::ID_HUN:
        CDataLoader::RegistEntityOnly(FPATH("Common/Stage/ST56NB.lpac"), "enemy083");
        break;

    default:
        break;
    };
};


/*static*/ void CGameLoader::LoadEnemy(ENEMYID::VALUE idEnemy)
{
    int32 i = 0;
    EFFECTID::VALUE idEffect = CEnemy::GetNeededEffect(idEnemy, i);
    while (idEffect != EFFECTID::ID_UNKNOWN)
    {
        LoadEffect(idEffect);
        idEffect = CEnemy::GetNeededEffect(idEnemy, ++i);
    };

    CEnemyLoadInfo info(idEnemy);
    Instance().loadObjectRecursive(info);
};


/*static*/ void CGameLoader::LoadEffect(EFFECTID::VALUE idEffect)
{
    CEffectLoadInfo info(idEffect);
    Instance().loadObjectRecursive(info);
};


/*static*/ void CGameLoader::LoadMap(MAPID::VALUE idMap)
{
    CMapLoadInfo info(idMap);
    Instance().loadObjectRecursive(info);
};