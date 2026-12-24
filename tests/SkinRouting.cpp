// Standalone x86 test. Run UltraAudit/portrait2/coverage/check.cmd to feed
// the complete catalog and native RenderWare names from the installed archive.
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include "../src/Game/System/Texture/TextureScale.hpp"

int main()
{
    assert(SkinTierFor(nullptr,"hun",256,256)==SkinTier::None);
    assert(SkinTierFor("enemy083",nullptr,256,256)==SkinTier::None);
    assert(SkinTierFor("enemy033","Kfoot_\x82\x94",256,256)==SkinTier::Body);
    assert(SkinTierFor("enemy033","Kfoot_\xef\xbf\xbd\xef\xbf\xbd",256,256)==SkinTier::Body);
    assert(SkinTierFor("enemy033","Kfoot_",256,256)==SkinTier::None);
    assert(SkinTierFor("enemy076_ef","foot_elt",256,256)==SkinTier::None);
    assert(SkinTierFor("enemy076","foot_elt",128,128)==SkinTier::None);
    assert(SkinTierFor("enemy090","s_shr",256,256)==SkinTier::Body);
    assert(SkinTierFor("charselect","s_shr",256,256)==SkinTier::None);
    assert(SkinTierFor("player","turtleexb_mic",256,256)==SkinTier::Costume);
    assert(SkinTierFor("player","turtleexb__mic",256,256)==SkinTier::None);
    assert(SkinTierFor("player","weapons",256,256)==SkinTier::Equipment);
    assert(SkinTierFor("utrom","utr_5",128,128)==SkinTier::NPC);
    assert(SkinTierFor("enemy037","flyingharness",256,256)==SkinTier::Equipment);
    assert(SkinTierFor("enemy037","toricera_sol",256,256)==SkinTier::Body);
    assert(SkinTierFor("enemy006","gdA",256,256)==SkinTier::Body);
    assert(SkinTierFor("enemy098","fug",256,256)==SkinTier::Mechanical);
    assert(SkinTierFor("enemy055","flying_A",128,128)==SkinTier::Mechanical);
    assert(SkinTierFor("enemy056","flying_B",128,128)==SkinTier::Mechanical);
    assert(SkinTierFor("enemy063","rap_128tx",128,128)==SkinTier::Creature);

    int total=0, matched=0, characters=0;
    const char* const names[]={"None","Body","Costume","Mechanical","Creature","NPC","Equipment"};
    std::string line, set, texture, expected;
    while (std::getline(std::cin,line))
    {
        std::istringstream input(line);
        std::getline(input,set,'\t');
        std::getline(input,texture,'\t');
        int w,h;
        if (!(input>>w>>h>>expected)) return 1;
        const auto tier=SkinTierFor(set.c_str(),texture.c_str(),w,h);
        const bool character=IsCharacterSkin(set.c_str(),texture.c_str(),w,h);
        if (names[static_cast<int>(tier)]!=expected ||
            character!=(expected!="None" && expected!="Equipment") ||
            (tier!=SkinTier::None && DetailFor(set.c_str())!=DetailKind::Surface))
        {
            std::cerr<<"Incorrect routing at entry "<<total+1<<": "<<line<<"\n";
            return 2;
        }
        ++total;
        if (tier!=SkinTier::None) ++matched;
        if (character) ++characters;
    }
    std::cout<<total<<" references, "<<characters<<" character, "
             <<matched-characters<<" equipment, "<<total-matched<<" excluded\n";
    return total==10322 && matched==368 && characters==336 ? 0 : 3;
}
