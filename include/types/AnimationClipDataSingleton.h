// AnimationClipDataSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"

struct AnimationDataCleanupEvent;
struct AnimationDataSetupEvent;
class BSFixedString;
class BSResourceNiBinaryStream;
class BoundAnimationData;
struct SubgraphIdentifier;
struct _FILETIME;

class AnimationClipDataSingleton : public BSTSingletonSDM<AnimationClipDataSingleton,BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<AnimationDataSetupEvent>, public BSTEventSink<AnimationDataCleanupEvent>
{
public:
    virtual ~AnimationClipDataSingleton();
    virtual int ProcessEvent(const AnimationDataCleanupEvent &, BSTEventSource<AnimationDataCleanupEvent> *);
    virtual int ProcessEvent(const AnimationDataSetupEvent &, BSTEventSource<AnimationDataSetupEvent> *);
    bool ContainsSubgraphAndOffsetData(const SubgraphIdentifier &);
    void RemoveSubgraphAndOffsetData(const SubgraphIdentifier &);
    bool ReadSubgraphDataHelper(BSResourceNiBinaryStream &, const SubgraphIdentifier &, const _FILETIME &, const bool, const bool, const bool);
    bool ReadClipGeneratorDataHelper(BSResourceNiBinaryStream &, const _FILETIME &, const bool);
    void AddAnimationOffsetData(const BSFixedString &, BoundAnimationData &);
    void RemoveAnimationOffsetData(const BSFixedString &, const BoundAnimationData *);

    __declspec(align(8)) uint8_t mClipGeneratorData[0x30];   // BSTHashMap<BSFixedString,LoadedGraphData const *,BSTDefaultScatterTable>, 0x18
    __declspec(align(8)) uint8_t mAnimationOffsetData[0x30];   // BSTHashMap<BSFixedString,BoundAnimationData *,BSTDefaultScatterTable>, 0x48
    __declspec(align(8)) uint8_t mSubgraphData[0x30];   // BSTHashMap<SubgraphIdentifier,SubgraphClipData *,BSTDefaultScatterTable>, 0x78
    BSReadWriteLock ClipDataSingletonLock;   // 0xa8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool ReadSubgraphAndOffsetData(BSResourceNiBinaryStream &, const SubgraphIdentifier &, const bool);
};   // 0xb0
