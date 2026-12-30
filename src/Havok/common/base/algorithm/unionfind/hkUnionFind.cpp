// Functions of Havok/common/base/algorithm/unionfind/hkUnionFind in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <stdint.h>
#include "havok_base.h"
#include <windows.h>
#include "shared/hkFixedArray.h"

// @f4 0x1418e3870  Havok/common/base/algorithm/unionfind/hkUnionFind.cpp:54
namespace ns_hkUnionFind_ctor {
// src: PC_PDB_2019 0x1418e3870


template <class T>
class hkDebugOnlyMember
{
public:
	hkDebugOnlyMember(const T& a_value) : m_value(a_value) {}

	T m_value;
};

class hkUnionFind
{
public:
	hkUnionFind(hkFixedArray<int>& parents, int numnode);
	void clear();

	hkFixedArray<int>& m_parents;                    // 00
	int m_numNodes;                                  // 08
	unsigned int m_isCollapsed;                      // 0C
	int m_numRoots;                                  // 10
	hkDebugOnlyMember<unsigned int> m_isAddingEdges; // 14
};

hkUnionFind::hkUnionFind(hkFixedArray<int>& parents, int numnode)
	: m_parents(parents)
	, m_isAddingEdges(0)
{
	m_numNodes = numnode;
	clear();
}
}   // namespace ns_hkUnionFind_ctor

// @f4 0x1418e38a0  Havok/common/base/algorithm/unionfind/hkUnionFind.cpp:63
struct ItemList
{
    int* items;
};

struct IndexSet
{
    ItemList* list;
    int count;
    int flag;
    int lastValue;
};

void hkUnionFind_clear(IndexSet* set)
{
    int index = 0;
    if (set->count > 0) {
        do {
            set->list->items[index] = -1;
            ++index;
        } while (index < set->count);
    }
    set->flag = 1;
    set->lastValue = -1;
}

// @f4 0x1418e38f0  Havok/common/base/algorithm/unionfind/hkUnionFind.cpp:158
namespace ns_hkUnionFind_addEdge {
typedef struct {
    int* m_data;
    int& operator[](int i) { return m_data[i]; }
} hkFixedArrayInt;

typedef struct {
public:
    hkFixedArrayInt& m_parents;
    int m_numNodes;
    int m_isCollapsed;
    int m_numRoots;
    int m_isAddingEdges;

    __forceinline int findRootOfNode(int i) {
        int root = i;
        while (m_parents[root] >= 0) root = m_parents[root];
        while (m_parents[i] >= 0) { int next = m_parents[i]; m_parents[i] = root; i = next; }
        return i;
    }
    __forceinline void unionRoots(int r1, int r2) {
        int v1 = m_parents[r1];
        if (r1 < r2) { m_parents[r1] += m_parents[r2]; m_parents[r2] = r1; }
        else { m_parents[r2] += v1; m_parents[r1] = r2; }
    }
    void addEdge(int i1, int i2);
} hkUnionFind;

// src: PC_PDB_2019 0x1418e38f0
void hkUnionFind::addEdge(int i1, int i2) {
    int r1 = findRootOfNode(i1);
    int r2 = findRootOfNode(i2);
    if (r1 != r2) unionRoots(r1, r2);
}
}   // namespace ns_hkUnionFind_addEdge

// @f4 0x1418e39e0  Havok/common/base/algorithm/unionfind/hkUnionFind.cpp:207
namespace ns_hkUnionFind_assignGroups {
// Havok 2014.1 hkLocalBuffer.h
template <typename T>
class hkFixedArray
{
	public:
		__forceinline T& operator[] (int i) { return m_data[i]; }
		__forceinline const T& operator[] (int i) const { return m_data[i]; }

	protected:
		hkPadSpu<T*> m_data;
		hkPadSpu<int> m_size;
};

// Havok 2014.1 hkUnionFind.h
class hkUnionFind
{
	public:
		typedef hkFixedArray<int> IntArray;

		hkResult assignGroups( hkArray<int>& elementsPerGroup );
		int collapseTree();

	public:
		IntArray& m_parents;
		int m_numNodes;
		hkBool32 m_isCollapsed;
		int m_numRoots;
		hkDebugOnlyMember<hkBool32> m_isAddingEdges;
};

// src: PC_PDB_2019 0x1418e39e0
hkResult hkUnionFind::assignGroups( hkArray<int>& elementsPerGroup )
{
	int numRoots = collapseTree();
	hkResult res = elementsPerGroup.reserve(numRoots);
	if ( res != HK_SUCCESS )
	{
		return HK_FAILURE;
	}

	// assign group indices to roots
	int group = 0;
	for (int i = 0; i < m_numNodes; i++)
	{
		if ( m_parents[i] < 0 )
		{
			elementsPerGroup.pushBackUnchecked( -m_parents[i] );
			m_parents[i] = group;
			group++;
		}
		else
		{
			m_parents[i] = m_parents[ m_parents[i] ];
		}
	}
	return HK_SUCCESS;
}
}   // namespace ns_hkUnionFind_assignGroups

// @f4 0x1418e3e10  Havok/common/base/algorithm/unionfind/hkUnionFind.cpp:241
struct BucketSorter {
    hkArray<int>* m_keys;
    int m_numKeys;

    int moveLargestToFront(hkArray<int>& counts);
};

int BucketSorter::moveLargestToFront(hkArray<int>& counts) {
    int numBuckets = counts.getSize();
    int maxVal = counts[0];
    int maxIdx = 0;
    for (int i = 1; i < numBuckets; ++i) {
        if (counts[i] > maxVal) {
            maxVal = counts[i];
            maxIdx = i;
        }
    }
    if (maxIdx == 0) {
        return 0;
    }
    hkArray<int, hkContainerTempAllocator> remap(numBuckets);
    for (int i = 0; i < numBuckets; ++i) {
        remap[i] = i;
    }
    remap[0] = maxIdx;
    remap[maxIdx] = 0;
    int tmp = counts[maxIdx];
    counts[maxIdx] = counts[0];
    counts[0] = tmp;
    for (int i = 0; i < m_numKeys; ++i) {
        (*m_keys)[i] = remap[(*m_keys)[i]];
    }
    return maxIdx;
}

// @f4 0x1418e3fd0  Havok/common/base/algorithm/unionfind/hkUnionFind.cpp:102
namespace ns_hkUnionFind_findRootOfNode {
template <class T>
class hkFixedArray
{
public:
    __forceinline T& operator[](int i) { return m_data[i]; }

private:
    T* m_data;
    int m_size;
};

class hkUnionFind
{
public:
    int findRootOfNode(int i);

private:
    hkFixedArray<int>& m_parents;
    int m_numNodes;
    unsigned int m_isCollapsed;
    int m_numRoots;
};

// src: PC_PDB_2019 0x1418e3fd0
int hkUnionFind::findRootOfNode(int i)
{
    int node = i;
    int root = i;
    while (m_parents[root] >= 0) {
        root = m_parents[root];
    }
    while (m_parents[node] >= 0) {
        const int parent = m_parents[node];
        m_parents[node] = root;
        node = parent;
    }
    return node;
}
}   // namespace ns_hkUnionFind_findRootOfNode

// @f4 0x1418e4030  Havok/common/base/algorithm/unionfind/hkUnionFind.cpp:128
namespace ns_hkUnionFind_unionRoots {
// addr: 0x1418e4030

class hkUnionFind {
public:
    void hkUnionFind_unionRoots(int r1, int r2);
    hkArray<int>& m_parents;
};

// src: reasoned - union-find root merge (parent array stores negative set sizes)
void hkUnionFind::hkUnionFind_unionRoots(int r1, int r2) {
    int& n1 = m_parents[r1];
    int s1 = n1;
    if (r1 < r2) {
        n1 += m_parents[r2];
        m_parents[r2] = r1;
    } else {
        m_parents[r2] += s1;
        m_parents[r1] = r2;
    }
}
}   // namespace ns_hkUnionFind_unionRoots

// @f4 0x1418e40a0  Havok/common/base/algorithm/unionfind/hkUnionFind.cpp:135
struct IntArrayHolder {
    int* data;
};

struct IntSource {
    IntArrayHolder* holder;
};

struct IntTarget {
    uint32_t unk00;
    uint32_t unk04;
    int count;
    int unk0c;
};

void hkUnionFind_addEdge(IntTarget* target, int index, int value);

void hkUnionFind_merge(IntTarget* target, IntSource* source)
{
    target->unk0c = 0;
    for (int i = 0; i < target->count; ++i) {
        int value = source->holder->data[i];
        if (value >= 0)
            hkUnionFind_addEdge(target, i, value);
    }
}

// @f4 0x1418e4110  Havok/common/base/algorithm/unionfind/hkUnionFind.cpp:175
namespace ns_hkUnionFind_collapseTree {
template <typename T>
class hkFixedArray
{
public:
    T* begin() { return m_data; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
};

class hkUnionFind
{
public:
    int collapseTree();

    hkFixedArray<int>& m_parents;
    int m_numNodes;
    unsigned int m_isCollapsed;
    int m_numRoots;
    unsigned int m_isAddingEdges;
};

// src: PC_PDB_2019 0x1418e4110
int hkUnionFind::collapseTree()
{
    if (m_isCollapsed)
    {
        return m_numRoots;
    }

    int numRoots = m_numNodes;
    int* p = m_parents.begin();
    int* end = p + numRoots;
    for (; p != end; ++p)
    {
        if (*p >= 0)
        {
            --numRoots;
            while (m_parents[*p] >= 0)
            {
                *p = m_parents[*p];
            }
        }
    }

    m_isCollapsed = 1;
    m_numRoots = numRoots;
    return numRoots;
}
}   // namespace ns_hkUnionFind_collapseTree

// @f4 0x1418e42a0  Havok/common/base/algorithm/unionfind/hkUnionFind.cpp:111
namespace ns_hkUnionFind_unionRoots_2 {
// addr: 0x1418e4030

class hkUnionFind {
public:
    void hkUnionFind_unionRoots_2(int r1, int r2);
    hkArray<int>& m_parents;
};

// src: reasoned - union-find root merge (parent array stores negative set sizes)
void hkUnionFind::hkUnionFind_unionRoots_2(int r1, int r2) {
    int& n1 = m_parents[r1];
    int s1 = n1;
    if (r1 < r2) {
        n1 += m_parents[r2];
        m_parents[r2] = r1;
    } else {
        m_parents[r2] += s1;
        m_parents[r1] = r2;
    }
}
}   // namespace ns_hkUnionFind_unionRoots_2

// @f4 0x1418e4300  Havok/common/base/container/array/hkarray.h:350
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    uint32_t unk08;
    uint32_t count;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArray_int_hkContainerHeapAllocator_trySetSize(LocalHashTable* table, LocalHashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        int newCapacity = capacity;
        void* key = &hkContainerHeapAllocator_s_alloc;
        if (capacity < doubled)
            newCapacity = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, key, (HashTable*)table, newCapacity, 4);
        if (slot->value != 0)
            return slot;
    }
    else
    {
        slot->value = 0;
    }
    table->unk08 = capacity;
    return slot;
}

// @f4 0x1418e4380  Havok/common/base/container/array/hkarray.h:350
namespace ns_hkArray_int_hkContainerTempAllocator_trySetSize {


class hkMemoryAllocator;

// The temporary-allocation allocator (hkContainerTempAllocator's shared instance).
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElements, int sizeOfElement);
};

struct hkContainerTempAllocator
{
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkResult trySetSize(int size);

    // Grows the storage (at least doubling it) when it cannot hold the given number of elements.
    hkResult EnsureCapacity(int required)
    {
        int capacity = this->getCapacity();
        if (capacity < required)
        {
            int doubled = capacity * 2;
            int newCapacity = required < doubled ? doubled : required;
            return hkArrayUtil::_reserve(hkContainerTempAllocator::get(), this, newCapacity, sizeof(T));
        }
        return HK_SUCCESS;
    }
};

// src: PC_PDB_2019 0x1418e4380
template <>
hkResult hkArray<int, hkContainerTempAllocator>::trySetSize(int size)
{
    hkResult result = EnsureCapacity(size);
    if (result.m_enum == HK_SUCCESS)
        m_size = size;
    return result;
}
}   // namespace ns_hkArray_int_hkContainerTempAllocator_trySetSize
