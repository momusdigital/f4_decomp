#include "f4_common.h"
#include "ActorPackage.h"
#include "BSSpinLock.h"
#include "BSPointerHandle.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "Actor.h"
#include "types/Calendar.h"
#include "types/ActorPackageData.h"


// src: PC_PDB_2019 (TESPackage::PackData)
struct PACKAGE_DATA
{
    unsigned int iPackFlags;           // 0x00
    unsigned int iPackageType;         // 0x04
    unsigned short iFOBehaviorFlags;   // 0x08
    unsigned short iPackageSpecificFlags; // 0x0a
    unsigned int iInterruptFlags;      // 0x0c
};

// src: PC_PDB_2019 (TESPackage, size 0xc8)
class TESPackage : public TESForm
{
public:
    PACKAGE_DATA PackData;             // 0x20
    unsigned char packageBody[0x94];   // 0x30
    volatile long uiRefCount;          // 0xc4
};

// src: PC_PDB_2019 (PlayerCharacter conversation link)
class PlayerCharacter
{
public:
    unsigned char playerData[0x9f8];
    TESPackage* pClosestConversation;  // 0x9f8
};

// src: PC_PDB_2019 (BGSProcedureCleanUpContext)
struct BGSProcedureCleanUpContext
{
    Actor* rActor;                     // 0x00
    ActorPackage* rActorPackage;       // 0x08
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual void CleanUp(BGSProcedureCleanUpContext* arContext);   // slot 0
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;     // BSUntypedPointerHandle<21,5>::hNull.iBits
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;        // Calendar::pinstanceS
extern PlayerCharacter* pPlayer_2; // PlayerCharacter::pPlayer

float Calendar_GetHour(Calendar* apCalendar);
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* apHandle, TESObjectREFR* apTarget);
bool TESPackage_GetIsCreated(TESPackage* apPackage);
unsigned char TESPackage_QMaxSpeed(TESPackage* apPackage);
void ActorPackage_Clear(ActorPackage* apPackage, Actor& arActor);
void ActorPackage_SetPackageData(ActorPackage* apPackage, ActorPackageData* apData);
ActorPackageData* ActorPackageData_CreateActorPackageData(TESPackage* apPackage);

// ActorPackage::ClearPackage: notifies the old exec state, then releases the package.
inline void ClearPackage(ActorPackage* apThis, IProcedureTreeExecState* apOldExecState, BGSProcedureCleanUpContext* arContext)
{
    if (apOldExecState != nullptr)
        apOldExecState->CleanUp(arContext);
    apThis->PackageLock.Lock();
    if (apThis->pPackage != nullptr)
    {
        PlayerCharacter* pPlayer = pPlayer_2;
        if (pPlayer != nullptr && apThis->pPackage == pPlayer->pClosestConversation)
            pPlayer->pClosestConversation = nullptr;
        TESPackage* pPkg = apThis->pPackage;
        long lRemaining = _InterlockedDecrement(&pPkg->uiRefCount);
        if (lRemaining == 0 && TESPackage_GetIsCreated(apThis->pPackage))
        {
            TESPackage* pOldPackage = apThis->pPackage;
            apThis->pPackage = nullptr;
            delete pOldPackage;
        }
    }
    apThis->pPackage = nullptr;
    apThis->PackageLock.Unlock();
}

// ActorPackage::InitFromPackage  // src: PC_PDB_2019 0x140e219a0
void ActorPackage_InitFromPackage(ActorPackage* apThis, TESPackage* apPackage, TESObjectREFR* apTarget, Actor& arActor)
{
    apThis->PackageLock.Lock();
    if (apPackage != apThis->pPackage)
    {
        ActorPackage_Clear(apThis, arActor);
        if (apPackage != nullptr)
        {
            apThis->fPackageStartTime = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
            BGSProcedureCleanUpContext cleanUpContext;
            cleanUpContext.rActor = &arActor;
            cleanUpContext.rActorPackage = apThis;
            if (apPackage != apThis->pPackage)
            {
                ClearPackage(apThis, nullptr, &cleanUpContext);
                _InterlockedIncrement(&apPackage->uiRefCount);
                apThis->pPackage = apPackage;
            }
            ActorPackageData* pData = ActorPackageData_CreateActorPackageData(apPackage);
            ActorPackage_SetPackageData(apThis, pData);
            TESPackage* pPackage = apThis->pPackage;
            apThis->iModifiedPackageFlag = pPackage->PackData.iPackFlags;
            apThis->iModifiedInterruptFlag = pPackage->PackData.iFOBehaviorFlags;
            unsigned char ucMaxSpeed = TESPackage_QMaxSpeed(pPackage);
            apThis->iCurrentProcedureIndex = 0;
            apThis->ucPreferredSpeed = ucMaxSpeed;
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
            if (apTarget == nullptr || (apTarget->m_uiRefCount & 0x3ff) != 0)
                BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&hTarget, apTarget);
            else
                hTarget.iBits = BSUntypedPointerHandle_21_5_hNull;
            BSUntypedPointerHandle<21, 5>* pDestHandle = &apThis->hTarget;
            pDestHandle->iBits = hTarget.iBits;
            TESPackage* pFinalPackage = apThis->pPackage;
            apThis->iModifiedPackageFlag = pFinalPackage->PackData.iPackFlags;
            apThis->iModifiedInterruptFlag = pFinalPackage->PackData.iFOBehaviorFlags;
        }
    }
    apThis->PackageLock.Unlock();
}
