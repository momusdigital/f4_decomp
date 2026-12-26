// src/f4staging/f4blk_1418b0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418b2bf0
namespace f4m_1418b2bf0 {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 via hklayout); call shape of hkbBehaviorLinkingUtils::convertAnnotationsToTriggers per projectanarchy_2013 Source\Behavior\Utilities\Utils\hkbBehaviorLinkingUtils.h:109 (declaration only)
// Layout header for hkbBehaviorLinkingUtils::convertAnnotationsToTriggers (0x1418b2bf0, 688 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?convertAnnotationsToTriggers@hkbBehaviorLinkingUtils@@SAXAEAVhkbClipGenerator@@AEBV?$hkStringMap@HUhkContainerHeapAllocator@@@@PEBVhkbSymbolIdMap@@@Z
// signature:  public: static void __cdecl hkbBehaviorLinkingUtils::convertAnnotationsToTriggers(class hkbClipGenerator &,class hkStringMap<int,struct hkContainerHeapAllocator> const &,class hkbSymbolIdMap const *)
// params:     hkbClipGenerator & clipGenerator, hkStringMap<int,hkContainerHeapAllocator> const & annotationToEventIdMap, hkbSymbolIdMap const * eventIdMap
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1418ac690 hkbClipGenerator::getDurationLocalTime
// callee:     0x1417c8e30 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>::getWithDefault
// callee:     0x1418ac6f0 hkbClipGenerator::addTrigger
// vcalls:     through vtable slots +0x18 (slot 3), +0x28 (slot 5)
//   vtable:   hkbBindable: virtuals declared in vftable order (4 entries)
//   vtable:   hkbClipGenerator: virtuals not declared: bases hkbGenerator and hkbNode have none here either
//   vtable:   hkbGenerator: virtuals not declared: base hkbNode has none here either
//   vtable:   hkbNode: virtuals not declared: hkbNode adds slots 7 to 22, with handleEvent in slot 9 (+0x48)
//   vtable:   hkbSymbolIdMap: virtuals declared in vftable order (3 entries)
// lines:      26 statement groups from the dev PDB line table (1.10.155 rva 0x18b2be0, identical)
//   +0x00..+0x1b hkbbehaviorlinkingutils.cpp:674  6 ins
//   +0x1c..+0x2b hkbbehaviorlinkingutils.cpp:675  4 ins
//   +0x2c..+0x42 hkbbehaviorlinkingutils.cpp:678  5 ins
//   +0x43..+0x4b hkbbehaviorlinkingutils.cpp:681  3 ins
//   +0x4c..+0x15a hkbbehaviorlinkingutils.cpp:683  71 ins  calls qword ptr [rax + 0x18], qword ptr [rax + 0x18]
//   +0x15b..+0x166 hkbbehaviorlinkingutils.cpp:687  5 ins
//   +0x167..+0x16e hkbbehaviorlinkingutils.cpp:690  2 ins  calls ?getDurationLocalTime@hkbClipGenerator@@QEBAMXZ
//   +0x16f..+0x184 hkbbehaviorlinkingutils.cpp:692  5 ins
//   +0x185..+0x1af hkbbehaviorlinkingutils.cpp:687  7 ins
//   +0x1b0..+0x1b3 hkbbehaviorlinkingutils.cpp:694  1 ins
//   +0x1b4..+0x1c9 hkbbehaviorlinkingutils.cpp:698  4 ins
//   +0x1ca..+0x1cf hkbbehaviorlinkingutils.cpp:694  2 ins
//   +0x1d0..+0x1d4 hkbbehaviorlinkingutils.cpp:698  1 ins
//   +0x1d5..+0x1db hkbbehaviorlinkingutils.cpp:704  2 ins
//   +0x1dc..+0x1e4 hkbbehaviorlinkingutils.cpp:701  2 ins
//   +0x1e5..+0x1e9 hkbbehaviorlinkingutils.cpp:704  1 ins  calls ?getWithDefault@?$hkCachedHashMap@UhkStringMapOperations@@Uh
//   +0x1ea..+0x1ee hkbbehaviorlinkingutils.cpp:706  2 ins
//   +0x1ef..+0x1f3 hkbbehaviorlinkingutils.cpp:708  2 ins
//   +0x1f4..+0x1ff hkbbehaviorlinkingutils.cpp:710  4 ins  calls qword ptr [r8 + 0x28]
//   +0x200..+0x204 hkbbehaviorlinkingutils.cpp:713  2 ins
//   +0x205..+0x214 hkbbehaviorlinkingutils.cpp:717  3 ins
//   +0x215..+0x21e hkbbehaviorlinkingutils.cpp:719  4 ins
//   +0x21f..+0x245 hkbbehaviorlinkingutils.cpp:722  8 ins  calls ?addTrigger@hkbClipGenerator@@QEAAXMAEBVhkbEventBase@@_N11@Z
//   +0x246..+0x256 hkbbehaviorlinkingutils.cpp:698  4 ins
//   +0x257..+0x2a4 hkbbehaviorlinkingutils.cpp:692  13 ins
//   +0x2a5..+0x2af hkbbehaviorlinkingutils.cpp:729  4 ins
//   statement order: 674 675 678 681 683 687 690 692 687 694 698 694 698 704 701 704 706 708 710 713 717 719 722 698 692 729
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkbBehaviorLinkingUtils.obj  (module hkbBehaviorLinkingUtils.obj, compiler 17.0.61030.0, build_diff identical, tier high)
// source:     Havok/Behavior/Utilities/Utils/hkbBehaviorLinkingUtils.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Utilities/hkbUtilities.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH _UNICODE UNICODE
// class hdr:  Havok/behavior/utilities/utils/hkbbehaviorlinkingutils.h:38
// types:      28 defined here, 15 forward-declared, 9 enums
// enums:      hkJobSpuType, hkJobType, hkaAnimation::AnimationType, hkaAnimationBinding::BlendHint, hkaDefaultAnimationControl::EaseStatus, hkbClipGenerator::PlaybackMode, hkbNode::CloneState, hkbNodeInfo::Flags, hkbNodeType (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.


template<class T0, class T1> class hkStringMap;
template<class T0, class T1> class hkCachedHashMap;
struct hkJob;
class hkSemaphore;
struct hkStringMapOperations;
class hkaAnimatedReferenceFrame;
class hkaAnimation;
class hkaAnimationBinding;
class hkaAnimationControl;
class hkaAnimationControlListener;
class hkaAnimationSampleAndCombineJobBase;
class hkaAnimationSampleOnlyJob;
class hkaAnnotationTrack;
class hkaDefaultAnimationControl;
class hkaDefaultAnimationControlListener;
class hkaDefaultAnimationControlMapperData;
struct hkaJobDoneNotifier;
class hkaSkeletonMapper;
class hkbBehaviorGraph;
class hkbBehaviorLinkingUtils;
class hkbBindable;
class hkbBindableCollector;
class hkbClipGenerator;
class hkbClipTrigger;
class hkbClipTriggerArray;
class hkbContext;
class hkbEventBase;
class hkbGenerator;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
class hkbSymbolIdMap;
struct hkbSyncVariableSetup;
class hkbVariableBindingSet;
enum hkJobSpuType {};   // enumerators are not in the PDB facts
enum hkJobType {};   // enumerators are not in the PDB facts
enum hkbNodeType {};   // enumerators are not in the PDB facts
// Havok/behavior/utilities/utils/hkbbehaviorlinkingutils.h:38  (size 0x1)
class hkbBehaviorLinkingUtils
{
public:
    static void convertAnnotationsToTriggers(hkbClipGenerator & clipGenerator, hkStringMap<int,hkContainerHeapAllocator> const & annotationToEventIdMap, hkbSymbolIdMap const * eventIdMap) throw();   // the target
};
// havok/source/animation/animation/animation/hkaanimation.h:22  (size 0x38)
class hkaAnimation : public hkReferencedObject
{
public:
    struct DataChunk;
    enum AnimationType {};   // enumerators are not in the PDB facts
    // havok/source/animation/animation/animation/hkaanimation.h:89  (size 0x10)
    struct DataChunk
    {
        const unsigned char* m_data;   // 0x0
        unsigned int m_size;   // 0x8
    };
    hkEnum<hkaAnimation::AnimationType,int> m_type;   // 0x10
    float m_duration;   // 0x14
    int m_numberOfTransformTracks;   // 0x18
    int m_numberOfFloatTracks;   // 0x1c
    hkRefPtr<hkaAnimatedReferenceFrame const > m_extractedMotion;   // 0x20
    hkArray<hkaAnnotationTrack,hkContainerHeapAllocator> m_annotationTracks;   // 0x28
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
// Havok/animation/animation/playback/multithreaded/hkajobdonenotifier.h:20  (size 0x10)
struct hkaJobDoneNotifier
{
    hkSemaphore* m_semaphore;   // 0x0
    unsigned int* m_flag;   // 0x8
};
// Havok/animation/animation/playback/multithreaded/sampleandcombine/hkaanimationsampleandcombinejobs.h:25  (size 0x30)
class hkaAnimationSampleAndCombineJobBase : public hkJob
{
public:
    unsigned int m_bufferSize;   // 0x10
    hkaJobDoneNotifier m_jobDoneNotifier;   // 0x18
    unsigned char pad_0028[0x8];
};
// Havok/animation/animation/playback/multithreaded/sampleandcombine/hkaanimationsampleandcombinejobs.h:60  (size 0x40)
class hkaAnimationSampleOnlyJob : public hkaAnimationSampleAndCombineJobBase
{
public:
    struct AnimationData;
    // Havok/animation/animation/playback/multithreaded/sampleandcombine/hkaanimationsampleandcombinejobs.h:76  (size 0xf0)
    struct AnimationData
    {
        unsigned int m_frameIndex;   // 0x0
        float m_frameDelta;   // 0x4
        unsigned int m_maxTransformTrack;   // 0x8
        unsigned int m_maxFloatTrack;   // 0xc
        const hkaAnimation* m_animationOnCPU;   // 0x10
        hkaAnimation::AnimationType m_animationType;   // 0x18
        hkaAnimation::DataChunk m_chunks[11];   // 0x20
        int m_numValidChunks;   // 0xd0
        hkQsTransformf* m_poseOut;   // 0xd8
        float* m_floatSlotsOut;   // 0xe0
        unsigned char pad_00e8[0x8];
    };
    hkaAnimationSampleOnlyJob::AnimationData* m_animData;   // 0x30
    int m_numAnims;   // 0x38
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
// Havok/behavior/behavior/generator/clip/hkbclipgenerator.h:105  (size 0x160)
class hkbClipGenerator : public hkbGenerator
{
public:
    struct Echo;
    enum PlaybackMode {};   // enumerators are not in the PDB facts
    // Havok/behavior/behavior/generator/clip/hkbclipgenerator.h:176  (size 0x10)
    struct Echo
    {
        float m_offsetLocalTime;   // 0x0
        float m_weight;   // 0x4
        float m_dwdt;   // 0x8
        unsigned char pad_000c[0x4];
    };
    // virtual list not emitted: bases hkbGenerator and hkbNode have none here either
    float getDurationLocalTime() const throw();   // callee 0x1418ac690
    void addTrigger(float localTime, hkbEventBase const & event, bool relativeToEndOfClip, bool acyclic, bool isAnnotation) throw();   // callee 0x1418ac6f0
    hkStringPtr m_animationBundleName;   // 0x88
    hkStringPtr m_animationName;   // 0x90
    hkRefPtr<hkbClipTriggerArray> m_triggers;   // 0x98
    unsigned int m_userPartitionMask;   // 0xa0
    float m_cropStartAmountLocalTime;   // 0xa4
    float m_cropEndAmountLocalTime;   // 0xa8
    float m_startTime;   // 0xac
    float m_playbackSpeed;   // 0xb0
    float m_enforcedDuration;   // 0xb4
    float m_userControlledTimeFraction;   // 0xb8
    short m_animationBindingIndex;   // 0xbc
    hkEnum<hkbClipGenerator::PlaybackMode,signed char> m_mode;   // 0xbe
    char m_flags;   // 0xbf
    hkArray<hkaAnimationSampleOnlyJob::AnimationData,hkContainerHeapAllocator> m_animDatas;   // 0xc0
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;   // 0xd0
    hkRefPtr<hkbClipTriggerArray> m_originalTriggers;   // 0xd8
    hkaDefaultAnimationControlMapperData* m_mapperData;   // 0xe0
    hkaAnimationBinding* m_binding;   // 0xe8
    int m_numAnimationTracks;   // 0xf0
    hkQsTransformf m_extractedMotion;   // 0x100
    hkArray<hkbClipGenerator::Echo,hkContainerHeapAllocator> m_echos;   // 0x130
    float m_localTime;   // 0x140
    float m_time;   // 0x144
    float m_previousUserControlledTimeFraction;   // 0x148
    int m_bufferSize;   // 0x14c
    hkBool m_atEnd;   // 0x150
    hkBool m_ignoreStartTime;   // 0x151
    hkBool m_pingPongBackward;   // 0x152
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
// Havok/behavior/behavior/generator/clip/hkbclipgenerator.h:85  (size 0x20)
class hkbClipTriggerArray : public hkReferencedObject
{
public:
    hkArray<hkbClipTrigger,hkContainerHeapAllocator> m_triggers;   // 0x10
};
// Havok/animation/animation/playback/control/hkaanimationcontrol.h:19  (size 0x58)
class hkaAnimationControl : public hkReferencedObject
{
public:
    float m_localTime;   // 0x10
    float m_weight;   // 0x14
    hkArray<unsigned char,hkContainerHeapAllocator> m_transformTrackWeights;   // 0x18
    hkArray<unsigned char,hkContainerHeapAllocator> m_floatTrackWeights;   // 0x28
    hkRefPtr<hkaAnimationBinding const > m_binding;   // 0x38
    hkArray<hkaAnimationControlListener *,hkContainerHeapAllocator> m_listeners;   // 0x40
    float m_motionTrackWeight;   // 0x50
};
// Havok/animation/animation/playback/control/default/hkadefaultanimationcontrol.h:21  (size 0xc0)
class hkaDefaultAnimationControl : public hkaAnimationControl
{
public:
    enum EaseStatus {};   // enumerators are not in the PDB facts
    float m_masterWeight;   // 0x58
    float m_playbackSpeed;   // 0x5c
    unsigned int m_overflowCount;   // 0x60
    unsigned int m_underflowCount;   // 0x64
    int m_maxCycles;   // 0x68
    hkVector4f m_easeInCurve;   // 0x70
    hkVector4f m_easeOutCurve;   // 0x80
    float m_easeInvDuration;   // 0x90
    float m_easeT;   // 0x94
    hkaDefaultAnimationControl::EaseStatus m_easeStatus;   // 0x98
    float m_cropStartAmountLocalTime;   // 0x9c
    float m_cropEndAmountLocalTime;   // 0xa0
    hkArray<hkaDefaultAnimationControlListener *,hkContainerHeapAllocator> m_defaultListeners;   // 0xa8
    hkaDefaultAnimationControlMapperData* m_mapper;   // 0xb8
};
// Havok/animation/animation/playback/control/default/hkadefaultanimationcontrol.h:218  (size 0x48)
class hkaDefaultAnimationControlMapperData : public hkReferencedObject
{
public:
    const hkaSkeletonMapper* m_mapper;   // 0x10
    hkArray<short,hkContainerHeapAllocator> m_srcBoneToTrackIndices;   // 0x18
    hkArray<short,hkContainerHeapAllocator> m_dstBoneToTrackIndices;   // 0x28
    hkArray<short,hkContainerHeapAllocator> m_dstTrackToBoneIndices;   // 0x38
};
// havok/source/animation/animation/animation/hkaanimationbinding.h:22  (size 0x58)
class hkaAnimationBinding : public hkReferencedObject
{
public:
    enum BlendHint {};   // enumerators are not in the PDB facts
    hkStringPtr m_originalSkeletonName;   // 0x10
    hkRefPtr<hkaAnimation> m_animation;   // 0x18
    hkArray<short,hkContainerHeapAllocator> m_transformTrackToBoneIndices;   // 0x20
    hkArray<short,hkContainerHeapAllocator> m_floatTrackToFloatSlotIndices;   // 0x30
    hkArray<short,hkContainerHeapAllocator> m_partitionIndices;   // 0x40
    hkEnum<hkaAnimationBinding::BlendHint,signed char> m_blendHint;   // 0x50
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
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 def) const throw();   // callee 0x1417c8e30
    hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>::Elem* m_elem;   // 0x0
    int m_numElems;   // 0x8
    int m_hashMod;   // 0xc
    hkStringMapOperations m_ops;   // 0x10
};
// Havok/common/base/container/stringmap/hkstringmap.h:36  (size 0x18)
template<> class hkStringMap<int,hkContainerHeapAllocator>
{
public:
    hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator> m_map;   // 0x0
};
// havok/source/behavior/behavior/linker/hkbsymbolidmap.h:18  (size 0x30)
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkbSymbolIdMap();   // slot 0 (+0x0)
    virtual int getExternal(int internal) const;   // slot 4 (+0x20)
    virtual int getInternal(int external) const throw();   // slot 5 (+0x28)
    hkArray<int,hkContainerHeapAllocator> m_internalToExternalMap;   // 0x10
    hkPointerMap<int,int,hkContainerHeapAllocator> m_externalToInternalMap;   // 0x20
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkbBehaviorLinkingUtils hkl_t0;
typedef hkbClipGenerator hkl_t1;
typedef hkbGenerator hkl_t2;
typedef hkbNode hkl_t3;
typedef hkbBindable hkl_t4;
typedef hkbVariableBindingSet hkl_t5;
typedef hkbNodeInfo hkl_t6;
typedef hkbGeneratorPartitionInfo hkl_t7;
typedef hkbGeneratorSyncInfo hkl_t8;
typedef hkbGeneratorSyncInfo::SyncPoint hkl_t9;
typedef hkbGeneratorSyncInfo::ActiveInterval hkl_t10;
typedef hkbClipTriggerArray hkl_t11;
typedef hkaAnimationSampleOnlyJob::AnimationData hkl_t12;
typedef hkaAnimationSampleOnlyJob hkl_t13;
typedef hkaAnimationSampleAndCombineJobBase hkl_t14;
typedef hkJob hkl_t15;
typedef hkaJobDoneNotifier hkl_t16;
typedef hkaAnimation hkl_t17;
typedef hkaAnimation::DataChunk hkl_t18;
typedef hkaDefaultAnimationControl hkl_t19;
typedef hkaAnimationControl hkl_t20;
typedef hkaDefaultAnimationControlMapperData hkl_t21;
typedef hkaAnimationBinding hkl_t22;
typedef hkbClipGenerator::Echo hkl_t23;
typedef hkStringMap<int,hkContainerHeapAllocator> hkl_t24;
typedef hkStringMapOperations hkl_t25;
typedef hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator> hkl_t26;
typedef hkbSymbolIdMap hkl_t27;

// src: rebuilt from the listing and PDB layouts (hkbBehaviorLinkingUtils::convertAnnotationsToTriggers, PDB line map 674-729); API from projectanarchy_2013 Source\Behavior\Utilities\Utils\hkbBehaviorLinkingUtils.h:109
class hkbEventPayload;
class hkbEventBase { public: int m_id; hkbEventPayload* m_payload; };
class hkaAnnotationTrack {
public:
    struct Annotation { float m_time; hkStringPtr m_text; };
    hkStringPtr m_trackName;
    hkArray<hkaAnnotationTrack::Annotation, hkContainerHeapAllocator> m_annotations;
};

void hkbBehaviorLinkingUtils::convertAnnotationsToTriggers(hkbClipGenerator& clipGenerator, const hkStringMap<int,hkContainerHeapAllocator>& annotationToEventIdMap, const hkbSymbolIdMap* eventIdMap) throw()
{
    if (annotationToEventIdMap.m_map.m_numElems > 0)
    {
        const hkaAnimation* animation = (clipGenerator.m_animationControl && clipGenerator.m_animationControl->m_binding)
            ? clipGenerator.m_animationControl->m_binding->m_animation
            : hkRefPtr<hkaAnimation>(0);
        int numTracks = animation ? animation->m_annotationTracks.getSize() : 0;
        float duration = clipGenerator.getDurationLocalTime();
        for (int t = 0; t < numTracks; t++)
        {
            const hkaAnnotationTrack& track = animation->m_annotationTracks[t];
            int numAnn = track.m_annotations.getSize();
            for (int a = 0; a < numAnn; a++)
            {
                const hkaAnnotationTrack::Annotation& ann = track.m_annotations[a];
                int id = (int)annotationToEventIdMap.m_map.getWithDefault((unsigned __int64)ann.m_text.cString(), (unsigned __int64)-1);
                if (id == -1) continue;
                if (eventIdMap) id = eventIdMap->getInternal(id);
                if (id == -1) continue;
                float time = ann.m_time;
                float local = time - clipGenerator.m_cropStartAmountLocalTime;
                if (local >= 0.0f && local <= duration)
                {
                    hkbEventBase event;
                    event.m_id = id;
                    event.m_payload = 0;
                    clipGenerator.addTrigger(time, event, false, false, true);
                }
            }
        }
    }
}


}   // namespace f4m_1418b2bf0
