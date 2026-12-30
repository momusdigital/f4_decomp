#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BSTArray.h"
#include <intrin.h>

#include "MemoryManager.h"
#include "shared/BGSPackageDataList.h"
#include "shared/BGSSceneAction.h"
#include "types/BGSStoryEvent.h"

// src: PDB 1.10.155 (the game's global new over the memory manager)
inline void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
template<class T, class Owner>
struct NiTFlags { T Flags; };
class TESObjectREFR;
class TESQuest : public TESForm {};
class Actor;
namespace BGSMod { namespace Template { class Item; } }
struct TESConditionItem;
class TESCondition
{
    TESConditionItem* pHead; // name inferred
public:
    bool IsTrue(struct ConditionCheckParams& arParams) const;
};
class BGSScenePhase;
class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    NiTFlags<unsigned int, BGSScene> m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
};
struct ConditionCheckParams
{
    ConditionCheckParams(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, const TESForm* apForm);
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    BGSMod::Template::Item* pObjectTemplateItem;
    const TESForm* pExtraForms[5]; // fixed array of extra forms, as in the pdb layout
    unsigned int uiExtraFormCount;
    bool bOutDispFailure;
};
extern TESObjectREFR* pPlayer_2; // the player
class BGSScenePhase
{
    TESCondition StartConditions;
    TESCondition CompletionConditions;
    unsigned short iPhaseFlags;
    bool bActive;
    bool bScriptEndRun;
    bool bRunEnd;
public:
    bool StartPhase(BGSScene* apParent, unsigned int auiPhaseIndex);
};

struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    long uiRefCount;
};

namespace REFREventCallbacks
{
    class IEventCallback : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IEventCallback();
    };
}

namespace
{
    class ScenePhaseResultsCallBack : public REFREventCallbacks::IEventCallback
    {
        unsigned uiSceneID;    // field names inferred
        unsigned uiPhaseIndex;
    public:
        ScenePhaseResultsCallBack(unsigned scene, unsigned phase) : uiSceneID(scene), uiPhaseIndex(phase) {}
    };
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
    T* pPtr;
public:
    BSTSmartPointer(T* p) : pPtr(p) { if (pPtr) _InterlockedIncrement(&pPtr->uiRefCount); }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
};

struct SCENE_QUESTSTAGEDATA
{
    SCENE_QUESTSTAGEDATA();
    unsigned short usStartStage, usEndStage; // names inferred
};

// Hash map entry; field names inferred.
struct BSTScatterTableDefaultKVStorage {};
template<class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};
typedef BSTScatterTableEntry<const BGSScenePhase*, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage> PhaseEntry;

// Fields of a static phase-to-stages hash map: entries, capacity, end sentinel.
extern PhaseEntry* AllQuestStageDataMap_pTable;
extern unsigned AllQuestStageDataMap_uiSize;
extern PhaseEntry* AllQuestStageDataMap_pTerminator;

namespace BSCRC32 { void GenerateCRC(unsigned&, uint64_t, unsigned); }
struct TESScenePhaseEvent { enum ScenePhaseEventType { kBegin = 0, kEnd = 1 }; };
namespace TESObjectREFR_Events
{
    void SendScenePhase(unsigned, unsigned, TESScenePhaseEvent::ScenePhaseEventType, unsigned short,
                        const BSTSmartPointer<REFREventCallbacks::IEventCallback>&);
}

// Lookup helper name inferred.
static inline PhaseEntry* FindPhase(const BGSScenePhase* phase, unsigned hash)
{
    PhaseEntry* found = 0;
    if (AllQuestStageDataMap_pTable)
    {
        PhaseEntry* entry = AllQuestStageDataMap_pTable + (hash & (AllQuestStageDataMap_uiSize - 1));
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == phase)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != AllQuestStageDataMap_pTerminator);
        }
    }
    return found;
}

// src: PC_PDB_2019 0x14059f440
bool BGSScenePhase::StartPhase(BGSScene* apParent, unsigned auiPhaseIndex)
{
    bool bStarted = false;
    if (!bActive)
    {
        ConditionCheckParams conditionParams(pPlayer_2, 0, apParent ? apParent->pParentQuest : 0);
        if (StartConditions.IsTrue(conditionParams) && !bScriptEndRun)
        {
            bRunEnd = false;
            SCENE_QUESTSTAGEDATA stages;
            unsigned hash;
            BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(this), 0);
            if (PhaseEntry* entry = FindPhase(this, hash))
                stages = entry->value;
            BSTSmartPointer<REFREventCallbacks::IEventCallback> spcallback(
                new ScenePhaseResultsCallBack(apParent->iFormID, auiPhaseIndex));
            TESObjectREFR_Events::SendScenePhase(apParent->iFormID, auiPhaseIndex, TESScenePhaseEvent::kBegin,
                                                stages.usStartStage, spcallback);
            bScriptEndRun = true;
        }
        else if (bRunEnd)
        {
            bScriptEndRun = false;
            bRunEnd = false;
            bActive = true;
            bStarted = true;
        }
    }
    return bStarted;
}
