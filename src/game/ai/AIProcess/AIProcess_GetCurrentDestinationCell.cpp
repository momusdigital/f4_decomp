#include "f4_common.h"
#include "AIProcess.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"

class TESObjectCELL;
class PackageLocation;

class RefrPointer
{
public:
    TESObjectREFR* m_pObject;

    RefrPointer() : m_pObject(nullptr) {}

    ~RefrPointer()
    {
        if (m_pObject != nullptr)
            m_pObject->DecRefCount();
    }
};

class TESPackage
{
public:
    unsigned char pad_0000[0x2a];
    unsigned short iPackageSpecificFlags;
    unsigned char pad_002c[0xc];
    PackageLocation* pPackLoc;
    unsigned char pad_0040[0x80];
    int ePROCEDURE_TYPE;

    bool IsDestinationLocationAllowed() const
    {
        unsigned char shifted = static_cast<unsigned char>(static_cast<unsigned char>(iPackageSpecificFlags) >> 2);
        return (static_cast<unsigned char>(~shifted) & 1) != 0;
    }
};

extern int* Procedure_Action[];

__declspec(noalias) void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* apHandle,
    RefrPointer* apOut);
TESObjectCELL* TESPackage_GetLocationCell(TESPackage* apPackage, Actor* apActor);
TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh(AIProcess* apProcess);
int AIProcess_GetRunOnceProcedureIndex(AIProcess* apProcess);

// AIProcess::GetCurrentDestinationCell
// src: PC_PDB_2019 0x140e29b00
TESObjectCELL* AIProcess_GetCurrentDestinationCell(AIProcess* apThis, Actor* apActor)
{
    TESObjectCELL* pParentCell = nullptr;
    RefrPointer sptarget;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&apThis->hTarget, &sptarget);

    TESPackage* pPackage = apThis->CurrentPackage.pPackage;
    if (pPackage != nullptr && apActor != nullptr)
    {
        pParentCell = apActor->pParentCell;
        int eProcedureType = pPackage->ePROCEDURE_TYPE;
        int iProcedureIndex;
        if (AIProcess_GetRunOncePackage_AIProcess_MiddleHigh(apThis) != nullptr)
            iProcedureIndex = AIProcess_GetRunOnceProcedureIndex(apThis);
        else
            iProcedureIndex = apThis->CurrentPackage.iCurrentProcedureIndex;

        switch (Procedure_Action[eProcedureType][iProcedureIndex])
        {
        case 0:
        case 0x31:
            if (apThis->CurrentPackage.pPackage->pPackLoc != nullptr)
                return TESPackage_GetLocationCell(apThis->CurrentPackage.pPackage, apActor);
            break;

        case 0x2E:
            if (apThis->CurrentPackage.pPackage->IsDestinationLocationAllowed()
                && apThis->CurrentPackage.pPackage->pPackLoc != nullptr)
                return TESPackage_GetLocationCell(apThis->CurrentPackage.pPackage, apActor);
            // fall through
        case 1:
        case 2:
        case 3:
        case 6:
        case 8:
        case 0xC:
        case 0xD:
        case 0xE:
        case 0x1D:
            if (sptarget.m_pObject != nullptr)
                return sptarget.m_pObject->pParentCell;
            return apActor->pParentCell;

        case 4:
        case 5:
        case 7:
            if (apThis->CurrentPackage.pPackage->pPackLoc != nullptr)
                return TESPackage_GetLocationCell(apThis->CurrentPackage.pPackage, apActor);
            // fall through
        case 0x1A:
        case 0x37:
            return apActor->pParentCell;
        }
    }
    return pParentCell;
}
