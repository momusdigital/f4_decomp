// Functions of shared/ai/BGSProcedureAcquire in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "NiPointer.h"
#include "shared/AutoRegisterFactory.h"
#include "shared/BGSProcedureParamInfo.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/FactoryBase.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/IPackageData.h"
#include "shared/IProcedure.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/IProcedureTreeExecState.h"
#include "Actor.h"
#include "shared/BGSPackageDataList.h"
#include "shared/IAIWorldLocation.h"
#include "BSTSingletonImplicit.h"
#include "shared/BSPathingRequest.h"
#include "types/AIWorldLocationContext.h"
#include "types/AITargetContext.h"
#include "types/IAITarget.h"
#include "types/CustomActorPackageData.h"
#include "enums/BSContainer.h"
#include "enums/PACK_TARG_TYPE.h"

// @f4 0x1406c1a50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureAcquire_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureAcquire_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureAcquire_lambda_3917b636_operator_call

// @f4 0x1406c1aa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureAcquire_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSProcedureAcquire_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureAcquire_lambda_4b841932_operator_call

// @f4 0x1406c1b00  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureAcquire_lambda_a01fbd88_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureAcquire_lambda_a01fbd88_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureAcquire_lambda_a01fbd88_operator_call

// @f4 0x1406c1b30  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureAcquire_lambda_16185690_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureAcquire_lambda_16185690_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureAcquire_lambda_16185690_operator_call

// @f4 0x1406c1b50  shared/ai/BGSProcedureAcquire.cpp:68
namespace ns_BGSProcedureAcquire_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureAcquire@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureAcquire {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 5 for this class.
uint32_t BGSProcedureAcquire::GetNumParamsExpected()
{
    return 5;
}
}   // namespace ns_BGSProcedureAcquire_GetNumParamsExpected

// @f4 0x1406c1d80  shared/ai/BGSProcedureAcquire.cpp:302
namespace ns_BGSProcedureAcquire_Process {
class BGSProcedureAcquire {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual uint64_t InitExecState() = 0;
};
uint64_t BGSProcessContext_SetNodeFailed(uint64_t);
uint64_t BGSProcedureAcquire_ProcessHigh(uint64_t, uint64_t, uint64_t);

uint64_t BGSProcedureAcquire_Process(uint64_t self, uint64_t arContext)
{
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arContext + 0x8);
    reinterpret_cast<BGSProcedureAcquire*>(self)->InitExecState();
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2 + 0x18);
    if (!(value4 == 0)) {
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arContext);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6 + 0x300);
        if (!(value7 == 0)) {
            return BGSProcedureAcquire_ProcessHigh(self, arContext, value6);
        }
        return value5;
    }
    const uint64_t callResult2 = BGSProcessContext_SetNodeFailed(arContext);
    return callResult2;
}
}   // namespace ns_BGSProcedureAcquire_Process

// @f4 0x1406c1df0  shared/ai/BGSProcedureAcquire.cpp:76
namespace ns_BGSProcedureAcquire_InitSDM {
class BGSProcedureAcquire;

class BSFixedString {
public:
    uint64_t data;

    void Assign(const char* text);
};

struct ProcedureFactoryTable;

extern "C" BSFixedString* BSFixedString_ctor_char(BSFixedString* outStr, const char* text);
extern "C" void BSFixedString_operator_assign_2(BSFixedString* dst, const BSFixedString* src);
extern "C" void BSFixedString_dtor(BSFixedString* str);
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(
    ProcedureFactoryTable* table,
    void* entries,
    uint32_t hash,
    const BSFixedString* key,
    void* const* value,
    bool* existingOut);
extern "C" void BSTScatterTableBase_Rehash_IProcedure(ProcedureFactoryTable* table);
extern "C" int atexit_atonexit(void (*func)());

inline void BSFixedString::Assign(const char* text) {
    BSFixedString temp;
    BSFixedString_operator_assign_2(this, BSFixedString_ctor_char(&temp, text));
    BSFixedString_dtor(&temp);
}

struct ProcedureFactoryTable {
    uint8_t headerBytes[0x1818];
    void* entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager {
public:
    uint64_t headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureAcquire, IProcedure> ProcedureAcquireCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes;
extern "C" uint64_t autoRegBGSProcedureAcquire;
extern "C" uint32_t S14_BGSProcedureAcquire;
extern "C" void atexit_BGSProcedureAcquire_InitSDM_autoRegBGSProcedureAcquire();

// AutoRegisterFactory / AutoRegisterCreator  // src: RTTI
template <class Creator, class FactoryManager>
class AutoRegisterFactory {
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager> {
public:
    AutoRegisterCreator() {}
};

// RegisterProcedureAcquireFactory  // src: RTTI
void RegisterProcedureAcquireFactory() {
    BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes.Assign("Acquire");

    if ((S14_BGSProcedureAcquire & 1) == 0) {
        S14_BGSProcedureAcquire |= 1;
        void* self = new (&autoRegBGSProcedureAcquire) AutoRegisterFactory<ProcedureAcquireCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t crc;
        BSCRC32_GenerateCRC_uint64(&crc, BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes.data, 0);
        uint32_t hash = crc;
        bool existing;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes, &self, &existing)) {
            BSTScatterTableBase_Rehash_IProcedure(table);
        }
        new (&autoRegBGSProcedureAcquire) AutoRegisterCreator<BGSProcedureAcquire, ProcedureFactoryManager>();
        atexit_atonexit(&atexit_BGSProcedureAcquire_InitSDM_autoRegBGSProcedureAcquire);
    }
}
}   // namespace ns_BGSProcedureAcquire_InitSDM

// @f4 0x1406c2340  shared/ai/BGSProcedureAcquire.cpp:431
namespace ns_BGSProcedureAcquire_SubProcessSneakAndActivate {
class TESFileArray;
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    TESFileArray* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    TESObjectCELL* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    TESBoundObject* pUnknownE0;
    void* pUnknownE8;
    LOADED_REF_DATA* pUnknownF0;
    BGSInventoryList* pUnknownF8;
    ExtraDataList* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
};

class ActorState {
public:
    virtual ~ActorState();

    bool IsMoveModeSneaking() const { return DoGetMoveModeBits(0x400); }
    void SetUnknown08Bit30(bool abSet) { uiUnknown08Bit30 = abSet; }
    uint32_t GetUnknown0CBits11() const { return uiUnknown0CBits11; }

protected:
    bool DoGetMoveModeBits(unsigned short ausBits) const;

public:
    uint32_t uiUnknown08Bits0 : 30;
    uint32_t uiUnknown08Bit30 : 1;
    uint32_t uiUnknown08Bit31 : 1;
    uint32_t uiUnknown0CBits0 : 11;
    uint32_t uiUnknown0CBits11 : 3;
    uint32_t uiUnknown0CBits14 : 18;
};

class Actor : public TESObjectREFR, public ActorState {
public:
    bool IsOnMount() const;
};

namespace PowerArmor {
bool QActorInPowerArmor(const Actor& arActor);
}

class BGSProcessParams {
public:
    Actor* pUnknownActor00;
};


class BGSProcessContext {
public:
    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSProcedureAcquire {
public:
    virtual ~BGSProcedureAcquire();

protected:
    void SubProcessActivate(BGSProcessContext& arContext) const;
    void SubProcessSneakAndActivate(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x1406c2340
void BGSProcedureAcquire::SubProcessSneakAndActivate(BGSProcessContext& arContext) const {
    Actor* pActor = arContext.rParams.pUnknownActor00;
    pActor->SetUnknown08Bit30(true);
    if (pActor->GetUnknown0CBits11() == 1 &&
        (!pActor->IsMoveModeSneaking() || PowerArmor::QActorInPowerArmor(*pActor)) && !pActor->IsOnMount()) {
        SubProcessActivate(arContext);
    }
    if (arContext.bNodeDone) {
        pActor->SetUnknown08Bit30(false);
    }
}
}   // namespace ns_BGSProcedureAcquire_SubProcessSneakAndActivate

// @f4 0x1406c23e0  shared/ai/BGSProcedureAcquire.cpp:333
namespace ns_BGSProcedureAcquire_SubProcedureComplete {
class TESQuest;
class TESBoundObject;
class PackageTarget;

class BGSProcessParams {
public:
    Actor& rActor;
    TESQuest* pQuest;
    BGSPackageDataList& rPackageData;
};

class IProcedureTreeExecState {
public:
    const BSFixedString& QType() const { return vtable->qType(this); }

private:
    struct VTable {
        const void* precedingMethods[5];
        const BSFixedString& (*qType)(const IProcedureTreeExecState*);
    };
    const VTable* vtable;
};

class BGSProcessContext {
public:
    void SetNodeSucceeded();
    void SetNodeFailed();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle();

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>> class BSPointerHandle {
public:
    BSPointerHandle() : handle() {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        handle = other.handle;
        return *this;
    }

    static const BSPointerHandle BSUntypedPointerHandle_21_5_hNull;

private:
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

enum PACK_TARG_TYPE {
    kTargetReference
};

class PackageTarget {
public:
    void SetTargType(PACK_TARG_TYPE type);
    void SetTargReference(ObjectRefHandle reference);
};

class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext&) const = 0;
    virtual void ReleaseLocation(const IAIWorldLocation*) const = 0;
    virtual bool IsRefAtLocation(AIWorldLocationContext&, TESObjectREFR*) const = 0;
};

class IAITarget : public IAIWorldLocationHandle, public IPackageData {
public:
    virtual ObjectRefHandle GetRef(AITargetContext&) const = 0;
    virtual TESBoundObject* GetObjectA(AITargetContext&) const = 0;
    virtual int GetTargetType() const = 0;
    virtual bool IsValidTarget(AITargetContext&, const TESObjectREFR&) const = 0;
    virtual bool HasNext() const = 0;
    virtual void Next() = 0;
    virtual int GetCount() const = 0;
};

class BGSPackageDataRef : public IAITarget {
public:
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext&) const;
    virtual void ReleaseLocation(const IAIWorldLocation*) const;
    virtual bool IsRefAtLocation(AIWorldLocationContext&, TESObjectREFR*) const;
    virtual ObjectRefHandle GetRef(AITargetContext&) const;
    virtual TESBoundObject* GetObjectA(AITargetContext&) const;
    virtual int GetTargetType() const;
    virtual bool IsValidTarget(AITargetContext&, const TESObjectREFR&) const;
    virtual bool HasNext() const;
    virtual void Next();
    virtual int GetCount() const;

    void SetReference(const ObjectRefHandle& reference)
    {
        PackageTarget* target = packageTarget;
        target->SetTargType(kTargetReference);
        target->SetTargReference(reference);
    }

    const char* name;
    PackageTarget* packageTarget;
};

class BGSProcedureAcquireExecState : public IProcedureTreeExecState {
public:
    void ResetActivation()
    {
        acquireRef = ObjectRefHandle::BSUntypedPointerHandle_21_5_hNull;
        targetObject = 0;
        targetType = 0;
        activateState = 0;
        activateTarget.SetReference(ObjectRefHandle::BSUntypedPointerHandle_21_5_hNull);
    }

    unsigned int remainingCount;
    ObjectRefHandle acquireRef;
    unsigned int targetType;
    TESBoundObject* targetObject;
    IProcedureTreeExecState* activateState;
    BGSPackageDataRef activateTarget;
};

void* PackageDataArray_GetAt(void*, unsigned int, void*);

class BGSProcedureBase {
public:
    virtual ~BGSProcedureBase();

protected:
    class ParameterArray {
    public:
        IPackageData* GetParam(unsigned int index, BGSPackageDataList& data) const
        {
            return static_cast<IPackageData*>(
                PackageDataArray_GetAt(const_cast<ParameterArray*>(this), index, &data));
        }

    private:
        BSTArrayHeapAllocator allocator;
        BSTArrayBase count;
        bool usesDataUIDs;
    } parameters;

    template <class T> T* GetParam(BGSProcessContext& context, unsigned int index) const
    {
        return static_cast<T*>(parameters.GetParam(index, context.rParams.rPackageData));
    }
};

struct Owner;
void* ScatterTableFindValue(Owner*, const uint64_t&);

template <class T> struct IBSTCreator {
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
    virtual void Recycle(T* object) const = 0;
};


template <class Key, class Creator, unsigned int InlineCapacity, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, InlineCapacity, Singleton>> {
public:
    template <class T> static void Recycle(T* object)
    {
        const Key& name = object->QType();
        BSTFactoryManager& factory = BSTFactoryManager::QInstance();
        const Creator* creator = static_cast<const Creator*>(ScatterTableFindValue(
            reinterpret_cast<Owner*>(&factory), reinterpret_cast<const uint64_t&>(name.pData)));
        if (creator)
            creator->Recycle(object);
    }
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit>
    BGSProcedureTreeExecStateFactory;

class BGSProcedureAcquire : public BGSProcedureBase {
protected:
    void SubProcedureComplete(BGSProcessContext& context, bool succeeded) const;
};

// src: PC_PDB_2019 0x1406c23e0
void BGSProcedureAcquire::SubProcedureComplete(BGSProcessContext& arContext, bool abAcquired) const
{
    BGSProcedureAcquireExecState& state = static_cast<BGSProcedureAcquireExecState&>(arContext.rExecState);
    IAITarget* target = GetParam<IAITarget>(arContext, 0);
    const unsigned int count = target->GetCount();
    if (abAcquired && count >= state.remainingCount) {
        state.remainingCount = 0;
        arContext.SetNodeSucceeded();
    } else {
        if (abAcquired)
            state.remainingCount -= count;
        if (target->HasNext())
            target->Next();
        else
            arContext.SetNodeFailed();
    }

    if (state.activateState)
        BGSProcedureTreeExecStateFactory::Recycle(state.activateState);
    state.ResetActivation();
}
}   // namespace ns_BGSProcedureAcquire_SubProcedureComplete

// @f4 0x1406c24f0  shared/ai/BGSProcedureAcquire.cpp:559
namespace ns_BGSProcedureAcquireExecState_ctor {
struct BGSProcedureAcquireExecState;

class TESBoundObject;
class BGSProcedureActivateExecState;
struct BGSProcedureAcquireExecState
{
    void* m0; // +0x0
    int uiAcquireCount; // +0x8
    int hAcquireRef; // +0xc
    int uiAcquireType; // +0x10
    uint8_t pad14[0x4];
    TESBoundObject* pAcquireObject; // +0x18
    BGSProcedureActivateExecState* pActivateExecState; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
};

extern int BSUntypedPointerHandle_21_5_hNull;
extern unsigned char BGSPackageDataRef_vftable_IAIWorldLocationHandle[];
extern unsigned char BGSPackageDataRef_vftable_IPackageData[];
extern unsigned char BGSProcedureAcquireExecState_vftable[];
void BGSPackageDataPointerTemplate_ctor_IAITarget(void*);

BGSProcedureAcquireExecState* BGSProcedureAcquireExecState_ctor(BGSProcedureAcquireExecState* apArg1)
{
    apArg1->uiAcquireCount = 0x7fffffff;
    (&apArg1->m0)[0] = BGSProcedureAcquireExecState_vftable;
    apArg1->hAcquireRef = BSUntypedPointerHandle_21_5_hNull;
    apArg1->uiAcquireType = 0;
    apArg1->pAcquireObject = 0;
    apArg1->pActivateExecState = 0;
    BGSPackageDataPointerTemplate_ctor_IAITarget(&apArg1->m28);
    apArg1->m28 = BGSPackageDataRef_vftable_IAIWorldLocationHandle;
    apArg1->m30 = BGSPackageDataRef_vftable_IPackageData;
    return apArg1;
}
}   // namespace ns_BGSProcedureAcquireExecState_ctor

// @f4 0x1406c2560  shared/ai/BGSProcedureAcquire.cpp:635
namespace ns_BGSProcedureAcquireExecState_dtor {
struct BGSPackageDataRef
{
	char data[0x8];
};

struct BGSProcedureAcquireExecState
{
	void** pVtable;
	char pad08[0x20];
	BGSPackageDataRef TargetWrapper;
};
extern void* BGSProcedureAcquireExecState_vftable[];
void BGSProcedureAcquireExecState_RecycleChildren(BGSProcedureAcquireExecState* apThis);
void BGSPackageDataPointerTemplate_dtor_IAITarget(void* apThis);
extern void* IProcedureTreeExecState_vftable[];

void BGSProcedureAcquireExecState_dtor(BGSProcedureAcquireExecState* apThis)
{
	apThis->pVtable = BGSProcedureAcquireExecState_vftable;
	BGSProcedureAcquireExecState_RecycleChildren(apThis);
	BGSPackageDataPointerTemplate_dtor_IAITarget(&apThis->TargetWrapper);
	apThis->pVtable = IProcedureTreeExecState_vftable;
}
}   // namespace ns_BGSProcedureAcquireExecState_dtor

// @f4 0x1406c25a0  shared/ai/BGSProcedureAcquire.cpp:620
struct Arg1;
struct Type1_0;

struct Arg1
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x130];
	unsigned int u130;
};

void BGSProcedureAcquireExecState_CleanUp(void*, Arg1* apArg1)
{
	Type1_0* v0 = apArg1->p0;
	apArg1->p0->u130 = apArg1->p0->u130 & 0xbfffffff;
}

// @f4 0x1406c25c0  shared/ai/BGSProcedureAcquire.cpp:645
namespace ns_BGSProcedureAcquireExecState_RecycleChildren {
struct BGSProcedureAcquireExecState;
struct BGSProcedureActivateExecState;
struct Object3;

class TESBoundObject;
struct BGSProcedureAcquireExecState
{
    uint8_t pad0[0x18];
    TESBoundObject* pAcquireObject; // +0x18
    BGSProcedureActivateExecState* pActivateExecState; // +0x20
};

struct BGSProcedureActivateExecState
{
    virtual void unk0();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual void* QType();
};

struct Object3
{
    virtual void unk0();
    virtual void Create();
    virtual void* Destroy(void*);
};

Object3* BSTFactoryManager_GetFactory_IProcedureTreeExecState(void*, void*);
void* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();

void BGSProcedureAcquireExecState_RecycleChildren(BGSProcedureAcquireExecState* apArg1)
{
    BGSProcedureActivateExecState* value = apArg1->pActivateExecState;
    apArg1->pAcquireObject = 0;
    if (value != 0)
    {
        void* result = value->QType();
        void* result2 = BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
        Object3* result3 = (Object3*)(BSTFactoryManager_GetFactory_IProcedureTreeExecState(result2, result));
        if (result3 != 0)
        {
            result3->Destroy(value);
        }
    }
    apArg1->pActivateExecState = 0;
}
}   // namespace ns_BGSProcedureAcquireExecState_RecycleChildren

// @f4 0x1406c2a60  shared/ai/BGSProcedureAcquire.cpp:565
namespace ns_BGSProcedureAcquireExecState_SaveGame {
// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct ObjectRefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline ObjectRefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    ObjectRefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref.m_pointer);
    return ref;
}

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = value;
                const uint32_t size = m_size + sizeof(T);
                if (size > m_capacity)
                    ExpandBuffer(size);
                *(T*)(m_buffer + m_size) = copy;
                m_size = size;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};



// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_uiRefCount);
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void DoWriteNumericID();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void PathingStreamSaveGame_ctor(BGSSaveGameBuffer* buffer);                // constructor
    void PathingStreamSaveGame_dtor();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};



// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual void QType();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
};

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm
{
};

// src: RTTI (BGSProcedureActivateExecState)
class BGSProcedureActivateExecState : public IProcedureTreeExecState
{
};

// src: PC_PDB_2019 (BGSPackageDataRef)
struct BGSPackageDataRef
{
    uint8_t pad00[0x20];
};

// src: PC_PDB_2019 (BGSProcedureAcquireExecState)
class BGSProcedureAcquireExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    uint32_t uiAcquireCount;                                // 08
    ObjectRefHandle hAcquireRef;                            // 0c
    uint32_t uiAcquireType;                                 // 10
    TESBoundObject* pAcquireObject;                         // 18
    BGSProcedureActivateExecState* pActivateExecState;      // 20
    BGSPackageDataRef TargetWrapper;                        // 28
};

// src: PC_PDB_2019 0x1406c2a60
void BGSProcedureAcquireExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData)
{
    bool bactivateExecState = pActivateExecState != 0;
    apSaveGameBuffer->Write(uiAcquireCount);
    ObjectRefPointer ref = LookupRef(hAcquireRef);
    apSaveGameBuffer->SaveFormID(ref.m_pointer, 0);
    if (ref.m_pointer)
        ref.m_pointer->DecRefCount();
    apSaveGameBuffer->Write(uiAcquireType);
    apSaveGameBuffer->SaveFormID(pAcquireObject, 0);
    apSaveGameBuffer->Write(bactivateExecState);
    if (bactivateExecState)
        pActivateExecState->SaveGame(apSaveGameBuffer, apCustomData);
}
}   // namespace ns_BGSProcedureAcquireExecState_SaveGame

// @f4 0x1406c2b90  shared/ai/BGSProcedureAcquire.cpp:583
namespace ns_BGSProcedureAcquireExecState_LoadGame {
class CustomActorPackageData;
class L2B90Loader;

// src: RTTI .?AVTESBoundObject@@ (a TESForm)
class TESBoundObject : public TESForm {
};

// An object made by a factory: slot 7 (vtable offset 0x38) loads it.
class BGSProcedureActivateExecState {
public:
    virtual void Unk00();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual void QType();
    virtual void SaveGame();
    virtual void Load(L2B90Loader* loader, void* unk);  // 7
};

// A factory filed in the registry: slot 1 makes an object.
class L2B90Factory {
public:
    virtual void Unk00();
    virtual BGSProcedureActivateExecState* Create();  // 1
};

// One registry entry (24 bytes): its key, factory and chain link.
struct L2B90Entry {
    const void* key;            // 00
    L2B90Factory* factory;      // 08
    L2B90Entry* next;           // 10
};

// The procedure handler registry.
struct L2B90Registry {
    char unk0000[0x0C];          // 0000
    uint32_t capacity;           // 000C
    char unk0010[0x08];          // 0010
    L2B90Entry* sentinel;        // 0018
    char unk0020[0x1800];        // 0020
    L2B90Entry* entries;         // 1820
};

// The data loaded here.
struct BGSProcedureAcquireExecState {
    char unk00[0x08];            // 00
    uint32_t uiAcquireCount;              // 08
    uint32_t hAcquireRef;             // 0C
    uint32_t uiAcquireType;              // 10
    char unk14[0x04];            // 14
    TESBoundObject* pAcquireObject;      // 18
    BGSProcedureActivateExecState* pActivateExecState;      // 20
};

// A pooled type name.
struct L2B90Name {
    void* data;
};

extern L2B90Name BGSTypedItem_TypeName_BGSProcedureActivateExecState;  // the registered type name

void BGSLoadGameBuffer_LoadDataEndian(L2B90Loader* loader, void* value, uint32_t size, uint32_t count);  // reads raw values
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(L2B90Loader* loader, uint32_t* handle);                           // reads a reference handle
void BGSLoadGameBuffer_LoadFormID(L2B90Loader* loader, uint32_t* formID);                           // reads a form id
TESForm* TESForm_GetFormByNumericID(uint32_t formID);                                             // looks a form up
L2B90Registry* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();                                                      // the handler registry
void BSCRC32_GenerateCRC_uint64(uint32_t* result, const void* key, uint32_t seed);               // hashes a key

// The registry entry filed under a key, or NULL.
__forceinline L2B90Entry* L2B90Find(L2B90Registry* registry, const L2B90Name& key)
{
    L2B90Entry* found = NULL;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key.data, 0);
    L2B90Entry* entries = registry->entries;
    if (entries) {
        L2B90Entry* entry = &entries[hash & (registry->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key.data) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != registry->sentinel);
        }
    }
    return found;
}

// Makes an object through the factory registered under a name, or returns NULL.
__forceinline BGSProcedureActivateExecState* L2B90Make(L2B90Registry* registry, const L2B90Name& name)
{
    BGSProcedureActivateExecState* object = NULL;
    L2B90Entry* entry = L2B90Find(registry, name);
    if (entry && entry->factory) {
        object = entry->factory->Create();
    }
    return object;
}

// src: reasoned name (loads procedure data; the real name is not known yet).
// Reads the data's values, handle and bound object; when the save says it had a procedure object, makes one of the
// registered type and lets it load itself.
void BGSProcedureAcquireExecState_LoadGame(BGSProcedureAcquireExecState* data, L2B90Loader* apLoadGameBuffer, CustomActorPackageData* apCustomData)
{
    bool hasProcedure = false;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->uiAcquireCount, 4, 4);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &data->hAcquireRef);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->uiAcquireType, 4, 4);
    {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &formID);
        data->pAcquireObject = dynamic_cast<TESBoundObject*>(TESForm_GetFormByNumericID(formID));
    }
    data->pActivateExecState = NULL;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &hasProcedure, 1, 1);
    if (hasProcedure) {
        data->pActivateExecState = L2B90Make(BSTSingletonImplicit_QInstance_IProcedureTreeExecState(), BGSTypedItem_TypeName_BGSProcedureActivateExecState);
        data->pActivateExecState->Load(apLoadGameBuffer, apCustomData);
    }
}
}   // namespace ns_BGSProcedureAcquireExecState_LoadGame

// @f4 0x1406c2cf0  shared/ai/BGSProcedureAcquire.cpp:604
namespace ns_BGSProcedureAcquireExecState_InitLoadGame {
extern "C" void PackageTarget_SetTargType(void* self, uint32_t value);
extern "C" void PackageTarget_SetTargReference_BSPointerHandle(void* self, void* value);
extern "C" void BGSProcedureActivateExecState_SetExternalTarget(void* self, void* value);

class BGSProcedureActivateExecState;
class PackageTarget;
struct BGSProcedureAcquireExecState {
    uint8_t unk00[0xc];
    uint32_t hAcquireRef;
    uint8_t unk10[0x10];
    BGSProcedureActivateExecState* pActivateExecState;
    uint8_t unk28[0x18];
    PackageTarget* TargetWrapper_Pointer;
};

extern "C" void BGSProcedureAcquireExecState_InitLoadGame(BGSProcedureAcquireExecState* self)
{
    void* rbx = self->TargetWrapper_Pointer;
    PackageTarget_SetTargType(rbx, PTT_REFERENCE);
    uint32_t value = self->hAcquireRef;
    PackageTarget_SetTargReference_BSPointerHandle(rbx, &value);
    void* p = self->pActivateExecState;
    if (p != nullptr) {
        BGSProcedureActivateExecState_SetExternalTarget(p, &self->unk28);
    }
}
}   // namespace ns_BGSProcedureAcquireExecState_InitLoadGame

// @f4 0x1406c2d50  shared/ai/BGSProcedureAcquire.cpp:657
namespace ns_UnitTestBGSProcedureAcquire {
struct LocalBSFixedString {
    const char* data;
};

struct Obj {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct Val {
    void** vtbl;
    Obj* GetObj() {
        typedef Obj* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct Entry {
    const char* key;
    Val* val;
    Entry* next;
};

extern "C" {
    extern LocalBSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes;
    void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const char* key, uint32_t seed);
}

struct Table {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    Entry* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    Entry* entries;

    Entry* Find(uint32_t h, const LocalBSFixedString& key) {
        Entry* res = 0;
        if (entries) {
            Entry* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" Table* BSTSingletonImplicit_QInstance_IProcedure();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry() {
    Table* tbl = BSTSingletonImplicit_QInstance_IProcedure();
    const LocalBSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes;
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, k.data, 0);
    Entry* found = tbl->Find(h, k);
    if (found && found->val) {
        Obj* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace ns_UnitTestBGSProcedureAcquire

// @f4 0x1406c2e10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureAcquire_lambda_4eb79e91_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureAcquire_lambda_4eb79e91_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureAcquire_lambda_4eb79e91_operator_call

// @f4 0x1406c2e90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureAcquire_lambda_6fd5f901_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureAcquire_lambda_6fd5f901_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureAcquire_lambda_6fd5f901_operator_call

// @f4 0x1406c2f40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureAcquire_lambda_7ba7a750_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureAcquire_lambda_7ba7a750_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureAcquire_lambda_7ba7a750_operator_call

// @f4 0x1406c2f60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureAcquire_lambda_7ba7a750_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureAcquire_lambda_7ba7a750_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureAcquire_lambda_7ba7a750_helper_func_cdecl

// @f4 0x1406c2fb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureAcquire_lambda_d34d70f1_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSProcedureAcquire_lambda_d34d70f1_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureAcquire_lambda_d34d70f1_operator_call

// @f4 0x1406c3000  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureAcquire_lambda_d34d70f1_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1406c3080  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureAcquire_lambda_130e9b4b_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureAcquire_lambda_130e9b4b_operator_call

// @f4 0x1406c30c0  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureAcquire_lambda_a5094439_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureAcquire_lambda_a5094439_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureAcquire_lambda_a5094439_operator_call

// @f4 0x1406c3100  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureAcquire_lambda_3d375df3_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureAcquire_lambda_3d375df3_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureAcquire_lambda_3d375df3_operator_call

// @f4 0x1406c3140  shared/ai/BGSProcedure.h:180
namespace ns_BGSProcedureBase_GetParam_IAITarget {

void* PackageDataArray_GetAt(void* array, uint32_t index, void* package);

// What a procedure runs with.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BGSProcessContext {
    struct Data {
        uint8_t pad00[0x10];
        void* package;  // src: reasoned
    };

    Data* data;
};

// A package procedure.  src: modding community (Buffout 4 PDB)
class BGSProcedureBase {
public:
    template <class T>
    T* GetParam(BGSProcessContext& context, uint32_t index);

    void* vtable;  // src: reasoned
    uint8_t parameters[8];  // src: reasoned
};

// One parameter as a target (the target interface sits 8 bytes into the parameter object).  src: modding community
// (Buffout 4 PDB, name); body src: reasoned
template <>
IAITarget* BGSProcedureBase::GetParam<IAITarget>(BGSProcessContext& context, uint32_t index)
{
    void* package = context.data->package;
    void* parameter = PackageDataArray_GetAt(parameters, index, package);
    if (parameter) {
        return reinterpret_cast<IAITarget*>(static_cast<uint8_t*>(parameter) - 8);
    }
    return 0;
}
}   // namespace ns_BGSProcedureBase_GetParam_IAITarget

// @f4 0x1406c3170  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureAcquire {
class BGSProcedureAcquire;


template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

    void* dispatch;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const BSFixedString& key)
    {
        void* factory = this;
        Manager::BSTSingletonImplicit_QInstance_IProcedure()->factories.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(key, factory);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, Manager>
{
public:
    AutoRegisterCreator(const BSFixedString& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, Manager>(key)
    {
    }

    AutoRegisterCreator* AutoRegisterCreator_ctor_BGSProcedureAcquire(const BSFixedString& key);
};

typedef AutoRegisterCreator<BGSProcedureAcquire,
    BSTCreateFactoryManager<BSFixedString, IProcedure, 256> > AcquireCreator;

template <>
AcquireCreator* AcquireCreator::AutoRegisterCreator_ctor_BGSProcedureAcquire(const BSFixedString& arIdentifier)
{
    this->AutoRegisterCreator::AutoRegisterCreator(arIdentifier);
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureAcquire

// @f4 0x1406c31c0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureAcquire {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedureAcquire;

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureAcquire(AutoRegisterFactory* object, void* aIdentifier) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedureAcquire;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, aIdentifier, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureAcquire

// @f4 0x1406c3210
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureAcquireParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureAcquireParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray {
    ParamArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParameterArray {
    ParameterArray() { bPointerMode = false; }

    ParamArray ParametersA;  // 00
    bool                 bPointerMode;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray  params;  // 08
    uint32_t             uiFlags;   // 28
    uint64_t             pFlagOverrides;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureAcquireParamTypes_ctor

// @f4 0x1406c3270  bscore/BSTArray.inl:56
namespace ns_BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_ctor_uint {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1024_vftable;

struct BSTSmallArrayHeapAllocator {
    uint32_t capacity;
    uint32_t pad04;
    uint64_t unk08[0x7f];
    uint64_t unk400;
    BSTArrayBase array;
};

struct Functor {
    void* vtable;
    void* allocator;
};

extern "C" BSTSmallArrayHeapAllocator* BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_ctor_uint(BSTSmallArrayHeapAllocator* self, uint32_t aiReserveSize)
{
    self->capacity = 0x80000000U;
    BSTArrayBase_ctor(&self->array);
    Functor functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1024_vftable;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(&self->array, &functor, aiReserveSize, 8);
    return self;
}
}   // namespace ns_BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_ctor_uint

// @f4 0x1406c32f0  bscore/BSTSmallArray.inl:141
namespace ns_BSTSmallArray_TESFaction_128_ctor_uint {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1024_vftable;

struct BSTSmallArrayHeapAllocator {
    uint32_t capacity;
    uint32_t pad04;
    uint64_t unk08[0x7f];
    uint64_t unk400;
    BSTArrayBase array;
};

struct Functor {
    void* vtable;
    void* allocator;
};

extern "C" BSTSmallArrayHeapAllocator* BSTSmallArray_TESFaction_128_ctor_uint(BSTSmallArrayHeapAllocator* self, uint32_t auiReserveSize)
{
    self->capacity = 0x80000000U;
    BSTArrayBase_ctor(&self->array);
    Functor functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1024_vftable;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(&self->array, &functor, auiReserveSize, 8);
    return self;
}
}   // namespace ns_BSTSmallArray_TESFaction_128_ctor_uint

// @f4 0x1406c3360  shared/ai/BGSProcedureAcquire.h:56
namespace ns_BGSProcedureAcquire_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureAcquire)



void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct ParameterArray
{
    ParameterArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : Parameters_bPointerMode(false)
    {
    }
    virtual ~BGSProcedureBase();

    ParameterArray unknown08;
    bool Parameters_bPointerMode;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureAcquire : public BGSProcedureBase
{
public:
    BGSProcedureAcquire();
};

BGSProcedureAcquire::BGSProcedureAcquire()
{
}
}   // namespace ns_BGSProcedureAcquire_ctor

// @f4 0x1406c3440
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureAcquire {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureAcquire, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureAcquire_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureAcquire

// @f4 0x1406c3490
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureAcquire {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureAcquire(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedure_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureAcquire

// @f4 0x1406c34e0
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureAcquireParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureAcquireParamTypes(void* apArg1, int apArg2)
{
    BGSProcedureBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureAcquireParamTypes

// @f4 0x1406c3540
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureAcquireExecState {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedureAcquireExecState(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureAcquireExecState

// @f4 0x1406c3590

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureAcquire, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureAcquire_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}

// @f4 0x1406c35e0
namespace ns_BGSProcedureAcquire_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureAcquire, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureAcquire
{
public:
	virtual ~BGSProcedureAcquire() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureAcquire_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureAcquire::BGSProcedureAcquire_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureAcquire::~BGSProcedureAcquire();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureAcquire_scalar_deleting_dtor

// @f4 0x1406c3640
namespace ns_BGSProcedureAcquireExecState_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BGSProcedureAcquireExecState_vftable[];
extern uint8_t IProcedureTreeExecState_vftable[];
void BGSProcedureAcquireExecState_RecycleChildren(void* ptr);
void BGSPackageDataPointerTemplate_dtor_IAITarget(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BGSProcedureAcquireExecState_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = BGSProcedureAcquireExecState_vftable;
    BGSProcedureAcquireExecState_RecycleChildren(self);
    BGSPackageDataPointerTemplate_dtor_IAITarget(reinterpret_cast<uint8_t*>(self) + 40);
    self[0] = IProcedureTreeExecState_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BGSProcedureAcquireExecState_scalar_deleting_dtor

// @f4 0x1406c3760  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureAcquire_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406c3780  shared/ai/BGSProcedure.h:354
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureAcquireParamTypes {
extern const BGSProcedureParamInfo kProcedureAcquireParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureAcquireParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureAcquireParamTypes_2[iparamIndex].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureAcquireParamTypes

// @f4 0x1406c37a0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_InitialReserve {
// A small-buffer heap allocator: a flag/capacity word, then a block that is
// either the heap pointer or the N bytes of inline storage.  src: RTTI (the
// class key of the allocator functor's vtable)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t flags;      // 0x00
    uint32_t capacity;   // 0x04
    union {
        void* data;      // 0x08, when the block lives on the heap
        char buffer[N];  // 0x08, otherwise
    };
};

// An 8-byte-element array whose allocator is stored first and whose element
// count follows it.  src: reasoned name (0x410-byte array object)
struct SmallPointerArray {
    BSTSmallArrayHeapAllocator<0x400> alloc;   // 0x00
    BSTArrayBase base;                         // 0x408
};

extern "C" bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor,
                              uint32_t capacity, uint32_t itemSize);

// Reserves room for capacity pointers in the array's small-buffer allocator.
// src: reasoned name (array reservation)
void SmallPointerArray_Reserve(SmallPointerArray* self, uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x400> > functor(&self->alloc);
    BSTArrayBase_InitialReserve(&self->base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_InitialReserve

// @f4 0x1406c37e0  shared/ai/BGSProcedure.h:342
extern const BGSProcedureParamInfo kProcedureAcquireParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureAcquireParamTypes(const void*, uint32_t index)
{
    return kProcedureAcquireParamTypes_2[index].name;
}

// @f4 0x1406c3800  shared/ai/BGSProcedure.h:336
namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureAcquireParamTypes {
extern "C" {
    extern void* kProcedureAcquireParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureAcquireParamTypes(void* unused_rcx, uint32_t iparamIndex) {
    uint64_t index = (uint64_t)iparamIndex * 3;
    return kProcedureAcquireParamTypes_0_pTypeCheck[index];
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureAcquireParamTypes

// @f4 0x1406c3820  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureAcquireParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureAcquireParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureAcquireParamTypes_0_pTypeCheck.
// src: reasoned (name unknown)
class IPackageDataTypeCheck {
public:
    virtual void Unk00();
    virtual void GetTypeName();  // 08
};

struct Entry {
    IPackageDataTypeCheck* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry kProcedureAcquireParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureAcquireParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureAcquireParamTypes(uint32_t iparamIndex)
{
    kProcedureAcquireParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureAcquireParamTypes

// @f4 0x1406c3840  shared/ai/BGSProcessContext.h:250
struct BGSProcessContext {
    uint64_t rParams;
    uint64_t rExecState;
    uint8_t bNodeDone;
    unsigned int QIsNodeDone();
};

unsigned int BGSProcessContext::QIsNodeDone() {
    return bNodeDone;
}

// @f4 0x1406c3850  shared/ai/BGSProcessContext.h:251
namespace ns_BGSProcessContext_QNodeSucceeded {
struct BGSProcessContext {
    uint64_t rParams;
    uint64_t rExecState;
    uint8_t bNodeDone;
    uint8_t bNodeSucceeded;
    unsigned int QNodeSucceeded();
};

unsigned int BGSProcessContext::QNodeSucceeded() {
    return bNodeSucceeded;
}
}   // namespace ns_BGSProcessContext_QNodeSucceeded

// @f4 0x1406c3860  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureAcquireParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureAcquireParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureAcquireParamTypes_QType

// @f4 0x1406c3870  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedureAcquireExecState_IProcedureTreeExecState_QType {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureAcquireExecState;

class BGSProcedureAcquireExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureAcquireExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureAcquireExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureAcquireExecState;
}
}   // namespace ns_BGSTypedItem_BGSProcedureAcquireExecState_IProcedureTreeExecState_QType

// @f4 0x1406c3880  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureAcquireParamTypes_QTypeS {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes[];

void* BGSProcedureTyped_BGSProcedureBase_kProcedureAcquireParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureAcquireParamTypes_QTypeS

// @f4 0x1406c3890  shared/ai/IAITarget.h:56
// Reads the pointer the object keeps at offset 0; no other part of the type is visible here.
void* AITargetContext_QUser(void** object)
{
    return *object;
}

// @f4 0x142a57d10  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureAcquire {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureAcquire();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureAcquire() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureAcquire);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureAcquire

// @f4 0x142a57d40  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureAcquire(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a57d50  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureAcquire;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureAcquire(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureAcquire);
}

// @f4 0x142a57d60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureAcquire {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureAcquire;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureAcquire(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureAcquire);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureAcquire

// @f4 0x142a57d70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureAcquire {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureAcquire;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureAcquire(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureAcquire);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureAcquire

// @f4 0x142a57d80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureAcquire {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureAcquire;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureAcquire(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureAcquire);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureAcquire

// @f4 0x142a57d90  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes_BGSProcedureAcquire {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes_BGSProcedureAcquire();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes_BGSProcedureAcquire() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes_BGSProcedureAcquire);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes_BGSProcedureAcquire

// @f4 0x142a57db0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureAcquire {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureAcquire();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureAcquire() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureAcquire);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureAcquire

// @f4 0x142a57dd0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureAcquire {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureAcquire();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureAcquire() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureAcquire);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureAcquire

// @f4 0x142a57df0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureAcquire {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureAcquire();
extern uint64_t BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureAcquire() {
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureAcquire);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureAcquire

// @f4 0x142a57e10  shared/ai/BGSTypedItem.h:57
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureAcquireExecState_BGSProcedureAcquire();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureAcquireExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureAcquireExecState_BGSProcedureAcquire() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureAcquireExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureAcquireExecState_BGSProcedureAcquire);
}

// @f4 0x142a57e30  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureAcquire {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureAcquire();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureActivateExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureAcquire() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureActivateExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureAcquire);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureAcquire

// @f4 0x142a57e50  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureAcquire {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureAcquire();
extern uint64_t BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureAcquire() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureAcquire);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureAcquire

// @f4 0x142a57e70  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureAcquire {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureAcquire();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeProcedure;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureAcquire() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureAcquire);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureAcquire

// @f4 0x142a57e90  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire();
extern uint64_t BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire

// @f4 0x142a57eb0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureAcquire {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureAcquire();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureAcquire() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureAcquire);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureAcquire

// @f4 0x142a57ed0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire();
extern uint64_t BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire

// @f4 0x142a57ef0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureAcquire {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureAcquire();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureAcquire() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureAcquire);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureAcquire

// @f4 0x142a57f10  shared/ai/BGSTypedItem.h:57
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureAcquire();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureAcquire() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureAcquire);
}

// @f4 0x142a57f30  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureAcquire {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureAcquire();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureAcquire() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureAcquire);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureAcquire

// @f4 0x142a57f50  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire {
extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[8];
void BSFixedString_ctor(void* str);
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire();
int atexit_atonexit(void (*fn)());

// Constructs a global string and registers its exit-time destructor.
int init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire

// @f4 0x142a57f70  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureAcquire {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureAcquire();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureAcquire() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureAcquire);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureAcquire

// @f4 0x142a57f90  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedureAcquire {
extern float DEG_1_BGSProcedureAcquire;
extern float real_41700000;
extern float DEG_15_BGSProcedureAcquire;

void init_DEG_15_BGSProcedureAcquire()
{
	DEG_15_BGSProcedureAcquire = real_41700000 * DEG_1_BGSProcedureAcquire;
}
}   // namespace ns_init_DEG_15_BGSProcedureAcquire

// @f4 0x142a57fb0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureAcquire {
extern float DEG_TO_RAD_BGSProcedureAcquire;
extern float DEG_1_BGSProcedureAcquire;

void init_DEG_1_BGSProcedureAcquire()
{
    DEG_1_BGSProcedureAcquire = DEG_TO_RAD_BGSProcedureAcquire;
}
}   // namespace ns_init_DEG_1_BGSProcedureAcquire

// @f4 0x142a57fd0  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureAcquire {
extern unsigned char EmptyIdentifierSC_BGSProcedureAcquire[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureAcquire()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureAcquire, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureAcquire

// @f4 0x142a57fe0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureAcquire {
extern float fHk2BSScaleSC_BGSProcedureAcquire;
extern float fBS2HkScaleSC_BGSProcedureAcquire;

float init_bhkConvert_fBS2HkScaleSC_BGSProcedureAcquire()
{
    fBS2HkScaleSC_BGSProcedureAcquire = 1.0f / fHk2BSScaleSC_BGSProcedureAcquire;
    return 1.0f / fHk2BSScaleSC_BGSProcedureAcquire;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureAcquire

// @f4 0x142a58000  bspathfinding/MovementDefines.h:247
extern float DEG_15_BGSProcedureAcquire;
extern float fMaxAngleToConsiderForwardC_BGSProcedureAcquire;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureAcquire()
{
    fMaxAngleToConsiderForwardC_BGSProcedureAcquire = DEG_15_BGSProcedureAcquire;
}

// @f4 0x142a58020  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureAcquire {
extern float DEG_15_BGSProcedureAcquire;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureAcquire;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureAcquire()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureAcquire = DEG_15_BGSProcedureAcquire;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureAcquire

// @f4 0x142a58040  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureAcquire {
extern float DEG_1_BGSProcedureAcquire;
extern float fSmallAngleS_BGSProcedureAcquire;

void init_Movement_Constants_fSmallAngleS_BGSProcedureAcquire()
{
    fSmallAngleS_BGSProcedureAcquire = DEG_1_BGSProcedureAcquire;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureAcquire

// @f4 0x142a58060  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureAcquire {
extern float DEG_1_BGSProcedureAcquire;
extern float fSmallAngleSpeedS_BGSProcedureAcquire;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureAcquire()
{
    fSmallAngleSpeedS_BGSProcedureAcquire = DEG_1_BGSProcedureAcquire;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureAcquire

// @f4 0x142a58080  shared/ai/BGSProcedureAcquire.cpp:60
namespace ns_init_kProcedureAcquireParamTypes {
class IAITarget;
class BGSPackageDataRef;
class BGSPackageDataInt;
class BGSPackageDataBool;

void atexit_atonexit(void (*fn)());

template <class T, class U>
class BGSPackageDataTypeCheck {
public:
    virtual ~BGSPackageDataTypeCheck() {}
};

struct PackageDataEntry {
    void* typeCheck;
    bool isOptional;
    const char* name;
};

extern PackageDataEntry kProcedureAcquireParamTypes_0_pTypeCheck;
extern PackageDataEntry kProcedureAcquireParamTypes_1_pTypeCheck;
extern PackageDataEntry kProcedureAcquireParamTypes_2_pTypeCheck;
extern PackageDataEntry kProcedureAcquireParamTypes_3_pTypeCheck;
extern PackageDataEntry kProcedureAcquireParamTypes_4_pTypeCheck;

extern BGSPackageDataTypeCheck<IAITarget, BGSPackageDataRef> BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
extern unsigned BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
extern BGSPackageDataTypeCheck<BGSPackageDataInt, BGSPackageDataInt> BGSPackageDataTypeCheck_Instance_BGSPackageDataInt;
extern unsigned BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt;
extern BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool> BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern unsigned BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef_address();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataInt_address();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool_address();

template <class T>
static T* Init(T& inst, unsigned& guard, void (*dtor)())
{
    if (!(guard & 1)) {
        guard |= 1;
        new (&inst) T();
        atexit_atonexit(dtor);
    }
    return &inst;
}

// src: reasoned name
void init_kProcedureAcquireParamTypes()
{
    kProcedureAcquireParamTypes_0_pTypeCheck.typeCheck = Init(BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance, BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef, atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef_address);
    kProcedureAcquireParamTypes_0_pTypeCheck.isOptional = true;
    kProcedureAcquireParamTypes_0_pTypeCheck.name = "NumToAcquire";
    kProcedureAcquireParamTypes_1_pTypeCheck.typeCheck = Init(BGSPackageDataTypeCheck_Instance_BGSPackageDataInt, BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt, atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataInt_address);
    kProcedureAcquireParamTypes_1_pTypeCheck.isOptional = false;
    kProcedureAcquireParamTypes_1_pTypeCheck.name = "AllowStealing";
    kProcedureAcquireParamTypes_2_pTypeCheck.typeCheck = Init(BGSPackageDataTypeCheck_Instance_BGSPackageDataBool, BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool, atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool_address);
    kProcedureAcquireParamTypes_2_pTypeCheck.isOptional = false;
    kProcedureAcquireParamTypes_2_pTypeCheck.name = "AllowPickpocketing";
    kProcedureAcquireParamTypes_3_pTypeCheck.typeCheck = Init(BGSPackageDataTypeCheck_Instance_BGSPackageDataBool, BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool, atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool_address);
    kProcedureAcquireParamTypes_3_pTypeCheck.isOptional = false;
    kProcedureAcquireParamTypes_3_pTypeCheck.name = "AllowKilling";
    kProcedureAcquireParamTypes_4_pTypeCheck.typeCheck = Init(BGSPackageDataTypeCheck_Instance_BGSPackageDataBool, BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool, atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool_address);
    kProcedureAcquireParamTypes_4_pTypeCheck.isOptional = false;
}
}   // namespace ns_init_kProcedureAcquireParamTypes

// @f4 0x142a58200  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureAcquire {
extern float fBS2HkScaleSC_BGSProcedureAcquire;
extern float vBS2HkScaleSC_BGSProcedureAcquire;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureAcquire;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureAcquire;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedureAcquire()
{
	vBS2HkScaleSC_BGSProcedureAcquire = fBS2HkScaleSC_BGSProcedureAcquire;
	vBS2HkScaleSC_m128_f32_1_BGSProcedureAcquire = fBS2HkScaleSC_BGSProcedureAcquire;
	vBS2HkScaleSC_m128_f32_2_BGSProcedureAcquire = fBS2HkScaleSC_BGSProcedureAcquire;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureAcquire

// @f4 0x142a58230  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureAcquire {
extern float fHk2BSScaleSC_BGSProcedureAcquire;
extern float vHk2BSScaleSC_BGSProcedureAcquire;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureAcquire;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureAcquire;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureAcquire()
{
	vHk2BSScaleSC_BGSProcedureAcquire = fHk2BSScaleSC_BGSProcedureAcquire;
	vHk2BSScaleSC_m128_f32_1_BGSProcedureAcquire = fHk2BSScaleSC_BGSProcedureAcquire;
	vHk2BSScaleSC_m128_f32_2_BGSProcedureAcquire = fHk2BSScaleSC_BGSProcedureAcquire;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureAcquire

// @f4 0x142bb91e0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bb9240
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureAcquire {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureAcquire()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureAcquire

// @f4 0x142bb9250
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureAcquire()
{
}

// @f4 0x142bb9260
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureAcquire {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureAcquire()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureAcquire

// @f4 0x142bb9270
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureAcquire {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureAcquire()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureAcquire

// @f4 0x142bb9280
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes_BGSProcedureAcquire {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes_BGSProcedureAcquire() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes_BGSProcedureAcquire

// @f4 0x142bb9290
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureAcquire {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureAcquire() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureAcquire

// @f4 0x142bb92a0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureAcquire {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureAcquire() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureAcquire

// @f4 0x142bb92b0
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureAcquire {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureAcquire() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureAcquire

// @f4 0x142bb92c0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureAcquireExecState_BGSProcedureAcquire {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureAcquireExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureAcquireExecState_BGSProcedureAcquire() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureAcquireExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureAcquireExecState_BGSProcedureAcquire

// @f4 0x142bb92d0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureActivateExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureAcquire() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureActivateExecState); }

// @f4 0x142bb92e0
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureAcquire {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureAcquire() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureAcquire

// @f4 0x142bb92f0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureAcquire {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureAcquire() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureAcquire

// @f4 0x142bb9300
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire

// @f4 0x142bb9310
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureAcquire {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureAcquire() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureAcquire

// @f4 0x142bb9320
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire

// @f4 0x142bb9330
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureAcquire {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureAcquire() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureAcquire

// @f4 0x142bb9340
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureAcquire {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureAcquire() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureAcquire

// @f4 0x142bb9350
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureAcquire() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }

// @f4 0x142bb9360
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureAcquire

// @f4 0x142bb9370
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureAcquire {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureAcquire() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureAcquire

// @f4 0x142bb9380
namespace ns_atexit_BGSProcedureAcquire_InitSDM_autoRegBGSProcedureAcquire {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureAcquire;

void atexit_BGSProcedureAcquire_InitSDM_autoRegBGSProcedureAcquire()
{
    autoRegBGSProcedureAcquire = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureAcquire_InitSDM_autoRegBGSProcedureAcquire
