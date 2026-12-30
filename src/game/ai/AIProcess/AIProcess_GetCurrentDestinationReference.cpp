#include "Actor.h"
#include "ActorPackage.h"
#include "types/PackageLocation.h"
#include "types/PACKAGE_DATA.h"
#include "enums/PACKAGE_PROCEDURE_TYPE.h"
template <class T> class NiPointer {
public:
    T *m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer &other) {
        if (other.m_pObject)
            other.m_pObject->IncRefCount();
        m_pObject = other.m_pObject;
    }
    NiPointer &operator=(const NiPointer &other) {
        if (m_pObject != other.m_pObject) {
            if (other.m_pObject)
                other.m_pObject->IncRefCount();
            T *old = m_pObject;
            m_pObject = other.m_pObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    void reset() {
        if (m_pObject) {
            NiPointer previous;
            previous.m_pObject = m_pObject;
            m_pObject = 0;
        }
    }
    void set(T *p) {
        if (m_pObject != p) {
            T *old = m_pObject;
            if (p)
                p->IncRefCount();
            m_pObject = p;
            if (old)
                old->DecRefCount();
        }
    }
    NiPointer &operator=(T *p) {
        if (m_pObject != p) {
            if (p)
                p->IncRefCount();
            T *old = m_pObject;
            m_pObject = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
template <class T, class Handle>
static __forceinline bool ResolveHandle(const Handle &handle, NiPointer<T> &out, ReferenceHandle *mutableHandle) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        out.set(static_cast<T *>(entry.object));
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out.m_pObject->m_uiRefCount >> 11) != index) {
            if (mutableHandle)
                mutableHandle->iBits = 0;
            out.set(0);
        }
    } else
        out.reset();
    return out.m_pObject != 0;
}
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ReferenceHandle &handle, NiPointer<TESObjectREFR> &out) {
    return ResolveHandle(handle, out, &handle);
}
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ReferenceHandle &handle, NiPointer<TESObjectREFR> &out) {
    return ResolveHandle(handle, out, 0);
}

class TESPackage : public TESForm {
public:
    bool IsInterruptPackage();
    TESObjectREFR *GetLocationReference(Actor *apActor);
    PACKAGE_DATA PackData;
    class TESPackageData *pPackData;
    PackageLocation *pPackLoc;
    char targetAndActions[0x80];
    int ePROCEDURE_TYPE;
    bool TestFlag(unsigned bit) const { return ((PackData.iPackageSpecificFlags >> bit) & 1) != 0; }
    bool UseLocation() const { return !TestFlag(2); }
};
class ExtraDataList {
public:
    TESPackage *GetPackageExtra() const;
    int GetPackageExtraIndex();
};
// GetPackageExtraTarget writes a handle to a result buffer after the receiver and returns that buffer.
extern ReferenceHandle *ExtraDataList_GetPackageExtraTarget(ExtraDataList *self, ReferenceHandle *result);
// The direct GetRunOncePackage call passes the process as its receiver.
extern TESPackage *AIProcess_GetRunOncePackage_AIProcess_MiddleHigh(AIProcess *self);
// GetCurrentPackage takes the actor as receiver. The shared class omits the method.
extern TESPackage *Actor_GetCurrentPackage(Actor const *self);
extern int *Procedure_Action[];

class AIProcess {
public:
    struct MiddleLowProcessData *pMiddleLow;
    struct MiddleHighProcessData *pMiddleHigh;
    struct HighProcessData *pHigh;
    ActorPackage CurrentPackage;
    char processData[0xbc - 0x48];
    ReferenceHandle hTarget, hGenericLocation;
    int GetRunOnceProcedureIndex() const;
    TESObjectREFR *GetCurrentDestinationReference(Actor *apActor, bool abInterrupt);
};
// src: PC_PDB_2019 0x140e29360
TESObjectREFR *AIProcess::GetCurrentDestinationReference(Actor *apActor, bool abInterrupt) {
    TESPackage *package = CurrentPackage.pPackage;
    int procedureIndex;
    if (AIProcess_GetRunOncePackage_AIProcess_MiddleHigh(this))
        procedureIndex = GetRunOnceProcedureIndex();
    else
        procedureIndex = CurrentPackage.iCurrentProcedureIndex;
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hTarget, sptarget);
    if (!abInterrupt && (!package || package->IsInterruptPackage())) {
        package = apActor->spExtraList.pPtr->GetPackageExtra();
        procedureIndex = apActor->spExtraList.pPtr->GetPackageExtraIndex();
        ReferenceHandle extraTarget;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(*ExtraDataList_GetPackageExtraTarget(apActor->spExtraList.pPtr, &extraTarget), sptarget);
    }
    if (!package || package->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_NONE)
        return 0;
    NiPointer<TESObjectREFR> spdest(sptarget);
    NiPointer<TESObjectREFR> spgenicloc;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ReferenceHandle(hGenericLocation), spgenicloc);
    TESObjectREFR *location = 0;
    switch (Procedure_Action[package->ePROCEDURE_TYPE][procedureIndex]) {
        case 26: {
            TESObjectREFR *targetRef = spdest.m_pObject;
            if (targetRef) {
                Actor *targetActor = targetRef->cFormType == 0x41 ? static_cast<Actor *>(targetRef) : 0;
                if (targetActor) {
                    TESPackage *targetPackage = Actor_GetCurrentPackage(targetActor);
                    if (targetPackage) {
                        location = targetPackage->GetLocationReference(targetActor);
                        spdest = location;
                    }
                }
            }
            break;
        }
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 12:
        case 13:
        case 14:
        case 27:
        case 29:
        case 41:
        case 43:
        case 49:
            if (package->pPackLoc)
                location = package->pPackLoc->GetLocReference();
            spdest = location;
            // Both location paths share the fallback after releasing the previous destination.
            goto fallback;
        case 46:
            if (package->UseLocation() && package->pPackLoc) {
                location = package->pPackLoc->GetLocReference();
                spdest = location;
            } else if (apActor->pCurrentProcess) {
                if (!sptarget.m_pObject) {
                    spdest = spgenicloc;
                    if (!spdest.m_pObject)
                        spdest = apActor;
                }
            }
            break;
        case 55:
            if (package->pPackLoc) {
                location = package->pPackLoc->GetLocReference();
                spdest = location;
            }
        fallback:
            if (!spdest.m_pObject) {
                if (spgenicloc.m_pObject)
                    spdest = spgenicloc;
                else {
                    if (apActor) {
                        spdest.m_pObject = apActor;
                        apActor->IncRefCount();
                    }
                }
            }
            break;
    }
    return spdest.m_pObject;
}
