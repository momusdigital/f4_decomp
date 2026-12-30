// Functions of shared/ai/BGSProcedure in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/AutoRegisterFactory.h"
#include "shared/BGSProcedureParamInfo.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/FactoryBase.h"
#include "shared/FactoryCreator.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/IProcedure.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/IPackageData.h"
#include "BSFixedString.h"
#include "types/BGSPackageFlagOverrides.h"
#include "shared/BGSPackageDataList.h"
#include "types/BGSProcessParams.h"
#include "enums/BSContainer.h"

// @f4 0x1406c0290  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedure_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1406c02b0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedure_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedure_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1406c02f0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedure_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1406c0300  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedure_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedure_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedure_lambda_3917b636_operator_call

// @f4 0x1406c0350  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedure_lambda_4b841932_operator_call {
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

bool BGSProcedure_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedure_lambda_4b841932_operator_call

// @f4 0x1406c03a0  shared/ai/BGSProcedure.cpp:502
namespace ns_BGSPackageFlagOverrides_Load {
class TESFile;
extern "C" void TESFile_GetChunkData_uint(void* self, void* out, uint32_t size);
extern "C" void TESFile_NextChunk(void* self);

struct BGSPackageFlagOverrides {
    uint32_t iPackageFlagsOverrideToTrue;
    uint32_t iPackageFlagsOverrideToFalse;
    uint16_t iInterruptFlagsOverrideToTrue;
    uint16_t iInterruptFlagsOverrideToFalse;
    uint8_t ucPreferredSpeed;
};

struct Local {
    uint32_t unk00;
    uint32_t unk04;
    uint16_t unk08;
    uint16_t unk0a;
    uint8_t unk0c;
    uint8_t unk0d;
    uint16_t unk0e;
};

extern "C" void BGSPackageFlagOverrides_Load(BGSPackageFlagOverrides* self, TESFile* apFile)
{
    Local data;
    data.unk00 = 0;
    data.unk04 = 0;
    data.unk08 = 0;
    data.unk0a = 0;
    data.unk0c = 0;
    data.unk0d = 0;
    data.unk0e = 0;
    TESFile_GetChunkData_uint(apFile, &data, 0x10);
    TESFile_NextChunk(apFile);
    self->iPackageFlagsOverrideToTrue = data.unk00;
    self->iPackageFlagsOverrideToFalse = data.unk04;
    self->iInterruptFlagsOverrideToTrue = data.unk08;
    self->iInterruptFlagsOverrideToFalse = data.unk0a;
    self->ucPreferredSpeed = data.unk0c;
}
}   // namespace ns_BGSPackageFlagOverrides_Load

// @f4 0x1406c0410  shared/ai/BGSProcedure.cpp:517
namespace ns_BGSPackageFlagOverrides_Load_DEPRECATED {
class TESFile;
extern "C" void TESFile_GetChunkData_uint(void* self, void* out, uint32_t size);
extern "C" void TESFile_NextChunk(void* self);


struct Src {
    uint32_t unk00;
    uint32_t unk04;
    uint16_t unk08;
    uint16_t unk0a;
};

extern "C" void BGSPackageFlagOverrides_Load_DEPRECATED(BGSPackageFlagOverrides* self, TESFile* apFile)
{
    Src data;
    data.unk00 = 0;
    data.unk04 = 0;
    data.unk08 = 0;
    data.unk0a = 0;
    TESFile_GetChunkData_uint(apFile, &data, 0xc);
    TESFile_NextChunk(apFile);
    self->iPackageFlagsOverrideToTrue = data.unk00;
    self->ucPreferredSpeed = 2;
    self->iPackageFlagsOverrideToFalse = data.unk04;
    self->iInterruptFlagsOverrideToTrue = data.unk08;
    self->iInterruptFlagsOverrideToFalse = data.unk0a;
}
}   // namespace ns_BGSPackageFlagOverrides_Load_DEPRECATED

// @f4 0x1406c0480  shared/ai/BGSProcedure.cpp:99
namespace ns_BGSProcedureBase_Load {
void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                                   // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

// src: PC_PDB_2019
enum CHUNK_ID
{
    CHUNK_PFO2 = 0x324F4650,
    CHUNK_PFOR = 0x524F4650,
    CHUNK_FNAM = 0x4D414E46,
};

// src: PC_PDB_2019
class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);
    bool NextChunk();
};

// src: PC_PDB_2019
class BGSPackageFlagOverrides
{
public:
    BGSPackageFlagOverrides()
        : uiSetFlags(0), uiClearFlags(0), sSetInterruptFlags(0), sClearInterruptFlags(0), cPreferredSpeed(0)
    {
    }

    void Load(TESFile* apFile);
    void Load_DEPRECATED(TESFile* apFile);

    uint32_t uiSetFlags;                // 00
    uint32_t uiClearFlags;              // 04
    uint16_t sSetInterruptFlags;        // 08
    uint16_t sClearInterruptFlags;      // 0a
    uint8_t cPreferredSpeed;            // 0c
};

// src: PC_PDB_2019 (vtable slots from the code)
class IProcedure
{
public:
    virtual ~IProcedure();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void vf04();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState();
    virtual void InitActorLocation();
    virtual void InitActorAnimPose();
    virtual void Process();
    virtual void GetFollowTarget();
    virtual void GetEscortTargets();
    virtual void CheckGuardWarnTargets();
    virtual void GetWarningToLeave();
    virtual uint32_t GetParameterCount() const;     // slot 17
    virtual void Load(TESFile* apFile);
};

// src: PC_PDB_2019
class BGSProcedureBase : public IProcedure
{
public:
    // src: PC_PDB_2019
    class ParameterArray
    {
    public:
        void Load(TESFile* apFile, uint32_t auiCount);

        uint8_t pad00[0x20];
    };

    virtual void Load(TESFile* apFile);

    ParameterArray Parameters;                  // 08
    uint32_t uiFlags;                           // 28
    BGSPackageFlagOverrides* pFlagOverrides;    // 30
};

// src: PC_PDB_2019 0x1406c0480
void BGSProcedureBase::Load(TESFile* apFile)
{
    FormTypeScope scope(0x70);
    if (apFile->GetTESChunk() == CHUNK_FNAM) {
        apFile->GetChunkData(&uiFlags, sizeof(uiFlags));
        apFile->NextChunk();
    }
    const uint32_t uiCount = GetParameterCount();
    Parameters.Load(apFile, uiCount);
    if (apFile->GetTESChunk() == CHUNK_PFO2) {
        void* pMemory = GetMemoryManager().Allocate(sizeof(BGSPackageFlagOverrides), 0, false);
        pFlagOverrides = pMemory ? new (pMemory) BGSPackageFlagOverrides : 0;
        pFlagOverrides->Load(apFile);
    } else if (apFile->GetTESChunk() == CHUNK_PFOR) {
        void* pMemory = GetMemoryManager().Allocate(sizeof(BGSPackageFlagOverrides), 0, false);
        pFlagOverrides = pMemory ? new (pMemory) BGSPackageFlagOverrides : 0;
        pFlagOverrides->Load_DEPRECATED(apFile);
    }
    scope.Restore();
}
}   // namespace ns_BGSProcedureBase_Load

// @f4 0x1406c0600  shared/ai/BGSProcedure.cpp:179
namespace ns_BGSProcedureBase_InitItem {
// src: RTTI .?AVBGSProcedureBase@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureBase {
public:
    virtual void InitItem();  // vtable slot 5
};

// Does nothing in this class.
void BGSProcedureBase::InitItem()
{
}
}   // namespace ns_BGSProcedureBase_InitItem

// @f4 0x1406c0610  shared/ai/BGSProcedure.cpp:183
namespace ns_BGSProcedureBase_SetParameterListToPointerMode {
class BGSProcedureBase;
// The two dispatch targets reached through the +8 sub-object.  src: reasoned name
extern "C" void BGSProcedureBase_ParameterArray_SetPointerMode(void* self, void* arg);
extern "C" void BGSProcedureBase_ParameterArray_SetIndexMode(void* self, void* arg);

// Dispatches to one of the two update routines.  src: reasoned name
void BGSProcedureBase_SetParameterListToPointerMode(BGSProcedureBase* self, void* aPackageDataList, bool bmode)
{
    if (bmode)
        BGSProcedureBase_ParameterArray_SetPointerMode((char*)self + 8, aPackageDataList);
    else
        BGSProcedureBase_ParameterArray_SetIndexMode((char*)self + 8, aPackageDataList);
}
}   // namespace ns_BGSProcedureBase_SetParameterListToPointerMode

// @f4 0x1406c0630  shared/ai/BGSProcedure.cpp:191
namespace ns_BGSProcedureBase_Validate {
// Provenance: BGSProcedureBase, virtual function slot 6 (RTTI).
struct ProcedureContext {
    void* field0;
    void* field8;
    void* field10;
};

class TESQuest;
struct BGSPackageDataValidationContext {
    void* rUser;
    TESQuest* pQuest;
};

struct ProcedureEntry {
    unsigned char id;
    unsigned char pad[7];
};

void BGSPackageDataValidationContext_ctor(BGSPackageDataValidationContext* out, void* a, void* b);
void* BGSPackageDataList_GetByUID(void* manager, unsigned char id);

struct BGSProcedureVTable {
    void* slots[20];
    bool (*isValid)(void* self, uint32_t index);
};

struct BGSProcedureBase {
    BGSProcedureVTable* vtable;
    ProcedureEntry* entries;
    unsigned char gap10[8];
    uint32_t count;
    unsigned char gap1c[4];
    bool pointerEntries;
};

struct ProcedureVTable {
    void* slots[5];
    bool (*accept)(void* self, BGSPackageDataValidationContext* param);
};

struct ResolvedProcedure {
    ProcedureVTable* vtable;
};

bool BGSProcedureBase_Validate(BGSProcedureBase* self, ProcedureContext** arContext)
{
    ProcedureContext* context = *arContext;
    uint32_t count = self->count;
    void* manager = context->field10;
    void* second = context->field8;
    void* first = context->field0;

    bool ok = true;
    BGSPackageDataValidationContext validateContext;
    BGSPackageDataValidationContext_ctor(&validateContext, first, second);

    uint32_t i = 0;
    for (; i < count; ++i) {
        if (!self->vtable->isValid(self, i))
            continue;

        ProcedureEntry* entry = &self->entries[i];
        ResolvedProcedure* procedure;
        if (self->pointerEntries)
            procedure = *(ResolvedProcedure**)entry;
        else
            procedure = (ResolvedProcedure*)BGSPackageDataList_GetByUID(manager, entry->id);

        if (procedure && procedure->vtable->accept(procedure, &validateContext)) {
            ok = true;
        } else {
            ok = false;
            i = count;
        }
    }
    return ok;
}
}   // namespace ns_BGSProcedureBase_Validate

// @f4 0x1406c06f0  shared/ai/BGSProcedure.cpp:244
extern "C" bool BGSProcedureBase_ValidateExecState(void* self, void* obj)
{
    void** vtbl = *reinterpret_cast<void***>(obj);
    void* a = reinterpret_cast<void*(*)(void*)>(vtbl[5])(obj);
    void** selfVtbl = *reinterpret_cast<void***>(self);
    void* b = reinterpret_cast<void*(*)(void*)>(selfVtbl[31])(self);
    return *reinterpret_cast<void**>(b) == *reinterpret_cast<void**>(a);
}

// @f4 0x1406c0730  shared/ai/BGSProcedure.cpp:236
namespace ns_BGSProcedureBase_CreateExecState {
class BGSProcedureBase;
extern "C" void* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
extern "C" void* BSTFactoryManager_GetFactory_IProcedureTreeExecState(void* a, void* b);

extern "C" void BGSProcedureBase_CreateExecState(void* self)
{
    void** vtable = *reinterpret_cast<void***>(self);
    typedef void* (__fastcall *Fn0f8)(void*);
    void* r = reinterpret_cast<Fn0f8>(vtable[0x1f])(self);
    void* a = BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
    void* obj = BSTFactoryManager_GetFactory_IProcedureTreeExecState(a, r);
    if (obj != nullptr) {
        void** vt = *reinterpret_cast<void***>(obj);
        typedef void (__fastcall *Fn8)(void*);
        reinterpret_cast<Fn8>(vt[1])(obj);
    }
}
}   // namespace ns_BGSProcedureBase_CreateExecState

// @f4 0x1406c0780  shared/ai/BGSProcedure.cpp:261
namespace ns_BGSProcedureBase_AllocateLocation {
struct Owner;
void* BSTFactoryManager_GetFactory_IAIWorldLocation(Owner* factories, const unsigned long long& key) throw();
Owner& BSTSingletonImplicit_QInstance_IAIWorldLocation() throw();

class IAIWorldLocation
{
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22();
    virtual const unsigned long long& GetFactoryKey() const;   // 0xb8
};

class IAIWorldLocationCreator
{
public:
    virtual void s0(); virtual void s1();
    virtual void Destroy(IAIWorldLocation* location);          // 0x10
};

class TESQuest;
class BGSProcessParams
{
public:
    void* rProcessingActor;
    TESQuest* pQuest;
    struct BGSPackageDataList* pDataList;   // 0x10
};


class BGSProcessContext
{
public:
    BGSProcessParams& rParams;              // 0x00
    IProcedureTreeExecState& rExecState;    // 0x08
    bool bNodeDone;                         // 0x10
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

struct AILocationContext
{
    void* first;
    void* second;
    void* third;
};

class IAIWorldLocationHandle
{
public:
    virtual void h0();
    virtual IAIWorldLocation* GetLocation(AILocationContext& context);   // 0x08 of vtable
};


class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData
{
public:
};



class BGSProcedureBase : public IProcedure
{
public:
    IPackageDataAIWorldLocationHandle* AllocateLocation(BGSProcessContext& arContext, uint32_t aiParamIndex, const IAIWorldLocation*& arpLocation) const;

    struct ParameterArray
    {
        void** data;        // 0x08
        char pad[0x10];
        bool pointers;      // 0x20
    };

    ParameterArray Parameters;
};

// src: PC_PDB_2019 0x1406c0780
IPackageDataAIWorldLocationHandle* BGSProcedureBase::AllocateLocation(BGSProcessContext& arContext, uint32_t aiParamIndex, const IAIWorldLocation*& arpLocation) const
{
    const IAIWorldLocation* old = arpLocation;
    if (old)
    {
        IAIWorldLocationCreator* creator = (IAIWorldLocationCreator*)BSTFactoryManager_GetFactory_IAIWorldLocation(&BSTSingletonImplicit_QInstance_IAIWorldLocation(), old->GetFactoryKey());
        if (creator)
            creator->Destroy(const_cast<IAIWorldLocation*>(old));
    }
    arpLocation = 0;
    BGSPackageDataList* list = arContext.rParams.pDataList;
    IPackageData* data;
    void** slot = &Parameters.data[aiParamIndex];
    if (Parameters.pointers)
        data = *(IPackageData**)slot;
    else
        data = list->GetByUID(*(uint8_t*)slot);
    IPackageDataAIWorldLocationHandle* handle = static_cast<IPackageDataAIWorldLocationHandle*>(data);
    if (handle)
    {
        BGSProcessParams& p = arContext.rParams;
        void* a = p.rProcessingActor; void* b = p.pDataList; void* c = p.pQuest;
        AILocationContext locContext = { a, b, c };
        arpLocation = handle->GetLocation(locContext);
    }
    return handle;
}
}   // namespace ns_BGSProcedureBase_AllocateLocation

// @f4 0x1406c0870  shared/ai/BGSProcedure.cpp:249
namespace ns_BGSProcedureBase_SetFlagOverrides {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

class BGSPackageFlagOverrides;
struct BGSProcedureBase
{
    uint64_t unk00[6];
    void* pFlagOverrides;
};

extern "C" void BGSProcedureBase_SetFlagOverrides(BGSProcedureBase* self, BGSPackageFlagOverrides* apOverrides)
{
    void* oldPtr = self->pFlagOverrides;
    if (oldPtr != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldPtr, false);
    }
    self->pFlagOverrides = apOverrides;
}
}   // namespace ns_BGSProcedureBase_SetFlagOverrides

// @f4 0x1406c08f0  shared/ai/BGSProcedure.cpp:389
namespace ns_BGSProcedureBase_ParameterArray_Copy {
struct SlotState
{
    uint8_t value;
    uint8_t unk01;
    uint16_t unk02;
    uint32_t unk04;

    SlotState& operator=(const SlotState& other)
    {
        value = other.value;
        return *this;
    }
};

struct ParameterArray : BSTArrayHeapAllocator, BSTArrayBase
{
    SlotState& operator[](uint32_t i) { return static_cast<SlotState*>(data)[i]; }
    const SlotState& operator[](uint32_t i) const { return static_cast<const SlotState*>(data)[i]; }
    void BSTArray_SetSize_BGSProcedureBase(uint32_t count);
    void BGSProcedureBase_ParameterArray_Copy(const ParameterArray& other);
};

void ParameterArray::BGSProcedureBase_ParameterArray_Copy(const ParameterArray& apSource)
{
    BSTArray_SetSize_BGSProcedureBase(apSource.size);
    uint32_t count = apSource.size;
    for (uint32_t i = 0; i < count; ++i)
        (*this)[i] = apSource[i];
}
}   // namespace ns_BGSProcedureBase_ParameterArray_Copy

// @f4 0x1406c09b0  shared/ai/BGSProcedure.cpp:313
namespace ns_BGSProcedureBase_ParameterArray_GetParam {
// name: 85 callers in package/procedure code

void* BGSPackageDataList_GetByUID(void* target, uint32_t index);

// src: reasoned name (indexed element accessor: returns the stored pointer when the flag is set,

void* PackageDataArray_GetAt(void* self, uint32_t aiIndex, void* aPackageDataList)
{
    void** items = *static_cast<void***>(self);
    void** element = &items[aiIndex];
    if (*(static_cast<char*>(self) + 0x18) != 0) {
        return *element;
    }
    return BGSPackageDataList_GetByUID(aPackageDataList, *reinterpret_cast<uint8_t*>(element));
}
}   // namespace ns_BGSProcedureBase_ParameterArray_GetParam

// @f4 0x1406c09e0  shared/ai/BGSProcedure.cpp:332
namespace ns_BGSProcedureBase_ParameterArray_GetParam_2 {
// name: 85 callers in package/procedure code

void* BGSPackageDataList_GetByUID(void* target, uint32_t index);

// src: reasoned name (indexed element accessor: returns the stored pointer when the flag is set,

void* PackageDataArray_GetAt(void* self, uint32_t aiIndex, void* aPackageDataList)
{
    void** items = *static_cast<void***>(self);
    void** element = &items[aiIndex];
    if (*(static_cast<char*>(self) + 0x18) != 0) {
        return *element;
    }
    return BGSPackageDataList_GetByUID(aPackageDataList, *reinterpret_cast<uint8_t*>(element));
}
}   // namespace ns_BGSProcedureBase_ParameterArray_GetParam_2

// @f4 0x1406c0a10  shared/ai/BGSProcedure.cpp:441
namespace ns_BGSProcedureBase_ParameterArray_Load {
// Chunk ids of a plugin file record (the four characters as they sit in the file).
enum CHUNK_ID {
    CHUNK_PKCU = 0x55434B50,  // "PKCU"
    CHUNK_PKC2 = 0x32434B50   // "PKC2"
};

class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, unsigned int auiSize);
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    bool SetSize(uint32_t auiSize);
};

class BGSProcedureBase {
public:
    class ParameterArray {
    public:
        union Parameter {
            unsigned char cIndex;
            void* pPointer;
        };

        void Load(TESFile* apFile, unsigned int aiNumParams);

        BSTArray<Parameter, BSTArrayHeapAllocator> ParametersA;
        bool bPointerMode;
    };
};

// src: PC_PDB_2019 0x1406c0a10
void BGSProcedureBase::ParameterArray::Load(TESFile* apFile, unsigned int aiNumParams)
{
    if (ParametersA.QSize() <= aiNumParams)
        ParametersA.SetSize(aiNumParams);

    for (unsigned int i = 0; i < aiNumParams; ++i) {
        CHUNK_ID eChunk = apFile->GetTESChunk();
        if (eChunk == CHUNK_PKCU) {
            unsigned int oldData;
            memset(&oldData, 0, sizeof(oldData));
            apFile->GetChunkData(&oldData, sizeof(oldData));
            apFile->NextChunk();
            ParametersA[i].cIndex = (unsigned char)oldData;
        } else if (eChunk == CHUNK_PKC2) {
            unsigned char data;
            memset(&data, 0, sizeof(data));
            apFile->GetChunkData(&data, sizeof(data));
            apFile->NextChunk();
            ParametersA[i].cIndex = data;
        } else {
            ParametersA[i].cIndex = 0xFF;
        }
    }

    CHUNK_ID eChunk = apFile->GetTESChunk();
    while (eChunk == CHUNK_PKCU || eChunk == CHUNK_PKC2) {
        apFile->NextChunk();
        eChunk = apFile->GetTESChunk();
    }
}
}   // namespace ns_BGSProcedureBase_ParameterArray_Load

// @f4 0x1406c0af0  shared/ai/BGSProcedure.cpp:286
namespace ns_BGSProcedureBase_ParameterArray_SetPointerMode {
struct Resolver;
struct Target;

// Each entry holds an index until it is resolved into a pointer.
union Entry
{
    uint8_t           index;
    Target* target;
};

Target* BGSPackageDataList_GetByUID(Resolver* resolver, uint8_t index);

struct ParameterArray
{
    void BGSProcedureBase_ParameterArray_SetPointerMode(Resolver* resolver);

    Entry* begin() { return size == 0 ? NULL : entries; }
    Entry* end() { return size == 0 ? NULL : entries + size; }

    Entry* entries;  // 0x00
    uint64_t         unk08;
    uint32_t         size;     // 0x10
    uint32_t         unk14;
    bool             bPointerMode; // 0x18
};

// Resolves every entry's index into its target, once.
void ParameterArray::BGSProcedureBase_ParameterArray_SetPointerMode(Resolver* aPackageDataList)
{
    if (!bPointerMode)
    {
        bPointerMode = true;
        for (Entry& entry : *this)
        {
            entry.target = BGSPackageDataList_GetByUID(aPackageDataList, entry.index);
        }
    }
}
}   // namespace ns_BGSProcedureBase_ParameterArray_SetPointerMode

// @f4 0x1406c0b60  shared/ai/BGSProcedure.cpp:300
namespace ns_BGSProcedureBase_ParameterArray_SetIndexMode {
struct KeyLookup;

union CachedKey
{
    uint64_t lookupKey;
    uint8_t result;
};

struct CachedKeyArray
{
    CachedKey* entries;
    uint32_t capacity;
    uint32_t storageFlags;
    uint32_t count;

    CachedKey* Iterator(uint32_t index, uint32_t available) const
    {
        CachedKey* current = 0;
        if (available)
            current = entries + index;
        return current;
    }
};

struct ParameterArray
{
    CachedKeyArray ParametersA;
    bool bPointerMode;
    void SetIndexMode(KeyLookup* lookup);
};

uint8_t BGSPackageDataList_GetUIDForData(KeyLookup* lookup, uint64_t key);

void ParameterArray::SetIndexMode(KeyLookup* aPackageDataList)
{
    if (bPointerMode)
    {
        bPointerMode = false;
        const uint32_t count = ParametersA.count;
        CachedKey* current = ParametersA.Iterator(0, count);
        CachedKey* end = ParametersA.Iterator(count, count);
        if (current != end)
        {
            do
            {
                current->result = BGSPackageDataList_GetUIDForData(aPackageDataList, current->lookupKey);
                ++current;
            } while (current != end);
        }
    }
}
}   // namespace ns_BGSProcedureBase_ParameterArray_SetIndexMode

// @f4 0x1406c0bd0  shared/ai/BGSProcedure.cpp:369
namespace ns_BGSProcedureBase_ParameterArray_PresizeAndNull {
// src: reasoned names from the entry layout and reset values.
union ResettableEntry {
    uint64_t value;
    uint8_t state;
};

struct ResettableEntryBuffer {
    ResettableEntry* entries;
    size_t capacity;
    size_t size;
    bool clearWholeEntry;
};

void BSTArray_SetSize_BGSProcedureBase(ResettableEntryBuffer* buffer, uint32_t count);

// src: reasoned name from the reset loop for each entry representation.
void ResetEntries(ResettableEntryBuffer* buffer, uint32_t aiSize)
{
    BSTArray_SetSize_BGSProcedureBase(buffer, aiSize);
    if (buffer->clearWholeEntry) {
        for (uint32_t index = 0; index < aiSize; ++index) {
            buffer->entries[index].value = 0;
        }
    } else {
        for (uint32_t index = 0; index < aiSize; ++index) {
            buffer->entries[index].state = 0xFF;
        }
    }
}
}   // namespace ns_BGSProcedureBase_ParameterArray_PresizeAndNull

// @f4 0x1406c0c60  shared/ai/BGSProcedure.cpp:360
namespace ns_BGSProcedureBase_ParameterArray_SetParam {
class IPackageData;
extern "C" void BSTArray_SetSize_BGSProcedureBase(void* self, uint32_t count);

struct ParameterArray {
    void** ParametersA_pBuffer;
    uint32_t ParametersA_iAllocSize;
    uint32_t unk0c;
    uint32_t ParametersA_iSize;
};

extern "C" void BGSProcedureBase_ParameterArray_SetParam(ParameterArray* self, uint32_t aiIndex, IPackageData* apData)
{
    if (self->ParametersA_iSize <= aiIndex) {
        BSTArray_SetSize_BGSProcedureBase(self, aiIndex + 1);
    }
    self->ParametersA_pBuffer[aiIndex] = apData;
}
}   // namespace ns_BGSProcedureBase_ParameterArray_SetParam

// @f4 0x1406c0cb0  shared/ai/BGSProcedure.cpp:352
namespace ns_BGSProcedureBase_ParameterArray_SetParamByUID {
struct BitArrayEntry {
    uint8_t value;
    uint8_t pad[7];
};

struct ParameterArray {
    BitArrayEntry* ParametersA_pBuffer;
    uint32_t ParametersA_iAllocSize;
    uint32_t unk0c;
    uint32_t ParametersA_iSize;
    void SetParamByUID(uint32_t index, uint8_t value);
};

void BSTArray_SetSize_BGSProcedureBase(ParameterArray* storage, uint32_t newCount);

void ParameterArray::SetParamByUID(uint32_t aiIndex, uint8_t aucUID)
{
    if (ParametersA_iSize <= aiIndex)
        BSTArray_SetSize_BGSProcedureBase(this, aiIndex + 1);

    ParametersA_pBuffer[aiIndex].value = aucUID;
}
}   // namespace ns_BGSProcedureBase_ParameterArray_SetParamByUID

// @f4 0x1406c0d00  shared/ai/BGSProcedure.cpp:55
extern "C" bool Actor_CanUseMount(void* self);
extern "C" bool Actor_InitiateMountPackage(void* self, bool flag);
extern "C" bool Actor_InitiateDismountPackage(void* self);

extern "C" bool BGSProcedureBase_MountOrDismountHorse(void** self, bool flag)
{
    void* obj = *static_cast<void**>(*self);
    if (flag) {
        if (Actor_CanUseMount(obj)) {
            return Actor_InitiateMountPackage(obj, false);
        }
        return false;
    }
    return Actor_InitiateDismountPackage(obj);
}

// @f4 0x1406c0d50  shared/ai/BGSProcedure.cpp:33
namespace ns_BGSProcedureDone_GetNumParamsExpected {
class BGSProcedureDone;

int BGSProcedureDone_GetNumParamsExpected(const BGSProcedureDone*)
{
    return 0;
}
}   // namespace ns_BGSProcedureDone_GetNumParamsExpected

// @f4 0x1406c0d60  shared/ai/BGSProcedure.cpp:534
struct Arg1;
struct Type1_0;

struct Arg1
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x30];
	unsigned char u30;
};

void BGSProcessContext_SetNodeSucceeded(Arg1*);

void BGSProcedureDone_Process(void*, Arg1* apArg1)
{
	BGSProcessContext_SetNodeSucceeded(apArg1);
	Type1_0* v0 = apArg1->p0;
	apArg1->p0->u30 = 1;
}

// @f4 0x1406c0d90  shared/ai/BGSProcedure.cpp:38
namespace ns_BGSProcedureDone_InitSDM {
class BGSProcedureDone; // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor_char( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_operator_assign_2( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC_uint64( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void BSTScatterTableBase_Rehash_IProcedure( ProcedureFactoryTable* table );
extern "C" int  atexit_atonexit( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_operator_assign_2( this, BSFixedString_ctor_char( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureDone, IProcedure>         ProcedureDoneCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
extern "C" uint64_t      autoRegBGSProcedureDone;
extern "C" uint32_t      S14_BGSProcedure;
extern "C" void          atexit_BGSProcedureDone_InitSDM_autoRegBGSProcedureDone();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureDoneFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes.Assign( "Done" );

    if ( ( S14_BGSProcedure & 1 ) == 0 )
    {
        S14_BGSProcedure |= 1;
        void* self = new ( &autoRegBGSProcedureDone )
            AutoRegisterFactory<ProcedureDoneCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureDone ) AutoRegisterCreator<BGSProcedureDone, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureDone_InitSDM_autoRegBGSProcedureDone );
    }
}
}   // namespace ns_BGSProcedureDone_InitSDM

// @f4 0x1406c0ed0  game/ai/AIProcess.h:1380
namespace ns_BGSProcedure_lambda_dfec6915_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedure_lambda_dfec6915_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedure_lambda_dfec6915_operator_call

// @f4 0x1406c0f00  game/ai/AIProcess.h:1395
namespace ns_BGSProcedure_lambda_2dc833e0_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedure_lambda_2dc833e0_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedure_lambda_2dc833e0_operator_call

// @f4 0x1406c0f20  shared/ai/BGSProcedure.cpp:543
namespace ns_UnitTestBGSProcedureFactory {
struct BSFixedString {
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
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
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

    Entry* Find(uint32_t h, const BSFixedString& key) {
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
// src: PC_PDB_2019 0x1406c0f20
void DestroyNamedEntry() {
    Table* tbl = BSTSingletonImplicit_QInstance_IProcedure();
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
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
}   // namespace ns_UnitTestBGSProcedureFactory

// @f4 0x1406c0fe0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedure_lambda_c87bdd46_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedure_lambda_c87bdd46_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedure_lambda_c87bdd46_operator_call

// @f4 0x1406c1060  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedure_lambda_3edc2b72_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedure_lambda_3edc2b72_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedure_lambda_3edc2b72_operator_call

// @f4 0x1406c1110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedure_lambda_114fd5d2_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedure_lambda_114fd5d2_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedure_lambda_114fd5d2_operator_call

// @f4 0x1406c1130  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedure_lambda_114fd5d2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedure_lambda_114fd5d2_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedure_lambda_114fd5d2_helper_func_cdecl

// @f4 0x1406c1180  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedure_lambda_a21d88f4_operator_call {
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

bool BGSProcedure_lambda_a21d88f4_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedure_lambda_a21d88f4_operator_call

// @f4 0x1406c11d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedure_lambda_a21d88f4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedure_lambda_a21d88f4_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSProcedure_lambda_a21d88f4_helper_func_cdecl

// @f4 0x1406c1250  game/ai/AIProcess.h:1441
namespace ns_BGSProcedure_lambda_cdafe6a3_operator_call {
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
}   // namespace ns_BGSProcedure_lambda_cdafe6a3_operator_call

// @f4 0x1406c1290  game/ai/AIProcess.h:1453
namespace ns_BGSProcedure_lambda_7c3ce288_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedure_lambda_7c3ce288_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedure_lambda_7c3ce288_operator_call

// @f4 0x1406c12d0  game/ai/AIProcess.h:1441
namespace ns_BGSProcedure_lambda_9d9d09ca_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedure_lambda_9d9d09ca_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedure_lambda_9d9d09ca_operator_call

// @f4 0x1406c1340  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureDone {
// The constructor of the creator that registers BGSProcedureDone with the procedure factory manager under its
// name (class names from RTTI).

class BGSProcedureDone;

template <class Derived, class Base>
struct BSTDerivedCreator  // src: RTTI
{
    virtual Base* Create() const;
};

class CreatorTable
{
public:
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(const BSFixedString& name, const void* const& creator);  // inserts name -> creator
};

template <class Key, class Base, int Size>
class BSTCreateFactoryManager  // src: RTTI
{
public:
    void* unknown000;
    CreatorTable creators;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;

ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();  // the manager singleton

template <class Creator, class Manager>
class AutoRegisterFactory : public Creator  // src: RTTI
{
public:
    AutoRegisterFactory(const BSFixedString& name)
    {
        BSTSingletonImplicit_QInstance_IProcedure()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(name, this);
    }
};

template <class Derived, class Manager>
struct AutoRegisterCreator  // src: RTTI (a struct)
    : public AutoRegisterFactory<BSTDerivedCreator<Derived, IProcedure>, Manager>
{
public:
    AutoRegisterCreator(const BSFixedString& name);
};

template <>
AutoRegisterCreator<BGSProcedureDone, ProcedureFactoryManager>::AutoRegisterCreator(const BSFixedString& name)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDone, IProcedure>, ProcedureFactoryManager>(name)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureDone

// @f4 0x1406c1390  bssystem/bstfactory.h:205
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedureDone;

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureDone(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedureDone;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, manager, &self);
    return object;
}

// @f4 0x1406c13e0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureDoneParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureDoneParamTypes[];  // src: RTTI (the template argument)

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

template BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureDoneParamTypes_ctor

// @f4 0x1406c1470  shared/ai/BGSProcedure.h:386
namespace ns_BGSProcedureDone_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureDone)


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
class BGSProcedureDone : public BGSProcedureBase
{
public:
    BGSProcedureDone();
};

BGSProcedureDone::BGSProcedureDone()
{
}
}   // namespace ns_BGSProcedureDone_ctor

// @f4 0x1406c1580
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureDone {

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
//   AutoRegisterCreator<BGSProcedureDone, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureDone_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureDone

// @f4 0x1406c15d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureDone {
struct ProcedureCreator
{
    const void* dispatch;

    ProcedureCreator* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureDone(uint32_t flags);
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const IBSTCreator_IProcedure_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

ProcedureCreator* ProcedureCreator::AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureDone(uint32_t flags)
{
    dispatch = IBSTCreator_IProcedure_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureDone

// @f4 0x1406c1620
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureDoneParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureDoneParamTypes(void* apArg1, int apArg2)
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureDoneParamTypes

// @f4 0x1406c1680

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
//   BSTDerivedCreator<BGSProcedureDone, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureDone_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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

// @f4 0x1406c16d0
namespace ns_BGSProcedureDone_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureDone, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureDone
{
public:
	virtual ~BGSProcedureDone() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureDone_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureDone::BGSProcedureDone_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureDone::~BGSProcedureDone();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureDone_scalar_deleting_dtor

// @f4 0x1406c1740  bssystem/bstcreatefactory.h:79
namespace ns_BSTCreateFactoryManager_BSFixedString_IProcedureTreeExecState_256_Create {
class BSFixedString;
class FactoryManager;

FactoryManager* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
FactoryCreator* BSTFactoryManager_GetFactory_IProcedureTreeExecState(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& arIdentifier)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_IProcedureTreeExecState(BSTSingletonImplicit_QInstance_IProcedureTreeExecState(), arIdentifier);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace ns_BSTCreateFactoryManager_BSFixedString_IProcedureTreeExecState_256_Create

// @f4 0x1406c1820  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureDone_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406c1840  shared/ai/BGSProcedure.h:354
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureDoneParamTypes {
extern const BGSProcedureParamInfo kProcedureDoneParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureDoneParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureDoneParamTypes_2[iparamIndex].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureDoneParamTypes

// @f4 0x1406c1860  shared/ai/BGSProcedure.h:342
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureDoneParamTypes {

extern const BGSProcedureParamInfo kProcedureDoneParamTypes_2[];

// src: RTTI on the procedure parameter table, whose first entry is named "MinDistance".
// Looks up the parameter name stored in the table entry for the given index.
const char* BGSProcedureTyped_QExpectedParamName_kProcedureDoneParamTypes(const void* object, uint32_t iparamIndex)
{
    return kProcedureDoneParamTypes_2[iparamIndex].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureDoneParamTypes

// @f4 0x1406c1880  shared/ai/BGSProcedure.h:336
namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureDoneParamTypes {
// One 24-byte table row; only its first field is read here.  src: reasoned name
struct TableEntry {
    const void* value;
    char unknown008[0x10];
};

extern const TableEntry kProcedureDoneParamTypes_0_pTypeCheck[];
struct Context;

// Looks the row up by index.
const void* BGSProcedureTyped_QExpectedParamType_kProcedureDoneParamTypes(Context* context, uint32_t iparamIndex)
{
    return kProcedureDoneParamTypes_0_pTypeCheck[iparamIndex].value;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureDoneParamTypes

// @f4 0x1406c18a0  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureDoneParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureDoneParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureDoneParamTypes_0_pTypeCheck.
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

extern Entry kProcedureDoneParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureDoneParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureDoneParamTypes(uint32_t iparamIndex)
{
    kProcedureDoneParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureDoneParamTypes

// @f4 0x1406c18c0  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureDoneParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureDoneParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureDoneParamTypes_QType

// @f4 0x1406c18d0  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureDoneParamTypes_QTypeS {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];

void* BGSProcedureTyped_BGSProcedureBase_kProcedureDoneParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureDoneParamTypes_QTypeS

// @f4 0x1406c18e0  shared/ai/BGSProcessContext.h:284
namespace ns_BGSProcessContext_SetPackageDone {
struct BGSProcessParams
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2a;
    unsigned char unk2b;
    unsigned char unk2c;
    unsigned char unk2d;
    unsigned char unk2e;
    unsigned char unk2f;
    unsigned char bPackageDone;
};
struct BGSProcessContext
{
    BGSProcessParams* rParams;
    void SetPackageDone(bool value);
};
void BGSProcessContext::SetPackageDone(bool abDone)
{
    rParams->bPackageDone = abDone;
}
}   // namespace ns_BGSProcessContext_SetPackageDone

// @f4 0x1406c18f0  shared/ai/BGSProcessContext.h:194

void BGSProcessParams::SetPackageDone(bool value)
{
    bPackageDone = value;
}

// @f4 0x1406c1900  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BGSProcedureBase {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize_BGSProcedureBase(PointerArray* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        ok = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_BGSProcedureBase

// @f4 0x142a579e0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedure {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedure();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedure() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedure);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedure

// @f4 0x142a57a10  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedure(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a57a20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedure {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedure;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedure(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedure);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedure

// @f4 0x142a57a30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedure {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedure;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedure(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedure);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedure

// @f4 0x142a57a40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedure {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedure;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedure(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedure);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedure

// @f4 0x142a57a50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedure {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedure;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedure(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedure);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedure

// @f4 0x142a57a60  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes

// @f4 0x142a57a80  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName();
extern uint64_t BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName

// @f4 0x142a57aa0  shared/ai/BGSTypedItem.h:57
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedure();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeProcedure;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedure() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedure);
}

// @f4 0x142a57ac0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName();
extern uint64_t BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName

// @f4 0x142a57ae0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedure {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedure();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedure() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedure);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedure

// @f4 0x142a57b00  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName();
extern uint64_t BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName

// @f4 0x142a57b20  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedure {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedure();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedure() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedure);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedure

// @f4 0x142a57b40  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedure {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedure();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedure() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedure);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedure

// @f4 0x142a57b60  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedure {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedure();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedure() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedure);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedure

// @f4 0x142a57b80  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName();
extern uint64_t BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName

// @f4 0x142a57ba0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedure {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedure();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedure() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedure);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedure

// @f4 0x142a57bc0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedure {
extern float DEG_1_BGSProcedure;
extern float real_41700000;
extern float DEG_15_BGSProcedure;

void init_DEG_15_BGSProcedure()
{
	DEG_15_BGSProcedure = real_41700000 * DEG_1_BGSProcedure;
}
}   // namespace ns_init_DEG_15_BGSProcedure

// @f4 0x142a57be0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedure {
extern float DEG_TO_RAD_BGSProcedure;
extern float DEG_1_BGSProcedure;

void init_DEG_1_BGSProcedure()
{
    DEG_1_BGSProcedure = DEG_TO_RAD_BGSProcedure;
}
}   // namespace ns_init_DEG_1_BGSProcedure

// @f4 0x142a57c00  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedure[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedure()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedure, 0);
}

// @f4 0x142a57c10  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedure {
extern float fHk2BSScaleSC_BGSProcedure;
extern float fBS2HkScaleSC_BGSProcedure;

float init_bhkConvert_fBS2HkScaleSC_BGSProcedure()
{
    fBS2HkScaleSC_BGSProcedure = 1.0f / fHk2BSScaleSC_BGSProcedure;
    return 1.0f / fHk2BSScaleSC_BGSProcedure;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedure

// @f4 0x142a57c30  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedure {
extern float DEG_15_BGSProcedure;
extern float fMaxAngleToConsiderForwardC_BGSProcedure;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedure()
{
    fMaxAngleToConsiderForwardC_BGSProcedure = DEG_15_BGSProcedure;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedure

// @f4 0x142a57c50  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedure {
extern float DEG_15_BGSProcedure;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedure;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedure()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedure = DEG_15_BGSProcedure;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedure

// @f4 0x142a57c70  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedure {
extern float DEG_1_BGSProcedure;
extern float fSmallAngleS_BGSProcedure;

void init_Movement_Constants_fSmallAngleS_BGSProcedure()
{
    fSmallAngleS_BGSProcedure = DEG_1_BGSProcedure;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedure

// @f4 0x142a57c90  bspathfinding/MovementDefines.h:208
extern float DEG_1_BGSProcedure;
extern float fSmallAngleSpeedS_BGSProcedure;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedure()
{
    fSmallAngleSpeedS_BGSProcedure = DEG_1_BGSProcedure;
}

// @f4 0x142a57cb0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedure {
extern float fBS2HkScaleSC_BGSProcedure;
extern float vBS2HkScaleSC_BGSProcedure;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedure;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedure;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedure()
{
	vBS2HkScaleSC_BGSProcedure = fBS2HkScaleSC_BGSProcedure;
	vBS2HkScaleSC_m128_f32_1_BGSProcedure = fBS2HkScaleSC_BGSProcedure;
	vBS2HkScaleSC_m128_f32_2_BGSProcedure = fBS2HkScaleSC_BGSProcedure;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedure

// @f4 0x142a57ce0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedure {
extern float fHk2BSScaleSC_BGSProcedure;
extern float vHk2BSScaleSC_BGSProcedure;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedure;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedure;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedure()
{
	vHk2BSScaleSC_BGSProcedure = fHk2BSScaleSC_BGSProcedure;
	vHk2BSScaleSC_m128_f32_1_BGSProcedure = fHk2BSScaleSC_BGSProcedure;
	vHk2BSScaleSC_m128_f32_2_BGSProcedure = fHk2BSScaleSC_BGSProcedure;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedure

// @f4 0x142bb9080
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

// @f4 0x142bb90e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedure {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedure()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedure

// @f4 0x142bb90f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedure {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedure()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedure

// @f4 0x142bb9100
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedure {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedure()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedure

// @f4 0x142bb9110
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedure {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedure()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedure

// @f4 0x142bb9120
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes

// @f4 0x142bb9130
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName

// @f4 0x142bb9140
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedure {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedure() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedure

// @f4 0x142bb9150
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName

// @f4 0x142bb9160
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedure {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedure() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedure

// @f4 0x142bb9170
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName

// @f4 0x142bb9180
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedure {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedure() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedure

// @f4 0x142bb9190
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedure {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedure() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedure

// @f4 0x142bb91a0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedure() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }

// @f4 0x142bb91b0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName

// @f4 0x142bb91c0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedure {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedure() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedure

// @f4 0x142bb91d0
namespace ns_atexit_BGSProcedureDone_InitSDM_autoRegBGSProcedureDone {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureDone;

void atexit_BGSProcedureDone_InitSDM_autoRegBGSProcedureDone()
{
    autoRegBGSProcedureDone = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureDone_InitSDM_autoRegBGSProcedureDone
