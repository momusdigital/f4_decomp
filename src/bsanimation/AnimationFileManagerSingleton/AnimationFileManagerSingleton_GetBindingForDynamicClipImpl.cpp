#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "hkbContext.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include <stdlib.h>
#include "shared/BSAnimationDBData.h"
#include "types/hkLoader.h"
#include "types/hkResource.h"

class hkaAnimationBinding : public hkReferencedObject
{
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject
{
  public:
    hkbAnimationBindingWithTriggers();
    class Trigger;
    hkRefPtr<hkaAnimationBinding> m_binding;
    hkArray<Trigger> m_triggers;
    hkDebugOnlyMember<hkStringPtr> m_name;
};

class hkbNodeInfo;
class hkbNode : public hkReferencedObject
{
  public:
    char bindingState[0x20];
    hkUlong m_userData;
    hkStringPtr m_name;
    unsigned short m_id;
    unsigned char m_cloneState, m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbBehaviorGraph : public hkbNode
{
  public:
    hkbNode* getNodeTemplate(const hkbNode* nodeClone) const;
};

class hkbGeneratorSyncInfo;
class hkbClipGenerator : public hkbNode
{
  public:
    char m_partitionInfo[0x28];
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad[4];
    hkStringPtr m_animationBundleName;
    hkStringPtr m_animationName;
};

class hkbCharacter : public hkReferencedObject
{
  public:
    char characterSetup[0x70];
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
    char projectAndWorld[0x50];
};


class hkRootLevelContainer;

struct EventIdMap
{
    uint64_t table[6];
};
namespace BShkbHkxDB
{
class hkxDBData : public hkLoader, public BSAnimationDBData
{
  public:
    hkRootLevelContainer* pContainer;
    hkRootLevelContainer* QContainer() const { return pContainer; }
};

class ProjectDBData : public hkxDBData
{
  public:
    uint64_t StateMachineTemplateMap[6];
    BSTArray<void*, BSTArrayHeapAllocator> HandleA;
    EventIdMap mNameToVariableID;
    EventIdMap mNameToEventID;
};
}

class BShkbAnimationGraph
{
  public:
    char graphEventSources[0x1c8];
    hkbCharacter CharacterInstance;
    char boneAndEventData[0xc0];
    BSFixedString ProjectName;
    void* ProjectHandle;
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    char graphAndOutputState[0x48];
    unsigned short usNumBones;
    bool bDirtyNonTransTargets;
    bool bIsInLoad;

    EventIdMap* GetEventMap() const { return pProjectDBData ? &pProjectDBData->mNameToEventID : 0; }
};

extern bool BShkbHkxDBUtils_IsHkxDerivativeDBData(BSAnimationDBData& arDBData);
namespace BSResource
{
struct ID
{
    unsigned uiFile, uiExt, uiDir;
};

struct EntryBase
{
    ID NameID;
    volatile unsigned Ctrl;
    void* pStream;
};

struct AnimationEntry : EntryBase
{
    AnimationEntry* pNext;
    BSAnimationDBData* Data;
    unsigned UserFlags;
};
}
struct IdleHandle
{
    BSResource::AnimationEntry* pEntry;
    bool IsReady() const
    {
        if (!pEntry)
            return false;
        unsigned state = pEntry->Ctrl & 0x70000000;
        return state == 0x30000000 || state == 0x40000000;
    }

    bool GetReadyEntry(BSResource::AnimationEntry*& entry) const
    {
        if (!IsReady() || !pEntry->Data)
            return false;
        entry = pEntry;
        return true;
    }

    __forceinline BShkbHkxDB::hkxDBData* GetData() const
    {
        BSResource::AnimationEntry* entry;
        if (GetReadyEntry(entry) && BShkbHkxDBUtils_IsHkxDerivativeDBData(*entry->Data))
            return static_cast<BShkbHkxDB::hkxDBData*>(pEntry->Data);
        return nullptr;
    }
};

struct LoadedIdleAnimData
{
    BSFixedString AnimationFilename;
    ::IdleHandle IdleHandle;
    hkRefPtr<hkbAnimationBindingWithTriggers> spBindingWithTriggers;
    uint64_t uiTemplate;
    const uint64_t uiAnimationGraph;
};

namespace BShkbAnimationGraphHelpers
{
BShkbAnimationGraph* GetGraphFromContext(const hkbContext& arContext);
}
extern unsigned GetIndexForLoadedAnimGraph(uint64_t auiAnimationGraph, const char* apFilename);
namespace BShkbUtils
{
unsigned RetrieveBindingFromContainer(hkRootLevelContainer& arContainer, hkaAnimationBinding*& arpAnimBinding,
                                      const char* apFilename);
}
// The call passes the inline 48-byte name table by reference. Only its address is used.
extern void BShkbUtils_ConvertAnimationAnnotations(const EventIdMap& arAnnotationToEventIdMapC,
                          hkbAnimationBindingWithTriggers& arBindingWithTriggers,
                          const char* apAnimationNameToWarnForC, const char* apBehaviorGraphToWarnForC);
extern void atexit_anonymous_namespace_GetHandleAndNameAtIndex_nullHandle();
extern const char str_empty[];
extern __declspec(thread) unsigned etMemContextS;
extern BSReadWriteLock LoadedIdleLock;
extern BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator> LoadedHandleAndBindingA;
extern IdleHandle nullHandle;
extern unsigned S5_AnimationFileManagerSingleton;

struct ReadGuard
{
    ReadGuard() { LoadedIdleLock.LockForRead(); }
    ~ReadGuard() { LoadedIdleLock.UnlockRead(); }
};

struct MemoryContext
{
    unsigned previous;
    MemoryContext() : previous(etMemContextS) { etMemContextS = 0x73; }
    ~MemoryContext() { etMemContextS = previous; }
};

// @f4-second-body 0x1416a7f00
void GetBindingWithTriggersAtIndex(unsigned auiIndex, hkRefPtr<hkbAnimationBindingWithTriggers>& arOutBindingWithTrigger)
{
    ReadGuard lock;
    arOutBindingWithTrigger =
        auiIndex < LoadedHandleAndBindingA.size
            ? static_cast<LoadedIdleAnimData*>(LoadedHandleAndBindingA.data)[auiIndex].spBindingWithTriggers
            : hkRefPtr<hkbAnimationBindingWithTriggers>();
}

// @f4-second-body 0x1416a7df0
bool AttachBindingAndTemplate(unsigned auiIndex,
                   const hkRefPtr<hkbAnimationBindingWithTriggers>& arspBindingWithTriggers,
                   const hkbNode& arTemplate)
{
    bool attached = false;
    ReadGuard lock;
    if (auiIndex < LoadedHandleAndBindingA.size)
    {
        static_cast<LoadedIdleAnimData*>(LoadedHandleAndBindingA.data)[auiIndex].spBindingWithTriggers =
            arspBindingWithTriggers;
        static_cast<LoadedIdleAnimData*>(LoadedHandleAndBindingA.data)[auiIndex].uiTemplate =
            reinterpret_cast<uint64_t>(&arTemplate);
        attached = true;
    }
    return attached;
}

static __forceinline const IdleHandle& GetIdleHandle(unsigned index, BSFixedString& animationFilename)
{
    if (!(S5_AnimationFileManagerSingleton & 1))
    {
        S5_AnimationFileManagerSingleton |= 1;
        nullHandle.pEntry = 0;
        atexit(atexit_anonymous_namespace_GetHandleAndNameAtIndex_nullHandle);
    }
    ReadGuard lock;
    const bool valid = index < LoadedHandleAndBindingA.size;
    if (valid)
        animationFilename = static_cast<LoadedIdleAnimData*>(LoadedHandleAndBindingA.data)[index].AnimationFilename;
    return valid ? static_cast<LoadedIdleAnimData*>(LoadedHandleAndBindingA.data)[index].IdleHandle : nullHandle;
}

class AnimationFileManagerSingleton
{
    virtual hkbAnimationBindingWithTriggers* GetBindingForDynamicClipImpl(const hkbContext& arContext,
                                                                          hkbClipGenerator& arClipGen);
};

// src: PC_PDB_2019 0x1416a7000
hkbAnimationBindingWithTriggers* AnimationFileManagerSingleton::GetBindingForDynamicClipImpl(
    const hkbContext& arContext, hkbClipGenerator& arClipGen)
{
    ReadGuard lock;
    MemoryContext memory;
    BShkbAnimationGraph* graph = BShkbAnimationGraphHelpers::GetGraphFromContext(arContext);
    const unsigned index =
        graph ? GetIndexForLoadedAnimGraph(reinterpret_cast<uint64_t>(graph),
                              graph->bIsInLoad ? arClipGen.m_animationName.cString() : nullptr)
              : ~0u;

    hkRefPtr<hkbAnimationBindingWithTriggers> spbindingWithTrigger;
    if (index != ~0u)
    {
        GetBindingWithTriggersAtIndex(index, spbindingWithTrigger);
        BSFixedString animationFilename;
        const IdleHandle& handle = GetIdleHandle(index, animationFilename);
        if (!spbindingWithTrigger && graph && graph->GetEventMap())
        {
            BShkbHkxDB::hkxDBData* data = handle.GetData();
            hkRootLevelContainer* container = data ? data->QContainer() : nullptr;
            if (container)
            {
                hkaAnimationBinding* pbinding = 0;
                BShkbUtils::RetrieveBindingFromContainer(*container, pbinding, animationFilename.QString());
                if (pbinding)
                {
                    spbindingWithTrigger.setAndDontIncrementRefCount(new hkbAnimationBindingWithTriggers());
                    spbindingWithTrigger->m_binding = pbinding;
                    hkbBehaviorGraph* behavior = graph->CharacterInstance.m_behaviorGraph;
                    const char* graphName = behavior ? behavior->m_name.cString() : str_empty;
                    const char* filename = animationFilename.QString();
                    BShkbUtils_ConvertAnimationAnnotations(*graph->GetEventMap(), *spbindingWithTrigger, filename, graphName);
                }
            }
        }
        if (spbindingWithTrigger)
        {
            hkbBehaviorGraph* root = arContext.m_rootBehavior ? arContext.m_rootBehavior
                                                              : arContext.m_character->m_behaviorGraph.val();
            hkbNode* node = root->getNodeTemplate(&arClipGen);
            if (node)
            {
                arClipGen.m_animationName = animationFilename.QString();
                AttachBindingAndTemplate(index, spbindingWithTrigger, *node);
            }
        }
    }
    return spbindingWithTrigger.val();
}
