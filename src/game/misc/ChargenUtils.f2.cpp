// Functions of game/misc/ChargenUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include <new>
#include <math.h>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include <type_traits>
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "Actor.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"

// @f4 0x140cacea0  game/misc/ChargenUtils.cpp:258
struct TrianglePoint {
    float x, y;
    TrianglePoint(float x, float y) : x(x), y(y) {}
    TrianglePoint operator-(const TrianglePoint &p) const {
        return TrianglePoint(x - p.x, y - p.y);
    }
    float dot(const TrianglePoint &p) const {
        return y * p.y + x * p.x;
    }
};

struct BarycentricWeights {
    float a, b, c;
};

extern unsigned S2_ChargenUtils;  // initialized
extern float ftriHeight_ChargenUtils;  // triangle height
extern TrianglePoint p1_ChargenUtils;  // apex point
extern TrianglePoint p2_ChargenUtils;  // left point
extern TrianglePoint p3_ChargenUtils;  // right point
extern TrianglePoint v0_ChargenUtils;  // across edge
extern TrianglePoint v1_ChargenUtils;  // up edge
extern float fdot00;  // across squared
extern float fdot01;  // mixed product
extern float fdot11;  // up squared
extern float finvDenom;  // inverse determinant

// src: reasoned from the three barycentric weights and the fixed triangle vertices
bool ComputeEquilateralTriangleWeights(BarycentricWeights &weights, const TrianglePoint &point) {
    // The first call initializes the vertices, edge vectors, and their dot products.
    if (!(S2_ChargenUtils & (1u << 0))) {
        S2_ChargenUtils |= 1u << 0;
        ftriHeight_ChargenUtils = 3.0f / (2.0f * sqrtf(3.0f));
    }
    const float height = ftriHeight_ChargenUtils;
    if (!(S2_ChargenUtils & (1u << 1))) {
        new (&p1_ChargenUtils) TrianglePoint(0.5f, 0.0f);
        S2_ChargenUtils |= 1u << 1;
    }
    const TrianglePoint &apex = p1_ChargenUtils;
    if (!(S2_ChargenUtils & (1u << 2))) {
        new (&p2_ChargenUtils) TrianglePoint(0.0f, height);
        S2_ChargenUtils |= 1u << 2;
    }
    const TrianglePoint &left = p2_ChargenUtils;
    if (!(S2_ChargenUtils & (1u << 3))) {
        new (&p3_ChargenUtils) TrianglePoint(1.0f, height);
        S2_ChargenUtils |= 1u << 3;
    }
    const TrianglePoint &right = p3_ChargenUtils;
    if (!(S2_ChargenUtils & (1u << 4))) {
        S2_ChargenUtils |= 1u << 4;
        new (&v0_ChargenUtils) TrianglePoint(left - right);
    }
    if (!(S2_ChargenUtils & (1u << 5))) {
        S2_ChargenUtils |= 1u << 5;
        new (&v1_ChargenUtils) TrianglePoint(apex - right);
    }
    const TrianglePoint relative = point - right;
    if (!(S2_ChargenUtils & (1u << 6))) {
        S2_ChargenUtils |= 1u << 6;
        fdot00 = v0_ChargenUtils.dot(v0_ChargenUtils);
    }
    if (!(S2_ChargenUtils & (1u << 7))) {
        S2_ChargenUtils |= 1u << 7;
        fdot01 = v0_ChargenUtils.dot(v1_ChargenUtils);
    }
    const float alongAcross = v0_ChargenUtils.dot(relative);
    if (!(S2_ChargenUtils & (1u << 8))) {
        S2_ChargenUtils |= 1u << 8;
        fdot11 = v1_ChargenUtils.dot(v1_ChargenUtils);
    }
    const float alongUp = v1_ChargenUtils.dot(relative);
    if (!(S2_ChargenUtils & (1u << 9))) {
        S2_ChargenUtils |= 1u << 9;
        finvDenom = 1.0f / (fdot00 * fdot11 - fdot01 * fdot01);
    }
    const float first = (fdot11 * alongAcross - fdot01 * alongUp) * finvDenom;
    const float second = (fdot00 * alongUp - fdot01 * alongAcross) * finvDenom;
    weights.a = first;
    weights.b = second;
    weights.c = 1.0f - first - second;
    return weights.a >= -0.0001f && weights.a <= 1.0001f &&
           weights.b >= -0.0001f && weights.b <= 1.0001f &&
           weights.c >= -0.0001f && weights.c <= 1.0001f;
}

// @f4 0x140cad1b0  game/misc/ChargenUtils.cpp:289
namespace ns_BGSChargenUtils_ConvertWeightToTriangleCoord {

extern unsigned S3_ChargenUtils;
extern float ftriHeight_ChargenUtils_2;
extern NiPoint2 p1_ChargenUtils_2;
extern NiPoint2 p2_ChargenUtils_2;
extern NiPoint2 p3_ChargenUtils_2;

class BGSChargenUtils {
public:
    static bool ConvertWeightToTriangleCoord(NiPoint2& arkOutCoords, const NiPoint3& arkInWeight);
};

// src: PC_PDB_2019 0x140cad1b0
bool BGSChargenUtils::ConvertWeightToTriangleCoord(NiPoint2& arkOutCoords, const NiPoint3& arkInWeight)
{
    float fHeight;
    if (!(S3_ChargenUtils & 1)) {
        S3_ChargenUtils |= 1;
        fHeight = 3.0f / (sqrtf(3.0f) * 2.0f);
        ftriHeight_ChargenUtils_2 = fHeight;
    } else {
        fHeight = ftriHeight_ChargenUtils_2;
    }
    if (!(S3_ChargenUtils & 2)) {
        S3_ChargenUtils |= 2;
        p1_ChargenUtils_2.x = 0.0f;
        p1_ChargenUtils_2.y = fHeight;
    }
    if (!(S3_ChargenUtils & 4)) {
        S3_ChargenUtils |= 4;
        p2_ChargenUtils_2.x = 0.5f;
        p2_ChargenUtils_2.y = 0.0f;
    }
    if (!(S3_ChargenUtils & 8)) {
        S3_ChargenUtils |= 8;
        p3_ChargenUtils_2.x = 1.0f;
        p3_ChargenUtils_2.y = fHeight;
    }
    arkOutCoords.x = p1_ChargenUtils_2.x * arkInWeight.x + p2_ChargenUtils_2.x * arkInWeight.y + p3_ChargenUtils_2.x * arkInWeight.z;
    arkOutCoords.y = p1_ChargenUtils_2.y * arkInWeight.x + p2_ChargenUtils_2.y * arkInWeight.y + p3_ChargenUtils_2.y * arkInWeight.z;
    return arkOutCoords.x >= -0.0001f && arkOutCoords.x <= 1.0001f && arkOutCoords.y >= -0.0001f && arkOutCoords.y <= fHeight + 0.0001f;
}
}   // namespace ns_BGSChargenUtils_ConvertWeightToTriangleCoord

// @f4 0x140cad300  game/misc/ChargenUtils.cpp:305
typedef uint64_t code_t(...);

float BGSChargenUtils_GetBodyMorphOffsetFromTriangleCoord(float *aTriCoord)
{
  float f1;
  float f2;

  f2 = *aTriCoord;
  if (!(0.5 < f2)) {
    f2 = (float)(f2 - aTriCoord[1] * 0.25);
  } else {
    f2 = (float)((f2 * 1.5 - aTriCoord[1] * 0.25) - 0.25);
  }
  f1 = 1.0;
  if ((f2 <= 1.0) && (f1 = 0.0, 0.0 <= f2)) {
    f1 = f2;
  }
  return f1;
}

// @f4 0x140cae6b0  game/misc/ChargenUtils.cpp:818
namespace ns_BGSChargenUtils_SetFacialBoneRegionSliderValue {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap) : p(ap) {}
        const T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
    };
    uint32_t QSize() const { return size; }
    const T* QBuffer() const { return static_cast<const T*>(data); }
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const Key& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        return uiCRC;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<const BSFixedString&>
{
    unsigned int Hash(const BSFixedString& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        return uiCRC;
    }
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue,
                            const typename Traits::key_type& aKey) const
    {
        const entry_type* pResult = 0;
        if (apTable)
        {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pResult;
    }

    template <class PreviousValueFunctor>
    bool SetAt(entry_type* apTable, unsigned int auiHashValue, const typename Traits::key_type& aKey,
               const typename Traits::value_type& aValue, PreviousValueFunctor& arPreviousValueHandler);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
protected:
    bool GetAtImpl(const typename Traits::key_type& aKey, typename Traits::value_type& arValue) const
    {
        const typename Traits::entry_type* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    bool SetAtImpl(const typename Traits::key_type& aKey, const typename Traits::value_type& aValue)
    {
        const unsigned int uiHash = this->Hash(aKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kPrevious;
        while (!BSTScatterTableKernel<Traits>::SetAt(pTable, uiHash, aKey, aValue, kPrevious))
            Rehash();
        return true;
    }

    typename Traits::entry_type* pTable;

private:
    void Rehash();
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapTraits<Key, Value, Table<Key, Value> >, public Table<Key, Value>
{
public:
    bool GetAt(const Key& aKey, Value& arValue) const { return this->GetAtImpl(aKey, arValue); }
    bool SetAt(const Key& aKey, const Value& aValue) { return this->SetAtImpl(aKey, aValue); }
};

namespace BGSCharacterMorph
{
    enum Axis
    {
    };

    class FacialBoneRegion;
    struct Slider;
}

class TESRace
{
public:
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int auiRegionID) const;
    BGSCharacterMorph::Slider* GetMorphSlider(unsigned int auiSliderID) const;
};

// src: PC_PDB_2019 (TESNPC: the race from TESRaceForm at 0x1b8; the members this function uses)
class TESNPC : public TESForm
{
public:
    float GetMorphSliderValue(unsigned int auiSliderID) const;
    void SetMorphSliderValue(unsigned int auiSliderID, float afValue);
    // src: reasoned name (the race from the NPC's race form component)
    TESRace* GetRace() const { return pRace; }

    uint8_t pad_020[0x1b8 - 0x20];   // the actor-base components before TESRaceForm's race
    TESRace* pRace;                   // 0x1b8
};

namespace BGSCharacterMorph
{
    class FacialBoneRegion
    {
    public:
        uint8_t unknown000[0x70];   // the region's transforms, not used here
        BSTArray<unsigned int, BSTArrayHeapAllocator> AssociatedMorphSlidersA;   // 0x70
    };

    // src: PC_PDB_2019 (Slider: the two morph names first)
    struct Slider
    {
        BSFixedString pMorphNamesA[2];
    };
}


class BGSChargenUtils
{
public:
    void SetFacialBoneRegionSliderValue(unsigned int auiRegionID, BGSCharacterMorph::Axis aeAxis, float afValue);

    uint8_t unknown000[0x58];   // BSTEventSource<ChargenCharacterUpdateEvent>
    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    uint8_t unknown068[0x1e8 - 0x68];
    BSTHashMap<unsigned int, int, BSTDefaultScatterTable> SliderAxisMapping;
    uint8_t unknown218[0x4e0 - 0x218];
    BSTHashMap<const BSFixedString&, float, BSTDefaultScatterTable> MorphSliderDeltas;
    unsigned int uiLastCharacterPreset;
    bool bNeedsCustomizationUpdate;
    bool bNeedsFaceUpdate;
    bool bNeedsBodyUpdate;
    bool bNeedsMorphUpdate;
};

// src: PC_PDB_2019 0x140cae6b0
void BGSChargenUtils::SetFacialBoneRegionSliderValue(unsigned int auiRegionID, BGSCharacterMorph::Axis aeAxis,
                                                     float afValue)
{
    const BGSCharacterMorph::FacialBoneRegion* pRegion = pTargetNPC->GetRace()->GetFacialBoneRegion(auiRegionID);
    unsigned int uiCount;
    if (!pRegion || (uiCount = pRegion->AssociatedMorphSlidersA.QSize()) == 0)
        return;

    bool bInverted = false;
    int iAxis = 0;
    unsigned int uiSliderID = 0xFFFFFFFF;
    const unsigned int* pIDs = pRegion->AssociatedMorphSlidersA.QBuffer();
    const unsigned int* pEnd = pIDs + uiCount;
    // Q14: the walk uses the array's iterator against a plain end pointer (as the verified GetFacialBoneRegionSliderValue 0x140cae550)
    for (BSTArray<unsigned int, BSTArrayHeapAllocator>::const_iterator it(pIDs); it.p != pEnd; ++it)
    {
        unsigned int uiID = *it;
        if (SliderAxisMapping.GetAt(uiID, iAxis))
        {
            if (iAxis == aeAxis + 1)
            {
                uiSliderID = uiID;
                break;
            }
            if (iAxis == -1 - aeAxis)
            {
                bInverted = true;
                uiSliderID = uiID;
                break;
            }
        }
    }
    if (!iAxis)
        return;

    float fOldValue = pTargetNPC->GetMorphSliderValue(uiSliderID);
    if (bInverted)
        afValue = -afValue;
    if (fOldValue == afValue)
        return;

    BGSCharacterMorph::Slider* pSlider = pTargetNPC->GetRace()->GetMorphSlider(uiSliderID);
    float leftDelta = 0.0f;
    float rightDelta = 0.0f;
    if (fOldValue < 0.0f)
        leftDelta = afValue < 0.0f ? fOldValue - afValue : fOldValue;
    else if (afValue < 0.0f)
        leftDelta = -afValue;
    if (fOldValue > 0.0f)
        rightDelta = afValue <= 0.0f ? -fOldValue : afValue - fOldValue;
    else if (afValue > 0.0f)
        rightDelta = afValue;
    const float rightValue = rightDelta;  // Q14: copy of rightDelta for its test, kept for the bytes (the PDB lists no such local)
    if ((leftDelta < 0.0f ? -leftDelta : leftDelta) > 0.0f)
        MorphSliderDeltas.SetAt(pSlider->pMorphNamesA[0], leftDelta);
    if ((rightValue < 0.0f ? -rightValue : rightValue) > 0.0f)
        MorphSliderDeltas.SetAt(pSlider->pMorphNamesA[1], rightDelta);

    pTargetNPC->SetMorphSliderValue(uiSliderID, afValue);
    pTargetNPC->AddChange(0x800);
    bNeedsMorphUpdate = true;
}
}   // namespace ns_BGSChargenUtils_SetFacialBoneRegionSliderValue

// @f4 0x140caebe0  game/misc/ChargenUtils.cpp:942
namespace ns_BGSChargenUtils_GetFacialMorphPresetValue {
class TESNPC {
public:
    float GetMorphSliderValue(unsigned int sliderID) const;
};

struct Owner;
void* ScatterTableFindValue(Owner* owner, unsigned int regionID);

namespace BSCRC32 {
void GenerateCRC(unsigned int& result, uint64_t value, unsigned int seed);
}

struct FacialMorphPreset {
    char presetData[0x1c];
    unsigned int sliderID;
};

class FacialMorphPresetArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const FacialMorphPreset& operator[](size_t index) const
    {
        return static_cast<const FacialMorphPreset*>(data)[index];
    }
};

class FacialMorphPresetTable {
    struct Entry {
        const void* region;
        const FacialMorphPresetArray* presets;
        const Entry* next;
    };

public:
    bool GetAt(const void* region, const FacialMorphPresetArray*& presets) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(region), 0);
        const Entry* entry = FindEntry(hash, region);
        const bool found = entry != 0;
        if (found)
            presets = entry->presets;
        return found;
    }

private:
    const Entry* FindEntry(unsigned int hash, const void* region) const
    {
        const Entry* result = 0;
        if (entries) {
            const Entry* entry = entries + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->region == region) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return result;
    }

    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* terminator;
    char allocatorData[8];
    const Entry* entries;
};

class BGSChargenUtils {
public:
    float GetFacialMorphPresetValue(unsigned int regionID, unsigned int& activePreset) const;

private:
    const void* FindRegion(unsigned int regionID) const
    {
        return ScatterTableFindValue(reinterpret_cast<Owner*>(
                                                     const_cast<BGSChargenUtils*>(this)),
                                                 regionID);
    }

    char characterData[0x60];
    const TESNPC* npc;
    char regionData[0x290];
    FacialMorphPresetTable facialMorphPresets;
};

// src: PC_PDB_2019 0x140caebe0
float BGSChargenUtils::GetFacialMorphPresetValue(unsigned int auiRegionID, unsigned int& aruiActivePresetIndex) const
{
    aruiActivePresetIndex = 0;
    float value = 0.0f;
    const void* region = FindRegion(auiRegionID);
    if (region) {
        const FacialMorphPresetArray* presets;
        if (facialMorphPresets.GetAt(region, presets)) {
            const unsigned int count = presets->size;
            for (unsigned int index = 0; index < count; ++index) {
                const unsigned int sliderID = (*presets)[index].sliderID;
                value = npc->GetMorphSliderValue(sliderID);
                if (value != 0.0f) {
                    aruiActivePresetIndex = index;
                    break;
                }
            }
        }
    }
    return value;
}
}   // namespace ns_BGSChargenUtils_GetFacialMorphPresetValue

// @f4 0x140caed00  game/misc/ChargenUtils.cpp:972
namespace ns_BGSChargenUtils_SetFacialMorphPresetValue {
inline bool operator==(const BSFixedString &a, const BSFixedString &b) { return a.pData == b.pData; }
class BGSTextureSet;
namespace BGSCharacterMorph {
struct Group;
struct Preset {
    const char *name;
    BSFixedString morph;
    BGSTextureSet *textureSet;
    signed char flags;
    unsigned id;
};
} // namespace BGSCharacterMorph

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
extern void BSTScatterTableBase_Rehash_BSFixedString_float(void *);
inline unsigned __int64 KeyValue(const BGSCharacterMorph::Group *group) { return (unsigned __int64)group; }
inline unsigned __int64 KeyValue(const BSFixedString &key) { return (unsigned __int64)key.pData; }
template <class K, class V> struct ScatterKernel {
    struct Entry {
        K key;
        V value;
        Entry *next;
        Entry(K k, const V &v, Entry *n) : key(k), value(v), next(n) {}
    };
    unsigned flags, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    typedef typename std::remove_reference<K>::type Key;
    static unsigned Hash(const Key &key) {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, KeyValue(key), 0);
        return hash;
    }
    __forceinline Entry *Find(const Key &key) const {
        unsigned hash = Hash(key);
        Entry *found = 0;
        if (entries) {
            Entry *e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return found;
    }
    __forceinline bool GetAt(const Key &key, V &out) const {
        Entry *found = Find(key);
        bool hit = found != 0;
        if (hit)
            out = found->value;
        return hit;
    }
    __forceinline bool Lookup(const Key &key, V &out) const {
        Entry *found = Find(key);
        Entry *result = 0;
        if (found)
            result = found;
        bool hit = result != 0;
        if (hit)
            out = result->value;
        return hit;
    }
    void SetAt(const Key &key, const V &value);
};

typedef ScatterKernel<const BSFixedString &, float> SliderKernel;
typedef SliderKernel::Entry SliderEntry;
extern SliderEntry *BSTScatterTableKernel_GetNewEntry_BSFixedString_float(SliderKernel *, SliderEntry *);

// The kernel is the first argument, followed by its entry array.
// @f4-second-body 0x140cb51c0
bool BSTScatterTableKernel_SetAt_BSFixedString_float_NoOpPreviousValueFunctor(SliderKernel *self, SliderEntry *apTable, unsigned auiHashValue, const BSFixedString &aKey,
                   const float &aValue, NoOpPreviousValueFunctor &arPreviousValueHandler) {
    bool result = false;
    if (apTable) {
        SliderEntry *bucket = &apTable[auiHashValue & (self->capacity - 1)];
        if (!bucket->next) {
            new (bucket) SliderEntry(aKey, aValue, self->sentinel);
            --self->freeCount;
            result = true;
        } else {
            SliderEntry *entry = bucket;
            do {
                if (entry->key == aKey) {
                    entry->value = aValue;
                    result = true;
                    // A hit skips insertion.
                    return result;
                }
                entry = entry->next;
            } while (entry != self->sentinel);
            SliderEntry *freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_float(self, apTable);
            if (freeEntry) {
                SliderEntry *home = &apTable[SliderKernel::Hash(bucket->key) & (self->capacity - 1)];
                if (bucket == home) {
                    new (freeEntry) SliderEntry(aKey, aValue, bucket->next);
                    bucket->next = freeEntry;
                } else {
                    while (home->next != bucket)
                        home = home->next;
                    memcpy_s(freeEntry, sizeof(SliderEntry), bucket, sizeof(SliderEntry));
                    home->next = freeEntry;
                    new (bucket) SliderEntry(aKey, aValue, self->sentinel);
                }
                result = true;
            } else
                result = false;
        }
    }
    return result;
}

template <class K, class V> __forceinline void ScatterKernel<K, V>::SetAt(const Key &key, const V &value) {
    unsigned hashValue = Hash(key);
    NoOpPreviousValueFunctor previous;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_float_NoOpPreviousValueFunctor(this, entries, hashValue, key, value, previous))
        BSTScatterTableBase_Rehash_BSFixedString_float(this);
}
template <class K, class V> struct ScatterMap {
    void *tableState;
    ScatterKernel<K, V> kernel;
};
class TESNPC {
  public:
    struct Operations {
        void *formOperations[13];
        void (*addChange)(TESNPC *, unsigned);
    } *methods;
    float GetMorphSliderValue(unsigned) const;
    void SetMorphSliderValue(unsigned, float);
};
class BGSChargenUtils {
  public:
    char updateAndActor[0x60];
    TESNPC *pTargetNPC;
    char regionsAndGroups[0x2f0 - 0x68];
    typedef BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator> PresetArray;
    ScatterMap<const BGSCharacterMorph::Group *, PresetArray *> MorphPresets;
    char customizationAndUndo[0x4e0 - 0x320];
    ScatterMap<const BSFixedString &, float> MorphSliderDeltas;
    unsigned uiLastCharacterPreset;
    bool bNeedsCustomizationUpdate, bNeedsFaceUpdate, bNeedsBodyUpdate, bNeedsMorphUpdate;
    const BGSCharacterMorph::Group *GetMorphGroupFromBoneRegion(unsigned) const;
    void SetFacialMorphPresetValue(unsigned, unsigned, float);
};

// The region lookup passes the object as the first argument.
// @f4-second-body 0x140caebe0
float BGSChargenUtils_GetFacialMorphPresetValue(const BGSChargenUtils *self, unsigned auiRegionID, unsigned &aruiActivePresetIndex) {
    using namespace BGSCharacterMorph;
    float result = 0;
    aruiActivePresetIndex = 0;
    const Group *group = self->GetMorphGroupFromBoneRegion(auiRegionID);
    if (group) {
        BGSChargenUtils::PresetArray *presets;
        if (self->MorphPresets.kernel.GetAt(group, presets)) {
            unsigned count = presets->size;
            for (unsigned index = 0; index < count; ++index) {
                result =
                    self->pTargetNPC->GetMorphSliderValue(static_cast<Preset *>(presets->data)[index].id);
                if (result != 0.0f) {
                    aruiActivePresetIndex = index;
                    break;
                }
            }
        }
    }
    return result;
}

// src: PC_PDB_2019 0x140caed00
void BGSChargenUtils::SetFacialMorphPresetValue(unsigned auiRegionID, unsigned auiPresetIndex,
                                                float afValue) {
    using namespace BGSCharacterMorph;
    const Group *group = GetMorphGroupFromBoneRegion(auiRegionID);
    if (!group)
        return;
    PresetArray *presets;
    if (!MorphPresets.kernel.GetAt(group, presets) || auiPresetIndex > presets->size)
        return;
    unsigned activePresetIndex = 0;
    float oldValue = BGSChargenUtils_GetFacialMorphPresetValue(this, auiRegionID, activePresetIndex);
    Preset *active = static_cast<Preset *>(presets->data) + activePresetIndex;
    float fvalue;
    if (auiPresetIndex == activePresetIndex) {
        if (!auiPresetIndex || afValue == oldValue)
            return;
        fvalue = 0;
        MorphSliderDeltas.kernel.Lookup(active->morph, fvalue);
        fvalue += (afValue - oldValue);
        MorphSliderDeltas.kernel.SetAt(active->morph, fvalue);
        pTargetNPC->SetMorphSliderValue(active->id, afValue);
        pTargetNPC->methods->addChange(pTargetNPC, 0x800);
        bNeedsMorphUpdate = true;
        bNeedsCustomizationUpdate = true;
    } else {
        Preset *selected = static_cast<Preset *>(presets->data) + auiPresetIndex;
        if (active) {
            fvalue = 0;
            MorphSliderDeltas.kernel.Lookup(active->morph, fvalue);
            fvalue -= oldValue;
            MorphSliderDeltas.kernel.SetAt(active->morph, fvalue);
            pTargetNPC->SetMorphSliderValue(active->id, 0.0f);
            pTargetNPC->methods->addChange(pTargetNPC, 0x800);
        }
        if (selected) {
            fvalue = 0;
            MorphSliderDeltas.kernel.Lookup(selected->morph, fvalue);
            fvalue += afValue;
            MorphSliderDeltas.kernel.SetAt(selected->morph, fvalue);
            pTargetNPC->SetMorphSliderValue(selected->id, afValue);
            pTargetNPC->methods->addChange(pTargetNPC, 0x800);
        }
        bNeedsMorphUpdate = true;
        bNeedsCustomizationUpdate = !active || !selected || active->textureSet != selected->textureSet;
    }
}
}   // namespace ns_BGSChargenUtils_SetFacialMorphPresetValue

// @f4 0x140cb0210  game/misc/ChargenUtils.cpp:1567
namespace ns_BGSChargenUtils_SetFaceExtraIntensity {
struct TESNPC;
struct PlayerCharacter;

struct FaceGenManager
{
    char pad0[0x3228];
    BSSpinLock pendingTextureUpdateLock;  // 0x3228
};

extern "C" FaceGenManager* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
extern "C" PlayerCharacter* pPlayer_2;

struct Palette
{
    virtual void firstVirtual() {}
    virtual float release() {}
    char pad0[0x18 - 0x08];
    uint32_t eSlot;            // 0x18
    uint16_t usUniqueID;       // 0x1c
    char pad1[0x30 - 0x1e];
    void* ColorValuesA_pBuffer;      // 0x30
};

struct ColorRecord
{
    char pad0[0x30];
    uint32_t color;           // 0x30
    char pad1[0x40 - 0x34];
    uint8_t flags;            // 0x40
};

struct PaletteColor
{
    ColorRecord* record;      // 0x00
    float intensity;          // 0x08
    char pad0[0x18 - 0x0c];
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase
{
    T& operator[](uint32_t index) { return ((T*)this->data)[index]; }
};

struct TESNPC
{
    virtual void slot00() {}
    virtual void GetFormComponentType() {}
    virtual void InitializeDataComponent() {}
    virtual void ClearDataComponent() {}
    virtual void InitComponent() {}
    virtual void slot05() {}
    virtual void slot06() {}
    virtual void InitializeData() {}
    virtual void ClearData() {}
    virtual void Load() {}
    virtual void LoadPartial() {}
    virtual void LoadEdit() {}
    virtual void CreateDuplicateForm() {}
    virtual void AddChange(uint32_t flags) {}  // 0x68
};

struct BGSChargenUtils
{
    char pad0[0x60];
    TESNPC* pTargetNPC;                                     // 0x60
    char pad1[0x370 - 0x68];
    BSTArray<BSTArray<Palette*>*> FaceExtraEntriesA;  // 0x370
    uint32_t uiTempFaceExtra;                               // 0x388
    char pad2[0x514 - 0x38c];
    bool bNeedsCustomizationUpdate;                         // 0x514
    void SetFaceExtraIntensity(uint32_t groupIndex, uint32_t entryIndex, float intensity, bool temporary);
};

extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);
void TESNPC_SetTintingData(TESNPC* npc, uint16_t index, float intensity, uint32_t color);
TESNPC* Actor_GetNPC(PlayerCharacter* player);
void PlayerCharacter_SetTintingData(PlayerCharacter* player, uint16_t index, float intensity, uint32_t color);
int BGSCharacterTint_GetEntryType(uint32_t type);
uint32_t BGSCharacterTint_Template_Palette_GetDefaultColor(Palette* entry);
uint32_t BGSChargenUtils_GetFaceExtraColorIndex(BGSChargenUtils* self, uint32_t groupIndex, uint32_t entryIndex);
}

// Sets the intensity of one face-extra tint entry.  // src: PDB 1.10.155
void BGSChargenUtils::SetFaceExtraIntensity(uint32_t aGroupIndex, uint32_t aEntryIndex, float afIntensity, bool abTemporary)
{
    if (aGroupIndex >= FaceExtraEntriesA.size)
        return;

    BSSpinLock_Lock(&BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->pendingTextureUpdateLock, nullptr);

    BSTArray<Palette*>* entries = FaceExtraEntriesA[aGroupIndex];
    if (entries != nullptr && aEntryIndex < entries->size)
    {
        Palette* entry = (*entries)[aEntryIndex];
        if (entry != nullptr)
        {
            float zero = 0.0f;
            uint32_t defaultColor = 0xFFFFFFFF;

            if (afIntensity > zero)
            {
                if (aEntryIndex == uiTempFaceExtra)
                    uiTempFaceExtra = defaultColor;

                if (abTemporary)
                {
                    uint32_t tempIndex = uiTempFaceExtra;
                    if (tempIndex < 0xFFFFFFFFu && aEntryIndex != tempIndex)
                    {
                        Palette* tempEntry = (*entries)[tempIndex];
                        TESNPC_SetTintingData(pTargetNPC, tempEntry->usUniqueID, zero, defaultColor);
                        if (Actor_GetNPC(pPlayer_2) == pTargetNPC)
                            PlayerCharacter_SetTintingData(pPlayer_2, tempEntry->usUniqueID, zero, defaultColor);
                        uiTempFaceExtra = defaultColor;
                    }
                }
            }

            if (afIntensity <= zero)
                goto applyTint;

            if (BGSCharacterTint_GetEntryType(entry->eSlot) == 1)
            {
                uint32_t colorIndex = BGSChargenUtils_GetFaceExtraColorIndex(this, aGroupIndex, aEntryIndex);
                float paletteIntensity;
                if (colorIndex == 0xFFFFFFFF)
                {
                    defaultColor = BGSCharacterTint_Template_Palette_GetDefaultColor(entry);
                    paletteIntensity = entry->release();
                }
                else
                {
                    PaletteColor* colors = (PaletteColor*)entry->ColorValuesA_pBuffer;
                    defaultColor = 0;
                    PaletteColor& palette = colors[colorIndex];
                    if ((palette.record->flags & 2) == 0)
                        defaultColor = palette.record->color;
                    paletteIntensity = palette.intensity;
                }
                if (paletteIntensity > zero)
                    afIntensity = paletteIntensity;
            }

        applyTint:
            TESNPC_SetTintingData(pTargetNPC, entry->usUniqueID, afIntensity, defaultColor);
            if (Actor_GetNPC(pPlayer_2) == pTargetNPC)
                PlayerCharacter_SetTintingData(pPlayer_2, entry->usUniqueID, afIntensity, defaultColor);

            if (abTemporary)
                uiTempFaceExtra = aEntryIndex;
            else
                pTargetNPC->AddChange(0x800);

            bNeedsCustomizationUpdate = true;
        }
    }

    BSSpinLock* spinLock = &BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->pendingTextureUpdateLock;
    long lockCount = (long)spinLock->lockCount;
    if (lockCount - 1 == 0)
    {
        spinLock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&spinLock->lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&spinLock->lockCount);
    }
}
}   // namespace ns_BGSChargenUtils_SetFaceExtraIntensity

// @f4 0x140cb2910  bscore/bsthashmaputils.h:265
namespace ns_ChargenUtils_lambda_a826d946_operator_call {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}


template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }
};

template <class K, class V>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

struct CompareMapFunctor {
    const BSTHashMap<uint32_t, float>& otherMap;
    bool& bEqual;
};

// src: PC_PDB_2019 0x140cb2910
int ChargenUtils_lambda_a826d946_operator_call(const CompareMapFunctor* self, const uint32_t& CurKey, const float& CurValue)
{
    float otherValue;
    if (!self->otherMap.GetAt(CurKey, otherValue) || otherValue != CurValue)
        self->bEqual = false;
    return self->bEqual != false;
}
}   // namespace ns_ChargenUtils_lambda_a826d946_operator_call

// @f4 0x140cb3ab0  bscore/bsthashmaputils.h:261
namespace ns_BSContainer_CompareMaps_unsigned_int_float_BSTDefaultScatterTable {
enum ForEachResult {
    FER_BREAK,
    FER_CONTINUE
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}


template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    typedef V ValueType;
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    uint32_t GetSize() const { return size - freeCount; }
    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class E>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator() : entry(0), last(0) {}
    BSTScatterTableIterator(E* apTable, uint32_t size) : entry(0), last(0)
    {
        if (apTable) {
            entry = apTable;
            last = apTable + size;
            Skip();
        }
    }
    explicit BSTScatterTableIterator(E* apEnd) : entry(apEnd), last(apEnd) {}

    bool IsValid() const { return entry >= last || !entry->IsEmpty(); }
    void Skip()
    {
        while (!IsValid())
            ++entry;
    }

    BSTScatterTableIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && entry->IsEmpty());
        return *this;
    }
    bool operator!=(const BSTScatterTableIterator& other) const { return entry != other.entry; }
    E* operator->() const { return entry; }
    E& operator*() const { return *entry; }

    typename E::ValueType& GetItem() const { return entry->second; }

    E* entry;
    E* last;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    typedef BSTScatterTableIterator<typename Kernel::Entry> iterator;

    iterator begin() const
    {
        return iterator(this->entries, this->size);
    }
    iterator end() const { return iterator(this->entries ? this->entries + this->size : 0); }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    typedef BSTScatterTableIterator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> > iterator;

    iterator begin() const { return table.begin(); }
    iterator end() const { return table.end(); }

    template <class F>
    void ForEach(F& functor) const
    {
        iterator iter = begin();
        iterator iterEnd = end();
        ForEachResult result = FER_CONTINUE;
        for (; iter != iterEnd && result == FER_CONTINUE; ++iter)
            result = functor(iter->first, iter->second);
    }

    uint32_t GetSize() const { return table.GetSize(); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class K, class V, template <class, class> class Table>
struct CompareFunctor {
    CompareFunctor(const BSTHashMap<K, V, Table>& map, bool& same) : other(map), result(same) {}
    ForEachResult operator()(const K& key, const V& value) const
    {
        V otherValue;
        if (!other.GetAt(key, otherValue) || otherValue != value)
            result = false;
        return result ? FER_CONTINUE : FER_BREAK;
    }

    const BSTHashMap<K, V, Table>& other;
    bool& result;
};

namespace BSContainer {
template <class K, class V, template <class, class> class Table>
bool CompareMaps(const BSTHashMap<K, V, Table>& arHashMap, const BSTHashMap<K, V, Table>& arHashMapComp)
{
    bool bresult = arHashMap.GetSize() == arHashMapComp.GetSize();
    if (bresult) {
        CompareFunctor<K, V, Table> functor(arHashMapComp, bresult);
        arHashMap.ForEach(functor);
    }
    return bresult;
}

// src: PC_PDB_2019 0x140cb3ab0
template bool CompareMaps<unsigned int, float, BSTDefaultScatterTable>(const BSTHashMap<unsigned int, float, BSTDefaultScatterTable>&, const BSTHashMap<unsigned int, float, BSTDefaultScatterTable>&);
}
}   // namespace ns_BSContainer_CompareMaps_unsigned_int_float_BSTDefaultScatterTable
