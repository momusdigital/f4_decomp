// Functions of Scaleform/gfx/GFx_PlayerImpl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <atomic>
#include <string.h>
#include <cstdarg>
#include <math.h>
#include <stddef.h>
#include "shared/AllocatorStub.h"
#include "shared/ConstructedObject.h"
#include "shared/GMemoryHeap.h"
#include "shared/Member28_Object.h"
#include "shared/ObjectSlot.h"
#include "shared/TwoPointers.h"
#include "shared/RefCounted.h"
#include "shared/Counted.h"
#include "shared/MemoryHeap.h"
#include "shared/Resource.h"
#include "shared/TreeNode.h"
#include "shared/Part.h"
#include "enums/Scaleform_GFx.h"

// @f4 0x1420f4800  Scaleform/kernel/SF_RefCount.h:409
namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageResource_ctor_GFx_PlayerImpl {
struct Object;
void Scaleform_GFx_Resource_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_ImageResource_ctor_GFx_PlayerImpl(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_ImageResource_ctor_GFx_PlayerImpl(const ObjectPtr& src)
{
    if (src.object)
        Scaleform_GFx_Resource_AddRef(src.object);
    object = src.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageResource_ctor_GFx_PlayerImpl

// @f4 0x1420f48b0  Scaleform/kernel/sf_allocator.h:67
namespace ns_Scaleform_Construct_Scaleform_Render_TreeContainer_NodeData {
struct RenderNodeState
{
    const void* dispatch;
    uint16_t kind;
    uint16_t flags;
    float transform[3][4];
    void* parent;
    void* renderContext;
    void* changeList;
    uint64_t changeState;
    void* effects;
    uint64_t effectState;
    void* cache;
    void* mask;
    void* previous;
    void* next;
    RenderNodeState() throw();
};

struct RenderMaterial;
struct RenderMaterialPtr
{
    RenderMaterial* material;
    RenderMaterialPtr() throw() : material(0) {}
};

struct NodeData : RenderNodeState
{
    void* geometry;
    RenderMaterialPtr material;
    NodeData() throw();
};

extern const void* Scaleform_Render_TreeContainer_NodeData_vftable[];
void Scaleform_Render_TreeNode_NodeData_ctor_EntryData(RenderNodeState* node, uint16_t kind) throw();

inline RenderNodeState::RenderNodeState() throw()
{
    Scaleform_Render_TreeNode_NodeData_ctor_EntryData(this, 2);
    dispatch = Scaleform_Render_TreeContainer_NodeData_vftable;
}

inline NodeData::NodeData() throw()
{
    geometry = 0;
}

NodeData* Scaleform_Construct_Scaleform_Render_TreeContainer_NodeData(NodeData* p)
{
    return new (p) NodeData();
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_TreeContainer_NodeData

// @f4 0x1420f4910  Scaleform/kernel/sf_allocator.h:80
namespace ns_Scaleform_ConstructAlt_TreeContainer_NodeData {
extern "C" void Scaleform_Render_TreeNode_NodeData_ctor_AS3_All(void* self);
extern "C" void Scaleform_Render_TreeNodeArray_ctor(void* dst, void* src);
extern "C" void* Scaleform_Render_TreeContainer_NodeData_vftable;

struct NodeData {
    void* vtable;
    uint8_t unk08[0x88];
    uint8_t unk90[0x10];
};

extern "C" NodeData* Scaleform_ConstructAlt_TreeContainer(NodeData* p, NodeData* source)
{
    if (p != nullptr) {
        Scaleform_Render_TreeNode_NodeData_ctor_AS3_All(p);
        p->vtable = &Scaleform_Render_TreeContainer_NodeData_vftable;
        Scaleform_Render_TreeNodeArray_ctor(p->unk90, source->unk90);
        return p;
    }
    return nullptr;
}
}   // namespace ns_Scaleform_ConstructAlt_TreeContainer_NodeData

// @f4 0x1420f4980  Scaleform/render/Render_Context.h:744
namespace ns_Scaleform_Render_ContextImpl_Context_CreateEntry_TreeContainer {
struct Context;
class MemoryHeap;
struct Result0;

struct Context
{
	MemoryHeap* p0;
    void CreateEntry();
};

class MemoryHeap
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual Result0* V10(unsigned int, unsigned int);
};

struct Result0
{
	char* p0;
	char pad08[0x88];
	unsigned __int64 u90;
	unsigned __int64 u98;
};

extern char Scaleform_Render_TreeContainer_NodeData_vftable[];
void Scaleform_Render_TreeNode_NodeData_ctor_EntryData(Result0*, unsigned int);
void Scaleform_Render_ContextImpl_Context_createEntryHelper(Context*, Result0*);

void Context::CreateEntry()
{
	Result0* r0 = p0->V10(0xa0, 0);
	if (r0)
	{
	Scaleform_Render_TreeNode_NodeData_ctor_EntryData(r0, 2);
	r0->p0 = Scaleform_Render_TreeContainer_NodeData_vftable;
	r0->u98 = 0;
	r0->u90 = 0;
	}
	Scaleform_Render_ContextImpl_Context_createEntryHelper(this, r0);
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_CreateEntry_TreeContainer

// @f4 0x1420f49f0  Scaleform/render/Render_Context.h:744
namespace ns_Scaleform_Render_ContextImpl_Context_CreateEntry_TreeRoot {
struct MovieInstance;
struct MemoryHeap;
struct Context;
struct AllocationInfo;

struct MovieHeapDispatch {
    void (*heapMethods[10])();
    void* (*Allocate)(MemoryHeap* heap, size_t size, const AllocationInfo* info);
};

struct MemoryHeap {
    const MovieHeapDispatch* dispatch;
};

extern void Scaleform_Render_TreeRoot_NodeData_ctor_GFx_PlayerImpl_2(MovieInstance* instance);
extern void Scaleform_Render_ContextImpl_Context_createEntryHelper(Context* context, MovieInstance* instance);

struct Context {
    MemoryHeap* heap;

    void Scaleform_Render_ContextImpl_Context_CreateEntry_TreeRoot();
};

void Context::Scaleform_Render_ContextImpl_Context_CreateEntry_TreeRoot() {
    const size_t instanceSize = 0xd0;
    MovieInstance* instance = static_cast<MovieInstance*>(
        heap->dispatch->Allocate(heap, instanceSize, 0));
    if (instance) {
        Scaleform_Render_TreeRoot_NodeData_ctor_GFx_PlayerImpl_2(instance);
    }
    return Scaleform_Render_ContextImpl_Context_createEntryHelper(this, instance);
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_CreateEntry_TreeRoot

// @f4 0x1420f4e70  Scaleform/kernel/sf_alg.h:401
namespace ns_Scaleform_Alg_QuickSort_AutoTabSortFunctor {
namespace Scaleform {
namespace GFx {
// Orders interactive objects for tab focus.  src: modding community (Buffout 4 PDB)
struct AutoTabSortFunctor {
    bool reverse;  // src: reasoned (one byte passed by value)
};
}

// ArrayDH<Ptr<GFx::InteractiveObject>,327,ArrayDefaultPolicy>: a Scaleform array.  src: modding community (Buffout 4
// PDB, name); layout src: Scaleform (ArrayDataBase: data, size)
struct InteractiveObjectArray {
    void* data;
    size_t size;
};

namespace Alg {
// QuickSortSliced  src: modding community (Buffout 4 PDB)
void QuickSortSliced(InteractiveObjectArray& arr, size_t start, size_t end, GFx::AutoTabSortFunctor less);

// Sorts the whole array.  src: Scaleform (Alg::QuickSort)
void QuickSort(InteractiveObjectArray& arr, GFx::AutoTabSortFunctor less)
{
    QuickSortSliced(arr, 0, arr.size, less);
}
}
}
}   // namespace ns_Scaleform_Alg_QuickSort_AutoTabSortFunctor

// @f4 0x1420f4e90  Scaleform/kernel/sf_alg.h:401
namespace ns_Scaleform_Alg_QuickSort_TabIndexSortFunctor {
namespace Scaleform {
namespace GFx {
// Orders interactive objects for tab focus.  src: modding community (Buffout 4 PDB)
struct TabIndexSortFunctor {
    bool reverse;  // src: reasoned (one byte passed by value)
};
}

// ArrayDH<Ptr<GFx::InteractiveObject>,327,ArrayDefaultPolicy>: a Scaleform array.  src: modding community (Buffout 4
// PDB, name); layout src: Scaleform (ArrayDataBase: data, size)
struct InteractiveObjectArray {
    void* data;
    size_t size;
};

namespace Alg {
// QuickSortSliced  src: modding community (Buffout 4 PDB)
void QuickSortSliced(InteractiveObjectArray& arr, size_t start, size_t end, GFx::TabIndexSortFunctor less);

// Sorts the whole array.  src: Scaleform (Alg::QuickSort)
void QuickSort(InteractiveObjectArray& arr, GFx::TabIndexSortFunctor less)
{
    QuickSortSliced(arr, 0, arr.size, less);
}
}
}
}   // namespace ns_Scaleform_Alg_QuickSort_TabIndexSortFunctor

// @f4 0x1420f59b0  Scaleform/kernel/sf_hash.h:263
namespace ns_Scaleform_HashSetBase_Set_GFx_PlayerImpl {
extern "C" {
void Scaleform_RefCountImpl_AddRef(void* p);
void Scaleform_RefCountImpl_Release(void* p);
void Scaleform_HashSetBase_add_Font(void* self, void* pmemAddr, void* const& key, uint64_t hash);
}
struct PtrFont {
    void* pObject;
    PtrFont(void* p) { if (p) Scaleform_RefCountImpl_AddRef(p); pObject = p; }
    ~PtrFont() { if (pObject) Scaleform_RefCountImpl_Release(pObject); }
};
struct Entry {
    int64_t nextInChain;
    uint64_t cachedHash;
    void* value;
};
struct Table { uint64_t entryCount; uint64_t sizeMask; Entry entries[1]; };
static inline uint64_t FixedHash8(const PtrFont& key) {
    const uint8_t* p = reinterpret_cast<const uint8_t*>(&key);
    uint64_t size = 8;
    uint64_t h = 5381;
    while (size) {
        --size;
        h = ((h << 16) + (h << 6) - h) + p[size];
    }
    return h;
}
struct HashSet {
    Table* pTable;
    int64_t FindIndexCore(void* const& key, uint64_t hashValue) const {
        if (!pTable) return -1;
        int64_t index = static_cast<int64_t>(hashValue);
        const Entry* e = &pTable->entries[index];
        if (e->nextInChain == -2 || e->cachedHash != hashValue) return -1;
        for (;;) {
            if (e->cachedHash == hashValue && e->value == key) return index;
            index = e->nextInChain;
            if (index == -1) break;
            e = &pTable->entries[index];
        }
        return -1;
    }
    void Set(void* pmemAddr, void* const& key);
};
// src: PC_PDB_2019 0x1420f59b0
void HashSet::Set(void* pmemAddr, void* const& key) {
    uint64_t hashValue = FixedHash8(PtrFont(key));
    if (pTable != 0) {
        int64_t index = FindIndexCore(key, hashValue & pTable->sizeMask);
        if (index >= 0) {
            void* k = key;
            Entry& e = pTable->entries[index];
            if (k) Scaleform_RefCountImpl_AddRef(k);
            if (e.value) Scaleform_RefCountImpl_Release(e.value);
            e.value = k;
            return;
        }
    }
    Scaleform_HashSetBase_add_Font(this, pmemAddr, key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_Set_GFx_PlayerImpl

// @f4 0x1420f5ad0  Scaleform/kernel/sf_hash.h:263
namespace ns_Scaleform_HashSetBase_Set_StateBagImpl {
namespace Scaleform {

// src: PC_PDB_2019 0x14210ebf0 (AddRef/Release)
class RefCountImpl
{
public:
    void AddRef();
    void Release();
    virtual ~RefCountImpl();

private:
    int RefCount;
};

template <class T>
class Ptr
{
public:
    T* pObject;
};

template <class T, int N>
struct AllocatorGH
{
};

namespace GFx {

class State : public RefCountImpl
{
public:
    enum StateType
    {
        State_None = 0
    };

    StateType SType;  // src: reasoned (read at offset 0x10)
};

class StateBagImpl
{
public:
    struct StatePtr
    {
        Ptr<State> pState;
    };

    struct StatePtrHashOp
    {
        unsigned __int64 operator()(const StatePtr& key) const
        {
            return key.pState.pObject->SType;
        }
    };
};

}  // namespace GFx

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    unsigned __int64 NextIndex;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 Size;
        unsigned __int64 SizeMask;
        Entry Entries[1];
    };

    template <class CRef>
    void Set(void* pmemAddr, const CRef& key);

private:
    template <class CRef>
    __int64 findIndexCore(const CRef& key, unsigned __int64 hashValue) const;

    template <class CRef>
    void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);

    TableType* pTable;
};

// src: PC_PDB_2019 0x1420f5ad0
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class CRef>
void HashSetBase<C, HashF, AltHashF, Allocator, Entry>::Set(void* pmemAddr, const CRef& key)
{
    GFx::State* pObject = key.pState.pObject;
    TableType* pTable = this->pTable;
    unsigned __int64 hashValue = HashF()(key);
    __int64 index;

    if (pTable != nullptr && (index = findIndexCore(key, hashValue & pTable->SizeMask)) >= 0)
    {
        Entry* pentry = &pTable->Entries[index];
        if (pObject != nullptr)
            pObject->AddRef();
        if (pentry->Value.pState.pObject != nullptr)
            pentry->Value.pState.pObject->Release();
        pentry->Value.pState.pObject = key.pState.pObject;
    }
    else
        add(pmemAddr, key, hashValue);
}

typedef HashSetBase<GFx::StateBagImpl::StatePtr, GFx::StateBagImpl::StatePtrHashOp,
                    GFx::StateBagImpl::StatePtrHashOp, AllocatorGH<GFx::StateBagImpl::StatePtr, 2>,
                    HashsetCachedEntry<GFx::StateBagImpl::StatePtr, GFx::StateBagImpl::StatePtrHashOp> >
    StatePtrHashSet;

template void StatePtrHashSet::Set<GFx::StateBagImpl::StatePtr>(void*, const GFx::StateBagImpl::StatePtr&);

}  // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_Set_StateBagImpl

// @f4 0x1420f5b70  Scaleform/kernel/sf_alg.h:31
namespace ns_Scaleform_Alg_Swap_Scaleform_Ptr_Scaleform_GFx_InteractiveObject {
extern "C" void Scaleform_RefCountNTSImpl_Release(void* self);

struct Cls {
    void* ptr;
};


extern "C" void Scaleform_Alg_Swap_Scaleform_Ptr_Scaleform_GFx_InteractiveObject(Cls* a, Cls* b)
{
    void* rax = a->ptr;
    if (rax != nullptr) {
        ++static_cast<RefCounted*>(rax)->refCount;
    }
    void* rax2 = b->ptr;
    void* rbx = a->ptr;
    if (rax2 != nullptr) {
        ++static_cast<RefCounted*>(rax2)->refCount;
    }
    void* rcx = a->ptr;
    if (rcx != nullptr) {
        Scaleform_RefCountNTSImpl_Release(rcx);
    }
    a->ptr = b->ptr;
    if (rbx != nullptr) {
        ++static_cast<RefCounted*>(rbx)->refCount;
    }
    void* rcx2 = b->ptr;
    if (rcx2 != nullptr) {
        Scaleform_RefCountNTSImpl_Release(rcx2);
    }
    b->ptr = rbx;
    if (rbx != nullptr) {
        Scaleform_RefCountNTSImpl_Release(rbx);
    }
}
}   // namespace ns_Scaleform_Alg_Swap_Scaleform_Ptr_Scaleform_GFx_InteractiveObject

// @f4 0x1420f6210  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_StateBagImpl {
struct State
{
    uint8_t unknown000[0x10];
    uint32_t identifier;
};

struct Node
{
    uint64_t next;
    uint64_t key;
    State* value;
};

struct NodeArray
{
    uint8_t unknown000[0x10];
    Node nodes[1];
};

struct Container
{
    NodeArray* entries;
};

struct StatePtr
{
    State* pState;
};

uint64_t Scaleform_HashSetBase_findIndexCore_StateBagImpl(Container* container, StatePtr* item, uint64_t hashValue)
{
    NodeArray* entries = container->entries;
    uint64_t current = hashValue;
    if (entries->nodes[hashValue].next == (uint64_t)-2)
        return (uint64_t)-1;
    Node* node = &entries->nodes[hashValue];
    if (node->key != hashValue)
        return (uint64_t)-1;
    while (true)
    {
        if (node->key == hashValue)
        {
            State* target = item->pState;
            State* value = node->value;
            if (value->identifier == target->identifier)
                return current;
        }
        uint64_t next = node->next;
        if (next == (uint64_t)-1)
            return (uint64_t)-1;
        node = &entries->nodes[next];
        current = next;
    }
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_StateBagImpl

// @f4 0x1420f6800
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_TreeContainer_ContextData_ImplMixin {
// Base constructor of the object.
void Scaleform_Render_TreeNode_NodeData_ctor_AS3_All(ConstructedObject* object);

extern const char Scaleform_Render_ContextImpl_ContextData_ImplMixin_vftable_TreeContainer_TreeNode;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_TreeContainer_ContextData_ImplMixin(ConstructedObject* object)
{
    Scaleform_Render_TreeNode_NodeData_ctor_AS3_All(object);
    object->vtable = &Scaleform_Render_ContextImpl_ContextData_ImplMixin_vftable_TreeContainer_TreeNode;
    return object;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_TreeContainer_ContextData_ImplMixin

// @f4 0x1420f6830  Scaleform/render/Render_Context.h:960
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_EntryData_EntryType {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_Render_ContextImpl_ContextData_ImplMixin_vftable_TreeContainer_TreeNode[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_EntryData_EntryType();
};
// Base class constructor.
void Scaleform_Render_TreeNode_NodeData_ctor_EntryData(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_EntryData_EntryType()
{
    Scaleform_Render_TreeNode_NodeData_ctor_EntryData(this);
    vftable = Scaleform_Render_ContextImpl_ContextData_ImplMixin_vftable_TreeContainer_TreeNode;
    return this;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_EntryData_EntryType

// @f4 0x1420f6860
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_TreeRoot_TreeContainer {
struct Arg1;
struct Object;

struct TreeNodeArray
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x90];
	TreeNodeArray k90;
};

struct Member90_Object
{
	char data[0x8];
};

struct Object
{
	char* p0;
	char pad08[0x88];
	Member90_Object k90;
};

extern char Scaleform_Render_TreeContainer_NodeData_vftable[];
extern char Scaleform_Render_ContextImpl_ContextData_ImplMixin_vftable_TreeRoot[];
void Scaleform_Render_TreeNode_NodeData_ctor_AS3_All();
void Scaleform_Render_TreeNodeArray_ctor(void*, void*);

Object* Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_TreeRoot_TreeContainer(Object* apThis, Arg1* apArg1)
{
	Scaleform_Render_TreeNode_NodeData_ctor_AS3_All();
	apThis->p0 = Scaleform_Render_TreeContainer_NodeData_vftable;
	Scaleform_Render_TreeNodeArray_ctor(&apThis->k90, &apArg1->k90);
	apThis->p0 = Scaleform_Render_ContextImpl_ContextData_ImplMixin_vftable_TreeRoot;
	return apThis;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_TreeRoot_TreeContainer

// @f4 0x1420f68b0  Scaleform/render/Render_Context.h:960
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_TreeRoot_EntryData {
struct Object
{
	void** pVtable;
	char pad08[0x88];
	unsigned __int64 u90;
	unsigned __int64 u98;
};
void Scaleform_Render_TreeNode_NodeData_ctor_EntryData(Object* apThis);
extern void* Scaleform_Render_ContextImpl_ContextData_ImplMixin_vftable_TreeRoot[];

Object* Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_TreeRoot_EntryData(Object* apThis)
{
	Scaleform_Render_TreeNode_NodeData_ctor_EntryData(apThis);
	apThis->u98 = 0;
	apThis->u90 = 0;
	apThis->pVtable = Scaleform_Render_ContextImpl_ContextData_ImplMixin_vftable_TreeRoot;
	return apThis;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_TreeRoot_EntryData

// @f4 0x1420f68f0  Scaleform/render/Render_Context.h:196
void Scaleform_Render_ContextImpl_RTHandle_ctor_Entry(void* apThis);

void* Scaleform_Render_ContextImpl_DisplayHandle_ctor_GFx_PlayerImpl(void* apThis)
{
	Scaleform_Render_ContextImpl_RTHandle_ctor_Entry(apThis);
	return apThis;
}

// @f4 0x1420f6990  Scaleform/kernel/sf_hash.h:155
namespace ns_Scaleform_HashsetCachedEntry_ctor_StateBagImpl_StatePtr_StatePtrHashOp_int64 {
extern "C" void Scaleform_RefCountImpl_AddRef(void* ptr);

struct Scaleform_HashsetCachedEntry_ctor_StateBagImpl_StatePtr_StatePtrHashOp_int64_Struct {
    void* unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" Scaleform_HashsetCachedEntry_ctor_StateBagImpl_StatePtr_StatePtrHashOp_int64_Struct* Scaleform_HashsetCachedEntry_ctor_StateBagImpl_StatePtr_StatePtrHashOp_int64(Scaleform_HashsetCachedEntry_ctor_StateBagImpl_StatePtr_StatePtrHashOp_int64_Struct* self, void** key, void* next)
{
    self->unk00 = next;
    void* ptr = *key;
    if (ptr != nullptr) {
        Scaleform_RefCountImpl_AddRef(ptr);
    }
    self->unk10 = *key;
    return self;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_ctor_StateBagImpl_StatePtr_StatePtrHashOp_int64

// @f4 0x1420f69d0  Scaleform/kernel/sf_hash.h:153
namespace ns_Scaleform_HashsetCachedEntry_ctor_GFx_StateBagImpl_StatePtr_StatePtrHashOp {
extern "C" void Scaleform_RefCountImpl_AddRef(void* self);

struct Scaleform_HashsetCachedEntry_ctor_GFx_StateBagImpl_StatePtr_StatePtrHashOp_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" Scaleform_HashsetCachedEntry_ctor_GFx_StateBagImpl_StatePtr_StatePtrHashOp_Struct* Scaleform_HashsetCachedEntry_ctor_GFx_StateBagImpl_StatePtr_StatePtrHashOp(Scaleform_HashsetCachedEntry_ctor_GFx_StateBagImpl_StatePtr_StatePtrHashOp_Struct* self, Scaleform_HashsetCachedEntry_ctor_GFx_StateBagImpl_StatePtr_StatePtrHashOp_Struct* e)
{
    self->unk00 = e->unk00;
    self->unk08 = e->unk08;
    if (e->unk10 != 0) {
        Scaleform_RefCountImpl_AddRef(reinterpret_cast<void*>(e->unk10));
    }
    self->unk10 = e->unk10;
    return self;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_ctor_GFx_StateBagImpl_StatePtr_StatePtrHashOp

// @f4 0x1420f6a20  Scaleform/kernel/sf_hash.h:153
namespace ns_Scaleform_HashsetCachedEntry_ctor_GFx_PlayerImpl {
void Scaleform_RefCountImpl_AddRef(void* object) throw();

struct Handle
{
    uint64_t a;
    uint64_t b;
    void* object;
};

Handle* Scaleform_HashsetCachedEntry_ctor_Ptr_Render_Font_FixedSizeHash(Handle* self, const Handle* e)
{
    self->a = e->a;
    self->b = e->b;
    if (e->object)
        Scaleform_RefCountImpl_AddRef(e->object);
    self->object = e->object;
    return self;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_ctor_GFx_PlayerImpl

// @f4 0x1420f6a70  Scaleform/kernel/sf_hash.h:155
namespace ns_Scaleform_HashsetCachedEntry_ctor_Ptr_Render_Font_FixedSizeHash_int64 {
extern "C" void Scaleform_RefCountImpl_AddRef(void* ptr);

struct Scaleform_HashsetCachedEntry_ctor_StateBagImpl_StatePtr_StatePtrHashOp_int64_Struct {
    void* unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" Scaleform_HashsetCachedEntry_ctor_StateBagImpl_StatePtr_StatePtrHashOp_int64_Struct* Scaleform_HashsetCachedEntry_ctor_Ptr_Render_Font_int64(Scaleform_HashsetCachedEntry_ctor_StateBagImpl_StatePtr_StatePtrHashOp_int64_Struct* self, void** key, void* next)
{
    self->unk00 = next;
    void* ptr = *key;
    if (ptr != nullptr) {
        Scaleform_RefCountImpl_AddRef(ptr);
    }
    self->unk10 = *key;
    return self;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_ctor_Ptr_Render_Font_FixedSizeHash_int64

// @f4 0x1420f6c30  Scaleform/kernel/SF_RefCount.h:402
namespace ns_Scaleform_Ptr_Scaleform_GFx_ASIntervalTimerIntf_ctor_GFx_PlayerImpl {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_ASIntervalTimerIntf_ctor_GFx_PlayerImpl(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_ASIntervalTimerIntf_ctor_GFx_PlayerImpl(const ObjectPtr& src)
{
    if (src.object)
        Scaleform_RefCountImpl_AddRef(src.object);
    object = src.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ASIntervalTimerIntf_ctor_GFx_PlayerImpl

// @f4 0x1420f6c70  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_GFx_ASIntervalTimerIntf_ctor_GFx_PlayerImpl_2 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_ASIntervalTimerIntf_ctor_GFx_PlayerImpl_2(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_ASIntervalTimerIntf_ctor_GFx_PlayerImpl_2(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    object = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ASIntervalTimerIntf_ctor_GFx_PlayerImpl_2

// @f4 0x1420f6cc0  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_GFx_ASMovieRootBase_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_ASMovieRootBase_ctor(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_ASMovieRootBase_ctor(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    object = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ASMovieRootBase_ctor

// @f4 0x1420f6d70  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImageContext_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_DrawableImageContext_ctor(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_DrawableImageContext_ctor(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    object = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImageContext_ctor

// @f4 0x1420f6dd0  Scaleform/kernel/SF_RefCount.h:402
namespace ns_Scaleform_Ptr_Scaleform_Render_Font_ctor_GFx_PlayerImpl {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_Font_ctor_GFx_PlayerImpl(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_Font_ctor_GFx_PlayerImpl(const ObjectPtr& src)
{
    if (src.object)
        Scaleform_RefCountImpl_AddRef(src.object);
    object = src.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Font_ctor_GFx_PlayerImpl

// @f4 0x1420f6e10  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_Font_ctor_GFx_PlayerImpl_2 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_Font_ctor_GFx_PlayerImpl_2(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_Font_ctor_GFx_PlayerImpl_2(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    object = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Font_ctor_GFx_PlayerImpl_2

// @f4 0x1420f6ec0  Scaleform/kernel/SF_RefCount.h:402
namespace ns_Scaleform_Ptr_Scaleform_GFx_FontResource_ctor {
struct Object;
void Scaleform_GFx_Resource_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_FontResource_ctor(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_FontResource_ctor(const ObjectPtr& src)
{
    if (src.object)
        Scaleform_GFx_Resource_AddRef(src.object);
    object = src.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_FontResource_ctor

// @f4 0x1420f6f40  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageResource_ctor_GFx_PlayerImpl_2 {
struct Object;
void Scaleform_GFx_Resource_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_ImageResource_ctor_GFx_PlayerImpl_2(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_ImageResource_ctor_GFx_PlayerImpl_2(Object* pobj)
{
    if (pobj)
        Scaleform_GFx_Resource_AddRef(pobj);
    object = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageResource_ctor_GFx_PlayerImpl_2

// @f4 0x1420f6fb0  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_GFx_MemoryContext_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_MemoryContext_ctor(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_MemoryContext_ctor(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    object = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MemoryContext_ctor

// @f4 0x1420f7000  Scaleform/kernel/SF_RefCount.h:402
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDef_ctor_GFx_PlayerImpl {
struct Object;
void Scaleform_GFx_Resource_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_MovieDef_ctor_GFx_PlayerImpl(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_MovieDef_ctor_GFx_PlayerImpl(const ObjectPtr& src)
{
    if (src.object)
        Scaleform_GFx_Resource_AddRef(src.object);
    object = src.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDef_ctor_GFx_PlayerImpl

// @f4 0x1420f7070  Scaleform/kernel/SF_RefCount.h:402
namespace ns_Scaleform_Ptr_Scaleform_GFx_State_ctor_GFx_PlayerImpl {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_State_ctor_GFx_PlayerImpl(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_State_ctor_GFx_PlayerImpl(const ObjectPtr& src)
{
    if (src.object)
        Scaleform_RefCountImpl_AddRef(src.object);
    object = src.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_State_ctor_GFx_PlayerImpl

// @f4 0x1420f70b0  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_GFx_State_ctor_GFx_PlayerImpl_2 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_State_ctor_GFx_PlayerImpl_2(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_State_ctor_GFx_PlayerImpl_2(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    object = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_State_ctor_GFx_PlayerImpl_2

// @f4 0x1420f7390
namespace ns_Scaleform_GFx_MovieImpl_FontDesc_ctor {
extern "C" void Scaleform_GFx_Resource_AddRef(void* ptr);

struct FontDesc {
    void* first;
    void* second;
};

extern "C" FontDesc* Scaleform_GFx_MovieImpl_FontDesc_ctor(FontDesc* self, FontDesc* src)
{
    void* p = src->first;
    if (p != nullptr) {
        Scaleform_GFx_Resource_AddRef(p);
    }
    self->first = src->first;
    void* q = src->second;
    if (q != nullptr) {
        Scaleform_GFx_Resource_AddRef(q);
    }
    self->second = src->second;
    return self;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_FontDesc_ctor

// @f4 0x1420f7580
namespace ns_Scaleform_GFx_MovieImpl_MDKillListEntry_ctor {
extern "C" void Scaleform_GFx_Resource_AddRef(void* self);

struct MDKillListEntry {
    uint64_t KillFrameId;
    void* unk08;
};

extern "C" MDKillListEntry* Scaleform_GFx_MovieImpl_MDKillListEntry_ctor(MDKillListEntry* self, MDKillListEntry* src)
{
    self->KillFrameId = src->KillFrameId;
    void* p = src->unk08;
    if (p != nullptr) {
        Scaleform_GFx_Resource_AddRef(p);
    }
    self->unk08 = src->unk08;
    return self;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_MDKillListEntry_ctor

// @f4 0x1420f7c90  Scaleform/render/Render_TreeNode.h:514
namespace ns_Scaleform_Render_TreeContainer_NodeData_ctor_EntryData {
struct NodeData
{
	void** pVtable;
	char pad08[0x88];
	unsigned __int64 u90;
	unsigned __int64 u98;
};
extern void* Scaleform_Render_TreeContainer_NodeData_vftable[];
void Scaleform_Render_TreeNode_NodeData_ctor_EntryData(NodeData* apThis);

NodeData* Scaleform_Render_TreeContainer_NodeData_ctor_EntryData(NodeData* apThis)
{
	Scaleform_Render_TreeNode_NodeData_ctor_EntryData(apThis);
	apThis->pVtable = Scaleform_Render_TreeContainer_NodeData_vftable;
	apThis->u98 = 0;
	apThis->u90 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_Render_TreeContainer_NodeData_ctor_EntryData

// @f4 0x1420f7cd0
namespace ns_Scaleform_Render_TreeContainer_NodeData_ctor_GFx_PlayerImpl {
struct Arg1;
struct NodeData;

struct TreeNodeArray
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x90];
	TreeNodeArray k90;
};

struct Member90_Object
{
	char data[0x8];
};

struct NodeData
{
	char* p0;
	char pad08[0x88];
	Member90_Object Children;
};

extern char Scaleform_Render_TreeContainer_NodeData_vftable[];
void Scaleform_Render_TreeNode_NodeData_ctor_AS3_All();
void Scaleform_Render_TreeNodeArray_ctor(void*, void*);

NodeData* Scaleform_Render_TreeContainer_NodeData_ctor_GFx_PlayerImpl(NodeData* apThis, Arg1* apArg1)
{
	Scaleform_Render_TreeNode_NodeData_ctor_AS3_All();
	apThis->p0 = Scaleform_Render_TreeContainer_NodeData_vftable;
	Scaleform_Render_TreeNodeArray_ctor(&apThis->Children, &apArg1->k90);
	return apThis;
}
}   // namespace ns_Scaleform_Render_TreeContainer_NodeData_ctor_GFx_PlayerImpl

// @f4 0x1420f7d10  Scaleform/render/Render_TreeNode.h:517
namespace ns_Scaleform_Render_TreeContainer_NodeData_ctor_GFx_PlayerImpl_2 {
struct NodeData;

struct NodeData
{
	char* p0;
	char pad08[0x88];
	unsigned __int64 u90;
	unsigned __int64 u98;
};

extern char Scaleform_Render_TreeContainer_NodeData_vftable[];
void Scaleform_Render_TreeNode_NodeData_ctor_EntryData(NodeData*, unsigned int);

NodeData* Scaleform_Render_TreeContainer_NodeData_ctor_GFx_PlayerImpl_2(NodeData* apThis)
{
	Scaleform_Render_TreeNode_NodeData_ctor_EntryData(apThis, 2);
	apThis->p0 = Scaleform_Render_TreeContainer_NodeData_vftable;
	apThis->u98 = 0;
	apThis->u90 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_Render_TreeContainer_NodeData_ctor_GFx_PlayerImpl_2

// @f4 0x1420f7d50
namespace ns_Scaleform_Render_TreeRoot_NodeData_ctor_GFx_PlayerImpl {
uint64_t Scaleform_Render_TreeNode_NodeData_ctor_AS3_All();
uint64_t Scaleform_Render_TreeNodeArray_ctor(uint64_t, uint64_t);

extern unsigned char Scaleform_Render_TreeContainer_NodeData_vftable[];
extern unsigned char Scaleform_Render_TreeRoot_NodeData_vftable[];

uint64_t Scaleform_Render_TreeRoot_NodeData_ctor_GFx_PlayerImpl(uint64_t self, uint64_t arg2)
{
    Scaleform_Render_TreeNode_NodeData_ctor_AS3_All();
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Scaleform_Render_TreeContainer_NodeData_vftable);
    Scaleform_Render_TreeNodeArray_ctor(self + 0x90, arg2 + 0x90);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Scaleform_Render_TreeRoot_NodeData_vftable);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0xa0);
    *reinterpret_cast<uint32_t*>(self + 0xa0) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0xa4);
    *reinterpret_cast<uint32_t*>(self + 0xa4) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg2 + 0xa8);
    *reinterpret_cast<uint32_t*>(self + 0xa8) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0xac);
    *reinterpret_cast<uint32_t*>(self + 0xac) = value11;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(arg2 + 0xb0);
    *reinterpret_cast<uint32_t*>(self + 0xb0) = value13;
    const uint32_t value15 = *reinterpret_cast<const uint32_t*>(arg2 + 0xb4);
    *reinterpret_cast<uint32_t*>(self + 0xb4) = value15;
    const uint32_t value17 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc8);
    *reinterpret_cast<uint32_t*>(self + 0xc8) = value17;
    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(arg2 + 0xb8);
    *reinterpret_cast<uint32_t*>(self + 0xb8) = value19;
    const uint32_t value21 = *reinterpret_cast<const uint32_t*>(arg2 + 0xbc);
    *reinterpret_cast<uint32_t*>(self + 0xbc) = value21;
    const uint32_t value23 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc0);
    *reinterpret_cast<uint32_t*>(self + 0xc0) = value23;
    const uint32_t value25 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc4);
    *reinterpret_cast<uint32_t*>(self + 0xc4) = value25;
    const uint32_t value27 = *reinterpret_cast<const uint32_t*>(arg2 + 0xcc);
    *reinterpret_cast<uint32_t*>(self + 0xcc) = value27;
    return self;
}
}   // namespace ns_Scaleform_Render_TreeRoot_NodeData_ctor_GFx_PlayerImpl

// @f4 0x1420f7e30  Scaleform/render/Render_TreeNode.h:579
namespace ns_Scaleform_Render_TreeRoot_NodeData_ctor_GFx_PlayerImpl_2 {
extern "C" void Scaleform_Render_TreeNode_NodeData_ctor_EntryData(void* self, int flag);
extern "C" void* Scaleform_Render_TreeRoot_NodeData_vftable;

struct NodeData {
    void* vtable;
    uint8_t unk08[0x88];
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint32_t VP_Width;
    uint32_t VP_Height;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
};

extern "C" NodeData* Scaleform_Render_TreeRoot_NodeData_ctor_GFx_PlayerImpl_2(NodeData* self)
{
    Scaleform_Render_TreeNode_NodeData_ctor_EntryData(self, 1);
    void* vt = &Scaleform_Render_TreeRoot_NodeData_vftable;
    self->unk98 = 0;
    self->unk90 = 0;
    self->vtable = vt;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unka0 = 0;
    self->unka8 = 0;
    self->VP_Height = 1;
    self->VP_Width = 1;
    self->unkc0 = 0;
    self->unkb8 = 0;
    self->unkc8 = 0;
    return self;
}
}   // namespace ns_Scaleform_Render_TreeRoot_NodeData_ctor_GFx_PlayerImpl_2

// @f4 0x1420f7ee0  Scaleform/gfx/GFx_PlayerImpl.h:418
namespace ns_Scaleform_GFx_MovieImpl_ReturnValueHolder_ctor {
extern "C" void* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* self, const char* name, uint32_t a, uint32_t b);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);
extern "C" char str_empty;

struct ReturnValueHolder {
    void* CharBuffer;
    uint32_t CharBufferSize;
    uint32_t unk0c;
    void* StringArray_Data_Data;
    void* StringArray_Data_Size;
    void* StringArray_Data_Policy;
    void* StringArray_Data_DefaultValue;
    uint32_t StringArrayPos;
};

struct RefCounted {
    uint8_t unk00[0x18];
    volatile long refCount;
};

extern "C" ReturnValueHolder* Scaleform_GFx_MovieImpl_ReturnValueHolder_ctor(ReturnValueHolder* self, void* pmgr)
{
    self->CharBuffer = nullptr;
    self->CharBufferSize = 0;
    void* rax = Scaleform_GFx_ASStringManager_CreateConstStringNode(pmgr, &str_empty, 0, 0);
    RefCounted* rc = static_cast<RefCounted*>(rax);
    ++rc->refCount;
    self->StringArray_Data_Data = nullptr;
    self->StringArray_Data_Size = nullptr;
    self->StringArray_Data_Policy = nullptr;
    self->StringArray_Data_DefaultValue = rax;
    long ecx = rc->refCount;
    rc->refCount = ecx;
    if (ecx == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(rax);
    }
    self->StringArrayPos = 0;
    return self;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ReturnValueHolder_ctor

// @f4 0x1420f7f50  Scaleform/render/Render_ScreenToWorld.h:39
namespace ns_Scaleform_Render_ScreenToWorld_ctor {
uint64_t memset_2(uint64_t, uint32_t, uint32_t);

uint64_t Scaleform_Render_ScreenToWorld_ctor(uint64_t self)
{
    *reinterpret_cast<uint32_t*>(self) = 0x7f7fffff;
    *reinterpret_cast<uint32_t*>(self + 0x4) = 0x7f7fffff;
    *reinterpret_cast<uint32_t*>(self + 0x8) = 0x7f7fffff;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0x7f7fffff;
    memset_2((self + 16), 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x40));
    *reinterpret_cast<uint32_t*>(self + 0x10) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(self + 0x24) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(self + 0x38) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(self + 0x4c) = 0x3f800000;
    memset_2(self + 0x50, 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x30));
    *reinterpret_cast<uint32_t*>(self + 0x50) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(self + 0x64) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(self + 0x78) = 0x3f800000;
    memset_2(self + 0x80, 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x30));
    *reinterpret_cast<uint32_t*>(self + 0x80) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(self + 0x94) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(self + 0xa8) = 0x3f800000;
    memset_2(self + 0xb0, 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x40));
    *reinterpret_cast<uint32_t*>(self + 0xb0) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(self + 0xc4) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(self + 0xd8) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(self + 0xec) = 0x3f800000;
    return self;
}
}   // namespace ns_Scaleform_Render_ScreenToWorld_ctor

// @f4 0x1420f8120  Scaleform/gfx/GFx_LoaderImpl.h:216
namespace ns_Scaleform_GFx_StateBagImpl_StatePtr_ctor_GFx_PlayerImpl {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct StatePtr {
    Object* pState;

    StatePtr* Scaleform_GFx_StateBagImpl_StatePtr_ctor_GFx_PlayerImpl(const StatePtr& other);
};

// Copies the other pointer, taking a reference.
StatePtr* StatePtr::Scaleform_GFx_StateBagImpl_StatePtr_ctor_GFx_PlayerImpl(const StatePtr& other)
{
    if (other.pState)
        Scaleform_RefCountImpl_AddRef(other.pState);
    pState = other.pState;
    return this;
}
}   // namespace ns_Scaleform_GFx_StateBagImpl_StatePtr_ctor_GFx_PlayerImpl

// @f4 0x1420f8160  Scaleform/gfx/GFx_LoaderImpl.h:212
namespace ns_Scaleform_GFx_StateBagImpl_StatePtr_ctor_State {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct StatePtr {
    Object* object;

    StatePtr* Scaleform_GFx_StateBagImpl_StatePtr_ctor_State(Object* other);
};

// Takes a reference to the new object.
StatePtr* StatePtr::Scaleform_GFx_StateBagImpl_StatePtr_ctor_State(Object* pstate)
{
    if (pstate)
        Scaleform_RefCountImpl_AddRef(pstate);
    object = pstate;
    return this;
}
}   // namespace ns_Scaleform_GFx_StateBagImpl_StatePtr_ctor_State

// @f4 0x1420f82d0
namespace ns_Scaleform_Array_dtor_InteractiveObject {
void Scaleform_RefCountNTSImpl_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Array_dtor_InteractiveObject(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_RefCountNTSImpl_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace ns_Scaleform_Array_dtor_InteractiveObject

// @f4 0x1420f8380
namespace ns_Scaleform_ArrayBase_dtor_ASIntervalTimerIntf {
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountImpl_Release(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayBase_dtor_ASIntervalTimerIntf(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_ASIntervalTimerIntf

// @f4 0x1420f83e0
namespace ns_Scaleform_ArrayBase_dtor_InteractiveObject_AllocatorGH {
void Scaleform_RefCountNTSImpl_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_dtor_InteractiveObject_AllocatorGH(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_RefCountNTSImpl_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_InteractiveObject_AllocatorGH

// @f4 0x1420f8450
namespace ns_Scaleform_ArrayBase_dtor_Ptr_InteractiveObject_327 {
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountNTSImpl_Release(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayBase_dtor_Ptr_InteractiveObject_327(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountNTSImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_Ptr_InteractiveObject_327

// @f4 0x1420f84f0
namespace ns_Scaleform_ArrayBase_dtor_InteractiveObject_AllocatorDH_327 {
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountNTSImpl_Release(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayBase_dtor_InteractiveObject_AllocatorDH_327(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountNTSImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_InteractiveObject_AllocatorDH_327

// @f4 0x1420f8580
namespace ns_Scaleform_ArrayDH_dtor_InteractiveObject {
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountNTSImpl_Release(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayDH_dtor_InteractiveObject(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountNTSImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace ns_Scaleform_ArrayDH_dtor_InteractiveObject

// @f4 0x1420f8620
namespace ns_Scaleform_ArrayData_dtor_ASIntervalTimerIntf {
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountImpl_Release(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayData_dtor_ASIntervalTimerIntf(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace ns_Scaleform_ArrayData_dtor_ASIntervalTimerIntf

// @f4 0x1420f8680
namespace ns_Scaleform_ArrayData_dtor_InteractiveObject_AllocatorGH {

struct MemoryHeap {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Free(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct PointerList {
    Counted** items;
    size_t count;
};

void Scaleform_RefCountNTSImpl_Release(Counted* object);

// Releases every object from the last to the first, then frees the storage.
void Scaleform_ArrayData_dtor_Ptr_InteractiveObject(PointerList* list)
{
    size_t count = list->count;
    Counted** item = &list->items[count - 1];
    while (count) {
        if (*item)
            Scaleform_RefCountNTSImpl_Release(*item);
        --item;
        --count;
    }
    if (list->items)
        Scaleform_Memory_pGlobalHeap->Free(list->items);
}
}   // namespace ns_Scaleform_ArrayData_dtor_InteractiveObject_AllocatorGH

// @f4 0x1420f86f0
namespace ns_Scaleform_ArrayData_dtor_InteractiveObject_327 {
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountNTSImpl_Release(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayData_dtor_InteractiveObject_327(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountNTSImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace ns_Scaleform_ArrayData_dtor_InteractiveObject_327

// @f4 0x1420f8780  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_FontDesc {
extern "C" void Scaleform_GFx_Resource_Release(void* ptr);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls {
    void* unk00;
    uint64_t unk08;
};

extern "C" void Scaleform_ArrayDataBase_dtor_FontDesc(Cls* self)
{
    uint64_t count = self->unk08;
    uint8_t* block = static_cast<uint8_t*>(self->unk00) - 0x10;
    block += count << 4;
    if (count != 0) {
        do {
            void* a = *reinterpret_cast<void**>(block + 8);
            if (a != nullptr) {
                Scaleform_GFx_Resource_Release(a);
            }
            void* b = *reinterpret_cast<void**>(block);
            if (b != nullptr) {
                Scaleform_GFx_Resource_Release(b);
            }
            block -= 0x10;
            --count;
        } while (count != 0);
    }
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void* ptr = self->unk00;
    void** vtbl = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(mgr, ptr);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_FontDesc

// @f4 0x1420f8800  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_IndirectTransPair {
extern "C" void Scaleform_RefCountNTSImpl_Release(void* p);
extern "C" void Scaleform_Render_ContextImpl_Entry_destroyHelper(void* p);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls {
    void* data;
    uint64_t count;
};

struct Elem {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void Scaleform_ArrayDataBase_dtor_IndirectTransPair(Cls* self)
{
    Elem* elem = reinterpret_cast<Elem*>(
        reinterpret_cast<uint8_t*>(self->data) - 0x20 + (self->count << 5));
    uint64_t n = self->count;
    if (n != 0) {
        do {
            void* p10 = elem->unk10;
            if (p10 != nullptr) {
                Scaleform_RefCountNTSImpl_Release(p10);
            }
            void* p08 = elem->unk08;
            if (p08 != nullptr) {
                Scaleform_RefCountNTSImpl_Release(p08);
            }
            void* p00 = elem->unk00;
            if (p00 != nullptr) {
                if (--*reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(p00) + 8) == 0) {
                    Scaleform_Render_ContextImpl_Entry_destroyHelper(p00);
                }
            }
            elem = reinterpret_cast<Elem*>(reinterpret_cast<uint8_t*>(elem) - 0x20);
            --n;
        } while (n != 0);
    }
    void* obj = Scaleform_Memory_pGlobalHeap;
    void* arg = self->data;
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(obj, arg);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_IndirectTransPair

// @f4 0x1420f8890  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_LevelInfo {
struct RefObject;

// Heap interface with the release entry at slot 12.
struct MemoryHeap
{
    virtual ~MemoryHeap();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* memory);
};

// A 16-byte element: a tag and an optional referenced object.
struct LevelInfo
{
    uint64_t tag;
    RefObject* object;  // 0x08
};

// Heap array of elements with its count.
struct ElementArray
{
    LevelInfo* data;
    uint64_t count;  // 0x08
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountNTSImpl_Release(RefObject* object);

// Releases every element's object back to front, then returns the storage to the allocator.
void Scaleform_ArrayDataBase_dtor_LevelInfo(ElementArray* array)
{
    uint64_t count = array->count;
    LevelInfo* element = &array->data[count - 1];
    while (count)
    {
        if (element->object)
            Scaleform_RefCountNTSImpl_Release(element->object);
        --element;
        --count;
    }
    Scaleform_Memory_pGlobalHeap->Free(array->data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_LevelInfo

// @f4 0x1420f8900  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_MDKillListEntry {
// src: Scaleform SDK (ArrayDataBase<T>::~ArrayDataBase shape): destroys the 16-byte entries from last to first
// (each releases its Ptr member at +8 through Scaleform_GFx_Resource_Release) and frees the block to Memory::pGlobalHeap. Entry type
// name unknown.

namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

struct Object
{
    void Scaleform_GFx_Resource_Release() throw();   // Release
};

struct LocalEntry
{
    ~LocalEntry() throw()
    {
        if (object)
            object->Scaleform_GFx_Resource_Release();
    }

    void* key;                 // 00
    Object* object;   // 08
};

// src: Scaleform SDK (Alg::DestructArray)
template <class T>
inline void LocalDestructArray(T* pobj, size_t count)
{
    pobj += count - 1;
    for (size_t i = 0; i < count; ++i, --pobj)
        pobj->~T();
}

// src: Scaleform SDK (ArrayDataBase<T>)
struct EntryArrayData
{
    ~EntryArrayData();

    LocalEntry* Data;   // 00
    size_t Size;            // 08
};

EntryArrayData::~EntryArrayData()
{
    LocalDestructArray(Data, Size);
    if (Data)
        Scaleform_Memory_pGlobalHeap->Free(Data);
}

}   // Scaleform
}   // namespace ns_Scaleform_ArrayDataBase_dtor_MDKillListEntry

// @f4 0x1420f8980  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_ASIntervalTimerIntf {
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountImpl_Release(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayDataBase_dtor_ASIntervalTimerIntf(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_ASIntervalTimerIntf

// @f4 0x1420f89e0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_InteractiveObject_AllocatorDH_327 {
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountNTSImpl_Release(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayDataBase_dtor_InteractiveObject_AllocatorDH_327(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountNTSImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_InteractiveObject_AllocatorDH_327

// @f4 0x1420f8a40  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_InteractiveObject_AllocatorGH {
void Scaleform_RefCountNTSImpl_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_InteractiveObject_AllocatorGH(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_RefCountNTSImpl_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_InteractiveObject_AllocatorGH

// @f4 0x1420f8ab0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_Ptr_InteractiveObject_327 {
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountNTSImpl_Release(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayDataBase_dtor_Ptr_InteractiveObject_327(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountNTSImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_Ptr_InteractiveObject_327

// @f4 0x1420f8b10  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_WeakPtr_InteractiveObject {
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Scaleform_ArrayDataBase_dtor_DisplayObject_Array {
    void** data;
    uint64_t size;
};

extern "C" void Scaleform_ArrayDataBase_dtor_WeakPtr_InteractiveObject(Scaleform_ArrayDataBase_dtor_DisplayObject_Array* self)
{
    void** data = self->data;
    uint64_t count = self->size;
    void** p = data + (count - 1);
    if (count != 0) {
        do {
            void* obj = *p;
            if (obj != nullptr) {
                if (--*reinterpret_cast<int32_t*>(obj) == 0) {
                    void* mgr = Scaleform_Memory_pGlobalHeap;
                    void** vtable = *reinterpret_cast<void***>(mgr);
                    reinterpret_cast<void(*)(void*, void*)>(vtable[0xc])(mgr, obj);
                }
            }
            --p;
        } while (--count);
    }
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void* block = self->data;
    void** vtable = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(vtable[0xc])(mgr, block);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_WeakPtr_InteractiveObject

// @f4 0x1420f8b80  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_ASString_323 {
struct ScrapItem;

struct ScrapItemRefCounted
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* owner);
};

struct ScrapListOwner
{
    ScrapItemRefCounted** data;
    uint64_t count;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ScrapItemRefCounted* item);

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_ASString_323(ScrapListOwner* owner)
{
    uint64_t remaining = owner->count;
    ScrapItemRefCounted** cursor = owner->data + remaining - 1;
    while (remaining != 0)
    {
        ScrapItemRefCounted* item = *cursor;
        if (--item->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(item);
        --cursor;
        --remaining;
    }
    Scaleform_Memory_pGlobalHeap->unk60(owner->data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_ASString_323

// @f4 0x1420f8be0
namespace ns_Scaleform_ArrayDataCC_dtor {
struct ASStringNode
{
	char pad00[0x18];
	int RefCount;                   // 0x18
	void Release();
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* shared);

inline void ASStringNode::Release()
{
	if (--RefCount == 0)
		Scaleform_GFx_ASStringNode_ReleaseNode(this);
}

struct MemoryHeap
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual void v05();
	virtual void v06();
	virtual void v07();
	virtual void v08();
	virtual void v09();
	virtual void v0a();
	virtual void v0b();
	virtual void Free(void* memory);    // slot 12 (0x60)
};

struct ScrapItemManager
{
	ASStringNode** items;   // 0x00
	uint64_t count;             // 0x08
	char pad10[8];
	ASStringNode* owner;    // 0x18
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataCC_dtor(ScrapItemManager* self)
{
	self->owner->Release();
	uint64_t n = self->count;
	ASStringNode** p = self->items + (n - 1);
	if (n)
	{
		do
		{
			(*p)->Release();
			--p;
			--n;
		} while (n != 0);
	}
	Scaleform_Memory_pGlobalHeap->Free(self->items);
}
}   // namespace ns_Scaleform_ArrayDataCC_dtor

// @f4 0x1420f8c70
namespace ns_Scaleform_ArrayDataDH_dtor_InteractiveObject {
// Destroys the owned objects of a pointer array from last to first, then frees the array storage to the heap at
// Scaleform_Memory_pGlobalHeap.

struct Element
{
};

void Scaleform_RefCountNTSImpl_Release(Element* a_element);

class IMemoryHeap
{
public:
	virtual void Unk00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Deallocate();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Free(void* a_memory);  // 60
};

extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

struct OwnedPointerArray
{
	void Scaleform_ArrayDataDH_dtor_Ptr();

	Element** data;   // 00
	uint64_t count;   // 08
};

void OwnedPointerArray::Scaleform_ArrayDataDH_dtor_Ptr()
{
	uint64_t remaining = count;
	Element** entry = data + (remaining - 1);
	for (; remaining; --remaining) {
		if (*entry)
			Scaleform_RefCountNTSImpl_Release(*entry);
		--entry;
	}
	Scaleform_Memory_pGlobalHeap->Free(data);
}
}   // namespace ns_Scaleform_ArrayDataDH_dtor_InteractiveObject

// @f4 0x1420f8d00
namespace ns_Scaleform_ArrayLH_dtor_ASIntervalTimerIntf {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            Scaleform_RefCountImpl_Release(*entry);
        --entry;
        --count;
    }
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, array->data);
}
}   // namespace ns_Scaleform_ArrayLH_dtor_ASIntervalTimerIntf

// @f4 0x1420f8d60
namespace ns_Scaleform_ArrayLH_dtor_InteractiveObject_327 {
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountNTSImpl_Release(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayLH_dtor_InteractiveObject_327(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountNTSImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace ns_Scaleform_ArrayLH_dtor_InteractiveObject_327

// @f4 0x1420f8dd0
extern "C" {
    void Scaleform_Render_StateData_destroyBag_NotEmpty(void* param);
    void Scaleform_Render_ContextImpl_EntryData_dtor(void* param);
}

void Scaleform_Render_ContextImpl_ContextData_ImplMixin_dtor_TreeContainer_TreeNode(void* param) {
    void* rcx_ptr = (uint8_t*)param + 0x40;
    if (*(uint64_t*)rcx_ptr != 0) {
        Scaleform_Render_StateData_destroyBag_NotEmpty(rcx_ptr);
    }
    Scaleform_Render_ContextImpl_EntryData_dtor(param);
}

// @f4 0x1420f8e00
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_dtor_TreeRoot {
extern "C" void Scaleform_Render_StateData_destroyBag_NotEmpty(void* self);
extern "C" void Scaleform_Render_ContextImpl_EntryData_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Scaleform_Render_ContextImpl_ContextData_ImplMixin_dtor_TreeRoot_Struct
{
    uint64_t unk00[8];
    uint64_t unk40;
    uint64_t unk48[9];
    uint64_t unk90;
};

extern "C" void Scaleform_Render_ContextImpl_ContextData_ImplMixin_dtor_TreeRoot(Scaleform_Render_ContextImpl_ContextData_ImplMixin_dtor_TreeRoot_Struct* self)
{
    if ((static_cast<uint8_t>(self->unk90) & 1) != 0) {
        long* refCount = reinterpret_cast<long*>(self->unk90 & 0xFFFFFFFFFFFFFFFEULL);
        if (_InterlockedDecrement(refCount) == 0) {
            void** vtable = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
            typedef void (*FUN_VTABLE_FUNC)(void*);
            FUN_VTABLE_FUNC func = reinterpret_cast<FUN_VTABLE_FUNC>(vtable[0x60 / 8]);
            func(Scaleform_Memory_pGlobalHeap);
        }
    }
    if (self->unk40 != 0) {
        Scaleform_Render_StateData_destroyBag_NotEmpty(&self->unk40);
    }
    Scaleform_Render_ContextImpl_EntryData_dtor(self);
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_dtor_TreeRoot

// @f4 0x1420f8ea0  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_StateBagImpl {
class MemoryHeap
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* block);
};

struct Entry
{
    int64_t key;            // 0x00
    char pad08[8];
    void* value;            // 0x10
};

struct Table
{
    char pad00[8];
    uint64_t count;         // 0x08
    Entry entries[1]; // 0x10
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void* value);

struct Owner
{
    Table* table;

    void Scaleform_HashSetBase_dtor_StateBagImpl();
};

void Owner::Scaleform_HashSetBase_dtor_StateBagImpl()
{
    if (table)
    {
        uint64_t n = table->count;
        for (uint64_t i = 0; i <= n; ++i)
        {
            Entry* e = &table->entries[i];
            if (e->key != -2)
            {
                if (e->value)
                    Scaleform_RefCountImpl_Release(e->value);
                e->key = -2;
            }
        }
        if (table)
            Scaleform_Memory_pGlobalHeap->Free(table);
        table = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_StateBagImpl

// @f4 0x1420f8f30  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_Font {
// src: PC_PDB_2019 0x1420f8f30
// Scaleform HashSetBase<Ptr<Render::Font>>::~HashSetBase: drops the fonts of all used entries, marks them empty, frees the
// table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace Render
{
class Font
{
public:
    void Scaleform_RefCountImpl_Release();   // drops a reference (not bound to its name)
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Scaleform_RefCountImpl_Release();
    }

    C* pObject;
};

template <class C>
class FixedSizeHash
{
};

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorGH
{
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    ~HashSetBase();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef Ptr<Render::Font> SetC;
typedef FixedSizeHash<SetC> SetHashF;
typedef SetHashF SetAltHashF;
typedef AllocatorGH<SetC, 2> SetAllocator;
typedef HashsetCachedEntry<SetC, SetHashF> SetEntry;

template <>
HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::~HashSetBase()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            SetEntry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        SetAllocator::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_dtor_Font

// @f4 0x1420f9020  Scaleform/kernel/SF_RefCount.h:422
namespace ns_Scaleform_Ptr_Scaleform_GFx_CharacterHandle_dtor {
extern "C" void Scaleform_GFx_CharacterHandle_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_Ptr_Scaleform_GFx_CharacterHandle_dtor(void** self)
{
    void* obj = *self;
    if (obj == nullptr) {
        return;
    }
    int32_t* refcount = reinterpret_cast<int32_t*>(obj);
    --(*refcount);
    if (*refcount > 0) {
        return;
    }
    Scaleform_GFx_CharacterHandle_dtor(obj);
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void** vtable = *reinterpret_cast<void***>(mgr);
    typedef void (*FreeFunc)(void*, void*);
    FreeFunc func = reinterpret_cast<FreeFunc>(vtable[0x60 / 8]);
    func(mgr, obj);
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_CharacterHandle_dtor

// @f4 0x1420f9260
namespace ns_Scaleform_GFx_FocusGroupDescr_dtor {
struct ScrapItemManager;

struct Counted {
    int refCount;
};

struct TreeShape {
    uint64_t pPrev;
    uint64_t pNext;
};

struct FocusGroupDescr {
    TreeShape* shared;
    void** items;
    uint64_t itemCount;
    uint64_t unk18;
    uint64_t unk20;
    Counted* cached;
    Counted* root;
};

class MemoryHeap {
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60(void* memory) = 0;
};

extern ScrapItemManager* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_CharacterHandle_dtor(Counted* object);
void Scaleform_RefCountNTSImpl_Release(void* item);
void Scaleform_Render_ContextImpl_Entry_destroyHelper(TreeShape* object);

void Scaleform_GFx_FocusGroupDescr_dtor(FocusGroupDescr* owner)
{
    Counted* root = owner->root;
    if (root != 0) {
        --root->refCount;
        if (root->refCount <= 0) {
            Scaleform_GFx_CharacterHandle_dtor(root);
            (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(root);
        }
    }

    Counted* cached = owner->cached;
    if (cached != 0 && --cached->refCount == 0) {
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(cached);
    }

    uint64_t count = owner->itemCount;
    void** cursor = &owner->items[count - 1];
    for (uint64_t i = count; i != 0; --i) {
        void* item = *cursor;
        if (item != 0)
            Scaleform_RefCountNTSImpl_Release(item);
        --cursor;
    }

    (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(owner->items);

    TreeShape* shared = owner->shared;
    if (shared != 0 && --shared->pNext == 0) {
        Scaleform_Render_ContextImpl_Entry_destroyHelper(shared);
    }
}
}   // namespace ns_Scaleform_GFx_FocusGroupDescr_dtor

// @f4 0x1420f9320
extern "C" {
    void Scaleform_GFx_Resource_Release(void* param);
}

void Scaleform_GFx_MovieImpl_FontDesc_dtor(void* param) {
    void* sub_ptr = *(void**)((uint8_t*)param + 0x8);
    if (sub_ptr != nullptr) {
        Scaleform_GFx_Resource_Release(sub_ptr);
    }
    void* first_ptr = *reinterpret_cast<void**>(param);
    if (first_ptr != nullptr) {
        Scaleform_GFx_Resource_Release(first_ptr);
    }
}

// @f4 0x1420f9350
namespace ns_Scaleform_GFx_FontManagerStates_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);
extern "C" void Scaleform_RefCountNTSImplCore_dtor(void* self);
extern "C" void* Scaleform_GFx_StateBag_vftable;

struct FontManagerStates {
    uint8_t unk00[0x10];
    void* vtable10;
    void* pFontLib;
    void* pFontMap;
    void* pFontProvider;
    void* pTranslator;
};

extern "C" void Scaleform_GFx_FontManagerStates_dtor(FontManagerStates* self)
{
    if (self->pTranslator != nullptr) {
        Scaleform_RefCountImpl_Release(self->pTranslator);
    }
    if (self->pFontProvider != nullptr) {
        Scaleform_RefCountImpl_Release(self->pFontProvider);
    }
    if (self->pFontMap != nullptr) {
        Scaleform_RefCountImpl_Release(self->pFontMap);
    }
    if (self->pFontLib != nullptr) {
        Scaleform_RefCountImpl_Release(self->pFontLib);
    }
    self->vtable10 = &Scaleform_GFx_StateBag_vftable;
    Scaleform_RefCountNTSImplCore_dtor(self);
}
}   // namespace ns_Scaleform_GFx_FontManagerStates_dtor

// @f4 0x1420f93b0
namespace ns_Scaleform_GFx_MovieImpl_IndirectTransPair_dtor {
void Scaleform_RefCountNTSImpl_Release(void* object) throw();

struct TreeNode
{
    uint64_t pad;
    int64_t refCount;       // 0x08
};

void Scaleform_Render_ContextImpl_Entry_destroyHelper(void* object) throw();

struct IndirectTransPair
{
    TreeNode* a;
    void* b;
    void* c;

    void Scaleform_GFx_MovieImpl_IndirectTransPair_dtor();
};

void IndirectTransPair::Scaleform_GFx_MovieImpl_IndirectTransPair_dtor()
{
    if (c)
        Scaleform_RefCountNTSImpl_Release(c);
    if (b)
        Scaleform_RefCountNTSImpl_Release(b);
    TreeNode* p = a;
    if (p && --p->refCount == 0)
        Scaleform_Render_ContextImpl_Entry_destroyHelper(p);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_IndirectTransPair_dtor

// @f4 0x1420f9420
namespace ns_Scaleform_GFx_MouseState_dtor {

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct SharedData {
    int refCount;
};

struct SharedPtr {
    SharedData* data;
    ~SharedPtr() throw()
    {
        SharedData* p = data;
        if (p && --p->refCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

struct Member_Scaleform_ArrayDataBase_dtor_WeakPtr_InteractiveObject {
    ~Member_Scaleform_ArrayDataBase_dtor_WeakPtr_InteractiveObject() throw();
    uint8_t state[8];
};

class Owner_Scaleform_GFx_MouseState_dtor {
public:
    ~Owner_Scaleform_GFx_MouseState_dtor() throw();

    SharedPtr first;      // 0x00
    SharedPtr second;     // 0x08
    SharedPtr third;      // 0x10
    Member_Scaleform_ArrayDataBase_dtor_WeakPtr_InteractiveObject member;    // 0x18
};

Owner_Scaleform_GFx_MouseState_dtor::~Owner_Scaleform_GFx_MouseState_dtor() throw()
{
}
}   // namespace ns_Scaleform_GFx_MouseState_dtor

// @f4 0x1420f9490  Scaleform/gfx/GFx_PlayerImpl.cpp:207
namespace ns_Scaleform_GFx_Movie_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* Scaleform_GFx_Movie_vftable_RefCountBase;
extern "C" void* Scaleform_GFx_Movie_vftable_StateBag;
extern "C" void* Scaleform_GFx_StateBag_vftable;

extern "C" void Scaleform_GFx_Movie_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &Scaleform_GFx_Movie_vftable_RefCountBase;
    *reinterpret_cast<void**>(p + 0x10) = &Scaleform_GFx_Movie_vftable_StateBag;
    void* ptr = *reinterpret_cast<void**>(p + 0x18);
    if (ptr != nullptr) {
        Scaleform_RefCountImpl_Release(ptr);
    }
    *reinterpret_cast<void**>(p + 0x10) = &Scaleform_GFx_StateBag_vftable;
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace ns_Scaleform_GFx_Movie_dtor

// @f4 0x1420f9c70
namespace ns_Scaleform_Render_TreeContainer_NodeData_dtor {
extern "C" void Scaleform_Render_StateData_destroyBag_NotEmpty(void* self);
extern "C" void Scaleform_Render_ContextImpl_EntryData_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct NodeData
{
    uint64_t unk00[8];
    uint64_t States_pInterface;
    uint64_t unk48[9];
    uint64_t unk90;
};

extern "C" void Scaleform_Render_TreeContainer_NodeData_dtor(NodeData* self)
{
    if ((static_cast<uint8_t>(self->unk90) & 1) != 0) {
        long* refCount = reinterpret_cast<long*>(self->unk90 & 0xFFFFFFFFFFFFFFFEULL);
        if (_InterlockedDecrement(refCount) == 0) {
            void** vtable = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
            typedef void (*FUN_VTABLE_FUNC)(void*);
            FUN_VTABLE_FUNC func = reinterpret_cast<FUN_VTABLE_FUNC>(vtable[0x60 / 8]);
            func(Scaleform_Memory_pGlobalHeap);
        }
    }
    if (self->States_pInterface != 0) {
        Scaleform_Render_StateData_destroyBag_NotEmpty(&self->States_pInterface);
    }
    Scaleform_Render_ContextImpl_EntryData_dtor(self);
}
}   // namespace ns_Scaleform_Render_TreeContainer_NodeData_dtor

// @f4 0x1420f9cc0
namespace ns_Scaleform_Render_TreeRoot_NodeData_dtor {
extern "C" void Scaleform_Render_StateData_destroyBag_NotEmpty(void* self);
extern "C" void Scaleform_Render_ContextImpl_EntryData_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct NodeData
{
    uint64_t unk00[8];
    uint64_t States_pInterface;
    uint64_t unk48[9];
    uint64_t unk90;
};

extern "C" void Scaleform_Render_TreeRoot_NodeData_dtor(NodeData* self)
{
    if ((static_cast<uint8_t>(self->unk90) & 1) != 0) {
        long* refCount = reinterpret_cast<long*>(self->unk90 & 0xFFFFFFFFFFFFFFFEULL);
        if (_InterlockedDecrement(refCount) == 0) {
            void** vtable = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
            typedef void (*FUN_VTABLE_FUNC)(void*);
            FUN_VTABLE_FUNC func = reinterpret_cast<FUN_VTABLE_FUNC>(vtable[0x60 / 8]);
            func(Scaleform_Memory_pGlobalHeap);
        }
    }
    if (self->States_pInterface != 0) {
        Scaleform_Render_StateData_destroyBag_NotEmpty(&self->States_pInterface);
    }
    Scaleform_Render_ContextImpl_EntryData_dtor(self);
}
}   // namespace ns_Scaleform_Render_TreeRoot_NodeData_dtor

// @f4 0x1420f9d20  Scaleform/gfx/GFx_PlayerImpl.h:419
namespace ns_Scaleform_GFx_MovieImpl_ReturnValueHolder_dtor {
// The manager's vtable: slot 12 detaches the object.  src: reasoned name
struct ManagerVtbl {
    void* m_pad00[0x0c];
    void (*slot12)(void* self, void* pObject);   // +0x60
};

// The global manager.  src: reasoned name
struct Manager {
    ManagerVtbl* m_pVtable;   // +0x00
};

// The global manager pointer.  src: data in the executable
extern "C" Manager* Scaleform_Memory_pGlobalHeap;

// Releases the object's extra data.  src: traced callee
extern "C" void Scaleform_ArrayDataCC_dtor(void* pData);

// The object holding the payload and the extra data.  src: reasoned name
struct ReturnValueHolder {
    void* CharBuffer;      // +0x00
    uint8_t m_pad08[0x08];
    uint8_t m_kField10[1]; // +0x10
};

// Detaches the payload from the manager and releases the extra data.
// src: reasoned name
void Scaleform_GFx_MovieImpl_ReturnValueHolder_dtor(ReturnValueHolder* self)
{
    void* pObject = self->CharBuffer;
    if (pObject != NULL)
    {
        Manager* pManager = Scaleform_Memory_pGlobalHeap;
        pManager->m_pVtable->slot12(pManager, pObject);
    }

    Scaleform_ArrayDataCC_dtor(self->m_kField10);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ReturnValueHolder_dtor

// @f4 0x1420f9d50  Scaleform/gfx/GFx_LoaderImpl.h:271
namespace ns_Scaleform_GFx_StateBagImpl_dtor {
struct StateBagImpl;

struct Lock
{
	char data[0x8];
};

struct StateBagImpl
{
	char* p0;
	char pad08[0x8];
	char* p10;
	char* p18;
	unsigned __int64 u20;
	Member28_Object k28;
	Lock k30;
};

extern char Scaleform_GFx_StateBagImpl_vftable_RefCountBase[];
extern char Scaleform_GFx_StateBagImpl_vftable_StateBag[];
extern char Scaleform_GFx_StateBagImpl_vftable_LogBase[];
extern char Scaleform_GFx_LogBase_Scaleform_GFx_StateBagImpl_vftable[];
extern char Scaleform_GFx_StateBag_vftable[];
void Scaleform_Lock_dtor(void*);
void Scaleform_HashSetBase_dtor_StateBagImpl(void*);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_RefCountImplCore_dtor(StateBagImpl*);

void Scaleform_GFx_StateBagImpl_dtor(StateBagImpl* apThis)
{
	apThis->p0 = Scaleform_GFx_StateBagImpl_vftable_RefCountBase;
	apThis->p10 = Scaleform_GFx_StateBagImpl_vftable_StateBag;
	apThis->p18 = Scaleform_GFx_StateBagImpl_vftable_LogBase;
	Scaleform_Lock_dtor(&apThis->k30);
	Scaleform_HashSetBase_dtor_StateBagImpl(&apThis->k28);
	unsigned __int64 u202 = apThis->u20;
	if (u202)
	{
	Scaleform_RefCountImpl_Release(u202);
	}
	apThis->p18 = Scaleform_GFx_LogBase_Scaleform_GFx_StateBagImpl_vftable;
	apThis->p10 = Scaleform_GFx_StateBag_vftable;
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace ns_Scaleform_GFx_StateBagImpl_dtor

// @f4 0x1420f9e80
void Scaleform_Render_TreeNode_NodeData_operator_assign(void* apThis);

void* Scaleform_Render_ContextImpl_ContextData_ImplMixin_operator_assign_TreeContainer_TreeNode(void* apThis)
{
	Scaleform_Render_TreeNode_NodeData_operator_assign(apThis);
	return apThis;
}

// @f4 0x1420f9ea0
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_operator_assign_TreeRoot {
struct Arg1;
struct Object;

struct Member90_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x90];
	Member90_Arg1 k90;
};

struct Member90_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x90];
	Member90_Object k90;
};

void Scaleform_Render_TreeNode_NodeData_operator_assign();
void Scaleform_Render_TreeNodeArray_operator_assign(void*, void*);

Object* Scaleform_Render_ContextImpl_ContextData_ImplMixin_operator_assign_TreeRoot(Object* apThis, Arg1* apArg1)
{
	Scaleform_Render_TreeNode_NodeData_operator_assign();
	Scaleform_Render_TreeNodeArray_operator_assign(&apThis->k90, &apArg1->k90);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_operator_assign_TreeRoot

// @f4 0x1420f9ee0  Scaleform/render/Render_Context.h:200
namespace ns_Scaleform_Render_ContextImpl_DisplayHandle_operator_assign {
struct Referenced
{
    void Scaleform_RefCountImpl_AddRef() const;
    void Scaleform_RefCountImpl_Release() const;
};
struct Handle
{
    Referenced* object;
    void Scaleform_Render_ContextImpl_DisplayHandle_operator_assign(const Handle& other);
};
void Handle::Scaleform_Render_ContextImpl_DisplayHandle_operator_assign(const Handle& other)
{
    if (other.object)
        other.object->Scaleform_RefCountImpl_AddRef();
    if (object)
        object->Scaleform_RefCountImpl_Release();
    object = other.object;
}
}   // namespace ns_Scaleform_Render_ContextImpl_DisplayHandle_operator_assign

// @f4 0x1420f9f20  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_operator_assign_GFx_PlayerImpl {
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

ObjectSlot* Scaleform_Ptr_operator_assign_ContextImpl(ObjectSlot* destination, ObjectSlot* src)
{
    void* sourceObject = src->object;
    if (sourceObject)
        Scaleform_RefCountImpl_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_RefCountImpl_Release(destinationObject);
    destination->object = src->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_operator_assign_GFx_PlayerImpl

// @f4 0x1420f9f60  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_ASIntervalTimerIntf_operator_assign {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_ASIntervalTimerIntf_operator_assign(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_ASIntervalTimerIntf_operator_assign(Object* psrc)
{
    if (psrc)
        Scaleform_RefCountImpl_AddRef(psrc);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ASIntervalTimerIntf_operator_assign

// @f4 0x1420f9fa0  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_ASMovieRootBase_operator_assign_GFx_PlayerImpl {
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_ASMovieRootBase_operator_assign_GFx_PlayerImpl(ObjectSlot* destination, ObjectSlot* src)
{
    void* sourceObject = src->object;
    if (sourceObject)
        Scaleform_RefCountImpl_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_RefCountImpl_Release(destinationObject);
    destination->object = src->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ASMovieRootBase_operator_assign_GFx_PlayerImpl

// @f4 0x1420f9fe0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_ASMovieRootBase_operator_assign_GFx_PlayerImpl_2 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_ASMovieRootBase_operator_assign_GFx_PlayerImpl_2(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_ASMovieRootBase_operator_assign_GFx_PlayerImpl_2(Object* psrc)
{
    if (psrc)
        Scaleform_RefCountImpl_AddRef(psrc);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ASMovieRootBase_operator_assign_GFx_PlayerImpl_2

// @f4 0x1420fa020  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_ActionControl_operator_assign {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_ActionControl_operator_assign(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_ActionControl_operator_assign(Object* src)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ActionControl_operator_assign

// @f4 0x1420fa060  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_AmpMovieObjectDesc_operator_assign {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_AmpMovieObjectDesc_operator_assign(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_AmpMovieObjectDesc_operator_assign(Object* src)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_AmpMovieObjectDesc_operator_assign

// @f4 0x1420fa0a0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_CharacterHandle_operator_assign_GFx_PlayerImpl {
uint64_t Scaleform_GFx_CharacterHandle_dtor(uint64_t);
class MemoryHeap {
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
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_Ptr_Scaleform_GFx_CharacterHandle_operator_assign(uint64_t self, uint64_t psrc)
{
    if (!(psrc == 0)) {
        *reinterpret_cast<uint32_t*>(psrc) = (*reinterpret_cast<const uint32_t*>(psrc) + 1);
    }
    const uint64_t value281 = *reinterpret_cast<const uint64_t*>(self);
    if (!(value281 == 0)) {
        *reinterpret_cast<uint32_t*>(value281) = (*reinterpret_cast<const uint32_t*>(value281) - 1);
        const uint32_t value381 = *reinterpret_cast<const uint32_t*>(value281);
        if (!(static_cast<int32_t>(value381) > static_cast<int32_t>(0))) {
            Scaleform_GFx_CharacterHandle_dtor(value281);
            const uint64_t value511 = Scaleform_Memory_pGlobalHeap;
            const uint64_t value611 = *reinterpret_cast<const uint64_t*>(value511);
            reinterpret_cast<MemoryHeap*>(value511)->Invoke(value281);
        }
    }
    *reinterpret_cast<uint64_t*>(self) = psrc;
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_CharacterHandle_operator_assign_GFx_PlayerImpl

// @f4 0x1420fa110  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImageContext_operator_assign_GFx_PlayerImpl {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_DrawableImageContext_operator_assign_GFx_PlayerImpl(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_DrawableImageContext_operator_assign_GFx_PlayerImpl(Object* src)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImageContext_operator_assign_GFx_PlayerImpl

// @f4 0x1420fa150  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_ExternalInterface_operator_assign {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_ExternalInterface_operator_assign(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_ExternalInterface_operator_assign(Object* src)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ExternalInterface_operator_assign

// @f4 0x1420fa190  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_FSCommandHandler_operator_assign {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_FSCommandHandler_operator_assign(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_FSCommandHandler_operator_assign(Object* src)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_FSCommandHandler_operator_assign

// @f4 0x1420fa1d0  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_Render_Font_operator_assign_GFx_PlayerImpl {
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_Font_operator_assign_GFx_PlayerImpl(ObjectSlot* destination, ObjectSlot* src)
{
    void* sourceObject = src->object;
    if (sourceObject)
        Scaleform_RefCountImpl_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_RefCountImpl_Release(destinationObject);
    destination->object = src->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Font_operator_assign_GFx_PlayerImpl

// @f4 0x1420fa210  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_Font_operator_assign_GFx_PlayerImpl_2 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_Font_operator_assign_GFx_PlayerImpl_2(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_Font_operator_assign_GFx_PlayerImpl_2(Object* psrc)
{
    if (psrc)
        Scaleform_RefCountImpl_AddRef(psrc);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Font_operator_assign_GFx_PlayerImpl_2

// @f4 0x1420fa250  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_FontManagerStates_operator_assign_GFx_PlayerImpl {
struct Object;
void Scaleform_RefCountNTSImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_FontManagerStates_operator_assign_GFx_PlayerImpl(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_FontManagerStates_operator_assign_GFx_PlayerImpl(Object* src)
{
    if (object)
        Scaleform_RefCountNTSImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_FontManagerStates_operator_assign_GFx_PlayerImpl

// @f4 0x1420fa290  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_FontManagerStates_operator_assign_GFx_PlayerImpl_2 {
struct Object
{
    uint64_t unk00;
    uint32_t refCount; // 0x08
};

void Scaleform_RefCountNTSImpl_Release(Object* object); // releases a reference

// A counted pointer.
struct Ptr
{
    Ptr& Scaleform_Ptr_Scaleform_GFx_FontManagerStates_operator_assign_GFx_PlayerImpl_2(Object* other);

    Object* object;
};

// Assignment from a raw pointer: takes a reference to the new object and releases the current one.
Ptr& Ptr::Scaleform_Ptr_Scaleform_GFx_FontManagerStates_operator_assign_GFx_PlayerImpl_2(Object* psrc)
{
    if (psrc)
    {
        ++psrc->refCount;
    }
    if (object)
    {
        Scaleform_RefCountNTSImpl_Release(object);
    }
    object = psrc;
    return *this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_FontManagerStates_operator_assign_GFx_PlayerImpl_2

// @f4 0x1420fa2e0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_FontResource_operator_assign {
struct Object;
void Scaleform_GFx_Resource_AddRef(Object* object);
void Scaleform_GFx_Resource_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_FontResource_operator_assign(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_FontResource_operator_assign(Object* psrc)
{
    if (psrc)
        Scaleform_GFx_Resource_AddRef(psrc);
    if (object)
        Scaleform_GFx_Resource_Release(object);
    object = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_FontResource_operator_assign

// @f4 0x1420fa320  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageResource_operator_assign_GFx_PlayerImpl {
struct Object;
void Scaleform_GFx_Resource_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_ImageResource_operator_assign_GFx_PlayerImpl(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_ImageResource_operator_assign_GFx_PlayerImpl(Object* src)
{
    if (object)
        Scaleform_GFx_Resource_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageResource_operator_assign_GFx_PlayerImpl

// @f4 0x1420fa360  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_LoadStates_operator_assign {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_LoadStates_operator_assign(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_LoadStates_operator_assign(Object* src)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_LoadStates_operator_assign

// @f4 0x1420fa3a0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Log_operator_assign_GFx_PlayerImpl {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Log_operator_assign_GFx_PlayerImpl(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Log_operator_assign_GFx_PlayerImpl(Object* psrc)
{
    if (psrc)
        Scaleform_RefCountImpl_AddRef(psrc);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Log_operator_assign_GFx_PlayerImpl

// @f4 0x1420fa3e0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_LogState_operator_assign_GFx_PlayerImpl {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_LogState_operator_assign_GFx_PlayerImpl(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_LogState_operator_assign_GFx_PlayerImpl(Object* src)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_LogState_operator_assign_GFx_PlayerImpl

// @f4 0x1420fa420  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDef_operator_assign_GFx_PlayerImpl {
struct Object;
void Scaleform_GFx_Resource_AddRef(Object* object);
void Scaleform_GFx_Resource_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_MovieDef_operator_assign_GFx_PlayerImpl(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_MovieDef_operator_assign_GFx_PlayerImpl(Object* psrc)
{
    if (psrc)
        Scaleform_GFx_Resource_AddRef(psrc);
    if (object)
        Scaleform_GFx_Resource_Release(object);
    object = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDef_operator_assign_GFx_PlayerImpl

// @f4 0x1420fa460  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_State_operator_assign {
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_State_operator_assign(ObjectSlot* destination, ObjectSlot* src)
{
    void* sourceObject = src->object;
    if (sourceObject)
        Scaleform_RefCountImpl_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_RefCountImpl_Release(destinationObject);
    destination->object = src->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_State_operator_assign

// @f4 0x1420fa4a0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_StateBagImpl_operator_assign_GFx_PlayerImpl {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_StateBagImpl_operator_assign_GFx_PlayerImpl(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_StateBagImpl_operator_assign_GFx_PlayerImpl(Object* src)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_StateBagImpl_operator_assign_GFx_PlayerImpl

// @f4 0x1420fa4e0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_StateBagImpl_operator_assign_GFx_PlayerImpl_2 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_StateBagImpl_operator_assign_GFx_PlayerImpl_2(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_StateBagImpl_operator_assign_GFx_PlayerImpl_2(Object* psrc)
{
    if (psrc)
        Scaleform_RefCountImpl_AddRef(psrc);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_StateBagImpl_operator_assign_GFx_PlayerImpl_2

// @f4 0x1420fa520  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_TreeContainer_operator_assign_GFx_PlayerImpl {
extern "C" void Scaleform_Render_ContextImpl_Entry_destroyHelper(void* self);

struct RefCounted {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t refCount;
};

struct Holder {
    RefCounted* ptr;
};

extern "C" Holder* Scaleform_Ptr_Scaleform_Render_TreeContainer_operator_assign_GFx_PlayerImpl(Holder* self, RefCounted* src)
{
    RefCounted* old = self->ptr;
    if (old != nullptr) {
        if (--old->refCount == 0) {
            Scaleform_Render_ContextImpl_Entry_destroyHelper(old);
        }
    }
    self->ptr = src;
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TreeContainer_operator_assign_GFx_PlayerImpl

// @f4 0x1420fa570  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_TreeContainer_operator_assign_GFx_PlayerImpl_2 {
struct RefCounted
{
    uint8_t unknown000[8];
    int64_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_Render_ContextImpl_Entry_destroyHelper(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_Render_TreeContainer_operator_assign_GFx_PlayerImpl_2(Holder* holder, RefCounted* psrc)
{
    if (psrc != NULL)
        ++psrc->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL && --previous->refCount == 0)
    {
        Scaleform_Render_ContextImpl_Entry_destroyHelper(previous);
        holder->object = psrc;
        return holder;
    }

    holder->object = psrc;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TreeContainer_operator_assign_GFx_PlayerImpl_2

// @f4 0x1420fa5c0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_TreeRoot_operator_assign_GFx_PlayerImpl {
extern "C" void Scaleform_Render_ContextImpl_Entry_destroyHelper(void* self);

struct RefCounted {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t refCount;
};

struct Holder {
    RefCounted* ptr;
};

extern "C" Holder* Scaleform_Ptr_Scaleform_Render_TreeRoot_operator_assign(Holder* self, RefCounted* src)
{
    RefCounted* old = self->ptr;
    if (old != nullptr) {
        if (--old->refCount == 0) {
            Scaleform_Render_ContextImpl_Entry_destroyHelper(old);
        }
    }
    self->ptr = src;
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TreeRoot_operator_assign_GFx_PlayerImpl

// @f4 0x1420fa610  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_TreeRoot_operator_assign_GFx_PlayerImpl_2 {
struct Counted
{
    char pad00[8];
    int64_t refCount;       // 0x08
};

void Scaleform_Render_ContextImpl_Entry_destroyHelper(Counted* object);

struct Handle
{
    Handle* Assign(Counted* other);

    Counted* object;
};

Handle* Handle::Assign(Counted* psrc)
{
    if (psrc)
        ++psrc->refCount;
    Counted* old = object;
    if (old && --old->refCount == 0)
        Scaleform_Render_ContextImpl_Entry_destroyHelper(old);
    object = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TreeRoot_operator_assign_GFx_PlayerImpl_2

// @f4 0x1420fa660  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_Render_TreeShape_operator_assign_GFx_PlayerImpl {
extern "C" void Scaleform_Render_ContextImpl_Entry_destroyHelper(void* self);

struct RefCounted {
    uint64_t unk00;
    uint64_t refCount;
};

struct Holder {
    RefCounted* ptr;
};

extern "C" Holder* Scaleform_Ptr_Scaleform_Render_TreeShape_operator_assign_GFx_PlayerImpl(Holder* self, Holder* src)
{
    RefCounted* incoming = src->ptr;
    if (incoming != nullptr) {
        ++incoming->refCount;
    }
    RefCounted* current = self->ptr;
    if (current != nullptr) {
        if (--current->refCount == 0) {
            Scaleform_Render_ContextImpl_Entry_destroyHelper(current);
        }
    }
    self->ptr = src->ptr;
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TreeShape_operator_assign_GFx_PlayerImpl

// @f4 0x1420fa6b0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_TreeShape_operator_assign_GFx_PlayerImpl_2 {
struct RefCounted
{
    uint8_t unknown000[8];
    int64_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_Render_ContextImpl_Entry_destroyHelper(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_Render_TreeShape_operator_assign_GFx_PlayerImpl_2(Holder* holder, RefCounted* psrc)
{
    if (psrc != NULL)
        ++psrc->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL && --previous->refCount == 0)
    {
        Scaleform_Render_ContextImpl_Entry_destroyHelper(previous);
        holder->object = psrc;
        return holder;
    }

    holder->object = psrc;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TreeShape_operator_assign_GFx_PlayerImpl_2

// @f4 0x1420fa700  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_UserEventHandler_operator_assign {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_UserEventHandler_operator_assign(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_UserEventHandler_operator_assign(Object* src)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_UserEventHandler_operator_assign

// @f4 0x1420fa740  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_WeakPtrProxy_operator_assign_GFx_PlayerImpl {
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x1420fa740
struct WeakPtrProxy {
    int32_t RefCount;
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(this);
    }
};

struct PtrWeakPtrProxy {
    WeakPtrProxy* pObject;
    const PtrWeakPtrProxy& operator=(const PtrWeakPtrProxy& src);
};

const PtrWeakPtrProxy& PtrWeakPtrProxy::operator=(const PtrWeakPtrProxy& src)
{
    if (src.pObject)
        src.pObject->AddRef();
    if (pObject)
        pObject->Release();
    pObject = src.pObject;
    return *this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_WeakPtrProxy_operator_assign_GFx_PlayerImpl

// @f4 0x1420fa790
namespace ns_Scaleform_WeakPtr_Scaleform_GFx_InteractiveObject_operator_assign_GFx_PlayerImpl {
// Assignment of a counted pointer to a Scaleform weak-reference proxy (plain reference count first; the last
// release frees the proxy through Memory::pGlobalHeap). Real names unknown.

namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

// src: Scaleform SDK (AS3 weak proxy: reference count first)
struct WeakProxy
{
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(this);
    }

    int32_t RefCount;
};

struct ProxyPtr
{
    ProxyPtr& operator=(const ProxyPtr& src);

    WeakProxy* pObject;
};

ProxyPtr& ProxyPtr::operator=(const ProxyPtr& src)
{
    if (src.pObject)
        src.pObject->AddRef();
    if (pObject)
        pObject->Release();
    pObject = src.pObject;
    return *this;
}

}   // Scaleform
}   // namespace ns_Scaleform_WeakPtr_Scaleform_GFx_InteractiveObject_operator_assign_GFx_PlayerImpl

// @f4 0x1420fa850
namespace ns_Scaleform_Render_TreeContainer_NodeData_operator_assign {
struct Arg1;
struct Object;

struct Member90_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x90];
	Member90_Arg1 k90;
};

struct Member90_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x90];
	Member90_Object k90;
};

void Scaleform_Render_TreeNode_NodeData_operator_assign();
void Scaleform_Render_TreeNodeArray_operator_assign(void*, void*);

Object* Scaleform_Render_TreeContainer_NodeData_operator_assign(Object* apThis, Arg1* apArg1)
{
	Scaleform_Render_TreeNode_NodeData_operator_assign();
	Scaleform_Render_TreeNodeArray_operator_assign(&apThis->k90, &apArg1->k90);
	return apThis;
}
}   // namespace ns_Scaleform_Render_TreeContainer_NodeData_operator_assign

// @f4 0x1420fa890
namespace ns_Scaleform_Render_TreeRoot_NodeData_operator_assign {
struct Block {
    uint64_t unk00, unk08;
};

struct Record {
    uint64_t unk00, unk08, unk10, unk18;
    uint64_t unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88;
    Block block90;
    uint32_t unka0, unka4, unka8, unkac, unkb0, unkb4, unkb8, unkbc, unkc0, unkc4, unkc8, unkcc;
};

void Scaleform_Render_TreeNode_NodeData_operator_assign(Record* dst, const Record* src);
void Scaleform_Render_TreeNodeArray_operator_assign(Block* dst, const Block* src);

Record* Scaleform_Render_TreeRoot_NodeData_operator_assign(Record* dst, const Record* src)
{
    Scaleform_Render_TreeNode_NodeData_operator_assign(dst, src);
    Scaleform_Render_TreeNodeArray_operator_assign(&dst->block90, &src->block90);
    dst->unka0 = src->unka0;
    dst->unka4 = src->unka4;
    dst->unka8 = src->unka8;
    dst->unkac = src->unkac;
    dst->unkb0 = src->unkb0;
    dst->unkb4 = src->unkb4;
    dst->unkb8 = src->unkb8;
    dst->unkbc = src->unkbc;
    dst->unkc0 = src->unkc0;
    dst->unkc4 = src->unkc4;
    dst->unkc8 = src->unkc8;
    dst->unkcc = src->unkcc;
    return dst;
}
}   // namespace ns_Scaleform_Render_TreeRoot_NodeData_operator_assign

// @f4 0x1420fa960  Scaleform/render/Render_Context.h:166
namespace ns_Scaleform_Render_ContextImpl_RTHandle_operator_assign {
struct Referenced
{
    void Scaleform_RefCountImpl_AddRef() const;
    void Scaleform_RefCountImpl_Release() const;
};
struct Handle
{
    Referenced* object;
    void Scaleform_Render_ContextImpl_RTHandle_operator_assign(const Handle& other);
};
void Handle::Scaleform_Render_ContextImpl_RTHandle_operator_assign(const Handle& other)
{
    if (other.object)
        other.object->Scaleform_RefCountImpl_AddRef();
    if (object)
        object->Scaleform_RefCountImpl_Release();
    object = other.object;
}
}   // namespace ns_Scaleform_Render_ContextImpl_RTHandle_operator_assign

// @f4 0x1420fa9a0
namespace ns_Scaleform_GFx_StateBagImpl_StatePtr_operator_assign {
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

ObjectSlot* Scaleform_GFx_StateBagImpl_StatePtr_operator_assign(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        Scaleform_RefCountImpl_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_RefCountImpl_Release(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_GFx_StateBagImpl_StatePtr_operator_assign

// @f4 0x1420fb1a0
namespace ns_Scaleform_GFx_FocusGroupDescr_default_ctor_closure {
class MemoryHeap
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void* Query(void* self);     // 0x78
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct OwnedPair
{
    void* f20;
    void* f28;
    void Init(void* o) { f20 = o; f28 = 0; }
};

struct Object
{
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    OwnedPair pair;
    void* f30;
    int f38;
    void* f40;
    void* f48;
    int16_t f50;
};

void Scaleform_GFx_FocusGroupDescr_default_ctor_closure(Object* self)
{
    self->f00 = 0;
    void* owner = Scaleform_Memory_pGlobalHeap->Query(self);
    self->f08 = 0;
    self->f10 = 0;
    self->f18 = 0;
    self->pair.Init(owner);
    self->f30 = 0;
    self->f38 = 0;
    self->f40 = 0;
    self->f48 = 0;
    self->f50 = 0;
}
}   // namespace ns_Scaleform_GFx_FocusGroupDescr_default_ctor_closure

// @f4 0x1420fb200
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_scalar_deleting_dtor_TreeContainer_TreeNode {
extern "C" void Scaleform_Render_StateData_destroyBag_NotEmpty(void* self);
extern "C" void Scaleform_Render_ContextImpl_EntryData_dtor(void* self);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Cls {
    uint8_t unk00[0x40];
    void* unk40;
};

extern "C" Cls* Scaleform_Render_ContextImpl_ContextData_ImplMixin_scalar_deleting_dtor_TreeContainer_TreeNode(Cls* self, uint32_t flags)
{
    if (self->unk40 != nullptr) {
        Scaleform_Render_StateData_destroyBag_NotEmpty(&self->unk40);
    }
    Scaleform_Render_ContextImpl_EntryData_dtor(self);
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_scalar_deleting_dtor_TreeContainer_TreeNode

// @f4 0x1420fb250
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_scalar_deleting_dtor_TreeRoot {
// Tagged pointer: the low byte carries the tag, the full qword the pointer.
struct TreeNodeArray { uint64_t value; };

// Object being torn down.  src: listing offsets.
struct Target {
    uint8_t unknown00[0x40];    // 0x000
    void* arrayData;            // 0x040
    uint32_t arrayCapacity;     // 0x048
    uint8_t unknown4C[0x44];    // 0x04C
    TreeNodeArray tagged;           // 0x090
};

struct RefCountBlock {
    long refCount;
};

class MemoryHeap;

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;  // src: Memory::GetGlobalHeap::heap

void Scaleform_Render_StateData_destroyBag_NotEmpty(void* allocator);
void Scaleform_Render_ContextImpl_EntryData_dtor(Target* object);
void FreeDefaultAlignedAllocation(void* p);  // ?FreeDefaultAlignedAllocation@@YAXPEAX@Z

class MemoryHeap {
public:
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual void vf06() = 0;
    virtual void vf07() = 0;
    virtual void vf08() = 0;
    virtual void vf09() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void Free(void* block) = 0;
};

void* Scaleform_Render_ContextImpl_ContextData_ImplMixin_scalar_deleting_dtor_TreeRoot(Target* object, uint32_t flags)
{
    if (reinterpret_cast<const uint8_t&>(object->tagged.value) & 1) {
        RefCountBlock* block = reinterpret_cast<RefCountBlock*>(object->tagged.value & ~static_cast<uint64_t>(1));
        if (_InterlockedDecrement(&block->refCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(block);
        }
    }
    if (object->arrayData) {
        Scaleform_Render_StateData_destroyBag_NotEmpty(&object->arrayData);
    }
    Scaleform_Render_ContextImpl_EntryData_dtor(object);
    if (flags & 1) {
        FreeDefaultAlignedAllocation(object);
    }
    return object;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_scalar_deleting_dtor_TreeRoot

// @f4 0x1420fb2c0
namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_StateBagImpl_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_GFx_LogBase_Scaleform_GFx_StateBagImpl_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Scaleform_GFx_LogBase_Scaleform_GFx_StateBagImpl_scalar_deleting_dtor(UnkObject *object, unsigned char flags)
{
    object->vftable = &Scaleform_GFx_LogBase_Scaleform_GFx_StateBagImpl_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_StateBagImpl_scalar_deleting_dtor

// @f4 0x1420fb2f0
namespace ns_Scaleform_Ptr_Scaleform_GFx_ASIntervalTimerIntf_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Cls {
    void* unk00;
};

extern "C" Cls* Scaleform_Ptr_Scaleform_GFx_ASIntervalTimerIntf_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        Scaleform_RefCountImpl_Release(self->unk00);
    }
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ASIntervalTimerIntf_scalar_deleting_dtor

// @f4 0x1420fb330
namespace ns_Scaleform_Ptr_Scaleform_Render_Font_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Cls {
    void* unk00;
};

extern "C" Cls* Scaleform_Ptr_Scaleform_Render_Font_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        Scaleform_RefCountImpl_Release(self->unk00);
    }
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Font_scalar_deleting_dtor

// @f4 0x1420fb370
namespace ns_Scaleform_RefCountBase_Scaleform_GFx_Movie_327_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountImplCore_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_RefCountBase_Scaleform_GFx_Movie_327_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::Scaleform_RefCountBase_Scaleform_GFx_Movie_327_scalar_deleting_dtor(unsigned int flag)
{
    Scaleform_RefCountImplCore_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_RefCountBase_Scaleform_GFx_Movie_327_scalar_deleting_dtor

// @f4 0x1420fb3b0
namespace ns_Scaleform_RefCountBase_Scaleform_GFx_StateBagImpl_2_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountImplCore_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_RefCountBase_Scaleform_GFx_StateBagImpl_2_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::Scaleform_RefCountBase_Scaleform_GFx_StateBagImpl_2_scalar_deleting_dtor(unsigned int flag)
{
    Scaleform_RefCountImplCore_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_RefCountBase_Scaleform_GFx_StateBagImpl_2_scalar_deleting_dtor

// @f4 0x1420fb3f0
namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_FontManagerStates {
extern "C" void Scaleform_RefCountNTSImplCore_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_RefCountBaseNTS_scalar_deleting_dtor_FontManagerStates(unsigned int flag);
};

void *ObjectStub::Scaleform_RefCountBaseNTS_scalar_deleting_dtor_FontManagerStates(unsigned int flag)
{
    Scaleform_RefCountNTSImplCore_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_FontManagerStates

// @f4 0x1420fb430
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_327 {
extern "C" void Scaleform_RefCountNTSImplCore_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_327(unsigned int flag);
};

void *ObjectStub::Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_327(unsigned int flag)
{
    Scaleform_RefCountNTSImplCore_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_327

// @f4 0x1420fb470
namespace ns_Scaleform_WeakPtr_Scaleform_GFx_InteractiveObject_scalar_deleting_dtor {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct RefCounted {
    uint32_t* refcount;
};

extern "C" RefCounted* Scaleform_WeakPtr_Scaleform_GFx_InteractiveObject_scalar_deleting_dtor(RefCounted* self, uint32_t flags)
{
    uint32_t* rc = self->refcount;
    if (rc != nullptr) {
        if (--*rc == 0) {
            void* mgr = Scaleform_Memory_pGlobalHeap;
            void** vtable = *reinterpret_cast<void***>(mgr);
            reinterpret_cast<void(*)(void*, uint32_t*)>(vtable[0xC])(mgr, rc);
        }
    }
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_WeakPtr_Scaleform_GFx_InteractiveObject_scalar_deleting_dtor

// @f4 0x1420fb4c0
namespace ns_Scaleform_GFx_CharacterHandle_scalar_deleting_dtor {
extern "C" void Scaleform_GFx_CharacterHandle_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct CharacterHandle
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_GFx_CharacterHandle_scalar_deleting_dtor(unsigned int flag);
};

void *CharacterHandle::Scaleform_GFx_CharacterHandle_scalar_deleting_dtor(unsigned int flag)
{
    Scaleform_GFx_CharacterHandle_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_GFx_CharacterHandle_scalar_deleting_dtor

// @f4 0x1420fb500
namespace ns_Scaleform_GFx_MovieImpl_FontDesc_scalar_deleting_dtor {
struct Shape;
void Scaleform_GFx_Resource_Release(Shape* shape);
void operator_delete_BGSAIWorldLocation(void* memory);

struct FontDesc
{
    Shape* pMovieDef;
    Shape* pFont;

    FontDesc* Scaleform_GFx_MovieImpl_FontDesc_scalar_deleting_dtor(uint32_t flags);
};

FontDesc* FontDesc::Scaleform_GFx_MovieImpl_FontDesc_scalar_deleting_dtor(uint32_t flags)
{
    if (pFont)
        Scaleform_GFx_Resource_Release(pFont);
    if (pMovieDef)
        Scaleform_GFx_Resource_Release(pMovieDef);
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_FontDesc_scalar_deleting_dtor

// @f4 0x1420fb550
namespace ns_Scaleform_GFx_FontManagerStates_scalar_deleting_dtor {
void Scaleform_RefCountImpl_Release(Resource* resource);

struct ResourceReference
{
    Resource* resource;

    void Release()
    {
        if (resource)
        {
            Scaleform_RefCountImpl_Release(resource);
        }
    }
};

struct FontManagerStates
{
    void* dispatch;
    uintptr_t referenceState;
    const void* baseDispatch;
    ResourceReference resources[4];
};

struct ScaleformHeap;
struct HeapDispatch
{
    void* inheritedMethods[12];
    void (*free)(ScaleformHeap* heap, void* storage);
};
struct ScaleformHeap
{
    HeapDispatch* dispatch;
};

extern const void* Scaleform_GFx_StateBag_vftable[];
extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(FontManagerStates* bundle);

FontManagerStates* Scaleform_GFx_FontManagerStates_scalar_deleting_dtor(FontManagerStates* bundle, uint32_t flags)
{
    bundle->resources[3].Release();
    bundle->resources[2].Release();
    bundle->resources[1].Release();
    bundle->resources[0].Release();
    bundle->baseDispatch = Scaleform_GFx_StateBag_vftable;
    Scaleform_RefCountNTSImplCore_dtor(bundle);

    if (flags & 1)
    {
        ScaleformHeap* heap = Scaleform_Memory_pGlobalHeap;
        heap->dispatch->free(heap, bundle);
    }
    return bundle;
}
}   // namespace ns_Scaleform_GFx_FontManagerStates_scalar_deleting_dtor

// @f4 0x1420fb5d0
namespace ns_Scaleform_GFx_MovieImpl_IndirectTransPair_scalar_deleting_dtor {
void FreeDefaultAlignedAllocation(void* block);

// A counted object.
struct Counted {
    void Scaleform_RefCountNTSImpl_Release() throw();
};

// A counted pointer.
struct CountedPointer {
    ~CountedPointer() throw()
    {
        if (object) {
            object->Scaleform_RefCountNTSImpl_Release();
        }
    }

    Counted* object;
};

struct SharedBlock;
void Scaleform_Render_ContextImpl_Entry_destroyHelper(SharedBlock* block) throw();

// A block shared by plain count; Scaleform_Render_ContextImpl_Entry_destroyHelper ends it when the last user lets go.
struct SharedBlock {
    void Release() throw()
    {
        if (--useCount == 0) {
            Scaleform_Render_ContextImpl_Entry_destroyHelper(this);
        }
    }

    uint64_t unk00;
    uint64_t useCount;
};

// A pointer to a shared block.
struct SharedBlockPointer {
    ~SharedBlockPointer() throw()
    {
        if (block) {
            block->Release();
        }
    }

    SharedBlock* block;
};

// A shared block with two counted objects, allocated with the default aligned allocator.
struct BlockWithObjects {
    void operator delete(void* block) { FreeDefaultAlignedAllocation(block); }

    SharedBlockPointer block;
    CountedPointer first;
    CountedPointer second;
};

// The function at this address is the one the compiler writes for deleting a BlockWithObjects: it ends the three
// members from the last to the first and frees the object when asked to.  Nothing else in this file uses the
// class, so the template below exists only to have that function emitted; it is not game code.
template <class Tag>
void EmitDelete(BlockWithObjects* object)
{
    delete object;
}

template void EmitDelete<int>(BlockWithObjects*);
}   // namespace ns_Scaleform_GFx_MovieImpl_IndirectTransPair_scalar_deleting_dtor

// @f4 0x1420fb630
namespace ns_Scaleform_GFx_MovieImpl_MDKillListEntry_scalar_deleting_dtor {
extern "C" void Scaleform_GFx_Resource_Release(void* ptr);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct MDKillListEntry {
    uint64_t unk00;
    void* unk08;
};

extern "C" MDKillListEntry* Scaleform_GFx_MovieImpl_MDKillListEntry_scalar_deleting_dtor(MDKillListEntry* self, uint32_t flags)
{
    void* ptr = self->unk08;
    if (ptr != nullptr) {
        Scaleform_GFx_Resource_Release(ptr);
    }
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_MDKillListEntry_scalar_deleting_dtor

// @f4 0x1420fb670
namespace ns_Scaleform_GFx_Movie_scalar_deleting_dtor {
struct Movie;
class MemoryHeap;

struct Movie
{
	char* p0;
	char pad08[0x8];
	char* p10;
	unsigned __int64 u18;
};

class MemoryHeap
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Movie*);
};

extern char Scaleform_GFx_Movie_vftable_RefCountBase[];
extern char Scaleform_GFx_Movie_vftable_StateBag[];
extern char Scaleform_GFx_StateBag_vftable[];
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_RefCountImplCore_dtor(Movie*);

Movie* Scaleform_GFx_Movie_scalar_deleting_dtor(Movie* apThis, unsigned int auiArg1)
{
	apThis->p0 = Scaleform_GFx_Movie_vftable_RefCountBase;
	apThis->p10 = Scaleform_GFx_Movie_vftable_StateBag;
	unsigned __int64 u182 = apThis->u18;
	if (u182)
	{
	Scaleform_RefCountImpl_Release(u182);
	}
	apThis->p10 = Scaleform_GFx_StateBag_vftable;
	Scaleform_RefCountImplCore_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace ns_Scaleform_GFx_Movie_scalar_deleting_dtor

// @f4 0x1420fb6e0
namespace ns_Scaleform_GFx_MovieImpl_scalar_deleting_dtor {
extern "C" void Scaleform_GFx_MovieImpl_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct MovieImpl
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_GFx_MovieImpl_scalar_deleting_dtor(unsigned int flag);
};

void *MovieImpl::Scaleform_GFx_MovieImpl_scalar_deleting_dtor(unsigned int flag)
{
    Scaleform_GFx_MovieImpl_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_scalar_deleting_dtor

// @f4 0x1420fb720
namespace ns_Scaleform_Render_TreeContainer_NodeData_scalar_deleting_dtor {
extern "C" void Scaleform_Render_StateData_destroyBag_NotEmpty(void* bag);
extern "C" void Scaleform_Render_ContextImpl_EntryData_dtor(void* self);
extern "C" void operator_delete_BGSAIWorldLocation(void* self);
extern void* Scaleform_Memory_pGlobalHeap;

struct RefObj { volatile long count; };
struct NodeData
{
    char pad0[0x40];
    void* States_pInterface;
    char pad48[0x48];
    union {
        uint64_t ref;
        struct { uint8_t flag; uint8_t pad[7]; } b;
    } rf;
};

void* Scaleform_Render_TreeContainer_NodeData_scalar_deleting_dtor(NodeData* self, uint32_t flags)
{
    if (self->rf.b.flag & 1)
    {
        RefObj* obj = (RefObj*)(self->rf.ref & ~1ull);
        long r = _InterlockedDecrement(&obj->count);
        if (r == 0)
        {
            void* heap = Scaleform_Memory_pGlobalHeap;
            void** vt = *(void***)heap;
            ((void(*)(void*, void*))vt[12])(heap, obj);
        }
    }
    if (self->States_pInterface)
        Scaleform_Render_StateData_destroyBag_NotEmpty(&self->States_pInterface);
    Scaleform_Render_ContextImpl_EntryData_dtor(self);
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(self);
    return self;
}
}   // namespace ns_Scaleform_Render_TreeContainer_NodeData_scalar_deleting_dtor

// @f4 0x1420fb790
namespace ns_Scaleform_Render_TreeRoot_NodeData_scalar_deleting_dtor {
// Tree node array with two inline nodes, or a heap block when the low bit of the
// first word is set. // src: PDB 1.10.155

struct TreeNodeArray
{
    // Heap block holding the node array and its refcount. // src: PDB 1.10.155
    struct ArrayData
    {
        long RefCount;
        unsigned __int64 Size;
        TreeNode* pNodes[2];
    };

    union
    {
        TreeNode* pNodes[2];
        unsigned __int64 pData[2];
        unsigned char Tag; // low bit: the array lives in a heap block
    };
};

// State bag held by the node data. // src: PDB 1.10.155
struct StateBag
{
    unsigned __int64 ArraySize;
    void* pData;
};


// Node data of a render tree root. // src: PDB 1.10.155
struct NodeData
{
    char pad00[0x40];
    StateBag States;        // 0x40
    char pad50[0x40];
    TreeNodeArray Children; // 0x90
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_Render_StateData_destroyBag_NotEmpty(StateBag* states);
extern "C" void Scaleform_Render_ContextImpl_EntryData_dtor(NodeData* self);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

// Name: Scaleform::Render::TreeRoot::NodeData::`scalar deleting destructor'. // src: PDB 1.10.155
NodeData* Scaleform_Render_TreeRoot_NodeData_scalar_deleting_dtor(NodeData* self, int flags)
{
    if ((self->Children.Tag & 1) != 0)
    {
        TreeNodeArray::ArrayData* pArray =
            (TreeNodeArray::ArrayData*)(self->Children.pData[0] & 0xFFFFFFFFFFFFFFFEuLL);
        if (_InterlockedDecrement(&pArray->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(pArray);
    }

    StateBag* states = &self->States;
    if (states->ArraySize != 0)
        Scaleform_Render_StateData_destroyBag_NotEmpty(states);

    Scaleform_Render_ContextImpl_EntryData_dtor(self);
    if ((flags & 1) != 0)
        operator_delete_BGSAIWorldLocation(self);
    return self;
}
}   // namespace ns_Scaleform_Render_TreeRoot_NodeData_scalar_deleting_dtor

// @f4 0x1420fb800
namespace ns_Scaleform_GFx_MovieImpl_ReturnValueHolder_scalar_deleting_dtor {
// A heap object reached through its function table; slot 12 frees a block.
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

extern HeapInterface* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataCC_dtor(void* member);

// src: reasoned name (frees the owned block, destroys the member at +0x10, then deletes itself when bit 0 is set)
void** DestroyHeapBlockOwner(void** owner, unsigned int flags)
{
    if (owner[0]) {
        Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, owner[0]);
    }
    Scaleform_ArrayDataCC_dtor(owner + 2);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, owner);
    }
    return owner;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ReturnValueHolder_scalar_deleting_dtor

// @f4 0x1420fb860
namespace ns_Scaleform_GFx_StateBagImpl_scalar_deleting_dtor {
extern "C" void Scaleform_GFx_StateBagImpl_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct StateBagImpl
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_GFx_StateBagImpl_scalar_deleting_dtor(unsigned int flag);
};

void *StateBagImpl::Scaleform_GFx_StateBagImpl_scalar_deleting_dtor(unsigned int flag)
{
    Scaleform_GFx_StateBagImpl_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_GFx_StateBagImpl_scalar_deleting_dtor

// @f4 0x1420fb8a0
namespace ns_Scaleform_GFx_StateBagImpl_StatePtr_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct StatePtr {
    void* unk00;
};

extern "C" StatePtr* Scaleform_GFx_StateBagImpl_StatePtr_scalar_deleting_dtor(StatePtr* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        Scaleform_RefCountImpl_Release(self->unk00);
    }
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_StateBagImpl_StatePtr_scalar_deleting_dtor

// @f4 0x1420fb8e0  Scaleform/gfx/GFx_PlayerImpl.h:1187
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt2F84By1(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[3041]) & 0x1;
}

// @f4 0x1420fb990  Scaleform/gfx/GFx_InteractiveObject.h:481
namespace ns_Scaleform_GFx_InteractiveObject_ActsAsButton {
struct InteractiveObject
{
    uint32_t entries[0x1b];
    uint8_t unknown06c;
    uint8_t index;
    bool ActsAsButton();
};

struct AvmDisplayObjBase
{
    virtual void unknown000();
    virtual void* unknown008();
};

struct AvmInteractiveObjBase
{
    virtual void unknown000();
    virtual void ToAvmInteractiveObjBase();
    virtual void ToAvmSpriteBase();
    virtual void ToAvmButttonBase();
    virtual void ToAvmTextFieldBase();
    virtual void ToAvmDispContainerBase();
    virtual void GetAbsolutePath();
    virtual void HasEventHandler();
    virtual void OnEvent();
    virtual void OnEventLoad();
    virtual void OnEventUnload();
    virtual void OnUnloading();
    virtual bool ActsAsButton();
};

bool InteractiveObject::ActsAsButton()
{
    uint8_t index = this->index;
    if (index != 0)
    {
        AvmDisplayObjBase* entry = (AvmDisplayObjBase*)&entries[index];
        AvmInteractiveObjBase* result = (AvmInteractiveObjBase*)entry->unknown008();
        return result->ActsAsButton();
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_ActsAsButton

// @f4 0x1420fb9c0  Scaleform/gfx/GFx_Input.h:299
namespace ns_Scaleform_GFx_InputEventsQueue_AddCharTyped {
// Scaleform_GFx_InputEventsQueue_AddCharTyped: 37 bytes. Builds a small descriptor and forwards it to the
// constructor helper.

extern "C" void Scaleform_GFx_InputEventsQueue_AddKeyEvent(void* self, int a, unsigned char b, int c,
                              unsigned char d, unsigned char e, unsigned char f);

void Scaleform_GFx_InputEventsQueue_AddCharTyped(void* self, unsigned long wcharCode, unsigned char keyboardIndex)
{
    Scaleform_GFx_InputEventsQueue_AddKeyEvent(self, 0, 0, wcharCode, 1, 0x80, keyboardIndex);
}
}   // namespace ns_Scaleform_GFx_InputEventsQueue_AddCharTyped

// @f4 0x1420fb9f0  Scaleform/gfx/GFx_PlayerImpl.cpp:5738
namespace ns_Scaleform_GFx_MovieImpl_AddIndirectTransformPair {
struct ArrayEntry {
    void* object;       // 0x00
    void* owner;        // 0x08
    void* extra;        // 0x10
    uint32_t flags;     // 0x18
    uint32_t pad1C;     // 0x1C
};

struct Array {
    ArrayEntry* data; // 0x00
    uint64_t count;             // 0x08
    uint64_t capacity;          // 0x10
};

extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_IndirectTransPair(Array* arr, Array* arr2, uint64_t newCount);
extern "C" void Scaleform_RefCountNTSImpl_Release(void* obj);
extern "C" void Scaleform_Render_ContextImpl_Entry_destroyHelper(void* obj);

void Scaleform_GFx_MovieImpl_AddIndirectTransformPair(void* self, void* origParent, void* transformParent, void* obj) {
    Array* arr;
    ArrayEntry* entry;

    if (transformParent != NULL) {
        ++*(uint64_t*)((char*)transformParent + 8);
    }
    if (obj != NULL) {
        ++*(uint32_t*)((char*)obj + 8);
    }
    if (origParent != NULL) {
        ++*(uint32_t*)((char*)origParent + 8);
    }

    arr = (Array*)((char*)self + 0x3128);
    Scaleform_ArrayDataBase_ResizeNoConstruct_IndirectTransPair(arr, arr, arr->count + 1);

    entry = &arr->data[arr->count - 1];
    if (entry != NULL) {
        if (transformParent != NULL) {
            ++*(uint64_t*)((char*)transformParent + 8);
        }
        entry->object = transformParent;
        if (obj != NULL) {
            ++*(uint32_t*)((char*)obj + 8);
        }
        entry->owner = obj;
        if (origParent != NULL) {
            ++*(uint32_t*)((char*)origParent + 8);
        }
        entry->extra = origParent;
        entry->flags = 0xFFFFFFFF;
    }

    if (origParent != NULL) {
        Scaleform_RefCountNTSImpl_Release(origParent);
    }
    if (obj != NULL) {
        Scaleform_RefCountNTSImpl_Release(obj);
    }
    if (transformParent != NULL) {
        if (--*(uint64_t*)((char*)transformParent + 8) == 0) {
            Scaleform_Render_ContextImpl_Entry_destroyHelper(transformParent);
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_AddIndirectTransformPair

// @f4 0x1420fbad0  Scaleform/gfx/GFx_PlayerImpl.cpp:3338
namespace ns_Scaleform_GFx_MovieImpl_AddIntervalTimer {
class ASIntervalTimerIntf {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t SetId(uint32_t) = 0;
};
uint64_t Scaleform_RefCountImpl_AddRef(uint64_t);
uint64_t Scaleform_ArrayDataBase_ResizeNoConstruct_ASIntervalTimerIntf(uint64_t, uint64_t, uint64_t);
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

uint32_t Scaleform_GFx_MovieImpl_AddIntervalTimer(uint64_t self, uint64_t timer)
{
    *reinterpret_cast<uint32_t*>(self + 0x2940) = (*reinterpret_cast<const uint32_t*>(self + 0x2940) + 1);
    const uint32_t value271 = *reinterpret_cast<const uint32_t*>(self + 0x2940);
    reinterpret_cast<ASIntervalTimerIntf*>(timer)->SetId(value271);
    Scaleform_RefCountImpl_AddRef(timer);
    const uint64_t value501 = *reinterpret_cast<const uint64_t*>(self + 0x2930);
    Scaleform_ArrayDataBase_ResizeNoConstruct_ASIntervalTimerIntf(self + 0x2928, self + 0x2928, (value501 + 1));
    const uint64_t value791 = *reinterpret_cast<const uint64_t*>(self + 0x2930);
    const uint64_t value861 = *reinterpret_cast<const uint64_t*>(self + 0x2928);
    if (!(value861 + ((value791 - 1) * 8) == 0)) {
        Scaleform_RefCountImpl_AddRef(timer);
        *reinterpret_cast<uint64_t*>(value861 + ((value791 - 1) * 8)) = timer;
    }
    Scaleform_RefCountImpl_Release(timer);
    const uint32_t value1241 = *reinterpret_cast<const uint32_t*>(self + 0x2940);
    return value1241;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_AddIntervalTimer

// @f4 0x1420fbb70  Scaleform/gfx/GFx_Input.h:290
void Scaleform_GFx_InputEventsQueue_AddKeyEvent(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned char, unsigned char, unsigned char);

void Scaleform_GFx_InputEventsQueue_AddKeyDown(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned char auiArg4)
{
	Scaleform_GFx_InputEventsQueue_AddKeyEvent(auiArg0, auiArg1, auiArg2, 0, 1, (unsigned char)auiArg3, (unsigned char)((unsigned char)auiArg4));
}

// @f4 0x1420fbba0  Scaleform/gfx/GFx_Input.h:295
namespace ns_Scaleform_GFx_InputEventsQueue_AddKeyUp {
void Scaleform_GFx_InputEventsQueue_AddKeyEvent(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned char, unsigned char, unsigned char);

void Scaleform_GFx_InputEventsQueue_AddKeyUp(unsigned __int64 auiArg0, unsigned __int64 code, unsigned __int64 ascii, unsigned char specialKeysState, unsigned char keyboardIndex)
{
	Scaleform_GFx_InputEventsQueue_AddKeyEvent(auiArg0, code, ascii, 0, 0, (unsigned char)specialKeysState, (unsigned char)((unsigned char)keyboardIndex));
}
}   // namespace ns_Scaleform_GFx_InputEventsQueue_AddKeyUp

// @f4 0x1420fbbd0  Scaleform/gfx/GFx_PlayerImpl.cpp:773
namespace ns_Scaleform_GFx_MovieImpl_AddLoadQueueEntry {
struct LoadQueueEntry {
    char pad00[8];
    LoadQueueEntry* pNext;   // 0x08
    char pad10[0x10];
    uint32_t EntryTime;            // 0x20
};

struct MovieImpl {
    char pad00[0x20];
    LoadQueueEntry* head;   // 0x20
    uint32_t counter;       // 0x28
    void Scaleform_GFx_MovieImpl_AddLoadQueueEntry(LoadQueueEntry* node);
};

void MovieImpl::Scaleform_GFx_MovieImpl_AddLoadQueueEntry(LoadQueueEntry* pentry)
{
    ++counter;
    pentry->EntryTime = counter;
    LoadQueueEntry* cur = head;
    if (!cur) {
        head = pentry;
        return;
    }
    while (cur->pNext)
        cur = cur->pNext;
    cur->pNext = pentry;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_AddLoadQueueEntry

// @f4 0x1420fbc10  Scaleform/gfx/GFx_PlayerImpl.cpp:792
namespace ns_Scaleform_GFx_MovieImpl_AddLoadQueueEntryMT {
// List node: next@+8, prev@+0x10, payload ptr@+0x20.
struct LoadQueueEntryMT {
    uint64_t unk00;
    void* pNext;              // next
    void* pPrev;              // prev
    char pad1[8];           // Q4 debt
    void* pQueueEntry;              // payload
};

// Payload target: dword at +0x20.
struct Dst90 {
    char pad1[0x20];        // Q4 debt
    int f20;
};

// Stand-in (Q5 flagged until include/ has the class).
class MovieImpl {
public:
    char pad1[0x28];        // Q4 debt
    volatile int f28;       // +0x28 counter (volatile: inc + separate reload)

    void Scaleform_GFx_MovieImpl_AddLoadQueueEntryMT(LoadQueueEntryMT* p2);
};

void MovieImpl::Scaleform_GFx_MovieImpl_AddLoadQueueEntryMT(LoadQueueEntryMT* pentryMT)
{
    f28++;
    ((Dst90*)pentryMT->pQueueEntry)->f20 = f28;
    LoadQueueEntryMT* cur = *(LoadQueueEntryMT**)((char*)this + 0x2f90);
    if (!cur) {
        *(LoadQueueEntryMT**)((char*)this + 0x2f90) = pentryMT;
        return;
    }
    while (cur->pNext) {
        cur = (LoadQueueEntryMT*)cur->pNext;
    }
    cur->pNext = pentryMT;
    pentryMT->pPrev = cur;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_AddLoadQueueEntryMT

// @f4 0x1420fbc60  Scaleform/gfx/GFx_Input.h:277
namespace ns_Scaleform_GFx_InputEventsQueue_AddMousePress {
void Scaleform_GFx_InputEventsQueue_AddMouseButtonEvent(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

void Scaleform_GFx_InputEventsQueue_AddMousePress(unsigned __int64 auiArg0, unsigned __int64 mouseIndex, unsigned __int64 pos, unsigned __int64 buttonsSt)
{
	Scaleform_GFx_InputEventsQueue_AddMouseButtonEvent(auiArg0, mouseIndex, pos, buttonsSt, 0);
}
}   // namespace ns_Scaleform_GFx_InputEventsQueue_AddMousePress

// @f4 0x1420fbc80  Scaleform/gfx/GFx_Input.h:281
namespace ns_Scaleform_GFx_InputEventsQueue_AddMouseRelease {
void Scaleform_GFx_InputEventsQueue_AddMouseButtonEvent(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

void Scaleform_GFx_InputEventsQueue_AddMouseRelease(unsigned __int64 auiArg0, unsigned __int64 mouseIndex, unsigned __int64 pos, unsigned __int64 buttonsSt)
{
	Scaleform_GFx_InputEventsQueue_AddMouseButtonEvent(auiArg0, mouseIndex, pos, buttonsSt, 0x80);
}
}   // namespace ns_Scaleform_GFx_InputEventsQueue_AddMouseRelease

// @f4 0x1420fbd90  Scaleform/gfx/GFx_PlayerImpl.cpp:3744
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01(__int64);
};
struct VObject2 {
    virtual void Unk_00(int);
};

__int64 Scaleform_HashSetBase_findIndexCore_MovieImpl(__int64, __int64, __int64);
void Scaleform_Hash_Set_MovieImpl(__int64, __int64, __int64);

void Scaleform_GFx_MovieImpl_AddStickyVariableNode(__int64 obj, __int64 obj2, __int64 obj3)
{
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value;
    __int64 ptr4;
    __int64 ptr5;
    __int64 value2;
    __int64 ptr6;
    ptr = obj + 10488;
    ptr2 = obj3;
    ptr3 = *(__int64*)ptr;
    if (ptr3 != 0) {
        value = Scaleform_HashSetBase_findIndexCore_MovieImpl(ptr, obj2, (unsigned int)*(int*)((char*)*(__int64*)obj2 + 0x1c) & *(__int64*)(ptr3 + 8));
        if (value >= 0) {
            ptr4 = ptr3 + ((value + (value << 1) + 3) << 3);
            if (ptr4 != 0) {
                ptr5 = *(__int64*)(ptr4 + 8);
                if (ptr5 != 0) {
                    value2 = *(__int64*)(ptr2 + 8);
                    ptr6 = ptr5;
                    again:
                    if (*(__int64*)(ptr6 + 8) != value2) {
                        ptr6 = *(__int64*)(ptr6 + 0x10);
                        if (ptr6 != 0) goto again;
                        *(__int64*)(ptr2 + 0x10) = *(__int64*)(ptr5 + 0x10);
                        *(__int64*)(ptr5 + 0x10) = obj3;
                        return;
                    }
                    ((VObject*)ptr6)->Unk_01(ptr2);
                    if (obj3 == 0) return;
                    ((VObject2*)obj3)->Unk_00(1);
                    return;
                }
            }
        }
    }
    Scaleform_Hash_Set_MovieImpl(ptr, obj2, (__int64)&obj3);
    return;
}

// @f4 0x1420fd890  Scaleform/kernel/sf_allocator.h:242
namespace ns_Scaleform_AllocatorBaseGH_327_Alloc {
class MemoryHeap {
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
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_AllocatorBaseGH_327_Alloc(uint64_t arg1, uint64_t size, uint64_t arg3, uint64_t arg4)
{
    uint32_t outputValue1;
    const uint64_t value1 = Scaleform_Memory_pGlobalHeap;
    outputValue1 = 0x147;
    const uint64_t callResult1 = reinterpret_cast<MemoryHeap*>(value1)->Invoke(size, reinterpret_cast<uintptr_t>(&outputValue1), arg4);
    return callResult1;
}
}   // namespace ns_Scaleform_AllocatorBaseGH_327_Alloc

// @f4 0x1420fe410  Scaleform/gfx/GFx_PlayerImpl.cpp:2790
struct Sub {
    uint8_t unk00[0x18];
    void* ptr18;
};

extern "C" void Scaleform_GFx_MovieImpl_ChangeMouseCursorType(Sub* self, uint32_t index, uint32_t value)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    uint8_t* elem = base + (static_cast<uint64_t>(index) * 5) * 16;
    if (*reinterpret_cast<uint32_t*>(elem + 0x2214) != value) {
        void* p = *reinterpret_cast<void**>(base + 0x18);
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*)>(vt[3])(p);
    }
    uint32_t cur = *reinterpret_cast<uint32_t*>(elem + 0x2210);
    if (cur == 0xFFFFFFFFU) {
        cur = value;
    }
    *reinterpret_cast<uint32_t*>(elem + 0x2214) = cur;
}

// @f4 0x1420fe4b0  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_Font {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_Font(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_Font(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_Font(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_Font(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_Font

// @f4 0x1420fe500  Scaleform/gfx/GFx_PlayerImpl.cpp:2779
namespace ns_Scaleform_GFx_MovieImpl_CheckMouseCursorType {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::CheckMouseCursorType
// src: PC_PDB_2019 0x1420fe500
namespace Scaleform {
namespace GFx {

template<class T> class Ptr
{
public:
    T* pObject;
    T* operator->() const { return pObject; }
};

class InteractiveObject
{
public:
    virtual ~InteractiveObject() {}
    virtual void V1() {}
    virtual void V2() {}
    virtual void V3() {}
    virtual void V4() {}
    virtual void V5() {}
    virtual void V6() {}
    virtual void V7() {}
    virtual void V8() {}
    virtual void V9() {}
    virtual void V10() {}
    virtual void V11() {}
    virtual void V12() {}
    virtual void V13() {}
    virtual void V14() {}
    virtual void V15() {}
    virtual void V16() {}
    virtual void V17() {}
    virtual void V18() {}
    virtual void V19() {}
    virtual void V20() {}
    virtual void V21() {}
    virtual void V22() {}
    virtual void V23() {}
    virtual void V24() {}
    virtual void V25() {}
    virtual void V26() {}
    virtual void V27() {}
    virtual void V28() {}
    virtual void V29() {}
    virtual void V30() {}
    virtual void V31() {}
    virtual void V32() {}
    virtual void V33() {}
    virtual void V34() {}
    virtual void V35() {}
    virtual void V36() {}
    virtual void V37() {}
    virtual void V38() {}
    virtual void V39() {}
    virtual void V40() {}
    virtual void V41() {}
    virtual void V42() {}
    virtual void V43() {}
    virtual void V44() {}
    virtual void V45() {}
    virtual void V46() {}
    virtual void V47() {}
    virtual void V48() {}
    virtual void V49() {}
    virtual void V50() {}
    virtual void V51() {}
    virtual void V52() {}
    virtual void V53() {}
    virtual void V54() {}
    virtual void V55() {}
    virtual void V56() {}
    virtual void V57() {}
    virtual void V58() {}
    virtual void V59() {}
    virtual void V60() {}
    virtual void V61() {}
    virtual void V62() {}
    virtual void V63() {}
    virtual void V64() {}
    virtual void V65() {}
    virtual void V66() {}
    virtual void V67() {}
    virtual void V68() {}
    virtual void V69() {}
    virtual void V70() {}
    virtual void V71() {}
    virtual void V72() {}
    virtual void V73() {}
    virtual void V74() {}
    virtual void V75() {}
    virtual void V76() {}
    virtual void V77() {}
    virtual void V78() {}
    virtual void V79() {}
    virtual void V80() {}
    virtual void V81() {}
    virtual void V82() {}
    virtual void V83() {}
    virtual void V84() {}
    virtual void V85() {}
    virtual void V86() {}
    virtual void V87() {}
    virtual void V88() {}
    virtual void V89() {}
    virtual void V90() {}
    virtual void V91() {}
    virtual void V92() {}
    virtual void V93() {}
    virtual void V94() {}
    virtual void V95() {}
    virtual void V96() {}
    virtual void V97() {}
    virtual void V98() {}
    virtual void V99() {}
    virtual void V100() {}
    virtual void V101() {}
    virtual void V102() {}
    virtual void V103() {}
    virtual void V104() {}
    virtual void V105() {}
    virtual void V106() {}
    virtual void V107() {}
    virtual void V108() {}
    virtual void V109() {}
    virtual void V110() {}
    virtual void V111() {}
    virtual void V112() {}
    virtual void V113() {}
    virtual void V114() {}
    virtual void V115() {}
    virtual unsigned GetCursorType() const = 0;
};

class ASMovieRootBase
{
public:
    virtual ~ASMovieRootBase() {}
    virtual void SetMovie() {}
    virtual void AdvanceFrame() {}
    virtual void ChangeMouseCursorType(unsigned mouseIdx, unsigned newCursorType) = 0;
};

class MouseState
{
public:
    bool IsTopmostEntityChanged() const;

    unsigned GetCursorType() const { return CursorType; }
    void SetCursorType(unsigned curs)
    {
        CursorType = (mPresetCursorType == ~0u) ? curs : mPresetCursorType;
    }

private:
    char        TopmostEntity[24];
    char        MouseButtonDownEntities[24];
    unsigned    CurButtonsState;
    unsigned    PrevButtonsState;
    float       LastPosition[2];
    unsigned    mPresetCursorType;
    unsigned    CursorType;
    int         WheelDelta;
    unsigned    Bits;
};

class MovieImpl
{
public:
    virtual ~MovieImpl() {}
    void CheckMouseCursorType(unsigned mouseIdx, InteractiveObject* ptopMouseCharacter);
    void ChangeMouseCursorType(unsigned mouseIdx, unsigned newCursorType);

private:
    char                        pad0[16];
    ASMovieRootBase*            pASMovieRoot;
    char                        pad1[8656 - 24 - 8];
    MouseState                  mMouseState[1];
};

void MovieImpl::ChangeMouseCursorType(unsigned mouseIdx, unsigned newCursorType)
{
    unsigned prevCursor = mMouseState[mouseIdx].GetCursorType();
    if (prevCursor != newCursorType)
        pASMovieRoot->ChangeMouseCursorType(mouseIdx, newCursorType);
    mMouseState[mouseIdx].SetCursorType(newCursorType);
}

void MovieImpl::CheckMouseCursorType(unsigned mouseIdx, InteractiveObject* ptopMouseCharacter)
{
    if (mMouseState[mouseIdx].IsTopmostEntityChanged())
    {
        unsigned newCursorType = 0;
        if (ptopMouseCharacter)
            newCursorType = ptopMouseCharacter->GetCursorType();
        ChangeMouseCursorType(mouseIdx, newCursorType);
    }
}

}
}
}   // namespace ns_Scaleform_GFx_MovieImpl_CheckMouseCursorType

// @f4 0x1420fe610  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_StateBagImpl {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct RefCountVImpl;

extern "C" void Scaleform_RefCountImpl_Release(RefCountVImpl* p);

namespace GFx
{
namespace StateBagImpl
{
struct StatePtr
{
    ~StatePtr()
    {
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
    }

    RefCountVImpl* pObject;
};

struct StatePtrHashOp;
}
}

template <class T, int Stat>
struct AllocatorGH
{
    static void Free(void* address)
    {
        if (address)
            Scaleform_Memory_pGlobalHeap->Free(address);
    }
};

template <class Node, class Hash>
class HashsetCachedEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef GFx::StateBagImpl::StatePtr StatePtr;
typedef GFx::StateBagImpl::StatePtrHashOp StatePtrHashOp;

// src: PC_PDB_2019 0x1420fe610
template <>
void HashSetBase<StatePtr, StatePtrHashOp, StatePtrHashOp,
                 AllocatorGH<StatePtr, 2>, HashsetCachedEntry<StatePtr, StatePtrHashOp> >::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorGH<StatePtr, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_Clear_StateBagImpl

// @f4 0x1420fe6a0  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_Font {
// src: PC_PDB_2019 0x1420fe6a0
// Scaleform HashSetBase<Ptr<Render::Font>>::Clear: drops the fonts of all used entries, marks them empty, frees the
// table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace Render
{
class Font
{
public:
    void Scaleform_RefCountImpl_Release();   // drops a reference (not bound to its name)
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Scaleform_RefCountImpl_Release();
    }

    C* pObject;
};

template <class C>
class FixedSizeHash
{
};

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorGH
{
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    void Clear();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef Ptr<Render::Font> SetC;
typedef FixedSizeHash<SetC> SetHashF;
typedef SetHashF SetAltHashF;
typedef AllocatorGH<SetC, 2> SetAllocator;
typedef HashsetCachedEntry<SetC, SetHashF> SetEntry;

template <>
void HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::Clear()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            SetEntry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        SetAllocator::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_Clear_Font

// @f4 0x1420fe730  Scaleform/kernel/sf_hash.h:166
extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
}

void Scaleform_HashsetCachedEntry_Clear_StateBagImpl(void* param) {
    void* sub_ptr = *(void**)((uint8_t*)param + 0x10);
    if (sub_ptr != nullptr) {
        Scaleform_RefCountImpl_Release(sub_ptr);
    }
    *(uint64_t*)param = 0xFFFFFFFFFFFFFFFE;
}

// @f4 0x1420fe760  Scaleform/kernel/sf_hash.h:166
extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
}

void Scaleform_HashsetCachedEntry_Clear_Font(void* param) {
    void* sub_ptr = *(void**)((uint8_t*)param + 0x10);
    if (sub_ptr != nullptr) {
        Scaleform_RefCountImpl_Release(sub_ptr);
    }
    *(uint64_t*)param = 0xFFFFFFFFFFFFFFFE;
}

// @f4 0x1420fe7b0  Scaleform/kernel/SF_RefCount.h:521
extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
}

void Scaleform_Ptr_Scaleform_Render_ContextImpl_RTHandle_HandleData_Clear(void** param) {
    void* sub_ptr = *param;
    if (sub_ptr != nullptr) {
        Scaleform_RefCountImpl_Release(sub_ptr);
    }
    *param = nullptr;
}

// @f4 0x1420fe7e0  Scaleform/kernel/SF_RefCount.h:521
namespace ns_Scaleform_Ptr_Scaleform_GFx_CharacterHandle_Clear {

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// A shared block whose reference count is its first field.
struct CharacterHandle {
    void Scaleform_GFx_CharacterHandle_dtor();

    void Release()
    {
        refCount--;
        if (refCount <= 0) {
            Scaleform_GFx_CharacterHandle_dtor();
            Scaleform_Memory_pGlobalHeap->Free(this);
        }
    }

    int32_t refCount;
};

struct SharedBlockHolder {
    void Scaleform_Ptr_Scaleform_GFx_CharacterHandle_Clear();

    CharacterHandle* block;
};

// Lets go of the block: the last reference destroys it and returns its memory to the global heap.
void SharedBlockHolder::Scaleform_Ptr_Scaleform_GFx_CharacterHandle_Clear()
{
    if (block) {
        block->Release();
    }
    block = 0;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_CharacterHandle_Clear

// @f4 0x1420fe840  Scaleform/gfx/GFx_PlayerImpl.h:566
namespace ns_Scaleform_GFx_MovieImpl_IndirectTransPair_Clear {
// src: PC_PDB_2019 0x1420fe840

void Scaleform_RefCountNTSImpl_Release(void *obj);
void Scaleform_Render_ContextImpl_Entry_destroyHelper(void *obj);

namespace Scaleform {
namespace GFx {
namespace MovieImpl {

struct NodeRefHeader {
    void *vtbl;
    long long refs;
};

static inline void ReleaseNodeSlot(void *&slot) {
    NodeRefHeader *node = static_cast<NodeRefHeader *>(slot);
    if (node != nullptr && --node->refs == 0)
        Scaleform_Render_ContextImpl_Entry_destroyHelper(node);
    slot = nullptr;
}

static inline void ReleaseRefSlot(void *&slot) {
    if (slot != nullptr)
        Scaleform_RefCountNTSImpl_Release(slot);
    slot = nullptr;
}

struct IndirectTransPair {
    void *TransformParent;
    void *Obj;
    void *OriginalParent;
    int OrigParentDepth;

    void Clear();
};

void IndirectTransPair::Clear() {
    ReleaseNodeSlot(TransformParent);
    ReleaseRefSlot(Obj);
    ReleaseRefSlot(OriginalParent);
    OrigParentDepth = 0;
}

}  // namespace MovieImpl
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_MovieImpl_IndirectTransPair_Clear

// @f4 0x1420fe8a0  Scaleform/render/Render_Context.h:170
extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
}

void Scaleform_Render_ContextImpl_RTHandle_Clear(void** param) {
    void* sub_ptr = *param;
    if (sub_ptr != nullptr) {
        Scaleform_RefCountImpl_Release(sub_ptr);
    }
    *param = nullptr;
}

// @f4 0x1420fe930  Scaleform/gfx/GFx_PlayerImpl.cpp:5761
namespace ns_Scaleform_GFx_MovieImpl_ClearIndirectTransformPairs {
namespace Scaleform {

class RefCountNTSImpl
{
public:
    void Release() const throw();
    int RefCount;
};

namespace Render { namespace ContextImpl {
class Entry
{
public:
    void Release() { if (--RefCount == 0) destroyHelper(); }
protected:
    void destroyHelper() throw();
private:
    uint64_t pad;
    uint64_t RefCount;
};
}}

template<class T, int N> struct AllocatorLH {};
struct ArrayDefaultPolicy {};

template<class T, class A, class P>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* heap, uint64_t newSize) throw();
    T* Data;
    uint64_t Size;
    uint64_t Policy;
};

template<class T>
struct Ptr
{
    T* p;
    void Reset() { if (p) p->Release(); p = 0; }
};

namespace GFx {

class MovieImpl
{
public:
    struct IndirectTransPair
    {
        Ptr<Render::ContextImpl::Entry> pEntry;     // 0x00
        Ptr<RefCountNTSImpl> pB;                    // 0x08
        Ptr<RefCountNTSImpl> pC;                    // 0x10
        uint32_t flags;                             // 0x18
    };

    void ClearIndirectTransformPairs();

    char pad00[0x3128];
    ArrayDataBase<IndirectTransPair, AllocatorLH<IndirectTransPair, 2>, ArrayDefaultPolicy> IndirectTransformPairs;   // 0x3128
};

// src: PC_PDB_2019 0x1420fe930
void MovieImpl::ClearIndirectTransformPairs()
{
    uint64_t count = IndirectTransformPairs.Size;
    for (uint64_t i = 0; i < count; ++i)
    {
        IndirectTransPair& pair = IndirectTransformPairs.Data[i];
        pair.pEntry.Reset();
        pair.pB.Reset();
        pair.pC.Reset();
        pair.flags = 0;
    }
    IndirectTransformPairs.ResizeNoConstruct(&IndirectTransformPairs, 0);
}

}
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ClearIndirectTransformPairs

// @f4 0x1420fe9e0  Scaleform/gfx/GFx_PlayerImpl.cpp:3345
namespace ns_Scaleform_GFx_MovieImpl_ClearIntervalTimer {
// An entry in the array.
struct Object
{
    void** vtable;            // 0x00
};

// The owner of the array.
struct MovieImpl
{
    unsigned char pad2928[0x2928];
    Object** array;           // 0x2928
    size_t count;             // 0x2930
};

// Finds the entry with the given id and activates it.
extern "C" void Scaleform_GFx_MovieImpl_ClearIntervalTimer(MovieImpl* self, int32_t timerId)
{
    size_t count = self->count;
    for (size_t i = 0; i < count; ++i)
    {
        if (self->array[i] != 0 &&
            ((int (*)(Object*))self->array[i]->vtable[8])(self->array[i]) == timerId)
        {
            ((void (*)(Object*))self->array[i]->vtable[4])(self->array[i]);
            break;
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ClearIntervalTimer

// @f4 0x1420fea70  Scaleform/gfx/GFx_PlayerImpl.cpp:723
namespace ns_Scaleform_GFx_MovieImpl_ClearPlayList {
// Node of the object's singly linked list. The first 0x90 bytes are unknown;
// this function clears the next pointer and the three qwords after it.
struct InteractiveObject {
    uint8_t unk00[0x90];
    InteractiveObject* next;
    void* unk98;
    void* unkA0;
    void* unkA8;
};

// The object owning the list. The 0x2f68 bytes before the head pointer are
// unknown and untouched by this function.
struct MovieImpl {
    uint8_t unk00[0x2f68];
    InteractiveObject* head;   // +0x2f68
    InteractiveObject* tail;   // +0x2f70
    void ClearPlayList();
};

void MovieImpl::ClearPlayList() {
    InteractiveObject* node = head;
    while (node) {
        InteractiveObject* next = node->next;
        node->unkA8 = 0;
        node->unkA0 = 0;
        node->unk98 = 0;
        node->next = 0;
        node = next;
    }
    tail = 0;
    head = 0;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ClearPlayList

// @f4 0x1420feac0  Scaleform/gfx/GFx_PlayerImpl.cpp:3785
namespace ns_Scaleform_GFx_MovieImpl_ClearStickyVariables {
struct StickyVarNode
{
    virtual void Destroy(uint32_t flags);
    uint64_t Name;
    StickyVarNode* pNext;
};

struct SharedData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(SharedData* data);

struct Entry
{
    int64_t key;
    SharedData* data;
    StickyVarNode* head;
};

struct Table
{
    uint64_t unk00;
    int64_t lastIndex;

    Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
};

struct MemoryHeap
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Free(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct MapIterator;

struct Map
{
    Table* table;

    MapIterator Begin();

    void Clear()
    {
        if (table != 0)
        {
            uint64_t last = table->lastIndex;
            for (uint64_t i = 0; i <= last; ++i)
            {
                Table* t = table;
                if (t->Entries()[i].key != -2)
                {
                    SharedData* data = t->Entries()[i].data;
                    if (--data->refCount == 0)
                        Scaleform_GFx_ASStringNode_ReleaseNode(data);
                    t->Entries()[i].key = -2;
                }
            }
            Scaleform_Memory_pGlobalHeap->Free(table);
            table = 0;
        }
    }
};

struct MapIterator
{
    Map* map;
    int64_t index;

    MapIterator(Map* owner, int64_t start) : map(owner), index(start) {}

    bool Valid() const
    {
        return map != 0 && map->table != 0 && index <= map->table->lastIndex;
    }

    Entry& Get() const { return map->table->Entries()[index]; }

    void Next()
    {
        Table* t = map->table;
        uint64_t last = t->lastIndex;
        uint64_t i = index;
        if ((int64_t)i <= (int64_t)last)
        {
            ++i;
            while (i <= last && t->Entries()[i].key == -2)
                ++i;
        }
        index = i;
    }
};

inline MapIterator Map::Begin()
{
    if (table == 0)
        return MapIterator(0, 0);
    uint64_t i = 0;
    while (i <= (uint64_t)table->lastIndex && table->Entries()[i].key == -2)
        ++i;
    return MapIterator(this, i);
}

struct MovieImpl
{
    uint64_t unk0000;
    uint64_t unk0008;
    uint64_t unk0010;
    uint64_t unk0018;
    uint64_t unk0020;
    uint64_t unk0028;
    uint64_t unk0030;
    uint64_t unk0038;
    uint64_t unk0040;
    uint64_t unk0048;
    uint64_t unk0050;
    uint64_t unk0058;
    uint64_t unk0060;
    uint64_t unk0068;
    uint64_t unk0070;
    uint64_t unk0078;
    uint64_t unk0080;
    uint64_t unk0088;
    uint64_t unk0090;
    uint64_t unk0098;
    uint64_t unk00A0;
    uint64_t unk00A8;
    uint64_t unk00B0;
    uint64_t unk00B8;
    uint64_t unk00C0;
    uint64_t unk00C8;
    uint64_t unk00D0;
    uint64_t unk00D8;
    uint64_t unk00E0;
    uint64_t unk00E8;
    uint64_t unk00F0;
    uint64_t unk00F8;
    uint64_t unk0100;
    uint64_t unk0108;
    uint64_t unk0110;
    uint64_t unk0118;
    uint64_t unk0120;
    uint64_t unk0128;
    uint64_t unk0130;
    uint64_t unk0138;
    uint64_t unk0140;
    uint64_t unk0148;
    uint64_t unk0150;
    uint64_t unk0158;
    uint64_t unk0160;
    uint64_t unk0168;
    uint64_t unk0170;
    uint64_t unk0178;
    uint64_t unk0180;
    uint64_t unk0188;
    uint64_t unk0190;
    uint64_t unk0198;
    uint64_t unk01A0;
    uint64_t unk01A8;
    uint64_t unk01B0;
    uint64_t unk01B8;
    uint64_t unk01C0;
    uint64_t unk01C8;
    uint64_t unk01D0;
    uint64_t unk01D8;
    uint64_t unk01E0;
    uint64_t unk01E8;
    uint64_t unk01F0;
    uint64_t unk01F8;
    uint64_t unk0200;
    uint64_t unk0208;
    uint64_t unk0210;
    uint64_t unk0218;
    uint64_t unk0220;
    uint64_t unk0228;
    uint64_t unk0230;
    uint64_t unk0238;
    uint64_t unk0240;
    uint64_t unk0248;
    uint64_t unk0250;
    uint64_t unk0258;
    uint64_t unk0260;
    uint64_t unk0268;
    uint64_t unk0270;
    uint64_t unk0278;
    uint64_t unk0280;
    uint64_t unk0288;
    uint64_t unk0290;
    uint64_t unk0298;
    uint64_t unk02A0;
    uint64_t unk02A8;
    uint64_t unk02B0;
    uint64_t unk02B8;
    uint64_t unk02C0;
    uint64_t unk02C8;
    uint64_t unk02D0;
    uint64_t unk02D8;
    uint64_t unk02E0;
    uint64_t unk02E8;
    uint64_t unk02F0;
    uint64_t unk02F8;
    uint64_t unk0300;
    uint64_t unk0308;
    uint64_t unk0310;
    uint64_t unk0318;
    uint64_t unk0320;
    uint64_t unk0328;
    uint64_t unk0330;
    uint64_t unk0338;
    uint64_t unk0340;
    uint64_t unk0348;
    uint64_t unk0350;
    uint64_t unk0358;
    uint64_t unk0360;
    uint64_t unk0368;
    uint64_t unk0370;
    uint64_t unk0378;
    uint64_t unk0380;
    uint64_t unk0388;
    uint64_t unk0390;
    uint64_t unk0398;
    uint64_t unk03A0;
    uint64_t unk03A8;
    uint64_t unk03B0;
    uint64_t unk03B8;
    uint64_t unk03C0;
    uint64_t unk03C8;
    uint64_t unk03D0;
    uint64_t unk03D8;
    uint64_t unk03E0;
    uint64_t unk03E8;
    uint64_t unk03F0;
    uint64_t unk03F8;
    uint64_t unk0400;
    uint64_t unk0408;
    uint64_t unk0410;
    uint64_t unk0418;
    uint64_t unk0420;
    uint64_t unk0428;
    uint64_t unk0430;
    uint64_t unk0438;
    uint64_t unk0440;
    uint64_t unk0448;
    uint64_t unk0450;
    uint64_t unk0458;
    uint64_t unk0460;
    uint64_t unk0468;
    uint64_t unk0470;
    uint64_t unk0478;
    uint64_t unk0480;
    uint64_t unk0488;
    uint64_t unk0490;
    uint64_t unk0498;
    uint64_t unk04A0;
    uint64_t unk04A8;
    uint64_t unk04B0;
    uint64_t unk04B8;
    uint64_t unk04C0;
    uint64_t unk04C8;
    uint64_t unk04D0;
    uint64_t unk04D8;
    uint64_t unk04E0;
    uint64_t unk04E8;
    uint64_t unk04F0;
    uint64_t unk04F8;
    uint64_t unk0500;
    uint64_t unk0508;
    uint64_t unk0510;
    uint64_t unk0518;
    uint64_t unk0520;
    uint64_t unk0528;
    uint64_t unk0530;
    uint64_t unk0538;
    uint64_t unk0540;
    uint64_t unk0548;
    uint64_t unk0550;
    uint64_t unk0558;
    uint64_t unk0560;
    uint64_t unk0568;
    uint64_t unk0570;
    uint64_t unk0578;
    uint64_t unk0580;
    uint64_t unk0588;
    uint64_t unk0590;
    uint64_t unk0598;
    uint64_t unk05A0;
    uint64_t unk05A8;
    uint64_t unk05B0;
    uint64_t unk05B8;
    uint64_t unk05C0;
    uint64_t unk05C8;
    uint64_t unk05D0;
    uint64_t unk05D8;
    uint64_t unk05E0;
    uint64_t unk05E8;
    uint64_t unk05F0;
    uint64_t unk05F8;
    uint64_t unk0600;
    uint64_t unk0608;
    uint64_t unk0610;
    uint64_t unk0618;
    uint64_t unk0620;
    uint64_t unk0628;
    uint64_t unk0630;
    uint64_t unk0638;
    uint64_t unk0640;
    uint64_t unk0648;
    uint64_t unk0650;
    uint64_t unk0658;
    uint64_t unk0660;
    uint64_t unk0668;
    uint64_t unk0670;
    uint64_t unk0678;
    uint64_t unk0680;
    uint64_t unk0688;
    uint64_t unk0690;
    uint64_t unk0698;
    uint64_t unk06A0;
    uint64_t unk06A8;
    uint64_t unk06B0;
    uint64_t unk06B8;
    uint64_t unk06C0;
    uint64_t unk06C8;
    uint64_t unk06D0;
    uint64_t unk06D8;
    uint64_t unk06E0;
    uint64_t unk06E8;
    uint64_t unk06F0;
    uint64_t unk06F8;
    uint64_t unk0700;
    uint64_t unk0708;
    uint64_t unk0710;
    uint64_t unk0718;
    uint64_t unk0720;
    uint64_t unk0728;
    uint64_t unk0730;
    uint64_t unk0738;
    uint64_t unk0740;
    uint64_t unk0748;
    uint64_t unk0750;
    uint64_t unk0758;
    uint64_t unk0760;
    uint64_t unk0768;
    uint64_t unk0770;
    uint64_t unk0778;
    uint64_t unk0780;
    uint64_t unk0788;
    uint64_t unk0790;
    uint64_t unk0798;
    uint64_t unk07A0;
    uint64_t unk07A8;
    uint64_t unk07B0;
    uint64_t unk07B8;
    uint64_t unk07C0;
    uint64_t unk07C8;
    uint64_t unk07D0;
    uint64_t unk07D8;
    uint64_t unk07E0;
    uint64_t unk07E8;
    uint64_t unk07F0;
    uint64_t unk07F8;
    uint64_t unk0800;
    uint64_t unk0808;
    uint64_t unk0810;
    uint64_t unk0818;
    uint64_t unk0820;
    uint64_t unk0828;
    uint64_t unk0830;
    uint64_t unk0838;
    uint64_t unk0840;
    uint64_t unk0848;
    uint64_t unk0850;
    uint64_t unk0858;
    uint64_t unk0860;
    uint64_t unk0868;
    uint64_t unk0870;
    uint64_t unk0878;
    uint64_t unk0880;
    uint64_t unk0888;
    uint64_t unk0890;
    uint64_t unk0898;
    uint64_t unk08A0;
    uint64_t unk08A8;
    uint64_t unk08B0;
    uint64_t unk08B8;
    uint64_t unk08C0;
    uint64_t unk08C8;
    uint64_t unk08D0;
    uint64_t unk08D8;
    uint64_t unk08E0;
    uint64_t unk08E8;
    uint64_t unk08F0;
    uint64_t unk08F8;
    uint64_t unk0900;
    uint64_t unk0908;
    uint64_t unk0910;
    uint64_t unk0918;
    uint64_t unk0920;
    uint64_t unk0928;
    uint64_t unk0930;
    uint64_t unk0938;
    uint64_t unk0940;
    uint64_t unk0948;
    uint64_t unk0950;
    uint64_t unk0958;
    uint64_t unk0960;
    uint64_t unk0968;
    uint64_t unk0970;
    uint64_t unk0978;
    uint64_t unk0980;
    uint64_t unk0988;
    uint64_t unk0990;
    uint64_t unk0998;
    uint64_t unk09A0;
    uint64_t unk09A8;
    uint64_t unk09B0;
    uint64_t unk09B8;
    uint64_t unk09C0;
    uint64_t unk09C8;
    uint64_t unk09D0;
    uint64_t unk09D8;
    uint64_t unk09E0;
    uint64_t unk09E8;
    uint64_t unk09F0;
    uint64_t unk09F8;
    uint64_t unk0A00;
    uint64_t unk0A08;
    uint64_t unk0A10;
    uint64_t unk0A18;
    uint64_t unk0A20;
    uint64_t unk0A28;
    uint64_t unk0A30;
    uint64_t unk0A38;
    uint64_t unk0A40;
    uint64_t unk0A48;
    uint64_t unk0A50;
    uint64_t unk0A58;
    uint64_t unk0A60;
    uint64_t unk0A68;
    uint64_t unk0A70;
    uint64_t unk0A78;
    uint64_t unk0A80;
    uint64_t unk0A88;
    uint64_t unk0A90;
    uint64_t unk0A98;
    uint64_t unk0AA0;
    uint64_t unk0AA8;
    uint64_t unk0AB0;
    uint64_t unk0AB8;
    uint64_t unk0AC0;
    uint64_t unk0AC8;
    uint64_t unk0AD0;
    uint64_t unk0AD8;
    uint64_t unk0AE0;
    uint64_t unk0AE8;
    uint64_t unk0AF0;
    uint64_t unk0AF8;
    uint64_t unk0B00;
    uint64_t unk0B08;
    uint64_t unk0B10;
    uint64_t unk0B18;
    uint64_t unk0B20;
    uint64_t unk0B28;
    uint64_t unk0B30;
    uint64_t unk0B38;
    uint64_t unk0B40;
    uint64_t unk0B48;
    uint64_t unk0B50;
    uint64_t unk0B58;
    uint64_t unk0B60;
    uint64_t unk0B68;
    uint64_t unk0B70;
    uint64_t unk0B78;
    uint64_t unk0B80;
    uint64_t unk0B88;
    uint64_t unk0B90;
    uint64_t unk0B98;
    uint64_t unk0BA0;
    uint64_t unk0BA8;
    uint64_t unk0BB0;
    uint64_t unk0BB8;
    uint64_t unk0BC0;
    uint64_t unk0BC8;
    uint64_t unk0BD0;
    uint64_t unk0BD8;
    uint64_t unk0BE0;
    uint64_t unk0BE8;
    uint64_t unk0BF0;
    uint64_t unk0BF8;
    uint64_t unk0C00;
    uint64_t unk0C08;
    uint64_t unk0C10;
    uint64_t unk0C18;
    uint64_t unk0C20;
    uint64_t unk0C28;
    uint64_t unk0C30;
    uint64_t unk0C38;
    uint64_t unk0C40;
    uint64_t unk0C48;
    uint64_t unk0C50;
    uint64_t unk0C58;
    uint64_t unk0C60;
    uint64_t unk0C68;
    uint64_t unk0C70;
    uint64_t unk0C78;
    uint64_t unk0C80;
    uint64_t unk0C88;
    uint64_t unk0C90;
    uint64_t unk0C98;
    uint64_t unk0CA0;
    uint64_t unk0CA8;
    uint64_t unk0CB0;
    uint64_t unk0CB8;
    uint64_t unk0CC0;
    uint64_t unk0CC8;
    uint64_t unk0CD0;
    uint64_t unk0CD8;
    uint64_t unk0CE0;
    uint64_t unk0CE8;
    uint64_t unk0CF0;
    uint64_t unk0CF8;
    uint64_t unk0D00;
    uint64_t unk0D08;
    uint64_t unk0D10;
    uint64_t unk0D18;
    uint64_t unk0D20;
    uint64_t unk0D28;
    uint64_t unk0D30;
    uint64_t unk0D38;
    uint64_t unk0D40;
    uint64_t unk0D48;
    uint64_t unk0D50;
    uint64_t unk0D58;
    uint64_t unk0D60;
    uint64_t unk0D68;
    uint64_t unk0D70;
    uint64_t unk0D78;
    uint64_t unk0D80;
    uint64_t unk0D88;
    uint64_t unk0D90;
    uint64_t unk0D98;
    uint64_t unk0DA0;
    uint64_t unk0DA8;
    uint64_t unk0DB0;
    uint64_t unk0DB8;
    uint64_t unk0DC0;
    uint64_t unk0DC8;
    uint64_t unk0DD0;
    uint64_t unk0DD8;
    uint64_t unk0DE0;
    uint64_t unk0DE8;
    uint64_t unk0DF0;
    uint64_t unk0DF8;
    uint64_t unk0E00;
    uint64_t unk0E08;
    uint64_t unk0E10;
    uint64_t unk0E18;
    uint64_t unk0E20;
    uint64_t unk0E28;
    uint64_t unk0E30;
    uint64_t unk0E38;
    uint64_t unk0E40;
    uint64_t unk0E48;
    uint64_t unk0E50;
    uint64_t unk0E58;
    uint64_t unk0E60;
    uint64_t unk0E68;
    uint64_t unk0E70;
    uint64_t unk0E78;
    uint64_t unk0E80;
    uint64_t unk0E88;
    uint64_t unk0E90;
    uint64_t unk0E98;
    uint64_t unk0EA0;
    uint64_t unk0EA8;
    uint64_t unk0EB0;
    uint64_t unk0EB8;
    uint64_t unk0EC0;
    uint64_t unk0EC8;
    uint64_t unk0ED0;
    uint64_t unk0ED8;
    uint64_t unk0EE0;
    uint64_t unk0EE8;
    uint64_t unk0EF0;
    uint64_t unk0EF8;
    uint64_t unk0F00;
    uint64_t unk0F08;
    uint64_t unk0F10;
    uint64_t unk0F18;
    uint64_t unk0F20;
    uint64_t unk0F28;
    uint64_t unk0F30;
    uint64_t unk0F38;
    uint64_t unk0F40;
    uint64_t unk0F48;
    uint64_t unk0F50;
    uint64_t unk0F58;
    uint64_t unk0F60;
    uint64_t unk0F68;
    uint64_t unk0F70;
    uint64_t unk0F78;
    uint64_t unk0F80;
    uint64_t unk0F88;
    uint64_t unk0F90;
    uint64_t unk0F98;
    uint64_t unk0FA0;
    uint64_t unk0FA8;
    uint64_t unk0FB0;
    uint64_t unk0FB8;
    uint64_t unk0FC0;
    uint64_t unk0FC8;
    uint64_t unk0FD0;
    uint64_t unk0FD8;
    uint64_t unk0FE0;
    uint64_t unk0FE8;
    uint64_t unk0FF0;
    uint64_t unk0FF8;
    uint64_t unk1000;
    uint64_t unk1008;
    uint64_t unk1010;
    uint64_t unk1018;
    uint64_t unk1020;
    uint64_t unk1028;
    uint64_t unk1030;
    uint64_t unk1038;
    uint64_t unk1040;
    uint64_t unk1048;
    uint64_t unk1050;
    uint64_t unk1058;
    uint64_t unk1060;
    uint64_t unk1068;
    uint64_t unk1070;
    uint64_t unk1078;
    uint64_t unk1080;
    uint64_t unk1088;
    uint64_t unk1090;
    uint64_t unk1098;
    uint64_t unk10A0;
    uint64_t unk10A8;
    uint64_t unk10B0;
    uint64_t unk10B8;
    uint64_t unk10C0;
    uint64_t unk10C8;
    uint64_t unk10D0;
    uint64_t unk10D8;
    uint64_t unk10E0;
    uint64_t unk10E8;
    uint64_t unk10F0;
    uint64_t unk10F8;
    uint64_t unk1100;
    uint64_t unk1108;
    uint64_t unk1110;
    uint64_t unk1118;
    uint64_t unk1120;
    uint64_t unk1128;
    uint64_t unk1130;
    uint64_t unk1138;
    uint64_t unk1140;
    uint64_t unk1148;
    uint64_t unk1150;
    uint64_t unk1158;
    uint64_t unk1160;
    uint64_t unk1168;
    uint64_t unk1170;
    uint64_t unk1178;
    uint64_t unk1180;
    uint64_t unk1188;
    uint64_t unk1190;
    uint64_t unk1198;
    uint64_t unk11A0;
    uint64_t unk11A8;
    uint64_t unk11B0;
    uint64_t unk11B8;
    uint64_t unk11C0;
    uint64_t unk11C8;
    uint64_t unk11D0;
    uint64_t unk11D8;
    uint64_t unk11E0;
    uint64_t unk11E8;
    uint64_t unk11F0;
    uint64_t unk11F8;
    uint64_t unk1200;
    uint64_t unk1208;
    uint64_t unk1210;
    uint64_t unk1218;
    uint64_t unk1220;
    uint64_t unk1228;
    uint64_t unk1230;
    uint64_t unk1238;
    uint64_t unk1240;
    uint64_t unk1248;
    uint64_t unk1250;
    uint64_t unk1258;
    uint64_t unk1260;
    uint64_t unk1268;
    uint64_t unk1270;
    uint64_t unk1278;
    uint64_t unk1280;
    uint64_t unk1288;
    uint64_t unk1290;
    uint64_t unk1298;
    uint64_t unk12A0;
    uint64_t unk12A8;
    uint64_t unk12B0;
    uint64_t unk12B8;
    uint64_t unk12C0;
    uint64_t unk12C8;
    uint64_t unk12D0;
    uint64_t unk12D8;
    uint64_t unk12E0;
    uint64_t unk12E8;
    uint64_t unk12F0;
    uint64_t unk12F8;
    uint64_t unk1300;
    uint64_t unk1308;
    uint64_t unk1310;
    uint64_t unk1318;
    uint64_t unk1320;
    uint64_t unk1328;
    uint64_t unk1330;
    uint64_t unk1338;
    uint64_t unk1340;
    uint64_t unk1348;
    uint64_t unk1350;
    uint64_t unk1358;
    uint64_t unk1360;
    uint64_t unk1368;
    uint64_t unk1370;
    uint64_t unk1378;
    uint64_t unk1380;
    uint64_t unk1388;
    uint64_t unk1390;
    uint64_t unk1398;
    uint64_t unk13A0;
    uint64_t unk13A8;
    uint64_t unk13B0;
    uint64_t unk13B8;
    uint64_t unk13C0;
    uint64_t unk13C8;
    uint64_t unk13D0;
    uint64_t unk13D8;
    uint64_t unk13E0;
    uint64_t unk13E8;
    uint64_t unk13F0;
    uint64_t unk13F8;
    uint64_t unk1400;
    uint64_t unk1408;
    uint64_t unk1410;
    uint64_t unk1418;
    uint64_t unk1420;
    uint64_t unk1428;
    uint64_t unk1430;
    uint64_t unk1438;
    uint64_t unk1440;
    uint64_t unk1448;
    uint64_t unk1450;
    uint64_t unk1458;
    uint64_t unk1460;
    uint64_t unk1468;
    uint64_t unk1470;
    uint64_t unk1478;
    uint64_t unk1480;
    uint64_t unk1488;
    uint64_t unk1490;
    uint64_t unk1498;
    uint64_t unk14A0;
    uint64_t unk14A8;
    uint64_t unk14B0;
    uint64_t unk14B8;
    uint64_t unk14C0;
    uint64_t unk14C8;
    uint64_t unk14D0;
    uint64_t unk14D8;
    uint64_t unk14E0;
    uint64_t unk14E8;
    uint64_t unk14F0;
    uint64_t unk14F8;
    uint64_t unk1500;
    uint64_t unk1508;
    uint64_t unk1510;
    uint64_t unk1518;
    uint64_t unk1520;
    uint64_t unk1528;
    uint64_t unk1530;
    uint64_t unk1538;
    uint64_t unk1540;
    uint64_t unk1548;
    uint64_t unk1550;
    uint64_t unk1558;
    uint64_t unk1560;
    uint64_t unk1568;
    uint64_t unk1570;
    uint64_t unk1578;
    uint64_t unk1580;
    uint64_t unk1588;
    uint64_t unk1590;
    uint64_t unk1598;
    uint64_t unk15A0;
    uint64_t unk15A8;
    uint64_t unk15B0;
    uint64_t unk15B8;
    uint64_t unk15C0;
    uint64_t unk15C8;
    uint64_t unk15D0;
    uint64_t unk15D8;
    uint64_t unk15E0;
    uint64_t unk15E8;
    uint64_t unk15F0;
    uint64_t unk15F8;
    uint64_t unk1600;
    uint64_t unk1608;
    uint64_t unk1610;
    uint64_t unk1618;
    uint64_t unk1620;
    uint64_t unk1628;
    uint64_t unk1630;
    uint64_t unk1638;
    uint64_t unk1640;
    uint64_t unk1648;
    uint64_t unk1650;
    uint64_t unk1658;
    uint64_t unk1660;
    uint64_t unk1668;
    uint64_t unk1670;
    uint64_t unk1678;
    uint64_t unk1680;
    uint64_t unk1688;
    uint64_t unk1690;
    uint64_t unk1698;
    uint64_t unk16A0;
    uint64_t unk16A8;
    uint64_t unk16B0;
    uint64_t unk16B8;
    uint64_t unk16C0;
    uint64_t unk16C8;
    uint64_t unk16D0;
    uint64_t unk16D8;
    uint64_t unk16E0;
    uint64_t unk16E8;
    uint64_t unk16F0;
    uint64_t unk16F8;
    uint64_t unk1700;
    uint64_t unk1708;
    uint64_t unk1710;
    uint64_t unk1718;
    uint64_t unk1720;
    uint64_t unk1728;
    uint64_t unk1730;
    uint64_t unk1738;
    uint64_t unk1740;
    uint64_t unk1748;
    uint64_t unk1750;
    uint64_t unk1758;
    uint64_t unk1760;
    uint64_t unk1768;
    uint64_t unk1770;
    uint64_t unk1778;
    uint64_t unk1780;
    uint64_t unk1788;
    uint64_t unk1790;
    uint64_t unk1798;
    uint64_t unk17A0;
    uint64_t unk17A8;
    uint64_t unk17B0;
    uint64_t unk17B8;
    uint64_t unk17C0;
    uint64_t unk17C8;
    uint64_t unk17D0;
    uint64_t unk17D8;
    uint64_t unk17E0;
    uint64_t unk17E8;
    uint64_t unk17F0;
    uint64_t unk17F8;
    uint64_t unk1800;
    uint64_t unk1808;
    uint64_t unk1810;
    uint64_t unk1818;
    uint64_t unk1820;
    uint64_t unk1828;
    uint64_t unk1830;
    uint64_t unk1838;
    uint64_t unk1840;
    uint64_t unk1848;
    uint64_t unk1850;
    uint64_t unk1858;
    uint64_t unk1860;
    uint64_t unk1868;
    uint64_t unk1870;
    uint64_t unk1878;
    uint64_t unk1880;
    uint64_t unk1888;
    uint64_t unk1890;
    uint64_t unk1898;
    uint64_t unk18A0;
    uint64_t unk18A8;
    uint64_t unk18B0;
    uint64_t unk18B8;
    uint64_t unk18C0;
    uint64_t unk18C8;
    uint64_t unk18D0;
    uint64_t unk18D8;
    uint64_t unk18E0;
    uint64_t unk18E8;
    uint64_t unk18F0;
    uint64_t unk18F8;
    uint64_t unk1900;
    uint64_t unk1908;
    uint64_t unk1910;
    uint64_t unk1918;
    uint64_t unk1920;
    uint64_t unk1928;
    uint64_t unk1930;
    uint64_t unk1938;
    uint64_t unk1940;
    uint64_t unk1948;
    uint64_t unk1950;
    uint64_t unk1958;
    uint64_t unk1960;
    uint64_t unk1968;
    uint64_t unk1970;
    uint64_t unk1978;
    uint64_t unk1980;
    uint64_t unk1988;
    uint64_t unk1990;
    uint64_t unk1998;
    uint64_t unk19A0;
    uint64_t unk19A8;
    uint64_t unk19B0;
    uint64_t unk19B8;
    uint64_t unk19C0;
    uint64_t unk19C8;
    uint64_t unk19D0;
    uint64_t unk19D8;
    uint64_t unk19E0;
    uint64_t unk19E8;
    uint64_t unk19F0;
    uint64_t unk19F8;
    uint64_t unk1A00;
    uint64_t unk1A08;
    uint64_t unk1A10;
    uint64_t unk1A18;
    uint64_t unk1A20;
    uint64_t unk1A28;
    uint64_t unk1A30;
    uint64_t unk1A38;
    uint64_t unk1A40;
    uint64_t unk1A48;
    uint64_t unk1A50;
    uint64_t unk1A58;
    uint64_t unk1A60;
    uint64_t unk1A68;
    uint64_t unk1A70;
    uint64_t unk1A78;
    uint64_t unk1A80;
    uint64_t unk1A88;
    uint64_t unk1A90;
    uint64_t unk1A98;
    uint64_t unk1AA0;
    uint64_t unk1AA8;
    uint64_t unk1AB0;
    uint64_t unk1AB8;
    uint64_t unk1AC0;
    uint64_t unk1AC8;
    uint64_t unk1AD0;
    uint64_t unk1AD8;
    uint64_t unk1AE0;
    uint64_t unk1AE8;
    uint64_t unk1AF0;
    uint64_t unk1AF8;
    uint64_t unk1B00;
    uint64_t unk1B08;
    uint64_t unk1B10;
    uint64_t unk1B18;
    uint64_t unk1B20;
    uint64_t unk1B28;
    uint64_t unk1B30;
    uint64_t unk1B38;
    uint64_t unk1B40;
    uint64_t unk1B48;
    uint64_t unk1B50;
    uint64_t unk1B58;
    uint64_t unk1B60;
    uint64_t unk1B68;
    uint64_t unk1B70;
    uint64_t unk1B78;
    uint64_t unk1B80;
    uint64_t unk1B88;
    uint64_t unk1B90;
    uint64_t unk1B98;
    uint64_t unk1BA0;
    uint64_t unk1BA8;
    uint64_t unk1BB0;
    uint64_t unk1BB8;
    uint64_t unk1BC0;
    uint64_t unk1BC8;
    uint64_t unk1BD0;
    uint64_t unk1BD8;
    uint64_t unk1BE0;
    uint64_t unk1BE8;
    uint64_t unk1BF0;
    uint64_t unk1BF8;
    uint64_t unk1C00;
    uint64_t unk1C08;
    uint64_t unk1C10;
    uint64_t unk1C18;
    uint64_t unk1C20;
    uint64_t unk1C28;
    uint64_t unk1C30;
    uint64_t unk1C38;
    uint64_t unk1C40;
    uint64_t unk1C48;
    uint64_t unk1C50;
    uint64_t unk1C58;
    uint64_t unk1C60;
    uint64_t unk1C68;
    uint64_t unk1C70;
    uint64_t unk1C78;
    uint64_t unk1C80;
    uint64_t unk1C88;
    uint64_t unk1C90;
    uint64_t unk1C98;
    uint64_t unk1CA0;
    uint64_t unk1CA8;
    uint64_t unk1CB0;
    uint64_t unk1CB8;
    uint64_t unk1CC0;
    uint64_t unk1CC8;
    uint64_t unk1CD0;
    uint64_t unk1CD8;
    uint64_t unk1CE0;
    uint64_t unk1CE8;
    uint64_t unk1CF0;
    uint64_t unk1CF8;
    uint64_t unk1D00;
    uint64_t unk1D08;
    uint64_t unk1D10;
    uint64_t unk1D18;
    uint64_t unk1D20;
    uint64_t unk1D28;
    uint64_t unk1D30;
    uint64_t unk1D38;
    uint64_t unk1D40;
    uint64_t unk1D48;
    uint64_t unk1D50;
    uint64_t unk1D58;
    uint64_t unk1D60;
    uint64_t unk1D68;
    uint64_t unk1D70;
    uint64_t unk1D78;
    uint64_t unk1D80;
    uint64_t unk1D88;
    uint64_t unk1D90;
    uint64_t unk1D98;
    uint64_t unk1DA0;
    uint64_t unk1DA8;
    uint64_t unk1DB0;
    uint64_t unk1DB8;
    uint64_t unk1DC0;
    uint64_t unk1DC8;
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    uint64_t unk1DE0;
    uint64_t unk1DE8;
    uint64_t unk1DF0;
    uint64_t unk1DF8;
    uint64_t unk1E00;
    uint64_t unk1E08;
    uint64_t unk1E10;
    uint64_t unk1E18;
    uint64_t unk1E20;
    uint64_t unk1E28;
    uint64_t unk1E30;
    uint64_t unk1E38;
    uint64_t unk1E40;
    uint64_t unk1E48;
    uint64_t unk1E50;
    uint64_t unk1E58;
    uint64_t unk1E60;
    uint64_t unk1E68;
    uint64_t unk1E70;
    uint64_t unk1E78;
    uint64_t unk1E80;
    uint64_t unk1E88;
    uint64_t unk1E90;
    uint64_t unk1E98;
    uint64_t unk1EA0;
    uint64_t unk1EA8;
    uint64_t unk1EB0;
    uint64_t unk1EB8;
    uint64_t unk1EC0;
    uint64_t unk1EC8;
    uint64_t unk1ED0;
    uint64_t unk1ED8;
    uint64_t unk1EE0;
    uint64_t unk1EE8;
    uint64_t unk1EF0;
    uint64_t unk1EF8;
    uint64_t unk1F00;
    uint64_t unk1F08;
    uint64_t unk1F10;
    uint64_t unk1F18;
    uint64_t unk1F20;
    uint64_t unk1F28;
    uint64_t unk1F30;
    uint64_t unk1F38;
    uint64_t unk1F40;
    uint64_t unk1F48;
    uint64_t unk1F50;
    uint64_t unk1F58;
    uint64_t unk1F60;
    uint64_t unk1F68;
    uint64_t unk1F70;
    uint64_t unk1F78;
    uint64_t unk1F80;
    uint64_t unk1F88;
    uint64_t unk1F90;
    uint64_t unk1F98;
    uint64_t unk1FA0;
    uint64_t unk1FA8;
    uint64_t unk1FB0;
    uint64_t unk1FB8;
    uint64_t unk1FC0;
    uint64_t unk1FC8;
    uint64_t unk1FD0;
    uint64_t unk1FD8;
    uint64_t unk1FE0;
    uint64_t unk1FE8;
    uint64_t unk1FF0;
    uint64_t unk1FF8;
    uint64_t unk2000;
    uint64_t unk2008;
    uint64_t unk2010;
    uint64_t unk2018;
    uint64_t unk2020;
    uint64_t unk2028;
    uint64_t unk2030;
    uint64_t unk2038;
    uint64_t unk2040;
    uint64_t unk2048;
    uint64_t unk2050;
    uint64_t unk2058;
    uint64_t unk2060;
    uint64_t unk2068;
    uint64_t unk2070;
    uint64_t unk2078;
    uint64_t unk2080;
    uint64_t unk2088;
    uint64_t unk2090;
    uint64_t unk2098;
    uint64_t unk20A0;
    uint64_t unk20A8;
    uint64_t unk20B0;
    uint64_t unk20B8;
    uint64_t unk20C0;
    uint64_t unk20C8;
    uint64_t unk20D0;
    uint64_t unk20D8;
    uint64_t unk20E0;
    uint64_t unk20E8;
    uint64_t unk20F0;
    uint64_t unk20F8;
    uint64_t unk2100;
    uint64_t unk2108;
    uint64_t unk2110;
    uint64_t unk2118;
    uint64_t unk2120;
    uint64_t unk2128;
    uint64_t unk2130;
    uint64_t unk2138;
    uint64_t unk2140;
    uint64_t unk2148;
    uint64_t unk2150;
    uint64_t unk2158;
    uint64_t unk2160;
    uint64_t unk2168;
    uint64_t unk2170;
    uint64_t unk2178;
    uint64_t unk2180;
    uint64_t unk2188;
    uint64_t unk2190;
    uint64_t unk2198;
    uint64_t unk21A0;
    uint64_t unk21A8;
    uint64_t unk21B0;
    uint64_t unk21B8;
    uint64_t unk21C0;
    uint64_t unk21C8;
    uint64_t unk21D0;
    uint64_t unk21D8;
    uint64_t unk21E0;
    uint64_t unk21E8;
    uint64_t unk21F0;
    uint64_t unk21F8;
    uint64_t unk2200;
    uint64_t unk2208;
    uint64_t unk2210;
    uint64_t unk2218;
    uint64_t unk2220;
    uint64_t unk2228;
    uint64_t unk2230;
    uint64_t unk2238;
    uint64_t unk2240;
    uint64_t unk2248;
    uint64_t unk2250;
    uint64_t unk2258;
    uint64_t unk2260;
    uint64_t unk2268;
    uint64_t unk2270;
    uint64_t unk2278;
    uint64_t unk2280;
    uint64_t unk2288;
    uint64_t unk2290;
    uint64_t unk2298;
    uint64_t unk22A0;
    uint64_t unk22A8;
    uint64_t unk22B0;
    uint64_t unk22B8;
    uint64_t unk22C0;
    uint64_t unk22C8;
    uint64_t unk22D0;
    uint64_t unk22D8;
    uint64_t unk22E0;
    uint64_t unk22E8;
    uint64_t unk22F0;
    uint64_t unk22F8;
    uint64_t unk2300;
    uint64_t unk2308;
    uint64_t unk2310;
    uint64_t unk2318;
    uint64_t unk2320;
    uint64_t unk2328;
    uint64_t unk2330;
    uint64_t unk2338;
    uint64_t unk2340;
    uint64_t unk2348;
    uint64_t unk2350;
    uint64_t unk2358;
    uint64_t unk2360;
    uint64_t unk2368;
    uint64_t unk2370;
    uint64_t unk2378;
    uint64_t unk2380;
    uint64_t unk2388;
    uint64_t unk2390;
    uint64_t unk2398;
    uint64_t unk23A0;
    uint64_t unk23A8;
    uint64_t unk23B0;
    uint64_t unk23B8;
    uint64_t unk23C0;
    uint64_t unk23C8;
    uint64_t unk23D0;
    uint64_t unk23D8;
    uint64_t unk23E0;
    uint64_t unk23E8;
    uint64_t unk23F0;
    uint64_t unk23F8;
    uint64_t unk2400;
    uint64_t unk2408;
    uint64_t unk2410;
    uint64_t unk2418;
    uint64_t unk2420;
    uint64_t unk2428;
    uint64_t unk2430;
    uint64_t unk2438;
    uint64_t unk2440;
    uint64_t unk2448;
    uint64_t unk2450;
    uint64_t unk2458;
    uint64_t unk2460;
    uint64_t unk2468;
    uint64_t unk2470;
    uint64_t unk2478;
    uint64_t unk2480;
    uint64_t unk2488;
    uint64_t unk2490;
    uint64_t unk2498;
    uint64_t unk24A0;
    uint64_t unk24A8;
    uint64_t unk24B0;
    uint64_t unk24B8;
    uint64_t unk24C0;
    uint64_t unk24C8;
    uint64_t unk24D0;
    uint64_t unk24D8;
    uint64_t unk24E0;
    uint64_t unk24E8;
    uint64_t unk24F0;
    uint64_t unk24F8;
    uint64_t unk2500;
    uint64_t unk2508;
    uint64_t unk2510;
    uint64_t unk2518;
    uint64_t unk2520;
    uint64_t unk2528;
    uint64_t unk2530;
    uint64_t unk2538;
    uint64_t unk2540;
    uint64_t unk2548;
    uint64_t unk2550;
    uint64_t unk2558;
    uint64_t unk2560;
    uint64_t unk2568;
    uint64_t unk2570;
    uint64_t unk2578;
    uint64_t unk2580;
    uint64_t unk2588;
    uint64_t unk2590;
    uint64_t unk2598;
    uint64_t unk25A0;
    uint64_t unk25A8;
    uint64_t unk25B0;
    uint64_t unk25B8;
    uint64_t unk25C0;
    uint64_t unk25C8;
    uint64_t unk25D0;
    uint64_t unk25D8;
    uint64_t unk25E0;
    uint64_t unk25E8;
    uint64_t unk25F0;
    uint64_t unk25F8;
    uint64_t unk2600;
    uint64_t unk2608;
    uint64_t unk2610;
    uint64_t unk2618;
    uint64_t unk2620;
    uint64_t unk2628;
    uint64_t unk2630;
    uint64_t unk2638;
    uint64_t unk2640;
    uint64_t unk2648;
    uint64_t unk2650;
    uint64_t unk2658;
    uint64_t unk2660;
    uint64_t unk2668;
    uint64_t unk2670;
    uint64_t unk2678;
    uint64_t unk2680;
    uint64_t unk2688;
    uint64_t unk2690;
    uint64_t unk2698;
    uint64_t unk26A0;
    uint64_t unk26A8;
    uint64_t unk26B0;
    uint64_t unk26B8;
    uint64_t unk26C0;
    uint64_t unk26C8;
    uint64_t unk26D0;
    uint64_t unk26D8;
    uint64_t unk26E0;
    uint64_t unk26E8;
    uint64_t unk26F0;
    uint64_t unk26F8;
    uint64_t unk2700;
    uint64_t unk2708;
    uint64_t unk2710;
    uint64_t unk2718;
    uint64_t unk2720;
    uint64_t unk2728;
    uint64_t unk2730;
    uint64_t unk2738;
    uint64_t unk2740;
    uint64_t unk2748;
    uint64_t unk2750;
    uint64_t unk2758;
    uint64_t unk2760;
    uint64_t unk2768;
    uint64_t unk2770;
    uint64_t unk2778;
    uint64_t unk2780;
    uint64_t unk2788;
    uint64_t unk2790;
    uint64_t unk2798;
    uint64_t unk27A0;
    uint64_t unk27A8;
    uint64_t unk27B0;
    uint64_t unk27B8;
    uint64_t unk27C0;
    uint64_t unk27C8;
    uint64_t unk27D0;
    uint64_t unk27D8;
    uint64_t unk27E0;
    uint64_t unk27E8;
    uint64_t unk27F0;
    uint64_t unk27F8;
    uint64_t unk2800;
    uint64_t unk2808;
    uint64_t unk2810;
    uint64_t unk2818;
    uint64_t unk2820;
    uint64_t unk2828;
    uint64_t unk2830;
    uint64_t unk2838;
    uint64_t unk2840;
    uint64_t unk2848;
    uint64_t unk2850;
    uint64_t unk2858;
    uint64_t unk2860;
    uint64_t unk2868;
    uint64_t unk2870;
    uint64_t unk2878;
    uint64_t unk2880;
    uint64_t unk2888;
    uint64_t unk2890;
    uint64_t unk2898;
    uint64_t unk28A0;
    uint64_t unk28A8;
    uint64_t unk28B0;
    uint64_t unk28B8;
    uint64_t unk28C0;
    uint64_t unk28C8;
    uint64_t unk28D0;
    uint64_t unk28D8;
    uint64_t unk28E0;
    uint64_t unk28E8;
    uint64_t unk28F0;
    Map map;
    void ClearStickyVariables();
};

void MovieImpl::ClearStickyVariables()
{
    for (MapIterator it = map.Begin(); it.Valid(); it.Next())
    {
        StickyVarNode* node = it.Get().head;
        while (node != 0)
        {
            StickyVarNode* current = node;
            node = node->pNext;
            current->Destroy(1);
        }
    }
    map.Clear();
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ClearStickyVariables

// @f4 0x1420fec20  Scaleform/kernel/sf_allocator.h:326
extern "C" void Scaleform_GFx_Resource_AddRef(void* pointer);

// Copies both pointers, taking a reference on each non-null source pointer.
// src: reasoned name
void CopyPointers(TwoPointers* destination, TwoPointers* source)
{
    if (!destination)
        return;
    if (source->first)
        Scaleform_GFx_Resource_AddRef(source->first);
    destination->first = source->first;
    if (source->second)
        Scaleform_GFx_Resource_AddRef(source->second);
    destination->second = source->second;
}

// @f4 0x1420fecf0  Scaleform/kernel/sf_allocator.h:326
namespace ns_Scaleform_ConstructorMov_Construct_MovieImpl {
extern "C" void Scaleform_GFx_Resource_AddRef(void* self);

struct Obj {
    void* unk00;
    void* unk08;
};

extern "C" void Scaleform_ConstructorMov_Construct_MovieImpl(Obj* p, Obj* source)
{
    if (p == nullptr) {
        return;
    }
    p->unk00 = source->unk00;
    if (source->unk08 != nullptr) {
        Scaleform_GFx_Resource_AddRef(source->unk08);
    }
    p->unk08 = source->unk08;
}
}   // namespace ns_Scaleform_ConstructorMov_Construct_MovieImpl

// @f4 0x1420fed40  Scaleform/kernel/sf_allocator.h:326
namespace ns_Scaleform_ConstructorMov_Construct_ASIntervalTimerIntf {
extern "C" void Scaleform_RefCountImpl_AddRef(void* ptr);

extern "C" void Scaleform_ConstructorMov_Construct_ASIntervalTimerIntf(void** p, void** source)
{
    if (p == nullptr) {
        return;
    }
    void* ptr = *source;
    if (ptr != nullptr) {
        Scaleform_RefCountImpl_AddRef(ptr);
    }
    *p = *source;
}
}   // namespace ns_Scaleform_ConstructorMov_Construct_ASIntervalTimerIntf

// @f4 0x1420fee30  Scaleform/render/Render_Context.h:966
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ConstructCopy_TreeContainer_TreeNode {
uint64_t Scaleform_Render_LinearHeap_Alloc(uint64_t, uint32_t);
uint64_t Scaleform_Render_TreeNode_NodeData_ctor_AS3_All(uint64_t, uint64_t);
uint64_t Scaleform_Render_TreeNodeArray_ctor(uint64_t, uint64_t);

extern uint32_t Scaleform_Render_ContextImpl_ConstructCopyCalls;
extern unsigned char Scaleform_Render_TreeContainer_NodeData_vftable[];

uint64_t Scaleform_Render_ContextImpl_ContextData_ImplMixin_ConstructCopy_TreeContainer_TreeNode(uint64_t self, uint64_t heap)
{
    Scaleform_Render_ContextImpl_ConstructCopyCalls = (Scaleform_Render_ContextImpl_ConstructCopyCalls + 1);
    const uint64_t callResult1 = Scaleform_Render_LinearHeap_Alloc(heap, 0xa0);
    if (!(callResult1 == 0)) {
        Scaleform_Render_TreeNode_NodeData_ctor_AS3_All(callResult1, self);
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(Scaleform_Render_TreeContainer_NodeData_vftable);
        Scaleform_Render_TreeNodeArray_ctor(callResult1 + 0x90, self + 0x90);
        return callResult1;
    }
    return callResult1;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ConstructCopy_TreeContainer_TreeNode

// @f4 0x1420feea0  Scaleform/render/Render_Context.h:966
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ConstructCopy_TreeRoot {
extern uint32_t Scaleform_Render_ContextImpl_ConstructCopyCalls;

void* Scaleform_Render_LinearHeap_Alloc(void*, int);
void Scaleform_Render_TreeRoot_NodeData_ctor_GFx_PlayerImpl(void*, void*);

void Scaleform_Render_ContextImpl_ContextData_ImplMixin_ConstructCopy_TreeRoot(void* object, void* heap)
{
    Scaleform_Render_ContextImpl_ConstructCopyCalls++;
    void* result = Scaleform_Render_LinearHeap_Alloc(heap, 208);
    if (result != 0) {
        Scaleform_Render_TreeRoot_NodeData_ctor_GFx_PlayerImpl(result, object);
    }
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ConstructCopy_TreeRoot

// @f4 0x1420fef70  Scaleform/render/Render_Context.h:971
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_CopyTo_TreeContainer_TreeNode {
struct Object;
struct Arg1;

struct Member90_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x90];
	Member90_Object k90;
};

struct Member90_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x90];
	Member90_Arg1 k90;
};

extern unsigned int Scaleform_Render_ContextImpl_CopyCalls;
unsigned __int64 Scaleform_Render_TreeNode_NodeData_operator_assign(Arg1*, Object*);
unsigned __int64 Scaleform_Render_TreeNodeArray_operator_assign(void*, void*);

void Scaleform_Render_ContextImpl_ContextData_ImplMixin_CopyTo_TreeContainer_TreeNode(Object* apThis, Arg1* pdest)
{
	unsigned __int64 assign = Scaleform_Render_TreeNode_NodeData_operator_assign(pdest, apThis);
	unsigned __int64 v0 = assign;
	unsigned __int64 k902 = Scaleform_Render_TreeNodeArray_operator_assign(&pdest->k90, &apThis->k90);
	unsigned __int64 v1 = k902;
	++Scaleform_Render_ContextImpl_CopyCalls;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_CopyTo_TreeContainer_TreeNode

// @f4 0x1420fefb0  Scaleform/render/Render_Context.h:971
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_CopyTo_TreeRoot {
extern uint32_t Scaleform_Render_ContextImpl_CopyCalls;

void Scaleform_Render_TreeRoot_NodeData_operator_assign(void*, void*);

void Scaleform_Render_ContextImpl_ContextData_ImplMixin_CopyTo_TreeRoot(void* object, void* pdest)
{
    Scaleform_Render_TreeRoot_NodeData_operator_assign(pdest, object);
    Scaleform_Render_ContextImpl_CopyCalls++;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_CopyTo_TreeRoot

// @f4 0x1420fefd0  Scaleform/gfx/GFx_MovieDef.h:812
namespace ns_Scaleform_GFx_MovieDataDef_Create {
// src: reasoned name unknown; kept as the placeholder.

struct MemoryHeap
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void* Allocate(uint64_t size, uint32_t align);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void* Scaleform_GFx_MovieDataDef_ctor(void* mem, void* a, int32_t b, void* c, MemoryHeap* alloc, uint8_t flag, void* d);

// Allocates a 0x48-byte object from the given allocator (or the default one) and constructs it.
void* Scaleform_GFx_MovieDataDef_Create(void* creationKey, int32_t mtype, void* purl, MemoryHeap* pargHeap, bool debugHeap, void* memoryArena)
{
    MemoryHeap* use = pargHeap ? pargHeap : Scaleform_Memory_pGlobalHeap;
    void* mem = use->Allocate(0x48, 0);
    if (mem)
        return Scaleform_GFx_MovieDataDef_ctor(mem, creationKey, mtype, purl, pargHeap, debugHeap, memoryArena);
    return 0;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_Create

// @f4 0x1420ff050  Scaleform/gfx/GFx_PlayerImpl.cpp:291
namespace ns_Scaleform_GFx_Movie_CreateArray {
struct ASMovieRootBase {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void a45();
    virtual void a46();
    virtual void target();
};
struct Movie {
    char m_pad[0x18];
    ASMovieRootBase* m_obj;
    void CreateArray();
};

void Movie::CreateArray() { m_obj->target(); }
}   // namespace ns_Scaleform_GFx_Movie_CreateArray

// @f4 0x1420ff120  Scaleform/gfx/GFx_PlayerImpl.cpp:295
namespace ns_Scaleform_GFx_Movie_CreateFunction {
class ASMovieRootBase
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Invoke();      // 0x180
};

class Movie
{
public:
    void Scaleform_GFx_Movie_CreateFunction();

    char pad00[0x18];
    ASMovieRootBase* target;   // 0x18
};

// Forwards to the target's slot-48 function.
void Movie::Scaleform_GFx_Movie_CreateFunction()
{
    target->Invoke();
}
}   // namespace ns_Scaleform_GFx_Movie_CreateFunction

// @f4 0x1420ff480  Scaleform/gfx/GFx_PlayerImpl.cpp:287
class Scaleform_GFx_Movie_CreateObject_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();    virtual void* Handle(void* a, void* b, void* c, void* d); // 0x170
};

// Reasoned: forwards to the object at 0x18.
struct Scaleform_GFx_Movie_CreateObject_Forwarder
{
    void* Scaleform_GFx_Movie_CreateObject(void* a, void* b, void* c, void* d);

    uint8_t         unk00[0x18];
    Scaleform_GFx_Movie_CreateObject_Target* target; // 0x18
};

void* Scaleform_GFx_Movie_CreateObject_Forwarder::Scaleform_GFx_Movie_CreateObject(void* a, void* b, void* c, void* d)
{
    return target->Handle(a, b, c, d);
}

// @f4 0x1420ff490  Scaleform/gfx/GFx_PlayerImpl.cpp:278
namespace ns_Scaleform_GFx_Movie_CreateString {
struct ASMovieRootBase {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void target();
};
struct Movie {
    char m_pad[0x18];
    ASMovieRootBase* m_obj;
    void CreateString();
};

void Movie::CreateString() { m_obj->target(); }
}   // namespace ns_Scaleform_GFx_Movie_CreateString

// @f4 0x1420ff4a0  Scaleform/gfx/GFx_PlayerImpl.cpp:282
namespace ns_Scaleform_GFx_Movie_CreateStringW {
struct ASMovieRootBase {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void target();
};
struct Obj {
    char m_pad[0x18];
    ASMovieRootBase* m_obj;
};

void Scaleform_GFx_Movie_CreateStringW(Obj* self) { self->m_obj->target(); }
}   // namespace ns_Scaleform_GFx_Movie_CreateStringW

// @f4 0x1420ff4b0  Scaleform/render/render_point3.h:81
struct Vector3
{
    // Sets this vector to the cross product left x right.
    void Scaleform_Render_Point3_float_Cross(const Vector3& left, const Vector3& right);

    float x;
    float y;
    float z;
};

void Vector3::Scaleform_Render_Point3_float_Cross(const Vector3& left, const Vector3& right)
{
    x = left.y * right.z - left.z * right.y;
    y = left.z * right.x - left.x * right.z;
    z = left.x * right.y - left.y * right.x;
}

// @f4 0x1420ff510  Scaleform/render/Render_Context.h:976
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_Destroy_TreeContainer_TreeNode {
// Counts how many objects have been deleted through this entry point.
// src: reasoned name
extern "C" int32_t Scaleform_Render_ContextImpl_DestroyCalls;

// The object being destroyed; its first vtable slot is the deleting destructor.
// src: reasoned name
struct CountedObject {
    void** vtable;   // +0x00
};

// Bumps the deletion counter and runs the object's deleting destructor.
// src: reasoned name
void Scaleform_Render_ContextImpl_ContextData_ImplMixin_Destroy_TreeContainer_TreeNode(CountedObject* self)
{
    ++Scaleform_Render_ContextImpl_DestroyCalls;
    reinterpret_cast<void(__fastcall*)(CountedObject*, int)>(self->vtable[0])(self, 0);
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_Destroy_TreeContainer_TreeNode

// @f4 0x1420ff520  Scaleform/render/Render_Context.h:976
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_Destroy_TreeRoot {
class Object;

class Object
{

public:
	virtual void V0(unsigned int);
};

extern unsigned int Scaleform_Render_ContextImpl_DestroyCalls;

void Scaleform_Render_ContextImpl_ContextData_ImplMixin_Destroy_TreeRoot(Object* apThis)
{
	++Scaleform_Render_ContextImpl_DestroyCalls;
	apThis->V0(0);
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_Destroy_TreeRoot

// @f4 0x1420ff530  Scaleform/kernel/sf_allocator.h:359
// Does nothing (an empty override or callback).
void Scaleform_ConstructorMov_Scaleform_GFx_DisplayObject_Destruct()
{
}

// @f4 0x1420ff540  Scaleform/kernel/sf_allocator.h:359
extern "C" {
    void Scaleform_GFx_Resource_Release(void* param);
}

void Scaleform_ConstructorMov_Scaleform_GFx_MovieImpl_FontDesc_Destruct(void* param) {
    void* sub_ptr = *(void**)((uint8_t*)param + 0x8);
    if (sub_ptr != nullptr) {
        Scaleform_GFx_Resource_Release(sub_ptr);
    }
    void* first_ptr = *reinterpret_cast<void**>(param);
    if (first_ptr != nullptr) {
        Scaleform_GFx_Resource_Release(first_ptr);
    }
}

// @f4 0x1420ff570  Scaleform/kernel/sf_allocator.h:359
namespace ns_Scaleform_ConstructorMov_Destruct_MovieImpl {
extern "C" void Scaleform_RefCountNTSImpl_Release(void* ptr);
extern "C" void Scaleform_Render_ContextImpl_Entry_destroyHelper(void* ptr);

struct IndirectTransPair {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void Scaleform_ConstructorMov_Destruct_MovieImpl(IndirectTransPair* self)
{
    if (self->unk10 != nullptr) {
        Scaleform_RefCountNTSImpl_Release(self->unk10);
    }
    if (self->unk08 != nullptr) {
        Scaleform_RefCountNTSImpl_Release(self->unk08);
    }
    void* p = self->unk00;
    if (p != nullptr) {
        if (--*reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(p) + 8) == 0) {
            Scaleform_Render_ContextImpl_Entry_destroyHelper(p);
        }
    }
}
}   // namespace ns_Scaleform_ConstructorMov_Destruct_MovieImpl

// @f4 0x1420ff640  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_IndirectTransPair {
// src: Scaleform SDK (Alg::DestructArray shape): destroys count 32-byte entries from the last to the first; each
// entry releases its two Ptr members (Release = Scaleform_RefCountNTSImpl_Release) and its counted owner (64-bit count at +8, freed by
// Scaleform_Render_ContextImpl_Entry_destroyHelper on the last release). Entry type name unknown.

struct Object
{
    void Scaleform_RefCountNTSImpl_Release() throw();   // Release
};

struct Owner
{
    void Release() throw()
    {
        if (--RefCount == 0)
            Scaleform_Render_ContextImpl_Entry_destroyHelper();
    }
    void Scaleform_Render_ContextImpl_Entry_destroyHelper() throw();

    void* vtable;        // 00
    int64_t RefCount;    // 08
};

template <class T>
struct LocalPtr
{
    ~LocalPtr() throw()
    {
        if (pObject)
            pObject->Scaleform_RefCountNTSImpl_Release();
    }

    T* pObject;
};

struct OwnerPtr
{
    ~OwnerPtr() throw()
    {
        if (pObject)
            pObject->Release();
    }

    Owner* pObject;
};

struct LocalEntry
{
    OwnerPtr owner;           // 00
    LocalPtr<Object> first;    // 08
    LocalPtr<Object> second;   // 10
    void* unk18;                       // 18
};

void DestructEntries(LocalEntry* p, size_t count)
{
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p)
        p->~LocalEntry();
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_IndirectTransPair

// @f4 0x1420ff6b0  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_MDKillListEntry {
extern "C" void Scaleform_GFx_Resource_Release(void* ptr);

extern "C" void Scaleform_ConstructorMov_DestructArray_MDKillListEntry(void* base, uint64_t count)
{
    if (count == 0) {
        return;
    }
    uint8_t* p = reinterpret_cast<uint8_t*>(base) - 8 + (count << 4);
    do {
        void* ptr = *reinterpret_cast<void**>(p);
        if (ptr != nullptr) {
            Scaleform_GFx_Resource_Release(ptr);
        }
        p -= 0x10;
    } while (--count);
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_MDKillListEntry

// @f4 0x1420ff700  Scaleform/kernel/sf_allocator.h:365
void Scaleform_RefCountImpl_Release(void* p) throw();

void Scaleform_ConstructorMov_DestructArray_ASIntervalTimerIntf(void** items, uint64_t count)
{
    uint64_t i = count;
    void** p = items + (count - 1);
    while (i != 0)
    {
        if (*p)
            Scaleform_RefCountImpl_Release(*p);
        --p;
        --i;
    }
}

// @f4 0x1420ff750  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_WeakPtr_InteractiveObject {

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct RefCounted {
    int32_t refCount;
};

__forceinline void Release(RefCounted* object) {
    if (object && --object->refCount == 0) {
        Scaleform_Memory_pGlobalHeap->Free(object);
    }
}

// Releases count references, last to first.
void Scaleform_ConstructorMov_DestructArray_InteractiveObject(RefCounted** p, size_t count) {
    RefCounted** current = p + count - 1;
    while (count) {
        Release(*current);
        --current;
        --count;
    }
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_WeakPtr_InteractiveObject

// @f4 0x1420ff830  Scaleform/render/Render_Matrix3x4.h:325
void Scaleform_Render_Matrix3x4_float_EncloseTransform_GFx_PlayerImpl_2(void*, void*);

void* Scaleform_Render_Matrix3x4_float_EncloseTransform_GFx_PlayerImpl(void* apArg1, void* apArg2)
{
    Scaleform_Render_Matrix3x4_float_EncloseTransform_GFx_PlayerImpl_2(apArg1, apArg2);
    return apArg2;
}

// @f4 0x1420ff850  Scaleform/render/Render_Matrix3x4.h:835
namespace ns_Scaleform_Render_Matrix3x4_float_EncloseTransform_GFx_PlayerImpl_2 {
// src: PC_PDB_2019 0x1420ff850 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, template arguments)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (function names and parameters)
        template <class Operand>
        inline const Operand Min(const Operand a, const Operand b)
        {
            return (a < b) ? a : b;
        }

        template <class Operand>
        inline const Operand Max(const Operand a, const Operand b)
        {
            return (b < a) ? a : b;
        }
    }

    namespace Render
    {
        // src: PDB 1.10.155 (members, constructors, SetPoint, assignment and their parameters)
        template <class Element>
        class Point
        {
        public:
            Point() {}
            Point(Element x2, Element y2) { SetPoint(x2, y2); }
            Point(const Point& pt) { SetPoint(pt); }

            void SetPoint(Element x2, Element y2)
            {
                x = x2;
                y = y2;
            }

            void SetPoint(const Point& pt) { SetPoint(pt.x, pt.y); }

            const Point& operator=(const Point& pt)
            {
                SetPoint(pt);
                return *this;
            }

            Element x;
            Element y;
        };

        // src: PDB 1.10.155 (members)
        template <class Element>
        class RectData
        {
        public:
            Element x1;
            Element y1;
            Element x2;
            Element y2;
        };

        // src: PDB 1.10.155 (base, methods and their parameters)
        template <class Element>
        class Rect : public RectData<Element>
        {
        public:
            void SetRect(Element l, Element t, Element r, Element b)
            {
                this->x1 = l;
                this->y1 = t;
                this->x2 = r;
                this->y2 = b;
            }

            void SetRect(const Point<Element>& tl, const Point<Element>& bottomRight)
            {
                SetRect(tl.x, tl.y, bottomRight.x, bottomRight.y);
            }

            Point<Element> TopLeft() const { return Point<Element>(this->x1, this->y1); }
            Point<Element> TopRight() const { return Point<Element>(this->x2, this->y1); }
            Point<Element> BottomLeft() const { return Point<Element>(this->x1, this->y2); }
            Point<Element> BottomRight() const { return Point<Element>(this->x2, this->y2); }

            Rect& ExpandToPoint(const Point<Element>& pt) { return ExpandToPoint(pt.x, pt.y); }

            Rect& ExpandToPoint(Element x, Element y)
            {
                this->x1 = Alg::Min<Element>(this->x1, x);
                this->y1 = Alg::Min<Element>(this->y1, y);
                this->x2 = Alg::Max<Element>(this->x2, x);
                this->y2 = Alg::Max<Element>(this->y2, y);
                return *this;
            }
        };

        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix3x4Data
        {
        public:
            Element M[3][4];
        };

        // src: PDB 1.10.155 (base, methods and their parameters)
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            void Transform(Point<Element>* result, const Point<Element>& p) const { *result = Transform(p); }

            // a point of the plane z = 1
            Point<Element> Transform(const Point<Element>& p) const
            {
                Element z = 1;
                return Point<Element>(this->M[0][0] * p.x + this->M[0][1] * p.y + this->M[0][2] * z + this->M[0][3],
                                      this->M[1][0] * p.x + this->M[1][1] * p.y + this->M[1][2] * z + this->M[1][3]);
            }

            void EncloseTransform(Rect<Element>* pr, const Rect<Element>& r) const;
        };

        // The axis-aligned bounds of rectangle r under this transform: its four corners transformed, then enclosed.
        template <>
        void Matrix3x4<float>::EncloseTransform(Rect<float>* pr, const Rect<float>& r) const
        {
            Point<float> topLeft;
            Point<float> topRight;
            Point<float> bottomRight;
            Point<float> bottomLeft;
            Transform(&topLeft, r.TopLeft());
            Transform(&topRight, r.TopRight());
            Transform(&bottomRight, r.BottomRight());
            Transform(&bottomLeft, r.BottomLeft());

            pr->SetRect(topLeft, topLeft);
            pr->ExpandToPoint(topRight);
            pr->ExpandToPoint(bottomRight);
            pr->ExpandToPoint(bottomLeft);
        }
    }
}
}   // namespace ns_Scaleform_Render_Matrix3x4_float_EncloseTransform_GFx_PlayerImpl_2

// @f4 0x1420ffc50  Scaleform/gfx/GFx_PlayerImpl.cpp:3862
namespace ns_Scaleform_GFx_MovieImpl_FillTabableArray {
namespace Scaleform {
class MemoryHeap;
class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++refCount; }
    void Release() const;

private:
    mutable int refCount;
};

template <class T> class Ptr {
public:
    Ptr(T* object) : pointer(object) { if (pointer) pointer->AddRef(); }
    ~Ptr() { if (pointer) pointer->Release(); }
    operator T*() const { return pointer; }

private:
    T* pointer;
};

struct ArrayDefaultPolicy { size_t capacity; };
template <class T, int Stat> struct AllocatorDH {};
template <class T, class Allocator, class Policy> class ArrayDataBase {
public:
    void ResizeNoConstruct(const void* heap, size_t size);
    T* data;
    size_t size;
    Policy policy;
};
template <class T, int Stat, class Policy> class ArrayDH {
public:
    void Clear() { array.ResizeNoConstruct(heap, 0); }
    size_t GetSize() const { return array.size; }

private:
    ArrayDataBase<T, AllocatorDH<T, Stat>, Policy> array;
    MemoryHeap* heap;
};
namespace Alg {
template <class ArrayType, class Less>
void QuickSortSliced(ArrayType&, size_t, size_t, Less);
}

namespace GFx {
class MovieImpl;
class Sprite;
class TabIndexSortFunctor {};
class AutoTabSortFunctor {};
extern TabIndexSortFunctor sf_GFx_PlayerImpl;
extern AutoTabSortFunctor sf_GFx_PlayerImpl_2;
class InteractiveObject : public RefCountNTSImpl {
public:
    struct FillTabableParams;
    bool IsDisplayObjContainer() const { return (flags & 0x200) != 0; }

private:
    char objectData[0x5a];
    uint16_t flags;
};
class DisplayObject : public InteractiveObject {};
class DisplayObjContainer : public DisplayObject {
public:
    void FillTabableArray(InteractiveObject::FillTabableParams*);
};
class Sprite : public DisplayObjContainer {};
class CharacterHandle {
public:
    DisplayObject* ResolveCharacter(MovieImpl*) const;
};
typedef ArrayDH<Ptr<InteractiveObject>, 0x147, ArrayDefaultPolicy> TabableArray;
struct InteractiveObject::FillTabableParams {
    FillTabableParams(TabableArray& tabable, bool include)
        : array(&tabable), indexed(false), filterFlag(false) {
        includeFocusEnabled = include;
    }

    TabableArray* array;
    bool indexed;
    bool includeFocusEnabled;
    bool filterFlag;
    char remainingFields[16];
};
struct FocusGroupDescr {
    enum TabableFlags {
        TabableInitialized = 1,
        TabableIncludesFocusEnabled = 2
    };

    Sprite* GetModalClip(MovieImpl* movie);

    char focusPrefix[8];
    TabableArray tabable;
    char lastFocused[8];
    CharacterHandle* modalClip;
    char focusState[0x19];
    uint8_t tabableFlags;
};

inline Sprite* FocusGroupDescr::GetModalClip(MovieImpl* movie) {
    if (modalClip)
        return Ptr<Sprite>(static_cast<Sprite*>(modalClip->ResolveCharacter(movie)));
    return nullptr;
}
struct ProcessFocusKeyInfo {
    FocusGroupDescr* focusGroup;
    char keyData[0x33];
    bool includeFocusEnabled;
};

class MovieImpl {
protected:
    void FillTabableArray(const ProcessFocusKeyInfo* key);

private:
    struct LevelInfo {
        int level;
        DisplayObjContainer* sprite;
    };
    DisplayObjContainer* const& GetLevelSpriteSlot(size_t levelOffset) const {
        const char* data = reinterpret_cast<const char*>(levels);
        const char* slot = data + levelOffset + offsetof(LevelInfo, sprite);
        return *reinterpret_cast<DisplayObjContainer* const*>(slot);
    }

    char movieData[0x58];
    LevelInfo* levels;
    int levelCount;
};

// src: PC_PDB_2019 0x1420ffc50
void MovieImpl::FillTabableArray(const ProcessFocusKeyInfo* pfocusInfo) {
    FocusGroupDescr* group = pfocusInfo->focusGroup;
    if (pfocusInfo->includeFocusEnabled &&
        (group->tabableFlags & FocusGroupDescr::TabableInitialized) &&
        !(group->tabableFlags & FocusGroupDescr::TabableIncludesFocusEnabled)) {
        group->tabable.Clear();
        group->tabableFlags = 0;
    }
    if (!(group->tabableFlags & FocusGroupDescr::TabableInitialized)) {
        InteractiveObject::FillTabableParams p(group->tabable, pfocusInfo->includeFocusEnabled);
        Sprite* modal = group->GetModalClip(this);
        if (modal) {
            modal->FillTabableArray(&p);
        } else {
            int64_t count = levelCount;
            if (count > 0) {
                size_t levelOffset = sizeof(LevelInfo) * static_cast<size_t>(count) - sizeof(LevelInfo);
                do {
                    DisplayObjContainer* const& sprite = GetLevelSpriteSlot(levelOffset);
                    if (sprite->IsDisplayObjContainer())
                        sprite->FillTabableArray(&p);
                    --count;
                    levelOffset -= sizeof(LevelInfo);
                } while (count > 0);
            }
        }
        TabableArray& tabable = group->tabable;
        if (p.indexed)
            Alg::QuickSortSliced(tabable, 0, tabable.GetSize(), sf_GFx_PlayerImpl);
        else
            Alg::QuickSortSliced(tabable, 0, tabable.GetSize(), sf_GFx_PlayerImpl_2);
        group->tabableFlags = FocusGroupDescr::TabableInitialized;
        if (pfocusInfo->includeFocusEnabled)
            group->tabableFlags |= FocusGroupDescr::TabableIncludesFocusEnabled;
    }
}
}
}
}   // namespace ns_Scaleform_GFx_MovieImpl_FillTabableArray

// @f4 0x1420fff00  Scaleform/gfx/GFx_PlayerImpl.cpp:5405
namespace ns_Scaleform_GFx_MovieImpl_FindExportedResource {
struct Query;
struct Object;

bool Scaleform_GFx_MovieDefImpl_GetExportedResource(Object* object, void* a, void* b, int flag) throw();
bool Scaleform_GFx_MovieDefImpl_DoesDirectlyImport(Object* object, Object* other) throw();

struct MovieDefRootNode;

struct LinkBase
{
    void* unknown;                  // +0x00
    MovieDefRootNode* next;           // +0x08
};

struct MovieDefRootNode : LinkBase
{
    virtual void Slot0();
    void* pad18;
    Object* pDefImpl;       // 0x20
};

class MovieImpl
{
public:
    bool Scaleform_GFx_MovieImpl_FindExportedResource(Object* start, void* a, void* b);

    char pad00[0x70];
    LinkBase list;        // 0x70
};


static MovieDefRootNode* SentinelOf(LinkBase* base) throw()
{
    return static_cast<MovieDefRootNode*>(base);
}

bool MovieImpl::Scaleform_GFx_MovieImpl_FindExportedResource(Object* localDef, void* presBindData, void* symbol)
{
    if (Scaleform_GFx_MovieDefImpl_GetExportedResource(localDef, presBindData, symbol, 0))
        return true;
    Object* best = localDef;
    for (MovieDefRootNode* link = list.next; link != SentinelOf(&list); link = link->next)
    {
        if (link->pDefImpl != localDef && Scaleform_GFx_MovieDefImpl_DoesDirectlyImport(link->pDefImpl, best))
        {
            if (Scaleform_GFx_MovieDefImpl_GetExportedResource(link->pDefImpl, presBindData, symbol, 0))
                return true;
            best = link->pDefImpl;
        }
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_FindExportedResource

// @f4 0x1420fffc0  Scaleform/gfx/GFx_PlayerImpl.cpp:5284
template <class T>
struct ListLink
{
    T* prev;
    T* next;
};

struct Binding : ListLink<Binding>
{
    virtual ~Binding();

    uint64_t unk18;
    const void* key;
    uint64_t unk28;
    uint64_t unk30;
    void* value;
};

struct BindingList
{
    ListLink<Binding> root;

    Binding* GetFirst() const { return root.next; }
    bool IsEnd(const Binding* entry) const { return entry == static_cast<const Binding*>(&root); }
};

struct BindingOwner
{
    uint8_t unk00[0x70];
    BindingList bindings;

    void* Scaleform_GFx_MovieImpl_FindFontManager(const void* key);
};

// Returns the value of the first binding for key that has one.
void* BindingOwner::Scaleform_GFx_MovieImpl_FindFontManager(const void* key)
{
    for (Binding* entry = bindings.GetFirst(); !bindings.IsEnd(entry); entry = entry->next) {
        if (entry->key == key && entry->value)
            return entry->value;
    }
    return 0;
}

// @f4 0x142100000  Scaleform/gfx/GFx_PlayerImpl.cpp:5831
namespace ns_Scaleform_GFx_MovieImpl_FindRegisteredFont {
// Definition record behind an entry. Its flags say what the entry may be used for,
// and the second vtable slot returns the name the entry is looked up under.
struct Font
{
    virtual void* slot0();
    virtual const char* getName();
    char pad_08[0x14];
    uint32_t Flags;
};

// Record an entry hands back to the caller; the definition it searches is behind +0x18.
struct FontResource
{
    char pad_00[0x18];
    Font* pFont;
};

// One slot of the table's array: the value handed to the caller's out pointer, and
// the record returned when the slot matches.
struct FontDesc
{
    void* handle;
    FontResource* record;
};

// Owner of the searched array.
struct MovieImpl
{
    char pad_0000[0x2f98];
    FontDesc* entries;
    uint64_t count;
    FontResource* FindRegisteredFont(const char* name, uint32_t mode, void** out);
};

// Case-insensitive comparison of two names.
int Scaleform_String_CompareNoCase_SF_String(const char* left, const char* right);

// Walks the table's entries and returns the record of the first one whose definition
// both passes the mode filter and answers to the given name. The handle of that entry
// is written through out.
FontResource* MovieImpl::FindRegisteredFont(const char* pfontName, uint32_t matchFontFlags, void** ppsrcMovieDef)
{
    uint64_t count = this->count;

    for (uint64_t i = 0; i < count; ++i)
    {
        Font* definition = entries[i].record->pFont;
        if ((definition->Flags & (((matchFontFlags & 0x300) ? 0x300 : 0) | (matchFontFlags & 0x10) | 3)) == (matchFontFlags & 0x313) &&
            Scaleform_String_CompareNoCase_SF_String(definition->getName(), pfontName) == 0)
        {
            *ppsrcMovieDef = entries[i].handle;
            return entries[i].record;
        }
    }

    return 0;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_FindRegisteredFont

// @f4 0x1421000e0  Scaleform/gfx/GFx_PlayerImpl.cpp:4958
namespace ns_Scaleform_GFx_MovieImpl_ForceCollectGarbage {
// Scaleform_GFx_MovieImpl_ForceCollectGarbage: calls virtual function 9 of the object held at +0x18.
// src: reasoned (name unknown)
class ASMovieRootBase {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();  // 48
};

struct MovieImpl {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    ASMovieRootBase* inner;  // 18

    void Scaleform_GFx_MovieImpl_ForceCollectGarbage();
};

void MovieImpl::Scaleform_GFx_MovieImpl_ForceCollectGarbage()
{
    inner->Unk09();
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ForceCollectGarbage

// @f4 0x1421000f0  Scaleform/gfx/GFx_PlayerImpl.cpp:5726
namespace ns_Scaleform_GFx_MovieImpl_ForceUpdateImages {
struct MovieImpl;

struct Context
{
	char data[0x110];
};

struct MovieImpl
{
	char pad00[0x2fe0];
	Context k2fe0;
	unsigned char u30f0;
};

unsigned __int64 Scaleform_Render_ContextImpl_Context_ForceUpdateImages(void*);

void Scaleform_GFx_MovieImpl_ForceUpdateImages(MovieImpl* apThis)
{
	unsigned __int64 k2fe02 = Scaleform_Render_ContextImpl_Context_ForceUpdateImages(&apThis->k2fe0);
	unsigned __int64 v0 = k2fe02;
	++apThis->u30f0;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ForceUpdateImages

// @f4 0x142100140  Scaleform/kernel/sf_hash.h:172
extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
}

void Scaleform_HashsetCachedEntry_Free_StateBagImpl(void* param) {
    void* sub_ptr = *(void**)((uint8_t*)param + 0x10);
    if (sub_ptr != nullptr) {
        Scaleform_RefCountImpl_Release(sub_ptr);
    }
    *(uint64_t*)param = 0xFFFFFFFFFFFFFFFE;
}

// @f4 0x142100170  Scaleform/kernel/sf_hash.h:172
extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
}

void Scaleform_HashsetCachedEntry_Free_Font(void* param) {
    void* sub_ptr = *(void**)((uint8_t*)param + 0x10);
    if (sub_ptr != nullptr) {
        Scaleform_RefCountImpl_Release(sub_ptr);
    }
    *(uint64_t*)param = 0xFFFFFFFFFFFFFFFE;
}

// @f4 0x142100350  Scaleform/gfx/gfx_player.h:1681
namespace ns_Scaleform_GFx_StateBag_GetAccelerometerInterface {
class StateBag {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t Scaleform_GFx_StateBag_GetAccelerometerInterface(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<StateBag*>(arg1)->Invoke(10);
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    return arg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetAccelerometerInterface

// @f4 0x1421003a0  Scaleform/gfx/GFx_PlayerImpl.h:779
namespace ns_Scaleform_GFx_MovieImpl_GetBackgroundAlpha {
extern const float real_437f0000;

struct MovieImpl  // src: PDB 1.10.155
{
    char pad[0x21cb];
    unsigned char alpha;  // BackgroundColor.Channels.Alpha
};

// src: PDB 1.10.155 Scaleform::GFx::MovieImpl::GetBackgroundAlpha
float Scaleform_GFx_MovieImpl_GetBackgroundAlpha(MovieImpl* thisPtr)
{
    return (float)thisPtr->alpha / real_437f0000;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetBackgroundAlpha

// @f4 0x1421003c0  Scaleform/gfx/GFx_MovieDef.h:1113
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* Scaleform_GFx_LoadStates_GetBindStates(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}

// @f4 0x1421003d0  Scaleform/kernel/sf_hash.h:162
// Answers the block's secondary link.
void* Scaleform_HashsetCachedEntry_GetCachedHash_StateBagImpl(void** block)
{
    return block[1];
}

// @f4 0x1421003e0  Scaleform/kernel/sf_hash.h:162
// Answers the block's secondary link.
void* Scaleform_HashsetCachedEntry_GetCachedHash_Ptr(void** block)
{
    return block[1];
}

// @f4 0x1421003f0  Scaleform/kernel/sf_array.h:100
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* Scaleform_ArrayDataBase_GetCapacity_DisplayObject(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}

// @f4 0x142100400  Scaleform/kernel/sf_array.h:100
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* Scaleform_ArrayDataBase_GetCapacity_FontDesc(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}

// @f4 0x142100410  Scaleform/kernel/sf_array.h:100
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* Scaleform_ArrayDataBase_GetCapacity_IndirectTransPair(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}

// @f4 0x142100420  Scaleform/kernel/sf_array.h:100
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* Scaleform_ArrayDataBase_GetCapacity_MDKillListEntry(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}

// @f4 0x142100430  Scaleform/kernel/sf_array.h:100
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* Scaleform_ArrayDataBase_GetCapacity_ASIntervalTimerIntf(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}

// @f4 0x142100440  Scaleform/kernel/sf_array.h:100
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* Scaleform_ArrayDataBase_GetCapacity_Ptr_InteractiveObject(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}

// @f4 0x142100450  Scaleform/kernel/sf_array.h:100
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* Scaleform_ArrayDataBase_GetCapacity_InteractiveObject_327(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}

// @f4 0x142100460  Scaleform/render/Render_Context.h:301
namespace ns_Scaleform_Render_ContextImpl_Entry_GetChange {
struct Entry
{
    uint64_t value; // 0x00
    uint64_t GetChange() const;
};

// Returns the 64-bit field at offset 0x0.
uint64_t Entry::GetChange() const
{
    return value;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Entry_GetChange

// @f4 0x142100470  Scaleform/gfx/GFx_PlayerImpl.h:686
namespace ns_Scaleform_GFx_MovieImpl_GetControllerCount {
struct MovieImpl {
    char m_pad[0x2224];
    int m_value;
};

int Scaleform_GFx_MovieImpl_GetControllerCount(MovieImpl* self) { return self->m_value; }
}   // namespace ns_Scaleform_GFx_MovieImpl_GetControllerCount

// @f4 0x142100480  Scaleform/gfx/GFx_PlayerImpl.cpp:3855
// Reasoned: byte i of the 16-byte table at 0x2f54 (0 out of range).
struct Scaleform_GFx_MovieImpl_GetControllerFocusGroup_Object
{
    uint32_t Scaleform_GFx_MovieImpl_GetControllerFocusGroup(uint32_t index) const;

    uint8_t unk0000[0x2f54];
    uint8_t table[16]; // 0x2f54
};

uint32_t Scaleform_GFx_MovieImpl_GetControllerFocusGroup_Object::Scaleform_GFx_MovieImpl_GetControllerFocusGroup(uint32_t index) const
{
    if (index >= 16)
        return 0;
    return table[index];
}

// @f4 0x1421004a0  Scaleform/gfx/GFx_PlayerImpl.cpp:4383
namespace ns_Scaleform_GFx_MovieImpl_GetControllerMaskByFocusGroup {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    char pad0000[0x2f54];
    unsigned char FocusGroupIndexes[16];    // 0x2f54

    unsigned long GetControllerMaskByFocusGroup(unsigned int focusGroupIndex);
};

// src: PC_PDB_2019 0x1421004a0
unsigned long MovieImpl::GetControllerMaskByFocusGroup(unsigned int focusGroupIndex)
{
    unsigned long mask = 0;
    unsigned long bit = 1;
    for (unsigned int i = 0; i < 16; ++i)
    {
        if (FocusGroupIndexes[i] == focusGroupIndex)
            mask |= bit;
        bit <<= 1;
    }
    return mask;
}

} }
}   // namespace ns_Scaleform_GFx_MovieImpl_GetControllerMaskByFocusGroup

// @f4 0x142100500  Scaleform/gfx/GFx_PlayerImpl.cpp:3397
namespace ns_Scaleform_GFx_MovieImpl_GetCurrentFrame {
// Hands out a value.  src: reasoned name
struct InteractiveObject {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual void Unknown58();
    virtual void Unknown59();
    virtual void Unknown60();
    virtual void Unknown61();
    virtual void Unknown62();
    virtual void Unknown63();
    virtual void Unknown64();
    virtual void Unknown65();
    virtual void Unknown66();
    virtual void Unknown67();
    virtual void Unknown68();
    virtual void Unknown69();
    virtual void Unknown70();
    virtual void Unknown71();
    virtual void Unknown72();
    virtual void Unknown73();
    virtual void Unknown74();
    virtual void Unknown75();
    virtual void Unknown76();
    virtual void Unknown77();
    virtual void Unknown78();
    virtual void Unknown79();
    virtual void Unknown80();
    virtual void Unknown81();
    virtual void Unknown82();
    virtual void Unknown83();
    virtual void Unknown84();
    virtual void Unknown85();
    virtual void Unknown86();
    virtual void Unknown87();
    virtual void Unknown88();
    virtual void Unknown89();
    virtual void Unknown90();
    virtual void Unknown91();
    virtual void Unknown92();
    virtual void Unknown93();
    virtual void Unknown94();
    virtual void Unknown95();
    virtual void Unknown96();
    virtual void Unknown97();
    virtual void Unknown98();
    virtual void Unknown99();
    virtual void Unknown100();
    virtual void Unknown101();
    virtual void Unknown102();
    virtual void Unknown103();
    virtual void Unknown104();
    virtual void Unknown105();
    virtual void Unknown106();
    virtual void* Get() = 0;  // vtable +0x358
};

// An object with an optional part at +0x50.  src: reasoned name
struct MovieImpl {
    char unknown000[0x50];
    InteractiveObject* part;

    void* Scaleform_GFx_MovieImpl_GetCurrentFrame();
};

// The part's value, or null when there is no part.
void* MovieImpl::Scaleform_GFx_MovieImpl_GetCurrentFrame()
{
    return part ? part->Get() : 0;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetCurrentFrame

// @f4 0x142100520  Scaleform/gfx/GFx_Input.h:399
namespace ns_Scaleform_GFx_MouseState_GetCursorType {
struct MouseState
{
    uint8_t unk00[0x44];
    uint32_t value; // 0x44
    uint32_t GetCursorType() const;
};

// Returns the 32-bit field at offset 0x44.
uint32_t MouseState::GetCursorType() const
{
    return value;
}
}   // namespace ns_Scaleform_GFx_MouseState_GetCursorType

// @f4 0x142100530  Scaleform/gfx/GFx_LoaderImpl.h:280
// mov rax, qword ptr [rcx + 0x20]. // src: reasoned name

void* Scaleform_GFx_StateBagImpl_GetDelegate(void* self, void* a2)
{
    return *(void**)((char*)self + 0x20);
}

// @f4 0x142100540  Scaleform/gfx/GFx_DisplayObject.h:271
namespace ns_Scaleform_GFx_DisplayObjectBase_GetDepth {
struct DisplayObjectBase
{
    uint8_t unk00[0x2C];
    uint32_t value; // 0x2C
    uint32_t GetDepth() const;
};

// Returns the 32-bit field at offset 0x2C.
uint32_t DisplayObjectBase::GetDepth() const
{
    return value;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetDepth

// @f4 0x142100550  Scaleform/gfx/GFx_PlayerImpl.cpp:4856
// Reports the dirty flag and optionally clears it.
// src: PC_PDB_2019 0x142100550

struct DirtyFlagImpl {
    char reserved[0x2f80];        // 0x0000
    unsigned int Flags;           // 0x2f80
    char reserved2[0x5c];         // 0x2f84
    unsigned int RenderContext;   // 0x2fe0
};

extern "C" bool Scaleform_Render_ContextImpl_Context_HasChanges(void* context);

bool Scaleform_GFx_MovieImpl_GetDirtyFlag(DirtyFlagImpl* self, bool doReset)
{
    bool dirtyBit = (self->Flags >> 10) & 1u;
    bool dirty = dirtyBit || Scaleform_Render_ContextImpl_Context_HasChanges(&self->RenderContext);
    if (doReset)
        self->Flags &= ~0x400u;
    return dirty;
}

// @f4 0x1421005a0  Scaleform/gfx/GFx_PlayerImpl.h:793
namespace ns_Scaleform_GFx_MovieImpl_GetDisplayHandle {
struct MovieImpl { char m_pad[1]; };
MovieImpl* Scaleform_GFx_MovieImpl_GetDisplayHandle(MovieImpl* self) { return (MovieImpl*)(self + 0x90); }
}   // namespace ns_Scaleform_GFx_MovieImpl_GetDisplayHandle

// @f4 0x1421005b0  Scaleform/gfx/GFx_PlayerImpl.cpp:2217
namespace ns_Scaleform_GFx_MovieImpl_GetDragState {
namespace Scaleform {
namespace Render {

template <class T>
class Point
{
public:
	Point& operator=(const Point& pt)
	{
		SetPoint(pt.x, pt.y);
		return *this;
	}

	void SetPoint(T _x, T _y)
	{
		x = _x;
		y = _y;
	}

	T x;
	T y;
};

}

namespace GFx {

class InteractiveObject;

class MovieImpl
{
public:
	class DragState
	{
	public:
		InteractiveObject* pCharacter;
		InteractiveObject* pTopmostEntity;
		bool LockCenter;
		bool Bound;
		Render::Point<float> BoundLT;
		Render::Point<float> BoundRB;
		Render::Point<float> CenterDelta;
		unsigned MouseIndex;
	};

	void GetDragState(unsigned mouseIndex, DragState* st);

	char Pad0[0x28c8];
	DragState CurrentDragStates[6];
};

// src: PC_PDB_2019 0x1421005b0
void MovieImpl::GetDragState(unsigned mouseIndex, DragState* st)
{
	*st = CurrentDragStates[mouseIndex];
}

}
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetDragState

// @f4 0x142100650  Scaleform/gfx/GFx_PlayerImpl.h:646
namespace ns_Scaleform_GFx_MovieImpl_GetDraggingCharacter {
struct Entry {
    void* value;     // 00
    void* unk08[5];
};

struct MovieImpl {
    char unk000[0x28c8];
    Entry entries[1];  // 28c8
    void* GetDraggingCharacter(unsigned int i) const;
};

// src: reasoned; the first pointer of 48-byte entry i. Name unknown.
void* MovieImpl::GetDraggingCharacter(unsigned int mouseIndex) const
{
    return entries[mouseIndex].value;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetDraggingCharacter

// @f4 0x142100670  Scaleform/gfx/GFx_PlayerImpl.cpp:5429
namespace ns_Scaleform_GFx_MovieImpl_GetDrawableImageContext {
struct MemoryHeap {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* Allocate(uint32_t size, uint32_t align);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct MovieImpl {
    uint8_t unk00[0x2fe0];
    uint8_t unk2fe0[0x118];
    void* unk30f8;
    void* unk3100;
    void* GetDrawableImageContext();
};

void* Scaleform_Render_DrawableImageContext_ctor(void* block, void* source, void* arg, void* out);
void Scaleform_RefCountImpl_Release(void* ptr);

void* MovieImpl::GetDrawableImageContext()
{
    void* cached = unk30f8;
    if (cached != 0)
        return cached;

    MemoryHeap* allocator = Scaleform_Memory_pGlobalHeap;
    void* block = allocator->Allocate(0x1c0, 0);
    if (block != 0)
    {
        void* out[4] = { 0, 0, 0, 0 };
        cached = Scaleform_Render_DrawableImageContext_ctor(block, &unk2fe0, unk3100, out);
    }
    else
    {
        cached = 0;
    }

    if (unk30f8 != 0)
        Scaleform_RefCountImpl_Release(unk30f8);

    unk30f8 = cached;
    return cached;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetDrawableImageContext

// @f4 0x142100700  Scaleform/gfx/GFx_PlayerImpl.h:763
struct EntryMetadata
{
    uint64_t ownerId;
    uint16_t kind;
    uint16_t flags;
};

struct MetadataTable
{
    uint8_t header[0x28];
    EntryMetadata* const* Entries() const
    {
        return reinterpret_cast<EntryMetadata* const*>(header + sizeof(header));
    }
};

struct Page
{
    uint8_t header[0x20];
    MetadataTable* metadata;
};

struct PagedObject
{
    uint8_t state[0x88];
    const uint8_t* entry;
};

uint32_t Scaleform_GFx_MovieImpl_GetEdgeAAMode(const PagedObject* object)
{
    const size_t pageSize = 4096;
    const ptrdiff_t firstEntryOffset = 0x38;
    const ptrdiff_t entrySize = 0x38;
    const uintptr_t entryAddress = reinterpret_cast<uintptr_t>(object->entry);
    const uintptr_t pageAddress = entryAddress & ~(pageSize - 1);
    const Page* page = reinterpret_cast<const Page*>(pageAddress);
    const ptrdiff_t entryOffset = entryAddress - pageAddress - firstEntryOffset;
    const uint32_t index = static_cast<uint32_t>(entryOffset / entrySize);
    return page->metadata->Entries()[index]->flags & 0xc;
}

// @f4 0x142100750  Scaleform/render/Render_Context.h:799
namespace ns_Scaleform_Render_ContextImpl_Context_GetFinalizedFrameId {
struct Context {
    char m_pad_0x0[0x108];
    void* m_value;
};

void* Scaleform_Render_ContextImpl_Context_GetFinalizedFrameId(Context* self) { return self->m_value; }
}   // namespace ns_Scaleform_Render_ContextImpl_Context_GetFinalizedFrameId

// @f4 0x142100760  Scaleform/kernel/sf_list.h:145
// Answers the block's secondary link.
void* Scaleform_List_GetFirst_DrawingContext(void** block)
{
    return block[1];
}

// @f4 0x142100770  Scaleform/gfx/GFx_PlayerImpl.h:1045
struct Scaleform_GFx_MovieImpl_GetFocusGroup_GFx_PlayerImpl_Context
{
    uint8_t unk00[0x2f54];
    uint8_t unk2f54;
};

extern "C" uint64_t Scaleform_GFx_MovieImpl_GetFocusGroup_GFx_PlayerImpl(Scaleform_GFx_MovieImpl_GetFocusGroup_GFx_PlayerImpl_Context* self, uint32_t edx)
{
    uintptr_t base = reinterpret_cast<uintptr_t>(self);
    uint8_t b = *(uint8_t*)(base + edx + 0x2f54);

    uint64_t rdx = static_cast<uint64_t>(b);
    uint64_t rax = (rdx + rdx * 2) << 5;
    rax = rax + 0x2950;
    rax = rax + reinterpret_cast<uintptr_t>(self);

    return rax;
}

// @f4 0x142100790  Scaleform/gfx/GFx_FontResource.h:578
// mov rax, qword ptr [rcx + 0x18]. // src: reasoned name

void* Scaleform_GFx_FontResource_GetFont(void* self, void* a2)
{
    return *(void**)((char*)self + 0x18);
}

// @f4 0x1421007a0  Scaleform/render/Render_Font.h:300
namespace ns_Scaleform_Render_Font_GetFontFlags {
struct Font
{
    uint8_t unk00[0x1C];
    uint32_t Flags; // 0x1C
    uint32_t GetFontFlags() const;
};

// Returns the 32-bit field at offset 0x1C.
uint32_t Font::GetFontFlags() const
{
    return Flags;
}
}   // namespace ns_Scaleform_Render_Font_GetFontFlags

// @f4 0x1421007b0  Scaleform/render/Render_Context.h:793
namespace ns_Scaleform_Render_ContextImpl_Context_GetFrameId {
// Scaleform_Render_ContextImpl_Context_GetFrameId: returns the pointer held at offset 0xE8 of the object.

struct Context
{
    void* unk00; // 0x00
    void* unk08; // 0x08
    void* unk10; // 0x10
    void* unk18; // 0x18
    void* unk20; // 0x20
    void* unk28; // 0x28
    void* unk30; // 0x30
    void* unk38; // 0x38
    void* unk40; // 0x40
    void* unk48; // 0x48
    void* unk50; // 0x50
    void* unk58; // 0x58
    void* unk60; // 0x60
    void* unk68; // 0x68
    void* unk70; // 0x70
    void* unk78; // 0x78
    void* unk80; // 0x80
    void* unk88; // 0x88
    void* unk90; // 0x90
    void* unk98; // 0x98
    void* unkA0; // 0xA0
    void* unkA8; // 0xA8
    void* unkB0; // 0xB0
    void* unkB8; // 0xB8
    void* unkC0; // 0xC0
    void* unkC8; // 0xC8
    void* unkD0; // 0xD0
    void* unkD8; // 0xD8
    void* unkE0; // 0xE0
    void* fieldE8; // 0xE8
    void* GetFrameId();
};

void* Context::GetFrameId()
{
    return fieldE8;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_GetFrameId

// @f4 0x1421007c0  Scaleform/gfx/GFx_MovieDef.h:853
namespace ns_Scaleform_GFx_MovieDataDef_GetFrameRectInTwips {

struct LoadTaskData {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t TagMemAllocator_pCurrent;  // 10
    uint64_t TagMemAllocator_BytesLeft;  // 18
    uint64_t TagMemAllocator_pAllocations;  // 20
    uint64_t TagMemAllocator_pHeap;  // 28
    uint64_t pPathAllocator;  // 30
    uint64_t pHeap;  // 38
    uint64_t pImageHeap;  // 40
    uint64_t FileURL;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    Part part;  // 60
};

struct MovieDataDef {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t pLib;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t mResourceKey_pKeyInterface;  // 28
    uint64_t mResourceKey_hKeyData;  // 30
    uint64_t unk38;  // 38
    LoadTaskData* inner;  // 40

    Part* Scaleform_GFx_MovieDataDef_GetFrameRectInTwips();
};

Part* MovieDataDef::Scaleform_GFx_MovieDataDef_GetFrameRectInTwips()
{
    return &inner->part;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetFrameRectInTwips

// @f4 0x1421007d0  Scaleform/gfx/GFx_MovieDef.h:1482
uint64_t Scaleform_GFx_MovieDefImpl_GetFrameRectInTwips(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x40);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x60);
    *reinterpret_cast<uint32_t*>(arg2) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value3 + 0x64);
    *reinterpret_cast<uint32_t*>(arg2 + 0x4) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(value3 + 0x68);
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(value3 + 0x6c);
    *reinterpret_cast<uint32_t*>(arg2 + 0xc) = value10;
    return arg2;
}

// @f4 0x142100800  Scaleform/gfx/GFx_Input.h:223
// lea rax, [rcx + 8]. // src: reasoned name

void* Scaleform_GFx_InputEventsQueueEntry_GetGamePadAnalogEntry_GFx_PlayerImpl(void* self)
{
    return (char*)self + 8;
}

// @f4 0x142100810  Scaleform/gfx/GFx_Input.h:229
// lea rax, [rcx + 8]. // src: reasoned name

void* Scaleform_GFx_InputEventsQueueEntry_GetGeolocationEntry_GFx_PlayerImpl(void* self)
{
    return (char*)self + 8;
}

// @f4 0x142100820  Scaleform/gfx/gfx_player.h:1707
namespace ns_Scaleform_GFx_StateBag_GetGeolocationInterface {
class StateBag {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t Scaleform_GFx_StateBag_GetGeolocationInterface(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<StateBag*>(arg1)->Invoke(11);
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    return arg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetGeolocationInterface

// @f4 0x142100850  Scaleform/gfx/GFx_PlayerImpl.h:905
// mov rax, qword ptr [rcx + 0x40]. // src: reasoned name

void* Scaleform_GFx_MovieImpl_GetHeap(void* self, void* a2)
{
    return *(void**)((char*)self + 0x40);
}

// @f4 0x142100860  Scaleform/gfx/GFx_PlayerImpl.cpp:4844
struct ShadowSettings {
    ShadowSettings() : flags(0) {}

    uint32_t values[10];
    uint16_t flags;
    uint16_t unk2a;
};

struct ShadowState {
    void Scaleform_GFx_MovieImpl_GetIMECandidateListStyle(ShadowSettings* out);

    uint8_t unk0000[0x2f88];
    ShadowSettings* settings;
};

// Copies the active shadow settings (or the defaults).
void ShadowState::Scaleform_GFx_MovieImpl_GetIMECandidateListStyle(ShadowSettings* out) {
    if (!settings) {
        *out = ShadowSettings();
    } else {
        *out = *settings;
    }
}

// @f4 0x142100920  Scaleform/gfx/ime/GFx_IMEManager.h:470
namespace ns_Scaleform_GFx_StateBag_GetIMEManager {
class StateBag {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t GetStateAddRef(uint32_t) = 0;
};

uint64_t Scaleform_GFx_StateBag_GetIMEManager(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<StateBag*>(arg1)->GetStateAddRef(0x1b);
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    return arg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetIMEManager

// @f4 0x142100940  Scaleform/gfx/GFx_ImageCreator.h:205
namespace ns_Scaleform_GFx_StateBag_GetImageFileHandlerRegistry {
class StateBag {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t Scaleform_GFx_StateBag_GetImageFileHandlerRegistry(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<StateBag*>(arg1)->Invoke(15);
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    return arg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetImageFileHandlerRegistry

// @f4 0x142100c70  Scaleform/render/Render_Matrix3x4.h:852
namespace ns_Scaleform_Render_Matrix3x4_float_GetInverse {
// src: PC_PDB_2019 0x142100c70 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        template <class Element>
        class Matrix3x4Data;

        // src: PDB 1.10.155 (member). The float form's rows start on a 16-byte boundary, as the library declares it for
        // its SIMD builds.
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set, SetIdentity, Clear,
        // Tx / Ty / Tz, GetInverse)
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            Matrix3x4() { SetIdentity(); }
            Matrix3x4(const Matrix3x4& mat) { *this = mat; }
            Matrix3x4(Element v1, Element v2, Element v3, Element v4, Element v5, Element v6, Element v7, Element v8,
                      Element v9, Element v10, Element v11, Element v12)
            {
                this->M[0][0] = v1;
                this->M[0][1] = v2;
                this->M[0][2] = v3;
                this->M[0][3] = v4;
                this->M[1][0] = v5;
                this->M[1][1] = v6;
                this->M[1][2] = v7;
                this->M[1][3] = v8;
                this->M[2][0] = v9;
                this->M[2][1] = v10;
                this->M[2][2] = v11;
                this->M[2][3] = v12;
            }

            const Matrix3x4& operator=(const Matrix3x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix3x4& mat) { Set(&mat.M[0][0], 12); }
            void Clear() { memset(this->M, 0, sizeof(this->M)); }

            void SetIdentity()
            {
                Clear();
                this->M[0][0] = 1;
                this->M[1][1] = 1;
                this->M[2][2] = 1;
            }

            Element& Tx() { return this->M[0][3]; }
            Element& Ty() { return this->M[1][3]; }
            Element& Tz() { return this->M[2][3]; }
            const Element& Tx() const { return this->M[0][3]; }
            const Element& Ty() const { return this->M[1][3]; }
            const Element& Tz() const { return this->M[2][3]; }

            Matrix3x4 GetInverse() const;
        };

        // The inverse by cofactors of the 3 x 4 matrix taken as a 4 x 4 one whose last row is 0 0 0 1: the 2x2
        // determinants of the lower rows give the first column's cofactors and the determinant; those of other row
        // pairs give the rest. A matrix that cannot be inverted gives the identity with the translation negated.
        template <>
        Matrix3x4<float> Matrix3x4<float>::GetInverse() const
        {
            float a00 = M[0][0], a01 = M[0][1], a02 = M[0][2], a03 = M[0][3];
            float a10 = M[1][0], a11 = M[1][1], a12 = M[1][2], a13 = M[1][3];
            float a20 = M[2][0], a21 = M[2][1], a22 = M[2][2], a23 = M[2][3];
            float a30 = 0, a31 = 0, a32 = 0, a33 = 1;

            float pair0 = a20 * a31 - a21 * a30;
            float pair1 = a20 * a32 - a22 * a30;
            float pair2 = a20 * a33 - a23 * a30;
            float pair3 = a21 * a32 - a22 * a31;
            float pair4 = a21 * a33 - a23 * a31;
            float pair5 = a22 * a33 - a23 * a32;

            float c00 = +(pair5 * a11 - pair4 * a12 + pair3 * a13);
            float c10 = -(pair5 * a10 - pair2 * a12 + pair1 * a13);
            float c20 = +(pair4 * a10 - pair2 * a11 + pair0 * a13);
            float c30 = -(pair3 * a10 - pair1 * a11 + pair0 * a12);

            float determinant = (c00 * a00 + c10 * a01 + c20 * a02 + c30 * a03);
            if (determinant == 0)
            {
                Matrix3x4<float> tmp;
                tmp.Tx() = -Tx();
                tmp.Ty() = -Ty();
                tmp.Tz() = -Tz();
                return tmp;
            }
            float scale = 1 / determinant;

            float r00 = c00 * scale;
            float r10 = c10 * scale;
            float r20 = c20 * scale;

            float r01 = -(pair5 * a01 - pair4 * a02 + pair3 * a03) * scale;
            float r11 = +(pair5 * a00 - pair2 * a02 + pair1 * a03) * scale;
            float r21 = -(pair4 * a00 - pair2 * a01 + pair0 * a03) * scale;

            pair0 = a10 * a31 - a11 * a30;
            pair1 = a10 * a32 - a12 * a30;
            pair2 = a10 * a33 - a13 * a30;
            pair3 = a11 * a32 - a12 * a31;
            pair4 = a11 * a33 - a13 * a31;
            pair5 = a12 * a33 - a13 * a32;

            float r02 = +(pair5 * a01 - pair4 * a02 + pair3 * a03) * scale;
            float r12 = -(pair5 * a00 - pair2 * a02 + pair1 * a03) * scale;
            float r22 = +(pair4 * a00 - pair2 * a01 + pair0 * a03) * scale;

            pair0 = a21 * a10 - a20 * a11;
            pair1 = a22 * a10 - a20 * a12;
            pair2 = a23 * a10 - a20 * a13;
            pair3 = a22 * a11 - a21 * a12;
            pair4 = a23 * a11 - a21 * a13;
            pair5 = a23 * a12 - a22 * a13;

            float r03 = -(pair5 * a01 - pair4 * a02 + pair3 * a03) * scale;
            float r13 = +(pair5 * a00 - pair2 * a02 + pair1 * a03) * scale;
            float r23 = -(pair4 * a00 - pair2 * a01 + pair0 * a03) * scale;

            return Matrix3x4<float>(r00, r01, r02, r03, r10, r11, r12, r13, r20, r21, r22, r23);
        }
    }
}
}   // namespace ns_Scaleform_Render_Matrix3x4_float_GetInverse

// @f4 0x1421011f0  Scaleform/gfx/GFx_DisplayObject.h:441
namespace ns_Scaleform_GFx_DisplayObjectBase_GetLevelMatrix_GFx_PlayerImpl {
struct Arg1;

#pragma pack(push, 1)
struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
	unsigned int u1c;
};
#pragma pack(pop)

void Scaleform_GFx_DisplayObjectBase_GetLevelMatrix_Render();

Arg1* Scaleform_GFx_DisplayObjectBase_GetLevelMatrix_GFx_PlayerImpl(void*, Arg1* apArg1)
{
	apArg1->u0 = 0x3f800000;
	apArg1->u8 = 0;
	apArg1->u10 = 0;
	apArg1->u1c = 0;
	apArg1->u14 = 0x3f800000;
	Scaleform_GFx_DisplayObjectBase_GetLevelMatrix_Render();
	return apArg1;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetLevelMatrix_GFx_PlayerImpl

// @f4 0x142101230  Scaleform/gfx/GFx_PlayerImpl.cpp:742
extern "C" void Scaleform_String_Clear(void* argument);
extern "C" void Scaleform_String_operator_assign_char(void* argument, void* value);
extern "C" bool Scaleform_GFx_URLBuilder_ExtractFilePath(void* argument);

// The producer object whose twelfth virtual supplies the value.
// src: reasoned name
struct Producer {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void* GetValue();  // vtable slot 12 (+0x60)
};

// The owner: a producer at +0x48 and a guard pointer at +0x50.
// src: reasoned name
struct Submitter {
    char pad0[0x48];
    Producer* producer;  // +0x48
    void* guard;         // +0x50
};

// Submits the producer's value, reporting failure when the guard is missing.
// src: reasoned name
bool Submit(Submitter* self, void* argument)
{
    if (self->guard == NULL) {
        Scaleform_String_Clear(argument);
        return false;
    }
    Producer* producer = self->producer;
    void* value = producer->GetValue();
    Scaleform_String_operator_assign_char(argument, value);
    if (!Scaleform_GFx_URLBuilder_ExtractFilePath(argument)) {
        Scaleform_String_Clear(argument);
        return false;
    }
    return true;
}

// @f4 0x1421012e0  Scaleform/gfx/GFx_PlayerImpl.cpp:5297
namespace ns_Scaleform_GFx_FocusGroupDescr_GetModalClip {
struct FocusGroupDescr;
struct Sprite;

struct FocusGroupDescr
{
    uint8_t unknown000[0x30];
    void* ModalClip;
    Sprite* GetModalClip(void* entry);
};

struct Sprite
{
    uint8_t unknown000[0x8];
    int unknown008;
};

void Scaleform_RefCountNTSImpl_Release(Sprite*);  // Scaleform::RefCountNTSImpl::Release (src: PDB 1.10.155)
Sprite* Scaleform_GFx_CharacterHandle_ResolveCharacter(void*, void*);  // Scaleform::GFx::CharacterHandle::ResolveCharacter (src: PDB 1.10.155)

Sprite* FocusGroupDescr::GetModalClip(void* proot)
{
    Sprite* entry2;

    if (ModalClip != NULL)
    {
        entry2 = Scaleform_GFx_CharacterHandle_ResolveCharacter(ModalClip, proot);
        if (entry2 != NULL)
        {
            entry2->unknown008 = entry2->unknown008 + 1;
            Scaleform_RefCountNTSImpl_Release(entry2);
            return entry2;
        }
    }
    return NULL;
}
}   // namespace ns_Scaleform_GFx_FocusGroupDescr_GetModalClip

// @f4 0x142101320  Scaleform/gfx/GFx_PlayerImpl.cpp:4377
namespace ns_Scaleform_GFx_MovieImpl_GetModalClip {
uint64_t Scaleform_GFx_CharacterHandle_ResolveCharacter(uint64_t, uint64_t);
void Scaleform_RefCountNTSImpl_Release(uint64_t);

int64_t Scaleform_GFx_MovieImpl_GetModalClip(int64_t self,uint64_t controllerIdx)

{
  int64_t value1;

  value1 = *(int64_t *)
           ((uint64_t)*(uint8_t *)((controllerIdx & 0xffffffff) + 0x2f54 + self) * 0x60 + 0x2980 +
           self);
  if (value1 != 0) {
    value1 = Scaleform_GFx_CharacterHandle_ResolveCharacter((uint64_t)(value1),(uint64_t)(self));
    if (value1 != 0) {
      *(int *)(value1 + 8) = *(int *)(value1 + 8) + 1;
      Scaleform_RefCountNTSImpl_Release((uint64_t)(value1));
      return value1;
    }
  }
  return 0;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetModalClip

// @f4 0x142101380  Scaleform/gfx/GFx_PlayerImpl.h:678
namespace ns_Scaleform_GFx_MovieImpl_GetMouseCursorCount {
struct MovieImpl {
    char m_pad[0x2220];
    int m_value;
};

int Scaleform_GFx_MovieImpl_GetMouseCursorCount(MovieImpl* self) { return self->m_value; }
}   // namespace ns_Scaleform_GFx_MovieImpl_GetMouseCursorCount

// @f4 0x142101390  Scaleform/gfx/GFx_Input.h:211
// lea rax, [rcx + 8]. // src: reasoned name

void* Scaleform_GFx_InputEventsQueueEntry_GetMouseEntry(void* self)
{
    return (char*)self + 8;
}

// @f4 0x1421013a0  Scaleform/gfx/GFx_PlayerImpl.cpp:3247
namespace ns_Scaleform_GFx_MovieImpl_GetMouseState {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::GetMouseState
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Input.h, MouseState::GetLastPosition / GetButtonsState
// src: Scaleform GFx 4.3.28, Src/Render/Render_Twips.h, TwipsToPixels(float)
// src: PC_PDB_2019 0x1421013a0

namespace Scaleform { namespace GFx {

template<class T>
class Point
{
public:
    T x;
    T y;
    inline Point() { }
    inline Point(T x2, T y2) { x = x2; y = y2; }
    inline Point(const Point<T>& pt) { x = pt.x; y = pt.y; }
};
typedef Point<float> PointF;

class MouseState
{
public:
    char pad0[0x30];
    unsigned CurButtonsState;
    char pad1[4];
    PointF LastPosition;
    char pad2[80 - 0x40];

    PointF GetLastPosition() const
    {
        return LastPosition;
    }
    unsigned GetButtonsState() const { return CurButtonsState; }
};

namespace Render {
template <class T> T TwipsToPixels(T x);
template <> inline float TwipsToPixels(float x) { return x * 0.05f; }
}

class MovieImpl
{
public:
    char p0[0xd8];
    float ViewScaleX;
    float ViewScaleY;
    float ViewOffsetX;
    float ViewOffsetY;
    char p1[0x21d0 - 0xe8];
    MouseState mMouseState[1];
    unsigned MouseCursorCount;

    void GetMouseState(unsigned mouseIndex, float* x, float* y, unsigned* buttons);
};

void MovieImpl::GetMouseState(unsigned mouseIndex, float* x, float* y, unsigned* buttons)
{
    if (mouseIndex < MouseCursorCount)
    {
        PointF p = mMouseState[mouseIndex].GetLastPosition();
        p.x = (Render::TwipsToPixels(p.x) - ViewOffsetX) / ViewScaleX;
        p.y = (Render::TwipsToPixels(p.y) - ViewOffsetY) / ViewScaleY;

        if (x)
            *x = p.x;
        if (y)
            *y = p.y;
        if (buttons)
            *buttons = mMouseState[mouseIndex].GetButtonsState();
    }
}

} } // Scaleform::GFx
}   // namespace ns_Scaleform_GFx_MovieImpl_GetMouseState

// @f4 0x142101420  Scaleform/gfx/GFx_PlayerImpl.cpp:3393
// mov rax, qword ptr [rcx + 0x48]. // src: reasoned name

void* Scaleform_GFx_MovieImpl_GetMovieDef(void* self, void* a2)
{
    return *(void**)((char*)self + 0x48);
}

// @f4 0x142101430  Scaleform/gfx/GFx_PlayerImpl.cpp:5583
namespace ns_Scaleform_GFx_MovieImpl_GetMultitouchInputMode {
struct MovieImpl {
    char m_pad[0x3110];
    int m_value;
    int GetMultitouchInputMode();
};

int MovieImpl::GetMultitouchInputMode() { return m_value; }
}   // namespace ns_Scaleform_GFx_MovieImpl_GetMultitouchInputMode

// @f4 0x142101440  Scaleform/gfx/gfx_player.h:1655
namespace ns_Scaleform_GFx_StateBag_GetMultitouchInterface {
class StateBag {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t Scaleform_GFx_StateBag_GetMultitouchInterface(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<StateBag*>(arg1)->Invoke(7);
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    return arg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetMultitouchInterface

// @f4 0x142101460  Scaleform/gfx/GFx_PlayerImpl.cpp:3729
class Scaleform_GFx_MovieImpl_GetPlayState_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();    virtual int32_t GetCount(); // 0x398
};

// Reasoned: the count of the object at 0x50, or 1 without one.
struct Scaleform_GFx_MovieImpl_GetPlayState_Owner
{
    int32_t Scaleform_GFx_MovieImpl_GetPlayState();

    uint8_t                unk00[0x50];
    Scaleform_GFx_MovieImpl_GetPlayState_Object* object; // 0x50
};

int32_t Scaleform_GFx_MovieImpl_GetPlayState_Owner::Scaleform_GFx_MovieImpl_GetPlayState()
{
    if (!object)
        return 1;
    return object->GetCount();
}

// @f4 0x142101480  Scaleform/gfx/GFx_Input.h:78
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword0To0And4To4(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[0];
    dest[1] = src[1];
    return dest;
}

// @f4 0x142101490  Scaleform/gfx/GFx_PlayerImpl.cpp:1289
namespace ns_Scaleform_GFx_MovieImpl_GetProjectionMatrix3D {
// The first object's vtable; slot 16 is at +0x80.  src: reasoned name
struct ObjectVtbl {
    void* m_pad000[16];
    void* (*GetResult)(void* self, uint32_t uArg);   // +0x80
};

// The object holding the vtable.  src: reasoned name
struct ASMovieRootBase {
    ObjectVtbl* m_pVTable;   // +0x00
};

// The result's vtable; slot 6 is at +0x30.  src: reasoned name
struct ResultVtbl {
    void* m_pad000[6];
    void (*Dispatch)(void* self, void* pArg, uint32_t uArg);   // +0x30
};

// The result object.  src: reasoned name
struct Result {
    ResultVtbl* m_pVTable;   // +0x00
};

// The forwarding object.  src: reasoned name
struct MovieImpl {
    uint8_t m_pad00[0x18];
    ASMovieRootBase* m_pField18;   // +0x18
};

// Forwards the result to the dispatch slot.  src: reasoned name
void Scaleform_GFx_MovieImpl_GetProjectionMatrix3D(MovieImpl* self, void* projMat)
{
    ASMovieRootBase* pObject = self->m_pField18;
    Result* pResult = (Result*)pObject->m_pVTable->GetResult(pObject, 0);

    if (pResult)
        pResult->m_pVTable->Dispatch(pResult, projMat, 0);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetProjectionMatrix3D

// @f4 0x142101580  Scaleform/gfx/GFx_PlayerImpl.cpp:5717
namespace ns_Scaleform_GFx_MovieImpl_GetRetValHolder {
struct MovieImpl;
struct MemoryHeap;
struct ASMovieRootBase;

struct MovieImpl
{
    uint8_t pad0[0x18];
    ASMovieRootBase* m18; // +0x18
    uint8_t pad20[0x20]; // +0x20
    MemoryHeap* m40; // +0x40
    uint8_t pad48[0x2870]; // +0x48
    void* __restrict m28b8; // +0x28b8
    void* GetRetValHolder();
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(uint32_t, int32_t);
};

struct ASMovieRootBase
{
    virtual void vf2();
    virtual void vf0();
    virtual void vf1();
    virtual void vf3();
    virtual void vf4();
    virtual void vf6();
    virtual void vf5();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10() throw();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf17();
    virtual void vf16();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf27();
    virtual void vf25();
    virtual void vf26() throw();
    virtual void vf28();
    virtual void vf30();
    virtual void vf29();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf35();
    virtual void vf34();
    virtual void vf37() throw();
    virtual void vf38();
    virtual void vf36();
    virtual void vf39() throw();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf44();
    virtual void vf43() throw();
    virtual void vf45();
    virtual void vf46() throw();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf54();
    virtual void vf53();
    virtual void vf55();
    virtual void vf56();
    virtual void vf58();
    virtual void vf57();
    virtual void vf59();
    virtual void* vf60();
};

extern "C" void* Scaleform_GFx_MovieImpl_ReturnValueHolder_ctor(void*, void*);

void* MovieImpl::GetRetValHolder()
{
    if ((&m28b8)[0] == 0)
    {
        void* result;
        result = (&m40)[0]->vf10(0x38, 0);
        void* holder = result ? Scaleform_GFx_MovieImpl_ReturnValueHolder_ctor(result, (&m18)[0]->vf60()) : result;
        (&m28b8)[0] = holder;
    }
    return (((&m28b8)[0]));
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetRetValHolder

// @f4 0x142101600  Scaleform/gfx/GFx_PlayerImpl.h:759
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword100To0And104To4And108To8And10CToC(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[64];
    dest[1] = src[65];
    dest[2] = src[66];
    dest[3] = src[67];
    return dest;
}

// @f4 0x142101630  Scaleform/kernel/sf_array.h:451
struct StoredObject;

struct ObjectBinding
{
    void* owner;
    StoredObject* object;

    StoredObject* Scaleform_ArrayBase_GetSize_FontDesc() const;
};

StoredObject* ObjectBinding::Scaleform_ArrayBase_GetSize_FontDesc() const
{
    return object;
}

// @f4 0x142101640  Scaleform/kernel/sf_array.h:451
// Answers the block's secondary link.
void* Scaleform_ArrayBase_GetSize_IndirectTransPair(void** block)
{
    return block[1];
}

// @f4 0x142101650  Scaleform/kernel/sf_array.h:451
// Answers the block's secondary link.
void* Scaleform_ArrayBase_GetSize_LevelInfo(void** block)
{
    return block[1];
}

// @f4 0x142101660  Scaleform/kernel/sf_array.h:451
// Answers the block's secondary link.
void* Scaleform_ArrayBase_GetSize_MDKillListEntry(void** block)
{
    return block[1];
}

// @f4 0x142101670  Scaleform/kernel/sf_array.h:451
// Answers the block's secondary link.
void* Scaleform_ArrayBase_GetSize_ASIntervalTimerIntf(void** block)
{
    return block[1];
}

// @f4 0x142101680  Scaleform/kernel/sf_array.h:451
// Answers the block's secondary link.
void* Scaleform_ArrayBase_GetSize_Ptr_InteractiveObject(void** block)
{
    return block[1];
}

// @f4 0x142101690  Scaleform/kernel/sf_array.h:451
// mov rax, qword ptr [rcx + 8]. // src: reasoned name

void* Scaleform_ArrayBase_GetSize_InteractiveObject_327(void* self, void* a2)
{
    return *(void**)((char*)self + 8);
}

// @f4 0x1421016a0  Scaleform/kernel/sf_array.h:451
// mov rax, qword ptr [rcx + 8]. // src: reasoned name

void* Scaleform_ArrayBase_GetSize_DisplayObject(void* self, void* a2)
{
    return *(void**)((char*)self + 8);
}

// @f4 0x1421016b0  Scaleform/kernel/sf_array.h:451
// mov rax, qword ptr [rcx + 8]. // src: reasoned name

void* Scaleform_ArrayBase_GetSize_InteractiveObject_AllocatorDH(void* self, void* a2)
{
    return *(void**)((char*)self + 8);
}

// @f4 0x1421016c0  Scaleform/gfx/GFx_LoaderImpl.h:305
namespace ns_Scaleform_GFx_StateBagImpl_GetStateAddRef {
extern "C" {
struct _RTL_CRITICAL_SECTION;
__declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
__declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);
}

namespace Scaleform {

class RefCountVImpl {
public:
    void AddRef() throw();
};

struct Resource : public RefCountVImpl {
    char pad00[0x10];
    int Id; // +0x10
};

struct FallbackInner {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual Resource* Get(int id) throw(); // +0x18
};

struct Fallback {
    char pad00[0x10];
    FallbackInner Inner; // +0x10
};

struct Entry {
    __int64 NextInChain;
    unsigned __int64 HashValue;
    Resource* Value;
};

struct Table {
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
    Entry Entries[1];
};

struct LocalSet {
    Table* pTable;

    __forceinline __int64 FindIndex(int id) const {
        if (!pTable) {
            return -1;
        }
        unsigned __int64 h = pTable->SizeMask & static_cast<unsigned __int64>(static_cast<__int64>(id));
        __int64 idx = static_cast<__int64>(h);
        Entry* e = &pTable->Entries[h];
        if (e->NextInChain == -2 || e->HashValue != h) {
            return -1;
        }
        for (;;) {
            if (e->HashValue == h && e->Value->Id == id) {
                return idx;
            }
            idx = e->NextInChain;
            if (idx == -1) {
                return -1;
            }
            e = &pTable->Entries[idx];
        }
    }
};

struct Locker {
    _RTL_CRITICAL_SECTION* pCS;
    Locker(void* p) : pCS(reinterpret_cast<_RTL_CRITICAL_SECTION*>(p)) {
        EnterCriticalSection(pCS);
    }
    ~Locker() {
        LeaveCriticalSection(pCS);
    }
};

struct Manager {
    char pad00[0x10];
    Fallback* pFallback; // +0x10
    LocalSet Set;             // +0x18
    char CS[0x28];                 // +0x20

    Resource* GetResource(int id);
};

Resource* Manager::GetResource(int state) {
    {
        Locker lock(CS);
        __int64 idx = Set.FindIndex(state);
        Resource** pp = (idx >= 0) ? &Set.pTable->Entries[idx].Value : 0;
        if (pp) {
            (*pp)->AddRef();
            return *pp;
        }
    }
    if (pFallback) {
        return pFallback->Inner.Get(state);
    }
    return 0;
}

}
}   // namespace ns_Scaleform_GFx_StateBagImpl_GetStateAddRef

// @f4 0x1421017a0  Scaleform/gfx/GFx_FontManager.h:80
namespace ns_Scaleform_GFx_FontManagerStates_GetStateBagImpl {
// Stand-in for the class this getter belongs to; only the accessed field is known.
class FontManagerStates {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* pFontLib;
    void* pFontMap;
    void* pFontProvider;

    void* Scaleform_GFx_FontManagerStates_GetStateBagImpl();
};

static_assert(offsetof(FontManagerStates, pFontProvider) == 0x28, "field offset");

// Returns the value stored at offset 0x28.
void* FontManagerStates::Scaleform_GFx_FontManagerStates_GetStateBagImpl()
{
    return pFontProvider;
}
}   // namespace ns_Scaleform_GFx_FontManagerStates_GetStateBagImpl

// @f4 0x1421017b0  Scaleform/gfx/GFx_PlayerImpl.h:934
namespace ns_Scaleform_GFx_MovieImpl_GetStateBagImpl {
// src: reasoned name
struct StateBag {
    char unknown000[1];
};

// The part's member at +0x10.  src: reasoned name
struct MovieDefRootNode {
    char unknown000[0x10];
    StateBag member;
};

// An object with an optional part at +0x70.  src: reasoned name
struct MovieImpl {
    char unknown000[0x70];
    MovieDefRootNode* part;

    StateBag* Scaleform_GFx_MovieImpl_GetStateBagImpl() const;
};

// The part's member, or the default when there is no part.
StateBag* MovieImpl::Scaleform_GFx_MovieImpl_GetStateBagImpl() const
{
    return part ? &part->member : 0;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetStateBagImpl

// @f4 0x1421017c0  Scaleform/gfx/GFx_Loader.h:239
namespace ns_Scaleform_GFx_State_GetStateType {
struct State
{
    uint8_t unk00[0x10];
    uint32_t value; // 0x10
    uint32_t GetStateType() const;
};

// Returns the 32-bit field at offset 0x10.
uint32_t State::GetStateType() const
{
    return value;
}
}   // namespace ns_Scaleform_GFx_State_GetStateType

// @f4 0x142101920  Scaleform/gfx/GFx_PlayerImpl.cpp:4950
namespace ns_Scaleform_GFx_MovieImpl_GetStats {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct AmpStats {
    virtual void Unknown00();
    virtual void NativePushCallstack();
    virtual void NativePopCallstack();
    virtual void AddGcRoots();
    virtual void AddGcFreedRoots();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x28
};

// An object with an optional part at +0x30.  src: reasoned name
struct MovieImpl {
    char unknown000[0x30];
    AmpStats* part;

    void Scaleform_GFx_MovieImpl_GetStats(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void MovieImpl::Scaleform_GFx_MovieImpl_GetStats(Arg* pbag)
{
    if (part)
        part->Handle(pbag);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetStats

// @f4 0x142101940  Scaleform/gfx/GFx_Input.h:232
// Stand-in for the type whose 0x08 field this accessor exposes; its real name and
// the field's type are unknown.
class CStaging1421 {
public:
    void* Scaleform_GFx_InputEventsQueueEntry_GetStatusEntry();

private:
    uint64_t unk00;
    void* unk08;
};

void* CStaging1421::Scaleform_GFx_InputEventsQueueEntry_GetStatusEntry() { return &unk08; }

// @f4 0x142101950  Scaleform/gfx/GFx_PlayerImpl.cpp:5609
namespace ns_Scaleform_GFx_MovieImpl_GetSupportedGesturesMask {
struct MultitouchInterface {
    virtual ~MultitouchInterface();
    virtual void Reset();
    virtual uint32_t GetValue() const;
};

struct StateBag {
    virtual ~StateBag();
    virtual void Attach();
    virtual void Detach();
    virtual MultitouchInterface* Acquire(uint32_t kind);
};

struct MovieImpl {
    const void* dispatch;
    uintptr_t referenceState;
    StateBag provider;

    uint32_t Scaleform_GFx_MovieImpl_GetSupportedGesturesMask();
};

void Scaleform_RefCountImpl_Release(MultitouchInterface* resource);

struct AcquiredResource {
    MultitouchInterface* object;

    explicit AcquiredResource(MultitouchInterface* resource) : object(resource) {}

    uint32_t GetValue() const { return object->GetValue(); }
    void Release() const { Scaleform_RefCountImpl_Release(object); }
};

uint32_t MovieImpl::Scaleform_GFx_MovieImpl_GetSupportedGesturesMask()
{
    AcquiredResource resource(provider.Acquire(7));
    if (resource.object)
    {
        const uint32_t value = resource.GetValue();
        resource.Release();
        return value;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetSupportedGesturesMask

// @f4 0x1421019a0  Scaleform/gfx/GFx_Loader.h:1320
namespace ns_Scaleform_GFx_StateBag_GetTestStream {
class StateBag {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t Scaleform_GFx_StateBag_GetTestStream(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<StateBag*>(arg1)->Invoke(0x22);
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    return arg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetTestStream

// @f4 0x1421019c0  Scaleform/gfx/GFx_PlayerImpl.cpp:4864
namespace ns_Scaleform_GFx_MovieImpl_GetTextAllocator {
struct ASMovieRootBase {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void a45();
    virtual void a46();
    virtual void a47();
    virtual void a48();
    virtual void a49();
    virtual void a50();
    virtual void a51();
    virtual void a52();
    virtual void a53();
    virtual void a54();
    virtual void a55();
    virtual void a56();
    virtual void a57();
    virtual void a58();
    virtual void a59();
    virtual void a60();
    virtual void target();
};
struct MovieImpl {
    char m_pad[0x18];
    ASMovieRootBase* m_obj;
    void GetTextAllocator();
};

void MovieImpl::GetTextAllocator() { m_obj->target(); }
}   // namespace ns_Scaleform_GFx_MovieImpl_GetTextAllocator

// @f4 0x1421019d0  Scaleform/gfx/GFx_PlayerImpl.h:312
// Returns its argument unchanged.
void* Scaleform_GFx_FocusGroupDescr_GetThis(void* object)
{
    return object;
}

// @f4 0x142101de0  Scaleform/gfx/GFx_PlayerImpl.h:849
namespace ns_Scaleform_GFx_MovieImpl_GetUserData {
struct MovieImpl {
    char m_pad_0x0[0x2228];
    void* m_value;
};

void* Scaleform_GFx_MovieImpl_GetUserData(MovieImpl* self) { return self->m_value; }
}   // namespace ns_Scaleform_GFx_MovieImpl_GetUserData

// @f4 0x142101df0  Scaleform/gfx/GFx_PlayerImpl.cpp:217
namespace ns_Scaleform_GFx_Movie_GetVariable {
struct ASMovieRootBase {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void a45();
    virtual void a46();
    virtual void a47();
    virtual void a48();
    virtual void a49();
    virtual void target();
};
struct Movie {
    char m_pad[0x18];
    ASMovieRootBase* m_obj;
    void GetVariable();
};

void Movie::GetVariable() { m_obj->target(); }
}   // namespace ns_Scaleform_GFx_Movie_GetVariable

// @f4 0x142101e00  Scaleform/gfx/GFx_PlayerImpl.cpp:249
namespace ns_Scaleform_GFx_Movie_GetVariableArray {
class ASMovieRootBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void Call(void* a, void* b, void* c, void* d);
};
class Movie
{
public:
    void Scaleform_GFx_Movie_GetVariableArray(void* a, void* b, void* c, void* d);
    char pad00[0x18];
    ASMovieRootBase* target;
};
void Movie::Scaleform_GFx_Movie_GetVariableArray(void* type, void* ppathToVar, void* index, void* pdata)
{
    target->Call(type, ppathToVar, index, pdata);
}
}   // namespace ns_Scaleform_GFx_Movie_GetVariableArray

// @f4 0x142101e10  Scaleform/gfx/GFx_PlayerImpl.cpp:242
namespace ns_Scaleform_GFx_Movie_GetVariableArraySize {
struct ASMovieRootBase {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void a45();
    virtual void a46();
    virtual void a47();
    virtual void a48();
    virtual void a49();
    virtual void a50();
    virtual void a51();
    virtual void a52();
    virtual void target();
};
struct Movie {
    char m_pad[0x18];
    ASMovieRootBase* m_obj;
};

void Scaleform_GFx_Movie_GetVariableArraySize(Movie* self) { self->m_obj->target(); }
}   // namespace ns_Scaleform_GFx_Movie_GetVariableArraySize

// @f4 0x142101e20  Scaleform/gfx/GFx_PlayerImpl.h:755
namespace ns_Scaleform_GFx_MovieImpl_GetViewAlignment {
struct MovieImpl {
    char m_pad[0xec];
    int m_value;
};

int Scaleform_GFx_MovieImpl_GetViewAlignment(MovieImpl* self) { return self->m_value; }
}   // namespace ns_Scaleform_GFx_MovieImpl_GetViewAlignment

// @f4 0x142101e30  Scaleform/gfx/GFx_PlayerImpl.cpp:1273
namespace ns_Scaleform_GFx_MovieImpl_GetViewMatrix3D {
struct MovieImpl
{
    uint8_t unknown000[0x18];
    void* unknown018;
};

struct Vtable
{
    uint8_t unknown000[0x80];
    void* unknown080;
};

struct Vtable2
{
    void* unknown000;
    uint8_t unknown008[0x40];
    void* unknown048;
};

void Scaleform_GFx_MovieImpl_GetViewMatrix3D(MovieImpl* object, void* viewMat)
{
    void* inner = object->unknown018;
    Vtable* vt = *(Vtable**)inner;
    void* result = ((void* (*)(void*, int))vt->unknown080)(inner, 0);
    if (result != NULL)
    {
        Vtable2* vt2 = *(Vtable2**)result;
        ((void (*)(void*, void*, int))vt2->unknown048)(result, viewMat, 0);
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetViewMatrix3D

// @f4 0x142101e70  Scaleform/gfx/GFx_PlayerImpl.h:753
namespace ns_Scaleform_GFx_MovieImpl_GetViewScaleMode {
struct MovieImpl
{
    uint32_t Scaleform_GFx_MovieImpl_GetViewScaleMode() const;

    uint8_t  unk00[0xE8];
    uint32_t value; // 0xE8
};

// Returns the value at 0xE8.
uint32_t MovieImpl::Scaleform_GFx_MovieImpl_GetViewScaleMode() const
{
    return value;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetViewScaleMode

// @f4 0x142101e80  Scaleform/gfx/GFx_PlayerImpl.cpp:1304
namespace ns_Scaleform_GFx_MovieImpl_GetViewport {
struct Viewport
{
    uint32_t rotation[9];
    uint32_t translation[3];
    uint32_t scale;
};

struct MovieImpl
{
    uint64_t instanceState[20];
    Viewport transform;
};

void Scaleform_GFx_MovieImpl_GetViewport(const MovieImpl* source, Viewport* pviewDesc)
{
    for (size_t element = 0; element < 9; ++element)
        pviewDesc->rotation[element] = source->transform.rotation[element];
    for (size_t axis = 0; axis < 3; ++axis)
        pviewDesc->translation[axis] = source->transform.translation[axis];
    pviewDesc->scale = source->transform.scale;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetViewport

// @f4 0x142101f00  Scaleform/gfx/GFx_PlayerImpl.cpp:3739
namespace ns_Scaleform_GFx_MovieImpl_GetVisible {
namespace Scaleform
{
namespace GFx
{

class InteractiveObject
{
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual bool IsVisible();
};

class MovieImpl
{
public:
    bool GetVisible() const;

private:
    char m_kUnused08[0x50];
    InteractiveObject* pMainMovie;  // +0x50
};

// src: PC_PDB_2019 0x142101f00
bool MovieImpl::GetVisible() const
{
    return pMainMovie != 0 ? (bool)pMainMovie->IsVisible() : 0;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_MovieImpl_GetVisible

// @f4 0x142101f30  Scaleform/gfx/GFx_PlayerImpl.h:756
namespace ns_Scaleform_GFx_MovieImpl_GetVisibleFrameRect {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xf0];
    float mf0; // +0xf0
    float mf4; // +0xf4
    float mf8; // +0xf8
    float mfc; // +0xfc
};

struct Object2
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
};


void* Scaleform_GFx_MovieImpl_GetVisibleFrameRect(Object* apArg1, Object2* __restrict apArg2)
{
    float value = apArg1->mf8 * 0.05f;
    apArg2->m0 = apArg1->mf0 * 0.05f;
    float value2 = apArg1->mf4;
    apArg2->m4 = value2 * 0.05f;
    apArg2->m8 = value;
    apArg2->mc = apArg1->mfc * 0.05f;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetVisibleFrameRect

// @f4 0x142101f80  Scaleform/gfx/GFx_DisplayObject.h:439
namespace ns_Scaleform_GFx_DisplayObjectBase_GetWorldMatrix3D_GFx_PlayerImpl {
extern "C" void* memset_2(void* dest, int value, size_t count);
extern "C" void Scaleform_GFx_DisplayObjectBase_GetWorldMatrix3D_Render(void* self, void* matrix);

struct Cls {
    float m00;
    uint8_t unk04[0x10];
    float m11;
    uint8_t unk18[0x10];
    float m22;
};

extern "C" Cls* Scaleform_GFx_DisplayObjectBase_GetWorldMatrix3D_GFx_PlayerImpl(void* self, Cls* matrix)
{
    memset_2(matrix, 0, 0x30);
    matrix->m00 = 1.0f;
    matrix->m11 = 1.0f;
    matrix->m22 = 1.0f;
    Scaleform_GFx_DisplayObjectBase_GetWorldMatrix3D_Render(self, matrix);
    return matrix;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetWorldMatrix3D_GFx_PlayerImpl

// @f4 0x142101ff0  Scaleform/gfx/GFx_PlayerImpl.cpp:3670
namespace ns_Scaleform_GFx_MovieImpl_GotoFrame {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct InteractiveObject {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual void Unknown58();
    virtual void Unknown59();
    virtual void Unknown60();
    virtual void Unknown61();
    virtual void Unknown62();
    virtual void Unknown63();
    virtual void Unknown64();
    virtual void Unknown65();
    virtual void Unknown66();
    virtual void Unknown67();
    virtual void Unknown68();
    virtual void Unknown69();
    virtual void Unknown70();
    virtual void Unknown71();
    virtual void Unknown72();
    virtual void Unknown73();
    virtual void Unknown74();
    virtual void Unknown75();
    virtual void Unknown76();
    virtual void Unknown77();
    virtual void Unknown78();
    virtual void Unknown79();
    virtual void Unknown80();
    virtual void Unknown81();
    virtual void Unknown82();
    virtual void Unknown83();
    virtual void Unknown84();
    virtual void Unknown85();
    virtual void Unknown86();
    virtual void Unknown87();
    virtual void Unknown88();
    virtual void Unknown89();
    virtual void Unknown90();
    virtual void Unknown91();
    virtual void Unknown92();
    virtual void Unknown93();
    virtual void Unknown94();
    virtual void Unknown95();
    virtual void Unknown96();
    virtual void Unknown97();
    virtual void Unknown98();
    virtual void Unknown99();
    virtual void Unknown100();
    virtual void Unknown101();
    virtual void Unknown102();
    virtual void Unknown103();
    virtual void Unknown104();
    virtual void Unknown105();
    virtual void Unknown106();
    virtual void Unknown107();
    virtual void Unknown108();
    virtual void Unknown109();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x370
};

// An object with an optional part at +0x50.  src: reasoned name
struct MovieImpl {
    char unknown000[0x50];
    InteractiveObject* part;

    void Scaleform_GFx_MovieImpl_GotoFrame(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void MovieImpl::Scaleform_GFx_MovieImpl_GotoFrame(Arg* targetFrameNumber)
{
    if (part)
        part->Handle(targetFrameNumber);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GotoFrame

// @f4 0x142102010  Scaleform/gfx/GFx_PlayerImpl.cpp:3675
namespace ns_Scaleform_GFx_MovieImpl_GotoLabeledFrame {
struct MovieImpl;
struct MovieDataDef;
struct ErrorContext;

struct MovieVtable {
    void (*unk00)();
    void (*unk08)();
    void (*unk10)();
    void (*unk18)();
    void (*unk20)(MovieImpl* self, int frameNumber);
};

struct ResolverVtable {
    void (*unk00)();
    void (*unk08)();
    void (*unk10)();
    void (*unk18)();
    void (*unk20)();
    void (*unk28)();
    void (*unk30)();
    void (*unk38)();
    void (*unk40)();
    void (*unk48)();
    void (*unk50)();
    void (*unk58)();
    void (*unk60)();
    bool (*unk68)(MovieDataDef* self, const char* label, int* frameNumber, int flags);
};

struct MovieDataDef {
    ResolverVtable* unk00;
};

struct BindTaskData {
    uint8_t unk00[0x18];
    MovieDataDef* pDataDef;
};

struct MovieDefImpl {
    uint8_t unk00[0x38];
    BindTaskData* pBindData;
};

struct ErrorContext {
    uint8_t unk00[0x18];
    void* unk18;
};

struct MovieImpl {
    MovieVtable* unk00;
    uint8_t unk08[8];
    uint8_t unk10[0x38];
    MovieDefImpl* unk48;
    void* unk50;
};

extern "C" const char str_MovieImpl_GotoLabeledFrame_s_unknown_lab[];

extern "C" void Scaleform_GFx_StateBag_GetLogState(void* labelMap, ErrorContext** result);
extern "C" void Scaleform_GFx_LogBase_Scaleform_GFx_LogState_LogScriptError(void* logger, const char* format, const char* label);
extern "C" void Scaleform_RefCountImpl_Release(ErrorContext* context);

bool Scaleform_GFx_MovieImpl_GotoLabeledFrame(MovieImpl* movie, const char* label, int offset)
{
    if (!movie->unk50)
        return false;

    MovieDefImpl* data = movie->unk48;
    int frameNumber = -1;
    BindTaskData* holder = data->pBindData;
    MovieDataDef* resolver = holder->pDataDef;

    if (resolver->unk00->unk68(resolver, label, &frameNumber, 0)) {
        movie->unk00->unk20(movie, frameNumber + offset);
        return true;
    }

    ErrorContext* log;
    Scaleform_GFx_StateBag_GetLogState(movie->unk10, &log);
    if (log) {
        Scaleform_GFx_LogBase_Scaleform_GFx_LogState_LogScriptError(&log->unk18, str_MovieImpl_GotoLabeledFrame_s_unknown_lab, label);
        if (log)
            Scaleform_RefCountImpl_Release(log);
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GotoLabeledFrame

// @f4 0x1421028c0  Scaleform/gfx/GFx_PlayerImpl.cpp:3401
namespace ns_Scaleform_GFx_MovieImpl_HasLooped {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421028c0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<class T>
class AtomicValueBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform {
class String
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
class AmpStats;
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class EventId;
class InteractiveObject;
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform { namespace GFx {
class   ASString;
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
using Render::PointF;
using Render::Matrix2F;
using Render::Matrix3F;
using Render::Matrix4F;
enum FocusMovedType
{
    GFx_FocusMovedByMouse     = 1,
    GFx_FocusMovedByKeyboard  = 2,
    GFx_FocusMovedByAS        = 3
};
}}
namespace Scaleform { namespace Render {
class FilterSet;
enum BlendMode
{
    Blend_None          = 0,
    Blend_Normal        = 1,
    Blend_Layer         = 2,
    Blend_Multiply      = 3,
    Blend_Screen        = 4,
    Blend_Lighten       = 5,
    Blend_Darken        = 6,
    Blend_Difference    = 7,
    Blend_Add           = 8,
    Blend_Subtract      = 9,
    Blend_Invert        = 10,
    Blend_Alpha         = 11,
    Blend_Erase         = 12,
    Blend_Overlay       = 13,
    Blend_HardLight     = 14,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid,
};
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
class CharacterDef : public Resource
{
public:
    enum CharacterDefType
    {
        Unknown,
        Shape,
        MovieData,
        Sprite,
        TextField,
        StaticText,
        Button,
        Video,
        Bitmap,
        EmptySprite
    };
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
    template<class C> struct NonlocalCloneArg;
}
    using ContextImpl::Context;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class EntryData
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class Viewport
{
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase;
class Value : public ListNode<Value>
{
    friend class MovieImpl;
protected:
    class ObjectInterface : public NewOverrideBase<StatMV_Other_Mem>
    {
    };
};
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
};
}}
namespace Scaleform {
namespace GFx {
class LoadQueueEntry;
}}
namespace Scaleform {
namespace GFx {
using Render::FilterSet;
class FontManager;
class DrawingContext;
class AvmDisplayObjBase
{
};
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
    typedef Render::BlendMode           BlendType;
protected:
    virtual Ptr<Render::TreeNode>   CreateRenderNode(Render::Context& context) const =0;
public:
    virtual const Matrix&   GetMatrix() const;
    virtual void            SetMatrix(const Matrix& m);
    virtual const Matrix3F& GetMatrix3D() const;
    virtual void            SetMatrix3D(const Matrix3F& m);
    virtual bool            GetProjectionMatrix3D(Matrix4F *m, bool bInherit=false) const;
    virtual void            SetProjectionMatrix3D(const Matrix4F& m);
    virtual void            ClearProjectionMatrix3D();
    virtual bool            GetViewMatrix3D(Matrix3F *m, bool bInherit=false) const;
    virtual void            SetViewMatrix3D(const Matrix3F& m);
    virtual void            ClearViewMatrix3D();
    virtual void            UpdateViewAndPerspective();
    virtual void            UpdateTransform3D();
    virtual bool            Has3D() ;
	virtual BlendType       GetBlendMode() const;
	virtual void            SetBlendMode(BlendType blend);
    virtual float           GetRatio() const ;
    virtual void            SetRatio(float)  ;
    virtual void            SetScale9Grid(const RectF& rect);
    virtual void            PropagateScale9GridExists() ;
    virtual void            SetX(Double x);
    virtual Double          GetX() const;
    virtual void            SetY(Double y);
    virtual Double          GetY() const;
    virtual void            SetZ(Double yz);
    virtual Double          GetZ() const;
    virtual void            SetXScale(Double xscale);
    virtual Double          GetXScale() const;
    virtual void            SetYScale(Double yscale);
    virtual Double          GetYScale() const;
    virtual void            SetZScale(Double zscale);
    virtual Double          GetZScale() const;
    virtual void            SetRotation(Double rotation);
    virtual Double          GetRotation() const;
    virtual void            SetXRotation(Double xrotation);
    virtual Double          GetXRotation() const;
    virtual void            SetYRotation(Double yrotation);
    virtual Double          GetYRotation() const;
    virtual void            SetFOV(Double fovdeg);
    virtual Double          GetFOV() const;
    virtual void            SetFocalLength(Double focalLength);
    virtual Double          GetFocalLength() const;
    virtual void            SetProjectionCenter(PointF projCenter);
    virtual PointF          GetProjectionCenter() const;
    virtual void            SetWidth(Double width);
    virtual Double          GetWidth() const;
    virtual void            SetHeight(Double height);
    virtual Double          GetHeight() const;
    virtual Double          GetMouseX() const ;
    virtual Double          GetMouseY() const ;
    virtual bool            GetAcceptAnimMoves() const          ;
    virtual bool            GetContinueAnimationFlag() const    ;
    virtual void            SetAcceptAnimMoves(bool accept)     ;
    virtual bool            GetCacheAsBitmap() const;
    virtual void            SetCacheAsBitmap(bool enable);
    virtual void            SetFilters(const FilterSet* filters);
    virtual const FilterSet*GetFilters() const;
    virtual void            SetVisible(bool visible)            ;
    virtual bool            GetVisible() const                  ;
    virtual void            ForceShutdown () ;
    virtual RectF           GetBounds(const Matrix &t) const     ;
    virtual RectF           GetRectBounds(const Matrix &t) const ;
    virtual bool            PointTestLocal(const Render::PointF &pt, UInt8 hitTestMask = 0) const;
    struct TopMostDescr
    {
    };
    enum TopMostResult
    {
        TopMost_Found           = 1,
        TopMost_FoundNothing    = 2,
        TopMost_Continue        = 3
    };
    virtual TopMostResult       GetTopMostMouseEntity(const Render::PointF &pt, TopMostDescr* pdescr);
    virtual CharacterDef*   GetCharacterDef() const            = 0;
    virtual MovieDefImpl*   GetResourceMovieDef() const ;
    virtual FontManager*    GetFontManager() const      ;
    virtual InteractiveObject* GetTopParent(bool ignoreLockRoot = false) const;
    virtual Render::TreeContainer* GetRenderContainer() ;
    virtual void            Restart()                               ;
    virtual void            AdvanceFrame(bool nextFrame, float framePos = 0.0f);
    virtual bool            OnEvent(const EventId& ) ;
    virtual void            OnEventLoad()               ;
    virtual bool            OnUnloading();
protected:
    virtual void            OnEventUnload();
public:
    virtual Log*            GetLog() const;
    virtual bool            IsVerboseAction() const;
    virtual bool                IsUsedAsMask() const ;
    virtual void SetStateChangeFlags(UInt8 flags) ;
    virtual UInt8 GetStateChangeFlags() const ;
    virtual CharacterDef::CharacterDefType GetType() const ;
};
class DisplayObject : public DisplayObjectBase
{
protected:
    virtual ASString        CreateNewInstanceName() const;
public:
    virtual DrawingContext* GetDrawingContext() ;
    virtual void            DoDisplayCallback() ;
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
public:
    virtual bool   IsFocusAllowed(MovieImpl* proot, unsigned controllerIdx) const;
    virtual bool   IsFocusAllowed(MovieImpl* proot, unsigned controllerIdx);
public:
    virtual bool            IsTabable() const;
    virtual bool            IsFocusRectEnabled() const;
    virtual bool            IsFocusEnabled(FocusMovedType = GFx_FocusMovedByKeyboard) const;
    enum FocusEventType
    {
        KillFocus,
        SetFocus
    };
    virtual void            OnFocus(FocusEventType event,
        InteractiveObject* oldOrNewFocusCh, unsigned controllerIdx, FocusMovedType fmt);
    virtual void            OnGettingKeyboardFocus(unsigned controllerIdx, FocusMovedType) ;
    virtual bool            OnLosingKeyboardFocus
        (InteractiveObject* newFocusCh, unsigned controllerIdx, FocusMovedType fmt = GFx_FocusMovedByKeyboard);
    virtual RectF           GetFocusRect() const;
    virtual void            CloneInternalData(const InteractiveObject* src);
    virtual void            SetPause(bool pause)    ;
    virtual bool            OnKeyEvent(const EventId& id, int* pkeyMask);
    virtual bool            OnCharEvent(UInt32 wcharCode, unsigned controllerIdx);
    virtual bool            OnMouseWheelEvent(int mwDelta);
    virtual void            PropagateMouseEvent(const EventId& id);
    virtual bool            OnMouseEvent(const EventId& id)     ;
    virtual void            PropagateKeyEvent(const EventId& id, int* pkeyMask);
    virtual void            SetDisplayCallback(void (__cdecl * callback)(void*), void* userPtr);
    virtual int             CheckAdvanceStatus(bool playingNow) ;
    virtual void            PropagateNoAdvanceGlobalFlag() ;
    virtual void            PropagateNoAdvanceLocalFlag() ;
    virtual void            PropagateFocusGroupMask(unsigned mask);
    virtual unsigned        GetCurrentFrame() const;
    virtual bool            GetLabeledFrame(const char* plabel, unsigned* frameNumber, bool translateNumbers = 1);
    virtual const String*   GetFrameLabel(unsigned, unsigned* = 0) ;
    virtual void            GotoFrame(unsigned targetFrameNumber);
    virtual unsigned        GetLoadingFrame() const ;
    virtual void            ExecuteFrame0Events() ;
    virtual bool            HasLooped() const ;
};
}}
namespace Scaleform { namespace GFx {
class MouseState
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie
{
public:
    LoadQueueEntry*     pLoadQueueHead;
    UInt32              LastLoadQueueEntryCnt;
    virtual bool        HasLooped() const;
    Ptr<AmpStats> AdvanceStats;
public:
    Value::ObjectInterface*     pObjectInterface;
    MemoryHeap*                 pHeap;
    Ptr<MovieDefImpl>           pMainMovieDef;
    InteractiveObject*          pMainMovie;
};
}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx {
bool    MovieImpl::HasLooped() const
{
    return pMainMovie ? pMainMovie->HasLooped() : 0;
}
}}
}   // namespace ns_Scaleform_GFx_MovieImpl_HasLooped

// @f4 0x1421028f0  Scaleform/gfx/GFx_PlayerImpl.cpp:4485
namespace ns_Scaleform_GFx_MovieImpl_HideFocusRect {
namespace Scaleform {
struct MemoryHeap {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void Free(void* ptr); // +0x60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable volatile int RefCount; // +0x08

    void Release() const;
};

struct InteractiveObj : RefCountNTSImpl {
    char pad10[0x28];
    void* pParent; // +0x38

    virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void va0(); virtual void va8(); virtual void vb0(); virtual void vb8();
    virtual void vc0(); virtual void vc8(); virtual void vd0(); virtual void vd8();
    virtual void ve0(); virtual void ve8(); virtual void vf0(); virtual void vf8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
    virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
    virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8();
    virtual void v1e0(); virtual void v1e8(); virtual void v1f0(); virtual void v1f8();
    virtual void v200(); virtual void v208(); virtual void v210(); virtual void v218();
    virtual void v220(); virtual void v228(); virtual void v230(); virtual void v238();
    virtual void v240(); virtual void v248(); virtual void v250(); virtual void v258();
    virtual void v260(); virtual void v268(); virtual void v270(); virtual void v278();
    virtual void v280(); virtual void v288(); virtual void v290(); virtual void v298();
    virtual void v2a0(); virtual void v2a8(); virtual void v2b0(); virtual void v2b8();
    virtual void v2c0(); virtual void v2c8(); virtual void v2d0(); virtual void v2d8();
    virtual bool OnFocusEvent(void* p0, unsigned int controllerIdx, int fmt); // +0x2e0
};

struct WeakPtrProxy {
    unsigned int RefCount;          // +0x00
    unsigned int pad04;
    InteractiveObj* pObject; // +0x08

    void Release() {
        if (--RefCount == 0) {
            Scaleform_Memory_pGlobalHeap->Free(this);
        }
    }
    InteractiveObj* GetObjectAddRef() {
        InteractiveObj* obj = pObject;
        if (obj) {
            int rc = obj->RefCount;
            if (rc == 0) {
                return 0;
            }
            obj->RefCount = rc + 1;
            ++obj->RefCount;
            obj->Release();
            return obj;
        }
        return 0;
    }
};

struct WeakPtr {
    WeakPtrProxy* pProxy;

    __forceinline InteractiveObj* GetPtr() {
        InteractiveObj* res = 0;
        if (pProxy) {
            if (pProxy->pObject) {
                res = pProxy->GetObjectAddRef();
            } else {
                pProxy->Release();
                pProxy = 0;
            }
        }
        return res;
    }
};

struct FocusGroup {
    WeakPtr LastFocused; // +0x00
    char pad08[0x20];
    bool FocusRectShown;           // +0x28 (+0x29a0)
    char pad29[0x37];
}; // size 0x60

struct MovieImpl {
    char pad00[0x2978];
    FocusGroup FocusGroups[15]; // +0x2978
    char pad2F18[0x3C];
    unsigned char ControllerToGroup[16];  // +0x2F54
    bool Flag2F64;                        // +0x2F64

    void HideFocusRect(unsigned int controllerIdx);
};

void MovieImpl::HideFocusRect(unsigned int controllerIdx) {
    FocusGroup& fg = FocusGroups[ControllerToGroup[controllerIdx]];
    if (fg.FocusRectShown) {
        InteractiveObj* p = fg.LastFocused.GetPtr();
        if (p) {
            if (p->pParent && !p->OnFocusEvent(0, controllerIdx, 2)) {
                p->Release();
                return;
            }
            p->Release();
        }
    }
    fg.FocusRectShown = false;
    Flag2F64 = true;
}

}
}   // namespace ns_Scaleform_GFx_MovieImpl_HideFocusRect

// @f4 0x142103140  Scaleform/render/render_types2d.h:515
uint64_t Scaleform_Render_Rect_float_Intersect_GFx_PlayerImpl_2(float, float, float, float, float);

uint64_t Scaleform_Render_Rect_float_Intersect_GFx_PlayerImpl(uint64_t self, uint64_t r)
{
    const float value1 = *reinterpret_cast<const float*>(r + 0xc);
    const float value2 = *reinterpret_cast<const float*>(r + 0x8);
    const float value3 = *reinterpret_cast<const float*>(r + 0x4);
    const float value4 = *reinterpret_cast<const float*>(r);
    const uint64_t callResult1 = Scaleform_Render_Rect_float_Intersect_GFx_PlayerImpl_2(value1, value4, value3, value2, value1);
    return callResult1;
}

// @f4 0x142103170  Scaleform/render/render_types2d.h:662
namespace ns_Scaleform_Render_Rect_float_Intersect_GFx_PlayerImpl_2 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Rect
{
public:
    // Sets the rectangle from its top-left corner and size.
    void SetRect(T x, T y, T width, T height)
    {
        x1 = x;
        y1 = y;
        x2 = x + width;
        y2 = y + height;
    }

    void Clear() { SetRect(0, 0, 0, 0); }

    // Clips this rectangle to (l, t, r, b); becomes empty when they do not overlap.
    // src: PC_PDB_2019 0x142103170
    Rect& Intersect(T left, T top, T right, T bottom)
    {
        if (y2 >= top && bottom >= y1 && right >= x1 && x2 >= left)
        {
            x1 = (x1 > left) ? x1 : left;
            x2 = (x2 > right) ? right : x2;
            y1 = (y1 > top) ? y1 : top;
            y2 = (y2 > bottom) ? bottom : y2;
        }
        else
        {
            Clear();
        }
        return *this;
    }

    T x1;
    T y1;
    T x2;
    T y2;
};

template Rect<float>& Rect<float>::Intersect(float l, float t, float r, float b);

}
}
}   // namespace ns_Scaleform_Render_Rect_float_Intersect_GFx_PlayerImpl_2

// @f4 0x142103240  Scaleform/render/Render_Matrix3x4.h:288
namespace ns_Scaleform_Render_Matrix3x4_float_Invert {

struct Rows {
    NiPoint3 row0;
    NiPoint3 row1;
    NiPoint3 row2;
    NiPoint3 row3;
};

Rows* Scaleform_Render_Matrix3x4_float_GetInverse(Rows* self, Rows* out);

void Scaleform_Render_Matrix3x4_float_Invert(Rows* self)
{
    Rows tmp;
    *self = *Scaleform_Render_Matrix3x4_float_GetInverse(self, &tmp);
}
}   // namespace ns_Scaleform_Render_Matrix3x4_float_Invert

// @f4 0x1421032b0  Scaleform/gfx/GFx_PlayerImpl.cpp:261
namespace ns_Scaleform_GFx_Movie_Invoke {
// src: reasoned name
struct Object
{
    void** m_pVtable;  // 0x00
};

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[0x18];
    Object* m_pObject;  // 0x18
};

// src: reasoned name
typedef void (*VFunc)(void* self, void* a, void* b, void* c, va_list ap);

// src: reasoned name — forwards the fixed arguments and the variadic list.
void Scaleform_GFx_Movie_Invoke(Self* self, void* pmethodName, void* presult, void* pargFmt, ...)
{
    va_list ap;
    va_start(ap, pargFmt);
    ((VFunc*)*(void***)self->m_pObject)[58](self->m_pObject, pmethodName, presult, pargFmt, ap);
    va_end(ap);
}
}   // namespace ns_Scaleform_GFx_Movie_Invoke

// @f4 0x142103310  Scaleform/gfx/GFx_PlayerImpl.cpp:5639
namespace ns_Scaleform_GFx_MovieImpl_IsAccelerometerMuted {
struct State;                   // src: PDB 1.10.155
struct StateBag;                // src: PDB 1.10.155

struct StateVTable              // src: PDB 1.10.155
{
    char reserved[0x18];
    bool (*isMuted)(State* state);
};

struct State                    // src: PDB 1.10.155
{
    StateVTable* vtable;
};

struct StateBagVTable           // src: PDB 1.10.155
{
    char reserved[0x18];
    State* (*getStateAddRef)(StateBag* self, int stateId);
};

struct StateBag                 // src: PDB 1.10.155
{
    StateBagVTable* vtable;
};

struct MovieImpl                // src: PDB 1.10.155
{
    char reserved[0x10];
    StateBag stateBag;
    bool IsAccelerometerMuted();
};

void Scaleform_RefCountImpl_Release(State* state);   // src: PDB 1.10.155 (Scaleform::RefCountImpl::Release)

struct StateHolder              // local wrapper for the acquired state
{
    State* p;
};

// Scaleform::GFx::MovieImpl::IsAccelerometerMuted  // src: PDB 1.10.155
bool MovieImpl::IsAccelerometerMuted()
{
    StateHolder holder;
    holder.p = stateBag.vtable->getStateAddRef(&stateBag, 10);
    if (holder.p != nullptr)
    {
        bool muted = holder.p->vtable->isMuted(holder.p);
        Scaleform_RefCountImpl_Release(holder.p);
        return muted;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_IsAccelerometerMuted

// @f4 0x142103410  Scaleform/gfx/GFx_PlayerImpl.cpp:300
namespace ns_Scaleform_GFx_Movie_IsAvailable {
struct ASMovieRootBase {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void a45();
    virtual void a46();
    virtual void a47();
    virtual void a48();
    virtual void a49();
    virtual void a50();
    virtual void a51();
    virtual void a52();
    virtual void a53();
    virtual void a54();
    virtual void target();
};
struct Obj {
    char m_pad[0x18];
    ASMovieRootBase* m_obj;
};

void Scaleform_GFx_Movie_IsAvailable(Obj* self) { self->m_obj->target(); }
}   // namespace ns_Scaleform_GFx_Movie_IsAvailable

// @f4 0x142103420  Scaleform/gfx/GFx_Input.h:81
// An object with a 16-bit value at +0x8.
struct ShortValue
{
	void* unk00;              // 00
	unsigned short m_value;   // 08

	bool Scaleform_GFx_InputEventsQueueEntry_MouseEntry_IsButtonsStateChanged() const;
};

// True when the 16-bit value is not zero.
bool ShortValue::Scaleform_GFx_InputEventsQueueEntry_MouseEntry_IsButtonsStateChanged() const
{
	return m_value != 0;
}

// @f4 0x142103430  Scaleform/kernel/sf_keycodes.h:200
namespace ns_Scaleform_KeyModifiers_IsCapsToggled {
struct KeyModifiers
{
    uint32_t Scaleform_KeyModifiers_IsCapsToggled() const;

    uint8_t unkBits : 3; // 0x00
    uint8_t flag : 1;    // bit 3
};

// Returns flag bit 3.
uint32_t KeyModifiers::Scaleform_KeyModifiers_IsCapsToggled() const
{
    return flag;
}
}   // namespace ns_Scaleform_KeyModifiers_IsCapsToggled

// @f4 0x142103440  Scaleform/gfx/GFx_DrawingContext.h:127
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t ShiftRightByteAtCCBy7(const uint8_t* fields) {
    return static_cast<uint32_t>(fields[204]) >> 0x7;
}

// @f4 0x142103450  Scaleform/gfx/GFx_PlayerImpl.h:1538
extern "C" bool Scaleform_GFx_MovieImpl_IsDisableFocusAutoRelease(void* param_rcx);

extern "C" bool Scaleform_GFx_MovieImpl_IsDisableFocusAutoRelease(void* param_rcx) {
    struct UnkStruct {
        uint8_t unk00[0x2f80];
        uint32_t field_2f80;
    };

    UnkStruct* self = (UnkStruct*)param_rcx;
    uint32_t val = self->field_2f80;

    uint32_t edx = (val >> 0x16) & 3;
    if (edx == 3) {
        edx = 0xFFFFFFFF;
    }

    bool result = (edx == 1);

    return result;
}

// @f4 0x142103470  Scaleform/gfx/GFx_PlayerImpl.h:1551
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskWordAt2F82By1(const uint16_t* fields) {
    return static_cast<uint32_t>(fields[6081]) & 0x1;
}

// @f4 0x142103480  Scaleform/gfx/GFx_PlayerImpl.h:1573
// Reasoned: whether the 2-bit state in the top of the word at 0x2f80 is 1 (3 counts as none).
struct Scaleform_GFx_MovieImpl_IsDisableFocusKeys_Object
{
    bool Scaleform_GFx_MovieImpl_IsDisableFocusKeys() const;

    uint8_t  unk0000[0x2f80];
    uint32_t flags; // 0x2f80
};

bool Scaleform_GFx_MovieImpl_IsDisableFocusKeys_Object::Scaleform_GFx_MovieImpl_IsDisableFocusKeys() const
{
    int32_t state = flags >> 30;
    if (state == 3)
        state = -1;
    return state == 1;
}

// @f4 0x1421034a0  Scaleform/gfx/GFx_PlayerImpl.cpp:2260
struct Scaleform_GFx_MovieImpl_IsDragging_Entry
{
    void*   object;
    uint8_t unk08[0x28];
};

// Reasoned: whether entry i (48-byte entries at 0x28c8) holds an object.
struct Scaleform_GFx_MovieImpl_IsDragging_Table
{
    bool Scaleform_GFx_MovieImpl_IsDragging(uint32_t index) const;

    uint8_t             unk0000[0x28c8];
    Scaleform_GFx_MovieImpl_IsDragging_Entry entries[1]; // 0x28c8
};

bool Scaleform_GFx_MovieImpl_IsDragging_Table::Scaleform_GFx_MovieImpl_IsDragging(uint32_t index) const
{
    return entries[index].object != NULL;
}

// @f4 0x1421034c0  Scaleform/gfx/GFx_PlayerImpl.cpp:2266
struct Scaleform_GFx_MovieImpl_IsDraggingMouseIndex_Entry
{
    uint32_t index;
    uint8_t  unk04[0x2c];
};

// Reasoned: whether entry i (48-byte entries at 0x28f4) is in use (records its own index).
struct Scaleform_GFx_MovieImpl_IsDraggingMouseIndex_Table
{
    bool Scaleform_GFx_MovieImpl_IsDraggingMouseIndex(uint32_t index) const;

    uint8_t             unk0000[0x28f4];
    Scaleform_GFx_MovieImpl_IsDraggingMouseIndex_Entry entries[1]; // 0x28f4
};

bool Scaleform_GFx_MovieImpl_IsDraggingMouseIndex_Table::Scaleform_GFx_MovieImpl_IsDraggingMouseIndex(uint32_t index) const
{
    return entries[index].index == index;
}

// @f4 0x1421034e0  Scaleform/kernel/sf_hash.h:157
// src: REASONED compares an unsigned field with the requested or fixed value.
bool QwordAt0EqualsWithFFFFFFFFFFFFFFFE(const uint64_t* fields) {
    return fields[0] == 0xfffffffffffffffe;
}

// @f4 0x1421034f0  Scaleform/kernel/sf_hash.h:157
bool Scaleform_HashsetCachedEntry_IsEmpty_Ptr(const uint64_t* self)
{
    return *self == 0xfffffffffffffffeULL;
}

// @f4 0x142103500  Scaleform/kernel/sf_hash.h:505
namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_MovieImpl {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool Scaleform_HashSetBase_ConstIterator_IsEnd_MovieImpl(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_MovieImpl

// @f4 0x142103520  Scaleform/kernel/sf_hash.h:158
bool Scaleform_HashsetCachedEntry_IsEndOfChain_GFx(const uint64_t* self)
{
    return *self == 0xffffffffffffffffULL;
}

// @f4 0x142103530  Scaleform/gfx/GFx_DisplayObject.h:875
namespace ns_Scaleform_GFx_DisplayObject_IsExecutionAborted {
// An object with packed flags at +0x88.  src: reasoned name
struct DisplayObject {
    char unknown000[0x88];
    uint16_t bits;

    uint32_t Scaleform_GFx_DisplayObject_IsExecutionAborted() const;
};

// The 1-bit field at bit 5.
uint32_t DisplayObject::Scaleform_GFx_DisplayObject_IsExecutionAborted() const
{
    return (bits >> 5) & 1;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_IsExecutionAborted

// @f4 0x142103540  Scaleform/gfx/GFx_PlayerImpl.h:1183
namespace ns_Scaleform_GFx_MovieImpl_IsExitRequested {
struct MovieImpl {
    char m_pad_0x0[0x2f80];
    unsigned m_value;
};

unsigned Scaleform_GFx_MovieImpl_IsExitRequested(MovieImpl* self) { return (self->m_value >> 21) & 1; }
}   // namespace ns_Scaleform_GFx_MovieImpl_IsExitRequested

// @f4 0x142103550  Scaleform/kernel/sf_keycodes.h:203
namespace ns_Scaleform_KeyModifiers_IsExtendedKey {
struct KeyModifiers
{
    uint32_t Scaleform_KeyModifiers_IsExtendedKey() const;

    uint8_t unkBits : 6; // 0x00
    uint8_t flag : 1;    // bit 6
};

// Returns flag bit 6.
uint32_t KeyModifiers::Scaleform_KeyModifiers_IsExtendedKey() const
{
    return flag;
}
}   // namespace ns_Scaleform_KeyModifiers_IsExtendedKey

// @f4 0x142103560  Scaleform/gfx/GFx_PlayerImpl.h:1115
struct Scaleform_GFx_MovieImpl_IsFocusRectShown_Context
{
    uint8_t unk00[0x2f54];
    uint8_t unk2f54;
};

extern "C" uint8_t Scaleform_GFx_MovieImpl_IsFocusRectShown(Scaleform_GFx_MovieImpl_IsFocusRectShown_Context* self, uint32_t edx)
{
    uintptr_t base = reinterpret_cast<uintptr_t>(self);
    uint8_t b = *(uint8_t*)(base + edx + 0x2f54);

    uint64_t rdx = static_cast<uint64_t>(b) + 0x6f;
    uint64_t rax = (rdx + rdx * 2) << 5;

    return *(uint8_t*)(base + rax);
}

// @f4 0x142103580  Scaleform/gfx/GFx_PlayerImpl.h:296
namespace ns_Scaleform_GFx_FocusGroupDescr_IsFocused {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00() {}
    virtual void v08() {}
    virtual void v10() {}
    virtual void v18() {}
    virtual void v20() {}
    virtual void v28() {}
    virtual void v30() {}
    virtual void v38() {}
    virtual void v40() {}
    virtual void v48() {}
    virtual void v50() {}
    virtual void v58() {}
    virtual void Free(void* ptr) = 0; // +0x60
};

class RefCountNTSImpl {
public:
    void* vftable;
    volatile int RefCount; // +0x08

    void AddRef() { ++RefCount; }
    bool AddRef_NotZero() {
        int rc = RefCount;
        if (rc == 0)
            return false;
        RefCount = rc + 1;
        return true;
    }
    void Release() const;
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr() : pObject(0) {}
    Ptr(T* p) : pObject(p) {
        if (pObject)
            pObject->AddRef();
    }
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }
    T* GetPtr() const { return pObject; }
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct WeakPtrProxy {
    unsigned int RefCount; // +0x00
    unsigned int pad04;
    RefCountNTSImpl* pObject; // +0x08

    void Release() {
        if (--RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(this);
    }
};

class WeakPtr {
public:
    WeakPtrProxy* pProxy;

    __forceinline Ptr<RefCountNTSImpl> Lock() {
        if (pProxy) {
            if (pProxy->pObject) {
                RefCountNTSImpl* p = pProxy->pObject;
                if (p->AddRef_NotZero()) {
                    Ptr<RefCountNTSImpl> res(p);
                    p->Release();
                    return res;
                }
                return Ptr<RefCountNTSImpl>();
            }
            pProxy->Release();
            pProxy = 0;
        }
        return Ptr<RefCountNTSImpl>();
    }
};

class Obj {
public:
    char pad00[0x28];
    WeakPtr Weak; // +0x28

    bool IsEqual(const RefCountNTSImpl* other);
};

bool Obj::IsEqual(const RefCountNTSImpl* ch) {
    RefCountNTSImpl* p = 0;
    if (Weak.pProxy) {
        if (Weak.pProxy->pObject) {
            p = Weak.pProxy->pObject;
            int rc = p->RefCount;
            if (rc == 0) {
                p = 0;
            } else {
                p->RefCount = rc + 1;
                p->AddRef();
                p->Release();
            }
        } else {
            Weak.pProxy->Release();
            Weak.pProxy = 0;
        }
    }
    bool eq = (p == ch);
    if (p)
        p->Release();
    return eq;
}

}
}   // namespace ns_Scaleform_GFx_FocusGroupDescr_IsFocused

// @f4 0x142103610  Scaleform/gfx/GFx_PlayerImpl.cpp:4718
namespace ns_Scaleform_GFx_MovieImpl_IsFocused {
namespace Scaleform {
struct MemoryHeap {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void Free(void* ptr); // +0x60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable volatile int RefCount; // +0x08

    bool AddRef_NotZero() {
        int rc = RefCount;
        if (rc != 0) {
            RefCount = rc + 1;
            return true;
        }
        return false;
    }
    void Release() const;
};

struct WeakPtrProxy {
    unsigned int RefCount;     // +0x00
    unsigned int pad04;
    RefCountNTSImpl* pObject;  // +0x08

    void Release() {
        if (--RefCount == 0) {
            Scaleform_Memory_pGlobalHeap->Free(this);
        }
    }
    RefCountNTSImpl* GetObjectAddRef() {
        RefCountNTSImpl* obj = pObject;
        if (obj) {
            int rc = obj->RefCount;
            if (rc == 0) {
                return 0;
            }
            obj->RefCount = rc + 1;
            ++obj->RefCount;
            obj->Release();
            return obj;
        }
        return 0;
    }
};

struct WeakPtr {
    WeakPtrProxy* pProxy;

    __forceinline RefCountNTSImpl* GetPtr() {
        RefCountNTSImpl* res = 0;
        if (pProxy) {
            if (pProxy->pObject) {
                res = pProxy->GetObjectAddRef();
            } else {
                pProxy->Release();
                pProxy = 0;
            }
        }
        return res;
    }
};

struct FocusGroup {
    WeakPtr LastFocused; // +0x00
    char pad08[0x58];
}; // size 0x60

struct MovieImpl {
    char pad00[0x2978];
    FocusGroup FocusGroups[15]; // +0x2978
    char pad2F18[0x38];
    unsigned int FocusGroupCount;         // +0x2F50

    bool IsFocused(RefCountNTSImpl* pchar);
};

bool MovieImpl::IsFocused(RefCountNTSImpl* ch) {
    for (unsigned int i = 0; i < FocusGroupCount; ++i) {
        RefCountNTSImpl* p = FocusGroups[i].LastFocused.GetPtr();
        bool eq = (p == ch);
        if (p) {
            p->Release();
        }
        if (eq) {
            return true;
        }
    }
    return false;
}

}
}   // namespace ns_Scaleform_GFx_MovieImpl_IsFocused

// @f4 0x142103750  Scaleform/gfx/GFx_PlayerImpl.cpp:5698
namespace ns_Scaleform_GFx_MovieImpl_IsGeolocationSupported {
struct GeolocationInterface
{
    virtual void unk00() const;
    virtual void RegisterGeolocation() const;
    virtual void UnregisterGeolocation() const;
    virtual void IsGeolocationMuted() const;
    virtual bool IsSupported() const;
};

struct StateHolder
{
    GeolocationInterface* value;
};

struct StateBag
{
    virtual void unk00() const;
    virtual void unk01() const;
    virtual void unk02() const;
    virtual GeolocationInterface* GetStateAddRef(int kind) const;
};

namespace Scaleform {
namespace GFx {

class MovieImpl
{
public:
    char reserved[0x10];
    StateBag stateBag;

    bool IsGeolocationSupported() const;
};

} // namespace GFx
} // namespace Scaleform

extern "C" void Scaleform_RefCountImpl_Release(GeolocationInterface* object);

// src: PC_PDB_2019 0x142103750
bool Scaleform::GFx::MovieImpl::IsGeolocationSupported() const
{
    StateHolder holder;
    holder.value = stateBag.GetStateAddRef(11);
    if (holder.value)
    {
        bool supported = holder.value->IsSupported();
        Scaleform_RefCountImpl_Release(holder.value);
        return supported;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_IsGeolocationSupported

// @f4 0x142103840  Scaleform/gfx/GFx_PlayerImpl.h:939
namespace ns_Scaleform_GFx_MovieImpl_IsMovieFocused {
struct MovieImpl {
    char m_pad_0x0[0x2f80];
    unsigned m_value;
};

unsigned Scaleform_GFx_MovieImpl_IsMovieFocused(MovieImpl* self) { return (self->m_value >> 18) & 1; }
}   // namespace ns_Scaleform_GFx_MovieImpl_IsMovieFocused

// @f4 0x142103850  Scaleform/render/render_types2d.h:408
struct TargetStruct
{
    float field_00;
    float field_04;
    float field_08;
    float field_0c;
};

extern "C" bool Scaleform_Render_Rect_float_IsNormal(const TargetStruct* self)
{
    if (self->field_08 >= self->field_00)
    {
        if (self->field_0c >= self->field_04)
        {
            return true;
        }
    }

    return false;
}

// @f4 0x142103870  Scaleform/kernel/sf_list.h:154
namespace ns_Scaleform_List_IsNull_DrawingContext {
struct BaseA {
    uint8_t pad00[0x10];
};
struct BaseB {
    uint64_t value;
};
struct DrawingContext : BaseA, BaseB {
};

bool Scaleform_List_IsNull_DrawingContext(BaseB* base, DrawingContext* p)
{
    return p == static_cast<DrawingContext*>(base);
}
}   // namespace ns_Scaleform_List_IsNull_DrawingContext

// @f4 0x142103890  Scaleform/render/render_types2d.h:406
extern "C" bool Scaleform_Render_Rect_float_IsNull(const float* self)
{
    if (self[2] == self[0] && self[3] == self[1])
    {
        return true;
    }
    return false;
}

// @f4 0x1421038b0  Scaleform/kernel/sf_keycodes.h:201
namespace ns_Scaleform_KeyModifiers_IsNumToggled {
struct KeyModifiers
{
    uint32_t Scaleform_KeyModifiers_IsNumToggled() const;

    uint8_t unkBits : 4; // 0x00
    uint8_t flag : 1;    // bit 4
};

// Returns flag bit 4.
uint32_t KeyModifiers::Scaleform_KeyModifiers_IsNumToggled() const
{
    return flag;
}
}   // namespace ns_Scaleform_KeyModifiers_IsNumToggled

// @f4 0x1421038c0  Scaleform/gfx/GFx_PlayerImpl.h:882
namespace ns_Scaleform_GFx_MovieImpl_IsPaused {
struct MovieImpl {
    char m_pad_0x0[0x2f80];
    unsigned m_value;
};

unsigned Scaleform_GFx_MovieImpl_IsPaused(MovieImpl* self) { return (self->m_value >> 20) & 1; }
}   // namespace ns_Scaleform_GFx_MovieImpl_IsPaused

// @f4 0x1421038d0  Scaleform/gfx/GFx_Input.h:267
namespace ns_Scaleform_GFx_InputEventsQueue_IsQueueEmpty {
struct InputEventsQueue
{
    uint8_t unk00[0x1f48];
    uint64_t unk1f48;
    uint32_t unk1f50;
    uint32_t unk1f54;
    uint32_t unk1f58;
};

extern "C" bool Scaleform_GFx_InputEventsQueue_IsQueueEmpty(InputEventsQueue* self)
{
    if (self->unk1f48 != 0 || self->unk1f58 != 0)
    {
        return false;
    }
    return true;
}
}   // namespace ns_Scaleform_GFx_InputEventsQueue_IsQueueEmpty

// @f4 0x1421038f0  Scaleform/gfx/GFx_InteractiveObject.h:112
namespace ns_Scaleform_GFx_InteractiveObject_IsReqPartialAdvanceFlagSet {
struct InteractiveObject {
    char m_pad_0x0[0xb8];
    unsigned m_value;
    unsigned IsReqPartialAdvanceFlagSet();
};

unsigned InteractiveObject::IsReqPartialAdvanceFlagSet() { return (m_value >> 20) & 1; }
}   // namespace ns_Scaleform_GFx_InteractiveObject_IsReqPartialAdvanceFlagSet

// @f4 0x142103900  Scaleform/kernel/sf_keycodes.h:202
namespace ns_Scaleform_KeyModifiers_IsScrollToggled {
struct KeyModifiers
{
    uint32_t Scaleform_KeyModifiers_IsScrollToggled() const;

    uint8_t unkBits : 5; // 0x00
    uint8_t flag : 1;    // bit 5
};

// Returns flag bit 5.
uint32_t KeyModifiers::Scaleform_KeyModifiers_IsScrollToggled() const
{
    return flag;
}
}   // namespace ns_Scaleform_KeyModifiers_IsScrollToggled

// @f4 0x142103910  Scaleform/render/Render_DrawableImage.h:76
namespace ns_Scaleform_Render_DrawableImageContext_IsShutdownComplete {
struct DrawableImageContext;

struct DrawableImageContext
{
	char pad00[0x30];
	unsigned __int64 RContext;
    unsigned char IsShutdownComplete();
};

unsigned char Scaleform_Render_ContextImpl_Context_IsShutdownComplete(unsigned __int64);

unsigned char DrawableImageContext::IsShutdownComplete()
{
	unsigned __int64 u302 = RContext;
	if (u302)
	{
	unsigned char shutdownComplete = Scaleform_Render_ContextImpl_Context_IsShutdownComplete(u302);
	if (!(unsigned char)shutdownComplete)
	{
	return (unsigned char)shutdownComplete;
	}
	}
	return 1;
}
}   // namespace ns_Scaleform_Render_DrawableImageContext_IsShutdownComplete

// @f4 0x142103940  Scaleform/gfx/GFx_PlayerImpl.h:800
namespace ns_Scaleform_GFx_MovieImpl_IsShutdownRenderingComplete {
// Scaleform_Render_ContextImpl_Context_IsShutdownComplete tests a lock-like object for a particular state.
bool Scaleform_Render_ContextImpl_Context_IsShutdownComplete(void* object);

// Stand-in for the sub-object reached through the owning object's 0x30f8 field.
struct DrawableImageContext {
    char unk00[0x30];
    void* RContext;
};

// Stand-in for the owning object.  src: offsets observed in the function
struct MovieImpl {
    char unk00[0x2fe0];
    char field_2fe0;
    char unk2fe1[0x117];
    DrawableImageContext* field_30f8;

    bool Scaleform_GFx_MovieImpl_IsShutdownRenderingComplete();
};

bool MovieImpl::Scaleform_GFx_MovieImpl_IsShutdownRenderingComplete() {
    return Scaleform_Render_ContextImpl_Context_IsShutdownComplete(&field_2fe0)
        && (field_30f8 == nullptr
            || field_30f8->RContext == nullptr
            || Scaleform_Render_ContextImpl_Context_IsShutdownComplete(field_30f8->RContext));
}
}   // namespace ns_Scaleform_GFx_MovieImpl_IsShutdownRenderingComplete

// @f4 0x1421039a0  Scaleform/gfx/GFx_Input.h:436
namespace ns_Scaleform_GFx_MouseState_IsTopmostEntityChanged {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0A();
    virtual void vfn0B();
    virtual void Free(void* ptr);
};

class RefCountNTSImpl {
public:
    void Release() const;

    void* vtable;
    mutable volatile int RefCount;
};

class WeakPtrProxy {
public:
    uint32_t RefCount;
    RefCountNTSImpl* pObject;
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T>
class WeakPtr {
public:
    T* Pin() const {
        T* result = 0;
        WeakPtrProxy* proxy = pProxy;
        if (proxy) {
            T* obj = static_cast<T*>(proxy->pObject);
            if (obj) {
                result = obj;
                int count = obj->RefCount;
                if (count == 0) {
                    result = 0;
                } else {
                    obj->RefCount = count + 1;
                    ++obj->RefCount;
                    obj->Release();
                }
            } else {
                if (--proxy->RefCount == 0) {
                    Scaleform_Memory_pGlobalHeap->Free(proxy);
                }
                pProxy = 0;
            }
        }
        return result;
    }

    mutable WeakPtrProxy* pProxy;
};

namespace GFx {

class InteractiveObject : public RefCountNTSImpl {
};

class MouseState {
public:
    bool IsTopmostEntityChanged() const;

    WeakPtr<InteractiveObject> TopmostEntity;
    WeakPtr<InteractiveObject> PrevTopmostEntity;
    WeakPtr<InteractiveObject> ActiveEntity;
    uint64_t MouseButtonDownEntities0;
    uint64_t MouseButtonDownEntities1;
    uint64_t MouseButtonDownEntities2;
    uint32_t CurButtonsState;
    uint32_t PrevButtonsState;
    float LastPositionX;
    float LastPositionY;
    uint32_t mPresetCursorType;
    uint32_t CursorType;
    int WheelDelta;
    bool TopmostEntityIsNull : 1;
    bool PrevTopmostEntityWasNull : 1;
    bool MouseInsideEntityLast : 1;
    bool MouseMoved : 1;
    bool Activated : 1;
};

// src: PC_PDB_2019 0x1421039a0
bool MouseState::IsTopmostEntityChanged() const {
    InteractiveObject* topmost = 0;
    WeakPtrProxy* proxy = TopmostEntity.pProxy;
    if (proxy) {
        if (proxy->pObject) {
            topmost = static_cast<InteractiveObject*>(proxy->pObject);
            int count = topmost->RefCount;
            if (count == 0) {
                topmost = 0;
            } else {
                topmost->RefCount = count + 1;
                ++topmost->RefCount;
                topmost->Release();
            }
        } else {
            if (--proxy->RefCount == 0) {
                Scaleform_Memory_pGlobalHeap->Free(proxy);
            }
            TopmostEntity.pProxy = 0;
        }
    }

    InteractiveObject* prevTopmost = 0;
    WeakPtrProxy* prevProxy = PrevTopmostEntity.pProxy;
    if (prevProxy) {
        if (prevProxy->pObject) {
            prevTopmost = static_cast<InteractiveObject*>(prevProxy->pObject);
            int count = prevTopmost->RefCount;
            if (count == 0) {
                prevTopmost = 0;
            } else {
                prevTopmost->RefCount = count + 1;
                ++prevTopmost->RefCount;
                prevTopmost->Release();
            }
        } else {
            if (--prevProxy->RefCount == 0) {
                Scaleform_Memory_pGlobalHeap->Free(prevProxy);
            }
            PrevTopmostEntity.pProxy = 0;
        }
    }

    bool changed = (topmost != prevTopmost) ||
                   (!topmost && !TopmostEntityIsNull) ||
                   (!prevTopmost && !PrevTopmostEntityWasNull);
    if (prevTopmost) {
        prevTopmost->Release();
    }
    if (topmost) {
        topmost->Release();
    }
    return changed;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_MouseState_IsTopmostEntityChanged

// @f4 0x142103aa0  Scaleform/gfx/GFx_PlayerImpl.cpp:379
// Always true (a trivial override).
bool Scaleform_GFx_MovieImpl_IsValid()
{
    return true;
}

// @f4 0x142103ab0  Scaleform/gfx/GFx_Log.h:183
// Always true (a trivial override).
bool Scaleform_GFx_LogBase_Scaleform_GFx_StateBagImpl_IsVerboseActionErrors()
{
    return true;
}

// @f4 0x142103ac0  Scaleform/kernel/sf_alg.h:955
unsigned int Scaleform_Alg_ByteUtil_LEToSystem(unsigned short value)
{
    return value;
}

// @f4 0x142103ad0  Scaleform/gfx/GFx_PlayerImpl.cpp:5848
void Scaleform_HashSetBase_Set_GFx_PlayerImpl(uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_MovieImpl_LoadRegisteredFonts(int64_t self,uint64_t fonts)

{

  int64_t index;

  int64_t value2;

  uint64_t uStackX_8;

  value2 = *(int64_t *)(self + 0x2fa0);

  if (value2 != 0) {

    index = 0;

    do {

      uStackX_8 = *(uint64_t *)(*(int64_t *)(index + 8 + *(int64_t *)(self + 0x2f98)) + 0x18)

      ;

      Scaleform_HashSetBase_Set_GFx_PlayerImpl((uint64_t)(fonts),(uint64_t)(fonts),(uint64_t)(&uStackX_8));

      index = index + 0x10;

      value2 = value2 + -1;

    } while (value2 != 0);

  }

  return;

}

// @f4 0x142104160  Scaleform/gfx/GFx_PlayerImpl.cpp:1202
namespace ns_Scaleform_GFx_MovieImpl_MakeViewAndPersp3D {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142104160
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<class T>
class AtomicValueBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Max(const T a, const T b)
    { return (b < a) ? a : b; }
}}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
};
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline T Width() const     { return x2-x1; }
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace Render {
template <class T>
class Point3
{
public:
    T   x;
    T   y;
    T   z;
    inline Point3(T x2, T y2, T z2)               { SetPoint(x2,y2, z2); }
    inline void SetPoint(T x2, T y2, T z2)         { x=x2; y=y2; z=z2;}
    inline T Magnitude() const                     { return sqrt(x*x+y*y+z*z); }
    inline void Normalize()
    {
        T length = Magnitude();
        x = x/length;
        y = y/length;
        z = z/length;
    }
    inline const Point3<T>   operator - (const Point3<T> &pt) const  { return Point3<T>(x-pt.x, y-pt.y, z-pt.z); }
};
typedef Point3<float> Point3F;
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    public:
         void ViewRH(const Point3<T>& eyePt, const Point3<T>& lookAtPt, const Point3<T>& upVec);
         void ViewLH(const Point3<T>& eyePt, const Point3<T>& lookAtPt, const Point3<T>& upVec);
         void View  (const Point3<T>& eyePt, const Point3<T>& viewVector, const Point3<T>& upVec);
    };
    template<typename T>
    inline void Matrix3x4<T>::ViewRH(const Point3<T>& eyePt, const Point3<T>& lookAtPt, const Point3<T>& upVec)
    {
        Point3<T> zAxis = (eyePt - lookAtPt);
        zAxis.Normalize();
        View(eyePt, zAxis, upVec);
    }
    template<typename T>
    inline void Matrix3x4<T>::ViewLH(const Point3<T>& eyePt, const Point3<T>& lookAtPt, const Point3<T>& upVec)
    {
        Point3<T> zAxis = (lookAtPt - eyePt);
        zAxis.Normalize();
        View(eyePt, zAxis, upVec);
    }
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
     void PerspectiveOffCenterLH(T focalLength, T viewMinX, T viewMaxX, T viewMinY, T viewMaxY, T fNearZ, T fFarZ);
     void PerspectiveOffCenterRH(T focalLength, T viewMinX, T viewMaxX, T viewMinY, T viewMaxY, T fNearZ, T fFarZ);
     void OrthoOffCenterRH(T viewMinX, T viewMaxX, T viewMinY, T viewMaxY, T fNearZ, T fFarZ);
     void OrthoOffCenterLH(T viewMinX, T viewMaxX, T viewMinY, T viewMaxY, T fNearZ, T fFarZ);
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
};
}}}
namespace Scaleform {
namespace GFx {
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie
{
public:
    static void MakeViewAndPersp3D(Matrix3F *matView, Matrix4F *matPersp,
        const RectF &vfr,
        const PointF &projCenter,
        float fieldOfView=55.0f,
        float focalLength=0,
        bool bInvertY=false);
};
}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx {
void MovieImpl::MakeViewAndPersp3D(Matrix3F *matView, Matrix4F *matPersp,
                                   const RectF &frameRect,
                                   const PointF &projCenter,
                                   float fieldOfView,
                                   float focalLength,
                                   bool bInvertY)
{
    float displayWidth = fabs(frameRect.Width());
    const float nearZ = focalLength ? focalLength / 100.0f : 1.0f;
    const float farZ  = focalLength ? focalLength * 100.0f : Alg::Max(displayWidth, 100000.0f);
    float r = frameRect.x2 - projCenter.x;
    float l = -(projCenter.x - frameRect.x1);
    float b = -(frameRect.y2 - projCenter.y);
    float t = projCenter.y - frameRect.y1;
    float fovYAngle = (float)(double(fieldOfView)*((double(3.14159265358979323846)))/(double(180.0)));
    float pixelPerUnitRatio = displayWidth*.5f;
    float eyeZ;
    if (focalLength)
        eyeZ = focalLength;
    else
        eyeZ = (fieldOfView <= 0) ? pixelPerUnitRatio : (pixelPerUnitRatio/tanf(fovYAngle/2.f));
    if (matView)
    {
        Point3F vEyePt( projCenter.x, projCenter.y, (-eyeZ < -farZ) ? -farZ : -eyeZ);
        Point3F vLookatPt(projCenter.x, projCenter.y, 0);
        Point3F vUpVec( 0, bInvertY ? 1.f : -1.f, 0 );
        if (bInvertY)
            matView->ViewLH(vEyePt, vLookatPt, vUpVec );
        else
            matView->ViewRH(vEyePt, vLookatPt, vUpVec );
    }
    if (matPersp)
    {
        if (fieldOfView <= 0)
        {
            if (bInvertY)
                matPersp->OrthoOffCenterLH(l, r, b, t, nearZ, farZ);
            else
                matPersp->OrthoOffCenterRH(l, r, b, t, nearZ, farZ);
        }
        else
        {
            if (bInvertY)
                matPersp->PerspectiveOffCenterLH(eyeZ, l, r, b, t, nearZ, farZ);
            else
                matPersp->PerspectiveOffCenterRH(eyeZ, l, r, b, t, nearZ, farZ);
        }
    }
}
}}
}   // namespace ns_Scaleform_GFx_MovieImpl_MakeViewAndPersp3D

// @f4 0x1421044f0  Scaleform/render/Render_Font.h:344
namespace ns_Scaleform_Render_Font_MatchFont {
int Scaleform_String_CompareNoCase_SF_String(void* object, void* context);

struct Font;

struct NodeVTable
{
    void* unk00;
    void* (*unk08)(Font* self);
};

struct Font
{
    NodeVTable* vtable;
    uint8_t unk08[0x14];
    uint32_t Flags;
    bool MatchFont(void* context, uint32_t flags);
};

bool Font::MatchFont(void* name, uint32_t matchFlags)
{
    uint32_t bits = matchFlags;
    uint32_t high = (matchFlags & 0x300) != 0 ? 0xFFFFFFFFu : 0u;
    uint32_t low = (matchFlags & 0x10) | 3;
    uint32_t mask = (high & 0x300) | low;
    mask &= Flags;
    uint32_t expected = bits & 0x313;
    if (mask == expected)
    {
        void* object = vtable->unk08(this);
        if (Scaleform_String_CompareNoCase_SF_String(object, name) == 0)
            return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_Font_MatchFont

// @f4 0x1421045b0  Scaleform/render/render_point3.h:68
namespace ns_Scaleform_Render_Point3_float_Normalize {
struct Point3F {
    float x;
    float y;
    float z;

    void Scaleform_Render_Point3_float_Normalize();
};

// Scales the point to unit length.
void Point3F::Scaleform_Render_Point3_float_Normalize() {
    float length = sqrtf(x * x + y * y + z * z);
    x /= length;
    y /= length;
    z /= length;
}
}   // namespace ns_Scaleform_Render_Point3_float_Normalize

// @f4 0x142104630  Scaleform/gfx/GFx_PlayerImpl.cpp:3222
namespace ns_Scaleform_GFx_MovieImpl_NotifyMouseState {
namespace Scaleform
{
	namespace Render
	{
		template <class T>
		class Point  // src: Scaleform SDK
		{
		public:
			Point() {}
			Point(T a_x, T a_y) : x(a_x), y(a_y) {}

			T x, y;
		};

		template <class T>
		class Matrix2x4  // src: Scaleform SDK
		{
		public:
			void TransformByInverse(Point<T>* a_result, const Point<T>& a_point) const;

			T m[2][4];
		};
	}

	namespace GFx
	{
		class InputEventsQueue  // src: Scaleform SDK
		{
		public:
			void AddMouseMove(unsigned a_mouseIndex, const Render::Point<float>& a_pos);
			void AddMouseButtonEvent(unsigned a_mouseIndex, const Render::Point<float>& a_pos, unsigned a_buttonsSt, unsigned a_flags);
		};

		struct MouseState
		{
			uint8_t  unk00[0x30];
			uint32_t buttonsState;  // 30
			uint8_t  unk34[0x1C];
		};

		class MovieImpl  // src: Scaleform SDK
		{
		public:
			void NotifyMouseState(float a_x, float a_y, unsigned a_buttons, unsigned a_mouseIndex);

			uint8_t                   unk0000[0x110];
			Render::Matrix2x4<float>  viewportMatrix;  // 0110
			uint8_t                   unk0130[0x138];
			InputEventsQueue          inputEvents;     // 0268
			uint8_t                   unk0269[0x1F67];
			MouseState                mouseState[1];   // 21D0 (GFX_MAX_MICE_SUPPORTED = 1)
			uint32_t                  mouseCount;      // 2220
		};
	}
}

using namespace Scaleform;
using namespace Scaleform::GFx;

void MovieImpl::NotifyMouseState(float x, float y, unsigned buttons, unsigned mouseIndex)
{
	Render::Point<float> pt;
	viewportMatrix.TransformByInverse(&pt, Render::Point<float>(x, y));
	if (mouseIndex >= mouseCount)
		return;
	inputEvents.AddMouseMove(mouseIndex, pt);
	unsigned prevButtons = mouseState[mouseIndex].buttonsState;
	unsigned mask = 1;
	for (unsigned i = 0; i < 16; ++i, mask <<= 1) {
		unsigned curButton = buttons & mask;
		if (curButton && !(prevButtons & mask))
			inputEvents.AddMouseButtonEvent(mouseIndex, pt, curButton, 0);
		else if ((prevButtons & mask) && !curButton)
			inputEvents.AddMouseButtonEvent(mouseIndex, pt, mask & prevButtons, 0x80);
	}
}
}   // namespace ns_Scaleform_GFx_MovieImpl_NotifyMouseState

// @f4 0x1421047d0  Scaleform/render/Render_Matrix4x4.h:1219
struct Matrix4 { float m[16]; };
void Scaleform_Render_Matrix4x4_float_OrthoOffCenterLH(Matrix4* self, float left, float right, float top, float bottom, float nearPlane, float farPlane)
{
    memset(self, 0, sizeof(*self));
    self->m[0] = 2.0f / (right - left);
    self->m[5] = 2.0f / (bottom - top);
    self->m[10] = 1.0f / (farPlane - nearPlane);
    self->m[11] = nearPlane / (nearPlane - farPlane);
    self->m[3] = (left + right) / (left - right);
    self->m[7] = (top + bottom) / (top - bottom);
    self->m[15] = 1.0f;
}

// @f4 0x1421048c0  Scaleform/render/Render_Matrix4x4.h:1203
namespace ns_Scaleform_Render_Matrix4x4_float_OrthoOffCenterRH {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Matrix4x4.h, Matrix4x4<T>::OrthoOffCenterRH (float)
// src: PC_PDB_2019 0x1421048c0
typedef unsigned long long size_t;
extern "C" void* memset(void* dest, int value, size_t count);

namespace Scaleform { namespace Render {

template<typename T> class Matrix4x4
{
public:
    T M[4][4];

    void Clear() { memset(M, 0, sizeof(M)); }
    void OrthoOffCenterRH(T viewMinX, T viewMaxX, T viewMinY, T viewMaxY, T fNearZ, T fFarZ);
};

template<>
void Matrix4x4<float>::OrthoOffCenterRH(float viewMinX, float viewMaxX, float viewMinY, float viewMaxY, float fNearZ, float fFarZ)
{
    Clear();

    float dz = fNearZ - fFarZ;
    M[0][0] = 2.f / (viewMaxX-viewMinX);
    M[1][1] = 2.f / (viewMaxY-viewMinY);
    M[2][2] = 1.f / dz;
    M[2][3] = fNearZ / dz;
    M[3][3] = 1;
    M[0][3] = (viewMinX+viewMaxX) / (viewMinX-viewMaxX);
    M[1][3] = (viewMinY+viewMaxY) / (viewMinY-viewMaxY);
}

}}
}   // namespace ns_Scaleform_Render_Matrix4x4_float_OrthoOffCenterRH

// @f4 0x1421049b0  Scaleform/render/Render_Matrix4x4.h:1160
namespace ns_Scaleform_Render_Matrix4x4_float_PerspectiveOffCenterLH {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix4x4
{
public:
    void Clear() { memset(M, 0, sizeof(M)); }

    // Left-handed perspective projection of the view window [l, r] x [b, t] at focal distance f, with depth range [zn, zf].
    // src: PC_PDB_2019 0x1421049b0
    void PerspectiveOffCenterLH(T focalLength, T viewMinX, T viewMaxX, T viewMinY, T viewMaxY, T fNearZ, T fFarZ)
    {
        Clear();
        M[0][0] = 2.0f * focalLength / (viewMaxX - viewMinX);
        M[1][1] = 2.0f * focalLength / (viewMaxY - viewMinY);
        M[2][2] = fFarZ / (fFarZ - fNearZ);
        M[3][2] = 1.0f;
        M[2][3] = fNearZ * fFarZ / (fNearZ - fFarZ);
        M[0][2] = (viewMinX + viewMaxX) / (viewMinX - viewMaxX);
        M[1][2] = (viewMinY + viewMaxY) / (viewMinY - viewMaxY);
    }

    T M[4][4];
};

template void Matrix4x4<float>::PerspectiveOffCenterLH(float f, float l, float r, float b, float t, float zn, float zf);

}
}
}   // namespace ns_Scaleform_Render_Matrix4x4_float_PerspectiveOffCenterLH

// @f4 0x142104aa0  Scaleform/render/Render_Matrix4x4.h:1144
namespace ns_Scaleform_Render_Matrix4x4_float_PerspectiveOffCenterRH {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Matrix4x4.h (Matrix4x4<T>::PerspectiveOffCenterRH, Clear)
// src: Scaleform GFx 4.3.28, Src/Render/Render_Matrix4x4.h (Matrix4x4Data<float> with SF_SIMD_ALIGN)
// src: PC_PDB_2019 0x142104aa0

namespace Scaleform {
namespace Render {

template<typename T> class Matrix4x4Data
{
public:
    static const unsigned Rows = 4;
    T M[Rows][4];
};

template<> class Matrix4x4Data<float>
{
public:
    static const unsigned Rows = 4;
    __declspec(align(16)) float M[Rows][4];   // SF_SIMD_ALIGN (SF_SIMD_SSE.h:27)
};

template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    using Matrix4x4Data<T>::M;

    void Clear() { memset(M, 0, sizeof(M)); }

    void PerspectiveOffCenterRH(T focalLength, T viewMinX, T viewMaxX, T viewMinY, T viewMaxY, T fNearZ, T fFarZ);
};

template<>
void Matrix4x4<float>::PerspectiveOffCenterRH(float focalLength, float viewMinX, float viewMaxX,
                                              float viewMinY, float viewMaxY, float fNearZ, float fFarZ)
{
    Clear();

    float dz = fNearZ - fFarZ;
    M[0][0] = 2.f * focalLength / (viewMaxX-viewMinX);
    M[1][1] = 2.f * focalLength / (viewMaxY-viewMinY);
    M[2][2] = fFarZ / dz;
    M[3][2] = -1;
    M[2][3] = fNearZ * fFarZ / dz;
    M[0][2] = (viewMinX+viewMaxX) / (viewMaxX-viewMinX);
    M[1][2] = (viewMinY+viewMaxY) / (viewMaxY-viewMinY);
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Matrix4x4_float_PerspectiveOffCenterRH

// @f4 0x142104c80  Scaleform/gfx/GFx_PlayerImpl.cpp:4977
namespace ns_Scaleform_GFx_MovieImpl_PrintObjectsReport {
void Scaleform_RefCountImpl_Release(void* p);

class ASMovieRootBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void* Slot33(void* a, void* b, void* c);
    virtual void v34();
    virtual void* Slot35(void* a);
};

struct MovieImpl
{
    char pad[0x18];
    ASMovieRootBase* backend;   // 0x18

    void Scaleform_GFx_MovieImpl_PrintObjectsReport(void* a, void* b, void* c, void** out, void* arg);
};

void MovieImpl::Scaleform_GFx_MovieImpl_PrintObjectsReport(void* flags, void* log, void* swfName, void** root, void* heap)
{
    backend->Slot33(flags, log, swfName);
    if (root)
    {
        void* result = backend->Slot35(heap);
        if (*root)
            Scaleform_RefCountImpl_Release(*root);
        *root = result;
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_PrintObjectsReport

// @f4 0x142104ce0  Scaleform/gfx/GFx_PlayerImpl.cpp:2012
namespace ns_Scaleform_GFx_MovieImpl_ProcessAccelerometer {
namespace Scaleform
{
class MemoryHeap;

namespace Render
{
template <class T>
class Point;
}

namespace GFx
{
class ASString;
class DisplayObject;
class DisplayObjContainer;
class InteractiveObject;
class MovieDefImpl;
class MovieDefRootNode;
class MovieImpl;
class MouseState;
struct ProcessFocusKeyInfo;
enum FocusMovedType : int;

typedef Render::Point<float> PointF;

class InputEventsQueueEntry
{
public:
    enum QueueEntryType : int;

    struct AccelerometerEntry
    {
        int IdAcc;
        double Timestamp;
        double AccelerationX;
        double AccelerationY;
        double AccelerationZ;
    };

    struct GeolocationEntry
    {
        int IdGeo;
        double Latitude;
        double Longitude;
        double Altitude;
        double HAccuracy;
        double VAccuracy;
        double Speed;
        double Heading;
        double Timestamp;
    };

    union Entry
    {
        AccelerometerEntry accelerometerEntry;
        GeolocationEntry geolocationEntry;
    };

    QueueEntryType t;
    Entry u;
};

class EventId
{
public:
    enum IdCode
    {
        Event_AccelerometerUpdate = 0x1000024
    };

    explicit EventId(IdCode id)
        : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0), RollOverCnt(0), KeysState(0),
          MouseWheelDelta(0)
    {
        ControllerIndex = -1;
    }

    uint32_t Id;
    uint32_t WcharCode;
    uint32_t KeyCode;
    union
    {
        uint8_t AsciiCode;
        uint8_t ButtonId;
        unsigned TouchID;
    };
    uint8_t RollOverCnt;
    int8_t ControllerIndex;
    uint8_t KeysState;
    int8_t MouseWheelDelta;
};

class AccelerometerEventId : public EventId
{
public:
    AccelerometerEventId(int idAcc, double timestamp, double x, double y, double z)
        : EventId(Event_AccelerometerUpdate), IdAcc(idAcc), Timestamp(timestamp),
          AccelerationX(x), AccelerationY(y), AccelerationZ(z)
    {
    }

    int IdAcc;
    double Timestamp;
    double AccelerationX;
    double AccelerationY;
    double AccelerationZ;
};

class ASMovieRootBase
{
public:
    virtual ~ASMovieRootBase();
    virtual void SetMovie(MovieImpl* movie);
    virtual void AdvanceFrame(bool nextFrame);
    virtual void ChangeMouseCursorType(unsigned mouseIndex, unsigned cursorType);
    virtual bool CheckAvm();
    virtual void ClearDisplayList();
    virtual MovieDefRootNode* CreateMovieDefRootNode(MemoryHeap* heap, MovieDefImpl* definition,
                                                     bool imported);
    virtual void DoActions();
    virtual InteractiveObject* FindTarget(const ASString& path) const;
    virtual void ForceCollect(unsigned gcFlags);
    virtual void ForceEmergencyCollect();
    virtual void SuspendGC(bool suspend);
    virtual void ScheduleGC(unsigned gcFlags);
    virtual void GenerateMouseEvents(unsigned mouseIndex);
    virtual void GenerateTouchEvents(unsigned mouseIndex);
    virtual void GenerateGestureEvents(InteractiveObject* topmost, unsigned phase, const PointF& position,
                                       const PointF& offset, const PointF& scale, float rotation,
                                       unsigned gestureMask);
    virtual DisplayObjContainer* GetRootMovie(DisplayObject* object) const;
    virtual bool Init(MovieDefImpl* definition);
    virtual void NotifyMouseEvent(const InputEventsQueueEntry* entry, const MouseState& mouse, int index);
    virtual void NotifyOnResize();
    virtual void NotifyQueueSetFocus(InteractiveObject* character, unsigned controller, FocusMovedType type);
    virtual void NotifyTransferFocus(InteractiveObject* current, InteractiveObject* next, unsigned controller);
    virtual bool NotifyOnFocusChange(InteractiveObject* current, InteractiveObject* next, unsigned controller,
                                     FocusMovedType type, ProcessFocusKeyInfo* info);
    virtual void NotifyGamePadAnalogEvent(const EventId* event);
    virtual void NotifyStatusEvent(const EventId* event);
    virtual void NotifyAccelerometerEvent(const EventId* event, int eventId);
};

class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;
};

class StateBag
{
public:
    virtual ~StateBag();
};

class Movie : public RefCountImplCore, public StateBag
{
public:
    ASMovieRootBase* pASMovieRoot;
};

class MovieImpl : public Movie
{
public:
    void ProcessAccelerometer(const InputEventsQueueEntry* qe);
};

// src: PC_PDB_2019 0x142104ce0
void MovieImpl::ProcessAccelerometer(const InputEventsQueueEntry* qe)
{
    const InputEventsQueueEntry::AccelerometerEntry& entry = qe->u.accelerometerEntry;
    AccelerometerEventId eventId(entry.IdAcc, entry.Timestamp, entry.AccelerationX,
                                 entry.AccelerationY, entry.AccelerationZ);
    pASMovieRoot->NotifyAccelerometerEvent(&eventId, entry.IdAcc);
}
}
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ProcessAccelerometer

// @f4 0x142105b50  Scaleform/gfx/GFx_PlayerImpl.cpp:1988
namespace ns_Scaleform_GFx_MovieImpl_ProcessGamePadAnalog {
struct InputEventsQueueEntry;
struct MovieImpl;
struct ASMovieRootBase;

struct InputEventsQueueEntry
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    float mc; // +0xc
    float m10; // +0x10
    unsigned char m14; // +0x14
};

struct MovieImpl
{
    uint8_t pad0[0x18];
    ASMovieRootBase* m18; // +0x18
    void ProcessGamePadAnalog(InputEventsQueueEntry* apArg2);
};

struct ASMovieRootBase
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
};

struct StackObj20
{
    __int64 m0; // +0x0
    int m8; // +0x8
    unsigned char mc; // +0xc
    uint8_t padd[0x3];
    unsigned char m10; // +0x10
    unsigned char m11; // +0x11
    uint8_t m12;
    uint8_t m12_hi; // +0x12
    float m14; // +0x14
    float m18; // +0x18
};


void MovieImpl::ProcessGamePadAnalog(InputEventsQueueEntry* qe)
{
    StackObj20 eventId;
    float value = qe->mc;
    float value2 = qe->m10;
    ASMovieRootBase* value3 = m18;
    eventId.m8 = qe->m8;
    int value4 = qe->m14;
    eventId.m14 = value;
    eventId.m18 = value2;
    eventId.m11 = value4;
    eventId.m0 = 0x1000023;
    eventId.mc = 0;
    eventId.m10 = 0;
    eventId.m12 = 0x0; eventId.m12_hi = 0x0;
    value3->vf23(&eventId);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ProcessGamePadAnalog

// @f4 0x142105bb0  Scaleform/gfx/GFx_PlayerImpl.cpp:2024
namespace ns_Scaleform_GFx_MovieImpl_ProcessGeolocation {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142105bb0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef char                SInt8;
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<class T>
class AtomicValueBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
class Key
{
public:
    enum Code
    {
        None            = 0,
        A               = 65,
        B,
        C,
        D,
        E,
        F,
        G,
        H,
        I,
        J,
        K,
        L,
        M,
        N,
        O,
        P,
        Q,
        R,
        S,
        T,
        U,
        V,
        W,
        X,
        Y,
        Z,
        Num0            = 48,
        Num1,
        Num2,
        Num3,
        Num4,
        Num5,
        Num6,
        Num7,
        Num8,
        Num9,
        KP_0            = 96,
        KP_1,
        KP_2,
        KP_3,
        KP_4,
        KP_5,
        KP_6,
        KP_7,
        KP_8,
        KP_9,
        KP_Multiply,
        KP_Add,
        KP_Enter,
        KP_Subtract,
        KP_Decimal,
        KP_Divide,
        F1              = 112,
        F2,
        F3,
        F4,
        F5,
        F6,
        F7,
        F8,
        F9,
        F10,
        F11,
        F12,
        F13,
        F14,
        F15,
        Backspace       = 8,
        Tab,
        Clear           = 12,
        Return,
        Shift           = 16,
        Control,
        Alt,
        Pause,
        CapsLock        = 20,
        Escape          = 27,
        Space           = 32,
        PageUp,
        PageDown,
        End             = 35,
        Home,
        Left,
        Up,
        Right,
        Down,
        PrintScreen     = 44,
        Insert          = 45,
        Delete,
        Help,
        NumLock         = 144,
        ScrollLock      = 145,
        LeftShift       = 160,
        RightShift,
        LeftControl,
        RightControl,
        LeftAlt,
        RightAlt,
        Semicolon       = 186,
        Equal           = 187,
        Comma           = 188,
        Minus           = 189,
        Period          = 190,
        Slash           = 191,
        Bar             = 192,
        BracketLeft     = 219,
        Backslash       = 220,
        BracketRight    = 221,
        Quote           = 222,
        OEM_AX          = 0xE1,
        OEM_102         = 0xE2,
        ICO_HELP        = 0xE3,
        ICO_00          = 0xE4,
        KeyCount
    };
};
class KeyModifiers
{
public:
    UInt8   States;
    KeyModifiers() : States(0) { }
};
}
namespace Scaleform { namespace GFx {
class EventId;
class InteractiveObject;
}}
namespace Scaleform { namespace GFx {
class   ASString;
}}
namespace Scaleform { namespace Render {
template <class T>
class Point3
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform {
namespace GFx {
using Render::PointF;
enum FocusMovedType
{
    GFx_FocusMovedByMouse     = 1,
    GFx_FocusMovedByKeyboard  = 2,
    GFx_FocusMovedByAS        = 3
};
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
}}
namespace Scaleform {
namespace GFx {
class InputEventsQueueEntry;
class MouseState;
class ASMovieRootBase;
class Value : public ListNode<Value>
{
    friend class MovieImpl;
};
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObject;
class DisplayObjContainer;
struct ProcessFocusKeyInfo;
class MovieDefRootNode;
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
public:
    virtual void SetMovie(MovieImpl* pmovie);
    virtual void        AdvanceFrame(bool nextFrame) =0;
    virtual void        ChangeMouseCursorType(unsigned mouseIdx, unsigned newCursorType) =0;
    virtual bool        CheckAvm() =0;
    virtual void        ClearDisplayList() =0;
    virtual MovieDefRootNode* CreateMovieDefRootNode(MemoryHeap* pheap, MovieDefImpl *pdefImpl, bool importFlag = false) =0;
    virtual void        DoActions() =0;
    virtual InteractiveObject* FindTarget(const ASString& path) const =0;
    virtual void        ForceCollect(unsigned gcFlags) =0;
    virtual void        ForceEmergencyCollect() =0;
    virtual void        SuspendGC(bool suspend) = 0;
    virtual void        ScheduleGC(unsigned gcFlags) = 0;
    virtual void        GenerateMouseEvents(unsigned mouseIndex) =0;
    virtual void        GenerateTouchEvents(unsigned ) ;
    virtual void        GenerateGestureEvents(InteractiveObject* ,
                                              unsigned ,
                                              const PointF& ,
                                              const PointF& ,
                                              const PointF& ,
                                              float ,
                                              unsigned ) ;
    virtual DisplayObjContainer* GetRootMovie(DisplayObject* dobj = 0) const =0;
    virtual bool        Init(MovieDefImpl* pmovieDef) =0;
    virtual void        NotifyMouseEvent(const InputEventsQueueEntry* qe,
                                         const MouseState& ms, int mi) =0;
    virtual void        NotifyOnResize() =0;
    virtual void        NotifyQueueSetFocus(InteractiveObject* ch, unsigned controllerIdx, FocusMovedType fmt) =0;
    virtual void        NotifyTransferFocus(InteractiveObject* curFocused,
                                            InteractiveObject* pNewFocus,
                                            unsigned controllerIdx) =0;
    virtual bool        NotifyOnFocusChange(InteractiveObject* curFocused,
                                            InteractiveObject* toBeFocused,
                                            unsigned controllerIdx,
                                            FocusMovedType fmt,
                                            ProcessFocusKeyInfo* pfocusKeyInfo = 0) =0;
    virtual void        NotifyGamePadAnalogEvent(const EventId* id) ;
	virtual void        NotifyStatusEvent(const EventId* id) ;
	virtual void        NotifyAccelerometerEvent(const EventId* id, int evtIdAvv) ;
	virtual void        NotifyGeolocationEvent(const EventId* id, int evtIdAvv) ;
};
}}
namespace Scaleform { namespace GFx {
class InputEventsQueueEntry
{
public:
    enum QueueEntryType
    {
        QE_Mouse,
        QE_Key,
        QE_Touch,
        QE_Gesture,
        QE_AnalogGamePad,
		QE_Accelerometer,
		QE_Geolocation,
		QE_Status
    } t;
    struct MouseEntry
    {
    };
    struct KeyEntry
    {
    };
    struct GamePadAnalogEntry
    {
    };
    struct TouchEntry
    {
    };
    struct GestureEntry
    {
    };
	struct AccelerometerEntry
    {
    };
	struct GeolocationEntry
    {
		int IdGeo;
		double Latitude, Longitude, Altitude;
		double HAccuracy, VAccuracy, Speed, Heading, Timestamp;
    };
	struct StatusEntry
    {
    };
    union Entry
    {
        MouseEntry      mouseEntry;
        KeyEntry        keyEntry;
        TouchEntry      touchEntry;
        GestureEntry    gestureEntry;
        GamePadAnalogEntry  gamepadAnalogEntry;
		AccelerometerEntry accelerometerEntry;
		GeolocationEntry geolocationEntry;
		StatusEntry statusEntry;
    } u;
    const GeolocationEntry& GetGeolocationEntry() const { return u.geolocationEntry; }
};
class InputEventsQueue
{
public:
    typedef InputEventsQueueEntry                    QueueEntry;
};
class EventId
{
public:
    enum IdCode
    {
        Event_Invalid,
        Event_Load              = 0x000001,
        Event_EnterFrame        = 0x000002,
        Event_Unload            = 0x000004,
        Event_MouseMove         = 0x000008,
        Event_MouseDown         = 0x000010,
        Event_MouseUp           = 0x000020,
        Event_KeyDown           = 0x000040,
        Event_KeyUp             = 0x000080,
        Event_Data              = 0x000100,
        Event_Initialize        = 0x000200,
        Event_Press             = 0x000400,
        Event_Release           = 0x000800,
        Event_ReleaseOutside    = 0x001000,
        Event_RollOver          = 0x002000,
        Event_RollOut           = 0x004000,
        Event_DragOver          = 0x008000,
        Event_DragOut           = 0x010000,
        Event_KeyPress          = 0x020000,
        Event_Construct         = 0x040000,
        Event_PressAux          = 0x080000,
        Event_ReleaseAux        = 0x100000,
        Event_ReleaseOutsideAux = 0x200000,
        Event_DragOverAux       = 0x400000,
        Event_DragOutAux        = 0x800000,
        Event_AuxEventMask      = 0xF80000,
        Event_ButtonEventsMask  = 0xFBFC00,
        Event_LastCombined      = Event_DragOutAux,
        Event_NextAfterCombined = (Event_LastCombined << 1),
        Event_LoadStart         = Event_NextAfterCombined,
        Event_LoadError,
        Event_LoadProgress,
        Event_LoadInit,
        Event_SockClose,
        Event_SockConnect,
        Event_SockData,
        Event_SockXML,
        Event_XMLLoad,
        Event_XMLData,
        Event_MouseOver,
        Event_MouseOut,
        Event_Click,
        Event_DoubleClick,
        Event_MouseWheel,
        Event_Added,
        Event_Removed,
        Event_Activate,
        Event_Deactivate,
        Event_Render,
		Event_Resize,
        Event_FrameConstructed,
        Event_ExitFrame,
        Event_TouchBegin,
        Event_TouchEnd,
        Event_TouchMove,
        Event_TouchTap,
        Event_TouchOver,
        Event_TouchOut,
        Event_TouchRollOver,
        Event_TouchRollOut,
        Event_GestureBegin,
        Event_GestureEnd,
        Event_GestureUpdate,
        Event_GestureAll,
        Event_GamePadAnalogChange,
		Event_AccelerometerUpdate,
		Event_GeolocationUpdate,
		Event_Status,
        Event_End,
        Event_COUNT = 20 + (Event_End - Event_NextAfterCombined) + 5
    };
    UInt32              Id;
    UInt32              WcharCode;
    UInt32              KeyCode;
    union
    {
        UByte           AsciiCode;
        UInt8           ButtonId;
        unsigned        TouchID;
    };
    UInt8               RollOverCnt;
    union
    {
        SInt8           ControllerIndex;
        SInt8           MouseIndex;
        SInt8           KeyboardIndex;
    };
    KeyModifiers        KeysState;
    SInt8               MouseWheelDelta;
    EventId(UInt32 id)
        : Id(id), WcharCode(0), KeyCode(Key::None), AsciiCode(0),
        RollOverCnt(0), MouseWheelDelta(0)
    {
        ControllerIndex = -1;
    }
};
class GeolocationEventId : public EventId
{
public:
	int IdGeo;
	double Latitude, Longitude, Altitude;
	double HAccuracy, VAccuracy, Speed, Heading, Timestamp;
    GeolocationEventId(int idGeo, double latitude, double longitude, double altitude, double hAccuracy, double vAccuracy, double speed, double heading, double timestamp)
        : EventId(EventId::Event_GeolocationUpdate), IdGeo(idGeo), Latitude(latitude), Longitude(longitude), Altitude(altitude), HAccuracy(hAccuracy), VAccuracy(vAccuracy),
		Speed(speed), Heading(heading), Timestamp(timestamp)
    {
    }
};
}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie
{
public:
    void                ProcessGeolocation(const InputEventsQueue::QueueEntry* qe);
};
}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx {
void MovieImpl::ProcessGeolocation(const InputEventsQueue::QueueEntry* qe)
{;
    const InputEventsQueue::QueueEntry::GeolocationEntry& gEntry = qe->GetGeolocationEntry();
	GeolocationEventId eventId(gEntry.IdGeo, gEntry.Latitude, gEntry.Longitude, gEntry.Altitude, gEntry.HAccuracy, gEntry.VAccuracy, gEntry.Speed, gEntry.Heading, gEntry.Timestamp);
    pASMovieRoot->NotifyGeolocationEvent(&eventId, gEntry.IdGeo);
}
}}
}   // namespace ns_Scaleform_GFx_MovieImpl_ProcessGeolocation

// @f4 0x1421065e0  Scaleform/gfx/GFx_PlayerImpl.cpp:5502
namespace ns_Scaleform_GFx_MovieImpl_ProcessMovieDefToKillList {
extern "C" void* memmove_2(void* destination, const void* source, size_t size);

namespace Scaleform {
namespace GFx {

class Resource {
public:
    void Release();
};

class MovieImpl {
public:
    struct MDKillListEntry {
        uint64_t frame;
        Resource* movieDef;
    };

    struct KillList {
        MDKillListEntry* entries;
        size_t size;
        size_t capacity;

        void RemoveAt(size_t index);
    };

    uint64_t movieState[0x2fc0 / sizeof(uint64_t)];
    KillList MovieDefKillList;
    void* savedMovieRoot;
    struct RenderContextState {
        uint64_t captureState[33];
        uint64_t captureFrame;
    } RenderContext;

    void ProcessMovieDefToKillList();
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_MDKillListEntry(MovieImpl::KillList* list, const void* heapAddress, size_t size);

inline void MovieImpl::KillList::RemoveAt(size_t index)
{
    if (size == 1) {
        Scaleform_ArrayDataBase_ResizeNoConstruct_MDKillListEntry(this, this, 0);
    } else {
        Resource* movieDef = entries[index].movieDef;
        if (movieDef)
            movieDef->Release();

        MDKillListEntry* entry = entries + index;
        memmove_2(entry, entry + 1, (size - index - 1) * sizeof(*entry));
        --size;
    }
}

// src: PC_PDB_2019 0x1421065e0
void MovieImpl::ProcessMovieDefToKillList()
{
    if (MovieDefKillList.size) {
        size_t index = 0;
        const uint64_t captureFrame = RenderContext.captureFrame;
        while (index < MovieDefKillList.size) {
            if (captureFrame > MovieDefKillList.entries[index].frame)
                MovieDefKillList.RemoveAt(index);
            else
                ++index;
        }
    }
}

}
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ProcessMovieDefToKillList

// @f4 0x1421066a0  Scaleform/gfx/GFx_PlayerImpl.cpp:2000
namespace ns_Scaleform_GFx_MovieImpl_ProcessStatus {
struct MovieImpl {
    uint8_t unk00[0x18];
    void* ptr18;
};

struct InputEventsQueueEntry {
    uint8_t unk00[0x8];
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
};

extern "C" void Scaleform_GFx_MovieImpl_ProcessStatus(MovieImpl* self, InputEventsQueueEntry* qe)
{
    void* obj = self->ptr18;
    struct {
        uint32_t f00;
        uint32_t f04;
        uint32_t f08;
        uint8_t f0c;
        uint8_t unk_field_1[3];
        uint32_t f10;
        uint8_t unk_field_2[4];
        uint64_t f18;
        uint64_t f20;
        uint64_t f28;
        uint64_t f30;
    } eventId;
    eventId.f00 = 0x1000026;
    eventId.f04 = 0;
    eventId.f08 = 0;
    eventId.f0c = 0;
    eventId.f10 = 0xff00;
    eventId.f18 = qe->f08;
    eventId.f20 = qe->f10;
    eventId.f28 = qe->f18;
    eventId.f30 = qe->f20;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn)(void*, void*);
    Fn fn = reinterpret_cast<Fn>(vtable[0x18]);
    fn(obj, &eventId);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ProcessStatus

// @f4 0x142106700  Scaleform/gfx/GFx_PlayerImpl.cpp:5232
namespace ns_Scaleform_GFx_MovieImpl_ProcessUnloadQueue {
typedef void (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
void Scaleform_RefCountNTSImpl_Release(uint64_t);

void Scaleform_GFx_MovieImpl_ProcessUnloadQueue(int64_t self)

{
  int64_t *value1;
  int64_t *value2;
  int64_t *value3;

  value3 = *(int64_t **)(self + 0x2f78);
  if (value3 != (int64_t *)0x0) {
    do {
      value1 = (int64_t *)value3[0x14];
      value3[0x14] = 0;
      (*reinterpret_cast<const StoredCallback1*>((*value3 + 600)))((uint64_t)(value3));
      value2 = (int64_t *)value3[7];
      if (value2 != (int64_t *)0x0) {
        (*reinterpret_cast<const StoredCallback2*>((*value2 + 0x3a8)))((uint64_t)(value2), (uint64_t)(value3));
      }
      Scaleform_RefCountNTSImpl_Release((uint64_t)(value3));
      value3 = value1;
    } while (value1 != (int64_t *)0x0);
    *(uint64_t *)(self + 0x2f78) = 0;
  }
  return;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ProcessUnloadQueue

// @f4 0x142106790  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_FontDesc {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_FontDesc(void* self, void* param_rdx, uint64_t count);
extern "C" void Scaleform_GFx_Resource_AddRef(void* ptr);

struct Container {
    uint64_t* data;
    uint64_t count;
};

extern "C" void Scaleform_ArrayBase_PushBack_FontDesc(Container* self, uint64_t* val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_FontDesc(self, self, self->count + 1);

    uint64_t count = self->count;
    uint8_t* slot = reinterpret_cast<uint8_t*>(self->data) - 0x10 + (count << 4);

    if (slot != nullptr) {
        uint64_t* p0 = reinterpret_cast<uint64_t*>(val[0]);
        if (p0 != nullptr) {
            Scaleform_GFx_Resource_AddRef(p0);
        }
        *reinterpret_cast<uint64_t*>(slot) = val[0];

        uint64_t* p1 = reinterpret_cast<uint64_t*>(val[1]);
        if (p1 != nullptr) {
            Scaleform_GFx_Resource_AddRef(p1);
        }
        *reinterpret_cast<uint64_t*>(slot + 8) = val[1];
    }
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_FontDesc

// @f4 0x142106810  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_MDKillListEntry {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_MDKillListEntry(void* self, void* a, uint64_t count);
extern "C" void Scaleform_GFx_Resource_AddRef(void* ptr);

struct Cls {
    void* data;
    uint64_t size;
};

struct MDKillListEntry {
    uint64_t unk00;
    void* ptr08;
};

extern "C" void Scaleform_ArrayBase_PushBack_MDKillListEntry(Cls* self, MDKillListEntry* val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_MDKillListEntry(self, self, self->size + 1);
    MDKillListEntry* slot = reinterpret_cast<MDKillListEntry*>(
        reinterpret_cast<uint8_t*>(self->data) - 0x10 + (self->size << 4));
    if (slot != nullptr) {
        slot->unk00 = val->unk00;
        void* p = val->ptr08;
        if (p != nullptr) {
            Scaleform_GFx_Resource_AddRef(p);
        }
        slot->ptr08 = val->ptr08;
    }
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_MDKillListEntry

// @f4 0x142106870  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_ASIntervalTimerIntf {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_ASIntervalTimerIntf(Object* object, Object* target, uint64_t count);
void Scaleform_RefCountImpl_AddRef(void* source);

void Scaleform_ArrayBase_PushBack_ASIntervalTimerIntf(Object* object, void* const& val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_ASIntervalTimerIntf(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (val != NULL)
            Scaleform_RefCountImpl_AddRef(val);
        *last = val;
    }
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_ASIntervalTimerIntf

// @f4 0x1421068d0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_Ptr_InteractiveObject {
struct Counter
{
    uint8_t unknown000[8];
    uint32_t value;
};

struct Object
{
    Counter** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_InteractiveObject(Object* object, Object* target, uint64_t count);

void Scaleform_ArrayBase_PushBack_Ptr_InteractiveObject(Object* object, Counter* const& val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_InteractiveObject(object, object, object->count + 1);
    Counter** slot = &object->items[object->count - 1];
    if (slot != NULL)
    {
        Counter* counter = val;
        if (counter != NULL)
            ++counter->value;
        *slot = val;
    }
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_Ptr_InteractiveObject

// @f4 0x142106930  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_FontDesc {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_FontDesc(void* self, void* param_rdx, uint64_t count);
extern "C" void Scaleform_GFx_Resource_AddRef(void* ptr);

struct Container {
    uint64_t* data;
    uint64_t count;
};

extern "C" void Scaleform_ArrayData_PushBack_FontDesc(Container* self, uint64_t* val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_FontDesc(self, self, self->count + 1);

    uint64_t count = self->count;
    uint8_t* slot = reinterpret_cast<uint8_t*>(self->data) - 0x10 + (count << 4);

    if (slot != nullptr) {
        uint64_t* p0 = reinterpret_cast<uint64_t*>(val[0]);
        if (p0 != nullptr) {
            Scaleform_GFx_Resource_AddRef(p0);
        }
        *reinterpret_cast<uint64_t*>(slot) = val[0];

        uint64_t* p1 = reinterpret_cast<uint64_t*>(val[1]);
        if (p1 != nullptr) {
            Scaleform_GFx_Resource_AddRef(p1);
        }
        *reinterpret_cast<uint64_t*>(slot + 8) = val[1];
    }
}
}   // namespace ns_Scaleform_ArrayData_PushBack_FontDesc

// @f4 0x1421069a0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_IndirectTransPair {
void Scaleform_ArrayDataBase_ResizeNoConstruct_IndirectTransPair(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_IndirectTransPair(int64_t *self,int64_t *val)

{

  int64_t *destination1;

  int *destination2;

  int64_t *destination3;

  Scaleform_ArrayDataBase_ResizeNoConstruct_IndirectTransPair((uint64_t)(self),(uint64_t)(self),(uint64_t)(self[1] + 1));

  destination3 = (int64_t *)(*self + -0x20 + self[1] * 0x20);

  if (destination3 != (int64_t *)0x0) {

    if (*val != 0) {

      destination1 = (int64_t *)(*val + 8);

      *destination1 = *destination1 + 1;

    }

    *destination3 = *val;

    if (val[1] != 0) {

      destination2 = (int *)(val[1] + 8);

      *destination2 = *destination2 + 1;

    }

    destination3[1] = val[1];

    if (val[2] != 0) {

      destination2 = (int *)(val[2] + 8);

      *destination2 = *destination2 + 1;

    }

    destination3[2] = val[2];

    *(int *)(destination3 + 3) = (int)val[3];

  }

  return;

}
}   // namespace ns_Scaleform_ArrayData_PushBack_IndirectTransPair

// @f4 0x142106a20  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_MDKillListEntry {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_MDKillListEntry(void* self, void* a, uint64_t count);
extern "C" void Scaleform_GFx_Resource_AddRef(void* ptr);

struct Cls {
    void* data;
    uint64_t size;
};

struct MDKillListEntry {
    uint64_t unk00;
    void* ptr08;
};

extern "C" void Scaleform_ArrayData_PushBack_MDKillListEntry(Cls* self, MDKillListEntry* val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_MDKillListEntry(self, self, self->size + 1);
    MDKillListEntry* slot = reinterpret_cast<MDKillListEntry*>(
        reinterpret_cast<uint8_t*>(self->data) - 0x10 + (self->size << 4));
    if (slot != nullptr) {
        slot->unk00 = val->unk00;
        void* p = val->ptr08;
        if (p != nullptr) {
            Scaleform_GFx_Resource_AddRef(p);
        }
        slot->ptr08 = val->ptr08;
    }
}
}   // namespace ns_Scaleform_ArrayData_PushBack_MDKillListEntry

// @f4 0x142106a80  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_ASIntervalTimerIntf {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_ASIntervalTimerIntf(Object* object, Object* target, uint64_t count);
void Scaleform_RefCountImpl_AddRef(void* source);

void Scaleform_ArrayData_PushBack_ASIntervalTimerIntf(Object* object, void* const& val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_ASIntervalTimerIntf(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (val != NULL)
            Scaleform_RefCountImpl_AddRef(val);
        *last = val;
    }
}
}   // namespace ns_Scaleform_ArrayData_PushBack_ASIntervalTimerIntf

// @f4 0x142106ae0  Scaleform/kernel/sf_array.h:242
// Array of reference-counted pointers, push back: grows the array by one and copy-constructs the new last slot
// from the given pointer, taking a reference.

struct RefCountedObject
{
	void AddRef() { ++refCount; }

	uint64_t unk00;    // 00
	int32_t refCount;  // 08
};

struct RefPtr
{
	RefPtr(const RefPtr& a_rhs)
	{
		if (a_rhs.object)
			a_rhs.object->AddRef();
		object = a_rhs.object;
	}

	RefCountedObject* object;  // 00
};

struct RefPtrArray
{
	void Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_InteractiveObject(const void* a_heapAddr, uint64_t a_newSize);
	void Scaleform_ArrayData_PushBack_InteractiveObject(const RefPtr& a_value);

	RefPtr* data;  // 00
	uint64_t size;          // 08
};

void RefPtrArray::Scaleform_ArrayData_PushBack_InteractiveObject(const RefPtr& a_value)
{
	Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_InteractiveObject(this, size + 1);
	new (&data[size - 1]) RefPtr(a_value);
}

// @f4 0x142106b30  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_DisplayObject {
namespace Scaleform {

typedef uint64_t UPInt;

class MemoryHeap;

namespace GFx {
class DisplayObject;
}

// Elements constructed by copy and destroyed in reverse order.
template <class T>
struct ConstructorMov {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void DestructArray(T* p, UPInt count) {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p) {
            p->~T();
        }
    }
};

// Allocates array storage from an explicitly given heap under the stat id SID.
template <class T, int SID>
struct AllocatorDH : ConstructorMov<T> {};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize) {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1)) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val);

    MemoryHeap* pHeap;
};

// src: PC_PDB_2019 0x142106b30
template <class T, class Allocator, class SizePolicy>
void ArrayDataDH<T, Allocator, SizePolicy>::PushBack(const T& val) {
    BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
    Allocator::Construct(this->Data + this->Size - 1, val);
}

template void ArrayDataDH<GFx::DisplayObject*, AllocatorDH<GFx::DisplayObject*, 2>, ArrayDefaultPolicy>::PushBack(
    GFx::DisplayObject* const& val);

}  // namespace Scaleform
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_DisplayObject

// @f4 0x142106da0  Scaleform/gfx/GFx_PlayerImpl.cpp:5186
namespace ns_Scaleform_GFx_MovieImpl_ReadBinaryData {
struct File
{
    void** vtable;
};

struct Target
{
    void* unk00;
};

int Scaleform_ArrayData_Resize_AllocatorGH_POD(void* target, int64_t index);

bool Scaleform_GFx_MovieImpl_ReadBinaryData(Target* pdata, File* pfile, int* pfileLen)
{
    int initial = reinterpret_cast<int (*)(File*)>(pfile->vtable[6])(pfile);
    *pfileLen = initial;
    if (initial == 0)
        return false;

    Scaleform_ArrayData_Resize_AllocatorGH_POD(pdata, initial);

    int updated = *pfileLen;
    void* targetObject = pdata->unk00;
    int checked = reinterpret_cast<int (*)(File*, void*, int)>(pfile->vtable[10])(pfile, targetObject, updated);
    return checked == *pfileLen;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ReadBinaryData

// @f4 0x1421071d0  Scaleform/gfx/GFx_DisplayObject.h:774
namespace ns_Scaleform_GFx_CharacterHandle_Release {
extern "C" void Scaleform_GFx_CharacterHandle_dtor();
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct CharacterHandle {
    int32_t RefCount;
};

extern "C" void Scaleform_GFx_CharacterHandle_Release(CharacterHandle* self)
{
    if (--self->RefCount <= 0) {
        Scaleform_GFx_CharacterHandle_dtor();
        void** obj = reinterpret_cast<void**>(Scaleform_Memory_pGlobalHeap);
        void** vtable = reinterpret_cast<void**>(*obj);
        typedef void (*ReleaseFn)(void*, void*);
        ReleaseFn fn = reinterpret_cast<ReleaseFn>(vtable[0xC]);
        fn(obj, self);
    }
}
}   // namespace ns_Scaleform_GFx_CharacterHandle_Release

// @f4 0x142107210  Scaleform/gfx/GFx_PlayerImpl.cpp:310
namespace ns_Scaleform_GFx_Movie_Release {
struct ASMovieRootBase {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual __int64 s59();
};

void Scaleform_RefCountImpl_AddRef(__int64);
void Scaleform_RefCountImpl_Release(__int64);

void Scaleform_GFx_Movie_Release(__int64 self, __int64 a1)
{
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1010;
    __int64 v1019;
    __int64 v1020;
    __int64 v1034;
    unsigned int v1035;
    __int64 v1036;
    __int64 v1050;
    __int64 t1;
    __int64 t3;
    t1 = (__int64)((__int64)&*(int*)((char*)((__int64)(self)) + 8));
    t3 = (__int64)_InterlockedDecrement((long*)(t1));
    v1003 = (__int64)((__int64)(self));
    if (t3 == (__int64)0) {
        v1004 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 24));
        v1005 = (__int64)(*(__int64*)((char*)(v1004)));
        v1010 = (__int64)((ASMovieRootBase*)(v1004))->s59();
        v1019 = (__int64)(v1010);
        if (v1010 != (__int64)0) {
            v1020 = (__int64)(v1010);
            Scaleform_RefCountImpl_AddRef((__int64)(v1020));
        }
        v1034 = (__int64)(*(__int64*)((char*)(v1003)));
        v1035 = (unsigned int)((int)1);
        v1036 = (__int64)(v1003);
        ((void (*)(__int64, int))(*(__int64*)((char*)(v1034))))((__int64)(v1036), (int)((int)(v1035)));
        if (v1019 != (__int64)0) {
            v1050 = (__int64)(v1019);
            Scaleform_RefCountImpl_Release((__int64)(v1050));
        }
    }
    return;
}
}   // namespace ns_Scaleform_GFx_Movie_Release

// @f4 0x1421074b0  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_FontDesc {
struct Scaleform__GFx__Resource
{
};

struct FontDesc
{
    Scaleform__GFx__Resource* first;
    Scaleform__GFx__Resource* second;
};

struct Scaleform__ArrayDataBase_FontDesc
{
    FontDesc* data;
    size_t size;
};

struct Scaleform__ArrayBase_FontDesc
{
    Scaleform__ArrayDataBase_FontDesc Data;

    void RemoveAt(size_t index);
};

extern void Scaleform_ArrayDataBase_ResizeNoConstruct_FontDesc(Scaleform__ArrayDataBase_FontDesc* data, const void* heapAddress, size_t newSize);
extern void Scaleform_GFx_Resource_Release(Scaleform__GFx__Resource* resource);
extern "C" void memmove_2(void* destination, const void* source, size_t count);

// src: PC_PDB_2019 0x1421074b0
void Scaleform__ArrayBase_FontDesc::RemoveAt(size_t index)
{
    if (Data.size == 1)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct_FontDesc(&Data, this, 0);
        return;
    }

    FontDesc* elements = Data.data;
    size_t byteIndex = index << 4;
    Scaleform__GFx__Resource* resource = *(Scaleform__GFx__Resource**)((uint8_t*)elements + byteIndex + 8);
    if (resource)
        Scaleform_GFx_Resource_Release(resource);
    resource = *(Scaleform__GFx__Resource**)((uint8_t*)elements + byteIndex);
    if (resource)
        Scaleform_GFx_Resource_Release(resource);

    FontDesc* destination = (FontDesc*)((uint8_t*)Data.data + byteIndex);
    FontDesc* source = destination + 1;
    size_t count = Data.size - index - 1;
    memmove_2(destination, source, count * sizeof(FontDesc));
    --Data.size;
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_FontDesc

// @f4 0x142107550  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_IndirectTransPair {
void* memmove_2(void* destination, const void* source, unsigned __int64 size);   // CRT memmove

namespace Scaleform {

class RefCountNTSImpl
{
public:
    void Release() const throw();
    int RefCount;
};

namespace Render { namespace ContextImpl {
class Entry
{
public:
    void Release() { if (--RefCount == 0) destroyHelper(); }
protected:
    void destroyHelper() throw();
private:
    uint64_t pad;
    uint64_t RefCount;
};
}}

template<class T, int N> struct AllocatorLH {};
struct ArrayDefaultPolicy {};

namespace GFx { namespace MovieImpl {
struct IndirectTransPair
{
    Render::ContextImpl::Entry* pEntry;
    RefCountNTSImpl* pB;
    RefCountNTSImpl* pC;
    uint64_t pad;
    ~IndirectTransPair()
    {
        if (pC) pC->Release();
        if (pB) pB->Release();
        if (pEntry) pEntry->Release();
    }
};
}}

template<class T, class A, class P>
struct ArrayDataBase
{
public:
    void ResizeNoConstruct(const void* heap, uint64_t newSize) throw();
    T* Data;
    uint64_t Size;
    uint64_t Policy;
};

template<class T, class A, class P>
struct ArrayData : public ArrayDataBase<T, A, P> {};

template<class D>
struct ArrayBase
{
public:
    typedef GFx::MovieImpl::IndirectTransPair T;
    void RemoveAt(uint64_t index);
    D Data;
};

template<class D>
void ArrayBase<D>::RemoveAt(uint64_t index)
{
    if (Data.Size == 1)
    {
        Data.ResizeNoConstruct(this, 0);
    }
    else
    {
        Data.Data[index].~T();
        memmove_2(Data.Data + index, Data.Data + index + 1, (Data.Size - index - 1) * sizeof(T));
        --Data.Size;
    }
}

// src: PC_PDB_2019 0x142107550
template struct ArrayBase<ArrayData<GFx::MovieImpl::IndirectTransPair, AllocatorLH<GFx::MovieImpl::IndirectTransPair, 2>, ArrayDefaultPolicy> >;

}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_IndirectTransPair

// @f4 0x142107600  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_LevelInfo {
// RemoveAt for the MovieImpl LevelInfo array.

namespace Scaleform {

struct RefCountNTSImpl {
    void Release() const;
};

namespace GFx {
namespace MovieImpl {
struct LevelInfo {
    void* unk0;
    RefCountNTSImpl* ref;
};
}
}

struct ArrayDefaultPolicy {};

template <class T, int N>
struct AllocatorLH {};

template <class T, class A, class P>
struct ArrayDataBase {
    T* data;
    unsigned __int64 size;
    void ResizeNoConstruct(const void*, unsigned __int64);
};

}

extern "C" void* memmove(void*, const void*, unsigned __int64);

typedef Scaleform::ArrayDataBase<
    Scaleform::GFx::MovieImpl::LevelInfo,
    Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::LevelInfo, 327>,
    Scaleform::ArrayDefaultPolicy> LevelInfoArray;

void Scaleform_ArrayBase_RemoveAt_LevelInfo(LevelInfoArray* self, unsigned __int64 index)
{
    if (self->size == 1)
    {
        self->ResizeNoConstruct(self, 0);
    }
    else
    {
        Scaleform::GFx::MovieImpl::LevelInfo* element = self->data + index;
        if (element->ref)
            element->ref->Release();

        Scaleform::GFx::MovieImpl::LevelInfo* dst = self->data + index;
        memmove(dst, dst + 1,
                (self->size - index - 1) * sizeof(Scaleform::GFx::MovieImpl::LevelInfo));
        --self->size;
    }
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_LevelInfo

// @f4 0x142107680  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_MDKillListEntry {
// permuter: matched under flags: /O2 /GS /MD /GR
extern "C" void* memmove(void* destination, const void* source, unsigned long long count);

namespace Scaleform {
namespace GFx {

struct Resource {
    void Release();
};

namespace MovieImpl {

struct MDKillListEntry {
    void* field0;
    Resource* resource;
};

} // namespace MovieImpl
} // namespace GFx

struct ArrayDefaultPolicy {};

template <class T, int N>
struct AllocatorGH {};

template <class T, class A, class P>
struct ArrayDataBase {
    typedef T value_type;

    T* data;
    unsigned __int64 size;

    void ResizeNoConstruct(const void* p, unsigned __int64 n);
};

} // namespace Scaleform

typedef Scaleform::ArrayDataBase<
    Scaleform::GFx::MovieImpl::MDKillListEntry,
    Scaleform::AllocatorGH<Scaleform::GFx::MovieImpl::MDKillListEntry, 327u>,
    Scaleform::ArrayDefaultPolicy> ArrayData;

void Scaleform_ArrayBase_RemoveAt_MDKillListEntry(ArrayData* self, unsigned __int64 index)
{
    if (self->size == 1)
    {
        self->ResizeNoConstruct(self, 0);
        return;
    }

    auto* entry = &self->data[index];
    if (entry->resource)
        entry->resource->Release();

    memmove(&self->data[index], &self->data[index + 1],
            (self->size - index - 1) * sizeof(ArrayData::value_type));
    --self->size;
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_MDKillListEntry

// @f4 0x142107700  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_ASIntervalTimerIntf {
extern "C" void* memmove(void* dst, const void* src, size_t count);

struct DummyArray {
    void* data;
    uint64_t size;
};

void Scaleform_RefCountImpl_Release(void* object);
void Scaleform_ArrayDataBase_ResizeNoConstruct_ASIntervalTimerIntf(void* self, const void* oldData, uint64_t newSize);

void Scaleform_ArrayBase_RemoveAt_ASIntervalTimerIntf(DummyArray* a, uint64_t index)
{
    if (a->size == 1)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct_ASIntervalTimerIntf(a, a, 0);
        return;
    }
    void* element = ((void**)a->data)[index];
    if (element)
        Scaleform_RefCountImpl_Release(element);
    memmove(&((void**)a->data)[index], &((void**)a->data)[index + 1],
            (a->size - index - 1) * sizeof(void*));
    --a->size;
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_ASIntervalTimerIntf

// @f4 0x142107770  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_InteractiveObject_327 {
struct Element;
void Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_InteractiveObject_327(void* array, void* arrayAgain, uint64_t flag);
void* memmove_2(void* destination, const void* source, size_t size);   // CRT memmove
void Scaleform_RefCountNTSImpl_Release(Element* element);

struct PointerArray
{
    Element** data;   // 0x00
    uint64_t size;              // 0x08

    void Scaleform_ArrayBase_RemoveAt_InteractiveObject_327(uint64_t index);
};

void PointerArray::Scaleform_ArrayBase_RemoveAt_InteractiveObject_327(uint64_t index)
{
    if (size == 1)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_InteractiveObject_327(this, this, 0);
        return;
    }
    if (data[index])
        Scaleform_RefCountNTSImpl_Release(data[index]);
    memmove_2(&data[index], &data[index + 1], (size - index) * sizeof(void*) - sizeof(void*));
    --size;
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_InteractiveObject_327

// @f4 0x142107910  Scaleform/gfx/GFx_PlayerImpl.cpp:4816
void Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_InteractiveObject_327(__int64, __int64, int);
void Scaleform_RefCountNTSImpl_Release(__int64);
void Scaleform_Render_TreeContainer_Remove(__int64, __int64, int);
void Scaleform_GFx_DisplayObjectBase_RemoveIndirectTransform(__int64);
void memmove_2(__int64, __int64, __int64);

void Scaleform_GFx_MovieImpl_RemoveTopmostLevelCharacter(__int64 obj, __int64 value)
{
    __int64 value2;
    __int64 index;
    __int64 ptr;
    __int64 cursor;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    value2 = *(__int64*)(obj + 0x2908);
    index = 0;
    if (value2 != 0) {
        ptr = obj + 10496;
        cursor = *(__int64*)ptr;
        again:
        if (*(__int64*)cursor != value) {
            ++index;
            cursor += 8;
            if ((unsigned __int64)index < (unsigned __int64)value2) goto again;
            return;
        }
        Scaleform_Render_TreeContainer_Remove(*(__int64*)(obj + 0x98), index, 1);
        Scaleform_GFx_DisplayObjectBase_RemoveIndirectTransform(value);
        if (*(__int64*)(ptr + 8) == 1) {
            Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_InteractiveObject_327(ptr, ptr, 0);
            return;
        }
        value3 = *(__int64*)((char*)*(__int64*)ptr + index * 8);
        if (value3 != 0) {
            Scaleform_RefCountNTSImpl_Release(value3);
        }
        value4 = *(__int64*)ptr;
        value5 = *(__int64*)(ptr + 8);
        value6 = value4 + (index << 3);
        memmove_2(value6, value6 + 8, ((value5 - index) << 3) + -8);
        *(__int64*)(ptr + 8) -= (__int64)1;
    }
}

// @f4 0x1421079f0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_DisplayObject_AllocatorDH {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
class DisplayObject;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421079f0
template <>
void ArrayDataBase<Scaleform::GFx::DisplayObject*, AllocatorDH<Scaleform::GFx::DisplayObject*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<Scaleform::GFx::DisplayObject*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::DisplayObject**)Allocator::Realloc(Data, sizeof(Scaleform::GFx::DisplayObject*) * newCapacity);
        } else {
            Data = (Scaleform::GFx::DisplayObject**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::DisplayObject*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_DisplayObject_AllocatorDH

// @f4 0x142107aa0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_FontDesc {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class MovieDef;

class FontResource;

class MovieImpl
{
public:
    struct FontDesc
    {
        Scaleform::Ptr<Scaleform::GFx::MovieDef> pMovieDef;
        Scaleform::Ptr<Scaleform::GFx::FontResource> pFont;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142107aa0
template <>
void ArrayDataBase<Scaleform::GFx::MovieImpl::FontDesc, AllocatorLH<Scaleform::GFx::MovieImpl::FontDesc, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::MovieImpl::FontDesc, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::MovieImpl::FontDesc*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::MovieImpl::FontDesc) * newCapacity);
        } else {
            Data = (Scaleform::GFx::MovieImpl::FontDesc*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::MovieImpl::FontDesc) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_FontDesc

// @f4 0x142107b40  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_IndirectTransPair {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace Render {
class TreeNode;
}
}

namespace Scaleform {
namespace GFx {
class DisplayObjectBase;

class DisplayObjContainer;
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
namespace GFx {
class MovieImpl
{
public:
    struct IndirectTransPair
    {
        Scaleform::Ptr<Scaleform::Render::TreeNode> TransformParent;
        Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase> Obj;
        Scaleform::Ptr<Scaleform::GFx::DisplayObjContainer> OriginalParent;
        int OrigParentDepth;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142107b40
template <>
void ArrayDataBase<Scaleform::GFx::MovieImpl::IndirectTransPair, AllocatorLH<Scaleform::GFx::MovieImpl::IndirectTransPair, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::MovieImpl::IndirectTransPair, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::MovieImpl::IndirectTransPair*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::MovieImpl::IndirectTransPair) * newCapacity);
        } else {
            Data = (Scaleform::GFx::MovieImpl::IndirectTransPair*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::MovieImpl::IndirectTransPair) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_IndirectTransPair

// @f4 0x142107be0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_MDKillListEntry {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class MovieDefImpl;

class MovieImpl
{
public:
    struct MDKillListEntry
    {
        unsigned __int64 KillFrameId;
        Scaleform::Ptr<Scaleform::GFx::MovieDefImpl> pMovieDef;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142107be0
template <>
void ArrayDataBase<Scaleform::GFx::MovieImpl::MDKillListEntry, AllocatorGH<Scaleform::GFx::MovieImpl::MDKillListEntry, 327>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::GFx::MovieImpl::MDKillListEntry, 327> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::MovieImpl::MDKillListEntry*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::MovieImpl::MDKillListEntry) * newCapacity);
        } else {
            Data = (Scaleform::GFx::MovieImpl::MDKillListEntry*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::MovieImpl::MDKillListEntry) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_MDKillListEntry

// @f4 0x142107c80  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_ASIntervalTimerIntf {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
class ASIntervalTimerIntf;
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x142107c80
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, 327>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, 327> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_ASIntervalTimerIntf

// @f4 0x142107d20  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Ptr_InteractiveObject {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class InteractiveObject;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142107d20
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, AllocatorGH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::InteractiveObject>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::InteractiveObject>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::InteractiveObject>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::InteractiveObject>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Ptr_InteractiveObject

// @f4 0x142107dc0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Ptr_InteractiveObject_AllocatorLH_327 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
class InteractiveObject;
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x142107dc0
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, AllocatorLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::InteractiveObject>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::InteractiveObject>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::InteractiveObject>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::InteractiveObject>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Ptr_InteractiveObject_AllocatorLH_327

// @f4 0x142107e60  Scaleform/gfx/GFx_PlayerImpl.h:299
namespace ns_Scaleform_GFx_FocusGroupDescr_ResetFocus {
struct MemoryManagerVtbl;

struct MemoryManager
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager* self, void* block);
};

struct WeakPtrProxy
{
    int32_t RefCount;
};

struct FocusGroupDescr
{
    uint64_t FocusRectNode;
    uint64_t TabableArray_Data_Data;
    uint64_t TabableArray_Data_Size;
    uint64_t TabableArray_Data_Policy;
    uint64_t TabableArray_Data_pHeap;
    WeakPtrProxy* LastFocused;
    void ResetFocus();
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void FocusGroupDescr::ResetFocus()
{
    WeakPtrProxy* block = LastFocused;
    if (block != 0 && --block->RefCount == 0)
    {
        Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, block);
        LastFocused = 0;
    }
    else
    {
        LastFocused = 0;
    }
}
}   // namespace ns_Scaleform_GFx_FocusGroupDescr_ResetFocus

// @f4 0x142107eb0  Scaleform/gfx/GFx_PlayerImpl.cpp:4698
namespace ns_Scaleform_GFx_MovieImpl_ResetFocusForChar {
namespace Scaleform { struct AtomicInt { volatile int Value; void operator++(int) { Value++; } }; struct RefCountImplCore { void* vtbl; AtomicInt RefCount; }; }
struct MemoryHeap {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12(__int64);
};
struct MovieImpl {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual unsigned int s46(__int64, __int64);
};
struct vc2 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12(__int64);
};
struct vc3 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12(__int64);
};

extern unsigned char Scaleform_Memory_pGlobalHeap[];
bool Scaleform_GFx_MovieImpl_IsShutdowning(__int64);
__declspec(noalias) void Scaleform_GFx_MovieImpl_SetFocusTo(__int64, int, int, int);
void Scaleform_RefCountNTSImpl_Release(__int64);

void Scaleform_GFx_MovieImpl_ResetFocusForChar(__int64 self, __int64 ch)
{
    unsigned int v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    unsigned int v1020;
    unsigned int v1021;
    __int64 v1022;
    __int64 v1036;
    ;
    unsigned char v1008; unsigned int v1008s;
    __int64 v1051;
    __int64 v1065;
    __int64 v1066;
    __int64 v1067;
    unsigned int v1068;
    unsigned int v1069;
    __int64 v1070;
    __int64 v1084;
    unsigned char shutdowning;
    unsigned int v1098;
    __int64 v1099;
    struct { unsigned int rz_v; } v1100;
    __int64 v1101;
    unsigned int v1102;
    unsigned int v1103;
    struct { unsigned int rz_v; } v1104;
    unsigned int v1105;
    struct { unsigned int rz_v; } v1106;
    unsigned int v1107;
    struct { unsigned int rz_v; } v1108;
    __int64 v1109;
    __int64 v1110;
    __int64 v1115;
    unsigned int v1124;
    unsigned int v1125;
    unsigned int v1126;
    unsigned int v1127;
    __int64 v1128;
    __int64 v1142;
    __int64 v1143;
    __int64 v1157;
    __int64 v1158;
    __int64 v1159;
    __int64 v1173;
    __int64 t2;
    v1010 = (unsigned int)((unsigned int)0);
    v1011 = (__int64)((__int64)(ch));
    v1012 = (__int64)((__int64)(self));
    if ((unsigned int)*(int*)((char*)((__int64)(self)) + 12112) > (unsigned int)(v1010)) {
        do {
            v1013 = (__int64)(v1010) * 3;
            v1014 = (__int64)(v1012 + (__int64)10616);
            t2 = (__int64)(v1010 << (int)1);
            v1015 = (unsigned int)((unsigned int)0);
            v1016 = (__int64)(v1013 << (unsigned char)5);
            v1017 = (__int64)(v1014 + v1016);
            v1018 = (__int64)(*(__int64*)((char*)(v1017)));
            if (v1018 != (__int64)0) {
                v1019 = (__int64)(*(__int64*)((char*)(v1018) + 8));
                if (v1019 != (__int64)0) {
                    v1015 = (__int64)(((__int64)(*(__int64*)((char*)(v1018) + 8))));
                    v1020 = (unsigned int)(*(int*)((char*)(v1019) + 8));
                    if (v1020 == (unsigned int)0) {
                        v1015 = (unsigned int)((unsigned int)0);
                        goto LocalL;
                    }
                    v1021 = (unsigned int)(v1020 + (unsigned int)1);
                    v1022 = (__int64)(v1015);
                    *(int*)((char*)(v1015) + 8) = (int)(v1021);
                    ((Scaleform::RefCountImplCore*)(v1015))->RefCount++;
                    Scaleform_RefCountNTSImpl_Release((__int64)(v1022));
                    goto LocalL;
                }
                *(int*)((char*)(v1018)) -= (int)1;
                if ((int)*(int*)((char*)(v1018)) == (int)0) {
                    v1036 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
                    ;
                    ((MemoryHeap*)(v1036))->s12((__int64)(v1018));
                }
                *(__int64*)((char*)(v1017)) = (__int64)(v1015);
            }
            LocalL:;
            v1008 = (unsigned char)(v1015 == v1011);
            if (v1015 != (__int64)0) {
                v1051 = (__int64)(v1015);
                Scaleform_RefCountNTSImpl_Release((__int64)(v1051));
            }
            if ((unsigned char)(v1008) != (unsigned char)0) {
                v1065 = (__int64)(*(__int64*)((char*)(v1017)));
                v1066 = (unsigned int)((unsigned int)0);
                if (v1065 != (__int64)0) {
                    v1067 = (__int64)(*(__int64*)((char*)(v1065) + 8));
                    if (v1067 != (__int64)0) {
                        v1066 = (__int64)(((__int64)(*(__int64*)((char*)(v1065) + 8))));
                        v1068 = (unsigned int)(*(int*)((char*)(v1067) + 8));
                        if (v1068 == (unsigned int)0) {
                            v1066 = (unsigned int)((unsigned int)0);
                            goto LCopy;
                        }
                        v1069 = (unsigned int)(v1068 + (unsigned int)1);
                        v1070 = (__int64)(v1066);
                        *(int*)((char*)(v1066) + 8) = (int)(v1069);
                        ((Scaleform::RefCountImplCore*)(v1066))->RefCount++;
                        Scaleform_RefCountNTSImpl_Release((__int64)(v1070));
                        v1084 = (__int64)(v1012);
                        shutdowning = (unsigned char)Scaleform_GFx_MovieImpl_IsShutdowning((__int64)(v1084));
                        if (shutdowning != (unsigned char)0) goto LCopy;
                        v1098 = (unsigned int)((unsigned int)0);
                        v1099 = (__int64)(v1012 + (__int64)12117);
                        v1100.rz_v = (unsigned int)(v1098 + (unsigned int)1);
                        v1101 = (unsigned int)(v1098 + (unsigned int)4);
                        do {
                            v1102 = (unsigned int)(*(unsigned char*)((char*)(v1099) - 1));
                            if (v1102 == (unsigned int)(v1010)) {
                                v1098 = (unsigned int)(v1098 | v1100.rz_v);
                            }
                            v1103 = (unsigned int)(*(unsigned char*)((char*)(v1099)));
                            v1104.rz_v = (unsigned int)(v1100.rz_v + v1100.rz_v);
                            if (v1103 == (unsigned int)(v1010)) {
                                v1098 = (unsigned int)(v1098 | v1104.rz_v);
                            }
                            v1105 = (unsigned int)(*(unsigned char*)((char*)(v1099) + 1));
                            v1106.rz_v = (unsigned int)(v1104.rz_v + v1104.rz_v);
                            if (v1105 == (unsigned int)(v1010)) {
                                v1098 = (unsigned int)(v1098 | v1106.rz_v);
                            }
                            v1107 = (unsigned int)(*(unsigned char*)((char*)(v1099) + 2));
                            v1108.rz_v = (unsigned int)(v1106.rz_v + v1106.rz_v);
                            if (v1107 == (unsigned int)(v1010)) {
                                v1098 = (unsigned int)(v1098 | v1108.rz_v);
                            }
                            v1100.rz_v = (unsigned int)(v1108.rz_v + v1108.rz_v);
                            v1099 = (__int64)(v1099 + (__int64)4);
                            v1101 = (__int64)(v1101 - (__int64)1);
                        } while (v1101 != (__int64)0);
                        v1109 = (__int64)(*(__int64*)((char*)(v1012)));
                        v1110 = (__int64)(v1012);
                        v1115 = (__int64)((MovieImpl*)(v1110))->s46((__int64)(v1099), (__int64)(v1101));
                        v1124 = (unsigned int)((unsigned int)(v1115));
                        v1008s = (unsigned int)((unsigned int)0);
                        if (v1098 == (unsigned int)0) goto LCopy;
                        do {
                            if (v1008s >= v1124) goto LCopy;
                            v1125 = (unsigned int)((int)2);
                            v1126 = (unsigned int)(v1008s);
                            v1127 = (unsigned int)((unsigned int)0);
                            v1128 = (__int64)(v1012);
                            Scaleform_GFx_MovieImpl_SetFocusTo((__int64)(v1128), (int)((int)(v1127)), (int)((int)(v1126)), (int)((int)(v1125)));
                            v1008s = (unsigned int)(v1008s + (unsigned int)1);
                            v1098 = (unsigned int)(v1098 >> (int)1);
                        } while (v1098 != (unsigned int)0);
                        goto LCopy;
                    }
                    *(int*)((char*)(v1065)) -= (int)1;
                    if ((int)*(int*)((char*)(v1065)) == (int)0) {
                        v1142 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
                        v1143 = (__int64)(*(__int64*)((char*)(v1142)));
                        ((vc2*)(v1142))->s12((__int64)(v1065));
                    }
                    *(__int64*)((char*)(v1017)) = (__int64)(v1066);
                }
                LCopy:;
                v1157 = (__int64)(*(__int64*)((char*)(v1017)));
                if (v1157 != (__int64)0) {
                    *(int*)((char*)(v1157)) -= (int)1;
                    if ((int)*(int*)((char*)(v1157)) == (int)0) {
                        v1158 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
                        v1159 = (__int64)(*(__int64*)((char*)(v1158)));
                        ((vc3*)(v1158))->s12((__int64)(v1157));
                    }
                }
                *(__int64*)((char*)(v1017)) = (__int64)((__int64)0);
                if (v1066 != (__int64)0) {
                    v1173 = (__int64)(v1066);
                    Scaleform_RefCountNTSImpl_Release((__int64)(v1173));
                }
            }
            v1010++;
        } while ((unsigned int)(v1010) < (unsigned int)*(int*)((char*)(v1012) + 12112));
    }
    return;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ResetFocusForChar

// @f4 0x1421080c0  Scaleform/gfx/GFx_PlayerImpl.cpp:3834
namespace ns_Scaleform_GFx_MovieImpl_ResetFocusStates {
struct MemoryManager;

struct ManagerVtbl;

struct Manager
{
    ManagerVtbl* vtbl;
};

struct ManagerVtbl
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(Manager* self, void* block);
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

// A counted block released through the manager.
struct Block
{
    int refCount;
};

struct Slot
{
    uint8_t unk00[0x18];
    uint64_t unk18;
    uint64_t unk20;
    Block* block;   // 28
    uint32_t unk30;
    uint8_t unk34[0x15];
    uint8_t active;           // 49
    uint8_t unk4a[0x16];
};

struct MovieImpl
{
    uint8_t unk00[0x2958];
    Slot slots[15];  // 2958
    uint8_t unk2ef8[0x58];
    uint32_t slotCount;        // 2f50
    void ResetFocusStates();
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_AllocatorDH_327(void* slot, uint64_t value, int flag);
void Scaleform_GFx_CharacterHandle_dtor(void* block);

static inline void Release(Block** reference)
{
    Block* block = *reference;
    if (block != 0)
    {
        if (--block->refCount <= 0)
        {
            Scaleform_GFx_CharacterHandle_dtor(block);
            Manager* manager = (Manager*)Scaleform_Memory_pGlobalHeap;
            manager->vtbl->unk60(manager, block);
        }
    }
    *reference = 0;
}

// Drops every slot's block and clears its state.
void MovieImpl::ResetFocusStates()
{
    for (uint32_t i = 0; i < slotCount; ++i)
    {
        Release(&slots[i].block);
        if (slots[i].active & 1)
        {
            Slot* slot = &slots[i];
            Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_AllocatorDH_327(slot, slot->unk18, 0);
            slots[i].active = 0;
        }
        slots[i].unk30 = 0;
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ResetFocusStates

// @f4 0x142108190  Scaleform/gfx/GFx_PlayerImpl.cpp:4539
namespace ns_Scaleform_GFx_MovieImpl_ResetInputFocus {
void Scaleform_GFx_MovieImpl_SetFocusTo(void*, int, int, int);

void Scaleform_GFx_MovieImpl_ResetInputFocus(void* apArg1, unsigned int controllerIdx)
{
    Scaleform_GFx_MovieImpl_SetFocusTo(apArg1, 0, controllerIdx, Scaleform::GFx::GFx_FocusMovedByAS);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ResetInputFocus

// @f4 0x1421081a0  Scaleform/gfx/GFx_PlayerImpl.cpp:3650
namespace ns_Scaleform_GFx_MovieImpl_ResetKeyboardState {
namespace Scaleform
{
    namespace GFx
    {
        class KeyboardState
        {
        public:
            void ResetState();
        };

        class MovieImpl
        {
        public:
            char m_pad[0x2230];
            KeyboardState m_keyboardState;

            void ResetKeyboardState();
        };

        // src: reasoned name (sits between MovieImpl::ResetFocusStates at 0x1421080c0 and FocusGroupDescr::ResetTabableArray at 0x1421081d0; tail-calls KeyboardState::ResetState on the member at +0x2230)
        void MovieImpl::ResetKeyboardState()
        {
            m_keyboardState.ResetState();
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ResetKeyboardState

// @f4 0x1421081b0  Scaleform/gfx/GFx_PlayerImpl.cpp:3642
namespace ns_Scaleform_GFx_MovieImpl_ResetMouseState {
struct MovieImpl;

struct MovieImpl
{
    uint8_t pad0[0x21d0];
    unsigned char m21d0; // +0x21d0
    void ResetMouseState();
};

void Scaleform_GFx_MouseState_ResetState(void*);

void MovieImpl::ResetMouseState()
{
    Scaleform_GFx_MouseState_ResetState(&m21d0);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ResetMouseState

// @f4 0x1421081c0  Scaleform/gfx/GFx_Input.h:448
namespace ns_Scaleform_GFx_MouseState_ResetPrevButtonsState {
struct MouseState
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    void ResetPrevButtonsState();
};
void MouseState::ResetPrevButtonsState()
{
    unk34 = unk30;
}
}   // namespace ns_Scaleform_GFx_MouseState_ResetPrevButtonsState

// @f4 0x1421081d0  Scaleform/gfx/GFx_PlayerImpl.h:302
namespace ns_Scaleform_GFx_FocusGroupDescr_ResetTabableArray {
// Scaleform::GFx::FocusGroupDescr::ResetTabableArray
// src: PC_PDB_2019 0x1421081d0

extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_AllocatorDH_327(void* array, void* allocator, unsigned int newSize);

struct ArrayStub
{
    void* data;
    void* size;
    void* capacity;
    void* allocator;
};

struct FocusGroupDescr
{
    void* FocusRectNode;
    void* TabableArray_Data_Data;
    void* TabableArray_Data_Size;
    void* TabableArray_Data_Policy;
    void* TabableArray_Data_pHeap;
    void* LastFocused;
    void* ModalClip;
    void* unk38;
    void* unk40;
    void* unk48;
    unsigned char FocusRectShown;
    unsigned char TabableArrayStatus;
    void ResetTabableArray();
};

void FocusGroupDescr::ResetTabableArray()
{
    if (TabableArrayStatus & 1)
    {
        ArrayStub* arr = (ArrayStub*)&TabableArray_Data_Data;
        Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_AllocatorDH_327(arr, arr->allocator, 0);
        TabableArrayStatus = 0;
    }
}
}   // namespace ns_Scaleform_GFx_FocusGroupDescr_ResetTabableArray

// @f4 0x142108200  Scaleform/gfx/GFx_PlayerImpl.cpp:3826
namespace ns_Scaleform_GFx_MovieImpl_ResetTabableArrays {
// Scaleform::GFx::MovieImpl::ResetTabableArrays  // src: PDB 1.10.155

extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_AllocatorDH_327(void* arData, void* pHeap, unsigned __int64 newSize);

// Scaleform array data block: data pointer, size, capacity and the heap it was
// allocated from.
struct ArrayDataBase
{
	void* pData;
	unsigned __int64 Size;
	unsigned __int64 Capacity;
	void* pHeap;

	void ResizeNoConstruct(unsigned __int64 newSize)
	{
		Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_AllocatorDH_327(this, pHeap, newSize);
	}
};

// One focus group's tabable-object array and the flag that says the array is
// stale and has to be rebuilt.
struct FocusGroupDescr
{
	ArrayDataBase TabableArrayData;
	char pad[0x29];
	unsigned char TabableArrayStatus;
	char pad2[0x16];
};

struct MovieImpl
{
	char pad[0x2958];
	FocusGroupDescr FocusGroups[15];
	char pad2[0x58];
	unsigned int FocusGroupsCnt;
    void ResetTabableArrays();
};

void MovieImpl::ResetTabableArrays()
{
	for (unsigned int i = 0; i < FocusGroupsCnt; ++i)
	{
		if ((FocusGroups[i].TabableArrayStatus & 1) != 0)
		{
			FocusGroups[i].TabableArrayData.ResizeNoConstruct(0);
			FocusGroups[i].TabableArrayStatus = 0;
		}
	}
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ResetTabableArrays

// @f4 0x142108270  Scaleform/gfx/GFx_PlayerImpl.cpp:1184
namespace ns_Scaleform_GFx_MovieImpl_ResetViewportMatrix {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142108270
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<class T>
class AtomicValueBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline T Width() const     { return x2-x1; }
    inline T Height() const    { return y2-y1; }
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
    inline void        SetMatrix(const Matrix2x4 &m);
    inline void        SetMatrix(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
    inline Matrix2x4&  AppendScaling (T sx, T sy);
    inline static Matrix2x4        Translation(T dx, T dy);
    inline const Matrix2x4&            operator =  (const Matrix2x4 &m)
	{
		SetMatrix(m);
		return *this;
	}
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7)
{
    SetMatrix(v0,v1,v2,v3,v4,v5,v6,v7);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty)
{
    M[0][0] = v0_Sx;
    M[0][1] = v1_ShX;
    M[0][2] = v2_0;
    M[0][3] = v3_Tx;
    M[1][0] = v4_Shy;
    M[1][1] = v5_Sy;
    M[1][2] = v6_0;
    M[1][3] = v7_Ty;
}
template<typename T>
inline Matrix2x4<T>       Matrix2x4<T>::Translation(T dx, T dy)
{
    return Matrix2x4<T>(1.0, 0.0, 0.0, dx,
                        0.0, 1.0, 0.0, dy);
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::AppendScaling (T sx, T sy)
{
    M[0][0] *= sx;
    M[0][1] *= sx;
    M[0][2] *= sx;
    M[0][3] *= sx;
    M[1][0] *= sy;
    M[1][1] *= sy;
    M[1][2] *= sy;
    M[1][3] *= sy;
    return *this;
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform {
class AmpStats;
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
using Render::Matrix2F;
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
    template<class C> struct NonlocalCloneArg;
}
    using ContextImpl::Context;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class RTHandle
{
};
template<class C>
class DisplayHandle : public RTHandle
{
};
class Entry
{
};
class EntryData
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft,  ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase;
class Viewport : public Render::Viewport
{
public:
    float Scale;
    float AspectRatio;
};
class Value : public ListNode<Value>
{
    friend class MovieImpl;
protected:
    class ObjectInterface : public NewOverrideBase<StatMV_Other_Mem>
    {
    };
};
typedef Render::DisplayHandle<Render::TreeRoot> MovieDisplayHandle;
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
    enum AlignType
    {
        Align_Center,
        Align_TopCenter,
        Align_BottomCenter,
        Align_CenterLeft,
        Align_CenterRight,
        Align_TopLeft,
        Align_TopRight,
        Align_BottomLeft,
        Align_BottomRight
    };
};
}}
namespace Scaleform {
namespace GFx {
class LoadQueueEntry;
class MovieDefRootNode;
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
};
class DisplayObject : public DisplayObjectBase
{
};
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
};
}}
namespace Scaleform { namespace GFx {
class MouseState
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie
{
public:
    typedef Matrix2F Matrix;
    struct LevelInfo
    {
    };
    LoadQueueEntry*     pLoadQueueHead;
    UInt32              LastLoadQueueEntryCnt;
    Ptr<AmpStats> AdvanceStats;
    void                ResetViewportMatrix();
public:
    Value::ObjectInterface*     pObjectInterface;
    MemoryHeap*                 pHeap;
    Ptr<MovieDefImpl>           pMainMovieDef;
    InteractiveObject*          pMainMovie;
    ArrayLH<LevelInfo, StatMV_Other_Mem>  MovieLevels;
    List<MovieDefRootNode>      RootMovieDefNodes;
    Ptr<StateBagImpl>           pStateBag;
    Ptr<Render::TreeRoot>       pRenderRoot;
    MovieDisplayHandle          hDisplayRoot;
    Ptr<Render::TreeContainer>  pTopMostRoot;
    GFx::Viewport               mViewport;
    float                       PixelScale;
    float                       ViewScaleX, ViewScaleY;
    AlignType                   ViewAlignment;
    RectF                       VisibleFrameRect;
    RectF                       SafeRect;
    Matrix                      ViewportMatrix;
};
}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx {
void MovieImpl::ResetViewportMatrix()
{
    ViewportMatrix = Render::Matrix2F::Translation(-VisibleFrameRect.x1, -VisibleFrameRect.y1);
    ViewportMatrix.AppendScaling(mViewport.Width / VisibleFrameRect.Width(),
                                 mViewport.Height / VisibleFrameRect.Height());
}
}}
}   // namespace ns_Scaleform_GFx_MovieImpl_ResetViewportMatrix

// @f4 0x142108360  Scaleform/kernel/sf_array.h:458
namespace ns_Scaleform_ArrayBase_Resize_DisplayObject {
void Scaleform_ArrayDataDH_Resize_DisplayObject();

void Scaleform_ArrayBase_Resize_DisplayObject(void)
{
    Scaleform_ArrayDataDH_Resize_DisplayObject();
    return;
}
}   // namespace ns_Scaleform_ArrayBase_Resize_DisplayObject

// @f4 0x142108370  Scaleform/kernel/sf_array.h:458
namespace ns_Scaleform_ArrayBase_Resize_InteractiveObject_327 {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_AllocatorDH_327(void* self, void* a, void* b);

struct Cls {
    void* data;
    uint64_t count;
    uint64_t unk10;
    void* unk18;
};

extern "C" void Scaleform_ArrayBase_Resize_InteractiveObject(Cls* self, uint64_t newSize)
{
    uint64_t oldCount = self->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_AllocatorDH_327(self, self->unk18, reinterpret_cast<void*>(newSize));
    if (newSize > oldCount) {
        uint64_t* p = reinterpret_cast<uint64_t*>(self->data) + oldCount;
        uint64_t n = newSize - oldCount;
        if (n != 0) {
            do {
                if (p != nullptr) {
                    *p = 0;
                }
                ++p;
                --n;
            } while (n != 0);
        }
    }
}
}   // namespace ns_Scaleform_ArrayBase_Resize_InteractiveObject_327

// @f4 0x1421083d0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_FontDesc {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_FontDesc(void* self, void* param_rdx, void* param_r8);

struct Scaleform_ArrayData_Resize_FontDesc_Struct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" void Scaleform_ArrayData_Resize_FontDesc(Scaleform_ArrayData_Resize_FontDesc_Struct* self, uint64_t newSize)
{
    uint64_t oldSize = self->unk08;
    Scaleform_ArrayDataBase_ResizeNoConstruct_FontDesc(self, self, (void*)newSize);
    if (newSize > oldSize)
    {
        uint64_t* p = (uint64_t*)(self->unk00 + (oldSize << 4));
        uint64_t n = newSize - oldSize;
        if (n != 0)
        {
            do
            {
                if (p != nullptr)
                {
                    p[0] = 0;
                    p[1] = 0;
                }
                p += 2;
            } while (--n);
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_FontDesc

// @f4 0x142108440  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_IndirectTransPair {
struct IndirectTransPair
{
    void* a;
    void* b;
    void* c;
    uint32_t d;
    uint32_t pad;
    IndirectTransPair() throw() : a(0), b(0), c(0), d(0xffffffff) {}
};

inline void* operator new(size_t, void* p) throw() { return p; }
inline void operator delete(void*, void*) throw() {}

struct Vec;
void Scaleform_ArrayDataBase_ResizeNoConstruct_IndirectTransPair(Vec* self, Vec* self2, uint64_t n) throw();

struct Vec
{
    IndirectTransPair* data;
    uint64_t size;

    void Scaleform_ArrayData_Resize_IndirectTransPair(uint64_t n) throw();
};

void Vec::Scaleform_ArrayData_Resize_IndirectTransPair(uint64_t newSize) throw()
{
    uint64_t oldSize = size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_IndirectTransPair(this, this, newSize);
    if (newSize > oldSize) {
        IndirectTransPair* p = data + oldSize;
        for (uint64_t count = newSize - oldSize; count != 0; --count) {
            new (p) IndirectTransPair();
            ++p;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_IndirectTransPair

// @f4 0x1421084b0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_MDKillListEntry {
struct MDKillListEntry
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

struct Object
{
    MDKillListEntry* elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_MDKillListEntry(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_MDKillListEntry(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_MDKillListEntry(object, object, newSize);
    if (newSize > oldCount)
    {
        MDKillListEntry* element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                element->unknown008 = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_MDKillListEntry

// @f4 0x142108520  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_ASIntervalTimerIntf {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_ASIntervalTimerIntf(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_ASIntervalTimerIntf(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_ASIntervalTimerIntf(object, object, newSize);
    if (newSize > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_ASIntervalTimerIntf

// @f4 0x142108580  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_InteractiveObject_327 {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_InteractiveObject_327(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_InteractiveObject_327(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_InteractiveObject_327(object, object, newSize);
    if (newSize > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_InteractiveObject_327

// @f4 0x1421085e0  Scaleform/kernel/sf_array.h:298
namespace ns_Scaleform_ArrayDataDH_Resize_DisplayObject {
uint64_t Scaleform_ArrayDataBase_Reserve_DisplayObject(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayDataDH_Resize_DisplayObject(uint64_t self, uint64_t newSize)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(newSize >= value2)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        if (!(newSize >= (value3 >> 1))) {
            const uint64_t callResult1 = Scaleform_ArrayDataBase_Reserve_DisplayObject(self, value1, newSize);
            *reinterpret_cast<uint64_t*>(self + 0x8) = newSize;
            return;
        }
        *reinterpret_cast<uint64_t*>(self + 0x8) = newSize;
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(newSize <= value3)) {
        const uint64_t callResult1 = Scaleform_ArrayDataBase_Reserve_DisplayObject(self, value1, ((newSize >> 2) + newSize));
        *reinterpret_cast<uint64_t*>(self + 0x8) = newSize;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 0x8) = newSize;
    return;
}
}   // namespace ns_Scaleform_ArrayDataDH_Resize_DisplayObject

// @f4 0x142108650  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayObject_AllocatorDH {
extern "C" void Scaleform_ArrayDataBase_Reserve_DisplayObject(void* self, void* alloc, size_t cap);
struct GArr {
    void* data;
    size_t size;
    size_t cap;
    void Resize(void* alloc, size_t newSize);
};
void GArr::Resize(void* pheapAddr, size_t newSize) {
    if (newSize < size) {
        if (newSize >= (cap >> 1)) {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_DisplayObject(this, pheapAddr, newSize);
    } else {
        if (newSize <= cap) {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_DisplayObject(this, pheapAddr, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayObject_AllocatorDH

// @f4 0x1421086b0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_FontDesc {
namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat>
struct AllocatorLH
{
};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

template <class T>
class Ptr
{
public:
    T* pObject;
    ~Ptr() { if (pObject) pObject->Release(); }
};

namespace GFx {

class Resource
{
public:
    void Release();
};

class MovieImpl
{
public:
    struct FontDesc
    {
        Ptr<Resource> pFont;
        Ptr<Resource> pImage;
    };
};

}

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
};

// src: PC_PDB_2019 0x1421086b0
template <>
void ArrayDataBase<GFx::MovieImpl::FontDesc, AllocatorLH<GFx::MovieImpl::FontDesc, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    UPInt oldSize = Size;
    if (newSize < oldSize)
    {
        UPInt count = oldSize - newSize;
        GFx::MovieImpl::FontDesc* p = Data + newSize + count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
        {
            p->pImage.~Ptr();
            p->pFont.~Ptr();
        }
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_FontDesc

// @f4 0x142108780  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_IndirectTransPair {
extern "C" void Scaleform_ConstructorMov_DestructArray_IndirectTransPair(void* self, uint64_t count);
extern "C" void Scaleform_ArrayDataBase_Reserve_MovieImpl(void* self, void* src, uint64_t count);

struct Cls {
    void* data;
    uint64_t size;
    uint64_t capacity;
};

extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_IndirectTransPair(Cls* self, void* pheapAddr, uint64_t newSize)
{
    uint64_t cap = self->size;
    if (newSize < cap) {
        Scaleform_ConstructorMov_DestructArray_IndirectTransPair(static_cast<uint8_t*>(self->data) + (newSize << 5), cap - newSize);
        if (newSize < (self->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_MovieImpl(self, pheapAddr, newSize);
        }
        self->size = newSize;
        return;
    }
    if (newSize > self->capacity) {
        Scaleform_ArrayDataBase_Reserve_MovieImpl(self, pheapAddr, newSize + (newSize >> 2));
        self->size = newSize;
        return;
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_IndirectTransPair

// @f4 0x142108820  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_MDKillListEntry {
// Scaleform array storage (SF_Array.h): resizing an array without constructing new elements; shrinking destroys
// the dropped elements (last first) and may release memory, growing reserves 25% extra.

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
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
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace GFx {
class Resource
{
public:
    void Release();
};

class MovieImpl
{
public:
    struct MDKillListEntry
    {
        unsigned KillFrameId;
        Ptr<Resource> pMovieDef;
    };
};
}

// src: PC_PDB_2019 0x142108820
template void ArrayDataBase<GFx::MovieImpl::MDKillListEntry, AllocatorGH<GFx::MovieImpl::MDKillListEntry, 327>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_MDKillListEntry
