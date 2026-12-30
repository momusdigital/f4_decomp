#include "f4_common.h"
#include "Actor.h"
#include "types/ExtraDataList.h"

namespace BSScript {
class IVirtualMachine;
}


namespace GameScript {

// src: STRING "AllowPCDialogue" (native function of the script class Actor)
void AllowPCDialogue(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf, bool arg1)
{
    apSelf->spExtraList.pPtr->SetTalkToPlayer(arg1);
}

}
