// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "types/NiRTTI.h"
#include "types/HighProcessData.h"

// @f4 0x140dc0050  game/ai/Actor.cpp:26199
namespace ns_Actor_PrecacheData {
// Actor::PrecacheData (0x140dc0050): touches the actor's cached data (equipped items, actor values, aim graph
// variables, fight reactions, armor rating) so it is ready, and caches the face skinned node.

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && !arFunctor(*it))
                break;
        }
    }
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};


class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class NiObject
{
public:
    static NiObject* DynamicCast(const NiRTTI* apRTTI, const NiObject* apObject);
};
class NiAVObject : public NiObject
{
};
class BSFaceGenNiNode : public NiAVObject
{
};
extern NiRTTI BSFaceGenNiNode_ms_RTTI;   // BSFaceGenNiNode::ms_RTTI

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryNoPrefix, bool abCheckGeometry);
};
extern BSFixedString FixedStrings_strRaceHeadSkinned;   // the face skin node name

// src: PC_PDB_2019 (ActorValueInfo)
class ActorValueInfo
{
public:
    bool GetIsHidden() const { return ((uiFlags >> 1) & 1) != 0; }

    char unk000[0x16c];
    unsigned int uiFlags;   // 16c
    unsigned int eType;     // 170
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

// src: PC_PDB_2019 (TESDataHandler, reduced)
class TESDataHandler
{
public:
    char unk000[0x998];
    BSTArray<ActorValueInfo*> ActorValueInfoA;   // 998
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler::pinstanceS

namespace ActorValue
{
    enum AVType
    {
        kDerived = 5,
        kAll = 10
    };

    // The filter of ForEachActorValue: the values of a type that are not hidden.
    template <class F>
    struct FilteredVisitor
    {
        FilteredVisitor(F& arFunctor, AVType aeType) : rFunctor(arFunctor), eType(aeType) {}
        __forceinline BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
        {
            if ((eType == kAll || apInfo->eType == (unsigned int)eType) && !apInfo->GetIsHidden())
                return rFunctor(apInfo);
            return BSContainer::kContinue;
        }
        F& rFunctor;
        AVType eType;
    };

    template <class F>
    __forceinline void ForEachActorValue(F& arFunctor, AVType aeType)
    {
        FilteredVisitor<F> kVisitor(arFunctor, aeType);
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->ActorValueInfoA.ForEach(kVisitor);
    }
}

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl();
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void DoFailedToLoadGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager();
    virtual void ShouldUpdateAnimation();
    virtual void GetGraphVariableCacheSize();
    virtual bool GetGraphVariableCacheFloat(int aiIndex, float& arValue) const;   // 80
    virtual bool GetGraphVariableCacheBool(int aiIndex, bool& arValue) const;     // 88
};

enum FIGHT_REACTION
{
    FIGHT_REACTION_NEUTRAL = 0
};

class ActorKnowledge
{
public:

    char cPad00[0x18];
    unsigned int eFightReaction;   // 18

protected:
    friend class Actor;
    FIGHT_REACTION CalculateFightReaction();
};

class AIProcess
{
public:
    struct EquippedItemLambda;
    BSContainer::ForEachResult AIProcess_ForEachEquippedItem_lambda_0024e561(unsigned char aucSlots, const EquippedItemLambda& arFunctor) const;   // ForEachEquippedItem<lambda>
    BSReadWriteLock* AIProcess_QKnowledgeLock();                                               // the knowledge array lock
    BSTArray<BSTTuple<void*, ActorKnowledge*> >* AIProcess_QKnowledgeArray();                   // QKnowledgeArray
    void SetFaceSkinnedNode(BSFaceGenNiNode* apNode);
    BSFaceGenNiNode* GetFaceSkinnedNode();
    int QProcessLevel() const { return cProcessLevel; }

    char cPad00[0x10];
    HighProcessData* pHigh;                // 10
    char cPad18[0xdf - 0x18];
    unsigned char cProcessLevel;    // df
};

class TESRace
{
public:
    bool QFlag1() const { return ((uiFlags >> 1) & 1) != 0; }

    char cPad000[0x1a0];
    unsigned int uiFlags;   // 1a0
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual NiAVObject* Get3D() const;
};

class Actor : public TESObjectREFR
{
public:
    void PrecalculateCachedValues();
    float GetAimHeading() const;
    float GetAimLooking() const;
    float GetArmorRating() const;
    int GetProcessLevel() const { return currentProcess ? currentProcess->cProcessLevel : -1; }

protected:
    virtual void PrecacheData();

public:
    char cPad08[0x48 - 0x08];
    IAnimationGraphManagerHolder kGraphHolder;  // 48
    char cPad50[0x58 - 0x50];
    ActorValueOwner kActorValueOwner;           // 58
    char cPad60[0x300 - 0x60];
    AIProcess* currentProcess;                  // 300
    char cPad308[0x418 - 0x308];
    TESRace* pRace;                             // 418
};

struct AIProcess::EquippedItemLambda
{
    Actor*& rpActor;
};

extern const float DEG_TO_RAD_Actor;   // DEG_TO_RAD

// Gets every actor value of the actor.
struct GetActorValueLambda140dc0050
{
    Actor* pActor;
    __forceinline BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        pActor->kActorValueOwner.GetActorValue(*apInfo);
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140dc0050
void Actor::PrecacheData()
{
    if (!currentProcess)
        return;

    PrecalculateCachedValues();
    {
        Actor* pActor = this;
        AIProcess::EquippedItemLambda kEquipped = { pActor };
        currentProcess->AIProcess_ForEachEquippedItem_lambda_0024e561(0x2b, kEquipped);
    }

    if (GetProcessLevel() == 0)
    {
        float ftoleranceCCW;
        float ftoleranceCW;
        GetActorValueLambda140dc0050 kGetValue = { this };
        ActorValue::ForEachActorValue(kGetValue, ActorValue::kAll);

        {
            bool bValue = false;
            kGraphHolder.GetGraphVariableCacheBool(0xc, bValue);
        }
        GetAimHeading();
        GetAimLooking();

        {
            ftoleranceCCW = 0.0f;
            ftoleranceCW = 0.0f;
            bool bAiming = false;
            bool bLooking = true;
            kGraphHolder.GetGraphVariableCacheBool(0x1f, bAiming);
            kGraphHolder.GetGraphVariableCacheBool(0x20, bLooking);
            if (bAiming && bLooking && kGraphHolder.GetGraphVariableCacheFloat(0x1d, ftoleranceCCW) && kGraphHolder.GetGraphVariableCacheFloat(0x1e, ftoleranceCW))
            {
                ftoleranceCCW *= DEG_TO_RAD_Actor;
                ftoleranceCW *= DEG_TO_RAD_Actor;
            }
            else
            {
                ftoleranceCW = 0.0f;
                ftoleranceCCW = 0.0f;
            }
        }

        AIProcess* pProcess = currentProcess;
        if (pProcess->pHigh)
        {
            BSAutoReadLock kLock(pProcess->AIProcess_QKnowledgeLock());
            const BSTArray<BSTTuple<void*, ActorKnowledge*> >& kKnowledge = *pProcess->AIProcess_QKnowledgeArray();
            for (BSTArray<BSTTuple<void*, ActorKnowledge*> >::const_iterator it = kKnowledge.begin(), itEnd = kKnowledge.end(); it != itEnd; ++it)
            {
                ActorKnowledge* pKnowledge = it->second;
                if (pKnowledge->eFightReaction == 4)
                    pKnowledge->CalculateFightReaction();
            }
        }
    }

    GetArmorRating();
    NiAVObject* p3D = TESObjectREFR::Get3D();
    if (pRace->QFlag1() && p3D && currentProcess && currentProcess->cProcessLevel <= 1)
    {
        const bool bTrue = true;
        NiAVObject* pFaceNode = BSUtilities::GetObjectByName(p3D, FixedStrings_strRaceHeadSkinned, bTrue, bTrue);
        currentProcess->SetFaceSkinnedNode(static_cast<BSFaceGenNiNode*>(NiObject::DynamicCast(&BSFaceGenNiNode_ms_RTTI, pFaceNode)));
        currentProcess->GetFaceSkinnedNode();
    }
}
}   // namespace ns_Actor_PrecacheData
