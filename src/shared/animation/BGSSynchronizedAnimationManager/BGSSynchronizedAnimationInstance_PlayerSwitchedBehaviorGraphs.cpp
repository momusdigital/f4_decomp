#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "Actor.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "BSTArray.h"
#include "BSReadWriteLock.h"

namespace BSStringPool
{
class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

class BGSAction;
class TESIdleForm;
class NiAVObject;
class BSTransformDeltaEvent;


class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        PRIORITY_0 = 0,
        PRIORITY_1 = 1,
        PRIORITY_2 = 2
    };

    struct Data
    {
        Data(float afValue) : fValue(afValue) {}

        union
        {
            float fValue;
            uint32_t uiValue;
        };
    };

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData);

public:
    virtual ~ActionInput();

    TESObjectREFR* pRef;
    TESObjectREFR* pTargetRef;
    BGSAction* pAction;
    ACTIONPRIORITY ePriority;
    Data kData;
};

class ActionOutput
{
public:
    ActionOutput()
        : sEvent()
        , sTarget()
        , uiResult(0)
        , pIdle(0)
        , pObject(0)
        , uiState(0)
    {
    }

    BSFixedString sEvent;
    BSFixedString sTarget;
    uint32_t uiResult;
    TESIdleForm* pIdle;
    NiAVObject* pObject;
    uint32_t uiState;
};

class BGSActionData
    : public ActionInput
    , public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData)
        : ActionInput(aePriority, apRef, apAction, apTargetRef, aData)
        , ActionOutput()
        , uiFlags(0)
    {
    }

    virtual ~BGSActionData()
    {
    }

    virtual bool DoIt()
    {
        return false;
    }

    uint32_t uiFlags;
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData)
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aData)
    {
    }

    virtual bool DoIt();
};

struct CharacterData
{
    uint8_t kTransformAndGraphData[0x100];
    BSFixedString sEventName;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCharacter;
    uint8_t kSyncStateData[0x36];
    bool bNeedsGraphReset;
    uint8_t kTailData[0xd];
};

template <class T>
class SynchronizedCharacterArray
    : public BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator
    , public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apCurrent) : pCurrent(apCurrent) {}
        T& operator*() const { return *pCurrent; }
        iterator& operator++() { ++pCurrent; return *this; }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }

    private:
        T* pCurrent;
    };

    T* QBuffer() { return reinterpret_cast<T*>(pBuffer); }
    iterator begin() { return iterator(size == 0 ? 0 : QBuffer()); }
    iterator end() { return iterator(size == 0 ? 0 : QBuffer() + size); }
};

class ActorAnimGraphAccess : public Actor
{
public:
    bool NotifyAnimationGraph(const BSFixedString& arEventName)
    {
        return NotifyAnimationGraphImpl(arEventName);
    }
};

struct NiTransform
{
    uint8_t kMatrixAndTranslation[0x40];
};

class BGSSynchronizedAnimationInstance
    : public BSTEventSink<BSTransformDeltaEvent>
    , public BSIntrusiveRefCounted
{
public:
    bool PlayerSwitchedBehaviorGraphs(Actor& arPlayer);

    SynchronizedCharacterArray<CharacterData> CurSceneCharactersA;
    uint8_t AllSceneCharactersA[0x18];
    BSReadWriteLock CharacterALock;
    CharacterData* pLeadCharacter;
    NiTransform LeadOffsetMS;
    float fSceneLocalTimeOffset;
    float fTotalSyncTime;
    uint32_t uiFramesSinceProcessed;
    uint32_t uiNumCharactersInScene;
    uint32_t uiCurrentNumCharactersInScene;
    uint32_t uiCharacterUpdated;
    uint64_t uiStartTime;
    uint32_t uiProcessEventsLockCount;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
RefHandle* TESObjectREFR_GetHandle(TESObjectREFR* apRef, RefHandle* apOut);
BGSAction* AnimationSystemUtils_GetDefaultObjectForActionInstantInitializeToBaseState();

static inline bool MatchesActorHandle(TESObjectREFR& arRef, const RefHandle& arOther)
{
    RefHandle hTemp;
    return TESObjectREFR_GetHandle(&arRef, &hTemp)->iBits == arOther.iBits;
}

// src: PC_PDB_2019 0x14080fcf0
bool BGSSynchronizedAnimationInstance::PlayerSwitchedBehaviorGraphs(Actor& arPlayer)
{
    bool bSwitched = false;
    for (CharacterData& rChar : CurSceneCharactersA)
    {
        if (MatchesActorHandle(arPlayer, rChar.hCharacter) && rChar.bNeedsGraphReset)
        {
            ActionInput::Data inputData(0.0f);
            TESActionData actionData(ActionInput::PRIORITY_2, &arPlayer, AnimationSystemUtils_GetDefaultObjectForActionInstantInitializeToBaseState(), 0, inputData);
            actionData.DoIt();
            bSwitched = true;
            static_cast<ActorAnimGraphAccess&>(arPlayer).NotifyAnimationGraph(rChar.sEventName);
            fTotalSyncTime = -0.2f;
            break;
        }
    }
    return bSwitched;
}
