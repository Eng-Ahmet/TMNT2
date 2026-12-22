#pragma once

#include "Game/Component/Player/Manipulator.hpp"


class CHomelanderManipulator : public CManipulator
{
public:
    CHomelanderManipulator(CPlayerCharacter* pPlayerChr, int32 nControllerNo);
    virtual ~CHomelanderManipulator(void);
};
