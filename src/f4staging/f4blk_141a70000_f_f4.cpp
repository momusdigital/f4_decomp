// src/f4staging/f4blk_141a70000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a7fb80
namespace f4m_141a7fb80 {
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
//   vtable:   hkbBehaviorGraph: virtuals not declared: bases hkbGenerator and hkbNode have none here either
//   vtable:   hkbBindable: virtuals declared in vftable order (4 entries)
//   vtable:   hkbGenerator: virtuals not declared: base hkbNode has none here either
//   vtable:   hkbNode: virtuals not declared: hkbNode adds slots 7 to 22, with handleEvent in slot 9 (+0x48)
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
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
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


template<class T0, class T1> class hkCachedHashMap;
class Dummy;
struct hkJob;
class hkPseudoRandomGenerator;
struct hkStringMapOperations;
struct hkbAssetBundleStringData;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBehaviorGraphStringData;
class hkbBehaviorJob;
class hkbBehaviorQueryUtils;
class hkbBindable;
class hkbBindableCollector;
class hkbContext;
class hkbCustomIdSelector;
class hkbEvent;
class hkbEventBase;
class hkbEventInfo;
class hkbEventPayload;
class hkbGenerateNodesJob;
struct hkbGenerateNodesJobNodeSetup;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorPartitionInfo;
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
class hkbVariableBindingSet;
struct hkbVariableBounds;
class hkbVariableInfo;
class hkbVariableValue;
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
// havok/source/behavior/behavior/generator/hkbgeneratorpartitioninfo.h:16  (size 0x28)
class hkbGeneratorPartitionInfo
{
public:
    unsigned int m_boneMask[8];   // 0x0
    unsigned int m_partitionMask[1];   // 0x20
    short m_numBones;   // 0x24
    short m_numMaxPartitions;   // 0x26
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
    // virtual list not emitted: hkbNode adds slots 7 to 22, with handleEvent in slot 9 (+0x48)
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
    // virtual list not emitted: base hkbNode has none here either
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
    // virtual list not emitted: bases hkbGenerator and hkbNode have none here either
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
// havok/source/behavior/behavior/variables/hkbvariablebindingset.h:25  (size 0x28)
class hkbVariableBindingSet : public hkReferencedObject
{
public:
    struct Binding;
    hkArray<hkbVariableBindingSet::Binding,hkContainerHeapAllocator> m_bindings;   // 0x10
    int m_indexOfBindingToEnable;   // 0x20
    hkBool m_hasOutputBinding;   // 0x24
    hkBool m_initializedOffsets;   // 0x25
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
// havok/source/behavior/behavior/event/hkbevent.h:22  (size 0x10)
class hkbEventBase
{
public:
    int m_id;   // 0x0
    hkbEventPayload* m_payload;   // 0x8
};
// havok/source/behavior/behavior/event/hkbevent.h:82  (size 0x18)
class hkbEvent : public hkbEventBase
{
public:
    hkbNode* m_sender;   // 0x10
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
// Havok/common/base/algorithm/pseudorandom/hkpseudorandomgenerator.h:15  (size 0x8)
class hkPseudoRandomGenerator
{
public:
    unsigned int m_seed;   // 0x0
    unsigned int m_current;   // 0x4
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
// havok/source/behavior/behavior/generator/hkbgeneratoroutput.h:18  (size 0x10)
class hkbGeneratorOutput
{
public:
    struct Tracks;
    hkbGeneratorOutput::Tracks* m_tracks;   // 0x0
    bool m_deleteTracks;   // 0x8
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
// Havok/common/base/container/stringmap/hkstringmap.h:14  (size 0x1)
struct hkStringMapOperations
{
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
}   // namespace f4m_141a7fb80
