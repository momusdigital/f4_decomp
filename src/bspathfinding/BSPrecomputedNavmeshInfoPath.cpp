// Functions of bspathfinding/BSPrecomputedNavmeshInfoPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <string.h>
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/HashMap.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "types/BSNavmeshInfo.h"
#include "enums/BSContainer.h"

// @f4 0x142515090  bspathfinding/BSPrecomputedNavmeshInfoPath.cpp:34
namespace ns_BSPrecomputedNavmeshInfoPathMap_ctor {
extern void* BSTSingletonExplicit_pInstanceS_BSPrecomputedNavmeshInfoPathMap;  // the current instance
extern char BSTScatterTableKernel_deadbeef_BSNavmeshInfo_uint;   // the default settings

void BSTArrayHeapAllocator_ctor(void* array);  // the array base's constructor
void BSTArrayBase_ctor(void* array);  // the array base's constructor

// Registers the object as the current instance and initialises it: two arrays, the settings pointer and cleared
// counters; returns the object.
char* BSPrecomputedNavmeshInfoPathMap_ctor(char* object)
{
    BSTSingletonExplicit_pInstanceS_BSPrecomputedNavmeshInfoPathMap = object;
    BSTArrayHeapAllocator_ctor(object);
    BSTArrayBase_ctor(object + 0x10);
    *reinterpret_cast<uint32_t*>(object + 0x24) = 0;
    *reinterpret_cast<uint32_t*>(object + 0x28) = 0;
    *reinterpret_cast<uint32_t*>(object + 0x2C) = 0;
    *reinterpret_cast<char**>(object + 0x30) = &BSTScatterTableKernel_deadbeef_BSNavmeshInfo_uint;
    *reinterpret_cast<void**>(object + 0x40) = 0;
    return object;
}
}   // namespace ns_BSPrecomputedNavmeshInfoPathMap_ctor

// @f4 0x1425150e0  bspathfinding/BSPrecomputedNavmeshInfoPath.cpp:40
namespace ns_BSPrecomputedNavmeshInfoPathMap_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ItemArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct Member20
{
    void BSTScatterTableBase_dtor_BSNavmeshInfo_uint();
};

struct BSPrecomputedNavmeshInfoPathMap;
extern BSPrecomputedNavmeshInfoPathMap* BSTSingletonExplicit_pInstanceS_BSPrecomputedNavmeshInfoPathMap;

// Singleton teardown: clears its contents, destroys the members in reverse order, then drops the instance pointer.
struct BSPrecomputedNavmeshInfoPathMap
{
    ItemArray items;
    uint64_t unk18;
    Member20 unk20;

    void BSPrecomputedNavmeshInfoPathMap_ClearPrecomputedPaths();
    void BSPrecomputedNavmeshInfoPathMap_dtor();
};

void BSPrecomputedNavmeshInfoPathMap::BSPrecomputedNavmeshInfoPathMap_dtor()
{
    BSPrecomputedNavmeshInfoPathMap_ClearPrecomputedPaths();
    unk20.BSTScatterTableBase_dtor_BSNavmeshInfo_uint();
    items.Destroy();
    BSTSingletonExplicit_pInstanceS_BSPrecomputedNavmeshInfoPathMap = 0;
}
}   // namespace ns_BSPrecomputedNavmeshInfoPathMap_dtor

// @f4 0x142515570  bspathfinding/BSPrecomputedNavmeshInfoPath.cpp:144
namespace ns_BSPrecomputedNavmeshInfoPathMap_ClearPrecomputedPaths {
namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

// src: PC_PDB_2019 (BSContainer::ArrayElementDeleter<T>)
template <class T>
struct ArrayElementDeleter
{
};
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class F>
    BSContainer::ForEachResult ForEach(F& aFunctor);

    // Frees the storage; the items are plain pointers.
    void ClearAndFree()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};


// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* pNext;    // 10 null: the slot is free
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>, reduced)
template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    static void NoOpFunctor(const key_type& arKey, const value_type& arValue);

    // Drops every entry; the table keeps its storage.
    __forceinline void Clear()
    {
        if (pTable) {
            entry_type* pEntry = pTable;
            unsigned int uiCount = uiSize;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    NoOpFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
        } else {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    char unk00[0xc];          // 00
    unsigned int uiSize;      // 0c capacity, a power of two
    unsigned int uiFree;      // 10
    unsigned int uiLastFree;  // 14
    entry_type* pTerminator;  // 18
    char unk20[8];            // 20
    entry_type* pTable;       // 28
};

typedef BSTScatterTableEntry<const BSNavmeshInfo*, unsigned int, BSTScatterTableDefaultKVStorage> NavmeshInfoIndexEntry;
typedef BSTScatterTableKernel<BSTScatterTableTraits<const BSNavmeshInfo*, unsigned int, BSTScatterTableDefaultKVStorage,
                                                    BSTScatterTableDefaultHashPolicy<const BSNavmeshInfo*>,
                                                    BSTScatterTableHeapAllocator<NavmeshInfoIndexEntry>, 8> >
    NavmeshInfoIndexMap;

typedef BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator> NavmeshInfoPath;

// src: PC_PDB_2019 (BSPrecomputedNavmeshInfoPathMap)
class BSPrecomputedNavmeshInfoPathMap
{
public:
    void ClearPrecomputedPaths();

    BSTArray<NavmeshInfoPath*, BSTArrayHeapAllocator> AllPaths;   // 00
    NavmeshInfoIndexMap InfoToIndexMap;                          // 18
};

// src: PC_PDB_2019 0x142515570
void BSPrecomputedNavmeshInfoPathMap::ClearPrecomputedPaths()
{
    BSContainer::ArrayElementDeleter<NavmeshInfoPath> deleter;
    AllPaths.ForEach(deleter);
    AllPaths.ClearAndFree();
    InfoToIndexMap.Clear();
}
}   // namespace ns_BSPrecomputedNavmeshInfoPathMap_ClearPrecomputedPaths

// @f4 0x142515600  bspathfinding/BSPrecomputedNavmeshInfoPath.cpp:158
namespace ns_BSPrecomputedNavmeshInfoPathMap_GetPrecomputedPath {
class BSNavmeshInfo;
typedef BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator> BSNavmeshInfoPath;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiStart);   // 0x141b10830
}

// One slot of the navmesh index map (BSTScatterTable entry).  (reasoned layout)
struct NavmeshIndexEntry {
    const BSNavmeshInfo* pKey;            // 0x00
    unsigned int uiIndex;                 // 0x08
    NavmeshIndexEntry* pNext;             // 0x10 (null: the slot is empty)
};

// The navmesh-to-index map (a BSTHashMap<const BSNavmeshInfo*, unsigned int>).  (reasoned layout)
struct NavmeshIndexMap {
    unsigned int uiPad00;
    unsigned int uiCapacity;              // 0x04
    unsigned int uiFree;                  // 0x08
    unsigned int uiPad0C;
    NavmeshIndexEntry* pSentinel;         // 0x10
    unsigned __int64 uiPad18;
    NavmeshIndexEntry* pEntries;          // 0x20

    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Q14: the caller's hash variable is passed in, so both lookups share one stack slot as in the original
    bool Get(const BSNavmeshInfo* apKey, unsigned int& aruiIndex, unsigned int& aruiHash) const
    {
        BSCRC32::GenerateCRC(aruiHash, reinterpret_cast<unsigned __int64>(apKey), 0);
        const NavmeshIndexEntry* pFound = 0;
        if (pEntries) {
            const NavmeshIndexEntry* pEntry = &pEntries[aruiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->pKey == apKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            aruiIndex = pFound->uiIndex;
        return bFound;
    }
};

// src: PC_PDB_2019 (class key); only what this function needs
class BSPrecomputedNavmeshInfoPathMap {
public:
    const BSNavmeshInfoPath* GetPrecomputedPath(const BSNavmeshInfo* apStart, const BSNavmeshInfo* apGoal) const;

    const BSNavmeshInfoPath** ppPaths;    // 0x00: row-major, one per (start, goal) pair
    unsigned __int64 uiPad08;
    unsigned int uiPathCount;             // 0x10
    unsigned int uiPad14;
    unsigned __int64 uiPad18;
    NavmeshIndexMap kIndexMap;            // 0x20
};

// The precomputed path from one navmesh to another, if there is one.  src: PC_PDB_2019 0x142515600
const BSNavmeshInfoPath* BSPrecomputedNavmeshInfoPathMap::GetPrecomputedPath(const BSNavmeshInfo* apStart, const BSNavmeshInfo* apGoal) const
{
    unsigned int uiStart = 0, uiGoal = 0;
    unsigned int uiHash;
    const BSNavmeshInfoPath* pPath = 0;
    if (kIndexMap.Get(apStart, uiStart, uiHash) && kIndexMap.Get(apGoal, uiGoal, uiHash)) {
        unsigned int uiPath = kIndexMap.QSize() * uiStart + uiGoal;
        if (uiPath < uiPathCount)
            pPath = ppPaths[uiPath];
    }
    return pPath;
}
}   // namespace ns_BSPrecomputedNavmeshInfoPathMap_GetPrecomputedPath

// @f4 0x142515750  bspathfinding/BSPrecomputedNavmeshInfoPath.cpp:298
namespace ns_BSPrecomputedNavmeshInfoPathMap_Write {
struct ReferenceCollectionStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    unsigned __int64 metadata;
};

struct BSPathingStreamWrite
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void WriteCount(unsigned int count);
};

extern void BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath(BSPathingStreamWrite* writer, void* entry);
extern void BSPathingStream_Trait_Write_BSTHashMap_BSNavmeshInfo(BSPathingStreamWrite* writer, unsigned __int64* metadata);

// src: reasoned name; serializes the collection count, reference entries and metadata.
void SerializeReferenceCollection(ReferenceCollectionStorage* collection,
                                  BSPathingStreamWrite* arStream)
{
    unsigned int count = collection->base.size;
    arStream->WriteCount(count);
    if (count) {
        unsigned __int64 offset = 0;
        unsigned __int64 remaining = count;
        do {
            BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath(arStream, static_cast<char*>(collection->allocator.data) + offset);
            offset += 8;
        } while (--remaining);
    }
    BSPathingStream_Trait_Write_BSTHashMap_BSNavmeshInfo(arStream, &collection->metadata);
}
}   // namespace ns_BSPrecomputedNavmeshInfoPathMap_Write

// @f4 0x1425157c0  bspathfinding/BSPrecomputedNavmeshInfoPath.cpp:307
namespace ns_BSPrecomputedNavmeshInfoPathMap_Read {
// BSPrecomputedNavmeshInfoPathMap::Read  // src: PDB 1.10.155

class BSNavmeshInfo;

// Stream used to deserialize pathing data.  src: PDB 1.10.155
struct BSPathingStreamRead;
struct BSPathingStreamReadVtbl {
    bool (__fastcall *DoRead)(BSPathingStreamRead*, void*);
    bool (__fastcall *DoRead_2)(BSPathingStreamRead*, float*);
    bool (__fastcall *DoRead_3)(BSPathingStreamRead*, unsigned __int64*);
    bool (__fastcall *DoRead_4)(BSPathingStreamRead*, __int64*);
    bool (__fastcall *DoRead_5)(BSPathingStreamRead*, unsigned int*);
};
struct BSPathingStreamRead {
    BSPathingStreamReadVtbl* vtable;
};

// BSContainer::ArrayElementDeleter<BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>>
// deletes every element it is handed; the object itself is empty.  src: PDB 1.10.155
struct ArrayElementDeleter;

// BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>: the paths of one info.  src: PDB 1.10.155
struct NavmeshInfoPathArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSTArray<BSTArray<BSNavmeshInfo const*>*, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct NavmeshInfoPathList : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSTHashMap<BSNavmeshInfo const*, unsigned int, BSTDefaultScatterTable>: the info to path index
// map that follows the path list.  Only its address is needed here.  src: PDB 1.10.155
struct NavmeshInfoIndexMap {
    unsigned char abStorage[0x30];
};

// BSPrecomputedNavmeshInfoPathMap  src: PDB 1.10.155
struct BSPrecomputedNavmeshInfoPathMap {
    NavmeshInfoPathList AllPaths;        // 0x00
    NavmeshInfoIndexMap InfoToIndexMap;  // 0x18
    bool Read(BSPathingStreamRead& arStream);
};

// BSTArrayHeapAllocator::Deallocate  src: PDB 1.10.155
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* apAllocator);
// BSTArray<T, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<T>>  src: PDB 1.10.155
extern "C" void BSTArray_ForEach_BSPrecomputedNavmeshInfoPath(NavmeshInfoPathList* apArray, ArrayElementDeleter* apDeleter);
// BSTArray<T, BSTArrayHeapAllocator>::SetSize  src: PDB 1.10.155
extern "C" void BSTArray_SetSize_BSNavmeshInfo(NavmeshInfoPathList* apArray, unsigned int auiSize);
// BSPathingStream::Trait<BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>*>::Read  src: PDB 1.10.155
extern "C" void BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Read(BSPathingStreamRead* apStream, NavmeshInfoPathArray** apPath);
// BSPathingStream::Trait<BSTHashMap<BSNavmeshInfo const*, unsigned int, BSTDefaultScatterTable>>::Read  src: PDB 1.10.155
extern "C" bool BSPathingStream_Trait_Read_BSNavmeshInfo(BSPathingStreamRead* apStream, NavmeshInfoIndexMap* apMap);

bool BSPrecomputedNavmeshInfoPathMap::Read(BSPathingStreamRead& arStream)
{
    {
        unsigned int uiCount;

        BSTArray_ForEach_BSPrecomputedNavmeshInfoPath(&AllPaths, (ArrayElementDeleter*)&uiCount);

        unsigned int uiIndex = 0;
        if (AllPaths.data != nullptr) {
            BSTArrayHeapAllocator_Deallocate(&AllPaths);
            AllPaths.size = 0;
        }

        arStream.vtable->DoRead_5(&arStream, &uiCount);
        BSTArray_SetSize_BSNavmeshInfo(&AllPaths, uiCount);

        for (uiIndex = 0; uiIndex < uiCount; ++uiIndex) {
            BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Read(&arStream, (NavmeshInfoPathArray**)AllPaths.data + uiIndex);
        }
    }

    return BSPathingStream_Trait_Read_BSNavmeshInfo(&arStream, &InfoToIndexMap);
}
}   // namespace ns_BSPrecomputedNavmeshInfoPathMap_Read

// @f4 0x142515e90  bspathfinding/BSPrecomputedNavmeshInfoPath.cpp:425
namespace ns_BSPrecomputedNavmeshInfoPathUtils_MergePaths_BSTArray {
class BSNavmeshInfo;
class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    long uiRefCount;
};
struct DoorPtr {
    BSPathingDoor* ptr;
    DoorPtr() : ptr(0) {}
    DoorPtr(const DoorPtr& other) : ptr(other.ptr) {
        if (other.ptr) _InterlockedIncrement(&other.ptr->uiRefCount);
    }
    ~DoorPtr() throw() { BSPathingDoor* door = ptr; if (door && !_InterlockedDecrement(&door->uiRefCount)) delete door; }
};
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
struct ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase*, ScrapFunctor&, unsigned, unsigned) throw();
template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    T* Data() const { return static_cast<T*>(this->data); }
    const T& operator[](unsigned i) const { return Data()[i]; }
    __forceinline unsigned Grow() {
        unsigned cap = this->capacity;
        ScrapFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
        unsigned i = BSTArrayBase_AddUninitialized(this, f, cap, sizeof(T));
        f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        return i;
    }
    __forceinline void Add(const T& value) {
        unsigned i = Grow();
        if (i != ~0u) new (Data() + i) T(value);
    }
    __forceinline void Add() {
        unsigned i = Grow();
        new (Data() + i) T();
    }
    __forceinline ~BSTArray() throw() {
        T* p = Data();
        if (p) {
            for (unsigned i = 0, n = size; i < n; ++i, ++p) p->~T();
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};
struct BSScrapNavmeshInfoPath {
    BSTArray<const BSNavmeshInfo*, BSScrapArrayAllocator> meshes;
    BSTArray<DoorPtr, BSScrapArrayAllocator> doors;
    BSScrapNavmeshInfoPath() throw();
};
extern bool BSPrecomputedNavmeshInfoPathUtils_ReversePath(const BSScrapNavmeshInfoPath&, BSScrapNavmeshInfoPath&) throw();
namespace BSPrecomputedNavmeshInfoPathUtils {
// src: PC_PDB_2019 0x142515e90
bool MergePaths(const BSScrapNavmeshInfoPath& arPathToStart,
                const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>& arPrecomputedPath,
                const BSScrapNavmeshInfoPath& arPathToGoal,
                BSScrapNavmeshInfoPath& arOutPath) {
    BSScrapNavmeshInfoPath pathFromGoal;
    bool success = BSPrecomputedNavmeshInfoPathUtils_ReversePath(arPathToGoal, pathFromGoal);
    if (success) {
        unsigned startEnd = arPathToStart.meshes.size;
        unsigned middleBegin = 0, middleEnd = arPrecomputedPath.size;
        unsigned goalBegin = 0, goalEnd = pathFromGoal.meshes.size;
        while (middleBegin < middleEnd && startEnd && arPrecomputedPath[middleBegin] == arPathToStart.meshes[startEnd - 1]) {
            ++middleBegin;
            --startEnd;
        }
        --middleBegin;
        while (middleEnd > middleBegin && goalBegin < goalEnd && arPrecomputedPath[middleEnd - 1] == pathFromGoal.meshes[goalBegin]) {
            ++goalBegin;
            --middleEnd;
        }
        --goalBegin;
        for (unsigned i = 0; i < startEnd; ++i) {
            arOutPath.meshes.Add(arPathToStart.meshes[i]);
            arOutPath.doors.Add(arPathToStart.doors[i]);
        }
        for (unsigned i = middleBegin; i < middleEnd; ++i) {
            arOutPath.meshes.Add(arPrecomputedPath[i]);
            arOutPath.doors.Add();
        }
        for (unsigned i = goalBegin; i < goalEnd - 1; ++i) {
            arOutPath.meshes.Add(pathFromGoal.meshes[i]);
            arOutPath.doors.Add(pathFromGoal.doors[i]);
        }
        arOutPath.meshes.Add(pathFromGoal.meshes[goalEnd - 1]);
    }
    return success;
}
}
}   // namespace ns_BSPrecomputedNavmeshInfoPathUtils_MergePaths_BSTArray

// @f4 0x142516340  bscore/bstarrayalg.h:137
namespace ns_ClearArray_BSNavmeshInfo {
struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArray_ForEach_BSPrecomputedNavmeshInfoPath(Array* array, uint32_t* scratch);

// Empties the array: runs BSTArray_ForEach_BSPrecomputedNavmeshInfoPath on it, then frees the block when asked and sets the size to 0.
void ClearArray_BSNavmeshInfo(Array* array, bool abFreeMemory)
{
    uint32_t scratch;
    BSTArray_ForEach_BSPrecomputedNavmeshInfoPath(array, &scratch);
    if (array->data) {
        if (abFreeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace ns_ClearArray_BSNavmeshInfo

// @f4 0x1425163e0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSPrecomputedNavmeshInfoPath {
class BSNavmeshInfo;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in an array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(const BSNavmeshInfo** item) : item(item) {}
    const BSNavmeshInfo*& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    const BSNavmeshInfo** item;
};

class Unknown_DestArray;

// BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>::SetSize.  src: f4decomp_symbols.json
bool BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_SetSize_BSPrecomputedNavmeshInfoPath(Unknown_DestArray* array, uint32_t size);

// A BSTArray<const BSNavmeshInfo*> on the heap allocator.
class Unknown_DestArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const BSNavmeshInfo*& operator[](uint32_t index) { return static_cast<const BSNavmeshInfo**>(data)[index]; }
};

// A BSScrapArray<const BSNavmeshInfo*>.
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        const BSNavmeshInfo** first = nullptr;
        if (size) {
            first = static_cast<const BSNavmeshInfo**>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        const BSNavmeshInfo** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const BSNavmeshInfo**>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    // Copies every item of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo_BSPrecomputedNavmeshInfoPath(Unknown_DestArray& arDestArray);
};

bool Unknown_Array::BSTArray_CopyTo_BSPrecomputedNavmeshInfoPath(Unknown_DestArray& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_SetSize_BSPrecomputedNavmeshInfoPath(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, size, sizeof(const BSNavmeshInfo*))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(const BSNavmeshInfo*));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) const BSNavmeshInfo*(item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_BSPrecomputedNavmeshInfoPath

// @f4 0x142516560  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_BSPrecomputedNavmeshInfoPath {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern unsigned int MemoryManager_Instance_uiinitFence;   // its initialisation state (2 = ready)

class MemoryManager
{
public:
	static MemoryManager& GetSingleton()
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		return MemoryManager_Instance_cbuffer;
	}
	void Deallocate(void* apMemory, bool abAligned);

protected:
	static void UpdateInitState(char* apManager, unsigned int* apState);
};

namespace BSContainer
{
	enum ForEachResult
	{
		Stop = 0,
		Continue = 1
	};

	template <class T> struct ArrayElementDeleter
	{
		__forceinline ForEachResult operator()(T*& arpElement)
		{
			delete arpElement;
			return Continue;
		}
	};
}

// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator, called by placeholder as BSTArray.h asks.
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
	struct iterator
	{
		T* p;
		iterator(T* ap) : p(ap) {}
		bool operator!=(const iterator& o) const { return p != o.p; }
		iterator& operator++() { ++p; return *this; }
		T& operator*() const { return *p; }
	};

	static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

	~BSTArray()
	{
		if (this->data)
		{
			this->Deallocate();
			this->size = 0;
		}
		BSTArrayBase_dtor(this);
		BSTArrayHeapAllocator_dtor(this);
	}

	iterator begin() { return !this->size ? 0 : (T*)this->data; }
	iterator end() { return !this->size ? 0 : (T*)this->data + this->size; }

	template <class F> BSContainer::ForEachResult ForEach(F& functor)
	{
		for (auto& element : *this)
		{
			if (functor(element) == BSContainer::Stop)
				return BSContainer::Stop;
		}
		return BSContainer::Continue;
	}
};

namespace BGSCharacterTint { class Template { public: class Entry; }; }

// src: PC_PDB_2019 0x142516560
template BSContainer::ForEachResult BSTArray<BSTArray<BGSCharacterTint::Template::Entry const*, BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSTArray<BGSCharacterTint::Template::Entry const*, BSTArrayHeapAllocator> > >(BSContainer::ArrayElementDeleter<BSTArray<BGSCharacterTint::Template::Entry const*, BSTArrayHeapAllocator> >& functor);
}   // namespace ns_BSTArray_ForEach_BSPrecomputedNavmeshInfoPath

// @f4 0x142516630  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_BSPrecomputedNavmeshInfoPathMap {
struct Visitor {
    void (**vtbl)(...);
    uint32_t Visit(uint64_t key) {
        return reinterpret_cast<uint32_t (*)(Visitor*, uint64_t)>(vtbl[1])(this, key);
    }
};
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x142516630
void TraverseEntries(Table* table, Visitor** aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = (*aFunctor)->Visit(it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSPrecomputedNavmeshInfoPathMap

// @f4 0x1425166d0  bscore/bsthashmaputils.h:141
namespace ns_BSContainer_ForEachKey_BSNavmeshInfo {
struct Visitor {
    void (**vtbl)(...);
    uint32_t Visit(uint64_t key) {
        return reinterpret_cast<uint32_t (*)(Visitor*, uint64_t)>(vtbl[1])(this, key);
    }
};
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x1425166d0
void TraverseEntries(Table* arHashMap, Visitor* arFunctor) {
    Iter it = arHashMap->Begin();
    Entry* end = arHashMap->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = arFunctor->Visit(it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSContainer_ForEachKey_BSNavmeshInfo

// @f4 0x142516770  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSPrecomputedNavmeshInfoPath {
struct TableEntry {
    void* key;
    uint32_t value;
    TableEntry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    TableEntry* end;
};

// Looks up a key in a chained table and copies the found value out.
bool BSTScatterTableKernel_GetAt_BSPrecomputedNavmeshInfoPath(Table* table, TableEntry* apTable, uint32_t auiHashValue, void** aKey, uint32_t* aValue)
{
    TableEntry* found = 0;
    if (apTable) {
        TableEntry* node = &apTable[(table->size - 1) & auiHashValue];
        if (node && node->next) {
            do {
                if (node->key == *aKey) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *aValue = found->value;
    }
    return hit;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSPrecomputedNavmeshInfoPath

// @f4 0x1425167e0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSNavmeshInfo_uint {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BSNavmeshInfo_uint(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSNavmeshInfo_uint

// @f4 0x1425168a0  bspathfinding/bspathingstream.h:122
namespace ns_BSPathingStreamRead_Read_BSNavmeshInfo {
// BSPathingStreamRead_Read_BSNavmeshInfo: ask the target for a count through its fifth virtual slot, set the
// list up for that many entries, then hand every entry to BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Read.

struct BSPathingStreamRead {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void GetCount(uint32_t* count);
};

struct ElementList {
    void** items;
    uint32_t count;
};

extern void BSTArray_SetSize_BSNavmeshInfo(void* list, uint32_t count);
extern void BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Read(void* target, void* item);

bool BSPathingStreamRead_Read_BSNavmeshInfo(BSPathingStreamRead* target, ElementList* arRetVal) {
    uint32_t count;
    target->GetCount(&count);
    BSTArray_SetSize_BSNavmeshInfo(arRetVal, count);
    for (uint32_t i = 0; i < count; ++i) {
        BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Read(target, &arRetVal->items[i]);
    }
    return true;
}
}   // namespace ns_BSPathingStreamRead_Read_BSNavmeshInfo

// @f4 0x142516930  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSNavmeshInfo_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSNavmeshInfo_uint(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSNavmeshInfo_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, aKey, aValue, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSNavmeshInfo_uint(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, aKey, aValue, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSNavmeshInfo_NoOpPreviousValueFunctor

// @f4 0x142516aa0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSNavmeshInfo_uint_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BSNavmeshInfo_uint(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSNavmeshInfo_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSNavmeshInfo_uint_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSNavmeshInfo_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSNavmeshInfo_uint(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSNavmeshInfo_uint_BSTScatterTableKernel

// @f4 0x142516b30  bspathfinding/bspathingstream.h:215
namespace ns_BSPathingStreamWrite_Write_BSNavmeshInfo {
struct BSPathingStreamWrite
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020(uint32_t count) = 0;
};

struct ItemList
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath(BSPathingStreamWrite* object, void* entry);

bool BSPathingStreamWrite_Write_BSNavmeshInfo(BSPathingStreamWrite* object, ItemList* arVal)
{
    uint32_t count = arVal->count;
    object->unknown020(count);
    for (uint32_t i = 0; i < count; ++i)
        BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath(object, &arVal->entries[i]);
    return true;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSNavmeshInfo

// @f4 0x142516b90  bspathfinding/bspathingstream.h:215
namespace ns_BSPathingStreamWrite_Write_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator {
struct BSPathingStreamWrite {
    void** vtable;
};

struct Cls_arg {
    uint8_t unk00[0x10];
    uint32_t count;
};

extern "C" bool BSPathingStreamWrite_Write_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator(BSPathingStreamWrite* self, Cls_arg* arVal)
{
    uint32_t count = arVal->count;
    void** vtbl = self->vtable;
    reinterpret_cast<void(*)(BSPathingStreamWrite*, uint32_t)>(vtbl[4])(self, count);
    if (count != 0) {
        uint64_t offset = 0;
        uint64_t rsi = count;
        do {
            void** data = *reinterpret_cast<void***>(arVal);
            void* item = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(data) + offset);
            uint32_t value = 0;
            if (item != nullptr) {
                value = *reinterpret_cast<uint32_t*>(item);
            }
            void** selfVtbl = self->vtable;
            reinterpret_cast<void(*)(BSPathingStreamWrite*, uint32_t)>(selfVtbl[11])(self, value);
            offset += 8;
            --rsi;
        } while (rsi != 0);
    }
    return true;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator

// @f4 0x142516c30  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSNavmeshInfo {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSNavmeshInfo: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSNavmeshInfo(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSNavmeshInfo

// @f4 0x142516c50  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_ctor_BSPrecomputedNavmeshInfoPath {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_ctor_BSPrecomputedNavmeshInfoPath: construct the array allocator and base, then return it.
void* BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_ctor_BSPrecomputedNavmeshInfoPath(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_ctor_BSPrecomputedNavmeshInfoPath

// @f4 0x142516de0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSNavmeshInfo {
struct BSTArrayBSNavmeshInfoBSTArrayHeapAllocator;  // BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
struct BSTArrayBSNavmeshInfoBSTArrayHeapAllocatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSNavmeshInfo();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTArrayBSNavmeshInfoBSTArrayHeapAllocatorArray::BSTArray_dtor_BSNavmeshInfo()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSNavmeshInfo

// @f4 0x142516e20  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_dtor_BSPrecomputedNavmeshInfoPath {
struct BSNavmeshInfo;  // BSNavmeshInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>
struct BSNavmeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_dtor_BSPrecomputedNavmeshInfoPath();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshInfoPtrArray::BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_dtor_BSPrecomputedNavmeshInfoPath()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_dtor_BSPrecomputedNavmeshInfoPath

// @f4 0x142516ec0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSNavmeshInfo_uint {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSNavmeshInfo_uint(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSNavmeshInfo_uint(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BSNavmeshInfo_uint(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSNavmeshInfo_uint

// @f4 0x142517080  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_operator_call_BSNavmeshInfo {
extern "C" void BSTArrayBase_dtor(void* base);
extern "C" void BSTArrayHeapAllocator_dtor(void* array);
extern "C" void MemoryManager_UpdateInitState(void* lock, void* flag);
extern "C" void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];

// A heap-backed array of records.
// src: reasoned name
struct RecordArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// Destroys the array and frees its storage.
// src: reasoned name
int DestroyRecordArray(void* unused, RecordArray* apThing)
{
    if (apThing != NULL) {
        if (apThing->allocator.data != NULL) {
            apThing->allocator.Deallocate();
            apThing->base.size = 0;
        }
        BSTArrayBase_dtor(&apThing->base);
        BSTArrayHeapAllocator_dtor(apThing);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apThing, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_operator_call_BSNavmeshInfo

// @f4 0x142517100
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_scalar_deleting_dtor_BSPrecomputedNavmeshInfoPath {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_scalar_deleting_dtor_BSPrecomputedNavmeshInfoPath(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_scalar_deleting_dtor_BSPrecomputedNavmeshInfoPath

// @f4 0x142517180
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSNavmeshInfo_BSTScatterTableDefaultKVStorage {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BSNavmeshInfo_BSTScatterTableDefaultKVStorage(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSNavmeshInfo_BSTScatterTableDefaultKVStorage

// @f4 0x1425171d0
namespace ns_BSPrecomputedNavmeshInfoPathMap_INavmeshInfoVisitor_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSPrecomputedNavmeshInfoPathMap_INavmeshInfoVisitor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSPrecomputedNavmeshInfoPathMap_INavmeshInfoVisitor_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSPrecomputedNavmeshInfoPathMap_INavmeshInfoVisitor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSPrecomputedNavmeshInfoPathMap_INavmeshInfoVisitor_scalar_deleting_dtor

// @f4 0x142517220  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Add_BSPrecomputedNavmeshInfoPath {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Add_BSPrecomputedNavmeshInfoPath(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Add_BSPrecomputedNavmeshInfoPath(BSTEventSinkAnimationDataCleanupEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Add_BSPrecomputedNavmeshInfoPath

// @f4 0x142517280  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_BSPrecomputedNavmeshInfoPath {
class BSPathingDoor;

struct DoorPtr
{
    BSPathingDoor* ptr;
};

// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;                 // 0x00
    DoorPtr* data;    // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

uint32_t BSTArray_Add_BSPrecomputedNavmeshInfoPath(ScrapArray* array, DoorPtr&& amValue)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(DoorPtr));
    DoorPtr* slot = array->data + index;
    if (slot) {
        slot->ptr = amValue.ptr;
        amValue.ptr = 0;
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSPrecomputedNavmeshInfoPath

// @f4 0x1425172f0  bscore/BSTArray.inl:714
namespace ns_BSTArray_AddN {
struct Elem
{
    Elem(const Elem& other) : p(other.p) {}
    void* p;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

struct Array : public BSTArrayHeapAllocator
{
    BSTArrayBase base;          // 0x10
};

uint32_t BSTArray_AddN(Array* self, const Elem& aValue, uint32_t aiHowMany)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(self);
    uint32_t oldSize = self->base.size;
    uint32_t result;
    if (!BSTArrayBase_SetAllocSize(&self->base, functor, self->capacity, oldSize + aiHowMany, 8)) {
        result = 0xffffffff;
    } else {
        Elem* item = (Elem*)self->data + self->base.size;
        for (uint32_t i = 0; i < aiHowMany; ++i, ++item)
            new (item) Elem(aValue);
        self->base.size += aiHowMany;
        result = oldSize;
    }
    return result;
}
}   // namespace ns_BSTArray_AddN

// @f4 0x1425173a0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSNavmeshInfo_BSTScatterTableDefaultKVStorage {
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSNavmeshInfo_BSTScatterTableDefaultKVStorage(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSNavmeshInfo_BSTScatterTableDefaultKVStorage

// @f4 0x142517470  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSNavmeshInfo {
struct BSTArrayBSNavmeshInfoBSTArrayHeapAllocator;  // BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*

// BSTArray<BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
struct BSTArrayBSNavmeshInfoBSTArrayHeapAllocatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTArrayBSNavmeshInfoBSTArrayHeapAllocatorArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSNavmeshInfo

// @f4 0x1425174a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Clear_BSPrecomputedNavmeshInfoPath {
// BSTArray<T*, BSTArrayHeapAllocator> with a plain-pointer element: the allocator block, a spare word,
// then the element count.  src: modding community (array layout)
struct BSTArrayOfKeywordPointers : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the elements are plain pointers, so only the block may need freeing.
void BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Clear(BSTArrayOfKeywordPointers* self, bool abFreeMemory)
{
    if (self->data != nullptr) {
        if (abFreeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Clear_BSPrecomputedNavmeshInfoPath

// @f4 0x142517540  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSNavmeshInfo_uint {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSNavmeshInfo_uint(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSNavmeshInfo_uint

// @f4 0x142517640  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSPrecomputedNavmeshInfoPath_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSPrecomputedNavmeshInfoPath_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSPrecomputedNavmeshInfoPath_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSPrecomputedNavmeshInfoPath_2

// @f4 0x1425176c0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSNavmeshInfo_uint {

struct BSTScatterTableEntry  // src: PDB 1.10.155
{
    const BSNavmeshInfo* Key;      // +0x00
    unsigned int Value;            // +0x08
    BSTScatterTableEntry* pNext;   // +0x10
};

struct BSTScatterTable  // src: PDB 1.10.155
{
    unsigned int pad00;                     // +0x00
    unsigned int uiSize;                    // +0x04
    unsigned __int64 pad08;                 // +0x08
    BSTScatterTableEntry* pTerminator;      // +0x10
    unsigned __int64 pad18;                 // +0x18
    BSTScatterTableEntry* pTable;           // +0x20
};

void BSCRC32_GenerateCRC_uint64(unsigned int* outHash, unsigned __int64 key, unsigned int seed);

bool BSTScatterTableBase_GetAtImpl_BSNavmeshInfo_uint(BSTScatterTable* table, const BSNavmeshInfo* const* aKey, unsigned int* aValue)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_uint64(&hash, (unsigned __int64)*aKey, 0);

    BSTScatterTableEntry* pTable = table->pTable;
    BSTScatterTableEntry* found = nullptr;
    if (pTable != nullptr)
    {
        BSTScatterTableEntry* entry = &pTable[hash & (table->uiSize - 1)];
        if (entry != nullptr && entry->pNext != nullptr)
        {
            for (;;)
            {
                if (entry->Key == *aKey)
                    break;
                entry = entry->pNext;
                if (entry != nullptr && entry != table->pTerminator)
                    continue;
                goto done;
            }
            found = entry;
        }
    }
done:
    bool result = found != nullptr;
    if (result)
        *aValue = found->Value;
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSNavmeshInfo_uint

// @f4 0x142517780  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSNavmeshInfo_uint {
// BSTScatterTableEntry<BSNavmeshInfo*, uint>: one slot of the hash table.
struct BSNavmeshInfoUintEntry {
    void* key;
    uint32_t value;
    BSNavmeshInfoUintEntry* next;
};

// BSTScatterTableKernel for keys BSNavmeshInfo* and values uint: the counts of a hash table.
struct BSNavmeshInfoUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSNavmeshInfoUintEntry* GetNewEntry(BSNavmeshInfoUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSNavmeshInfoUintEntry* BSNavmeshInfoUintEntryKernel::GetNewEntry(BSNavmeshInfoUintEntry* apTable)
{
    BSNavmeshInfoUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSNavmeshInfo_uint

// @f4 0x142517870  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSNavmeshInfo_uint {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSNavmeshInfo_uint()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSNavmeshInfo_uint

// @f4 0x142517880  bscore/BSTArray.inl:367
struct Object
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_QAllocSize(const Object* object)
{
    return object->value;
}

// @f4 0x142517890  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_BSNavmeshInfo_unsigned_int_QKey(void* value)
{
    return value;
}

// @f4 0x1425178a0  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_BSNavmeshInfo_uint {
void* BSTScatterTableEntry_QKey_BSNavmeshInfo_uint(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BSNavmeshInfo_uint

// @f4 0x1425178b0  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_BSNavmeshInfo_uint {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_BSNavmeshInfo_uint(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_BSNavmeshInfo_uint

// @f4 0x1425178c0  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_BSNavmeshInfo_uint {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BSNavmeshInfo_uint

// @f4 0x1425178d0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSNavmeshInfo_uint {
extern char BSTScatterTableKernel_deadbeef_BSNavmeshInfo_uint;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSNavmeshInfo_uint() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSNavmeshInfo_uint() const
{
    return &BSTScatterTableKernel_deadbeef_BSNavmeshInfo_uint;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSNavmeshInfo_uint

// @f4 0x1425178e0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BSNavmeshInfo_unsigned_int_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_BSNavmeshInfo_unsigned_int_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSNavmeshInfo_unsigned_int_QValue

// @f4 0x1425178f0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSNavmeshInfo_uint {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSNavmeshInfo_uint(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSNavmeshInfo_uint

// @f4 0x142517a20  bspathfinding/bspathingstreamhelper.h:239
namespace ns_BSPathingStream_Trait_Read_BSTArray_BSNavmeshInfo {
// A source object whose vtable supplies the number of items to collect.  src: vtable slot +0x20
struct BSPathingStreamRead {
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void GetItemCount(uint32_t* count) = 0;
};

// A pointer array whose elements are handed to the collector one by one.
struct ItemArray {
    void** items;
};

void BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Read(BSPathingStreamRead* self, void** item);
void BSTArray_SetSize_BSNavmeshInfo(ItemArray* array, uint32_t count);

// src: reasoned from the call graph -- gathers item pointers from a source into an array.
bool CollectItemPointers(BSPathingStreamRead* self, ItemArray* arRetVal)
{
    uint32_t count;
    self->GetItemCount(&count);
    BSTArray_SetSize_BSNavmeshInfo(arRetVal, count);
    for (uint32_t i = 0; i < count; ++i)
        BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Read(self, &arRetVal->items[i]);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Read_BSTArray_BSNavmeshInfo

// @f4 0x142517a90  bspathfinding/bspathingstreamhelper.h:239
namespace ns_BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Read_BSPrecomputedNavmeshInfoPath_2 {
class BSNavmeshInfo;

class BSNavmeshInfoMap
{
public:
    virtual void Dummy0();
    virtual void GetNavMeshInfoFixID();
    virtual const BSNavmeshInfo* GetInfo(uint32_t auiID);
};

extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;     // BSNavmeshInfoMap::pInstanceS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);
    T* GetData() const { return (T*)this->data; }
};

class BSPathingStreamRead
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void ReadUInt(uint32_t& arValue);           // 0x20
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void ReadForm(uint32_t& arValue);           // 0x60
};

struct BSPathingStream
{
    template <class T> struct Trait;
};

template <>
struct BSPathingStream::Trait<BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator> >
{
    static bool Read(BSPathingStreamRead& arStream, BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>& arRetVal);
};

// src: PC_PDB_2019 0x142517a90
bool BSPathingStream::Trait<BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator> >::Read(BSPathingStreamRead& arStream, BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>& arRetVal)
{
    uint32_t isize;
    arStream.ReadUInt(isize);
    arRetVal.SetSize(isize);
    for (uint32_t i = 0; i < isize; i++)
    {
        const BSNavmeshInfo** slot = &arRetVal.GetData()[i];
        uint32_t id = 0;
        arStream.ReadForm(id);
        if (id)
            *slot = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->GetInfo(id);
        else
            *slot = 0;
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Read_BSPrecomputedNavmeshInfoPath_2

// @f4 0x142517b30  bspathfinding/bspathingstreamhelper.h:289
namespace ns_BSPathingStream_Trait_Read_BSNavmeshInfo_uint {
class BSNavmeshInfo;
extern void BSCRC32_GenerateCRC_uint64(unsigned *, const BSNavmeshInfo *, unsigned);
template <class T> struct NavInfoTable {
  struct Entry {
    const BSNavmeshInfo *key;
    T value;
    Entry *next;
    Entry(const BSNavmeshInfo *source, const T &data, Entry *link)
        : key(source), value(data), next(link) {}
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *getFree(Entry *cells) {
    Entry *slot = 0;
    unsigned remaining = freeCount;
    if (remaining) {
      do {
        freeIndex = (freeIndex - 1) & (capacity - 1);
        Entry *entry = cells + freeIndex;
        if (!entry->next)
          slot = entry;
      } while (!slot);
      freeCount = remaining - 1;
    }
    return slot;
  }
  bool updateExisting(Entry *entry, const BSNavmeshInfo *key, T value) {
    do {
      if (entry->key == key) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
};

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void ReadByte();
  virtual void ReadShort();
  virtual void ReadInt();
  virtual void ReadUnsigned(unsigned &);
  virtual void ReadFloat();
  virtual void ReadVector();
  virtual void ReadString();
  virtual void ReadValue8();
  virtual void ReadValue9();
  virtual void ReadValue10();
  virtual void ReadValue11();
  virtual void ReadFormID(unsigned &);
};
class BSNavmeshInfoMap {
public:
  virtual ~BSNavmeshInfoMap();
  virtual void Clear();
  virtual const BSNavmeshInfo *Get(unsigned id);
};
extern BSNavmeshInfoMap *BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
struct BSTDefaultScatterTable {};
template <class K, class V, class Policy> class BSTHashMap {
public:
  void *policy;
  NavInfoTable<V> table;
};
class BSPathingStream {
public:
  template <class T> class Trait;
};
typedef BSTHashMap<const BSNavmeshInfo *, unsigned, BSTDefaultScatterTable>
    NavInfoMap;
template <> class BSPathingStream::Trait<NavInfoMap> {
public:
  static bool Read(BSPathingStreamRead &arStream, NavInfoMap &arRetVal);
};
extern void BSTScatterTableKernel_NoOpFunctor_BSNavmeshInfo_uint(const BSNavmeshInfo *const &, const unsigned &);
extern void BSTScatterTableBase_Rehash_BSNavmeshInfo_uint(NavInfoTable<unsigned> *);

// src: PC_PDB_2019 0x142517b30
bool BSPathingStream::Trait<NavInfoMap>::Read(BSPathingStreamRead &arStream,
                                              NavInfoMap &arRetVal) {
  NavInfoTable<unsigned> &map = arRetVal.table;
  typedef NavInfoTable<unsigned>::Entry Entry;
  Entry *entry = map.entries;
  if (entry) {
    for (unsigned remaining = map.capacity; remaining--; ++entry) {
      if (entry->next) {
        BSTScatterTableKernel_NoOpFunctor_BSNavmeshInfo_uint(entry->key, entry->value);
        entry->next = 0;
      }
    }
  } else {
    map.capacity = 0;
  }
  map.freeIndex = map.freeCount = map.capacity;
  unsigned isize;
  arStream.ReadUnsigned(isize);
  for (unsigned i = 0; i < isize; ++i) {
    unsigned id = 0;
    arStream.ReadFormID(id);
    const BSNavmeshInfo *key = id ? BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->Get(id) : 0;
    unsigned val;
    arStream.ReadUnsigned(val);
    unsigned firstHash;
    BSCRC32_GenerateCRC_uint64(&firstHash, key, 0);
    const unsigned hash = firstHash;

    for (;;) {
      Entry *cells = map.entries;
      if (cells) {
        const unsigned mask = map.capacity - 1;
        Entry *entry = cells + (size_t(hash) & mask);
        if (!entry->next) {
          new (entry) Entry(key, val, map.sentinel);
          --map.freeCount;
          break;
        }
        if (map.updateExisting(entry, key, val))
          break;
        Entry *slot = map.getFree(cells);
        if (slot) {
          unsigned homeHash;
          BSCRC32_GenerateCRC_uint64(&homeHash, entry->key, 0);
          Entry *home = cells + (size_t(homeHash) & (map.capacity - 1));
          if (entry == home) {
            new (slot) Entry(key, val, entry->next);
            entry->next = slot;
          } else {
            while (home->next != entry)
              home = home->next;
            memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
            home->next = slot;
            new (entry) Entry(key, val, map.sentinel);
          }

          break;
        }
      }
      BSTScatterTableBase_Rehash_BSNavmeshInfo_uint(&map);
    }
  }
  return true;
}
}   // namespace ns_BSPathingStream_Trait_Read_BSNavmeshInfo_uint

// @f4 0x142517da0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSNavmeshInfo_uint {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSNavmeshInfo_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSNavmeshInfo_uint(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSNavmeshInfo_BSTScatterTableHeapAllocator(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSNavmeshInfo_uint

// @f4 0x142517eb0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSNavmeshInfo {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSNavmeshInfo(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSNavmeshInfo(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_BSNavmeshInfo

// @f4 0x142517ef0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_SetAllocSize_BSPrecomputedNavmeshInfoPath {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_SetAllocSize_BSPrecomputedNavmeshInfoPath(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_SetAllocSize_BSPrecomputedNavmeshInfoPath(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_SetAllocSize_BSPrecomputedNavmeshInfoPath

// @f4 0x142517f40  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSNavmeshInfo_BSTScatterTableHeapAllocator {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSNavmeshInfo_uint(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSNavmeshInfo_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSNavmeshInfo_uint(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSNavmeshInfo_BSTScatterTableHeapAllocator

// @f4 0x142518090  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSNavmeshInfo_uint_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSNavmeshInfo_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSNavmeshInfo_uint(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSNavmeshInfo_uint_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSNavmeshInfo_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSNavmeshInfo_uint(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSNavmeshInfo_uint_BSTScatterTableHeapAllocator

// @f4 0x142518120  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BSNavmeshInfo {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize_BSNavmeshInfo(PointerArray* array, uint32_t aiNewSize)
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
}   // namespace ns_BSTArray_SetSize_BSNavmeshInfo

// @f4 0x1425181b0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_SetSize_BSPrecomputedNavmeshInfoPath {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t size;
};

bool BSTArrayHeapAllocator_Allocate(PointerArray* array, uint32_t capacity, uint32_t entrySize);
bool BSTArrayHeapAllocator_Reallocate(PointerArray* array, uint32_t capacity, uint32_t size,
                  uint32_t start, uint32_t offset, uint32_t entrySize);

bool BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_SetSize_BSPrecomputedNavmeshInfoPath(PointerArray* array, uint32_t aiNewSize)
{
    const uint32_t entrySize = sizeof(*array->entries);
    bool success = true;
    if (!aiNewSize)
    {
        if (array->entries)
            array->size = aiNewSize;
    }
    else
    {
        const uint32_t size = array->size;
        if (aiNewSize == size)
        {
            success = aiNewSize == size;
        }
        else if (aiNewSize > array->capacity)
        {
            if (!array->capacity)
                success = BSTArrayHeapAllocator_Allocate(array, aiNewSize, entrySize);
            else
                success = BSTArrayHeapAllocator_Reallocate(array, aiNewSize, size, 0, 0, entrySize);
        }
    }
    if (success)
        array->size = aiNewSize;
    return success;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_SetSize_BSPrecomputedNavmeshInfoPath

// @f4 0x142518270  bspathfinding/BSPrecomputedNavmeshInfoPath.cpp:240
namespace ns_BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath {
struct Array : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

void BSTArrayHeapAllocator_ctor(void* allocator) throw();
void BSTArrayBase_ctor(void* base) throw();
void BSTArrayBase_dtor(void* base) throw();
void BSTArrayHeapAllocator_dtor(void* allocator) throw();

struct Item
{
    uint32_t id;
};

class BSPathingStreamWrite
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Reserve(uint32_t count);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void Add(uint32_t id);
};

void BSPathingStreamWrite_Write_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator(BSPathingStreamWrite* self, void* source) throw();

bool BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath(BSPathingStreamWrite* arStream, void** arVal)
{
    void* src = *arVal;
    bool result = src != 0;
    if (result) {
        BSPathingStreamWrite_Write_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator(arStream, src);
        return result;
    }
    result = src != 0;
    Array dummy;
    BSTArrayHeapAllocator_ctor(&dummy);
    BSTArrayBase_ctor(&dummy.base);
    uint32_t count = dummy.base.size;
    arStream->Reserve(count);
    for (uint32_t i = 0; i < count; ++i) {
        Item* item = ((Item**)dummy.data)[i];
        uint32_t id = 0;
        if (item)
            id = item->id;
        arStream->Add(id);
    }
    if (dummy.data) {
        dummy.Deallocate();
        dummy.base.size = 0;
    }
    BSTArrayBase_dtor(&dummy.base);
    BSTArrayHeapAllocator_dtor(&dummy);
    return result;
}
}   // namespace ns_BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath

// @f4 0x142518350  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_Write_BSTArray_BSNavmeshInfo {
struct BSPathingStreamWrite
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020(uint32_t count) = 0;
};

struct ItemList
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath(BSPathingStreamWrite* object, void* entry);

bool BSPathingStream_Trait_Write_BSTArray_BSNavmeshInfo(BSPathingStreamWrite* arStream, ItemList* arVal)
{
    uint32_t count = arVal->count;
    arStream->unknown020(count);
    for (uint32_t i = 0; i < count; ++i)
        BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath(arStream, &arVal->entries[i]);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Write_BSTArray_BSNavmeshInfo

// @f4 0x1425183b0  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath_2 {
// An object identified by the number in its first field.
struct IdentifiedItem {
    uint32_t id;
};

// An array of item pointers, laid out as the engine's dynamic array.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    IdentifiedItem* operator[](uint32_t index) const { return static_cast<IdentifiedItem**>(data)[index]; }
};

class BSPathingStreamWrite {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void WriteCount(uint32_t count);
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void WriteId(uint32_t id);

    bool BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath_2(const ItemArray& items);
};

// Writes the array: its count, then the id of every item (0 for a missing one). Always returns true.
bool BSPathingStreamWrite::BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath_2(const ItemArray& arVal)
{
    uint32_t count = arVal.size;
    WriteCount(count);
    for (uint32_t i = 0; i < count; ++i) {
        IdentifiedItem* item = arVal[i];
        uint32_t id = 0;
        if (item) {
            id = item->id;
        }
        WriteId(id);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath_2

// @f4 0x142518420  bspathfinding/bspathingstreamhelper.h:272
namespace ns_BSPathingStream_Trait_Write_BSNavmeshInfo_uint {

struct BSTDefaultScatterTable
{
};

struct BSTScatterTableEntry
{
    const BSNavmeshInfo* Key;
    unsigned int Value;
    BSTScatterTableEntry* pNext;
};

template <typename Key, typename Value, typename Scatter>
struct BSTHashMap
{
    char pad0[0xc];                  // +0
    unsigned int uiSize;             // +0xc
    unsigned int uiFree;             // +0x10
    char pad14[0x14];                // +0x14
    BSTScatterTableEntry* pTable;    // +0x28
};

struct BSPathingStreamWrite
{
    virtual void f0() = 0;
    virtual void f1() = 0;
    virtual void f2() = 0;
    virtual void f3() = 0;
    virtual void DoWrite_5(unsigned int a) = 0; // slot 4, +0x20
    virtual void f5() = 0;
    virtual void f6() = 0;
    virtual void f7() = 0;
    virtual void f8() = 0;
    virtual void f9() = 0;
    virtual void f10() = 0;
    virtual void DoWriteNumericID(unsigned int a) = 0; // slot 11, +0x58
};

struct BSPathingStream
{
    template <typename T>
    struct Trait
    {
        static bool Write(BSPathingStreamWrite& arStream, const T& arVal);
    };
};

static inline bool IsEmpty(const BSTScatterTableEntry* cur, const BSTScatterTableEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

// src: PC_PDB_2019 0x142518420
bool BSPathingStream::Trait<BSTHashMap<BSNavmeshInfo const*, unsigned int, BSTDefaultScatterTable> >::Write(
    BSPathingStreamWrite& arStream,
    const BSTHashMap<BSNavmeshInfo const*, unsigned int, BSTDefaultScatterTable>& arVal)
{
    arStream.DoWrite_5(arVal.uiSize - arVal.uiFree);

    BSTScatterTableEntry* v5 = nullptr;
    BSTScatterTableEntry* v6 = nullptr;
    if (arVal.pTable != nullptr)
    {
        v5 = arVal.pTable;
        v6 = &arVal.pTable[arVal.uiSize];
        while (IsEmpty(v5, v6))
            ++v5;
    }

    while (v5 != (arVal.pTable != nullptr ? &arVal.pTable[arVal.uiSize] : nullptr))
    {
        const BSNavmeshInfo* Key = nullptr;
        unsigned int Value = 0;
        if (v5 != nullptr)
        {
            Key = v5->Key;
            Value = v5->Value;
        }
        unsigned int NavMeshID = 0;
        if (Key != nullptr)
            NavMeshID = Key->NavMeshID;
        arStream.DoWriteNumericID(NavMeshID);
        arStream.DoWrite_5(Value);
        do
            ++v5;
        while (v5 < v6 && v5->pNext == nullptr);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Write_BSNavmeshInfo_uint
