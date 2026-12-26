#pragma once
#include "Game/Component/Player/PlayerCharacter.hpp"
#include "Game/Component/GameMain/Training.hpp"

class CManipulator;

// Adapter used exclusively in the isolated two-seat training simulation.
// Player IDs remain valid indices for the retail HUD, save and input tables.
class CTrainingEntity final : public CPlayerCharacter
{
public:
    CTrainingEntity(PLAYERID::VALUE slot,const Training::Entity& entity);
    static CManipulator* Controller(CPlayerCharacter* character,int port);
    void Control(int move,float direction,int attack,bool guard,bool jump,bool dash);
    void Run() override;
    void OnMessageAttackResult(CHitCatchData* hit) override;
    void SelectTechnique(int index) { pending=index; }
    void UpdateModel() override { CCharacter::UpdateModel(); }
    void OnMessageReceivedDamage(int32 damage) override;
    void OnMessageDoChangingAerial() override {}
    void OnMessageTouchdown(float) override { airborne=false; }
    bool OnMessageCanChangingAerial(float) override { return false; }
    void OnSteppedDeathFloor() override;
    void CalcAttackPower(CHitAttackData& hit) override;
    PLAYERTYPES::STATUS RequestStatusMorphing(PLAYERTYPES::STATUS state) override;
private:
    void Pose(const char* clip,PLAYERTYPES::STATUS status,bool restart=false);
    void Launch();
    void BeginTechnique(const char* clip);
    void NextPhase();
public:
    bool Busy() const { return recovery>0; }
    bool Airborne() const { return airborne; }
    bool ReadyForJump() const { return initialized && !airborne && recovery<=0 && stagger<=0 && pending<0; }
private:
    float splitCooldown=0;
    bool splitting=false;
    char path[64]={};
    char* next=nullptr;
    const Training::Entity& rig;
    float recovery=0,stagger=0,air=0,comboWait=0,hover=0;
    int attackKey=0,chain=0,technique=0,pending=-1;
    char extra[64]={};
    bool airborne=false,shot=false,initialized=false;
    unsigned lastRound=~0u;
};
