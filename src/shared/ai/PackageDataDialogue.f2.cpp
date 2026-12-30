// Functions of shared/ai/PackageDataDialogue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/TESPackageData.h"
#include "types/TESTopic.h"
#include "types/PackageLocation.h"
#include "types/TESDialoguePackageData.h"

// @f4 0x140722930  shared/ai/PackageDataDialogue.cpp:102




// src: PC_PDB_2019 0x140722930
bool TESDialoguePackageData::Compare(TESPackageData* apCompare)
{
    TESDialoguePackageData* pOther = dynamic_cast<TESDialoguePackageData*>(apCompare);
    if (!pOther)
        return true;
    if (fFov != pOther->fFov)
        return true;
    if (fDistanceStartTalking != pOther->fDistanceStartTalking)
        return true;
    if (bNOHeadtracking != pOther->bNOHeadtracking)
        return true;
    if (ptopic != pOther->ptopic)
        return true;
    if (pTargetLocation)
    {
        if (pTargetLocation->Compare(pOther->pTargetLocation))
            return true;
    }
    else if (pOther->pTargetLocation)
    {
        return true;
    }
    if (bDoNotControlTarget != pOther->bDoNotControlTarget)
        return true;
    if (bSayTo != pOther->bSayTo)
        return true;
    if (eTriggerType != pOther->eTriggerType)
        return true;
    return false;
}
