// Functions of shared/tesforms/character/TESNPC in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include <string.h>
#include "TESObjectREFR.h"
#include <float.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <cmath>
#include <math.h>
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "SEX.h"
#include "TESForm.h"
#include "BSTSingletonImplicit.h"
#include "shared/Shape.h"
#include "types/NPC_DATA.h"
#include "types/TESRace.h"
#include "types/BGSAttackDataMap.h"
#include "enums/BSContainer.h"

// @f4 0x1405b4500  shared/tesforms/character/TESNPC.cpp:5991
extern unsigned char BSTScatterTableKernel_deadbeef_uint_float[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
unsigned char BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor(__int64, __int64, int, __int64, __int64, __int64);
void BSTScatterTableBase_Rehash_uint_float(__int64);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSCRC32_GenerateCRC_2(void*, int, int);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, unsigned __int64 destsz, const void* src, unsigned __int64 count);

void TESNPC_SetMorphSliderValue(__int64 self, int auiSliderID, float afValue)
{
    struct { __int64 q[2]; } lframe;
    float v1004;
    unsigned int v1005;
    __int64 v1006;
    unsigned int v1022;
    __int64 v1023;
    unsigned int v1024;
    unsigned int v1025;
    __int64 v1030;
    __int64 v1039;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned int v1043;
    unsigned int v1044;
    __int64 v1045;
    unsigned int v1059;
    __int64 v1060;
    __int64 v1061;
    __int64 v1062;
    unsigned int v1063;
    __int64 v1064;
    __int64 v1065;
    unsigned char noOpPreviousValueFunctor;
    __int64 v1079;
    __int64 v1093;
    __int64 v1094;
    __int64 v1095;
    __int64 v1096;
    unsigned int v1097;
    __int64 v1098;
    unsigned char v1103;
    __int64 v1115;
    __int64 v1116;
    unsigned int v1117;
    __int64 v1131;
    unsigned int v1132;
    union { __int64 v1133; unsigned char pad_1[16]; };
    __int64 v1134;
    __int64 v1135;
    __int64 v1136;
    __int64 v1137;
    __int64 v1138;
    __int64 v1139;
    __int64 v1143;
    __int64 v1144;
    unsigned int v1148;
    __int64 v1149;
    unsigned int v1150;
    __int64 v_lh3;
    if ((unsigned int)(auiSliderID) < (unsigned int)(-1)) {
        afValue = (float)((float)(afValue));
        v1004 = (float)((float)0);
        v1005 = ((unsigned int)(auiSliderID));
        v1006 = (__int64)((__int64)(self));
        if (!((float)(afValue) == v1004)) {
            if ((__int64)*(__int64*)((char*)((__int64)(self)) + 760) == (__int64)0) {
                if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
                }
                v1022 = (unsigned int)((unsigned int)0);
                v1023 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                v1024 = (unsigned int)((unsigned int)0);
                v1025 = (unsigned int)(v1022 + (unsigned int)48);
                v1030 = (__int64)MemoryManager_Allocate((void *)((__int64)(v1023)), (int)((int)(v1025)), (int)((int)(v1024)), (int)((int)(v1022)));
                v1039 = (unsigned int)((unsigned int)0);
                if (v1030 != (__int64)0) {
                    v1040 = (__int64)((__int64)BSTScatterTableKernel_deadbeef_uint_float);
                    *(__int64*)((unsigned char*)(v1030) + 12) = (__int64)(v1039);
                    *(int*)((char*)(v1030) + 20) = (int)((unsigned int)(v1039));
                    *(__int64*)((char*)(v1030) + 24) = (__int64)(v1040);
                    *(__int64*)((char*)(v1030) + 40) = (__int64)(v1039);
                } else {
                    v1030 = (__int64)(v1039);
                }
                *(__int64*)((char*)(v1006) + 760) = (__int64)(v1030);
            }
            v1041 = (__int64)(*(__int64*)((char*)(v1006) + 760));
            v1042 = (__int64)((__int64)&lframe);
            v1043 = (unsigned int)((unsigned int)0);
            v1044 = (unsigned int)(v1005);
            v1045 = (__int64)(v1041 + (__int64)8);
            BSCRC32_GenerateCRC_2((void *)((__int64)(v1042)), (int)((int)(v1044)), (int)((int)(v1043)));
            v1059 = (unsigned int)(*(int*)((char*)((__int64)&lframe)));
            v1060 = (__int64)(*(__int64*)((char*)(v1045) + 32));
            v1061 = (__int64)((__int64)&v_lh3);
            v1062 = (__int64)((__int64)&auiSliderID);
            v1063 = (unsigned int)(v1059);
            v1064 = (__int64)((__int64)&afValue);
            v1065 = (__int64)(v1045);
            noOpPreviousValueFunctor = (unsigned char)BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor((__int64)(v1065), (__int64)(v1060), (int)((int)(v1063)), (__int64)(v1062), (__int64)(v1064), (__int64)(v1061));
            while (!noOpPreviousValueFunctor) {
                v1079 = (__int64)(v1045);
                BSTScatterTableBase_Rehash_uint_float((__int64)(v1079));
                v1093 = (__int64)(*(__int64*)((char*)(v1045) + 32));
                v1094 = (__int64)((__int64)&v_lh3);
                v1095 = (__int64)((__int64)&afValue);
                v1096 = (__int64)((__int64)&auiSliderID);
                v1097 = (unsigned int)(v1059);
                v1098 = (__int64)(v1045);
                noOpPreviousValueFunctor = (unsigned char)BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor((__int64)(v1098), (__int64)(v1093), (int)((int)(v1097)), (__int64)(v1096), (__int64)(v1095), (__int64)(v1094));
            }
        } else {
        v1115 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 760));
        if (v1115 != (__int64)0) {
            v1116 = (__int64)((__int64)&auiSliderID);
            v1117 = (unsigned int)((unsigned int)0);
            BSCRC32_GenerateCRC_2((void *)((__int64)(v1116)), (int)((int)(auiSliderID)), (int)((int)(v1117)));
            v1131 = (__int64)(*(__int64*)((char*)(v1115) + 40));
            if (v1131 != (__int64)0) {
                v1132 = (unsigned int)(*(int*)((char*)(v1115) + 12));
                v1133 = (unsigned int)((int)(auiSliderID));
                v1134 = (unsigned int)(v1132 - (unsigned int)1);
                v1135 = (__int64)(v1134 & v1133);
                v1136 = (__int64)(v1135 << (unsigned char)4);
                v1137 = (__int64)(v1136 + v1131);
                if ((__int64)*(__int64*)((char*)(v1137) + 8) != (__int64)0) {
                    v1138 = (unsigned int)((unsigned int)0);
                    v1139 = (unsigned int)((unsigned int)(v1138));
                    LocalL:;
                    if ((int)*(int*)((char*)(v1137)) != (int)(v1005)) {
                        v1139 = (__int64)(v1137);
                        v1137 = (__int64)(*(__int64*)((char*)(v1137) + 8));
                        if (v1137 != (__int64)*(__int64*)((char*)(v1115) + 24)) goto LocalL;
                        return;
                    } else {
                      v1143 = (__int64)(*(__int64*)((char*)(v1137) + 8));
                      v1144 = (__int64)(*(__int64*)((char*)(v1115) + 24));
                      if (v1143 == v1144) {
                          if (v1139 != (__int64)0) {
                              *(__int64*)((char*)(v1139) + 8) = (__int64)(v1144);
                          }
                          *(__int64*)((char*)(v1137) + 8) = (__int64)(v1138);
                          *(int*)((char*)(v1115) + 16) += (int)1;
                          return;
                      }
                      v1148 = (unsigned int)((int)16);
                      v1149 = (__int64)(v1143);
                      *(__int64*)((char*)(v1137) + 8) = (__int64)(v1138);
                      v1150 = (unsigned int)(v1148);
                      memcpy_s((void*)(v1137), (unsigned __int64)(v1150), (const void*)(v1149), (unsigned __int64)(v1148));
                      *(__int64*)((char*)(v1143) + 8) = (__int64)(v1138);
                      *(int*)((char*)(v1115) + 16) += (int)1;
                    }
                }
            }
        }
        }
    }
    return;
}

// @f4 0x1405b46f0  shared/tesforms/character/TESNPC.cpp:5875
namespace ns_TESNPC_GetMorphNameForSlider {
// TESNPC::GetMorphNameForSlider
// src: PDB 1.10.155

struct Owner;

void* ScatterTableFindValue(Owner* owner, unsigned int id);

struct MorphSlider
{
    BSFixedString negativeName;
    BSFixedString positiveName;
};

struct TESNPC
{
    unsigned char m_unknown[0x1B8];
    Owner* m_morphSliderTable;

    const char* GetMorphNameForSlider(unsigned int sliderID, float value);
};

const char* TESNPC::GetMorphNameForSlider(unsigned int auiSliderID, float afVal)
{
    if (m_morphSliderTable)
    {
        MorphSlider* slider = static_cast<MorphSlider*>(ScatterTableFindValue(m_morphSliderTable, auiSliderID));
        if (slider)
        {
            const char*name = !(afVal < 0.0f) ? slider->positiveName.QString() : slider->negativeName.QString();
            if (name && name[0])
                return name;

            if (afVal < 0.0f)
                return slider->positiveName.QString();
            else
                return slider->negativeName.QString();
        }
        else
        {
            return 0;
        }
    }
    else
    {
        return 0;
    }
}
}   // namespace ns_TESNPC_GetMorphNameForSlider

// @f4 0x1405b4c30  shared/tesforms/character/TESNPC.cpp:6797
namespace ns_TESNPC_SetFacialBoneMorphIntensity {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESNPC;

typedef BSTScatterTableTraits<const TESNPC*, float, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESNPC*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESNPC*, float,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSTScatterTable<OverrideTraits> FacialBoneMorphIntensityMap_at_8;        // TESNPC -> facial bone morph intensity

// src: PC_PDB_2019
class TESNPC
{
public:
    void SetFacialBoneMorphIntensity(float aIntensity);
};

// src: PC_PDB_2019 0x1405b4c30
void TESNPC::SetFacialBoneMorphIntensity(float aIntensity)
{
    if (aIntensity == 1.0f)
        FacialBoneMorphIntensityMap_at_8.Remove(this);
    else
        FacialBoneMorphIntensityMap_at_8.SetAt(this, aIntensity);
}
}   // namespace ns_TESNPC_SetFacialBoneMorphIntensity

// @f4 0x1405ba6f0  shared/tesforms/character/TESNPC.cpp:2616
namespace ns_TESNPC_GetHeight {

class TESForm
{
public:
    char m_pad[0x14];
    uint32_t formID;  // +0x14
};

class TESObjectREFR : public TESForm
{
};

class TESRace : public TESForm
{
public:
    char m_pad2[0x180 - 0x18];
    float height[2];  // +0x180, by sex
};

float BSRandom_Float0To1Seed(uint32_t seed);
extern const float real_3f800000;

class TESNPC : public TESForm
{
public:
    SEX GetSex();
    float GetHeight(const TESObjectREFR& ref, const TESRace* useRace);

    char m_pad2[0x1b8 - 0x18];
    TESRace* race;      // +0x1b8
    char m_pad3[0x284 - 0x1c0];
    float minHeight;    // +0x284
    float maxHeight;    // +0x288
};

// src: reasoned name. The NPC's height for a reference: a per-reference pick between the NPC's min and max height,
// scaled by the race's height for the NPC's sex (the player's base NPC, form 7, keeps the default scale).
float TESNPC::GetHeight(const TESObjectREFR& arRef, const TESRace* apOverrideRace)
{
    float height = minHeight;
    float range = maxHeight - minHeight;
    if (range != 0.0f)
        height += BSRandom_Float0To1Seed(arRef.formID) * range;

    float scale = real_3f800000;
    if (formID != 7)
    {
        if (!apOverrideRace)
            apOverrideRace = race;
        if (apOverrideRace)
        {
            SEX sex = GetSex();
            if ((uint32_t)sex <= SEX_FEMALE)
                scale = apOverrideRace->height[sex];
            else
                scale = 0.0f;
        }
    }
    return scale * height;
}
}   // namespace ns_TESNPC_GetHeight

// @f4 0x1405ba7a0  shared/tesforms/character/TESNPC.cpp:6864
namespace ns_TESNPC_GetWeight {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders. Here nine statics share one guard word, and none needs
// a registration (none has a destructor).

// src: PC_PDB_2019 0x1405ba7a0 (function name, parameter names, the function-local statics' and pt's names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; NiPoint2's operators as the game's own kept
//      copies of them have them)
// Private stand-ins until include/ has these types.

// src: PDB 1.10.155 (members, the constructor from coordinates, operator= and their parameters)
class NiPoint3
{
public:
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members, the constructor, operator+=, operator*, Dot and their parameters)
class NiPoint2
{
public:
    NiPoint2(float fX, float fY) : x(fX), y(fY) {}

    NiPoint2& operator+=(const NiPoint2& pt)
    {
        x += pt.x;
        y += pt.y;
        return *this;
    }
    NiPoint2 operator*(float fScalar) const
    {
        NiPoint2 kResult = *this;
        kResult.x *= fScalar;
        kResult.y *= fScalar;
        return kResult;
    }
    float Dot(const NiPoint2& pt) const { return x * pt.x + y * pt.y; }

    float x;
    float y;
};

// The function-local statics of GetWeight (src: PC_PDB_2019 0x1405ba7a0, their names), written out as globals: the
// corners of the weight triangle, its edges from p2, their dot products and the inverse denominator, built on first
// use under one word of guard bits
extern unsigned int S39_TESNPC;
extern NiPoint2 p0_TESNPC;  // p0
extern NiPoint2 p1_TESNPC;  // p1
extern NiPoint2 p2_TESNPC;  // p2
extern NiPoint2 v0_TESNPC;  // v0
extern NiPoint2 v1_TESNPC;  // v1
extern float dot00;     // dot00
extern float dot01;     // dot01
extern float dot11;     // dot11
extern float invDenom;     // invDenom

// src: f4decomp symbol map (?Float0To1Seed@BSRandom@@YAMI@Z); parameter name from PDB 1.10.155
namespace BSRandom
{
    float Float0To1Seed(unsigned int aSeed);
}


// src: PDB 1.10.155 (member, GetWeight and its parameters; the range this function does not touch is a gap)
class TESNPC
{
public:
    virtual ~TESNPC();

    const NiPoint3& GetWeight(const TESObjectREFR& arRef, NiPoint3& arkWeight) const;

    uint8_t unknown008[0x270];
    NiPoint3 MorphWeight;
};

// The NPC's three morph weights, which sum to 1. A weight the NPC leaves unset (FLT_MAX) is chosen with the reference's
// form ID as the random seed: with none set, a random point of the weight triangle gives all three as its barycentric
// coordinates (a point outside the triangle is folded back in); otherwise the unset ones share what the set ones leave.
const NiPoint3& TESNPC::GetWeight(const TESObjectREFR& arRef, NiPoint3& arkWeight) const
{
    if (MorphWeight.x != FLT_MAX && MorphWeight.y != FLT_MAX && MorphWeight.z != FLT_MAX)
    {
        arkWeight = MorphWeight;
    }
    else
    {
        unsigned int uiSeed = arRef.iFormID;
        float fTotal = 0.0f;
        if (MorphWeight.x == MorphWeight.y && MorphWeight.x == MorphWeight.z)
        {
            if ((S39_TESNPC & 1) == 0)
            {
                S39_TESNPC |= 1;
                p0_TESNPC.x = 0.0f;
                p0_TESNPC.y = 0.0f;
            }
            if ((S39_TESNPC & 2) == 0)
            {
                S39_TESNPC |= 2;
                p1_TESNPC.x = -0.5f;
                p1_TESNPC.y = 0.8660254f;
            }
            if ((S39_TESNPC & 4) == 0)
            {
                S39_TESNPC |= 4;
                p2_TESNPC.x = 0.5f;
                p2_TESNPC.y = 0.8660254f;
            }
            NiPoint2 pt = p1_TESNPC * BSRandom::Float0To1Seed(uiSeed);
            pt += p2_TESNPC * BSRandom::Float0To1Seed(uiSeed + 1);

            if ((S39_TESNPC & 8) == 0)
            {
                S39_TESNPC |= 8;
                v0_TESNPC.x = p1_TESNPC.x - p2_TESNPC.x;
                v0_TESNPC.y = p1_TESNPC.y - p2_TESNPC.y;
            }
            if ((S39_TESNPC & 0x10) == 0)
            {
                S39_TESNPC |= 0x10;
                v1_TESNPC.x = p0_TESNPC.x - p2_TESNPC.x;
                v1_TESNPC.y = p0_TESNPC.y - p2_TESNPC.y;
            }
            NiPoint2 v2(pt.x - p2_TESNPC.x, pt.y - p2_TESNPC.y);
            if ((S39_TESNPC & 0x20) == 0)
            {
                S39_TESNPC |= 0x20;
                dot00 = v0_TESNPC.Dot(v0_TESNPC);
            }
            if ((S39_TESNPC & 0x40) == 0)
            {
                S39_TESNPC |= 0x40;
                dot01 = v0_TESNPC.Dot(v1_TESNPC);
            }
            float dot02 = v0_TESNPC.Dot(v2);
            if ((S39_TESNPC & 0x80) == 0)
            {
                S39_TESNPC |= 0x80;
                dot11 = v1_TESNPC.Dot(v1_TESNPC);
            }
            float dot12 = v1_TESNPC.Dot(v2);
            if ((S39_TESNPC & 0x100) == 0)
            {
                S39_TESNPC |= 0x100;
                invDenom = 1.0f / (dot00 * dot11 - dot01 * dot01);
            }
            float u = (dot11 * dot02 - dot01 * dot12) * invDenom;
            float v = (dot00 * dot12 - dot01 * dot02) * invDenom;

            arkWeight = NiPoint3(u, v, 1.0f - u - v);
            // a point outside the triangle is folded back into it
            if (u <= -0.001 || v <= -0.001)
            {
                arkWeight = NiPoint3(1.0f - arkWeight.x, -arkWeight.y, 1.0f - arkWeight.z);
            }
        }
        else
        {
            if (MorphWeight.x < FLT_MAX)
            {
                arkWeight.x = MorphWeight.x;
                fTotal += MorphWeight.x;
            }
            if (MorphWeight.y < FLT_MAX)
            {
                arkWeight.y = MorphWeight.y;
                fTotal += MorphWeight.y;
            }
            if (MorphWeight.z < FLT_MAX)
            {
                arkWeight.z = MorphWeight.z;
                fTotal += MorphWeight.z;
            }

            if (MorphWeight.x == FLT_MAX)
            {
                if (MorphWeight.y != FLT_MAX && MorphWeight.z != FLT_MAX)
                    arkWeight.x = 1.0f - fTotal;
                else
                    arkWeight.x = BSRandom::Float0To1Seed(uiSeed++) * (1.0f - fTotal);
                fTotal += arkWeight.x;
            }
            if (MorphWeight.y == FLT_MAX)
            {
                if (MorphWeight.z == FLT_MAX)
                    arkWeight.y = BSRandom::Float0To1Seed(uiSeed) * (1.0f - fTotal);
                else
                    arkWeight.y = 1.0f - fTotal;
                fTotal += arkWeight.y;
            }
            if (MorphWeight.z == FLT_MAX)
                arkWeight.z = 1.0f - fTotal;
        }
    }
    return arkWeight;
}
}   // namespace ns_TESNPC_GetWeight

// @f4 0x1405bc9f0  shared/tesforms/character/TESNPC.cpp:4766
namespace ns_TESNPC_Revert {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// The pending model data (+0x1B8): its node at +0xA0.

// The object being updated.
struct TESNPC {
    char unk000[0x68];          // 000
    char part68[0x08];          // 068
    uint8_t unk70;              // 070
    char unk071[0x107];         // 071
    char part178[0x40];         // 178
    TESRace* pFormRace;           // 1B8
    char unk1C0[0x88];          // 1C0
    void* pHeadRelatedData;                // 248
    char unk250[0x18];          // 250
    TESRace* pOriginalRace;    // 268
    char unk270[0x14];          // 270
    float fHeight;               // 284
    float fHeightMax;               // 288
};

// The change record: the old flags at +0x40 and the new flags at +0x44.
struct BGSLoadFormBuffer {
    char unk00[0x40];       // 00
    uint32_t iChangeFlags;      // 40
    uint32_t iOldChangeFlags;      // 44
};

struct C9F0DataHandler;

extern C9F0DataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;  // the data handler

void TESActorBase_Revert(TESNPC* object, BGSLoadFormBuffer* changes);      // applies the base changes
void TESNPC_SetAlternateHeadPartList(TESNPC* object, void* unk1, void* unk2);     // rebuilds the model
void BGSAttackDataForm_SetAttackDataMap(void* part, void* node);                         // attaches a node
void TESNPC_ResetMorphSliderValues(TESNPC* object);                             // rebuilds the first part
void TESNPC_ClearHeadParts(TESNPC* object);                             // rebuilds the second part
void TESActorBaseData_SetFlagBit(void* part, uint32_t unk1, bool enable, bool unk2);  // updates the +0x68 part
void TESActorBase_Reset3DForLoadedActors(TESNPC* object, uint32_t changed);           // reports what changed
void TESDataHandler_ForEachFormOfType_lambda_3e80dd2d(C9F0DataHandler* handler, uint32_t event, TESNPC** object);  // sends an event

// Whether a bit is set.
inline bool C9F0Bit(uint32_t value, int bit)
{
    return (value >> bit) & 1;
}

// Whether a flag bit has just been set.
inline bool C9F0Became(const BGSLoadFormBuffer* changes, int bit)
{
    return C9F0Bit(changes->iOldChangeFlags, bit) && !C9F0Bit(changes->iChangeFlags, bit);
}

// src: reasoned name (applies flag changes to an object; the real name is not known yet).
// Applies the base changes, then for each newly set flag: bit 25 swaps in the pending model, bit 11 drops the cache
// and rebuilds two parts, bit 24 updates the +0x68 part. Zero scales become one. What changed is reported, and flags
// 11, 14 or 24 in the old set send event 0x2D.
void TESNPC_Revert(TESNPC* object, BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESActorBase_Revert(object, apLoadGameBuffer);
    uint8_t changed = 0;
    if (C9F0Became(apLoadGameBuffer, 25) && object->pOriginalRace) {
        object->pFormRace = object->pOriginalRace;
        object->pOriginalRace = NULL;
        TESNPC_SetAlternateHeadPartList(object, NULL, NULL);
        changed = 0x3B;
        BGSAttackDataForm_SetAttackDataMap(object->part178, object->pFormRace->spAttackDataMap);
    }
    if (0.0f == object->fHeight) {
        object->fHeight = 1.0f;
    }
    if (0.0f == object->fHeightMax) {
        object->fHeightMax = 1.0f;
    }
    if (C9F0Became(apLoadGameBuffer, 11)) {
        void* cache = object->pHeadRelatedData;
        if (cache) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(cache, false);
            object->pHeadRelatedData = NULL;
        }
        changed |= 8;
        TESNPC_ResetMorphSliderValues(object);
        TESNPC_ClearHeadParts(object);
    }
    if (C9F0Became(apLoadGameBuffer, 24)) {
        TESActorBaseData_SetFlagBit(object->part68, 1, (~object->unk70) & 1, true);
        changed |= 0x3B;
    }
    if (changed) {
        TESActorBase_Reset3DForLoadedActors(object, changed);
    }
    if (apLoadGameBuffer->iChangeFlags & 0x1004800) {
        TESNPC* sent = object;
        TESDataHandler_ForEachFormOfType_lambda_3e80dd2d(BSTSingletonSDMBase_pinstanceS_TESDataHandler, NPC__ID, &sent);
    }
}
}   // namespace ns_TESNPC_Revert

// @f4 0x1405bfec0  shared/tesforms/character/TESNPC.cpp:7090
namespace ns_TESNPC_SetBodyMorphRegionValue {
// src: PC_PDB_2019 0x1405bfec0

extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(char* apManager, uint32_t* apState);

inline MemoryManager& GetMemoryManager()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}

struct BSTArrayHeapAllocatorParts : BSTArrayHeapAllocator
{
	void BSTArrayHeapAllocator_dtor();
};

struct BSTArrayBaseParts : BSTArrayBase
{
	void BSTArrayBase_dtor();
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	__declspec(nothrow) explicit BSTArray(uint32_t auiCount);
	~BSTArray()
	{
		if (this->data)
		{
			Allocator::Deallocate();
			size = 0;
		}
		static_cast<BSTArrayBaseParts*>(static_cast<BSTArrayBase*>(this))->BSTArrayBase_dtor();
		static_cast<BSTArrayHeapAllocatorParts*>(static_cast<Allocator*>(this))->BSTArrayHeapAllocator_dtor();
	}

	void* operator new(size_t aSize) { return GetMemoryManager().Allocate(aSize, 0, false); }
	void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }

	void AddDefault(uint32_t auiCount)
	{
		if (SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, size + auiCount, sizeof(T)))
		{
			T* pItems = (T*)this->data + size;
			for (uint32_t i = 0; i < auiCount; ++i)
				new (&pItems[i]) T();
			size += auiCount;
		}
	}

	T& operator[](uint32_t auiIndex) { return ((T*)this->data)[auiIndex]; }
};

class BGSCharacterMorph
{
public:
	enum BODY_MORPH_REGION { BMR_HEAD, BMR_UPPER_TORSO, BMR_ARMS, BMR_LOWER_TORSO, BMR_LEGS, BMR_COUNT };
};

class TESNPC
{
public:
	void SetBodyMorphRegionValue(BGSCharacterMorph::BODY_MORPH_REGION aeRegion, float afValue);

	uint8_t unk00[0x2d8];
	BSTArray<float, BSTArrayHeapAllocator>* pBodyMorphRegionsA;
};

void TESNPC::SetBodyMorphRegionValue(BGSCharacterMorph::BODY_MORPH_REGION aeRegion, float afValue)
{
	if (afValue < -1.0f)
		afValue = -1.0f;
	else if (afValue > 1.0f)
		afValue = 1.0f;

	if (afValue == 0.0f)
	{
		bool bAllZero = true;
		if (pBodyMorphRegionsA)
		{
			for (uint32_t i = 0; bAllZero && i < BGSCharacterMorph::BMR_COUNT; ++i)
			{
				if (i != aeRegion && (*pBodyMorphRegionsA)[i] != 0.0f)
					bAllZero = false;
			}
		}
		if (bAllZero)
		{
			BSTArray<float, BSTArrayHeapAllocator>* pArray = pBodyMorphRegionsA;
			if (pArray)
			{
				pArray->~BSTArray();
				GetMemoryManager().Deallocate(pArray, false);
			}
			pBodyMorphRegionsA = 0;
		}
		else
		{
			(*pBodyMorphRegionsA)[aeRegion] = 0.0f;
		}
	}
	else
	{
		if (!pBodyMorphRegionsA)
		{
			pBodyMorphRegionsA = new BSTArray<float, BSTArrayHeapAllocator>(BGSCharacterMorph::BMR_COUNT);
			pBodyMorphRegionsA->AddDefault(BGSCharacterMorph::BMR_COUNT);
		}
		(*pBodyMorphRegionsA)[aeRegion] = afValue;
	}
}
}   // namespace ns_TESNPC_SetBodyMorphRegionValue

// @f4 0x1405c1880  shared/tesforms/character/TESNPC.cpp:2347
namespace ns_NPCAutoCalc_DistributePoints {
// src: PC_PDB_2019 0x1405c1880 (function name and parameters)
// src: PDB 1.10.155 (class, struct, member, method and layout names of the stand-in types; untouched ranges are gaps named by their offset)

class ActorValueInfo;


// src: PDB 1.10.155 (base, members at their offsets, the size, 0x478; untouched ranges are gaps)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    unsigned char unknown000[0x8];
    ActorValueInfo* pACTION_POINTS;
    unsigned char unknown010[0xc8];
    ActorValueInfo* pHEALTH;
    unsigned char unknown0e0[0x398];
};


// src: PDB 1.10.155 (class, the member at its offset, the size, 0x308; untouched ranges are gaps)
class TESNPC
{
public:
    unsigned char unknown000[0x238];
    NPC_DATA data;
    unsigned char unknown240[0xc8];
};

// src: PDB 1.10.155 (class NPCAutoCalc and its nested list and pair: members at their offsets, the sizes, 0x8 and 0x20)
class NPCAutoCalc
{
public:
    struct AVWeightPair
    {
        const ActorValueInfo* pInfo;
        int iWeight;
        AVWeightPair* pPrev;
        AVWeightPair* pNext;
    };

    class AVWeightPairList
    {
    public:
        AVWeightPair* pHead;
    };

    static void DistributePoints(TESNPC* apActor, int aiLevel, AVWeightPairList& arList, unsigned int aiListSize, int aiWeightSum,
                                 int aiLevelMult);
};

// src: PC_PDB_2019 0x1405c1880
void NPCAutoCalc::DistributePoints(TESNPC* apActor, int aiLevel, AVWeightPairList& arList, unsigned int aiListSize, int aiWeightSum,
                                   int aiLevelMult)
{
    aiLevel *= aiLevelMult;
    if (aiLevel <= 0) return;
    if (aiWeightSum <= 0) return;

    int iPointsPerWeight = (int)std::floor((float)aiLevel / (float)aiWeightSum);
    aiLevel -= iPointsPerWeight * aiWeightSum;

    if (arList.pHead)
    {
    for (AVWeightPair* pPair = arList.pHead; pPair; pPair = pPair->pNext)
    {
        const ActorValueInfo* pInfo = pPair->pInfo;
        int iPoints = pPair->iWeight * iPointsPerWeight;
        if (pInfo && iPoints > 0)
        {
            if (pInfo == ActorValue::QInstance().pHEALTH)
                apActor->data.sAutoCalcHealth += (short)iPoints;
            else if (pInfo == ActorValue::QInstance().pACTION_POINTS)
                apActor->data.sAutoCalcActionPoints += (short)iPoints;
        }
    }
        // Q14: a loop that never runs; it compiles away, but its 16-byte aligned head stays as the padding at the join after the first loop
        for (int i = 0; i < 0; ++i)
        {
        }
    }

    bool bDone = false;
    while (aiLevel > 0 && !bDone)
    {
        bDone = true;
        for (AVWeightPair* pPair = arList.pHead; pPair; pPair = pPair->pNext)
        {
            if (aiLevel == 0) break;
            const ActorValueInfo* pInfo = pPair->pInfo;
            if (pInfo && pPair->iWeight > 0)
            {
                if (pInfo == ActorValue::QInstance().pHEALTH)
                    apActor->data.sAutoCalcHealth++;
                else if (pInfo == ActorValue::QInstance().pACTION_POINTS)
                    apActor->data.sAutoCalcActionPoints++;
                pPair->iWeight--;
                aiLevel--;
                bDone = false;
            }
        }
    }
}
}   // namespace ns_NPCAutoCalc_DistributePoints

// @f4 0x1405c1fa0  shared/tesforms/character/TESNPC.cpp:5030
namespace ns_TESNPC_lambda_7372973e_operator_call {
class TESNPC;
namespace BGSCharacterMorph {
struct Preset;
}
uint64_t TESNPC_lambda_7372973e_operator_call(uint64_t *a1,uint32_t a2,float a3);
class TESNPC {
public:
    float GetMorphSliderValue(unsigned int) const;
    char const * GetMorphNameForSlider(unsigned int, float) const;
};

extern uint8_t * BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;

void BSFaceGenManager_ApplyCharGenMorphToHead_BSScrapArray(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, float);
uint64_t BSFixedString_ctor_char(uint8_t *, char *);
void BSFixedString_dtor(uint8_t *);

uint64_t TESNPC_lambda_7372973e_operator_call(uint64_t *self,uint32_t auiID,float afValue)
{
    uint32_t v1;
    uint8_t *v2;
    char *v3;
    float v4;
    uint64_t home_8;

    v2 = ((uint8_t *)(((TESRace *)(*(uint8_t **)*self))->GetMorphPreset(auiID)));
    if (v2 != (uint8_t *)0x0) {
        v4 = ((TESNPC *)(self[1]))->GetMorphSliderValue(*(uint32_t *)(v2 + 0x1c));
        BSFaceGenManager_ApplyCharGenMorphToHead_BSScrapArray (BSTSingletonSDMBase_pinstanceS_BSFaceGenManager,(uint8_t *)self[2], *(uint8_t **)self[3],(uint8_t *)self[1],(uint8_t *)(v2 + 8), v4);
    }
    else {
        v3 = ((char *)(((TESNPC *)(self[1]))->GetMorphNameForSlider(auiID, afValue)));
        BSFixedString_ctor_char((uint8_t *)(&home_8),v3);
        v1 = ((BSFixedString *)((uint8_t *)(&home_8)))->QLength();
        if (v1 != 0) {
            BSFaceGenManager_ApplyCharGenMorphToHead_BSScrapArray (BSTSingletonSDMBase_pinstanceS_BSFaceGenManager,(uint8_t *)self[2], *(uint8_t **)self[3],(uint8_t *)self[1],(uint8_t *)(&home_8),fabs(afValue));
        }
        BSFixedString_dtor((uint8_t *)(&home_8));
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_7372973e_operator_call

// @f4 0x1405c24f0  shared/tesforms/character/TESNPC.cpp:6341
namespace ns_TESNPC_lambda_ded00be0_operator_call {
struct Point3 {
    float x, y, z;

    Point3(float a, float b, float c) : x(a), y(b), z(c) {}
    Point3(const Point3& b) : x(b.x), y(b.y), z(b.z) {}
    Point3& operator=(const Point3& b) { x = b.x; y = b.y; z = b.z; return *this; }
    Point3 operator+(const Point3& b) const {
        return Point3(x + b.x, y + b.y, z + b.z);
    }
    Point3 operator-(const Point3& b) const {
        return Point3(x - b.x, y - b.y, z - b.z);
    }
    Point3 operator*(float s) const {
        return Point3(x * s, y * s, z * s);
    }
};

extern const Point3 NiPoint3_UNIT_ALL;
struct PointAdjustment { float negativeY, negativeZ, positiveY, positiveZ; };
struct ShapeContext;
struct ShapeIndex;
struct VertexBlend {
    const Point3** weights;
    const float* scale;
    Point3* output;
    ShapeIndex** index;
    ShapeContext* context;
};
unsigned TESActorBase_GetSex(ShapeContext*);
const PointAdjustment* TESRace_GetBodyMorphBoneModifiers(ShapeIndex*, unsigned, Shape*);
float TESNPC_GetBodyMorphRegionValue_BSFixedString(ShapeContext*, Shape*);

void TESNPC_lambda_ded00be0_operator_call(VertexBlend& blend, Shape* arBoneName, const Point3* arBoneBaseScales) {
    Point3 center = (arBoneBaseScales[0] + arBoneBaseScales[1] + arBoneBaseScales[2]) * (1.0f / 3.0f);
    center = center - NiPoint3_UNIT_ALL;
    const Point3& weights = **blend.weights;
    Point3 point = arBoneBaseScales[0] * weights.x + arBoneBaseScales[1] * weights.y + arBoneBaseScales[2] * weights.z;
    ShapeContext* context = blend.context;
    *blend.output = point - center * *blend.scale;
    const PointAdjustment* adj = TESRace_GetBodyMorphBoneModifiers(*blend.index, TESActorBase_GetSex(context), arBoneName);
    if (adj) {
        float value = TESNPC_GetBodyMorphRegionValue_BSFixedString(blend.context, arBoneName);
        float dy = value < 0.0f ? fabsf(value) * adj->negativeY : fabsf(value) * adj->positiveY;
        float dz = value < 0.0f ? fabsf(value) * adj->negativeZ : fabsf(value) * adj->positiveZ;
        blend.output->y += dy;
        blend.output->z += dz;
    }
}
}   // namespace ns_TESNPC_lambda_ded00be0_operator_call

// @f4 0x1405c2740  shared/tesforms/character/TESNPC.cpp:6414
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_TESNPC_lambda_7ea81543_operator_call {
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern const char str_skin[];
struct VertexBlend;
extern const NiPoint3 NiPoint3_UNIT_ALL;
extern char BSTScatterTableKernel_deadbeef_BSFixedString_NiPoint3;
extern const char* BSFixedString_QString(const BSFixedString*);
extern void BSFixedString_ctor_char(BSFixedString*, const char*);
extern void BSFixedString_dtor(BSFixedString*);
extern void BSCRC32_GenerateCRC_uint64(unsigned&, uint64_t, unsigned);
extern void TESNPC_lambda_ded00be0_operator_call(VertexBlend*, const BSFixedString&, const NiPoint3*);
extern void* AllocateDefaultAlignedBytes(size_t);

struct VertexEntry {
    BSFixedString key;
    const NiPoint3* value;
    VertexEntry* next;
};
template <class Entry> struct ScatterKernel {
    unsigned state, capacity, freeCount, freeOffset;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
};
struct VertexMap {
    void* traits;
    ScatterKernel<VertexEntry> kernel;
    __forceinline bool Get(const BSFixedString& key, const NiPoint3*& value) const {
        unsigned hash;
        BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<uint64_t>(key.pData), 0);
        VertexEntry* found = 0;
        if (kernel.entries) {
            VertexEntry* entry = kernel.entries + (hash & (kernel.capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != kernel.sentinel);
            }
        }
        const bool valid = found != 0;
        if (valid)
            value = found->value;
        return valid;
    }
};
struct PositionEntry {
    BSFixedString key;
    NiPoint3 value;
    PositionEntry* next;
};
struct PositionKernel : ScatterKernel<PositionEntry> {
    void SetAt(const BSFixedString& key, const NiPoint3& position);
};
extern bool BSTScatterTableKernel_SetAt_BSFixedString_NiPoint3_NoOpPreviousValueFunctor(PositionKernel*, PositionEntry*, unsigned, const BSFixedString&, const NiPoint3&, NoOpPreviousValueFunctor&);
extern void BSTScatterTableBase_Rehash_BSFixedString_NiPoint3(PositionKernel*);
__forceinline void PositionKernel::SetAt(const BSFixedString& key, const NiPoint3& position) {
    unsigned crc;
    BSCRC32_GenerateCRC_uint64(crc, reinterpret_cast<uint64_t>(key.pData), 0);
    const unsigned hash = crc;
    NoOpPreviousValueFunctor handler;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_NiPoint3_NoOpPreviousValueFunctor(this, entries, hash, key, position, handler))
        BSTScatterTableBase_Rehash_BSFixedString_NiPoint3(this);
}

struct PositionMap {
    void* traits;
    PositionKernel kernel;
    static void* operator new(size_t size) throw() { return AllocateDefaultAlignedBytes(size); }
    PositionMap() {
        kernel.capacity = 0;
        kernel.freeCount = 0;
        kernel.freeOffset = 0;
        kernel.sentinel = reinterpret_cast<PositionEntry*>(&BSTScatterTableKernel_deadbeef_BSFixedString_NiPoint3);
        kernel.entries = 0;
    }

};
struct lambda_7ea81543200614987cce10756ce56dcb {
    VertexMap*& vertices;
    VertexBlend& blend;
    NiPoint3& position;
    PositionMap*& positions;
    unsigned operator()(NiAVObject* apObj) const;
};

// src: PC_PDB_2019 0x1405c2740
unsigned lambda_7ea81543200614987cce10756ce56dcb::operator()(NiAVObject* apObj) const {
    if (apObj) {
        const char* cname = BSFixedString_QString(&apObj->m_kName);
        if (cname) {
            size_t length = strlen(cname);
            if (length > 5 && !_stricmp(cname + length - 5, str_skin)) {
                BSFixedString name;
                BSFixedString_ctor_char(&name, cname);
                const NiPoint3* value;
                if (vertices->Get(name, value)) {
                    TESNPC_lambda_ded00be0_operator_call(&blend, name, value);
                    if (position != NiPoint3_UNIT_ALL) {
                        if (!positions)
                            positions = new PositionMap;
                        positions->kernel.SetAt(name, position);
                    }
                }
                BSFixedString_dtor(&name);
            }
        }
    }
    return 0;
}
}   // namespace ns_TESNPC_lambda_7ea81543_operator_call
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1405cfe90  shared/tesforms/character/BGSCharacterMorph.h:135
namespace ns_BGSCharacterMorph_Transform_GetIsIdentity {

extern "C" const NiPoint3 NiPoint3_ZERO; // NiPoint3::ZERO

namespace BGSCharacterMorph {
struct Transform {
    bool GetIsIdentity() const;

    NiPoint3 translation;
    NiPoint3 rotation;
    NiPoint3 scale;
};

// src: PC_PDB_2019 0x1405cfe90
bool Transform::GetIsIdentity() const
{
    return NiPoint3_ZERO == translation && NiPoint3_ZERO == rotation && NiPoint3_ZERO == scale;
}
}
}   // namespace ns_BGSCharacterMorph_Transform_GetIsIdentity
