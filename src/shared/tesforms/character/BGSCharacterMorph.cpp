// Functions of shared/tesforms/character/BGSCharacterMorph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include "shared/ChainTarget.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/TableEntry.h"

// @f4 0x1402a2c30  shared/tesforms/character/BGSCharacterMorph.cpp:69
namespace ns_BGSCharacterMorph_Transform_operator_assign {
struct LocalS { uint32_t f0,f1,f2,f3,f4,f5,f6,f7,f8; };
void BGSCharacterMorph_Transform_operator_assign(LocalS* self, LocalS* arCopy)
{
    self->f0 = arCopy->f0; self->f1 = arCopy->f1; self->f2 = arCopy->f2;
    self->f3 = arCopy->f3; self->f4 = arCopy->f4; self->f5 = arCopy->f5;
    self->f6 = arCopy->f6; self->f7 = arCopy->f7; self->f8 = arCopy->f8;
}
}   // namespace ns_BGSCharacterMorph_Transform_operator_assign

// @f4 0x1402a2ce0  shared/tesforms/character/BGSCharacterMorph.cpp:51
// Stand-ins (Q5 flagged until include/ has the types).
struct Row {
    float x;
    float y;
    float z;

    void operator+=(const Row& o) {
        x += o.x;
        y += o.y;
        z += o.z;
    }
};

struct Mat3x3 {
    Row r0;
    Row r1;
    Row r2;

    void BGSCharacterMorph_Transform_operator_add_assign(Mat3x3* o);
};

void Mat3x3::BGSCharacterMorph_Transform_operator_add_assign(Mat3x3* o)
{
    r0 += o->r0;
    r1 += o->r1;
    r2 += o->r2;
}

// @f4 0x1402a2d70  shared/tesforms/character/BGSCharacterMorph.cpp:60
namespace ns_BGSCharacterMorph_Transform_operator_mul_assign {
// src: PC_PDB_2019 0x1402a2d70

struct NiPoint3
{
    float x; // +0x00
    float y; // +0x04
    float z; // +0x08

    NiPoint3& operator*=(float afScalar);
};

struct BGSCharacterMorph
{
    struct Transform
    {
        NiPoint3 kPosition; // +0x00
        NiPoint3 kRotation; // +0x0C
        NiPoint3 kScale;    // +0x18

        void operator*=(float afScalar);
    };
};

NiPoint3& NiPoint3::operator*=(float afScalar)
{
    x *= afScalar;
    y *= afScalar;
    z *= afScalar;
    return *this;
}

void BGSCharacterMorph::Transform::operator*=(float afScalar)
{
    kPosition *= afScalar;
    kRotation *= afScalar;
    kScale *= afScalar;
}
}   // namespace ns_BGSCharacterMorph_Transform_operator_mul_assign

// @f4 0x1402a2df0  shared/tesforms/character/BGSCharacterMorph.cpp:78
struct MorphPoint {
  float x, y, z;
};

struct FaceMorphValues {
  MorphPoint position, rotation;
  float scale;
  float extra[2];
};

struct MorphWriter {
  unsigned char *begin;
  unsigned length;
  unsigned char *cursor;

  void write(float value) {
    const unsigned char *bytes = reinterpret_cast<const unsigned char *>(&value);
    for (unsigned i = 0; i < sizeof(value); ++i) {
      *cursor = bytes[i];
      ++cursor;
    }
  }
};

void BGSCharacterMorph_Transform_SaveTo(const FaceMorphValues &morph, MorphWriter &writer) {
  writer.write(morph.position.x);
  writer.write(morph.position.y);
  writer.write(morph.position.z);
  writer.write(morph.rotation.x);
  writer.write(morph.rotation.y);
  writer.write(morph.rotation.z);
  writer.write(morph.scale);
  writer.write(morph.extra[0]);
  writer.write(morph.extra[1]);
}

// @f4 0x1402a3300  shared/tesforms/character/BGSCharacterMorph.cpp:120
namespace ns_BGSCharacterMorph_TransformMinMax_CalcWeightedTransform {
// src: PC_PDB_2019 0x1402a3300

namespace BGSCharacterMorph
{

struct Transform
{
    NiPoint3 kPosition;
    NiPoint3 kRotation;
    NiPoint3 kScale;
};

struct TransformMinMax
{
    Transform Minima;
    Transform Maxima;

    void CalcWeightedTransform(Transform& arResult, Transform const& arWeights, float aIntensity) const;
};

}

extern "C"
{

    extern const float DEG_TO_RAD_BGSCharacterMorph;  // DEG_TO_RAD
}

static inline void ScaleRad(NiPoint3& p, float f) throw()
{
    p.x = p.x * f;
    p.y = p.y * f;
    p.z = p.z * f;
}

// A positive weight selects the maximum, otherwise the minimum is used with
// its sign flipped.
static inline float Weighted(float aWeight, float aMin, float aMax)
{
    if (aWeight > 0.0f)
        return aWeight * aMax;
    return -(aWeight * aMin);
}

void BGSCharacterMorph::TransformMinMax::CalcWeightedTransform(BGSCharacterMorph::Transform& arResult, BGSCharacterMorph::Transform const& arWeights, float aIntensity) const
{
    arResult.kPosition.x = Weighted(arWeights.kPosition.x, Minima.kPosition.x, Maxima.kPosition.x) * aIntensity;
    arResult.kPosition.y = Weighted(arWeights.kPosition.y, Minima.kPosition.y, Maxima.kPosition.y) * aIntensity;
    arResult.kPosition.z = Weighted(arWeights.kPosition.z, Minima.kPosition.z, Maxima.kPosition.z) * aIntensity;

    arResult.kRotation.x = Weighted(arWeights.kRotation.x, Minima.kRotation.x, Maxima.kRotation.x) * aIntensity;
    arResult.kRotation.y = Weighted(arWeights.kRotation.y, Minima.kRotation.y, Maxima.kRotation.y) * aIntensity;
    float rotationZ = Weighted(arWeights.kRotation.z, Minima.kRotation.z, Maxima.kRotation.z);
    float degreesToRadians = DEG_TO_RAD_BGSCharacterMorph;
    arResult.kRotation.z = rotationZ * aIntensity;

    ScaleRad(arResult.kRotation, degreesToRadians);

    arResult.kScale.x = Weighted(arWeights.kScale.x, Minima.kScale.x, Maxima.kScale.x) * aIntensity;
    arResult.kScale.y = Weighted(arWeights.kScale.x, Minima.kScale.y, Maxima.kScale.y) * aIntensity;
    arResult.kScale.z = Weighted(arWeights.kScale.x, Minima.kScale.z, Maxima.kScale.z) * aIntensity;
}
}   // namespace ns_BGSCharacterMorph_TransformMinMax_CalcWeightedTransform

// @f4 0x1402a35e0  shared/tesforms/character/BGSCharacterMorph.cpp:153
namespace ns_BGSCharacterMorph_FacialBoneRegion_GetEffectiveAxes {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::TransformMinMax: the minimum and maximum transforms, nine floats each)
    struct TransformMinMax
    {
        float fMin[9];   // 0x00
        float fMax[9];   // 0x24
    };
}

// A hash map: 24-byte entries (key, value, next); a free entry has no next pointer.
// src: PC_PDB_2019 (BSTHashMap; layout from its use)
template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key kKey;          // 0x00
        Value kValue;      // 0x08
        Entry* pNext;      // 0x10
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}
        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (!IsValid());
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pEnd = pEntries + uiCapacity;
            it.pEntry = pEntries;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

    // Visits the entries until the functor stops.
    template <class F>
    __forceinline BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        iterator it = begin();
        const iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = arFunctor(it->kKey, it->kValue);
        return eResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
    unsigned __int64 uiPad18;   // 0x18
    Entry* pEntries;            // 0x20
};

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::FacialBoneRegion: its bones at 0x48; layout from its use)
    class FacialBoneRegion
    {
    public:
        unsigned int GetEffectiveAxes() const;

        char cData00[0x40];
        unsigned __int64 uiMapPad40;                                  // 0x40 (the map's first 8 bytes)
        BSTHashMap<BSFixedString, TransformMinMax*> BoneMinMaxMap;    // 0x48 (the map's scatter table; the PDB map starts at 0x40)
    };

    namespace
    {
        // The captures of the lambda that adds the axes each bone moves to the result.
        struct AxesCollector;
    }
}

// The body of that lambda (the game's lambda operator()), compiled as its own function: marks each axis that the
// minimum or the maximum moves.
static BSContainer::ForEachResult BGSCharacterMorph_lambda_8bf1454f_operator_call(const BGSCharacterMorph::AxesCollector* apClosure, const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax);

namespace BGSCharacterMorph
{
    namespace
    {
        struct AxesCollector
        {
            BSContainer::ForEachResult operator()(const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax) const
            {
                return BGSCharacterMorph_lambda_8bf1454f_operator_call(this, arBoneName, apMinMax);
            }

            unsigned int* puiAxes;
        };
    }
}

static BSContainer::ForEachResult BGSCharacterMorph_lambda_8bf1454f_operator_call(const BGSCharacterMorph::AxesCollector* apClosure, const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax)
{
    if (apMinMax)
    {
        if (apMinMax->fMin[0] != 0.0f)
            *apClosure->puiAxes |= 0x1;
        if (apMinMax->fMax[0] != 0.0f)
            *apClosure->puiAxes |= 0x1;
        if (apMinMax->fMin[1] != 0.0f)
            *apClosure->puiAxes |= 0x2;
        if (apMinMax->fMax[1] != 0.0f)
            *apClosure->puiAxes |= 0x2;
        if (apMinMax->fMin[2] != 0.0f)
            *apClosure->puiAxes |= 0x4;
        if (apMinMax->fMax[2] != 0.0f)
            *apClosure->puiAxes |= 0x4;
        if (apMinMax->fMin[3] != 0.0f)
            *apClosure->puiAxes |= 0x8;
        if (apMinMax->fMax[3] != 0.0f)
            *apClosure->puiAxes |= 0x8;
        if (apMinMax->fMin[4] != 0.0f)
            *apClosure->puiAxes |= 0x10;
        if (apMinMax->fMax[4] != 0.0f)
            *apClosure->puiAxes |= 0x10;
        if (apMinMax->fMin[5] != 0.0f)
            *apClosure->puiAxes |= 0x20;
        if (apMinMax->fMax[5] != 0.0f)
            *apClosure->puiAxes |= 0x20;
        if (apMinMax->fMin[6] != 0.0f)
            *apClosure->puiAxes |= 0x40;
        if (apMinMax->fMax[6] != 0.0f)
            *apClosure->puiAxes |= 0x40;
        if (apMinMax->fMin[7] != 0.0f)
            *apClosure->puiAxes |= 0x80;
        if (apMinMax->fMax[7] != 0.0f)
            *apClosure->puiAxes |= 0x80;
        if (apMinMax->fMin[8] != 0.0f)
            *apClosure->puiAxes |= 0x100;
        if (apMinMax->fMax[8] != 0.0f)
            *apClosure->puiAxes |= 0x100;
    }
    return BSContainer::kContinue;
}

// src: PC_PDB_2019 0x1402a35e0
unsigned int BGSCharacterMorph::FacialBoneRegion::GetEffectiveAxes() const
{
    unsigned int uiaxes = 0;
    const AxesCollector kCollector = { &uiaxes };
    BoneMinMaxMap.ForEach(kCollector);
    return uiaxes;
}
}   // namespace ns_BGSCharacterMorph_FacialBoneRegion_GetEffectiveAxes

// @f4 0x1402a3690  shared/tesforms/character/BGSCharacterMorph.cpp:31
extern const char* const ppWeightComponentNamesA[];

// src: Thin, Muscular and Fat entries used in character bone-scale filenames.
const char* GetBodyMorphName(int morphIndex)
{
    return ppWeightComponentNamesA[morphIndex];
}

// @f4 0x1402a36b0  shared/tesforms/character/BGSCharacterMorph.cpp:21
extern void* ppBodyMorphRegionNamesA[];

void* BGSCharacterMorph_QBodyMorphRegionName(int32_t index)
{
    return ppBodyMorphRegionNamesA[index];
}

// @f4 0x1402a36d0  shared/tesforms/character/BGSCharacterMorph.cpp:124
void* BGSCharacterMorph_lambda_6527b89e_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1402a36e0  shared/tesforms/character/BGSCharacterMorph.cpp:122
// Holds a pointer to a scale factor.
struct ScaledRate
{
	float* m_scale;  // 00

	float BGSCharacterMorph_lambda_6527b89e_operator_call(float a_negative, float a_positive, float a_amount);
};

// For a positive amount, the positive rate times the amount; otherwise minus the negative rate times the amount;
// either way times the scale factor.
float ScaledRate::BGSCharacterMorph_lambda_6527b89e_operator_call(float a_negative, float a_positive, float a_amount)
{
	return (a_amount > 0.0f ? a_positive * a_amount : -(a_negative * a_amount)) * *m_scale;
}

// @f4 0x1402a3720  shared/tesforms/character/BGSCharacterMorph.cpp:196
void* BGSCharacterMorph_lambda_8bf1454f_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1402a3840  bssystem/BSBasicStreamer.h:141
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_float {
struct LocalS { char pad0[0x10]; char* p; };
LocalS* BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_float(LocalS* self, float aValue)
{
    char* b = (char*)&aValue;
    *self->p++ = b[0];
    *self->p++ = b[1];
    *self->p++ = b[2];
    *self->p++ = b[3];
    return self;
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_float

// @f4 0x1402a3890  bscore/bsthashmap.h:332
namespace ns_BSTHashMapBase_ForEach_BSFixedString {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_ForEachImpl_lambda_8bf1454f(void*);

void BSTHashMapBase_ForEach_BSFixedString(Object* apArg1)
{
    BSTScatterTableBase_ForEachImpl_lambda_8bf1454f(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_ForEach_BSFixedString

// @f4 0x1402a38a0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8bf1454f {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::TransformMinMax: the minimum and maximum transforms, nine floats each)
    struct TransformMinMax
    {
        float fMin[9];   // 0x00
        float fMax[9];   // 0x24
    };
}

// A hash map: 24-byte entries (key, value, next); a free entry has no next pointer.
// src: PC_PDB_2019 (BSTHashMap; layout from its use)
template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key kKey;          // 0x00
        Value kValue;      // 0x08
        Entry* pNext;      // 0x10
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}
        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (!IsValid());
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pEnd = pEntries + uiCapacity;
            it.pEntry = pEntries;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

    // Visits the entries until the functor stops.
    template <class F>
    __forceinline BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        iterator it = begin();
        const iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = arFunctor(it->kKey, it->kValue);
        return eResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
    unsigned __int64 uiPad18;   // 0x18
    Entry* pEntries;            // 0x20
};

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::FacialBoneRegion: its bones at 0x48; layout from its use)
    class FacialBoneRegion
    {
    public:
        unsigned int GetEffectiveAxes() const;

        char cData00[0x40];
        unsigned __int64 uiMapPad40;                                  // 0x40 (the map's first 8 bytes)
        BSTHashMap<BSFixedString, TransformMinMax*> BoneMinMaxMap;    // 0x48 (the map's scatter table; the PDB map starts at 0x40)
    };

    namespace
    {
        // The captures of the lambda that adds the axes each bone moves to the result.
        struct AxesCollector;
    }
}

// The body of that lambda (the game's lambda operator()), compiled as its own function: marks each axis that the
// minimum or the maximum moves.
static BSContainer::ForEachResult BGSCharacterMorph_lambda_8bf1454f_operator_call(const BGSCharacterMorph::AxesCollector* apClosure, const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax);

namespace BGSCharacterMorph
{
    namespace
    {
        struct AxesCollector
        {
            BSContainer::ForEachResult operator()(const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax) const
            {
                return BGSCharacterMorph_lambda_8bf1454f_operator_call(this, arBoneName, apMinMax);
            }

            unsigned int* puiAxes;
        };
    }
}

static BSContainer::ForEachResult BGSCharacterMorph_lambda_8bf1454f_operator_call(const BGSCharacterMorph::AxesCollector* apClosure, const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax)
{
    if (apMinMax)
    {
        if (apMinMax->fMin[0] != 0.0f)
            *apClosure->puiAxes |= 0x1;
        if (apMinMax->fMax[0] != 0.0f)
            *apClosure->puiAxes |= 0x1;
        if (apMinMax->fMin[1] != 0.0f)
            *apClosure->puiAxes |= 0x2;
        if (apMinMax->fMax[1] != 0.0f)
            *apClosure->puiAxes |= 0x2;
        if (apMinMax->fMin[2] != 0.0f)
            *apClosure->puiAxes |= 0x4;
        if (apMinMax->fMax[2] != 0.0f)
            *apClosure->puiAxes |= 0x4;
        if (apMinMax->fMin[3] != 0.0f)
            *apClosure->puiAxes |= 0x8;
        if (apMinMax->fMax[3] != 0.0f)
            *apClosure->puiAxes |= 0x8;
        if (apMinMax->fMin[4] != 0.0f)
            *apClosure->puiAxes |= 0x10;
        if (apMinMax->fMax[4] != 0.0f)
            *apClosure->puiAxes |= 0x10;
        if (apMinMax->fMin[5] != 0.0f)
            *apClosure->puiAxes |= 0x20;
        if (apMinMax->fMax[5] != 0.0f)
            *apClosure->puiAxes |= 0x20;
        if (apMinMax->fMin[6] != 0.0f)
            *apClosure->puiAxes |= 0x40;
        if (apMinMax->fMax[6] != 0.0f)
            *apClosure->puiAxes |= 0x40;
        if (apMinMax->fMin[7] != 0.0f)
            *apClosure->puiAxes |= 0x80;
        if (apMinMax->fMax[7] != 0.0f)
            *apClosure->puiAxes |= 0x80;
        if (apMinMax->fMin[8] != 0.0f)
            *apClosure->puiAxes |= 0x100;
        if (apMinMax->fMax[8] != 0.0f)
            *apClosure->puiAxes |= 0x100;
    }
    return BSContainer::kContinue;
}

// The bone map's ForEachImpl with the effective-axes lambda, compiled out of line (in the original a member
// template, BSTScatterTableBase<...>::ForEachImpl<lambda>(const lambda& aFunctor) const; the map comes first here).
// src: PC_PDB_2019 0x1402a38a0
BSContainer::ForEachResult BSTScatterTableBase_ForEachImpl_lambda_8bf1454f(const BSTHashMap<BSFixedString, BGSCharacterMorph::TransformMinMax*>& arMap, const BGSCharacterMorph::AxesCollector& aFunctor)
{
    return arMap.ForEach(aFunctor);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8bf1454f

// @f4 0x1402a3930  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSCharacterMorph {
struct Key;
struct Value;

struct HashEntry
{
    const Key* key;
    Value* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeSearchIndex;
    HashEntry* chainEnd;

    HashEntry* Find(HashEntry* entries, uint32_t hash, const Key* const* key) const
    {
        HashEntry* found = 0;
        if (entries)
        {
            HashEntry* entry = entries + (hash & (capacity - 1));
            if (entry && entry->next)
            {
                const Key* wanted = *key;
                do
                {
                    if (entry->key == wanted)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                }
                while (entry && entry != chainEnd);
            }
        }
        return found;
    }
};

bool BSTScatterTableKernel_GetAt_BGSCharacterMorph(const HashTable* table, HashEntry* apTable, uint32_t auiHashValue,
    const Key* const* aKey, Value** aValue)
{
    HashEntry* entry = table->Find(apTable, auiHashValue, aKey);
    const bool found = entry != 0;
    if (found)
        *aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSCharacterMorph

// @f4 0x1402a39a0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BGSCharacterMorph_TransformMinMax_NoOpPreviousValueFunctor {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_TransformMinMax(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_TransformMinMax(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSFixedString_BGSCharacterMorph_TransformMinMax_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSFixedString_BGSCharacterMorph_TransformMinMax_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TransformMinMax(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_TransformMinMax(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_TransformMinMax(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BGSCharacterMorph_TransformMinMax_NoOpPreviousValueFunctor

// @f4 0x1402a3b10  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_TransformMinMax(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_BGSCharacterMorph_TransformMinMax_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_BGSCharacterMorph_TransformMinMax_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_BGSCharacterMorph_TransformMinMax_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_TransformMinMax(table);
    }
}

// @f4 0x1402a3ba0  bscore/BSTScatterTable.h:1611
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_TransformMinMax(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_2(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}

// @f4 0x1402a3bd0  bscore/BSTScatterTable.h:70
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_TransformMinMax(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_TransformMinMax(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}

// @f4 0x1402a3ca0
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
struct V18 { float f[18]; };
V18* BGSCharacterMorph_TransformMinMax_ctor(V18* self)
{
    self->f[0] = NiPoint3_ZERO; self->f[1] = NiPoint3_ZERO_y; self->f[2] = NiPoint3_ZERO_z;
    self->f[3] = NiPoint3_ZERO; self->f[4] = NiPoint3_ZERO_y; self->f[5] = NiPoint3_ZERO_z;
    self->f[6] = NiPoint3_ZERO; self->f[7] = NiPoint3_ZERO_y; self->f[8] = NiPoint3_ZERO_z;
    self->f[9] = NiPoint3_ZERO; self->f[10] = NiPoint3_ZERO_y; self->f[11] = NiPoint3_ZERO_z;
    self->f[12] = NiPoint3_ZERO; self->f[13] = NiPoint3_ZERO_y; self->f[14] = NiPoint3_ZERO_z;
    self->f[15] = NiPoint3_ZERO; self->f[16] = NiPoint3_ZERO_y; self->f[17] = NiPoint3_ZERO_z;
    return self;
}

// @f4 0x1402a3d90
void BSFixedString_dtor();

void BSTScatterTableDefaultKVStorage_dtor_BGSCharacterMorph(void)
{
    BSFixedString_dtor();
    return;
}

// @f4 0x1402a3da0  bscore/BSTScatterTable.h:807
// Does nothing (an empty override or callback).
void BSTScatterTableBase_ConstIterator_dtor_BSFixedString()
{
}

// @f4 0x1402a3db0  bscore/BSTScatterTable.h:122
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpPreviousValueFunctor_operator_assign_BSFixedString()
{
}

// @f4 0x1402a3dc0  bscore/BSTScatterTable.h:825
// An object holding one pointer at +0x0.
struct PointerHolder
{
	void* m_pointer;  // 00

	bool BSTScatterTableBase_ConstIterator_operator_ne_BGSCharacterMorph(const PointerHolder& a_other) const;
};

// True when the two hold different pointers.
bool PointerHolder::BSTScatterTableBase_ConstIterator_operator_ne_BGSCharacterMorph(const PointerHolder& a_other) const
{
	return m_pointer != a_other.m_pointer;
}

// @f4 0x1402a3dd0  bscore/BSTScatterTable.h:829
struct Elem { char pad0[0x10]; void* p; };
struct LocalIt { Elem* cur; Elem* end; };
LocalIt* BSTScatterTableBase_ConstIterator_operator_inc_BGSCharacterMorph(LocalIt* it)
{
    Elem* end = it->end;
    do {
        it->cur = (Elem*)((char*)it->cur + 0x18);
    } while (it->cur < end && it->cur->p == 0);
    return it;
}

// @f4 0x1402a3df0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TransformMinMax {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax*>: one slot of the hash table.
struct BSFixedStringBGSCharacterMorph_TransformMinMaxEntry {
    void* key;
    void* value;
    BSFixedStringBGSCharacterMorph_TransformMinMaxEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax*>>
struct BSFixedStringBGSCharacterMorph_TransformMinMaxEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_TransformMinMax(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringBGSCharacterMorph_TransformMinMaxEntryAllocator::BSTScatterTableHeapAllocator_Allocate_TransformMinMax(uint32_t auiCount)
{
    return GetMemoryManager().Allocate(auiCount * sizeof(BSFixedStringBGSCharacterMorph_TransformMinMaxEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TransformMinMax

// @f4 0x1402a3e80  bscore/BSTScatterTable.h:209
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_TransformMinMax(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_2(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}

// @f4 0x1402a3ed0  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TransformMinMax(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x1402a3f50  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSCharacterMorph_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSCharacterMorph_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSCharacterMorph_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSCharacterMorph_2

// @f4 0x1402a3fb0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TransformMinMax {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_TransformMinMax(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TransformMinMax

// @f4 0x1402a4050  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TransformMinMax {
// BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax*>: one slot of the hash table.
struct BSFixedStringBGSCharacterMorph_TransformMinMaxEntry {
    void* key;
    void* value;
    BSFixedStringBGSCharacterMorph_TransformMinMaxEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BGSCharacterMorph::TransformMinMax*: the counts of a hash table.
struct BSFixedStringBGSCharacterMorph_TransformMinMaxEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBGSCharacterMorph_TransformMinMaxEntry* BSTScatterTableKernel_GetNewEntry_TransformMinMax(BSFixedStringBGSCharacterMorph_TransformMinMaxEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBGSCharacterMorph_TransformMinMaxEntry* BSFixedStringBGSCharacterMorph_TransformMinMaxEntryKernel::BSTScatterTableKernel_GetNewEntry_TransformMinMax(BSFixedStringBGSCharacterMorph_TransformMinMaxEntry* apTable)
{
    BSFixedStringBGSCharacterMorph_TransformMinMaxEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TransformMinMax

// @f4 0x1402a4180  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_TransformMinMax {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BGSCharacterMorph_TransformMinMax(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_TransformMinMax(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BGSCharacterMorph_TransformMinMax(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TransformMinMax
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402a42a0  bscore/BSTScatterTable.h:370
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TransformMinMax(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BGSCharacterMorph_TransformMinMax(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TransformMinMax(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}

// @f4 0x1402a43f0  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_BGSCharacterMorph_TransformMinMax_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TransformMinMax(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BGSCharacterMorph_TransformMinMax(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_BGSCharacterMorph_TransformMinMax_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_TransformMinMax(map);
}
