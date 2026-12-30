// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <float.h>
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include "BSTEventSource.h"
#include "havok_base.h"
#include <type_traits>
#include "BSScrapArray.h"
#include <string.h>
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include "BSTSmallArrayHeapAllocator_24.h"
#include <xmmintrin.h>
#include "shared/BSIRagdollDriver.h"
#include "shared/SubgraphIdentifier.h"
#include "shared/BSTArrayConstIterator.h"
#include "BSTEventSink.h"
#include "NiPointer.h"
#include "shared/BSAnimationDBData.h"
#include "shared/BShkNonTransformController.h"
#include "hkbGeneratorOutput.h"
#include "NiAVObject.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/ScrapHeap.h"
#include "types/hkLocalFrame.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSFlattenedBoneRef.h"
#include "types/BSBoneLODSetting.h"
#include "types/hkbPhysicsInterface.h"
#include "types/hkbAttachmentManager.h"
#include "types/hkbCharacterSetup.h"
#include "types/hkbSharedEventQueue.h"
#include "types/hkbGeneratorOutputListener.h"
#include "types/hkbEventPayload.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/BShkbAnimationGraphSwapData.h"
#include "types/hkbnpPhysicsInterface.h"

// @f4 0x14161b790  bsanimation/BShkbAnimationGraph.cpp:623
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BShkbAnimationGraph_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// The allocator of a BSTSmallArray: the items live in the local buffer while the top bit of the capacity is set.
template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() : uiCapacity(0x80000000) {}

    unsigned int uiCapacity;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[SIZE];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};


// src: modding community (member names)
template <class Event>
class BSTEventSource
{
public:
    BSTEventSource() : lock(), notifying(false) {}

    InitializedSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    bool notifying;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;
};



// Havok's character instance (0xD8 bytes); only its constructor is used here.
class hkbCharacter
{
public:
    hkbCharacter();

    void* unk00;
    void* unk08;
    void* m_nearbyCharacters_m_data;
    void* unk18;
    void* m_userData;
    void* unk28;
    void* m_generatorOutput;
    void* m_name_m_stringAndFlag;
    void* m_ragdollDriver_m_pntr;
    void* m_ragdollInterface_m_pntr;
    void* m_characterControllerDriver_m_pntr;
    void* m_footIkDriver_m_pntr;
    void* m_handIkDriver_m_pntr;
    void* m_dockingDriver_m_pntr;
    void* m_aiControlDriver_m_pntr;
    void* m_setup_m_pntr;
    void* m_behaviorGraph_m_pntr;
    void* m_projectData_m_pntr;
    void* m_animationBindingSet_m_pntr;
    void* m_spatialQueryInterface;
    void* m_world;
    void* m_boneAttachments_m_data;
    void* unkB0;
    void* m_eventQueue;
    void* m_characterLuaState;
    void* m_assetManager;
    void* unkD0;
};

class BSActiveGraphIfInactiveEvent;
class BSTransformDeltaEvent;

class hkbBehaviorGraph : public hkReferencedObject
{
};

class bhkWorld;

namespace BShkbHkxDB
{
    struct DBTraits;
    struct ProjectDBData;
}

namespace BSResource
{
    template <class T_TRAITS>
    class EntryDB;

    template <class T_TRAITS, class T_DB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T_DATA, class T_ARGS>
    class Entry;

    template <class T_ENTRY, class T_DB>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}

        T_ENTRY* pEntry;
    };
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> AnimationDB;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, AnimationDB>::CArgs> AnimationDBEntry;

class BShkbAnimationGraph : public BSIntrusiveRefCounted,
                            public BSIRagdollDriver,
                            public BSTEventSource<BSActiveGraphIfInactiveEvent>,
                            public BSTEventSource<BSAnimationGraphEvent>,
                            public BSTEventSource<BSMovementDataChangedEvent>,
                            public BSTEventSource<BSSubGraphActivationUpdate>,
                            public BSTEventSource<BSTransformDeltaEvent>
{
public:
    struct PushediStateInfo
    {
        void* unk00;
        void* unk08;
    };

    struct PushedSpeedContourInfo
    {
        void* unk00;
        void* unk08;
        void* unk10;
    };

    BShkbAnimationGraph(unsigned __int64 auiHolderID, bool abSetupBoneLOD);
    virtual ~BShkbAnimationGraph();

    hkbCharacter CharacterInstance;
    BSTArray<BSFlattenedBoneRef> BoneMappingA;
    BSTArray<BShkNonTransformController*> NonTransControllerA;
    BSTArray<BSBoneLODSetting> BoneLODA;
    BSTSmallArray<hkRefPtr<hkbEventPayload>, 1> LoadedEventPayloadA;
    BSTSmallArray<BSTTuple<int, PushediStateInfo>, 1> iStateQueueA;
    BSTSmallArray<PushedSpeedContourInfo, 1> SpeedContourQueueA;
    float fInterpolationTimeOffsetA[2];
    InitializedSpinLock SwapDataLock;
    BSFixedString ProjectName;
    BSResource::RHandleType<AnimationDBEntry, AnimationDB> ProjectHandle;
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
    unsigned __int64 uiHolderID;
    NiPointer<NiAVObject> spSkeletonRoot;
    hkbGeneratorOutput* pOutput;
    hkbGeneratorOutput* pLastOutput;
    BShkbAnimationGraphSwapData* pSwapData;
    float fTimestep;
    float fCurrentOutputWeight;
    float fPreviousOutputWeight;
    bhkWorld* pPhysicsWorld;
    unsigned short usNumBones;
    bool bDirtyNonTransTargets;
    bool bIsInLoad;
    bool bIsInActivate;
    bool bUpdate;
    bool bGenerate;
    bool bUseBoneLOD;
    bool bControlsGamebryoAnimation;
    bool bFootIKEnabled;
    bool bQueuedRelinkGlobalTransitions;
};

// src: PC_PDB_2019 0x14161b790
BShkbAnimationGraph::BShkbAnimationGraph(unsigned __int64 auiHolderID, bool abSetupBoneLOD)
    : SwapDataLock(),
      pProjectDBData(0),
      uiHolderID(auiHolderID),
      pOutput(0),
      pLastOutput(0),
      pSwapData(0),
      fTimestep(0.0f),
      fCurrentOutputWeight(0.0f),
      fPreviousOutputWeight(0.0f),
      pPhysicsWorld(0),
      usNumBones(0),
      bDirtyNonTransTargets(false),
      bIsInLoad(false),
      bIsInActivate(false),
      bUpdate(false),
      bGenerate(false),
      bUseBoneLOD(abSetupBoneLOD),
      bControlsGamebryoAnimation(false),
      bFootIKEnabled(false),
      bQueuedRelinkGlobalTransitions(false)
{
    for (int i = 0; i < 2; ++i)
        fInterpolationTimeOffsetA[i] = -FLT_MAX;
}
}   // namespace ns_BShkbAnimationGraph_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14161ca50  bsanimation/BShkbAnimationGraph.cpp:1143
namespace ns_BShkbAnimationGraph_UpdateHavokState {
class hkbCharacter;
class BShkbAnimationGraph;

class BSBehaviorGraphSwapSingleton {
public:
    bool PerformQueuedGlobalTransitionRelink(BShkbAnimationGraph& graph);
};

extern BSBehaviorGraphSwapSingleton* BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;

struct hkbContext {
    hkbContext(hkbCharacter* character, hkbPhysicsInterface* physicsInterface, hkbAttachmentManager* attachmentManager);
    ~hkbContext();
    uint8_t unk000[0x60];
};

extern "C" __declspec(thread) uint32_t etMemContextS;

class hkbCharacter {
public:
    uint8_t unk000[0x8];
};

struct bhkWorld {
    uint8_t unk000[0x30];
    hkbPhysicsInterface* spBehaviorInterface;
};

struct hkbBehaviorGraph {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void update(hkbContext* context, float deltaTime);
};

class BShkbAnimationGraph {
public:
    uint8_t unk000[0x1c8];
    hkbCharacter character;
    uint8_t unk1d0[0x188];
    BSSpinLock swapDataLock;
    uint8_t unk360[0x18];
    hkbBehaviorGraph* behaviorGraph;
    uint8_t unk380[0x38];
    bhkWorld* physicsWorld;
    uint8_t unk3c0[0xa];
    bool queuedRelink;
    uint8_t unk3cb[5];

    void UpdateHavokState(float afDeltaTime);
};

struct TlsGuard {
    uint32_t saved;
    TlsGuard(uint32_t val) : saved(etMemContextS) {
        etMemContextS = val;
    }
    ~TlsGuard() {
        etMemContextS = saved;
    }
};

struct SpinLockGuard {
    BSSpinLock* lock;
    SpinLockGuard(BSSpinLock* l) : lock(l) {
        lock->Lock(0);
    }
    ~SpinLockGuard() {
        if (lock)
            lock->Unlock();
    }
};

void BShkbAnimationGraph::UpdateHavokState(float afDeltaTime)
{
    TlsGuard guard(0x73);

    hkbContext context(
        &character,
        physicsWorld ? physicsWorld->spBehaviorInterface : 0,
        0);

    {
        SpinLockGuard lock(&swapDataLock);
        behaviorGraph->update(&context, afDeltaTime);
    }

    if (queuedRelink)
    {
        BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton->PerformQueuedGlobalTransitionRelink(*this);
        queuedRelink = false;
    }
}
}   // namespace ns_BShkbAnimationGraph_UpdateHavokState

// @f4 0x14161cb60  bsanimation/BShkbAnimationGraph.cpp:1168
namespace ns_BShkbAnimationGraph_GenerateHavokBones {
struct BShkbAnimationGraph;
struct bhkWorld;
struct hkbGeneratorOutput;
struct Object4;
struct hkbCharacterSetup;
struct Object6;
struct Object7;

struct Entry
{
    uint8_t pad0[0x2];
    uint16_t m2;
    uint8_t pad4[0x4];
    int m8;
    uint8_t mc;
};

struct Object4
{
    uint8_t pad0[0x4];
    int m4;
    uint8_t pad8[0x8];
    Entry m10[1];
    uint8_t pad20[0x18];
    int m38;
};

struct hkbGeneratorOutput
{
    Object4* m0;
    Entry& getTrack(int i) { return m0->m10[i]; }
};

class hkbnpPhysicsInterface;
struct bhkWorld
{
    uint8_t pad0[0x30];
    hkbnpPhysicsInterface* m30;
};

class hkaSkeleton;
struct hkbCharacterSetup
{
    uint8_t pad0[0x20];
    hkaSkeleton* m20;
};

struct Object6
{
    Object7* m0;
};

struct Object7
{
    uint8_t pad0[0x34];
    short m34;
};

class hkbBehaviorGraph;
struct BShkbAnimationGraph
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual unsigned char vf19();
    void BShkbAnimationGraph_GenerateHavokBones();
    uint8_t pad8[0x1c0];
    unsigned char m1c8;
    uint8_t pad1c9[0x2f];
    Object6* m1f8;
    uint8_t pad200[0x40];
    hkbCharacterSetup* m240;
    uint8_t pad248[0x58];
    unsigned char m2a0;
    uint8_t pad2a1[0xbf];
    unsigned char m360;
    uint8_t pad361[0x17];
    hkbBehaviorGraph* m378;
    uint8_t pad380[0x10];
    hkbGeneratorOutput* m390;
    uint8_t pad398[0x20];
    bhkWorld* m3b8;
    unsigned short m3c0;
};

void* BShkbAnimationGraph_SyncNonTransControllers(BShkbAnimationGraph*, void*);
void* BShkbAnimationGraph_InterpPose(BShkbAnimationGraph*, int, int);
void* SetNumData(void*, int, void*);
void* BShkbUtils_SyncSceneGraphs(void*, void*, int, void*);
void* hkbContext_ctor_hkbCharacter(void*, void*, void*, int) throw();
void* hkbContext_dtor(void*) throw();
void* hkbBehaviorGraph_generate_bool(void*, void*, void*, int, float, unsigned char) throw();

struct hkbContext
{
    uint8_t data[96];
    hkbContext(void* a, void* b, int c) throw() { hkbContext_ctor_hkbCharacter(this, a, b, c); }
    ~hkbContext() throw() { hkbContext_dtor(this); }
};

void BShkbAnimationGraph::BShkbAnimationGraph_GenerateHavokBones()
{
    hkbContext context(&m1c8, m3b8 != 0 ? m3b8->m30 : 0, 0);
    if (m390 != 0)
    {
        hkbGeneratorOutput* value4 = m390;
        for (int i = 0; i < value4->m0->m4; i++)
        {
            value4->getTrack(i).m8 = 0;
            value4->getTrack(i).mc &= 0xfc;
            if ((value4->getTrack(i).mc & 0xc) != 0)
            {
                value4->getTrack(i).m2 = 0;
            }
        }
        SetNumData(m390, m3c0, m240->m20);
        hkbBehaviorGraph_generate_bool(m378, &context, m390, 0, 0.0f, 0);
    }
    m390->m0->m38 = 0x3f800000;
    BShkbAnimationGraph_SyncNonTransControllers(this, m390);
    BShkbAnimationGraph_InterpPose(this, m3c0, 0);
    unsigned char result6 = vf19();
    if (result6 == 0 && m3c0 != 0)
    {
        BShkbUtils_SyncSceneGraphs((uint8_t*)m1f8->m0 + m1f8->m0->m34, &m2a0, m3c0, &m360);
    }
}
}   // namespace ns_BShkbAnimationGraph_GenerateHavokBones

// @f4 0x14161d140  bsanimation/BShkbAnimationGraph.cpp:3371
namespace ns_BShkbAnimationGraph_GenerateNonTransControllers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);



// src: PC_PDB_2019 hkaSkeleton (m_floatSlots at 0x58)
class hkaBone;
class hkQsTransformf;
class hkaSkeleton : public hkReferencedObject {
public:
    const char* m_name;
    void* m_parentIndicesData;
    int m_parentIndicesSize;
    int m_parentIndicesCapacity;
    hkaBone* m_bonesData;
    int m_bonesSize;
    int m_bonesCapacity;
    hkQsTransformf* m_referencePoseData;
    int m_referencePoseSize;
    int m_referencePoseCapacity;
    void* m_referenceFloatsData;
    int m_referenceFloatsSize;
    int m_referenceFloatsCapacity;
    hkStringPtr* m_floatSlotsData;
    int m_floatSlotsSize;
    int m_floatSlotsCapacity;
};

// A reference to a Havok object.  src: PC_PDB_2019 0x14161d140 (hkRefPtr)
template <class T>
class Unknown_RefPtr {
public:
    Unknown_RefPtr(const Unknown_RefPtr& other)
    {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        m_pntr = other.m_pntr;
    }
    ~Unknown_RefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
    }

    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }

    T* m_pntr;
};

// src: PC_PDB_2019 hkbCharacterSetup
class hkbCharacterSetup : public hkReferencedObject {
public:
    void* m_retargetingSkeletonMappersData;
    int m_retargetingSkeletonMappersSize;
    int m_retargetingSkeletonMappersCapacity;
    Unknown_RefPtr<const hkaSkeleton> m_animationSkeleton;
};


// src: f4decomp_symbols.json (BShkNonTransformController)
class BShkNonTransformController {
public:
    // src: f4decomp_symbols.json (BShkNonTransformController::Create)
    static BShkNonTransformController* Create(const hkStringPtr& arName, uint32_t auiIndex, NiAVObject* apRoot);
};

// A BSTArray of controllers on the heap allocator.
struct Unknown_ControllerArray {
    void SetAllocSize(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, count, sizeof(BShkNonTransformController*));
    }

    void Add(BShkNonTransformController* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BShkNonTransformController*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BShkNonTransformController**>(allocator.data) + index) BShkNonTransformController*(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 hkbCharacter
class hkbGeneratorOutput;
class hkbSpatialQueryInterface;
class hkbWorld;
class hkbEventQueue;
class hkbProjectAssetManager;
class hkbCharacter : public hkReferencedObject {
public:
    void* m_nearbyCharactersData;
    int m_nearbyCharactersSize;
    int m_nearbyCharactersCapacity;
    uint64_t m_userData;
    int16_t m_currentLod;
    int16_t m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkReferencedObject* m_ragdollDriver;
    hkReferencedObject* m_ragdollInterface;
    hkReferencedObject* m_characterControllerDriver;
    hkReferencedObject* m_footIkDriver;
    hkReferencedObject* m_handIkDriver;
    hkReferencedObject* m_dockingDriver;
    hkReferencedObject* m_aiControlDriver;
    Unknown_RefPtr<hkbCharacterSetup> m_setup;
    hkReferencedObject* m_behaviorGraph;
    hkReferencedObject* m_projectData;
    hkReferencedObject* m_animationBindingSet;
    hkbSpatialQueryInterface* m_spatialQueryInterface;
    hkbWorld* m_world;
    void* m_boneAttachmentsData;
    int m_boneAttachmentsSize;
    int m_boneAttachmentsCapacity;
    hkbEventQueue* m_eventQueue;
    void* m_characterLuaState;
    hkbProjectAssetManager* m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
};


// A BSTArray on the heap allocator, its items not used here.
struct Unknown_Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 BShkbAnimationGraph (base BSTEventSource<...>)
struct Unknown_EventSource {
    Unknown_Array sinks;
    Unknown_Array pendingRegisters;
    Unknown_Array pendingUnregisters;
    BSSpinLock lock;
    bool notifying;
};

// A BSTSmallArray with room for one local item of type T.  src: PC_PDB_2019 BShkbAnimationGraph
template <class T>
struct Unknown_SmallArray {
    uint32_t capacity : 31;
    uint32_t local : 1;
    T localItem;
    uint32_t size;
};

// One pushed animation state or speed contour: three 8-byte words.
struct Unknown_QueueItem {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// src: PC_PDB_2019 BShkbAnimationGraph
class BShkbAnimationGraph : public BSIRagdollDriver, public BSIntrusiveRefCounted {
public:
    // src: f4decomp_symbols.json (BShkbAnimationGraph::KillNonTransControllers)
    void KillNonTransControllers();
    void GenerateNonTransControllers();

    Unknown_EventSource activeGraphIfInactiveEventSource;
    Unknown_EventSource animationGraphEventSource;
    Unknown_EventSource movementDataChangedEventSource;
    Unknown_EventSource subGraphActivationUpdateSource;
    Unknown_EventSource transformDeltaEventSource;
    hkbCharacter CharacterInstance;
    Unknown_Array BoneMappingA;
    Unknown_ControllerArray NonTransControllerA;
    Unknown_Array BoneLODA;
    Unknown_SmallArray<hkReferencedObject*> LoadedEventPayloadA;
    Unknown_SmallArray<Unknown_QueueItem> iStateQueueA;
    Unknown_SmallArray<Unknown_QueueItem> SpeedContourQueueA;
    float fInterpolationTimeOffsetA[2];
    BSSpinLock SwapDataLock;
    const char* ProjectName;
    void* ProjectHandle;
    void* pProjectDBData;
    hkReferencedObject* sphkbBehaviorGraph;
    uint64_t uiHolderID;
    NiAVObject* spSkeletonRoot;
};
// Makes a controller for every float slot of the character's skeleton.
// src: PC_PDB_2019 0x14161d140
void BShkbAnimationGraph::GenerateNonTransControllers()
{
    KillNonTransControllers();
    Unknown_RefPtr<const hkaSkeleton> spSkeleton(CharacterInstance.m_setup->m_animationSkeleton);
    if (spSkeleton) {
        uint32_t count = spSkeleton->m_floatSlotsSize;
        NonTransControllerA.SetAllocSize(count);
        for (uint32_t i = 0; i < count; ++i) {
            BShkNonTransformController* pController = BShkNonTransformController::Create(spSkeleton->m_floatSlotsData[static_cast<int>(i)], i, spSkeletonRoot);
            if (pController) {
                NonTransControllerA.Add(pController);
            }
        }
    }
}
}   // namespace ns_BShkbAnimationGraph_GenerateNonTransControllers

// @f4 0x14161d710  bsanimation/BShkbAnimationGraph.cpp:3313
namespace ns_BShkbAnimationGraph_SetupGeneratorOutputs {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct hkMemoryRouter
{
    uint64_t unk00;
    uint64_t m_stack_m_impl;
    uint64_t unk10;
    uint64_t m_stack_m_cur;
    uint64_t m_stack_m_end;
    uint64_t m_stack_m_firstNonLifoEnd;
    uint64_t m_stack_m_cachedEmptySlab;
    uint64_t m_stack_m_slabAllocator;
    uint64_t m_stack_m_largeAllocator;
    uint64_t m_stack_m_internalAllocator;
    uint64_t m_temp;
    hkMemoryAllocator* heap;
};

inline hkMemoryAllocator* getHeap()
{
    return static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap;
}

void hkMemoryRouter_easyFree(hkMemoryAllocator* allocator, void* p);


struct OutputSetup
{
    OutputSetup() : unk00(1), unk04(0), unk08(0), unk10(0), unk14(0x15), unk28(0) {}

    int unk00;
    int unk04;
    void* unk08;
    int unk10;
    int unk14;
    hkArray<int> unk18;
    int unk28;
};

struct hkbGeneratorOutput
{
    ~hkbGeneratorOutput()
    {
        if (m_deleteTracks)
        {
            void* block = data;
            hkMemoryRouter_easyFree(getHeap(), block);
        }
    }

    void operator delete(void* p)
    {
        getHeap()->blockFree(p, sizeof(hkbGeneratorOutput));
    }

    void* data;
    bool m_deleteTracks;
};

hkbGeneratorOutput* hkbGeneratorOutput_ctor_OutputSetup(void* memory, OutputSetup* cinfo);

struct hkaSkeleton
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t m_parentIndices_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t m_referencePose_m_data;
    uint64_t unk40;
    uint64_t m_referenceFloats_m_data;
    uint64_t unk50;
    uint64_t m_floatSlots_m_data;
    int unk60;
};

struct hkbCharacterSetup
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    hkaSkeleton* unk20;
};

struct hkbCharacter
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_generatorOutput;
    uint64_t m_name;
    uint64_t m_ragdollDriver;
    uint64_t m_ragdollInterface;
    uint64_t m_characterControllerDriver;
    uint64_t m_footIkDriver;
    uint64_t unk60;
    uint64_t m_dockingDriver;
    uint64_t m_aiControlDriver;
    hkbCharacterSetup* unk78;
};

void hkbCharacter_getOutputSetupInternal(hkbCharacter* entity, OutputSetup* cinfo);
void hkbCharacter_allocateOutput(hkbCharacter* entity);
void SetNumData(hkbGeneratorOutput* block, int flags, hkaSkeleton* shape);

struct BShkbAnimationGraph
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
    uint64_t unk80;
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
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    hkbCharacter unk1c8;
    uint64_t CharacterInstance_m_behaviorGraph;
    uint64_t CharacterInstance_m_projectData;
    uint64_t CharacterInstance_m_animationBindingSet;
    uint64_t CharacterInstance_m_spatialQueryInterface;
    uint64_t CharacterInstance_m_world;
    uint64_t CharacterInstance_m_boneAttachments_m_data;
    uint64_t unk278;
    uint64_t CharacterInstance_m_eventQueue;
    uint64_t CharacterInstance_m_characterLuaState;
    uint64_t CharacterInstance_m_assetManager;
    uint64_t unk298;
    uint64_t BoneMappingA_pBuffer;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t NonTransControllerA_pBuffer;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t BoneLODA_pBuffer;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t LoadedEventPayloadA_ExtendedBuffer_Core_Buffer;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t iStateQueueA_ExtendedBuffer_Core_Buffer;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t SpeedContourQueueA_ExtendedBuffer_Core_Buffer;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t fInterpolationTimeOffsetA;
    uint64_t SwapDataLock;
    uint64_t ProjectName;
    uint64_t ProjectHandle;
    uint64_t pProjectDBData;
    uint64_t sphkbBehaviorGraph;
    uint64_t uiHolderID;
    uint64_t spSkeletonRoot;
    hkbGeneratorOutput* unk390;
    hkbGeneratorOutput* unk398;

    void BShkbAnimationGraph_SetupGeneratorOutputs();
};

void BShkbAnimationGraph::BShkbAnimationGraph_SetupGeneratorOutputs()
{
    delete unk390;
    delete unk398;

    OutputSetup setup;
    hkbCharacter_getOutputSetupInternal(&unk1c8, &setup);
    setup.unk10 = unk1c8.unk78->unk20->unk60;

    void* memory = getHeap()->blockAlloc(sizeof(hkbGeneratorOutput));
    unk390 = memory ? hkbGeneratorOutput_ctor_OutputSetup(memory, &setup) : 0;
    memory = getHeap()->blockAlloc(sizeof(hkbGeneratorOutput));
    unk398 = memory ? hkbGeneratorOutput_ctor_OutputSetup(memory, &setup) : 0;

    if (unk390)
    {
        SetNumData(unk390, 0, unk1c8.unk78->unk20);
    }
    if (unk398)
    {
        SetNumData(unk398, 0, unk1c8.unk78->unk20);
    }
    hkbCharacter_allocateOutput(&unk1c8);
}
}   // namespace ns_BShkbAnimationGraph_SetupGeneratorOutputs

// @f4 0x14161eb80  bsanimation/BShkbAnimationGraph.cpp:1553
namespace ns_BShkbAnimationGraph_RemoveStateMachineFromContourQueue {
// src: PC_PDB_2019 0x14161eb80


struct SubgraphIdentifier {

    bool operator==(const SubgraphIdentifier& a) const { return uiID == a.uiID; }
    union {
        unsigned __int64 uiID;
        unsigned int uiLow;
    };
};

class hkbCharacter {
public:
    char pad[0x80];
    class hkbBehaviorGraph* m_behaviorGraph;
};

class hkbBehaviorGraph {
public:
    char pad[0x30];
    unsigned __int64 m_uniqueIdForBS;
};

class hkbStateMachine {
public:
    char pad[0x38];
    hkStringPtr m_name;
};

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    hkbBehaviorGraph* getRootBehavior() const { return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph; }
};

template <unsigned int N>
class BSStaticStringT {
public:
    BSStaticStringT() : pString(0), uiLength(0), uiMaxLength(0) {}
    const char* c_str() const { return pString ? pString : ""; }
    unsigned int length() const
    {
        if (uiLength == 0xFFFF)
            return (unsigned int)strlen(pString);
        return uiLength;
    }
    char cBuffer[N];
    const char* pString;
    unsigned short uiLength;
    unsigned short uiMaxLength;
};

class BShkbAnimationGraph;

class BSBehaviorGraphSwapSingleton {
public:
    bool GetSubGraphID(BShkbAnimationGraph& arGraph, unsigned __int64 auiID, SubgraphIdentifier& arIdentifier);
};
extern BSBehaviorGraphSwapSingleton* BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;
extern SubgraphIdentifier EmptyIdentifierSC_BShkbAnimationGraph;

namespace BShkbUtils {
    void CreateBehaviorPrependedName(const hkbBehaviorGraph* apGraph, const hkStringPtr& arName, BSStaticStringT<260>& arResult);
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned int uiCapacity;
    union {
        void* pHeap;
        char cLocal[N];
    };
    void* GetData() const { return (uiCapacity & 0x80000000) ? (void*)&cLocal : pHeap; }
};

template <class T>
class BSTIterator {
public:
    BSTIterator(T* p) : pCur(p) {}
    ~BSTIterator() {}
    bool operator!=(const BSTIterator& a) const { return pCur != a.pCur; }
    bool operator==(const BSTIterator& a) const { return pCur == a.pCur; }
    T* operator->() const { return pCur; }
    BSTIterator& operator++() { ++pCur; return *this; }
    T* pCur;
};

template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    typedef BSTIterator<T> iterator;
    __forceinline iterator ibegin() const { return iterator(!size ? 0 : data()); }
    __forceinline iterator iend() const { return iterator(!size ? 0 : data() + size); }
    __forceinline iterator iat(unsigned int i) const { return iterator(!size ? 0 : data() + i); }
    T* data() const { return (T*)this->GetData(); }
    T* iter(unsigned int i) const { return size ? data() + i : 0; }
    T* begin() const { return iter(0); }
    T* end() const { return size ? data() + size : 0; }
    void Remove(unsigned int auiIndex, unsigned int auiCount);
};

class ProjectDBData {
public:
    char pad[0x138];
    SubgraphIdentifier Identifier;
};

class BShkbAnimationGraph {
public:
    struct PushedSpeedContourInfo {
        SubgraphIdentifier Identifier;
        BSFixedString BehaviorPrependedStateMachineName;
        bool bInUse;
    };

private:
    bool RemoveStateMachineFromContourQueue(const hkbContext& arContextC, const hkbStateMachine& arStateMachineC, PushedSpeedContourInfo& arContourInfo);
public:
    char pad[0x328];
    BSTArray<PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> > SpeedContourQueueA;
    char pad2[0x370 - 0x350];
    ProjectDBData* pExt;
};

bool BShkbAnimationGraph::RemoveStateMachineFromContourQueue(const hkbContext& arContextC, const hkbStateMachine& arStateMachineC, PushedSpeedContourInfo& arContourInfo)
{
    bool bResult = false;
    SubgraphIdentifier identifier;
    BSStaticStringT<260> behaviorPrependedName;
    BShkbUtils::CreateBehaviorPrependedName(arContextC.m_behavior, arStateMachineC.m_name, behaviorPrependedName);
    if (behaviorPrependedName.length()) {
        identifier = pExt ? pExt->Identifier : EmptyIdentifierSC_BShkbAnimationGraph;
        hkbBehaviorGraph* pBehavior = arContextC.m_behavior;
        if (pBehavior != (arContextC.m_rootBehavior ? arContextC.m_rootBehavior : arContextC.m_character->m_behaviorGraph) && pBehavior)
            BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton->GetSubGraphID(*this, pBehavior->m_uniqueIdForBS, identifier);
        if (identifier.uiID) {
            arContourInfo.Identifier = identifier;
            arContourInfo.BehaviorPrependedStateMachineName = behaviorPrependedName.c_str();
    BSTArray<PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> >::iterator it = SpeedContourQueueA.ibegin();
    while (it != SpeedContourQueueA.iend() && true) {
        if (arContourInfo.Identifier == it->Identifier && arContourInfo.BehaviorPrependedStateMachineName.pData == it->BehaviorPrependedStateMachineName.pData) {
            unsigned int uiIndex = (unsigned int)(it.pCur - SpeedContourQueueA.data());
            SpeedContourQueueA.Remove(uiIndex, 1);
            it = SpeedContourQueueA.iat(uiIndex);
        } else {
            ++it;
        }
    }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BShkbAnimationGraph_RemoveStateMachineFromContourQueue

// @f4 0x141620dc0  bsanimation/BShkbAnimationGraph.cpp:874
namespace ns_BShkbAnimationGraph_ActivateImpl {
namespace BShkbHkxDB {
    class ProjectDBData;
}

// A Havok behavior character (0xD8 bytes); its members are not modelled here.
class hkbCharacter
{
    std::aligned_storage<0xD8, 8>::type unk000;
};
class hkbPhysicsInterface;
class hkbAttachmentManager;
class BShkbAnimationGraphSwapData;

// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of its scope under a memory context and restores the previous one at scope exit (the
// game wraps these context switches in a scope object; the name is reasoned).
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// The per-update context a behavior graph runs in.
class hkbEventQueue;
class hkbSharedEventQueue;
class hkbGeneratorOutputListener;
class hkbSyncVariableSetup;
class hkbContext
{
public:
    hkbContext(hkbCharacter* character, hkbPhysicsInterface* physicsInterface, hkbAttachmentManager* attachmentManager);
    ~hkbContext();

    hkbCharacter* m_character;
    void* m_rootBehavior;
    void* m_behavior;
    void* m_nodeToIndexMap;
    hkbEventQueue* m_eventQueue;
    hkbSharedEventQueue* m_sharedEventQueue;
    hkbGeneratorOutputListener* m_generatorOutputListener;
    hkbSyncVariableSetup* m_syncVariableSetup;
    void* unk40;
    void* m_nodeIdToInternalState;
    hkbPhysicsInterface* m_physicsInterface_m_pntr;
    // The constructor at 0x141720530 stores its third argument here.
    hkbAttachmentManager* m_attachmentManager;
};
static_assert(sizeof(hkbContext) == 0x60, "Havok activation context");

class hkbBehaviorGraph
{
public:
    virtual ~hkbBehaviorGraph();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate(const hkbContext& context);   // 0x38

    std::aligned_storage<0x1a2, 1>::type unk008;
    hkBool m_isActive;                                  // 0x1aa
};

// The game's physics world; the Havok behavior physics interface it hands to behavior contexts is at 0x30 (name reasoned).
class bhkWorld
{
public:
    std::aligned_storage<0x30, 8>::type unk000;
    hkbPhysicsInterface* pBehaviorPhysicsInterface;     // 0x30
};

class BShkbAnimationGraph;

class BSBehaviorGraphSwapSingleton
{
public:
    bool PerformQueuedGlobalTransitionRelink(BShkbAnimationGraph& arGraph);
};

extern BSBehaviorGraphSwapSingleton* BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;


struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
struct BSTransformDeltaEvent;
struct BSFlattenedBoneRef;
struct BSBoneLODSetting;

class BShkbAnimationGraph :
    public BSIRagdollDriver,
    public BSIntrusiveRefCounted,
    public BSTEventSource<BSActiveGraphIfInactiveEvent>,
    public BSTEventSource<BSAnimationGraphEvent>,
    public BSTEventSource<BSMovementDataChangedEvent>,
    public BSTEventSource<BSSubGraphActivationUpdate>,
    public BSTEventSource<BSTransformDeltaEvent> {
    hkbCharacter CharacterInstance;
    BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> BoneMappingA;
    BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator> NonTransControllerA;
    BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator> BoneLODA;
    std::aligned_storage<24, 8>::type LoadedEventPayloadA;
    std::aligned_storage<40, 8>::type iStateQueueA;
    std::aligned_storage<40, 8>::type SpeedContourQueueA;
    float fInterpolationTimeOffsetA[2];
    BSSpinLock SwapDataLock;
    BSFixedString ProjectName;
    void* ProjectHandle;
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;      // 0x378
    unsigned __int64 uiHolderID;                        // 0x380
    NiAVObject* spSkeletonRoot;                         // 0x388 (NiPointer)
    hkbGeneratorOutput* pOutput;                        // 0x390
    hkbGeneratorOutput* pLastOutput;                    // 0x398
    BShkbAnimationGraphSwapData* pSwapData;             // 0x3A0
    float fTimestep;                                    // 0x3A8
    float fCurrentOutputWeight;                         // 0x3AC
    float fPreviousOutputWeight;                        // 0x3B0
    bhkWorld* pPhysicsWorld;                            // 0x3B8
    unsigned short usNumBones;                          // 0x3C0
    bool bDirtyNonTransTargets;                         // 0x3C2
    bool bIsInLoad;                                     // 0x3C3
    bool bIsInActivate;                                 // 0x3C4
    bool bUpdate;                                       // 0x3C5
    bool bGenerate;                                     // 0x3C6
    bool bUseBoneLOD;                                   // 0x3C7
    bool bControlsGamebryoAnimation;                    // 0x3C8
    bool bFootIKEnabled;                                // 0x3C9
    bool bQueuedRelinkGlobalTransitions;                // 0x3CA

public:
    bool ActivateImpl();
};

// src: PC_PDB_2019 0x141620dc0
bool BShkbAnimationGraph::ActivateImpl()
{
    MemoryContextScope memoryContext(0x73);
    if (sphkbBehaviorGraph.val() && !sphkbBehaviorGraph.val()->m_isActive)
    {
        bIsInActivate = true;
        hkbContext context(&CharacterInstance, pPhysicsWorld ? pPhysicsWorld->pBehaviorPhysicsInterface : 0, 0);
        sphkbBehaviorGraph.val()->activate(context);
        bIsInActivate = false;
        if (pSwapData)
        {
            BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton->PerformQueuedGlobalTransitionRelink(*this);
            bQueuedRelinkGlobalTransitions = false;
        }
        return true;
    }
    return false;
}
}   // namespace ns_BShkbAnimationGraph_ActivateImpl

// @f4 0x1416216e0  bsanimation/BShkbAnimationGraph.cpp:1653
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_BShkbAnimationGraph_ReceiveRequestImpl {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

template <class A, class B> struct BSTTuple;
template <class T> class BSScrapArray;

extern void BSCRC32_GenerateCRC_uint64(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned next) : previous(etMemContextS) { etMemContextS = next; }
    ~MemoryContext() { etMemContextS = previous; }
};

struct ScatterTable {
    struct Entry {
        BSFixedString key;
        int value;
        Entry *next;
    };
    unsigned pad00, size, freeCount, capacity, freeIndex, pad14;
    Entry *sentinel;
    void *allocatorPad;
    Entry *entries;
    __forceinline bool find(const BSFixedString &key, int &out) const {
        unsigned hash;
        BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        Entry *found = 0;
        if (entries) {
            Entry *e = entries + (hash & (capacity - 1));
            if (e && e->next) {
                do {
                    if (e->key.pData == key.pData) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        bool exists = found != 0;
        if (exists)
            out = found->value;
        return exists;
    }
};

namespace BShkbHkxDB {
struct ProjectDBData {
    char pad00[0xa8];
    ScatterTable EventIDMap;
    char padd8[0x150 - 0xd8];
    void *pCharacterData;
};
}

class hkbCharacter;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbNode;
class hkbEventPayload;
class hkbContext {
public:
    void *contextState[8];
    hkBool m_eventTriggeredTransition;
    void *nodeIdToInternalState;
    hkbPhysicsInterface* physics;
    hkbAttachmentManager* attachments;
    hkbContext(hkbCharacter *, hkbPhysicsInterface *, hkbAttachmentManager *) throw();
    ~hkbContext() throw();
};
static_assert(sizeof(hkbContext) == 0x60, "Havok request context");

class hkbEventBase {
public:
    int m_id;
    hkbEventPayload *m_payload;
    hkbEventBase(int id) : m_id(id), m_payload(0) {}
    hkbEventBase(const hkbEventBase &e) : m_id(e.m_id), m_payload(e.m_payload) {}
};
class hkbEvent : public hkbEventBase {
public:
    hkbNode *m_sender;
    hkbEvent(int id) : hkbEventBase(id), m_sender(0) {}
    hkbEvent(const hkbEvent &e) : hkbEventBase(e), m_sender(e.m_sender) {}
};

class hkbBehaviorGraph {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void update();
    virtual void handleEvent(const hkbContext &context, const hkbEvent e);
    char pad08[0x1aa - 8];
    bool m_isActive;
};

class bhkWorld {
public:
    char listenerData[0x30];
    hkbPhysicsInterface *spBehaviorInterface;
};

class BShkbAnimationGraph {
public:
    char pad000[0x1c8];
    char CharacterInstance[0x358 - 0x1c8];
    BSSpinLock SwapDataLock;
    char pad360[0x370 - 0x360];
    BShkbHkxDB::ProjectDBData *pProjectDBData;
    hkbBehaviorGraph *sphkbBehaviorGraph;
    char pad380[0x3b8 - 0x380];
    bhkWorld *pPhysicsWorld;
    char pad3c0[0x3ca - 0x3c0];
    bool bQueuedRelinkGlobalTransitions;

private:
    void UseContextEventQueue(const hkbContext &arContext, BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > *apEventQueue) throw();
    bool ReceiveRequestImpl(const BSFixedString &arRequest, BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > *apEventQueue);
};

// src: PC_PDB_2019 0x1416216e0
bool BShkbAnimationGraph::ReceiveRequestImpl(const BSFixedString &arRequest, BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > *apEventQueue) {
    bool bHandled = false;
    MemoryContext memoryContext(0x73);
    if (sphkbBehaviorGraph && sphkbBehaviorGraph->m_isActive && !bQueuedRelinkGlobalTransitions) {
        if (pProjectDBData->pCharacterData) {
            int iEventID;
            if (pProjectDBData->EventIDMap.find(arRequest, iEventID)) {
                hkbContext context(reinterpret_cast<hkbCharacter *>(CharacterInstance),
                                   pPhysicsWorld ? pPhysicsWorld->spBehaviorInterface : 0, 0);
                {
                    BSAutoLock<BSSpinLock> lock(SwapDataLock);
                    sphkbBehaviorGraph->handleEvent(context, hkbEvent(iEventID));
                }
                bHandled = context.m_eventTriggeredTransition;
                if (bHandled && apEventQueue)
                    UseContextEventQueue(context, apEventQueue);
            }
        }
    }
    return bHandled;
}
}   // namespace ns_BShkbAnimationGraph_ReceiveRequestImpl
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141622430  bsanimation/BShkbAnimationGraph.cpp:2304
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
namespace ns_BShkbAnimationGraph_SaveImpl {
#define HKVOLATILE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern BSFixedString NoMoreVariablesNameSC;

namespace BSResource
{
    struct ID
    {
        unsigned int iFile;
        unsigned int iExt;
        unsigned int iDir;
    };
}

namespace BSContainer
{
    enum ForEachResult : int
    {
        Stop = 0,
        Continue = 1
    };
}

// src: PDB 1.10.155
template <class T1, class T2>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const BSTTuple& arOther) : first(arOther.first), second(arOther.second) {}

    T1 first;
    T2 second;
};


// src: PDB 1.10.155
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAlloc() {}
    ~BSTObjectArenaScrapAlloc() {}
    void* Allocate(unsigned int auiSize) const;
};

// src: PDB 1.10.155
template <class T, class TAlloc, unsigned int uiChunkCount>
class BSTObjectArena : public TAlloc
{
public:
    struct Page
    {
        char cBuffer[uiChunkCount * sizeof(T)];
        Page* pNext;
    };

    struct Iterator
    {
        Iterator(T* apCurrPos, Page* apCurrPage)
            : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}
        Iterator(const Iterator& arOther)
            : pCurrPos(arOther.pCurrPos), pCurrPage(arOther.pCurrPage) {}

        bool operator==(const Iterator& arRhs) const
        {
            return pCurrPos == arRhs.pCurrPos;
        }
        bool operator!=(const Iterator& arRhs) const
        {
            return !(*this == arRhs);
        }
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= PageEndT(pCurrPage))
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                {
                    pCurrPos = reinterpret_cast<T*>(pCurrPage->cBuffer);
                }
            }
            return *this;
        }
        T& operator*() const
        {
            return *pCurrPos;
        }
        T* operator->() const
        {
            return pCurrPos;
        }

        T* pCurrPos;
        Page* pCurrPage;
    };

    BSTObjectArena()
        : pHead(0)
        , ppTail(&pHead)
        , pCurr(0)
        , pAvail(0)
        , pCurrAddPos(0)
        , pCurrHeadPos(0)
        , Size(0)
    {
    }

    ~BSTObjectArena();

    unsigned int QSize() const { return Size; }

    void* Reserve()
    {
        if (!pCurr || pCurrAddPos == PageEnd(pCurr))
        {
            Page* pNewPage = pAvail;
            if (pNewPage)
            {
                pAvail = pNewPage->pNext;
            }
            else
            {
                pNewPage = static_cast<Page*>(this->Allocate(sizeof(Page)));
            }
            if (pNewPage)
            {
                pNewPage->pNext = 0;
                *ppTail = pNewPage;
                ppTail = &pNewPage->pNext;
                pCurr = pNewPage;
                pCurrAddPos = pNewPage->cBuffer;
            }
            else
            {
                pCurrAddPos = 0;
                pCurr = 0;
            }
            if (!pCurrHeadPos)
            {
                pCurrHeadPos = pCurrAddPos;
            }
        }
        ++Size;
        char* pRet = pCurrAddPos;
        pCurrAddPos += sizeof(T);
        return pRet;
    }

    unsigned int Add(const T& arItem)
    {
        void* pMem = Reserve();
        if (pMem)
        {
            ::new (pMem) T(arItem);
        }
        return Size;
    }

    Iterator Begin()
    {
        return (pCurrHeadPos == pCurrAddPos)
            ? End()
            : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator End()
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= PageEnd(pCurr))
        {
            if (pCurr->pNext)
            {
                pPos = pCurr->pNext->cBuffer;
            }
        }
        return Iterator(reinterpret_cast<T*>(pPos), 0);
    }

    Iterator begin() { return Begin(); }
    Iterator end() { return End(); }

    static const char* PageEnd(const Page* apPage)
    {
        return apPage->cBuffer + sizeof(apPage->cBuffer);
    }
    static const T* PageEndT(const Page* apPage)
    {
        return reinterpret_cast<const T*>(PageEnd(apPage));
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};


template <class T, class TAlloc = BSTArrayHeapAllocator>
class BSTArray : public TAlloc, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(!this->size ? 0 : static_cast<const T*>(this->data));
    }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(!this->size ? 0 : static_cast<const T*>(this->data) + this->size);
    }
    const T& operator[](unsigned int auiIndex) const
    {
        return static_cast<const T*>(this->data)[auiIndex];
    }
    unsigned int QSize() const { return this->size; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace BShkbUtils
{
    // src: PDB 1.10.155
    struct SavedHavokQsTransformData
    {
        void GetTransform(hkQsTransformf& arOut) const
        {
            memcpy_s(&arOut, sizeof(arOut), TransformData, sizeof(TransformData));
        }

        char TransformData[48];
    };

    // src: PDB 1.10.155
    struct SavedHavokVectorData
    {
        void GetVector(hkVector4f& arOut) const
        {
            memcpy_s(&arOut, sizeof(arOut), VectorData, sizeof(VectorData));
        }

        char VectorData[16];
    };

    // src: PDB 1.10.155
    struct SavedStateMachineData
    {
        BSFixedString ActiveStateName;
        SubgraphIdentifier ActiveSubgraphIdentifier;
        int iActiveStateID;
        unsigned short usActiveTransitionInfoArrayIndex;
        unsigned short usNumActiveTransitions;
        unsigned short usIntervalTransitionInfoArrayIndex;
        unsigned short usNumIntervalTransitions;
    };

    // src: PDB 1.10.155
    struct ClipGeneratorSaveData
    {
        BSFixedString sAnimationFileName;
        float fClipLocalTime;
    };

    // src: PDB 1.10.155
    struct SavedActiveTransitionInfo
    {
        SubgraphIdentifier StateMachineTransitionHeldIdentifier;
        BSFixedString FromStateName;
        SubgraphIdentifier FromStateIdentifier;
        BSFixedString ToStateName;
        SubgraphIdentifier ToStateIdentifier;
        BSFixedString StateMachineTransitionHeldName;
        BSFixedString EventName;
        int iToStateID;
        float TimeInTransition;
        short sStateMachineTransitionHeldID;
        unsigned short usTransitionIndex;
        short sFromStateIndex;
        bool bGlobalTransition;
        bool bApplySelfTransition;
    };

    // src: PDB 1.10.155
    struct SavedIntervalTransitionInfo
    {
        BSFixedString ToStateName;
        BSFixedString EventName;
        bool bWildcardTransition;
        bool bInsideInitiateInterval;
        bool bInsideTriggerInterval;
    };

    // src: PDB 1.10.155
    struct SavedLookAtModifierBoneData
    {
        unsigned char pad[0xfc];
    };

    // src: PDB 1.10.155
    struct SavedLookAtModifierData
    {
        bool bPrevLookAtTarget;
        bool bTargetOutsideLimitsPrev;
        bool bUseCustomRefPose;
        float fRefPoseGain;
        bool bSnapToTarget;
        BSScrapArray<SavedLookAtModifierBoneData> bonesA;
        BSScrapArray<SavedLookAtModifierBoneData> eyeBonesA;
    };

    // src: PDB 1.10.155
    struct SavedTweenerModifierData
    {
        SavedHavokQsTransformData CurrentTransform;
        SavedHavokQsTransformData StartTransform;
        float fDuration;
        float fTime;
    };

    // src: PDB 1.10.155
    struct SavedSyncClipGenData
    {
        SavedHavokQsTransformData StartWS;
        SavedHavokQsTransformData StartMS;
        SavedHavokQsTransformData EndWS;
        float fCurrentLerp;
        bool bLeadChar;
        bool bAtMark;
    };

    // src: PDB 1.10.155
    struct SavedPoseMatchingGenData
    {
        int iCurrentMatch;
        int iBestMatch;
        float fTimeSinceBetterMatch;
        float fError;
        short sMode;
        bool bResetCurrentMatchLocalTime;
    };

    // src: PDB 1.10.155
    struct SavedDirectAtModifierData
    {
        bool bFirstModify;
        float fHeadingOffset;
        float fPitchOffset;
        bool bUseSourceBonePoseCapture;
        float fSourceBonePoseGain;
        SavedHavokQsTransformData SourceBonePoseCapture;
        SavedHavokQsTransformData SourceBonePose;
        SavedHavokVectorData SourceBoneDirWS;
        bool SnapToTarget;
    };

    // src: PDB 1.10.155
    struct SavedLayerGeneratorData
    {
        unsigned int LayerStartIndex;
        unsigned int NumberOfLayers;
    };

    // src: PDB 1.10.155
    struct SavedLayerData
    {
        BSFixedString LayersGeneratorName;
        float OnFraction;
        unsigned char FadingState;
    };

    // src: PDB 1.10.155
    struct SavedManualSelectorGeneratorData
    {
        BSFixedString CurrentGeneratorName;
        short CurrentGeneratorIndex;
        unsigned short ActiveTransitionInfoArrayIndex;
        unsigned short NumActiveTransitions;
    };

    // src: PDB 1.10.155
    struct DataToSave
    {
        DataToSave();
        ~DataToSave();

        BSTObjectArena<BSTTuple<BSFixedString, SavedStateMachineData>, BSTObjectArenaScrapAlloc, 32> StateMachineData;
        BSTObjectArena<BSTTuple<BSFixedString, ClipGeneratorSaveData>, BSTObjectArenaScrapAlloc, 32> ClipData;
        BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32> GamebryoSequenceData;
        BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32> EventDrivenModifierData;
        BSTObjectArena<SavedActiveTransitionInfo, BSTObjectArenaScrapAlloc, 32> ActiveTransitionDataA;
        BSTObjectArena<SavedIntervalTransitionInfo, BSTObjectArenaScrapAlloc, 32> IntervalTransitionDataA;
        BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32> TimerModifierData;
        BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32> LimbIKModifierData;
        BSTObjectArena<BSTTuple<BSFixedString, SavedLookAtModifierData>, BSTObjectArenaScrapAlloc, 32> LookAtModifierData;
        BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32> PassByTargetTriggerModifierData;
        BSTObjectArena<BSTTuple<BSFixedString, SavedTweenerModifierData>, BSTObjectArenaScrapAlloc, 32> TweenerModifierData;
        BSTObjectArena<BSTTuple<BSFixedString, SavedSyncClipGenData>, BSTObjectArenaScrapAlloc, 32> SyncClipGeneratorData;
        BSTObjectArena<BSTTuple<BSFixedString, SavedPoseMatchingGenData>, BSTObjectArenaScrapAlloc, 32> PoseMatchGeneratorData;
        BSTObjectArena<BSTTuple<BSFixedString, SavedDirectAtModifierData>, BSTObjectArenaScrapAlloc, 32> DirectAtModifierData;
        BSTObjectArena<BSTTuple<BSFixedString, SavedLayerGeneratorData>, BSTObjectArenaScrapAlloc, 32> LayerGeneratorData;
        BSTObjectArena<SavedLayerData, BSTObjectArenaScrapAlloc, 32> LayerData;
        BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32> LimbCycleModifierData;
        BSTObjectArena<BSTTuple<BSFixedString, SavedManualSelectorGeneratorData>, BSTObjectArenaScrapAlloc, 32> ManualSelectorGeneratorData;
    };
}

// src: PDB 1.10.155
class IAnimationStreamWrite
{
public:
    virtual ~IAnimationStreamWrite();
    // Overloaded virtuals in reverse vtable slot order for MSVC ABI (slots 14..1)
    virtual bool WriteImpl(const char* const&) = 0;
    virtual bool WriteImpl(const unsigned __int64&) = 0;
    virtual bool WriteImpl(const unsigned int&) = 0;
    virtual bool WriteImpl(const int&) = 0;
    virtual bool WriteImpl(const unsigned short&) = 0;
    virtual bool WriteImpl(const short&) = 0;
    virtual bool WriteImpl(const unsigned char&) = 0;
    virtual bool WriteImpl(const bool&) = 0;
    virtual bool WriteImpl(const float&) = 0;
    virtual bool WriteImpl(const BSResource::ID&) = 0;
    virtual bool WriteImpl(const hkVector4f&) = 0;
    virtual bool WriteImpl(const hkQuaternionf&) = 0;
    virtual bool WriteImpl(const hkQsTransformf&) = 0;
    virtual bool WriteImpl(const SubgraphIdentifier&) = 0;

    template <class T>
    bool Write(const T& arData)
    {
        return WriteImpl(arData);
    }

    bool Write(const BSFixedString& arData)
    {
        const char* pStr = arData.QString();
        return WriteImpl(pStr);
    }

};

class hkbNode;
class hkbVariableValueSet;

// src: PDB 1.10.155
class hkbEventPayload : public hkReferencedObject
{
};

// src: PDB 1.10.155
class hkbStringEventPayload : public hkbEventPayload
{
public:
    hkStringPtr m_data;
};

// src: PDB 1.10.155
class hkbEventBase
{
public:
    int m_id;
    hkbEventPayload* m_payload;
};

// src: PDB 1.10.155
class hkbEvent : public hkbEventBase
{
public:
    hkbNode* m_sender;
};

// src: PDB 1.10.155
template <typename T>
class hkQueue
{
public:
    hkQueue()
        : m_data(0)
        , m_capacity(0)
        , m_head(0)
        , m_tail(0)
        , m_elementsInUse(0)
    {
    }

    ~hkQueue()
    {
        int cap = m_capacity;
        if (cap)
        {
            T* data = m_data;
            hkMemoryRouter::getInstance().heap().blockFree(data, cap * sizeof(T));
        }
    }

    hkBool isEmpty() const
    {
        return m_elementsInUse == 0;
    }

    void dequeue(T& element)
    {
        element = m_data[m_head++];
        if (m_head == m_capacity)
        {
            m_head = 0;
        }
        --m_elementsInUse;
    }

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: PDB 1.10.155
class hkbEventQueue
{
public:
    hkbEventQueue() {}
    ~hkbEventQueue() {}

    bool isEmpty() const { return m_queue.isEmpty(); }
    void enqueueAll(hkbEventQueue& other);

    const hkbEvent dequeue()
    {
        hkbEvent e;
        m_queue.dequeue(e);
        return e;
    }

    hkQueue<hkbEvent> m_queue;
};

// src: PDB 1.10.155
class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    unsigned char pad10[0x50];
    hkbVariableValueSet* m_variableInitialValues;
    unsigned char pad68[0x8];
};

// src: PDB 1.10.155
class hkbBehaviorGraph : public hkReferencedObject
{
public:
    unsigned char pad10[0xb8];
    hkRefPtr<hkbBehaviorGraphData> m_data;
    unsigned char padD0[0x40];
    hkbVariableValueSet* m_variableValueSet;
    unsigned char pad118[0x98];
};

// src: PDB 1.10.155
class hkbCharacter : public hkReferencedObject
{
public:
    unsigned char pad10[0xa8];
    hkbEventQueue* m_eventQueue;
    unsigned char padC0[0x18];
};

namespace BShkbUtils
{
    void CollectSaveInformation(hkbCharacter& arCharacter, bool abSaveClipInfo, DataToSave& arOutData);
}

// src: PDB 1.10.155
template <class TKey, class TValue>
struct BSTScatterTableEntrySimple
{
    TKey Key;
    TValue Value;
    BSTScatterTableEntrySimple* pNext;
};

template <class TKey, class TValue>
class BSTHashMapSimple
{
public:
    typedef BSTScatterTableEntrySimple<TKey, TValue> EntryType;

    struct const_iterator
    {
        const EntryType* pCurr;
        const EntryType* pEnd;

        const_iterator() : pCurr(0), pEnd(0) {}
        const_iterator(const EntryType* apCurr, const EntryType* apEnd)
            : pCurr(apCurr), pEnd(apEnd) {}

        bool operator!=(const const_iterator& arRhs) const { return pCurr != arRhs.pCurr; }
        const_iterator& operator++()
        {
            do
            {
                ++pCurr;
            } while (pCurr < pEnd && !pCurr->pNext);
            return *this;
        }
    };

    static const EntryType* GetOccupied(const EntryType* apStart, const EntryType* apEnd)
    {
        bool bFound = false;
        while (!bFound && apStart < apEnd)
        {
            if (apStart->pNext)
                bFound = true;
            else
                ++apStart;
        }
        return apStart;
    }

    const_iterator begin() const
    {
        const EntryType* pCurr = 0;
        const EntryType* pEnd = 0;
        if (pTable)
        {
            pEnd = pTable + uiSize;
            pCurr = GetOccupied(pTable, pEnd);
        }
        return const_iterator(pCurr, pEnd);
    }

    const_iterator end() const
    {
        if (pTable)
        {
            return const_iterator(pTable + uiSize, pTable + uiSize);
        }
        return const_iterator(0, 0);
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(const TFunctor& arFunctor) const
    {
        const_iterator it = begin();
        const_iterator endIt = end();
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (; it != endIt && result == BSContainer::Continue; ++it)
        {
            result = arFunctor(it.pCurr->Key, it.pCurr->Value);
        }
        return result;
    }

    unsigned char pad00[0x0c];
    unsigned int uiSize;
    unsigned char pad10[0x18];
    EntryType* pTable;
};

namespace BShkbHkxDB
{
    // src: PDB 1.10.155
    class ProjectDBData
    {
    public:
        unsigned char pad00[0x78];
        BSTHashMapSimple<BSFixedString, int> mNameToVariableID;
        unsigned char padA8[0x30];
        BSTArray<BSFixedString, BSTArrayHeapAllocator> EventNamesA;
    };
}

namespace
{
    // src: PDB 1.10.155
    struct SaveVariablesFunctor
    {
        SaveVariablesFunctor(hkbBehaviorGraph& arhkbBehaviorGraph, IAnimationStreamWrite& arWriteTo)
            : rhkbBehaviorGraph(arhkbBehaviorGraph), rWriteTo(arWriteTo) {}

        BSContainer::ForEachResult operator()(const BSFixedString& arName, int aiVarIndex) const;

        hkbBehaviorGraph& rhkbBehaviorGraph;
        IAnimationStreamWrite& rWriteTo;
    };

    // src: PDB 1.10.155
    void WriteSavedLookAtModifierBoneData(IAnimationStreamWrite& arWriteTo, const BShkbUtils::SavedLookAtModifierBoneData& arData);
}

// src: PDB 1.10.155
class BShkbAnimationGraph
{
public:
    unsigned char pad000[0x1c8];
    mutable hkbCharacter CharacterInstance;
    unsigned char pad2A0[0xd0];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;

private:
    bool SaveImpl(IAnimationStreamWrite& arWriteTo, bool abSaveClipInfo) const;
};

// src: PC_PDB_2019 0x141622430
bool BShkbAnimationGraph::SaveImpl(IAnimationStreamWrite& arWriteTo, bool abSaveClipInfo) const
{
    BShkbUtils::DataToSave saveData;
    BShkbUtils::CollectSaveInformation(CharacterInstance, abSaveClipInfo, saveData);

    arWriteTo.Write(saveData.StateMachineData.QSize());
    for (auto it = saveData.StateMachineData.Begin(); it != saveData.StateMachineData.End(); ++it)
    {
        arWriteTo.Write(it->first);
        arWriteTo.Write(it->second.iActiveStateID);
        arWriteTo.Write(it->second.ActiveStateName);
        arWriteTo.Write(it->second.ActiveSubgraphIdentifier);
        arWriteTo.Write(it->second.usActiveTransitionInfoArrayIndex);
        arWriteTo.Write(it->second.usNumActiveTransitions);
        arWriteTo.Write(it->second.usIntervalTransitionInfoArrayIndex);
        arWriteTo.Write(it->second.usNumIntervalTransitions);
    }

    arWriteTo.Write(saveData.ClipData.QSize());
    for (auto it = saveData.ClipData.Begin(); it != saveData.ClipData.End(); ++it)
    {
        arWriteTo.Write(it->first);
        arWriteTo.Write(it->second.sAnimationFileName);
        arWriteTo.Write(it->second.fClipLocalTime);
    }

    arWriteTo.Write(saveData.GamebryoSequenceData.QSize());
    for (auto it = saveData.GamebryoSequenceData.Begin(); it != saveData.GamebryoSequenceData.End(); ++it)
    {
        arWriteTo.Write(it->first);
        arWriteTo.Write(it->second);
    }

    if (sphkbBehaviorGraph.val() &&
        sphkbBehaviorGraph.val()->m_data.val() &&
        sphkbBehaviorGraph.val()->m_data.val()->m_variableInitialValues &&
        sphkbBehaviorGraph.val()->m_variableValueSet)
    {
        SaveVariablesFunctor saveVarFunctor(*sphkbBehaviorGraph.val(), arWriteTo);
        pProjectDBData->mNameToVariableID.ForEach(saveVarFunctor);
    }
    arWriteTo.Write(NoMoreVariablesNameSC);

    arWriteTo.Write(saveData.EventDrivenModifierData.QSize());
    for (auto it = saveData.EventDrivenModifierData.Begin(); it != saveData.EventDrivenModifierData.End(); ++it)
    {
        arWriteTo.Write(it->first);
        arWriteTo.Write(it->second);
    }

    arWriteTo.Write(saveData.ActiveTransitionDataA.QSize());
    for (auto it = saveData.ActiveTransitionDataA.Begin(); it != saveData.ActiveTransitionDataA.End(); ++it)
    {
        arWriteTo.Write(it->StateMachineTransitionHeldName);
        arWriteTo.Write(it->StateMachineTransitionHeldIdentifier);
        arWriteTo.Write(it->FromStateName);
        arWriteTo.Write(it->FromStateIdentifier);
        arWriteTo.Write(it->ToStateName);
        arWriteTo.Write(it->ToStateIdentifier);
        arWriteTo.Write(it->TimeInTransition);
        arWriteTo.Write(it->iToStateID);
        arWriteTo.Write(it->sStateMachineTransitionHeldID);
        arWriteTo.Write(it->sFromStateIndex);
        arWriteTo.Write(it->usTransitionIndex);
        arWriteTo.Write(it->EventName);
        arWriteTo.Write(it->bGlobalTransition);
        arWriteTo.Write(it->bApplySelfTransition);
    }

    arWriteTo.Write(saveData.IntervalTransitionDataA.QSize());
    for (auto it = saveData.IntervalTransitionDataA.Begin(); it != saveData.IntervalTransitionDataA.End(); ++it)
    {
        arWriteTo.Write(it->ToStateName);
        arWriteTo.Write(it->EventName);
        arWriteTo.Write(it->bWildcardTransition);
        arWriteTo.Write(it->bInsideInitiateInterval);
        arWriteTo.Write(it->bInsideTriggerInterval);
    }

    arWriteTo.Write(saveData.TimerModifierData.QSize());
    for (auto it = saveData.TimerModifierData.Begin(); it != saveData.TimerModifierData.End(); ++it)
    {
        arWriteTo.Write(it->first);
        arWriteTo.Write(it->second);
    }

    arWriteTo.Write(saveData.LimbIKModifierData.QSize());
    for (auto it = saveData.LimbIKModifierData.Begin(); it != saveData.LimbIKModifierData.End(); ++it)
    {
        arWriteTo.Write(it->first);
        arWriteTo.Write(it->second);
    }

    arWriteTo.Write(saveData.LookAtModifierData.QSize());
    for (auto it = saveData.LookAtModifierData.Begin(); it != saveData.LookAtModifierData.End(); ++it)
    {
        arWriteTo.Write(it->first);
        const BShkbUtils::SavedLookAtModifierData& rData = it->second;
        arWriteTo.Write(rData.bPrevLookAtTarget);
        arWriteTo.Write(rData.bTargetOutsideLimitsPrev);
        arWriteTo.Write(rData.bUseCustomRefPose);
        arWriteTo.Write(rData.fRefPoseGain);
        arWriteTo.Write(rData.bSnapToTarget);
        arWriteTo.Write(rData.bonesA.QSize());
        arWriteTo.Write(rData.eyeBonesA.QSize());
        for (const auto& bone : rData.bonesA)
        {
            WriteSavedLookAtModifierBoneData(arWriteTo, bone);
        }
        for (const auto& eyeBone : rData.eyeBonesA)
        {
            WriteSavedLookAtModifierBoneData(arWriteTo, eyeBone);
        }
    }

    arWriteTo.Write(saveData.PassByTargetTriggerModifierData.QSize());
    for (auto it = saveData.PassByTargetTriggerModifierData.Begin(); it != saveData.PassByTargetTriggerModifierData.End(); ++it)
    {
        arWriteTo.Write(it->first);
        arWriteTo.Write(it->second);
    }

    arWriteTo.Write(saveData.TweenerModifierData.QSize());
    for (auto it = saveData.TweenerModifierData.Begin(); it != saveData.TweenerModifierData.End(); ++it)
    {
        arWriteTo.Write(it->first);
        hkQsTransformf currentTransform;
        hkQsTransformf startTransform;
        it->second.CurrentTransform.GetTransform(currentTransform);
        it->second.StartTransform.GetTransform(startTransform);
        arWriteTo.Write(currentTransform);
        arWriteTo.Write(startTransform);
        arWriteTo.Write(it->second.fDuration);
        arWriteTo.Write(it->second.fTime);
    }

    arWriteTo.Write(saveData.SyncClipGeneratorData.QSize());
    for (auto it = saveData.SyncClipGeneratorData.Begin(); it != saveData.SyncClipGeneratorData.End(); ++it)
    {
        arWriteTo.Write(it->first);
        hkQsTransformf tempTransf;
        it->second.StartWS.GetTransform(tempTransf);
        arWriteTo.Write(tempTransf);
        it->second.StartMS.GetTransform(tempTransf);
        arWriteTo.Write(tempTransf);
        it->second.EndWS.GetTransform(tempTransf);
        arWriteTo.Write(tempTransf);
        arWriteTo.Write(it->second.fCurrentLerp);
        arWriteTo.Write(it->second.bLeadChar);
        arWriteTo.Write(it->second.bAtMark);
    }

    hkbEventQueue* pEventQueue = CharacterInstance.m_eventQueue;
    BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32> eventToWriteA;
    if (pEventQueue && !pEventQueue->isEmpty() && pProjectDBData)
    {
        hkbEventQueue tempQueue;
        tempQueue.enqueueAll(*pEventQueue);
        const BShkbHkxDB::ProjectDBData* pDBData = pProjectDBData;
        BSTTuple<BSFixedString, BSFixedString> eventToAdd;
        while (!tempQueue.isEmpty())
        {
            const hkbEvent evt = tempQueue.dequeue();
            if (evt.m_id > 0 && static_cast<unsigned int>(evt.m_id) < pDBData->EventNamesA.QSize())
            {
                eventToAdd.first = pDBData->EventNamesA[evt.m_id];
                eventToAdd.second = BSFixedString(
                    (evt.m_payload ? static_cast<const hkbStringEventPayload*>(evt.m_payload)->m_data : hkStringPtr("")).cString());
                eventToWriteA.Add(eventToAdd);
            }
        }
    }

    arWriteTo.Write(eventToWriteA.QSize());
    for (auto it = eventToWriteA.Begin(); it != eventToWriteA.End(); ++it)
    {
        arWriteTo.Write(it->first);
        arWriteTo.Write(it->second);
    }

    arWriteTo.Write(saveData.PoseMatchGeneratorData.QSize());
    for (auto it = saveData.PoseMatchGeneratorData.Begin(); it != saveData.PoseMatchGeneratorData.End(); ++it)
    {
        arWriteTo.Write(it->first);
        arWriteTo.Write(it->second.sMode);
        arWriteTo.Write(it->second.iBestMatch);
        arWriteTo.Write(it->second.iCurrentMatch);
        arWriteTo.Write(it->second.fError);
        arWriteTo.Write(it->second.bResetCurrentMatchLocalTime);
        arWriteTo.Write(it->second.fTimeSinceBetterMatch);
    }

    arWriteTo.Write(saveData.DirectAtModifierData.QSize());
    for (auto& elem : saveData.DirectAtModifierData)
    {
        hkQsTransformf tempTransf;
        hkVector4f tempVec;
        const auto& rData = elem.second;
        arWriteTo.Write(elem.first);
        arWriteTo.Write(rData.bFirstModify);
        arWriteTo.Write(rData.fHeadingOffset);
        arWriteTo.Write(rData.fPitchOffset);
        arWriteTo.Write(rData.bUseSourceBonePoseCapture);
        arWriteTo.Write(rData.fSourceBonePoseGain);
        rData.SourceBonePoseCapture.GetTransform(tempTransf);
        arWriteTo.Write(tempTransf);
        rData.SourceBonePose.GetTransform(tempTransf);
        arWriteTo.Write(tempTransf);
        rData.SourceBoneDirWS.GetVector(tempVec);
        arWriteTo.Write(tempVec);
        arWriteTo.Write(rData.SnapToTarget);
    }

    arWriteTo.Write(saveData.LayerGeneratorData.QSize());
    for (auto& elem : saveData.LayerGeneratorData)
    {
        arWriteTo.Write(elem.first);
        arWriteTo.Write(elem.second.LayerStartIndex);
        arWriteTo.Write(elem.second.NumberOfLayers);
    }

    arWriteTo.Write(saveData.LayerData.QSize());
    for (auto& elem : saveData.LayerData)
    {
        arWriteTo.Write(elem.LayersGeneratorName);
        arWriteTo.Write(elem.OnFraction);
        arWriteTo.Write(elem.FadingState);
    }

    arWriteTo.Write(saveData.LimbCycleModifierData.QSize());
    for (auto& elem : saveData.LimbCycleModifierData)
    {
        arWriteTo.Write(elem.first);
        arWriteTo.Write(elem.second);
    }

    arWriteTo.Write(saveData.ManualSelectorGeneratorData.QSize());
    for (auto& elem : saveData.ManualSelectorGeneratorData)
    {
        arWriteTo.Write(elem.first);
        arWriteTo.Write(elem.second.ActiveTransitionInfoArrayIndex);
        arWriteTo.Write(elem.second.NumActiveTransitions);
        arWriteTo.Write(elem.second.CurrentGeneratorName);
        arWriteTo.Write(elem.second.CurrentGeneratorIndex);
    }

    return true;
}
}   // namespace ns_BShkbAnimationGraph_SaveImpl
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")

// @f4 0x1416240f0  bsanimation/BShkbAnimationGraph.cpp:2574
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BShkbAnimationGraph_LoadImpl {
// BShkbAnimationGraph::LoadImpl (src: PC_PDB_2019 0x1416240f0)
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace BSCRC32
{
    void GenerateCRC(unsigned& uiCRC, unsigned __int64, unsigned);   // 0x141b10830
}

struct SubgraphIdentifier;
extern void SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier*);   // SubgraphIdentifier::SubgraphIdentifier

struct SubgraphIdentifier
{
    SubgraphIdentifier() { SubgraphIdentifier_ctor_BSSubGraphDataTypes(this); }
    void* p;
};

class IAnimationStreamRead
{
public:
    virtual ~IAnimationStreamRead();
    virtual unsigned char ReadByte();
    virtual void ReadHandle(SubgraphIdentifier&);
    virtual bool ReadTransform(void*);
    virtual void ReadUnknown20();
    virtual bool ReadVector(void*);
    virtual void ReadUnknown30();
    virtual void ReadFloat(float&);
    virtual bool ReadFlag(unsigned char&);
    virtual void ReadU8(unsigned char&);
    virtual void ReadU16(unsigned __int16&);
    virtual void ReadShort(short&);
    virtual bool ReadInt(int&);
    virtual void ReadCount(unsigned&);
    virtual bool ReadU64(unsigned __int64&);
    virtual void ReadString(BSFixedString&);
};

class hkbCharacter;
class hkbVariableValueSet;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbNodeInternalStateInfo;
class hkbContext;

class hkbEventPayload : public hkReferencedObject {};

class hkbStringEventPayload : public hkbEventPayload
{
public:
    ~hkbStringEventPayload() override;
    const hkClass* getClassType() const override;
    hkStringPtr m_data;
};

class hkbEvent
{
public:
    unsigned int type;
    hkbEventPayload* payload;
    hkbEvent* next;
};

class hkbEventQueue
{
public:
    hkbEvent* data;
    int capacity;
    int head;
    int tail;
    int count;
    void enqueueAll(hkbEventQueue&);          // 0x141889cf0
    inline ~hkbEventQueue();
};

extern void* ScrapHeap_Allocate(ScrapHeap*, unsigned __int64, void*);   // ScrapHeap::Allocate

class hkbBehaviorGraphData;

// src: PC_PDB_2019 0x141743060
class hkbBehaviorGraph
{
    friend class BShkbAnimationGraph;
    void updateActiveNodes(const hkbContext&, hkPointerMap<hkInt16, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>*);
    void updateSyncOnActiveNodes(const hkbContext&);

public:
    unsigned char m_nodeAndRootGeneratorState[0xc8];
    hkRefPtr<hkbBehaviorGraphData> m_data;
    unsigned char m_templateAndIdMaps[0x40];
    hkbVariableValueSet* m_variableValueSet;
    unsigned char m_cloneAndPartitionState[0x90];
    hkInt16 m_nextUniqueId;
    hkBool m_isActive;
    hkBool m_isLinked;
    hkBool m_updateActiveNodes;
    hkBool m_updateActiveNodesForEnable;
    hkBool m_checkNodeValidity;
    hkBool m_stateOrTransitionChanged;
};

class hkbNode;
class hkbSharedEventQueue;
class hkbGeneratorOutputListener;
class hkbSyncVariableSetup;

// src: PC_PDB_2019 0x14173eab0
class hkbContext
{
public:
    hkbContext(hkbCharacter*, hkbPhysicsInterface*, hkbAttachmentManager*);   // 0x141720530
    ~hkbContext();                                                            // 0x1417205b0

private:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    const hkPointerMap<const hkbNode*, int>* m_nodeToIndexMap;
    hkbEventQueue* m_eventQueue;
    hkbSharedEventQueue* m_sharedEventQueue;
    hkbGeneratorOutputListener* m_generatorOutputListener;
    hkbSyncVariableSetup* m_syncVariableSetup;
    hkBool m_eventTriggeredTransition;
    hkPointerMap<hkInt16, const hkbNodeInternalStateInfo*>* m_nodeIdToInternalState;
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
    hkbAttachmentManager* m_attachmentManager;
};

class hkbBehaviorGraphData
{
public:
    struct VariableInfo
    {
        hkUint16 m_role;
        hkUint16 m_flags;
        hkInt8 m_type;
    };
    enum { VARIABLE_TYPE_POINTER = 5 };

    unsigned char m_attributeInfo[0x20];
    hkArray<VariableInfo> m_variableInfos;
    unsigned char m_characterPropertyAndEventInfo[0x30];
    hkRefPtr<hkbVariableValueSet> m_variableInitialValues;
};

template <class K, class V, class T> class BSTHashMap;
struct BSTDefaultScatterTable { void* d; };
template <class A, class B> struct BSTTuple { A a; B b; };
template <class T> class BSScrapArray { public: void* d[4]; };

class NiPoint3;
class IPostAnimationChannelUpdateFunctor;
struct BSAnimationUpdateData
{
    BSAnimationUpdateData() : fDeltaTime(0.0f), p8(0), p10(0), s18(0), b1a(0), b1b(1), b1c(1), b1d(1) {}
    float fDeltaTime;
    NiPoint3* p8;
    IPostAnimationChannelUpdateFunctor* p10;
    unsigned short s18;
    unsigned char b1a;
    unsigned char b1b;
    unsigned char b1c;
    unsigned char b1d;
};

struct NoOpPreviousValueFunctor
{
    template <class Value>
    void operator()(const Value&) const {}
};

inline unsigned HashKey(const BSFixedString& s)
{
    unsigned uiCRC;
    BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(s.pData), 0);
    return uiCRC;
}

namespace BShkbUtils
{
    hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph*);   // 0x1417043a0

    struct SavedStateMachineData
    {
        BSFixedString ActiveStateName;
        SubgraphIdentifier ActiveSubgraphIdentifier;
        int iActiveStateID;
        unsigned short usActiveTransitionInfoArrayIndex;
        unsigned short usNumActiveTransitions;
        unsigned short usIntervalTransitionInfoArrayIndex;
        unsigned short usNumIntervalTransitions;

        SavedStateMachineData()
            : iActiveStateID(-1)
            , usActiveTransitionInfoArrayIndex(0)
            , usNumActiveTransitions(0)
            , usIntervalTransitionInfoArrayIndex(0)
            , usNumIntervalTransitions(0)
        {}
    };

    struct ClipGeneratorSaveData
    {
        BSFixedString sAnimationFileName;
        float fClipLocalTime;

        ClipGeneratorSaveData() : fClipLocalTime(0.0f) {}
    };

    struct SavedActiveTransitionInfo
    {
        SubgraphIdentifier StateMachineTransitionHeldIdentifier;
        BSFixedString FromStateName;
        SubgraphIdentifier FromStateIdentifier;
        BSFixedString ToStateName;
        SubgraphIdentifier ToStateIdentifier;
        BSFixedString StateMachineTransitionHeldName;
        BSFixedString EventName;
        int iToStateID;
        float TimeInTransition;
        short sStateMachineTransitionHeldID;
        unsigned short usTransitionIndex;
        short sFromStateIndex;
        unsigned char bGlobalTransition;
        unsigned char bApplySelfTransition;

        SavedActiveTransitionInfo()
            : iToStateID(-1)
            , TimeInTransition(0.0f)
            , sStateMachineTransitionHeldID(-1)
            , usTransitionIndex(0xffff)
            , sFromStateIndex(-1)
            , bGlobalTransition(0)
            , bApplySelfTransition(0)
        {}
    };

    struct SavedIntervalTransitionInfo
    {
        BSFixedString ToStateName;
        BSFixedString EventName;
        unsigned char bWildcardTransition;
        unsigned char bInsideInitiateInterval;
        unsigned char bInsideTriggerInterval;
    };

    struct SavedLayerData
    {
        BSFixedString sName;
        float fWeight;
        unsigned char bFlag;

        SavedLayerData() : fWeight(0.0f), bFlag(0) {}
    };

    struct SavedLayerGeneratorData
    {
        unsigned int u1;
        unsigned int u2;
    };

    struct SavedManualSelectorGeneratorData
    {
        BSFixedString s0;
        short s1;
        short s2;
        short s3;

        SavedManualSelectorGeneratorData() : s1(-1), s2(0), s3(0) {}
    };

    struct SavedPoseMatchingGenData
    {
        int i1;
        int i2;
        float f0;
        float f1;
        unsigned __int16 u;
        unsigned char b;
    };

    struct SavedLookAtModifierBoneData
    {
        unsigned char pad[0xfc];
    };

    struct SavedLookAtModifierData;

    struct SavedHavokVectorData
    {
        float v[4];
    };

    struct SavedHavokQsTransformData
    {
        float v[12];
    };

    struct SavedTweenerModifierData
    {
        SavedHavokQsTransformData currentTransform;
        SavedHavokQsTransformData startTransform;
        float f0;
        float f1;
    };

    struct SavedSyncClipGenData
    {
        SavedHavokQsTransformData t0;
        SavedHavokQsTransformData t1;
        SavedHavokQsTransformData t2;
        float f0;
        unsigned char b0;
        unsigned char b1;
    };

    struct SavedDirectAtModifierData
    {
        unsigned char b0;
        float f1;
        float f2;
        unsigned char b3;
        float f4;
        SavedHavokQsTransformData t0;
        SavedHavokQsTransformData t1;
        SavedHavokVectorData v0;
        unsigned char b5;
    };

    struct DataToLoad
    {
        const void* rStateMachineData;
        const void* rClipData;
        const void* rSequenceData;
        const void* rEventDrivenModifierData;
        const void* rActiveTransitionDataA;
        const void* rIntervalTransitionDataA;
        const void* rTimerModifierData;
        const void* rLimbIKModifierData;
        const void* rLookAtModifierData;
        const void* rPassByTargetTriggerModifierData;
        const void* rTweenerModifierData;
        const void* rSyncClipGeneratorData;
        const void* rPoseMatchGeneratorData;
        const void* rDirectAtModifierData;
        const void* rLayerGeneratorData;
        const void* rLayerData;
        const void* rLimbCycleData;
        const void* rManualSelectorData;
    };

    void RestoreSaveInformation(hkbCharacter&, const DataToLoad&,
        const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>&, unsigned char);
}

class hkbVariableValueSet
{
public:
    void* vftable;
    void* pad08;
    int* pData;
    int iCount;
    __m128* pQuadValues;
};

struct BSTMapEntry
{
    BSStringPool::Entry* key;
    int value;
    BSTMapEntry* pNext;
};

struct BSTMapTable
{
    unsigned char pad00[0x0c];
    unsigned int bucketCount;
    unsigned char pad10[0x08];
    BSTMapEntry* pEnd;
    unsigned char pad20[0x08];
    BSTMapEntry* pEntries;

    bool GetAt(const BSFixedString& key, int& outVal) const
    {
        unsigned uiCRC = HashKey(key);
        BSTMapEntry* pFound = nullptr;
        if (pEntries)
        {
            BSTMapEntry* pEnt = pEntries + (uiCRC & (bucketCount - 1));
            if (pEnt && pEnt->pNext)
            {
                do
                {
                    if (pEnt->key == key.pData)
                    {
                        pFound = pEnt;
                        break;
                    }
                    pEnt = pEnt->pNext;
                } while (pEnt && pEnt != pEnd);
            }
        }
        bool bFound = (pFound != nullptr);
        if (bFound)
            outVal = pFound->value;
        return bFound;
    }
};

struct ProjectDBData
{
    unsigned char pad00[0x78];
    BSTMapTable mNameToVariableID;
    BSTMapTable mNameToEventID;
};

struct ScrapTable
{
    unsigned int flags;
    unsigned int bucketCount;
    unsigned int count;
    unsigned int freeCount;
    void* end;
    void* heap;
    void* entries;
};

struct BSTSMEntry
{
    BSFixedString key;
    BShkbUtils::SavedStateMachineData value;
    BSTSMEntry* pNext;
    BSTSMEntry(const BSFixedString& k, const BShkbUtils::SavedStateMachineData& v, BSTSMEntry* n)
        : key(k), value(v), pNext(n) {}
};

struct BSTClipEntry
{
    BSFixedString key;
    BShkbUtils::ClipGeneratorSaveData value;
    void* pNext;

    BSTClipEntry(const BSFixedString& k, const BShkbUtils::ClipGeneratorSaveData& v, void* n)
        : key(k), value(v), pNext(n) {}
};

struct BSTPMEntry
{
    BSFixedString key;
    BShkbUtils::SavedPoseMatchingGenData value;
    BSTPMEntry* pNext;
};

extern void BSTScatterTableBase_ctor_SavedStateMachineData(ScrapTable*, unsigned);
extern void BSTScatterTableBase_dtor_SavedStateMachineData(ScrapTable*);
extern void BSTScatterTableBase_Rehash_SavedStateMachineData(ScrapTable*);
extern void BSTScatterTableBase_ctor_ClipGeneratorSaveData(ScrapTable*, unsigned);
extern void BSTScatterTableBase_dtor_ClipGeneratorSaveData(ScrapTable*);
extern void BSTScatterTableBase_Rehash_ClipGeneratorSaveData(ScrapTable*);
extern void BSTScatterTableBase_ctor_BSFixedString_float(ScrapTable*, unsigned);
extern void BSTScatterTableBase_dtor_BSFixedString_float_BSTScatterTableScrapAllocator(ScrapTable*);
extern void BSTScatterTableBase_ctor_BSFixedString_bool_BSTScatterTableScrapAllocator_uint(ScrapTable*, unsigned);
extern void BSTScatterTableBase_dtor_BSFixedString_bool_BSTScatterTableScrapAllocator(ScrapTable*);
extern void BSTScatterTableBase_ctor_SavedSyncClipGenData(ScrapTable*, unsigned);
extern void BSTScatterTableBase_dtor_SavedSyncClipGenData(ScrapTable*);
extern void BSTScatterTableBase_dtor_SavedTweenerModifierData(ScrapTable*);
extern void BSTScatterTableBase_dtor_SavedDirectAtModifierData(ScrapTable*);
extern void BSTScatterTableBase_ctor_SavedPoseMatchingGenData(ScrapTable*, unsigned);
extern void BSTScatterTableBase_dtor_SavedPoseMatchingGenData(ScrapTable*);
extern void BSTDefaultScrapScatterTable_ctor_SavedLayerGeneratorData(ScrapTable*);
extern void BSTScatterTableBase_dtor_SavedLayerGeneratorData(ScrapTable*);
extern void BSTScatterTableBase_ctor_BSFixedString_short(ScrapTable*, unsigned);
extern void BSTScatterTableBase_dtor_BSFixedString_short_BSTScatterTableScrapAllocator(ScrapTable*);
extern void BSTScatterTableBase_ctor_SavedManualSelectorGeneratorData(ScrapTable*, unsigned);
extern void BSTScatterTableBase_dtor_SavedManualSelectorGeneratorData(ScrapTable*);
extern void BSTScatterTableBase_Rehash_SavedManualSelectorGeneratorData(ScrapTable*);
extern void BSTScatterTableBase_Rehash_SavedLookAtModifierData(ScrapTable*);
extern void BSTScatterTableBase_Rehash_SavedTweenerModifierData(ScrapTable*);
extern void BSTScatterTableBase_Rehash_SavedSyncClipGenData(ScrapTable*);
extern void BSTScatterTableBase_Rehash_SavedPoseMatchingGenData(ScrapTable*);
extern void BSTScatterTableBase_Rehash_SavedDirectAtModifierData(ScrapTable*);
extern void BSTScatterTableBase_Rehash_SavedLayerGeneratorData(ScrapTable*);
extern void BSTScatterTableBase_Rehash_BSFixedString_short_BSTScatterTableScrapAllocator(ScrapTable*);
extern void ReadNodeData_float(IAnimationStreamRead*, void*, unsigned);
extern void ReadNodeData_bool(IAnimationStreamRead*, void*, unsigned);
extern void ReadSavedLookAtModifierBoneData(IAnimationStreamRead*, void*);
extern void BSTArray_CopyTo_BShkbUtils(void*, void*);
extern bool BSTArray_SetSize_BShkbUtils(void*, unsigned);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_3(void*, void*, unsigned, const BSFixedString*, void*, NoOpPreviousValueFunctor*);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_8(void*, void*, unsigned, const BSFixedString*, void*, NoOpPreviousValueFunctor*);
extern bool BSTScatterTableKernel_GetAt_SavedTweenerModifierData(void*, void*, unsigned, const BSFixedString*, void*);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_7(void*, void*, unsigned, const BSFixedString*, void*, NoOpPreviousValueFunctor*);
extern bool BSTScatterTableKernel_GetAt_SavedSyncClipGenData(void*, void*, unsigned, const BSFixedString*, void*);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_5(void*, void*, unsigned, const BSFixedString*, void*, NoOpPreviousValueFunctor*);
extern bool BSTScatterTableKernel_SetAt_SavedDirectAtModifierData(void*, void*, unsigned, const BSFixedString*, void*, NoOpPreviousValueFunctor*);
extern bool BSTScatterTableKernel_GetAt_SavedDirectAtModifierData(void*, void*, unsigned, const BSFixedString*, void*);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_2(void*, void*, unsigned, const BSFixedString*, void*, NoOpPreviousValueFunctor*);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_short_BShkbAnimationGraph(void*, void*, unsigned, const BSFixedString*, void*, NoOpPreviousValueFunctor*);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_4(void*, void*, unsigned, const BSFixedString*, void*, NoOpPreviousValueFunctor*);
extern void BSTScatterTableBase_KillTable_SavedLookAtModifierData(ScrapTable*, void (__cdecl*)(const BSFixedString&, const BShkbUtils::SavedLookAtModifierData&), bool);
extern void BSTScatterTableKernel_NoOpFunctor_SavedLookAtModifierData(const BSFixedString&, const BShkbUtils::SavedLookAtModifierData&);
extern void BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Add(void*, const void*);
extern void hkQueue_hkbEvent_enqueue(void*, const hkbEvent&);

extern "C" char BSTScatterTableKernel_deadbeef_BSFixedString_float_BSTScatterTableScrapAllocator[8];
extern "C" char BSTScatterTableKernel_deadbeef_BSFixedString_bool_BSTScatterTableScrapAllocator[8];
extern "C" char BSTScatterTableKernel_deadbeef_SavedLookAtModifierData[8];
extern "C" char BSTScatterTableKernel_deadbeef_SavedTweenerModifierData[8];
extern "C" char BSTScatterTableKernel_deadbeef_SavedDirectAtModifierData[8];
extern BSFixedString NoMoreVariablesNameSC;
extern __declspec(thread) int etMemContextS;

class LoadPhaseContext
{
public:
    LoadPhaseContext() : m_previousContext(etMemContextS)
    {
        etMemContextS = 0x73;
    }

    ~LoadPhaseContext()
    {
        etMemContextS = m_previousContext;
    }

private:
    int m_previousContext;
};

template <void (*Dtor)(ScrapTable*)>
struct TableHolderT
{
    void* head;
    ScrapTable t;
    inline ~TableHolderT() { Dtor(&t); }
    inline void* entries() const { return t.entries; }
};

struct LamHolder
{
    void* head;
    ScrapTable t;
    inline ~LamHolder() { BSTScatterTableBase_KillTable_SavedLookAtModifierData(&t, BSTScatterTableKernel_NoOpFunctor_SavedLookAtModifierData, true); }
    inline void* entries() const { return t.entries; }
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> LoadArrayAllocator;

// Outcome of a first reserve: whether it succeeded, and where the storage begins.
struct ReserveResult
{
    bool bReserved;
    void* pItems;
};
inline ReserveResult ReserveItems(BSScrapArrayAllocator& alloc, BSTArrayBase& elements, unsigned uiCount, unsigned uiItemSize)
{
    ReserveResult result;
    result.bReserved = elements.InitialReserve(LoadArrayAllocator(&alloc), uiCount, uiItemSize);
    result.pItems = alloc.data;
    return result;
}
class StringRecordArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    StringRecordArray(unsigned uiSize, unsigned uiMinAlloc)
    {
        const unsigned uiAlloc = (uiMinAlloc > uiSize) ? uiMinAlloc : uiSize;
        size = 0;
        const ReserveResult reserved = ReserveItems(*this, *this, uiAlloc, sizeof(BShkbUtils::SavedActiveTransitionInfo));
        if (reserved.bReserved && uiSize)
        {
            BShkbUtils::SavedActiveTransitionInfo* p = static_cast<BShkbUtils::SavedActiveTransitionInfo*>(reserved.pItems);
            for (size_t n = uiSize; n; --n, ++p)
                new (p) BShkbUtils::SavedActiveTransitionInfo();
            size = uiSize;
        }
    }
    ~StringRecordArray();
    BShkbUtils::SavedActiveTransitionInfo& operator[](unsigned i)
    {
        return static_cast<BShkbUtils::SavedActiveTransitionInfo*>(data)[i];
    }
};

template <class Record>
struct LoadedRecords : public BSScrapArrayAllocator, public BSTArrayBase
{
    LoadedRecords() {}
    explicit LoadedRecords(unsigned uiReserve)
    {
        InitialReserve(LoadArrayAllocator(this), uiReserve, sizeof(Record));
    }
    LoadedRecords(unsigned uiSize, unsigned uiMinAlloc)
    {
        const unsigned uiAlloc = (uiMinAlloc > uiSize) ? uiMinAlloc : uiSize;
        size = 0;
        const ReserveResult reserved = ReserveItems(*this, *this, uiAlloc, sizeof(Record));
        if (reserved.bReserved && uiSize)
        {
            Record* p = static_cast<Record*>(reserved.pItems);
            for (size_t n = uiSize; n; --n, ++p)
                new (p) Record();
            size = uiSize;
        }
    }

    Record& operator[](unsigned i)
    {
        return static_cast<Record*>(data)[i];
    }

    unsigned Add(const Record& item)
    {
        unsigned idx = AddUninitialized(LoadArrayAllocator(this), capacity, sizeof(Record));
        if (idx != static_cast<unsigned>(-1))
        {
            Record* record = static_cast<Record*>(data) + idx;
            new (record) Record(item);
        }
        return idx;
    }

    ~LoadedRecords()
    {
        Record* records = static_cast<Record*>(data);
        if (records)
        {
            unsigned count = size;
            if (count)
            {
                size_t n = count;
                do
                {
                    records->~Record();
                    ++records;
                } while (--n);
            }
            Deallocate();
            size = 0;
        }
    }
};

namespace BShkbUtils
{
    struct SavedLookAtModifierData
    {
        unsigned char b0;
        unsigned char b1;
        unsigned char b2;
        float weight;
        unsigned char reuseTarget;
        LoadedRecords<SavedLookAtModifierBoneData> eyeBones;
        LoadedRecords<SavedLookAtModifierBoneData> bones;

        SavedLookAtModifierData() : b0(0), b1(0), b2(0), weight(0.0f), reuseTarget(0) {}
    };
}

struct BSTLAMEntry
{
    BSFixedString key;
    BShkbUtils::SavedLookAtModifierData value;
    BSTLAMEntry* pNext;
};

template <class Entry>
inline Entry* FindScrapEntry(const ScrapTable& t, const BSFixedString& key)
{
    unsigned uiCRC = HashKey(key);
    Entry* pFound = nullptr;
    Entry* pEnt = static_cast<Entry*>(t.entries);
    if (pEnt)
    {
        Entry* pWalk = pEnt + (uiCRC & (t.bucketCount - 1));
        if (pWalk && pWalk->pNext)
        {
            Entry* pStop = static_cast<Entry*>(t.end);
            do
            {
                if (pWalk->key.pData == key.pData)
                {
                    pFound = pWalk;
                    break;
                }
                pWalk = static_cast<Entry*>(pWalk->pNext);
            } while (pWalk && pWalk != pStop);
        }
    }
    return pFound;
}

template <unsigned InitCap, unsigned EntrySize, unsigned NextOff>
inline void materializeTable(ScrapTable& t, const void* sentinel)
{
    unsigned n = 1;
    unsigned bits = 0x1f;
    do
    {
        unsigned prev = bits;
        --bits;
        if (!prev)
            break;
        n *= 2;
    } while (n < InitCap);
    t.bucketCount = n;
    t.end = const_cast<void*>(sentinel);
    t.count = n;
    t.freeCount = n;
    ScrapHeap* heap = MemoryManager::Instance().GetThreadScrapHeap();
    t.heap = heap;
    void* p = ScrapHeap_Allocate(heap, static_cast<unsigned __int64>(t.bucketCount) * EntrySize, reinterpret_cast<void*>(16));
    t.entries = p;
    if (p && t.bucketCount)
    {
        char* q = static_cast<char*>(p) + NextOff;
        for (unsigned k = t.bucketCount; k; --k)
        {
            *reinterpret_cast<void**>(q) = nullptr;
            q += EntrySize;
        }
    }
}

inline void materializeEmptyTable(ScrapTable& t, const void* sentinel)
{
    t.bucketCount = 0;
    t.count = 0;
    t.end = const_cast<void*>(sentinel);
    t.freeCount = 0;
    ScrapHeap* heap = MemoryManager::Instance().GetThreadScrapHeap();
    t.entries = nullptr;
    t.heap = heap;
}

inline hkbEventQueue::~hkbEventQueue()
{
    int cap = capacity;
    if (cap)
    {
        hkbEvent* p = data;
        hkMemoryRouter::getInstance().heap().blockFree(p, cap * static_cast<int>(sizeof(hkbEvent)));
    }
}

struct Tracks
{
    unsigned char pad00[0x14];
    short transformOffset;
};

class hkbGeneratorOutput
{
public:
    Tracks* pTracks;
};

// src: PC_PDB_2019 0x141741fb0
class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUint64 m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    unsigned char m_driversAndSetup[0x68];
    hkArray<hkReferencedObject*> m_boneAttachments;
    hkbEventQueue* m_eventQueue;
    void* m_characterLuaState;
    hkReferencedObject* m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
};

// src: PC_PDB_2019 0x141d72770
class bhkWorld
{
public:
    unsigned char m_worldAndListeners[0x30];
    hkRefPtr<hkbPhysicsInterface> spBehaviorInterface;
};

class BShkbAnimationGraph
{
public:
    unsigned char base[0x1c8];
    hkbCharacter CharacterInstance;
    unsigned char m_boneAndControllerData[0x2e8 - 0x2a0];
    void* LoadedEventPayloadA;
    unsigned char m_unknown2f0[0x370 - 0x2f0];
    ProjectDBData* pProjectDBData;
    class hkbBehaviorGraph* sphkbBehaviorGraph;
    unsigned char m_unknown380[0x390 - 0x380];
    hkbGeneratorOutput* pOutput;
    hkbGeneratorOutput* pLastOutput;
    unsigned char m_swapState[0x3b8 - 0x3a0];
    bhkWorld* pPhysicsWorld;
    unsigned char m_unknown3c0[0x3c3 - 0x3c0];
    bool bIsInLoad;

    const BSTMapTable* GetEventMap() const
    {
        return pProjectDBData ? &pProjectDBData->mNameToEventID : nullptr;
    }

private:
    void ResetGeneratingInternals();
    void UpdateImpl(const BSAnimationUpdateData&);
    void GenerateImpl(BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >*);
    bool LoadImpl(IAnimationStreamRead& arReadFrom);
};

inline void ResetWorldFromModel(hkbGeneratorOutput* apOutput)
{
    Tracks* pBlock = apOutput->pTracks;
    hkQsTransform* pWorld = reinterpret_cast<hkQsTransform*>(reinterpret_cast<char*>(pBlock) + pBlock->transformOffset);
    pWorld->setIdentity();
}

// Inserts a state machine record into the table, or replaces the record already stored under the same name.
// Returns false when the table has no storage or no free entry, and the caller grows it and tries again.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_6(ScrapTable* pTable, void* pEntries, unsigned uiHash, const BSFixedString* pKey,
    const void* pValue, NoOpPreviousValueFunctor* pPreviousValue)
{
    BSTSMEntry* pFirst = static_cast<BSTSMEntry*>(pEntries);
    if (!pFirst)
        return false;
    const BShkbUtils::SavedStateMachineData& newValue = *static_cast<const BShkbUtils::SavedStateMachineData*>(pValue);
    BSTSMEntry* pEnd = static_cast<BSTSMEntry*>(pTable->end);
    BSTSMEntry* pBucket = pFirst + (uiHash & (pTable->bucketCount - 1));
    if (!pBucket->pNext)
    {
        new (pBucket) BSTSMEntry(*pKey, newValue, pEnd);
        --pTable->count;
        return true;
    }
    for (BSTSMEntry* pWalk = pBucket; pWalk != pEnd; pWalk = pWalk->pNext)
    {
        if (pWalk->key.pData == pKey->pData)
        {
            (*pPreviousValue)(pWalk->value);
            pWalk->value = newValue;
            return true;
        }
    }
    if (!pTable->count)
        return false;
    BSTSMEntry* pFree;
    do
    {
        pTable->freeCount = (pTable->freeCount - 1) & (pTable->bucketCount - 1);
        pFree = pFirst + pTable->freeCount;
    } while (pFree->pNext);
    --pTable->count;
    BSTSMEntry* pHome = pFirst + (HashKey(pBucket->key) & (pTable->bucketCount - 1));
    if (pHome == pBucket)
    {
        new (pFree) BSTSMEntry(*pKey, newValue, pBucket->pNext);
        pBucket->pNext = pFree;
        return true;
    }
    while (pHome->pNext != pBucket)
        pHome = pHome->pNext;
    memcpy_s(pFree, sizeof(BSTSMEntry), pBucket, sizeof(BSTSMEntry));
    pHome->pNext = pFree;
    new (pBucket) BSTSMEntry(*pKey, newValue, pEnd);
    return true;
}

// src: PC_PDB_2019 0x1416240f0
bool BShkbAnimationGraph::LoadImpl(IAnimationStreamRead& arReadFrom)
{
    using namespace BShkbUtils;

    LoadPhaseContext phaseContext;
    bIsInLoad = true;

    // 1. stateMachineInfo
    unsigned uinumStateInfos = 0;
    arReadFrom.ReadCount(uinumStateInfos);
    TableHolderT<BSTScatterTableBase_dtor_SavedStateMachineData> stateMachineInfo;
    BSTScatterTableBase_ctor_SavedStateMachineData(&stateMachineInfo.t, uinumStateInfos);
    {
        BSFixedString readStateName;
        SavedStateMachineData loadedStateData;
        SavedStateMachineData testData;
        for (unsigned i = 0; i < uinumStateInfos; ++i)
        {
            arReadFrom.ReadString(readStateName);
            arReadFrom.ReadInt(loadedStateData.iActiveStateID);
            arReadFrom.ReadString(loadedStateData.ActiveStateName);
            arReadFrom.ReadHandle(loadedStateData.ActiveSubgraphIdentifier);
            arReadFrom.ReadShort(reinterpret_cast<short&>(loadedStateData.usActiveTransitionInfoArrayIndex));
            arReadFrom.ReadShort(reinterpret_cast<short&>(loadedStateData.usNumActiveTransitions));
            arReadFrom.ReadShort(reinterpret_cast<short&>(loadedStateData.usIntervalTransitionInfoArrayIndex));
            arReadFrom.ReadShort(reinterpret_cast<short&>(loadedStateData.usNumIntervalTransitions));
            BSTSMEntry* pFound = FindScrapEntry<BSTSMEntry>(stateMachineInfo.t, readStateName);
            if (pFound)
                testData = pFound->value;
            unsigned uiCRC = HashKey(readStateName);
            NoOpPreviousValueFunctor noOp;
            while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_6(&stateMachineInfo.t, stateMachineInfo.entries(), uiCRC, &readStateName, &loadedStateData, &noOp))
                BSTScatterTableBase_Rehash_SavedStateMachineData(&stateMachineInfo.t);
        }
    }

    // 2. clipDatas
    unsigned uinumClipInfos = 0;
    arReadFrom.ReadCount(uinumClipInfos);
    TableHolderT<BSTScatterTableBase_dtor_ClipGeneratorSaveData> clipDatas;
    BSTScatterTableBase_ctor_ClipGeneratorSaveData(&clipDatas.t, uinumClipInfos);
    BSFixedString readClipName;
    ClipGeneratorSaveData tempClipData;
    ClipGeneratorSaveData testClipData;
    for (unsigned i = 0; i < uinumClipInfos; ++i)
    {
        arReadFrom.ReadString(readClipName);
        arReadFrom.ReadString(tempClipData.sAnimationFileName);
        arReadFrom.ReadFloat(tempClipData.fClipLocalTime);
        BSTClipEntry* pFound = FindScrapEntry<BSTClipEntry>(clipDatas.t, readClipName);
        if (pFound)
            testClipData = pFound->value;
        unsigned uiCRC = HashKey(readClipName);
        for (;;)
        {
            BSTClipEntry* pEnt = static_cast<BSTClipEntry*>(clipDatas.t.entries);
            if (pEnt)
            {
                unsigned uiMask = clipDatas.t.bucketCount - 1;
                BSTClipEntry* pBucket = pEnt + (uiCRC & uiMask);
                if (!pBucket->pNext)
                {
                    void* pEnd = clipDatas.t.end;
                    new (pBucket) BSTClipEntry(readClipName, tempClipData, pEnd);
                    --clipDatas.t.count;
                    break;
                }
                BSTClipEntry* pEnd = static_cast<BSTClipEntry*>(clipDatas.t.end);
                BSTClipEntry* pWalk = pBucket;
                bool bFound = false;
                do
                {
                    if (pWalk->key.pData == readClipName.pData)
                    {
                        bFound = true;
                        break;
                    }
                    pWalk = static_cast<BSTClipEntry*>(pWalk->pNext);
                } while (pWalk != pEnd);
                if (bFound)
                {
                    pWalk->value = tempClipData;
                    break;
                }
                BSTClipEntry* pFree = nullptr;
                if (clipDatas.t.count)
                {
                    do
                    {
                        clipDatas.t.freeCount = (clipDatas.t.freeCount - 1) & uiMask;
                        BSTClipEntry* pCand = pEnt + clipDatas.t.freeCount;
                        if (!pCand->pNext)
                            pFree = pCand;
                    } while (!pFree);
                    --clipDatas.t.count;
                    unsigned uiHomeCRC = HashKey(pBucket->key);
                    BSTClipEntry* pHome = pEnt + (uiHomeCRC & (clipDatas.t.bucketCount - 1));
                    if (pBucket == pHome)
                    {
                        void* pNext = pBucket->pNext;
                        new (pFree) BSTClipEntry(readClipName, tempClipData, pNext);
                        pBucket->pNext = pFree;
                    }
                    else
                    {
                        while (pHome->pNext != pBucket)
                            pHome = static_cast<BSTClipEntry*>(pHome->pNext);
                        memcpy_s(pFree, sizeof(BSTClipEntry), pBucket, sizeof(BSTClipEntry));
                        pHome->pNext = pFree;
                        void* pEnd2 = clipDatas.t.end;
                        new (pBucket) BSTClipEntry(readClipName, tempClipData, pEnd2);
                    }
                    break;
                }
            }
            BSTScatterTableBase_Rehash_ClipGeneratorSaveData(&clipDatas.t);
        }
    }

    // 3. sequenceDatas + variable reset & reads
    unsigned uinumGSInfos = 0;
    arReadFrom.ReadCount(uinumGSInfos);
    TableHolderT<BSTScatterTableBase_dtor_BSFixedString_float_BSTScatterTableScrapAllocator> sequenceDatas;
    BSTScatterTableBase_ctor_BSFixedString_float(&sequenceDatas.t, uinumGSInfos);
    ReadNodeData_float(&arReadFrom, &sequenceDatas, uinumGSInfos);
    {
        hkbBehaviorGraph* pGraph = sphkbBehaviorGraph;
        if (pGraph && pGraph->m_variableValueSet && pGraph->m_data)
        {
            hkbVariableValueSet* current = pGraph->m_variableValueSet;
            hkbBehaviorGraphData* graphData = pGraph->m_data;
            const hkbVariableValueSet* initial = pGraph->m_data->m_variableInitialValues;
            if (initial)
            {
                for (int i = 0; i < initial->iCount; ++i)
                {
                    const hkInt8 type = graphData->m_variableInfos[i].m_type;
                    if (type < static_cast<hkInt8>(hkbBehaviorGraphData::VARIABLE_TYPE_POINTER))
                        current->pData[i] = initial->pData[i];
                    else if (type > static_cast<hkInt8>(hkbBehaviorGraphData::VARIABLE_TYPE_POINTER))
                        current->pQuadValues[current->pData[i]] = initial->pQuadValues[initial->pData[i]];
                }
            }
        }
    }
    BSFixedString loadedVarName(NoMoreVariablesNameSC);
    unsigned char bisWordVar = 1;
    arReadFrom.ReadString(loadedVarName);
    while (loadedVarName.pData != NoMoreVariablesNameSC.pData)
    {
        arReadFrom.ReadFlag(bisWordVar);
        if (bisWordVar)
        {
            int ireadInfo = 0;
            arReadFrom.ReadInt(ireadInfo);
            int val = ireadInfo;
            hkbVariableValueSet* pVarSet = GetCurrentVariableSetFromGraph(sphkbBehaviorGraph);
            if (pVarSet)
            {
                int iVarIdx;
                if (pProjectDBData->mNameToVariableID.GetAt(loadedVarName, iVarIdx))
                {
                    if (iVarIdx >= 0 && iVarIdx < pVarSet->iCount)
                        pVarSet->pData[iVarIdx] = val;
                }
            }
        }
        else
        {
            __declspec(align(16)) SavedHavokVectorData vecRead;
            arReadFrom.ReadVector(&vecRead);
            hkbVariableValueSet* pVarSet = GetCurrentVariableSetFromGraph(sphkbBehaviorGraph);
            if (pVarSet)
            {
                int iVarIdx;
                if (pProjectDBData->mNameToVariableID.GetAt(loadedVarName, iVarIdx))
                    pVarSet->pQuadValues[pVarSet->pData[iVarIdx]] = _mm_load_ps(vecRead.v);
            }
        }
        arReadFrom.ReadString(loadedVarName);
    }

    // 4. eventDrivenModifierData + activeTransitionInfoA
    unsigned uinumEDMInfos = 0;
    arReadFrom.ReadCount(uinumEDMInfos);
    TableHolderT<BSTScatterTableBase_dtor_BSFixedString_bool_BSTScatterTableScrapAllocator> eventDrivenModifierData;
    BSTScatterTableBase_ctor_BSFixedString_bool_BSTScatterTableScrapAllocator_uint(&eventDrivenModifierData.t, uinumEDMInfos);
    ReadNodeData_bool(&arReadFrom, &eventDrivenModifierData, uinumEDMInfos);

    unsigned uinumActiveTransitionInfos = 0;
    arReadFrom.ReadCount(uinumActiveTransitionInfos);
    StringRecordArray activeTransitionInfoA(uinumActiveTransitionInfos, uinumActiveTransitionInfos);
    for (unsigned i = 0; i < uinumActiveTransitionInfos; ++i)
    {
        arReadFrom.ReadString(activeTransitionInfoA[i].StateMachineTransitionHeldName);
        arReadFrom.ReadHandle(activeTransitionInfoA[i].StateMachineTransitionHeldIdentifier);
        arReadFrom.ReadString(activeTransitionInfoA[i].FromStateName);
        arReadFrom.ReadHandle(activeTransitionInfoA[i].FromStateIdentifier);
        arReadFrom.ReadString(activeTransitionInfoA[i].ToStateName);
        arReadFrom.ReadHandle(activeTransitionInfoA[i].ToStateIdentifier);
        arReadFrom.ReadFloat(activeTransitionInfoA[i].TimeInTransition);
        arReadFrom.ReadInt(activeTransitionInfoA[i].iToStateID);
        arReadFrom.ReadU16(reinterpret_cast<unsigned __int16&>(activeTransitionInfoA[i].sStateMachineTransitionHeldID));
        arReadFrom.ReadU16(reinterpret_cast<unsigned __int16&>(activeTransitionInfoA[i].sFromStateIndex));
        arReadFrom.ReadShort(reinterpret_cast<short&>(activeTransitionInfoA[i].usTransitionIndex));
        arReadFrom.ReadString(activeTransitionInfoA[i].EventName);
        arReadFrom.ReadFlag(activeTransitionInfoA[i].bGlobalTransition);
        arReadFrom.ReadFlag(activeTransitionInfoA[i].bApplySelfTransition);
    }

    // 5. intervalTransitionInfoA + timerModifierData
    unsigned uinumIntervalTransitionInfos = 0;
    arReadFrom.ReadCount(uinumIntervalTransitionInfos);
    LoadedRecords<SavedIntervalTransitionInfo> intervalTransitionInfoA(uinumIntervalTransitionInfos, uinumIntervalTransitionInfos);
    for (unsigned i = 0; i < uinumIntervalTransitionInfos; ++i)
    {
        arReadFrom.ReadString(intervalTransitionInfoA[i].ToStateName);
        arReadFrom.ReadString(intervalTransitionInfoA[i].EventName);
        arReadFrom.ReadFlag(intervalTransitionInfoA[i].bWildcardTransition);
        arReadFrom.ReadFlag(intervalTransitionInfoA[i].bInsideInitiateInterval);
        arReadFrom.ReadFlag(intervalTransitionInfoA[i].bInsideTriggerInterval);
    }

    unsigned uinumTMInfos = 0;
    arReadFrom.ReadCount(uinumTMInfos);
    TableHolderT<BSTScatterTableBase_dtor_BSFixedString_float_BSTScatterTableScrapAllocator> timerModifierData;
    BSTScatterTableBase_ctor_BSFixedString_float(&timerModifierData.t, uinumTMInfos);
    ReadNodeData_float(&arReadFrom, &timerModifierData, uinumTMInfos);

    // 6. five inline-materialized scrap tables
    LamHolder lookAtModifierData;
    materializeTable<8, 0x60, 0x58>(lookAtModifierData.t, BSTScatterTableKernel_deadbeef_SavedLookAtModifierData);
    TableHolderT<BSTScatterTableBase_dtor_BSFixedString_float_BSTScatterTableScrapAllocator> limbIKModifierData;
    materializeTable<8, 0x18, 0x10>(limbIKModifierData.t, BSTScatterTableKernel_deadbeef_BSFixedString_float_BSTScatterTableScrapAllocator);
    TableHolderT<BSTScatterTableBase_dtor_BSFixedString_bool_BSTScatterTableScrapAllocator> passByTargetTriggerModifierData;
    materializeEmptyTable(passByTargetTriggerModifierData.t, BSTScatterTableKernel_deadbeef_BSFixedString_bool_BSTScatterTableScrapAllocator);
    TableHolderT<BSTScatterTableBase_dtor_SavedTweenerModifierData> tweenerModifierData;
    materializeTable<8, 0x78, 0x70>(tweenerModifierData.t, BSTScatterTableKernel_deadbeef_SavedTweenerModifierData);
    TableHolderT<BSTScatterTableBase_dtor_SavedDirectAtModifierData> directAtModifierData;
    materializeTable<8, 0x98, 0x90>(directAtModifierData.t, BSTScatterTableKernel_deadbeef_SavedDirectAtModifierData);

    // 7. limbIKModifierData + lookAtModifierData
    unsigned uinumLIKMInfos = 0;
    arReadFrom.ReadCount(uinumLIKMInfos);
    ReadNodeData_float(&arReadFrom, &limbIKModifierData, uinumLIKMInfos);

    unsigned uinumLAMInfos = 0;
    arReadFrom.ReadCount(uinumLAMInfos);
    {
        BSFixedString readLAMName;
        for (unsigned i = 0; i < uinumLAMInfos; ++i)
        {
            arReadFrom.ReadString(readLAMName);
            SavedLookAtModifierData loadedLookAtModifierData;
            SavedLookAtModifierData testData;
            arReadFrom.ReadFlag(loadedLookAtModifierData.b0);
            arReadFrom.ReadFlag(loadedLookAtModifierData.b1);
            arReadFrom.ReadFlag(loadedLookAtModifierData.b2);
            arReadFrom.ReadFloat(loadedLookAtModifierData.weight);
            arReadFrom.ReadFlag(loadedLookAtModifierData.reuseTarget);
            unsigned uinumBones = 0;
            unsigned uinumEyeBones = 0;
            arReadFrom.ReadCount(uinumBones);
            arReadFrom.ReadCount(uinumEyeBones);
            BSTArray_SetSize_BShkbUtils(&loadedLookAtModifierData.eyeBones, uinumBones);
            for (unsigned j = 0; j < uinumBones; ++j)
                ReadSavedLookAtModifierBoneData(&arReadFrom, static_cast<SavedLookAtModifierBoneData*>(loadedLookAtModifierData.eyeBones.data) + j);
            BSTArray_SetSize_BShkbUtils(&loadedLookAtModifierData.bones, uinumEyeBones);
            for (unsigned j = 0; j < uinumEyeBones; ++j)
                ReadSavedLookAtModifierBoneData(&arReadFrom, static_cast<SavedLookAtModifierBoneData*>(loadedLookAtModifierData.bones.data) + j);
            BSTLAMEntry* pPrev = FindScrapEntry<BSTLAMEntry>(lookAtModifierData.t, readLAMName);
            if (pPrev)
            {
                testData.b0 = pPrev->value.b0;
                testData.b1 = pPrev->value.b1;
                testData.b2 = pPrev->value.b2;
                testData.weight = pPrev->value.weight;
                testData.reuseTarget = pPrev->value.reuseTarget;
                BSTArray_CopyTo_BShkbUtils(&pPrev->value.eyeBones, &testData.eyeBones);
                BSTArray_CopyTo_BShkbUtils(&pPrev->value.bones, &testData.bones);
            }
            unsigned uiCRC2 = HashKey(readLAMName);
            NoOpPreviousValueFunctor noOp;
            while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_3(&lookAtModifierData.t, lookAtModifierData.entries(), uiCRC2, &readLAMName, &loadedLookAtModifierData, &noOp))
                BSTScatterTableBase_Rehash_SavedLookAtModifierData(&lookAtModifierData.t);
        }
    }

    // 8. passByTargetTriggerModifierData + tweenerModifierData
    unsigned uinumPBTTMInfos = 0;
    arReadFrom.ReadCount(uinumPBTTMInfos);
    ReadNodeData_bool(&arReadFrom, &passByTargetTriggerModifierData, uinumPBTTMInfos);

    unsigned uinumTwMInfos = 0;
    arReadFrom.ReadCount(uinumTwMInfos);
    {
        SavedTweenerModifierData loadedTweenerModifierData;
        loadedTweenerModifierData.f0 = 0.0f;
        loadedTweenerModifierData.f1 = 0.0f;
        for (unsigned i = 0; i < uinumTwMInfos; ++i)
        {
            BSFixedString readTwMName;
            arReadFrom.ReadString(readTwMName);
            hkQsTransform currentTransform;
            if (arReadFrom.ReadByte() >= 0x2a)
                arReadFrom.ReadTransform(&currentTransform);
            else
                currentTransform.setIdentity();
            memcpy_s(&loadedTweenerModifierData.currentTransform, sizeof(SavedHavokQsTransformData), &currentTransform, sizeof(hkQsTransform));
            hkQsTransform startTransform;
            arReadFrom.ReadTransform(&startTransform);
            memcpy_s(&loadedTweenerModifierData.startTransform, sizeof(SavedHavokQsTransformData), &startTransform, sizeof(hkQsTransform));
            arReadFrom.ReadFloat(loadedTweenerModifierData.f0);
            arReadFrom.ReadFloat(loadedTweenerModifierData.f1);
            unsigned uiCRC1 = HashKey(readTwMName);
            SavedTweenerModifierData testData;
            BSTScatterTableKernel_GetAt_SavedTweenerModifierData(&tweenerModifierData.t, tweenerModifierData.entries(), uiCRC1, &readTwMName, &testData);
            unsigned uiCRC2 = HashKey(readTwMName);
            NoOpPreviousValueFunctor noOp;
            while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_8(&tweenerModifierData.t, tweenerModifierData.entries(), uiCRC2, &readTwMName, &loadedTweenerModifierData, &noOp))
                BSTScatterTableBase_Rehash_SavedTweenerModifierData(&tweenerModifierData.t);
        }
    }

    // 9. syncClipGeneratorData
    TableHolderT<BSTScatterTableBase_dtor_SavedSyncClipGenData> syncClipGeneratorData;
    BSTScatterTableBase_ctor_SavedSyncClipGenData(&syncClipGeneratorData.t, 2);
    unsigned uinumSyncClipInfos = 0;
    arReadFrom.ReadCount(uinumSyncClipInfos);
    {
        SavedSyncClipGenData loadedSyncClipGenData;
        loadedSyncClipGenData.f0 = 0.0f;
        loadedSyncClipGenData.b0 = 0;
        loadedSyncClipGenData.b1 = 0;
        for (unsigned i = 0; i < uinumSyncClipInfos; ++i)
        {
            BSFixedString readSyncClipGenName;
            arReadFrom.ReadString(readSyncClipGenName);
            hkQsTransform tempTransf;
            arReadFrom.ReadTransform(&tempTransf);
            memcpy_s(&loadedSyncClipGenData.t0, sizeof(SavedHavokQsTransformData), &tempTransf, sizeof(SavedHavokQsTransformData));
            arReadFrom.ReadTransform(&tempTransf);
            memcpy_s(&loadedSyncClipGenData.t1, sizeof(SavedHavokQsTransformData), &tempTransf, sizeof(SavedHavokQsTransformData));
            arReadFrom.ReadTransform(&tempTransf);
            memcpy_s(&loadedSyncClipGenData.t2, sizeof(SavedHavokQsTransformData), &tempTransf, sizeof(SavedHavokQsTransformData));
            arReadFrom.ReadFloat(loadedSyncClipGenData.f0);
            arReadFrom.ReadFlag(loadedSyncClipGenData.b0);
            arReadFrom.ReadFlag(loadedSyncClipGenData.b1);
            unsigned uiCRC1 = HashKey(readSyncClipGenName);
            SavedSyncClipGenData testData;
            BSTScatterTableKernel_GetAt_SavedSyncClipGenData(&syncClipGeneratorData.t, syncClipGeneratorData.entries(), uiCRC1, &readSyncClipGenName, &testData);
            unsigned uiCRC2 = HashKey(readSyncClipGenName);
            NoOpPreviousValueFunctor noOp;
            while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_7(&syncClipGeneratorData.t, syncClipGeneratorData.entries(), uiCRC2, &readSyncClipGenName, &loadedSyncClipGenData, &noOp))
                BSTScatterTableBase_Rehash_SavedSyncClipGenData(&syncClipGeneratorData.t);
        }
    }

    // 10. queued events
    unsigned uinumQueuedEvents = 0;
    arReadFrom.ReadCount(uinumQueuedEvents);
    hkbEventQueue tempQueue = { nullptr, 0, 0, 0, 0 };
    if (uinumQueuedEvents > 0)
    {
        BSFixedString eventName;
        BSFixedString eventPayload;
        for (unsigned i = 0; i < uinumQueuedEvents; ++i)
        {
            arReadFrom.ReadString(eventName);
            arReadFrom.ReadString(eventPayload);
            ProjectDBData* pDB = pProjectDBData;
            if (!pDB)
                continue;
            int loadedEventID;
            if (!pDB->mNameToEventID.GetAt(eventName, loadedEventID))
                continue;
            hkbStringEventPayload* pPayload = nullptr;
            if (eventPayload.QLength())
            {
                pPayload = new hkbStringEventPayload;
                pPayload->m_data = eventPayload.QString();
                hkbEventPayload* pBase = pPayload;
                BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Add(&LoadedEventPayloadA, &pBase);
                if (pPayload)
                    pPayload->removeReference();
            }
            hkbEvent event;
            event.type = static_cast<unsigned>(loadedEventID);
            event.payload = pPayload;
            event.next = nullptr;
            hkQueue_hkbEvent_enqueue(&tempQueue, event);
        }
    }

    // 11. poseMatchingGeneratorData
    TableHolderT<BSTScatterTableBase_dtor_SavedPoseMatchingGenData> poseMatchingGeneratorData;
    BSTScatterTableBase_ctor_SavedPoseMatchingGenData(&poseMatchingGeneratorData.t, 2);
    unsigned uinumPoseMatchingGenerators = 0;
    arReadFrom.ReadCount(uinumPoseMatchingGenerators);
    {
        SavedPoseMatchingGenData poseMatchingGenData;
        poseMatchingGenData.i1 = -1;
        poseMatchingGenData.i2 = -1;
        poseMatchingGenData.f0 = 0.0f;
        poseMatchingGenData.f1 = 0.0f;
        poseMatchingGenData.u = 0;
        poseMatchingGenData.b = 0;
        for (unsigned i = 0; i < uinumPoseMatchingGenerators; ++i)
        {
            BSFixedString readPoseMatchingGenName;
            arReadFrom.ReadString(readPoseMatchingGenName);
            arReadFrom.ReadU16(poseMatchingGenData.u);
            arReadFrom.ReadInt(poseMatchingGenData.i2);
            arReadFrom.ReadInt(poseMatchingGenData.i1);
            arReadFrom.ReadFloat(poseMatchingGenData.f1);
            arReadFrom.ReadFlag(poseMatchingGenData.b);
            arReadFrom.ReadFloat(poseMatchingGenData.f0);
            SavedPoseMatchingGenData oldPM;
            BSTPMEntry* pFound = FindScrapEntry<BSTPMEntry>(poseMatchingGeneratorData.t, readPoseMatchingGenName);
            if (pFound)
                oldPM = pFound->value;
            unsigned uiCRC = HashKey(readPoseMatchingGenName);
            NoOpPreviousValueFunctor noOp;
            while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_5(&poseMatchingGeneratorData.t, poseMatchingGeneratorData.entries(), uiCRC, &readPoseMatchingGenName, &poseMatchingGenData, &noOp))
                BSTScatterTableBase_Rehash_SavedPoseMatchingGenData(&poseMatchingGeneratorData.t);
        }
    }

    // 12. directAtModifierData
    unsigned uinumDAMInfos = 0;
    arReadFrom.ReadCount(uinumDAMInfos);
    {
        SavedDirectAtModifierData loadedDirectAtModifierData;
        for (unsigned i = 0; i < uinumDAMInfos; ++i)
        {
            BSFixedString readDAMName;
            arReadFrom.ReadString(readDAMName);
            loadedDirectAtModifierData.b0 = 0;
            loadedDirectAtModifierData.f1 = 0.0f;
            loadedDirectAtModifierData.f2 = 0.0f;
            loadedDirectAtModifierData.b3 = 0;
            loadedDirectAtModifierData.f4 = 0.0f;
            loadedDirectAtModifierData.b5 = 0;
            arReadFrom.ReadFlag(loadedDirectAtModifierData.b0);
            arReadFrom.ReadFloat(loadedDirectAtModifierData.f1);
            arReadFrom.ReadFloat(loadedDirectAtModifierData.f2);
            arReadFrom.ReadFlag(loadedDirectAtModifierData.b3);
            arReadFrom.ReadFloat(loadedDirectAtModifierData.f4);
            hkQsTransform tempTransf0;
            arReadFrom.ReadTransform(&tempTransf0);
            memcpy_s(&loadedDirectAtModifierData.t0, sizeof(SavedHavokQsTransformData), &tempTransf0, sizeof(SavedHavokQsTransformData));
            hkQsTransform tempTransf1;
            arReadFrom.ReadTransform(&tempTransf1);
            memcpy_s(&loadedDirectAtModifierData.t1, sizeof(SavedHavokQsTransformData), &tempTransf1, sizeof(SavedHavokQsTransformData));
            hkVector4 vecRead;
            arReadFrom.ReadVector(&vecRead);
            memcpy_s(&loadedDirectAtModifierData.v0, sizeof(SavedHavokVectorData), &vecRead, sizeof(SavedHavokVectorData));
            if (arReadFrom.ReadByte() >= 0x2b)
                arReadFrom.ReadFlag(loadedDirectAtModifierData.b5);
            unsigned uiCRC1 = HashKey(readDAMName);
            SavedDirectAtModifierData oldDAM;
            BSTScatterTableKernel_GetAt_SavedDirectAtModifierData(&directAtModifierData.t, directAtModifierData.entries(), uiCRC1, &readDAMName, &oldDAM);
            unsigned uiCRC2 = HashKey(readDAMName);
            NoOpPreviousValueFunctor noOp;
            while (!BSTScatterTableKernel_SetAt_SavedDirectAtModifierData(&directAtModifierData.t, directAtModifierData.entries(), uiCRC2, &readDAMName, &loadedDirectAtModifierData, &noOp))
                BSTScatterTableBase_Rehash_SavedDirectAtModifierData(&directAtModifierData.t);
        }
    }

    // 13. layerGeneratorData
    unsigned numLayerGeneratorInfos = 0;
    if (arReadFrom.ReadByte() >= 0x27)
        arReadFrom.ReadCount(numLayerGeneratorInfos);
    TableHolderT<BSTScatterTableBase_dtor_SavedLayerGeneratorData> layerGeneratorData;
    BSTDefaultScrapScatterTable_ctor_SavedLayerGeneratorData(&layerGeneratorData.t);
    for (unsigned i = 0; i < numLayerGeneratorInfos; ++i)
    {
        BSFixedString layerGeneratorName;
        arReadFrom.ReadString(layerGeneratorName);
        SavedLayerGeneratorData layerGenInfo;
        layerGenInfo.u1 = 0;
        layerGenInfo.u2 = 0;
        arReadFrom.ReadCount(layerGenInfo.u1);
        arReadFrom.ReadCount(layerGenInfo.u2);
        unsigned uiCRC = HashKey(layerGeneratorName);
        NoOpPreviousValueFunctor noOp;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_2(&layerGeneratorData.t, layerGeneratorData.entries(), uiCRC, &layerGeneratorName, &layerGenInfo, &noOp))
            BSTScatterTableBase_Rehash_SavedLayerGeneratorData(&layerGeneratorData.t);
    }

    // 14. layerDataA
    unsigned numLayerInfos = 0;
    if (arReadFrom.ReadByte() >= 0x27)
        arReadFrom.ReadCount(numLayerInfos);
    LoadedRecords<SavedLayerData> layerDataA(numLayerInfos);
    for (unsigned i = 0; i < numLayerInfos; ++i)
    {
        SavedLayerData layerInfo;
        arReadFrom.ReadString(layerInfo.sName);
        arReadFrom.ReadFloat(layerInfo.fWeight);
        arReadFrom.ReadU8(layerInfo.bFlag);
        layerDataA.Add(layerInfo);
    }

    // 15. limbCycleDataA
    unsigned numLimbCycleModifiers = 0;
    arReadFrom.ReadCount(numLimbCycleModifiers);
    TableHolderT<BSTScatterTableBase_dtor_BSFixedString_short_BSTScatterTableScrapAllocator> limbCycleDataA;
    BSTScatterTableBase_ctor_BSFixedString_short(&limbCycleDataA.t, numLimbCycleModifiers);
    for (unsigned i = 0; i < numLimbCycleModifiers; ++i)
    {
        BSFixedString limbCycleModifierName;
        arReadFrom.ReadString(limbCycleModifierName);
        unsigned __int16 itemp = 0;
        arReadFrom.ReadU16(itemp);
        unsigned uiCRC = HashKey(limbCycleModifierName);
        NoOpPreviousValueFunctor noOp;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_short_BShkbAnimationGraph(&limbCycleDataA.t, limbCycleDataA.entries(), uiCRC, &limbCycleModifierName, &itemp, &noOp))
            BSTScatterTableBase_Rehash_BSFixedString_short_BSTScatterTableScrapAllocator(&limbCycleDataA.t);
    }

    // 16. manualSelectorGeneratorDataA
    unsigned numManualSelectorGenerators = 0;
    arReadFrom.ReadCount(numManualSelectorGenerators);
    TableHolderT<BSTScatterTableBase_dtor_SavedManualSelectorGeneratorData> manualSelectorGeneratorDataA;
    BSTScatterTableBase_ctor_SavedManualSelectorGeneratorData(&manualSelectorGeneratorDataA.t, numManualSelectorGenerators);
    for (unsigned i = 0; i < numManualSelectorGenerators; ++i)
    {
        BSFixedString manualSelectorGeneratorName;
        arReadFrom.ReadString(manualSelectorGeneratorName);
        SavedManualSelectorGeneratorData data;
        arReadFrom.ReadShort(data.s2);
        arReadFrom.ReadShort(data.s3);
        arReadFrom.ReadString(data.s0);
        arReadFrom.ReadU16(reinterpret_cast<unsigned __int16&>(data.s1));
        unsigned uiCRC = HashKey(manualSelectorGeneratorName);
        NoOpPreviousValueFunctor noOp;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_4(&manualSelectorGeneratorDataA.t, manualSelectorGeneratorDataA.entries(), uiCRC, &manualSelectorGeneratorName, &data, &noOp))
            BSTScatterTableBase_Rehash_SavedManualSelectorGeneratorData(&manualSelectorGeneratorDataA.t);
    }

    // 17. DataToLoad assembly + RestoreSaveInformation + Update/Generate
    if (sphkbBehaviorGraph && sphkbBehaviorGraph->m_isActive && GetEventMap())
    {
        DataToLoad loadData;
        loadData.rStateMachineData = &stateMachineInfo;
        loadData.rClipData = &clipDatas;
        loadData.rSequenceData = &sequenceDatas;
        loadData.rEventDrivenModifierData = &eventDrivenModifierData;
        loadData.rActiveTransitionDataA = &activeTransitionInfoA;
        loadData.rIntervalTransitionDataA = &intervalTransitionInfoA;
        loadData.rTimerModifierData = &timerModifierData;
        loadData.rLimbIKModifierData = &limbIKModifierData;
        loadData.rLookAtModifierData = &lookAtModifierData;
        loadData.rPassByTargetTriggerModifierData = &passByTargetTriggerModifierData;
        loadData.rTweenerModifierData = &tweenerModifierData;
        loadData.rSyncClipGeneratorData = &syncClipGeneratorData;
        loadData.rPoseMatchGeneratorData = &poseMatchingGeneratorData;
        loadData.rDirectAtModifierData = &directAtModifierData;
        loadData.rLayerGeneratorData = &layerGeneratorData;
        loadData.rLayerData = &layerDataA;
        loadData.rLimbCycleData = &limbCycleDataA;
        loadData.rManualSelectorData = &manualSelectorGeneratorDataA;
        unsigned char bLastChar = arReadFrom.ReadByte();
        BShkbUtils::RestoreSaveInformation(CharacterInstance, loadData,
            *reinterpret_cast<const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>*>(GetEventMap()), bLastChar);
        hkbPhysicsInterface* physics = pPhysicsWorld ? pPhysicsWorld->spBehaviorInterface.val() : nullptr;
        hkbContext context(&CharacterInstance, physics, nullptr);
        hkbBehaviorGraph* pGraph = sphkbBehaviorGraph;
        if (pGraph->m_updateActiveNodes)
        {
            pGraph->updateActiveNodes(context, 0);
            pGraph->updateSyncOnActiveNodes(context);
        }
        BSAnimationUpdateData updateData;
        updateData.b1a = 1;
        UpdateImpl(updateData);
        if (hkbEventQueue* pEventQueue = CharacterInstance.m_eventQueue)
        {
            pEventQueue->head = 0;
            pEventQueue->tail = 0;
            pEventQueue->count = 0;
        }
        GenerateImpl(0);
    }
    else
    {
        if (hkbEventQueue* pEventQueue = CharacterInstance.m_eventQueue)
        {
            pEventQueue->head = 0;
            pEventQueue->tail = 0;
            pEventQueue->count = 0;
        }
    }

    // 18. Output resets + teardown
    if (pOutput)
        ResetWorldFromModel(pOutput);
    if (pLastOutput)
        ResetWorldFromModel(pLastOutput);
    if (!uinumTwMInfos && CharacterInstance.m_generatorOutput)
        ResetWorldFromModel(CharacterInstance.m_generatorOutput);

    bIsInLoad = false;
    ResetGeneratingInternals();
    if (CharacterInstance.m_eventQueue && tempQueue.count)
        CharacterInstance.m_eventQueue->enqueueAll(tempQueue);

    return true;
}
}   // namespace ns_BShkbAnimationGraph_LoadImpl
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1416268c0  bsanimation/BShkbAnimationGraph.cpp:3020
namespace ns_BShkbAnimationGraph_DeactivateImpl {
// The per-thread script-operation flag this routine raises (TLS offset 0x9c0).
extern "C" __declspec(thread) uint32_t etMemContextS;

// Saves the thread flag on construction and restores it on destruction.
struct TlsGuard
{
    uint32_t m_uiSaved;
    TlsGuard(uint32_t uiValue) : m_uiSaved(etMemContextS) { etMemContextS = uiValue; }
    ~TlsGuard() { etMemContextS = m_uiSaved; }
};

// The context constructor writes its final pointer at offset 0x58.
struct hkbContext
{
#ifdef __clang__
    alignas(8) uint8_t m_auBytes[0x60];
#else
    uint8_t m_auBytes[0x58];
#endif
};
#ifdef __clang__
static_assert(sizeof(hkbContext) == 0x60, "Havok deactivation context");
#endif

// The handler stored at owner+0x378; only its slot 0x50 and flag byte are used.
// src: reasoned name
struct hkbBehaviorGraph
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50(hkbContext* pStack);   // +0x50
    uint8_t m_auGap08[0x1aa - 8];
    uint8_t m_isActive;                      // +0x1aa
};

// The extra object stored at owner+0x3b8.  src: reasoned name
struct bhkWorld
{
    uint8_t m_auGap00[0x30];
    hkbnpPhysicsInterface*   spBehaviorInterface;   // +0x30
};

// The script owner.  src: reasoned name
struct BShkbAnimationGraph
{
    uint8_t  m_auGap000[0x1c8];
    uint8_t  m_object1c8[0x378 - 0x1c8];   // +0x1c8
    hkbBehaviorGraph* sphkbBehaviorGraph;                // +0x378
    uint8_t  m_auGap380[0x3b8 - 0x380];
    bhkWorld*   pPhysicsWorld;                  // +0x3b8
    bool DeactivateImpl(void* pArg);
};

extern "C" void BShkbAnimationGraph_ResetGeneratingInternals(BShkbAnimationGraph* self);
extern "C" void hkbContext_ctor_hkbCharacter(hkbContext* pStack, void* pSource, void* pObject, uint32_t uiFlags);
extern "C" void hkbContext_dtor(hkbContext* pStack);
extern "C" void BShkbAnimationGraph_UseContextEventQueue(BShkbAnimationGraph* self, hkbContext* pStack, void* pArg);

// Runs the pending script call through the handler, guarded by the thread flag.
// src: reasoned name
bool BShkbAnimationGraph::DeactivateImpl(void* apEventQueue)
{
    TlsGuard guard(0x73);

    if (sphkbBehaviorGraph != 0 && sphkbBehaviorGraph->m_isActive != 0)
    {
        BShkbAnimationGraph_ResetGeneratingInternals(this);

        bhkWorld* pExtra = pPhysicsWorld;
        void* pObject = pExtra != 0 ? pExtra->spBehaviorInterface : 0;

        hkbContext context;
        hkbContext_ctor_hkbCharacter(&context, m_object1c8, pObject, 0);

        sphkbBehaviorGraph->v50(&context);
        BShkbAnimationGraph_UseContextEventQueue(this, &context, apEventQueue);
        hkbContext_dtor(&context);
    }

    return true;
}
}   // namespace ns_BShkbAnimationGraph_DeactivateImpl

// @f4 0x141626c80  bsanimation/BShkbAnimationGraph.cpp:3676
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_BShkbAnimationGraph_AddRagdollToPhysicsWorldImpl {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyId {
  int value;
};
class hkbPhysicsInterface;
class hkbCharacter;
class hkbContext {
public:
  hkbContext(hkbCharacter *, hkbPhysicsInterface *, hkbAttachmentManager *);
  ~hkbContext();
  hkbPhysicsInterface *getPhysicsInterface() const;
  void *contextData[12];
};
class hkaSkeleton;
class hkbRagdollInterface : public hkReferencedObject {
public:
  virtual bool isInWorld() const = 0;
  virtual hkbRagdollInterface *clone() const = 0;
  virtual void scaleBy(float) = 0;
  virtual hkReferencedObject *getRigidBodyOfBone(int) const = 0;
  virtual hkReferencedObject *getConstraintOfBone(int) const = 0;
  virtual void updateConstraints() = 0;
  virtual const hkaSkeleton *getSkeleton() const = 0;
  virtual void setSkeleton(hkaSkeleton *) = 0;
  virtual void getPoseWorldSpace(hkQsTransformf *) const = 0;
  virtual void setPoseWorldSpace(const hkQsTransformf *) = 0;
  virtual void addToWorld(hkbPhysicsInterface *) const = 0;
  virtual void removeFromWorld() const = 0;
  virtual bool isRigidBodyDisabled(hkReferencedObject *) const = 0;
  virtual void setRigidBodyDisabled(hkReferencedObject *, bool) = 0;
  virtual bool isAnyRigidBodyDisabled() const = 0;
  virtual bool isBoneDisabled(int) const = 0;
  virtual hkResult addRagdollToWorld(hkbPhysicsInterface *) = 0;
};
class hknpRagdoll {
public:
  char systemData[0x20];
  hkArray<hknpBodyId> m_bodyIds;
};
class hkbnpRagdollInterface : public hkbRagdollInterface {
public:
  char interfaceData[8];
  hknpRagdoll *m_ragdoll;

  void setAddedToWorld(bool);
};
class hkbCharacter {
public:
  char characterData[0x48];
  hkbRagdollInterface *m_ragdollInterface;
  char behaviorState[0x88];
};
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    unsigned char m_flags, m_type;
  };
  struct Tracks {
    int masterHeader[4];
    TrackHeader headers[3];
  };
  Tracks *m_tracks;
};
class ScopedReadAccess {
  hknpThreadSafetyCheck *check;

public:
  ScopedReadAccess(hknpThreadSafetyCheck &checker) : check(&checker) {
    check->acquireReadAccess();
  }
  ~ScopedReadAccess() { check->releaseReadAccess(); }
};
class hknpWorld {
public:
  char worldHeader[0x20];
  hknpBody *m_bodies;
  char worldData[0x690 - 0x28];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  void getBodyVelocity(hknpBodyId, hkVector4f &, hkVector4f &) const;
  __forceinline const hknpBody &getBody(hknpBodyId id) {
    ScopedReadAccess reader(m_threadSafetyCheck);
    const hknpBody &body = m_bodies[id.value];

    return body;
  }
  __forceinline const hkTransformf &getBodyTransform(hknpBodyId id) {
    ScopedReadAccess reader(m_threadSafetyCheck);
    const hkTransformf &transform = getBody(id).m_transform;

    return transform;
  }
};
namespace hknpActivationBehavior {
enum Enum { ACTIVATE = 1 };
}
class hknpBSWorld : public hknpWorld {
public:
  void setBodyTransform(hknpBodyId, const hkTransformf &,
                        hknpActivationBehavior::Enum);
  void setBodyVelocity(hknpBodyId, const hkVector4f &, const hkVector4f &);
};

class bhkWorld {
public:
  char headerData[0x30];
  hkbPhysicsInterface *spBehaviorInterface;
  char worldLockData[0x28];
  hknpBSWorld *spWorldNP;
  bool IsBodyAdded(hknpBodyId) const;
};
namespace BSRagdollUtils {
hkbnpRagdollInterface *GetNPRagdollInterface(hkbRagdollInterface *);
}
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForWrite(hknpBSWorld const *self);
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const *self);
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const *self);

struct WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock(bhkWorld *owner) : mode(Write) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = owner ? owner->spWorldNP : 0;
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      mode = None;
      world = 0;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};

class BSIRagdollDriver {
public:
  virtual ~BSIRagdollDriver();
  virtual bool HasRagdollImpl() const = 0;
  virtual bool GetWroteTransformToCharacterImpl() const = 0;
  virtual bool AddRagdollToPhysicsWorldImpl() = 0;
  virtual bool RemoveRagdollFromPhysicsWorldImpl() = 0;
  virtual void SetPhysicsWorldImpl(bhkWorld *) = 0;
  virtual void ResetRagdollImpl() = 0;
  virtual void InitRagdollImpl() = 0;
};
class BShkbAnimationGraph : public BSIRagdollDriver {
  bool AddRagdollToPhysicsWorldImpl();
  void InitRagdollImpl();
  void ResetGeneratingInternals();
  char eventSources[0x1c0];
  hkbCharacter CharacterInstance;
  char animationData[0x390 - 0x2a0];
  hkbGeneratorOutput *pOutput;
  char generationState[0x20];
  bhkWorld *pPhysicsWorld;
};
struct BodyState {
  hkTransformf transform;
  hkVector4f linearVelocity, angularVelocity;
};

// src: PC_PDB_2019 0x141626c80
bool BShkbAnimationGraph::AddRagdollToPhysicsWorldImpl() {
  hkbnpRagdollInterface *ragdoll = BSRagdollUtils::GetNPRagdollInterface(
      CharacterInstance.m_ragdollInterface);
  if (pPhysicsWorld && ragdoll) {
    ResetGeneratingInternals();
    pOutput->m_tracks->headers[2].m_numData = 0;
    pOutput->m_tracks->headers[2].m_onFraction = 1.0f;
    hknpBSWorld *world = pPhysicsWorld->spWorldNP;
    WorldLock lock(pPhysicsWorld);
    if (!ragdoll->isInWorld()) {
      const hkArray<hknpBodyId> &bodies = ragdoll->m_ragdoll->m_bodyIds;
      int count = bodies.getSize();
      BodyState *saved = hkAllocateStack<BodyState>(count);
      bool added = false;
      int index = 0;
      BodyState *nextState = saved;
      for (const hknpBodyId *it = bodies.begin(), *end = bodies.end();
           it != end; ++it) {
        hknpBodyId id = *it;
        world->getBodyVelocity(id, saved[index].linearVelocity,
                               saved[index].angularVelocity);
        const hkTransformf &trans = world->getBodyTransform(id);
        nextState->transform.setRotation(trans.getRotation());
        nextState->transform.setTranslation(trans.getTranslation());
        ++nextState;
        ++index;
        added = added || pPhysicsWorld->IsBodyAdded(id);
      }
      InitRagdollImpl();
      index = 0;
      for (const hknpBodyId *it = bodies.begin(), *end = bodies.end();
           it != end; ++it) {
        hknpBodyId id = *it;
        const BodyState &state = saved[index];
        world->setBodyVelocity(id, state.linearVelocity, state.angularVelocity);
        world->setBodyTransform(id, state.transform,
                                hknpActivationBehavior::ACTIVATE);
        ++index;
      }
      if (!added) {
        hkbContext context(
            &CharacterInstance,
            pPhysicsWorld ? pPhysicsWorld->spBehaviorInterface : 0, 0);
        hkbRagdollInterface *iface = CharacterInstance.m_ragdollInterface;
        hkbPhysicsInterface *physics = context.getPhysicsInterface();
        iface->addRagdollToWorld(physics);
      } else
        ragdoll->setAddedToWorld(true);
      hkDeallocateStack(saved, count);
    }
  }
  return ragdoll && ragdoll->isInWorld();
}
}   // namespace ns_BShkbAnimationGraph_AddRagdollToPhysicsWorldImpl
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141627080  bsanimation/BShkbAnimationGraph.cpp:3745
#pragma push_macro("VSLOT")
namespace ns_BShkbAnimationGraph_RemoveRagdollFromPhysicsWorldImpl {
// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld
{
public:
    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

class bhkWorld
{
public:
    uint8_t pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->markForWrite();
    }

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Lock();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

#define VSLOT(n) virtual void VirtualSlot##n();

// stand-in: only the virtual slots used here
class hkbRagdollInterface
{
public:
    VSLOT(00) VSLOT(01) VSLOT(02) VSLOT(03)
    virtual bool isInWorld() const;     // slot 4 (+0x20)
    VSLOT(05) VSLOT(06) VSLOT(07) VSLOT(08) VSLOT(09)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14)
    virtual void removeFromWorld();     // slot 15 (+0x78)
};

class hkbnpRagdollInterface : public hkbRagdollInterface
{
};

namespace BSRagdollUtils
{
    hkbnpRagdollInterface* GetNPRagdollInterface(hkbRagdollInterface* apRagdollInterface);
}

// stand-in for hkbCharacter (only the members used here)
class hkbCharacter
{
public:
    uint8_t pad00[0x48];
    hkbRagdollInterface* m_ragdollInterface;   // 48
};

class BShkbAnimationGraph
{
public:
    VSLOT(00) VSLOT(01) VSLOT(02) VSLOT(03)
    virtual bool RemoveRagdollFromPhysicsWorldImpl();   // slot 4 (+0x20)
    VSLOT(05) VSLOT(06) VSLOT(07) VSLOT(08) VSLOT(09)
    VSLOT(10) VSLOT(11)
    virtual void VirtualSlot12(bool abEnable);          // slot 12 (+0x60)

    uint8_t pad008[0x1c8 - 0x8];
    hkbCharacter CharacterInstance;                     // 1C8
    uint8_t pad218[0x3b8 - 0x218];
    bhkWorld* pPhysicsWorld;                            // 3B8
};

// src: PC_PDB_2019 0x141627080
bool BShkbAnimationGraph::RemoveRagdollFromPhysicsWorldImpl()
{
    hkbnpRagdollInterface* pRagdoll = BSRagdollUtils::GetNPRagdollInterface(CharacterInstance.m_ragdollInterface);
    if (pPhysicsWorld && pRagdoll)
    {
        bhkWorldLock lock(pPhysicsWorld, bhkWorldLock::kWrite);
        if (CharacterInstance.m_ragdollInterface->isInWorld())
            CharacterInstance.m_ragdollInterface->removeFromWorld();
        VirtualSlot12(false);
    }
    return pRagdoll && !pRagdoll->isInWorld();
}
}   // namespace ns_BShkbAnimationGraph_RemoveRagdollFromPhysicsWorldImpl
#pragma pop_macro("VSLOT")

// @f4 0x1416271b0  bsanimation/BShkbAnimationGraph.cpp:3809
namespace ns_BShkbAnimationGraph_InitRagdollImpl {
// MemoryManager singleton storage (cbuffer, initialized data) and its init fence (uiinitFence, bss).
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// hkString::memCpy: the symbol map names this address hkString::memSet, but its body forwards to memcpy.
void hkString_memCpy(void* dst, const void* src, int n);

class hkbGeneratorOutput {
public:
    enum StandardTracks {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION = 1,
        TRACK_POSE = 2
    };

    struct TrackHeader {
        short m_capacity;          // 00
        short m_numData;           // 02
        short m_dataOffset;        // 04: byte offset of the track's data from the start of the Tracks block
        short m_elementSizeBytes;  // 06
        float m_onFraction;        // 08
        char m_flags;              // 0C
        char m_type;               // 0D
    };

    struct TrackMasterHeader {
        int m_numBytes;    // 00
        int m_numTracks;   // 04
        int m_unused08;    // 08
        int m_unused0C;    // 0C
    };

    struct Tracks {
        TrackMasterHeader m_masterHeader;   // 00
        TrackHeader m_trackHeaders[1];      // 10
    };

    hkbGeneratorOutput(Tracks* tracks) : m_tracks(tracks), m_deleteTracks(false) {}
    ~hkbGeneratorOutput() {
        if (m_deleteTracks) {
            hkDeallocate(m_tracks);
        }
    }

    bool isValid(int track) const {
        // a track counts as valid only while its header's flag bit 0x10 is clear
        return m_tracks->m_masterHeader.m_numTracks > track && !(m_tracks->m_trackHeaders[track].m_flags & 0x10);
    }
    void* getTrackData(int track) const {
        return reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[track].m_dataOffset;
    }

    // An hkQsTransformf is three vectors: translation, rotation, scale.
    const hkVector4f* getWorldFromModel() const { return static_cast<const hkVector4f*>(getTrackData(TRACK_WORLD_FROM_MODEL)); }
    hkVector4f* accessWorldFromModel() { return static_cast<hkVector4f*>(getTrackData(TRACK_WORLD_FROM_MODEL)); }
    int getNumPoseLocal() const { return isValid(TRACK_POSE) ? m_tracks->m_trackHeaders[TRACK_POSE].m_numData : 0; }
    const hkQsTransformf* getPoseLocal() const { return static_cast<const hkQsTransformf*>(getTrackData(TRACK_POSE)); }
    hkQsTransformf* accessPoseLocal() { return static_cast<hkQsTransformf*>(getTrackData(TRACK_POSE)); }

    Tracks* m_tracks;      // 00
    bool m_deleteTracks;   // 08
};

class hkbBehaviorGraph;
class hkbContext;

class hkbRagdollDriver {
public:
    void driveToPose(float deltaTime, const hkbContext& context, hkbGeneratorOutput& inOut);
};

// Only the members this unit touches are named; the rest are listed by offset.
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbProjectData;
class hkbAnimationBindingSet;
class hkbSpatialQueryInterface;
class hkbWorld;
class hkbEventQueue;
class hkbProjectAssetManager;
class hkbCharacter : public hkReferencedObject {
public:
    void* pUnknown10;                            // 10
    void* pUnknown18;                            // 18
    void* pUnknown20;                            // 20
    void* pUnknown28;                            // 28
    hkbGeneratorOutput* m_generatorOutput;       // 30
    void* pUnknown38;                            // 38
    hkbRagdollDriver* m_ragdollDriver;           // 40
    hkbRagdollInterface* pUnknown48;                            // 48
    hkbCharacterControllerDriver* pUnknown50;                            // 50
    hkbFootIkDriver* pUnknown58;                            // 58
    hkbHandIkDriver* pUnknown60;                            // 60
    hkbDockingDriver* pUnknown68;                            // 68
    hkReferencedObject* pUnknown70;                            // 70
    hkbCharacterSetup* m_setup;                  // 78
    hkbBehaviorGraph* pUnknown80;                            // 80
    hkbProjectData* pUnknown88;                            // 88
    hkbAnimationBindingSet* pUnknown90;                            // 90
    hkbSpatialQueryInterface* pUnknown98;                            // 98
    hkbWorld* pUnknownA0;                            // A0
    void* pUnknownA8;                            // A8
    void* pUnknownB0;                            // B0
    hkbEventQueue* pUnknownB8;                            // B8
    void* pUnknownC0;                            // C0
    hkbProjectAssetManager* pUnknownC8;                            // C8
    void* pUnknownD0;                            // D0
};

class hkbSyncVariableSetup;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbContext {
public:
    hkbContext(hkbCharacter* character, hkbPhysicsInterface* physicsInterface, hkbAttachmentManager* attachmentManager);
    ~hkbContext();

    hkbCharacter* pUnknown00;   // 00
    hkbBehaviorGraph* pUnknown08;   // 08
    hkbBehaviorGraph* pUnknown10;   // 10
    void* pUnknown18;   // 18
    hkbEventQueue* pUnknown20;   // 20
    hkbSharedEventQueue* pUnknown28;   // 28
    hkbGeneratorOutputListener* pUnknown30;   // 30
    hkbSyncVariableSetup* pUnknown38;   // 38
    void* pUnknown40;   // 40
    void* pUnknown48;   // 48
    hkbPhysicsInterface* pUnknown50;   // 50
    hkbAttachmentManager* pUnknown58;   // 58
};

class hkTaskQueue;
class bhkWorld {
public:
    void* pUnknown00;                         // 00
    void* pUnknown08;                         // 08
    hkTaskQueue* pUnknown10;                         // 10
    void* pUnknown18;                         // 18
    void* pUnknown20;                         // 20
    void* pUnknown28;                         // 28
    hkbPhysicsInterface* pPhysicsInterface;   // 30
};

class BShkbAutoScrapTracks;
class hkbBehaviorGraph;

// `anonymous namespace'::BShkbAutoScrapTracks::BShkbAutoScrapTracks. Declared noalias: it writes only the object it
// builds (and heap memory it allocates), so the caller keeps the built track pointer in a register.
__declspec(noalias) void BShkbAutoScrapTracks_ctor(BShkbAutoScrapTracks* tracks, hkbCharacter* character, hkbBehaviorGraph* behaviorGraph,
                   hkbGeneratorOutput::Tracks* externalBuffer);

// A track buffer on the scrap heap for the character's graph (or an external buffer, which it does not free).
class BShkbAutoScrapTracks {
public:
    // The out-of-line constructor (anonymous namespace, so called by placeholder).
    BShkbAutoScrapTracks(hkbCharacter* character, hkbBehaviorGraph* behaviorGraph, hkbGeneratorOutput::Tracks* externalBuffer) {
        BShkbAutoScrapTracks_ctor(this, character, behaviorGraph, externalBuffer);
    }
    ~BShkbAutoScrapTracks() {
        if (!bExternalBuffer) {
            MemoryManager::GetSingleton().GetThreadScrapHeap()->Deallocate(pTracks);
        }
    }

    hkbGeneratorOutput::Tracks* pTracks;   // 00
    bool bExternalBuffer;                  // 08
};


template <class T, unsigned int N>
class BSTSmallArray {
public:
    unsigned int uiCapacity;   // 00: the high bit marks the inline storage
    union {
        T* pHeap;                                     // 08
        __declspec(align(8)) char LocalBuffer[sizeof(T) * N];   // 08: inline storage for N elements
    };
    unsigned int uiSize;
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};




class BSIRagdollDriver {
public:
    virtual ~BSIRagdollDriver();                       // 00
    virtual void VirtualSlot01();                      // 01
    virtual void VirtualSlot02();                      // 02
    virtual bool AddRagdollToPhysicsWorldImpl() = 0;   // 03
    virtual bool RemoveRagdollFromPhysicsWorldImpl() = 0;   // 04
    virtual void VirtualSlot05();                      // 05
    virtual void VirtualSlot06() = 0;                  // 06: unnamed; the graph's override resets the ragdoll driver
    virtual void InitRagdollImpl() = 0;                // 07
};

class BSActiveGraphIfInactiveEvent;
class BSTransformDeltaEvent;
namespace BShkbHkxDB {
class ProjectDBData;
}

// src: PC_PDB_2019 (layout)
class BShkbAnimationGraph : public BSIRagdollDriver,
                            public BSIntrusiveRefCounted,
                            public BSTEventSource<BSActiveGraphIfInactiveEvent>,
                            public BSTEventSource<BSAnimationGraphEvent>,
                            public BSTEventSource<BSMovementDataChangedEvent>,
                            public BSTEventSource<BSSubGraphActivationUpdate>,
                            public BSTEventSource<BSTransformDeltaEvent> {
public:
    struct PushediStateInfo {
        int iUnknown00;
        int iUnknown04;
        void* pUnknown08;
    };
    struct PushedSpeedContourInfo {
        void* pUnknown00;
        void* pUnknown08;
        void* pUnknown10;
    };

private:
    virtual bool AddRagdollToPhysicsWorldImpl();
    virtual bool RemoveRagdollFromPhysicsWorldImpl();
    virtual void VirtualSlot06();
    virtual void InitRagdollImpl();

public:
    hkbCharacter CharacterInstance;                                                         // 1C8
    BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> BoneMappingA;                       // 2A0
    BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator> NonTransControllerA;       // 2B8
    BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator> BoneLODA;                             // 2D0
    BSTSmallArray<hkRefPtr<hkbEventPayload>, 1> LoadedEventPayloadA;                        // 2E8
    BSTSmallArray<BSTTuple<int, PushediStateInfo>, 1> iStateQueueA;                         // 300
    BSTSmallArray<PushedSpeedContourInfo, 1> SpeedContourQueueA;                            // 328
    float fInterpolationTimeOffsetA[2];                                                     // 350
    BSSpinLock SwapDataLock;                                                                // 358
    BSFixedString ProjectName;                                                              // 360
    void* ProjectHandle;                                                                    // 368
    BShkbHkxDB::ProjectDBData* pProjectDBData;                                              // 370
    hkbBehaviorGraph* sphkbBehaviorGraph;                                                   // 378
    unsigned __int64 uiHolderID;                                                            // 380
    NiAVObject* spSkeletonRoot;                                                             // 388
    hkbGeneratorOutput* pOutput;                                                            // 390
    hkbGeneratorOutput* pLastOutput;                                                        // 398
    BShkbAnimationGraphSwapData* pSwapData;                                                 // 3A0
    float fTimestep;                                                                        // 3A8
    float fCurrentOutputWeight;                                                             // 3AC
    float fPreviousOutputWeight;                                                            // 3B0
    bhkWorld* pPhysicsWorld;                                                                // 3B8
    unsigned short usNumBones;                                                              // 3C0
    bool bDirtyNonTransTargets;                                                             // 3C2
    bool bIsInLoad;                                                                         // 3C3
    bool bIsInActivate;                                                                     // 3C4
    bool bUpdate;                                                                           // 3C5
    bool bGenerate;                                                                         // 3C6
    bool bUseBoneLOD;                                                                       // 3C7
    bool bControlsGamebryoAnimation;                                                        // 3C8
};

// src: PC_PDB_2019 0x1416271b0
void BShkbAnimationGraph::InitRagdollImpl() {
    if (CharacterInstance.m_ragdollDriver && CharacterInstance.m_setup) {
        VirtualSlot06();
        BShkbAutoScrapTracks tracks(&CharacterInstance, sphkbBehaviorGraph, 0);
        hkbGeneratorOutput temp(tracks.pTracks);
        const hkVector4f* sourceWorldFromModel = CharacterInstance.m_generatorOutput->getWorldFromModel();
        hkVector4f* worldFromModel = temp.accessWorldFromModel();
        worldFromModel[0] = sourceWorldFromModel[0];
        worldFromModel[1] = sourceWorldFromModel[1];
        worldFromModel[2] = sourceWorldFromModel[2];
        hkString_memCpy(temp.accessPoseLocal(), CharacterInstance.m_generatorOutput->getPoseLocal(),
                      temp.getNumPoseLocal() * 3 * sizeof(hkVector4f));
        hkbContext context(&CharacterInstance, pPhysicsWorld ? pPhysicsWorld->pPhysicsInterface : 0, 0);
        CharacterInstance.m_ragdollDriver->driveToPose(0.0f, context, temp);
    }
}
}   // namespace ns_BShkbAnimationGraph_InitRagdollImpl

// @f4 0x141628a00  bsanimation/BShkbAnimationGraph.cpp:1962
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_ReplaceRagdoll {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern void ScrapHeap_Deallocate(ScrapHeap *self, void *apMem);
extern void BSCRC32_GenerateCRC_2(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
extern bool BSTScatterTableKernel_SetAt_short_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(void *self, void *apTable, unsigned auiHashValue, const short &aKey, const short &aValue,
                          void *arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(void *self);
// The folded no-op visitor gets the two short fields of each occupied entry by reference.
extern void BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_short(const short &key, const short &value);

static __forceinline unsigned HashOf(short key) {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, (unsigned short)key, 0);
    return hash;
}
struct ScrapTable {
    struct Entry {
        short key, value;
        Entry *next;
    };
    unsigned flags, capacity, freeCount, lastFree;
    Entry *sentinel;
    ScrapHeap *heap;
    Entry *entries;

    // The constructor receives the table subobject following the map header.
    explicit ScrapTable(unsigned count);
    __forceinline ~ScrapTable() {
        if (entries) {
            Entry *entry = entries;
            for (unsigned left = capacity; left; ++entry) {
                --left;
                if (entry->next) {
                    BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_short(entry->key, entry->value);
                    entry->next = 0;
                }
            }
            ScrapHeap_Deallocate(heap, entries);
        }
    }
    __forceinline void SetAt(const short &key, const short &value) {
        unsigned hash = HashOf(key);
        struct NoOpPreviousValueFunctor {
        } handler;
        while (!BSTScatterTableKernel_SetAt_short_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(this, entries, hash, key, value, &handler))
            BSTScatterTableBase_Rehash_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(this);
    }
    __forceinline void Remap(short &bone) const {
        unsigned hash = HashOf(bone);
        Entry *found = 0;
        if (entries) {
            Entry *entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                Entry *end = sentinel;
                do {
                    if (entry->key == bone) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
        bool ok = found != 0;
        Entry *result = 0;
        if (ok)
            result = found;
        if (ok)
            bone = result->value;
    }
};

template <class K, class V> class BSTScrapHashMap {
  public:
    void *allocator;
    ScrapTable table;
    explicit BSTScrapHashMap(unsigned count) : table(count) {}
};

class hkbnpRagdollSkeletonRemapData : public hkReferencedObject {
  public:
    char RagdollSkeletonRemapper[48];
    explicit hkbnpRagdollSkeletonRemapData(const BSTScrapHashMap<short, short> &remap);
};
class hkbnpRagdollScaledSkeleton : public hkReferencedObject {
  public:
    float fScale;
    explicit hkbnpRagdollScaledSkeleton(float scale);
};
class hkaSkeleton : public hkReferencedObject {
  public:
    const char *m_name;
    hkArray<short> m_parentIndices;
    char m_bones[16];
    hkArray<hkQsTransformf> m_referencePose;
};
class hkaSkeletonMapperData {
  public:
    struct SimpleMapping {
        short m_boneA, m_boneB;
        hkQsTransformf m_aFromBTransform;
    };
    struct ChainMapping {
        short m_startBoneA, m_endBoneA, m_startBoneB, m_endBoneB;
        hkQsTransformf m_startAFromBTransform, m_endAFromBTransform;
    };
    hkRefPtr<const hkaSkeleton> m_skeletonA, m_skeletonB;
    hkArray<short> m_partitionMap;
    char m_simpleMappingPartitionRanges[16], m_chainMappingPartitionRanges[16];
    hkArray<SimpleMapping> m_simpleMappings;
    hkArray<ChainMapping> m_chainMappings;
    hkArray<short> m_unmappedBones;
    hkQsTransformf m_extractedMotionMapping;
    bool m_keepUnmappedLocal;
    int m_mappingType;
};
class hkaSkeletonMapper : public hkReferencedObject {
  public:
    hkaSkeletonMapperData m_mapping;
    explicit hkaSkeletonMapper(const hkaSkeletonMapperData &mapping);
};
class hkbCharacterSetup : public hkReferencedObject {
  public:
    hkArray<hkRefPtr<const hkaSkeletonMapper>> m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper, m_animationToRagdollSkeletonMapper;
};
class hkbRagdollInterface : public hkReferencedObject {};
class hkbGeneratorOutput;
class hkbRagdollDriver;
class hkbCharacter : public hkReferencedObject {
  public:
    hkArray<hkbCharacter *> m_nearbyCharacters;
    hkUint64 m_userData;
    short m_currentLod, m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    const char *m_name;
    hkbRagdollDriver* m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    void *m_characterControllerDriver, *m_footIkDriver, *m_handIkDriver, *m_dockingDriver, *m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
};
struct hknpBodyId {
    int value;
};
class ScopedReadAccess {
    hknpThreadSafetyCheck &check;

  public:
    explicit ScopedReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
    ~ScopedReadAccess() { check.releaseReadAccess(); }
};
class hknpWorld {
  public:
    char worldHeader[32];
    hknpBody *m_bodies;
    char worldState[0x690 - 40];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    __forceinline const hknpBody &getBody(hknpBodyId id) {
        ScopedReadAccess read(m_threadSafetyCheck);
        const hknpBody &body = m_bodies[id.value];
        return body;
    }
};
class hknpPhysicsSystemData : public hkReferencedObject {
  public:
    char m_materials[16], m_motionProperties[16], m_motionCinfos[16], m_bodyCinfos[16], m_constraintCinfos[16];
    hkArray<hkRefPtr<const hkReferencedObject>> m_referencedObjects;
};
class hknpPhysicsSystem : public hkReferencedObject {
  public:
    hknpPhysicsSystemData *m_data;
    hknpWorld *m_world;
    hkArray<hknpBodyId> m_bodyIds;
};
class hknpRagdoll : public hknpPhysicsSystem {};
class hkbnpPhysicsInterface;
class hkbnpRagdollInterface : public hkbRagdollInterface {
  public:
    hkbnpPhysicsInterface* m_physicsInterface;
    hkRefPtr<hknpRagdoll> m_ragdoll;
    void setRigidBodyDisabled(hknpBodyId bodyId, bool abDisabled);
};
class bhkPhysicsSystem {
  public:
    char objectState[16];
    hknpPhysicsSystemData *spSystemData;
    hknpPhysicsSystem *spSystemInstance;
    hknpPhysicsSystemData *AccessSystemData();
    __forceinline bool HasObject(const hkClass &type) {
        bool found = false;
        auto &objects = AccessSystemData()->m_referencedObjects;
        for (int i = 0; i < objects.getSize() && !found; ++i) {
            const hkReferencedObject *object = objects[i];
            if (object && object->getClassType() == &type)
                found = true;
        }
        return found;
    }
    bool IsSameInstance(hknpPhysicsSystem *apSystemInstance) const;
};
class bhkRagdollSystem : public bhkPhysicsSystem {
  public:
    const hkaSkeleton *GetSkeleton() const;
    hkbnpRagdollInterface *CreateRagdollInterface() const;
};
class bhkNPCollisionObject {
  public:
    struct VTable {
        void *baseMethods[25];
        bhkNPCollisionObject *(*AsNPCollisionObject)(bhkNPCollisionObject *);
    } *vfptr;
    void *ownerState[2];
    unsigned short m_uFlags;
    bhkPhysicsSystem *spSystem;
};
class NiNode;
class NiAVObject {
  public:
    struct VTable {
        void *baseMethods[4];
        NiNode *(*AsNode)(NiAVObject *);
    } *vfptr;
    char objectAndTransforms[0xf8];
    bhkNPCollisionObject *m_spCollisionObject;
    char flagsAndUserData[24];
};
class NiNode : public NiAVObject {
  public:
    struct Children {
        void *vfptr;
        NiAVObject **data;
        unsigned short capacity, size;
    } m_kChildren;
};
class BSFlattenedBoneRef {
  public:
    NiAVObject *spBaseObj;
    int iBone;
};
struct FindSystem {
    bhkRagdollSystem *&result;
};
struct FindBone {
    bhkRagdollSystem *system;
    NiAVObject *object;
    unsigned &index;
};
struct MarkRagdoll {
    bhkRagdollSystem *system;
};
extern int BSVisit_TraverseScenegraphNPCollision_lambda_e1b71fb1(NiAVObject *root, FindSystem &visit);
extern int BSVisit_TraverseScenegraphNPCollision_lambda_e7b98a6f(NiAVObject *root, FindBone &visit);
extern int BSVisit_TraverseScenegraphNPCollision_lambda_48478ede(NiAVObject *root, MarkRagdoll &visit);
extern void SetRagdollInterfaceOnCharacter(hkbCharacter &arCharacter, hkbRagdollInterface *apInterface);
extern hkbnpRagdollInterface *BSRagdollUtils_GetNPRagdollInterface(hkbRagdollInterface *apRagdollInterface);
extern void hkaSampleAndCombineUtils_scaleTranslations(float scaleR, hkQsTransformf *poseInOut, int numTransforms);
extern void hkReferencedObject_removeReference(const hkReferencedObject *self);
extern bool bDriveRagdollWithGraphS_uValue_str;
extern const hkClass hkbnpSerializedRagdollInterfaceClass_sInstance, hkbnpRagdollSkeletonRemapDataClass_sInstance, hkbnpRagdollScaledSkeletonClass_sInstance;
extern const float fHk2BSScaleSC_BShkbAnimationGraph;

namespace {
// src: PC_PDB_2019 0x141628a00
bool ReplaceRagdoll(hkbCharacter &arCharacterInstance, NiAVObject &arRoot,
                    const BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> &arBoneMappingA) {
    bool replaced = false;
    if (bDriveRagdollWithGraphS_uValue_str && arCharacterInstance.m_setup && arCharacterInstance.m_ragdollInterface &&
        arCharacterInstance.m_setup->m_ragdollToAnimationSkeletonMapper &&
        arCharacterInstance.m_setup->m_animationToRagdollSkeletonMapper) {
        bhkRagdollSystem *pragdollSystem = 0;
        FindSystem find = {pragdollSystem};
        BSVisit_TraverseScenegraphNPCollision_lambda_e1b71fb1(&arRoot, find);
        if (pragdollSystem) {
            if (pragdollSystem->spSystemInstance) {
                if (arCharacterInstance.m_ragdollInterface->getClassType() == &hkbnpSerializedRagdollInterfaceClass_sInstance) {
                    const hkaSkeletonMapper *mapper =
                        arCharacterInstance.m_setup->m_ragdollToAnimationSkeletonMapper;
                    bool valid = true;
                    BSTScrapHashMap<short, short> ragdollSkeletonRemap(
                        mapper->m_mapping.m_simpleMappings.getSize());
                    ScrapTable &table = ragdollSkeletonRemap.table;
                    for (const auto &mapping : mapper->m_mapping.m_simpleMappings) {
                        const BSFlattenedBoneRef *bones =
                            static_cast<const BSFlattenedBoneRef *>(arBoneMappingA.data);
                        unsigned index = mapping.m_boneB;
                        if (bones[index].iBone < 0 && bones[index].spBaseObj &&
                            bones[index].spBaseObj->m_spCollisionObject) {
                            unsigned uiBoneIdxAV = ~0u;
                            FindBone lookup = {pragdollSystem, bones[index].spBaseObj, uiBoneIdxAV};
                            BSVisit_TraverseScenegraphNPCollision_lambda_e7b98a6f(&arRoot, lookup);
                            if (uiBoneIdxAV != ~0u) {
                                if (mapping.m_boneA != (short)uiBoneIdxAV)
                                    table.SetAt(mapping.m_boneA, (short)uiBoneIdxAV);
                            } else {
                                valid = false;
                            }
                        } else {
                            valid = false;
                        }
                    }
                    if (!valid) {
                        SetRagdollInterfaceOnCharacter(arCharacterInstance, 0);
                    } else {
                        if (table.capacity - table.freeCount > 0) {
                            if (!pragdollSystem->HasObject(hkbnpRagdollSkeletonRemapDataClass_sInstance)) {
                                auto *data = new hkbnpRagdollSkeletonRemapData(ragdollSkeletonRemap);
                                pragdollSystem->AccessSystemData()->m_referencedObjects.pushBack(data);
                                hkReferencedObject_removeReference(data);
                            }
                            auto *toAnimation = new hkaSkeletonMapper(mapper->m_mapping);
                            toAnimation->m_mapping.m_skeletonA = pragdollSystem->GetSkeleton();
                            for (auto &mapping : toAnimation->m_mapping.m_simpleMappings)
                                table.Remap(mapping.m_boneA);
                            for (auto &chain : toAnimation->m_mapping.m_chainMappings) {
                                table.Remap(chain.m_startBoneA);
                                table.Remap(chain.m_endBoneA);
                            }
                            arCharacterInstance.m_setup->m_ragdollToAnimationSkeletonMapper
                                .setAndDontIncrementRefCount(toAnimation);
                            auto *toRagdoll = new hkaSkeletonMapper(
                                arCharacterInstance.m_setup->m_animationToRagdollSkeletonMapper->m_mapping);
                            toRagdoll->m_mapping.m_skeletonB = pragdollSystem->GetSkeleton();
                            for (auto &mapping : toRagdoll->m_mapping.m_simpleMappings)
                                table.Remap(mapping.m_boneB);
                            for (auto &chain : toRagdoll->m_mapping.m_chainMappings) {
                                table.Remap(chain.m_startBoneB);
                                table.Remap(chain.m_endBoneB);
                            }
                            arCharacterInstance.m_setup->m_animationToRagdollSkeletonMapper
                                .setAndDontIncrementRefCount(toRagdoll);
                        }
                        if (!pragdollSystem->HasObject(hkbnpRagdollScaledSkeletonClass_sInstance)) {
                            auto *scaled = new hkbnpRagdollScaledSkeleton(fHk2BSScaleSC_BShkbAnimationGraph);
                            pragdollSystem->AccessSystemData()->m_referencedObjects.pushBack(scaled);
                            scaled->removeReference();
                            const hkaSkeleton *skeleton = pragdollSystem->GetSkeleton();
                            hkaSampleAndCombineUtils_scaleTranslations(fHk2BSScaleSC_BShkbAnimationGraph,
                                          const_cast<hkQsTransformf *>(skeleton->m_referencePose.begin()),
                                          skeleton->m_referencePose.getSize());
                        }
                        auto *replacement = pragdollSystem->CreateRagdollInterface();
                        SetRagdollInterfaceOnCharacter(arCharacterInstance, replacement);
                        replacement->removeReference();
                    }
                } else {
                    auto *current = BSRagdollUtils_GetNPRagdollInterface(arCharacterInstance.m_ragdollInterface);
                    if (current && !pragdollSystem->IsSameInstance(current->m_ragdoll)) {
                        auto *replacement = pragdollSystem->CreateRagdollInterface();
                        SetRagdollInterfaceOnCharacter(arCharacterInstance, replacement);
                        hkReferencedObject_removeReference(replacement);
                    }
                }
                if (arCharacterInstance.m_ragdollInterface) {
                    auto *current = BSRagdollUtils_GetNPRagdollInterface(arCharacterInstance.m_ragdollInterface);
                    hknpRagdoll *ragdoll = current->m_ragdoll;
                    hknpWorld *world = ragdoll->m_world;
                    for (hknpBodyId id : ragdoll->m_bodyIds) {
                        const hknpBody &body = world->getBody(id);
                        current->setRigidBodyDisabled(id, (body.m_collisionFilterInfo & 0x4000) != 0);
                    }
                    MarkRagdoll mark = {pragdollSystem};
                    unsigned i = 0;
                    int result = 0;
                    NiAVObject *object = &arRoot;
                    if (object) {
                        auto *collision = object->m_spCollisionObject;
                        if (collision && collision->vfptr->AsNPCollisionObject(collision) &&
                            collision->spSystem == mark.system)
                            collision->m_uFlags |= 0x400;
                        NiNode *node = object->vfptr->AsNode(object);
                        if (node) {
                            unsigned count = node->m_kChildren.size;
                            for (; i < count && result != 1; ++i) {
                                NiAVObject *child = node->m_kChildren.data[i];
                                result = BSVisit_TraverseScenegraphNPCollision_lambda_48478ede(child, mark);
                            }
                        }
                    }
                }
            }
        } else {
            SetRagdollInterfaceOnCharacter(arCharacterInstance, 0);
        }
        replaced = true;
    } else if (arCharacterInstance.m_ragdollInterface &&
               !arCharacterInstance.m_setup->m_ragdollToAnimationSkeletonMapper)
        SetRagdollInterfaceOnCharacter(arCharacterInstance, 0);
    return replaced;
}
}
}   // namespace ns_ReplaceRagdoll
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141629b40  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_BShkbAnimationGraph {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (a BSTArray over the small-array allocator: its flag word at 0x00 marks the local buffer at
// 0x08; otherwise 0x08 holds the heap block)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QData()
    {
        unsigned char* pBuffer = Allocator::ExtendedBuffer;
        if (*reinterpret_cast<uint32_t*>(pBuffer) & 0x80000000)
            return reinterpret_cast<T*>(pBuffer + 8);
        return *reinterpret_cast<T**>(pBuffer + 8);
    }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : QData()); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : QData() + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - QData());
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : QData() + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - QData());
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : QData() + uiIndex);
    }
};

class BShkbAnimationGraph
{
public:
    // A speed contour pushed onto the graph: who pushed it (the key) and its contour.
    struct PushedSpeedContourInfo
    {
        const void* pOwner;          // 0x00
        uint64_t uiContourID;        // 0x08
        const void* pContour;        // 0x10
    };
};

typedef BShkbAnimationGraph::PushedSpeedContourInfo PushedSpeedContourInfo;

// The functor (a lambda in the source) that marks every pushed contour with the key's owner and id.
class PushedSpeedContourMatcher
{
public:
    BSContainer::ForEachResult operator()(const PushedSpeedContourInfo& arInfo, bool& rbRemove) const
    {
        rbRemove = rKey.pOwner == arInfo.pOwner && rKey.uiContourID == arInfo.uiContourID;
        return BSContainer::Continue;
    }

    const PushedSpeedContourInfo& rKey;
};

// The graph's pushed speed contours.
struct PushedSpeedContourArray : public BSTArray<PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> >
{
    void BSTArray_ConditionalRemove_BShkbAnimationGraph(const PushedSpeedContourMatcher& aFunctor, bool abRemoveFast);
};

// The array's ConditionalRemove with that functor (a lambda in the source, so the instance keeps its address name):
// removes every contour it marks.
// src: PC_PDB_2019 0x141629b40
void PushedSpeedContourArray::BSTArray_ConditionalRemove_BShkbAnimationGraph(const PushedSpeedContourMatcher& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<PushedSpeedContourInfo> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_BShkbAnimationGraph

// @f4 0x14162aa60  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_BShkbAnimationGraphInternal {


struct StringBlock {
    StringBlock() : next(0) {}
    char entries[32 * sizeof(BSFixedString)];
    StringBlock* next;
};

class StringArena : public BSTObjectArenaScrapAlloc {
public:
    __forceinline void Add(const BSFixedString& arItem) {
        if (!tail || write == reinterpret_cast<BSFixedString*>(tail->entries) + 32) {
            StringBlock* pBlock = freeBlocks;
            if (pBlock) {
                freeBlocks = pBlock->next;
            } else {
                pBlock = static_cast<StringBlock*>(Allocate(sizeof(StringBlock)));
            }
            StringBlock* pNew = pBlock ? new (pBlock) StringBlock : 0;
            if (pNew) {
                *tailLink = pNew;
                tailLink = &pNew->next;
            }
            tail = pNew;
            write = reinterpret_cast<BSFixedString*>(pNew);
            if (!read)
                read = reinterpret_cast<BSFixedString*>(pNew);
        }
        BSFixedString* pSlot = write;
        ++count;
        ++write;
        if (pSlot)
            new (pSlot) BSFixedString(arItem);
    }

    StringBlock* head;
    StringBlock** tailLink;
    StringBlock* tail;
    StringBlock* freeBlocks;
    BSFixedString* write;
    BSFixedString* read;
    unsigned int count;
};

struct PublishChannelsFunctor {
    StringArena* pArena;
};

struct ChannelEntry {
    BSFixedString key;
    int value;
    ChannelEntry* next;
};

struct ChannelIterator {
    ChannelEntry* cur;
    ChannelEntry* limit;
};

class ChannelTable {
public:
    void ForEachImpl(const PublishChannelsFunctor& aFunctor) const;

    __forceinline ChannelIterator Begin() const {
        ChannelIterator it = { 0, 0 };
        if (entries) {
            it.limit = entries + capacity;
            it.cur = entries;
            bool found = false;
            while (!found && it.cur < it.limit) {
                if (it.cur->next) found = true; else ++it.cur;
            }
        }
        return it;
    }

    __forceinline ChannelIterator End() const {
        ChannelIterator it = { 0, 0 };
        if (entries) {
            it.limit = entries + capacity;
            it.cur = it.limit;
        }
        return it;
    }

    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeList;
    uint32_t freeCount;
    void* sentinel;
    void* allocator;
    ChannelEntry* entries;
};

// src: PC_PDB_2019 0x14162aa60
void ChannelTable::ForEachImpl(const PublishChannelsFunctor& aFunctor) const
{
    ChannelIterator it = Begin();
    ChannelEntry* pEnd = entries ? entries + capacity : 0;
    while (it.cur != pEnd) {
        aFunctor.pArena->Add(it.cur->key);
        do {
            ++it.cur;
        } while (it.cur < it.limit && !it.cur->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BShkbAnimationGraphInternal

// @f4 0x14162c140  bsanimation/BShkbAnimationGraph.cpp:2553
namespace ns_ReadNodeData_float {
class BSFixedString {
public:
  BSFixedString();
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  const char *data;
};
extern void BSCRC32_GenerateCRC_uint64(unsigned *, const char *, unsigned);
extern void BSTScatterTableBase_Rehash_BSFixedString_float_BSTScatterTableScrapAllocator(void *);

struct ScatterTable {
  void *vptr;
  struct Entry {
    BSFixedString key;
    float value;
    Entry *next;
    Entry(const BSFixedString &k, const float &v, Entry *n) : key(k), value(v), next(n) {}
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline void insert(const BSFixedString &key, const float &value) {
    unsigned secondHash;
    BSCRC32_GenerateCRC_uint64(&secondHash, key.data, 0);
    const unsigned hash = secondHash;
    for (;;) {
      Entry *cells = entries;
      if (cells) {
        Entry *entry = cells + (size_t(hash) & (capacity - 1));
        if (!entry->next) {
          new (entry) Entry(key, value, sentinel);
          --freeCount;
          break;
        }
        if (updateExisting(entry, key, value))
          break;
        Entry *slot = getFree(cells);
        if (slot) {
          unsigned homeHash;
          BSCRC32_GenerateCRC_uint64(&homeHash, entry->key.data, 0);
          Entry *home = cells + (size_t(homeHash) & (capacity - 1));
          if (entry == home) {
            new (slot) Entry(key, value, entry->next);
            entry->next = slot;
          } else {
            while (home->next != entry)
              home = home->next;
            memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
            home->next = slot;
            new (entry) Entry(key, value, sentinel);
          }
          break;
        }
      }
      BSTScatterTableBase_Rehash_BSFixedString_float_BSTScatterTableScrapAllocator(&metadata);
    }
  }
  Entry *getFree(Entry *cells) {
    Entry *slot = 0;
    unsigned remaining = freeCount;
    if (remaining) {
      do {
        freeIndex = (freeIndex - 1) & (capacity - 1);
        Entry *entry = cells + freeIndex;
        if (!entry->next)
          slot = entry;
      } while (!slot);
      freeCount = remaining - 1;
    }
    return slot;
  }
  bool updateExisting(Entry *entry, const BSFixedString &key, const float &value) {
    do {
      if (entry->key.data == key.data) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
  __forceinline bool find(const BSFixedString &key, float &out) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, key.data, 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key.data == key.data) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool exists = found != 0;
    if (exists)
      out = found->value;
    return exists;
  }
};

class IAnimationStreamRead {
public:
  virtual ~IAnimationStreamRead();
  virtual void DoGetVersion();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void ReadFloat(float &);
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void ReadString(BSFixedString &);
};

typedef ScatterTable ScrapHashMap;

namespace {
// src: PC_PDB_2019 0x14162c140
void ReadNodeData(IAnimationStreamRead &arReadFrom, ScrapHashMap &arDataMap,
                  unsigned auiNumItems) {
  BSFixedString readDataName;
  for (unsigned i = 0; i < auiNumItems; ++i) {
    float readData;
    arReadFrom.ReadString(readDataName);
    arReadFrom.ReadFloat(readData);
    float oldValue;
    arDataMap.find(readDataName, oldValue);
    arDataMap.insert(readDataName, readData);
  }
}
}
}   // namespace ns_ReadNodeData_float

// @f4 0x14162f030  Havok/common/base/container/array/hkArrayUtil.inl:52
namespace ns_hkArrayUtil_constructWithArray_hkaSkeleton_Partition {

class hkaSkeleton
{
public:
	struct Partition
	{
		hkStringPtr m_name;          // 00
		int16_t m_startBoneIndex;    // 08
		int16_t m_numBones;          // 0A
	};
};

namespace hkTrait { template <int B> struct TraitBool {}; }

struct hkArrayUtil
{
	template <class T> static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x14162f030
template <>
void hkArrayUtil::constructWithArray<hkaSkeleton::Partition>(hkaSkeleton::Partition* t, int n, const hkaSkeleton::Partition* tcopy, hkTrait::TraitBool<0>)
{
	for (int i = 0; i < n; ++i)
		::new (t + i) hkaSkeleton::Partition(tcopy[i]);
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkaSkeleton_Partition

// @f4 0x14162f090  Havok/common/base/container/array/hkArrayUtil.inl:52
namespace ns_hkArrayUtil_constructWithArray_hkStringPtr {

inline void* operator new(size_t, void* address) { return address; }
inline void operator delete(void*, void*) {}

void hkArrayUtil_constructWithArray_hkStringPtr(int64_t t,uint32_t n,int64_t tcopy)
{
  uint64_t value1;

  if (0 < (int)n) {
    const char* delta = (const char*)(tcopy - t);
    value1 = (uint64_t)n;
    do {
      if (t != 0) {
        new ((void*)t) hkStringPtr(*(const hkStringPtr*)(delta + t));
      }
      t = t + 8;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkStringPtr

// @f4 0x14162f0e0  Havok/common/base/container/array/hkArrayUtil.inl:52
namespace ns_hkArrayUtil_constructWithArray_hkaBone {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}



class hkaBone
{
public:
    hkaBone(const hkaBone& other) { *this = other; }

    hkaBone& operator=(const hkaBone& other)
    {
        if (this == &other)
            return *this;
        m_name = other.m_name;
        m_lockTranslation = other.m_lockTranslation;
        return *this;
    }

    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

class hkArrayUtil
{
public:
    // Copy-constructs n objects in place from tcopy[0..n).
    // src: PC_PDB_2019 0x14162f0e0
    template<typename T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<false>)
    {
        for (int i = 0; i < n; ++i)
        {
            new ((t + i)) T(tcopy[i]);
        }
    }
};

template void hkArrayUtil::constructWithArray<hkaBone>(hkaBone* t, int n, const hkaBone* tcopy, hkTrait::TraitBool<false>);
}   // namespace ns_hkArrayUtil_constructWithArray_hkaBone

// @f4 0x14162fbb0  bscore/BSTArray.inl:102
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_ctor_BShkbAnimationGraph {
// The shared header's own switch: it declares the array base's constructor and the allocator functor's virtual
// destructor and const members, which the game's code uses.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14162fbb0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)


// src: PDB 1.10.155 (members, the constructor, QAllocSize and QBuffer; the constructor and QBuffer with the bodies of
// the game's own copies 0x140013d30 and 0x140036310); a private stand-in until include/ has it
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}

    unsigned int QAllocSize() const { return uiAllocSize; }
    const void* QBuffer() const { return pBuffer; }

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};


// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the copy constructor, QAllocSize, begin, end,
// Add, ConstructItems and InitialReserve with their parameters); the inline members with their bodies as the template
// defines them, ConstructItems declared (the game calls it); an empty array gives null iterators, as the game's own
// copies of begin and end do (0x140709390, 0x1407093b0); InitialReserve after the game's own copy 0x140014730
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray(const BSTArray& aCopy);

    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    BSTArrayConstIterator<T> begin() const
    {
        if (!size)
            return BSTArrayConstIterator<T>(0);
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->QBuffer()));
    }

    BSTArrayConstIterator<T> end() const
    {
        if (!size)
            return BSTArrayConstIterator<T>(0);
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->QBuffer()) + size);
    }

    unsigned int Add(const T& aValue)
    {
        unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
        if (index != 0xFFFFFFFF)
            ConstructItems<const T&>(index, 1, aValue);
        return index;
    }

private:
    template <class ItemArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, ItemArgument aP0);

    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BlockAllocator>(this), aiReserveSize, sizeof(T));
    }
};

// src: PDB 1.10.155 (the size, 0xFC; the members are not used here); a private stand-in until include/ has it
namespace BShkbUtils
{
struct SavedLookAtModifierBoneData
{
    float unknown000[0x3F];
};
}

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element. A copy of the given array: room for all of
// its items is reserved, then each item is added in turn.
template <>
BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>::BSTArray(const BSTArray& aCopy)
{
    InitialReserve(aCopy.size);
    for (const BShkbUtils::SavedLookAtModifierBoneData& item : aCopy)
        Add(item);
}
}   // namespace ns_BSTArray_ctor_BShkbAnimationGraph
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141634190  Havok/animation/animation/rig/hkaSkeleton.inl:24
namespace ns_hkaSkeleton_ctor_BShkbAnimationGraph {
// hkaSkeleton copy constructor (src: RTTI vtable ??_7hkaSkeleton@@6B@).
// Havok container code written out from the game: every hkArray member is
// copied with the POD or non-POD hkArray copy rules.

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

static inline hkMemoryAllocator& ContainerHeap() { return hkContainerHeapAllocator_s_alloc; }


void hkArrayUtil_reserve(hkResult* out, hkMemoryAllocator* alloc, void* array, int numElements, int sizeElem);

class hkStringPtr
{
public:
	hkStringPtr() { hkStringPtr_ctor(); }
	hkStringPtr(const hkStringPtr& s) { hkStringPtr_ctor_2(s); }
	~hkStringPtr() { hkStringPtr_dtor(); }
	hkStringPtr& operator=(const hkStringPtr& s) { hkStringPtr_operator_assign(s); return *this; }

	void hkStringPtr_ctor();
	void hkStringPtr_ctor_2(const hkStringPtr& s);
	void hkStringPtr_dtor();
	void hkStringPtr_operator_assign(const hkStringPtr& s);

	const char* m_stringAndFlag;
};




class hkVector4
{
public:
	hkVector4& operator=(const hkVector4& v) { m_quad = v.m_quad; return *this; }
	__m128 m_quad;
};

class hkQuaternion
{
public:
	hkQuaternion& operator=(const hkQuaternion& q) { m_vec = q.m_vec; return *this; }
	hkVector4 m_vec;
};

struct hkQsTransform
{
	hkVector4 m_translation;
	hkQuaternion m_rotation;
	hkVector4 m_scale;
};

struct hkaBone
{
	hkaBone(const hkaBone& b) { *this = b; }
	hkaBone& operator=(const hkaBone& b)
	{
		if (this != &b)
		{
			m_name = b.m_name;
			m_lockTranslation = b.m_lockTranslation;
		}
		return *this;
	}
	hkStringPtr m_name;
	bool m_lockTranslation;
};

struct hkaSkeletonLocalFrameOnBone
{
	hkaSkeletonLocalFrameOnBone& operator=(const hkaSkeletonLocalFrameOnBone& o) { hkaSkeleton_LocalFrameOnBone_operator_assign(o); return *this; }
	void hkaSkeleton_LocalFrameOnBone_operator_assign(const hkaSkeletonLocalFrameOnBone& o);

	hkRefPtr<hkLocalFrame> m_localFrame;
	int16_t m_boneIndex;
};

struct hkaSkeletonPartition
{
	hkStringPtr m_name;
	int16_t m_startBoneIndex;
	int16_t m_numBones;
};

template <class T>
class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

	hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkaSkeleton : public hkReferencedObject
{
public:
	hkaSkeleton(const hkaSkeleton& skel);
	virtual ~hkaSkeleton();

	hkStringPtr m_name;
	hkArray<int16_t> m_parentIndices;
	hkArray<hkaBone> m_bones;
	hkArray<hkQsTransform> m_referencePose;
	hkArray<float> m_referenceFloats;
	hkArray<hkStringPtr> m_floatSlots;
	hkArray<hkaSkeletonLocalFrameOnBone> m_localFrames;
	hkArray<hkaSkeletonPartition> m_partitions;
};


hkaSkeleton::hkaSkeleton(const hkaSkeleton& skel) : hkReferencedObject(skel)
{
	m_name = skel.m_name;

	// parent indices (plain data)
	{
		hkArray<int16_t>& a = m_parentIndices;
		const hkArray<int16_t>& s = skel.m_parentIndices;
		int capacity = a.getCapacity();
		if (capacity < s.m_size)
		{
			if ((a.m_capacityAndFlags & 0x80000000) == 0)
				ContainerHeap().bufFree(a.m_data, capacity * int(sizeof(int16_t)));
			int numBytes = s.m_size * int(sizeof(int16_t));
			a.m_data = (int16_t*)ContainerHeap().bufAlloc(numBytes);
			a.m_capacityAndFlags = numBytes / int(sizeof(int16_t));
		}
		a.m_size = s.m_size;
		{
			int n = a.m_size;
			const int16_t* src = s.m_data;
			int16_t* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
	}

	// bones
	{
		hkArray<hkaBone>& a = m_bones;
		const hkArray<hkaBone>& s = skel.m_bones;
		int oldSize = a.m_size;
		int newSize = s.m_size;
		int copiedSize = newSize;
		if (newSize > oldSize)
			copiedSize = oldSize;
		int capacity = a.getCapacity();
		if (capacity < newSize)
		{
			int cap2 = 2 * capacity;
			hkResult res;
			hkArrayUtil_reserve(&res, &ContainerHeap(), &a, newSize < cap2 ? cap2 : newSize, sizeof(hkaBone));
		}
		{
			hkaBone* p = a.m_data + newSize;
			int n = oldSize - newSize;
			for (int i = n - 1; i >= 0; --i)
				p[i].~hkaBone();
		}
		{
			int n = copiedSize;
			const hkaBone* src = s.m_data;
			hkaBone* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
		{
			const hkaBone* src = s.m_data + copiedSize;
			int n = newSize - copiedSize;
			hkaBone* p = a.m_data + copiedSize;
			for (int i = 0; i < n; ++i)
				new (&p[i]) hkaBone(src[i]);
		}
		a.m_size = newSize;
	}

	// reference pose (plain data)
	{
		hkArray<hkQsTransform>& a = m_referencePose;
		const hkArray<hkQsTransform>& s = skel.m_referencePose;
		int capacity = a.getCapacity();
		if (capacity < s.m_size)
		{
			if ((a.m_capacityAndFlags & 0x80000000) == 0)
				ContainerHeap().bufFree(a.m_data, capacity * int(sizeof(hkQsTransform)));
			int numBytes = s.m_size * int(sizeof(hkQsTransform));
			a.m_data = (hkQsTransform*)ContainerHeap().bufAlloc(numBytes);
			a.m_capacityAndFlags = numBytes / int(sizeof(hkQsTransform));
		}
		a.m_size = s.m_size;
		{
			int n = a.m_size;
			const hkQsTransform* src = s.m_data;
			hkQsTransform* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
	}

	// reference floats (plain data)
	{
		hkArray<float>& a = m_referenceFloats;
		const hkArray<float>& s = skel.m_referenceFloats;
		int capacity = a.getCapacity();
		if (capacity < s.m_size)
		{
			if ((a.m_capacityAndFlags & 0x80000000) == 0)
				ContainerHeap().bufFree(a.m_data, capacity * int(sizeof(float)));
			int numBytes = s.m_size * int(sizeof(float));
			a.m_data = (float*)ContainerHeap().bufAlloc(numBytes);
			a.m_capacityAndFlags = numBytes / int(sizeof(float));
		}
		a.m_size = s.m_size;
		{
			int n = a.m_size;
			const float* src = s.m_data;
			float* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
	}

	// float slot names
	{
		hkArray<hkStringPtr>& a = m_floatSlots;
		const hkArray<hkStringPtr>& s = skel.m_floatSlots;
		int oldSize = a.m_size;
		int newSize = s.m_size;
		int copiedSize = newSize > oldSize ? oldSize : newSize;
		int capacity = a.getCapacity();
		if (capacity < newSize)
		{
			int cap2 = 2 * capacity;
			hkResult res;
			hkArrayUtil_reserve(&res, &ContainerHeap(), &a, newSize < cap2 ? cap2 : newSize, sizeof(hkStringPtr));
		}
		{
			hkStringPtr* p = a.m_data + newSize;
			int n = oldSize - newSize;
			for (int i = n - 1; i >= 0; --i)
				p[i].~hkStringPtr();
		}
		{
			int n = copiedSize;
			const hkStringPtr* src = s.m_data;
			hkStringPtr* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
		{
			const hkStringPtr* src = s.m_data + copiedSize;
			hkStringPtr* p = a.m_data + copiedSize;
			int n = newSize - copiedSize;
			for (int i = 0; i < n; ++i)
				new (&p[i]) hkStringPtr(src[i]);
		}
		a.m_size = newSize;
	}

	// local frames
	{
		hkArray<hkaSkeletonLocalFrameOnBone>& a = m_localFrames;
		const hkArray<hkaSkeletonLocalFrameOnBone>& s = skel.m_localFrames;
		int oldSize = a.m_size;
		int newSize = s.m_size;
		int copiedSize = newSize > oldSize ? oldSize : newSize;
		int capacity = a.getCapacity();
		if (capacity < newSize)
		{
			int cap2 = 2 * capacity;
			hkResult res;
			hkArrayUtil_reserve(&res, &ContainerHeap(), &a, newSize < cap2 ? cap2 : newSize, sizeof(hkaSkeletonLocalFrameOnBone));
		}
		{
			hkaSkeletonLocalFrameOnBone* p = a.m_data + newSize;
			int n = oldSize - newSize;
			for (int i = n - 1; i >= 0; --i)
				p[i].~hkaSkeletonLocalFrameOnBone();
		}
		{
			int n = copiedSize;
			const hkaSkeletonLocalFrameOnBone* src = s.m_data;
			hkaSkeletonLocalFrameOnBone* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
		{
			const hkaSkeletonLocalFrameOnBone* src = s.m_data + copiedSize;
			int n = newSize - copiedSize;
			hkaSkeletonLocalFrameOnBone* p = a.m_data + copiedSize;
			for (int i = 0; i < n; ++i)
				new (&p[i]) hkaSkeletonLocalFrameOnBone(src[i]);
		}
		a.m_size = newSize;
	}

	// partitions
	{
		hkArray<hkaSkeletonPartition>& a = m_partitions;
		const hkArray<hkaSkeletonPartition>& s = skel.m_partitions;
		int oldSize = a.m_size;
		int newSize = s.m_size;
		int copiedSize = newSize > oldSize ? oldSize : newSize;
		int capacity = a.getCapacity();
		if (capacity < newSize)
		{
			int cap2 = 2 * capacity;
			hkResult res;
			hkArrayUtil_reserve(&res, &ContainerHeap(), &a, newSize < cap2 ? cap2 : newSize, sizeof(hkaSkeletonPartition));
		}
		{
			hkaSkeletonPartition* p = a.m_data + newSize;
			int n = oldSize - newSize;
			for (int i = n - 1; i >= 0; --i)
				p[i].~hkaSkeletonPartition();
		}
		{
			int n = copiedSize;
			const hkaSkeletonPartition* src = s.m_data;
			hkaSkeletonPartition* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
		{
			const hkaSkeletonPartition* src = s.m_data + copiedSize;
			int n = newSize - copiedSize;
			hkaSkeletonPartition* p = a.m_data + copiedSize;
			for (int i = 0; i < n; ++i)
				new (&p[i]) hkaSkeletonPartition(src[i]);
		}
		a.m_size = newSize;
	}
}
}   // namespace ns_hkaSkeleton_ctor_BShkbAnimationGraph

// @f4 0x141634ef0  bscore/BSTArray.inl:155

struct NamePair {
    BSFixedString first;
    BSFixedString second;
    uint64_t unk10;
};

struct ScrapAllocator;
void BSScrapArrayAllocator_Deallocate(ScrapAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);

struct NamePairArray {
    void BSTArray_dtor_SavedIntervalTransitionInfo();

    void* heap;
    NamePair* data;
    uint32_t capacity;
    uint32_t unk14;
    BSTArrayBase base;
};

// Destroys every pair and releases the storage.
void NamePairArray::BSTArray_dtor_SavedIntervalTransitionInfo() {
    NamePair* items = data;
    if (items) {
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~NamePair();
        }
        BSScrapArrayAllocator_Deallocate(reinterpret_cast<ScrapAllocator*>(this));
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}

// @f4 0x1416367e0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_SavedActiveTransitionInfo {
// The page allocator of an object arena: pages from the scrap heap.  src: PC_PDB_2019 (class name)
// Its base: holds the scrap heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase  // src: PC_PDB_2019 0x141b13890
    ~BSTObjectArenaScrapAllocBase();

    ScrapHeap* heap;  // src: reasoned (8 bytes before the arena's fields)
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAlloc::Deallocate  // src: PC_PDB_2019 0x141b138c0
    void Deallocate(void* block) const;
};


namespace BShkbUtils {
    // A behavior transition saved while it is active (0x48 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned
    struct SavedActiveTransitionInfo {
        void* unk00;
        BSFixedString unk08;
        void* unk10;
        BSFixedString unk18;
        void* unk20;
        BSFixedString unk28;
        BSFixedString unk30;
        uint8_t pad38[0x10];
    };
}

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    ~BSTObjectArena();

    // Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
    void ClearFront(bool freePages)
    {
        front->~T();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<T*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }

    // Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
    void Clear(bool freePages)
    {
        while (size) {
            ClearFront(freePages);
        }
        while (head) {
            Page* next = head->next;
            if (head == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(head);
            } else {
                head->next = this->freePages;
                this->freePages = head;
            }
            head = next;
        }
        last = 0;
        back = 0;
        front = 0;
        tail = &head;
        if (freePages) {
            while (this->freePages) {
                Page* next = this->freePages->next;
                this->Deallocate(this->freePages);
                this->freePages = next;
            }
        }
    }

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Frees every item and page.  src: PC_PDB_2019 0x1416367e0
template <>
BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace ns_BSTObjectArena_dtor_SavedActiveTransitionInfo

// @f4 0x141637fa0  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_short_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return allocator.blockAlloc(numBytes);
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// Havok's heap allocator for containers.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// Frees the stack block (and the heap block, if the array grew past it).  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<short>::~hkLocalArray()
{
    if (m_localMemory == m_data) {
        m_size = 0;
    }
    hkDeallocateStackInline(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_short_dtor

// @f4 0x1416395d0  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_hkaSkeleton_Partition_hkContainerHeapAllocator_operator_assign {
struct Allocator;extern Allocator hkContainerHeapAllocator_s_alloc;
class hkaSkeleton{public:struct Partition{hkStringPtr name;unsigned short startBone,numBones;};};template<class T,class Alloc>class hkArray{public:T*data;int count,capacity;hkArray&operator=(const hkArray&);};
typedef hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator>PartitionArray;
void hkArrayUtil_reserve(int*,Allocator*,PartitionArray*,int,int);
// src: PC_PDB_2019 0x1416395d0
template<>PartitionArray&PartitionArray::operator=(const PartitionArray&other){
 int n=other.count;int old=count;int common=n>old?old:n;int cap=capacity&0x3fffffff;
 if(cap<n){int twice=cap*2;int next=n<twice?twice:n;int status;hkArrayUtil_reserve(&status,&hkContainerHeapAllocator_s_alloc,this,next,16);}
 int removed=old-n;hkaSkeleton::Partition*end=data+n;while(--removed>=0)end[removed].~Partition();
 const hkaSkeleton::Partition*copySource=other.data;hkaSkeleton::Partition*copyDest=data;for(int i=0;i<common;++i)copyDest[i]=copySource[i];
 const hkaSkeleton::Partition*source=other.data+common;hkaSkeleton::Partition*first=data+common;
 int added=n-common;for(int i=0;i<added;++i)new(first+i)hkaSkeleton::Partition(source[i]);count=n;return *this;
}
}   // namespace ns_hkArray_hkaSkeleton_Partition_hkContainerHeapAllocator_operator_assign

// @f4 0x141639930  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_hkaBone_hkContainerHeapAllocator_operator_assign {
struct Allocator;extern Allocator hkContainerHeapAllocator_s_alloc;
class hkaBone{public:hkStringPtr name;char lockTranslation;hkaBone(const hkaBone&o){*this=o;}hkaBone&operator=(const hkaBone&o){if(this!=&o){name=o.name;lockTranslation=o.lockTranslation;}return *this;}};template<class T,class Alloc>class hkArray{public:T*data;int count,capacity;hkArray&operator=(const hkArray&);};
typedef hkArray<hkaBone,hkContainerHeapAllocator>BoneArray;
void hkArrayUtil_reserve(int*,Allocator*,BoneArray*,int,int);
// src: PC_PDB_2019 0x141639930
template<>BoneArray&BoneArray::operator=(const BoneArray&other){
 int n=other.count;int old=count;int common=n>old?old:n;int cap=capacity&0x3fffffff;
 if(cap<n){int twice=cap*2;int next=n<twice?twice:n;int status;hkArrayUtil_reserve(&status,&hkContainerHeapAllocator_s_alloc,this,next,16);}
 int removed=old-n;hkaBone*end=data+n;while(--removed>=0)end[removed].~hkaBone();
 const hkaBone*copySource=other.data;hkaBone*copyDest=data;for(int i=0;i<common;++i)copyDest[i]=copySource[i];
 hkaBone*first=data+common;const hkaBone*source=other.data+common;
 int added=n-common;for(int i=0;i<added;++i)new(first+i)hkaBone(source[i]);count=n;return *this;
}
}   // namespace ns_hkArray_hkaBone_hkContainerHeapAllocator_operator_assign

// @f4 0x14163c4f0  bsanimation/BShkbAnimationGraph.cpp:371
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GraphPhysicsStepListener_AddGraphToUpdate {
// src: PC_PDB_2019 0x14163c4f0
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// Stand-in declarations for the types this function needs; include/ does not define them yet.

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    long uiRefCount;
};

// src: PC_PDB_2019 (BShkbAnimationGraph)
class BShkbAnimationGraph : public BSIRagdollDriver, public BSIntrusiveRefCounted
{
public:
    virtual ~BShkbAnimationGraph();
};

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    ~BSTSmartPointer() { Release(); }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pOld = pObject;
        if (arOther.pObject != pOld)
        {
            if (arOther.pObject)
                _InterlockedIncrement(&arOther.pObject->uiRefCount);
            pObject = arOther.pObject;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }

    void Release()
    {
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    bool operator==(const BSTSmartPointer& arOther) const { return pObject == arOther.pObject; }

    T* pObject;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct HeapAllocatorFunctor
{
    const void* const* pVTable;
    BSTArrayHeapAllocator* pAllocator;
};

// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int GetItemIndex(const T& arItem) const
    {
        unsigned int uiIndex = 0xffffffff;
        for (unsigned int i = 0; i < size && uiIndex == 0xffffffff; ++i)
        {
            if (static_cast<const T*>(this->QBuffer())[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    void Add(const T& arItem)
    {
        HeapAllocatorFunctor kFunctor;
        kFunctor.pVTable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        kFunctor.pAllocator = this;
        unsigned int uiIndex = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(kFunctor), this->QAllocSize(), sizeof(T));
        kFunctor.pVTable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (uiIndex != 0xffffffff)
        {
            T* pItem = static_cast<T*>(this->QBuffer()) + uiIndex;
            if (pItem)
                new (pItem) T(arItem);
        }
    }
};

namespace
{
class GraphPhysicsStepListener
{
public:
    enum
    {
        MAX_FIXED_GRAPHS = 30
    };

    void AddGraphToUpdate(BShkbAnimationGraph* apGraph);

    unsigned char pad00[0x10];
    unsigned int uiFixedGraphs;                                                       // 0x10
    BSTSmartPointer<BShkbAnimationGraph> FixedGraphsA[MAX_FIXED_GRAPHS];              // 0x18
    BSTArray<BSTSmartPointer<BShkbAnimationGraph> > OverflowGraphsA;                  // 0x108
    BSSpinLock GraphsLock;                                                            // 0x120
};

// Queues a graph for the physics step once.
void GraphPhysicsStepListener::AddGraphToUpdate(BShkbAnimationGraph* apGraph)
{
    BSTSmartPointer<BShkbAnimationGraph> spGraph(apGraph);
    BSAutoLock<BSSpinLock> kLock(GraphsLock);
    if (uiFixedGraphs < MAX_FIXED_GRAPHS)
    {
        bool bFound = false;
        for (unsigned int i = 0; i < uiFixedGraphs && !bFound; ++i)
            bFound = FixedGraphsA[i] == spGraph;
        if (!bFound)
            FixedGraphsA[uiFixedGraphs++] = spGraph;
    }
    else if (OverflowGraphsA.GetItemIndex(spGraph) == 0xffffffff)
    {
        OverflowGraphsA.Add(spGraph);
    }
}
}
}   // namespace ns_GraphPhysicsStepListener_AddGraphToUpdate
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14163f080  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_SavedActiveTransitionInfo {
// The page allocator of an object arena: pages from the scrap heap.  src: PC_PDB_2019 (class name)


namespace BShkbUtils {
    // A behavior transition saved while it is active (0x48 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned
    struct SavedActiveTransitionInfo {
        void* unk00;
        BSFixedString unk08;
        void* unk10;
        BSFixedString unk18;
        void* unk20;
        BSFixedString unk28;
        BSFixedString unk30;
        uint8_t pad38[0x10];
    };
}

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x14163f080
template <>
void BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo, BSTObjectArenaScrapAlloc, 32>::Clear(bool abFreeMemory)
{
    while (size) {
        front->~SavedActiveTransitionInfo();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<BShkbUtils::SavedActiveTransitionInfo*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (abFreeMemory) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (abFreeMemory) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (abFreeMemory) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_SavedActiveTransitionInfo

// @f4 0x141640140  bscore/BSTScatterTable.h:209

struct NamedBounds {
    uint32_t values[5];
};

struct NamedBoundsEntry {
    NamedBoundsEntry(void* owner, const BSFixedString& name, const NamedBounds& bounds) : name(name), bounds(bounds), owner(owner) {}

    BSFixedString name;
    NamedBounds bounds;
    void* owner;
};

// Constructs an entry in place.
void BSTScatterTableKernel_ConstructEntry_SavedPoseMatchingGenData(void* memory, void* owner, const BSFixedString& name, const NamedBounds& bounds) {
    if (memory) {
        new (memory) NamedBoundsEntry(owner, name, bounds);
    }
}

// @f4 0x141642590  bscore/BSTArray.inl:880
namespace ns_BSTArray_Insert_PushedSpeedContourInfo_BSTArrayIterator {
// src: PC_PDB_2019 0x141642590

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the size, 0x18)
class BShkbAnimationGraph
{
public:
    struct PushedSpeedContourInfo
    {
        uint8_t unknown000[0x18];
    };
};

// src: PDB 1.10.155 (members; QBuffer): the buffer is the allocator's own storage while uiUsingInternalBuffer is set,
// else the heap block it points to
class BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy constructor
// member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor and dereference with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, end, GetIndex and the two Insert
// overloads with their parameters); the inline members with their bodies as the template defines them; an empty array
// gives a null iterator
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    unsigned int GetIndex(BSTArrayIterator<T> aWhere)
    {
        return static_cast<unsigned int>(&*aWhere - static_cast<T*>(this->QBuffer()));
    }

    bool Insert(unsigned int aiIndex, const T& aValue);

    BSTArrayIterator<T> Insert(BSTArrayIterator<T> aWhere, const T& aValue);
};

// src: PDB 1.10.155
template <>
BSTArrayIterator<BShkbAnimationGraph::PushedSpeedContourInfo>
BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> >::Insert(
    BSTArrayIterator<BShkbAnimationGraph::PushedSpeedContourInfo> aWhere,
    const BShkbAnimationGraph::PushedSpeedContourInfo& aValue)
{
    const unsigned int uiIndex = GetIndex(aWhere);
    if (!Insert(uiIndex, aValue))
        return end();
    return BSTArrayIterator<BShkbAnimationGraph::PushedSpeedContourInfo>(
        static_cast<BShkbAnimationGraph::PushedSpeedContourInfo*>(QBuffer()) + uiIndex);
}
}   // namespace ns_BSTArray_Insert_PushedSpeedContourInfo_BSTArrayIterator

// @f4 0x141642640  bscore/BSTArray.inl:745
namespace ns_BSTArray_Insert_BShkbAnimationGraph_PushedSpeedContourInfo {


class BShkbAnimationGraph {
public:
    struct PushedSpeedContourInfo {
        SubgraphIdentifier subgraph;
        BSFixedString contourName;
        bool active;
    };
};

static_assert(sizeof(BShkbAnimationGraph::PushedSpeedContourInfo) == 24, "speed contour element size");

template <unsigned Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    void* GetData() { return usesLocalStorage ? local : heap; }
    uint32_t GetCapacity() const { return capacity; }

private:
    uint32_t capacity : 31;
    uint32_t usesLocalStorage : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};

// BSTArrayBase::InsertUninitialized
bool BSTArrayBase_InsertUninitialized(BSTArrayBase& array, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t index, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool Insert(uint32_t index, const T& item);

private:
    bool InsertUninitialized(uint32_t index)
    {
        const uint32_t capacity = this->GetCapacity();
        void* data = this->GetData();
        const BSTArrayAllocatorFunctor<Allocator> allocator(this);
        // The shared array base exposes its sole data member, but not this operation.
        BSTArrayBase& base = reinterpret_cast<BSTArrayBase&>(this->size);
        return BSTArrayBase_InsertUninitialized(base, allocator, data, capacity, index, sizeof(T));
    }
};

// src: PC_PDB_2019 0x141642640
template <>
bool BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> >::Insert(
    uint32_t aiIndex, const BShkbAnimationGraph::PushedSpeedContourInfo& aValue)
{
    const bool inserted = InsertUninitialized(aiIndex);
    if (inserted)
        new (static_cast<BShkbAnimationGraph::PushedSpeedContourInfo*>(GetData()) + aiIndex)
            BShkbAnimationGraph::PushedSpeedContourInfo(aValue);
    return inserted;
}
}   // namespace ns_BSTArray_Insert_BShkbAnimationGraph_PushedSpeedContourInfo

// @f4 0x1416498b0  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkaSkeleton_Partition_copyFromArray {




namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};

class hkaSkeleton {
public:
    struct Partition {
        hkStringPtr m_name;
        int16_t m_startBoneIndex;
        int16_t m_numBones;
    };
};

// src: PC_PDB_2019 0x1416498b0
template <>
hkArrayBase<hkaSkeleton::Partition>&
hkArrayBase<hkaSkeleton::Partition>::copyFromArray(
    hkMemoryAllocator& alloc,
    const hkArrayBase<hkaSkeleton::Partition>& a,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = a.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(alloc, this, nextCap, sizeof(hkaSkeleton::Partition));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, a.m_data, common);
    construct(m_data + common, a.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkaSkeleton_Partition_copyFromArray

// @f4 0x141649ae0  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkStringPtr_copyFromArray {
// Allocator interface used by the array below.
class hkMemoryAllocator {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void* Allocate(uint32_t* size);
    virtual void Free(void* data, uint32_t size);
    virtual void* Reallocate(void* data, uint32_t oldSize, uint32_t* size);
};

// Status returned by the array growth helper.
struct ArrayResult {
    ArrayResult() : failed(0) {}
    int32_t failed;
};

struct ArrayStorage {
    void* data;
    int32_t size;
    int32_t capacity;
};

ArrayResult hkArrayUtil_reserve(hkMemoryAllocator* allocator, ArrayStorage* array, int32_t capacity, int32_t itemSize);

// Reference-counted string handle; the low bit of the stored pointer is a tag.
// The out-of-line bodies live at the FUN_ addresses below.
struct StringHandle {
    StringHandle(const StringHandle& other) { hkStringPtr_ctor_2(other); }
    ~StringHandle() { hkStringPtr_dtor(); }
    StringHandle& operator=(const StringHandle& other) { return hkStringPtr_operator_assign(other); }

    StringHandle* hkStringPtr_ctor_2(const StringHandle& other);
    void hkStringPtr_dtor();
    StringHandle& hkStringPtr_operator_assign(const StringHandle& other);

    void* data;
};

template <class T>
void DestroyRange(T* items, int32_t count)
{
    for (int32_t i = count - 1; i >= 0; --i) {
        items[i].~T();
    }
}

template <class T>
void AssignRange(T* dst, const T* src, int32_t count)
{
    for (int32_t i = 0; i < count; ++i) {
        dst[i] = src[i];
    }
}

template <class T>
void CopyConstructRange(T* dst, const T* src, int32_t count)
{
    for (int32_t i = 0; i < count; ++i) {
        new (&dst[i]) T(src[i]);
    }
}

// Array whose capacity carries flags in its top bits.
template <class T>
struct FlaggedArray {
    int32_t GetCapacity() const { return storage.capacity & 0x3FFFFFFF; }
    T* GetData() const { return static_cast<T*>(storage.data); }

    void Reserve(hkMemoryAllocator* allocator, int32_t count)
    {
        int32_t current = GetCapacity();
        if (current < count) {
            int32_t grown = current * 2;
            hkArrayUtil_reserve(allocator, &storage, count < grown ? grown : count, sizeof(T));
        }
    }

    ArrayStorage storage;
};

struct StringHandleArray : FlaggedArray<StringHandle> {
    StringHandleArray& hkArrayBase_hkStringPtr_copyFromArray(hkMemoryAllocator* allocator, const StringHandleArray& other);
};

StringHandleArray& StringHandleArray::hkArrayBase_hkStringPtr_copyFromArray(hkMemoryAllocator* alloc, const StringHandleArray& a)
{
    int32_t newSize = a.storage.size;
    int32_t oldSize = storage.size;
    int32_t common = newSize > oldSize ? oldSize : newSize;
    Reserve(alloc, newSize);
    StringHandle* tail = GetData() + newSize;
    DestroyRange(tail, oldSize - newSize);
    AssignRange(GetData(), a.GetData(), common);
    const StringHandle* src = a.GetData() + common;
    StringHandle* dst = GetData() + common;
    CopyConstructRange(dst, src, newSize - common);
    storage.size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkStringPtr_copyFromArray

// @f4 0x141649bf0  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkaBone_copyFromArray {




namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};

class hkaBone {
public:
    hkStringPtr m_name;
    uint8_t m_lockTranslation;
    __forceinline hkaBone(const hkaBone& other) { *this = other; }
    __forceinline hkaBone& operator=(const hkaBone& other)
    {
        if (this != &other) {
            m_name = other.m_name;
            m_lockTranslation = other.m_lockTranslation;
        }
        return *this;
    }
};

// src: PC_PDB_2019 0x141649bf0
template <>
hkArrayBase<hkaBone>&
hkArrayBase<hkaBone>::copyFromArray(
    hkMemoryAllocator& alloc,
    const hkArrayBase<hkaBone>& a,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = a.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(alloc, this, nextCap, sizeof(hkaBone));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, a.m_data, common);
    construct(m_data + common, a.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkaBone_copyFromArray
