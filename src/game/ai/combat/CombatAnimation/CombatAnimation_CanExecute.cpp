#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTSingletonImplicit.h"

class TESForm;
class TESObjectREFR;
class BGSAction;
class Actor;

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* pData;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_2 = 2
    };

    struct Data
    {
        float fValue;
        Data(float afValue = 0.0f) : fValue(afValue) {}
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData);

public:
    NiPointer<TESObjectREFR> spSource;
    NiPointer<TESObjectREFR> spTarget;
    BGSAction* pAction;
    ACTIONPRIORITY ePriority;
    Data kData;
};

// The two names of a BGSActionData; a base (not members) because the game builds them before the vtable store.
struct BGSActionDataNames
{
    BSFixedString strActionName;
    BSFixedString strAnimEvent;
};

class TESIdleForm;
class BGSActionData : public ActionInput, public BGSActionDataNames
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData)
        : ActionInput(aePriority, apSource, apAction, apTarget, aData)
    {
        uiUnk38 = 0;
        pUnk40 = 0;
        pUnk48 = 0;
        uiUnk50 = 0;
        uiUnk58 = 0;
    }
    virtual ~BGSActionData() {}

    uint32_t uiUnk38;
    TESIdleForm* pUnk40;
    TESIdleForm* pUnk48;
    uint32_t uiUnk50;
    uint32_t uiUnk54;
    uint32_t uiUnk58;
    uint32_t uiUnk5c;
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData)
        : BGSActionData(aePriority, apSource, apAction, apTarget, aData)
    {
    }
    virtual ~TESActionData() {}
};

namespace AnimationSystemUtils
{
    class UtilsClipData
    {
    public:
        ~UtilsClipData();

        uint8_t pad00[0x20];
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        T* pData = (T*)this->data;
        if (pData)
        {
            uint32_t uiCount = size;
            if (uiCount)
            {
                uint64_t n = uiCount;
                do
                {
                    pData->~T();
                    ++pData;
                } while (--n);
            }
            Allocator::Deallocate();
            size = 0;
        }
    }
};

// BSScrapArrayAllocator with the game's inline default constructor (the shared header declares none).
class BSScrapArrayAllocatorInit : public BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocatorInit()
    {
        heap = 0;
        data = 0;
        capacity = 0;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocatorInit>
{
};

class BGSDefaultObjectManager
{
public:
    uint8_t pad00[0x20];
    TESForm* pObjects[1];
};


class TESIdleManager
{
public:
    bool HasAction(const TESObjectREFR* apRef, const BGSAction* apAction);
};

extern TESIdleManager* BSTSingletonSDMBase_pinstanceS_TESIdleManager;
extern const int pCombatAnimationActionArray[];   // default-object index of each CombatAnimation::ANIM

class TESObjectREFR
{
};

class Actor : public TESObjectREFR
{
};

class CombatAnimation
{
public:
    enum ANIM
    {
    };

    enum STATE
    {
        STATE_0 = 0
    };

    CombatAnimation(Actor* apActor, ANIM aeAnim, ActionInput::Data aData);

    bool CanExecute() const;
    static bool CanExecute(Actor* apActor, ANIM aeAnim);

    TESActionData ActionData;
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
    STATE eState;
};

CombatAnimation::CombatAnimation(Actor* apActor, ANIM aeAnim, ActionInput::Data aData)
    : ActionData(ActionInput::ACTIONPRIORITY_2, apActor, 0, 0, aData), eState(STATE_0)
{
    int iDefaultObject = pCombatAnimationActionArray[aeAnim];
    ActionData.pAction = (BGSAction*)BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pObjects[iDefaultObject];
}

bool CombatAnimation::CanExecute() const
{
    return BSTSingletonSDMBase_pinstanceS_TESIdleManager->HasAction(ActionData.spSource.m_pObject, ActionData.pAction);
}

// src: PC_PDB_2019 0x140ffa350
bool CombatAnimation::CanExecute(Actor* apActor, ANIM aeAnim)
{
    CombatAnimation anim(apActor, aeAnim, ActionInput::Data());
    return anim.CanExecute();
}
