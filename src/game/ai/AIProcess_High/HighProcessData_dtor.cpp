#include "BSIntrusiveRefCounted.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <stddef.h>
#include "shared/IAIWorldLocation.h"

class BSFixedString {
public:
    ~BSFixedString();
    const char* pData;
};
class BSFixedStringCS {
public:
    ~BSFixedStringCS();
    const char* pData;
};

template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    void Clear()
    {
        T* pObject = m_pObject;
        if (pObject) {
            m_pObject = 0;
            pObject->DecRefCount();
        }
    }
    T* m_pObject;
};

template <class T>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* pPtr;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~BSTArray() { Clear(); }
    void Clear()
    {
        T* pItems = static_cast<T*>(data);
        if (pItems) {
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            Deallocate();
            size = 0;
        }
    }
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
    uint32_t uiAllocSize;
};
template <int Bytes>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* pHeap;
        char Local[Bytes];
    };
    void* GetBuffer() { return (uiAllocSize & 0x80000000) ? Local : pHeap; }
};
template <class T, int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    ~BSTSmallArray()
    {
        if (this->GetBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }
};

namespace BSResource {
struct EntryBase;
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};
template <class DB>
class RHandleType {
public:
    ~RHandleType()
    {
        EntryBase* entry = pEntry;
        if (entry)
            DB::Release(entry);
    }
    void Clear()
    {
        EntryBase* entry = pEntry;
        if (entry) {
            pEntry = 0;
            DB::Release(entry);
        }
    }
    EntryBase* pEntry;
};
}

struct ModelEntryQueue {
    char data[0x18];
};
struct LipSynchEntryQueue {
    char data[0x18];
};
extern void BSResource_EntryQueue_Push_NiNode(ModelEntryQueue* self, BSResource::EntryBase* apEntry);
extern void BSResource_EntryQueue_Push_LipSynchAnim(LipSynchEntryQueue* self, BSResource::EntryBase* apEntry);

struct ModelEntryDB {
    char pad[0x88700];
    struct {
        ModelEntryQueue Buckets[512];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay)
        {
            auiStepDelay += uiStep;
            auiStepDelay &= 511;
            BSResource_EntryQueue_Push_NiNode(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
    static void Release(BSResource::EntryBase* apEntry);
};
struct LipSynchEntryDB {
    char pad[0x2700];
    struct {
        LipSynchEntryQueue Buckets[2];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay)
        {
            auiStepDelay += uiStep;
            auiStepDelay &= 1;
            BSResource_EntryQueue_Push_LipSynchAnim(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
    static void Release(BSResource::EntryBase* apEntry);
};
extern ModelEntryDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern LipSynchEntryDB* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
inline void ModelEntryDB::Release(BSResource::EntryBase* apEntry)
{
    ModelEntryDB* db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry))
        db->ReleaseQueueData.Push(apEntry, 511);
}
inline void LipSynchEntryDB::Release(BSResource::EntryBase* apEntry)
{
    LipSynchEntryDB* db = BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
    if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry))
        db->ReleaseQueueData.Push(apEntry, 1);
}

class BSSoundHandle {
public:
    bool Release(bool abImmediate);
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};
extern bool BSSoundHandle_IsValid(const BSSoundHandle* self);
extern bool BSSoundHandle_Stop(BSSoundHandle* self);

class NiAVObject;
class NiNode : public NiRefObject {
public:
    virtual void GetRTTI(); virtual void vf03(); virtual void vf04(); virtual void IsSwitchNode(); virtual void IsFadeNode();
    virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape();
    virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone();
    virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize();
    virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void UpdateControllers(); virtual void PerformOp();
    virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate(); virtual void SetDefaultMaterialNeedsUpdateFlag(); virtual void SetAppCulled(); virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags(); virtual void UpdateDownwardPass(); virtual void UpdateSelectedDownwardPass(); virtual void UpdateRigidDownwardPass(); virtual void UpdateWorldBound();
    virtual void UpdateWorldData(); virtual void UpdateTransformAndBounds(); virtual void UpdateTransforms(); virtual void PreAttachUpdate(); virtual void PostAttachUpdate();
    virtual void OnVisible(); virtual void AttachChild(); virtual void InsertChildAt(); virtual void vf60();
    virtual void DetachChild(NiAVObject* pkChild);
    char pad10[0x18];
    NiNode* m_pkParent;
};
class NiBillboardNode : public NiNode {};
class BGSAttackData : public NiRefObject {};
class ActorKnowledge : public NiRefObject {};
class DetectionListener : public NiRefObject {};

class PathingRequest {
public:
    virtual ~PathingRequest();
    volatile long uiRefCount;
};

class TESIdleForm : public TESForm {};

enum EXTRA_FLAGS_ENUM {};
class ExtraDataList {
public:
    void SetExtraFlag(EXTRA_FLAGS_ENUM aeFlag, bool abValue);
};
class TESObjectREFR {
public:
    char pad[0x100];
    ExtraDataList* spExtraList;
};

class DialogueItem {
public:
    ~DialogueItem();
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
};
struct DetectionEvent {
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
};
struct AvoidAreaStruct {
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    char data[0x30];
    AvoidAreaStruct* pNext;
};

inline void DeleteAvoidAreas(AvoidAreaStruct*& arpHead)
{
    AvoidAreaStruct* pArea = arpHead;
    while (pArea) {
        AvoidAreaStruct* pCurrent = pArea;
        pArea = pArea->pNext;
        delete pCurrent;
    }
    arpHead = 0;
}

class SpellItem;
extern void BSSimpleList_SpellItem_dtor(BSSimpleList<SpellItem*>* self);
inline void DeleteList(BSSimpleList<SpellItem*>* apList)
{
    if (apList) {
        BSSimpleList_SpellItem_dtor(apList);
        MemoryManager::Instance().Deallocate(apList, false);
    }
}
__forceinline void RemoveAll(BSSimpleList<SpellItem*>* apList)
{
    if (apList->m_pkNext) {
        BSSimpleList<SpellItem*>* pNext;
        do {
            pNext = apList->m_pkNext->m_pkNext;
            apList->m_pkNext->m_pkNext = 0;
            DeleteList(apList->m_pkNext);
            apList->m_pkNext = pNext;
        } while (pNext);
    }
    apList->m_item = 0;
}

namespace EyeTrackingService {
void RemoveEyeTarget(unsigned int& auiHandleC, class NiPoint2* apCurrentUV);
}
extern unsigned int EyeTrackingService_uiInvalidEyeHandleC;
extern bool BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str;

namespace NonMorphFaceManagement {
struct InstanceData {
    ~InstanceData();
    void* pData;
};
}
class BGSAnimationSequencer {
public:
    ~BGSAnimationSequencer();
    char data[0x38];
};
class BSPathingLocation {
public:
    ~BSPathingLocation();
    char data[0x30];
};
namespace Movement {
struct TypeData {
    BSFixedString TypeName;
    char data[0x78];
};
}
namespace AnimationSpeedInformationTypes {
struct AnimationStateAdjustment {
    BSFixedString StateName;
    float fAdjustment;
};
}
template <class K, class V>
struct BSTTuple {
    K first;
    V second;
};
struct IDLE_REPLAY_DELAY {
    TESIdleForm* pIdle;
    unsigned int uiTime;
};
struct QueuedDialogueType;
class Crime;

struct HighProcessData {
    ~HighProcessData();

    NonMorphFaceManagement::InstanceData NonMorphChannelsInstance;   // 0x0
    char pad008[0x18];
    BSTSmallArray<IDLE_REPLAY_DELAY, 1> replayDelayA;   // 0x20
    char pad040[0x30];
    const IAIWorldLocation* pSandBoxLocation;   // 0x70
    BSTArray<unsigned int> LastSpokenToArray;   // 0x78
    BGSAnimationSequencer AnimSequencer;   // 0x90
    char pad0c8[0xd8];
    Movement::TypeData CurrentMovementType;   // 0x1a0
    char pad220[0x4c];
    unsigned int uiEyeTrackHandle;   // 0x26c
    char pad270[0x8];
    BSPathingLocation CachedPathingLocation;   // 0x278
    char pad2a8[0x28];
    AvoidAreaStruct* pAvoidAreas;   // 0x2d0
    char pad2d8[0x8];
    BSFixedStringCS strVoiceSubtitle;   // 0x2e0
    BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge> > > KnowledgeArray;   // 0x2e8
    char KnowledgeLock[0x8];   // 0x300
    BSTArray<QueuedDialogueType*> QueueofGreetingsArray;   // 0x308
    NiPointer<BGSAttackData> spAttackData;   // 0x320
    char pad328[0x68];
    NiNode* pNode;   // 0x390
    char pad398[0x34];
    BSSoundHandle SoundHandle[2];   // 0x3cc
    char pad3dc[0x3c];
    TESIdleForm* pTalkIdle;   // 0x418
    BSFixedString LoadingDynamicIdleFilename;   // 0x420
    char pad428[0x10];
    DialogueItem* pGreetTopic;   // 0x438
    char pad440[0x8];
    BSResource::RHandleType<ModelEntryDB> hFaceGenGeomHandle;   // 0x448
    char pad450[0x18];
    NiPointer<NiBillboardNode> spHealthBarNode;   // 0x468
    char pad470[0x10];
    BSSimpleList<SpellItem*>* pLeveledSpellList;   // 0x480
    char pad488[0x18];
    BSResource::RHandleType<LipSynchEntryDB> hLipSynchAnim;   // 0x4a0
    char pad4a8[0x10];
    DetectionEvent* pActorsGeneratedDetectionEvent;   // 0x4b8
    NiPointer<DetectionListener> spDetectionListener;   // 0x4c0
    char UpdateDetectionTimer[0x8];   // 0x4c8
    BSTSmartPointer<PathingRequest> spRequest;   // 0x4d0
    BSTSmallArray<int, 2> QueuedActionA;   // 0x4d8
    BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment> QueuedAdjustmentA;   // 0x4f0
    BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment> LastQueuedAdjustmentA;   // 0x508
    char pad520[0x30];
    Crime* pCrimeToReactTo;   // 0x550
    char pad558[0x8];
    TESForm* pRetrieveTarget;   // 0x560
    char pad568[0x38];
};
static_assert(offsetof(HighProcessData, uiEyeTrackHandle) == 0x26c, "layout");
static_assert(offsetof(HighProcessData, SoundHandle) == 0x3cc, "layout");
static_assert(offsetof(HighProcessData, pRetrieveTarget) == 0x560, "layout");
static_assert(sizeof(HighProcessData) == 0x5a0, "layout");

// src: PC_PDB_2019 0x140e6a160
HighProcessData::~HighProcessData()
{
    for (unsigned int i = 0; i < 2; ++i) {
        if (BSSoundHandle_IsValid(&SoundHandle[i])) {
            BSSoundHandle_Stop(&SoundHandle[i]);
            SoundHandle[i].Release(true);
        }
    }
    if (spHealthBarNode.m_pObject) {
        if (spHealthBarNode.m_pObject->m_pkParent)
            spHealthBarNode.m_pObject->m_pkParent->DetachChild(reinterpret_cast<NiAVObject*>(spHealthBarNode.m_pObject));
        spHealthBarNode.Clear();
    }
    pNode = 0;
    pCrimeToReactTo = 0;
    DeleteAvoidAreas(pAvoidAreas);
    delete pGreetTopic;
    if (pLeveledSpellList) {
        RemoveAll(pLeveledSpellList);
        DeleteList(pLeveledSpellList);
        pLeveledSpellList = 0;
    }
    if (pActorsGeneratedDetectionEvent)
        delete pActorsGeneratedDetectionEvent;
    if (LastSpokenToArray.data) {
        LastSpokenToArray.Deallocate();
        LastSpokenToArray.size = 0;
    }
    if (EyeTrackingService_uiInvalidEyeHandleC != uiEyeTrackHandle)
        EyeTrackingService::RemoveEyeTarget(uiEyeTrackHandle, 0);
    if (BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str)
        hFaceGenGeomHandle.Clear();
    pSandBoxLocation = 0;
    delete pTalkIdle;
    pTalkIdle = 0;
    if (pRetrieveTarget) {
        const TESObjectREFR* pRef = pRetrieveTarget->IsReference();
        if (pRef)
            pRef->spExtraList->SetExtraFlag(static_cast<EXTRA_FLAGS_ENUM>(2), false);
    }
}
