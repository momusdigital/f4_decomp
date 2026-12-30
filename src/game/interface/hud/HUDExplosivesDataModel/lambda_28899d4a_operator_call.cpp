#include "f4_common.h"
#include "BaseFormComponent.h"
#include "OBJ_REFR.h"
#include <xmmintrin.h>
#include "Setting.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "types/BGSKeyword.h"

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

enum ExplosiveIndicatorType
{
    GRENADE = 0,
    DESTRUCTIBLEOBJECT = 1,
    MINE = 2
};



class TBO_InstanceData;
class BGSExplosion;


class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase() {}
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);

    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
};

class TESBoundObject : public TESForm
{
};

class TESObjectREFR;

class ExtraDataList
{
public:
    float GetObjectHealth();
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    static BGSDestructibleObjectForm* GetDestructionForm(TESForm* apForm);
    unsigned int GetMaxHealth(TESObjectREFR* apRef);
    float CalculateDangerousExplosionTerminalTime(unsigned char acCurrentHealthPercentage, float afRequiredRadius,
        float afRequiredDamage, BGSExplosion** apOutExplosion, bool* apOutIsObjectBeingDestroyed);
};

template <class T, class TAllocator>
class BSTArray
{
public:
    template <class TP0, class TP1, class TP2>
    unsigned int Add(TP0 aP0, TP1 aP1, TP2 aP2);

    void* pBuffer;
    unsigned int iAllocSize;
    unsigned int unknown010;
    unsigned int size;
};

struct HUDExplosiveIndicatorData
{
    ExplosiveIndicatorType IndicatorType;
    float DistanceSquared;
    float AngleToPlayer;
};

class HUDExplosiveIndicatorDataArray
{
public:
    BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator> ActiveExplosivesA;
};

class TESObjectREFR
{
public:
    unsigned char unknown000[0xc0];
    OBJ_REFR data;
    unsigned char unknown0f0[0x100 - 0xf0];
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned char unknown108[0x110 - 0x108];
};

extern BGSKeyword* ExplodableCar_DO_pForm;

extern SettingT<GameSettingCollection> fExplosiveIndicatorMinTime;

extern "C" float atan2f(float, float);
extern "C" float sqrtf(float);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 0x140a310c0
struct lambda_28899d4a1dd87cda080105e5209b22bb
{
    BSContainer::ForEachResult operator()(TESObjectREFR& arObject) const;

    const NiPoint3A& playerLocation;
    float& evalRangeSquared;
    const float& explosiveIndicatorRadiusBuffer;
    const float& explosiveIndicatorMinDamage;
    float& playerTheta;
    HUDExplosiveIndicatorDataArray& data;
};

BSContainer::ForEachResult lambda_28899d4a1dd87cda080105e5209b22bb::operator()(TESObjectREFR& arObject) const
{
    if (arObject.data.pObjectReference != 0)
    {
        BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordForm(arObject.data.pObjectReference);
        if (pKeywordForm != 0 && pKeywordForm->HasKeyword(ExplodableCar_DO_pForm, 0))
        {
            __declspec(align(16)) NiPoint3A delta;
            __m128 vDelta = _mm_sub_ps(
                _mm_load_ps(&arObject.data.Location.x), _mm_load_ps(&playerLocation.x));
            _mm_store_ps(&delta.x, vDelta);

            __m128 vSquare = _mm_mul_ps(vDelta, vDelta);
            __m128 vShuffle = _mm_shuffle_ps(vSquare, vSquare, 0x99);
            vSquare = _mm_add_ss(vSquare, vShuffle);
            vShuffle = _mm_shuffle_ps(vShuffle, vShuffle, 0x55);
            vSquare = _mm_add_ss(vSquare, vShuffle);
            float distanceSquared = _mm_cvtss_f32(vSquare);
            if (distanceSquared < evalRangeSquared)
            {
                BGSDestructibleObjectForm* pDestructionForm = BGSDestructibleObjectForm::GetDestructionForm(arObject.data.pObjectReference);
                float currentHealth = arObject.spExtraList.pPtr->GetObjectHealth();
                float maxHealth = (float)pDestructionForm->GetMaxHealth(&arObject);
                bool objectIsBeingDestroyed = false;
                float healthPercentage = currentHealth / maxHealth * 100.0f;

                float requiredRadius = sqrtf(distanceSquared) - explosiveIndicatorRadiusBuffer;
                if (requiredRadius < 0.0f) requiredRadius = 0.0f;

                float terminalTime = pDestructionForm->CalculateDangerousExplosionTerminalTime(
                    (int)healthPercentage, requiredRadius, explosiveIndicatorMinDamage, 0,
                    &objectIsBeingDestroyed);

                if (objectIsBeingDestroyed && terminalTime >= 0.0f && terminalTime < fExplosiveIndicatorMinTime.uValue.f)
                {
                    data.ActiveExplosivesA.Add(DESTRUCTIBLEOBJECT, distanceSquared,
                        distanceSquared != 0.0f ? -atan2f(delta.y, delta.x) - playerTheta : 0.0f);
                }
            }
        }
    }

    return BSContainer::Continue;
}
