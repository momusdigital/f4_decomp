#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "SEX.h"
#include "types/BGSDialogueBranch.h"

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

template <class T, class AllocatorT = BSTArrayHeapAllocator>
class BSTArray : public AllocatorT, public BSTArrayBase
{
public:
    BSTArray() {}

    explicit BSTArray(uint32_t auiInitialSize)
    {
        BSTArrayAllocatorFunctor<AllocatorT> functor(this);
        InitialReserve(functor, auiInitialSize, sizeof(T));
    }

    void Destroy(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
            pItem->~T();
    }

    ~BSTArray()
    {
        if (this->data)
        {
            Destroy(0, this->size);
            this->Deallocate();
            this->size = 0;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    explicit BSScrapArray(uint32_t auiInitialSize)
        : BSTArray<T, BSScrapArrayAllocator>(auiInitialSize)
    {
    }
};

enum COMMAND_REFUSAL_TYPE
{
    kRefusal_None = 0,
    kRefusal_Impossible = 2
};

enum DIALOGUE_TYPE
{
    kDialogue_Misc = 4
};

enum DIALOGUE_SUBTYPE
{
    kSubtype_Refuse = 0x14,
    kSubtype_RefuseOwned = 0x16
};


class BGSAnimationSubGraphDataSingleton
{
public:
    enum Role
    {
        kRole_Furniture = 2
    };
};

class TESRace;
class Actor;

struct EVENT_COLLECT_FILTER
{
    EVENT_COLLECT_FILTER();

    uint64_t uiFilter;
};

namespace AnimationSystemUtils
{
    class UtilsClipData
    {
    public:
        ~UtilsClipData();

        uint8_t aClipData[0x20];
    };
}

namespace InteractionUtils
{
    struct InteractionData
    {
        BSScrapArray<AnimationSystemUtils::UtilsClipData> kClips; // +0x00..+0x1f
        uint64_t uiReserved20;                                    // +0x20..+0x27
        BSFixedString kEventName;                                 // +0x28..+0x2f
        uint64_t uiReserved30;                                    // +0x30..+0x37
    };

    bool CollectInteractionData(
        const TESRace& arRace,
        SEX aeSex,
        bool abThirdPerson,
        BGSAnimationSubGraphDataSingleton::Role aeRole,
        uint32_t auiBehaviorType,
        const TESObjectREFR* apActor,
        const TESObjectREFR& arTarget,
        const EVENT_COLLECT_FILTER* apFilter,
        BSScrapArray<InteractionData>& arOutData);
}

class AIProcess
{
public:
    bool ProcessGreet(
        Actor* apActor,
        DIALOGUE_TYPE aeType,
        DIALOGUE_SUBTYPE aeSubType,
        TESObjectREFR* apTarget,
        BGSDialogueBranch* apBranch,
        bool abForceSubtitles,
        bool abForceVoice,
        bool abArg8,
        bool abArg9);

    void SetPCapLineFired(bool abFired);
};

class TESObjectREFR : public TESForm
{
public:
    // TESForm occupies slots 0..73 (+0x000..+0x248); GetRace() is at slot 145 (+0x488)
    virtual void RefVFunc74();
    virtual void RefVFunc75();
    virtual void RefVFunc76();
    virtual void RefVFunc77();
    virtual void RefVFunc78();
    virtual void RefVFunc79();
    virtual void RefVFunc80();
    virtual void RefVFunc81();
    virtual void RefVFunc82();
    virtual void RefVFunc83();
    virtual void RefVFunc84();
    virtual void RefVFunc85();
    virtual void RefVFunc86();
    virtual void RefVFunc87();
    virtual void RefVFunc88();
    virtual void RefVFunc89();
    virtual void RefVFunc90();
    virtual void RefVFunc91();
    virtual void RefVFunc92();
    virtual void RefVFunc93();
    virtual void RefVFunc94();
    virtual void RefVFunc95();
    virtual void RefVFunc96();
    virtual void RefVFunc97();
    virtual void RefVFunc98();
    virtual void RefVFunc99();
    virtual void RefVFunc100();
    virtual void RefVFunc101();
    virtual void RefVFunc102();
    virtual void RefVFunc103();
    virtual void RefVFunc104();
    virtual void RefVFunc105();
    virtual void RefVFunc106();
    virtual void RefVFunc107();
    virtual void RefVFunc108();
    virtual void RefVFunc109();
    virtual void RefVFunc110();
    virtual void RefVFunc111();
    virtual void RefVFunc112();
    virtual void RefVFunc113();
    virtual void RefVFunc114();
    virtual void RefVFunc115();
    virtual void RefVFunc116();
    virtual void RefVFunc117();
    virtual void RefVFunc118();
    virtual void RefVFunc119();
    virtual void RefVFunc120();
    virtual void RefVFunc121();
    virtual void RefVFunc122();
    virtual void RefVFunc123();
    virtual void RefVFunc124();
    virtual void RefVFunc125();
    virtual void RefVFunc126();
    virtual void RefVFunc127();
    virtual void RefVFunc128();
    virtual void RefVFunc129();
    virtual void RefVFunc130();
    virtual void RefVFunc131();
    virtual void RefVFunc132();
    virtual void RefVFunc133();
    virtual void RefVFunc134();
    virtual void RefVFunc135();
    virtual void RefVFunc136();
    virtual void RefVFunc137();
    virtual void RefVFunc138();
    virtual void RefVFunc139();
    virtual void RefVFunc140();
    virtual void RefVFunc141();
    virtual void RefVFunc142();
    virtual void RefVFunc143();
    virtual void RefVFunc144();
    virtual TESRace* GetRace() const; // slot 145 (+0x488)

    bool HasFreeMarker(bool abCheckReserved);
};

class Actor : public TESObjectREFR
{
public:
    SEX GetAnimationSex() const;

    uint8_t aActorData[0x2e0];  // +0x20..+0x2ff
    AIProcess* pCurrentProcess; // +0x300
};

class TESObjectACTI : public TESForm
{
public:
    static bool GetCanInteract(TESObjectREFR& arActor, TESObjectREFR& arTarget);
};

class TESFurniture : public TESObjectACTI
{
public:
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor* apActor, bool abOwned, TESObjectREFR* apTarget, float afDistance) const;

    uint8_t aFurnData[0x15c]; // +0x20..+0x17b
    uint32_t uiFurnFlags;     // +0x17c
};

extern TESObjectREFR* pPlayer_2;

// src: PC_PDB_2019 0x140315e50
COMMAND_REFUSAL_TYPE TESFurniture::CalculateDoFavor(Actor* apActor, bool abOwned, TESObjectREFR* apItemActivated, float) const
{
    COMMAND_REFUSAL_TYPE eResult = kRefusal_None;
    bool bRefused = true;

    if (abOwned && (uiFurnFlags & 0x80000000u) > 0)
    {
        apActor->pCurrentProcess->ProcessGreet(
            apActor, kDialogue_Misc, kSubtype_RefuseOwned, pPlayer_2, 0, false, false, true, false);
    }
    else if (TESObjectACTI::GetCanInteract(*apActor, *apItemActivated) && apItemActivated->HasFreeMarker(true))
    {
        TESRace* pRace = apActor->GetRace();
        if (pRace)
        {
            EVENT_COLLECT_FILTER filter;
            BSScrapArray<InteractionUtils::InteractionData> interactionTempA(9);
            if (InteractionUtils::CollectInteractionData(
                    *pRace,
                    apActor->GetAnimationSex(),
                    false,
                    BGSAnimationSubGraphDataSingleton::kRole_Furniture,
                    0x8a,
                    apActor,
                    *apItemActivated,
                    &filter,
                    interactionTempA))
            {
                bRefused = false;
            }
        }
    }

    if (bRefused)
    {
        apActor->pCurrentProcess->ProcessGreet(
            apActor, kDialogue_Misc, kSubtype_Refuse, pPlayer_2, 0, false, false, true, false);
        apActor->pCurrentProcess->SetPCapLineFired(false);
        eResult = kRefusal_Impossible;
    }

    return eResult;
}
