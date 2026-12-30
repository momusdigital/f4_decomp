// Functions of shared/tesforms/objects/TESObjectWEAP in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "shared/BSFixedString_dtor_.h"
#include "SEX.h"

// @f4 0x140352780  shared/tesforms/objects/TESObjectWEAP.cpp:268
class TESRace;

void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);
uint32_t BSFixedString_QLength(const BSFixedString* apString);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray(uint32_t auiCount)
    {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        InitialReserve(functor, auiCount, sizeof(T));
    }
    __forceinline ~BSScrapArray()
    {
        T* pItems = (T*)data;
        if (pItems) {
             uint32_t uiCount = size; T* p = pItems; for (uint32_t i = 0; i < uiCount; ++i, ++p) p->~T();
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return ((T*)data)[auiIndex]; }
};


namespace AnimationSystemUtils
{
    struct UtilsClipData
    {
        ~UtilsClipData();

        uint8_t pad00[0x20];
    };

    float GetAnimationEndTime(const BSScrapArray<UtilsClipData>& arClips);
    bool GetEventTimeFromClipData(const BSScrapArray<UtilsClipData>& arClips, const BSFixedString& arEvent, float& afTime, bool abWarn);
}

namespace InteractionUtils
{
    struct InteractionData
    {
        BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
        void* pUnk20;
        BSFixedString_dtor_ EventName;
        void* pUnk30;
    };
}

struct EVENT_COLLECT_FILTER
{
    EVENT_COLLECT_FILTER();

    uint8_t pad00[0x8];
};



class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint8_t pad10[0x8];
};


namespace BGSAnimationSubGraphDataSingleton
{
    enum Role { ROLE_0, ROLE_1 };
}
class BGSAnimationSubGraphDataSingleton_Holder;

namespace InteractionUtils
{
    bool CollectInteractionData(const TESRace& arRace, SEX aeSex, bool abFlag, BGSAnimationSubGraphDataSingleton::Role aeRole,
                                unsigned int auiAction, const TESObjectREFR* apActor, const IKeywordFormBase* apKeywords,
                                const EVENT_COLLECT_FILTER* apFilter, BSScrapArray<InteractionData>& arData);
}

class TESObjectWEAP
{
public:
    uint8_t pad000[0x150];
    BGSKeywordForm Keywords;
    uint8_t pad168[0x2cf - 0x168];
    char cType;

    bool IsMelee() const
    {
        int itype = cType;
        return itype >= -1 && itype <= 6;
    }
};

class TESRace
{
public:
    float CalculateMeleeAttackTime(const TESObjectWEAP* apWeapon) const;
};

class TESNPC
{
public:
    SEX GetSex();

    uint8_t pad000[0x1b8];
    TESRace* pRace;
};

enum DEFAULT_OBJECT { DEFAULT_OBJECT_0 };

extern const float real_bf800000;

namespace WeaponUtils
{
    float CalculateWeaponAnimationTime(TESNPC& arNPC, TESObjectREFR* apActor, const TESObjectWEAP& arWeapon, BGSKeywordForm* apWeaponKeywords,
                                       DEFAULT_OBJECT aeAction, const char* apQueryReasonForWarning, const BSFixedString& arEventName);
}

// src: PC_PDB_2019 0x140352780
float WeaponUtils::CalculateWeaponAnimationTime(TESNPC& arNPC, TESObjectREFR* apActor, const TESObjectWEAP& arWeapon, BGSKeywordForm* apWeaponKeywords,
                                                DEFAULT_OBJECT aeAction, const char* apQueryReasonForWarning, const BSFixedString& arEventName)
{
    float factionAnimTime = real_bf800000;
    TESRace* prace = arNPC.pRace;
    if (prace) {
        if (!arWeapon.IsMelee()) {
            EVENT_COLLECT_FILTER filter;
            BSScrapArray<InteractionUtils::InteractionData> exitData(9);
            if (!InteractionUtils::CollectInteractionData(*prace, arNPC.GetSex(), false, BGSAnimationSubGraphDataSingleton::ROLE_1, aeAction, apActor,
                                                          apWeaponKeywords ? apWeaponKeywords : &arWeapon.Keywords, &filter, exitData)
                && aeAction == 0x76) {
                InteractionUtils::CollectInteractionData(*prace, arNPC.GetSex(), false, BGSAnimationSubGraphDataSingleton::ROLE_0, 0x76, apActor,
                                                         apWeaponKeywords ? apWeaponKeywords : &arWeapon.Keywords, &filter, exitData);
            }
            if (exitData.QSize()) {
                if (BSFixedString_QLength(&arEventName) == 0)
                    factionAnimTime = AnimationSystemUtils::GetAnimationEndTime(exitData[exitData.QSize() - 1].ClipData);
                else
                    AnimationSystemUtils::GetEventTimeFromClipData(exitData[exitData.QSize() - 1].ClipData, arEventName, factionAnimTime, false);
            }
        } else if (aeAction == 0x25) {
            return prace->CalculateMeleeAttackTime(&arWeapon);
        }
    }
    return factionAnimTime;
}
