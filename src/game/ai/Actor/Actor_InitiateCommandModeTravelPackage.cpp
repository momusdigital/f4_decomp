#include "f4_common.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSPointerHandle.h"
#include "TESForm.h"
#include <intrin.h>
#include "shared/BGSPackageDataList.h"
#include "types/ActorMover.h"
#include "enums/PACK_INTERRUPT_LOCATION.h"
#include "enums/PACK_INTERRUPT_TARGET.h"

typedef int COMMAND_TYPE;

extern __declspec(thread) unsigned int etMemContextS;
extern TESPackage* CommandModeTravelPackageDO_SC_pForm;
extern unsigned char IMovementSetWarp_TypeString[];
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern float real_3f800000;

class TESPackage : public TESForm {
public:
    unsigned int flags20;
};


class ActorPackageData {
public:
    virtual ~ActorPackageData();
    BGSPackageDataList dataList;
};


class MovementData {
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4() throw();
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC() throw();
    virtual void RegisterInterface();
    virtual void v2();
    virtual MovementData* v3(void*) throw();
    virtual void UnregisterInterface();
    volatile long refCount;
    MovementControllerNPC* IncRef() throw() {
        _InterlockedIncrement(&refCount);
        return this;
    }
};

struct MemoryContext {
    unsigned int saved;
    MemoryContext(unsigned int c) throw() : saved(etMemContextS) { etMemContextS = c; }
    ~MemoryContext() throw() { etMemContextS = saved; }
};

struct ActorValueSingleton {
    void* entries[0x4f];
    ActorValueInfo* commandedActor;
};

struct Handle {
    unsigned int iBits;
    Handle() throw() {}
    Handle(const Handle& rhs) throw() : iBits(rhs.iBits) {}
};

struct OwnerVtbl {
    void* pad[9];
    void (*SetActorValue)(ActorValueOwner*, const ActorValueInfo&, float) throw();
};

struct ActorVtbl {
    void* pad[250];
    void (*PutCreatedPackage)(Actor*, TESPackage*, bool, bool, bool) throw();
};

void* AIProcess_ComputeLastTimeProcessed(AIProcess*) throw();
void Actor_EndInterruptPackage(Actor*, bool) throw();
void AIProcess_ClearCurrentPackage(AIProcess*, Actor&) throw();
void AIProcess_SetCommandPackage(AIProcess*, TESPackage*) throw();
void* TESObjectREFR_GetHandle(TESObjectREFR*, void*) throw();
void AIProcess_SetTarget(AIProcess*, Actor*, void*) throw();
bool AIProcess_StopCurrentIdle(AIProcess*, Actor&, bool, bool) throw();
void AIProcess_SetCommandType(AIProcess*, COMMAND_TYPE) throw();
void AIProcess_SetDoingCommand(AIProcess*, bool) throw();
ActorValueSingleton& BSTSingletonImplicit_ActorValue_QInstance() throw();
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(void*, TESObjectREFR*) throw();
void BGSPackageDataList_RemapInterruptData(BGSPackageDataList*, int, int, void*) throw();
ActorMover* Actor_GetCurrentActorMover(const Actor*) throw();

void Actor_InitiateCommandModeTravelPackage(Actor* self, TESObjectREFR* apRef, COMMAND_TYPE aeType) throw()
{
    MemoryContext context(0x6d);
    TESPackage* pPackage = CommandModeTravelPackageDO_SC_pForm;
    if (pPackage != 0)
    {
        MovementControllerNPC* sp = self->spMovementController.pPtr ? self->spMovementController.pPtr->IncRef() : 0;
        if (sp != 0)
        {
            MovementData* pData = sp->v3(IMovementSetWarp_TypeString);
            if (pData != 0)
                pData->d4();
        }

        AIProcess_ComputeLastTimeProcessed(self->pCurrentProcess);
        Actor_EndInterruptPackage(self, false);
        AIProcess_ClearCurrentPackage(self->pCurrentProcess, *self);

        (*(ActorVtbl**)self)->PutCreatedPackage(self, pPackage, false, true, false);

        AIProcess_SetCommandPackage(self->pCurrentProcess, pPackage);

        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
        void* hHandle = TESObjectREFR_GetHandle(apRef, &hTarget);
        AIProcess_SetTarget(self->pCurrentProcess, self, hHandle);

        AIProcess_StopCurrentIdle(self->pCurrentProcess, *self, false, true);
        AIProcess_SetCommandType(self->pCurrentProcess, aeType);
        AIProcess_SetDoingCommand(self->pCurrentProcess, true);

        ActorValueSingleton& av = BSTSingletonImplicit_ActorValue_QInstance();
        OwnerVtbl* vtbl = *(OwnerVtbl**)(ActorValueOwner*)self;
        ActorValueInfo* pInfo = av.commandedActor;
        if (aeType == 7)
            vtbl->SetActorValue(self, *pInfo, real_3f800000);
        else
            vtbl->SetActorValue(self, *pInfo, 0.0f);

        if (self->nWeaponState != 0)
            pPackage->flags20 |= 0x800000;
        else
            pPackage->flags20 &= ~0x800000;

        ActorPackageData* pDataList = self->pCurrentProcess->CurrentPackage.pData;
        if (pDataList != 0)
        {
            BGSPackageDataList* pEntry = &pDataList->dataList;
            Handle hRemap;
            if (apRef != 0 && (apRef->m_uiRefCount & 0x3ff) == 0)
                hRemap.iBits = BSUntypedPointerHandle_21_5_hNull;
            else
                BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&hRemap, apRef);
            BGSPackageDataList_RemapInterruptData(pEntry, PIT_COMMAND_TRAVEL_DESTINATION, PIL_COMMAND_TRAVEL_DESTINATION, &hRemap);
        }

        {
            MemoryContext innerContext(0x4a);
            Actor_GetCurrentActorMover(self)->ClearPath();
        }
        if (sp && _InterlockedDecrement(&sp->refCount) == 0)
            delete sp;
    }
}