// src/f4staging/f4blk_140080000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140085bb0
namespace f4m_140085bb0 {
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);

static inline void* HeapAllocate(uint64_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)DAT_1438cc980)->Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};


class ExtraDataList {
public:
    BSExtraData* GetByType(uint8_t type);
    void FUN_140042fa0(BSExtraData* data) throw();
};

void FUN_1400b72a0(BSExtraData* data, void* source);
BSExtraData* FUN_1400b71a0(void* memory, void* source);

BSExtraData* FUN_140085bb0(ExtraDataList* list, void* source)
{
    ContextSave context(0x5e);
    BSExtraData* data = list->GetByType(0x10);
    if (data) {
        FUN_1400b72a0(data, source);
    } else {
        void* block = HeapAllocate(0x28);
        if (block)
            data = FUN_1400b71a0(block, source);
        else
            data = 0;
        list->FUN_140042fa0(data);
    }
    context.Restore();
    return data;
}
}   // namespace f4m_140085bb0

// @f4 0x140085c90
namespace f4m_140085c90 {
// src: PC_PDB_2019 0x140085c90 (Shared/ExtraData/ExtraDataList.cpp)
// ExtraDataList::AddScriptedAnimDependentRefr: in the extra-data memory context, finds or adds the
// ExtraScriptedAnimDependence entry and records the reference's handle in it.

// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

extern char DAT_1438cc980;            // the memory manager's storage (cbuffer)
extern unsigned int DAT_1438cce00;    // its init fence

// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned) throw();

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiSaved; }

    uint32_t uiSaved;
};

class BSUntypedPointerHandleBase {};
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle : public BSUntypedPointerHandleBase {};

// src: PC_PDB_2019 (BSPointerHandle, reduced)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() : uiHandle(0) {}

    uint32_t uiHandle;
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle() throw();
};

// src: PC_PDB_2019 (ExtraScriptedAnimDependence, extra data type 0xAF, 0x30 bytes)
class ExtraScriptedAnimDependence : public BSExtraData
{
public:
    ExtraScriptedAnimDependence() throw();
    void AddScriptedDependentManager(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle) throw();

    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void*) {}

    BSTArrayHeapAllocator kDependentRefsAllocator;   // 18 (BSTArray<BSPointerHandle<TESObjectREFR>>)
    BSTArrayBase kDependentRefs;                     // 28
};

class ExtraDataList;
// ExtraDataList::GetByType (its symbol spells BSExtraData as a struct, unlike AddExtra's)
BSExtraData* FUN_1400436a0(ExtraDataList* apList, uint8_t aeType) throw();

// src: PC_PDB_2019 (ExtraDataList, reduced)
class ExtraDataList
{
public:
    BSExtraData* AddExtra(BSExtraData* apExtra) throw();

    void AddScriptedAnimDependentRefr(TESObjectREFR& arRefr);
};

void ExtraDataList::AddScriptedAnimDependentRefr(TESObjectREFR& arRefr)
{
    MemoryContextScope kScope(0x5e);
    ExtraScriptedAnimDependence* pExtra = static_cast<ExtraScriptedAnimDependence*>(FUN_1400436a0(this, 0xaf));
    if (!pExtra)
    {
        pExtra = new ExtraScriptedAnimDependence();
        AddExtra(pExtra);
    }
    if (pExtra)
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefr = arRefr.GetHandle();
        pExtra->AddScriptedDependentManager(hRefr);
    }
}
}   // namespace f4m_140085c90

// @f4 0x140085e90
namespace f4m_140085e90 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140085e90
{
    explicit ScopedMemoryContext_140085e90(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140085e90() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};


class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

struct Param_140085e90;

BSExtraData* FUN_1400b7860(void* memory, void* a, Param_140085e90* b) throw();
void FUN_1400b7920(BSExtraData* extra, void* a, Param_140085e90* b) throw();
void FUN_140042fa0(ExtraDataList* list, BSExtraData* extra) throw();

void FUN_140085e90(ExtraDataList* list, void* a, Param_140085e90* b)
{
    ScopedMemoryContext_140085e90 scope(0x5e);
    BSExtraData* extra = list->GetByType(0xc1);
    if (extra)
    {
        FUN_1400b7920(extra, a, b);
    }
    else
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x30, 0, false);
        extra = memory ? FUN_1400b7860(memory, a, b) : 0;
        FUN_140042fa0(list, extra);
    }
}
}   // namespace f4m_140085e90

// @f4 0x140085f70
namespace f4m_140085f70 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct SavedContext
{
    uint32_t value;
};

class BSReadWriteLock
{
public:
    void FUN_141b109b0();
    void UnlockWrite();

    uint32_t owningThread;
    uint32_t lockCount;
};

struct WriteLockScope
{
    BSReadWriteLock* lock;

    void Unlock()
    {
        if (lock)
            lock->UnlockWrite();
    }
};

class TypeEntry
{
public:
    virtual void* Destroy(uint32_t flags);
};

struct ItemList
{
    void FUN_1400b7980(void* item);

    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t count;
};

struct TypeMap
{
    TypeEntry* FUN_140080530(uint8_t type);
};

struct ItemRegistry
{
    ItemList* FUN_1400436a0(uint8_t type);
    void FUN_140085f70(void* item);

    const void* const* vtable;
    TypeMap map;
    uint64_t unk10;
    uint64_t unk18;
    BSReadWriteLock lock;
};

void ItemRegistry::FUN_140085f70(void* item)
{
    SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x5e;
    ItemList* list = FUN_1400436a0(0xc1);
    if (list)
    {
        list->FUN_1400b7980(item);
        if (list->count == 0)
        {
            WriteLockScope scope = { &lock };
            scope.lock->FUN_141b109b0();
            TypeEntry* removed = map.FUN_140080530(list->type);
            if (removed)
                removed->Destroy(1);
            scope.Unlock();
        }
    }
    DAT_146a8c9c0 = saved.value;
}
}   // namespace f4m_140085f70
