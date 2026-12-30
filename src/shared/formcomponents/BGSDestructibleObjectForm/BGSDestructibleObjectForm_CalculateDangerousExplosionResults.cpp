#include "f4_common.h"
#include "BSScrapArray.h"
#include "TESObjectREFR.h"
#include "types/ExtraDataList.h"

class BGSExplosion
{
public:
    uint8_t pad00[0x120];
    float fDamage;
};


template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <>
class BSTArray<BSTTuple<BGSExplosion*, float>, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    template <class U1, class U2>
    uint32_t Add(U1 aFirst, U2 aSecond);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

struct DestructibleObjectStage
{
    uint8_t cModelDamageStage;
    uint8_t cHealthPercentage;
    uint8_t cFlags;
    uint8_t pad03;
    uint32_t uiSelfDamagePerSecond;
    BGSExplosion* pExplosion;
};

struct DestructibleObjectData
{
    uint32_t uiHealth;
    uint8_t cNumStages;
    uint8_t cFlags;
    uint8_t pad06[2];
    DestructibleObjectStage** pStages;
};

class BGSDestructibleObjectForm
{
public:
    uint8_t pad00[8];
    DestructibleObjectData* pData;

    static BGSDestructibleObjectForm* GetDestructionForm(TESForm* apForm);
    static bool CalculateDangerousExplosionResults(TESObjectREFR& arRef, float afDPS, float afTime,
                                                   BSScrapArray<BSTTuple<BGSExplosion*, float> >& arExplosionArray);
};

float FloatCeil(float afValue);

// src: PC_PDB_2019 0x14013cea0
bool BGSDestructibleObjectForm::CalculateDangerousExplosionResults(
    TESObjectREFR& arRef, float afDPS, float afTime,
    BSScrapArray<BSTTuple<BGSExplosion*, float> >& arExplosionArray)
{
    BGSDestructibleObjectForm* pDestruct = GetDestructionForm(reinterpret_cast<TESForm*>(arRef.data.pObjectReference));
    if ((static_cast<uint8_t>(arRef.iFormFlags >> 24) & 1) != 0 && (static_cast<uint8_t>(arRef.iFormFlags >> 23) & 1) == 0 && pDestruct)
    {
        DestructibleObjectData* pData = pDestruct->pData;
        if (pData && (static_cast<uint8_t>(pData->cFlags & 0x80)) > 0)
        {
            float fHealth = arRef.spExtraList.pPtr->GetObjectHealth();
            uint8_t ucHealthPercent;
            if (fHealth == -1.0f)
            {
                ucHealthPercent = 100;
            }
            else
            {
                ucHealthPercent = static_cast<uint8_t>(FloatCeil((fHealth * 100.0f) / static_cast<float>(pData->uiHealth)));
            }

            if (ucHealthPercent != 0)
            {
                float fTotalTime = 0.0f;
                DestructibleObjectStage* pPrevStage = nullptr;
                for (uint32_t i = 0; i < pData->cNumStages && fTotalTime < afTime; ++i)
                {
                    DestructibleObjectStage* pStage = pData->pStages[i];
                    uint8_t ucStagePct = pStage->cHealthPercentage;
                    if (ucStagePct < ucHealthPercent)
                    {
                        uint32_t uiPctDiff = pPrevStage ? (pPrevStage->cHealthPercentage - ucStagePct) : (ucHealthPercent - ucStagePct);
                        float fDamage = static_cast<float>(pData->uiHealth * uiPctDiff) * 0.01f;
                        uint32_t uiSelfDPS = pPrevStage ? pPrevStage->uiSelfDamagePerSecond : 0;
                        fTotalTime += fDamage / (static_cast<float>(uiSelfDPS) + afDPS);

                        BGSExplosion* pExplosion = pStage->pExplosion;
                        if (pExplosion && pExplosion->fDamage > 0.0f && fTotalTime < afTime)
                        {
                            arExplosionArray.Add(pExplosion, fTotalTime);
                        }
                    }
                    pPrevStage = pStage;
                }
            }
        }
    }

    return arExplosionArray.size != 0;
}
