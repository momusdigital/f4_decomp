// src/f4staging/f4blk_1405c0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <cmath>
#include <math.h>

// @f4 0x1405c1880
namespace f4m_1405c1880 {
// src: PC_PDB_2019 0x1405c1880 (function name and parameters)
// src: PDB 1.10.155 (class, struct, member, method and layout names of the stand-in types; untouched ranges are gaps named by their offset)

class ActorValueInfo;

// src: PDB 1.10.155 (the class template, from its instance BSTSingletonImplicit<ActorValue>: the size, 0x1, and QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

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

// src: PDB 1.10.155 (struct, members at their offsets, the size, 0x8)
struct NPC_DATA
{
    short sAutoCalcHealth;
    short sAutoCalcActionPoints;
    unsigned short usFarDistance;
    unsigned char cGearedUpWeapons;
    unsigned char unknown007;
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
}   // namespace f4m_1405c1880

// @f4 0x1405c1fa0
namespace f4m_1405c1fa0 {
class TESNPC;
class TESRace;
namespace BGSCharacterMorph {
struct Preset;
}
uint64_t FUN_1405c1fa0(uint64_t *a1,uint32_t a2,float a3);
class TESNPC {
public:
    float GetMorphSliderValue(unsigned int) const;
    char const * GetMorphNameForSlider(unsigned int, float) const;
};
class TESRace {
public:
    BGSCharacterMorph::Preset * GetMorphPreset(unsigned int) const;
};

extern uint8_t * DAT_1458d0880;

void FUN_1406790d0(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, float);
uint64_t FUN_141b41d40(uint8_t *, char *);
void FUN_141b41e60(uint8_t *);

uint64_t FUN_1405c1fa0(uint64_t *a1,uint32_t a2,float a3)
{
    uint32_t v1;
    uint8_t *v2;
    char *v3;
    float v4;
    uint64_t home_8;

    v2 = ((uint8_t *)(((TESRace *)(*(uint8_t **)*a1))->GetMorphPreset(a2)));
    if (v2 != (uint8_t *)0x0) {
        v4 = ((TESNPC *)((uint8_t *)a1[1]))->GetMorphSliderValue(*(uint32_t *)(v2 + 0x1c));
        FUN_1406790d0 (DAT_1458d0880,(uint8_t *)a1[2], *(uint8_t **)a1[3],(uint8_t *)a1[1],(uint8_t *)(v2 + 8), v4);
    }
    else {
        v3 = ((char *)(((TESNPC *)((uint8_t *)a1[1]))->GetMorphNameForSlider(a2, a3)));
        FUN_141b41d40((uint8_t *)(&home_8),v3);
        v1 = ((BSFixedString *)((uint8_t *)(&home_8)))->QLength();
        if (v1 != 0) {
            FUN_1406790d0 (DAT_1458d0880,(uint8_t *)a1[2], *(uint8_t **)a1[3],(uint8_t *)a1[1],(uint8_t *)(&home_8),fabs(a3));
        }
        FUN_141b41e60((uint8_t *)(&home_8));
    }
    return 1;
}
}   // namespace f4m_1405c1fa0
