// src/f4staging/f4blk_140700000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <atomic>
#include <stdint.h>

// @f4 0x140709070
namespace f4m_140709070 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140709070(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_140709070(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 16);
}
}   // namespace f4m_140709070

// @f4 0x1407090b0
namespace f4m_1407090b0 {
struct BGSProcedureTreeSimultaneousExecState_ChildInfo;  // BGSProcedureTreeSimultaneousExecState::ChildInfo

// BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>
struct BGSProcedureTreeSimultaneousExecState_ChildInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSProcedureTreeSimultaneousExecState_ChildInfoArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BGSProcedureTreeSimultaneousExecState::ChildInfo) */);
}
}   // namespace f4m_1407090b0

// @f4 0x140709190
namespace f4m_140709190 {
class BSFixedString;
extern BSFixedString DAT_1458cd130;

class BGSProcedureTreeProcedure;
class BGSProcedureTreeConditionalItem;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeProcedure, BGSProcedureTreeConditionalItem> {
public:
    virtual const BSFixedString& FUN_140709190() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeProcedure, BGSProcedureTreeConditionalItem>::FUN_140709190() const
{
    return DAT_1458cd130;
}
}   // namespace f4m_140709190

// @f4 0x1407091a0
namespace f4m_1407091a0 {
struct Inner_1407091a0
{
    uint8_t unk00[0x20];
    void* value; // 0x20
};

struct Object_1407091a0
{
    void* FUN_1407091a0() const;

    Inner_1407091a0* inner; // 0x00
};

// Returns the inner object's value.
void* Object_1407091a0::FUN_1407091a0() const
{
    return inner->value;
}
}   // namespace f4m_1407091a0

// @f4 0x1407091b0
namespace f4m_1407091b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_1407091b0(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1407091b0

// @f4 0x1407091c0
namespace f4m_1407091c0 {
void FUN_1407091c0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1407091c0

// @f4 0x140709220
namespace f4m_140709220 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140709220(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140709220(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140709220

// @f4 0x1407092a0
namespace f4m_1407092a0 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount,
                   uint32_t backCount, uint32_t itemSize);

// A 16-byte element that starts out empty.
struct Item {
    Item() : kind(0), value(0) {}

    uint32_t kind;
    void* value;
};

// An array of the elements, laid out as the engine's dynamic array.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool FUN_1407092a0(uint32_t newSize);

    Item* items() { return static_cast<Item*>(data); }

    // Gives up all elements; the storage is kept.
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    // Grows the storage to hold at least count elements.
    bool Grow(uint32_t count)
    {
        if (capacity == 0) {
            return FUN_141b10ff0(this, count, sizeof(Item));
        }
        return FUN_141b11070(this, count, size, 0, 0, sizeof(Item));
    }

    // Builds count empty elements starting at an index.
    void Construct(uint32_t index, uint32_t count)
    {
        Item* item = &items()[index];
        for (uint32_t i = 0; i < count; ++i) {
            new (item) Item;
            ++item;
        }
    }
};

// Sets the number of elements, growing the storage when needed and building the new elements empty.  Returns false
// when the storage could not grow.
bool ItemArray::FUN_1407092a0(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        result = Grow(newSize);
        if (result) {
            Construct(size, newSize - size);
        }
    } else if (newSize >= size) {
        Construct(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1407092a0

// @f4 0x140709450
namespace f4m_140709450 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140709450(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140709450

// @f4 0x1407094a0
namespace f4m_1407094a0 {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

// Receiver at 0x100 inside the dispatcher.
struct DispatchSink {
    uint32_t unk00;
};

// Global dispatcher; only the sink at 0x100 is used here.
struct Dispatcher {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool FUN_1407094a0(void* unused, Record** recordSlot)
{
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1407094a0

// @f4 0x1407094f0
namespace f4m_1407094f0 {
// src: RTTI .?AVBGSProcedureUseIdleMarker@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureUseIdleMarker {
public:
    virtual uint32_t FUN_1407094f0();  // vtable slot 17
};

// Returns the constant 1 for this class.
uint32_t BGSProcedureUseIdleMarker::FUN_1407094f0()
{
    return 1;
}
}   // namespace f4m_1407094f0

// @f4 0x140709500
namespace f4m_140709500 {
// src: PC_PDB_2019 0x140709500
// virtual void BGSProcedureUseIdleMarker::InitExecState(BGSProcessContext& arContext) const
// (Shared/AI/BGSProcedureUseIdleMarker.cpp): when the execution state holds no valid idle marker yet, asks the
// procedure's target parameter (parameter 0) for it; fails the node when there is no target parameter.

// src: PC_PDB_2019 (BSHandleRefObject, reduced: the handle index lives above bit 11 of the count word)
class BSHandleRefObject
{
public:
    void* vtable;           // 00
    uint32_t uiRefCount;    // 08
};

// src: PC_PDB_2019 (HandleManager entry: in-use bit 26, age bits 21-25, next-free index bits 0-20)
struct HandleEntry
{
    uint32_t uiFlags;               // 00
    BSHandleRefObject* pPointer;    // 08
};

extern HandleEntry DAT_1438cd030[];     // the reference handle table

// src: PC_PDB_2019 (BSUntypedPointerHandle / ObjectRefHandle)
struct ObjectRefHandle
{
    enum
    {
        INDEX_MASK = 0x1fffff,
        AGE_MASK = 0x3e00000,
        ACTIVE_BIT = 26,
        INDEX_SHIFT = 11
    };

    ObjectRefHandle() : uiHandle(0) {}

    bool IsValid() const
    {
        uint32_t index = uiHandle & INDEX_MASK;
        HandleEntry& entry = DAT_1438cd030[index];
        if ((entry.uiFlags & (1 << ACTIVE_BIT)) && !((uiHandle ^ entry.uiFlags) & AGE_MASK))
            return (entry.pPointer->uiRefCount >> INDEX_SHIFT) == index;
        return false;
    }

    uint32_t uiHandle;
};

class Actor;
class TESPackage;

// src: PC_PDB_2019 (BGSProcessParams, reduced)
struct BGSProcessParams
{
    Actor* pActor;          // 00
    void* pPackageData;     // 08
    TESPackage* pPackage;   // 10
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

// Reasoned: the execution state of a use-idle-marker procedure, holding the marker it uses.
class BGSProcedureUseIdleMarkerExecState : public IProcedureTreeExecState
{
public:
    char unk08[0x18 - 0x08];
    ObjectRefHandle hIdleMarker;    // 18
};

// src: PC_PDB_2019 (BGSProcessContext)
struct BGSProcessContext
{
    void SetNodeFailed();

    BGSProcessParams& rParams;              // 00
    IProcedureTreeExecState& rExecState;    // 08
    bool bNodeDone;                         // 10
    bool bNodeSucceeded;                    // 11
    bool bSuccessCompletesPackage;          // 12
};

// src: PC_PDB_2019 (BGSProcedureBase::ParameterArray::GetParam, bound under this name)
void* PackageDataArray_GetAt_1406c09e0(void* apArray, unsigned int auiIndex, void* apPackage);

// src: PC_PDB_2019 (IPackageData, reduced: the package data interface the parameter array stores)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// Reasoned: the context a target is evaluated in (the acting actor and its package data).
struct AITargetContext
{
    AITargetContext(Actor* apActor, void* apPackageData) : pActor(apActor), pPackageData(apPackageData) {}

    Actor* pActor;          // 00
    void* pPackageData;     // 08
};

// src: PC_PDB_2019 (IAITarget, reduced; IPackageData sits at +8)
class IAITargetBase
{
public:
    virtual ~IAITargetBase();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    // Reasoned: the reference the target resolves to in the given context (virtual slot 4).
    virtual ObjectRefHandle GetTargetRef(const AITargetContext& arContext) const;
};

class IAITarget : public IAITargetBase, public IPackageData
{
};

// src: PC_PDB_2019 (BGSProcedureBase, reduced)
class BGSProcedureBase
{
public:
    virtual ~BGSProcedureBase();

    // src: PC_PDB_2019 (BGSProcedureBase::ParameterArray)
    struct ParameterArray
    {
        IPackageData* GetParam(unsigned int auiIndex, BGSProcessParams& arParams) const
        {
            return (IPackageData*)PackageDataArray_GetAt_1406c09e0((void*)this, auiIndex, arParams.pPackage);
        }
        IPackageData* GetParam(unsigned int auiIndex, TESPackage* apPackage) const
        {
            return (IPackageData*)PackageDataArray_GetAt_1406c09e0((void*)this, auiIndex, apPackage);
        }

        char unk00[0x10];
    };

    template <class T>
    T* GetParam(BGSProcessContext& arContext, unsigned int auiIndex) const
    {
        return static_cast<T*>(Params.GetParam(auiIndex, arContext.rParams.pPackage));
    }

    ParameterArray Params;  // 08
};

// src: PC_PDB_2019 (BGSProcedureUseIdleMarker)
class BGSProcedureUseIdleMarker : public BGSProcedureBase
{
public:
    virtual void InitExecState(BGSProcessContext& arContext) const;
};

void BGSProcedureUseIdleMarker::InitExecState(BGSProcessContext& arContext) const
{
    BGSProcedureUseIdleMarkerExecState& rState = static_cast<BGSProcedureUseIdleMarkerExecState&>(arContext.rExecState);
    if (!rState.hIdleMarker.IsValid()) {
        IAITarget* pTarget = GetParam<IAITarget>(arContext, 0);
        if (pTarget) {
            AITargetContext targContext(arContext.rParams.pActor, arContext.rParams.pPackageData);
            rState.hIdleMarker = pTarget->GetTargetRef(targContext);
        } else {
            arContext.SetNodeFailed();
        }
    }
}
}   // namespace f4m_140709500

// @f4 0x1407095d0
namespace f4m_1407095d0 {
extern "C" void* FUN_1406c09e0(void* self, uint64_t key, void* arg);
extern "C" void FUN_140716f70(void* self, void* arg);

extern "C" void FUN_1407095d0(void* self, void* keyPtr, void* out)
{
    void* vtable = *reinterpret_cast<void**>(keyPtr);
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x10);
    void* result = FUN_1406c09e0(reinterpret_cast<uint8_t*>(self) + 8, 0, arg);
    if (result != nullptr) {
        void* obj = reinterpret_cast<uint8_t*>(result) - 8;
        if (obj != nullptr) {
            FUN_140716f70(out, obj);
        }
    }
}
}   // namespace f4m_1407095d0

// @f4 0x140709620
namespace f4m_140709620 {
struct HandleObject
{
    const void* const* vtable;  // 00
    uint32_t handleAndRefCount;  // 08
};

struct HandleEntry
{
    uint32_t state;  // 00
    HandleObject* object;  // 08
};

extern HandleEntry DAT_1438cd030[];

// True when the handle's slot is in use, its age bits agree and the slot's object points back at it.
inline bool IsHandleValid(const uint32_t& handle)
{
    uint32_t index = handle & 0x1fffff;
    HandleEntry& entry = DAT_1438cd030[index];
    uint32_t state = entry.state;
    if ((state & 0x4000000) && ((handle ^ state) & 0x3e00000) == 0)
        return (entry.object->handleAndRefCount >> 11) == index;
    return false;
}

struct UseIdleMarkerExecState
{
    const void* const* vtable;  // 00
    void* unk08;  // 08
    uint32_t unk10;  // 10
    uint32_t unk14;  // 14
    uint32_t markerHandle;  // 18
};

struct ProcedureContext
{
    void* actor;  // 00
    UseIdleMarkerExecState* state;  // 08
    bool failed;  // 10
};

void FUN_140709980(UseIdleMarkerExecState* state, ProcedureContext* context);
void FUN_140717100(ProcedureContext* context);

class BGSProcedureUseIdleMarker  // src: RTTI
{
public:
    virtual ~BGSProcedureUseIdleMarker();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void FUN_140709500(ProcedureContext* context);
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void FUN_140709620(ProcedureContext* context);
};

// Uses the idle marker once its handle is valid (refreshing it once if needed), otherwise marks the procedure failed.
void BGSProcedureUseIdleMarker::FUN_140709620(ProcedureContext* context)
{
    UseIdleMarkerExecState* state = context->state;
    if (IsHandleValid(state->markerHandle))
    {
        FUN_140709980(state, context);
        return;
    }
    FUN_140709500(context);
    if (IsHandleValid(state->markerHandle))
        FUN_140709980(state, context);
    else
        FUN_140717100(context);
}
}   // namespace f4m_140709620

// @f4 0x140709700
namespace f4m_140709700 {
class BGSProcedureUseIdleMarker; // src: RTTI
class IProcedure;                // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* FUN_141b41d40( BSFixedString* outStr, const char* text );
extern "C" void           FUN_141b41fc0( BSFixedString* dst, const BSFixedString* src );
extern "C" void           FUN_141b41e60( BSFixedString* str );
extern "C" void           FUN_141b10830( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           FUN_140010200(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void FUN_140012400( ProcedureFactoryTable* table );
extern "C" int  FUN_142936bcc( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    FUN_141b41fc0( this, FUN_141b41d40( &temp, text ) );
    FUN_141b41e60( &temp );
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
typedef BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure>
    ProcedureUseIdleMarkerCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a03200;
extern "C" uint64_t      DAT_145a059c0;
extern "C" uint32_t      DAT_145a059c8;
extern "C" void          DAT_142bbc050();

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

void RegisterProcedureUseIdleMarkerFactory() // src: RTTI
{
    DAT_145a03200.Assign( "UseIdleMarker" );

    if ( ( DAT_145a059c8 & 1 ) == 0 )
    {
        DAT_145a059c8 |= 1;
        void* self = new ( &DAT_145a059c0 )
            AutoRegisterFactory<ProcedureUseIdleMarkerCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a03200.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a03200, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a059c0 )
            AutoRegisterCreator<BGSProcedureUseIdleMarker, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bbc050 );
    }
}
}   // namespace f4m_140709700

// @f4 0x1407098a0
namespace f4m_1407098a0 {
class BSIntrusiveRefCounted
{
public:
    virtual void DeleteThis(int aiFlags);
    volatile long uiRefCount;
};

template <class T> struct BSTSmartPointer
{
    void reset()
    {
        if (pObject)
        {
            T* pOld = pObject;
            pObject = 0;
            if (_InterlockedDecrement(&pOld->uiRefCount) == 0)
                pOld->DeleteThis(1);
        }
    }
    T* pObject;
};

struct ObjectHandle { uint32_t uiHandle; };

class BGSProcedureUseIdleMarkerExecState
{
public:
    void Init(const ObjectHandle& ahTarget, bool abSkipMovement);

    char pad0[0x10];
    bool bInitialized;
    char pad11[7];
    ObjectHandle hTarget;
    uint32_t pad1c;
    struct MarkerRef
    {
        void* pMarker;
        int32_t iIndex;
        void Clear() { iIndex = -1; pMarker = 0; }
    } kMarker;
    BSTSmartPointer<BSIntrusiveRefCounted> spIdle;
    uint32_t pad38;
    uint32_t uiState;
    bool bSkipMovement;
};

// src: PC_PDB_2019 0x1407098a0
void BGSProcedureUseIdleMarkerExecState::Init(const ObjectHandle& ahTarget, bool abSkipMovement)
{
    bInitialized = true;
    hTarget = ahTarget;
    kMarker.Clear();
    spIdle.reset();
    uiState = 0;
    bSkipMovement = abSkipMovement;
}
}   // namespace f4m_1407098a0

// @f4 0x140709910
namespace f4m_140709910 {
uint64_t FUN_140438370(uint64_t);
class DispatchInterface140709910_42 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142cf9bf8[];
extern unsigned char DAT_142cf9c48[];
extern unsigned char DAT_142c4a1e8[];
extern unsigned char DAT_142c49808[];

uint64_t FUN_140709910(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142cf9bf8);
    *reinterpret_cast<uint64_t*>((arg1 + 8)) = reinterpret_cast<uintptr_t>(DAT_142cf9c48);
    FUN_140438370((arg1 + 8));
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (value4 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142c4a1e8);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c49808);
        return reinterpret_cast<uintptr_t>(DAT_142c49808);
    }
    const uint32_t atomicValue5 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value4 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue5 != 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142c4a1e8);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c49808);
        return reinterpret_cast<uintptr_t>(DAT_142c49808);
    }
    reinterpret_cast<DispatchInterface140709910_42*>(value4)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142c4a1e8);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c49808);
    return reinterpret_cast<uintptr_t>(DAT_142c49808);
}
}   // namespace f4m_140709910

// @f4 0x140709980
namespace f4m_140709980 {
template <uint32_t Bits, uint32_t Age>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() throw() : handle(0) {}
    uint32_t handle;
};

template <class T, class U>
class BSPointerHandle : public U
{
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle() throw();
};

class Actor : public TESObjectREFR
{
public:
    char pad00[0x300];
    void* process;                      // 0x300
};

class BGSProcessParams
{
public:
    Actor* actor;                       // 0x00
};

class BGSProcessContext
{
public:
    BGSProcessParams* params;           // 0x00
};

class BGSProcedureUseIdleMarkerExecState;
int FUN_140db8920(Actor* actor) throw();
void FUN_140709e50(BGSProcedureUseIdleMarkerExecState* self, BGSProcessContext& context);   // ProcessHigh
void FUN_14070a020(BGSProcedureUseIdleMarkerExecState* self, BGSProcessContext& context);   // ProcessLow

class BGSProcedureUseIdleMarkerExecState
{
public:
    char pad00[0x14];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;   // 0x14

    // src: PC_PDB_2019 0x140709980
    void Process(BGSProcessContext& arContext);
};

void BGSProcedureUseIdleMarkerExecState::Process(BGSProcessContext& arContext)
{
    Actor* actor = arContext.params->actor;
    hActorRef = actor->GetHandle();
    if (actor->process)
    {
        switch (FUN_140db8920(actor))
        {
        case 0:
        case 1:
            FUN_140709e50(this, arContext);
            break;
        case 2:
        case 3:
            FUN_14070a020(this, arContext);
            break;
        }
    }
}
}   // namespace f4m_140709980

// @f4 0x140709a10
namespace f4m_140709a10 {
extern "C" void FUN_140e358c0(void* self, void* obj, uint32_t flags, uint8_t flag);
extern "C" void FUN_140e2a2e0(void* self, uint32_t* value);
extern "C" uint32_t DAT_1438cce04;

extern "C" void FUN_140709a10(void* self, void** objPtr)
{
    void* obj = *objPtr;
    void* handle = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x300);
    if (handle != nullptr) {
        FUN_140e358c0(handle, obj, 0, 1);
        uint32_t value = DAT_1438cce04;
        handle = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x300);
        FUN_140e2a2e0(handle, &value);
    }
}
}   // namespace f4m_140709a10

// @f4 0x140709a60
namespace f4m_140709a60 {
// src: RTTI .?AVBGSProcedureUseIdleMarkerExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureUseIdleMarkerExecState {
public:
    virtual void FUN_140709a60();  // vtable slot 2
    virtual void FUN_140709e40();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureUseIdleMarkerExecState::FUN_140709a60()
{
}
}   // namespace f4m_140709a60

// @f4 0x140709a70
namespace f4m_140709a70 {
struct HandleRef_140709a70
{
    virtual void V0();
    virtual void DeleteThis();
    long refCount;

    void Release() throw()
    {
        if (!(_InterlockedDecrement(&refCount) & 0x3ff))
            DeleteThis();
    }
};

struct Process_140709a70
{
    char pad00[0xd0];
    float delay;            // 0xd0
};

struct Reference_140709a70
{
    char pad00[0x1a];
    uint8_t formType;       // 0x1a
    char pad1b[0x20 - 0x1b];
    HandleRef_140709a70 handle;     // 0x20
    char pad30[0xe0 - 0x30];
    Process_140709a70* process;     // 0xe0
};

struct RefPtr_140709a70
{
    RefPtr_140709a70() throw() : ptr(0) {}
    ~RefPtr_140709a70() throw()
    {
        if (ptr)
            ptr->handle.Release();
    }
    Reference_140709a70* ptr;
};

bool __declspec(noalias) FUN_14000ab60(const uint32_t* handle, RefPtr_140709a70* out) throw();

extern "C" float DAT_142c4b1f4;
extern "C" float DAT_145ac7a08;     // current game time
extern "C" float DAT_142c4b1f0;
extern "C" float DAT_102c8ab24;

struct Event_140709a70
{
    Reference_140709a70* ref;
};

class IExecState_140709a70
{
public:
    virtual void V0();
    virtual int FUN_140709a70(Event_140709a70* ev, void* __formal);
};

// src: PC_PDB_2019 0x140709a70
class BGSProcedureUseIdleMarkerExecState : public IExecState_140709a70
{
public:
    virtual int FUN_140709a70(Event_140709a70* ev, void* __formal);

    uint32_t pad08;
    uint32_t markerHandle;      // 0x0c
    uint32_t actorHandle;       // 0x10
    uint32_t pad14;
    uint64_t pending;           // 0x18
    char pad20[0x10];
    float nextTime;             // 0x30
};

int BGSProcedureUseIdleMarkerExecState::FUN_140709a70(Event_140709a70* ev, void* __formal)
{
    RefPtr_140709a70 marker;
    FUN_14000ab60(&markerHandle, &marker);
    Reference_140709a70* markerRef = marker.ptr;
    if (markerRef)
    {
        if (markerRef == ev->ref)
        {
            RefPtr_140709a70 actor;
            FUN_14000ab60(&actorHandle, &actor);
            float gameTime;
                    if (actor.ptr && nextTime > DAT_142c4b1f4 && !(nextTime - (gameTime = _mm_cvtss_f32(_mm_load_ss(&DAT_145ac7a08))) > 0.0f))
            {
                Reference_140709a70* furniture = markerRef->formType == 0x41 ? markerRef : 0;
                if (furniture)
                {
                    float delay = actor.ptr->process ? actor.ptr->process->delay : 0.0f;
                    std::atomic_signal_fence(std::memory_order_seq_cst);
                    nextTime = (delay > 0.0f ? delay : DAT_142c4b1f0) + gameTime;
                }
            }
            pending = 0;
        }
    }
    return 0;
}
}   // namespace f4m_140709a70

// @f4 0x140709b90
namespace f4m_140709b90 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool FUN_14000ab60(ObjectRefHandle& handle, TESObjectREFR*& ref);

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
    FUN_14000ab60(handle, ref.m_pointer);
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

class CustomActorPackageData;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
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
    virtual void vf0b();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void FUN_140f3fe10(BGSSaveGameBuffer* buffer);                // constructor
    void FUN_140f3fe30();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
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
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    // src: reasoned name (slot 23, the type name saved before the location)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;       // slot 24
};

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
};

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void SaveGame(BGSSaveGameBuffer* buffer) const;

    float m_time;
};

// src: RTTI (TESIdleForm)
class TESIdleForm : public TESForm
{
};

// src: PC_PDB_2019 (BSTEventSink<TESPickNewIdleEvent>)
class TESPickNewIdleEventSink
{
public:
    virtual ~TESPickNewIdleEventSink();
};

// src: PC_PDB_2019 (BGSProcedureUseIdleMarkerExecState)
class BGSProcedureUseIdleMarkerExecState : public IProcedureTreeExecState, public TESPickNewIdleEventSink
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    bool bNewPackage;                                           // 10
    ObjectRefHandle hActorRef;                                  // 14
    ObjectRefHandle hTarget;                                    // 18
    TESIdleForm* pCurrentIdle;                                  // 20
    int32_t iPackageIdleNumber;                                 // 28
    BSTSmartPointer<BSPathingRequest> spPathRequest;            // 30
    AITimeStamp AllowIdleTimer;                                 // 38
    int32_t PathingFailedCounter;                               // 3c
    bool bSkipMovement;                                         // 40
};

// src: PC_PDB_2019 0x140709b90
void BGSProcedureUseIdleMarkerExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    apSaveGameBuffer->Write(bNewPackage);
    ObjectRefPointer target = LookupRef(hTarget);
    apSaveGameBuffer->SaveFormID(target.m_pointer, 0);
    if (target.m_pointer)
        target.m_pointer->DecRefHandle();
    apSaveGameBuffer->SaveFormID(pCurrentIdle, 0);
    apSaveGameBuffer->Write(iPackageIdleNumber);
    AllowIdleTimer.SaveGame(apSaveGameBuffer);
    PathingStreamSaveGame stream;
    stream.FUN_140f3fe10(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spPathRequest);
    stream.Stream().WriteRequest(sprequest);
    apSaveGameBuffer->Write(bSkipMovement);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.FUN_140f3fe30();
}
}   // namespace f4m_140709b90

// @f4 0x140709d00
namespace f4m_140709d00 {
// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class TESObjectREFR;

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>::SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t size);

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    // src: reasoned name (slot 1, the save version being loaded)
    virtual uint8_t GetVersion() const;

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
    bool LoadFormID(uint32_t& formID);
    void FUN_140d06d40(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// stand-in: the base of IPackageDataAIWorldLocationHandle ahead of its IPackageData part
class IPackageDataAIWorldLocationHandleBase
{
public:
    virtual ~IPackageDataAIWorldLocationHandleBase();
};

// src: RTTI (IPackageDataAIWorldLocationHandle)
class IPackageDataAIWorldLocationHandle : public IPackageDataAIWorldLocationHandleBase, public IPackageData
{
};

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    IPackageData* GetByUID(uint8_t uid) const;

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CustomActorPackageData)
class CustomActorPackageData
{
public:
    void* m_vtable;                     // 00 (ActorPackageData)
    BGSPackageDataList PackageData;     // 08
    void* pProcedureExecState;          // 20
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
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
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

// src: symbol map (IBSTCreator<IAIWorldLocation>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 16, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.pData, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a type name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1a0
};

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> AIWorldLocationFactory;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer() : m_pointer(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* pointer = other.m_pointer;
        T* old = m_pointer;
        if (pointer != old) {
            if (pointer)
                _InterlockedIncrement(&pointer->m_refCount);
            m_pointer = pointer;
            if (old && _InterlockedDecrement(&old->m_refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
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
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void FUN_140f3fa20(BGSLoadGameBuffer* buffer);                // constructor
    void FUN_140f3fa40();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void LoadGame(BGSLoadGameBuffer* buffer);

    float m_time;
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);   // slot 7
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t formID);

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (TESIdleForm)
class TESIdleForm : public TESForm
{
};

// src: PC_PDB_2019 (BSTEventSink<TESPickNewIdleEvent>)
class TESPickNewIdleEventSink
{
public:
    virtual ~TESPickNewIdleEventSink();
};

// src: PC_PDB_2019 (BGSProcedureUseIdleMarkerExecState)
class BGSProcedureUseIdleMarkerExecState : public IProcedureTreeExecState, public TESPickNewIdleEventSink
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    bool bNewPackage;                                           // 10
    BSPointerHandle<TESObjectREFR> hActorRef;                   // 14
    BSPointerHandle<TESObjectREFR> hTarget;                     // 18
    TESIdleForm* pCurrentIdle;                                  // 20
    int32_t iPackageIdleNumber;                                 // 28
    BSTSmartPointer<BSPathingRequest> spPathRequest;            // 30
    AITimeStamp AllowIdleTimer;                                 // 38
    int32_t PathingFailedCounter;                               // 3c
    bool bSkipMovement;                                         // 40
};

// src: PC_PDB_2019 0x140709d00
void BGSProcedureUseIdleMarkerExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    apLoadGameBuffer->LoadDataEndian(&bNewPackage, sizeof(bNewPackage), sizeof(bNewPackage));
    apLoadGameBuffer->LoadFormID(hTarget);
    uint32_t formID = 0;
    apLoadGameBuffer->LoadFormID(formID);
    pCurrentIdle = dynamic_cast<TESIdleForm*>(TESForm::GetFormByNumericID(formID));
    apLoadGameBuffer->LoadDataEndian(&iPackageIdleNumber, sizeof(iPackageIdleNumber), sizeof(iPackageIdleNumber));
    AllowIdleTimer.LoadGame(apLoadGameBuffer);
    PathingStreamLoadGame stream;
    stream.FUN_140f3fa20(apLoadGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest;
    stream.Stream().ReadRequest(sprequest);
    spPathRequest = sprequest;
    apLoadGameBuffer->LoadDataEndian(&bSkipMovement, sizeof(bSkipMovement), sizeof(bSkipMovement));
    PathingFailedCounter = 0;
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.FUN_140f3fa40();
}
}   // namespace f4m_140709d00

// @f4 0x140709e40
namespace f4m_140709e40 {
// src: RTTI .?AVBGSProcedureUseIdleMarkerExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureUseIdleMarkerExecState {
public:
    virtual void FUN_140709a60();  // vtable slot 2
    virtual void FUN_140709e40();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureUseIdleMarkerExecState::FUN_140709e40()
{
}
}   // namespace f4m_140709e40

// @f4 0x140709e50
namespace f4m_140709e50 {
class Actor;
class TESObjectREFR;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();
    long refCount;
    void DecRefCount() throw() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};
template<unsigned Bits, unsigned Age> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Base> class BSPointerHandle : public Base {
public:
    BSPointerHandle() throw() { this->value = 0; }
    BSPointerHandle(const BSPointerHandle& other) throw() { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

class TESForm {
public:
    virtual ~TESForm() throw();
    char formData[8];
    unsigned formFlags, formID;
    char formState[2];
    unsigned char formType;
    char formEnd[5];
};
class TESBoundObject : public TESForm {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceData[0xe0 - 0x30];
    TESBoundObject* pObjectReference;       // 0xe0
};

template <class T> class NiPointer {
public:
    T* ptr;
    NiPointer() throw() : ptr(0) {}
    ~NiPointer() throw() { if (ptr) ptr->DecRefCount(); }
};

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};

struct BSTSmartPointerIntrusiveRefCount;
class BSIntrusiveRefCounted {
public:
    virtual void DeleteThis(unsigned int auiFlags) throw();
    long refCount;
};
class BSPathingSolution : public BSIntrusiveRefCounted {};
class PathingRequest : public BSIntrusiveRefCounted {};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() throw() : ptr(0) {}
    ~BSTSmartPointer() throw() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->DeleteThis(1);
    }
    void Reset() throw() {
        T* old = ptr;
        if (old) {
            ptr = 0;
            if (_InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis(1);
        }
    }
};

class AIProcess {
public:
    void SetTarget(Actor* apActor, ObjectHandle ahRef) throw();
};

class Actor : public TESObjectREFR {
public:
    char actorData[0x2d0 - 0xe8];
    unsigned uiFlags2d0;                    // 0x2d0
    char pad2d4[0x300 - 0x2d4];
    AIProcess* currentProcess;              // 0x300
};

extern bool FUN_140dae8e0(const Actor* self, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspRetPathingSolution) throw();
extern bool FUN_140daf860(const Actor* self) throw();
extern bool FUN_140daf800(const Actor* self) throw();
extern bool FUN_140daf7c0(const Actor* self) throw();

class BGSProcessContext {
public:
    struct Data { Actor* pActor; }* pData;
    void SetNodeFailed() throw();
};

class AITimeStamp { public: float fTime; };
class TESIdleForm;

class BGSProcedureUseIdleMarkerExecState {
public:
    void* vtbl;
    void* sinkVtbl;
    bool bNewPackage;                       // 0x10
    ObjectHandle hActorRef;                 // 0x14
    ObjectHandle hTarget;                   // 0x18
    TESIdleForm* pCurrentIdle;              // 0x20
    int iPackageIdleNumber;                 // 0x28
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;  // 0x30
    AITimeStamp AllowIdleTimer;             // 0x38
    int PathingFailedCounter;               // 0x3c
    bool bSkipMovement;                     // 0x40
protected:
    void ProcessHigh(BGSProcessContext& arContext);
    void UpdateAtTarget(BGSProcessContext& arContext) throw();
    void UpdateMovingToTarget(BGSProcessContext& arContext) throw();
    void StartMoving(BGSProcessContext& arContext) throw();
};

// src: PC_PDB_2019 0x140709e50
void BGSProcedureUseIdleMarkerExecState::ProcessHigh(BGSProcessContext& arContext)
{
    Actor* pActor = arContext.pData->pActor;
    pActor->uiFlags2d0 &= ~0x400000u;
    if (bNewPackage)
        bNewPackage = false;
    AIProcess* pProcess = pActor->currentProcess;
    if (!pProcess) {
        arContext.SetNodeFailed();
        return;
    }
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    if (sptarget.ptr && sptarget.ptr->pObjectReference && sptarget.ptr->pObjectReference->formType == 0x31) {
        pProcess->SetTarget(pActor, hTarget);
        BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spactorCurrentRequest;
        FUN_140dae8e0(pActor, spactorCurrentRequest);
        if ((void*)spPathRequest.ptr != (void*)spactorCurrentRequest.ptr)
            spPathRequest.Reset();
        if (spPathRequest.ptr && FUN_140daf860(pActor) && PathingFailedCounter < 60) {
            ++PathingFailedCounter;
            arContext.SetNodeFailed();
        } else {
            PathingFailedCounter = 0;
            if (bSkipMovement)
                UpdateAtTarget(arContext);
            else if (spPathRequest.ptr) {
                if (FUN_140daf800(pActor))
                    UpdateMovingToTarget(arContext);
                else if (FUN_140daf7c0(pActor))
                    UpdateAtTarget(arContext);
                else
                    StartMoving(arContext);
            } else
                StartMoving(arContext);
        }
    } else
        arContext.SetNodeFailed();
}
}   // namespace f4m_140709e50
