// Functions of gamebryo/corelibs/nimain/NiGeometry in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <math.h>
#include <float.h>
#include <xmmintrin.h>
#include "shared/BSTScatterTableHeapAllocator.h"

// @f4 0x141bc7ac0  gamebryo/corelibs/nimain/NiGeometry.cpp:505
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_NiGeometry_FixNormals {
// Q14: Use memberwise point and matrix assignment to keep the scalar products in order.
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace DirectX {
    // Vector constant readable as four floats or one register
    __declspec(align(16)) struct XMVECTORF32 {
        union {
            float f[4];
            __m128 v;
        };
        operator __m128() const { return v; }
    };
    extern const XMVECTORF32 g_XMIdentityR3;
    extern const XMVECTORF32 g_XMOne;
}

extern unsigned char BSTScatterTableKernel_deadbeef_NiGeometry;

void operator delete[](void* p);

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arHash, unsigned int auiValue, unsigned int auiInit);
}

// Table and geometry layouts follow PC_PDB_2019. The short type aliases, local names
// outside the recorded locals and helper names are ours.
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage {
    Key first;
    Value second;
    BSTScatterTableDefaultKVStorage(const Key& key, const Value& value)
        : first(key), second(value) {}
    const Key& QKey() const { return first; }
    const Value& QValue() const { return second; }
    Value& QValue() { return second; }
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

template <class Key, class Value, template <class, class> class KVStorage>
struct BSTScatterTableEntry : public KVStorage<Key, Value> {
    BSTScatterTableEntry* pNext;
    bool Occupied() const { return pNext != 0; }
    BSTScatterTableEntry(const Key& key, const Value& value, BSTScatterTableEntry* next)
        : KVStorage<Key, Value>(key, value), pNext(next) {}
    void Init(const Key& key, const Value& value, BSTScatterTableEntry* next) {
        new (this) BSTScatterTableEntry(key, value, next);
    }
};

template <class Key, class Value, template <class, class> class KVStorage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, KVStorage> entry_type;
    typedef Allocator allocator_type;
    typedef HashPolicy hash_policy_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type {
public:
    typedef Traits traits_type;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    // Q14: Let a temporary own the CRC output slot.
    struct KeyHash {
        unsigned int value;
        explicit KeyHash(const key_type& key) { BSCRC32::GenerateCRC(value, key, 0); }
    };
    static unsigned int Hash(const key_type& arKey) {
        return KeyHash(arKey).value;
    }

    entry_type* Bucket(entry_type* table, unsigned int hash) const {
        return &table[hash & (uiSize - 1)];
    }
    struct NoOpPreviousValueFunctor {
        void operator()(const mapped_type&, const mapped_type&) const {}
    };

    bool GetAt(const entry_type* apTable, unsigned int auiHash, const key_type& arKey, mapped_type& arValue) const {
        // Q14: Keep a key copy and a single exit for the chain search.
        const entry_type* pFound = 0;
        if (apTable) {
            const entry_type* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                key_type k = arKey;
                do {
                    if (pEntry->first == k) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->second;
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    typedef BSTScatterTableKernel<Traits> kernel_type;

    class ConstIterator {
    public:
        ConstIterator(entry_type* apCurr, const entry_type* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        // Q14: Test before the first advance. Subsequent advances start with an increment.
        static bool IsEndOrValid(const entry_type* current, const entry_type* end) {
            return current >= end || current->pNext != 0;
        }
        bool operator!=(const ConstIterator& arOther) const { return arOther.pCurr != pCurr; }
        ConstIterator& operator++() {
            do {
                ++pCurr;
            } while (pCurr < pEnd && !pCurr->pNext);
            return *this;
        }
        void GetKeyValue(key_type& arKey, mapped_type& arValue) const {
            if (pCurr) {
                arKey = pCurr->QKey();
                arValue = pCurr->QValue();
            }
        }
        entry_type* pCurr;
        const entry_type* pEnd;
    };

    class Iterator : public ConstIterator {
    public:
        Iterator(entry_type* first, const entry_type* end) : ConstIterator(first, end) {}
    };

    BSTScatterTableBase() {
        this->uiSize = 0;
        this->uiFree = 0;
        this->uiLastFree = 0;
        this->pTerminator = reinterpret_cast<entry_type*>(&BSTScatterTableKernel_deadbeef_NiGeometry);
        pTable = 0;
    }

    bool GetAt(const key_type& arKey, mapped_type& arValue) const {
        unsigned int uiHash = Hash(arKey);
        return static_cast<const kernel_type&>(*this).GetAt(pTable, uiHash, arKey, arValue);
    }

    // Q14: Inline the retry loop. Each attempt takes a temporary no-op functor.
    __forceinline void SetAt(const key_type& arKey, const mapped_type& arValue) {
        unsigned int uiHash = Hash(arKey);
        while (!BSTScatterTableKernel_SetAt_NiGeometry_VertexDist_NoOpPreviousValueFunctor(this, pTable, uiHash, arKey, arValue, typename kernel_type::NoOpPreviousValueFunctor()))
            BSTScatterTableBase_Rehash_NiGeometry(this);
    }

    Iterator begin() const {
        entry_type* pCurr = 0;
        const entry_type* pEnd = 0;
        if (pTable) {
            pEnd = pTable + this->uiSize;
            pCurr = pTable;
            while (!ConstIterator::IsEndOrValid(pCurr, pEnd))
                ++pCurr;
        }
        return Iterator(pCurr, pEnd);
    }
    Iterator end() const {
        entry_type* pEnd = pTable ? (pTable + this->uiSize) : 0;
        return Iterator(pEnd, pEnd);
    }

    entry_type* pTable;

protected:
    ~BSTScatterTableBase() { BSTScatterTableBase_dtor_NiGeometry(this); }
};

template <class Key, class Value>
struct BSTDefaultScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits {
    typedef Table TableType;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::TableType {};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > > {};

class __declspec(align(16)) NiBound {
public:
    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

class NiGeometryData : public NiObject {
public:
    template<class T> class TConstPtrAllocation {
    public:
        T* Ptr;
    };
    template<class T> class TPtrAllocation : public TConstPtrAllocation<T> {};

    void MarkAsChanged(unsigned short usFlags);
    NiPoint3* GetVertices() { return VertexA.Ptr; }

    unsigned short m_usVertices;
    unsigned short m_usID;
    unsigned short m_usDirtyFlags;
    unsigned short m_usDataFlags;
    NiBound m_kBound;
    TPtrAllocation<NiPoint3> VertexA;
    TPtrAllocation<NiPoint3> NormalA;
    TPtrAllocation<class NiColorA> ColorA;
    TPtrAllocation<class NiPoint2> TextureA;
    BSReadWriteLock VBLock;
    unsigned int m_uiMaterialCRC;
    NiPointer<class NiAdditionalGeometryData> m_spAdditionalGeomData;
    unsigned char m_ucKeepFlags;
    unsigned char m_ucCompressFlags;
    bool m_bSaveVertexData;
    bool m_bIgnoreKeepFlags;
};

class NiGeometry : public NiAVObject {
public:
    struct VertexDist {
        unsigned int iVertexDest;
        unsigned int iVertexDest2;
        float fDistance;
    };

    bool FixNormals(NiGeometry* apDest, float afTolerance, bool abDisplayMatches, bool abExtrudeMatches);

    NiPoint3* GetVertices() { return m_spModelData->GetVertices(); }

    NiPointer<class NiProperty> spProperties[2];
    NiPointer<NiGeometryData> m_spModelData;
    NiPointer<class NiSkinInstance> m_spSkinInstance;
    void* pRendererData;
};

static_assert(sizeof(NiGeometryData) == 0x70, "NiGeometryData size");
static_assert(sizeof(NiGeometry) == 0x150, "NiGeometry size");
static_assert(sizeof(NiGeometry::VertexDist) == 12, "VertexDist size");
extern NiGeometry* plastSource;

// Q14: Inline the transpose and name the three translation broadcasts.
static __forceinline void InvertTransform(const NiTransform& src, NiTransform& arDest)
{
    using namespace DirectX;
    __m128 r0 = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
    __m128 r1 = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
    __m128 r2 = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
    __m128 r3 = g_XMIdentityR3;
    __m128 kT0 = _mm_shuffle_ps(r0, r1, 0x44);
    __m128 kT2 = _mm_shuffle_ps(r0, r1, 0xEE);
    __m128 kT1 = _mm_shuffle_ps(r2, r3, 0x44);
    __m128 kTS = _mm_load_ps(&src.m_Translate.x);
    __m128 kT3 = _mm_shuffle_ps(r2, r3, 0xEE);
    r0 = _mm_shuffle_ps(kT0, kT1, 0x88);
    r1 = _mm_shuffle_ps(kT0, kT1, 0xDD);
    r2 = _mm_shuffle_ps(kT2, kT3, 0x88);
    __m128 kInvScale = _mm_div_ps(g_XMOne.v, _mm_shuffle_ps(kTS, kTS, 0xff));
    __m128 kNeg = _mm_sub_ps(_mm_setzero_ps(), kTS);
    __m128 tx = _mm_shuffle_ps(kNeg, kNeg, 0);
    __m128 ty = _mm_shuffle_ps(kNeg, kNeg, 0x55);
    __m128 tz = _mm_shuffle_ps(kNeg, kNeg, 0xaa);
    __m128 kT = _mm_add_ps(_mm_add_ps(_mm_mul_ps(tx, r0), _mm_mul_ps(ty, r1)), _mm_mul_ps(tz, r2));
    kT = _mm_mul_ps(kT, kInvScale);
    kT = _mm_shuffle_ps(kT, kT, 0x27);
    kT = _mm_move_ss(kT, kInvScale);
    kT = _mm_shuffle_ps(kT, kT, 0x27);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[0].m_pt, r0);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[1].m_pt, r1);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[2].m_pt, r2);
    _mm_store_ps(&arDest.m_Translate.x, kT);
}

// Q14: Store the first two weighted terms in reverse slots and keep their broadcasts separate.
// Only the middle row uses its Z product directly.
template <int first, int second, bool direct>
static inline __m128 rotateRow(const __m128 &row, const __m128 *world) {
    NiMatrix3 weighted;
    const __m128 firstWeight = _mm_shuffle_ps(row, row, 0x55 * first);
    _mm_store_ps(weighted.m_pEntry[1].m_pt, _mm_mul_ps(world[first], firstWeight));
    const __m128 secondWeight = _mm_shuffle_ps(row, row, 0x55 * second);
    _mm_store_ps(weighted.m_pEntry[0].m_pt, _mm_mul_ps(world[second], secondWeight));
    const __m128 zWeight = _mm_shuffle_ps(row, row, 0xaa);
    __m128 zTerm = _mm_mul_ps(world[2], zWeight);
    if (!direct)
        _mm_store_ps(weighted.m_pEntry[2].m_pt, zTerm);
    return _mm_add_ps(_mm_add_ps(_mm_load_ps(weighted.m_pEntry[0].m_pt),
                                 _mm_load_ps(weighted.m_pEntry[1].m_pt)),
                      direct ? zTerm : _mm_load_ps(weighted.m_pEntry[2].m_pt));
}

// Q14: Inline the product, load inverse rows in descending order and stage the last
// source row separately. Evaluate X first except on the last row. Store rows 2, 0, 1.
static __forceinline NiMatrix3 ComputeRotate(const NiTransform& kDestWorld, const NiMatrix3& kSrcRot) {
    NiTransform inverseTransDest;
    // Q14: The original computes the full inverse here, then replaces the rotation.
    // The translation and scale go unused.
    InvertTransform(kDestWorld, inverseTransDest);
    __m128 kInv[3];
    if (!kDestWorld.m_Rotate.Inverse(inverseTransDest.m_Rotate)) {
        kInv[0] = _mm_setzero_ps();
        kInv[1] = _mm_setzero_ps();
        kInv[2] = _mm_setzero_ps();
    } else {
        kInv[2] = _mm_load_ps(inverseTransDest.m_Rotate.m_pEntry[2].m_pt);
        kInv[1] = _mm_load_ps(inverseTransDest.m_Rotate.m_pEntry[1].m_pt);
        kInv[0] = _mm_load_ps(inverseTransDest.m_Rotate.m_pEntry[0].m_pt);
    }
    __m128 right[2];
    NiMatrix3 result;
    right[0] = _mm_load_ps(kSrcRot.m_pEntry[0].m_pt);
    right[1] = _mm_load_ps(kSrcRot.m_pEntry[1].m_pt);
    right[0] = rotateRow<0, 1, false>(right[0], kInv);
    NiPoint4 last;
    _mm_store_ps(last.m_pt, _mm_load_ps(kSrcRot.m_pEntry[2].m_pt));
    right[1] = rotateRow<0, 1, true>(right[1], kInv);
    _mm_store_ps(result.m_pEntry[2].m_pt, rotateRow<1, 0, false>(_mm_load_ps(last.m_pt), kInv));
    _mm_store_ps(result.m_pEntry[0].m_pt, right[0]);
    _mm_store_ps(result.m_pEntry[1].m_pt, right[1]);
    return result;
}

typedef BSTHashMap<unsigned int, NiGeometry::VertexDist> VertexDistMap;

static_assert(sizeof(VertexDistMap) == 48, "Vertex map size");
typedef VertexDistMap::entry_type VertexEntry;
typedef VertexDistMap::kernel_type VertexKernel;
typedef BSTScatterTableBase<VertexKernel::traits_type> VertexTable;

NiPoint3* NiGeometry_CreateWorldVertices(NiGeometry* geometry);

void BSTScatterTableKernel_NoOpFunctor_NiGeometry(const unsigned int& key, const NiGeometry::VertexDist& value);

// Q14: Keep the table destructor, free entry search, both insertions and rehash visible.
// Cache the allocation before obtaining the memory manager.
// @f4-second-body 0x141bc8e60
void BSTScatterTableBase_dtor_NiGeometry(VertexTable* table) {
    VertexEntry* current = table->pTable;
    if (current) {
        unsigned int count = table->uiSize;
        while (count) {
            --count;
            if (current->pNext) {
                BSTScatterTableKernel_NoOpFunctor_NiGeometry(current->first, current->second);
                current->pNext = 0;
            }
            ++current;
        }
        VertexEntry* allocation = table->pTable;
        MemoryManager::Instance().Deallocate(allocation, false);
        table->uiSize = 0;
        table->uiFree = 0;
        table->pTable = 0;
        table->uiLastFree = 0;
    } else {
        table->uiSize = 0;
        table->uiFree = 0;
        table->uiLastFree = 0;
    }
}

// @f4-second-body 0x141bc94c0
VertexEntry* BSTScatterTableKernel_GetNewEntry_NiGeometry(VertexKernel* kernel, VertexEntry* table) {
    VertexEntry* freeEntry = 0;
    if (kernel->uiFree) {
        // Q14: Form the mask only when an entry is free.
        const unsigned int mask = kernel->uiSize - 1;
        do {
            kernel->uiLastFree = (kernel->uiLastFree - 1) & mask;
            VertexEntry* current = &table[kernel->uiLastFree];
            if (!current->pNext)
                freeEntry = current;
        } while (!freeEntry);
        --kernel->uiFree;
    }
    return freeEntry;
}

// Q14: Use a single success flag in both insertion overloads.
// @f4-second-body 0x141bc97e0
bool BSTScatterTableKernel_SetAt_NiGeometry_VertexDist_BSTScatterTableHeapAllocator(VertexKernel* kernel, VertexEntry* table, unsigned int hash, VertexEntry* entry) {
    bool result = false;
    if (table) {
        VertexEntry* bucket = kernel->Bucket(table, hash);
        if (!bucket->Occupied()) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->pNext = kernel->pTerminator;
            --kernel->uiFree;
            result = true;
        } else {
            VertexEntry* fresh = BSTScatterTableKernel_GetNewEntry_NiGeometry(kernel, table);
            VertexEntry* home = kernel->Bucket(table, kernel->Hash(bucket->QKey()));
            if (bucket == home) {
                memcpy_s(fresh, sizeof(*fresh), entry, sizeof(*entry));
                fresh->pNext = bucket->pNext;
                bucket->pNext = fresh;
            } else {
                VertexEntry* prev = home;
                while (prev->pNext != bucket)
                    prev = prev->pNext;
                memcpy_s(fresh, sizeof(*fresh), bucket, sizeof(*bucket));
                prev->pNext = fresh;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->pNext = kernel->pTerminator;
            }
            result = true;
        }
    }
    return result;
}

// @f4-second-body 0x141bc96a0
void BSTScatterTableBase_Rehash_NiGeometry(VertexTable* table) {
    unsigned int oldSize = table->uiSize;
    VertexEntry* oldTab = table->pTable;
    unsigned int newSize = oldSize ? oldSize * 2 : 8;
    VertexEntry* newTab = static_cast<VertexEntry*>(
        MemoryManager::Instance().Allocate(static_cast<uint64_t>(newSize) * sizeof(VertexEntry), 0, false));
    table->uiSize = newSize;
    table->uiFree = newSize;
    table->pTable = newTab;
    table->uiLastFree = newSize;
    if (newTab) {
        while (newSize) {
            newTab->pNext = 0;
            ++newTab;
            --newSize;
        }
    }
    if (oldTab) {
        VertexEntry* current = oldTab;
        while (oldSize) {
            --oldSize;
            if (current->pNext) {
                unsigned int h = table->Hash(current->first);
                BSTScatterTableKernel_SetAt_NiGeometry_VertexDist_BSTScatterTableHeapAllocator(table, table->pTable, h, current);
            }
            ++current;
        }
        MemoryManager::Instance().Deallocate(oldTab, false);
    }
}

// @f4-second-body 0x141bc8a60
bool BSTScatterTableKernel_SetAt_NiGeometry_VertexDist_NoOpPreviousValueFunctor(VertexKernel* kernel, VertexEntry* apTable, unsigned int auiHash,
                    const unsigned int& arKey, const NiGeometry::VertexDist& arValue,
                    VertexKernel::NoOpPreviousValueFunctor& previous) {
    bool result = false;
    if (apTable) {
        VertexEntry* bucket = kernel->Bucket(apTable, auiHash);
        if (!bucket->Occupied()) {
            bucket->Init(arKey, arValue, kernel->pTerminator);
            --kernel->uiFree;
            result = true;
        } else {
            VertexEntry* entry = bucket;
            do {
                if (entry->QKey() == arKey) {
                    previous(entry->QValue(), arValue);
                    entry->QValue() = arValue;
                    result = true;
                    break;
                }
                entry = entry->pNext;
            } while (entry != kernel->pTerminator);
            if (!result) {
                VertexEntry* fresh = BSTScatterTableKernel_GetNewEntry_NiGeometry(kernel, apTable);
                if (fresh) {
                    VertexEntry* home = kernel->Bucket(apTable, kernel->Hash(bucket->QKey()));
                    if (bucket == home) {
                        fresh->Init(arKey, arValue, bucket->pNext);
                        bucket->pNext = fresh;
                    } else {
                        VertexEntry* prev = home;
                        while (prev->pNext != bucket)
                            prev = prev->pNext;
                        memcpy_s(fresh, sizeof(*fresh), bucket, sizeof(*bucket));
                        prev->pNext = fresh;
                        bucket->Init(arKey, arValue, kernel->pTerminator);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}

// Compares two distances with a small tolerance
inline bool NearlyEqual(float afLeft, float afRight) {
    if (afLeft > afRight)
        return (afLeft - afRight) < 0.001f;
    else
        return (afRight - afLeft) < 0.001f;
}

// Q14: Spell out the matrix product. Load Y before binding the axes, then X and Z.
static inline NiPoint3 RotateNormal(const NiMatrix3& rotate, const NiPoint3& normal) {
    const float y = normal.y;
    const NiPoint4& xAxis = rotate.m_pEntry[0];
    const NiPoint4& yAxis = rotate.m_pEntry[1];
    const NiPoint4& zAxis = rotate.m_pEntry[2];
    const float x = normal.x;
    const float z = normal.z;
    NiPoint3 result;
    result.x = xAxis.v.x * x + yAxis.v.x * y + zAxis.v.x * z;
    result.y = xAxis.v.y * x + yAxis.v.y * y + zAxis.v.y * z;
    result.z = xAxis.v.z * x + yAxis.v.z * y + zAxis.v.z * z;
    return result;
}

// src: PC_PDB_2019 0x141bc7ac0
bool NiGeometry::FixNormals(NiGeometry* apDest, float afTolerance, bool abDisplayMatches, bool abExtrudeMatches) {
    unsigned int iminVert;
    VertexDistMap matches;
    NiGeometry::VertexDist addstruct;
    NiGeometry::VertexDist checkstruct;
    NiGeometry::VertexDist usestruct;

    if (!apDest || this == apDest)
        return false;
    NiPoint3* pSrcVerts = GetVertices();
    unsigned int uiSrcVerts = m_spModelData->m_usVertices;
    if (!pSrcVerts || !uiSrcVerts)
        return false;
    NiPoint3* pDestVerts = apDest->GetVertices();
    unsigned int uiDestVerts = apDest->m_spModelData->m_usVertices;
    if (!pDestVerts || !uiDestVerts)
        return false;
    // Q14: Acquire both views separately. The original reads VertexA for both.
    NiPoint3* pSrcPositions = GetVertices();
    NiPoint3* pDestPositions = apDest->GetVertices();
    NiPoint3* pSrcWorld = NiGeometry_CreateWorldVertices(this);
    if (!pSrcWorld)
        return false;
    NiPoint3* pDestWorld = NiGeometry_CreateWorldVertices(apDest);
    if (!pDestWorld) {
        delete[] pSrcWorld;
        return false;
    }

    // Q14: Assign the rotation after construction to use the row copy operators.
    NiMatrix3 kRotate;
    kRotate = ComputeRotate(apDest->m_kWorld, m_kWorld.m_Rotate);

    // Q14: The original updates this running minimum but never consumes the final value.
    float fOverallMin = FLT_MAX;
    for (unsigned int i = 0; i < uiDestVerts; ++i) {
        iminVert = uiSrcVerts;
        float fMinDist = (afTolerance >= 0.0f) ? afTolerance : FLT_MAX;
        for (unsigned int j = 0; j < uiSrcVerts; ++j) {
            NiPoint3 kDiff = pDestWorld[i] - pSrcWorld[j];
            float fDist = sqrtf(kDiff.x * kDiff.x + kDiff.y * kDiff.y + kDiff.z * kDiff.z);
            if (fDist < fMinDist) {
                iminVert = j;
                fMinDist = fDist;
            }
            if (fDist < fOverallMin)
                fOverallMin = fDist;
        }
        if (iminVert < uiSrcVerts) {
            addstruct.iVertexDest = i;
            addstruct.iVertexDest2 = uiDestVerts;
            addstruct.fDistance = fMinDist;
            if (matches.GetAt(iminVert, checkstruct)) {
                if (NearlyEqual(fMinDist, checkstruct.fDistance)) {
                    addstruct.iVertexDest2 = checkstruct.iVertexDest;
                    matches.SetAt(iminVert, addstruct);
                } else if (fMinDist < checkstruct.fDistance) {
                    matches.SetAt(iminVert, addstruct);
                }
            } else {
                matches.SetAt(iminVert, addstruct);
            }
        }
    }

    // Q14: Initialize the change flag after begin and index the destination for each use.
    unsigned int uiKey = 0;
    VertexDistMap::Iterator kIter = matches.begin();
    bool bChanged = false;
    for (; kIter != matches.end(); ++kIter) {
        kIter.GetKeyValue(uiKey, usestruct);
        pDestVerts[usestruct.iVertexDest] = RotateNormal(kRotate, pSrcVerts[uiKey]);
        pDestVerts[usestruct.iVertexDest].Unitize();
        if (usestruct.iVertexDest2 < uiDestVerts)
            pDestVerts[usestruct.iVertexDest2] = pDestVerts[usestruct.iVertexDest];
        if (abExtrudeMatches) {
            if (plastSource != this)
                pSrcPositions[uiKey] += pSrcVerts[uiKey] * 10.0f;
            pDestPositions[usestruct.iVertexDest] += pDestVerts[usestruct.iVertexDest] * 10.0f;
            if (usestruct.iVertexDest2 < uiDestVerts)
                pDestPositions[usestruct.iVertexDest2] = pDestPositions[usestruct.iVertexDest];
        }
        bChanged = true;
    }

    if (bChanged) {
        if (abExtrudeMatches)
            m_spModelData->MarkAsChanged(3);
        apDest->m_spModelData->MarkAsChanged(3);
    }
    delete[] pSrcWorld;
    delete[] pDestWorld;
    plastSource = this;
    return bChanged;
}
}   // namespace ns_NiGeometry_FixNormals
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
