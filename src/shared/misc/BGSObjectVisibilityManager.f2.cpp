// Functions of shared/misc/BGSObjectVisibilityManager in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "Setting.h"
#include "BSTSingletonImplicit.h"
#include "BSPointerHandle.h"
#include "TESForm.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"

// @f4 0x1401b8c10  shared/misc/BGSObjectVisibilityManager.cpp:117
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// Flag-only NiPoint3A with 16-byte alignment and operator+ (shared NiPoint3A.h omits both).
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    NiPoint3A(const __m128& kV) { *this = kV; }
    const NiPoint3A& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    const NiPoint3A& operator=(const NiPoint3A& pt) { *this = pt; return *this; }
    const NiPoint3A& operator=(const __m128& kV) { *reinterpret_cast<__m128*>(this) = kV; return *this; }
    operator __m128() const { return *reinterpret_cast<const __m128*>(this); }
    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(*this, pt)); }
};

static_assert(sizeof(NiPoint3A) == 0x10, "NiPoint3A layout");

// Flag-only NiPoint4 with opt-in empty default constructor (shared NiPoint4.h omits NiPoint4()).
class __declspec(align(16)) NiPoint4
{
public:
    struct NiPoint4Struct
    {
        float x;
        float y;
        float z;
        float w;
    };
    union
    {
        NiPoint4Struct v;
        float m_pt[4];
    };
    NiPoint4() {}
    void Set(float afX, float afY, float afZ, float afW) { v.x = afX; v.y = afY; v.z = afZ; v.w = afW; }
    const NiPoint4& operator=(const NiPoint4& arPt) { Set(arPt.v.x, arPt.v.y, arPt.v.z, arPt.v.w); return *this; }
};

// Flag-only NiMatrix3 with empty default ctor and 3x16B SIMD copy ctor (shared NiMatrix3.h omits both).
class NiMatrix3
{
public:
    NiMatrix3() {}
    NiMatrix3(const NiMatrix3& m)
    {
        _mm_store_ps(m_pEntry[0].m_pt, _mm_load_ps(m.m_pEntry[0].m_pt));
        _mm_store_ps(m_pEntry[1].m_pt, _mm_load_ps(m.m_pEntry[1].m_pt));
        _mm_store_ps(m_pEntry[2].m_pt, _mm_load_ps(m.m_pEntry[2].m_pt));
    }

    NiPoint4 m_pEntry[3];
};

class TESBoundObject : public TESForm {};

// Flag-only OBJ_REFR and TESObjectREFR needed so OBJ_REFR::Location uses 16-byte aligned NiPoint3A.
struct OBJ_REFR
{
    unsigned char pad_0000[0x10];
    NiPoint3A Location;                 // 0x10 (TESObjectREFR + 0xd0)
    TESBoundObject* pObjectReference;   // 0x20 (TESObjectREFR + 0xe0)
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

class TESObjectREFR : public TESForm
{
public:
    float GetScale() const;
    NiMatrix3& GetOrientation(NiMatrix3& arOrientation) const;
    ObjectHandle GetHandle();

    unsigned char pad_0020[0xa0];
    OBJ_REFR data;                      // 0xc0
    unsigned char pad_00e8[0x28];
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern SettingT<GameSettingCollection> fObjectVisibilityExtentsOffset;

extern "C" {
    extern unsigned int boxShapeTypeID_CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType;
}

// src: PC_PDB_2019 CombatFlagsT<char> (0x1401ba410)
template<class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags = 0) : Flags(aFlags) {}

    T Flags;
};

// src: PC_PDB_2019 CombatMathUtilities::Shape (0x1401ba5f0), ShapeT<Box> (0x1401ba420), Box (0x1401ba4b0)
namespace CombatMathUtilities
{
    class Shape
    {
    public:
        Shape(unsigned int auiType) : usID(0), ucType(static_cast<unsigned char>(auiType)), Flags(0) {}

        unsigned short usID;
        unsigned char ucType;
        CombatFlagsT<char> Flags;
    };

    template<class T>
    class ShapeT : public Shape
    {
    public:
        ShapeT() : Shape(boxShapeTypeID_CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType) {}
    };

    class Box : public ShapeT<Box>
    {
    public:
        Box(const NiPoint3& arCenter, const NiPoint3& arHalfExtents, const NiMatrix3& arOrientation)
            : Orientation(arOrientation), Center(arCenter), HalfExtents(arHalfExtents) {}

        NiMatrix3 Orientation;
        NiPoint3 Center;
        NiPoint3 HalfExtents;
    };
}

static_assert(sizeof(CombatMathUtilities::Box) == 0x60, "visibility box layout");

// src: PC_PDB_2019 BSTTuple<CombatMathUtilities::Box,float> (0x1401ba3c0)
template<class T1, class T2>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const T1& arFirst, const T2& arSecond) : First(arFirst), Second(arSecond) {}

    T1 First;
    T2 Second;
};

template<class K> struct BSTScatterTableDefaultHashPolicy;

template<class K, class V, class Storage>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* next;
};

template<class K, class V, class Storage, class HashPolicy, class Allocator, int InitialSize>
struct BSTScatterTableTraits
{
    typedef K Key;
    typedef V Value;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template<class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::Entry Entry;
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;

    struct NoOpPreviousValueFunctor { void operator()(const Value&) const {} };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& aKey, const Value& aValue);
    Entry* GetNewEntry(Entry* apTable);

    template<class PreviousValueFunctor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, PreviousValueFunctor& aPreviousValueFunctor);

    // src: PC_PDB_2019 0x1401b98e0
    template<class Result>
    inline bool GetAt(const Entry* apTable, unsigned int auiHashValue, const Key& aKey, Result& aValue) const
    {
        const Entry* result = 0;
        if (apTable) {
            const Entry* entry = apTable + (auiHashValue & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        const bool found = result != 0;
        if (found)
            aValue = result->value;
        return found;
    }

protected:
    unsigned int unk00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* sentinel;
    unsigned __int64 allocatorUnk18;
    Entry* entries;
};

// src: PC_PDB_2019 0x1401badd0
template<class Traits>
void BSTScatterTableKernel<Traits>::ConstructEntry(Entry* apEntry, Entry* apNext, const Key& aKey, const Value& aValue)
{
    apEntry->key = aKey;
    apEntry->value = aValue;
    apEntry->next = apNext;
}

// src: PC_PDB_2019 0x1401b9d60
template<class Traits>
template<class PreviousValueFunctor>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, PreviousValueFunctor& aPreviousValueFunctor)
{
    if (!apTable)
        return false;

    Entry* entry = apTable + (auiHashValue & (capacity - 1));
    if (!entry->next) {
        ConstructEntry(entry, sentinel, aKey, aValue);
        --freeCount;
        return true;
    }

    Entry* cur = entry;
    do {
        if (cur->key == aKey) {
            aPreviousValueFunctor(cur->value);
            cur->value = aValue;
            return true;
        }
        cur = cur->next;
    } while (cur != sentinel);

    Entry* newEntry = GetNewEntry(apTable);
    if (!newEntry)
        return false;

    unsigned int existingHash;
    BSCRC32::GenerateCRC(existingHash, entry->key.iBits, 0);
    Entry* head = apTable + (existingHash & (capacity - 1));
    if (entry == head) {
        ConstructEntry(newEntry, entry->next, aKey, aValue);
        entry->next = newEntry;
    } else {
        Entry* prev = head;
        while (prev->next != entry)
            prev = prev->next;
        *newEntry = *entry;
        prev->next = newEntry;
        ConstructEntry(entry, sentinel, aKey, aValue);
    }
    return true;
}

template<class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;

    static unsigned int Hash(const unsigned int& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }

    static unsigned int Hash(const ObjectHandle& handle)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, handle.iBits, 0);
        return hash;
    }

    inline bool GetAt(const Key& key, Value& value) const
    {
        return BSTScatterTableKernel<Traits>::GetAt(entries, Hash(key), key, value);
    }

    inline void SetAt(const Key& key, const Value& value)
    {
        SetAtHashed(key, value, Hash(key));
    }

    inline void SetAtHashed(const Key& key, const Value& value, unsigned int hash)
    {
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previous;
        while (!BSTScatterTableKernel<Traits>::SetAt(entries, hash, key, value, previous))
            Rehash();
    }

private:
    void Rehash();
};

// src: PC_PDB_2019 0x1401bb420
#ifdef __clang__
// The standalone implementation allocates a new entry array before reinserting.
void RehashVisibilityBounds(void*)
    __asm__("?BSTScatterTableBase_Rehash_CombatMathUtilities@BSTScatterTable@ns_BSTScatterTableBase_Rehash_CombatMathUtilities@@QEAAXXZ");
template<class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    RehashVisibilityBounds(this);
}
#else
template<class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    unsigned int oldCap = this->capacity;
    Entry* oldEntries = this->entries;
    unsigned int newCap = oldCap ? (oldCap * 2) : 8;
    this->capacity = newCap;
    this->freeCount = newCap;
    this->lastFree = newCap;
    if (oldEntries) {
        for (unsigned int i = 0; i < oldCap; ++i) {
            if (oldEntries[i].next) {
                typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor prev;
                BSTScatterTableKernel<Traits>::SetAt(this->entries, Hash(oldEntries[i].key), oldEntries[i].key, oldEntries[i].value, prev);
            }
        }
    }
}

#endif
typedef BSTTuple<CombatMathUtilities::Box, float> VisibilityBounds;

template<class K, class V> struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<Entry>, 8> > Base;
};

struct BSTHashMapHead { unsigned __int64 unk00; };

template<class K, class V, template<class, class> class Table>
class BSTHashMap : public BSTHashMapHead, public Table<K, V>::Base {};

class BGSObjectVisibilityManager : public TESForm, public BSTSingletonImplicit<BGSObjectVisibilityManager>
{
public:
    struct ObjectVisibilityData
    {
        NiPoint3 Min;
        NiPoint3 Max;
    };

    void AddReference(TESObjectREFR& arRef);

private:
    BSTHashMap<unsigned int, ObjectVisibilityData, BSTDefaultScatterTable> ObjectVisibilityMap;   // 0x20
    BSTHashMap<ObjectHandle, VisibilityBounds, BSTDefaultScatterTable> ReferenceVisibilityMap;   // 0x50
};

static_assert(sizeof(BGSObjectVisibilityManager) == 0x80, "visibility manager layout");

// src: PC_PDB_2019 0x1401b8c10
void BGSObjectVisibilityManager::AddReference(TESObjectREFR& arRef)
{
    const TESBoundObject* object = arRef.data.pObjectReference;
    const bool hasVisibility = (object->sInGameFormFlags >> 1) & 1;
    if (!hasVisibility)
        return;

    ObjectVisibilityData data;
    if (!ObjectVisibilityMap.GetAt(object->GetFormID(), data))
        return;

    // Shift the midpoint vertically by half the extents offset and transform into world space.
    const NiPoint3A offset(NiPoint3(0.0f, 0.0f, fObjectVisibilityExtentsOffset.Float() * -0.5f));
    const NiPoint3 middle = NiPoint3(data.Min.x + data.Max.x,
                                     data.Max.y + data.Min.y,
                                     data.Max.z + data.Min.z) * arRef.GetScale() * 0.5f;
    NiMatrix3 orientation;
    const NiMatrix3& rotation = arRef.GetOrientation(orientation);
    NiPoint3A rotated;
    rotated.x = rotation.m_pEntry[0].v.x * middle.x + rotation.m_pEntry[1].v.x * middle.y + rotation.m_pEntry[2].v.x * middle.z;
    rotated.y = rotation.m_pEntry[0].v.y * middle.x + rotation.m_pEntry[1].v.y * middle.y + rotation.m_pEntry[2].v.y * middle.z;
    rotated.z = rotation.m_pEntry[0].v.z * middle.x + rotation.m_pEntry[1].v.z * middle.y + rotation.m_pEntry[2].v.z * middle.z;
    const NiPoint3A sum = offset + rotated;
    const NiPoint3 center = sum;

    const float inset = fObjectVisibilityExtentsOffset.Float();
    const NiPoint3 padding(inset, inset, inset * 0.5f);
    const NiPoint3 half = (data.Max - data.Min) * arRef.GetScale() * 0.5f;
    const NiPoint3 extent = half - padding;
    if (extent.x > 0.0f && extent.y > 0.0f && extent.z > 0.0f) {
        ReferenceVisibilityMap.SetAt(arRef.GetHandle(),
            VisibilityBounds(CombatMathUtilities::Box(arRef.data.Location + NiPoint3A(center), extent, orientation), extent.Length()));
    }
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
