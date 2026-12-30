// Functions of Havok/behavior/utilities/variables/hkVariableTweakingHelper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <Windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>
#include "havok_base.h"
#include "BSTArray.h"
#include "shared/hkPseudoRandomGenerator.h"
#include "shared/hkSignal.h"
#include "shared/hkStringMapOperations.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbVariableValue.h"
#include "shared/hkbEvent.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbVariableBounds.h"
#include "shared/hkCachedHashMap.h"
#include "fields/hkVariableTweakingHelper.h"

// @f4 0x141f54ed0  Havok/behavior/utilities/variables/hkVariableTweakingHelper.cpp:28
namespace ns_hkVariableTweakingHelper_ctor_hkbBehaviorGraph {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 via hklayout); no SDK .cpp exists; the real-value read hkbVariableValue_getReal is the Havok 2013 kit (projectanarchy_2013) Source/Behavior/Behavior/Variables/hkbVariableValue.inl:37-53 hkbVariableValue::get<hkReal> (HK_FORCE_INLINE, union copied verbatim) written as a free helper
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkVariableTweakingHelper::hkVariableTweakingHelper (0x141f54ed0, 1300 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??0hkVariableTweakingHelper@@QEAA@PEAVhkbBehaviorGraph@@@Z
// signature:  public: __cdecl hkVariableTweakingHelper::hkVariableTweakingHelper(class hkbBehaviorGraph *)
// params:     hkbBehaviorGraph * behavior
// locals:     boolInfo, intInfo, realInfo, info  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1414b0100 hkStringPtr::hkStringPtr
// callee:     0x1414b01e0 hkStringPtr::operator=
// callee:     0x1414d7200 hkArrayUtil::_reserveMore
// callee:     0x1414b0180 hkStringPtr::hkStringPtr
// callee:     0x1414b01c0 hkStringPtr::~hkStringPtr
//   note:     hkStringPtr::hkStringPtr is a member of the shared hkStringPtr: public: __cdecl hkStringPtr::hkStringPtr(void)
//   note:     hkStringPtr::operator= is a member of the shared hkStringPtr: public: class hkStringPtr & __cdecl hkStringPtr::operator=(char const *)
//   note:     hkArrayUtil::_reserveMore is a member of the shared hkArrayUtil: public: static void __cdecl hkArrayUtil::_reserveMore(class hkMemoryAllocator &,void *,int)
//   note:     hkStringPtr::hkStringPtr is a member of the shared hkStringPtr: public: __cdecl hkStringPtr::hkStringPtr(class hkStringPtr const &)
//   note:     hkStringPtr::~hkStringPtr is a member of the shared hkStringPtr: public: __cdecl hkStringPtr::~hkStringPtr(void)
// lines:      56 statement groups from the dev PDB line table (1.10.155 rva 0x1f54ec0, relocations only)
//   +0x00..+0x8e hkvariabletweakinghelper.cpp:28  34 ins
//   +0x8f..+0xb5 hkvariabletweakinghelper.cpp:29  11 ins
//   +0xb6..+0xc4 hkvariabletweakinghelper.cpp:31  3 ins
//   +0xc5..+0xcd hkvariabletweakinghelper.cpp:33  2 ins
//   +0xce..+0xf7 hkvariabletweakinghelper.cpp:39  9 ins
//   +0xf8..+0x101 hkvariabletweakinghelper.cpp:35  2 ins
//   +0x102..+0x10c hkvariabletweakinghelper.cpp:44  4 ins
//   +0x10d..+0x118 hkvariabletweakinghelper.cpp:46  3 ins
//   +0x119..+0x11a hkvariabletweakinghelper.cpp:48  1 ins
//   +0x11b..+0x121 hkvariabletweakinghelper.cpp:50  1 ins
//   +0x122..+0x140 hkvariabletweakinghelper.cpp:53  7 ins
//   +0x141..+0x149 hkvariabletweakinghelper.cpp:57  2 ins  calls ??0hkStringPtr@@QEAA@XZ
//   +0x14a..+0x155 hkvariabletweakinghelper.cpp:59  3 ins  calls ??4hkStringPtr@@QEAAAEAV0@PEBD@Z
//   +0x156..+0x169 hkvariabletweakinghelper.cpp:60  4 ins
//   +0x16a..+0x16c hkvariabletweakinghelper.cpp:62  1 ins
//   +0x16d..+0x170 hkvariabletweakinghelper.cpp:61  1 ins
//   +0x171..+0x174 hkvariabletweakinghelper.cpp:60  1 ins
//   +0x175..+0x1bd hkvariabletweakinghelper.cpp:62  19 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z, ??0hkStringPtr@@QEAA@AEBV0@@Z
//   +0x1be..+0x1f2 hkvariabletweakinghelper.cpp:63  13 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   +0x1f3..+0x1f7 hkvariabletweakinghelper.cpp:65  1 ins
//   +0x1f8..+0x200 hkvariabletweakinghelper.cpp:71  2 ins  calls ??0hkStringPtr@@QEAA@XZ
//   +0x201..+0x20c hkvariabletweakinghelper.cpp:73  3 ins  calls ??4hkStringPtr@@QEAAAEAV0@PEBD@Z
//   +0x20d..+0x21f hkvariabletweakinghelper.cpp:74  4 ins
//   +0x220..+0x222 hkvariabletweakinghelper.cpp:76  1 ins
//   +0x223..+0x226 hkvariabletweakinghelper.cpp:75  1 ins
//   +0x227..+0x229 hkvariabletweakinghelper.cpp:74  1 ins
//   +0x22a..+0x27d hkvariabletweakinghelper.cpp:76  22 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z, ??0hkStringPtr@@QEAA@AEBV0@@Z
//   +0x27e..+0x2b2 hkvariabletweakinghelper.cpp:77  13 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   +0x2b3..+0x2b7 hkvariabletweakinghelper.cpp:79  1 ins
//   +0x2b8..+0x2c0 hkvariabletweakinghelper.cpp:83  2 ins  calls ??0hkStringPtr@@QEAA@XZ
//   +0x2c1..+0x2cc hkvariabletweakinghelper.cpp:85  3 ins  calls ??4hkStringPtr@@QEAAAEAV0@PEBD@Z
//   +0x2cd..+0x2df hkvariabletweakinghelper.cpp:86  4 ins
//   +0x2e0..+0x2e2 hkvariabletweakinghelper.cpp:88  1 ins
//   +0x2e3..+0x2e6 hkvariabletweakinghelper.cpp:87  1 ins
//   +0x2e7..+0x2e9 hkvariabletweakinghelper.cpp:86  1 ins
//   +0x2ea..+0x341 hkvariabletweakinghelper.cpp:88  22 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z, ??0hkStringPtr@@QEAA@AEBV0@@Z
//   +0x342..+0x376 hkvariabletweakinghelper.cpp:89  13 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   +0x377..+0x37b hkvariabletweakinghelper.cpp:91  1 ins
//   +0x37c..+0x384 hkvariabletweakinghelper.cpp:102  2 ins  calls ??0hkStringPtr@@QEAA@XZ
//   +0x385..+0x390 hkvariabletweakinghelper.cpp:104  3 ins  calls ??4hkStringPtr@@QEAAAEAV0@PEBD@Z
//   +0x391..+0x3a3 hkvariabletweakinghelper.cpp:105  4 ins
//   +0x3a4..+0x3a6 hkvariabletweakinghelper.cpp:111  1 ins
//   +0x3a7..+0x3aa hkvariabletweakinghelper.cpp:105  1 ins
//   +0x3ab..+0x3af hkvariabletweakinghelper.cpp:111  1 ins
//   +0x3b0..+0x3b3 hkvariabletweakinghelper.cpp:105  1 ins
//   +0x3b4..+0x3b7 hkvariabletweakinghelper.cpp:111  1 ins
//   +0x3b8..+0x3c0 hkvariabletweakinghelper.cpp:106  2 ins
//   +0x3c1..+0x3ca hkvariabletweakinghelper.cpp:107  2 ins
//   +0x3cb..+0x3d4 hkvariabletweakinghelper.cpp:108  2 ins
//   +0x3d5..+0x3d9 hkvariabletweakinghelper.cpp:109  1 ins
//   +0x3da..+0x3dd hkvariabletweakinghelper.cpp:110  1 ins
//   +0x3de..+0x3e2 hkvariabletweakinghelper.cpp:109  1 ins
//   +0x3e3..+0x44f hkvariabletweakinghelper.cpp:111  26 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z, ??0hkStringPtr@@QEAA@AEBV0@@Z
//   +0x450..+0x49c hkvariabletweakinghelper.cpp:112  15 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z, ??1hkStringPtr@@QEAA@XZ
//   +0x49d..+0x4b3 hkvariabletweakinghelper.cpp:39  6 ins
//   +0x4b4..+0x513 hkvariabletweakinghelper.cpp:124  32 ins
//   statement order: 28 29 31 33 39 35 44 46 48 50 53 57 59 60 62 61 60 62 63 65 71 73 74 76 75 74 76 77 79 83 85 86 88 87 86 88 89 91 102 104 105 111 105 111 105 111 106 107 108 109 110 109 111 112 39 124
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkVariableTweakingHelper.obj  (module hkVariableTweakingHelper.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Behavior/Utilities/Variables/hkVariableTweakingHelper.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Utilities/hkbUtilities.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH _UNICODE UNICODE
// class hdr:  Havok/behavior/utilities/variables/hkvariabletweakinghelper.h:31
// types:      29 defined here, 19 forward-declared, 8 enums
// enums:      hkJobSpuType, hkJobType, hkbBehaviorGraph::VariableMode, hkbNode::CloneState, hkbNodeInfo::Flags, hkbNodeType, hkbStateMachine::StartStateMode, hkbStateMachine::StateMachineSelfTransitionMode (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

struct hkJob;
class hkVariableTweakingHelper;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBehaviorGraphStringData;
class hkbBehaviorJob;
class hkbBindable;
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
class hkbVariableInfo;
class hkbVariableValueSet;
enum hkJobSpuType {};   // enumerators are not in the PDB facts
enum hkJobType {};   // enumerators are not in the PDB facts
enum hkbNodeType {};   // enumerators are not in the PDB facts
// Havok/behavior/utilities/variables/hkvariabletweakinghelper.h:31  (size 0x88)
class hkVariableTweakingHelper
{
public:
    struct BoolVariableInfo;
    struct IntVariableInfo;
    struct RealVariableInfo;
    struct Vector4VariableInfo;
    // Havok/behavior/utilities/variables/hkvariabletweakinghelper.h:61  (size 0x10)
    struct BoolVariableInfo
    {
        hkStringPtr m_name;   // 0x0
        hkBool m_value;   // 0x8
        hkBool m_tweakOn;   // 0x9
    };
    // Havok/behavior/utilities/variables/hkvariabletweakinghelper.h:75  (size 0x10)
    struct IntVariableInfo
    {
        hkStringPtr m_name;   // 0x0
        int m_value;   // 0x8
        hkBool m_tweakOn;   // 0xc
    };
    // Havok/behavior/utilities/variables/hkvariabletweakinghelper.h:89  (size 0x10)
    struct RealVariableInfo
    {
        hkStringPtr m_name;   // 0x0
        float m_value;   // 0x8
        hkBool m_tweakOn;   // 0xc
    };
    // Havok/behavior/utilities/variables/hkvariabletweakinghelper.h:103  (size 0x20)
    struct Vector4VariableInfo
    {
        hkStringPtr m_name;   // 0x0
        float m_x;   // 0x8
        float m_y;   // 0xc
        float m_z;   // 0x10
        float m_w;   // 0x14
        hkBool m_tweakOn;   // 0x18
    };
    hkVariableTweakingHelper(hkbBehaviorGraph * behavior) throw();   // the target
    hkArray<hkVariableTweakingHelper::BoolVariableInfo,hkContainerHeapAllocator> m_boolVariableInfo;   // 0x0
    hkArray<hkVariableTweakingHelper::IntVariableInfo,hkContainerHeapAllocator> m_intVariableInfo;   // 0x10
    hkArray<hkVariableTweakingHelper::RealVariableInfo,hkContainerHeapAllocator> m_realVariableInfo;   // 0x20
    hkArray<hkVariableTweakingHelper::Vector4VariableInfo,hkContainerHeapAllocator> m_vector4VariableInfo;   // 0x30
    hkbBehaviorGraph* m_behavior;   // 0x40
    hkArray<int,hkContainerHeapAllocator> m_boolIndices;   // 0x48
    hkArray<int,hkContainerHeapAllocator> m_intIndices;   // 0x58
    hkArray<int,hkContainerHeapAllocator> m_realIndices;   // 0x68
    hkArray<int,hkContainerHeapAllocator> m_vector4Indices;   // 0x78
};
// havok/source/behavior/behavior/node/hkbbindable.h:30  (size 0x30)
class hkbBindable : public hkReferencedObject
{
public:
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

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.

struct hkbRoleAttribute
{
    short m_role;
    short m_flags;
};
class hkbVariableInfo
{
public:
    enum VariableType { VARIABLE_TYPE_INVALID = -1, VARIABLE_TYPE_BOOL = 0, VARIABLE_TYPE_INT8 = 1, VARIABLE_TYPE_INT16 = 2, VARIABLE_TYPE_INT32 = 3, VARIABLE_TYPE_REAL = 4, VARIABLE_TYPE_POINTER = 5, VARIABLE_TYPE_VECTOR3 = 6, VARIABLE_TYPE_VECTOR4 = 7, VARIABLE_TYPE_QUATERNION = 8 };
    hkbRoleAttribute m_role;   // 0x0
    hkEnum<hkbVariableInfo::VariableType,signed char> m_type;   // 0x4
};
class hkbBehaviorGraphStringData : public hkReferencedObject
{
public:
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_eventNames;   // 0x10
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_attributeNames;   // 0x20
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_variableNames;   // 0x30
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_characterPropertyNames;   // 0x40
};

// src: projectanarchy_2013 Source/Behavior/Behavior/Variables/hkbVariableValue.inl:37-53 (hkbVariableValue::get<hkReal>, HK_FORCE_INLINE)
static __forceinline float hkbVariableValue_getReal(const hkbVariableValue& v)
{
    union { float r; int i; } u;
    u.i = v.m_value;
    return u.r;
}

hkVariableTweakingHelper::hkVariableTweakingHelper(hkbBehaviorGraph* behavior) throw()
    : m_behavior(behavior)
{
    m_behavior->addReference();
    hkbBehaviorGraphData* data = m_behavior->m_data;
    if (data)
    {
        const int n = data->m_variableInfos.getSize();
        hkbBehaviorGraphStringData* strings = data->m_stringData;
        for (int i = 0; i < n; i++)
        {
            const char* name = (strings && strings->m_variableNames.getSize() > i) ? strings->m_variableNames[i].cString() : "<null>";
            switch (data->m_variableInfos[i].m_type.val())
            {
            case hkbVariableInfo::VARIABLE_TYPE_BOOL:
                {
                    BoolVariableInfo info;
                    info.m_name = name;
                    info.m_value = (m_behavior->m_variableValueSet->m_wordVariableValues[i].m_value != 0);
                    info.m_tweakOn = false;
                    m_boolVariableInfo.pushBack(info);
                    m_boolIndices.pushBack(i);
                }
                break;
            case hkbVariableInfo::VARIABLE_TYPE_INT8:
            case hkbVariableInfo::VARIABLE_TYPE_INT16:
            case hkbVariableInfo::VARIABLE_TYPE_INT32:
                {
                    IntVariableInfo info;
                    info.m_name = name;
                    info.m_value = m_behavior->m_variableValueSet->m_wordVariableValues[i].m_value;
                    info.m_tweakOn = false;
                    m_intVariableInfo.pushBack(info);
                    m_intIndices.pushBack(i);
                }
                break;
            case hkbVariableInfo::VARIABLE_TYPE_REAL:
                {
                    RealVariableInfo info;
                    info.m_name = name;
                    info.m_value = hkbVariableValue_getReal(m_behavior->m_variableValueSet->m_wordVariableValues[i]);
                    info.m_tweakOn = false;
                    m_realVariableInfo.pushBack(info);
                    m_realIndices.pushBack(i);
                }
                break;
            case hkbVariableInfo::VARIABLE_TYPE_VECTOR3:
            case hkbVariableInfo::VARIABLE_TYPE_VECTOR4:
            case hkbVariableInfo::VARIABLE_TYPE_QUATERNION:
                {
                    Vector4VariableInfo info;
                    info.m_name = name;
                    const hkVector4f& v = m_behavior->m_variableValueSet->m_quadVariableValues[m_behavior->m_variableValueSet->m_wordVariableValues[i].m_value];
                    info.m_x = v(0);
                    info.m_y = v(1);
                    info.m_z = v(2);
                    info.m_w = v(3);
                    info.m_tweakOn = false;
                    m_vector4VariableInfo.pushBack(info);
                    m_vector4Indices.pushBack(i);
                }
                break;
            default:
                break;
            }
        }
    }
}
}   // namespace ns_hkVariableTweakingHelper_ctor_hkbBehaviorGraph

// @f4 0x141f556b0  Havok/behavior/utilities/variables/hkVariableTweakingHelper.cpp:23
struct hkEmptyArray
{
    void Reset()
    {
        m_data = nullptr;
        m_size = 0;
        m_capacityAndFlags = 0x80000000;
    }

    void* m_data;               // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};
struct ArrayGroup
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    hkEmptyArray first;         // 0x48
    hkEmptyArray second;        // 0x58
    hkEmptyArray third;         // 0x68
    hkEmptyArray fourth;        // 0x78
};

// Makes the four arrays of the object empty.
ArrayGroup* hkVariableTweakingHelper_ctor(ArrayGroup* group)
{
    group->first.Reset();
    group->second.Reset();
    group->third.Reset();
    group->fourth.Reset();
    return group;
}

// @f4 0x141f55700  Havok/behavior/utilities/variables/hkVariableTweakingHelper.cpp:172
namespace ns_hkVariableTweakingHelper_updateVariables {
struct hkbVariableValue {
  int m_value;
  template <class T> T get() const { return (T)m_value; }
  template <class T> void set(T value) { m_value = int(value); }
};
template <> inline bool hkbVariableValue::get<bool>() const { return m_value != 0; }
template <> inline float hkbVariableValue::get<float>() const {
  union {
    int bits;
    float value;
  } word;
  word.bits = m_value;
  return word.value;
}
template <> inline void hkbVariableValue::set<float>(float value) {
  union {
    int bits;
    float value;
  } word;
  word.value = value;
  m_value = word.bits;
}
class hkbVariableValueSet : public hkReferencedObject {
public:
  hkArray<hkbVariableValue> m_wordVariableValues;
  hkArray<hkVector4f> m_quadVariableValues;
};
class hkbBehaviorGraph {
public:
  char graphState[0x110];
  hkbVariableValueSet *m_variableValueSet;
};
class hkVariableTweakingHelper {
public:
  struct BoolVariableInfo {
    hkStringPtr m_name;
    hkBool m_value, m_tweakOn;
  };
  struct IntVariableInfo {
    hkStringPtr m_name;
    int m_value;
    hkBool m_tweakOn;
  };
  struct RealVariableInfo {
    hkStringPtr m_name;
    float m_value;
    hkBool m_tweakOn;
  };
  struct Vector4VariableInfo {
    hkStringPtr m_name;
    float m_x, m_y, m_z, m_w;
    hkBool m_tweakOn;
  };
  hkArray<BoolVariableInfo> m_boolVariableInfo;
  hkArray<IntVariableInfo> m_intVariableInfo;
  hkArray<RealVariableInfo> m_realVariableInfo;
  hkArray<Vector4VariableInfo> m_vector4VariableInfo;
  hkbBehaviorGraph *m_behavior;
  hkArray<int> m_boolIndices, m_intIndices, m_realIndices, m_vector4Indices;
  void updateVariables();
};

// src: PC_PDB_2019 0x141f55700
void hkVariableTweakingHelper::updateVariables() {
  for (int i = 0; i < m_boolVariableInfo.getSize(); ++i) {
    int index = m_boolIndices[i];
    if (m_boolVariableInfo[i].m_tweakOn)
      m_behavior->m_variableValueSet->m_wordVariableValues[index].set<bool>(m_boolVariableInfo[i].m_value);
    else
      m_boolVariableInfo[i].m_value = m_behavior->m_variableValueSet->m_wordVariableValues[index].get<bool>();
  }
  for (int i = 0; i < m_realVariableInfo.getSize(); ++i) {
    int index = m_realIndices[i];
    if (m_realVariableInfo[i].m_tweakOn)
      m_behavior->m_variableValueSet->m_wordVariableValues[index].set<float>(m_realVariableInfo[i].m_value);
    else
      m_realVariableInfo[i].m_value =
          m_behavior->m_variableValueSet->m_wordVariableValues[index].get<float>();
  }
  for (int i = 0; i < m_intVariableInfo.getSize(); ++i) {
    int index = m_intIndices[i];
    if (m_intVariableInfo[i].m_tweakOn)
      m_behavior->m_variableValueSet->m_wordVariableValues[index].set<int>(m_intVariableInfo[i].m_value);
    else
      m_intVariableInfo[i].m_value = m_behavior->m_variableValueSet->m_wordVariableValues[index].get<int>();
  }
  for (int i = 0; i < m_vector4VariableInfo.getSize(); ++i) {
    int index = m_vector4Indices[i];
    if (m_vector4VariableInfo[i].m_tweakOn) {
      hkVector4f value;
      value.set(m_vector4VariableInfo[i].m_x, m_vector4VariableInfo[i].m_y, m_vector4VariableInfo[i].m_z,
                m_vector4VariableInfo[i].m_w);
      hkbVariableValueSet &values = *m_behavior->m_variableValueSet;
      values.m_quadVariableValues[values.m_wordVariableValues[index].m_value] = value;
    } else {
      hkbVariableValueSet &values = *m_behavior->m_variableValueSet;
      const hkVector4f &value = values.m_quadVariableValues[values.m_wordVariableValues[index].m_value];
      m_vector4VariableInfo[i].m_x = value(0);
      m_vector4VariableInfo[i].m_y = value(1);
      m_vector4VariableInfo[i].m_z = value(2);
      m_vector4VariableInfo[i].m_w = value(3);
    }
  }
}
}   // namespace ns_hkVariableTweakingHelper_updateVariables

// @f4 0x141f55940  Havok/behavior/utilities/variables/hkVariableTweakingHelper.cpp:229
extern uint64_t hkString_strCmp(uint64_t, uint64_t);

int hkVariableTweakingHelper_getBoolVariableIndex(int64_t *self,int64_t name)
{
  int strCmp;
  int value2;
  int64_t value3;

  if ((name != 0) && (value2 = 0, 0 < (int)self[1])) {
    value3 = 0;
    do {
      strCmp = (int)hkString_strCmp((uint64_t)(name), (uint64_t)(*(uint64_t *)(value3 + *self) & 0xfffffffffffffffe));
      if (strCmp == 0) {
        return value2;
      }
      value2 = value2 + 1;
      value3 = value3 + 0x10;
    } while (value2 < (int)self[1]);
  }
  return -1;
}

// @f4 0x141f559c0  Havok/behavior/utilities/variables/hkVariableTweakingHelper.cpp:245
extern uint64_t hkString_strCmp(uint64_t, uint64_t);

int hkVariableTweakingHelper_getIntVariableIndex(int64_t self,int64_t name)
{
  int strCmp;
  int value2;
  int64_t value3;

  if ((name != 0) && (value2 = 0, 0 < ((fields::hkVariableTweakingHelper *)self)->m_intVariableInfo_m_size)) {
    value3 = 0;
    do {
      strCmp = (int)hkString_strCmp((uint64_t)(name), (uint64_t)(*(uint64_t *)(value3 + *(int64_t *)&((fields::hkVariableTweakingHelper *)self)->m_intVariableInfo_m_data) &
                                    0xfffffffffffffffe));
      if (strCmp == 0) {
        return value2;
      }
      value2 = value2 + 1;
      value3 = value3 + 0x10;
    } while (value2 < ((fields::hkVariableTweakingHelper *)self)->m_intVariableInfo_m_size);
  }
  return -1;
}

// @f4 0x141f55a40  Havok/behavior/utilities/variables/hkVariableTweakingHelper.cpp:261
extern uint64_t hkString_strCmp(uint64_t, uint64_t);

int hkVariableTweakingHelper_getRealVariableIndex(int64_t self,int64_t name)
{
  int strCmp;
  int value2;
  int64_t value3;

  if ((name != 0) && (value2 = 0, 0 < ((fields::hkVariableTweakingHelper *)self)->m_realVariableInfo_m_size)) {
    value3 = 0;
    do {
      strCmp = (int)hkString_strCmp((uint64_t)(name), (uint64_t)(*(uint64_t *)(value3 + *(int64_t *)&((fields::hkVariableTweakingHelper *)self)->m_realVariableInfo_m_data) &
                                    0xfffffffffffffffe));
      if (strCmp == 0) {
        return value2;
      }
      value2 = value2 + 1;
      value3 = value3 + 0x10;
    } while (value2 < ((fields::hkVariableTweakingHelper *)self)->m_realVariableInfo_m_size);
  }
  return -1;
}

// @f4 0x141f55ac0  Havok/behavior/utilities/variables/hkVariableTweakingHelper.cpp:277
extern uint64_t hkString_strCmp(uint64_t, uint64_t);

int hkVariableTweakingHelper_getVector4VariableIndex(int64_t self,int64_t name)
{
  int strCmp;
  int value2;
  int64_t value3;

  if ((name != 0) && (value2 = 0, 0 < ((fields::hkVariableTweakingHelper *)self)->m_vector4VariableInfo_m_size)) {
    value3 = 0;
    do {
      strCmp = (int)hkString_strCmp((uint64_t)(name), (uint64_t)(*(uint64_t *)(value3 + *(int64_t *)&((fields::hkVariableTweakingHelper *)self)->m_vector4VariableInfo_m_data) &
                                    0xfffffffffffffffe));
      if (strCmp == 0) {
        return value2;
      }
      value2 = value2 + 1;
      value3 = value3 + 0x20;
    } while (value2 < ((fields::hkVariableTweakingHelper *)self)->m_vector4VariableInfo_m_size);
  }
  return -1;
}

// @f4 0x141f55b40  Havok/behavior/utilities/variables/hkVariableTweakingHelper.cpp:132
extern uint64_t hkVariableTweakingHelper_getBoolVariableIndex(void);
extern uint64_t hkVariableTweakingHelper_getIntVariableIndex(uint64_t, uint64_t);
extern uint64_t hkVariableTweakingHelper_getRealVariableIndex(uint64_t, uint64_t);
extern uint64_t hkVariableTweakingHelper_getVector4VariableIndex(uint64_t, uint64_t);

void hkVariableTweakingHelper_setTweakOn(int64_t *self,uint64_t variableName,uint8_t tweakOn)
{
  int value1;

  value1 = (int)hkVariableTweakingHelper_getBoolVariableIndex();
  if (value1 != -1) {
    *(uint8_t *)(*self + 9 + (int64_t)value1 * 0x10) = tweakOn;
    return;
  }
  value1 = (int)hkVariableTweakingHelper_getRealVariableIndex((uint64_t)(self), (uint64_t)(variableName));
  if (value1 != -1) {
    *(uint8_t *)(self[4] + 0xc + (int64_t)value1 * 0x10) = tweakOn;
  }
  value1 = (int)hkVariableTweakingHelper_getIntVariableIndex((uint64_t)(self), (uint64_t)(variableName));
  if (value1 != -1) {
    *(uint8_t *)(self[2] + 0xc + (int64_t)value1 * 0x10) = tweakOn;
  }
  value1 = (int)hkVariableTweakingHelper_getVector4VariableIndex((uint64_t)(self), (uint64_t)(variableName));
  if (value1 != -1) {
    *(uint8_t *)((int64_t)value1 * 0x20 + 0x18 + self[6]) = tweakOn;
  }
  return;
}

// @f4 0x141f55d80  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkVariableTweakingHelper_BoolVariableInfo {

class hkUnnamedElement
{
public:
	hkStringPtr m_name;
	unsigned __int64 m_rest;
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~hkUnnamedElement();
}

template void hkArrayUtil::destruct<hkUnnamedElement>(hkUnnamedElement* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkVariableTweakingHelper_BoolVariableInfo

// @f4 0x141f55dc0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkVariableTweakingHelper_IntVariableInfo {

class hkUnnamedElement
{
public:
	hkStringPtr m_name;
	unsigned __int64 m_rest;
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~hkUnnamedElement();
}

template void hkArrayUtil::destruct<hkUnnamedElement>(hkUnnamedElement* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkVariableTweakingHelper_IntVariableInfo

// @f4 0x141f55e00  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkVariableTweakingHelper_RealVariableInfo {

class hkUnnamedElement
{
public:
	hkStringPtr m_name;
	unsigned __int64 m_rest;
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~hkUnnamedElement();
}

template void hkArrayUtil::destruct<hkUnnamedElement>(hkUnnamedElement* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkVariableTweakingHelper_RealVariableInfo

// @f4 0x141f55e40  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkVariableTweakingHelper_Vector4VariableInfo {
typedef int hkBool;


namespace hkTrait {

template <int N> struct TraitBool
{
};

}

namespace hkVariableTweakingHelper {

struct Vector4VariableInfo
{
    hkStringPtr m_name;              // 0x00
    float m_x;                       // 0x08
    float m_y;                       // 0x0c
    float m_z;                       // 0x10
    float m_w;                       // 0x14
    hkBool m_tweakOn;                // 0x18
};

}

class hkArrayUtil
{
public:
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<0>);

    int m_dummy;                     // 0x00
};

// Destroys n elements in place, newest first.
template <class T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~T();
}

template void hkArrayUtil::destruct<hkVariableTweakingHelper::Vector4VariableInfo>(
    hkVariableTweakingHelper::Vector4VariableInfo* t, int n, hkTrait::TraitBool<0>);
}   // namespace ns_hkArrayUtil_destruct_hkVariableTweakingHelper_Vector4VariableInfo

// @f4 0x141f56040
namespace ns_hkVariableTweakingHelper_BoolVariableInfo_ctor {
struct BoolVariableInfo;
struct Object2;

struct BoolVariableInfo
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    unsigned char m9; // +0x9
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    unsigned char m9; // +0x9
};

void hkStringPtr_ctor_2(void*, void*);

void* hkVariableTweakingHelper_BoolVariableInfo_ctor(Object2* apArg1, BoolVariableInfo* apArg2)
{
    hkStringPtr_ctor_2(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->m9 = apArg2->m9;
    return apArg1;
}
}   // namespace ns_hkVariableTweakingHelper_BoolVariableInfo_ctor

// @f4 0x141f56080  Havok/behavior/utilities/variables/hkVariableTweakingHelper.h:65
void hkStringPtr_ctor(void*);

void* hkVariableTweakingHelper_BoolVariableInfo_ctor_2(void* apArg1)
{
    hkStringPtr_ctor(apArg1);
    return apArg1;
}

// @f4 0x141f560a0
namespace ns_hkVariableTweakingHelper_IntVariableInfo_ctor {
struct IntVariableInfo;
struct Object2;

struct IntVariableInfo
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    unsigned char mc; // +0xc
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    unsigned char mc; // +0xc
};

void hkStringPtr_ctor_2(void*, void*);

void* hkVariableTweakingHelper_IntVariableInfo_ctor(Object2* apArg1, IntVariableInfo* apArg2)
{
    hkStringPtr_ctor_2(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    return apArg1;
}
}   // namespace ns_hkVariableTweakingHelper_IntVariableInfo_ctor

// @f4 0x141f560d0  Havok/behavior/utilities/variables/hkVariableTweakingHelper.h:79
void hkStringPtr_ctor(void*);

void* hkVariableTweakingHelper_IntVariableInfo_ctor_2(void* apArg1)
{
    hkStringPtr_ctor(apArg1);
    return apArg1;
}

// @f4 0x141f560f0
namespace ns_hkVariableTweakingHelper_RealVariableInfo_ctor {
struct RealVariableInfo;
struct Object2;

struct RealVariableInfo
{
    uint8_t pad0[0x8];
    int m_value; // +0x8
    unsigned char m_tweakOn_m_bool; // +0xc
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    unsigned char mc; // +0xc
};

void hkStringPtr_ctor_2(void*, void*);

void* hkVariableTweakingHelper_RealVariableInfo_ctor(Object2* apArg1, RealVariableInfo* apArg2)
{
    hkStringPtr_ctor_2(apArg1, apArg2);
    apArg1->m8 = apArg2->m_value;
    apArg1->mc = apArg2->m_tweakOn_m_bool;
    return apArg1;
}
}   // namespace ns_hkVariableTweakingHelper_RealVariableInfo_ctor

// @f4 0x141f56120  Havok/behavior/utilities/variables/hkVariableTweakingHelper.h:93
void hkStringPtr_ctor(void*);

void* hkVariableTweakingHelper_RealVariableInfo_ctor_2(void* apArg1)
{
    hkStringPtr_ctor(apArg1);
    return apArg1;
}

// @f4 0x141f56140
namespace ns_hkVariableTweakingHelper_Vector4VariableInfo_ctor {
struct Vector4VariableInfo;
struct Object2;

struct Vector4VariableInfo
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    unsigned char m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    unsigned char m18; // +0x18
};

void hkStringPtr_ctor_2(void*, void*);

void* hkVariableTweakingHelper_Vector4VariableInfo_ctor(Object2* apArg1, Vector4VariableInfo* apArg2)
{
    hkStringPtr_ctor_2(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = apArg2->m14;
    apArg1->m18 = apArg2->m18;
    return apArg1;
}
}   // namespace ns_hkVariableTweakingHelper_Vector4VariableInfo_ctor

// @f4 0x141f56190  Havok/behavior/utilities/variables/hkVariableTweakingHelper.h:107
void hkStringPtr_ctor(void*);

void* hkVariableTweakingHelper_Vector4VariableInfo_ctor_2(void* apArg1)
{
    hkStringPtr_ctor(apArg1);
    return apArg1;
}

// @f4 0x141f56330  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_Vector4VariableInfo {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
template <typename T, typename Allocator>
class hkArray {
public:
    ~hkArray();
    void clear() {
        T* p = m_data;
        for (int i = m_size - 1; i >= 0; --i)
            p[i].~T();
        m_size = 0;
    }
    void releaseMemory() {
        if ((m_capacityAndFlags & 0x80000000) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkVariableTweakingHelper {
public:
    struct Vector4VariableInfo {
        hkStringPtr m_name;
        uint64_t m_unk08;
        uint64_t m_unk10;
        uint64_t m_unk18;
    };
};
typedef hkVariableTweakingHelper::Vector4VariableInfo V4Info;

// src: PC_PDB_2019 0x141f56330
template <>
hkArray<V4Info, hkContainerHeapAllocator>::~hkArray() {
    clear();
    releaseMemory();
}
}   // namespace ns_hkArray_dtor_Vector4VariableInfo

// @f4 0x141f56430  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkVariableTweakingHelper_BoolVariableInfo_clearAndDeallocate {

namespace hkVariableTweakingHelper
{
	struct BoolVariableInfo
	{
		hkStringPtr m_name;
		unsigned __int64 m_rest;
	};

	void hknpShapeScalingUtil_ShapePair_dtor(void* apElement);

}

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkVariableTweakingHelper::BoolVariableInfo>;
}   // namespace ns_hkArrayBase_hkVariableTweakingHelper_BoolVariableInfo_clearAndDeallocate

// @f4 0x141f564c0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkVariableTweakingHelper_IntVariableInfo_clearAndDeallocate {

namespace hkVariableTweakingHelper
{
	struct IntVariableInfo
	{
		hkStringPtr m_name;
		unsigned __int64 m_rest;
	};

	void hknpShapeScalingUtil_ShapePair_dtor(void* apElement);

}

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkVariableTweakingHelper::IntVariableInfo>;
}   // namespace ns_hkArrayBase_hkVariableTweakingHelper_IntVariableInfo_clearAndDeallocate

// @f4 0x141f56550  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkVariableTweakingHelper_RealVariableInfo_clearAndDeallocate {

namespace hkVariableTweakingHelper
{
	struct RealVariableInfo
	{
		hkStringPtr m_name;
		unsigned __int64 m_rest;
	};

	void hknpShapeScalingUtil_ShapePair_dtor(void* apElement);

}

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkVariableTweakingHelper::RealVariableInfo>;
}   // namespace ns_hkArrayBase_hkVariableTweakingHelper_RealVariableInfo_clearAndDeallocate

// @f4 0x141f565e0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkVariableTweakingHelper {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

struct Elem
{
	hkStringPtr m_str;
	char m_pad[0x18];

	~Elem() {}
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkVariableTweakingHelper

// @f4 0x141f56670  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkVariableTweakingHelper_BoolVariableInfo_pushBack {
struct IntArray;
struct Object;

struct BoolVariableInfo
{
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint32_t unk0c;
};

struct Entry16Array
{
    BoolVariableInfo* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,IntArray*,uint32_t);
void hkStringPtr_ctor_2(Object*,const Object*);

void hkArrayBase_hkVariableTweakingHelper_BoolVariableInfo_pushBack(Entry16Array* array, void* alloc, const BoolVariableInfo* t)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (IntArray*)array, 0x10);

    BoolVariableInfo* slot = array->data + array->size;
    if (slot != 0)
    {
        hkStringPtr_ctor_2((Object*)slot, (const Object*)t);
        slot->unk08 = t->unk08;
        slot->unk09 = t->unk09;
    }

    array->size++;
}
}   // namespace ns_hkArrayBase_hkVariableTweakingHelper_BoolVariableInfo_pushBack

// @f4 0x141f566e0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkVariableTweakingHelper_IntVariableInfo_pushBack {
struct IntArray;

struct IntVariableInfo
{
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint16_t unk0e;
};

struct EntryArray
{
    IntVariableInfo* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,IntArray*,uint32_t);
void hkStringPtr_ctor_2(IntVariableInfo* dest, const IntVariableInfo* src);

void hkArrayBase_hkVariableTweakingHelper_IntVariableInfo_pushBack(EntryArray* array, void* alloc, const IntVariableInfo* t)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (IntArray*)array, 0x10);

    IntVariableInfo* slot = &array->data[array->size];
    if (slot != 0)
    {
        hkStringPtr_ctor_2(slot, t);
        slot->unk08 = t->unk08;
        slot->unk0c = t->unk0c;
    }

    ++array->size;
}
}   // namespace ns_hkArrayBase_hkVariableTweakingHelper_IntVariableInfo_pushBack

// @f4 0x141f56750  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkVariableTweakingHelper_RealVariableInfo_pushBack {
struct Object;
struct RealVariableInfo;
struct Object3;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct RealVariableInfo
{
    void* m0;
    int m8;
    unsigned char mc;
};

struct Object3
{
    void* m0;
    int m8;
    unsigned char mc;
};

void hkArrayUtil_reserveMore(void*, Object*, int);
void hkStringPtr_ctor_2(void*, void*);

void hkArrayBase_hkVariableTweakingHelper_RealVariableInfo_pushBack(Object* apArg1, void* alloc, RealVariableInfo* t)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(alloc, apArg1, 0x10);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 16) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 16);
        hkStringPtr_ctor_2(sub, t);
        sub->m8 = t->m8;
        sub->mc = t->mc;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArrayBase_hkVariableTweakingHelper_RealVariableInfo_pushBack

// @f4 0x141f567c0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkVariableTweakingHelper_Vector4VariableInfo_pushBack {
struct IntArray;
struct Object;

struct Vector4VariableInfo
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18;
};

struct EntryArray
{
    Vector4VariableInfo* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,IntArray*,uint32_t);
void hkStringPtr_ctor_2(Object*,const Object*);

void hkArrayBase_hkVariableTweakingHelper_Vector4VariableInfo_pushBack(EntryArray* array, void* alloc, const Vector4VariableInfo* t)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (IntArray*)array, 0x20);

    Vector4VariableInfo* slot = array->data + array->size;
    if (slot != 0)
    {
        hkStringPtr_ctor_2((Object*)slot, (const Object*)t);
        slot->unk08 = t->unk08;
        slot->unk0c = t->unk0c;
        slot->unk10 = t->unk10;
        slot->unk14 = t->unk14;
        slot->unk18 = t->unk18;
    }

    array->size++;
}
}   // namespace ns_hkArrayBase_hkVariableTweakingHelper_Vector4VariableInfo_pushBack

// @f4 0x141f56840  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkVariableTweakingHelper_BoolVariableInfo_clear {

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141f56840
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkVariableTweakingHelper { struct BoolVariableInfo
{
    hkStringPtr m_name;
    uint64_t unk08;
};
}

template void hkArrayBase<hkVariableTweakingHelper::BoolVariableInfo>::clear();
}   // namespace ns_hkArrayBase_hkVariableTweakingHelper_BoolVariableInfo_clear

// @f4 0x141f56890  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkVariableTweakingHelper_IntVariableInfo_clear {

namespace hkVariableTweakingHelper
{
struct IntVariableInfo
{
    hkStringPtr m_name;
    int m_value;
    int m_tweakOn;
};
}

template <typename T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

void hkArrayBase<hkVariableTweakingHelper::IntVariableInfo>::clear()  // src: PC_PDB_2019 0x141f56890
{
    hkVariableTweakingHelper::IntVariableInfo* data = m_data;
    for (int index = m_size - 1; index >= 0; --index)
        data[index].m_name.~hkStringPtr();
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkVariableTweakingHelper_IntVariableInfo_clear

// @f4 0x141f568e0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkVariableTweakingHelper_RealVariableInfo_clear {

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141f568e0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkVariableTweakingHelper { struct RealVariableInfo
{
    hkStringPtr m_name;
    uint64_t unk08;
};
}

template void hkArrayBase<hkVariableTweakingHelper::RealVariableInfo>::clear();
}   // namespace ns_hkArrayBase_hkVariableTweakingHelper_RealVariableInfo_clear

// @f4 0x141f56930  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkVariableTweakingHelper_Vector4VariableInfo_clear {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;




namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x0x
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

struct Elem
{
	hkStringPtr m_str;
	char m_pad[0x18];

	~Elem() {}
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}
template class hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkVariableTweakingHelper_Vector4VariableInfo_clear

// @f4 0x141f56980  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_BoolVariableInfo {

class hkVariableTweakingHelper
{
public:
	struct BoolVariableInfo
	{
		hkStringPtr m_name;  // 00
		bool m_value;        // 08
	};
};

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void bufFree(void* p, int numBytes);  // 20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void clear()
	{
		T* data = m_data;
		for (int i = m_size - 1; i >= 0; --i)
			data[i].~T();
		m_size = 0;
	}
	void releaseMemory()
	{
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get().bufFree(m_data, getCapacity() * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}
	void clearAndDeallocate();

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141f56980
template <>
void hkArray<hkVariableTweakingHelper::BoolVariableInfo, hkContainerHeapAllocator>::clearAndDeallocate()
{
	clear();
	releaseMemory();
}
}   // namespace ns_hkArray_clearAndDeallocate_BoolVariableInfo

// @f4 0x141f56b00  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_Vector4VariableInfo {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get();
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
inline hkMemoryAllocator& hkContainerHeapAllocator::get() { return hkContainerHeapAllocator_s_alloc; }


struct hkVariableTweakingHelper
{
    struct Vector4VariableInfo
    {
        hkStringPtr m_name;
        float m_value[4];
        char pad[8];
    };
};


template <class T, class A>
class hkArray : public hkArrayBase<T>
{
public:
    void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141f56b00
template <>
void hkArray<hkVariableTweakingHelper::Vector4VariableInfo, hkContainerHeapAllocator>::clearAndDeallocate()
{
    hkVariableTweakingHelper::Vector4VariableInfo* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~Vector4VariableInfo();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkVariableTweakingHelper::Vector4VariableInfo));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_Vector4VariableInfo

// @f4 0x141f56c00  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_BoolVariableInfo {
struct IntArray;
struct Object;

struct BoolVariableInfo
{
    uint64_t m_name;
    uint8_t m_value;
    uint8_t m_tweakOn;
    uint8_t unk0a;
    uint8_t unk0b;
    uint32_t unk0c;
};

struct EntryArray
{
    BoolVariableInfo* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray*,uint32_t);
void hkStringPtr_ctor_2(Object*,const Object*);

void hkArray_pushBack_BoolVariableInfo(EntryArray* array, const BoolVariableInfo* e)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray*)array, 0x10);

    BoolVariableInfo* slot = &array->data[array->size];
    if (slot != 0)
    {
        hkStringPtr_ctor_2((Object*)slot, (const Object*)e);
        slot->m_value = e->m_value;
        slot->m_tweakOn = e->m_tweakOn;
    }

    array->size++;
}
}   // namespace ns_hkArray_pushBack_BoolVariableInfo

// @f4 0x141f56c70  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_IntVariableInfo {
struct IntArray;
struct Object;

struct IntVariableInfo
{
    uint64_t m_name;
    uint32_t m_value;
    uint8_t m_tweakOn;
};

struct EntryArray
{
    IntVariableInfo* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*, IntArray*, uint32_t);
void hkStringPtr_ctor_2(Object*, const Object*);

void hkArray_pushBack_IntVariableInfo(EntryArray* array, const IntVariableInfo* e)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, reinterpret_cast<IntArray*>(array), 0x10);

    IntVariableInfo* slot = array->data + array->size;
    if (slot != 0)
    {
        hkStringPtr_ctor_2(reinterpret_cast<Object*>(slot), reinterpret_cast<const Object*>(e));
        slot->m_value = e->m_value;
        slot->m_tweakOn = e->m_tweakOn;
    }

    array->size++;
}
}   // namespace ns_hkArray_pushBack_IntVariableInfo

// @f4 0x141f56ce0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_RealVariableInfo {
struct Object;
struct RealVariableInfo;
struct Object3;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct RealVariableInfo
{
    void* m_name;
    int m_value;
    unsigned char m_tweakOn_m_bool;
};

struct Object3
{
    void* m0;
    int m8;
    unsigned char m10;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);
void hkStringPtr_ctor_2(void*, void*);

void hkArray_pushBack_RealVariableInfo(Object* apArg1, RealVariableInfo* e)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x10);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 16) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 16);
        hkStringPtr_ctor_2(sub, e);
        sub->m8 = e->m_value;
        sub->m10 = e->m_tweakOn_m_bool;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArray_pushBack_RealVariableInfo

// @f4 0x141f56d50  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_Vector4VariableInfo {
struct IntArray;
struct Object;

struct Vector4VariableInfo
{
    uint64_t m_name;
    uint32_t m_x;
    uint32_t m_y;
    uint32_t m_z;
    uint32_t m_w;
    uint8_t m_tweakOn;
};

struct EntryArray
{
    Vector4VariableInfo* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray*,uint32_t);
void hkStringPtr_ctor_2(Object*,const Object*);

void hkArray_pushBack_Vector4VariableInfo(EntryArray* array, const Vector4VariableInfo* e)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray*)array, 0x20);

    Vector4VariableInfo* slot = array->data + array->size;
    if (slot != 0)
    {
        hkStringPtr_ctor_2((Object*)slot, (const Object*)e);
        slot->m_x = e->m_x;
        slot->m_y = e->m_y;
        slot->m_z = e->m_z;
        slot->m_w = e->m_w;
        slot->m_tweakOn = e->m_tweakOn;
    }

    ++array->size;
}
}   // namespace ns_hkArray_pushBack_Vector4VariableInfo
