#include "f4_common.h"
#include "Actor.h"

// Parts of the actor's 3D that are waiting to be reset (AIProcess::Get3DUpdateFlag); 0x20 is the skeleton.
enum RESET_3D_FLAGS
{
    RESET_3D_SKELETON = 0x20
};

class AIProcess
{
public:
    bool Get3DUpdateFlag(RESET_3D_FLAGS aeFlag) const;
};

class TES
{
public:
    bool CanAttach3D(TESObjectREFR* apRef);
};

// The form type of an actor reference.
enum
{
    FORM_TYPE_ACHR = 0x41
};

// TESForm flag bits: 5 = deleted, 11 = disabled.
inline bool IsDeleted(const TESForm* apForm) { return (apForm->iFormFlags >> 5) & 1; }
inline bool IsDisabled(const TESForm* apForm) { return (apForm->iFormFlags >> 11) & 1; }

// src: PC_PDB_2019 0x1400fa9e0
bool TES::CanAttach3D(TESObjectREFR* apRef)
{
    bool bCanAttach = !IsDeleted(apRef) && !IsDisabled(apRef);
    if (bCanAttach)
    {
        Actor* pActor = (apRef->cFormType == FORM_TYPE_ACHR) ? static_cast<Actor*>(apRef) : 0;
        if (pActor && pActor->pLoadedData && pActor->pCurrentProcess)
        {
            if (pActor->pCurrentProcess->Get3DUpdateFlag(RESET_3D_SKELETON))
                bCanAttach = false;
        }
    }
    return bCanAttach;
}
