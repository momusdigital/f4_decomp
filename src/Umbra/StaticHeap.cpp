// Functions of Umbra/StaticHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <float.h>
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x14290baa0
// Does nothing (an empty override or callback).
void Umbra_StaticHeap_float_Umbra_ClusterPathNode_2000_dtor()
{
}

// @f4 0x14290bcd0
// Umbra_StaticHeap_float_Umbra_ClusterPathNode_2000_decreaseKey: no name in the executable. It sits among the Umbra occlusion library's path code
// (Umbra::ImpPath::pushNode follows), and is the decrease-key step of a fixed-size binary min-heap:
// it finds the entry for a node, lowers its cost and sifts it up.

struct UmbraHeapEntry
{
	int iNode;
	int iData;
};

struct UmbraNodeHeap
{
	enum
	{
		MAX_ENTRIES = 2000,
	};

	int iCount;                               // 0000
	float afCost[MAX_ENTRIES];                // 0004
	UmbraHeapEntry aEntries[MAX_ENTRIES];     // 1F44
};

bool Umbra_StaticHeap_float_Umbra_ClusterPathNode_2000_decreaseKey(UmbraNodeHeap* apHeap, const float& arCost, const UmbraHeapEntry& arEntry)
{
	for (int i = 0; i < apHeap->iCount; ++i)
	{
		if (apHeap->aEntries[i].iNode == arEntry.iNode)
		{
			if (arCost >= apHeap->afCost[i])
				return false;
			apHeap->afCost[i] = arCost;

			while (i > 0)
			{
				int iParent = ((i + 1) >> 1) - 1;
				if (arCost >= apHeap->afCost[iParent])
					break;
				apHeap->afCost[i] = apHeap->afCost[iParent];
				apHeap->aEntries[i] = apHeap->aEntries[iParent];
				i = iParent;
			}
			apHeap->afCost[i] = arCost;
			apHeap->aEntries[i] = arEntry;
			return true;
		}
	}
	return false;
}

// @f4 0x14290f400
struct HeapItem
{
    int32_t first;
    int32_t second;
};

class MinHeap
{
public:
    void Umbra_StaticHeap_float_Umbra_ClusterPathNode_2000_removeFirst();

    int32_t m_count;
    float m_keys[2000];
    HeapItem m_values[2000];
};

void MinHeap::Umbra_StaticHeap_float_Umbra_ClusterPathNode_2000_removeFirst()
{
    if (--m_count == 0)
    {
        return;
    }

    int32_t lastIndex = m_count;
    float* keys = m_keys;
    HeapItem* values = m_values;
    float lastKey = keys[lastIndex];
    HeapItem lastValue = values[lastIndex];
    int32_t holeIndex = 0;

    for (int32_t childIndex = 1; childIndex < lastIndex; childIndex = childIndex * 2 + 1)
    {
        if (childIndex + 1 < lastIndex && keys[childIndex] >= keys[childIndex + 1])
        {
            ++childIndex;
        }
        if (keys[childIndex] >= lastKey)
        {
            break;
        }
        keys[holeIndex] = keys[childIndex];
        values[holeIndex] = values[childIndex];
        holeIndex = childIndex;
    }

    keys[holeIndex] = lastKey;
    values[holeIndex] = lastValue;
}
