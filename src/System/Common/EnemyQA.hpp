#pragma once

#include "SceneQA.hpp"
#include "Game/Component/GameMain/StageID.hpp"
#include <direct.h>
#include <cwchar>

namespace EnemyQA
{
    struct Stage { const char* name; STAGEID::VALUE id; };

    inline const Stage* FindStage()
    {
        if (!SceneQA::Enabled() || SceneQA::Roster() || !CConfigure::CheckArg("enemyqa"))
            return nullptr;

        // Never redirect a normal installation, even if supplied test arguments.
        wchar_t cwd[1024];
        const wchar_t suffix[] = L"\\UltraAudit\\game";
        const size_t n = std::wcslen(suffix);
        if (!_wgetcwd(cwd, 1024) || std::wcslen(cwd) < n ||
            _wcsicmp(cwd + std::wcslen(cwd) - n, suffix))
            return nullptr;
        const char* label = nullptr;
        if (!CConfigure::CheckArgValue("qastage", &label) || !label)
            return nullptr;
        static const Stage stages[] = {
#define ENEMY_STAGE(s) { #s, STAGEID::ID_##s },
#include "EnemyStages.inc"
#undef ENEMY_STAGE
        };
        for (const Stage& stage : stages)
            if (!std::strcmp(stage.name, label))
                return &stage;
        return nullptr;
    }

    inline const Stage* Selected()
    {
        static const Stage* stage = FindStage();
        return stage;
    }

    struct Run
    {
        bool entered = false;
        bool seen[100] = {};
        int started = 0, distinct = 0, captures = 0;
        int lastDraw = -1;
    };
    inline Run& State() { static Run run; return run; }

    inline void Draw(const char* name)
    {
        auto& run = State();
        if (!run.entered || SceneQA::Scene() != 4 || !name ||
            std::strncmp(name,"enemy0",6) || std::strlen(name)!=8 ||
            name[6]<'0' || name[6]>'9' || name[7]<'0' || name[7]>'9')
            return;
        const int id = (name[6]-'0')*10 + name[7]-'0';
        run.lastDraw = SceneQA::Frame();
        if (!run.seen[id])
        {
            run.seen[id]=true;
            ++run.distinct;
            OUTPUT("[QA] enemy stage=%s submitted=%s frame=%d\n", Selected()->name, name, run.lastDraw);
        }
    }
}
