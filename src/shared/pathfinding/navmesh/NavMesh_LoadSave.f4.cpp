// Functions of shared/pathfinding/navmesh/NavMesh_LoadSave in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "Setting.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include <new>
#include "shared/TESChildCell.h"
#include "TESForm.h"

// @f4 0x140749f80  shared/pathfinding/navmesh/NavMesh_LoadSave.cpp:464
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_NavMesh_InitItemImpl {
#define BSTARRAY_SPECIAL_MEMBERS

class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* pScrapHeap;   // name is a guess
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            this->Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& left, const T& right) const
    {
        if (left > right)
            return 1;
        if (right > left)
            return -1;
        return 0;
    }
};

template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);


class NavMeshInfoMap : public TESForm {};

class TES
{
public:
    NavMeshInfoMap* GetNavMeshInfoMap();
};
extern TES* tes_2;   // the TES singleton


struct NavMeshWarningData
{
    uint32_t uiUnknown00;        // meaning unknown
    uint16_t usTriangleA;        // name is a guess: a triangle index added to the delete list
    uint16_t usTriangleB;        // name is a guess: a triangle index added to the delete list
    uint64_t uiUnknown08;        // meaning unknown
};

class BSNavmeshCoverEdge
{
public:
    uint16_t usVertexA;   // name is a guess: tested against the vertex count
    uint16_t usVertexB;   // name is a guess: tested against the vertex count
    uint32_t uiFlags;     // name is a guess
};

struct BSNavmeshVertex;
struct BSNavmeshTriangle
{
    uint16_t vertices[3], edges[3];   // names are a guess: triangle corner and edge indices
    float uiUnknown0C;                // meaning unknown
    uint32_t flags;                   // name is a guess
    uint8_t uiUnknown14;              // meaning unknown
};

extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK;   // cover edge flag (meaning is a guess): first vertex index not used
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask;   // cover edge flag (meaning is a guess): second vertex index not used
extern const uint32_t NAVMESH_COVER_EDGE_HAS_COVER_MASK_NavMesh_LoadSave[3];   // cover edge "has cover" mask, one per triangle edge

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    uint16_t QCoverEdgeCount() const;
    const BSNavmeshCoverEdge& QCoverEdge(uint16_t ausIndex) const;
    uint16_t GetCoverIndexForEdge(uint16_t ausTriangle, int aiEdge) const;

    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
};

extern SettingT<INISettingCollection> bINIGlobalNavMeshCheck;
extern SettingT<INISettingCollection> bINIGlobalNavMeshCheckDeleteWarningTriangles;

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
public:
    virtual void InitItemImpl();
    void ClearNavMesh(bool, bool);
    bool CheckNavMesh(bool, BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>*);
    void DeleteTriangle(uint16_t);
    void ClearCoverData(bool);
};

template <class T, class Functor, class Allocator>
uint32_t ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, uint32_t auiLow,
                                 uint32_t auiHigh)
{
    uint32_t left = auiLow;
    uint32_t right = auiHigh;
    const T& pivot = arArray[auiLow];
    while (left < right)
    {
        while (left < right && arFunctor(arArray[right], pivot) > 0)
            --right;
        while (left < right && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < right)
        {
            T& leftItem = arArray[left];
            T& rightItem = arArray[right];
            T temp = leftItem;
            leftItem = rightItem;
            rightItem = temp;
        }
    }
    T& lowItem = arArray[auiLow];
    T& rightItem = arArray[right];
    T temp = lowItem;
    lowItem = rightItem;
    rightItem = temp;
    return right;
}

template <class T, class Functor, class Allocator>
void ArrayQuickSortRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, uint32_t auiLow,
                             uint32_t auiHigh)
{
    if (auiLow < auiHigh)
    {
        uint32_t pivot = ArrayPartitionRecursive(arArray, arFunctor, auiLow, auiHigh);
        if (pivot > 0)
            ArrayQuickSortRecursive(arArray, arFunctor, auiLow, pivot - 1);
        if (pivot < arArray.size - 1)
            ArrayQuickSortRecursive(arArray, arFunctor, pivot + 1, auiHigh);
    }
}

template <class T, class Functor, class Allocator>
void ArrayQuickSort(BSTArray<T, Allocator>& arArray, const Functor& arFunctor)
{
    if (arArray.size > 1)
        ArrayQuickSortRecursive(arArray, arFunctor, 0, arArray.size - 1);
}

// src: PC_PDB_2019 0x140749f80
void NavMesh::InitItemImpl()
{
    // form flag bit 5: deleted, bit 1: altered (meaning is a guess)
    if (static_cast<bool>((iFormFlags >> 5) & 1))
    {
        bool altered = static_cast<bool>((tes_2->GetNavMeshInfoMap()->iFormFlags >> 1) & 1);
        ClearNavMesh(false, true);
        tes_2->GetNavMeshInfoMap()->SetAltered(altered);
    }

    if (!static_cast<bool>((iFormFlags >> 5) & 1))
    {
        if (bINIGlobalNavMeshCheck.uValue.b)
        {
            BSTArray<NavMeshWarningData, BSTArrayHeapAllocator> warningTriangles;
            CheckNavMesh(true, &warningTriangles);
            if (bINIGlobalNavMeshCheckDeleteWarningTriangles.uValue.b && warningTriangles.size)
            {
                BSTArray<uint16_t, BSScrapArrayAllocator> deleteTriangles;
                for (uint32_t i = 0; i < warningTriangles.size; ++i)
                {
                    if (warningTriangles[i].usTriangleA != 0xffff)
                        AddUnique(deleteTriangles, warningTriangles[i].usTriangleA);
                    if (warningTriangles[i].usTriangleB != 0xffff)
                        AddUnique(deleteTriangles, warningTriangles[i].usTriangleB);
                }
                ArrayQuickSort(deleteTriangles, ArrayQuickSortFunctor<uint16_t>());
                // highest index first, so the indices still to delete stay valid
                for (int i = deleteTriangles.size - 1; i != -1; --i)
                    DeleteTriangle(deleteTriangles[i]);
                SetAltered(true);
            }
        }
        else if (static_cast<bool>((iFormFlags >> 1) & 1))
        {
            CheckNavMesh(false, 0);
        }
    }

    bool valid = true;
    for (uint16_t i = 0; i < QCoverEdgeCount() && valid; ++i)
    {
        const BSNavmeshCoverEdge& edge = QCoverEdge(i);
        uint16_t vertexA = (edge.uiFlags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK) ? 0xffff : edge.usVertexA;
        uint16_t vertexB = (edge.uiFlags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask) ? 0xffff : edge.usVertexB;
        valid = (vertexA < Vertices.size || vertexA == 0xffff) && (vertexB < Vertices.size || vertexB == 0xffff);
    }

    for (uint16_t i = 0; i < Triangles.size && valid; ++i)
    {
        BSNavmeshTriangle& triangle = Triangles[i];
        for (uint32_t j = 0; j < 3 && valid; ++j)
            if ((triangle.flags & NAVMESH_COVER_EDGE_HAS_COVER_MASK_NavMesh_LoadSave[j]) > 0 && GetCoverIndexForEdge(i, j) >= QCoverEdgeCount())
                valid = false;
            else
                valid = true;
    }

    if (!valid)
        ClearCoverData(false);
}
}   // namespace ns_NavMesh_InitItemImpl
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14074a430  shared/pathfinding/navmesh/NavMesh_LoadSave.cpp:270
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class TESFile {
  public:
    bool GetChunkData(void *apData, unsigned auiMaxSize); // 0x1401317f0
    char fileState[0x2b8];
    unsigned uiChunkSize;
};

extern void TESForm_AddCompileIndex(unsigned &aiID, TESFile *apFile);

namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue); // 0x141b107a0
}

typedef BSTArray<unsigned short, BSTArrayHeapAllocator> UShortArray;

// Resize the array after reading the 16-bit element count.
static __forceinline void Resize(UShortArray &array, unsigned count) {
    if (!count) {
        if (array.data)
            array.size = 0;
    } else if (count != array.size && count > array.capacity) {
        bool ok;
        if (array.capacity == 0)
            ok = array.Allocate(count, sizeof(unsigned short));
        else
            ok = array.Reallocate(count, array.size, 0, 0, sizeof(unsigned short));
        if (!ok)
            return;
    }
    array.size = count;
}

struct PrecutEntry {
    unsigned key;
    UShortArray *value;
    PrecutEntry *next;
    void Init(unsigned id, UShortArray *array, PrecutEntry *link) {
        key = id;
        value = array;
        next = link;
    }
};

struct PrecutTable {
    unsigned traits, capacity, freeCount, lastFree;
    PrecutEntry *sentinel;
    void *allocator;
    PrecutEntry *entries;

    static unsigned Hash(const unsigned &key) {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

// BSTHashMap passes the scatter table to the cleanup and rehash calls
// after the leading pointer. Only this specialization is needed here.
struct PrecutMap {
    void *hashPolicy;
    PrecutTable table;
};

// The deletion callback has an address but no stored state.
struct DeleteValues {};
extern void BSTScatterTableBase_ForEachImpl_lambda_fef6a1d2(PrecutTable *table, const DeleteValues &);
extern void BSTScatterTableKernel_NoOpFunctor_BSTArray_ushort(const unsigned &key,
                          UShortArray *const &value); // BSTScatterTableKernel::NoOpFunctor
extern void BSTScatterTableBase_Rehash_BSTArray_ushort(PrecutTable *table);        // BSTScatterTableBase::Rehash

// src: PC_PDB_2019 0x14074a430
void LoadPrecutMap(TESFile *apFile, PrecutMap &arOUTPrecuts) {
    PrecutTable &table = arOUTPrecuts.table;
    {
        DeleteValues deleter;
        BSTScatterTableBase_ForEachImpl_lambda_fef6a1d2(&table, deleter);
    }
    if (PrecutEntry *entry = table.entries) {
        unsigned remaining = table.capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_BSTArray_ushort(entry->key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        PrecutEntry *toFree = table.entries;
        MemoryManager::Instance().Deallocate(toFree, false);
        table.entries = 0;
        table.capacity = 0;
    } else {
        table.capacity = 0;
    }
    table.freeCount = 0;
    table.lastFree = 0;

    unsigned size = apFile->uiChunkSize;
    MemoryManager::AutoScrapBuffer autoBuffer(size, 8);
    char *pointer = static_cast<char *>(autoBuffer.pPtr);
    apFile->GetChunkData(pointer, size);
    char *end = pointer + size;
    while (pointer < end) {
        unsigned formID = *reinterpret_cast<unsigned *>(pointer);
        pointer += sizeof(formID);
        TESForm_AddCompileIndex(formID, apFile);
        unsigned short count = *reinterpret_cast<unsigned short *>(pointer);
        pointer += sizeof(count);
        void *memory = MemoryManager::Instance().Allocate(sizeof(UShortArray), 0, false);
        UShortArray *array = memory ? new (memory) UShortArray : 0;
        unsigned hash = PrecutTable::Hash(formID);
        for (;;) {
            PrecutEntry *entries = table.entries;
            if (entries) {
                unsigned mask = table.capacity - 1;
                PrecutEntry *target = &entries[(table.capacity - 1) & hash];
                if (!target->next) {
                    target->Init(formID, array, table.sentinel);
                    --table.freeCount;
                    // Empty buckets jump directly to the shared array read.
                    goto inserted;
                }
                PrecutEntry *entry = target;
                do {
                    if (entry->key == formID) {
                        entry->value = array;
                        // A replacement exits both the chain walk and the rehash loop.
                        goto inserted;
                    }
                    entry = entry->next;
                } while (entry != table.sentinel);
                PrecutEntry *fresh = 0;
                unsigned freeCount = table.freeCount;
                if (freeCount) {
                    while (!fresh) {
                        table.lastFree = (table.lastFree - 1) & mask;
                        PrecutEntry *probe = &entries[table.lastFree];
                        if (!probe->next)
                            fresh = probe;
                    }
                    table.freeCount = freeCount - 1;
                    PrecutEntry *home = &entries[PrecutTable::Hash(target->key) & (table.capacity - 1)];
                    if (target == home) {
                        fresh->Init(formID, array, target->next);
                        target->next = fresh;
                    } else {
                        while (home->next != target)
                            home = home->next;
                        memcpy_s(fresh, sizeof(*fresh), target, sizeof(*target));
                        home->next = fresh;
                        target->Init(formID, array, table.sentinel);
                    }
                    // Both insertion cases skip rehash and read the array.
                    goto inserted;
                }
            }
            BSTScatterTableBase_Rehash_BSTArray_ushort(&table);
        }
    inserted:
        if (count) {
            Resize(*array, count);
            unsigned bytes = count * 2u;
            memcpy_s(array->data, bytes, pointer, bytes);
            pointer += bytes;
        }
    }
}
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142a649a0  shared/pathfinding/navmesh/NavMesh_LoadSave.cpp:48
namespace ns_init_bINIGlobalNavMeshCheck {
// src: PC_PDB_2019 0x142a649a0: bINIGlobalNavMeshCheck. One definition, two functions: its dynamic initializer 0x142a649a0 and its atexit
// destructor 0x142bbda30.
SettingT<INISettingCollection> bINIGlobalNavMeshCheck("bGlobalNavMeshCheck:NavMeshGeneration", false);
}   // namespace ns_init_bINIGlobalNavMeshCheck

// @f4 0x142a64a00  shared/pathfinding/navmesh/NavMesh_LoadSave.cpp:49
namespace ns_init_bINIGlobalNavMeshCheckDeleteWarningTriangles {
// src: PC_PDB_2019 0x142a64a00: bINIGlobalNavMeshCheckDeleteWarningTriangles. One definition, two functions: its dynamic initializer 0x142a64a00 and its atexit
// destructor 0x142bbda70.
SettingT<INISettingCollection> bINIGlobalNavMeshCheckDeleteWarningTriangles("bGlobalNavMeshCheckDeleteWarningTriangles:NavMeshGeneration", false);
}   // namespace ns_init_bINIGlobalNavMeshCheckDeleteWarningTriangles

// @f4 0x142bbda30
namespace ns_atexit_bINIGlobalNavMeshCheck {
// src: PC_PDB_2019 0x142a649a0: bINIGlobalNavMeshCheck. One definition, two functions: its dynamic initializer 0x142a649a0 and its atexit
// destructor 0x142bbda30.
SettingT<INISettingCollection> bINIGlobalNavMeshCheck("bGlobalNavMeshCheck:NavMeshGeneration", false);
}   // namespace ns_atexit_bINIGlobalNavMeshCheck

// @f4 0x142bbda70
// src: PC_PDB_2019 0x142a64a00: bINIGlobalNavMeshCheckDeleteWarningTriangles. One definition, two functions: its dynamic initializer 0x142a64a00 and its atexit
// destructor 0x142bbda70.
SettingT<INISettingCollection> bINIGlobalNavMeshCheckDeleteWarningTriangles("bGlobalNavMeshCheckDeleteWarningTriangles:NavMeshGeneration", false);
