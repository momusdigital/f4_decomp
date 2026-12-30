// Functions of shared/nvflex/utility in the original source (src: PDB 1.10.155).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include <math.h>
#include "BSTArray.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"

// @f4 0x14027ba60  shared/nvflex/utility.cpp:1788
namespace ns_NVFlex_NiPoint3Min {
// src: PC_PDB_2019 0x14027ba60
namespace NVFlex {

NiPoint3 NiPoint3Min(const NiPoint3& a, const NiPoint3& b)
{
    NiPoint3 out;
    out.x = a.x < b.x ? a.x : b.x;
    out.y = a.y < b.y ? a.y : b.y;
    out.z = a.z < b.z ? a.z : b.z;
    return out;
}

} // namespace NVFlex
}   // namespace ns_NVFlex_NiPoint3Min

// @f4 0x14027bba0  shared/nvflex/utility.cpp:1813
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NVFlex_RandomRotation {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


namespace BSRandom
{
    float FloatNeg1To1();
    float FloatTwoPi();
}

namespace NVFlex
{
    // A rotation by a random angle about a random axis.
    // src: PC_PDB_2019 0x14027bba0
    NiMatrix3 RandomRotation()
    {
        NiPoint3 kAxis(BSRandom::FloatNeg1To1(), BSRandom::FloatNeg1To1(), BSRandom::FloatNeg1To1());
        kAxis *= 1.0f / kAxis.Length();
        NiMatrix3 kRotation;
        kRotation.MakeRotation(BSRandom::FloatTwoPi(), kAxis.x, kAxis.y, kAxis.z);
        return kRotation;
    }
}
}   // namespace ns_NVFlex_RandomRotation
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14027bc80  shared/nvflex/utility.cpp:1823
namespace ns_NVFlex_RandomQRotation {
// src: PC_PDB_2019 0x14027bc80

namespace BSRandom {
float Float0To1();
float FloatTwoPi();
}

namespace NVFlex {

struct Quaternion {
    float x;
    float y;
    float z;
    float w;
};

Quaternion RandomQRotation() {
    float a = BSRandom::Float0To1();
    float s0 = sqrtf(a);
    float s1 = sqrtf(1.0f - a);
    float t0 = BSRandom::FloatTwoPi();
    float t1 = BSRandom::FloatTwoPi();
    Quaternion q;
    q.w = cosf(t1) * s0;
    q.x = sinf(t0) * s1;
    q.y = cosf(t0) * s1;
    q.z = sinf(t1) * s0;
    return q;
}

}
}   // namespace ns_NVFlex_RandomQRotation

// @f4 0x14027d1e0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_NVFlex {
// src: PC_PDB_2019 0x14027d1e0


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::data)[aiIndex]; }
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

namespace NVFlex {
	struct ArrayQuickSortFunctorNiPoint3 {
		bool operator()(const NiPoint3& arLeft, const NiPoint3& arRight) const
		{
			float fLeft = arLeft.x;
			float fRight;
			if (fLeft == arRight.x) {
				fLeft = arLeft.y;
				fRight = arRight.y;
			} else {
				fRight = arRight.x;
			}
			return fLeft > fRight;
		}
	};
}

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot))
			--uiHigh;
		while (uiLow < uiHigh && !arFunctor(arArray[uiLow], kPivot))
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<NiPoint3, NVFlex::ArrayQuickSortFunctorNiPoint3, BSTArrayHeapAllocator>(BSTArray<NiPoint3, BSTArrayHeapAllocator>&, const NVFlex::ArrayQuickSortFunctorNiPoint3&, unsigned int, unsigned int);
}   // namespace ns_ArrayPartitionRecursive_NVFlex

// @f4 0x14027d5e0  bscore/BSTScatterTable.h:342
// src: PC_PDB_2019 0x14027d5e0


template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class KVStorage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class KVStorage, class HashPolicy, class Allocator, unsigned int kSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, KVStorage> entry_type;

    unsigned int uiCapacity;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    template <class Arg>
    bool GetAt(entry_type const* apTable, unsigned int auiHashValue, key_type const& aKey, Arg& arValue) const;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
template <class Arg>
bool BSTScatterTableKernel<Traits>::GetAt(entry_type const* apTable, unsigned int auiHashValue,
                                          key_type const& aKey, Arg& arValue) const
{
    entry_type const* pFound = nullptr;

    entry_type const* pEntry = apTable
        ? &apTable[(uiSize - 1) & auiHashValue]
        : nullptr;

    if (pEntry && pEntry->pNext)
    {
        for (;;)
        {
            if (aKey.x == pEntry->key.x && pEntry->key.y == aKey.y && pEntry->key.z == aKey.z)
            {
                pFound = pEntry;
                break;
            }

            pEntry = pEntry->pNext;
            if (!pEntry || pEntry == pTerminator)
                break;
        }
    }

    bool const found = pFound != nullptr;
    if (found)
        arValue = pFound->value;

    return found;
}

typedef BSTScatterTableTraits<NiPoint3, unsigned int, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<NiPoint3>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, BSTScatterTableDefaultKVStorage> >,
    8> ScatterTraits;

typedef BSTScatterTableKernel<ScatterTraits> ScatterKernel;

template bool ScatterKernel::GetAt<unsigned int>(ScatterTraits::entry_type const*, unsigned int,
                                                 NiPoint3 const&, unsigned int&) const;

// @f4 0x14027d660  bscore/BSTScatterTable.h:342
struct Point3
{
    float x;
    float y;
    float z;

    bool Equals(const Point3& other) const
    {
        return other.x == x && y == other.y && z == other.z;
    }
};

struct PointEntry
{
    Point3 point;
    PointEntry* next;
};

struct PointSet
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    PointEntry* chainEnd;

    bool BSTScatterTableKernel_GetAt_NiPoint3_NoOpPreviousValueFunctor(PointEntry* buckets, uint32_t hash, const Point3& point) const;
};

bool PointSet::BSTScatterTableKernel_GetAt_NiPoint3_NoOpPreviousValueFunctor(PointEntry* buckets, uint32_t hash, const Point3& point) const
{
    PointEntry* found = 0;
    if (buckets)
    {
        PointEntry* entry = buckets + ((capacity - 1) & hash);
        if (entry && entry->next)
        {
            for (;;)
            {
                if (entry->point.Equals(point))
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry || entry == chainEnd)
                    break;
            }
        }
    }
    return found ? true : false;
}

// @f4 0x14027f400  gamebryo/corelibs/nimain/NiQuaternion.inl:231
struct Quat
{
    float x, y, z, w;
};

void NiQuaternion_Normalize(Quat* q)
{
    float len = sqrtf(q->x * q->x + q->y * q->y + q->z * q->z + q->w * q->w);
    float inv = 1.0f / len;
    q->x = q->x * inv;
    q->y = q->y * inv;
    q->z = q->z * inv;
    q->w = q->w * inv;
}

// @f4 0x14027f540  bscore/BSTScatterTable.h:1138
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint64_t length, uint32_t seed);

struct BSTScatterTableEntry_NiPoint3_uint {
    NiPoint3 key;
    uint8_t pad0C[4];
    BSTScatterTableEntry_NiPoint3_uint* next;
};

struct BSTScatterTableBase_NiPoint3_uint {
    uint8_t pad0[4];
    uint32_t capacity;
    uint8_t pad8[8];
    BSTScatterTableEntry_NiPoint3_uint* sentinel;
    uint8_t pad18[8];
    BSTScatterTableEntry_NiPoint3_uint* pTable;

    bool QContainsKeyImpl(const NiPoint3& aKey) const;
};

// src: PC_PDB_2019 0x14027f540
bool BSTScatterTableBase_NiPoint3_uint::QContainsKeyImpl(const NiPoint3& aKey) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, &aKey, 12, 0);
    BSTScatterTableEntry_NiPoint3_uint* result = 0;
    if (pTable) {
        BSTScatterTableEntry_NiPoint3_uint* entry = &pTable[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key.x == aKey.x && entry->key.y == aKey.y && entry->key.z == aKey.z) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return result ? true : false;
}
