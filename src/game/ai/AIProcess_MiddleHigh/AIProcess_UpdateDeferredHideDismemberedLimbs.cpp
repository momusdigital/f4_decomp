// src: PC_PDB_2019 0x140e78710 (function name)
// src: PDB 1.10.155 (class, base, member, method, parameter and enumeration names, layouts)
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "types/NiNode.h"
#include "types/DeferredHideLimb.h"
#include "Actor.h"
#include "types/MiddleLowProcessData.h"
#include "types/MiddleHighProcessData.h"

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the game's global delete over the memory manager)
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}



namespace BGSBodyPartDefs
{
enum LIMB_ENUM
{
    LIMB_NONE = -1
};
}



// src: PDB 1.10.155 (the mode member and its enumeration; the size, 0xd8)
class VATS
{
public:
    enum VATS_MODE_ENUM
    {
        VATS_MODE_NONE = 0,
        VATS_PLAYBACK = 1,
        VATS_MODE_COUNT = 2
    };

    VATS_MODE_ENUM GetMode() const { return eMode; }

    uint8_t unknown000[0x40];
    VATS_MODE_ENUM eMode;
    uint8_t unknown044[0x94];
};



// src: PDB 1.10.155 (members, UpdateDeferredHideDismemberedLimbs and its parameters; the size, 0xe8)
class AIProcess
{
public:
    void UpdateDeferredHideDismemberedLimbs(Actor* apActor, float afDeltaTime);

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    uint8_t unknown010[0xd8];
};

// The VATS singleton's instance pointer (a function static of its singleton base in the game).
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
// Two float values in the game's static data: the longest a deferred record may wait before its limb is forced hidden
// (the first normally, the second while VATS plays back).
extern float fExplodeLimbRemovalDelay_uValue_str;
extern float fExplodeLimbRemovalDelayVATS_uValue_str;

// Ages the deferred-hide records. A record is unlinked from the list and deleted once nobody else holds its limb node
// (or its replacement), or once its wait ran out, in which case the limb is hidden first.
void AIProcess::UpdateDeferredHideDismemberedLimbs(Actor* apActor, float afDeltaTime)
{
    if (pMiddleHigh)
    {
        float fMaxWait = (BSTSingletonSDMBase_pinstanceS_VATS->GetMode() == VATS::VATS_PLAYBACK) ? fExplodeLimbRemovalDelayVATS_uValue_str : fExplodeLimbRemovalDelay_uValue_str;
        DeferredHideLimb* pPrevious = 0;
        DeferredHideLimb* pCurrent = pMiddleHigh->pHeadDeferredHideLimb;
        while (pCurrent)
        {
            DeferredHideLimb* pLimb = pCurrent;   // the record this pass handles; pCurrent is the cursor
            bool bRemove = false;
            if (!pLimb->spDismemberedLimbRoot || pLimb->spDismemberedLimbRoot->GetRefCount() <= 1 ||
                (pLimb->spReplacementLimb && pLimb->spReplacementLimb->GetRefCount() <= 1))
                bRemove = true;
            pLimb->fDismemberTimer += afDeltaTime;
            if (!bRemove && pLimb->fDismemberTimer > fMaxWait)
            {
                apActor->HideDismemberedLimb(pLimb->eLimbIndex, pLimb->spDismemberedLimbRoot,
                                             pLimb->spReplacementLimb, pLimb->bExplosion);
                bRemove = true;
            }
            if (bRemove)
            {
                if (pPrevious)
                    pPrevious->pNext = pLimb->pNext;
                else
                    pMiddleHigh->pHeadDeferredHideLimb = pLimb->pNext;
                pCurrent = pLimb->pNext;
                delete pLimb;
            }
            else
            {
                pPrevious = pLimb;
                pCurrent = pLimb->pNext;
            }
        }
    }
}
