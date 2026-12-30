// Functions of shared/pathfinding/navmeshinfo/NavMeshInfoMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "shared/BGSLocalizedString.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/TESMagicTargetForm.h"
#include "shared/NavMeshInfo.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSForcedLocRefType.h"
#include "types/BGSNativeTerminalForm.h"
#include "types/ScrapHeap.h"
#include "types/DestructibleObjectData.h"
#include "types/BGSPropertySheet.h"

// @f4 0x14074d9b0  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:91
namespace ns_NavMeshInfoMap_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSTerminal;

// A lock that many readers or one writer can hold.  src: PC_PDB_2019 (class name); layout src: reasoned
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound name)
    BSReadWriteLock();
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};
// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}
    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};
// The end marks of the two maps (0xDEADBEEF).  src: reasoned
extern uint32_t BSTScatterTableKernel_deadbeef_NavMeshInfo;
extern uint32_t BSTScatterTableKernel_deadbeef_BSTArray_BSNavmeshInfo;
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// A BSTArray on the heap.  src: PC_PDB_2019 (class name BSTArray)
struct NavMeshArray {
    NavMeshArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// The navmesh information of a world, seen from the pathing code.  src: PC_PDB_2019 (class name); size src: reasoned
class BSNavmeshInfoMap {
public:
    // src: PC_PDB_2019 (bound name)
    BSNavmeshInfoMap();
    virtual ~BSNavmeshInfoMap();
    uint8_t pad08[0x8];
};
// The paths between navmeshes worked out in advance.  src: PC_PDB_2019 (class name); size src: reasoned
class PrecomputedNavmeshInfoPathMap {
public:
    // src: PC_PDB_2019 (bound name)
    PrecomputedNavmeshInfoPathMap();
    uint8_t pad00[0x48];
};

// The navmesh information of a world.  src: PC_PDB_2019 (class name, field names)
class NavMeshInfoMap : public TESForm, public BSNavmeshInfoMap, public PrecomputedNavmeshInfoPathMap {
public:
    // src: PC_PDB_2019 (bound name)
    NavMeshInfoMap();
    virtual ~NavMeshInfoMap();
    bool bUpdateAll;
    NavMeshArray StaleNavmeshInfos;
    BSTHashMap<&BSTScatterTableKernel_deadbeef_NavMeshInfo> InfoMap;
    BSTHashMap<&BSTScatterTableKernel_deadbeef_BSTArray_BSNavmeshInfo> CKNavMeshInfoMap;
    BSReadWriteLock MapLock;
    bool bInit;
};

NavMeshInfoMap::NavMeshInfoMap() : bUpdateAll(false), bInit(false)
{
    formType = 0x3e;
}
}   // namespace ns_NavMeshInfoMap_ctor

// @f4 0x14074e430  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:1586
namespace ns_NavMeshInfoMap_FixupNumericIDs {
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned previous;
    __forceinline MemoryContext() : previous(etMemContextS) { etMemContextS = 73; }
    __forceinline ~MemoryContext() { etMemContextS = previous; }
};

struct ScrapFunctor {
    const void* const* vtable;
    void* allocator;
};

class BSScrapArrayAllocator {
public:
    void Deallocate();
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayBase_dtor(BSTArrayBase* self);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase* self, void* functor, unsigned reserve, unsigned itemSize);
extern void BSNavmeshInfo_FixupNumericIDs(void* info, class BSPathingNumericIDVisitor& visitor);
extern void BSCRC32_GenerateCRC_2(unsigned& crc, unsigned data, unsigned init);
extern void BSCRC32_GenerateCRC_uint64(unsigned& crc, unsigned __int64 data, unsigned init);
extern bool BSTScatterTableKernel_SetAt_NavMeshInfo_NoOpPreviousValueFunctor(void* self, void* table, unsigned hash, unsigned const& key, NavMeshInfo* const& value, void* handler);
extern void BSTScatterTableBase_Rehash_NavMeshInfo(void* self);
extern bool BSTScatterTableKernel_SetAt_uint64_BSTArray_BSNavmeshInfo_NoOpPreviousValueFunctor(void* self, void* table, unsigned hash, unsigned __int64 const& key, void* const& value, void* handler);
extern void BSTScatterTableBase_Rehash_BSTArray_BSNavmeshInfo(void* self);

class BSPathingNumericIDVisitor {
public:
    virtual void Unknown00();
    virtual void GetNewID(unsigned& id);
};

template <class T>
struct ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
    __forceinline ScrapArray() {
        allocator = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
        size = 0;
        ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, &functor, 64, sizeof(T));
    }
    __forceinline ~ScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    __forceinline void Push(const T& value) {
        ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&static_cast<T*>(data)[index]) T(value);
        }
    }
};

template <class K>
struct Entry {
    K key;
    void* value;
    Entry* next;
};

template <class K>
struct Table {
    unsigned flags, capacity, freeCount, lastFree;
    Entry<K>* sentinel;
    void* allocator;
    Entry<K>* entries;
};

struct NoOp {};

class NavMeshInfoMap {
public:
    char pad[0xa0];
    Table<unsigned> InfoMap;
    char pad2[0xd0 - 0xa0 - sizeof(Table<unsigned>)];
    Table<unsigned __int64> CKNavMeshInfoMap;
    void FixupNumericIDs(BSPathingNumericIDVisitor& arVisitor);
};

template <class K>
__forceinline bool IsEmpty(const Entry<K>* cur, const Entry<K>* end) {
    return cur < end && cur->next == 0;
}

template <class K>
__forceinline Entry<K>* End(Table<K>& t) {
    return t.entries ? t.entries + t.capacity : 0;
}

__forceinline unsigned Hash(unsigned key) {
    unsigned crc;
    BSCRC32_GenerateCRC_2(crc, key, 0);
    return crc;
}
__forceinline unsigned Hash(unsigned __int64 key) {
    unsigned crc;
    BSCRC32_GenerateCRC_uint64(crc, key, 0);
    return crc;
}

// Erases the entry at the cursor and returns the cursor of the next used entry.
template <class K>
__forceinline Entry<K>* Erase(Table<K>& t, Entry<K>* cur, Entry<K>* end) {
    Entry<K>* e = cur;
    if (e) {
        Entry<K>* n = e->next;
        if (n) {
            Entry<K>* freed;
            if (n == t.sentinel) {
                Entry<K>* b = t.entries + ((t.capacity - 1) & Hash(e->key));
                if (b != e) {
                    Entry<K>* p = b;
                    while (p->next != e)
                        p = p->next;
                    p->next = t.sentinel;
                }
                freed = e;
                ++cur;
            } else {
                e->key = n->key;
                e->value = n->value;
                e->next = n->next;
                freed = n;
                if (n < e)
                    ++cur;
            }
            freed->next = 0;
            ++t.freeCount;
        }
        while (IsEmpty(cur, end))
            ++cur;
    }
    return cur;
}

__forceinline void SetAt(Table<unsigned>& t, unsigned hash, const unsigned& key, NavMeshInfo* const& value) {
    NoOp handler;
    while (!BSTScatterTableKernel_SetAt_NavMeshInfo_NoOpPreviousValueFunctor(&t, t.entries, hash, key, value, &handler))
        BSTScatterTableBase_Rehash_NavMeshInfo(&t);
}
__forceinline void SetAt(Table<unsigned __int64>& t, unsigned hash, const unsigned __int64& key, void* const& value) {
    NoOp handler;
    while (!BSTScatterTableKernel_SetAt_uint64_BSTArray_BSNavmeshInfo_NoOpPreviousValueFunctor(&t, t.entries, hash, key, value, &handler))
        BSTScatterTableBase_Rehash_BSTArray_BSNavmeshInfo(&t);
}

// src: PC_PDB_2019 0x14074e430
void NavMeshInfoMap::FixupNumericIDs(BSPathingNumericIDVisitor& arVisitor) {
    MemoryContext context;
    ScrapArray<NavMeshInfo*> changedInfos;
    ScrapArray<unsigned> newInfoIDs;
    Table<unsigned>& map = InfoMap;
    Entry<unsigned>* cur = 0;
    Entry<unsigned>* end = 0;
    if (map.entries) {
        cur = map.entries;
        end = map.entries + map.capacity;
        while (IsEmpty(cur, end))
            ++cur;
    }
    while (cur != End(map)) {
        unsigned id = 0;
        NavMeshInfo* info = 0;
        if (cur) {
            id = cur->key;
            info = (NavMeshInfo*)cur->value;
        }
        BSNavmeshInfo_FixupNumericIDs(info, arVisitor);
        unsigned newID = id;
        arVisitor.GetNewID(newID);
        if (newID != id) {
            changedInfos.Push(info);
            newInfoIDs.Push(newID);
            cur = Erase(map, cur, end);
        } else {
            do {
                ++cur;
            } while (cur < end && cur->next == 0);
        }
    }
    for (unsigned i = 0; i < changedInfos.size; ++i) {
        unsigned* keys = static_cast<unsigned*>(newInfoIDs.data);
        NavMeshInfo** values = static_cast<NavMeshInfo**>(changedInfos.data);
        SetAt(map, Hash(keys[i]), keys[i], values[i]);
    }
    ScrapArray<void*> changedWorlds;
    ScrapArray<unsigned __int64> newWorldKeys;
    Table<unsigned __int64>& ckmap = CKNavMeshInfoMap;
    Entry<unsigned __int64>* ckcur = 0;
    Entry<unsigned __int64>* ckend = 0;
    if (ckmap.entries) {
        ckcur = ckmap.entries;
        ckend = ckmap.entries + ckmap.capacity;
        while (IsEmpty(ckcur, ckend))
            ++ckcur;
    }
    while (ckcur != End(ckmap)) {
        void* arr = 0;
        unsigned __int64 key = 0;
        if (ckcur) {
            arr = ckcur->value;
            key = ckcur->key;
        }
        if (arr) {
            unsigned worldNewID = (unsigned)(key >> 32);
            unsigned worldID = worldNewID;
            arVisitor.GetNewID(worldNewID);
            if (worldNewID != worldID) {
                changedWorlds.Push(arr);
                newWorldKeys.Push(((unsigned __int64)worldNewID << 32) | (unsigned)key);
                ckcur = Erase(ckmap, ckcur, ckend);
            } else {
                do {
                    ++ckcur;
                } while (ckcur < ckend && ckcur->next == 0);
            }
        } else {
            ckcur = Erase(ckmap, ckcur, ckend);
        }
    }
    for (unsigned i = 0; i < changedWorlds.size; ++i) {
        unsigned __int64* keys = static_cast<unsigned __int64*>(newWorldKeys.data);
        void** values = static_cast<void**>(changedWorlds.data);
        SetAt(ckmap, Hash(keys[i]), keys[i], values[i]);
    }
}
}   // namespace ns_NavMeshInfoMap_FixupNumericIDs
