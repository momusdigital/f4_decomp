// src/f4staging/f4blk_1405b0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x1405b4500
namespace f4m_1405b4500 {
extern unsigned char DAT_143715828[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
unsigned char FUN_1405c9a50(__int64, __int64, int, __int64, __int64, __int64);
void FUN_1405d1450(__int64);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);
void FUN_141b107a0(void*, int, int);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, unsigned __int64 destsz, const void* src, unsigned __int64 count);

void FUN_1405b4500(__int64 a0, int a1, float a2)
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
    unsigned char v1070;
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
    if ((unsigned int)(a1) < (unsigned int)(-1)) {
        a2 = (float)((float)(a2));
        v1004 = (float)((float)0);
        v1005 = ((unsigned int)(a1));
        v1006 = (__int64)((__int64)(a0));
        if (!((float)(a2) == v1004)) {
            if ((__int64)*(__int64*)((char*)((__int64)(a0)) + 760) == (__int64)0) {
                if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                    FUN_141b0f450((void*)DAT_1438cc980, (void*)DAT_1438cce00);
                }
                v1022 = (unsigned int)((unsigned int)0);
                v1023 = (__int64)((__int64)DAT_1438cc980);
                v1024 = (unsigned int)((unsigned int)0);
                v1025 = (unsigned int)(v1022 + (unsigned int)48);
                v1030 = (__int64)FUN_141b0efd0((void *)((__int64)(v1023)), (int)((int)(v1025)), (int)((int)(v1024)), (int)((int)(v1022)));
                v1039 = (unsigned int)((unsigned int)0);
                if (v1030 != (__int64)0) {
                    v1040 = (__int64)((__int64)DAT_143715828);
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
            FUN_141b107a0((void *)((__int64)(v1042)), (int)((int)(v1044)), (int)((int)(v1043)));
            v1059 = (unsigned int)(*(int*)((char*)((__int64)&lframe)));
            v1060 = (__int64)(*(__int64*)((char*)(v1045) + 32));
            v1061 = (__int64)((__int64)&v_lh3);
            v1062 = (__int64)((__int64)&a1);
            v1063 = (unsigned int)(v1059);
            v1064 = (__int64)((__int64)&a2);
            v1065 = (__int64)(v1045);
            v1070 = (unsigned char)FUN_1405c9a50((__int64)(v1065), (__int64)(v1060), (int)((int)(v1063)), (__int64)(v1062), (__int64)(v1064), (__int64)(v1061));
            while (!v1070) {
                v1079 = (__int64)(v1045);
                FUN_1405d1450((__int64)(v1079));
                v1093 = (__int64)(*(__int64*)((char*)(v1045) + 32));
                v1094 = (__int64)((__int64)&v_lh3);
                v1095 = (__int64)((__int64)&a2);
                v1096 = (__int64)((__int64)&a1);
                v1097 = (unsigned int)(v1059);
                v1098 = (__int64)(v1045);
                v1070 = (unsigned char)FUN_1405c9a50((__int64)(v1098), (__int64)(v1093), (int)((int)(v1097)), (__int64)(v1096), (__int64)(v1095), (__int64)(v1094));
            }
        } else {
        v1115 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 760));
        if (v1115 != (__int64)0) {
            v1116 = (__int64)((__int64)&a1);
            v1117 = (unsigned int)((unsigned int)0);
            FUN_141b107a0((void *)((__int64)(v1116)), (int)((int)(a1)), (int)((int)(v1117)));
            v1131 = (__int64)(*(__int64*)((char*)(v1115) + 40));
            if (v1131 != (__int64)0) {
                v1132 = (unsigned int)(*(int*)((char*)(v1115) + 12));
                v1133 = (unsigned int)((int)(a1));
                v1134 = (unsigned int)(v1132 - (unsigned int)1);
                v1135 = (__int64)(v1134 & v1133);
                v1136 = (__int64)(v1135 << (unsigned char)4);
                v1137 = (__int64)(v1136 + v1131);
                if ((__int64)*(__int64*)((char*)(v1137) + 8) != (__int64)0) {
                    v1138 = (unsigned int)((unsigned int)0);
                    v1139 = (unsigned int)((unsigned int)(v1138));
                    L1405b4670:;
                    if ((int)*(int*)((char*)(v1137)) != (int)(v1005)) {
                        v1139 = (__int64)(v1137);
                        v1137 = (__int64)(*(__int64*)((char*)(v1137) + 8));
                        if (v1137 != (__int64)*(__int64*)((char*)(v1115) + 24)) goto L1405b4670;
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
}   // namespace f4m_1405b4500

// @f4 0x1405b46f0
namespace f4m_1405b46f0 {
// TESNPC::GetMorphNameForSlider
// src: PDB 1.10.155

struct Owner_140604490;

void* ScatterTableFindValue_140604490(Owner_140604490* owner, unsigned int id);

struct MorphSlider
{
    BSFixedString negativeName;
    BSFixedString positiveName;
};

struct TESNPC
{
    unsigned char m_unknown[0x1B8];
    Owner_140604490* m_morphSliderTable;

    const char* GetMorphNameForSlider(unsigned int sliderID, float value);
};

const char* TESNPC::GetMorphNameForSlider(unsigned int sliderID, float value)
{
    if (m_morphSliderTable)
    {
        MorphSlider* slider = static_cast<MorphSlider*>(ScatterTableFindValue_140604490(m_morphSliderTable, sliderID));
        if (slider)
        {
            const char*name = !(value < 0.0f) ? slider->positiveName.QString() : slider->negativeName.QString();
            if (name && name[0])
                return name;

            if (value < 0.0f)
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
}   // namespace f4m_1405b46f0

// @f4 0x1405b4c30
namespace f4m_1405b4c30 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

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

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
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

extern BSTScatterTable<OverrideTraits> DAT_143715370;        // TESNPC -> facial bone morph intensity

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
        DAT_143715370.Remove(this);
    else
        DAT_143715370.SetAt(this, aIntensity);
}
}   // namespace f4m_1405b4c30
