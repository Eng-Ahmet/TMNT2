#pragma once
#include <cstring>

namespace Training
{
    constexpr int FighterCount=12;
    struct Entity
    {
        int enemy, family;
        bool flying, rooted, ranged;
        const char *name,*rig,*group,*stage,*style,*idle,*move,*hurt,*down,*guard,*jump;
        const char *light,*heavy,*special,*attacks,*motions,*damage,*sequences;
    };
    constexpr Entity Catalog[] = {
#include "EntityData.inl"
    };
    constexpr int EntityCount=int(sizeof(Catalog)/sizeof(*Catalog));
    constexpr int Total=FighterCount+EntityCount;

    inline const Entity* Entry(int id)
    {
        return id>=FighterCount && id<Total ? &Catalog[id-FighterCount] : nullptr;
    }
    inline int Family(int id) { return Entry(id)?Entry(id)->family:id; }
    inline int FindEnemy(int n)
    {
        for(int i=0;i<EntityCount;++i) if(Catalog[i].enemy==n) return FighterCount+i;
        return -1;
    }
    inline bool Has(const char* list,const char* name)
    {
        if (!name || !*name) return false;
        const auto n=std::strlen(name);
        while(*list)
        {
            if (!std::strncmp(list,name,n) && (!list[n] || list[n]=='|')) return true;
            const char* next=std::strchr(list,'|');
            if (!next) break;
            list=next+1;
        }
        return false;
    }
    inline int ClipCount(const char* list)
    {
        int n=*list?1:0;
        while (*list) if (*list++=='|') ++n;
        return n;
    }
    inline void Clip(const char* list,int index,char (&out)[64])
    {
        while (*list && index>0) if (*list++=='|') --index;
        int n=0;
        while (*list && *list!='|' && n<63) out[n++]=*list++;
        out[n]=0;
    }
    inline const char* Group(int g)
    {
        static const char* const names[]={"ALL","BOSS","NINJA","CREATURE","MACHINE","SOLDIER","SHADOW","ALLY"};
        return names[g];
    }
    inline bool Matches(int id,int group)
    {
        auto* e=Entry(id);
        return e && (!group || !std::strcmp(Group(group),e->group));
    }
}
