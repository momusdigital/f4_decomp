// Functions of Havok/behavior/utilities/utils/hkbBehaviorQueryUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include "shared/hkPseudoRandomGenerator.h"
#include "shared/hkStringMapOperations.h"
#include "shared/hkbEventBase.h"
#include "shared/hkCachedHashMap.h"
#include "hkbContext.h"
#include "shared/hkbEvent.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbVariableBounds.h"
#include "shared/hkbVariableValue.h"
#include "shared/hkbProjectData.h"
#include "shared/hkbSpatialQueryInterface.h"

// @f4 0x141a7fb80  Havok/behavior/utilities/utils/hkbBehaviorQueryUtils.cpp:174
namespace ns_hkbBehaviorQueryUtils_getReferencedBundles {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141a7fb80; hkbClipGenerator, hkbUtils::NodeBehaviorPair); struct hkbUtils::NodeBehaviorPair per projectanarchy_2013 Source/Behavior/Behavior/Utils/hkbUtils.h:52; hkCachedHashMap ctor/dtor declared as in Havok 2014.1 Common/Base/Container/StringMap/hkCachedHashMap.h:25,28 (the generated layout header had an uncallable member-template ctor and no dtor)
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkbBehaviorQueryUtils::getReferencedBundles (0x141a7fb80, 1059 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?getReferencedBundles@hkbBehaviorQueryUtils@@SAHPEBVhkbBehaviorGraph@@AEAV?$hkArray@UhkbAssetBundleStringData@@UhkContainerHeapAllocator@@@@@Z
// signature:  public: static int __cdecl hkbBehaviorQueryUtils::getReferencedBundles(class hkbBehaviorGraph const *,class hkArray<struct hkbAssetBundleStringData,struct hkContainerHeapAllocator> &)
// params:     hkbBehaviorGraph const * behavior, hkArray<hkbAssetBundleStringData,hkContainerHeapAllocator> & referencedBundlesOut
// locals:     nodeInfos, bundleNameToIdxMap  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1414b01c0 hkStringPtr::~hkStringPtr
// callee:     0x1414d7140 hkArrayUtil::_reserve
// callee:     0x1414b0100 hkStringPtr::hkStringPtr
// callee:     0x1418821c0 hkbUtils::collectNodesLeafFirst
// callee:     0x1417c88c0 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>::hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
// callee:     0x1417c8ba0 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>::findOrInsertKey
// callee:     0x1417c8e20 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>::getValue
// callee:     0x1414d7200 hkArrayUtil::_reserveMore
// callee:     0x1414b0180 hkStringPtr::hkStringPtr
// callee:     0x1417c8910 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>::~hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
//   note:     hkStringPtr::~hkStringPtr is a member of the shared hkStringPtr: public: __cdecl hkStringPtr::~hkStringPtr(void)
//   note:     hkArrayUtil::_reserve is a member of the shared hkArrayUtil: public: static struct hkResult __cdecl hkArrayUtil::_reserve(class hkMemoryAllocator &,void *,int,int)
//   note:     hkStringPtr::hkStringPtr is a member of the shared hkStringPtr: public: __cdecl hkStringPtr::hkStringPtr(void)
//   note:     hkArrayUtil::_reserveMore is a member of the shared hkArrayUtil: public: static void __cdecl hkArrayUtil::_reserveMore(class hkMemoryAllocator &,void *,int)
//   note:     hkStringPtr::hkStringPtr is a member of the shared hkStringPtr: public: __cdecl hkStringPtr::hkStringPtr(class hkStringPtr const &)
// vcalls:     through vtable slots +0x20 (slot 4)
//   vtable:   hkbBehaviorGraph: base hkbGenerator: base hkbNode: slot 9 (+0x48) holds hkbStateListener::onEnterImplementation, not a hkbNode member (folded code or pure virtual)
//   vtable:   hkbBindable: virtuals declared in vftable order (4 entries)
//   vtable:   hkbGenerator: base hkbNode: slot 9 (+0x48) holds hkbStateListener::onEnterImplementation, not a hkbNode member (folded code or pure virtual)
//   vtable:   hkbNode: slot 9 (+0x48) holds hkbStateListener::onEnterImplementation, not a hkbNode member (folded code or pure virtual)
// lines:      34 statement groups from the dev PDB line table (1.10.155 rva 0x1a7fb70, relocations only)
//   +0x00..+0x1e hkbbehaviorqueryutils.cpp:174  10 ins
//   +0x1f..+0x28 hkbbehaviorqueryutils.cpp:175  3 ins
//   +0x29..+0x2b hkbbehaviorqueryutils.cpp:174  1 ins
//   +0x2c..+0xaa hkbbehaviorqueryutils.cpp:175  34 ins  calls ??1hkStringPtr@@QEAA@XZ, qword ptr [rax + 0x20], ??1hkStringPtr@@QEAA@XZ
//   +0xab..+0xae hkbbehaviorqueryutils.cpp:178  1 ins
//   +0xaf..+0xb1 hkbbehaviorqueryutils.cpp:177  1 ins
//   +0xb2..+0xb5 hkbbehaviorqueryutils.cpp:175  1 ins
//   +0xb6..+0x1cc hkbbehaviorqueryutils.cpp:178  71 ins  calls ?_reserve@hkArrayUtil@@SA?AUhkResult@@AEAVhkMemoryAllocator@, ??1hkStringPtr@@QEAA@XZ, qword ptr [rax + 0x20], ??1hkStringPtr@@QEAA@XZ, ??0hkStringPtr@@QEAA@XZ
//   +0x1cd..+0x1d5 hkbbehaviorqueryutils.cpp:179  2 ins
//   +0x1d6..+0x1e7 hkbbehaviorqueryutils.cpp:182  4 ins
//   +0x1e8..+0x1f9 hkbbehaviorqueryutils.cpp:181  3 ins
//   +0x1fa..+0x1fe hkbbehaviorqueryutils.cpp:182  1 ins  calls ?collectNodesLeafFirst@hkbUtils@@SAXPEAVhkbNode@@PEBVhkbBeha
//   +0x1ff..+0x20d hkbbehaviorqueryutils.cpp:185  4 ins  calls ??0?$hkCachedHashMap@UhkStringMapOperations@@UhkContainerHea
//   +0x20e..+0x21c hkbbehaviorqueryutils.cpp:186  4 ins
//   +0x21d..+0x21f hkbbehaviorqueryutils.cpp:181  1 ins
//   +0x220..+0x228 hkbbehaviorqueryutils.cpp:189  2 ins
//   +0x229..+0x232 hkbbehaviorqueryutils.cpp:190  2 ins
//   +0x233..+0x243 hkbbehaviorqueryutils.cpp:194  3 ins
//   +0x244..+0x251 hkbbehaviorqueryutils.cpp:196  3 ins  calls ?findOrInsertKey@?$hkCachedHashMap@UhkStringMapOperations@@U
//   +0x252..+0x25e hkbbehaviorqueryutils.cpp:197  3 ins  calls ?getValue@?$hkCachedHashMap@UhkStringMapOperations@@UhkConta
//   +0x25f..+0x262 hkbbehaviorqueryutils.cpp:198  1 ins
//   +0x263..+0x265 hkbbehaviorqueryutils.cpp:197  1 ins
//   +0x266..+0x269 hkbbehaviorqueryutils.cpp:198  2 ins
//   +0x26a..+0x2bb hkbbehaviorqueryutils.cpp:200  20 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z, ??0hkStringPtr@@QEAA@XZ
//   +0x2bc..+0x2c9 hkbbehaviorqueryutils.cpp:202  4 ins
//   +0x2ca..+0x2cb hkbbehaviorqueryutils.cpp:204  1 ins
//   +0x2cc..+0x2d1 hkbbehaviorqueryutils.cpp:207  2 ins
//   +0x2d2..+0x318 hkbbehaviorqueryutils.cpp:210  17 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z, ??0hkStringPtr@@QEAA@AEBV0@@Z
//   +0x319..+0x330 hkbbehaviorqueryutils.cpp:186  6 ins  calls ??1?$hkCachedHashMap@UhkStringMapOperations@@UhkContainerHea
//   +0x331..+0x360 hkbbehaviorqueryutils.cpp:213  10 ins  calls qword ptr [rax + 0x20]
//   +0x361..+0x369 hkbbehaviorqueryutils.cpp:215  2 ins
//   +0x36a..+0x400 hkbbehaviorqueryutils.cpp:217  40 ins  calls ??1hkStringPtr@@QEAA@XZ, qword ptr [rax + 0x20], ??1hkStringPtr@@QEAA@XZ
//   +0x401..+0x404 hkbbehaviorqueryutils.cpp:220  1 ins
//   +0x405..+0x422 hkbbehaviorqueryutils.cpp:221  11 ins
//   statement order: 174 175 174 175 178 177 175 178 179 182 181 182 185 186 181 189 190 194 196 197 198 197 198 200 202 204 207 210 186 213 215 217 220 221
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkbBehaviorQueryUtils.obj  (module hkbBehaviorQueryUtils.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Behavior/Utilities/Utils/hkbBehaviorQueryUtils.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Utilities/hkbUtilities.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH _UNICODE UNICODE
// class hdr:  Havok/behavior/utilities/utils/hkbbehaviorqueryutils.h:28
// types:      29 defined here, 25 forward-declared, 8 enums; UNRESOLVED: Dummy (no class record in the PDB facts)
// no record:  Dummy (the PDB facts have no class record; forward-declared only)
// enums:      hkJobSpuType, hkJobType, hkbBehaviorGraph::VariableMode, hkbNode::CloneState, hkbNodeInfo::Flags, hkbNodeType, hkbStateMachine::StartStateMode, hkbStateMachine::StateMachineSelfTransitionMode (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

class Dummy;
struct hkJob;
struct hkbAssetBundleStringData;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBehaviorGraphStringData;
class hkbBehaviorJob;
class hkbBehaviorQueryUtils;
class hkbBindable;
class hkbBindableCollector;
class hkbCustomIdSelector;
class hkbEventInfo;
class hkbGenerateNodesJob;
struct hkbGenerateNodesJobNodeSetup;
class hkbGenerator;
class hkbGeneratorSyncInfo;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
struct hkbNodePartitionInfo;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
struct hkbSyncVariableSetup;
class hkbUtils;
class hkbVariableInfo;
class hkbVariableValueSet;
enum hkJobSpuType {};   // enumerators are not in the PDB facts
enum hkJobType {};   // enumerators are not in the PDB facts
enum hkbNodeType {};   // enumerators are not in the PDB facts
// Havok/behavior/utilities/utils/hkbbehaviorqueryutils.h:28  (size 0x1)
class hkbBehaviorQueryUtils
{
public:
    static int getReferencedBundles(hkbBehaviorGraph const * behavior, hkArray<hkbAssetBundleStringData,hkContainerHeapAllocator> & referencedBundlesOut);   // the target
};
// havok/source/behavior/behavior/node/hkbbindable.h:30  (size 0x30)
class hkbBindable : public hkReferencedObject
{
public:
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkbBindable();   // slot 0 (+0x0)
    virtual void collectBindables(hkbBindableCollector & collector);   // slot 4 (+0x20)
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup & syncVariableSetup, hkbBehaviorGraph & rootBehavior, bool reverse);   // slot 5 (+0x28)
    virtual void copyVariableToEnable(hkbSyncVariableSetup & syncVariableSetup, hkbBehaviorGraph & rootBehavior);   // slot 6 (+0x30)
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;   // 0x10
    hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;   // 0x18
    hkBool m_areBindablesCached;   // 0x28
    hkBool m_hasEnableChanged;   // 0x29
};
// havok/source/behavior/behavior/node/hkbnode.h:191  (size 0x50)
class hkbNode : public hkbBindable
{
public:
    enum CloneState {};   // enumerators are not in the PDB facts
    // virtual list not emitted: slot 9 (+0x48) holds hkbStateListener::onEnterImplementation, not a hkbNode member (folded code or pure virtual)
    unsigned __int64 m_userData;   // 0x30
    hkStringPtr m_name;   // 0x38
    unsigned short m_id;   // 0x40
    hkEnum<hkbNode::CloneState,signed char> m_cloneState;   // 0x42
    hkEnum<hkbNodeType,unsigned char> m_type;   // 0x43
    hkbNodeInfo* m_nodeInfo;   // 0x48
};
// havok/source/behavior/behavior/generator/hkbgenerator.h:25  (size 0x88)
class hkbGenerator : public hkbNode
{
public:
    // virtual list not emitted: base hkbNode: slot 9 (+0x48) holds hkbStateListener::onEnterImplementation, not a hkbNode member (folded code or pure virtual)
    hkbGeneratorPartitionInfo m_partitionInfo;   // 0x50
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
    char m_pad[4];   // 0x80
};
// havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h:40  (size 0x1b0)
class hkbBehaviorGraph : public hkbGenerator
{
public:
    class GenerateWorkingData;
    class GlobalTransitionData;
    struct StateMachineInfo;
    enum VariableMode {};   // enumerators are not in the PDB facts
    // havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h:244  (size 0x60)
    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<hkbBehaviorGraph::StateMachineInfo,hkContainerHeapAllocator> m_stateMachineInfos;   // 0x10
        hkArray<int,hkContainerHeapAllocator> m_eventlessGlobalTransitionStateMachineIndices;   // 0x20
        hkPointerMap<hkbStateMachine *,int,hkContainerHeapAllocator> m_stateMachineTemplateToIndexMap;   // 0x30
        hkPointerMap<int,hkArray<int,hkContainerHeapAllocator> *,hkContainerHeapAllocator> m_eventToStateMachineInfoIndices;   // 0x40
        hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator> m_idToStateMachineTemplateMap;   // 0x50
    };
    // virtual list not emitted: base hkbGenerator: base hkbNode: slot 9 (+0x48) holds hkbStateListener::onEnterImplementation, not a hkbNode member (folded code or pure virtual)
    hkEnum<hkbBehaviorGraph::VariableMode,signed char> m_variableMode;   // 0x88
    hkArray<unsigned short,hkContainerHeapAllocator> m_uniqueIdPool;   // 0x90
    hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;   // 0xa0
    hkArray<int,hkContainerHeapAllocator> m_mirroredExternalIdMap;   // 0xa8
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;   // 0xb8
    hkRefPtr<hkbGenerator> m_rootGenerator;   // 0xc0
    hkRefPtr<hkbBehaviorGraphData> m_data;   // 0xc8
    hkRefPtr<hkbBehaviorGraph> m_template;   // 0xd0
    hkbGenerator* m_rootGeneratorClone;   // 0xd8
    hkArray<hkbNodeInfo *,hkContainerHeapAllocator>* m_activeNodes;   // 0xe0
    hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> m_globalTransitionData;   // 0xe8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;   // 0xf0
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;   // 0xf8
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;   // 0x100
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;   // 0x108
    hkbVariableValueSet* m_variableValueSet;   // 0x110
    hkPointerMap<hkbNode *,hkbNode *,hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;   // 0x118
    hkPointerMap<hkbStateListener *,hkbStateListener *,hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;   // 0x120
    hkArray<hkbNode *,hkContainerHeapAllocator> m_recentlyCreatedClones;   // 0x128
    hkbNodePartitionInfo* m_nodePartitionInfo;   // 0x138
    int m_numIntermediateOutputs;   // 0x140
    hkArray<short,hkContainerHeapAllocator> m_intermediateOutputSizes;   // 0x148
    hkArray<hkbGenerateNodesJob *,hkContainerHeapAllocator> m_jobs;   // 0x158
    hkArray<void *,hkContainerHeapAllocator> m_allPartitionMemory;   // 0x168
    hkArray<int,hkContainerHeapAllocator> m_internalToRootVariableIdMap;   // 0x178
    hkArray<int,hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;   // 0x188
    hkArray<int,hkContainerHeapAllocator> m_internalToRootAttributeIdMap;   // 0x198
    unsigned short m_nextUniqueId;   // 0x1a8
    hkBool m_isActive;   // 0x1aa
    hkBool m_isLinked;   // 0x1ab
    hkBool m_updateActiveNodes;   // 0x1ac
    hkBool m_updateActiveNodesForEnable;   // 0x1ad
    hkBool m_checkNodeValidity;   // 0x1ae
    hkBool m_stateOrTransitionChanged;   // 0x1af
};
// havok/source/behavior/behavior/node/hkbnodeinfo.h:52  (size 0x40)
struct hkbNodeInfo
{
    enum Flags {};   // enumerators are not in the PDB facts
    hkbNode* m_nodeTemplate;   // 0x0
    hkbNode* m_nodeClone;   // 0x8
    hkbBehaviorGraph* m_behavior;   // 0x10
    hkbNode* m_rootwardmostParentClone;   // 0x18
    hkbNode* m_parentClone;   // 0x20
    hkArray<hkbNodeChildInfo,hkContainerHeapAllocator> m_activeChildren;   // 0x28
    short m_index;   // 0x38
    unsigned char m_numParents;   // 0x3a
    unsigned char m_countParents;   // 0x3b
    hkFlags<hkbNodeInfo::Flags,signed char> m_flags;   // 0x3c
};
// havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h:23  (size 0xa8)
class hkbGeneratorSyncInfo
{
public:
    struct ActiveInterval;
    struct SyncPoint;
    // havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h:57  (size 0x8)
    struct SyncPoint
    {
        int m_id;   // 0x0
        float m_time;   // 0x4
    };
    // havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h:78  (size 0x14)
    struct ActiveInterval
    {
        hkbGeneratorSyncInfo::SyncPoint m_syncPoints[2];   // 0x0
        float m_fraction;   // 0x10
    };
    hkbGeneratorSyncInfo::SyncPoint m_syncPoints[16];   // 0x0
    float m_duration;   // 0x80
    float m_localTime;   // 0x84
    float m_playbackSpeed;   // 0x88
    char m_numSyncPoints;   // 0x8c
    hkBool m_isCyclic;   // 0x8d
    hkBool m_isMirrored;   // 0x8e
    hkBool m_isAdditive;   // 0x8f
    hkbGeneratorSyncInfo::ActiveInterval m_activeInterval;   // 0x90
    float m_nativePlaybackSpeed;   // 0xa4
};
// Havok/behavior/behavior/statemachine/hkbstatemachine.h:44  (size 0x148)
class hkbStateMachine : public hkbGenerator
{
public:
    struct ActiveTransitionInfo;
    struct DelayedTransitionInfo;
    class StateInfo;
    class TransitionInfoArray;
    enum StartStateMode {};   // enumerators are not in the PDB facts
    enum StateMachineSelfTransitionMode {};   // enumerators are not in the PDB facts
    hkbEvent m_eventToSendWhenStateOrTransitionChanges;   // 0x88
    hkRefPtr<hkbCustomIdSelector> m_startStateIdSelector;   // 0xa0
    int m_startStateId;   // 0xa8
    int m_returnToPreviousStateEventId;   // 0xac
    int m_randomTransitionEventId;   // 0xb0
    int m_transitionToNextHigherStateEventId;   // 0xb4
    int m_transitionToNextLowerStateEventId;   // 0xb8
    int m_syncVariableIndex;   // 0xbc
    int m_currentStateId;   // 0xc0
    hkBool m_wrapAroundStateId;   // 0xc4
    char m_maxSimultaneousTransitions;   // 0xc5
    hkEnum<hkbStateMachine::StartStateMode,signed char> m_startStateMode;   // 0xc6
    hkEnum<hkbStateMachine::StateMachineSelfTransitionMode,signed char> m_selfTransitionMode;   // 0xc7
    hkBool m_isActive;   // 0xc8
    hkArray<hkbStateMachine::StateInfo *,hkContainerHeapAllocator> m_states;   // 0xd0
    hkbStateMachine::TransitionInfoArray* m_wildcardTransitions;   // 0xe0
    hkPointerMap<int,int,hkContainerHeapAllocator>* m_stateIdToIndexMap;   // 0xe8
    hkArray<hkbStateMachine::ActiveTransitionInfo,hkContainerHeapAllocator> m_activeTransitions;   // 0xf0
    hkArray<unsigned char,hkContainerHeapAllocator> m_transitionFlags;   // 0x100
    hkArray<unsigned char,hkContainerHeapAllocator> m_wildcardTransitionFlags;   // 0x110
    hkArray<hkbStateMachine::DelayedTransitionInfo,hkContainerHeapAllocator> m_delayedTransitions;   // 0x120
    float m_timeInState;   // 0x130
    float m_lastLocalTime;   // 0x134
    int m_previousStateId;   // 0x138
    int m_nextStartStateIndexOverride;   // 0x13c
    hkBool m_stateOrTransitionChanged;   // 0x140
    hkBool m_echoNextUpdate;   // 0x141
    hkBool m_hasEventlessWildcardTransitions;   // 0x142
    unsigned short m_sCurrentStateIndexAndEntered;   // 0x144
};
// havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h:25  (size 0x70)
class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    hkArray<float,hkContainerHeapAllocator> m_attributeDefaults;   // 0x10
    hkArray<hkbVariableInfo,hkContainerHeapAllocator> m_variableInfos;   // 0x20
    hkArray<hkbVariableInfo,hkContainerHeapAllocator> m_characterPropertyInfos;   // 0x30
    hkArray<hkbEventInfo,hkContainerHeapAllocator> m_eventInfos;   // 0x40
    hkArray<hkbVariableBounds,hkContainerHeapAllocator> m_variableBounds;   // 0x50
    hkbVariableValueSet* m_variableInitialValues;   // 0x60
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;   // 0x68
};
// havok/source/behavior/behavior/linker/hkbsymbolidmap.h:18  (size 0x30)
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    hkArray<int,hkContainerHeapAllocator> m_internalToExternalMap;   // 0x10
    hkPointerMap<int,int,hkContainerHeapAllocator> m_externalToInternalMap;   // 0x20
};
// havok/source/behavior/behavior/variables/hkbvariablevalueset.h:17  (size 0x40)
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<hkbVariableValue,hkContainerHeapAllocator> m_wordVariableValues;   // 0x10
    hkArray<hkVector4f,hkContainerHeapAllocator> m_quadVariableValues;   // 0x20
    hkArray<hkRefVariant,hkContainerHeapAllocator> m_variantVariableValues;   // 0x30
};
// Havok/behavior/behavior/statemachine/hkbstatelistener.h:25  (size 0x10)
class hkbStateListener : public hkReferencedObject
{
public:
};
// Havok/behavior/behavior/multithreaded/cpu/hkbcpuutils.h:22  (size 0x10)
struct hkbNodePartitionInfo
{
    int m_cpuOutputIndex;   // 0x0
    int m_numNodesInPartition;   // 0x4
    int m_numGeneratorsInPartition;   // 0x8
    hkBool m_runOnSpu;   // 0xc
    hkBool m_requiresOwnOutput;   // 0xd
};
// havok/source/common/base/thread/jobqueue/hkjobqueue.h:60  (size 0x10)
struct hkJob
{
    unsigned char m_jobSubType;   // 0x0
    hkEnum<hkJobType,unsigned char> m_jobType;   // 0x1
    hkEnum<hkJobSpuType,unsigned char> m_jobSpuType;   // 0x2
    unsigned short m_size;   // 0x4
    short m_threadAffinity;   // 0x6
    unsigned char pad_0008[0x8];
};
// Havok/behavior/behavior/multithreaded/hkbbehaviorjob.h:25  (size 0x20)
class hkbBehaviorJob : public hkJob
{
public:
    hkbBehaviorGraph::GenerateWorkingData* m_behaviorGenerateData;   // 0x10
    unsigned char pad_0018[0x8];
};
// Havok/behavior/behavior/multithreaded/hkbbehaviorjob.h:127  (size 0x80)
class hkbGenerateNodesJob : public hkbBehaviorJob
{
public:
    struct CharacterInfo;
    struct VariableAndAttributeSetup;
    hkbGenerateNodesJob::CharacterInfo* m_characterInfo;   // 0x20
    hkbGenerateNodesJobNodeSetup* m_nodeSetups;   // 0x28
    hkbGeneratorOutput::Tracks* m_tracksTemplate;   // 0x30
    hkbGenerateNodesJob::VariableAndAttributeSetup* m_variableAndAttributeSetups;   // 0x38
    hkVector4f* m_intermediateOutputTracksBufferCpu;   // 0x40
    short* m_intermediateOutputSizesSpu;   // 0x48
    unsigned int* m_intermediateOutputTracksBufferOffsetCpu;   // 0x50
    int* m_childrenIndices;   // 0x58
    float* m_attributes;   // 0x60
    unsigned int m_intermediateOutputTotalTracksBufferSizeSpu;   // 0x68
    unsigned int m_numIntermediateOutputsCpu;   // 0x6c
    unsigned short m_tracksTemplateSizeBytes;   // 0x70
    short m_childrenIndicesSizeBytes;   // 0x72
    short m_numVariableAndAttributeSetups;   // 0x74
    unsigned short m_numAttributes;   // 0x76
    unsigned char m_numNodes;   // 0x78
    unsigned char m_numIntermediateOutputsSpu;   // 0x79
    char m_nodeSetupIndexOfRootNode;   // 0x7a
};
// havok/source/behavior/utilities/utils/hkbassetloader.h:23  (size 0x18)
struct hkbAssetBundleStringData
{
    hkStringPtr m_bundleName;   // 0x0
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_assetNames;   // 0x8
};
// Havok/behavior/behavior/utils/hkbutils.h:39  (size 0x1)
class hkbUtils
{
public:
    struct NodeBehaviorPair;
    static void collectNodesLeafFirst(hkbNode * rootNode, hkbBehaviorGraph const * behavior, int flags, hkArray<hkbUtils::NodeBehaviorPair,hkContainerTempAllocator> & nodeInfo);   // callee 0x1418821c0
};
// Havok/common/base/container/stringmap/hkcachedhashmap.h:14  (size 0x18)
template<> class hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
{
public:
    struct Elem;
    // callee (member template instance): hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>(hkStringMapOperations ops)   [??0?$hkCachedHashMap@UhkStringMapOperations@@UhkContainerHeapAllocator@@@@QEAA@UhkStringMapOperations@@@Z]
    hkCachedHashMap(hkStringMapOperations ops); ~hkCachedHashMap();   // callee 0x1417c88c0 (member template declaration)
    Dummy * findOrInsertKey(unsigned __int64 key, unsigned __int64 value);   // callee 0x1417c8ba0
    unsigned __int64 getValue(Dummy * it) const;   // callee 0x1417c8e20
    // callee (member template instance): ~hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>()   [??1?$hkCachedHashMap@UhkStringMapOperations@@UhkContainerHeapAllocator@@@@QEAA@XZ]
    hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>::Elem* m_elem;   // 0x0
    int m_numElems;   // 0x8
    int m_hashMod;   // 0xc
    hkStringMapOperations m_ops;   // 0x10
};

// rebuilt from the listing and PDB layouts (PC_PDB_2019 hkbClipGenerator, hkbUtils::NodeBehaviorPair; nodeinfo struct per projectanarchy_2013 Source/Behavior/Behavior/Utils/hkbUtils.h:52)
struct hkbUtils::NodeBehaviorPair
{
    hkbNode* m_nodeTemplate;
    hkbBehaviorGraph* m_behavior;
};

class hkbClipGenerator : public hkbGenerator
{
public:
    hkStringPtr m_animationBundleName;   // 0x88
    hkStringPtr m_animationName;   // 0x90
};

int hkbBehaviorQueryUtils::getReferencedBundles(const hkbBehaviorGraph* behavior, hkArray<hkbAssetBundleStringData>& referencedBundlesOut)
{
    referencedBundlesOut.clear();
    bool defaultBundleUsed = false;
    referencedBundlesOut.setSize(1);

    if (behavior)
    {
        hkArray<hkbUtils::NodeBehaviorPair>::Temp nodeInfos;
        hkbUtils::collectNodesLeafFirst(behavior->m_rootGenerator, behavior, 0, nodeInfos);

        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> bundleNameToIdxMap((hkStringMapOperations()));
        for (int i = 0; i < nodeInfos.getSize(); i++)
        {
            hkbNode* node = nodeInfos[i].m_nodeTemplate;
            if ((int)node->m_type == 4)
            {
                hkbClipGenerator* clip = (hkbClipGenerator*)node;
                hkbAssetBundleStringData* bundle;
                const char* name = clip->m_animationBundleName.cString();
                if (name)
                {
                    Dummy* it = bundleNameToIdxMap.findOrInsertKey((unsigned __int64)name, referencedBundlesOut.getSize());
                    int idx = (int)bundleNameToIdxMap.getValue(it);
                    if (idx == referencedBundlesOut.getSize())
                    {
                        referencedBundlesOut.expandOne();
                    }
                    bundle = &referencedBundlesOut[idx];
                }
                else
                {
                    bundle = &referencedBundlesOut[0];
                    defaultBundleUsed = true;
                }
                bundle->m_assetNames.pushBack(clip->m_animationName);
            }
        }
    }

    if (!defaultBundleUsed)
    {
        referencedBundlesOut.removeAt(0);
    }
    return referencedBundlesOut.getSize();
}
}   // namespace ns_hkbBehaviorQueryUtils_getReferencedBundles

// @f4 0x141a80400  Havok/behavior/utilities/utils/hkbBehaviorQueryUtils.cpp:389
#pragma push_macro("s_alloc")
namespace ns_hkbBehaviorQueryUtils_getHandIkTransforms {
#define s_alloc hkContainerHeapAllocator_s_alloc
#undef s_alloc

class hkbAnimationBindingSet;
class hkbGeneratorOutput;
class hkbCharacter;
class hkbBehaviorGraph;
class hkbWorld;
class hkbCharacterStringData;
class hkbHandIkDriverInfo;
// src: PC_PDB_2019 hkbHandIkTransforms
struct hkbHandIkTransforms
{
    hkQsTransformf m_shoulderTransform;
    hkQsTransformf m_shoulderSiblingTransform;
    hkQsTransformf m_elbowTransform;
    hkQsTransformf m_elbowSiblingTransform;
    hkQsTransformf m_wristTransform;
};
class hkbBlendCurveUtils
{
  public:
    enum BlendCurve : int;
};
// src: PC_PDB_2019 hkbHandIkDriverInfo
class hkbHandIkDriverInfo : public hkReferencedObject
{
  public:
    struct Hand
    {
        hkVector4f m_elbowAxisLS;
        hkVector4f m_backHandNormalLS;
        hkVector4f m_handOffsetLS;
        hkQuaternionf m_handOrienationOffsetLS;
        float m_maxElbowAngleDegrees, m_minElbowAngleDegrees;
        short m_shoulderIndex, m_shoulderSiblingIndex, m_elbowIndex, m_elbowSiblingIndex, m_wristIndex;
        hkBool m_enforceEndPosition, m_enforceEndRotation;
        hkStringPtr m_localFrameName;
    };
    virtual ~hkbHandIkDriverInfo();
    hkArray<Hand> m_hands;
    hkEnum<hkbBlendCurveUtils::BlendCurve, hkInt8> m_fadeInOutCurve;
};
// src: PC_PDB_2019 hkaSkeleton
class hkaSkeleton : public hkReferencedObject
{
  public:
    struct LocalFrameOnBone;
    struct Partition;
    virtual ~hkaSkeleton();
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<struct hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};
// src: PC_PDB_2019 hkbGeneratorOutput
class hkbGeneratorOutput
{
  public:
    enum TrackFlags : int;
    enum TrackTypes : int;
    struct TrackHeader
    {
        short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
        float m_onFraction;
        hkFlags<TrackFlags, hkInt8> m_flags;
        hkEnum<TrackTypes, hkInt8> m_type;
    };
    struct TrackMasterHeader
    {
        int m_numBytes, m_numTracks;
        char m_unused[8];
    };
    struct Tracks
    {
        TrackMasterHeader m_masterHeader;
        TrackHeader m_trackHeaders[1];
    };
    Tracks *m_tracks;
    bool m_deleteTracks;
    __forceinline int getNumData(int trackId) const
    {
        if (m_tracks->m_masterHeader.m_numTracks > trackId)
        {
            if (!m_tracks->m_trackHeaders[trackId].m_flags.anyIsSet(16))
                return m_tracks->m_trackHeaders[trackId].m_numData;
        }
        return 0;
    }
    __forceinline int getNumBoneTransforms() const
    {
        return getNumData(2);
    }
    __forceinline const hkQsTransformf *getPoseLocal() const
    {
        return reinterpret_cast<const hkQsTransformf *>(
            hkAddByteOffsetConst(m_tracks, m_tracks->m_trackHeaders[2].m_dataOffset));
    }
    __forceinline const hkQsTransformf &getWorldFromModel() const
    {
        return *reinterpret_cast<const hkQsTransformf *>(
            hkAddByteOffsetConst(m_tracks, m_tracks->m_trackHeaders[0].m_dataOffset));
    }
};
// src: PC_PDB_2019 hkbShapeSetup
struct hkbShapeSetup
{
  public:
    enum Type : int;
    float m_capsuleHeight;
    float m_capsuleRadius;
    hkStringPtr m_fileName;
    hkEnum<Type, hkInt8> m_type;
};
// src: PC_PDB_2019 hkbRigidBodySetup
struct hkbRigidBodySetup
{
  public:
    enum Type : int;
    unsigned int m_collisionFilterInfo;
    hkEnum<Type, hkInt8> m_type;
    hkbShapeSetup m_shapeSetup;
};
// src: PC_PDB_2019 hkbCharacterControllerSetup
struct hkbCharacterControllerSetup
{
  public:
    hkbRigidBodySetup m_rigidBodySetup;
    hkRefPtr<hkReferencedObject> m_controllerCinfo;
};
// src: PC_PDB_2019 hkbCharacterData
class hkbCharacterData : public hkReferencedObject
{
  public:
    virtual ~hkbCharacterData();
    hkbCharacterControllerSetup m_characterControllerSetup;
    hkVector4f m_modelUpMS;
    hkVector4f m_modelForwardMS;
    hkVector4f m_modelRightMS;
    hkArray<struct hkbVariableInfo> m_characterPropertyInfos;
    hkArray<int> m_numBonesPerLod;
    hkRefPtr<class hkbVariableValueSet> m_characterPropertyValues;
    hkRefPtr<class hkbFootIkDriverInfo> m_footIkDriverInfo;
    hkRefPtr<class hkbHandIkDriverInfo> m_handIkDriverInfo;
    hkRefPtr<hkReferencedObject> m_aiControlDriverInfo;
    hkRefPtr<hkbCharacterStringData> m_stringData;
    hkRefPtr<class hkbMirroredSkeletonInfo> m_mirroredSkeletonInfo;
    hkArray<short> m_boneAttachmentBoneIndices;
    hkArray<hkMatrix4f> m_boneAttachmentTransforms;
    float m_scale;
    short m_numHands;
    short m_numFloatSlots;
};
// src: PC_PDB_2019 hkbCharacterSetup
class hkbCharacterSetup : public hkReferencedObject
{
  public:
    virtual ~hkbCharacterSetup();
    hkArray<hkRefPtr<const class hkaSkeletonMapper>> m_retargetingSkeletonMappers;
    hkRefPtr<const class hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper;
    hkRefPtr<const hkaSkeletonMapper> m_animationToRagdollSkeletonMapper;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkRefPtr<hkbCharacterData> m_data;
    hkRefPtr<const hkaSkeleton> m_unscaledAnimationSkeleton;
    hkRefPtr<class hkaMirroredSkeleton> m_mirroredSkeleton;
    hkRefPtr<class hkbSymbolIdMap> m_characterPropertyIdMap;
    class hkCriticalSection *m_criticalSection;
};
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbAnimationBindingSet;
class hkaBoneAttachment;
class hkbEventQueue;
class hkbProjectAssetManager;
// src: PC_PDB_2019 hkbCharacter
class hkbCharacter : public hkReferencedObject
{
  public:
    virtual ~hkbCharacter();
    hkArray<hkbCharacter *, hkContainerHeapAllocator> m_nearbyCharacters;
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput *m_generatorOutput;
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
    hkbSpatialQueryInterface *m_spatialQueryInterface;
    hkbWorld *m_world;
    hkArray<hkaBoneAttachment *, hkContainerHeapAllocator> m_boneAttachments;
    hkbEventQueue *m_eventQueue;
    void *m_characterLuaState;
    hkbProjectAssetManager *m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
};
class hkaSkeletonUtils
{
  public:
    static void transformLocalPoseToModelPose(int, const short *, const hkQsTransformf *__restrict,
                                              hkQsTransformf *__restrict);
    static void transformLocalPoseToWorldPose(int, const short *, const hkQsTransformf &,
                                              const hkQsTransformf *__restrict, hkQsTransformf *__restrict);
};
// src: PC_PDB_2019 hkbBehaviorQueryUtils
class hkbBehaviorQueryUtils
{
  public:
    enum CoordinateSpace
    {
        LOCAL_SPACE,
        MODEL_SPACE,
        WORLD_SPACE
    };
    static int getHandIkTransforms(const hkbCharacter *character,
                                   hkArray<hkbHandIkTransforms> &handIndexToTransformsOut,
                                   CoordinateSpace coordinateSpace);
};
static_assert(sizeof(hkbCharacter) == 216, "character layout");
static_assert(sizeof(hkbCharacterSetup) == 104, "character setup layout");
static_assert(sizeof(hkbCharacterData) == 240, "character data layout");
static_assert(sizeof(hkaSkeleton) == 136, "skeleton layout");
static_assert(sizeof(hkbHandIkTransforms) == 240, "hand transforms layout");
static_assert(sizeof(hkbHandIkDriverInfo::Hand) == 96, "hand layout");
static_assert(sizeof(hkbHandIkDriverInfo) == 40, "hand driver info layout");
static_assert(sizeof(hkbGeneratorOutput) == 16, "generator output layout");
static_assert(sizeof(hkbGeneratorOutput::Tracks) == 32, "tracks layout");
static __forceinline void getBoneTransform(const hkbGeneratorOutput &output, const hkQsTransformf *pose,
                                           short boneIndex, hkQsTransformf &transform)
{
    if (boneIndex >= 0 && boneIndex < output.getNumBoneTransforms())
    {
        const hkQsTransformf &source = pose[boneIndex];
        transform = source;
    }
    else
        transform.setZero();
}
// src: PC_PDB_2019 0x141a80400
int hkbBehaviorQueryUtils::getHandIkTransforms(const hkbCharacter *character,
                                               hkArray<hkbHandIkTransforms> &handIndexToTransformsOut,
                                               CoordinateSpace coordinateSpace)
{
    handIndexToTransformsOut.clear();
    if (character)
    {
        const hkbGeneratorOutput *output = character->m_generatorOutput;
        if (output && character->m_setup && character->m_setup->m_data)
        {
            const hkbHandIkDriverInfo *info = character->m_setup->m_data->m_handIkDriverInfo;
            if (info)
            {
                const hkaSkeleton *skeleton = character->m_setup->m_animationSkeleton;
                if (skeleton)
                {
                    handIndexToTransformsOut.reserve(info->m_hands.getSize());
                    const hkQsTransformf *pose = 0;
                    hkArray<hkQsTransformf> convertedPose(
                        coordinateSpace != LOCAL_SPACE ? output->getNumBoneTransforms() : 0);
                    switch (coordinateSpace)
                    {
                    case LOCAL_SPACE:
                        pose = output->getPoseLocal();
                        break;
                    case MODEL_SPACE: {
                        const hkQsTransformf *localPose = output->getPoseLocal();
                        hkaSkeletonUtils::transformLocalPoseToModelPose(output->getNumBoneTransforms(),
                                                                        skeleton->m_parentIndices.begin(), localPose,
                                                                        convertedPose.begin());
                        pose = convertedPose.begin();
                        break;
                    }
                    case WORLD_SPACE: {
                        const hkQsTransformf *localPose = output->getPoseLocal();
                        const hkQsTransformf &worldFromModel = output->getWorldFromModel();
                        hkaSkeletonUtils::transformLocalPoseToWorldPose(
                            output->getNumBoneTransforms(), skeleton->m_parentIndices.begin(), worldFromModel,
                            localPose, convertedPose.begin());
                        pose = convertedPose.begin();
                        break;
                    }
                    }
                    for (int i = 0; i < info->m_hands.getSize(); ++i)
                    {
                        const hkbHandIkDriverInfo::Hand &hand = info->m_hands[i];
                        hkbHandIkTransforms &transforms = handIndexToTransformsOut.expandOne();
                        getBoneTransform(*output, pose, hand.m_shoulderIndex, transforms.m_shoulderTransform);
                        getBoneTransform(*output, pose, hand.m_shoulderSiblingIndex,
                                         transforms.m_shoulderSiblingTransform);
                        getBoneTransform(*output, pose, hand.m_elbowIndex, transforms.m_elbowTransform);
                        getBoneTransform(*output, pose, hand.m_elbowSiblingIndex, transforms.m_elbowSiblingTransform);
                        getBoneTransform(*output, pose, hand.m_wristIndex, transforms.m_wristTransform);
                    }
                }
            }
        }
    }
    return handIndexToTransformsOut.getSize();
}
}   // namespace ns_hkbBehaviorQueryUtils_getHandIkTransforms
#pragma pop_macro("s_alloc")

// @f4 0x141a808b0  Havok/behavior/utilities/utils/hkbBehaviorQueryUtils.cpp:461
namespace ns_hkbBehaviorQueryUtils_getFootIkTransforms {
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
};
class hkbFootIkDriverInfo : public hkReferencedObject {
public:
  struct Leg {
    hkVector4f m_kneeAxisLS, m_footEndLS;
    float m_footPlantedAnkleHeightMS, m_footRaisedAnkleHeightMS,
        m_maxAnkleHeightMS, m_minAnkleHeightMS, m_maxKneeAngleDegrees,
        m_minKneeAngleDegrees, m_maxAnkleAngleDegrees;
    short m_hipIndex, m_hipSiblingIndex, m_kneeIndex, m_kneeSiblingIndex,
        m_ankleIndex;
  };
  hkArray<Leg> m_legs;
};
class hkbCharacterData : public hkReferencedObject {
public:
  char m_characterProperties[136];
  hkbFootIkDriverInfo *m_footIkDriverInfo;
};
class hkbCharacterSetup : public hkReferencedObject {
public:
  hkArray<void *> m_retargetingSkeletonMappers;
  hkaSkeleton *m_animationSkeleton;
  void *m_ragdollToAnimationSkeletonMapper, *m_animationToRagdollSkeletonMapper,
      *m_animationBindingSet;
  hkbCharacterData *m_data;
};
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    unsigned char m_flags, m_type;
    short m_unused;
  };
  struct Tracks {
    int m_numBytes, m_numTracks, m_unused[2];
    TrackHeader m_trackHeaders[1];
  };
  Tracks *m_tracks;
  bool isValid(int i) const { return m_tracks->m_numTracks > i && !(m_tracks->m_trackHeaders[i].m_flags & 16); }
  int getNumData(int i) const { return m_tracks->m_trackHeaders[i].m_numData; }
  int getNumPoseLocal() const {
    int n = isValid(2) ? getNumData(2) : 0;
    return n;
  }
  const hkQsTransformf *track(int index) const {
    return reinterpret_cast<const hkQsTransformf *>(
        reinterpret_cast<const char *>(m_tracks) +
        m_tracks->m_trackHeaders[index].m_dataOffset);
  }
};
class hkbCharacter : public hkReferencedObject {
public:
  hkArray<void *> m_nearbyCharacters;
  hkUlong m_userData;
  short m_currentLod, m_numTracksInLod;
  hkbGeneratorOutput *m_generatorOutput;
  hkStringPtr m_name;
  void *m_ragdollDriver, *m_ragdollInterface, *m_characterControllerDriver,
      *m_footIkDriver, *m_handIkDriver, *m_dockingDriver, *m_aiControlDriver;
  hkbCharacterSetup *m_setup;
};
struct hkbFootIkTransforms {
  hkQsTransformf m_hipTransform, m_kneeTransform, m_ankleTransform;
};
class hkaSkeletonUtils {
public:
  static void transformLocalPoseToModelPose(int, const short *,
                                            const hkQsTransformf *__restrict,
                                            hkQsTransformf *__restrict);
  static void transformLocalPoseToWorldPose(int, const short *,
                                            const hkQsTransformf &,
                                            const hkQsTransformf *__restrict,
                                            hkQsTransformf *__restrict);
};
class hkbBehaviorQueryUtils {
public:
  enum CoordinateSpace { LOCAL, MODEL, WORLD };
  static int getFootIkTransforms(const hkbCharacter *,
                                 hkArray<hkbFootIkTransforms> &,
                                 CoordinateSpace);
};

// src: PC_PDB_2019 0x141a808b0
int hkbBehaviorQueryUtils::getFootIkTransforms(
    const hkbCharacter *character,
    hkArray<hkbFootIkTransforms> &footIndexToTransformsOut,
    CoordinateSpace coordinateSpace) {
  footIndexToTransformsOut.clear();
  if (character && character->m_generatorOutput && character->m_setup &&
      character->m_setup->m_data) {
    const hkbGeneratorOutput *output = character->m_generatorOutput;
    const hkbFootIkDriverInfo *info =
        character->m_setup->m_data->m_footIkDriverInfo;
    if (info) {
      const hkaSkeleton *skeleton = character->m_setup->m_animationSkeleton;
      if (skeleton) {
        footIndexToTransformsOut.reserve(info->m_legs.getSize());
        const hkQsTransformf *pose = 0;
        hkArray<hkQsTransformf> converted(
            coordinateSpace != LOCAL ? output->getNumPoseLocal() : 0);
        switch (coordinateSpace) {
        case LOCAL:
          pose = output->track(2);
          break;
        case MODEL: {
          const hkQsTransformf *local = output->track(2);
          hkaSkeletonUtils::transformLocalPoseToModelPose(
              (output->m_tracks->m_numTracks > 2 &&
                       !(output->m_tracks->m_trackHeaders[2].m_flags & 16)
                   ? output->m_tracks->m_trackHeaders[2].m_numData
                   : 0),
              skeleton->m_parentIndices.begin(), local, converted.begin());
          pose = converted.begin();
          break;
        }
        case WORLD: {
          const hkQsTransformf *local = output->track(2);
          const hkQsTransformf &world = *output->track(0);
          hkaSkeletonUtils::transformLocalPoseToWorldPose(
              (output->m_tracks->m_numTracks > 2 &&
                       !(output->m_tracks->m_trackHeaders[2].m_flags & 16)
                   ? output->m_tracks->m_trackHeaders[2].m_numData
                   : 0),
              skeleton->m_parentIndices.begin(), world, local,
              converted.begin());
          pose = converted.begin();
          break;
        }
        }
        for (int i = 0; i < info->m_legs.getSize(); ++i) {
          const hkbFootIkDriverInfo::Leg &leg = info->m_legs[i];
          hkbFootIkTransforms &transforms =
              footIndexToTransformsOut.expandOne();
          if (leg.m_hipIndex >= 0 &&
              leg.m_hipIndex <
                  (output->m_tracks->m_numTracks > 2 &&
                           !(output->m_tracks->m_trackHeaders[2].m_flags & 16)
                       ? output->m_tracks->m_trackHeaders[2].m_numData
                       : 0))
            transforms.m_hipTransform = pose[leg.m_hipIndex];
          else
            transforms.m_hipTransform.setZero();
          if (leg.m_kneeIndex >= 0 &&
              leg.m_kneeIndex <
                  (output->m_tracks->m_numTracks > 2 &&
                           !(output->m_tracks->m_trackHeaders[2].m_flags & 16)
                       ? output->m_tracks->m_trackHeaders[2].m_numData
                       : 0))
            transforms.m_kneeTransform = pose[leg.m_kneeIndex];
          else
            transforms.m_kneeTransform.setZero();
          if (leg.m_ankleIndex >= 0 &&
              leg.m_ankleIndex <
                  (output->m_tracks->m_numTracks > 2 &&
                           !(output->m_tracks->m_trackHeaders[2].m_flags & 16)
                       ? output->m_tracks->m_trackHeaders[2].m_numData
                       : 0))
            transforms.m_ankleTransform = pose[leg.m_ankleIndex];
          else
            transforms.m_ankleTransform.setZero();
        }
      }
    }
  }
  return footIndexToTransformsOut.getSize();
}
}   // namespace ns_hkbBehaviorQueryUtils_getFootIkTransforms

// @f4 0x141a80fd0  Havok/behavior/utilities/utils/hkbBehaviorQueryUtils.cpp:611
namespace ns_hkbBehaviorQueryUtils_getNodesByName {
enum hkbNodeType { NODE_TYPE_INVALID };
class hkbNode {
public:
  char m_bindings[48];
  hkUlong m_userData;
  hkStringPtr m_name;
  unsigned short m_id;
  unsigned char m_cloneState, m_type;
};
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
class hkbBehaviorGraph;
struct hkbNodeInfo {
  hkbNode *m_nodeTemplate;
  hkbNode *m_nodeClone;
  hkbBehaviorGraph *m_behavior;
};
class hkbBehaviorGraph {
public:
  char m_graphState[192];
  hkbNode *m_rootGenerator;
  void *m_data, *m_template, *m_rootGeneratorClone;
  hkArray<hkbNodeInfo *> *m_activeNodes;
};
class hkbUtils {
public:
  struct NodeBehaviorPair {
    hkbNode *m_nodeTemplate;
    hkbBehaviorGraph *m_behavior;
  };
  static void
  collectNodesLeafFirst(hkbNode *, const hkbBehaviorGraph *, int,
                        hkArray<NodeBehaviorPair, hkContainerTempAllocator> &);
};
class hkbBehaviorQueryUtils {
public:
  static int getNodesByName(const hkbBehaviorGraph *, const char *,
                            hkArray<hkbUtils::NodeBehaviorPair> &, hkbNodeType,
                            int);
};
// src: PC_PDB_2019 0x141a80fd0
int hkbBehaviorQueryUtils::getNodesByName(
    const hkbBehaviorGraph *behavior, const char *nodeName,
    hkArray<hkbUtils::NodeBehaviorPair> &nodesOut, hkbNodeType type,
    int flags) {
  nodesOut.clear();
  if (behavior) {
    hkPointerMap<hkbNode *, int> nodesMap;
    if (flags & 1) {
      const hkArray<hkbNodeInfo *> &nodeInfos = *behavior->m_activeNodes;
      for (int i = 0; i < nodeInfos.getSize(); ++i) {
        const hkbNodeInfo *info = nodeInfos[i];
        if ((!type || type == info->m_nodeTemplate->m_type) &&
            (!(flags & 4) || (info->m_nodeTemplate->m_type >= 1 &&
                              info->m_nodeTemplate->m_type <= 63)) &&
            info->m_nodeTemplate->m_name == nodeName) {
          hkbUtils::NodeBehaviorPair &pair = nodesOut.expandOne();
          pair.m_behavior = info->m_behavior;
          pair.m_nodeTemplate = info->m_nodeTemplate;
        }
      }
    } else {
      hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator> nodeInfos;
      hkbUtils::collectNodesLeafFirst(behavior->m_rootGenerator, behavior,
                                      flags, nodeInfos);
      for (int i = 0; i < nodeInfos.getSize(); ++i) {
        const hkbUtils::NodeBehaviorPair &info = nodeInfos[i];
        if ((!type || type == info.m_nodeTemplate->m_type) &&
            (!(flags & 4) || (info.m_nodeTemplate->m_type >= 1 &&
                              info.m_nodeTemplate->m_type <= 63)) &&
            info.m_nodeTemplate->m_name == nodeName)
          nodesOut.pushBack(info);
      }
      nodeInfos._clearAndDeallocate(hkContainerTempAllocator_s_alloc);
    }
  }
  return nodesOut.getSize();
}
}   // namespace ns_hkbBehaviorQueryUtils_getNodesByName

// @f4 0x141a81280  Havok/common/base/container/array/hkArrayUtil.inl:15
namespace ns_hkArrayUtil_construct_hkbAssetBundleStringData {

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Type>
    static void construct(Type* elements, int count, hkTrait::TraitBool<0>);
};


struct hkbAssetBundleStringData
{
    hkStringPtr m_bundleName;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_assetNames;
};

// src: PC_PDB_2019 0x141a81280
template <>
void hkArrayUtil::construct<hkbAssetBundleStringData>(
    hkbAssetBundleStringData* elements, int count, hkTrait::TraitBool<0>)
{
    for (int index = 0; index < count; ++index)
        new (elements + index) hkbAssetBundleStringData;
}
}   // namespace ns_hkArrayUtil_construct_hkbAssetBundleStringData

// @f4 0x141a814e0  Havok/common/base/container/pointermap/hklocalpointermap.h:28
namespace ns_hkLocalPointerMap_int_bool_hkContainerHeapAllocator_dtor {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141a814e0
extern unsigned int hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char* m_pBlockEnd;
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};


template <typename K, typename V, typename OPS>
class hkMapBase
{
public:
	void clearAndDeallocate(hkMemoryAllocator& alloc);
	~hkMapBase();

	char m_pad[0x10];
};

template <typename K, typename V, typename OPS>
class hkLocalPointerMap : public hkMapBase<K, V, OPS>
{
public:
	void* m_pStorage;
	int m_iNumBytes;

	~hkLocalPointerMap()
	{
		this->clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
		hkLifoAllocator::free(m_pStorage, m_iNumBytes);
		this->clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
	}
};

template class hkLocalPointerMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >;
}   // namespace ns_hkLocalPointerMap_int_bool_hkContainerHeapAllocator_dtor

// @f4 0x141a81650  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkbAssetBundleStringData_expandOne {
typedef unsigned short hkUint16;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // src: PC_PDB_2019 0x141a81650
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};




struct hkbAssetBundleStringData
{
    hkStringPtr                                    m_bundleName;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_assetNames;
};

template hkbAssetBundleStringData& hkArrayBase<hkbAssetBundleStringData>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkbAssetBundleStringData_expandOne

// @f4 0x141a819a0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkbAssetBundleStringData_setSize {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141a819a0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};


struct hkbAssetBundleStringData
{
    hkStringPtr                                    m_bundleName;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_assetNames;
};

template void hkArrayBase<hkbAssetBundleStringData>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkbAssetBundleStringData_setSize

// @f4 0x141a81b90  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkbAssetBundleStringData_hkContainerHeapAllocator_expandOne {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141a81b90
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }

    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};


struct hkbAssetBundleStringData
{
    hkStringPtr                                    m_bundleName;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_assetNames;
};

template hkbAssetBundleStringData& hkArray<hkbAssetBundleStringData, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_hkbAssetBundleStringData_hkContainerHeapAllocator_expandOne

// @f4 0x141a82110  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkbAssetBundleStringData_hkContainerHeapAllocator_setSize {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141a82110
    void setSize(int size)
    {
        this->_setSize(Allocator::get(this), size);
    }

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};


struct hkbAssetBundleStringData
{
    hkStringPtr                                    m_bundleName;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_assetNames;
};

template void hkArray<hkbAssetBundleStringData, hkContainerHeapAllocator>::setSize(int n);
}   // namespace ns_hkArray_hkbAssetBundleStringData_hkContainerHeapAllocator_setSize
