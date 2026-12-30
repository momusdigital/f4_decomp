#include "f4_common.h"
#include "Actor.h"

namespace BSScript {
class IVirtualMachine;
}

class TESBoundObject : public TESForm
{
};
class TESNPC : public TESBoundObject
{
};

namespace GameScript {

// src: STRING "GetLeveledActorBase" (native function of the script class Actor)
TESNPC* GetLeveledActorBase(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf)
{
    const unsigned char npcFormType = 0x2d;
    TESForm* const pBase = apSelf->data.pObjectReference;
    TESNPC* pActorBase = 0;
    if (pBase && pBase->cFormType == npcFormType)
        pActorBase = static_cast<TESNPC*>(pBase);
    return pActorBase;
}

}
