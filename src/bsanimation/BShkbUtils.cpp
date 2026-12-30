// Functions of bsanimation/BShkbUtils in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <utility>
#include "BSScrapArray.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/BSAnimationDBData.h"
#include "shared/BlockPool.h"
#include "shared/BlockTree.h"
#include "shared/ChainNode.h"
#include "shared/ChainTable.h"
#include "shared/CountedList.h"
#include "shared/EntryNode.h"
#include "shared/FixedStr.h"
#include "shared/HandleOwner.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HkReferencedObject.h"
#include "shared/ManagedObject.h"
#include "shared/PointerBlockPool.h"
#include "shared/PoolBlock.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/SharedObject.h"
#include "shared/SortedRange.h"
#include "shared/TableEntry.h"
#include "shared/TreeBlock.h"
#include "shared/hkObj.h"
#include "Setting.h"
#include "shared/BSStaticStringT.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "BSTArray_inst.h"
#include "shared/ArrayQuickSortFunctor.h"
#include "shared/EntryBase.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbSpatialQueryInterface.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/BSTScatterTableScrapAllocator.h"
#include "types/NiNode.h"
#include "types/hkbEventPayload.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/hkbSymbolIdMap.h"
#include "types/hkLoader.h"
#include "types/hkbAssetLoader.h"
#include "types/hkbAnimationBindingSet.h"
#include "types/LoadedBehavior.h"
#include "types/BSBoneLODSetting.h"
#include "types/BSBoneLODTuple.h"
#include "hkbContext.h"
#include "shared/hkPseudoRandomGenerator.h"

// @f4 0x141702da0  bsanimation/BShkbUtils.cpp:258
namespace ns_BShkbUtils_LoadBehaviorProject {
class hkbCharacterStringData {
public:
  char namesAndPaths[0xb8];
  hkStringPtr m_behaviorFilename;
};
class hkbCharacterData {
public:
  char characterData[0xb0];
  hkbCharacterStringData *m_stringData;
};
class hkbCharacterSetup {
public:
  char setup[0x40];
  hkbCharacterData *m_data;
};
class hkbProjectStringData;
class hkbProjectData : public hkReferencedObject {
public:
  char projectSettings[0x10];
  hkbProjectStringData *m_stringData;
};
class hkbCharacter {
public:
  char characterState[0x78];
  hkbCharacterSetup *m_setup;
  void *m_behavior;
  hkRefPtr<hkbProjectData> m_projectData;
};
class hkbBehaviorGraph;
struct LoadedBehavior;
struct BSTObjectArenaScrapAlloc;
template <class T, class Allocator, int N> class BSTObjectArena;
namespace BShkbHkxDB {
struct DBTraits;
}
namespace BSResource {
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits {
  struct CArgs;
};
template <class T, class Args> class Entry;
template <class E, class DB> class RHandleType {
public:
  E *entry;
};
} // namespace BSResource
typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> AnimationDB;
typedef BSResource::Entry<
    BSAnimationDBData *,
    BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, AnimationDB>::CArgs>
    AnimationEntry;
typedef BSResource::RHandleType<AnimationEntry, AnimationDB> AnimationHandle;
typedef BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>
    BehaviorArena;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *) throw();
extern void BSResource_EntryQueue_Push_BSAnimationDBData(void *, void *) throw();
extern void BSResource_Replicate_BSAnimationDBData(AnimationHandle &, const AnimationHandle &) throw();
struct PendingReleaseQueue {
  void *slots[3];
};
struct AnimationDatabase {
  char cacheData[0x22700];
  struct BucketQueue {
    PendingReleaseQueue queues[32];
    volatile unsigned step;
    void Push(void *entry, unsigned delay) {
      delay += step;
      delay &= 31;
      BSResource_EntryQueue_Push_BSAnimationDBData(&queues[delay], entry);
    }
  } releaseQueue;
};
extern AnimationDatabase *BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

class BSResourceAssetLoader;
extern void BSResourceAssetLoader_ctor_bool(BSResourceAssetLoader *, bool) throw();
extern void BSResourceAssetLoader_dtor(BSResourceAssetLoader *) throw();
class BSResourceAssetLoader {
public:
  struct Vtable {
    void *baseMethods[4];
    hkbProjectData *(*loadAsset)(BSResourceAssetLoader *, const char *,
                                 const char *, const hkClass &);
  } *methods;
  char loadedAssets[0x50];
  struct LoadedAsset {
    void *object;
    AnimationHandle handle;
  } *project;
  char storage[0x18];

  explicit BSResourceAssetLoader(bool populate) throw() {
    BSResourceAssetLoader_ctor_bool(this, populate);
  }
  void GetProjectHandle(AnimationHandle &dest) {
    if (project)
      BSResource_Replicate_BSAnimationDBData(dest, project->handle);
    else if (dest.entry) {
      AnimationEntry *released = dest.entry;
      dest.entry = 0;
      AnimationDatabase *db = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
        db->releaseQueue.Push(released, 31);
    }
  }
};
extern const hkClass hkbProjectDataClass;
extern void LoadCharacterData(const char *, hkbProjectData &, hkbCharacter &,
                          BSResourceAssetLoader &) throw();
extern hkbBehaviorGraph *LoadBehaviorHelper(const char *, const char *,
                                       BSResourceAssetLoader &,
                                       BehaviorArena &) throw();
extern bool LoadRig(const char *, hkbProjectData &, hkbCharacter &,
                          BSResourceAssetLoader &) throw();
namespace FilePathUtilities {
bool SplitExt(const char *, BSStaticStringT<260> &,
              BSStaticStringT<260> &) throw();
}
extern BSFixedString *BSFixedString_ctor_char(BSFixedString *, char const *) throw();
extern BSFixedString &BSFixedString_operator_assign_2(BSFixedString *, BSFixedString &&) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
namespace BShkbUtils {
// src: PC_PDB_2019 0x141702da0
bool LoadBehaviorProject(const char *apProjectPath,
                         const char *apProjectFilename,
                         hkbCharacter &arhkbCharacter,
                         AnimationHandle &arProjectHandle,
                         BSFixedString &arProjectName,
                         BehaviorArena &arUniqueGraphA) {
  BSResourceAssetLoader bsraloader(true);
  hkbProjectData *project = bsraloader.methods->loadAsset(
      &bsraloader, apProjectPath, apProjectFilename, hkbProjectDataClass);
  bsraloader.GetProjectHandle(arProjectHandle);
  bool success = false;
  if (project && project->m_stringData) {
    arhkbCharacter.m_projectData = project;
    project->removeReference();
    LoadCharacterData(apProjectPath, *project, arhkbCharacter, bsraloader);
    hkbCharacterSetup *setup = arhkbCharacter.m_setup;
    if (setup && setup->m_data && setup->m_data->m_stringData &&
        LoadBehaviorHelper(apProjectPath,
                      setup->m_data->m_stringData->m_behaviorFilename.cString(),
                      bsraloader, arUniqueGraphA)) {
      BSStaticStringT<260> strprojectName, strprojectExtension;
      FilePathUtilities::SplitExt(apProjectFilename, strprojectName,
                                  strprojectExtension);
      BSFixedString name;
      BSFixedString_operator_assign_2(&arProjectName,
                    static_cast<BSFixedString &&>(
                        *BSFixedString_ctor_char(&name, strprojectName.c_str())));
      BSFixedString_dtor(&name);
      if (LoadRig(apProjectPath, *project, arhkbCharacter, bsraloader))
        success = true;
    }
  }
  BSResourceAssetLoader_dtor(&bsraloader);
  return success;
}
} // namespace BShkbUtils
}   // namespace ns_BShkbUtils_LoadBehaviorProject

// @f4 0x141703590  bsanimation/BShkbUtils.cpp:388
namespace ns_BShkbUtils_LinkClipsAndSetupAnimationBindings {
// src: PC_PDB_2019 0x141703590
//
// BShkbUtils::LinkClipsAndSetupAnimationBindings: builds a resource loader over the caller's handle
// array, joins the project root with the project's animation path, hands everything to the clip
// loader, then reports the animation binding set's capability word.

extern char str_empty[];

class hkbCharacter;
class hkbCharacterSetup;
class hkbBehaviorGraph;
class hkbProjectData;
class hkbAnimationBindingSet;

// A fixed-length string: the characters live in the object, the pointer and the length follow them.
template <int N>
class BSStaticStringT
{
public:
    char          m_buffer[N];
    char          m_padToPointer[4];
    char*         m_pString;
    unsigned int  m_len;

    BSStaticStringT() : m_pString(0), m_len(0) {}

    char const* c_str() const { return m_pString ? m_pString : str_empty; }
};

namespace FilePathUtilities
{
    bool Join(char const* apLeft, char const* apRight, BSStaticStringT<260>& arOut);
}

// The animation binding set: a reference-counted object whose capability word sits at 0x18.
class hkbAnimationBindingSet
{
public:
    char          m_pad00[0x18];
    unsigned int  m_field18;   // 0x18
};

// A project string entry. Its character pointer carries a low tag bit that the accessor strips.
class hkbProjectStringData
{
public:
    char   m_pad00[0x50];
    char*  m_animationPath;   // 0x50

    char const* GetText() const { return (char const*)((uintptr_t)m_animationPath & ~(uintptr_t)1); }
};

// The project data: the string entry table and the animation database entry the loader reads.
class hkbProjectData
{
public:
    char               m_pad00[0x20];
    hkbProjectStringData*  m_pStrings;   // 0x20
    char               m_pad28[0xb0 - 0x28];
    void*              m_pDBEntry;   // 0xb0
};

// The setup's animation database holder.
class hkbCharacterStringData;
class hkbCharacterData
{
public:
    char   m_pad00[0xb0];
    hkbCharacterStringData*  m_stringData;   // 0xb0
};

// The character setup: the generator output/behavior graph pointers and the database holder.
class hkaSkeleton;
class hkbCharacterSetup
{
public:
    char          m_pad00[0x20];
    hkaSkeleton*         m_field20;   // 0x20
    char          m_pad28[0x38 - 0x28];
    hkbAnimationBindingSet*         m_field38;   // 0x38
    hkbCharacterData*   m_pDB;       // 0x40
};

class hkbCharacter
{
public:
    char                    m_pad00[0x78];
    hkbCharacterSetup*      m_setup;              // 0x78
    hkbBehaviorGraph*       m_behaviorGraph;      // 0x80
    hkbProjectData*         m_projectData;        // 0x88
    hkbAnimationBindingSet* m_animationBindingSet; // 0x90

    hkbAnimationBindingSet* accessAnimationBindingSet();
};

// The caller's handle array and the annotation-to-event-id map: only their addresses are used here.
class BSTArrayHandles
{
public:
    char m_pad00[0x10];
};

class BSTHashMapEvents
{
public:
    char m_pad00[0x30];
};

// The resource loader: constructed in place, torn down before the result is returned.
extern "C" void* BSResourceAssetLoader_ctor_BSTArray(void* pThis, void* pHandles);
extern "C" void  BSResourceAssetLoader_dtor(void* pThis);

// Loads the clips for the project into the character's binding set.
extern "C" void LoadClipsHelper(void* apDBEntry, hkbAnimationBindingSet* apBindingSet, void* apLoader,
                              hkbBehaviorGraph* apBehaviorGraph, char const* apPath,
                              BSTHashMapEvents const* apEvents, void* apField20,
                              bool* apbHasUserControlledGenerators);

unsigned int BShkbUtils_LinkClipsAndSetupAnimationBindings(char const* apProjectRootPath, hkbCharacter& arCharacter,
                           BSTHashMapEvents const& arAnnotationToEventIdMap, BSTArrayHandles& arHandleA,
                           bool& arbHasUserControlledGenerators)
{
    char bsraloader[0x80];
    BSResourceAssetLoader_ctor_BSTArray(bsraloader, &arHandleA);

    void*             pField20 = arCharacter.m_setup->m_field20;
    hkbBehaviorGraph* behaviorGraph = arCharacter.m_behaviorGraph;
    hkbCharacterData*       pDB = arCharacter.m_setup->m_pDB;
    hkbProjectData*   projectData = arCharacter.m_projectData;

    hkbAnimationBindingSet* bindingSet = arCharacter.accessAnimationBindingSet();

    BSStaticStringT<260> path;
    hkbProjectData* __restrict pd = projectData;
    FilePathUtilities::Join(apProjectRootPath, pd->m_pStrings->GetText(), path);

    if (pDB->m_stringData)
    {
        LoadClipsHelper(pDB->m_stringData, bindingSet, bsraloader, behaviorGraph, path.c_str(),
                      &arAnnotationToEventIdMap, pField20, &arbHasUserControlledGenerators);
    }

    hkbAnimationBindingSet* result = arCharacter.m_animationBindingSet;
    if (!result)
    {
        result = arCharacter.m_setup ? arCharacter.m_setup->m_field38 : 0;
    }
    unsigned int capabilities = result->m_field18;

    BSResourceAssetLoader_dtor(bsraloader);
    return capabilities;
}
}   // namespace ns_BShkbUtils_LinkClipsAndSetupAnimationBindings

// @f4 0x1417036c0  bsanimation/BShkbUtils.cpp:399
namespace ns_BShkbUtils_SetupGlobalTransitionData {
void IDAllStateMachines(void*);
void SetupIDToStateMachineTemplateMap(void*);
void hkbBehaviorGraph_initializeGlobalTransitionData(void*);

void BShkbUtils_SetupGlobalTransitionData(void* arRootBehavior)
{
    IDAllStateMachines(arRootBehavior);
    hkbBehaviorGraph_initializeGlobalTransitionData(arRootBehavior);
    SetupIDToStateMachineTemplateMap(arRootBehavior);
}
}   // namespace ns_BShkbUtils_SetupGlobalTransitionData

// @f4 0x1417039f0  bsanimation/BShkbUtils.cpp:501
namespace ns_BShkbUtils_LinkSubBehavior {
struct hkbBehaviorGraph
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variableBindingSet;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t m_syncInfo;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t m_uniqueIdPool_m_data;
    uint64_t unk98;
    uint64_t m_idToStateMachineTemplateMap;
    uint64_t m_mirroredExternalIdMap_m_data;
    uint64_t unkb0;
    uint64_t m_pseudoRandomGenerator;
    uint64_t m_rootGenerator;
    uint64_t m_data;
    uint64_t m_template;
    uint64_t m_rootGeneratorClone;
    uint64_t m_activeNodes;
    uint64_t m_globalTransitionData;
    uint64_t m_eventIdMap;
    uint64_t m_attributeIdMap;
    uint64_t m_variableIdMap;
    uint64_t m_characterPropertyIdMap;
    uint64_t m_variableValueSet;
    uint64_t m_nodeTemplateToCloneMap;
    uint64_t m_stateListenerTemplateToCloneMap;
    uint64_t m_recentlyCreatedClones_m_data;
    uint64_t unk130;
    uint64_t m_nodePartitionInfo;
    uint64_t unk140;
    uint64_t m_intermediateOutputSizes_m_data;
    uint64_t unk150;
    uint64_t m_jobs_m_data;
    uint64_t unk160;
    uint64_t m_allPartitionMemory_m_data;
    uint64_t unk170;
    uint64_t m_internalToRootVariableIdMap_m_data;
    uint64_t unk180;
    uint64_t m_internalToCharacterCharacterPropertyIdMap_m_data;
    uint64_t unk190;
    uint64_t m_internalToRootAttributeIdMap_m_data;
    uint64_t unk1a0;
    uint8_t unk1a8;
    uint8_t unk1a9;
    uint8_t m_isActive;
    bool m_isLinked;
};

struct Expression
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    void* unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
};

struct Params
{
    float unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    bool unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
};

struct Functor
{
    const void* unk00;
};

extern const void* const CompileExpressionFunctor_vftable[];

void BShkbUtils_LinkSubBehaviorSymbols(hkbBehaviorGraph* state);
void LinkBehaviorReferencesInternal_BSTSmallArrayHeapAllocator_8(hkbBehaviorGraph* state, void* source, uint8_t flag, uint8_t value, uint8_t flag2);
void hkbCharacter_ctor(Expression* expression);
void hkbCharacter_setBehavior(Expression* expression, hkbBehaviorGraph* state);
void BSiStateTaggingUtils_TagStateMachinesForiState(Expression* expression);
void BShkbUtils_GraphInspection(Params* params, Expression* expression, Functor* functor);
void hkbCharacter_dtor(Expression* expression);

void BShkbUtils_LinkSubBehavior(hkbBehaviorGraph& state, void* arLoadedSubBehaviorA, unsigned char ucNodeIDPrefix)
{
    Params params;
    Expression tempCharacter;
    Expression fakeCharacter;

    state.m_isLinked = true;
    BShkbUtils_LinkSubBehaviorSymbols(&state);
    LinkBehaviorReferencesInternal_BSTSmallArrayHeapAllocator_8(&state, arLoadedSubBehaviorA, 1, ucNodeIDPrefix, 1);

    hkbCharacter_ctor(&fakeCharacter);
    hkbCharacter_setBehavior(&fakeCharacter, &state);
    BSiStateTaggingUtils_TagStateMachinesForiState(&fakeCharacter);

    hkbCharacter_ctor(&tempCharacter);
    hkbCharacter_setBehavior(&tempCharacter, &state);

    if (tempCharacter.unk80 != 0)
    {
        Functor functor;
        params.unk04 = 0;
        params.unk05 = 1;
        params.unk06 = 1;
        params.unk07 = 1;
        params.unk00 = 0.0f;
        functor.unk00 = CompileExpressionFunctor_vftable;
        params.unk09 = 1;
        params.unk0a = 1;
        params.unk0b = 0;
        params.unk0c = 0;
        params.unk08 = true;
        BShkbUtils_GraphInspection(&params, &tempCharacter, &functor);
    }

    hkbCharacter_dtor(&tempCharacter);
    hkbCharacter_dtor(&fakeCharacter);
}
}   // namespace ns_BShkbUtils_LinkSubBehavior

// @f4 0x141703b00  bsanimation/BShkbUtils.cpp:524
namespace ns_BShkbUtils_ClearLoadedBehaviorInfo {
struct hkbNode;
struct hkbStateMachine;
struct hkbBehaviorReferenceGenerator;

// Layout from the class definition of the target's build. // src: PDB 1.10.155
struct hkbBehaviorGraph
{
    uint8_t pad00[0x40];
    uint16_t volatile m_id;             // 0x40
    uint8_t pad42[0x166];
    uint16_t volatile m_nextUniqueId;   // 0x1a8
    uint8_t pad1aa[1];
    uint8_t volatile m_isLinked; // 0x1ab
    uint8_t pad1ac[4];
};

// A visited node as far as this routine is concerned. // src: PDB 1.10.155
struct hkbNode
{
    uint8_t pad00[0x40];
    uint16_t m_id;             // 0x40
    uint8_t pad42[1];
    uint8_t m_typeStorage;     // 0x43
    uint8_t pad44[0x3c];
};

struct BSTObjectArenaStub
{
    uint8_t data[0x40];
};

struct BSTBTreePolicyStub
{
    uint8_t data[0x30];
};

struct GraphTraverser
{
    BSTObjectArenaStub visitQueue;    // 0x00
    BSTBTreePolicyStub seenNodes;     // 0x40
};

struct BShkbUtils
{
    static void ClearLoadedBehaviorInfo(hkbBehaviorGraph& arBehavior);
};

struct ZeroHolder
{
    int value;
};

void hkbBehaviorGraph_setAttributeIdMap(hkbBehaviorGraph* graph, hkbSymbolIdMap* map);
void hkbBehaviorGraph_setVariableIdMap(hkbBehaviorGraph* graph, hkbSymbolIdMap* map);
void hkbBehaviorGraph_setEventIdMap(hkbBehaviorGraph* graph, hkbSymbolIdMap* map);
void hkbBehaviorGraph_setCharacterPropertyIdMap(hkbBehaviorGraph* graph, hkbSymbolIdMap* map);
void BShkbUtils_GraphTraverser_ctor(GraphTraverser* traverser, int count, hkbNode* node);
hkbNode* BShkbUtils_GraphTraverser_Next(GraphTraverser* traverser);
hkbStateMachine& BSBehaviorGraphSwapUtils_GetTemplateStateMachine();
void hkbBehaviorReferenceGenerator_setBehavior(hkbBehaviorReferenceGenerator* node, hkbBehaviorGraph* behavior);
void BSTBTreePolicy_dtor_hkbNode(BSTBTreePolicyStub* policy);
void BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(BSTObjectArenaStub* arena);

// src: PC_PDB_2019 0x141703b00
void BShkbUtils::ClearLoadedBehaviorInfo(hkbBehaviorGraph& arBehavior)
{
    arBehavior.m_isLinked = 0;

    GraphTraverser traverser;
    ZeroHolder zero;
    zero.value = 0;

    arBehavior.m_id = (uint16_t)zero.value;
    arBehavior.m_nextUniqueId = (uint16_t)zero.value;

    hkbBehaviorGraph_setAttributeIdMap(&arBehavior, nullptr);
    hkbBehaviorGraph_setVariableIdMap(&arBehavior, nullptr);
    hkbBehaviorGraph_setEventIdMap(&arBehavior, nullptr);
    hkbBehaviorGraph_setCharacterPropertyIdMap(&arBehavior, nullptr);

    BShkbUtils_GraphTraverser_ctor(&traverser, zero.value + 12, (hkbNode*)&arBehavior);

    hkbNode* node = BShkbUtils_GraphTraverser_Next(&traverser);
    while (node != nullptr)
    {
        hkbStateMachine* templateMachine = &BSBehaviorGraphSwapUtils_GetTemplateStateMachine();
        int id = node != (hkbNode*)templateMachine ? 0 : node->m_id;
        bool clearBehavior = node->m_typeStorage == 2;
        node->m_id = (uint16_t)id;
        if (clearBehavior)
            hkbBehaviorReferenceGenerator_setBehavior((hkbBehaviorReferenceGenerator*)node, nullptr);
        node = BShkbUtils_GraphTraverser_Next(&traverser);
    }

    BSTBTreePolicy_dtor_hkbNode(&traverser.seenNodes);
    BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(&traverser.visitQueue);
}
}   // namespace ns_BShkbUtils_ClearLoadedBehaviorInfo

// @f4 0x141703be0  bsanimation/BShkbUtils.cpp:550
namespace ns_BShkbUtils_LinkBehaviorReferences {
void* LinkBehaviorReferencesInternal_BSTSmallArrayHeapAllocator_8(void* a, void* b, void* c, void* d, bool e);

// src: reasoned; LinkBehaviorReferencesInternal_BSTSmallArrayHeapAllocator_8 with null third and fourth arguments and false fifth. Name unknown.
void* BShkbUtils_LinkBehaviorReferences(void* arRoot, void* arLoadedSubBehaviorA)
{
    return LinkBehaviorReferencesInternal_BSTSmallArrayHeapAllocator_8(arRoot, arLoadedSubBehaviorA, 0, 0, false);
}
}   // namespace ns_BShkbUtils_LinkBehaviorReferences

// @f4 0x141703c00  bsanimation/BShkbUtils.cpp:558
namespace ns_BShkbUtils_CloneRootGraph {
struct hkbBehaviorGraph;

struct hkbBehaviorGraph
{
	char pad00[0x88];
	unsigned char m_variableMode;
	char pad89[0x2f];
	hkPseudoRandomGenerator* m_pseudoRandomGenerator;
};


extern unsigned char bRandomizeGraphSeedS_uValue_str;
hkbBehaviorGraph* hkbBehaviorGraph_cloneShallow(unsigned __int64, unsigned int);
unsigned int BSRandom_Int();
void hkbCharacter_setBehavior(unsigned __int64, hkbBehaviorGraph*);

hkbBehaviorGraph* BShkbUtils_CloneRootGraph(unsigned __int64 arCharacter, unsigned __int64 arRootGraph)
{
	hkbBehaviorGraph* cloneShallow = hkbBehaviorGraph_cloneShallow(arRootGraph, 0);
	if (cloneShallow)
	{
	hkPseudoRandomGenerator* pb82 = cloneShallow->m_pseudoRandomGenerator;
	if (pb82)
	{
	if (bRandomizeGraphSeedS_uValue_str)
	{
	unsigned int r1 = BSRandom_Int();
	pb82->m_seed = (unsigned int)r1;
	pb82->m_current = (unsigned int)r1;
	}
	}
	cloneShallow->m_variableMode = 1;
	}
	hkbCharacter_setBehavior(arCharacter, cloneShallow);
	return cloneShallow;
}
}   // namespace ns_BShkbUtils_CloneRootGraph

// @f4 0x1417040d0  bsanimation/BShkbUtils.cpp:615
namespace ns_BShkbUtils_SetResourceIDs {



struct hkbAssetBundleStringData
{
    hkStringPtr m_bundleName;
    hkArray<hkStringPtr> m_assetNames;
};

class hkbCharacterStringData
{
public:
    uint8_t pad00[0x30];
    hkArray<hkbAssetBundleStringData> m_animationNames;
    hkArray<hkbAssetBundleStringData> m_animationBundleFilenameData;
};

class hkbCharacterData
{
public:
    uint8_t pad00[0xB0];
    hkRefPtr<hkbCharacterStringData> m_stringData;
};

class hkbCharacterSetup
{
public:
    uint8_t pad00[0x40];
    hkRefPtr<const hkbCharacterData> m_data;
};

class hkbProjectStringData
{
public:
    uint8_t pad00[0x50];
    hkStringPtr m_animationPath;
};

class hkbProjectData
{
public:
    uint8_t pad00[0x20];
    hkRefPtr<hkbProjectStringData> m_stringData;
};

class hkbCharacter
{
public:
    uint8_t pad00[0x78];
    hkRefPtr<hkbCharacterSetup> m_setup;
    uint8_t pad80[0x8];
    hkRefPtr<hkbProjectData> m_projectData;
};

template <uint32_t N>
class BSStaticStringT
{
public:
    BSStaticStringT() : pString(nullptr), usLength(0), usMaxLength(0) {}

    const char* c_str() const { return pString ? pString : ""; }
    uint32_t GetLength() const { return (usLength == 0xFFFF) ? static_cast<uint32_t>(strlen(pString)) : usLength; }
    void SetAt(size_t index, char character)
    {
        if (pString && index < GetLength())
        {
            pString[index] = character;
        }
    }

    char cBuffer[N];
    char* pString;
    uint16_t usLength;
    uint16_t usMaxLength;
};

namespace FilePathUtilities
{
bool Join(const char* apFirst, const char* apSecond, BSStaticStringT<260>& arResult);
bool NormPath(const char* apPath, BSStaticStringT<260>& arResult, bool abLowerCase);
}

namespace BSResource
{
struct ID
{
    ID(const char* apName);
    ID& operator=(const ID& arID)
    {
        uiDir = arID.uiDir;
        const uint64_t uiKey = (static_cast<uint64_t>(arID.uiExt) << 32) | arID.uiFile;
        uiFile = static_cast<uint32_t>(uiKey);
        uiExt = static_cast<uint32_t>(uiKey >> 32);
        return *this;
    }

    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};
}

namespace BShkbHkxDB
{
struct NameContext
{
    NameContext(const char* apName);

    char cBuffer[0x108];
    const char* pName;
};

struct AnimFileInfo
{
    BSResource::ID id;
    uint8_t pad0C[0x14];
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index)
    {
        T* items = static_cast<T*>(this->data);
        return items[index];
    }
};

namespace BShkbUtils
{
void SetResourceIDs(const char* apPath, const hkbCharacter& arCharacter, BSTArray<BShkbHkxDB::AnimFileInfo>& arFiles);
}

// src: PC_PDB_2019 0x1417040d0
void BShkbUtils::SetResourceIDs(const char* apRootDir, const hkbCharacter& arCharacter, BSTArray<BShkbHkxDB::AnimFileInfo>& arFileInfoA)
{
    const hkbCharacterStringData* pStringData = (arCharacter.m_setup && arCharacter.m_setup->m_data) ? arCharacter.m_setup->m_data->m_stringData.val() : nullptr;
    const hkbProjectStringData* pProjectData = arCharacter.m_projectData ? arCharacter.m_projectData->m_stringData.val() : nullptr;
    if (pStringData && pProjectData)
    {
        BSStaticStringT<260> stranimationPath;
        FilePathUtilities::Join(apRootDir, pProjectData->m_animationPath.cString(), stranimationPath);
        const int animationCount = pStringData->m_animationNames.getSize();
        if (animationCount >= 0 && (pStringData->m_animationBundleFilenameData.getSize() == 0 || arFileInfoA.size == static_cast<uint32_t>(pStringData->m_animationBundleFilenameData.getSize())) && arFileInfoA.size == static_cast<uint32_t>(animationCount))
        {
            for (uint32_t i = 0; i < arFileInfoA.size; ++i)
            {
                for (int j = 0; j < pStringData->m_animationNames[i].m_assetNames.getSize(); ++j)
                {
                    BSStaticStringT<260> stranimationFilename;
                    if (pStringData->m_animationNames[i].m_assetNames[j].cString())
                    {
                        FilePathUtilities::Join(stranimationPath.c_str(), pStringData->m_animationNames[i].m_assetNames[j].cString(), stranimationFilename);
                    }
                    else if (static_cast<int>(i) < pStringData->m_animationBundleFilenameData.getSize() && j < pStringData->m_animationBundleFilenameData[i].m_assetNames.getSize())
                    {
                        FilePathUtilities::Join(stranimationPath.c_str(), pStringData->m_animationBundleFilenameData[i].m_assetNames[j].cString(), stranimationFilename);
                    }
                    FilePathUtilities::NormPath(stranimationFilename.c_str(), stranimationFilename, true);
                    if (stranimationFilename.GetLength() != 0)
                    {
                        stranimationFilename.SetAt(static_cast<size_t>(stranimationFilename.GetLength()) - 1, 'x');
                    }
                    BShkbHkxDB::NameContext tempContext(stranimationFilename.c_str());
                    arFileInfoA[i].id = BSResource::ID(tempContext.pName);
                }
            }
        }
    }
}
}   // namespace ns_BShkbUtils_SetResourceIDs

// @f4 0x1417043a0  bsanimation/BShkbUtils.cpp:656
namespace ns_BShkbUtils_GetCurrentVariableSetFromGraph {
class hkbBehaviorGraphData;
class hkbGeneratorSyncInfo;
class hkbSymbolIdMap;
class hkbVariableValueSet;
struct hkbNodeInfo;

class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};


class hkbGenerator : public hkbNode
{
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

// Member names and extents follow the executable's class reflection.
class hkPseudoRandomGenerator;
class hkbNodePartitionInfo;
class hkbBehaviorGraph : public hkbGenerator
{
public:
    void initVariablesBeforeActivate();

    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    void* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    const hkbBehaviorGraph* m_template;
    hkbGenerator* m_rootGeneratorClone;
    void* m_activeNodes;
    void* m_globalTransitionData;
    const hkbSymbolIdMap* m_eventIdMap;
    const hkbSymbolIdMap* m_attributeIdMap;
    const hkbSymbolIdMap* m_variableIdMap;
    const hkbSymbolIdMap* m_characterPropertyIdMap;
    hkRefPtr<hkbVariableValueSet> m_variableValueSet;
    void* m_nodeTemplateToCloneMap;
    void* m_stateListenerTemplateToCloneMap;
    hkArray<hkbNode*> m_recentlyCreatedClones;
    hkbNodePartitionInfo* m_nodePartitionInfo;
    int m_numIntermediateOutputs;
    hkArray<int> m_intermediateOutputSizes;
    hkArray<void*> m_jobs;
    hkArray<void*> m_allPartitionMemory;
    hkArray<int> m_internalToRootVariableIdMap;
    hkArray<int> m_internalToCharacterCharacterPropertyIdMap;
    hkArray<int> m_internalToRootAttributeIdMap;
    hkUint16 m_nextUniqueId;
    hkBool m_isActive;
    hkBool m_isLinked;
    hkBool m_updateActiveNodes;
    hkBool m_updateActiveNodesForEnable;
    hkBool m_checkNodeValidity;
    hkBool m_stateOrTransitionChanged;
};

static_assert(sizeof(hkbBehaviorGraph) == 0x1b0, "Behavior graph size");
static_assert(offsetof(hkbBehaviorGraph, m_variableValueSet) == 0x110, "Behavior variable values");
static_assert(offsetof(hkbBehaviorGraph, m_isActive) == 0x1aa, "Behavior graph active flag");

namespace BShkbUtils
{
// src: PC_PDB_2019 0x1417043a0
hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph* apGraph)
{
    hkbVariableValueSet* values = apGraph ? apGraph->m_variableValueSet.val() : 0;
    if (!values && apGraph && !apGraph->m_isActive)
    {
        apGraph->initVariablesBeforeActivate();
        values = apGraph->m_variableValueSet.val();
    }
    return values;
}
}
}   // namespace ns_BShkbUtils_GetCurrentVariableSetFromGraph

// @f4 0x141704c20  bsanimation/BShkbUtils.cpp:896
namespace ns_BShkbUtils_GetActiveClips {
class hkbBehaviorGraph;
struct hkbCharacter
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_nearbyCharacters_m_data;
    uint64_t unk18;
    uint64_t m_userData;
    uint64_t unk28;
    uint64_t m_generatorOutput;
    uint64_t m_name;
    uint64_t m_ragdollDriver;
    uint64_t m_ragdollInterface;
    uint64_t m_characterControllerDriver;
    uint64_t m_footIkDriver;
    uint64_t m_handIkDriver;
    uint64_t m_dockingDriver;
    uint64_t m_aiControlDriver;
    uint64_t m_setup;
    hkbBehaviorGraph* m_behaviorGraph;
};

struct ClipAddingFunctor
{
    void* vftable;
    void* data;
};

struct ClipParams
{
    float value;
    int first;
    int second;
    bool flag;
};

extern void* ClipAddingFunctor_vftable[];
extern bool BShkbUtils_GraphInspection(ClipParams* params, hkbCharacter* object, ClipAddingFunctor* functor);

bool BShkbUtils_GetActiveClips(hkbCharacter& arhkbCharacter, float afDeltaTime, void* arAnimationsA)
{
    if (arhkbCharacter.m_behaviorGraph)
    {
        ClipAddingFunctor clipAddFunctor = { ClipAddingFunctor_vftable, arAnimationsA };
        ClipParams data;
        data.value = afDeltaTime;
        *reinterpret_cast<uint64_t*>(&data.first) = 0x10001;
        data.flag = false;
        return BShkbUtils_GraphInspection(&data, &arhkbCharacter, &clipAddFunctor);
    }
    return false;
}
}   // namespace ns_BShkbUtils_GetActiveClips

// @f4 0x141705380  bsanimation/BShkbUtils.cpp:1768
struct IndexList {
    char unk00[0x18];
    int16_t* indices;
    int32_t count;
};

bool BShkbUtils_GetRootIndex(IndexList* list, int16_t* result)
{
    bool foundDuplicate = false;
    *result = -1;
    for (int i = 0; i < list->count; ++i) {
        if (foundDuplicate)
            break;
        if (list->indices[i] == -1) {
            if (*result == -1)
                *result = (int16_t)i;
            else
                foundDuplicate = true;
        }
    }
    if (!foundDuplicate && *result != -1)
        return true;
    return false;
}

// @f4 0x1417053e0  bsanimation/BShkbUtils.cpp:1170
extern "C" void* NiObjectNET_GetController(void* self, const void* key);
extern "C" void NiObjectNET_RemoveController(void* self, void* entry);
extern "C" void* NiTransformController_ms_RTTI;

extern "C" void* BShkbUtils_RemoveControllersFunctor_operator_call(void* self, void* obj)
{
    void* entry = NiObjectNET_GetController(obj, &NiTransformController_ms_RTTI);
    while (entry != nullptr) {
        NiObjectNET_RemoveController(obj, entry);
        entry = NiObjectNET_GetController(obj, &NiTransformController_ms_RTTI);
    }
    return nullptr;
}

// @f4 0x141705bc0  bsanimation/BShkbUtils.cpp:1689
namespace ns_BShkbUtils_RetrieveBindingFromContainer {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
};

struct Object2
{
    char pad0[48];
    Object3* volatile m30;
    int32_t m38;
};

struct Object3
{
    void* m0;
};

extern unsigned char hkaAnimationContainerClass[];
void* hkClass_getName(void*, Object*);
Object2* hkRootLevelContainer_findObjectByType(void*, void*, int);

uint32_t BShkbUtils_RetrieveBindingFromContainer(void* arContainer, Object* arpAnimBinding)
{
    arpAnimBinding->m0 = 0;
    uint32_t ret_p2;
    {
      Object2* result2 = (Object2*)(hkRootLevelContainer_findObjectByType(arContainer, (hkClass_getName(hkaAnimationContainerClass, arpAnimBinding)), 0));
    if (result2 != 0)
    {
        if (result2->m38 > 0)
        {
            arpAnimBinding->m0 = result2->m30->m0;
        }
        ret_p2 = (((result2->m38))); goto exit_p2;
    }

}
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace ns_BShkbUtils_RetrieveBindingFromContainer

// @f4 0x141705c30  bsanimation/BShkbUtils.cpp:1715
namespace ns_BShkbUtils_GraphTraverser_ctor {
class hkbNode;
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* self);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* self, uint32_t size);
extern "C" void* BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Reserve(void* self);
extern "C" void BSTBTreePolicy_SetAtImpl_hkbNode_BSTScrapSet(void* self, void* a, void* b);

struct GraphTraverser {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t unk38;
    uint8_t unk3c[4];
    uint8_t unk40[8];
    uint32_t unk48;
    uint32_t unk4c;
    void* unk50;
    void* unk58;
    uint32_t unk60;
};

extern "C" GraphTraverser* BShkbUtils_GraphTraverser_ctor(GraphTraverser* self, int aFlags, hkbNode* apFirst)
{
    BSTObjectArenaScrapAllocBase_ctor(self);
    self->unk08 = nullptr;
    self->unk10 = &self->unk08;
    self->unk18 = nullptr;
    self->unk20 = nullptr;
    self->unk28 = nullptr;
    self->unk30 = nullptr;
    self->unk38 = 0;
    BSTObjectArenaScrapAllocBase_ctor(&self->unk40);
    self->unk48 = 0;
    self->unk4c = 6;
    self->unk50 = nullptr;
    self->unk58 = nullptr;
    void* rax = BSTObjectArenaScrapAlloc_Allocate(&self->unk40, 0x80);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax) + 0x68) = 0;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x30) = nullptr;
    self->unk50 = rax;
    self->unk60 = aFlags;
    if (apFirst != nullptr) {
        void* p = BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Reserve(self);
        if (p != nullptr) {
            *reinterpret_cast<void**>(p) = apFirst;
        }
        BSTBTreePolicy_SetAtImpl_hkbNode_BSTScrapSet(&self->unk40, &apFirst, &apFirst);
    }
    return self;
}
}   // namespace ns_BShkbUtils_GraphTraverser_ctor

// @f4 0x141705d00  bsanimation/BShkbUtils.cpp:1725
namespace ns_BShkbUtils_GraphTraverser_PushNode {
extern bool BSTBTreePolicy_SetAtIfNotPresentImpl_hkbNode_BSTScrapSet(void *collection, void **first, void **last);
extern void **BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Reserve(void *owner);

// src: reasoned transfer of an accepted pointer into the next available slot.
uint32_t TransferAcceptedPointer(void *owner, void *apNode) {
  bool accepted = BSTBTreePolicy_SetAtIfNotPresentImpl_hkbNode_BSTScrapSet(static_cast<uint8_t *>(owner) + 0x40,
                               &apNode, &apNode);
  if (accepted) {
    void **slot = BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Reserve(owner);
    if (slot)
      *slot = apNode;
  }
  return accepted;
}
}   // namespace ns_BShkbUtils_GraphTraverser_PushNode

// @f4 0x141705fa0  bsanimation/BShkbUtils.cpp:1243
// String pointer whose lowest bit is an ownership flag.
struct TaggedString {
    uintptr_t stringAndFlag;

    const char* c_str() const { return reinterpret_cast<const char*>(stringAndFlag & ~static_cast<uintptr_t>(1)); }
};

// Behavior graph node: reference-counted header, bindings, user data and name.
struct GraphNode {
    const void* const* vtable;    // 0x00
    uint32_t refCount;            // 0x08
    void* bindingSet;             // 0x10
    void* bindablesData;          // 0x18
    int32_t bindablesSize;        // 0x20
    int32_t bindablesCapacity;    // 0x24
    bool bindablesCached;         // 0x28
    bool enableChanged;           // 0x29
    uint64_t userData;            // 0x30
    TaggedString name;            // 0x38
};

// Fixed-capacity path text buffer.
struct PathText {
    void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(const char* text, size_t length);   // Set
    void BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(const char* text);                  // Append
};

// Builds "<parent name>/<name>", or just the name when there is no parent.
void BShkbUtils_CreateBehaviorPrependedName(const GraphNode* parent, const TaggedString& name, PathText& path)
{
    path.BSStringT_char_260_FixedLengthMemoryManagementPol_Set("", 0);
    if (parent) {
        path.BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(parent->name.c_str());
        path.BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign("/");
    }
    path.BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(name.c_str());
}

// @f4 0x141706020  bsanimation/BShkbUtils.cpp:1256
namespace ns_BShkbUtils_SetStateOfStateMachine {
struct ScriptRuntime;
struct ScriptFrame;
struct ScriptStack;

struct hkbCharacter
{
    uint8_t runtimeState[0x80];
    ScriptRuntime* runtime;
};

struct hkbContext
{
    hkbCharacter* owner;
    ScriptRuntime* runtime;
    ScriptStack* stack;
    uint8_t executionState[0x28];
    bool m_eventTriggeredTransition;
};

ScriptFrame* hkbBehaviorGraph_getNodeTemplate(ScriptRuntime* runtime, ScriptFrame* frame);
void hkbBehaviorGraph_setStateOfStateMachine(ScriptRuntime* runtime, ScriptStack* stack, ScriptFrame* frame,
                   uint32_t instruction, hkbContext* invocation,
                   bool allowCallbacks, bool allowTasks, bool resume);

void BShkbUtils_SetStateOfStateMachine(hkbContext* arContext, ScriptFrame* arStateMachine, int aiStateIDActivate)
{
    ScriptRuntime* runtime = arContext->runtime;
    ScriptStack* stack = arContext->stack;
    if (!runtime)
        runtime = arContext->owner->runtime;

    arContext->stack = 0;
    ScriptFrame* effectiveFrame = hkbBehaviorGraph_getNodeTemplate(runtime, arStateMachine);
    hkbBehaviorGraph_setStateOfStateMachine(runtime, stack, effectiveFrame, aiStateIDActivate, arContext, true, true, true);
    arContext->stack = stack;
    arContext->m_eventTriggeredTransition = false;
}
}   // namespace ns_BShkbUtils_SetStateOfStateMachine

// @f4 0x1417061f0  bsanimation/BShkbUtils.cpp:1789
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSResourceAssetLoader_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) uint32_t etMemContextS;

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() throw() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};


namespace BSResource {

struct EntryBase {
    uint64_t uiFlags;
    uint64_t uiID;
    uint64_t uiHash;
    uint64_t uiUserData;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry) throw();
};

template <class T>
class EntryDB;

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

template <class T, class Args>
class Entry : public EntryBase {
public:
    T pData;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry) throw();

    EntryT* pHead;
    EntryT* pTail;
    uint64_t uiCount;
};

template <class EntryT, class DBT>
class RHandleType {
public:
    RHandleType() : pEntry(0) {}
    RHandleType(RHandleType&& arOther) throw()
    {
        EntryT* pMoved = arOther.pEntry;
        arOther.pEntry = 0;
        pEntry = pMoved;
    }
    ~RHandleType() throw();

    EntryT* pEntry;
};

} // namespace BSResource

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void EnsureSpace(uint32_t auiExtra)
    {
        if (size + auiExtra > capacity) {
            SetAllocSize(size + auiExtra);
        }
    }

    bool SetAllocSize(uint32_t auiAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), capacity, auiAllocSize, sizeof(T));
    }

    uint32_t Add(T&& arItem)
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFFu) {
            T* pSlot = &static_cast<T*>(data)[uiIndex];
            if (pSlot) {
                new (pSlot) T(std::move(arItem));
            }
        }
        return uiIndex;
    }

private:
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, capacity, sizeof(T));
    }
};

namespace BShkbHkxDB {

struct DBTraits {};

typedef BSResource::EntryDB<DBTraits> DBType;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<DBTraits, DBType>::CArgs> EntryType;
typedef BSResource::RHandleType<EntryType, DBType> HandleType;
typedef BSTArray<HandleType, BSTArrayHeapAllocator> HandleArray;

class ProjectDBData;

class hkxDBData : public hkLoader, public BSAnimationDBData {
public:
    virtual ProjectDBData* QProjectData() throw();
};

class ProjectDBData : public hkxDBData {
public:
    bool BeginPopulateHandles(HandleArray*& arphandleA) throw();
    void EndPopulateHandles() throw();
};

} // namespace BShkbHkxDB

namespace BSResource {

template <>
class EntryDB<BShkbHkxDB::DBTraits> {
public:
    static void Release(BShkbHkxDB::EntryType* apEntry);

    uint64_t aStorage[0x44E0];
    EntryQueue<BShkbHkxDB::EntryType> aReleaseQueues[32];
    volatile uint32_t uiReleaseQueueIndex;
};

} // namespace BSResource

extern BShkbHkxDB::DBType* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

namespace BSResource {

inline void EntryDB<BShkbHkxDB::DBTraits>::Release(BShkbHkxDB::EntryType* apEntry) throw()
{
    EntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    if (EntryDBBaseUtil::ReleaseEntryAction(apEntry)) {
        uint32_t uiSlot = pDB->uiReleaseQueueIndex + 31u;
        pDB->aReleaseQueues[static_cast<size_t>(uiSlot) & 31u].Push(apEntry);
    }
}

template <class EntryT, class DBT>
inline RHandleType<EntryT, DBT>::~RHandleType() throw()
{
    if (pEntry) {
        EntryT* p = pEntry;
        DBT::Release(p);
    }
}

} // namespace BSResource

class hkbAssetLoader : public hkReferencedObject {
public:
    virtual ~hkbAssetLoader() {}
};


extern "C" void BSTObjectArena_dtor_BSResourceAssetLoader(void* apArena) throw();

template <class T, class Alloc, uint32_t PageCount>
class BSTObjectArena {
public:
    struct Page {
        T aItems[PageCount];
        Page* pNext;
    };

    struct iterator {
        T* pCur;
        Page* pPage;

        iterator(T* apCur, Page* apPage)
            : pCur(apCur)
            , pPage(apPage)
        {
        }

        bool operator!=(const iterator& arRhs) const
        {
            return pCur != arRhs.pCur;
        }

        T& operator*() const
        {
            return *pCur;
        }

        T* operator->() const
        {
            return pCur;
        }

        iterator& operator++()
        {
            ++pCur;
            if (pCur >= &pPage->aItems[PageCount]) {
                pPage = pPage->pNext;
                if (pPage) {
                    pCur = pPage->aItems;
                }
            }
            return *this;
        }
    };

    ~BSTObjectArena() throw()
    {
        BSTObjectArena_dtor_BSResourceAssetLoader(this);
    }

    iterator begin()
    {
        return pFront == pEnd ? end() : iterator(pHead ? pFront : 0, pHead);
    }

    iterator end()
    {
        T* p = pEnd;
        if (pTail && p >= &pTail->aItems[PageCount]) {
            if (pTail->pNext) {
                p = pTail->pNext->aItems;
            }
        }
        return iterator(p, 0);
    }

    Alloc kAlloc;
    Page* pHead;
    Page** ppTailNext;
    Page* pTail;
    Page* pFreeList;
    T* pEnd;
    T* pFront;
    uint32_t uiSize;
};

namespace {

class BSResourceAssetLoader : public hkbAssetLoader {
public:
    struct Entry {
        void* pAsset;
        BShkbHkxDB::HandleType kHandle;
    };

    virtual ~BSResourceAssetLoader();

    BSTObjectArena<Entry, BSTObjectArenaScrapAlloc, 32> kLoadedAssets;
    MemoryManager::AutoScrapBuffer kScrapBuffer;
    Entry* pLastLoadedEntry;
    BShkbHkxDB::HandleType kProjectHandle;
    BShkbHkxDB::HandleArray* pHandleArray;
    bool bPopulateHandles;
};

// src: PC_PDB_2019 0x1417061f0
BSResourceAssetLoader::~BSResourceAssetLoader() throw()
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(115), false, 0, 0);

    BSTObjectArena<Entry, BSTObjectArenaScrapAlloc, 32>::iterator kIter = kLoadedAssets.begin();
    BSTObjectArena<Entry, BSTObjectArenaScrapAlloc, 32>::iterator kEnd = kLoadedAssets.end();

    BShkbHkxDB::HandleArray* phandleA = pHandleArray;
    BShkbHkxDB::ProjectDBData* pProjectData = 0;
    if (!phandleA) {
        if (kProjectHandle.pEntry && kProjectHandle.pEntry->pData && bPopulateHandles) {
            pProjectData = static_cast<BShkbHkxDB::hkxDBData*>(kProjectHandle.pEntry->pData)->QProjectData();
            pProjectData->BeginPopulateHandles(phandleA);
        }
    }

    if (phandleA) {
        phandleA->EnsureSpace(kLoadedAssets.uiSize);
        for (; kIter != kEnd; ++kIter) {
            if (kIter->kHandle.pEntry != kProjectHandle.pEntry) {
                phandleA->Add(std::move(kIter->kHandle));
            }
        }
        if (pProjectData) {
            pProjectData->EndPopulateHandles();
        }
    }
}

} // namespace
}   // namespace ns_BSResourceAssetLoader_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1417068b0  bsanimation/BShkbUtils.cpp:1927
// Does nothing (an empty override or callback).
void BSResourceAssetLoader_unloadAsset()
{
}

// @f4 0x1417068c0  bsanimation/BShkbUtils.cpp:1933
// src: reasoned; a stub that reports no value.
int BSResourceAssetLoader_loadAssetFromStream()
{
    return 0;
}

// @f4 0x1417068d0  bsanimation/BShkbUtils.cpp:1828
namespace ns_BSResourceAssetLoader_AddHandle {
namespace
{
struct AnimDBHandle;
struct AssetEntry;
struct AssetArena;
}

void BSCRC32_GenerateCRC_uint64(uint32_t& arCRC, uint64_t auiValue, uint32_t auiSeed);
void* BSTObjectArena_Reserve_BSResourceAssetLoader(AssetArena* apArena);
AnimDBHandle& BSResource_RHandleType_operator_assign_AnimationFileManagerSingleton(AnimDBHandle* apDest, const AnimDBHandle& arSrc);

namespace
{
struct AnimDBHandle
{
    void* pEntry;

    AnimDBHandle() : pEntry(0) {}
    AnimDBHandle& operator=(const AnimDBHandle& arOther)
    {
        return BSResource_RHandleType_operator_assign_AnimationFileManagerSingleton(this, arOther);
    }
};

struct AssetEntry
{
    AssetEntry* pNext;
    AnimDBHandle Handle;
};

struct AssetArena
{
    void* pFirstPage;
    void* pCurrentPage;
    void* pFreeList;
    uint32_t uiAllocatedCount;
    uint32_t uiPageCapacity;
    void* pAllocatorData;
    uint64_t uiReservedA;
    uint64_t uiReservedB;
    uint64_t uiReservedC;

    void* Reserve()
    {
        return BSTObjectArena_Reserve_BSResourceAssetLoader(this);
    }
};

struct BSResourceAssetLoader
{
    void* pVftable;
    void* pContext;
    AssetArena Entries;
    AssetEntry** ppBuckets;
    AssetEntry* pLastEntry;
    uint64_t uiBucketCount;
    uint64_t uiEntryCount;
    bool bInitialized;
    bool bSkipLookup;

    bool AddHandle(AnimDBHandle& arHandle);
};

// src: PC_PDB_2019 0x1417068d0
bool BSResourceAssetLoader::AddHandle(AnimDBHandle& arHandle)
{
    uint32_t uiHash;
    BSCRC32_GenerateCRC_uint64(uiHash, reinterpret_cast<uint64_t>(arHandle.pEntry), 0);
    AssetEntry** ppBucket = &ppBuckets[uiHash & 0x1ff];
    bool bAdded = true;
    if (!bSkipLookup)
    {
        for (AssetEntry* pEntry = *ppBucket; pEntry; pEntry = pEntry->pNext)
        {
            if (pEntry->Handle.pEntry == arHandle.pEntry)
            {
                pLastEntry = pEntry;
                bAdded = false;
                break;
            }
        }
    }
    if (bAdded)
    {
        AssetEntry* pNew = new (Entries.Reserve()) AssetEntry;
        pNew->pNext = *ppBucket;
        pNew->Handle = arHandle;
        *ppBucket = pNew;
        pLastEntry = pNew;
    }
    return bAdded;
}
}
}   // namespace ns_BSResourceAssetLoader_AddHandle

// @f4 0x1417069a0  bsanimation/BShkbUtils.cpp:1943
namespace ns_LoadProjectData {
extern char hkbProjectDataClass[];

// The object queried; slot 4 creates a result for (first, second, context).
struct BSResourceAssetLoader {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* Create(void* first, void* second, void* context);
    char pad08[0x6a];
    bool succeeded;  // 72
};
void BSResourceAssetLoader_ReplicateLastLoadedHandle(BSResourceAssetLoader* builder, void* argument);

// Create a result from (first, second) into `*result`, pass `argument` on, and report whether it succeeded.
bool LoadProjectData(void* apRootPath, void* apFilename, BSResourceAssetLoader* arhkbAssetLoader, void** arphkbProjectData, void* arProjectHandle)
{
    *arphkbProjectData = arhkbAssetLoader->Create(apRootPath, apFilename, hkbProjectDataClass);
    BSResourceAssetLoader_ReplicateLastLoadedHandle(arhkbAssetLoader, arProjectHandle);
    return arhkbAssetLoader->succeeded;
}
}   // namespace ns_LoadProjectData

// @f4 0x141706c60  bsanimation/BShkbUtils.cpp:2000
namespace ns_IDAllStateMachines {
struct Iter
{
    char pad[0x70];
};

struct Node
{
    char pad[0x40];
    uint16_t index;   // 0x40
    uint8_t pad42;
    uint8_t kind;     // 0x43
};

struct Owner
{
    char pad[0x98];
    uint32_t count;   // 0x98
    char pad2[0x1a8 - 0x9c];
    uint16_t total;   // 0x1a8
};

void BShkbUtils_GraphTraverser_ctor(Iter* it, int mode, Owner* owner) throw();
Node* BShkbUtils_GraphTraverser_Next(Iter* it) throw();
Node* BSBehaviorGraphSwapUtils_GetTemplateStateMachine() throw();
void BSTBTreePolicy_dtor_hkbNode(void* p) throw();
void BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(Iter* it) throw();

void IDAllStateMachines(Owner* arRootGraph)
{
    Iter traverser;
    BShkbUtils_GraphTraverser_ctor(&traverser, 4, arRootGraph);
    uint16_t n = 0;
    for (Node* node = BShkbUtils_GraphTraverser_Next(&traverser); node; node = BShkbUtils_GraphTraverser_Next(&traverser))
    {
        if (node->kind == 8 && node != BSBehaviorGraphSwapUtils_GetTemplateStateMachine())
        {
            node->index = n;
            ++n;
        }
    }
    arRootGraph->total = n;
    arRootGraph->count = 0;
    BSTBTreePolicy_dtor_hkbNode((char*)&traverser + 0x40);
    BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(&traverser);
}
}   // namespace ns_IDAllStateMachines

// @f4 0x141706d10  bsanimation/BShkbUtils.cpp:2024
namespace ns_LoadSingleBehavior {
struct State {
    char unk00[0x58];
    unsigned int count;  // 58
};

struct Object {
    char unk00[0xc8];
    State* state;  // c8
};

Object* LoadBehaviorHelper(void* a, void* b);

// src: reasoned; clears the +0x58 counter of the state of what LoadBehaviorHelper finds. Name unknown.
Object* LoadSingleBehavior(void* apFilePath, void* apBehaviorFilename)
{
    Object* object = LoadBehaviorHelper(apFilePath, apBehaviorFilename);
    if (object) {
        State* state = object->state;
        if (state) {
            state->count = 0;
        }
    }
    return object;
}
}   // namespace ns_LoadSingleBehavior

// @f4 0x141707050  bsanimation/BShkbUtils.cpp:2427
namespace ns_SetupIDToStateMachineTemplateMap {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


template <class K, class V, class Ops>
class hkMapBase
{
public:
    unsigned int insert(hkMemoryAllocator& alloc, K key, V value) throw();
};

class hkbNode
{
public:
    char pad00[0x40];
    uint16_t m_id;          // 0x40
    char pad42;
    uint8_t m_type;         // 0x43
};

class hkbGenerator : public hkbNode {};

struct GlobalTransitionData
{
    char pad00[0x50];
    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_map;    // 0x50
};


template <class T>
struct BSTScrapSet
{
    struct Entry {};
};

template <class T, class A, int N>
class BSTObjectArena
{
public:
    ~BSTObjectArena() throw();
    char pad[0x40];
};

template <class K, class V, class E, class A, int N, int M>
class BSTBTreePolicy
{
public:
    ~BSTBTreePolicy() throw();
    char pad[0x30];
};

namespace BShkbUtils {

class GraphTraverser
{
public:
    GraphTraverser(int flags, hkbNode* root) throw();
    hkbNode* Next() throw();

    BSTObjectArena<hkbNode*, BSTObjectArenaScrapAlloc, 32> Arena;
    BSTBTreePolicy<hkbNode*, hkbNode*, BSTScrapSet<hkbNode*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> Policy;
};

}

class hkbBehaviorGraph : public hkbGenerator
{
public:
    char pad44[0xc0 - 0x44];
    hkbGenerator* m_rootGenerator;                  // 0xc0
    char padc8[0xe8 - 0xc8];
    GlobalTransitionData* m_globalTransitionData;  // 0xe8
};

namespace {

// src: PC_PDB_2019 0x141707050
void SetupIDToStateMachineTemplateMap(hkbBehaviorGraph& arRootGraph)
{
    BShkbUtils::GraphTraverser traverser(0, arRootGraph.m_rootGenerator);
    GlobalTransitionData* pData = arRootGraph.m_globalTransitionData;
    if (pData)
    {
        bool done = false;
        while (!done)
        {
            hkbNode* pNode = traverser.Next();
            if (!pNode)
                done = true;
            else if (pNode->m_type == 8)
                pData->m_map.insert(hkContainerHeapAllocator::get(), pNode->m_id, (unsigned __int64)pNode);
        }
    }
}

}
}   // namespace ns_SetupIDToStateMachineTemplateMap

// @f4 0x1417070e0  bsanimation/BShkbUtils.cpp:2492
namespace ns_CompileBehaviorExpressions {
struct Object;
struct Localm18;
struct Local8;

struct Object
{
	char pad00[0x80];
	unsigned __int64 u80;
};

#pragma pack(push, 1)
struct Localm18
{
	float f0;
	unsigned int u4;
	unsigned char u8;
	unsigned int u9;
};
#pragma pack(pop)

struct Local8
{
	void** pVtable;
};

extern void* CompileExpressionFunctor_vftable[];
void BShkbUtils_GraphInspection(void*, Object*, void*);

void CompileBehaviorExpressions(Object* apThis)
{
	Localm18 compileExpressionConfiguration;
	Local8 kLocal8;
	if (apThis->u80)
	{
	compileExpressionConfiguration.u4 = 0x1010100;
	compileExpressionConfiguration.f0 = 0.0f;
	kLocal8.pVtable = CompileExpressionFunctor_vftable;
	compileExpressionConfiguration.u9 = 0x101;
	compileExpressionConfiguration.u8 = 1;
	BShkbUtils_GraphInspection(&compileExpressionConfiguration, apThis, &kLocal8);
	}
}
}   // namespace ns_CompileBehaviorExpressions

// @f4 0x1417073d0  bsanimation/BShkbUtils.cpp:2190
namespace ns_LoadRigHelper {
class hkaSkeleton;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbGeneratorOutput;
class hkRootLevelContainer;

class hkClass
{
public:
    const char* getName() const;
};

class hkRootLevelContainer
{
public:
    void* findObjectByType(const char* typeName, const void* objectToStartAfter) const;
};

class hkaAnimationContainer : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<hkaSkeleton> > m_skeletons;
};

class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual void isInWorld();
    virtual void clone();
    virtual void scaleBy();
    virtual void getRigidBodyOfBone();
    virtual void getConstraintOfBone();
    virtual void updateConstraints();
    virtual const hkaSkeleton* getSkeleton() const;
};

class hkbAssetLoader : public hkReferencedObject
{
public:
    virtual hkRootLevelContainer* loadAsset(const char* rootPath, const char* filename, const hkClass* expectedClass);
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
};

extern "C" {
    extern const hkClass hkRootLevelContainerClass;
    extern const hkClass hkaAnimationContainerClass;
    void LoadRagdoll(hkbCharacter& arhkbCharacter, hkRootLevelContainer* apContainer);
}

namespace {
// src: PC_PDB_2019 0x1417073d0
hkaSkeleton const* LoadRigHelper(char const* apRootPath, char const* apRigFilename, hkbAssetLoader& arhkbAssetLoader, hkbCharacter& arhkbCharacter)
{
    hkaSkeleton const* pSkeleton = 0;
    hkRootLevelContainer* pContainer = arhkbAssetLoader.loadAsset(apRootPath, apRigFilename, &hkRootLevelContainerClass);
    if (pContainer)
    {
        hkaAnimationContainer* pAnimContainer = static_cast<hkaAnimationContainer*>(
            pContainer->findObjectByType(hkaAnimationContainerClass.getName(), 0));
        LoadRagdoll(arhkbCharacter, pContainer);
        if (pAnimContainer && pAnimContainer->m_skeletons.getSize() > 0)
        {
            const hkaSkeleton* pRagdollSkeleton = arhkbCharacter.m_ragdollInterface
                ? arhkbCharacter.m_ragdollInterface->getSkeleton()
                : 0;
            for (int i = 0; i < pAnimContainer->m_skeletons.getSize() && !pSkeleton; ++i)
            {
                if (pRagdollSkeleton != pAnimContainer->m_skeletons[i])
                {
                    pSkeleton = pAnimContainer->m_skeletons[i];
                }
            }
        }
    }
    return pSkeleton;
}
}
}   // namespace ns_LoadRigHelper

// @f4 0x1417074b0  bsanimation/BShkbUtils.cpp:2231
namespace ns_LoadRig {
class hkaBone;
class hkaSkeleton;
class hkbAnimationBindingSet;
class hkbAssetLoader;
class hkbBehaviorGraph;
class hkbCharacterControllerDriver;
class hkbCharacterData;
class hkbCharacterSetup;
class hkbCharacterStringData;
class hkbDockingDriver;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbProjectAssetManager;
class hkbProjectData;
class hkbProjectStringData;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbWorld;
struct hkaBoneAttachment;

class hkbCharacterStringData : public hkReferencedObject
{
public:
	uint64_t m_skinNames_m_data;
	uint64_t unk18;
	uint64_t m_boneAttachmentNames_m_data;
	uint64_t unk28;
	uint64_t m_animationBundleNameData_m_data;
	uint64_t unk38;
	uint64_t m_animationBundleFilenameData_m_data;
	uint64_t unk48;
	uint64_t m_characterPropertyNames_m_data;
	uint64_t unk58;
	uint64_t m_retargetingSkeletonMapperFilenames_m_data;
	uint64_t unk68;
	uint64_t m_lodNames_m_data;
	uint64_t unk78;
	uint64_t m_mirroredSyncPointSubstringsA_m_data;
	uint64_t unk88;
	uint64_t m_mirroredSyncPointSubstringsB_m_data;
	uint64_t unk98;
	hkStringPtr m_name;
	hkStringPtr m_rigName;
};

class hkbProjectStringData : public hkReferencedObject
{
public:
	uint64_t m_animationFilenames_m_data;
	uint64_t unk18;
	uint64_t m_behaviorFilenames_m_data;
	uint64_t unk28;
	uint64_t m_characterFilenames_m_data;
	uint64_t unk38;
	uint64_t m_eventNames_m_data;
	uint64_t unk48;
	hkStringPtr m_animationPath;
	hkStringPtr m_behaviorPath;
	hkStringPtr m_characterPath;
};

class hkbCharacterData : public hkReferencedObject
{
public:
	uint64_t unk10;
	uint64_t unk18;
	uint64_t m_characterControllerSetup_m_rigidBodySetup_m_shapeSetup_m_fileName_m_stringAndFlag;
	uint64_t unk28;
	uint64_t m_characterControllerSetup_m_controllerCinfo_m_pntr;
	uint64_t unk38;
	uint64_t unk40;
	uint64_t unk48;
	uint64_t unk50;
	uint64_t unk58;
	uint64_t unk60;
	uint64_t unk68;
	uint64_t m_characterPropertyInfos_m_data;
	uint64_t unk78;
	uint64_t m_numBonesPerLod_m_data;
	uint64_t unk88;
	uint64_t m_characterPropertyValues_m_pntr;
	uint64_t m_footIkDriverInfo_m_pntr;
	uint64_t m_handIkDriverInfo_m_pntr;
	uint64_t m_aiControlDriverInfo_m_pntr;
	hkRefPtr<hkbCharacterStringData> m_stringData;
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
	uint64_t m_retargetingSkeletonMappers_m_data;
	uint64_t unk18;
	hkRefPtr<const hkaSkeleton> m_animationSkeleton;
	uint64_t m_ragdollToAnimationSkeletonMapper_m_pntr;
	uint64_t m_animationToRagdollSkeletonMapper_m_pntr;
	uint64_t m_animationBindingSet_m_pntr;
	hkRefPtr<hkbCharacterData> m_data;
};

class hkbCharacter : public hkReferencedObject
{
public:
	hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;
	unsigned __int64 m_userData;
	short m_currentLod;
	short m_numTracksInLod;
	hkbGeneratorOutput* m_generatorOutput;
	hkStringPtr m_name;
	hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
	hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
	hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
	hkRefPtr<hkbFootIkDriver> m_footIkDriver;
	hkRefPtr<hkbHandIkDriver> m_handIkDriver;
	hkRefPtr<hkbDockingDriver> m_dockingDriver;
	hkRefPtr<hkReferencedObject> m_aiControlDriver;
	hkRefPtr<hkbCharacterSetup> m_setup;
	hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
	hkRefPtr<hkbProjectData> m_projectData;
	hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
	hkbSpatialQueryInterface* m_spatialQueryInterface;
	hkbWorld* m_world;
	hkArray<hkaBoneAttachment*, hkContainerHeapAllocator> m_boneAttachments;
	hkbEventQueue* m_eventQueue;
	void* m_characterLuaState;
	hkbProjectAssetManager* m_assetManager;
	int m_capabilities;
	int m_effectiveCapabilities;

	inline hkbCharacterData* getData() const
	{
		if (m_setup)
			return m_setup->m_data;
		return nullptr;
	}
};

class hkbProjectData : public hkReferencedObject
{
public:
	hkVector4f m_worldUpWS;
	hkRefPtr<hkbProjectStringData> m_stringData;
	signed char m_defaultEventMode;
};

class hkbAssetLoader : public hkReferencedObject
{
};

class hkaSkeleton : public hkReferencedObject
{
public:
	hkStringPtr m_name;
	hkArray<short, hkContainerHeapAllocator> m_parentIndices;
	hkArray<hkaBone, hkContainerHeapAllocator> m_bones;
	hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;
	hkArray<float, hkContainerHeapAllocator> m_referenceFloats;
	hkArray<hkStringPtr, hkContainerHeapAllocator> m_floatSlots;
};

template<class T0, int I0>
class FixedLengthMemoryManagementPol
{
public:
	FixedLengthMemoryManagementPol() {}

	T0 pMemberString[I0];
};

template<class T0, int I0, template<class, int> class T1>
class BSStringT : private T1<T0, I0>
{
public:
	BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}

	~BSStringT() {}

	const char* QString() const { return pString ? pString : ""; }

	char* pString;
	unsigned short sLen;
	unsigned short sMaxLen;
};

template<int I0>
class BSStaticStringT : public BSStringT<char, I0, FixedLengthMemoryManagementPol>
{
public:
	BSStaticStringT() {}
};

namespace FilePathUtilities
{
	bool Join(const char* apPath1, const char* apPath2, BSStaticStringT<260>& arOut);
}

namespace
{
const hkaSkeleton* LoadRigHelper(const char* apCharacterPath, const char* apRigName, hkbAssetLoader& arAssetLoader, hkbCharacter& arCharacter);

// src: PC_PDB_2019 0x1417074b0
bool LoadRig(const char* apRootPath, hkbProjectData& arhkbProjectData, hkbCharacter& arhkbCharacter, hkbAssetLoader& arhkbAssetLoader)
{
	bool bSuccess = false;
	hkbProjectStringData* pProjectStringData = arhkbProjectData.m_stringData.val();
	hkbCharacterData* pCharacterData = arhkbCharacter.getData();
	if (pCharacterData)
	{
		hkbCharacterStringData* pStringData = pCharacterData->m_stringData.val();
		if (pStringData)
		{
			const char* pCharacterPath = pProjectStringData->m_characterPath.cString();
			BSStaticStringT<260> scharacterPath;
			FilePathUtilities::Join(apRootPath, pCharacterPath, scharacterPath);
			arhkbCharacter.m_setup->m_animationSkeleton = LoadRigHelper(scharacterPath.QString(), pStringData->m_rigName.cString(), arhkbAssetLoader, arhkbCharacter);
			const hkaSkeleton* pSkeleton = arhkbCharacter.m_setup->m_animationSkeleton;
			bSuccess = pSkeleton && pSkeleton->m_floatSlots.getSize() == pSkeleton->m_referenceFloats.getSize();
		}
	}
	return bSuccess;
}
}
}   // namespace ns_LoadRig

// @f4 0x141707930  bsanimation/BShkbUtils.cpp:2259
namespace ns_LoadAnimationClips {
// Forward declarations (not in shared headers, Q5 flagged)
struct hkReferencedObject { };
struct hkStringPtr { const char *m_stringAndFlag; };

struct hkbProjectStringData : hkReferencedObject
{
    char pad_10[0x50]; // up to m_animationPath at offset 0x50
    hkStringPtr m_animationPath;
};

struct hkbCharacterStringData : hkReferencedObject { };
struct hkbBehaviorGraph : hkReferencedObject { };
struct hkaSkeleton : hkReferencedObject { };

struct hkbProjectData : hkReferencedObject
{
    char pad_10[0x20]; // up to m_stringData at offset 0x20
    hkbProjectStringData *m_stringData;
};

struct hkbCharacterData : hkReferencedObject
{
    char pad_10[0xB0]; // up to m_stringData at offset 0xB0
    hkbCharacterStringData *m_stringData;
};

struct __declspec(align(8)) BSStaticStringT_260
{
    char pMemberString[260];
    char *pString;
    unsigned __int16 sLen;
    unsigned __int16 sMaxLen;
};

// Callees
void FilePathUtilities_Join(const char *apRootPath, const char *apPath, BSStaticStringT_260 *apResult); // FilePathUtilities::Join
void LoadClipsHelper( // LoadClipsHelper
    hkbCharacterStringData *m_pntr,
    hkbAnimationBindingSet *arBindingSet,
    hkbAssetLoader *arhkbAssetLoader,
    hkbBehaviorGraph *arhkbBehavior,
    const char *apAnimationPath,
    void *arAnnotationToEventIdMap,
    const hkaSkeleton *apSkeleton,
    bool *arbHasUserControlledGenerators);

// DAT from DECLS.txt
extern const unsigned char str_empty[];

void LoadAnimationClips(
    const char *apRootPath,
    const hkbProjectData *arhkbProjectData,
    const hkbCharacterData *arhkbCharacterData,
    hkbBehaviorGraph *arhkbBehavior,
    hkbAssetLoader *arhkbAssetLoader,
    void *arAnnotationToEventIdMap,
    hkbAnimationBindingSet *arBindingSet,
    const hkaSkeleton *apSkeleton,
    bool *arbHasUserControlledGenerators)
{
    BSStaticStringT_260 sanimationPath;
    sanimationPath.pString = nullptr;
    sanimationPath.sLen = 0;
    sanimationPath.sMaxLen = 0;

    const char *apAnimationPath = (const char *)((unsigned __int64)
        arhkbProjectData->m_stringData->m_animationPath.m_stringAndFlag
        & 0xFFFFFFFFFFFFFFFEULL);

    FilePathUtilities_Join(apRootPath, apAnimationPath, &sanimationPath);

    hkbCharacterStringData *m_pntr = arhkbCharacterData->m_stringData;
    if (m_pntr != nullptr)
    {
        if (sanimationPath.pString != nullptr)
            apAnimationPath = sanimationPath.pString;

        const char *pPath = (sanimationPath.pString != nullptr) ? sanimationPath.pString : (const char *)str_empty;

        LoadClipsHelper(
            m_pntr,
            arBindingSet,
            arhkbAssetLoader,
            arhkbBehavior,
            pPath,
            arAnnotationToEventIdMap,
            apSkeleton,
            arbHasUserControlledGenerators);
    }
}
}   // namespace ns_LoadAnimationClips

// @f4 0x1417088a0  bsanimation/BShkbUtils.cpp:2630
namespace ns_GetInformationFromTransitionInfoHelper {
struct NodeEntry;

struct StateMachine
{
    uint8_t unk00[0x42];
    uint8_t kind;
    uint8_t unk43[0x8d];
    NodeEntry** nodes;
};

struct NodeEntry
{
    uint8_t unk00[0x58];
    void* value;
};

struct Info
{
    uint8_t unk00[0x20];
    void* context;
    uint8_t unk28[0xc];
    int32_t stateId;
    uint8_t unk38[4];
    int32_t stateId2;
    uint8_t unk40[2];
    uint16_t unk42_0 : 13;
    uint16_t useTransition : 1;
    uint16_t unk42_2 : 2;
};

struct Context
{
    uint8_t unk00[0x43];
    uint8_t kind;
    uint8_t unk44[0x64];
    void* value;
};

struct Output
{
    StateMachine* node;
    void* extra;
    void* additional;
    int32_t stateId;
};

struct Transition
{
    void* node;
    void* extra;
    uint8_t unk10[0x10];
    int32_t** stateTable;
    uint8_t unk28[8];
};

struct Map
{
    uint8_t unk00[1];
};

struct GlobalTransitionData
{
    uint8_t unk00[0x10];
    Transition* transitions;
    int32_t count;
    uint8_t unk1c[0x14];
    Map map;
};

struct BehaviorGraph;

int hkbStateMachine_getStateIndex(StateMachine* machine, int stateId);
const GlobalTransitionData* hkbBehaviorGraph_getGlobalTransitionData(const BehaviorGraph* graph);
const void* hkbBehaviorGraph_getNodeTemplate(const BehaviorGraph* graph, const StateMachine* node);
uint64_t hkMapBase_getWithDefault_uint64(const Map* map, const void* key, uint64_t fallback);

bool GetInformationFromTransitionInfoHelper(StateMachine* arStateMachine, BehaviorGraph* arRootGraph,
                   void* apLocalBehavior, const Info* arTransitionInfo, Output* arGeneratorData)
{
    int stateId = arTransitionInfo->stateId;
    int stateId2 = -1;
    StateMachine* node = arStateMachine;
    void* extraValue = apLocalBehavior;

    if (arTransitionInfo->useTransition)
    {
        int stateIndex = hkbStateMachine_getStateIndex(arStateMachine, stateId);
        if (hkbBehaviorGraph_getGlobalTransitionData(arRootGraph))
        {
            const GlobalTransitionData* data = hkbBehaviorGraph_getGlobalTransitionData(arRootGraph);
            const void* key;
            if (arStateMachine->kind == 2)
                key = hkbBehaviorGraph_getNodeTemplate(arRootGraph, arStateMachine);
            else
                key = arStateMachine;

            int index = (int)hkMapBase_getWithDefault_uint64(&data->map, key, (uint64_t)-1);
            if (index >= 0 && index < data->count)
            {
                const Transition* transition = data->transitions + index;
                if (transition && transition->stateTable)
                {
                    int next = (*transition->stateTable)[stateIndex];
                    if (next != -1)
                    {
                        const Transition* nextTransition = data->transitions + next;
                        void* found = nextTransition->node;
                        extraValue = nextTransition->extra;
                        if (found)
                        {
                            node = (StateMachine*)found;
                            stateId2 = arTransitionInfo->stateId2;
                        }
                    }
                }
            }
        }
    }

    if (node)
    {
        if (hkbStateMachine_getStateIndex(arStateMachine, stateId) < 0)
            return false;
        if (stateId2 != -1 && hkbStateMachine_getStateIndex(node, stateId2) < 0)
            return false;

        arGeneratorData->node = node;
        arGeneratorData->extra = extraValue;
        arGeneratorData->stateId = stateId;

        const Context* context = (const Context*)arTransitionInfo->context;
        if (context && context->kind == 0x31)
        {
            arGeneratorData->additional = context->value;
            return true;
        }

        if (stateId2 >= 0)
            stateId = stateId2;
        int tableIndex = hkbStateMachine_getStateIndex(node, stateId);
        NodeEntry* entry = node->nodes[tableIndex];
        if (entry)
            arGeneratorData->additional = entry->value;
        return true;
    }
    return false;
}
}   // namespace ns_GetInformationFromTransitionInfoHelper

// @f4 0x141708c60  bsanimation/BShkbUtils.cpp:2589
namespace ns_GetMachineAndIDFromTransitionInfo {
// src: PC_PDB_2019 0x141708c60

// ---------------------------------------------------------------------------
// Havok behavior graph types. Only the parts these three utilities touch are
// declared: the node tree the transition lookup walks and the transition
// record itself.
// ---------------------------------------------------------------------------





template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};


class hkbVariableBindingSet;
class hkbBindable : public hkReferencedObject
{
public:
    hkbVariableBindingSet* m_variableBindingSet;         // 0x10
    void* m_bindingData;                // 0x18
    int m_numBindings;                  // 0x20
    int m_bindingCapacityAndFlags;      // 0x24
    bool m_areBindingsFinalized;        // 0x28
};


// How a node relates to the template graph it was cloned from.
enum hkbCloneState
{
    CLONE_STATE_ACTIVE = 0,
    CLONE_STATE_TEMPLATE = 1,
    CLONE_STATE_CLONE = 2
};

class hkbNodeInfo;
class hkbNode : public hkbBindable
{
public:
    unsigned __int64 m_userData;        // 0x30
    hkStringPtr m_name;                 // 0x38
    unsigned short m_id;                // 0x40
    signed char m_cloneState;           // 0x42
    unsigned char m_type;               // 0x43
    hkbNodeInfo* m_nodeInfo;                   // 0x48
};

class hkbGenerator : public hkbNode
{
};

class hkbBehaviorGraph;

class hkbStateMachine : public hkbGenerator
{
public:
    class TimeInterval
    {
    public:
        float m_enterTime;              // 0x00
        float m_exitTime;               // 0x04
        float m_minimumTransitionTime;  // 0x08
        float m_maximumTransitionTime;  // 0x0c
    };

    class TransitionInfo
    {
    public:
        enum TransitionFlags
        {
            FLAG_USE_TRIGGER_INTERVAL = 1,
            FLAG_USE_INITIATE_INTERVAL = 2,
            FLAG_DISALLOW_RETURN_TO_PREVIOUS_STATE = 4,
            FLAG_DISABLE_CONDITION = 8,
            FLAG_ENABLE_EVENT_TRIGGER = 0x10,
            FLAG_IS_GLOBAL = 0x2000
        };

        TimeInterval m_triggerInterval;             // 0x00
        TimeInterval m_initiateInterval;            // 0x10
        void* m_transition;                         // 0x20
        void* m_condition;                          // 0x28
        int m_eventId;                              // 0x30
        int m_toStateId;                            // 0x34
        int m_fromNestedStateId;                    // 0x38
        int m_toNestedStateId;                      // 0x3c
        short m_priority;                           // 0x40
        hkFlags<TransitionFlags, unsigned short> m_flags;    // 0x42
    };

    int getStateIndex(int stateId) const;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    // The root graph's table of the transitions that live above every state
    // machine in the behavior.
    class GlobalTransitionData
    {
    public:
        // One state machine of the behavior: the machine, the graph it belongs
        // to, and the table that turns one of its state indices into the entry
        // of the machine that actually owns that state.
        struct StateMachineData
        {
            hkbStateMachine* m_stateMachine;    // 0x00
            hkbBehaviorGraph* m_behaviorGraph;  // 0x08
            void* m_transitionInfoArray;        // 0x10
            void* m_stateIdToIndexMap;          // 0x18
            hkArray<int>* m_stateToMachineIndex;    // 0x20
            void* m_wildcardTransitionInfoArray;    // 0x28
        };

        virtual ~GlobalTransitionData();

        unsigned int m_referenceCount;      // 0x08
        unsigned int m_memSizeAndFlags;     // 0x0c
        hkArray<StateMachineData> m_stateMachineData;   // 0x10
        hkArray<int> m_unused;              // 0x20
        hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_nodeToMachineIndex;    // 0x30
    };

    const GlobalTransitionData* getGlobalTransitionData() const;
    hkbNode* getNodeTemplate(const hkbNode* node) const;
};

namespace
{
    // Resolves a transition record to the state machine that owns its target
    // state. For a global transition the record's target lives in the root
    // graph's global transition table, so the machine and graph are taken from
    // there; otherwise the passed-in machine and graph are returned untouched.
    bool GetMachineAndIDFromTransitionInfo(
        hkbStateMachine& arStateMachine,
        const hkbBehaviorGraph& arRootGraph,
        hkbBehaviorGraph* apLocalBehavior,
        const hkbStateMachine::TransitionInfo& arTransitionInfo,
        BSTTuple<hkbStateMachine*, hkbBehaviorGraph*>& arMachine,
        int& ariToStateID,
        int& ariToNestedID)
    {
        arMachine.first = &arStateMachine;
        arMachine.second = apLocalBehavior;

        const int toStateId = arTransitionInfo.m_toStateId;
        ariToStateID = toStateId;

        if (arTransitionInfo.m_flags.get() & hkbStateMachine::TransitionInfo::FLAG_IS_GLOBAL)
        {
            const int stateIndex = arStateMachine.getStateIndex(toStateId);

            if (arRootGraph.getGlobalTransitionData())
            {
                const hkbBehaviorGraph::GlobalTransitionData* pData = arRootGraph.getGlobalTransitionData();

                // A clone is looked up through the template it came from; a
                // template is its own key.
                const hkbNode* pNodeTemplate = arMachine.first;
                if (pNodeTemplate->m_cloneState == CLONE_STATE_CLONE)
                    pNodeTemplate = arRootGraph.getNodeTemplate(pNodeTemplate);

                const int machineIndex =
                    (int)pData->m_nodeToMachineIndex.getWithDefault((unsigned __int64)pNodeTemplate, (unsigned __int64)-1);

                if (machineIndex >= 0 && machineIndex < pData->m_stateMachineData.getSize())
                {
                    const hkbBehaviorGraph::GlobalTransitionData::StateMachineData* pEntry =
                        &pData->m_stateMachineData[machineIndex];

                    if (pEntry && pEntry->m_stateToMachineIndex)
                    {
                        const int nestedIndex = (*pEntry->m_stateToMachineIndex)[stateIndex];

                        if (nestedIndex != -1)
                        {
                            hkbStateMachine* pNestedMachine = pData->m_stateMachineData[nestedIndex].m_stateMachine;

                            arMachine.second = pData->m_stateMachineData[nestedIndex].m_behaviorGraph;

                            if (pNestedMachine)
                            {
                                arMachine.first = pNestedMachine;
                                ariToNestedID = arTransitionInfo.m_toNestedStateId;
                            }
                        }
                    }
                }
            }
        }

        return arMachine.first != 0;
    }
}
}   // namespace ns_GetMachineAndIDFromTransitionInfo

// @f4 0x141708d80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BShkbUtils_lambda_dedab063_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BShkbUtils_lambda_dedab063_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BShkbUtils_lambda_dedab063_operator_call

// @f4 0x141708e10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BShkbUtils_lambda_7df6889e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BShkbUtils_lambda_7df6889e_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BShkbUtils_lambda_7df6889e_operator_call

// @f4 0x141708e60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BShkbUtils_lambda_7df6889e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BShkbUtils_lambda_7df6889e_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BShkbUtils_lambda_7df6889e_helper_func_cdecl

// @f4 0x141708f10  bscore/BSTObjectArena.h:207
namespace ns_BSTObjectArena_Add_BShkbUtils {
extern "C" void* BSTObjectArena_Reserve_BSFixedString_float(void* self);
extern "C" void BSFixedString_ctor_2(void* dst, void* src);

struct Cls {
    uint8_t unk00[0x38];
    uint32_t count;
};

extern "C" uint32_t BSTObjectArena_Add_BSFixedString_float(Cls* self, void* aP0, float aP1)
{
    void* node = BSTObjectArena_Reserve_BSFixedString_float(self);
    if (node != nullptr) {
        BSFixedString_ctor_2(node, aP0);
        *reinterpret_cast<float*>(static_cast<uint8_t*>(node) + 8) = aP1;
    }
    return self->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_BShkbUtils

// @f4 0x141709120  bscore/bstarrayalg.h:364
namespace ns_AddUnique_LoadedBehavior_BSTObjectArenaScrapAlloc_32 {
// One arena element: an intrusive smart pointer to a behaviour graph.
// src: PC_PDB_2019 type (LoadedBehavior)
class hkbBehaviorGraph;


// src: PC_PDB_2019 (BSTObjectArena<LoadedBehavior,BSTObjectArenaScrapAlloc,32>)
template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc {
public:
    struct Page;

    Page* pHead;               // +0x08
    Page** ppTail;             // +0x10
    Page* pCurr;               // +0x18
    Page* pAvail;              // +0x20
    char* pCurrAddPos;         // +0x28
    char* pCurrHeadPos;        // +0x30
    unsigned int Size;         // +0x38
};

// The segmented-array search; the third argument is a stack out-slot.
// src: traced callee 0x1417094a0
extern "C" int Find_LoadedBehavior(const void* apArray, const void* const* apValue, void* apExtra);

// The arena's reserve.  src: traced callee 0x14170ec50
extern "C" void* BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Reserve(const void* apArena);

// The element copy constructor.  src: traced callee 0x1418843d0
extern "C" void LoadedBehavior_ctor_BSLoadedBehavior_2(void* apDst, const void* apSrc);

// Returns the existing index of arValue, or appends a copy and returns its index.
template <class T, class Alloc, unsigned int N>
unsigned int AddUnique(BSTObjectArena<T, Alloc, N>& arObjectArena, const T& arValue)
{
    uintptr_t extra;
    unsigned int index = (unsigned int)Find_LoadedBehavior(&arObjectArena,
                                                    (const void* const*)&arValue, &extra);
    if (index == 0xFFFFFFFF)
    {
        index = arObjectArena.Size;
        void* p = BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Reserve(&arObjectArena);
        if (p)
            LoadedBehavior_ctor_BSLoadedBehavior_2(p, &arValue);
    }
    return index;
}

template unsigned int AddUnique<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>(
    BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>&, const LoadedBehavior&);
}   // namespace ns_AddUnique_LoadedBehavior_BSTObjectArenaScrapAlloc_32

// @f4 0x1417091c0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_BSBoneLODSetting {
// src: PC_PDB_2019 0x1417091c0


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};


template <>
struct ArrayQuickSortFunctor<BSBoneLODSetting> {
	int operator()(const BSBoneLODSetting& arLeft, const BSBoneLODSetting& arRight) const
	{
		if (arLeft.fDistanceSquared <= arRight.fDistanceSquared)
			return 0;
		return 1;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh) {
			unsigned __int64* pLeft = reinterpret_cast<unsigned __int64*>(&arArray[uiLow]);
			unsigned __int64* pRight = reinterpret_cast<unsigned __int64*>(&arArray[uiHigh]);
			unsigned __int64 kTemp = *pLeft;
			*pLeft = *pRight;
			*pRight = kTemp;
		}
	}
	unsigned __int64* pFirst = reinterpret_cast<unsigned __int64*>(&arArray[aiLowIndex]);
	unsigned __int64* pLast = reinterpret_cast<unsigned __int64*>(&arArray[uiHigh]);
	unsigned __int64 kTemp = *pFirst;
	*pFirst = *pLast;
	*pLast = kTemp;
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BSBoneLODSetting, ArrayQuickSortFunctor<BSBoneLODSetting>, BSTArrayHeapAllocator>(BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>&, const ArrayQuickSortFunctor<BSBoneLODSetting>&, unsigned int, unsigned int);
}   // namespace ns_ArrayPartitionRecursive_BSBoneLODSetting

// @f4 0x1417092d0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_BSBoneLODSetting {
unsigned int ArrayPartitionRecursive_BSBoneLODSetting(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_BSBoneLODSetting(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_BSBoneLODSetting(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_BSBoneLODSetting(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BSBoneLODSetting

// @f4 0x141709370  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_BSResource_Entry_BSAnimationDBData_BShkbUtils {
// Computes a table-driven check value from a 64-bit key and a 32-bit seed.
// BSCRC32_GenerateCRC_uint64 writes the result through its out pointer.

int BSCRC32_GenerateCRC_uint64(int* out, uint64_t key, int seed);

int BSCRC32_CRC_BSResource_Entry_BSAnimationDBData_BShkbUtils(const uint64_t* aData, int aInitialValue)
{
    int result;
    BSCRC32_GenerateCRC_uint64(&result, *aData, aInitialValue);
    return result;
}
}   // namespace ns_BSCRC32_CRC_BSResource_Entry_BSAnimationDBData_BShkbUtils

// @f4 0x141709390  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BSResource_Entry_BSAnimationDBData_BShkbUtils_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BSResource_Entry_BSAnimationDBData_BShkbUtils_2(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BSResource_Entry_BSAnimationDBData_BShkbUtils_2

// @f4 0x1417094a0  bscore/bstarrayalg.h:226
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock {
    void* items[32];
    PointerBlock* next;
};

struct SegmentIterator {
    void** current;
    PointerBlock* block;

    SegmentIterator(void** position, PointerBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray {
    void* unk00;
    PointerBlock* readBlock;
    void* unk10;
    PointerBlock* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf(SegmentedPointerArray* array, void* const* value)
{
    int index = 0;
    SegmentIterator it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}

// @f4 0x1417095e0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_BShkbUtils {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A hash table: state names to ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class StateTable {
public:
    struct Entry {
        BSFixedString key;
        int32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BShkbUtils::CreateStateArrayFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BShkbUtils(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace BShkbUtils {
// Puts each state in an array.  src: modding community (Buffout 4 PDB, name)
struct CreateStateArrayFunctor {
    // CreateStateArrayFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult BShkbUtils_CreateStateArrayFunctor_operator_call(BSFixedString& key, int32_t value);

    BSContainer::ForEachResult operator()(BSFixedString& key, int32_t& value) { return BShkbUtils_CreateStateArrayFunctor_operator_call(key, value); }
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void StateTable::BSTScatterTableBase_ForEachImpl_BShkbUtils<BShkbUtils::CreateStateArrayFunctor>(BShkbUtils::CreateStateArrayFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BShkbUtils

// @f4 0x141709680  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_short_BShkbUtils {

struct ScatterTable
{
    uint32_t pad00;          // 00
    uint32_t capacity;       // 04
    uint32_t free;           // 08
    uint32_t lastFree;       // 0C
    ScatterEntry* sentinel;  // 10

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_short_BShkbUtils(ScatterEntry* entries, uint32_t hash, const uint64_t& key, uint16_t& value) const;
};

// Looks the key up in its hash bucket chain and copies the stored value out when found.
bool ScatterTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_short_BShkbUtils(ScatterEntry* apTable, uint32_t auiHashValue, const uint64_t& aKey, uint16_t& aValue) const
{
    ScatterEntry* found = 0;
    if (apTable)
    {
        size_t index = auiHashValue;
        ScatterEntry* entry = &apTable[index & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool ok = found != 0;
    if (ok)
        aValue = found->value;
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_short_BShkbUtils

// @f4 0x1417096f0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BShkbUtils {
void BSFixedString_operator_assign(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_BShkbUtils(ChainTable* table, ChainNode* apTable, uint32_t auiHashValue, const uint64_t* aKey, void* aValue) {
    ChainNode* found = 0;
    if (apTable != 0) {
        ChainNode* node = &apTable[(table->bucket_count - 1) & auiHashValue];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *aKey) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSFixedString_operator_assign(aValue, &found->value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BShkbUtils

// @f4 0x141709760  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_hkbNode_PreviousValueInvokedDetect {
class hkbNode;
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    hkbNodeScrapTree;

template <>
class BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef hkbNode *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight_hkbNode(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode_hkbNode(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the hkbNode * scrap set.
template <>
bool hkbNodeScrapTree::InsertEntry(
    Node *apNode, unsigned &aruiHeightModified, EntryAccum &arAccum, const Key &arKey,
    const Key &arValue, PreviousValueInvokedDetect<NoOpFunctor> &arPreviousValue,
    bool abRequireUnique) {
  const unsigned size = apNode->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (arKey <= apNode->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && apNode->keys[hi].key == arKey) {
    if (!abRequireUnique) {
      arPreviousValue.countAdded = 0;
      return true;
    }
    arPreviousValue.countAdded = 0;
    return false;
  }
  EntryAccum accum;
  accum.right = 0;
  Node *child = apNode->children[hi];
  if (child) {
    bool ok = InsertEntry(child, aruiHeightModified, accum, arKey, arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return ok;
  } else {
    accum.entry.key = arKey;
    aruiHeightModified = 1;
  }
  if (size < Capacity) {
    apNode->BSTBTreePolicy_ShiftRight_hkbNode(hi, size);
    new (apNode->keys + hi) Entry(accum.entry);
    apNode->children[hi + 1] = accum.right;
    apNode->size = size + 1;
    aruiHeightModified = 0;
    return true;
  }
  Node *right = NewNode();
  if (hi < Half) {
    arAccum.AdoptNodeEntry(apNode, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(apNode->keys + hi + 1, bytes, apNode->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(apNode->children + 2 + hi, bytes, apNode->children + 1 + hi, bytes);
    }
    new (apNode->keys + hi) Entry(accum.entry);
    apNode->children[hi + 1] = accum.right;
    memcpy_s(right->keys, Half * sizeof(Entry), apNode->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             apNode->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      arAccum.AdoptNodeEntry(apNode, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_hkbNode(0, apNode, Half + 1, prefix);
      new (right->keys + prefix) Entry(accum.entry);
      right->children[prefix + 1] = accum.right;
      dest = shift;
    } else {
      arAccum.entry.key = accum.entry.key;
      arAccum.right = accum.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode_hkbNode(dest, apNode, Half + dest, Half - dest);
  }
  apNode->size = Half;
  right->size = Half;
  right->children[0] = arAccum.right;
  arAccum.right = right;
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_hkbNode_PreviousValueInvokedDetect

// @f4 0x141709a40  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_hkbNode_BSTScrapSet {
// Stand-ins (Q5 flagged until include/ has these).
struct Node {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node* f18;   // +0x18
};

struct LocalA {
    void* f0;
    void* f8;
};

struct LocalS {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry_hkbNode_PreviousValueInvokedDetect(Cls*, Node*, int*, LocalA*, void*, void*, LocalS*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls*, int);

bool BSTBTreePolicy_InsertEntry_hkbNode_BSTScrapSet(Cls* self, Node** arpNode, void* arKey, void* arValue, uint64_t arPreviousValue, bool abRequireUnique)
{
    Node* cur = *arpNode;
    LocalA accum;
    accum.f8 = 0;
    int status = 0;
    LocalS pvhid;
    pvhid.f0 = arPreviousValue;
    pvhid.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry_hkbNode_PreviousValueInvokedDetect(self, cur, &status, &accum, arKey, arValue, &pvhid, abRequireUnique);
    if (status != 0) {
        Node* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = accum.f0;
        n->f38 = accum.f8;
        *arpNode = n;
    }
    self->f8 += pvhid.f8;
    return ok;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_hkbNode_BSTScrapSet

// @f4 0x141709b20  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_hkbNode {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_hkbNode_BSTScrapSet(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_hkbNode(Pool* pool, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_hkbNode_BSTScrapSet(pool, &pool->root, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_hkbNode

// @f4 0x141709bc0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_hkRefPtr_hkbBehaviorGraph_ArrayEqualFunctor {
struct Array
{
    uint8_t unknown000[0x8];
    void** entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct Value
{
    void* value;
};

bool IsInArray_hkRefPtr_hkbBehaviorGraph_ArrayEqualFunctor(Array* arArray, Value* arValue)
{
    uint32_t count = arArray->count;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        do
        {
            if (found != -1)
                break;
            void* entry = arArray->entries[index];
            if (arValue->value == entry)
                found = (int)index;
            ++index;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace ns_IsInArray_hkRefPtr_hkbBehaviorGraph_ArrayEqualFunctor

// @f4 0x141709c10  bscore/bstarrayalg.h:310
// src: reasoned (an array of pointers at 0x08, its size at 0x18)
struct PointerList
{
    bool IsInArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator(void* const* item) const;

    uint64_t unk00;
    void**   items; // 0x08
    uint64_t unk10;
    uint32_t size;  // 0x18
};

// Whether the item is in the list.
bool PointerList::IsInArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator(void* const* item) const
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
    {
        if (*item == items[i])
            index = i;
    }
    return index != 0xFFFFFFFF;
}

// @f4 0x141709c60  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BShkbUtils {
// src: symbol map (destructor symbol)
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   // 0x00
};

// One chained hash-map slot with two string handles.  src: reasoned name
struct MapEntry
{
    BSFixedString key;              // 0x00
    BSFixedString value;            // 0x08
    MapEntry* next;       // 0x10
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry* buckets;    // 0x20
};

typedef void (*EntryCallback)(MapEntry* entry, BSFixedString* value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_BShkbUtils(HashMap* map, EntryCallback aFunctor, bool abFreeMemory)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    aFunctor(entry, &entry->value);
                    entry->next = 0;
                    entry->value.~BSFixedString();
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BShkbUtils

// @f4 0x14170a090  bsanimation/BShkbUtils.cpp:416
namespace ns_LinkBehaviorReferencesInternalHelper_BSTSmallArrayHeapAllocator_8 {
// src: PC_PDB_2019 0x14170a090 (graph layout and parameter types)
class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
};

// src: RTTI and the node type checks
class hkbNode : public hkbBindable
{
public:
    enum NodeType
    {
        NODE_TYPE_BEHAVIOR_REFERENCE = 2,
        NODE_TYPE_CLIP = 4,
        NODE_TYPE_STATE_MACHINE = 8
    };

    uint64_t m_userData;
    hkStringPtr m_name;
    uint16_t m_id;
    uint8_t m_cloneState;
    uint8_t m_type;
    uint32_t unknown44;
};

class hkbGenerator : public hkbNode
{
    uint64_t m_nodeInfo;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t m_syncInfo;
    uint64_t unknown80;
};

class hkbBehaviorGraph : public hkbGenerator
{
};

// src: RTTI and PC_PDB_2019 0x1418a9dc0
class hkbBehaviorReferenceGenerator : public hkbGenerator
{
public:
    void setBehavior(hkbBehaviorGraph* behavior);

    hkStringPtr m_behaviorName;
    hkRefPtr<hkbBehaviorGraph> m_behavior;
};

// src: PC_PDB_2019 0x14170a090 (loaded behavior array element)
struct LoadedBehavior
{
    hkRefPtr<hkbBehaviorGraph> behavior;
};

// src: PC_PDB_2019 0x14170a090 (small array specialization)
template <unsigned int Size>
class BSTSmallArrayHeapAllocator
{
protected:
    uint32_t capacityAndFlags;
    union
    {
        void* heapData;
        unsigned char inlineData[Size];
    };

    const void* GetData() const
    {
        return capacityAndFlags >> 31 ? inlineData : heapData;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }

    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->GetData())[index];
    }
};

template <class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    template <class U>
    uint32_t Add(U value);

    template <class U>
    uint32_t Find(const U& value) const
    {
        uint32_t result = UINT32_MAX;
        for (uint32_t index = 0; index < size && result == UINT32_MAX; ++index)
        {
            if (value == static_cast<const T*>(data)[index])
                result = index;
        }
        return result;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 0x141635740 and 0x1416351a0 (traverser member types)

template <class T>
class BSTScrapSet
{
public:
    struct Entry;
};

template <class T, class Allocator, unsigned int BlockSize>
class BSTObjectArena
{
    void* scrapHeap;
    void* firstBlock;
    void* lastBlock;
    void* freeList;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
};

template <class Key, class Value, class Entry, class Allocator, unsigned int BlockSize, unsigned int Flags>
class BSTBTreePolicy
{
    void* root;
    void* scrapHeap;
    void* firstBlock;
    void* lastBlock;
    uint64_t unknown20;
    uint64_t unknown28;
};

namespace BShkbUtils
{
// src: PC_PDB_2019 0x141705c30
class GraphTraverser
{
public:
    GraphTraverser(int flags, hkbNode* root);
    hkbNode* Next();

    BSTObjectArena<hkbNode*, BSTObjectArenaScrapAlloc, 32> pendingNodes;
    BSTBTreePolicy<hkbNode*, hkbNode*, BSTScrapSet<hkbNode*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> visitedNodes;
};
}

// src: PC_PDB_2019 0x141b457e0 (static path string) and the length and character accesses
template <unsigned int Size>
class BSStaticStringT
{
public:
    BSStaticStringT() : text(nullptr), length(0), capacity(0) {}

    unsigned int GetLength() const
    {
        return length == UINT16_MAX ? static_cast<unsigned int>(strlen(text)) : length;
    }

    void SetAt(size_t index, char value)
    {
        if (text && index < GetLength())
            text[index] = value;
    }

    const char* GetCString() const { return text ? text : ""; }

private:
    char buffer[Size];
    char* text;
    uint16_t length;
    uint16_t capacity;
};

typedef BSStaticStringT<260> StaticPath;
void BSTBTreePolicy_dtor_hkbNode(void* policy);
void BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(void* arena);
namespace FilePathUtilities
{
bool SplitPath(const char* input, StaticPath& path, StaticPath& filename);
}

// src: reasoned name for the length covering both names
static inline int MaxNameLength(int left, int right)
{
    return left > right ? left : right;
}

// src: PC_PDB_2019 0x14170a090
void LinkBehaviorReferencesInternalHelper_BSTSmallArrayHeapAllocator_8(
    hkbBehaviorGraph& arRoot, const BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>& arLoadedSubBehaviorA, bool abSetIDs,
    unsigned char ucNodeIDPrefix, BSScrapArray<hkRefPtr<hkbBehaviorGraph>>& arLinkedBehaviorA, unsigned short& usrCount,
    bool abAssignClipGeneratorsAsQuerySingletonC)
{
    BShkbUtils::GraphTraverser traverser(0xc, &arRoot);

    hkbNode* node;
    while ((node = traverser.Next()) != nullptr)
    {
        if (abSetIDs && node->m_type == hkbNode::NODE_TYPE_STATE_MACHINE)
        {
            node->m_id = static_cast<unsigned short>(ucNodeIDPrefix * 0x200 + usrCount);
            ++usrCount;
        }

        if (abAssignClipGeneratorsAsQuerySingletonC && node->m_type == hkbNode::NODE_TYPE_CLIP)
            node->m_userData = 4;

        if (node->m_type == hkbNode::NODE_TYPE_BEHAVIOR_REFERENCE)
        {
            hkbBehaviorReferenceGenerator& reference = static_cast<hkbBehaviorReferenceGenerator&>(*node);
            for (uint32_t index = 0; index < arLoadedSubBehaviorA.GetSize(); ++index)
            {
                if (reference.m_behavior)
                    break;

                StaticPath path;
                StaticPath filename;
                if (FilePathUtilities::SplitPath(reference.m_behaviorName, path, filename) && filename.GetLength())
                {
                    filename.SetAt(static_cast<size_t>(filename.GetLength()) - 1, 'b');
                    if (!arLoadedSubBehaviorA[index].behavior)
                        continue;

                    if (_strnicmp(filename.GetCString(), arLoadedSubBehaviorA[index].behavior->m_name,
                                  MaxNameLength(static_cast<int>(filename.GetLength()),
                                                arLoadedSubBehaviorA[index].behavior->m_name.getLength())) == 0)
                    {
                        reference.m_userData = 1;
                        reference.setBehavior(arLoadedSubBehaviorA[index].behavior);
                        if (arLinkedBehaviorA.Find(arLoadedSubBehaviorA[index].behavior) == UINT32_MAX)
                        {
                            arLinkedBehaviorA.Add(arLoadedSubBehaviorA[index].behavior.val());
                            LinkBehaviorReferencesInternalHelper_BSTSmallArrayHeapAllocator_8(*arLoadedSubBehaviorA[index].behavior.val(), arLoadedSubBehaviorA, abSetIDs,
                                          ucNodeIDPrefix, arLinkedBehaviorA, usrCount,
                                          abAssignClipGeneratorsAsQuerySingletonC);
                        }
                    }
                }
            }
        }
    }
    BSTBTreePolicy_dtor_hkbNode(&traverser.visitedNodes);
    BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(&traverser.pendingNodes);
}
}   // namespace ns_LinkBehaviorReferencesInternalHelper_BSTSmallArrayHeapAllocator_8

// @f4 0x14170a450  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_BSBoneLODSetting {
uint32_t ArrayPartitionRecursive_BSBoneLODSetting(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_BSBoneLODSetting(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_BSBoneLODSetting(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_BSBoneLODSetting(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_BSBoneLODSetting(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_BSBoneLODSetting(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_BSBoneLODSetting

// @f4 0x14170a4d0  bscore/bstarrayalg.inl:107
namespace ns_QuickSort_BSBoneLODSetting_BSTArrayHeapAllocator {
struct BSBoneLODSetting;



template <class T, class Functor, class Allocator>
uint32_t ArrayPartitionRecursive(
    BSTArray<T, Allocator>& arArray,
    const Functor& compare,
    uint32_t lo,
    uint32_t hi);

template <class T, class Functor, class Allocator>
void ArrayQuickSortRecursive(
    BSTArray<T, Allocator>& arArray,
    const Functor& compare,
    uint32_t lo,
    uint32_t hi);

template <class T, class Allocator>
void QuickSort(BSTArray<T, Allocator>& arArray);

// src: PC_PDB_2019 0x14170a4d0
template <>
void QuickSort<BSBoneLODSetting, BSTArrayHeapAllocator>(
    BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>& arArray) {
    const ArrayQuickSortFunctor<BSBoneLODSetting> compare = {};
    const uint32_t count = arArray.size;
    if (count > 1) {
        const uint32_t hi = count - 1;
        if (0 < hi) {
            const uint32_t pivot = ArrayPartitionRecursive(arArray, compare, 0, hi);
            if (pivot > 0) {
                ArrayQuickSortRecursive(arArray, compare, 0, pivot - 1);
            }
            if (pivot < arArray.size - 1) {
                ArrayQuickSortRecursive(arArray, compare, pivot + 1, hi);
            }
        }
    }
}
}   // namespace ns_QuickSort_BSBoneLODSetting_BSTArrayHeapAllocator

// @f4 0x14170a640  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_ushort_hkbStateMachine_NoOpPreviousValueFunctor {
struct ScatterEntry {
    uint16_t key;
    uint64_t value;
    ScatterEntry* next;

    void Set(const uint16_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_hkbStateMachine(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint16_t* key, const uint64_t* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint16_t* aKey, const uint64_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_hkbStateMachine(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ushort_hkbStateMachine_NoOpPreviousValueFunctor

// @f4 0x14170a7b0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_int_NoOpPreviousValueFunctor {
extern "C" {
void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BSFixedString_int(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const uint32_t* value);

struct ScatterEntry {
    FixedStr key;
    uint32_t value;
    ScatterEntry* next;

    ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const uint32_t& newValue) {
        BSFixedString_ctor_2(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_int(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x14170a7b0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const uint32_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_int(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSFixedString_int(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSFixedString_int(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_int_NoOpPreviousValueFunctor

// @f4 0x14170a920  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BShkbUtils {
extern "C" {
void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);
void BSFixedString_operator_assign(FixedStr* dst, const FixedStr* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTScatterTableScrapAllocator(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const FixedStr* value);

struct ScatterEntry {
    FixedStr key;
    FixedStr value;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const FixedStr& newValue) {
        BSFixedString_ctor_2(&key, &newKey);
        BSFixedString_ctor_2(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const FixedStr* value);
};

// src: PC_PDB_2019 0x14170a920
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const FixedStr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    BSFixedString_operator_assign(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTScatterTableScrapAllocator(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTScatterTableScrapAllocator(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbUtils

// @f4 0x14170aa90  bscore/bstbtree.h:280
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_hkbNode_NoOpFunctor {
void BSTBTreePolicy_InsertEntryAtRoot_hkbNode(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl_hkbNode_NoOpFunctor(void* first, void* arKey, void* arValue, void* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_hkbNode(first, arKey, arValue, arPreviousValue, 1);
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_hkbNode_NoOpFunctor

// @f4 0x14170aab0  bscore/bstbtree.h:251
namespace ns_BSTBTreePolicy_SetAtImpl_hkbNode_NoOpFunctor {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_hkbNode(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_hkbNode_NoOpFunctor(Arg* a, Arg* arKey, Arg* arValue, Arg* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_hkbNode(a, arKey, arValue, arPreviousValue, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_hkbNode_NoOpFunctor

// @f4 0x14170aad0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_ushort_hkbStateMachine_BSTScatterTableKernel {
extern "C" void BSCRC32_GenerateCRC_2(void* out, uint32_t value, uint32_t zero);
extern "C" bool BSTScatterTableKernel_SetAt_ushort_hkbStateMachine_NoOpPreviousValueFunctor(void* self, void* a, uint32_t b, void* c, void* d, void* e);
extern "C" void BSTScatterTableBase_Rehash_hkbStateMachine(void* self);

extern "C" void BSTScatterTableBase_SetAtImpl_ushort_hkbStateMachine_BSTScatterTableKernel(void* self, void* aKey, void* aValue, void* arPreviousValue)
{
    uint32_t local;
    BSCRC32_GenerateCRC_2(&local, *reinterpret_cast<uint16_t*>(aKey), 0);
    uint32_t r14d = local;
    while (!BSTScatterTableKernel_SetAt_ushort_hkbStateMachine_NoOpPreviousValueFunctor(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20), r14d, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_hkbStateMachine(self);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ushort_hkbStateMachine_BSTScatterTableKernel

// @f4 0x14170ab60  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_int_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BSFixedString_int(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_int_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_int_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_int_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSFixedString_int(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_int_BSTScatterTableKernel

// @f4 0x14170abf0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSTScatterTableScrapAllocator_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BShkbUtils(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_BSTScatterTableScrapAllocator_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbUtils(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSTScatterTableScrapAllocator_BSTScatterTableKernel

// @f4 0x14170acb0  Havok/common/base/container/array/hkArrayUtil.inl:33
class hkbEventProperty {
public:
  int m_id;
  hkbEventPayload *m_payload;
  __forceinline void setPayload(hkbEventPayload *p) {
    if (p)
      p->addReference();
    if (m_payload)
      m_payload->removeReference();
    m_payload = p;
  }
  __forceinline hkbEventProperty(const hkbEventProperty &o) throw() : m_id(o.m_id), m_payload(0) { setPayload(o.m_payload); }
};
struct hkbAnimationBindingWithTriggers {
  struct Trigger {
    float m_localTime;
    hkbEventProperty m_event;
    __forceinline Trigger(const Trigger &o) throw() : m_localTime(o.m_localTime), m_event(o.m_event) {}
  };
};

// src: PC_PDB_2019 0x14170acb0
void hkArrayUtil_constructWithCopy_hkbAnimationBindingWithTriggers_Trigger(hkbAnimationBindingWithTriggers::Trigger *t, int n, const hkbAnimationBindingWithTriggers::Trigger &tcopy) {
  hkArrayUtil::constructWithCopy(t, n, tcopy, hkTrait::TypeIsClass());
}

// @f4 0x14170add0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkbStateMachine_ProspectiveTransitionInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct ProspectiveTransitionInfo { uint64_t d[2]; };

ProspectiveTransitionInfo* hkAllocateStack_hkbStateMachine_ProspectiveTransitionInfo(int n) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((n * (int)sizeof(ProspectiveTransitionInfo)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (ProspectiveTransitionInfo*)cur;
    }
    return (ProspectiveTransitionInfo*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hkbStateMachine_ProspectiveTransitionInfo

// @f4 0x14170ae20  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkbStateMachine_ProspectiveTransitionInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The TLS slot holding this thread's scrap heap.  src: reasoned name
extern unsigned long hkMemoryRouter_s_memoryRouter;

// A per-thread bump allocator: blocks grow up from base; top is the next free byte.  src: reasoned name
struct ScrapHeap {
    char pad0[0x10];
    int limit;
    char pad14[0x4];
    char* top;
    char pad20[0x8];
    char* base;
};

void hkLifoAllocator_slowBlockFree(ScrapHeap* heap, void* block, int size);

// An entry of 0x10 bytes.  src: reasoned name
struct ProspectiveTransitionInfo {
    char data[0x10];
};

// Frees a block of count entries: pops it off the scrap heap when it is the last block, else hands it back.
void hkDeallocateStack_hkbStateMachine_ProspectiveTransitionInfo(ProspectiveTransitionInfo* ptr, int n)
{
    int size = (n * (int)sizeof(ProspectiveTransitionInfo) + 0x7f) & ~0x7f;
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (size + 0xf) & ~0xf;
    if (size <= heap->limit && (char*)ptr + aligned == heap->top && heap->base != (char*)ptr)
        heap->top = (char*)ptr;
    else
        hkLifoAllocator_slowBlockFree(heap, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbStateMachine_ProspectiveTransitionInfo

// @f4 0x14170afb0  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_hkbNode_BSTScrapSet {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_hkbNode_BSTScrapSet(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_hkbNode_BSTScrapSet

// @f4 0x14170b000  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_hkbNode_BSTScrapSet {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_hkbNode_BSTScrapSet(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTreePolicy_ctor_hkbNode_BSTScrapSet

// @f4 0x14170b050  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_BSFixedString_BSFixedString_ctor_uint {
void BSTScatterTableBase_ctor_BSFixedString_BSTScatterTableScrapAllocator_uint(void* apThis);

void* BSTDefaultScrapScatterTable_BSFixedString_BSFixedString_ctor_uint(void* apThis)
{
	BSTScatterTableBase_ctor_BSFixedString_BSTScatterTableScrapAllocator_uint(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BSFixedString_BSFixedString_ctor_uint

// @f4 0x14170b070  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BShkbUtils {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_BShkbUtils(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_BShkbUtils

// @f4 0x14170b0c0  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_BSFixedString_BSTDefaultScrapScatterTable_uint {
void BSTScatterTableBase_ctor_BSFixedString_BSTScatterTableScrapAllocator_uint(void*);

void* BSTHashMapBase_ctor_BSFixedString_BSTDefaultScrapScatterTable_uint(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_BSTScatterTableScrapAllocator_uint(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_BSTDefaultScrapScatterTable_uint

// @f4 0x14170b0e0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x14170b120  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_int {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_int(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_int

// @f4 0x14170b160  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BSResourceAssetLoader {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BSResourceAssetLoader(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BSResourceAssetLoader

// @f4 0x14170b1a0  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSTScatterTableScrapAllocator_uint {
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[2];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t auiSize)
    : capacity(CalcPow2Cap(auiSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage),
      lastFreeIndex(capacity)
{
    storage.entries = auiSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (auiSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSTScatterTableScrapAllocator_uint

// @f4 0x14170b2b0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_int_ctor {
extern void* BSFixedString_ctor_2(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8(uint8_t* fields, const uintptr_t* aKey, const uint32_t* aValue) {
    BSFixedString_ctor_2(fields, aKey);
    *reinterpret_cast<uint32_t*>(fields + 8) = *aValue;
    return fields;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_int_ctor

// @f4 0x14170b300  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BSFixedString_int {
extern void* BSFixedString_ctor_2(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8WithOwner(uint8_t* fields, const void* apNext, const uintptr_t* aKey, const uint32_t* aValue) {
    BSFixedString_ctor_2(fields, aKey);
    *reinterpret_cast<uint32_t*>(fields + 8) = *aValue;
    *reinterpret_cast<const void**>(fields + 16) = apNext;
    return fields;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSFixedString_int

// @f4 0x14170b390  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BSFixedString(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BSFixedString

// @f4 0x14170b3d0  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_BSFixedString_BSFixedString_ctor_uint {
void BSTScatterTableBase_ctor_BSFixedString_BSTScatterTableScrapAllocator_uint(void*);

void* BSTScrapHashMap_BSFixedString_BSFixedString_ctor_uint(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_BSTScatterTableScrapAllocator_uint(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSFixedString_ctor_uint

// @f4 0x14170b3f0  bscore/bstscrapset.h:48
namespace ns_BSTScrapSet_hkbNode_ctor_BShkbUtils {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_hkbNode_ctor_BShkbUtils(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTScrapSet_hkbNode_ctor_BShkbUtils

// @f4 0x14170b460  bscore/bsttuple.h:31
namespace ns_BSTTuple_BSFixedString_int_ctor_BShkbUtils {
void BSFixedString_ctor_2(void*, void*);

void* BSTTuple_BSFixedString_int_ctor_BShkbUtils(void* apArg1, void* arOtherPair)
{
    BSFixedString_ctor_2(apArg1, arOtherPair);
    int32_t value = *(int32_t*)((uint8_t*)arOtherPair + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_BSTTuple_BSFixedString_int_ctor_BShkbUtils

// @f4 0x14170b490  bscore/bsttuple.h:29
void BSFixedString_ctor(void* apThis);

void* BSTTuple_BSFixedString_int_ctor_BShkbUtils_2(void* apThis)
{
	BSFixedString_ctor(apThis);
	return apThis;
}

// @f4 0x14170b4b0  bscore/bsttuple.h:30
namespace ns_BSTTuple_BSFixedString_float_ctor_BShkbUtils {
extern void* BSFixedString_ctor_2(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8(uint8_t* fields, const uintptr_t* arFirst, const uint32_t* arSecond) {
    BSFixedString_ctor_2(fields, arFirst);
    *reinterpret_cast<uint32_t*>(fields + 8) = *arSecond;
    return fields;
}
}   // namespace ns_BSTTuple_BSFixedString_float_ctor_BShkbUtils

// @f4 0x14170b530  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkbStateMachine_ProspectiveTransitionInfo_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// src: RTTI (class key)
class hkbStateMachine {
public:
    // class key unknown (no RTTI)
    struct ProspectiveTransitionInfo {
        uint8_t data[0x10];  // src: reasoned (the size the code uses)
    };
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkbStateMachine::ProspectiveTransitionInfo>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkbStateMachine::ProspectiveTransitionInfo>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hkbStateMachine_ProspectiveTransitionInfo_ctor

// @f4 0x14170b6c0  bsanimation/BShkbUtils.cpp:126
namespace ns_BSResourceAssetLoader_ctor_BSTArray {
extern const void* const BSResourceAssetLoader_vftable[];

struct Base {
    uint64_t unk00;
};

struct Bucket {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

void BSTObjectArenaScrapAllocBase_ctor(Base* base, void* arg);
void MemoryManager_AutoScrapBuffer_ctor_uint64(void* out, uint32_t size, uint32_t elementSize);

struct BSResourceAssetLoader {
    const void* dispatch;
    uint32_t flags;
    uint32_t unk0c;
    Base base;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    uint32_t count;
    uint32_t unk4c;
    Bucket* buckets;
    void* unk58;
    void* unk60;
    void* unk68;
    uint8_t mode;
    uint8_t mode_hi;
    uint8_t initialized;
};

BSResourceAssetLoader* BSResourceAssetLoader_ctor_BSTArray(BSResourceAssetLoader* self, void* arHandleA)
{
    self->flags = 0xffff0001;
    self->dispatch = BSResourceAssetLoader_vftable;
    BSTObjectArenaScrapAllocBase_ctor(&self->base, arHandleA);

    self->unk18 = 0;
    self->unk20 = &self->unk18;
    self->unk28 = 0;
    self->unk30 = 0;
    self->unk38 = 0;
    self->unk40 = 0;
    self->count = 0;
    MemoryManager_AutoScrapBuffer_ctor_uint64(&self->buckets, 0x1000, 8);

    self->unk58 = 0;
    (&self->unk60)[0] = 0;
    Bucket* buckets = self->buckets;
    uint32_t remaining = 0x40;
    self->unk68 = arHandleA;
    self->mode = 0x1; self->mode_hi = 0x0;
    self->initialized = 0;

    for (uint32_t i = 0; i < remaining; ++i) {
        buckets->unk00 = 0;
        buckets->unk08 = 0;
        buckets->unk10 = 0;
        ++buckets;
        buckets[-1].unk18 = 0;
        buckets[-1].unk20 = 0;
        buckets[-1].unk28 = 0;
        buckets[-1].unk30 = 0;
        buckets[-1].unk38 = 0;
    }

    return self;
}
}   // namespace ns_BSResourceAssetLoader_ctor_BSTArray

// @f4 0x14170b790  bsanimation/BShkbUtils.cpp:120
namespace ns_BSResourceAssetLoader_ctor_bool {
extern const void* const BSResourceAssetLoader_vftable[];

struct Base;
void BSTObjectArenaScrapAllocBase_ctor(Base*, void*);
void MemoryManager_AutoScrapBuffer_ctor_uint64(void* state, uint32_t size, uint32_t alignment);

struct BSResourceAssetLoader
{
    const void* vtable;
    uint32_t m_memSizeAndRefCount;
    uint32_t unk0c;
    uint64_t Arena_pScrapHeap;
    uint64_t Arena_pHead;
    uint64_t* Arena_ppTail;
    uint64_t Arena_pCurr;
    uint64_t Arena_pAvail;
    uint64_t Arena_pCurrAddPos;
    uint64_t Arena_pCurrHeadPos;
    uint32_t Arena_Size;
    uint32_t unk4c;
    uint64_t* entries;
    uint64_t pLastLoaded;
    uint64_t ProjectHandle;
    uint64_t pHandleA;
    uint8_t flag;
    uint8_t unk71;
    uint8_t bFoundLastFile;
};

static inline void StoreHalfword(uint8_t* location, uint16_t value)
{
    *reinterpret_cast<uint16_t*>(location) = value;
}

BSResourceAssetLoader* BSResourceAssetLoader_ctor_bool(BSResourceAssetLoader* self, bool abAttemptPopulateHandles)
{
    self->m_memSizeAndRefCount = 0xffff0001;
    self->vtable = BSResourceAssetLoader_vftable;
    reinterpret_cast<void (*)(void*)>(&BSTObjectArenaScrapAllocBase_ctor)(&self->Arena_pScrapHeap);

    self->Arena_pHead = 0;
    self->Arena_ppTail = &self->Arena_pHead;
    self->Arena_pCurr = 0;
    self->Arena_pAvail = 0;
    self->Arena_pCurrAddPos = 0;
    self->Arena_pCurrHeadPos = 0;
    self->Arena_Size = 0;
    MemoryManager_AutoScrapBuffer_ctor_uint64(&self->entries, 0x1000, 8);

    self->pLastLoaded = 0;
    (&self->ProjectHandle)[0] = 0;
    uint64_t* values = self->entries;
    uint64_t count = 64;
    self->pHandleA = 0;
    self->flag = abAttemptPopulateHandles;
    StoreHalfword(&self->unk71, 0);

    for (; count != 0; --count)
    {
        values[0] = 0;
        values[1] = 0;
        values[2] = 0;
        values += 8;
        values[-5] = 0;
        values[-4] = 0;
        values[-3] = 0;
        values[-2] = 0;
        values[-1] = 0;
    }

    return self;
}
}   // namespace ns_BSResourceAssetLoader_ctor_bool

// @f4 0x14170b890  bsanimation/BShkbUtils.cpp:673
namespace ns_BShkbUtils_CreateStateArrayFunctor_ctor {
struct Node;
struct Source;

// src: reasoned name
struct CreateStateArrayFunctor {
    char unknown000[8];
    Node* Arena_pHead;
    Node** Arena_ppTail;
    void* slots[4];
    uint32_t Arena_Size;
    char unknown03c[4];
    Source* pValueSet;
    int32_t iMaxID;
};

void BSTObjectArenaScrapAllocBase_ctor(CreateStateArrayFunctor* object);

// Sets up the base, an empty list and the source, with no index.
CreateStateArrayFunctor* BShkbUtils_CreateStateArrayFunctor_ctor(CreateStateArrayFunctor* object, Source* apValueSet)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->Arena_pHead = 0;
    object->Arena_ppTail = &object->Arena_pHead;
    object->slots[0] = 0;
    object->slots[1] = 0;
    object->slots[2] = 0;
    object->slots[3] = 0;
    ((uint32_t*)object)[0x38/4] = 0;
    object->pValueSet = apValueSet;
    object->iMaxID = -1;
    return object;
}
}   // namespace ns_BShkbUtils_CreateStateArrayFunctor_ctor

// @f4 0x14170baa0
namespace ns_hkbAnimationBindingWithTriggers_Trigger_ctor {

// Counted pointer to a Havok object.  src: Havok SDK naming
template <class T>
class hkRefPtr {
public:
    hkRefPtr() throw() : m_pntr(0) {}

    __forceinline hkRefPtr& operator=(const hkRefPtr& other)
    {
        T* pntr = other.m_pntr;
        if (pntr) {
            pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = pntr;
        return *this;
    }

    T* m_pntr;
};

// A number and the object it belongs to.
struct NumberedObject {
    NumberedObject(uint32_t value) { number = value; }

    uint32_t number;
    hkRefPtr<hkReferencedObject> object;
};

// A key with a numbered object.
struct KeyedReference {
    KeyedReference(const KeyedReference& other);

    uint32_t key;
    NumberedObject value;
};

// Copies the key and the number and takes a reference on the other's object.
KeyedReference::KeyedReference(const KeyedReference& other) : key(other.key), value(other.value.number)
{
    value.object = other.value.object;
}
}   // namespace ns_hkbAnimationBindingWithTriggers_Trigger_ctor

// @f4 0x14170bb60  bsanimation/bsanimationgraphdata.h:67
namespace ns_AnimationGraphData_WeightedClipData_ctor_BShkbUtils {
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t AnimationGraphData_WeightedClipData_ctor_BShkbUtils(uint64_t self, uint64_t arCopyClip)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arCopyClip);
    *reinterpret_cast<uint64_t*>(self) = value1;
    BSFixedString_ctor_2((self + 8), (arCopyClip + 8));
    BSFixedString_ctor_2(self + 0x10, arCopyClip + 0x10);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arCopyClip + 0x18);
    *reinterpret_cast<uint32_t*>(self + 0x18) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arCopyClip + 0x1c);
    *reinterpret_cast<uint32_t*>(self + 0x1c) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arCopyClip + 0x20);
    *reinterpret_cast<uint32_t*>(self + 0x20) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arCopyClip + 0x24);
    *reinterpret_cast<uint32_t*>(self + 0x24) = value11;
    const uint8_t value13 = *reinterpret_cast<const uint8_t*>(arCopyClip + 0x28);
    *reinterpret_cast<uint8_t*>(self + 0x28) = static_cast<uint8_t>(static_cast<uint32_t>(value13));
    const uint8_t value15 = *reinterpret_cast<const uint8_t*>(arCopyClip + 0x29);
    *reinterpret_cast<uint8_t*>(self + 0x29) = static_cast<uint8_t>(static_cast<uint32_t>(value15));
    const uint8_t value17 = *reinterpret_cast<const uint8_t*>(arCopyClip + 0x2a);
    *reinterpret_cast<uint8_t*>(self + 0x2a) = static_cast<uint8_t>(static_cast<uint32_t>(value17));
    return self;
}
}   // namespace ns_AnimationGraphData_WeightedClipData_ctor_BShkbUtils

// @f4 0x14170bbd0  bsanimation/bsanimationgraphdata.h:52
namespace ns_AnimationGraphData_WeightedClipData_ctor_SubgraphIdentifier {
struct SubgraphIdentifier;
struct WeightedClipData;

struct SubgraphIdentifier
{
    void* __restrict m0; // +0x0
};

struct WeightedClipData
{
    void* ulIdentifier; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    float fPlaybackSpeed; // +0x18
    float fWeight; // +0x1c
    float fMotionWeight; // +0x20
    float fTime; // +0x24
    uint8_t bMirroredAnimation; // +0x28
    unsigned char bClipInvalid; // +0x29
    unsigned char bDynamicallyLoaded; // +0x2a
};

void BSFixedString_ctor_char(void*, void*);

void* AnimationGraphData_WeightedClipData_ctor_SubgraphIdentifier(WeightedClipData* apArg1, const SubgraphIdentifier& arulIdentifier, void* apClipGeneratorName, void* apAnimationFilename, float afPlaybackSpeed, float afWeight, float afMotionWeight, float afTime, bool abMirrored, bool abClipInvalid, bool abDynamicallyLoaded)
{
    apArg1->ulIdentifier = arulIdentifier.m0;
    BSFixedString_ctor_char(&apArg1->m8, apClipGeneratorName);
    BSFixedString_ctor_char(&apArg1->m10, apAnimationFilename);
    apArg1->fPlaybackSpeed = afPlaybackSpeed;
    apArg1->fWeight = afWeight;
    apArg1->bMirroredAnimation = abMirrored;
    apArg1->bClipInvalid = abClipInvalid;
    apArg1->fMotionWeight = afMotionWeight;
    apArg1->fTime = afTime;
    apArg1->bDynamicallyLoaded = abDynamicallyLoaded;
    return apArg1;
}
}   // namespace ns_AnimationGraphData_WeightedClipData_ctor_SubgraphIdentifier

// @f4 0x14170bc80  Havok/behavior/behavior/event/hkbEvent.inl:158
namespace ns_hkbEventProperty_ctor_BShkbUtils {
// A reference-counted object (count in the low 16 bits of +0x08).  src: reasoned name
struct hkbEventPayload
{
    void (**m_pVtable)(void* self);  // 0x00
    uint16_t m_uRefCount;                        // 0x08
    uint16_t m_uFlags;                           // 0x0a
};

// src: reasoned name — increments the reference count.
static inline void AddRef(hkbEventPayload* object)
{
    uint32_t old;
    uint32_t next;
    do
    {
        old = *(uint32_t*)&object->m_uRefCount;
        next = ((old + 1) ^ old) & 0xffffu;
        next ^= old;
    } while ((uint32_t)_InterlockedCompareExchange((long*)&object->m_uRefCount, next, old) != old);
}

// src: reasoned name — decrements the reference count and releases at zero.
static inline void Release(hkbEventPayload* object)
{
    uint32_t old;
    uint32_t next;
    do
    {
        old = *(uint32_t*)&object->m_uRefCount;
        next = ((old - 1) ^ old) & 0xffffu;
        next ^= old;
    } while ((uint32_t)_InterlockedCompareExchange((long*)&object->m_uRefCount, next, old) != old);

    if ((uint16_t)next == 0)
        object->m_pVtable[3](object);
}

// src: reasoned name
struct hkbEventProperty
{
    uint32_t m_id;   // 0x00
    uint8_t m_auGap04[4];
    hkbEventPayload* m_payload;    // 0x08
};

// src: reasoned name — copies the value and its reference.
hkbEventProperty* hkbEventProperty_ctor_BShkbUtils(hkbEventProperty* self, const hkbEventProperty& e)
{
    self->m_id = e.m_id;
    self->m_payload = NULL;

    hkbEventPayload* object = e.m_payload;
    if (object && object->m_uFlags)
        AddRef(object);

    hkbEventPayload* old = self->m_payload;
    if (old && old->m_uFlags)
        Release(old);

    self->m_payload = object;
    return self;
}
}   // namespace ns_hkbEventProperty_ctor_BShkbUtils

// @f4 0x14170bd30  Havok/behavior/behavior/event/hkbEvent.inl:145
namespace ns_hkbEventProperty_ctor_int {
struct hkbEventProperty;

class hkbEventPayload;
struct hkbEventProperty
{
    int m_id; // +0x0
    uint8_t pad4[0x4];
    void* m_payload; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkbEventProperty_ctor_int(hkbEventProperty* apArg1, int id, hkbEventPayload* payload)
{
    apArg1->m_id = id;
    apArg1->m_payload = 0;
    if (payload != 0)
    {
        HkAddReference(payload);
    }
    if (apArg1->m_payload != 0)
    {
        HkRemoveReference(apArg1->m_payload);
    }
    apArg1->m_payload = payload;
    return apArg1;
}
}   // namespace ns_hkbEventProperty_ctor_int

// @f4 0x14170bdf0
namespace ns_BSScrapArray_hkRefPtr_hkbBehaviorGraph_dtor {
void BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSScrapArray_hkRefPtr_hkbBehaviorGraph_dtor(void* apArg1)
{
    BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSScrapArray_hkRefPtr_hkbBehaviorGraph_dtor

// @f4 0x14170be10  bscore/BSTArray.inl:155
namespace ns_BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_dtor {
void BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_dtor(void* apArg1)
{
    BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_dtor

// @f4 0x14170be70  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_int {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    void* str;
    uint64_t val;
    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_int

// @f4 0x14170bf90  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSResourceAssetLoader {
struct DeferredSlot {
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

void BSResource_EntryQueue_Push_BSAnimationDBData(DeferredSlot* slot, void* obj);

struct DeferredMgr {
    uint8_t pad00[0x22700];
    DeferredSlot slots[32];
    volatile uint32_t currentIndex;

    void Push(void* apObj) {
        uint32_t s = currentIndex + (32U - 1U);
        BSResource_EntryQueue_Push_BSAnimationDBData(&slots[static_cast<size_t>(s) & (32U - 1U)], apObj);
    }
};

extern "C" {
extern DeferredMgr* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* obj);

void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
void BSTObjectArenaScrapAllocBase_dtor(void* q);
}

struct Item {
    uint64_t unk00;
    void* obj;
    __forceinline ~Item() {
        void* p = obj;
        if (p) {
            DeferredMgr* mgr = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(p)) {
                mgr->Push(p);
            }
        }
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// src: PC_PDB_2019 0x14170bf90
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BSResourceAssetLoader

// @f4 0x14170c200  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_ProspectiveTransitionInfo {
// Havok memory allocator interface; slot 4 frees a buffer of a known size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 16-byte array element.
struct ProspectiveTransitionInfo
{
    uint64_t data[2];
};

// hkArray<Element16> (hkArrayBase layout: data, size, capacity with the "don't deallocate" flag in the top bit).
struct Element16Array
{
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ProspectiveTransitionInfo* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    void hkArray_dtor_hkbStateMachine();
};

// The container heap allocator (hkContainerHeapAllocator::s_alloc).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Empties the array and returns its buffer to the container heap unless the buffer is not owned.
void Element16Array::hkArray_dtor_hkbStateMachine()
{
    hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(ProspectiveTransitionInfo));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_dtor_ProspectiveTransitionInfo

// @f4 0x14170c330  Havok/common/base/types/hkrefptr.inl:61
// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_hkaAnimation_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}

// @f4 0x14170c390  Havok/common/base/types/hkrefptr.inl:61
// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_hkbStringEventPayload_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}

// @f4 0x14170c420
namespace ns_BSResourceAssetLoader_Entry_dtor {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BSAnimationDBData(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BSAnimationDBData(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[17632];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

struct RHandle {
    uint64_t prefix;
    EntryNode* pEntry;
    ~RHandle();
};

// src: PC_PDB_2019 0x14170c420
RHandle::~RHandle() {
    EntryNode* entry = pEntry;
    if (entry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSResourceAssetLoader_Entry_dtor

// @f4 0x14170c490

// An object holding an hkRefPtr<T> at +0x10.  src: reasoned
struct HavokReferenceOwner {
    void ClearReference();

    uint8_t unk000[0x10];
    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
void HavokReferenceOwner::ClearReference()
{
    if (object)
        object->removeReference();
    object = 0;
}

// @f4 0x14170c530  Havok/behavior/utilities/utils/hkbAssetLoader.h:87
namespace ns_hkbAssetLoader_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkbAssetLoader_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkbAssetLoader_operator_delete

// @f4 0x14170c5c0  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hkaSkeletonMapper_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x14170c650  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbCharacterSetup_operator_assign {
struct HavokClass;
struct StatisticsCollector;

union ReferenceState
{
    long word;
    struct
    {
        uint32_t count : 16;
        uint32_t allocationSize : 16;
    } fields;
};

struct hkReferencedObject
{
    virtual ~hkReferencedObject();
    virtual const HavokClass* GetClassType() const;
    virtual void CalculateContentStatistics(StatisticsCollector* collector) const;
    virtual void DeleteThisReferencedObject() const;

    union
    {
        volatile long word;
        struct
        {
            uint16_t count;
            uint16_t allocationSize;
        } halves;
    } state;

    void AddReference()
    {
        if (!state.halves.allocationSize)
            return;

        ReferenceState previous;
        ReferenceState incremented;
        do
        {
            previous.word = state.word;
            incremented = previous;
            ++incremented.fields.count;
        }
        while (_InterlockedCompareExchange(&state.word, incremented.word, previous.word) != previous.word);
    }

    void RemoveReference()
    {
        if (!state.halves.allocationSize)
            return;

        long previous;
        long decremented;
        do
        {
            previous = state.word;
            decremented = (previous & ~0xffff) | ((previous - 1) & 0xffff);
        }
        while (_InterlockedCompareExchange(&state.word, decremented, previous) != previous);

        if (!static_cast<uint16_t>(decremented))
            DeleteThisReferencedObject();
    }
};

struct HavokReference
{
    hkReferencedObject* object;
    void hkRefPtr_hkbCharacterSetup_operator_assign(hkReferencedObject* replacement);
};

void HavokReference::hkRefPtr_hkbCharacterSetup_operator_assign(hkReferencedObject* e)
{
    if (e)
        e->AddReference();
    hkReferencedObject* previous = object;
    if (previous)
        previous->RemoveReference();
    object = e;
}
}   // namespace ns_hkRefPtr_hkbCharacterSetup_operator_assign

// @f4 0x14170c6e0
namespace ns_BSFlattenedBoneRef_operator_assign {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// A reference-counted pointer and a 32-bit value; BSFlattenedBoneRef_operator_assign is its copy assignment: the pointer as a counted
// assignment written out (new reference taken before the old one is dropped), then the value.
struct PointerWithValuec6e0
{
	NiPointer<NiRefObject> m_object;  // 00
	unsigned int           m_value;   // 08

	PointerWithValuec6e0& BSFlattenedBoneRef_operator_assign(const PointerWithValuec6e0& a_source);
};

PointerWithValuec6e0& PointerWithValuec6e0::BSFlattenedBoneRef_operator_assign(const PointerWithValuec6e0& a_source)
{
	NiRefObject* object = a_source.m_object.m_object;
	NiRefObject* old = m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = a_source.m_value;
	return *this;
}
}   // namespace ns_BSFlattenedBoneRef_operator_assign

// @f4 0x14170c7a0  Havok/behavior/behavior/event/hkbEvent.inl:174

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    // Starts empty.
    LocalHkRefPtr() : object(0) {}
    // Takes the new reference, drops the old one.
    __forceinline LocalHkRefPtr& operator=(hkReferencedObject* pointer)
    {
        if (pointer)
            pointer->addReference();
        if (object)
            object->removeReference();
        object = pointer;
        return *this;
    }
    hkReferencedObject* object;
};

// A value with a reference-counted Havok object.  src: reasoned
struct HavokValueReference {
    void Assign(const HavokValueReference& other);

    int32_t value;
    LocalHkRefPtr object;
};

// src: reasoned (assignment: copies the value and the reference)
void HavokValueReference::Assign(const HavokValueReference& other)
{
    value = other.value;
    object = other.object.object;
}

// @f4 0x14170c8d0  Havok/common/base/container/string/hkStringPtr.inl:35
namespace ns_hkStringPtr_operator_ne {
namespace hkString
{
    int strCmp(const char* a, const char* b);
}

// src: PC_PDB_2019 0x14170c8d0
class hkStringPtr
{
public:
    unsigned int operator!=(const char* cptr) const;

private:
    const char* m_stringAndFlag;

    const char* cString() const
    {
        return (const char*)((uintptr_t)m_stringAndFlag & ~(uintptr_t)1);
    }

    int compareTo(const char* rhs) const
    {
        const char* lhs = cString();
        if (lhs && rhs)
            return hkString::strCmp(lhs, rhs);
        if (lhs)
            return 1;
        if (rhs)
            return -1;
        return 0;
    }
};

unsigned int hkStringPtr::operator!=(const char* cptr) const
{
    return compareTo(cptr) != 0;
}
}   // namespace ns_hkStringPtr_operator_ne

// @f4 0x14170cc00  bsanimation/BShkbUtils.cpp:2480
// src: reasoned; a form whose type byte (+0x43) is checked against 0x49 before calling vtable slot 14
class Form {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    char unk08[0x3b];
    unsigned char type;  // 43
};

// src: reasoned; calls slot 14 on forms of type 0x49, always returns true (a visitor). Name unknown.
bool CompileExpressionFunctor_operator_call_hkbModifier(void* unused0, void* unused1, Form* form)
{
    if (form->type == 0x49) {
        form->Slot14();
    }
    return true;
}

// @f4 0x14170cc20  bsanimation/BShkbUtils.cpp:2450
namespace ns_CompileExpressionFunctor_operator_call_hkbStateMachine {
extern "C" uint8_t BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern "C" uint8_t BSTArrayBase_IAllocatorFunctor_vftable;

struct Trailer
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

class hkbBehaviorGraph;

struct CapView
{
    volatile uint32_t cap;
};

struct SourceItem
{
    uint8_t unk00[0x50];
    Trailer* unk50;
    void* unk58;
    uint8_t unk60[8];
    volatile uint32_t unk68;
};

struct Source
{
    uint8_t unk00[0xd0];
    SourceItem** items;
    int32_t count;
    Trailer* trailer;
};

struct Meta
{
    uint8_t unk00[8];
    uint16_t unk08;
};

struct Owner
{
    uint8_t unk00[8];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Entry
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint16_t unk14;
};

struct Functor
{
    void* vtable;
    Owner* allocator;
};

extern "C" void hkbBehaviorLinkingUtils_compileExpressionConditions(hkbContext* context, void* data);
extern "C" void BSTArrayBase_SetAllocSize(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor,
                              uint32_t capacity, uint32_t count, uint32_t itemSize);
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor,
                                  uint32_t capacity, uint32_t itemSize);

// src: PC_PDB_2019 0x14170cc20
bool CompileExpressionFunctor_operator_call_hkbStateMachine(void* unused, hkbContext* arContext, Source* arStateMachine,
                   Meta* arRecursionParams, Owner* arNodesToRecurse)
{
    int32_t count = arStateMachine->count;
    void* contextValue = arContext->m_behavior;
    uint32_t capacity = arNodesToRecurse->allocator.capacity;

    Functor functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = arNodesToRecurse;
    BSTArrayBase_SetAllocSize(&arNodesToRecurse->base, reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                  capacity, static_cast<uint32_t>(count), 0x18);

    int64_t index = 0;
    for (; index < static_cast<int64_t>(count); ++index)
    {
        SourceItem* item = arStateMachine->items[index];
        Trailer* first = item->unk50;
        void* second = item->unk58;
        if (first)
            hkbBehaviorLinkingUtils_compileExpressionConditions(arContext, &first->unk10);
        if (second)
        {
            CapView* capView = (CapView*)&arNodesToRecurse->allocator.capacity;
            uint32_t itemCapacity = capView->cap;
            uint16_t code = arRecursionParams->unk08;
            uint32_t field = item->unk68;
            functor.allocator = arNodesToRecurse;
            functor.vtable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            uint32_t slot = BSTArrayBase_AddUninitialized(&arNodesToRecurse->base,
                reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), itemCapacity, 0x18);
            functor.vtable = &BSTArrayBase_IAllocatorFunctor_vftable;
            if (slot != 0xffffffff)
            {
                Entry* entry = static_cast<Entry*>(arNodesToRecurse->allocator.data) + slot;
                if (entry)
                {
                    entry->unk00 = second;
                    entry->unk10 = field;
                    entry->unk08 = contextValue;
                    entry->unk14 = code;
                }
            }
        }
    }

    Trailer* tail = arStateMachine->trailer;
    void* pending = 0;
    if (tail)
        pending = &tail->unk10;
    if (pending)
        hkbBehaviorLinkingUtils_compileExpressionConditions(arContext, pending);
    return true;
}
}   // namespace ns_CompileExpressionFunctor_operator_call_hkbStateMachine

// @f4 0x14170cee0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_BSFixedString_int_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x14170cf40
// hkRefPtr_hkbBehaviorGraph_scalar_deleting_dtor: clears a 16-bit-counted resource pointer (dropping its reference, deleting the
// resource with the last one) and returns the pointer holder.

struct Ref16Resource
{
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void DeleteThis();

    long refWord;
};

struct Ref16Ptr
{
    Ref16Ptr* hkRefPtr_hkbBehaviorGraph_scalar_deleting_dtor();

    Ref16Resource* ptr;
};

Ref16Ptr* Ref16Ptr::hkRefPtr_hkbBehaviorGraph_scalar_deleting_dtor()
{
    Ref16Resource* resource = ptr;
    if (resource && reinterpret_cast<unsigned short*>(&resource->refWord)[1] != 0) {
        long oldValue;
        long newValue;
        do {
            oldValue = resource->refWord;
            newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
        } while (_InterlockedCompareExchange(&resource->refWord, newValue, oldValue) != oldValue);
        if (static_cast<unsigned short>(newValue) == 0) {
            resource->DeleteThis();
        }
    }
    ptr = 0;
    return this;
}

// @f4 0x14170cfb0
namespace ns_BSResourceAssetLoader_scalar_deleting_dtor {
void BSResourceAssetLoader_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSResourceAssetLoader; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSResourceAssetLoader(void* object, uint32_t flags) {
    BSResourceAssetLoader_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 120 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSResourceAssetLoader_scalar_deleting_dtor

// @f4 0x14170d010
namespace ns_ClipAddingFunctor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVGraphInspectionFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class GraphInspectionFunctor {
    public:
        virtual ~GraphInspectionFunctor() {}
    };
}

// src: RTTI (.?AVClipAddingFunctor@?A0xd280367f@@; in an anonymous namespace in the original)
class ClipAddingFunctor : public BShkbUtils::GraphInspectionFunctor {
public:
    virtual ~ClipAddingFunctor() {}
};

// src: RTTI (slot 0 of ClipAddingFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ClipAddingFunctor* object, unsigned int flags)
{
    object->ClipAddingFunctor::~ClipAddingFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ClipAddingFunctor_scalar_deleting_dtor

// @f4 0x14170d060
namespace ns_CompileExpressionFunctor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVGraphInspectionFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class GraphInspectionFunctor {
    public:
        virtual ~GraphInspectionFunctor() {}
    };
}

// src: RTTI (.?AVCompileExpressionFunctor@?A0xd280367f@@; in an anonymous namespace in the original)
class CompileExpressionFunctor : public BShkbUtils::GraphInspectionFunctor {
public:
    virtual ~CompileExpressionFunctor() {}
};

// src: RTTI (slot 0 of CompileExpressionFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CompileExpressionFunctor* object, unsigned int flags)
{
    object->CompileExpressionFunctor::~CompileExpressionFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CompileExpressionFunctor_scalar_deleting_dtor

// @f4 0x14170d0b0
namespace ns_BSResourceAssetLoader_Entry_scalar_deleting_dtor {

namespace BShkbHkxDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase
    {
    };

    template <class Traits> class EntryDB;

    template <class Traits, class DB> struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class CArgs> class Entry : public EntryBase
    {
    };

    template <class EntryT> struct EntryQueue
    {
        void Push(EntryT* apEntry);

        unsigned int Lock;
        EntryT* pHead;
        EntryT** ppTail;
    };

    template <class EntryT, unsigned int BUCKETS> struct EntryBucketQueue
    {
        EntryQueue<EntryT> Buckets[BUCKETS];
        volatile unsigned int uiStep;

        void Push(EntryT* apEntry)
        {
            unsigned int s = uiStep + (BUCKETS - 1U);
            Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
        }
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* pEntry);
    };

    typedef Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs> AnimationEntry;

    template <class Traits> class EntryDB
    {
    public:
        unsigned long long unk0000[0x44e0];

        EntryBucketQueue<AnimationEntry, 32> ReleaseQueue;
    };
}

class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void Deallocate(void* apObject, bool abFlag);

    static void Free(void* apObject, bool abFlag)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(apObject, abFlag);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* auiInitFence);
};

extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

namespace
{
    class BSResourceAssetLoader
    {
    public:
        class Entry
        {
        public:
            void* pUnk00;
            BSResource::AnimationEntry* pEntry;

            void* BSResourceAssetLoader_Entry_scalar_deleting_dtor(unsigned int uiFlags);
        };
    };
}

// src: PC_PDB_2019 0x14170d0b0
void* BSResourceAssetLoader::Entry::BSResourceAssetLoader_Entry_scalar_deleting_dtor(unsigned int uiFlags)
{
    BSResource::AnimationEntry* pResource = pEntry;
    if (pResource)
    {
        BSResource::EntryDB<BShkbHkxDB::DBTraits>* pDatabase = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pResource))
        {
            pDatabase->ReleaseQueue.Push(pResource);
        }
    }

    if (uiFlags & 1)
    {
        MemoryManager::Free(this, false);
    }

    return this;
}
}   // namespace ns_BSResourceAssetLoader_Entry_scalar_deleting_dtor

// @f4 0x14170d160
namespace ns_hkbAssetLoader_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbAssetLoader_scalar_deleting_dtor

// @f4 0x14170d1c0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Add {
void** BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Add(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Reserve(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x14170d1f0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_BSFixedString_int {
extern "C" void* BSTObjectArena_Reserve_int(void* self);
extern "C" void BSFixedString_ctor_2(void* dst, void* src);

struct Cls {
    uint8_t unk00[0x38];
    uint32_t count;
};

struct Cls_arg {
    uint8_t unk00[8];
    uint32_t field08;
};

extern "C" uint32_t BSTObjectArena_Add_BSFixedString_int(Cls* self, Cls_arg* arElem)
{
    void* obj = BSTObjectArena_Reserve_int(self);
    if (obj != nullptr) {
        BSFixedString_ctor_2(obj, arElem);
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = arElem->field08;
    }
    return self->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSFixedString_int

// @f4 0x14170d240  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Add {
uint64_t BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Reserve();
uint64_t LoadedBehavior_ctor_BSLoadedBehavior_2(uint64_t, uint64_t);

uint32_t BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Add(uint64_t self, uint64_t arElem)
{
    const uint64_t callResult1 = BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Reserve();
    if (callResult1 == 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0x38);
        return (value2 - 1);
    }
    LoadedBehavior_ctor_BSLoadedBehavior_2(callResult1, arElem);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(self + 0x38);
    return (value3 - 1);
}
}   // namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x14170d280  bscore/BSTObjectArena.h:176
// A 0x20-byte record of four pointer-sized fields.
struct StateMachineActivated
{
    void* fields[4];
};

// Pool of records; the live count sits at 0x38.
struct RecordPool
{
    uint8_t header[0x38];
    int count;  // 0x38

    StateMachineActivated* BSTObjectArena_Reserve_StateMachineActivated();
    int BSTObjectArena_Add_StateMachineActivated(const StateMachineActivated* record);
};

// Adds a copy of the record and returns its index.
int RecordPool::BSTObjectArena_Add_StateMachineActivated(const StateMachineActivated* record)
{
    StateMachineActivated* slot = BSTObjectArena_Reserve_StateMachineActivated();
    if (slot)
        new (slot) StateMachineActivated(*record);
    return count - 1;
}

// @f4 0x14170d2d0  bscore/BSTObjectArena.h:185
namespace ns_BSTObjectArena_Add_AnimationGraphData {
uint64_t BSTObjectArena_Reserve_AnimationGraphData();
uint64_t AnimationGraphData_WeightedClipData_ctor_BShkbUtils(uint64_t, uint64_t);

uint32_t BSTObjectArena_Add_AnimationGraphData(uint64_t self, uint64_t amValue)
{
    const uint64_t callResult1 = BSTObjectArena_Reserve_AnimationGraphData();
    if (callResult1 == 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0x38);
        return (value2 - 1);
    }
    AnimationGraphData_WeightedClipData_ctor_BShkbUtils(callResult1, amValue);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(self + 0x38);
    return (value3 - 1);
}
}   // namespace ns_BSTObjectArena_Add_AnimationGraphData

// @f4 0x14170d3f0  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_hkbNode {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_hkbNode(Output* output, SourceTable* apNode, uint32_t auiIndex)
{
    memcpy_s(output, 8, &apNode->unknown000[auiIndex], 8);
    output->unknown008 = apNode->unknown030[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_hkbNode

// @f4 0x14170d440  bscore/BSTObjectArena.h:160
namespace ns_BSTObjectArena_Allocate_BSResourceAssetLoader {
uint64_t BSTObjectArena_Reserve_BSResourceAssetLoader();

uint64_t BSTObjectArena_Allocate_BSResourceAssetLoader()
{
    const uint64_t callResult1 = BSTObjectArena_Reserve_BSResourceAssetLoader();
    if (!(callResult1 == 0)) {
        *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = 0;
        return callResult1;
    }
    return callResult1;
}
}   // namespace ns_BSTObjectArena_Allocate_BSResourceAssetLoader

// @f4 0x14170d460  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_hkbStateMachine {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_hkbStateMachine(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_hkbStateMachine

// @f4 0x14170d4b0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedString_int {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSFixedString_int(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedString_int

// @f4 0x14170d520  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_int {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_Begin_int();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_Begin_int() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_Begin_int

// @f4 0x14170d590  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_BSResourceAssetLoader {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_Begin_BSResourceAssetLoader();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_Begin_BSResourceAssetLoader() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_Begin_BSResourceAssetLoader

// @f4 0x14170d600  bsanimation/BShkbUtils.cpp:701
namespace ns_BShkbUtils_CreateStateArrayFunctor_Begin {
struct Pair
{
    uint64_t first;
    uint64_t second;
    Pair(uint64_t a, uint64_t b) : first(a), second(b) {}
    Pair(const Pair& o) : first(o.first), second(o.second) {}
};

struct Owner
{
    char pad[0x200];
    uint64_t limit;
};

struct CreateStateArrayFunctor
{
    char pad0[8];
    uint64_t Arena_pHead;
    char pad1[0x18 - 0x10];
    Owner* owner;
    char pad2[0x28 - 0x20];
    uint64_t Arena_pCurrAddPos;
    uint64_t Arena_pCurrHeadPos;

    uint64_t Resolve() const
    {
        uint64_t r = Arena_pCurrAddPos;
        if (owner)
        {
            const uint64_t* lim = &owner->limit;
            if (r >= (uint64_t)lim)
            {
                uint64_t v = *lim;
                if (v)
                    r = v;
            }
        }
        return r;
    }

    Pair BShkbUtils_CreateStateArrayFunctor_Begin();
};

Pair CreateStateArrayFunctor::BShkbUtils_CreateStateArrayFunctor_Begin()
{
    return Arena_pCurrHeadPos == Arena_pCurrAddPos ? Pair(Resolve(), 0) : Pair(Arena_pHead ? Arena_pCurrHeadPos : 0, Arena_pHead);
}
}   // namespace ns_BShkbUtils_CreateStateArrayFunctor_Begin

// @f4 0x14170d6a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_Clear {
// A reference-counted Havok object referenced by hkRefPtr. src: PDB 1.10.155
struct hkbBehaviorGraphRef {
    void** vtable;                 // +0
    long references;               // +8, packed: low word = refcount, high word = allocated size
};

// A single smart pointer slot in the array. src: PDB 1.10.155
typedef hkbBehaviorGraphRef* hkRefPtr_hkbBehaviorGraph;

// Lowers only the 16-bit reference count, leaving the allocated size intact.
static inline long StepRefCount(long value)
{
    return (value & 0xFFFF0000u) | ((value - 1) & 0xFFFFu);
}

// Stand-in for BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator>.
// src: PC_PDB_2019 0x14170d6a0
class BSTArrayScrapArray {
public:
    char pad0[8];
    hkRefPtr_hkbBehaviorGraph* pBuffer;   // +8
    char pad1[0x8];
    uint32_t size;                        // +0x18 (BSTArrayBase)
};

// BSScrapArrayAllocator::Deallocate. src: call graph
extern "C" void BSScrapArrayAllocator_Deallocate(BSTArrayScrapArray* p);

void BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_Clear(BSTArrayScrapArray* p, bool abFreeMemory)  // src: PC_PDB_2019 0x14170d6a0
{
    hkRefPtr_hkbBehaviorGraph* pBuffer = p->pBuffer;
    if (pBuffer != nullptr) {
        uint32_t iSize = p->size;
        if (iSize != 0) {
            uint64_t i;
            for (i = iSize; i != 0; --i) {
                hkbBehaviorGraphRef* pElem = *pBuffer;
                if (pElem != nullptr && *(uint16_t*)((char*)pElem + 0xa) != 0) {
                    long oldRefs;
                    long newRefs;
                    do {
                        oldRefs = pElem->references;
                        newRefs = StepRefCount(oldRefs);
                    } while (_InterlockedCompareExchange(
                                 &pElem->references, newRefs, oldRefs) != oldRefs);
                    if ((uint16_t)newRefs == 0) {
                        ((void (*)(hkbBehaviorGraphRef*))pElem->vtable[3])(pElem);
                    }
                }
                *pBuffer++ = nullptr;
            }
        }
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(p);
        }
        p->size = 0;
    }
}
}   // namespace ns_BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_Clear

// @f4 0x14170d750  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_int {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    uint64_t a;
    uint64_t b;
    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys queued string items and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_int

// @f4 0x14170d8a0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSResourceAssetLoader {
// The real name is BSTObjectArena<`anonymous namespace'::BSResourceAssetLoader::Entry,BSTObjectArenaScrapAlloc,32>::Clear,
// but the element type lives in an anonymous namespace, so this stand-in is spelled with a placeholder name.
struct EntryQueue { char Storage[24]; };

void BSResource_EntryQueue_Push_BSAnimationDBData(EntryQueue* apQueue, EntryBase* apEntry);
struct EntryQueueSet {
    char Pad[0x22700];
    EntryQueue aQueues[32];
    volatile unsigned int uiIndex;
    void Push(EntryBase* apEntry) {
        unsigned int s = uiIndex + (32U - 1U);
        BSResource_EntryQueue_Push_BSAnimationDBData(&aQueues[static_cast<size_t>(s) & (32U - 1U)], apEntry);
    }
};


struct AssetLoaderEntry {
    void* pOwner;
    EntryBase* pEntry;
};

struct ArenaPage {
    char Data[0x200];
    ArenaPage* pNext;
};

extern EntryQueueSet* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase* apEntry);


class AssetEntryArena : public BSTObjectArenaScrapAlloc {
public:
    ArenaPage* pHead;
    ArenaPage** ppTail;
    ArenaPage* pCurr;
    ArenaPage* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    void ReleasePage(ArenaPage* apPage, bool abFreeMemory)
    {
        if (abFreeMemory) {
            Deallocate(apPage);
        } else {
            apPage->pNext = pAvail;
            pAvail = pHead;
        }
    }

    // BSTObjectArena_Clear_BSResourceAssetLoader
    void Clear(bool abFreeMemory);
};

void AssetEntryArena::Clear(bool abFreeMemory)
{
    while (Size) {
        AssetLoaderEntry* pItem = (AssetLoaderEntry*)pCurrHeadPos;
        EntryBase* pEntry = pItem->pEntry;
        if (pEntry) {
            EntryQueueSet* pSet = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry)) {
                pSet->Push(pEntry);
            }
        }
        pCurrHeadPos += sizeof(AssetLoaderEntry);
        ArenaPage* pPage = pHead;
        if (pCurrHeadPos >= (char*)pPage + 0x200) {
            ArenaPage* pNext = pPage->pNext;
            if (pPage == pCurr) {
                pCurrAddPos = 0;
                pCurrHeadPos = 0;
                ppTail = &pHead;
                pCurr = 0;
            } else {
                pCurrHeadPos = (char*)pNext;
            }
            ReleasePage(pPage, abFreeMemory);
            pHead = pNext;
        }
        --Size;
    }
    while (pHead) {
        ArenaPage* pNext = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = (char*)pNext;
        }
        ReleasePage(pHead, abFreeMemory);
        pHead = pNext;
    }
    pCurr = 0;
    pCurrAddPos = 0;
    pCurrHeadPos = 0;
    ppTail = &pHead;
    if (abFreeMemory) {
        while (pAvail) {
            ArenaPage* pNext = pAvail->pNext;
            Deallocate(pAvail);
            pAvail = pNext;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSResourceAssetLoader

// @f4 0x14170da30  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_int {
// A 16-byte entry whose two reference-tracked pointers are released by the
// engine's reference helper.  src: reasoned (release helper only reads the
// first pointer and never advances past the entry).
struct RefEntry {
    void* resource;
    void* owner;
};

// A page of entries plus the link to the next page.  The link sits directly
// after the 32 entries, which is the address the cursor is compared against.
struct RefPage {
    RefEntry entries[32];
    RefPage* next;
};

// Cursor over a paged array of reference-tracked entries.  src: reasoned
// (release-current-then-advance shape shared with the neighbouring helpers).
struct RefCursor {
    void* unk00;
    RefPage* page;
    void** unk10;
    RefPage* unk18;
    RefPage* freePage;
    void* unk28;
    RefEntry* cursor;
    uint32_t liveCount;
};

// Releases the reference held by one entry.
void BSFixedString_dtor(RefEntry* entry);

// Moves the cursor to the next page; recycles or frees the page just left.
void BSTObjectArena_RemoveHeadPage_int(RefCursor* self, bool releasePage);

void BSTObjectArena_ClearFront_int(RefCursor* self, bool abFreeMemory)
{
    BSFixedString_dtor(self->cursor);
    self->cursor += 1;
    if (self->cursor >= self->page->entries + 32)
        BSTObjectArena_RemoveHeadPage_int(self, abFreeMemory);
    self->liveCount--;
}
}   // namespace ns_BSTObjectArena_ClearFront_int

// @f4 0x14170da80  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSResourceAssetLoader {
namespace BShkbHkxDB {struct DBTraits;}
namespace BSResource {
struct EntryBase {};
class EntryDBBaseUtil {public:static bool ReleaseEntryAction(EntryBase*);};
template<class Traits>class EntryDB;
template<class Traits,class DB>struct EntryDBTraits {struct CArgs;};
template<class T,class Args>class Entry:public EntryBase {};
template<class T>class EntryQueue {public:unsigned char queueState[24];void Push(T*);};
template<class T,unsigned int Count>struct EntryBucketQueue {
    EntryQueue<T> Buckets[Count];
    volatile unsigned int uiStep;
    void Push(T* entry) {
        unsigned int index=uiStep+Count-1;
        index&=Count-1;
        Buckets[index].Push(entry);
    }
};
}
typedef BSResource::Entry<BSAnimationDBData*,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs> AnimationEntry;
struct AnimationDBABI {
    unsigned char databaseState[0x22700];
    BSResource::EntryBucketQueue<AnimationEntry,32> ReleaseQueue;
};
extern AnimationDBABI* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
namespace BSResource {
template<class T,class DB>class RHandleType {
public:
    T* pEntry;
    ~RHandleType() {
        T* entry=pEntry;
        if(entry) {
            AnimationDBABI* database=BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
            if(EntryDBBaseUtil::ReleaseEntryAction(entry)) {
                database->ReleaseQueue.Push(entry);
            }
        }
    }
};
}
namespace {
class BSResourceAssetLoader {
public:
    struct Entry {
        Entry* pNext;
        BSResource::RHandleType<AnimationEntry,BSResource::EntryDB<BShkbHkxDB::DBTraits> > Handle;
    };
};
}
void BSTObjectArena_RemoveHeadPage_BSResourceAssetLoader(void*,bool);
template<class T,class Allocator,unsigned int Count>class BSTObjectArena:public Allocator {
public:
    struct Page {unsigned char Buffer[sizeof(T)*Count];Page* pNext;};
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
    void ClearFront(bool abFreeMemory);
};
// src: PC_PDB_2019 0x14170da80
 template<>void BSTObjectArena<BSResourceAssetLoader::Entry,BSTObjectArenaScrapAlloc,32>::ClearFront(bool abFreeMemory) {
    reinterpret_cast<BSResourceAssetLoader::Entry*>(pCurrHeadPos)->~Entry();
    pCurrHeadPos+=sizeof(BSResourceAssetLoader::Entry);
    if(pCurrHeadPos>=reinterpret_cast<char*>(pHead)+32*sizeof(BSResourceAssetLoader::Entry)) {
        BSTObjectArena_RemoveHeadPage_BSResourceAssetLoader(this,abFreeMemory);
    }
    --Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSResourceAssetLoader

// @f4 0x14170db70  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedString_int {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct LocalBSFixedString {
    void* unk00;
    uint32_t unk08;
    uint32_t pad0c;
    void* unk10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_BSFixedString_int(LocalBSFixedString* apEntry, void* apNext, const void* aKey, uint32_t* aValue)
{
    if (apEntry == nullptr) {
        return;
    }
    BSFixedString_ctor_2(apEntry, aKey);
    uint32_t value = *aValue;
    apEntry->unk10 = apNext;
    apEntry->unk08 = value;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedString_int

// @f4 0x14170dbb0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTScatterTableScrapAllocator {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);


struct BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTScatterTableScrapAllocator_Struct {
    BSFixedString str0;
    BSFixedString str8;
    void* ptr10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTScatterTableScrapAllocator(BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTScatterTableScrapAllocator_Struct* apEntry, void* apNext, const void* aKey, const void* aValue)
{
    if (apEntry == nullptr) {
        return;
    }
    BSFixedString_ctor_2(&apEntry->str0, aKey);
    BSFixedString_ctor_2(&apEntry->str8, aValue);
    apEntry->ptr10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTScatterTableScrapAllocator

// @f4 0x14170dc10  bscore/BSTScatterTable.h:211
extern "C" {
    void BSFixedString_dtor(void* param);
}

struct TargetObject {
    uint64_t unk_field_0x00;
    uint64_t unk_field_0x08;
    uint64_t unk_field_0x10;
};

void BSTScatterTableKernel_DestructEntry_BSFixedString_BSTScatterTableScrapAllocator(TargetObject* self) {
    self->unk_field_0x10 = 0;
    BSFixedString_dtor((uint8_t*)self + 0x08);
    BSFixedString_dtor(self);
}

// @f4 0x14170dc40  bscore/BSTArray.inl:1452
namespace ns_BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_DestructItems {
struct HavokClass;
struct StatisticsCollector;

struct hkReferencedObject
{
    virtual ~hkReferencedObject();
    virtual const HavokClass* GetClassType() const;
    virtual void CalculateContentStatistics(StatisticsCollector*) const;
    virtual void DeleteThisReferencedObject() const;

    union ReferenceState
    {
        long word;
        volatile long atomic;
        struct
        {
            uint16_t count;
            uint16_t allocationSize;
        } halves;
        struct
        {
            unsigned long count : 16;
            unsigned long allocationSize : 16;
        } bits;
    } state;

    void RemoveReference()
    {
        if (state.halves.allocationSize)
        {
            long previous;
            uint32_t next;
            do
            {
                previous = state.atomic;
                ReferenceState updated;
                updated.word = previous;
                --updated.bits.count;
                next = updated.word;
            }
            while (_InterlockedCompareExchange(&state.atomic, next, previous) != previous);

            if (!static_cast<uint16_t>(next))
                DeleteThisReferencedObject();
        }
    }
};

struct ReferenceArray
{
    void* allocator;
    hkReferencedObject** entries;

    void BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_DestructItems(uint32_t start, uint32_t count);
};

void ReferenceArray::BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    hkReferencedObject** entry = entries + aiStartIndex;
    if (!aiCount)
        return;

    size_t remaining = aiCount;
    do
    {
        if (*entry)
            (*entry)->RemoveReference();
        *entry = 0;
        ++entry;
    }
    while (--remaining);
}
}   // namespace ns_BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_DestructItems

// @f4 0x14170dda0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_short_BShkbUtils_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_short_BShkbUtils_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_short_BShkbUtils_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_short_BShkbUtils_2

// @f4 0x14170de00  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BShkbUtils_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BShkbUtils_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BShkbUtils_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BShkbUtils_2

// @f4 0x14170de60  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_short_BSTScatterTableScrapAllocator {
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,short,BSTScatterTableDefaultKVStorage,
// BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,
// short,BSTScatterTableDefaultKVStorage> >,8> >::GetAtImpl  // src: PC_PDB_2019 0x14170de60

// Key and value of one table slot.  // src: PDB 1.10.155
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key Key_;     // +0x00  // src: PDB 1.10.155
    Value Value_; // +0x08  // src: PDB 1.10.155
};


// Hashes a key.  // src: PDB 1.10.155
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// One slot: the key/value pair plus the chain link to the next slot in the bucket.
template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry<Key, Value, Storage>* pNext; // +0x10  // src: PDB 1.10.155
};


// Bucket and free counts plus the sentinel that ends every chain.  // src: PDB 1.10.155
template <class Traits>
struct BSTScatterTableKernel : Traits, Traits::HashPolicy
{
    bool hasValue;                           // +0x00
    unsigned int uiSize;                     // +0x04  // src: PDB 1.10.155
    unsigned int uiFree;                     // +0x08  // src: PDB 1.10.155
    unsigned int uiLastFree;                 // +0x0c  // src: PDB 1.10.155
    typename Traits::EntryType* pTerminator; // +0x10  // src: PDB 1.10.155
};

// The table itself: the above plus the bucket array.  // src: PDB 1.10.155
template <class Traits>
struct BSTScatterTableBase : BSTScatterTableKernel<Traits>, Traits::Allocator
{
    typename Traits::EntryType* pTable; // +0x20  // src: PDB 1.10.155

protected:
    bool GetAtImpl(BSFixedString const& aKey, short& aValue) const; // src: PC_PDB_2019 0x14170de60
};

// The entry and allocator shapes this table uses.  // src: PDB 1.10.155
typedef BSTScatterTableEntry<BSFixedString, short, BSTScatterTableDefaultKVStorage> FixedStringShortEntry;

// Pins the traits of the table the caller holds.  // src: reasoned
struct FixedStringShortTraits
{
    typedef FixedStringShortEntry EntryType;
    typedef BSTScatterTableDefaultHashPolicy<BSFixedString> HashPolicy;
    typedef BSTScatterTableScrapAllocator<FixedStringShortEntry> Allocator;
};

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
unsigned int* BSCRC32_GenerateCRC_uint64(unsigned int* pOut, void* pData, unsigned int uiSeed);

// Looks aKey up in the table and hands its value back through aValue.  // src: PC_PDB_2019 0x14170de60
template <class Traits>
bool BSTScatterTableBase<Traits>::GetAtImpl(BSFixedString const& aKey, short& aValue) const
{
    unsigned int uiHash;
    BSCRC32_GenerateCRC_uint64(&uiHash, aKey.pData, 0);

    FixedStringShortEntry* pTable = this->pTable;
    FixedStringShortEntry* pFound = nullptr;
    if (pTable != nullptr) {
        FixedStringShortEntry* pEntry = &pTable[uiHash & (this->uiSize - 1)];
        if (pEntry != nullptr && pEntry->pNext != nullptr) {
            while (pEntry->Key_.pData != aKey.pData) {
                pEntry = pEntry->pNext;
                if (pEntry == nullptr)
                    goto done;
                if (pEntry != this->pTerminator)
                    continue;
                goto done;
            }
            pFound = pEntry;
        }
    }
done:
    bool bFound = pFound != nullptr;
    if (bFound)
        aValue = pFound->Value_;
    return bFound;
}

// The one instantiation this unit needs.
template struct BSTScatterTableBase<FixedStringShortTraits>;
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_short_BSTScatterTableScrapAllocator

// @f4 0x14170df00  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BSTScatterTableScrapAllocator_8 {
struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t m_next;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSFixedString_operator_assign(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_BSFixedString_BSTScatterTableScrapAllocator_8(HashTable* table, uint64_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSFixedString_operator_assign(aValue, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BSTScatterTableScrapAllocator_8

// @f4 0x14170dfa0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_hkbStateMachine {
// BSTScatterTableEntry<ushort, hkbStateMachine*>: one slot of the hash table.
struct UshortHkbStateMachineEntry {
    uint16_t key;
    void* value;
    UshortHkbStateMachineEntry* next;
};

// BSTScatterTableKernel for keys ushort and values hkbStateMachine*: the counts of a hash table.
struct UshortHkbStateMachineEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UshortHkbStateMachineEntry* GetNewEntry(UshortHkbStateMachineEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UshortHkbStateMachineEntry* UshortHkbStateMachineEntryKernel::GetNewEntry(UshortHkbStateMachineEntry* apTable)
{
    UshortHkbStateMachineEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_hkbStateMachine

// @f4 0x14170e000  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_int {
// BSTScatterTableEntry<BSFixedString, int>: one slot of the hash table.
struct BSFixedStringIntEntry {
    void* key;
    uint32_t value;
    BSFixedStringIntEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values int: the counts of a hash table.
struct BSFixedStringIntEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIntEntry* GetNewEntry(BSFixedStringIntEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIntEntry* BSFixedStringIntEntryKernel::GetNewEntry(BSFixedStringIntEntry* apTable)
{
    BSFixedStringIntEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_int

// @f4 0x14170e060  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage {
// BSTScatterTableEntry<BSFixedString, BSFixedString>: one slot of the hash table.
struct BSFixedStringBSFixedStringEntry {
    void* key;
    void* value;
    BSFixedStringBSFixedStringEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSFixedString: the counts of a hash table.
struct BSFixedStringBSFixedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSFixedStringEntry* BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage(BSFixedStringBSFixedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSFixedStringEntry* BSFixedStringBSFixedStringEntryKernel::BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage(BSFixedStringBSFixedStringEntry* apTable)
{
    BSFixedStringBSFixedStringEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage

// @f4 0x14170e2a0  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_hkbNode {
// A node in the B-tree policy.  // src: PDB 1.10.155
struct BTreeNode
{
    void* Entries[6];        // +0x00
    BTreeNode* pNodes[7];    // +0x30
};

// BSTBTreePolicy<...>::MoveToNode  // src: PDB 1.10.155
void BSTBTreePolicy_MoveToNode_hkbNode(BTreeNode* apDestNode, unsigned int auiDestIndex, BTreeNode* apSourceNode, unsigned int auiSourceIndex, unsigned int auiCount)
{
    BTreeNode* pSrc = apSourceNode;
    BTreeNode* pDst = apDestNode;
    if (auiCount != 0)
    {
        size_t dstIdx = auiDestIndex;
        size_t byteCount = (size_t)auiCount * 8;
        size_t srcIdx = auiSourceIndex;
        memcpy_s(&pDst->Entries[dstIdx], byteCount, &pSrc->Entries[srcIdx], byteCount);
        memcpy_s(&pDst->pNodes[dstIdx + 1], byteCount, &pSrc->pNodes[srcIdx + 1], byteCount);
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_hkbNode

// @f4 0x14170e320  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_hkbNode {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_hkbNode(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace ns_BSTBTreePolicy_NewNode_hkbNode

// @f4 0x14170e370  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage()
{
}

// @f4 0x14170e380  bscore/BSTObjectArena.h:66
void* BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}

// @f4 0x14170e390  bscore/BSTObjectArena.h:66
// Returns the address of the object at offset 0x200 from the given base pointer.
char* BSTObjectArena_PageEnd_int(char* p)
{
    return p + 0x200;
}

// @f4 0x14170e3a0  bscore/BSTObjectArena.h:66
void* BSTObjectArena_PageEnd_BSResourceAssetLoader(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}

// @f4 0x14170e3b0  bscore/BSTObjectArena.h:66
void* BSTObjectArena_PageEnd_BShkbUtils(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}

// @f4 0x14170e3c0  bscore/BSTObjectArena.h:68
void* BSTObjectArena_PageEndT_int(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}

// @f4 0x14170e3d0  bscore/BSTObjectArena.h:68
void* BSTObjectArena_PageEndT_BSResourceAssetLoader(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}

// @f4 0x14170e3e0  bscore/BSTArray.inl:367
namespace ns_BSTArray_QAllocSize_BSResource {
struct Object
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t BSTArray_QAllocSize_BSResource(const Object* object)
{
    return object->value;
}
}   // namespace ns_BSTArray_QAllocSize_BSResource

// @f4 0x14170e3f0  bsmain/BSBoneLODExtraData.h:98
namespace ns_BSBoneLODExtraData_QBoneLOD {

struct BSBoneLODExtraData
{
    BSBoneLODTuple* BSBoneLODExtraData_QBoneLOD(uint32_t index) const;

    uint8_t unk00[0x18];
    BSBoneLODTuple* BoneLODA_pBuffer; // 0x18
};

// The address of the item at the index.
BSBoneLODTuple* BSBoneLODExtraData::BSBoneLODExtraData_QBoneLOD(uint32_t auiIndex) const
{
    return &BoneLODA_pBuffer[auiIndex];
}
}   // namespace ns_BSBoneLODExtraData_QBoneLOD

// @f4 0x14170e400  bsmain/BSBoneLODExtraData.h:66
namespace ns_BSBoneLODTuple_QBoneName {
struct BSBoneLODTuple {
    uint64_t unk00;
    uint8_t unk08;
    void* QBoneName();
};

void* BSBoneLODTuple::QBoneName() {
    return &unk08;
}
}   // namespace ns_BSBoneLODTuple_QBoneName

// @f4 0x14170e410  bsmain/BSBoneLODExtraData.h:65
// src: reasoned; the object whose first word this reports.
struct ValueHolder
{
    int value;              // 0x00
};

int BSBoneLODTuple_QDistance(ValueHolder* object)
{
    return object->value;
}

// @f4 0x14170e420  bscore/BSTObjectArena.h:157
// src: reasoned - negated dword field test at 0x38
bool BSTObjectArena_QEmpty_BSFixedString(void* self)
{
    return !(*(int*)((char*)self + 0x38));
}

// @f4 0x14170e430  bscore/BSTObjectArena.h:157
// src: reasoned - negated dword field test at 0x38
bool BSTObjectArena_QEmpty_BSResourceAssetLoader(void* self)
{
    return !(*(int*)((char*)self + 0x38));
}

// @f4 0x14170e440  bsanimation/BShkbUtils.cpp:136
namespace ns_BSResourceAssetLoader_QFoundLastFile {
struct BSResourceAssetLoader {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint16_t unk70;
    uint8_t unk72;
    unsigned int QFoundLastFile();
};

unsigned int BSResourceAssetLoader::QFoundLastFile() {
    return unk72;
}
}   // namespace ns_BSResourceAssetLoader_QFoundLastFile

// @f4 0x14170e450  bscore/BSTObjectArena.h:562
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_QFront(UnkObject* self) {
    return self->unk30;
}

// @f4 0x14170e460  bsanimation/BShkbUtils.cpp:699
namespace ns_BShkbUtils_CreateStateArrayFunctor_QMaxID {
struct CreateStateArrayFunctor
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int Arena_Size;
    int unk3c;
    int unk40;
    int unk44;
    int iMaxID;
    int QMaxID() const;
};
int CreateStateArrayFunctor::QMaxID() const
{
    return iMaxID;
}
}   // namespace ns_BShkbUtils_CreateStateArrayFunctor_QMaxID

// @f4 0x14170e470  gamebryo/corelibs/nimain/NiAVObject.h:248
namespace ns_NiAVObject_QNoAnimSyncS {
// An object with packed flags at +0x108.  src: reasoned name
struct NiAVObject {
    char unknown000[0x108];
    uint64_t m_uFlags;

    uint32_t NiAVObject_QNoAnimSyncS() const;
};

// The 1-bit field at bit 19.
uint32_t NiAVObject::NiAVObject_QNoAnimSyncS() const
{
    return (m_uFlags >> 19) & 1;
}
}   // namespace ns_NiAVObject_QNoAnimSyncS

// @f4 0x14170e480  gamebryo/corelibs/nimain/NiAVObject.h:245
namespace ns_NiAVObject_QNoAnimSyncX {
// An object with packed flags at +0x108.  src: reasoned name
struct NiAVObject {
    char unknown000[0x108];
    uint64_t m_uFlags;

    uint32_t NiAVObject_QNoAnimSyncX() const;
};

// The 1-bit field at bit 16.
uint32_t NiAVObject::NiAVObject_QNoAnimSyncX() const
{
    return (m_uFlags >> 16) & 1;
}
}   // namespace ns_NiAVObject_QNoAnimSyncX

// @f4 0x14170e490  gamebryo/corelibs/nimain/NiAVObject.h:246
namespace ns_NiAVObject_QNoAnimSyncY {
// An object with packed flags at +0x108.  src: reasoned name
struct NiAVObject {
    char unknown000[0x108];
    uint64_t m_uFlags;

    uint32_t NiAVObject_QNoAnimSyncY() const;
};

// The 1-bit field at bit 17.
uint32_t NiAVObject::NiAVObject_QNoAnimSyncY() const
{
    return (m_uFlags >> 17) & 1;
}
}   // namespace ns_NiAVObject_QNoAnimSyncY

// @f4 0x14170e4a0  gamebryo/corelibs/nimain/NiAVObject.h:247
namespace ns_NiAVObject_QNoAnimSyncZ {
// An object with packed flags at +0x108.  src: reasoned name
struct NiAVObject {
    char unknown000[0x108];
    uint64_t m_uFlags;

    uint32_t NiAVObject_QNoAnimSyncZ() const;
};

// The 1-bit field at bit 18.
uint32_t NiAVObject::NiAVObject_QNoAnimSyncZ() const
{
    return (m_uFlags >> 18) & 1;
}
}   // namespace ns_NiAVObject_QNoAnimSyncZ

// @f4 0x14170e4b0  bsmain/BSBoneLODExtraData.h:97
namespace ns_BSBoneLODExtraData_QNumBoneLOD {
struct BSBoneLODExtraData
{
    uint8_t unk00[0x28];
    uint32_t BoneLODA_iSize; // 0x28
    uint32_t QNumBoneLOD() const;
};

// Returns the 32-bit field at offset 0x28.
uint32_t BSBoneLODExtraData::QNumBoneLOD() const
{
    return BoneLODA_iSize;
}
}   // namespace ns_BSBoneLODExtraData_QNumBoneLOD

// @f4 0x14170e4c0  bscore/bstbtree.h:184
// src: reasoned - indexed pointer at 0x30, index+1
void* BSTBTreePolicy_Node_QRightEntryNode_hkbNode(void* self, unsigned int index)
{
    return ((void**)((char*)self + 0x30))[index + 1];
}

// @f4 0x14170e4d0  bscore/bsthashmap.h:309
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_BSFixedString_int(Obj* self) { return self->m_a - self->m_b; }

// @f4 0x14170e4e0  bscore/BSTObjectArena.h:154
namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_QSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
};
int BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_QSize(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_QSize

// @f4 0x14170e4f0  bscore/BSTObjectArena.h:154
namespace ns_BSTObjectArena_QSize_BSTTuple {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
};
int BSTObjectArena_QSize_BSTTuple(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace ns_BSTObjectArena_QSize_BSTTuple

// @f4 0x14170e500  bscore/BSTObjectArena.h:154
namespace ns_BSTObjectArena_QSize_BSResourceAssetLoader {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
};
int BSTObjectArena_QSize_BSResourceAssetLoader(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace ns_BSTObjectArena_QSize_BSResourceAssetLoader

// @f4 0x14170e510  bscore/BSTObjectArena.h:154
namespace ns_BSTObjectArena_QSize_BShkbUtils {
struct Object
{
    uint8_t unk00[0x38];
    uint32_t value; // 0x38
};

// Returns the 32-bit field at offset 0x38.
uint32_t BSTObjectArena_QSize_BShkbUtils(const Object* object)
{
    return object->value;
}
}   // namespace ns_BSTObjectArena_QSize_BShkbUtils

// @f4 0x14170e520  bscore/BSTObjectArena.h:154
namespace ns_BSTObjectArena_QSize_AnimationGraphData {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
};
int BSTObjectArena_QSize_AnimationGraphData(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace ns_BSTObjectArena_QSize_AnimationGraphData

// @f4 0x14170e530  bsanimation/BShkbUtils.cpp:700
namespace ns_BShkbUtils_CreateStateArrayFunctor_QSize {
struct CreateStateArrayFunctor
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int Arena_Size;
    int QSize() const;
};
int CreateStateArrayFunctor::QSize() const
{
    return Arena_Size;
}
}   // namespace ns_BShkbUtils_CreateStateArrayFunctor_QSize

// @f4 0x14170e540  bscore/BSTScatterTable.h:1243
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BSFixedString_int(const Record* record)
{
    return record->unk04 - record->unk08;
}

// @f4 0x14170e550  bsmain/BSBoneLODExtraData.h:95
namespace ns_BSBoneLODExtraData_QTag {
extern char BSBoneLODExtraData_TagS;

class BGSProcedureRangeExecState
{
public:
    const void* BSBoneLODExtraData_QTag() const;
};

const void* BGSProcedureRangeExecState::BSBoneLODExtraData_QTag() const
{
    return &BSBoneLODExtraData_TagS;
}
}   // namespace ns_BSBoneLODExtraData_QTag

// @f4 0x14170e560  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSFixedString_BSTScatterTableScrapAllocator {
extern char BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSFixedString_BSTScatterTableScrapAllocator() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSFixedString_BSTScatterTableScrapAllocator() const
{
    return &BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSFixedString_BSTScatterTableScrapAllocator

// @f4 0x14170e570  bsanimation/BShkbHkxDB.h:223
namespace ns_BShkbHkxDB_ProjectDBData_QhkbProjectData {
class hkbProjectData;
struct ProjectDBData {
    char m_pad_0x0[0x150];
    void* phkbProjectData;
    void* QhkbProjectData();
};

void* ProjectDBData::QhkbProjectData() { return phkbProjectData; }
}   // namespace ns_BShkbHkxDB_ProjectDBData_QhkbProjectData

// @f4 0x14170e580  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_hkbStateMachine {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint16_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_ushort_hkbStateMachine_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint16_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_hkbStateMachine();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_hkbStateMachine() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_ushort_hkbStateMachine_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_hkbStateMachine

// @f4 0x14170e690  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSFixedString_int {

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSFixedString_int_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSFixedString_int(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSFixedString_int_BSTScatterTableHeapAllocator(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFixedString_int

// @f4 0x14170e7a0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_uint64(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BShkbUtils_2(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage()
{
    uint32_t count = f04;
    Node* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_uint64(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_BShkbUtils_2(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage

// @f4 0x14170e870  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_int {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_int(Object* object, bool abFreeMemory)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_int

// @f4 0x14170e8f0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSResourceAssetLoader {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_BSResourceAssetLoader(Object* object, bool abFreeMemory)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSResourceAssetLoader

// @f4 0x14170e970  bsanimation/BShkbUtils.cpp:148
namespace ns_BSResourceAssetLoader_ReplicateLastLoadedHandle {
// src: PC_PDB_2019 0x14170e970
// `anonymous namespace'::BSResourceAssetLoader::ReplicateLastLoadedHandle (BSAnimation/BShkbUtils.cpp): hands out
// another reference to the animation database entry loaded last, or releases the caller's handle if there is none.

namespace BSResource
{
    struct EntryBase;

    // src: PC_PDB_2019 (BSResource::EntryDBBaseUtil::ReleaseEntryAction)
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
}

// The animation database entry (BSResource::Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, ...>::CArgs>).
struct AnimationDBEntry;

// RHandleType<Entry, EntryDB<BShkbHkxDB::DBTraits>>: a counted reference to a database entry.
struct AnimationDBHandle
{
    AnimationDBEntry* pEntry;
};

// EntryQueue<Entry>, one per frame slot of the database.
struct AnimationDBEntryQueue
{
    char data[0x18];
};

// EntryDB<BShkbHkxDB::DBTraits>: the release queues and the current queue index.
struct AnimationDB
{
    char unk0[0x22700];
    AnimationDBEntryQueue kReleaseQueues[32];   // 22700
    uint32_t uiCurrentQueue;                    // 22a00
};

extern AnimationDB* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;   // the animation database

// BSResource::Replicate<Entry, EntryDB>(RHandleType& arDest, const RHandleType& arSource)
void BSResource_Replicate_BSAnimationDBData(AnimationDBHandle& arDest, const AnimationDBHandle& arSource);
// BSResource::EntryQueue<Entry>::Push
void BSResource_EntryQueue_Push_BSAnimationDBData(AnimationDBEntryQueue* apQueue, AnimationDBEntry* apEntry);

// The entry loaded last: an asset record holding its handle at +8.
struct LoadedAnimationAsset
{
    void* pKey;
    AnimationDBHandle kHandle;   // 08
};

namespace
{
    class BSResourceAssetLoader
    {
    public:
        bool ReplicateLastLoadedHandle(AnimationDBHandle& arHandle) const;

        char unk0[0x58];
        LoadedAnimationAsset* pLastLoaded;   // 58
    };

    bool BSResourceAssetLoader::ReplicateLastLoadedHandle(AnimationDBHandle& arHandle) const
    {
        bool bResult = pLastLoaded != 0;
        if (bResult)
        {
            BSResource_Replicate_BSAnimationDBData(arHandle, pLastLoaded->kHandle);
        }
        else
        {
            AnimationDBEntry* pEntry = arHandle.pEntry;
            if (pEntry)
            {
                arHandle.pEntry = 0;
                AnimationDB* pDB = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<BSResource::EntryBase*>(pEntry)))
                {
                    const uint32_t& ruiQueue = pDB->uiCurrentQueue + 31;
                    BSResource_EntryQueue_Push_BSAnimationDBData(&pDB->kReleaseQueues[ruiQueue & 31], pEntry);
                }
            }
        }
        return bResult;
    }
}
}   // namespace ns_BSResourceAssetLoader_ReplicateLastLoadedHandle

// @f4 0x14170ea10  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Reserve {
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x14170eaa0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_int {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_int(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x10;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_int

// @f4 0x14170eb30  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSFixedString_float {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_BSFixedString_float(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x10;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_BSFixedString_float

// @f4 0x14170ebc0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSResourceAssetLoader {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_BSResourceAssetLoader(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x10;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_BSResourceAssetLoader

// @f4 0x14170ec50  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Reserve {
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x14170ece0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_StateMachineActivated {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x400];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_StateMachineActivated(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x400) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x408);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x20;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_StateMachineActivated

// @f4 0x14170ed70  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_AnimationGraphData {
// An element of the pool: 48 bytes.
struct PoolItem {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

// A block of 32 items, chained to the next block.
struct PoolBlock {
    PoolItem items[32];
    PoolBlock* next;
};

// The heap the pool takes its blocks from.
struct PoolAllocator {
    void* heap;
};

void* BSTObjectArenaScrapAlloc_Allocate(PoolAllocator* allocator, uint32_t size);

// A growing pool of 48-byte items, allocated 32 at a time; emptied blocks are kept for reuse.
struct ItemPool {
    PoolItem* Allocate();

    PoolAllocator allocator;
    void* unk08;
    PoolBlock** tail;
    PoolBlock* currentBlock;
    PoolBlock* freeBlocks;
    PoolItem* nextItem;
    PoolBlock* firstBlock;
    uint32_t count;
};

// src: reasoned name (hands out the next free item of the arena)
// Returns the next unused item, starting a new block when the current one is full.
PoolItem* ItemPool::Allocate()
{
    if (!currentBlock || nextItem == currentBlock->items + 32) {
        PoolBlock* block;
        if (freeBlocks) {
            block = freeBlocks;
            freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock*>(BSTObjectArenaScrapAlloc_Allocate(&allocator, sizeof(PoolBlock)));
        }
        if (block) {
            block->next = 0;
            *tail = block;
            tail = &block->next;
        }
        currentBlock = block;
        nextItem = block->items;
        if (!firstBlock) {
            firstBlock = block;
        }
    }
    ++count;
    return nextItem++;
}
}   // namespace ns_BSTObjectArena_Reserve_AnimationGraphData

// @f4 0x14170ef00  bscore/BSTArray.inl:492
namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_SetAt {
struct NiAVObject {
    void** vtable;
    volatile long refCount;
};

struct BSFlattenedBoneRef {
    NiAVObject* spBaseObj;
    uint32_t iBone;
    uint32_t pad0c;
};

struct Container {
    BSFlattenedBoneRef* data;
};

extern "C" void BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_SetAt(Container* self, uint32_t aiIndex, BSFlattenedBoneRef* aValue)
{
    NiAVObject* incoming = aValue->spBaseObj;
    BSFlattenedBoneRef* slot = &self->data[aiIndex];
    NiAVObject* old = slot->spBaseObj;
    if (old != incoming) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        slot->spBaseObj = incoming;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void** vt = old->vtable;
                typedef void (*DtorFn)(NiAVObject*);
                DtorFn fn = reinterpret_cast<DtorFn>(vt[1]);
                fn(old);
            }
        }
    }
    slot->iBone = aValue->iBone;
}
}   // namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_SetAt

// @f4 0x14170efb0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_ushort_hkbStateMachine_BSTScatterTableHeapAllocator {
struct ScatterEntry
{
    uint16_t key;
    uint16_t pad02[3];
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_hkbStateMachine(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_ushort_hkbStateMachine_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_hkbStateMachine(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ushort_hkbStateMachine_BSTScatterTableHeapAllocator

// @f4 0x14170f100  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_int_BSTScatterTableHeapAllocator {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_int(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSFixedString_int_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_int(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_int_BSTScatterTableHeapAllocator

// @f4 0x14170f250  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BShkbUtils_2 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BShkbUtils_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbUtils_2

// @f4 0x14170f3b0  bscore/bstbtree.h:291
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_hkbNode_BSTScrapSet {
struct TreeNode {
    uint64_t keys[6];
    TreeNode* children[7];
    uint32_t keyCount;
};

struct TreeSplit {
    uint64_t key;
    TreeNode* right;
    TreeSplit() : right(0) {}
};

struct TreePosition {
    uint8_t* slot;
    uint32_t added;
    TreePosition(uint8_t* where) : slot(where), added(1) {}
};

struct Tree;
void* BSTObjectArenaScrapAlloc_Allocate(Tree* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry_hkbNode_PreviousValueInvokedDetect(Tree* tree, TreeNode* node, uint32_t& splitNeeded,
                   TreeSplit& split, const uint64_t& key, const uint64_t& value,
                   TreePosition& position, bool replace);

struct Tree {
    uint64_t unk00;
    uint32_t count;
    uint32_t capacity;
    TreeNode* root;
    TreeNode* freeList;

    TreeNode* AllocNode() {
        TreeNode* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode*)BSTObjectArenaScrapAlloc_Allocate(this, 0x80);
            capacity += 6;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtIfNotPresentImpl_hkbNode_BSTScrapSet(Tree* tree, const uint64_t& arKey, const uint64_t& arValue) {
    if (tree->root == 0) {
        TreeNode* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode* oldRoot = tree->root;
    TreeSplit split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry_hkbNode_PreviousValueInvokedDetect(tree, oldRoot, splitNeeded, split, arKey, arValue, position, true);
    if (splitNeeded) {
        TreeNode* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_hkbNode_BSTScrapSet

// @f4 0x14170f4d0  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_hkbNode_BSTScrapSet {
struct BTreeNode {
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTree {
    void* field_0;
    uint32_t size;
    uint32_t nodeCount;
    BTreeNode* root;
    BTreeNode* freeList;
};

struct BTreeSplit {
    uint64_t key;
    BTreeNode* right;
};

struct BTreeInsertState {
    bool* owner;
    uint32_t added;
};

BTreeNode* BSTObjectArenaScrapAlloc_Allocate(BTree* tree, uint32_t size);
bool BSTBTreePolicy_InsertEntry_hkbNode_PreviousValueInvokedDetect(BTree* tree, BTreeNode* node, int* split, BTreeSplit* result, const uint64_t* key, void* value,
                   BTreeInsertState* state, bool replace);

bool BSTBTreePolicy_SetAtImpl_hkbNode_BSTScrapSet(BTree* tree, const uint64_t* arKey, void* arValue)
{
    if (!tree->root) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 0;
        tree->root = node;
        node->children[0] = 0;
    }
    BTreeNode* root = tree->root;
    bool seen;
    BTreeSplit result;
    result.right = 0;
    int split = 0;
    BTreeInsertState state = { &seen, 1 };
    bool added = BSTBTreePolicy_InsertEntry_hkbNode_PreviousValueInvokedDetect(tree, root, &split, &result, arKey, arValue, &state, false);
    if (split) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 1;
        node->children[0] = root;
        node->keys[0] = result.key;
        node->children[1] = result.right;
        tree->root = node;
    }
    tree->size += state.added;
    return added;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_hkbNode_BSTScrapSet

// @f4 0x14170f5f0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_ushort_hkbStateMachine_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(unsigned int* a_hash, unsigned short a_key, unsigned int a_seed);

struct HashTable
{
    void* m_flags;    // 0x00
    void* m_next;    // 0x08
    void* m_meta;    // 0x10
    void* unk18;    // 0x18
    void* entries;  // 0x20

    bool BSTScatterTableKernel_SetAt_ushort_hkbStateMachine_NoOpPreviousValueFunctor(void* a_entries, unsigned int a_hash, const unsigned short* a_key, void* a_value, bool* a_existed);
    void BSTScatterTableBase_Rehash_hkbStateMachine();

    static unsigned int HashKey(unsigned short a_key)
    {
        unsigned int crc;
        BSCRC32_GenerateCRC_2(&crc, a_key, 0);
        return crc;
    }

    void BSTScatterTableBase_SetAtImpl_ushort_hkbStateMachine_BSTScatterTableHeapAllocator(const unsigned short* a_key, void* a_value);
};

void HashTable::BSTScatterTableBase_SetAtImpl_ushort_hkbStateMachine_BSTScatterTableHeapAllocator(const unsigned short* aKey, void* aValue)
{
    const unsigned int hash = HashKey(*aKey);
    bool functor;
    while (!BSTScatterTableKernel_SetAt_ushort_hkbStateMachine_NoOpPreviousValueFunctor(entries, hash, aKey, aValue, &functor)) {
        BSTScatterTableBase_Rehash_hkbStateMachine();
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ushort_hkbStateMachine_BSTScatterTableHeapAllocator

// @f4 0x14170f680  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_int_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_int_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFixedString_int(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_int_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_int_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSFixedString_int(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_int_BSTScatterTableHeapAllocator

// @f4 0x14170f710  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BShkbUtils(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbUtils(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage

// @f4 0x14170f7d0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};







// src: PC_PDB_2019 (class name).  Reasoned fields: the bone node and its index (unset = -1).
class BSFlattenedBoneRef {
public:
    BSFlattenedBoneRef() : iBoneIndex(-1) {}

    NiPointer<NiNode> spBone;
    int iBoneIndex;
};

// BSTArrayHeapAllocator::Allocate and ::Reallocate (bound in the shared symbol map; not declared in BSTArray.h yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiCount, unsigned int auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiMinCount, unsigned int auiFrontCount,
                   unsigned int auiShiftCount, unsigned int auiBackCount, unsigned int auiItemSize);

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i) {
            new (pItem) T();
            ++pItem;
        }
    }
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 0x14170f7d0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0) {
        if (this->data) {
            T* pItem = static_cast<T*>(this->data);
            const unsigned int uiCount = size;
            for (unsigned int i = 0; i < uiCount; ++i) {
                pItem->~T();
                ++pItem;
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        bResult = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        } else {
            bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (bResult) {
            ConstructItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructItems(size, aiNewSize - size);
    }
    if (bResult) {
        size = aiNewSize;
    }
    return bResult;
}

template bool BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>::SetSize(unsigned int);
}   // namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_SetSize

// @f4 0x14170f980  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_hkbNode {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight_hkbNode(uint64_t* apNode, uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t count = auiEnd - auiStart;
    if (count == 0)
        return;

    memmove_s(apNode + auiStart + 1, count * sizeof(uint64_t), apNode + auiStart, count * sizeof(uint64_t));
    memmove_s(apNode + auiStart + 8, count * sizeof(uint64_t), apNode + auiStart + 7, count * sizeof(uint64_t));
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_hkbNode

// @f4 0x14170fa20  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_clearAndDeallocate {
struct ProspectiveTransitionInfo { void* agent; void* collidable; };

struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    ProspectiveTransitionInfo* data;
    int count;
    int capacity;
    void hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(ProspectiveTransitionInfo));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_clearAndDeallocate

// @f4 0x14170fa80  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbAnimationBindingWithTriggers_pushBack_BShkbUtils {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkbAnimationBindingWithTriggers_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkbAnimationBindingWithTriggers_pushBack(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_hkbAnimationBindingWithTriggers_pushBack_BShkbUtils

// @f4 0x14170fad0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbAnimationBindingWithTriggers_Trigger_pushBack {
struct hkMemoryAllocator;

// A 0x18-byte element whose copy constructor lives out of line.
struct hkArrayElement170 {
    hkArrayElement170(const hkArrayElement170& other) throw();
    char data[0x18];
};

struct hkArrayElement170Array {
    hkArrayElement170* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(hkMemoryAllocator& alloc, const hkArrayElement170& item);
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);
void hkbAnimationBindingWithTriggers_Trigger_ctor(hkArrayElement170* dest, const hkArrayElement170& source) throw();

inline hkArrayElement170::hkArrayElement170(const hkArrayElement170& other) throw()
{
    hkbAnimationBindingWithTriggers_Trigger_ctor(this, other);
}

// src: reasoned name (hkArray::pushBack: grow when full, copy-construct the new last element)
void hkArrayElement170Array::pushBack(hkMemoryAllocator& alloc, const hkArrayElement170& t)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(alloc, this, sizeof(hkArrayElement170));
    }
    new (m_data + m_size) hkArrayElement170(t);
    m_size++;
}
}   // namespace ns_hkArrayBase_hkbAnimationBindingWithTriggers_Trigger_pushBack

// @f4 0x14170fbd0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_ProspectiveTransitionInfo {
// The Havok container heap allocator; slot 4 frees a buffer.
struct hkMemoryAllocator {
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct ProspectiveTransitionInfo {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    ProspectiveTransitionInfo* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_ProspectiveTransitionInfo();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_clearAndDeallocate_ProspectiveTransitionInfo()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(ProspectiveTransitionInfo)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_clearAndDeallocate_ProspectiveTransitionInfo

// @f4 0x14170fca0  Havok/common/base/container/pointermap/hkpointermap.h:191
namespace ns_hkPointerMap_get {
typedef unsigned __int64 hkUlong;







template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x14170fca0
    hkResult get(K key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};


typedef hkArray<int, hkContainerHeapAllocator>* IntArrayPtr;

template hkResult hkPointerMap<int, IntArrayPtr, hkContainerHeapAllocator>::get(int key, IntArrayPtr* out) const;
}   // namespace ns_hkPointerMap_get

// @f4 0x14170feb0  Havok/behavior/behavior/statemachine/hkbStateMachine.inl:250
namespace ns_hkbStateMachine_getStateInfoById_BShkbUtils {
int hkbStateMachine_getStateIndex(void* object);

struct hkbStateMachine {
    char unk00[0xd0];
    void** m_states_m_data;  // d0
    void* getStateInfoById();
};

// src: reasoned; the item at the index hkbStateMachine_getStateIndex gives. Name unknown.
void* hkbStateMachine::getStateInfoById()
{
    return m_states_m_data[hkbStateMachine_getStateIndex(this)];
}
}   // namespace ns_hkbStateMachine_getStateInfoById_BShkbUtils

// @f4 0x14170ff50  Havok/behavior/behavior/statemachine/hkbStateMachine.inl:518
namespace ns_hkbStateMachine_getTransitionInfo {
extern unsigned long long hkMapBase_getWithDefault_uint64(void *self, unsigned long long key,
                                        unsigned long long def);

class hkbBehaviorGraph {
public:
  struct Data {
    char m_pad[0x50];
    char m_idToStateMachineTemplateMap[1];
  };
  char m_pad[0xe8];
  Data *m_data;
};

class hkbStateMachine {
public:
  struct TransitionInfo {
    char m_data[72];
  };
  struct TransitionInfoReference {
    short m_fromStateIndex;
    short m_transitionIndex;
    short m_stateMachineId;
  };
  struct TransitionInfoArray {
    void *m_vtable;
    int m_memSizeAndFlags;
    int m_refCount;
    TransitionInfo *m_transitions;
    int m_size;
    int m_capacityAndFlags;
  };
  class StateInfo {
  public:
    char m_pad[0x50];
    TransitionInfoArray *m_transitions;
    TransitionInfo &getTransitionInfo(int index) const {
      return m_transitions->m_transitions[index];
    }
  };

  char m_pad[208];
  StateInfo **m_states;
  int m_numStates;
  int m_statesCap;
  TransitionInfoArray *m_wildcardTransitions;

  TransitionInfo *getTransitionInfo(
      const hkbBehaviorGraph &rootBehavior,
      const TransitionInfoReference &transitionInfoReference) const;
};

// src: PC_PDB_2019 0x14170ff50
hkbStateMachine::TransitionInfo *hkbStateMachine::getTransitionInfo(
    const hkbBehaviorGraph &rootBehavior,
    const TransitionInfoReference &transitionInfoReference) const {
  if (transitionInfoReference.m_fromStateIndex == -1) {
    const hkbStateMachine *sm = this;
    if (transitionInfoReference.m_stateMachineId != -1) {
      void *map = rootBehavior.m_data->m_idToStateMachineTemplateMap;
      sm = reinterpret_cast<const hkbStateMachine *>(hkMapBase_getWithDefault_uint64(
          map, static_cast<unsigned short>(transitionInfoReference.m_stateMachineId),
          0));
    }
    return &sm->m_wildcardTransitions
                ->m_transitions[transitionInfoReference.m_transitionIndex];
  }
  return &m_states[transitionInfoReference.m_fromStateIndex]
              ->getTransitionInfo(transitionInfoReference.m_transitionIndex);
}
}   // namespace ns_hkbStateMachine_getTransitionInfo

// @f4 0x1417100e0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_BShkbUtils {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_pushBack_BShkbUtils

// @f4 0x141710140  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_Trigger {
extern "C" void hkArrayUtil_reserveMore(void* a, void* b, uint32_t c);
extern "C" void hkbAnimationBindingWithTriggers_Trigger_ctor(void* dst, void* src);
extern "C" float hkContainerHeapAllocator_s_alloc;

struct Cls {
    void* data;
    int32_t size;
    uint32_t flags;
};

extern "C" void hkArray_pushBack_Trigger(Cls* self, void* e)
{
    uint32_t cap = self->flags & 0x3FFFFFFF;
    if (self->size == static_cast<int32_t>(cap)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, self, 0x18);
    }
    int64_t idx = self->size;
    void* dst = static_cast<uint8_t*>(self->data) + idx * 0x18;
    if (dst != nullptr) {
        hkbAnimationBindingWithTriggers_Trigger_ctor(dst, e);
    }
    ++self->size;
}
}   // namespace ns_hkArray_pushBack_Trigger

// @f4 0x1417101a0  Havok/common/base/types/hkrefptr.inl:139
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hkbStringEventPayload
{
public:
    virtual ~hkbStringEventPayload();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkbStringEventPayload_setAndDontIncrementRefCount(hkbStringEventPayload** slot, hkbStringEventPayload* object)
{
    hkbStringEventPayload* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}

// @f4 0x141710250  Havok/behavior/behavior/character/hkbCharacter.inl:90
namespace ns_hkbCharacter_setSetup {
// A reference-counted object. The 32-bit word at +0x08 holds the number of owning
// references in its low half and the allocation size and flags in its high half;
// an object whose flags are zero takes part in no reference counting.
// src: reasoned name (16-bit count above 16 bits of flags, as the atomics show)
class hkbCharacterSetup {
public:
    virtual void Unknown00();   // +0x00
    virtual void Unknown08();   // +0x08
    virtual void getClassType();   // +0x10
    virtual void Destroy();     // +0x18 releases an object whose last reference goes

    union RefCountWord {
        uint32_t value;             // +0x08 the whole word the atomics compare and swap
        struct {
            uint16_t referenceCount;   // +0x08 number of owning references
            uint16_t memSizeAndFlags;  // +0x0A allocation size and flags, zero for an untracked object
        };
    };
    RefCountWord refCount;   // +0x08
};

extern "C" long _InterlockedCompareExchange(long*, long, long);

// Tells the owner that one of its references changed.  src: reasoned name
void hkbCharacter_refreshOutput(void* owner);

// An object that holds one reference-counted child at +0x78.
class hkbCharacter {
public:
    uint32_t unk00;   // +0x00
    uint32_t unk04;   // +0x04
    uint32_t m_memSizeAndRefCount;   // +0x08
    uint32_t unk0C;   // +0x0C
    uint32_t unk10;   // +0x10
    uint32_t unk14;   // +0x14
    uint32_t m_nearbyCharacters_m_size;   // +0x18
    uint32_t m_nearbyCharacters_m_capacityAndFlags;   // +0x1C
    uint32_t unk20;   // +0x20
    uint32_t unk24;   // +0x24
    uint32_t unk28;   // +0x28
    uint32_t unk2C;   // +0x2C
    uint32_t unk30;   // +0x30
    uint32_t unk34;   // +0x34
    uint32_t unk38;   // +0x38
    uint32_t unk3C;   // +0x3C
    uint32_t unk40;   // +0x40
    uint32_t unk44;   // +0x44
    uint32_t unk48;   // +0x48
    uint32_t unk4C;   // +0x4C
    uint32_t unk50;   // +0x50
    uint32_t unk54;   // +0x54
    uint32_t unk58;   // +0x58
    uint32_t unk5C;   // +0x5C
    uint32_t unk60;   // +0x60
    uint32_t unk64;   // +0x64
    uint32_t unk68;   // +0x68
    uint32_t unk6C;   // +0x6C
    uint32_t unk70;   // +0x70
    uint32_t unk74;   // +0x74
    hkbCharacterSetup* m_setup;   // +0x78
public:
    void setSetup(hkbCharacterSetup* object);
};

// Replaces the owner's child reference with `object`: one reference is added for the
// new child, the reference the slot held is dropped, and the owner is notified.
void hkbCharacter::setSetup(hkbCharacterSetup* setup)
{
    // The slot itself, so the old reference is read once and the slot is written once.
    hkbCharacterSetup** slot = &m_setup;

    if (setup != 0) {
        if (setup->refCount.memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = setup->refCount.value;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue + 1u) & 0xFFFFu);
            } while (_InterlockedCompareExchange((long*)&setup->refCount.value,
                                                 (long)newValue, (long)oldValue) != (long)oldValue);
        }
    }

    if (*slot != 0) {
        hkbCharacterSetup* oldObject = *slot;
        if (oldObject->refCount.memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = oldObject->refCount.value;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
            } while (_InterlockedCompareExchange((long*)&oldObject->refCount.value,
                                                 (long)newValue, (long)oldValue) != (long)oldValue);
            if ((uint16_t)newValue == 0)
                oldObject->Destroy();
        }
    }

    *slot = setup;
    return hkbCharacter_refreshOutput(this);
}
}   // namespace ns_hkbCharacter_setSetup

// @f4 0x142ae1030  bsanimation/BShkbUtils.cpp:66
namespace ns_init_BSAnimationConstants_IgnorePrefixSC {
class BSFixedString;

extern BSFixedString BSAnimationConstants_IgnorePrefixSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSAnimationConstants_IgnorePrefixSC();

// src: The initializer's string literal supplies the name.
void InitializeX_FixedString()
{
    BSFixedString_ctor_char(&BSAnimationConstants_IgnorePrefixSC, "x_");
    atexit_atonexit(atexit_BSAnimationConstants_IgnorePrefixSC);
}
}   // namespace ns_init_BSAnimationConstants_IgnorePrefixSC

// @f4 0x142ae1070  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BShkbUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BShkbUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BShkbUtils, 0);
}

// @f4 0x142ae1080  bsanimation/BShkbUtils.cpp:70
namespace ns_init_StateNamePrefixSC {
class BSFixedString;

extern BSFixedString StateNamePrefixSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_StateNamePrefixSC();

// src: The initializer's string literal supplies the name.
void InitializeIState_FixedString()
{
    BSFixedString_ctor_char(&StateNamePrefixSC, "iState_");
    atexit_atonexit(atexit_StateNamePrefixSC);
}
}   // namespace ns_init_StateNamePrefixSC

// @f4 0x142ae10b0  bsanimation/BShkbUtils.cpp:78
namespace ns_init_bIgnoreNIFFlagsS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bIgnoreNIFFlagsS;   // INISetting "bIgnoreNIFFlags:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bIgnoreNIFFlagsS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bIgnoreNIFFlags:Animation": registers it with the INISettingCollection.
// src: STRING "bIgnoreNIFFlags:Animation" (the key of the setting at bIgnoreNIFFlagsS)
void InitINISetting_bIgnoreNIFFlags_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bIgnoreNIFFlagsS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bIgnoreNIFFlagsS);
}
}   // namespace ns_init_bIgnoreNIFFlagsS

// @f4 0x142ae1110  bsanimation/BShkbUtils.cpp:76
namespace ns_init_bRandomizeGraphSeedS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bRandomizeGraphSeedS;   // INISetting "bRandomizeGraphSeed:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bRandomizeGraphSeedS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bRandomizeGraphSeed:Animation": registers it with the INISettingCollection.
// src: STRING "bRandomizeGraphSeed:Animation" (the key of the setting at bRandomizeGraphSeedS)
void InitINISetting_bRandomizeGraphSeed_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bRandomizeGraphSeedS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bRandomizeGraphSeedS);
}
}   // namespace ns_init_bRandomizeGraphSeedS

// @f4 0x142ae1170  bsanimation/BShkbUtils.cpp:77
namespace ns_init_bShowPoseTransformWarningsS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bShowPoseTransformWarningsS;   // INISetting "bShowPoseTransformWarnings:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bShowPoseTransformWarningsS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bShowPoseTransformWarnings:Animation": registers it with the INISettingCollection.
// src: STRING "bShowPoseTransformWarnings:Animation" (the key of the setting at bShowPoseTransformWarningsS)
void InitINISetting_bShowPoseTransformWarnings_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bShowPoseTransformWarningsS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bShowPoseTransformWarningsS);
}
}   // namespace ns_init_bShowPoseTransformWarningsS

// @f4 0x142bfc8a0
namespace ns_atexit_BSAnimationConstants_IgnorePrefixSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSAnimationConstants_IgnorePrefixSC;
void BSFixedString_dtor(void *object);

void atexit_BSAnimationConstants_IgnorePrefixSC() { BSFixedString_dtor(&BSAnimationConstants_IgnorePrefixSC); }
}   // namespace ns_atexit_BSAnimationConstants_IgnorePrefixSC

// @f4 0x142bfc8c0
namespace ns_atexit_StateNamePrefixSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StateNamePrefixSC;
void BSFixedString_dtor(void *object);

void atexit_StateNamePrefixSC() { BSFixedString_dtor(&StateNamePrefixSC); }
}   // namespace ns_atexit_StateNamePrefixSC

// @f4 0x142bfc8d0
namespace ns_atexit_bIgnoreNIFFlagsS {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bIgnoreNIFFlagsS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bIgnoreNIFFlags:Animation" (the key of the setting at bIgnoreNIFFlagsS)
void DestroyINISetting_bIgnoreNIFFlags_Animation()
{
	bIgnoreNIFFlagsS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bIgnoreNIFFlagsS));
	Setting_dtor(&bIgnoreNIFFlagsS);
}
}   // namespace ns_atexit_bIgnoreNIFFlagsS

// @f4 0x142bfc910
namespace ns_atexit_bRandomizeGraphSeedS {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bRandomizeGraphSeedS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bRandomizeGraphSeed:Animation" (the key of the setting at bRandomizeGraphSeedS)
void DestroyINISetting_bRandomizeGraphSeed_Animation()
{
	bRandomizeGraphSeedS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bRandomizeGraphSeedS));
	Setting_dtor(&bRandomizeGraphSeedS);
}
}   // namespace ns_atexit_bRandomizeGraphSeedS

// @f4 0x142bfc950
namespace ns_atexit_bShowPoseTransformWarningsS {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bShowPoseTransformWarningsS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bShowPoseTransformWarnings:Animation" (the key of the setting at bShowPoseTransformWarningsS)
void DestroyINISetting_bShowPoseTransformWarnings_Animation()
{
	bShowPoseTransformWarningsS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bShowPoseTransformWarningsS));
	Setting_dtor(&bShowPoseTransformWarningsS);
}
}   // namespace ns_atexit_bShowPoseTransformWarningsS
