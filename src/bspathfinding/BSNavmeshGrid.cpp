// Functions of bspathfinding/BSNavmeshGrid in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <algorithm>
#include <cstdint>
#include <new>
#include <string.h>

// @f4 0x14250c330  bspathfinding/BSNavmeshGrid.cpp:29
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFieldsCAnd0And28(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 12) = 0x7f7fffff;
    *reinterpret_cast<uint32_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    return fields;
}

// @f4 0x14250c350  bspathfinding/BSNavmeshGrid.cpp:36
namespace ns_BSNavmeshGrid_Clear {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, unsigned* state) throw();
void BSTArrayBase_dtor(void* base) throw();
void BSTArrayHeapAllocator_dtor(void* allocator) throw();
void BSTArrayHeapAllocator_Deallocate(void* allocator) throw();

struct Bucket : BSTArrayHeapAllocator, BSTArrayBase
{
    void destroy() throw()
    {
        if (data)
        {
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(static_cast<BSTArrayBase*>(this));
        BSTArrayHeapAllocator_dtor(this);
    }
};

class BSNavmeshGrid
{
public:
    unsigned iGridSize;              // 0x00
    float fColumnSectionLen;         // 0x04
    float fRowSectionLen;            // 0x08
    NiPoint3 GridBoundsMin;          // 0x0c
    NiPoint3 GridBoundsMax;          // 0x18
    Bucket* GridData;                // 0x28

    void Clear();  // src: PC_PDB_2019 0x14250c350
};

void BSNavmeshGrid::Clear()
{
    Bucket* b = GridData;
    if (b)
    {
        void* block = (char*)b - 8;
        int n = *(int*)block;
        Bucket* slot = b + n;
        while (--n >= 0)
        {
            --slot;
            slot->destroy();
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)->Deallocate(block, false);
        GridData = 0;
    }
    iGridSize = 0;
    *(unsigned*)&GridBoundsMin.x = 0x7f7fffff;
}
}   // namespace ns_BSNavmeshGrid_Clear

// @f4 0x14250c510  bspathfinding/BSNavmeshGrid.cpp:173
void BSNavmeshGrid_DoGetTriangleDataForAABB_BSTArrayHeapAllocator();

void BSNavmeshGrid_GetTriangleDataForAABB_BSTArray(void)
{
    BSNavmeshGrid_DoGetTriangleDataForAABB_BSTArrayHeapAllocator();
    return;
}

// @f4 0x14250c520  bspathfinding/BSNavmeshGrid.cpp:183
void BSNavmeshGrid_DoGetTriangleDataForAABB_BSScrapArrayAllocator();

void BSNavmeshGrid_GetTriangleDataForAABB_BSScrapArray(void)
{
    BSNavmeshGrid_DoGetTriangleDataForAABB_BSScrapArrayAllocator();
    return;
}

// @f4 0x14250c8c0  bspathfinding/BSNavmeshGrid.cpp:293
namespace ns_BSNavmeshGrid_IsTriangleInGridCell_2 {
// BSTArray<unsigned short, BSTArrayHeapAllocator> — layout from matched functions
class BSTArray_unsigned_short :
    public BSTArrayHeapAllocator,
    public BSTArrayBase
{
};

// src: PDB 1.10.155 (NiPoint3 = 3 floats, 12 bytes each)
class BSNavmeshGrid
{
public:
    unsigned int iGridSize;            // 00
    float fColumnSectionLen;           // 04
    float fRowSectionLen;              // 08
    char pad_0C[0x1C];                 // 0C
    BSTArray_unsigned_short* GridData; // 28
public:
    bool IsTriangleInGridCell(unsigned short aiTriangle, unsigned int aiIndex);
};

// BSNavmeshGrid::IsTriangleInGridCell  // src: PDB 1.10.155
bool BSNavmeshGrid::IsTriangleInGridCell(unsigned short aiTriangle, unsigned int aiIndex)
{
    BSTArray_unsigned_short* pArray = &GridData[aiIndex];
    int iFound = -1;
    uint32_t iSize = pArray->size;
    uint32_t i = 0;
    if (iSize == 0)
        goto done;
    __int64 byteOffset = 0;
scan:
    if (iFound != -1)
        goto done;
    if (*((unsigned short*)((char*)pArray->data + byteOffset)) == aiTriangle)
        iFound = (int)i;
    ++i;
    byteOffset += 2;
    if (i < iSize)
        goto scan;
done:
    return iFound != -1;
}
}   // namespace ns_BSNavmeshGrid_IsTriangleInGridCell_2

// @f4 0x14250c920  bspathfinding/BSNavmeshGrid.cpp:247
struct Vec3
{
    float x, y, z;
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct GridMap
{
    float pad0;
    float scaleX;
    float scaleY;
    float offsetX;
    float offsetY;
    float height;

    Vec3 BSNavmeshGrid_GetGridPosition(uint32_t x, uint32_t y) const;
};

Vec3 GridMap::BSNavmeshGrid_GetGridPosition(uint32_t x, uint32_t y) const
{
    return Vec3((float)x * scaleX + offsetX, (float)y * scaleY + offsetY, height);
}

// @f4 0x14250caf0  bspathfinding/BSNavmeshGrid.cpp:302
namespace ns_BSNavmeshGrid_Write {
struct BSPathingStreamWrite;
struct BSNavmeshGrid;

struct BSPathingStreamWrite
{
    virtual void vf0();
    virtual void* vf1(float);
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(int) throw();
    virtual void vf5();
    virtual void* vf6(int) throw();
};

struct BSNavmeshGrid
{
    uint32_t iGridSize;
    float fColumnSectionLen;
    float fRowSectionLen;
    float GridBoundsMin_x;
    float GridBoundsMin_y;
    float GridBoundsMin_z;
    float GridBoundsMax_x;
    float GridBoundsMax_y;
    float GridBoundsMax_z;
    uint8_t pad24[4];
    void BSNavmeshGrid_Write(BSPathingStreamWrite* __restrict apArg2);
    void* __restrict m28;
};

void BSNavmeshGrid::BSNavmeshGrid_Write(BSPathingStreamWrite* arStream)
{
    arStream->vf4((&this->iGridSize)[0]);
    arStream->vf1((&this->fColumnSectionLen)[0]);
    arStream->vf1(this->fRowSectionLen);
    arStream->vf1(((&this->GridBoundsMin_x)[0]));
    auto t2 = this->GridBoundsMin_y;
    arStream->vf1(t2);
    arStream->vf1((&this->GridBoundsMin_z)[0]);
    arStream->vf1(this->GridBoundsMax_x);
    arStream->vf1(this->GridBoundsMax_y);
    arStream->vf1(this->GridBoundsMax_z);
    if ((this->iGridSize * this->iGridSize) != 0)
    {
        int32_t r14;
        r14 = 0;
        unsigned __int64 r15 = (unsigned int)(this->iGridSize * this->iGridSize);
        void* rbp;
        do
        {
            rbp = (&this->m28)[0];
            uint32_t esi;
            esi = (*(int32_t*)(0x10u + ((uint8_t*)rbp) + r14));
            auto t1 = (uint8_t*)rbp;
            arStream->vf4((*(int*)(t1 + r14 + 0x10)));
            if (esi)
            {
                unsigned __int64 rsi;
                uint64_t rbx = 0;
                rsi = (unsigned int)esi;
                do
                {
                    arStream->vf6((*(uint16_t*)((uint8_t*)(*(void**)((uint8_t*)rbp + r14)) + rbx)));
                    rbx = rbx + 0x2;
                    rsi = rsi - 1;
                } while (0 != (rsi));
            }
            r14 = 0x18 + r14;
            r15 = r15 - 1u;
        } while (0 != (r15));
    }
}
}   // namespace ns_BSNavmeshGrid_Write

// @f4 0x14250cfd0  bscore/bstarrayalg.inl:118
namespace ns_ArrayBuildHeap_ushort_ArrayQuickSortFunctor_BSScrapArrayAllocator {
struct HeapArray {
    uint64_t unk00;
    uint16_t* elements;
};

struct SortFunctor {
    bool operator()(const uint16_t& a, const uint16_t& b) const {
        if (a > b) return false;
        if (b > a) return true;
        return false;
    }
};

// src: PC_PDB_2019 0x14250cfd0
void ArrayBuildHeap_ushort_ArrayQuickSortFunctor_BSScrapArrayAllocator(HeapArray* arArray, uint32_t auiStart, uint32_t auiEnd, SortFunctor arFunctor)
{
    uint32_t root = auiStart;
    uint32_t index = auiStart;
    uint32_t child = index * 2 + 1;
    uint16_t rootValue = arArray->elements[root];
    while (child < auiEnd)
    {
        uint32_t rightChild = child + 1;
        if (rightChild < auiEnd && arFunctor(arArray->elements[child], arArray->elements[rightChild]))
            child = rightChild;
        if (!arFunctor(arArray->elements[child], rootValue))
        {
            arArray->elements[root] = arArray->elements[child];
            root = child;
            child = child * 2 + 1;
        }
        else
        {
            break;
        }
    }
    arArray->elements[root] = rootValue;
}
}   // namespace ns_ArrayBuildHeap_ushort_ArrayQuickSortFunctor_BSScrapArrayAllocator

// @f4 0x14250d080  bscore/bstarrayalg.inl:118
namespace ns_ArrayBuildHeap_ushort {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t aIndex) { return ((T*)this->data)[aIndex]; }
};

template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& a, const T& b) const
    {
        if (a > b)
            return 1;
        if (b > a)
            return -1;
        return 0;
    }
};

// src: PC_PDB_2019 0x14250d080
template <class T, class Functor, class Allocator>
void ArrayBuildHeap(BSTArray<T, Allocator>& arArray, unsigned int auiStart, unsigned int auiEnd, const Functor& arFunctor)
{
    unsigned int uiRoot = auiStart;
    unsigned int uiChild = auiStart * 2 + 1;
    T tValue = arArray[auiStart];
    while (uiChild < auiEnd)
    {
        if (uiChild + 1 < auiEnd && arFunctor(arArray[uiChild], arArray[uiChild + 1]) < 0)
            ++uiChild;
        if (arFunctor(arArray[uiChild], tValue) < 0)
            break;
        arArray[uiRoot] = arArray[uiChild];
        uiRoot = uiChild;
        uiChild = uiChild * 2 + 1;
    }
    arArray[uiRoot] = tValue;
}

template void ArrayBuildHeap<unsigned short, ArrayQuickSortFunctor<unsigned short>, BSTArrayHeapAllocator>(BSTArray<unsigned short, BSTArrayHeapAllocator>&, unsigned int, unsigned int, const ArrayQuickSortFunctor<unsigned short>&);
}   // namespace ns_ArrayBuildHeap_ushort

// @f4 0x14250d900  bscore/bstarrayalg.inl:148
namespace ns_HeapSort_ushort_ArrayQuickSortFunctor_BSScrapArrayAllocator {
struct Heap {
    char pad[8];
    uint16_t* items;
    char pad2[8];
    uint32_t count;
};
void ArrayBuildHeap_ushort_ArrayQuickSortFunctor_BSScrapArrayAllocator(Heap* heap, int start, int end, void* cmp);

static inline void Swap(uint16_t& a, uint16_t& b) { uint16_t t = a; a = b; b = t; }

void HeapSort_ushort_ArrayQuickSortFunctor_BSScrapArrayAllocator(Heap* arArray, void* arFunctor)
{
    uint32_t n = arArray->count;
    if (n > 1) {
        for (int i = (int)(n >> 1) - 1; i >= 0; --i)
            ArrayBuildHeap_ushort_ArrayQuickSortFunctor_BSScrapArrayAllocator(arArray, i, arArray->count, arFunctor);
        for (int last = arArray->count - 1; last > 0; --last) {
            uint16_t* d = arArray->items;
            Swap(d[0], d[last]);
            ArrayBuildHeap_ushort_ArrayQuickSortFunctor_BSScrapArrayAllocator(arArray, 0, last, arFunctor);
        }
    }
}
}   // namespace ns_HeapSort_ushort_ArrayQuickSortFunctor_BSScrapArrayAllocator

// @f4 0x14250d9b0  bscore/bstarrayalg.inl:148
struct Comparison;
struct IndexArray
{
    uint16_t* entries;
    size_t capacity;
    uint32_t count;

    void HeapSort_ushort(const Comparison& compare);
};

void ArrayBuildHeap_ushort(IndexArray* array, int32_t root, uint32_t limit, const Comparison& compare);

void IndexArray::HeapSort_ushort(const Comparison& compare)
{
    const uint32_t size = count;
    if (size > 1)
    {
        for (int32_t root = (size >> 1) - 1; root >= 0; --root)
            ArrayBuildHeap_ushort(this, root, count, compare);

        for (int32_t last = count - 1; last > 0; --last)
        {
            uint16_t* values = entries;
            std::swap(values[0], values[last]);
            ArrayBuildHeap_ushort(this, 0, last, compare);
        }
    }
}

// @f4 0x14250da50  bscore/bstarrayalg.inl:168
namespace ns_HeapSort_unsigned_short_BSScrapArrayAllocator {
// src: PC_PDB_2019 0x14250da50


template <typename T, class Allocator = BSScrapArrayAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) {
        return static_cast<T*>(this->data)[i];
    }
    const T& operator[](uint32_t i) const {
        return this->data[i];
    }
};

static inline int CompareU16(const uint16_t& a, const uint16_t& b) {
    if (a > b)
        return 1;
    if (b > a)
        return -1;
    return 0;
}

void HeapSort_unsigned_short_BSScrapArrayAllocator(BSTArray<uint16_t, BSScrapArrayAllocator>& arArray) {
    uint32_t count = arArray.size;
    if (count <= 1)
        return;

    for (int32_t i = static_cast<int32_t>(count >> 1) - 1; i >= 0; --i) {
        uint32_t n = arArray.size;
        uint32_t hole = static_cast<uint32_t>(i);
        uint16_t val = arArray[i];
        uint32_t child = static_cast<uint32_t>(i * 2 + 1);
        while (child < n) {
            if (child + 1 < n) {
                if (CompareU16(arArray[child], arArray[child + 1]) < 0) {
                    child = child + 1;
                }
            }
            if (CompareU16(arArray[child], val) < 0)
                break;
            arArray[hole] = arArray[child];
            hole = child;
            child = child * 2 + 1;
        }
        arArray[hole] = val;
    }

    for (int32_t end = static_cast<int32_t>(arArray.size) - 1; end > 0; --end) {
        uint16_t& last = arArray[end];
        uint16_t& first = arArray[0];
        uint16_t tmp = first;
        first = last;
        last = tmp;

        uint32_t hole = 0;
        uint32_t child = 1;
        uint16_t val = arArray[0];
        while (child < static_cast<uint32_t>(end)) {
            if (child + 1 < static_cast<uint32_t>(end)) {
                if (CompareU16(arArray[child], arArray[child + 1]) < 0) {
                    child = child + 1;
                }
            }
            if (CompareU16(arArray[child], val) < 0)
                break;
            arArray[hole] = arArray[child];
            hole = child;
            child = child * 2 + 1;
        }
        arArray[hole] = val;
    }
}
}   // namespace ns_HeapSort_unsigned_short_BSScrapArrayAllocator

// @f4 0x14250dc10  bscore/bstarrayalg.inl:168
namespace ns_HeapSort_unsigned_short_BSTArrayHeapAllocator {
// src: PC_PDB_2019 0x14250dc10

template <typename T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) {
        return static_cast<T*>(this->data)[i];
    }
    const T& operator[](uint32_t i) const {
        return static_cast<const T*>(this->data)[i];
    }
};

static inline int CompareU16(const uint16_t& a, const uint16_t& b) {
    if (a > b)
        return 1;
    if (b > a)
        return -1;
    return 0;
}

void HeapSort_unsigned_short_BSTArrayHeapAllocator(BSTArray<uint16_t, BSTArrayHeapAllocator>& arArray) {
    uint32_t count = arArray.size;
    if (count <= 1)
        return;

    for (int32_t i = static_cast<int32_t>(count >> 1) - 1; i >= 0; --i) {
        uint32_t n = arArray.size;
        uint32_t hole = static_cast<uint32_t>(i);
        uint16_t val = arArray[i];
        uint32_t child = static_cast<uint32_t>(i * 2 + 1);
        while (child < n) {
            if (child + 1 < n) {
                if (CompareU16(arArray[child], arArray[child + 1]) < 0) {
                    child = child + 1;
                }
            }
            if (CompareU16(arArray[child], val) < 0)
                break;
            arArray[hole] = arArray[child];
            hole = child;
            child = child * 2 + 1;
        }
        arArray[hole] = val;
    }

    for (int32_t end = static_cast<int32_t>(arArray.size) - 1; end > 0; --end) {
        uint16_t& last = arArray[end];
        uint16_t& first = arArray[0];
        uint16_t tmp = first;
        first = last;
        last = tmp;

        uint32_t hole = 0;
        uint32_t child = 1;
        uint16_t val = arArray[0];
        while (child < static_cast<uint32_t>(end)) {
            if (child + 1 < static_cast<uint32_t>(end)) {
                if (CompareU16(arArray[child], arArray[child + 1]) < 0) {
                    child = child + 1;
                }
            }
            if (CompareU16(arArray[child], val) < 0)
                break;
            arArray[hole] = arArray[child];
            hole = child;
            child = child * 2 + 1;
        }
        arArray[hole] = val;
    }
}
}   // namespace ns_HeapSort_unsigned_short_BSTArrayHeapAllocator

// @f4 0x14250dda0  bscore/bstarrayalg.h:305
// src: REASONED reports whether an entry has a matching key.
bool ContainsWordKeyAt0Stride2(const BSTArrayHeapAllocator* entries, const uint16_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}

// @f4 0x14250de00  bscore/bstarrayalg.h:310
namespace ns_IsInArray_unsigned_short_BSTArrayHeapAllocator_unsigned_short {
// src: REASONED reports whether an entry has a matching key.
bool ContainsWordKeyAt0Stride2(const BSTArrayHeapAllocator* arArray, const uint16_t* arValue) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(arArray + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(arArray->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *arValue) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace ns_IsInArray_unsigned_short_BSTArrayHeapAllocator_unsigned_short

// @f4 0x14250de60  bspathfinding/bspathingstream.h:215
namespace ns_BSPathingStreamWrite_Write_BSTArray_unsigned_short_BSTArrayHeapAllocator {
struct Object;
struct BSPathingStreamWrite;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    int m10;
};

struct BSPathingStreamWrite
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(int);
    virtual void vf5();
    virtual void* vf6(int);
    bool Write(Object* apArg2);
};

bool BSPathingStreamWrite::Write(Object* arVal)
{
    int value = arVal->m10;
    vf4(value);
    unsigned __int64 value6 = value;
    if (value != 0)
    {
        unsigned __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)value;
        do
        {
            vf6((*(unsigned short*)((uint8_t*)arVal->m0 + cur)));
            cur = cur + 2;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
        value6 = cur2;
    }
    return true;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSTArray_unsigned_short_BSTArrayHeapAllocator

// @f4 0x14250dee0
namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_vector_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, void* state);
void BSTArrayBase_dtor(void* allocator);
void BSTArrayHeapAllocator_dtor(void* array);

struct Element : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct ArrayHeader
{
    int32_t count;
    int32_t unk04;
};

void* BSTArray_unsigned_short_BSTArrayHeapAllocator_vector_deleting_dtor(Element* elements, uint32_t flags)
{
    if ((flags & 2) != 0)
    {
        int32_t count = ((ArrayHeader*)elements)[-1].count;
        Element* element = elements + count;
        ArrayHeader* header = &((ArrayHeader*)elements)[-1];
        while (--count >= 0)
        {
            --element;
            if (element->data != 0)
            {
                element->Deallocate();
                element->size = 0;
            }
            BSTArrayBase_dtor(&element->size);
            BSTArrayHeapAllocator_dtor(element);
        }
        if ((flags & 1) != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(header, false);
        }
        return header;
    }
    Element* element = elements;
    if (element->data != 0)
    {
        element->Deallocate();
        element->size = 0;
    }
    BSTArrayBase_dtor(&element->size);
    BSTArrayHeapAllocator_dtor(element);
    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(element, false);
    }
    return element;
}
}   // namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_vector_deleting_dtor

// @f4 0x14250e010  bscore/BSTArray.inl:602
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add_ushort(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}

// @f4 0x14250e070  bspathfinding/BSNavmeshGrid.cpp:191
// A grid cell; the grid stores them 0x18 bytes apart.  src: reasoned name
struct Cell
{
    char pad0[0x18];
};

// The lookup grid: its width and the cell block.  src: reasoned name
struct Grid
{
    int m_iWidth;      // +0x00
    char pad04[0x24];
    Cell* m_pCells;    // +0x28
};

// The list of cells reached so far.  src: reasoned name
struct CellList
{
    BSTArrayHeapAllocator m_allocator;  // +0x00
    BSTArrayBase m_base;                // +0x10
};

// Records the cell at (x, y) in the list, if the coordinates are inside the grid.
// src: reasoned name
void AddTriangleArray(CellList* self, Grid* grid, int x, int y)
{
    if (x < 0)
        return;
    int width = grid->m_iWidth;
    if (x >= width)
        return;
    if (y < 0)
        return;
    if (y >= width)
        return;

    unsigned int cellIndex = (unsigned int)(y * width + x);
    Cell* cell = &grid->m_pCells[cellIndex];

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&self->m_allocator);
    uint32_t index = self->m_base.AddUninitialized(allocator, self->m_allocator.capacity, sizeof(Cell*));
    Cell** slot = &((Cell**)self->m_allocator.data)[index];
    if (slot)
        *slot = cell;
}

// @f4 0x14250e0f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ushort {
struct BSTArrayUshortBSTArrayHeapAllocator;  // BSTArray<ushort,BSTArrayHeapAllocator>

// BSTArray<BSTArray<ushort,BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
struct BSTArrayUshortBSTArrayHeapAllocatorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArrayUshortBSTArrayHeapAllocatorPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTArrayUshortBSTArrayHeapAllocator*));
}
}   // namespace ns_BSTArray_AddUninitialized_ushort

// @f4 0x14250e140  bscore/BSTArray.inl:1478
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize2(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(*reinterpret_cast<void**>(array + 8), dest, source, count, 0x2);
}

// @f4 0x14250e170  bscore/BSTArray.inl:1146
void BSTArray_unsigned_short_BSScrapArrayAllocator_RemoveFast(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x2);
    base->size -= count;
}

// @f4 0x14250e200  bspathfinding/bspathingstreamhelper.h:226
struct Stream;

struct StreamVtbl {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    bool (*unk20)(Stream* self, uint32_t count);
    void* unk28;
    void (*unk30)(Stream* self, uint16_t value);
};

struct Stream {
    StreamVtbl* vtbl;
};

struct Source {
    uint16_t* values;
    uint8_t unk08[0x08];
    uint32_t count;
};

bool BSPathingStream_Trait_Write_ushort(Stream* stream, Source* source)
{
    uint32_t count = source->count;
    stream->vtbl->unk20(stream, count);
    for (uint32_t i = 0; i < count; i++)
        stream->vtbl->unk30(stream, source->values[i]);
    return true;
}
