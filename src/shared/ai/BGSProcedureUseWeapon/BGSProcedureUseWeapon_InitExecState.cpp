#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "shared/BGSPackageDataList.h"
#include "shared/BGSEquipIndex.h"

class Actor;
class TESPackage;
class IAIWorldLocation;
struct AITargetContext {
    Actor *pActor; TESPackage *pPackage;
    AITargetContext(Actor *actor, TESPackage *package) : pActor(actor), pPackage(package) {}
};
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    uint32_t uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *apObject) {
        T *pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
    T *m_pObject;
};

template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H {};

template <class H>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};

// src: PC_PDB_2019 0x14000ac90
template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
            spSmartPointerOut = 0;
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

// src: PC_PDB_2019 0x14000ab60
template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
public:
    BSPointerHandleSmartPointer(const typename Interface::HandleType &aHandle) {
        Interface::GetSmartPointer(aHandle, *this);
    }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceState[0xe0 - 0x30];
    TESForm *pBaseObject;
    ObjectHandle GetHandle();
};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};
struct BGSObjectInstance {
    TESForm *pObject;
    TBO_InstanceData *instanceData;
    BGSObjectInstance(TESForm *, TBO_InstanceData *);
    ~BGSObjectInstance() {
        TBO_InstanceData *data = instanceData;
        if (data && !_InterlockedDecrement(&data->refCount)) delete data;
    }
};
class TESObjectWEAP;
template <class T> struct BGSObjectInstanceT : BGSObjectInstance {
    BGSObjectInstanceT() : BGSObjectInstance(0,0) {}
};
class AIProcess;
class Actor : public TESObjectREFR {
public:
    char actorState[0x300 - 0xe8];
    AIProcess* pCurrentProcess;
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP> &) const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const;
};
struct PackageTarget {
    int GetTargType() const;
    ObjectHandle GetRef(AITargetContext &) const;
    ObjectHandle GetTargReference() const;
    int GetTargObjectType() const;
    TESForm *GetTargObject() const;
};
class IAITarget {
public:
    virtual ~IAITarget();
    virtual void AllocateLocation();
    virtual void GetAsPackageLocation();
    virtual void IsRefAtLocation();
    virtual ObjectHandle GetTargetHandle(AITargetContext &) const;
    virtual void GetObjectA();
    virtual void GetAcquireType();
    virtual void IsValidTarget();
    virtual bool HasNextTarget() const;
    virtual void AdvanceTarget();
};
struct IPackageData { virtual ~IPackageData(); unsigned flags; PackageTarget *target; };
struct BGSPackageDataTarget : IAITarget, IPackageData {};
class BGSProcedureTravelExecState;
struct BGSProcedureUseWeaponExecState {
    void *vtable, *sink;
    const IAIWorldLocation *pLocation, *pTargetLocation;
    BGSProcedureTravelExecState* pTravelExecState;
    TESForm *pWeaponObject;
    int uiWeaponType;
    ObjectHandle actorHandle, attackTarget;
};
struct BGSProcessParams { Actor *pActor; TESPackage *pPackage; BGSPackageDataList *pData; };
class BGSProcessContext {
public:
    BGSProcessParams *pPackageContext;
    BGSProcedureUseWeaponExecState *pExecState;
};
class BGSProcedureBase {
public:
    virtual ~BGSProcedureBase();
    struct ParameterArray {
        IPackageData *GetParam(unsigned, BGSPackageDataList &) const;
    } Parameters;
    void *AllocateLocation(BGSProcessContext &,unsigned,const IAIWorldLocation *&) const;
};
class BGSProcedureUseWeapon : public BGSProcedureBase {
public:
    virtual void InitExecState(BGSProcessContext &arContext) const;
};


extern int TESPackage_GetObjectTypeFromForm(TESForm *);

// src: PC_PDB_2019 0x14070ede0
void BGSProcedureUseWeapon::InitExecState(BGSProcessContext &arContext) const {
    Actor *actor = arContext.pPackageContext->pActor;
    if (!actor->pCurrentProcess) return;
    BGSProcedureUseWeaponExecState &state = *arContext.pExecState;
    if (state.pWeaponObject || state.uiWeaponType) return;
    BGSPackageDataList &data = *arContext.pPackageContext->pData;
    AllocateLocation(arContext, 0, state.pLocation);
    AITargetContext targContext(actor, arContext.pPackageContext->pPackage);
    IAITarget *targets = static_cast<BGSPackageDataTarget *>(Parameters.GetParam(2, data));
    state.actorHandle = actor->GetHandle();
    state.attackTarget = targets->GetTargetHandle(targContext);
    NiPointer<TESObjectREFR> spattackTarget;
    RefManager::GetSmartPointer(state.attackTarget, spattackTarget);
    while (!spattackTarget && targets->HasNextTarget()) {
        targets->AdvanceTarget();
        state.attackTarget = targets->GetTargetHandle(targContext);
        RefManager::GetSmartPointer(state.attackTarget, spattackTarget);
    }
    if (!state.pWeaponObject && !state.uiWeaponType) {
        TESForm *weapon = 0;
        PackageTarget *target = Parameters.GetParam(1, data)->target;
        switch (target->GetTargType()) {
        case 1:
        {
            TESForm *form = target->GetTargObject();
            if (form && form->IsBoundObject()) weapon = form;
            break;
        }
        case 2:
            state.pWeaponObject = 0;
            state.uiWeaponType = target->GetTargObjectType();
            break;
        case 6: {
            BSPointerHandleSmartPointer<RefManager> spweaponRef(target->GetTargReference());
            if (spweaponRef) {
                BGSEquipIndex weaponEquipIndex = actor->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>());
                weapon = actor->GetCurrentWeapon(weaponEquipIndex).pObject;
            }
            break;
        }
        default: {
            AITargetContext targetContext(actor, arContext.pPackageContext->pPackage);
            BSPointerHandleSmartPointer<RefManager> spweaponRef(target->GetRef(targetContext));
            if (spweaponRef) weapon = spweaponRef->pBaseObject;
        }
        }
        if (weapon) {
            state.pWeaponObject = weapon;
            state.uiWeaponType = TESPackage_GetObjectTypeFromForm(weapon);
        }
        if (!state.pWeaponObject && !state.uiWeaponType) state.uiWeaponType = 18;
    }
}
