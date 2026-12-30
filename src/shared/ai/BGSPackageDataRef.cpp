// Functions of shared/ai/BGSPackageDataRef in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <new>
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/IAIWorldLocation.h"
#include "shared/IPackageData.h"
#include "shared/ManagedObject.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/OwnerStandIn.h"
#include "shared/BGSPackageDataList.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "types/PackageTarget.h"
#include "types/IAITarget.h"
#include "types/PACK_TARG_FILE_ALT.h"
#include "types/PACK_TARG_FILE.h"
#include "enums/BSContainer.h"

// @f4 0x1406b1110  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSPackageDataRef_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSPackageDataRef_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSPackageDataRef_lambda_3917b636_operator_call

// @f4 0x1406b1160  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPackageDataRef_lambda_4b841932_operator_call {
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

bool BGSPackageDataRef_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSPackageDataRef_lambda_4b841932_operator_call

// @f4 0x1406b11c0  game/ai/AIProcess.h:1380
namespace ns_BGSPackageDataRef_lambda_04a6b642_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSPackageDataRef_lambda_04a6b642_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSPackageDataRef_lambda_04a6b642_operator_call

// @f4 0x1406b11f0  game/ai/AIProcess.h:1395
namespace ns_BGSPackageDataRef_lambda_9316c347_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSPackageDataRef_lambda_9316c347_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSPackageDataRef_lambda_9316c347_operator_call

// @f4 0x1406b1210  shared/ai/BGSPackageDataRef.cpp:95
namespace ns_BGSPackageDataRef_AllocateLocation {
// Private declarations: the shared headers do not define these yet.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    volatile long refCount;
};

class ExtraDataList;
class BGSPrimitive;

class TESForm {
public:
    virtual ~TESForm();
    uint32_t formFlags;
    uint32_t formID;
    uint64_t sourceFiles;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t formPad;
    uint32_t formExtra;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint64_t fields_30[26];
    ExtraDataList* extraDataList;
};

class TESQuest;

struct AIWorldLocationContext {
    TESObjectREFR* rUser;
    const BGSPackageDataList* rPackageData;
    const TESQuest* pQuest;
};

struct AITargetContext {
    TESObjectREFR* rUser;
    const TESQuest* pQuest;
};

struct ObjectHandle {
    uint32_t value;
    ObjectHandle() throw() : value(0) {}
};

struct SmartRef {
    TESObjectREFR* ptr;
    SmartRef() throw() : ptr(0) {}
    explicit SmartRef(TESObjectREFR* p) throw() : ptr(p)
    {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~SmartRef() throw()
    {
        if (ptr) {
            BSHandleRefObject* object = ptr;
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0) object->DeleteThis();
        }
    }
    explicit SmartRef(const ObjectHandle& handle) throw();
    operator bool() const { return ptr != 0; }
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectHandle& handle, SmartRef& out) throw();

inline SmartRef::SmartRef(const ObjectHandle& handle) throw() : ptr(0) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this); }

class PackageTarget {
public:
    ObjectHandle PackageTarget_GetRef(AITargetContext& context) const throw();
};

BGSPrimitive* ExtraDataList_GetPrimitive(const ExtraDataList* list) throw();
IAIWorldLocation* BGSAIWorldLocationPrimitive_Allocate(const SmartRef& ref) throw();
IAIWorldLocation* BGSAIWorldLocationRefRadius_Allocate(const SmartRef& ref, float radius) throw();

class BGSPackageDataRef {
public:
    uint64_t fields_08[2];
    PackageTarget* target;
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& arContext) const;
};

extern float fAIDistanceRadiusMinLocation_uValue_str;
float TESObjectREFR_GetRadius(const TESObjectREFR* ref) throw();

// Files allocations under a memory context for the lifetime of the object.
struct MemoryContextScope {
    uint32_t previous;
    explicit MemoryContextScope(uint32_t context) throw() : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() throw() { etMemContextS = previous; }
};

// src: PC_PDB_2019 0x1406b1210
const IAIWorldLocation* BGSPackageDataRef::AllocateLocation(AIWorldLocationContext& arContext) const
{
    MemoryContextScope memoryContext(0x70);
    SmartRef spUser(arContext.rUser);
    AITargetContext targContext = { arContext.rUser, arContext.pQuest };
    SmartRef spRef(target->PackageTarget_GetRef(targContext));
    float radius = fAIDistanceRadiusMinLocation_uValue_str;
    IAIWorldLocation* result;
    if (spRef) {
        TESObjectREFR* ref = spRef.ptr->formType == 0x41 ? spRef.ptr : 0;
        if (ref) radius += TESObjectREFR_GetRadius(spRef.ptr);
    }
    if (spRef && ExtraDataList_GetPrimitive(spRef.ptr->extraDataList)) {
        result = BGSAIWorldLocationPrimitive_Allocate(spRef);
    } else {
        const SmartRef& location = spRef ? spRef : spUser;
        result = BGSAIWorldLocationRefRadius_Allocate(location, radius);
    }
    return result;
}
}   // namespace ns_BGSPackageDataRef_AllocateLocation

// @f4 0x1406b1380  shared/ai/BGSPackageDataRef.cpp:158
namespace ns_BGSPackageDataRef_GetRefOrContainer {
struct BGSPackageDataRef;

struct BGSPackageDataRef
{
	char pad00[0x18];
	unsigned __int64 Pointer;
};

void PackageTarget_GetRef(unsigned __int64);

unsigned __int64 BGSPackageDataRef_GetRefOrContainer(BGSPackageDataRef* apThis, unsigned __int64 auiArg1)
{
	PackageTarget_GetRef(apThis->Pointer);
	return auiArg1;
}
}   // namespace ns_BGSPackageDataRef_GetRefOrContainer

// @f4 0x1406b1430  shared/ai/BGSPackageDataRef.cpp:185
namespace ns_BGSPackageDataRef_GetAcquireType {
// src: RTTI .?AVBGSPackageDataRef@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRef {
public:
    virtual uint32_t GetAcquireType();  // vtable slot 6
    virtual bool GetHasFurtherTargets();  // vtable slot 8
    virtual void AdvanceToNextTarget();  // vtable slot 9
    virtual uint32_t GetCount();  // vtable slot 10
};

// Returns the constant 1 for this class.
uint32_t BGSPackageDataRef::GetAcquireType()
{
    return 1;
}
}   // namespace ns_BGSPackageDataRef_GetAcquireType

// @f4 0x1406b1440  shared/ai/BGSPackageDataRef.cpp:196
namespace ns_BGSPackageDataRef_IsValidTarget {
struct Handle {
    uint32_t value;
};

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long count;

    void Release()
    {
        if (!(_InterlockedDecrement(&count) & 0x3ff))
            DeleteThis();
    }
};

struct TESObjectREFR {
    uint64_t formState[4];
    NiRefObject handleRefCount;
};

struct ReferencePointer {
    TESObjectREFR* object;

    void Release()
    {
        if (object)
            object->handleRefCount.Release();
    }
};

struct Alias;
struct AliasContext;

struct BGSPackageDataRef {
    void* conditionType;
    void* conditionData;
    void* NameAndFlags;
    Alias* Pointer;
};

const Handle* PackageTarget_GetRef(const Alias*, Handle*, const AliasContext*);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const Handle*, ReferencePointer*);

bool BGSPackageDataRef_IsValidTarget(const BGSPackageDataRef* condition, const AliasContext* arContext, const TESObjectREFR* apRef)
{
    Handle handleStorage;
    const Handle* handle = PackageTarget_GetRef(condition->Pointer, &handleStorage, arContext);
    ReferencePointer spref = {0};
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, &spref);
    ReferencePointer reference = spref;
    const bool matches = reference.object && reference.object == apRef;
    reference.Release();
    return matches;
}
}   // namespace ns_BGSPackageDataRef_IsValidTarget

// @f4 0x1406b14c0  shared/ai/BGSPackageDataRef.cpp:208
namespace ns_BGSPackageDataRef_GetHasFurtherTargets {
// src: RTTI .?AVBGSPackageDataRef@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRef {
public:
    virtual uint32_t GetAcquireType();  // vtable slot 6
    virtual bool GetHasFurtherTargets();  // vtable slot 8
    virtual void AdvanceToNextTarget();  // vtable slot 9
    virtual uint32_t GetCount();  // vtable slot 10
};

// Always answers false for this class.
bool BGSPackageDataRef::GetHasFurtherTargets()
{
    return false;
}
}   // namespace ns_BGSPackageDataRef_GetHasFurtherTargets

// @f4 0x1406b14d0  shared/ai/BGSPackageDataRef.cpp:219
namespace ns_BGSPackageDataRef_AdvanceToNextTarget {
// src: RTTI .?AVBGSPackageDataRef@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRef {
public:
    virtual uint32_t GetAcquireType();  // vtable slot 6
    virtual bool GetHasFurtherTargets();  // vtable slot 8
    virtual void AdvanceToNextTarget();  // vtable slot 9
    virtual uint32_t GetCount();  // vtable slot 10
};

// Does nothing in this class.
void BGSPackageDataRef::AdvanceToNextTarget()
{
}
}   // namespace ns_BGSPackageDataRef_AdvanceToNextTarget

// @f4 0x1406b14e0  shared/ai/BGSPackageDataRef.cpp:245
namespace ns_BGSPackageDataRef_GetCount {
// src: RTTI .?AVBGSPackageDataRef@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRef {
public:
    virtual uint32_t GetAcquireType();  // vtable slot 6
    virtual bool GetHasFurtherTargets();  // vtable slot 8
    virtual void AdvanceToNextTarget();  // vtable slot 9
    virtual uint32_t GetCount();  // vtable slot 10
};

// Returns the constant 1 for this class.
uint32_t BGSPackageDataRef::GetCount()
{
    return 1;
}
}   // namespace ns_BGSPackageDataRef_GetCount

// @f4 0x1406b14f0  shared/ai/BGSPackageDataRef.cpp:227
namespace ns_BGSPackageDataRef_Validate {
class TESQuest;

extern const uint32_t BSUntypedPointerHandle_21_5_hNull;    // invalid handle

struct HandleEntry
{
    uint32_t flags;         // bit 26 = in use, bits 21..25 = serial
    uint32_t pad;
    struct HandleObject* object;
};

struct HandleObject
{
    char pad00[8];
    uint32_t refCountAndIndex;  // 0x08: handle index in the upper bits
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <unsigned A, unsigned B>
class BSUntypedPointerHandle
{
public:
    uint32_t iBits;
};


inline bool IsHandleValid(uint32_t handle)
{
    uint32_t index = handle & 0x1FFFFF;
    const HandleEntry* entry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    uint32_t flags = entry->flags;
    bool valid = false;
    if (((flags >> 26) & 1) && !((handle ^ flags) & 0x3E00000))
        valid = (entry->object->refCountAndIndex >> 11) == index;
    return valid;
}

class BGSPackageDataValidationContext
{
public:
    TESObjectREFR* rUser;
    const TESQuest* pQuest;
};

class AITargetContext
{
public:
    TESObjectREFR* rUser;
    const TESQuest* pQuest;
};

class PackageTarget
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetRef(AITargetContext& arContext) const;
};

class BGSPackageData
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual bool Validate(BGSPackageDataValidationContext& arContext) const;
};

class BGSPackageDataRef : public BGSPackageData
{
public:
    // src: PC_PDB_2019 0x1406b14f0
    virtual bool Validate(BGSPackageDataValidationContext& arContext) const;

    char pad08[8];
    PackageTarget* pData;       // 0x10
};

bool BGSPackageDataRef::Validate(BGSPackageDataValidationContext& arContext) const
{
    AITargetContext context;
    context.rUser = arContext.rUser;
    context.pQuest = arContext.pQuest;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href = pData->GetRef(context);
    return IsHandleValid(href.iBits);
}
}   // namespace ns_BGSPackageDataRef_Validate

// @f4 0x1406b1570  shared/ai/BGSPackageDataRef.cpp:259
struct Object;
struct Arg3;
struct Local8;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Arg3
{
	unsigned int u0;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

unsigned int PackageTarget_GetTargType(unsigned __int64);
unsigned int PackageTarget_GetTargInterruptData(unsigned __int64);
void PackageTarget_SetTargType(unsigned __int64, unsigned int);
void PackageTarget_SetTargReference_BSPointerHandle(unsigned __int64, void*);

void BGSPackageDataRef_RemapInterruptData(Object* apThis, unsigned int auiArg1, void*, Arg3* apArg3)
{
	Local8 kLocal8;
	unsigned int u102 = PackageTarget_GetTargType(apThis->u10);
	if ((unsigned int)u102 == 5)
	{
	unsigned int u103 = PackageTarget_GetTargInterruptData(apThis->u10);
	if ((unsigned int)u103 == (unsigned int)auiArg1)
	{
	PackageTarget_SetTargType(apThis->u10, 0);
	unsigned __int64 u104 = apThis->u10;
	kLocal8.u0 = apArg3->u0;
	PackageTarget_SetTargReference_BSPointerHandle(u104, &kLocal8);
	}
	}
}

// @f4 0x1406b1720  shared/ai/BGSPackageDataRef.cpp:272
namespace ns_BGSPackageDataRef_GetDescription {
struct Part;
void PackageTarget_GetDescription(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct BGSPackageDataRef {
    char unknown000[0x10];
    Part* NameAndFlags;

    void BGSPackageDataRef_GetDescription();
};

// Hands the part on when there is one.
void BGSPackageDataRef::BGSPackageDataRef_GetDescription()
{
    if (NameAndFlags)
        PackageTarget_GetDescription(NameAndFlags);
}
}   // namespace ns_BGSPackageDataRef_GetDescription

// @f4 0x1406b1740  shared/ai/BGSPackageDataRef.cpp:283
namespace ns_BGSPackageDataRef_SaveGame {
// BGSPackageDataRef_SaveGame: passes the call on to the object held at +0x10.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void PackageTarget_SaveGame();
};

struct BGSPackageDataRef {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void BGSPackageDataRef_SaveGame();
};

void BGSPackageDataRef::BGSPackageDataRef_SaveGame()
{
    inner->PackageTarget_SaveGame();
}
}   // namespace ns_BGSPackageDataRef_SaveGame

// @f4 0x1406b1750  shared/ai/BGSPackageDataRef.cpp:290
namespace ns_BGSPackageDataRef_LoadGame {
// BGSPackageDataRef_LoadGame: passes the call on to the object held at +0x10.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void PackageTarget_LoadGame();
};

struct BGSPackageDataRef {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void BGSPackageDataRef_LoadGame();
};

void BGSPackageDataRef::BGSPackageDataRef_LoadGame()
{
    inner->PackageTarget_LoadGame();
}
}   // namespace ns_BGSPackageDataRef_LoadGame

// @f4 0x1406b1760  shared/ai/BGSPackageDataRef.cpp:297
namespace ns_BGSPackageDataRef_InitLoadGame {
// BGSPackageDataRef_InitLoadGame: passes the call on to the object held at +0x10.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void PackageTarget_LoadGame();
};

struct BGSPackageDataRef {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void BGSPackageDataRef_InitLoadGame();
};

void BGSPackageDataRef::BGSPackageDataRef_InitLoadGame()
{
    inner->PackageTarget_LoadGame();
}
}   // namespace ns_BGSPackageDataRef_InitLoadGame

// @f4 0x1406b1770  shared/ai/BGSPackageDataRef.cpp:58
namespace ns_BGSPackageDataRef_InternalLoad {
struct SaveRecord;




struct BGSPackageDataRef
{
    void* dispatch;
    SaveRecord* record;
    void* NameAndFlags;
    PackageTarget* Pointer;
};

uint32_t TESFile_GetTESChunk(SaveRecord* record);
void TESFile_NextChunk(SaveRecord* record);
bool TESFile_GetChunkData_uint(SaveRecord* record, void* data, uint32_t size);
PackageTarget* PackageTarget_ctor_PACK_TARG_FILE_ALT(PackageTarget* value, const PACK_TARG_FILE_ALT* packed);
PackageTarget* PackageTarget_ctor_PACK_TARG_FILE(PackageTarget* value, const PACK_TARG_FILE* packed);
void PackageTarget_dtor(PackageTarget* value);

void BGSPackageDataRef_InternalLoad(BGSPackageDataRef* reader, SaveRecord* apFile)
{
    PackageTarget temporary;

    const uint32_t tag = TESFile_GetTESChunk(apFile);
    if (tag == 'ADTP')
    {
        PACK_TARG_FILE_ALT PTData = {};
        TESFile_GetChunkData_uint(apFile, &PTData, sizeof(PTData));
        TESFile_NextChunk(apFile);
        *reader->Pointer = *PackageTarget_ctor_PACK_TARG_FILE_ALT(&temporary, &PTData);
    }
    else if (tag == 'TDTP')
    {
        PACK_TARG_FILE PTData = {};
        TESFile_GetChunkData_uint(apFile, &PTData, sizeof(PTData));
        TESFile_NextChunk(apFile);
        *reader->Pointer = *PackageTarget_ctor_PACK_TARG_FILE(&temporary, &PTData);
    }
    else
    {
        return;
    }

    PackageTarget_dtor(&temporary);
}
}   // namespace ns_BGSPackageDataRef_InternalLoad

// @f4 0x1406b1920  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSPackageDataRef_lambda_b2dd4ca3_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSPackageDataRef_lambda_b2dd4ca3_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSPackageDataRef_lambda_b2dd4ca3_operator_call

// @f4 0x1406b19a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSPackageDataRef_lambda_a5b171e1_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSPackageDataRef_lambda_a5b171e1_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSPackageDataRef_lambda_a5b171e1_operator_call

// @f4 0x1406b1a50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPackageDataRef_lambda_7c816417_operator_call {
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

bool BGSPackageDataRef_lambda_7c816417_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSPackageDataRef_lambda_7c816417_operator_call

// @f4 0x1406b1aa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPackageDataRef_lambda_7c816417_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSPackageDataRef_lambda_7c816417_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSPackageDataRef_lambda_7c816417_helper_func_cdecl

// @f4 0x1406b1b20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPackageDataRef_lambda_fc05bb69_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSPackageDataRef_lambda_fc05bb69_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSPackageDataRef_lambda_fc05bb69_operator_call

// @f4 0x1406b1b40  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSPackageDataRef_lambda_fc05bb69_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x1406b1b90  game/ai/AIProcess.h:1441
namespace ns_BGSPackageDataRef_lambda_c22820d6_operator_call {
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
}   // namespace ns_BGSPackageDataRef_lambda_c22820d6_operator_call

// @f4 0x1406b1bd0  game/ai/AIProcess.h:1453
namespace ns_BGSPackageDataRef_lambda_2cc2ed8e_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSPackageDataRef_lambda_2cc2ed8e_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSPackageDataRef_lambda_2cc2ed8e_operator_call

// @f4 0x1406b1c10  game/ai/AIProcess.h:1441
namespace ns_BGSPackageDataRef_lambda_26a78cf4_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSPackageDataRef_lambda_26a78cf4_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSPackageDataRef_lambda_26a78cf4_operator_call

// @f4 0x1406b1c40  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSPackageDataRef {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRef, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSPackageDataRef;
// vtable of AutoRegisterCreator<BGSPackageDataRef, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterCreator_vftable_BGSPackageDataRef;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IPackageData();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataRef, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataRef(const void** creator, const BSFixedString& arIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_BGSPackageDataRef;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IPackageData()) + 8, arIdentifier, &self);
    *creator = &AutoRegisterCreator_vftable_BGSPackageDataRef;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageDataRef

// @f4 0x1406b1c90  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSPackageDataRef {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRef, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSPackageDataRef;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IPackageData();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRef, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataRef(const void** creator, const BSFixedString& aIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_BGSPackageDataRef;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IPackageData()) + 8, aIdentifier, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageDataRef

// @f4 0x1406b1da0
namespace ns_BGSPackageDataRef_ctor {
struct BGSPackageDataRef
{
	void** pVtable;
	void** pVtable8;
};
extern void* BGSPackageDataRef_vftable_IAIWorldLocationHandle[];
void BGSPackageDataPointerTemplate_ctor_IAITarget(BGSPackageDataRef* apThis);
extern void* BGSPackageDataRef_vftable_IPackageData[];

BGSPackageDataRef* BGSPackageDataRef_ctor(BGSPackageDataRef* apThis)
{
	BGSPackageDataPointerTemplate_ctor_IAITarget(apThis);
	apThis->pVtable = BGSPackageDataRef_vftable_IAIWorldLocationHandle;
	apThis->pVtable8 = BGSPackageDataRef_vftable_IPackageData;
	return apThis;
}
}   // namespace ns_BGSPackageDataRef_ctor

// @f4 0x1406b1df0  shared/ai/BGSNamedPackageData.h:465
namespace ns_BGSPackageDataPointerTemplate_dtor_IAITarget {
extern uint8_t IPackageData_vftable[];
extern uint8_t IAIWorldLocationHandle_vftable[];
extern uint8_t BGSNamedPackageData_IAITarget_vftable_IAIWorldLocationHandle[];
extern uint8_t BGSNamedPackageData_IAITarget_vftable_IPackageData[];
extern uint8_t BGSPackageDataPointerTemplate_vftable_IAITarget_kPackageDataRef2TypeName_IAIWorldLocationHandle[];
extern uint8_t BGSPackageDataPointerTemplate_vftable_IAITarget_PackageTarget_kPackageDataRef2TypeName[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void PackageTarget_dtor(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);

void BGSPackageDataPointerTemplate_dtor_IAITarget(uint64_t *self)

{
  int64_t value1;

  value1 = self[3];
  *self = (uint64_t)BGSPackageDataPointerTemplate_vftable_IAITarget_kPackageDataRef2TypeName_IAIWorldLocationHandle;
  self[1] = (uint64_t)BGSPackageDataPointerTemplate_vftable_IAITarget_PackageTarget_kPackageDataRef2TypeName;
  if (value1 != 0) {
    PackageTarget_dtor((uint64_t)(value1));
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
  }
  self[2] = self[2] & 0xfffffffffffffffc;
  *self = (uint64_t)BGSNamedPackageData_IAITarget_vftable_IAIWorldLocationHandle;
  self[1] = (uint64_t)BGSNamedPackageData_IAITarget_vftable_IPackageData;
  BSFixedString_dtor((uint64_t)(self + 2));
  self[1] = (uint64_t)IPackageData_vftable;
  *self = (uint64_t)IAIWorldLocationHandle_vftable;
  return;
}
}   // namespace ns_BGSPackageDataPointerTemplate_dtor_IAITarget

// @f4 0x1406b1ed0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageDataRef {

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
//   AutoRegisterCreator<BGSPackageDataRef, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataRef_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageDataRef

// @f4 0x1406b1f20
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageDataRef {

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
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRef, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataRef_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageDataRef

// @f4 0x1406b1f70
namespace ns_BGSPackageDataPointerTemplate_scalar_deleting_dtor_IAITarget {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSPackageDataPointerTemplate_dtor_IAITarget(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSPackageDataPointerTemplate_scalar_deleting_dtor_IAITarget(void* object, uint32_t flags)
{
    BGSPackageDataPointerTemplate_dtor_IAITarget(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSPackageDataPointerTemplate_scalar_deleting_dtor_IAITarget

// @f4 0x1406b1fd0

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

// src: RTTI (BSTDerivedCreator<BGSPackageDataRef, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataRef_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}

// @f4 0x1406b2020
namespace ns_BGSPackageDataRef_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSPackageDataPointerTemplate_dtor_IAITarget(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSPackageDataRef_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSPackageDataPointerTemplate_dtor_IAITarget(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSPackageDataRef_scalar_deleting_dtor

// @f4 0x1406b2080  shared/ai/BGSNamedPackageData.h:488
namespace ns_BGSPackageDataPointerTemplate_Compare_IAITarget {
// src: PC_PDB_2019 0x1406b2080




// The name of the package-data type this selector stores.
extern const BSFixedString kPackageDataRef2TypeName;

// Package data that carries an interned name; the low two bits of the name are flags.
template <class T>
class BGSNamedPackageData : public T
{
public:
	uintptr_t m_name;   // 0x10
};

// Package data holding a pointer to a package target.
template <class Base, class Target, const BSFixedString& TypeName>
class BGSPackageDataPointerTemplate : public BGSNamedPackageData<Base>
{
public:
	virtual bool Compare(const IPackageData* apCompare) const;

	Target* m_pPointer;   // 0x18
};

// How this selector's own storage is laid out: its name, then the target pointer.
struct PointerDataStorage
{
	void* m_pVtable;            // 0x00
	uintptr_t m_name;           // 0x08
	PackageTarget* m_pPointer;  // 0x10
};

// Tells whether this package data differs from apCompare: another name, or another target.
template <class Base, class Target, const BSFixedString& TypeName>
bool BGSPackageDataPointerTemplate<Base, Target, TypeName>::Compare(const IPackageData* apCompare) const
{
	const PointerDataStorage* pSelf = (const PointerDataStorage*)this;
	const BGSNamedPackageData<Base>* pNamed = dynamic_cast<const BGSNamedPackageData<Base>*>(apCompare);
	bool bDiffers = pNamed == 0 || ((pNamed->m_name ^ pSelf->m_name) & ~(uintptr_t)3) != 0;
	if (bDiffers << 1)
		return bDiffers;

	const BGSPackageDataPointerTemplate* pOther = dynamic_cast<const BGSPackageDataPointerTemplate*>(apCompare);
	if (pOther == 0 || pSelf->m_pPointer->Compare(pOther->m_pPointer))
		return true;
	return false;
}

template class BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName>;
}   // namespace ns_BGSPackageDataPointerTemplate_Compare_IAITarget

// @f4 0x1406b2120  shared/ai/BGSNamedPackageData.h:471
namespace ns_BGSPackageDataPointerTemplate_Copy_IAITarget {
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flags);
extern "C" void PackageTarget_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* lock, void* a);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, bool b, bool c);
extern "C" uint8_t* PackageTarget_ctor(uint8_t* self);
extern "C" void PackageTarget_Copy(void* self, void* src);
extern "C" void* BGSPackageDataPointerTemplate_IAITarget;
extern "C" void* IPackageData_RTTI_Type_Descriptor;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x10];
    void* unk10;
};

extern "C" void BGSPackageDataPointerTemplate_Copy_IAITarget(Cls* self, void* apSource)
{
    void* casted = RTDynamicCast(apSource, nullptr, &IPackageData_RTTI_Type_Descriptor, &BGSPackageDataPointerTemplate_IAITarget, 0);
    if (casted == nullptr) {
        return;
    }
    void* rsi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(casted) + 0x18);
    if (rsi == nullptr) {
        return;
    }
    void* rdi = self->unk10;
    if (rdi != nullptr) {
        PackageTarget_dtor(rdi);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
    }
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, false, false);
    void* rbx = nullptr;
    if (mem != nullptr) {
        rbx = PackageTarget_ctor(static_cast<uint8_t*>(mem));
    }
    self->unk10 = rbx;
    PackageTarget_Copy(rbx, rsi);
}
}   // namespace ns_BGSPackageDataPointerTemplate_Copy_IAITarget

// @f4 0x1406b2220  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSPackageDataRef_IPackageData_Create {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7BGSPackageDataRef@@6B@
extern const void* const BGSPackageDataRef_vftable_IAIWorldLocationHandle[];
// src: RTTI vtable ??_7BGSPackageDataRef@@6BIPackageData@@@
extern const void* const BGSPackageDataRef_vftable_IPackageData[];

// BGSPackageDataRef (src: RTTI), 0x20 bytes
struct BGSPackageDataRef {
    const void* const* vtable;
    const void* const* vtableIPackageData;
    char unknown10[0x10];
};

// base class constructor
void BGSPackageDataPointerTemplate_ctor_IAITarget(BGSPackageDataRef* object);

// src: RTTI (allocates and constructs a BGSPackageDataRef)
void* CreateBGSPackageDataRef()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BGSPackageDataRef* object = static_cast<BGSPackageDataRef*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(BGSPackageDataRef), 0, false));
    if (object) {
        BGSPackageDataPointerTemplate_ctor_IAITarget(object);
        object->vtable = BGSPackageDataRef_vftable_IAIWorldLocationHandle;
        object->vtableIPackageData = BGSPackageDataRef_vftable_IPackageData;
        return &object->vtableIPackageData;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_BGSPackageDataRef_IPackageData_Create

// @f4 0x1406b2290  bssystem/bstcreatefactory.h:111
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSPackageDataRef_IPackageData_Destroy(void*, IPackageData* product)
{
    delete product;
}
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406b22b0  shared/ai/BGSNamedPackageData.h:532
namespace ns_BGSPackageDataPointerTemplate_InitItem_IAITarget {
struct Part;
void PackageTarget_InitItem(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void BGSPackageDataPointerTemplate_InitItem_IAITarget();
};

// Hands the part on when there is one.
void Owner::BGSPackageDataPointerTemplate_InitItem_IAITarget()
{
    if (part)
        PackageTarget_InitItem(part);
}
}   // namespace ns_BGSPackageDataPointerTemplate_InitItem_IAITarget

// @f4 0x1406b22c0  shared/ai/BGSNamedPackageData.h:546
extern "C" {
    void BGSNamedPackageData_IAITarget_Load(void* param);
}

struct TargetObject {
    const void* vtable;
};

void BGSPackageDataPointerTemplate_Load_IAITarget(void* self, void* apFile) {
    BGSNamedPackageData_IAITarget_Load(self);

    void* rbx = self;
    void* rdi = apFile;

    void* vtable_ptr_addr = (uint8_t*)rbx - 8;
    void* vtable_ptr = *(void**)vtable_ptr_addr;

    typedef void (*VirtualFuncPtr)(void*, void*);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(*(void**)((uintptr_t)vtable_ptr + 0x60));

    func(vtable_ptr_addr, rdi);
}

// @f4 0x1406b2320  shared/ai/BGSNamedPackageData.h:553
namespace ns_BGSPackageDataPointerTemplate_QType_IAITarget {
class BSFixedString;
extern const BSFixedString kPackageDataRef2TypeName_2;

class IAITarget;
class PackageTarget;

template <class Base, class Value, const BSFixedString& TypeName>
class BGSPackageDataPointerTemplate;

template <>
class BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName_2> {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the package data specialization and its type-name string.
const BSFixedString& BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName_2>::GetTypeName() const
{
    return kPackageDataRef2TypeName_2;
}
}   // namespace ns_BGSPackageDataPointerTemplate_QType_IAITarget

// @f4 0x1406b2330  shared/ai/BGSPackageData.h:66
// Returns the pointer stored first in the given object.
// src: reasoned name from the field read
void* BGSPackageDataValidationContext_QUser(void** object)
{
    return *object;
}

// @f4 0x1406b2340  shared/ai/BGSNamedPackageData.h:551
// Always true (a trivial override).
bool BGSPackageDataPointerTemplate_Validate_IAITarget()
{
    return true;
}

// @f4 0x142a56bf0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageDataRef {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageDataRef();
extern uint64_t BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageDataRef() {
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageDataRef);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageDataRef

// @f4 0x142a56c10  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageDataRef {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageDataRef();
extern uint64_t BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageDataRef() {
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageDataRef);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageDataRef

// @f4 0x142a56c30  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSPackageDataRef {
extern float DEG_1_BGSPackageDataRef;
extern float real_41700000;
extern float DEG_15_BGSPackageDataRef;

void init_DEG_15_BGSPackageDataRef()
{
	DEG_15_BGSPackageDataRef = real_41700000 * DEG_1_BGSPackageDataRef;
}
}   // namespace ns_init_DEG_15_BGSPackageDataRef

// @f4 0x142a56c50  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSPackageDataRef {
extern float DEG_TO_RAD_BGSPackageDataRef;
extern float DEG_1_BGSPackageDataRef;

void init_DEG_1_BGSPackageDataRef()
{
    DEG_1_BGSPackageDataRef = DEG_TO_RAD_BGSPackageDataRef;
}
}   // namespace ns_init_DEG_1_BGSPackageDataRef

// @f4 0x142a56c70  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSPackageDataRef[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSPackageDataRef()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSPackageDataRef, 0);
}

// @f4 0x142a56c80  shared/ai/BGSPackageDataRef.cpp:305
struct BSTScatterTable {
    uint8_t pad[0x1818];
    void* entries;
};

struct LocalBSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
    extern void* autoRegBGSPackageDataRef;
    extern uint64_t kPackageDataRef2TypeName_2;
    extern const void* AutoRegisterCreator_vftable_BGSPackageDataRef[];
    void atexit_autoRegBGSPackageDataRef();
    int atexit(void (*func)(void));
    LocalBSTFactoryManager& BSTSingletonImplicit_QInstance_IPackageData();
    void BSCRC32_GenerateCRC_uint64(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(BSTScatterTable* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor& functor);
    void BSTScatterTableBase_Rehash_IPackageData(BSTScatterTable* tbl);
}

static inline void InsertEntry(BSTScatterTable* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor functor;
    if (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash_IPackageData(table);
        } while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a56c80
int InitCreator() {
    {
        void* creator = &autoRegBGSPackageDataRef;
        LocalBSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_IPackageData();
        InsertEntry(&mgr.table, kPackageDataRef2TypeName_2, creator);
        autoRegBGSPackageDataRef = const_cast<void*>(static_cast<const void*>(AutoRegisterCreator_vftable_BGSPackageDataRef));
    }
    return atexit(atexit_autoRegBGSPackageDataRef);
}

// @f4 0x142a56d50  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSPackageDataRef {
extern float DEG_15_BGSPackageDataRef;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSPackageDataRef;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSPackageDataRef()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSPackageDataRef = DEG_15_BGSPackageDataRef;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSPackageDataRef

// @f4 0x142a56d70  shared/ai/BGSPackageDataRef.cpp:45
namespace ns_init_kPackageDataRef2TypeName {
class BSFixedString;

extern BSFixedString kPackageDataRef2TypeName_2;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_kPackageDataRef2TypeName();
extern int atexit_atonexit(void (*cleanup)());

void init_kPackageDataRef2TypeName()
{
    BSFixedString_ctor_char(&kPackageDataRef2TypeName_2, "SingleRef");
    atexit_atonexit(atexit_kPackageDataRef2TypeName);
}
}   // namespace ns_init_kPackageDataRef2TypeName

// @f4 0x142bb86d0
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPackageDataRef()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}

// @f4 0x142bb8770
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageDataRef {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageDataRef() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageDataRef

// @f4 0x142bb8780
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageDataRef {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageDataRef() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageDataRef

// @f4 0x142bb8790
namespace ns_atexit_autoRegBGSPackageDataRef {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IPackageData_vftable;
extern void* autoRegBGSPackageDataRef;

void atexit_autoRegBGSPackageDataRef()
{
    autoRegBGSPackageDataRef = &IBSTCreator_IPackageData_vftable;
}
}   // namespace ns_atexit_autoRegBGSPackageDataRef

// @f4 0x142bb87a0
namespace ns_atexit_kPackageDataRef2TypeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataRef2TypeName_2;
void BSFixedString_dtor(void *object);

void atexit_kPackageDataRef2TypeName() { BSFixedString_dtor(&kPackageDataRef2TypeName_2); }
}   // namespace ns_atexit_kPackageDataRef2TypeName
