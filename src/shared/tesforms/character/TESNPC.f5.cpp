// Functions of shared/tesforms/character/TESNPC in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <math.h>
#include <string.h>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "NiAVObject.h"
#include "NiExtraData.h"
#include "NiTransform.h"
#include <xmmintrin.h>
#include "shared/BSIntToType.h"
#include "shared/NiColorA.h"
#include "SEX.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "NiPointer.h"
#include "shared/BGSLocalizedString.h"
#include "types/BGSHeadPart.h"
#include "types/BGSAttackDataMap.h"
#include "types/BSFaceGenNiNode.h"
#include "types/NiCamera.h"

// @f4 0x1405b1900  shared/tesforms/character/TESNPC.cpp:6324
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_TESNPC_FillBoneScaleMap {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class TESRace;

extern float NiPoint3_UNIT_ALL;
extern float NiPoint3_UNIT_ALL_y;
extern float NiPoint3_UNIT_ALL_z;
extern char BSTScatterTableKernel_deadbeef_BSFixedString_NiPoint3;


void* AllocateDefaultAlignedBytes(size_t auiSize);

namespace BSCRC32
{
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

namespace BGSCharacterMorph
{
struct BoneBaseScales;
}

struct BoneBaseScalesEntry
{
    BSFixedString key;
    BGSCharacterMorph::BoneBaseScales* value;
    BoneBaseScalesEntry* pNext;
};

template <class K, class V, class Table> class BSTHashMap;
struct BSTDefaultScatterTable;

// Q14: the race's bone-base-scale map, with the scatter table's inline lookup
template <> class BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales*, BSTDefaultScatterTable>
{
public:
    // Q14: force-inlined lookup that keeps the found flag (setne/test)
    __forceinline bool GetAt(const BSFixedString& arKey, BGSCharacterMorph::BoneBaseScales*& arValue) const
    {
        const BoneBaseScalesEntry* pEntry;
        const bool bFound = Find(arKey, pEntry);
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    static unsigned int Hash(const BSFixedString& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)arKey.pData, 0);
        return uiCRC;
    }

    BoneBaseScalesEntry* GetEntryAt(unsigned int auiHash) const { return pEntries ? &pEntries[auiHash & (uiCapacity - 1)] : 0; }

    bool Find(const BSFixedString& arKey, const BoneBaseScalesEntry*& arpFound) const
    {
        const unsigned int uiHash = Hash(arKey);
        arpFound = 0;
        const BoneBaseScalesEntry* pEntry = GetEntryAt(uiHash);
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->key.pData == arKey.pData)
                {
                    arpFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != pSentinel);
        }
        return arpFound != 0;
    }

    uint64_t unk00;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    BoneBaseScalesEntry* pSentinel;
    uint64_t uiAllocatorPad;
    BoneBaseScalesEntry* pEntries;
};

struct BoneScaleEntry
{
    BSFixedString key;
    NiPoint3 value;
    BoneScaleEntry* pNext;
};


class BoneScaleTable;
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_NiPoint3(const BSFixedString& arKey, const NiPoint3& arValue); // the kernel's NoOpFunctor
bool BSTScatterTableKernel_SetAt_BSFixedString_NiPoint3_NoOpPreviousValueFunctor(BoneScaleTable* apTable, BoneScaleEntry* apEntries, unsigned int auiHash, const BSFixedString& arKey, const NiPoint3& arValue, NoOpPreviousValueFunctor& arFunctor); // the kernel's SetAt
void BSTScatterTableBase_Rehash_BSFixedString_NiPoint3(BoneScaleTable* apTable); // the table's Rehash

// Q14: the NiPoint3 scatter table with its inline clear and insert loop (the kernel calls by their bound names)
class BoneScaleTable
{
public:
    static void NoOpFunctor(const BSFixedString& arKey, const NiPoint3& arValue) { BSTScatterTableKernel_NoOpFunctor_BSFixedString_NiPoint3(arKey, arValue); }
    bool SetAt(BoneScaleEntry* apEntries, unsigned int auiHash, const BSFixedString& arKey, const NiPoint3& arValue, NoOpPreviousValueFunctor& arFunctor) { return BSTScatterTableKernel_SetAt_BSFixedString_NiPoint3_NoOpPreviousValueFunctor(this, apEntries, auiHash, arKey, arValue, arFunctor); }
    void Rehash() { BSTScatterTableBase_Rehash_BSFixedString_NiPoint3(this); }

    static unsigned int Hash(const BSFixedString& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)arKey.pData, 0);
        return uiCRC;
    }

    // Q14: force-inlined, as the game inlines it here
    __forceinline void Clear()
    {
        if (pEntries)
        {
            BoneScaleEntry* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    NoOpFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                    pEntry->key.~BSFixedString();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

    void Insert(const BSFixedString& arKey, const NiPoint3& arValue)
    {
        const unsigned int uiHash = Hash(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(pEntries, uiHash, arKey, arValue, kFunctor))
            Rehash();
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    void* pSentinel;
    uint64_t uiAllocatorPad;
    BoneScaleEntry* pEntries;
};

template <> class BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>
{
public:
    static void* operator new(size_t auiSize) { return AllocateDefaultAlignedBytes(auiSize); }

    BSTHashMap()
    {
        kTable.uiCapacity = 0;
        kTable.uiFree = 0;
        kTable.uiGood = 0;
        kTable.pSentinel = &BSTScatterTableKernel_deadbeef_BSFixedString_NiPoint3;
        kTable.pEntries = 0;
    }

    uint64_t unk00;
    BoneScaleTable kTable;
};

typedef BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> BoneScaleMap;


class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef() : uiIndex(0xffffffff) {}

    NiPointer<NiRefObject> spTree;
    unsigned int uiIndex;
};

struct FlattenedBone
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88;
    BSFixedString kName;
    uint64_t unk98;
};

class BSFlattenedBoneTree
{
public:
    static bool GetBoneByName(NiAVObject* apTree, const BSFixedString& arName, BSFlattenedBoneRef& arRef);

    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138;
    unsigned int uiNumBones;
    unsigned int iExpandedBoneCount;
    FlattenedBone* pBones;
};

class BSUtilities
{
public:
    static BSFlattenedBoneTree* GetFlattenedBoneTree(NiAVObject* apObject);
};

class TESRace
{
public:
    BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales*, BSTDefaultScatterTable>* GetBoneBaseScales(SEX aeSex) const;
};

class TESNPC;

// Q14: the closure of the bone-scale lambda (its call is out of line in the game)
struct GetBoneScalesFn
{
    const NiPoint3** ppweight;
    float* pdelta;
    NiPoint3* pscales;
    TESRace** pprace;
    const TESNPC* pthis;
};
void TESNPC_lambda_ded00be0_operator_call(GetBoneScalesFn* apFn, const BSFixedString& arName, BGSCharacterMorph::BoneBaseScales* apBase);

// Q14: the closure of the scene-graph lambda
struct ScaleBonesFn
{
    BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales*, BSTDefaultScatterTable>** ppboneBaseScales;
    GetBoneScalesFn* pfnGetBoneScales;
    NiPoint3* pscales;
    BoneScaleMap** pparpMap;
};
void BSVisit_TraverseScenegraphNodes_lambda_7ea81543(NiAVObject* apRoot, ScaleBonesFn& arFn);

class TESNPC
{
public:
    SEX GetSex();
    void FillBoneScaleMap(NiAVObject* apRoot, BoneScaleMap*& arpMap, const NiPoint3* apWeight) const;

    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0;
    TESRace* pFormRace;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218;
    uint64_t unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270;
    NiPoint3 MorphWeight;
};

// Q14: the 2D point's arithmetic as copy-then-modify (the game copies the left operand whole)
inline NiPoint2 operator*(const NiPoint2& arPt, float afScalar) { NiPoint2 kResult = arPt; kResult.x *= afScalar; kResult.y *= afScalar; return kResult; }
inline NiPoint2 operator+(const NiPoint2& arA, const NiPoint2& arB) { NiPoint2 kResult = arA; kResult.x += arB.x; kResult.y += arB.y; return kResult; }
inline NiPoint2 operator-(const NiPoint2& arA, const NiPoint2& arB) { NiPoint2 kResult = arA; kResult -= arB; return kResult; }
// Q14: the squared length summed into one accumulator (register of the sum)
inline float Length(const NiPoint2& arPt) { float fSq = arPt.x * arPt.x; fSq += arPt.y * arPt.y; return sqrtf(fSq); }

// src: PC_PDB_2019 0x1405b1900
void TESNPC::FillBoneScaleMap(NiAVObject* apRoot, BoneScaleMap*& arpMap, const NiPoint3* apWeight) const
{
    if (arpMap)
        arpMap->kTable.Clear();

    // Q14: the default scale read member-wise from its three floats
    NiPoint3 scales;
    scales.x = NiPoint3_UNIT_ALL;
    scales.y = NiPoint3_UNIT_ALL_y;
    scales.z = NiPoint3_UNIT_ALL_z;
    TESRace* prace = pFormRace;
    const NiPoint3* pweight = apWeight ? apWeight : &MorphWeight;

    float h = sqrtf(3.0f) * 0.5f;
    NiPoint2 p0(0.0f, h);
    NiPoint2 p1(1.0f, h);
    NiPoint2 p2(0.5f, 0.0f);
    NiPoint2 center = p0 * pweight->x + p2 * pweight->y + p1 * pweight->z;
    NiPoint2 tri = p2 + p0 + p1;
    float delta = (h - Length(center - tri * (1.0f / 3.0f))) / h;

    GetBoneScalesFn fnGetBoneScales = { &pweight, &delta, &scales, &prace, this };

    if (!prace)
        return;
    BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales*, BSTDefaultScatterTable>* pboneBaseScales = prace->GetBoneBaseScales(const_cast<TESNPC*>(this)->GetSex());
    if (!pboneBaseScales)
        return;

    BSFlattenedBoneTree* pTree = BSUtilities::GetFlattenedBoneTree(apRoot);
    if (pTree && pTree->uiNumBones)
    {
        // Q14: a signed index compared unsigned (the bone offset is strength-reduced)
        for (int i = 0; (unsigned int)i < pTree->uiNumBones; ++i)
        {
            const BSFixedString& name = pTree->pBones[i].kName;
            const char* pName = name.QString();
            if (!pName)
                continue;
            size_t uiLength = strlen(pName);
            if (uiLength <= 5 || _stricmp(pName + uiLength - 5, "_skin"))
                continue;

            BSFlattenedBoneRef foundBone;
            if (BSFlattenedBoneTree::GetBoneByName(reinterpret_cast<NiAVObject*>(pTree), name, foundBone))
            {
                BGSCharacterMorph::BoneBaseScales* pbaseScales;
                if (pboneBaseScales->GetAt(name, pbaseScales))
                {
                    TESNPC_lambda_ded00be0_operator_call(&fnGetBoneScales, name, pbaseScales);
                    BSFixedString cname(pName);
                    if (!(scales.x == NiPoint3_UNIT_ALL && scales.y == NiPoint3_UNIT_ALL_y && scales.z == NiPoint3_UNIT_ALL_z))
                    {
                        if (!arpMap)
                            arpMap = new BoneScaleMap;
                        arpMap->kTable.Insert(cname, scales);
                    }
                }
            }
        }
    }
    else
    {
        ScaleBonesFn scaleBones = { &pboneBaseScales, &fnGetBoneScales, &scales, &arpMap };
        BSVisit_TraverseScenegraphNodes_lambda_7ea81543(apRoot, scaleBones);
    }
}
}   // namespace ns_TESNPC_FillBoneScaleMap
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1405b3270  shared/tesforms/character/TESNPC.cpp:4847
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESNPC_SwitchRace {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESRace;

// The scrap-allocated array's members (the game's inline forms).
template<class TElement> class BSTArray<TElement, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    void DestructItems(unsigned int auiStartIndex, unsigned int auiCount)
    {
        TElement* pItems = static_cast<TElement*>(QBuffer()) + auiStartIndex;
        for (unsigned int i = 0; i < auiCount; ++i)
            pItems[i].~TElement();
    }

    void Clear(bool abFreeMemory)
    {
        if (QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }

    void InitialReserve(unsigned int auiCount)
    {
        BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiCount, sizeof(TElement));
    }
};

template<class TElement> class BSScrapArray : public BSTArray<TElement, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    explicit BSScrapArray(unsigned int auiReserveSize)
    {
        this->InitialReserve(auiReserveSize);
    }
};

namespace BSContainer
{
    enum ForEachResult : int
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}


namespace BGSCharacterTint
{
    enum EntrySlot
    {
        ENTRY_SLOT_SKIN_TONE = 12
    };

    namespace Template
    {
        class Groups;
    }

    class Entry;

    class Entries : public BSTArray<Entry*, BSTArrayHeapAllocator>
    {
    public:
        Entry* GetFirstEntryForSlot(const Template::Groups* apGroups, EntrySlot aeSlot) const;
    };
}

class PlayerCharacter
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358;
    uint64_t unk360, unk368, unk370, unk378, unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8;
    uint64_t unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8, unk400, unk408, unk410, unk418;
    uint64_t unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8;
    uint64_t unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5a0, unk5a8, unk5b0, unk5b8, unk5c0, unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638, unk640, unk648, unk650, unk658;
    uint64_t unk660, unk668, unk670, unk678, unk680, unk688, unk690, unk698, unk6a0, unk6a8, unk6b0, unk6b8;
    uint64_t unk6c0, unk6c8, unk6d0, unk6d8, unk6e0, unk6e8, unk6f0, unk6f8, unk700, unk708, unk710, unk718;
    uint64_t unk720, unk728, unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7a0, unk7a8, unk7b0, unk7b8, unk7c0, unk7c8, unk7d0, unk7d8;
    uint64_t unk7e0, unk7e8, unk7f0, unk7f8, unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878, unk880, unk888, unk890, unk898;
    uint64_t unk8a0, unk8a8, unk8b0, unk8b8, unk8c0, unk8c8, unk8d0, unk8d8, unk8e0, unk8e8, unk8f0, unk8f8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938, unk940, unk948, unk950, unk958;
    uint64_t unk960, unk968, unk970, unk978, unk980, unk988, unk990, unk998, unk9a0, unk9a8, unk9b0, unk9b8;
    uint64_t unk9c0, unk9c8, unk9d0, unk9d8, unk9e0, unk9e8, unk9f0, unk9f8, unka00, unka08, unka10, unka18;
    uint64_t unka20, unka28, unka30, unka38, unka40, unka48, unka50, unka58, unka60, unka68, unka70, unka78;
    uint64_t unka80, unka88, unka90, unka98, unkaa0, unkaa8, unkab0, unkab8, unkac0, unkac8, unkad0, unkad8;
    uint64_t unkae0, unkae8, unkaf0, unkaf8, unkb00, unkb08, unkb10, unkb18, unkb20, unkb28, unkb30, unkb38;
    uint64_t unkb40, unkb48, unkb50, unkb58, unkb60, unkb68, unkb70, unkb78, unkb80, unkb88, unkb90, unkb98;
    uint64_t unkba0, unkba8, unkbb0, unkbb8, unkbc0, unkbc8, unkbd0, unkbd8, unkbe0, unkbe8, unkbf0, unkbf8;
    uint64_t unkc00, unkc08, unkc10, unkc18, unkc20, unkc28, unkc30, unkc38, unkc40, unkc48, unkc50, unkc58;
    uint64_t unkc60, unkc68, unkc70, unkc78, unkc80, unkc88, unkc90, unkc98, unkca0, unkca8, unkcb0, unkcb8;
    uint64_t unkcc0, unkcc8, unkcd0, unkcd8, unkce0, unkce8, unkcf0, unkcf8;
    BGSCharacterTint::Entries* pTintingData;
    uint64_t pComplexion;
    TESRace* pCharGenRace;
};

extern NiPointer<PlayerCharacter> pPlayer;

class BGSAttackDataForm : public BaseFormComponent
{
public:
    void SetAttackDataMap(BGSAttackDataMap* apMap);

    BGSAttackDataMap* pAttackDataMap;
};


class TESRace : public TESForm
{
public:
    struct FaceRelatedData
    {
        const BGSCharacterTint::Template::Groups* pTintGroups;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>* pHeadPartsA;
    };

    bool GetFlag(unsigned int auiBit) const { return ((uiRaceFlags >> auiBit) & 1) != 0; }

    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090;
    BGSAttackDataForm AttackDataForm;
    uint64_t unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100;
    uint64_t unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160;
    uint64_t unk168, unk170, unk178, unk180, unk188, unk190, unk198;
    unsigned int uiRaceFlags;
    unsigned int Data_fAccelerate;
    uint64_t unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200;
    uint64_t unk208, unk210, unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260;
    uint64_t unk268, unk270, unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8, unk2c0;
    uint64_t unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8, unk300, unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378, unk380;
    uint64_t unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8, unk3c0, unk3c8, unk3d0, unk3d8, unk3e0;
    uint64_t unk3e8, unk3f0, unk3f8, unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438, unk440;
    uint64_t unk448, unk450, unk458, unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4a0;
    uint64_t unk4a8, unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8, unk500;
    uint64_t unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548, unk550, unk558, unk560;
    uint64_t unk568, unk570, unk578, unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8, unk5c0;
    uint64_t unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8, unk600, unk608, unk610, unk618, unk620;
    uint64_t unk628, unk630, unk638, unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680;
    uint64_t unk688, unk690;
    FaceRelatedData* pFaceRelatedData[2];
};

class TESActorBase : public TESForm
{
public:
    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8;
    uint64_t unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170;
    BGSAttackDataForm AttackDataForm;
    uint64_t unk188, unk190, unk198, unk1a0, unk1a8;
};

class TESRaceForm : public BaseFormComponent
{
public:
    virtual bool SwitchRace(TESRace* apRace);

    TESRace* pFormRace;
};

class TESNPC;

namespace TESNPCHelper
{
    struct MergeHeadPartsFunctor
    {
        MergeHeadPartsFunctor(BSScrapArray<BGSHeadPart*>& arFlattened, unsigned int& aruiSize) : rFlattened(arFlattened), ruiSize(aruiSize) {}
        BSContainer::ForEachResult operator()(BGSHeadPart* apPart) const;

        BSScrapArray<BGSHeadPart*>& rFlattened;
        unsigned int& ruiSize;
    };
}

class TESNPC : public TESActorBase, public TESRaceForm
{
public:
    virtual bool SwitchRace(TESRace* apRace);

    SEX GetSex();
    void CalculateBodyTintColor(NiColorA& arColor, BGSCharacterTint::Entry* apEntry, bool abA, bool abB);
    void GenerateFlattenedHeadPartArray(BSScrapArray<BGSHeadPart*>& arFlattened) const;
    void CopyHeadPartsFrom(BGSHeadPart* const* apSource, unsigned int auiCount, BGSHeadPart**& arpDest, unsigned int& aruiUsed);
    template<class F> void ForEachHeadPart(const F& arFunctor) const;
    static void SetAlternateHeadPartList(const TESNPC* apNPC, BGSHeadPart** apParts, unsigned int auiCount);

    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218;
    uint64_t unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260;
    TESRace* pOriginalRace;
    TESNPC* pFaceNPC;
    float fMorphWeightX;
    float fMorphWeightY;
    float fMorphWeightZ;
    float fHeight;
    float fHeightMax;
};

// Q14: pointer iterator of the race's head-part array
template<class T> struct ArrayIterator
{
    ArrayIterator(T* apItem) : pItem(apItem) {}
    bool operator!=(const ArrayIterator& arOther) const { return pItem != arOther.pItem; }
    ArrayIterator& operator++() { ++pItem; return *this; }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: PC_PDB_2019 0x1405b3270
bool TESNPC::SwitchRace(TESRace* apRace)
{
    bool bIsPlayer = GetFormID() == 7;
    TESRace* pOldRace = pFormRace;
    if (!apRace)
        apRace = pOriginalRace;
    if (!apRace || apRace == pOldRace)
        return false;

    SetAlternateHeadPartList(this, nullptr, 0);
    if (pPlayer && bIsPlayer && pPlayer->pTintingData->size)
    {
        TESRace::FaceRelatedData* pFaceData = pOldRace->pFaceRelatedData[GetSex()];
        if (pFaceData && pFaceData->pTintGroups)
        {
            NiColorA newBody;
            // Q14: the tint entries through a named local (register choice)
            BGSCharacterTint::Entries* pEntries = pPlayer->pTintingData;
            CalculateBodyTintColor(newBody, pEntries->GetFirstEntryForSlot(pFaceData->pTintGroups, BGSCharacterTint::ENTRY_SLOT_SKIN_TONE), true, false);
        }
    }

    if (pOriginalRace == apRace)
    {
        pFormRace = apRace;
        RemoveChange(0x2000000);
        pOriginalRace = nullptr;
    }
    else if (!apRace->GetFlag(27) && !apRace->GetFlag(26))
    {
        pFormRace = apRace;
        AddChange(0x2000000);
        // Q14: a bool local set in two steps (keeps the setne/test form)
        bool doMergeHeadParts = true;
        if (bIsPlayer)
            doMergeHeadParts = apRace != pPlayer->pCharGenRace;
        if (doMergeHeadParts)
        {
            BSScrapArray<BGSHeadPart*> flattenedHeadPartsA(0x20);
            GenerateFlattenedHeadPartArray(flattenedHeadPartsA);
            BGSHeadPart** ptempHeadPartsA = nullptr;
            unsigned int uisize = 0;
            if (flattenedHeadPartsA.size)
                CopyHeadPartsFrom(static_cast<BGSHeadPart**>(flattenedHeadPartsA.QBuffer()), flattenedHeadPartsA.size, ptempHeadPartsA, uisize);
            SetAlternateHeadPartList(this, ptempHeadPartsA, uisize);
        }
        AddChange(0x800);
        if (!pOriginalRace)
            pOriginalRace = pOldRace;
        if (bIsPlayer && !pPlayer->pCharGenRace)
            pPlayer->pCharGenRace = pOriginalRace;
    }
    else
    {
        BSScrapArray<BGSHeadPart*> flattenedHeadPartsA(0x20);
        unsigned int uiusedFlags = 0;
        // Q14: inner scope so the functor shares its stack slot
        {
            TESNPCHelper::MergeHeadPartsFunctor functor(flattenedHeadPartsA, uiusedFlags);
            TESRace::FaceRelatedData* pFaceData = apRace->pFaceRelatedData[GetSex()];
            if (pFaceData && pFaceData->pHeadPartsA)
            {
                BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>* pRaceParts = pFaceData->pHeadPartsA;
                unsigned int uiCount = pRaceParts->size;
                // Q14: begin set as zero-then-assign and end as a ternary with differently spelled tests (block order and registers)
                ArrayIterator<BGSHeadPart*> pBegin(nullptr);
                if (uiCount > 0)
                    pBegin = ArrayIterator<BGSHeadPart*>(static_cast<BGSHeadPart**>(pRaceParts->QBuffer()));
                ArrayIterator<BGSHeadPart*> pEnd(!uiCount ? nullptr : static_cast<BGSHeadPart**>(pRaceParts->QBuffer()) + uiCount);
                for (ArrayIterator<BGSHeadPart*> pIter = pBegin; pIter != pEnd; ++pIter)
                {
                    if (functor(*pIter) != BSContainer::FER_CONTINUE)
                        break;
                }
            }
            if (apRace->GetFlag(26))
                ForEachHeadPart(functor);
        }

        pFormRace = apRace;
        AddChange(0x2000000);
        // Q14: inner scope so the out-parameters reuse the home slots
        {
            BGSHeadPart** ptempHeadPartsA = nullptr;
            unsigned int uisize = 0;
            if (flattenedHeadPartsA.size)
                CopyHeadPartsFrom(static_cast<BGSHeadPart**>(flattenedHeadPartsA.QBuffer()), flattenedHeadPartsA.size, ptempHeadPartsA, uisize);
            // Q14: a clean copy of the out-parameter keeps it in a saved register
            BGSHeadPart** pParts = ptempHeadPartsA;
            SetAlternateHeadPartList(this, pParts, uisize);
            if (pParts)
                MemoryManager::Instance().Deallocate(pParts, false);
        }
        if (!pOriginalRace)
            pOriginalRace = pOldRace;
        if (bIsPlayer && !pPlayer->pCharGenRace)
            pPlayer->pCharGenRace = pOriginalRace;
    }

    if (fHeight == 0.0f)
        fHeight = 1.0f;
    if (fHeightMax == 0.0f)
        fHeightMax = 1.0f;
    AttackDataForm.SetAttackDataMap(pFormRace->AttackDataForm.pAttackDataMap);
    return true;
}
}   // namespace ns_TESNPC_SwitchRace
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1405b5dc0  shared/tesforms/character/TESNPC.cpp:5051
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_TESNPC_ApplyAllCustomizationMorphs {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1405b5dc0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and template argument names and layouts of the
// stand-in types; untouched ranges are gaps named by their offset)

class BGSTextureSet;
class TESRace;
class BSFaceGenManager;

// src: PDB 1.10.155 (struct BSCRC32 namespace function and its parameters)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash and its parameter)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey, 0);
        return uiCRC;
    }
};

struct BSTScatterTableDefaultKVStorageBase
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: members Key and Value)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage : BSTScatterTableDefaultKVStorageBase
{
    TLookup Key;
    TStored Value;
};

template <class TLookup, class TStored, class TKVStorage>
struct BSTScatterTableEntry
{
    TLookup Key;
    TStored Value;
    BSTScatterTableEntry* pNext;
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

template <class TLookup, class TStored, class TKVStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the members, FindEntry, GetOccupied and their parameters)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    static EntryType* GetOccupied(EntryType* apCurr, const EntryType* apEnd)
    {
        while (apCurr < apEnd && apCurr->pNext == 0)
            ++apCurr;
        return apCurr;
    }

    const EntryType* FindEntry(const EntryType* apTable, unsigned int auiHash, const KeyType& arKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = apTable + (auiHash & (uiSize - 1));
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the base over the kernel, its ConstIterator and Iterator
// and their members and operators, GetAt, begin and end and their parameters, the member pTable)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public BSTScatterTableHeapAllocator<typename TTraits::EntryType>
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct ConstIterator
    {
        ConstIterator() : pCurr(0), pEnd(0) {}

        ConstIterator(EntryType* apTable, unsigned int auiSize) : pCurr(0), pEnd(0)
        {
            if (apTable)
            {
                pCurr = apTable;
                pEnd = apTable + auiSize;
                while (IsEmptySlot()) ++pCurr;
            }
        }

        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}

        bool IsEmptySlot() const { return pCurr < pEnd && pCurr->pNext == 0; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        const ConstIterator& operator++()
        {
            do { ++pCurr; } while (pCurr < pEnd && pCurr->pNext == 0);
            return *this;
        }

        EntryType* pCurr;
        const EntryType* pEnd;
    };

    struct Iterator : public ConstIterator
    {
        Iterator() {}
        Iterator(EntryType* apTable, unsigned int auiSize) : ConstIterator(apTable, auiSize) {}
        Iterator(EntryType* apCurr, const EntryType* apEnd) : ConstIterator(apCurr, apEnd) {}

        EntryType* operator->() const { return this->pCurr; }
        const Iterator& operator++()
        {
            ConstIterator::operator++();
            return *this;
        }
    };

    bool GetAt(const KeyType& arKey, ValueType& arOut) const
    {
        const EntryType* pEntry = this->FindEntry(pTable, this->Hash(arKey), arKey);
        if (pEntry)
        {
            arOut = pEntry->Value;
            return true;
        }
        return false;
    }

    ConstIterator begin() const { return ConstIterator(pTable, this->uiSize); }
    ConstIterator end() const { return ConstIterator(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0); }
    Iterator begin() { return Iterator(pTable, this->uiSize); }
    Iterator end() { return Iterator(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0); }

    EntryType* pTable;
};

template <class TLookup, class TStored, class TKVStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage> >, uiMinSize> >
{
};

template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage<TLookup, TStored>, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, GetAt, GetKey, GetValue, begin and end and their parameters)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::TableType::ConstIterator ConstIterator;
    typedef typename TTraits::TableType::Iterator Iterator;

    bool GetAt(const typename TTraits::KeyType& arKey, typename TTraits::ValueType& arOut) const
    {
        return TTraits::TableType::GetAt(arKey, arOut);
    }
    void GetKey(const ConstIterator& arIter, typename TTraits::KeyType& arKey) const { arKey = arIter.pCurr->Key; }
    void GetValue(const ConstIterator& arIter, typename TTraits::ValueType& arValue) const { arValue = arIter.pCurr->Value; }

    ConstIterator begin() const { return TTraits::TableType::begin(); }
    ConstIterator end() const { return TTraits::TableType::end(); }
};

template <class TLookup, class TStored, template <class, class> class TTable = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};


namespace BGSCharacterMorph
{
    // src: PDB 1.10.155 (struct Preset: members Name, cMorph, pTextureSet, cFlags and uiID; the size, 0x20)
    struct Preset
    {
        BGSLocalizedString Name;
        BSFixedString cMorph;
        BGSTextureSet* pTextureSet;
        unsigned char cFlags;
        unsigned char unknown019[0x3];
        unsigned int uiID;
    };

    // src: PDB 1.10.155 (struct Slider: members pMorphNamesA and uiUniqueID; the size, 0x18)
    struct Slider
    {
        BSFixedString pMorphNamesA[2];
        unsigned int uiUniqueID;
        unsigned char unknown014[0x4];
    };
}

// src: PDB 1.10.155 (class TESRace: GetMorphPreset and GetMorphSlider and their parameters)
class TESRace
{
public:
    BGSCharacterMorph::Preset* GetMorphPreset(unsigned int auiID) const;
    BGSCharacterMorph::Slider* GetMorphSlider(unsigned int auiID) const;
};

// src: PDB 1.10.155 (class BSFaceGenManager: ApplyCharGenMorphToHeadPart and its parameters)
class BSFaceGenManager
{
public:
    void ApplyCharGenMorphToHeadPart(BSFaceGenNiNode* apHeadNode, BGSHeadPart* apHeadPart, const BSFixedString& arsMorphName, float afModifierValue);
};

// BSFaceGenManager's singleton pointer (src: PDB 1.10.155), the QInstancePtr static of
// BSTSingletonSDM<BSFaceGenManager, BSTSingletonSDMOpStaticBuffer>, which the shared map does not name
extern BSFaceGenManager* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;

// src: PDB 1.10.155 (class TESNPC: the virtual destructor, ApplyAllCustomizationMorphs and its parameters, the
// members at their offsets; the size, 0x308)
class TESNPC
{
public:
    virtual ~TESNPC();

    void ApplyAllCustomizationMorphs(BGSHeadPart* apHeadPart, BSFaceGenNiNode* apHeadNode) const;

    unsigned char unknown008[0x1b0];
    TESRace* pFormRace;
    unsigned char unknown1c0[0x138];
    BSTHashMap<unsigned int, float, BSTDefaultScatterTable>* pMorphSliderValues;
    unsigned char unknown300[0x8];
};

// For every morph slider value the NPC carries, apply the matching customization morph to the head part: a preset
// names its morph directly, with the value stored for the preset's own slider; otherwise the slider's morph for the
// value's sign (the other sign's when that one is unnamed) is applied with the value's magnitude.
void TESNPC::ApplyAllCustomizationMorphs(BGSHeadPart* apHeadPart, BSFaceGenNiNode* apHeadNode) const
{
    BGSHeadPart*& rHeadPart = apHeadPart; // Q14: reference to the head part parameter, kept for the bytes (644 B with it, 645 B without: the parameter is stored and reloaded elsewhere; the PDB lists no such local)
    TESRace* pRace = pFormRace;
    TESRace*& rRace = pRace; // Q14: reference to the race local, kept for the bytes (644 B either way, but without it the race local gets a stack-relative store instead of the frame-base-relative one in the first instructions; the PDB lists no such local)
    if (pRace == 0)
        return;

    BSTHashMap<unsigned int, float, BSTDefaultScatterTable>* pSliderValues = pMorphSliderValues;
    if (pSliderValues == 0)
        return;

    BSTHashMap<unsigned int, float, BSTDefaultScatterTable>::ConstIterator iter = pSliderValues->begin();
    BSTHashMap<unsigned int, float, BSTDefaultScatterTable>::ConstIterator iterEnd = pSliderValues->end();
    while (iter != iterEnd)
    {
        unsigned int uiID = iter.pCurr->Key;
        float fValue = iter.pCurr->Value;

        BGSCharacterMorph::Preset* pPreset = rRace->GetMorphPreset(uiID);
        if (pPreset)
        {
            unsigned int uiPresetID = pPreset->uiID;
            float fPresetValue = 0.0f;
            if (pMorphSliderValues)
                pMorphSliderValues->GetAt(uiPresetID, fPresetValue);
            BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->ApplyCharGenMorphToHeadPart(apHeadNode, rHeadPart, pPreset->cMorph, fPresetValue);
        }
        else
        {
            const char* pcMorphName = 0;
            BGSCharacterMorph::Slider* pSlider = pFormRace ? pFormRace->GetMorphSlider(uiID) : 0;
            if (pSlider)
            {
                pcMorphName = (fValue >= 0.0f ? pSlider->pMorphNamesA[1] : pSlider->pMorphNamesA[0]).QString();
                if (pcMorphName == 0 || *pcMorphName == '\0')
                {
                    if (fValue < 0.0f)
                        pcMorphName = pSlider->pMorphNamesA[1].QString();
                    else
                        pcMorphName = pSlider->pMorphNamesA[0].QString();
                }
            }
            BSFixedString cMorphName(pcMorphName);
            if (cMorphName.QLength() != 0)
                BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->ApplyCharGenMorphToHeadPart(apHeadNode, rHeadPart, cMorphName, fabsf(fValue));
        }
        ++iter;
    }
}
}   // namespace ns_TESNPC_ApplyAllCustomizationMorphs
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x1405c09b0  shared/tesforms/character/TESNPC.cpp:6683
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TESNPC_MorphFaceBone {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

static inline void setRow(NiPoint4 &row, float x, float y, float z, float w) {
    row.v.x = x;
    row.v.y = y;
    row.v.z = z;
    row.v.w = w;
}

static inline void copyRow(NiPoint4 &dst, const NiPoint4 &src) {
    setRow(dst, src.v.x, src.v.y, src.v.z, src.v.w);
}

static inline void copyRotation(NiMatrix3 &dst, const NiMatrix3 &src) {
    for (int i = 0; i < 3; ++i)
        copyRow(dst.m_pEntry[i], src.m_pEntry[i]);
}

static inline __m128 loadRow(const NiPoint4 &row) { return _mm_load_ps(row.m_pt); }

// Q14: The first two columns use an aligned X weight. The third uses direct products.
static inline __m128 rotateLast(const __m128 *axes, __m128 row) {
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(row, row, 0), axes[0]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(row, row, 0x55), axes[1]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(row, row, 0xaa), axes[2]);
    return _mm_add_ps(_mm_add_ps(x, y), z);
}
static inline __m128 rotateColumn(const __m128 *axes, __m128 row) {
    NiPoint4 xWeight;
    _mm_store_ps(xWeight.m_pt, _mm_shuffle_ps(row, row, 0));
    const __m128 &yWeight = _mm_shuffle_ps(row, row, 0x55);
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(loadRow(xWeight), axes[0]), _mm_mul_ps(yWeight, axes[1])),
                      _mm_mul_ps(_mm_shuffle_ps(row, row, 0xaa), axes[2]));
}
static __forceinline void compose(NiMatrix3 &a, const NiMatrix3 &b) {
    NiMatrix3 result;
    NiPoint4 first = b.m_pEntry[0];
    NiPoint4 second = b.m_pEntry[1];
    __m128 third = loadRow(b.m_pEntry[2]);
    const __m128 axes[] = {loadRow(a.m_pEntry[0]), loadRow(a.m_pEntry[1]), loadRow(a.m_pEntry[2])};
    _mm_store_ps(result.m_pEntry[0].m_pt, rotateColumn(axes, loadRow(first)));
    __m128 rotatedY = rotateColumn(axes, loadRow(second));
    __m128 rotatedZ = rotateLast(axes, third);
    _mm_store_ps(result.m_pEntry[1].m_pt, rotatedY);
    _mm_store_ps(result.m_pEntry[2].m_pt, rotatedZ);
    copyRotation(a, result);
}

static inline NiPoint3 rotatePoint(const NiMatrix3 &rot, const NiPoint3 &p) {
    return NiPoint3(rot.m_pEntry[0].v.x * p.x + rot.m_pEntry[1].v.x * p.y + rot.m_pEntry[2].v.x * p.z,
                    rot.m_pEntry[0].v.y * p.x + rot.m_pEntry[1].v.y * p.y + rot.m_pEntry[2].v.y * p.z,
                    rot.m_pEntry[0].v.z * p.x + rot.m_pEntry[1].v.z * p.y + rot.m_pEntry[2].v.z * p.z);
}

extern const NiPoint3 NiPoint3_UNIT_ALL;
extern const BSFixedString BSTransformExtra_TagS;
namespace BGSCharacterMorph {
struct Transform {
    NiPoint3 kPosition, kRotation, kScale;
    Transform() : kPosition(NiPoint3::ZERO), kRotation(NiPoint3::ZERO), kScale(NiPoint3::ZERO) {}
    bool IsIdentity() const {
        return kPosition == NiPoint3::ZERO && kRotation == NiPoint3::ZERO && kScale == NiPoint3::ZERO;
    }
};
} // namespace BGSCharacterMorph
class BSTransformExtra : public NiExtraData {
  public:
    NiTransform kTransform;
    BSTransformExtra();
    // Allocation tests for a null result before constructing the extra data.
    static void *operator new(size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};
class NiUpdateData {
  public:
    float fTime;
    NiCamera* pCamera;
    unsigned flags, renderObjects, fadeNodeDepth;
    NiUpdateData() : fTime(0.0f), pCamera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};
class TESNPC {
  private:
    void MorphFaceBone(NiAVObject *, bool) const;
};
extern void TESNPC_CalcFacialBoneTransform(const TESNPC *, BGSCharacterMorph::Transform &, const BSFixedString &);
extern NiExtraData *NiObjectNET_GetExtraData(const NiObjectNET *, const BSFixedString &);
extern bool NiObjectNET_AddExtraData(NiObjectNET *, NiExtraData *);
extern void BSUtilities_NonUniformScaleAVObject(NiMatrix3 &, float, float, float);
extern void NiAVObject_Update(NiAVObject *, NiUpdateData &);

// src: PC_PDB_2019 0x1405c09b0
void TESNPC::MorphFaceBone(NiAVObject *apObj, bool aUpdate3D) const {
    if (!apObj)
        return;
    BGSCharacterMorph::Transform ktransform;
    BSFixedString cname(apObj->m_kName.QString() + 5);
    TESNPC_CalcFacialBoneTransform(this, ktransform, cname);
    bool update = false;
    BSTransformExtra *extra = static_cast<BSTransformExtra *>(NiObjectNET_GetExtraData(apObj, BSTransformExtra_TagS));
    NiTransform &local = apObj->m_kLocal;
    if (extra) {
        copyRotation(local.m_Rotate, extra->kTransform.m_Rotate);
        local.m_Translate = extra->kTransform.m_Translate;
        update = aUpdate3D;
    }
    if (!ktransform.IsIdentity()) {
        if (!extra) {
            extra = new BSTransformExtra;
            copyRotation(extra->kTransform.m_Rotate, local.m_Rotate);
            extra->kTransform.m_Translate = local.m_Translate;
            NiObjectNET_AddExtraData(apObj, extra);
        }
        ktransform.kPosition = rotatePoint(local.m_Rotate, ktransform.kPosition);
        NiMatrix3 kmorphRot;
        kmorphRot.FromEulerAnglesZXY(ktransform.kRotation.z, ktransform.kRotation.x, ktransform.kRotation.y);
        ktransform.kScale += NiPoint3_UNIT_ALL;
        BSUtilities_NonUniformScaleAVObject(kmorphRot, ktransform.kScale.x, ktransform.kScale.y, ktransform.kScale.z);
        local.m_Translate = local.m_Translate + ktransform.kPosition;
        compose(local.m_Rotate, kmorphRot);
        update = aUpdate3D;
    }
    if (update) {
        NiUpdateData data;
        NiAVObject_Update(apObj, data);
    }
}
}   // namespace ns_TESNPC_MorphFaceBone
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
