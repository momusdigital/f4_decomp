// Functions of Havok/behavior/behavior/character/hkbCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "shared/hkbEvent.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbSpatialQueryInterface.h"
#include "types/hkbAttachmentManager.h"

// @f4 0x14187dae0  Havok/behavior/behavior/character/hkbCharacter.cpp:53
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbCharacter_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;



class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
// The kinds of behavior nodes.  src: modding community (Havok headers)
enum hkbNodeType {
    HKB_NODE_TYPE_INVALID = 0,
    HKB_NODE_TYPE_FIRST_GENERATOR = 1,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR,
    // src: reasoned (the value the constructor passes)
    HKB_NODE_TYPE_SENSE_HANDLE_MODIFIER = 0x61
};
class hkbNode : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbNode(hkbNodeType nodeType);
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
    HK_FORCE_INLINE hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}
public:
    bool m_enable;          // +50
};
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
    HK_FORCE_INLINE hkbGenerator(hkbNodeType nodeType) : hkbNode(nodeType), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    hkbGeneratorSyncInfo* m_syncInfo;                           // +78
    uint64_t pad80;
};
// Havok's ring-buffer queue.  src: modding community (Buffout 4 PDB)
template <typename T>
class hkQueue {
public:
    // src: PC_PDB_2019 (bound name)
    hkQueue();
    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};
// The events waiting for a character's behavior.  src: PC_PDB_2019 (class name)
class hkbEventQueue : public hkQueue<hkbEvent> {
public:
    // Comes from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
};
class hkbRagdollDriver : public hkReferencedObject {
};
class hkbRagdollInterface : public hkReferencedObject {
};
class hkbCharacterControllerDriver : public hkReferencedObject {
};
class hkbFootIkDriver : public hkReferencedObject {
};
class hkbHandIkDriver : public hkReferencedObject {
};
class hkbDockingDriver : public hkReferencedObject {
};
class hkbCharacterSetup : public hkReferencedObject {
};
class hkbBehaviorGraph : public hkReferencedObject {
};
class hkbProjectData : public hkReferencedObject {
};
class hkbAnimationBindingSet : public hkReferencedObject {
};
class hkbWorld;
class hkaBoneAttachment;
class hkbProjectAssetManager;

// A character driven by a behavior graph.  src: PC_PDB_2019 (class name, field names and types of 0x14187dc00)
class hkbCharacter : public hkReferencedObject {
public:
    // src: reasoned
    enum Capabilities { FULL_FEATURE = 0x7f };

    hkbCharacter();

    // src: PC_PDB_2019 (bound name)
    void setCapabilities(int capabilities);

    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;          // +10
    unsigned __int64 m_userData;                                                  // +20
    short m_currentLod;                                                           // +28
    short m_numTracksInLod;                                                       // +2A
    hkbGeneratorOutput* m_generatorOutput;                                        // +30
    hkStringPtr m_name;                                                           // +38
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;                                   // +40
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;                             // +48
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;           // +50
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;                                     // +58
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;                                     // +60
    hkRefPtr<hkbDockingDriver> m_dockingDriver;                                   // +68
    hkRefPtr<hkReferencedObject> m_aiControlDriver;                               // +70
    hkRefPtr<hkbCharacterSetup> m_setup;                                          // +78
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;                                   // +80
    hkRefPtr<hkbProjectData> m_projectData;                                       // +88
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;                       // +90
    hkbSpatialQueryInterface* m_spatialQueryInterface;                            // +98
    hkbWorld* m_world;                                                            // +A0
    hkArray<hkaBoneAttachment*, hkContainerHeapAllocator> m_boneAttachments;      // +A8
    hkbEventQueue* m_eventQueue;                                                  // +B8
    void* m_characterLuaState;                                                    // +C0
    hkbProjectAssetManager* m_assetManager;                                       // +C8
    int m_capabilities;                                                           // +D0
    int m_effectiveCapabilities;                                                  // +D4
};

// Makes a character with every capability and no graph, drivers or world yet.
// src: PC_PDB_2019 0x14187dae0
hkbCharacter::hkbCharacter() :
    m_currentLod(-1), m_numTracksInLod(-1), m_generatorOutput(0), m_spatialQueryInterface(0), m_world(0),
    m_eventQueue(0), m_characterLuaState(0), m_assetManager(0)
{
    m_eventQueue = new hkbEventQueue();
    setCapabilities(FULL_FEATURE);
}
}   // namespace ns_hkbCharacter_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14187dc00  Havok/behavior/behavior/character/hkbCharacter.cpp:67
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbCharacter_ctor_int {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;



class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
// The kinds of behavior nodes.  src: modding community (Havok headers)
enum hkbNodeType {
    HKB_NODE_TYPE_INVALID = 0,
    HKB_NODE_TYPE_FIRST_GENERATOR = 1,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR,
    // src: reasoned (the value the constructor passes)
    HKB_NODE_TYPE_SENSE_HANDLE_MODIFIER = 0x61
};
class hkbNode : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbNode(hkbNodeType nodeType);
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
    HK_FORCE_INLINE hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}
public:
    bool m_enable;          // +50
};
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
    HK_FORCE_INLINE hkbGenerator(hkbNodeType nodeType) : hkbNode(nodeType), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    hkbGeneratorSyncInfo* m_syncInfo;                           // +78
    uint64_t pad80;
};
// Havok's ring-buffer queue.  src: modding community (Buffout 4 PDB)
template <typename T>
class hkQueue {
public:
    // src: PC_PDB_2019 (bound name)
    hkQueue();
    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};
// The events waiting for a character's behavior.  src: PC_PDB_2019 (class name)
class hkbEventQueue : public hkQueue<hkbEvent> {
public:
    // Comes from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
};
class hkbRagdollDriver : public hkReferencedObject {
};
class hkbRagdollInterface : public hkReferencedObject {
};
class hkbCharacterControllerDriver : public hkReferencedObject {
};
class hkbFootIkDriver : public hkReferencedObject {
};
class hkbHandIkDriver : public hkReferencedObject {
};
class hkbDockingDriver : public hkReferencedObject {
};
class hkbCharacterSetup : public hkReferencedObject {
};
class hkbBehaviorGraph : public hkReferencedObject {
};
class hkbProjectData : public hkReferencedObject {
};
class hkbAnimationBindingSet : public hkReferencedObject {
};
class hkbWorld;
class hkaBoneAttachment;
class hkbProjectAssetManager;

// A character driven by a behavior graph.  src: PC_PDB_2019 (class name, field names and types of 0x14187dc00)
class hkbCharacter : public hkReferencedObject {
public:
    // src: reasoned
    enum Capabilities { FULL_FEATURE = 0x7f };

    hkbCharacter(int capabilities);

    // src: PC_PDB_2019 (bound name)
    void setCapabilities(int capabilities);

    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;          // +10
    unsigned __int64 m_userData;                                                  // +20
    short m_currentLod;                                                           // +28
    short m_numTracksInLod;                                                       // +2A
    hkbGeneratorOutput* m_generatorOutput;                                        // +30
    hkStringPtr m_name;                                                           // +38
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;                                   // +40
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;                             // +48
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;           // +50
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;                                     // +58
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;                                     // +60
    hkRefPtr<hkbDockingDriver> m_dockingDriver;                                   // +68
    hkRefPtr<hkReferencedObject> m_aiControlDriver;                               // +70
    hkRefPtr<hkbCharacterSetup> m_setup;                                          // +78
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;                                   // +80
    hkRefPtr<hkbProjectData> m_projectData;                                       // +88
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;                       // +90
    hkbSpatialQueryInterface* m_spatialQueryInterface;                            // +98
    hkbWorld* m_world;                                                            // +A0
    hkArray<hkaBoneAttachment*, hkContainerHeapAllocator> m_boneAttachments;      // +A8
    hkbEventQueue* m_eventQueue;                                                  // +B8
    void* m_characterLuaState;                                                    // +C0
    hkbProjectAssetManager* m_assetManager;                                       // +C8
    int m_capabilities;                                                           // +D0
    int m_effectiveCapabilities;                                                  // +D4
};

// Makes a character with no graph, drivers or world yet.
// src: PC_PDB_2019 0x14187dc00
hkbCharacter::hkbCharacter(int capabilities) :
    m_currentLod(-1), m_numTracksInLod(-1), m_generatorOutput(0), m_spatialQueryInterface(0), m_world(0),
    m_eventQueue(0), m_characterLuaState(0), m_assetManager(0)
{
    m_eventQueue = new hkbEventQueue();
    setCapabilities(capabilities);
}
}   // namespace ns_hkbCharacter_ctor_int
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14187dd20  Havok/behavior/behavior/character/hkbCharacter.cpp:73
namespace ns_hkbCharacter_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int) = 0;
    virtual void blockFree(void*, int) = 0;
    virtual void* bufAlloc(int&) = 0;
    virtual void bufFree(void*, int) = 0;
};
struct hkContainerHeapAllocator
{
    struct Allocator;
    static __forceinline hkMemoryAllocator& get(const void*);
};
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return *reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
}




namespace hkTrait
{
    template<bool Value> struct TraitBool {};
}

template<class T> struct hkIsPodType
{
    typedef hkTrait::TraitBool<false> type;
};
template<> struct hkIsPodType<short>
{
    typedef hkTrait::TraitBool<true> type;
};
template<> struct hkIsPodType<hkMatrix4f>
{
    typedef hkTrait::TraitBool<true> type;
};


class hkClass;







extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

static_assert(sizeof(hkLifoAllocator) == 80, "stack allocator size");
static_assert(sizeof(hkMemoryRouter) == 128, "memory router size");

template<class T> class hkQueue
{
public:
    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_numElements;
    ~hkQueue();
};
class hkbEventQueue : public hkQueue<hkbEvent>
{
public:
    static __forceinline void operator delete(void* memory, size_t size)
    {
        hkMemoryRouter::getInstance().heap().blockFree(memory, static_cast<int>(size));
    }
};
static_assert(sizeof(hkbEventQueue) == 24, "event queue size");
class hkbGeneratorOutput
{
public:
    struct Tracks;
    Tracks* m_tracks;
    hkBool m_ownsTracks;
    __forceinline ~hkbGeneratorOutput()
    {
        if (m_ownsTracks)
        {
            Tracks* tracks = m_tracks;
            hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), tracks);
        }
    }
    static __forceinline void operator delete(void* memory, size_t size)
    {
        hkMemoryRouter::getInstance().heap().blockFree(memory, static_cast<int>(size));
    }
};
static_assert(sizeof(hkbGeneratorOutput) == 16, "generator output size");
class hkbRagdollDriver : public hkReferencedObject {};
class hkbRagdollInterface : public hkReferencedObject {};
class hkbCharacterControllerDriver : public hkReferencedObject {};
class hkbFootIkDriver : public hkReferencedObject {};
class hkbHandIkDriver : public hkReferencedObject {};
class hkbDockingDriver : public hkReferencedObject {};
class hkbCharacterSetup : public hkReferencedObject {};
class hkbBehaviorGraph : public hkReferencedObject {};
class hkbProjectData : public hkReferencedObject {};
class hkbAnimationBindingSet : public hkReferencedObject {};
class hkbSpatialQueryInterface;
class hkbWorld;
class hkaBoneAttachment;
class hkbProjectAssetManager;

class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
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
    hkArray<hkaBoneAttachment*> m_boneAttachments;
    hkbEventQueue* m_eventQueue;
    void* m_characterLuaState;
    hkbProjectAssetManager* m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
    void setAssetManager(hkbProjectAssetManager*);
    void clearLuaState();
    virtual ~hkbCharacter();
};
static_assert(sizeof(hkbCharacter) == 216, "character size");

// src: PC_PDB_2019 0x14187dd20
hkbCharacter::~hkbCharacter()
{
    setAssetManager(0);
    clearLuaState();
    delete m_eventQueue;
    delete m_generatorOutput;
}
}   // namespace ns_hkbCharacter_dtor

// @f4 0x14187e230  Havok/behavior/behavior/character/hkbCharacter.cpp:95
namespace ns_hkbCharacter_getNearbyRigidBodies {
class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream *> hkMonitorStream_m_instance;
extern const char str_Et[];
extern const char str_Can_t_get_nearby_bodies_without_a_spatia[];
class hkMonitorStream {
public:
    struct Command { const char *m_command; };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
    static hkMonitorStream &getInstance() {
        return *hkMonitorStream_m_instance.getData();
    }
    void timer(const char *label) {
        if (m_end < m_capacityMinus16) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end.val());
            command->m_command = label;
            command->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
};

extern int hkError_messageWarning(int id, const char *description, const char *file, int line);

class hkbRigidBodyHandle;

class hkbSpatialQueryInterface {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void getNearbyRigidBodies(const hkVector4f &sensorPosWS, float maxDistance, unsigned collisionFilterInfo,
                                      hkArray<hkReferencedObject *> &rbsOut) const = 0;
    virtual void markForRead() const;
    virtual void unmarkForRead() const;
};

class hkbPhysicsInterfaceBase {
public:
    virtual void p0();
    char m_padP[8];
};

class hkbPhysicsInterface : public hkbPhysicsInterfaceBase, public hkbSpatialQueryInterface {
};

class hkbCharacter {
public:
    char m_pad[0x90];
    hkbSpatialQueryInterface *m_spatialQueryInterface;
    virtual void getNearbyRigidBodies(const hkVector4f &sensorPosWS, float maxDistance, hkbPhysicsInterface *physicsInterface,
                                      hkArray<hkReferencedObject *> &rigidBodies, unsigned collisionFilterInfo,
                                      bool excludeThisCharacter, bool inCharactersOnly);
private:
    void filterRigidBodyResults(hkbPhysicsInterface *physicsInterface, hkArray<hkReferencedObject *> &rbsInOut, bool excludeThisCharacter, bool inCharactersOnly);
};

// src: PC_PDB_2019 0x14187e230
void hkbCharacter::getNearbyRigidBodies(const hkVector4f &sensorPosWS, float maxDistance, hkbPhysicsInterface *physicsInterface,
                                        hkArray<hkReferencedObject *> &rigidBodies, unsigned collisionFilterInfo,
                                        bool excludeThisCharacter, bool inCharactersOnly) {
    hkbSpatialQueryInterface *query = m_spatialQueryInterface ? m_spatialQueryInterface : physicsInterface;
    if (query) {
        hkMonitorStream::getInstance().timer("Ttget nearby bodies");
        query->markForRead();
        query->getNearbyRigidBodies(sensorPosWS, maxDistance, collisionFilterInfo, rigidBodies);
        query->unmarkForRead();
        filterRigidBodyResults(physicsInterface, rigidBodies, excludeThisCharacter, inCharactersOnly);
        hkMonitorStream::getInstance().timer(str_Et);
        return;
    }
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << str_Can_t_get_nearby_bodies_without_a_spatia;
    hkError_messageWarning(0xabbabf12, assertBuf, "Character\\hkbCharacter.cpp", 102);
}
}   // namespace ns_hkbCharacter_getNearbyRigidBodies

// @f4 0x14187e500  Havok/behavior/behavior/character/hkbCharacter.cpp:703
namespace ns_hkbCharacter_setBehavior {
class hkbCharacter;
class hkbGeneratorOutput;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbCharacterSetup;
class hkbProjectData;
class hkbAnimationBindingSet;
class hkbSpatialQueryInterface;
class hkaBoneAttachment;
class hkbEventQueue;
class hkbProjectAssetManager;

class hkbBindable : public hkReferencedObject
{
};

class hkbNode : public hkbBindable
{
};

class hkbGenerator : public hkbNode
{
};

class hkbBehaviorGraph : public hkbGenerator
{
};

class hkbWorldListener
{
public:
    virtual ~hkbWorldListener() {}                                                                  // 00
    virtual void characterAddedCallback(hkbCharacter* character) {}                                 // 08
    virtual void characterRemovedCallback(hkbCharacter* character) {}                               // 10
    // src: reasoned name (called when a character's behavior graph is replaced, with the old graph)
    virtual void behaviorChangedCallback(hkbCharacter* character, hkbBehaviorGraph* oldBehavior) {}   // 18
};

class hkbWorld
{
public:
    const hkArray<hkbWorldListener*, hkContainerHeapAllocator>& getListeners() const;
};

class hkbCharacter : public hkReferencedObject
{
public:
    void setBehavior(hkbBehaviorGraph* newBehavior);

private:
    void refreshOutput();

public:
    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;   // 10
    hkUlong m_userData;                                                    // 20
    hkInt16 m_currentLod;                                                  // 28
    hkInt16 m_numTracksInLod;                                              // 2a
    hkbGeneratorOutput* m_generatorOutput;                                 // 30
    hkStringPtr m_name;                                                    // 38
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;                            // 40
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;                      // 48
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;    // 50
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;                              // 58
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;                              // 60
    hkRefPtr<hkbDockingDriver> m_dockingDriver;                            // 68
    hkRefPtr<hkReferencedObject> m_aiControlDriver;                        // 70
    hkRefPtr<hkbCharacterSetup> m_setup;                                   // 78
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;                            // 80
    hkRefPtr<hkbProjectData> m_projectData;                                // 88
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;                // 90
    hkbSpatialQueryInterface* m_spatialQueryInterface;                     // 98
    hkbWorld* m_world;                                                     // a0
    hkArray<hkaBoneAttachment*, hkContainerHeapAllocator> m_boneAttachments;   // a8
    hkbEventQueue* m_eventQueue;                                           // b8
    void* m_characterLuaState;                                             // c0
    hkbProjectAssetManager* m_assetManager;                                // c8
    int m_capabilities;                                                    // d0
    int m_effectiveCapabilities;                                           // d4
};

// src: PC_PDB_2019 0x14187e500
void hkbCharacter::setBehavior(hkbBehaviorGraph* newBehavior)
{
    // Keep the old graph alive until the listeners have been told about the change.
    hkRefPtr<hkbBehaviorGraph> oldBehavior = m_behaviorGraph;
    m_behaviorGraph = newBehavior;

    if (m_world)
    {
        for (int i = 0; i < m_world->getListeners().getSize(); i++)
        {
            m_world->getListeners()[i]->behaviorChangedCallback(this, oldBehavior);
        }
    }

    refreshOutput();
}
}   // namespace ns_hkbCharacter_setBehavior

// @f4 0x14187e8a0  Havok/behavior/behavior/character/hkbCharacter.cpp:538
namespace ns_hkbCharacter_activateWithInternalState {
class hkbCharacter;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbBehaviorGraphInternalState;
class hkbWorld;

class hkbContext
{
public:
    hkbContext(hkbCharacter* character, hkbPhysicsInterface* physicsInterface = 0, hkbAttachmentManager* attachmentManager = 0);
    ~hkbContext();

private:
    char m_data[0x58];
};

class hkbWorldListener
{
public:
    virtual ~hkbWorldListener() {}
    virtual void characterAddedCallback(hkbCharacter* character) {}
    virtual void characterRemovedCallback(hkbCharacter* character) {}
    virtual void characterBehaviorChangedCallback(hkbCharacter* character, class hkbBehaviorGraph* oldBehavior) {}
    virtual void activeNodesChangedCallback(hkbCharacter* character) {}
    virtual void characterActivatedCallback(hkbCharacter* character) {}
};

class hkbWorld
{
public:
    const hkArray<hkbWorldListener*>& getListeners() const;
    hkbPhysicsInterface* getPhysicsInterface() const { return m_physicsInterface; }
    hkbAttachmentManager* getAttachmentManager() const { return m_attachmentManager; }

private:
    char m_pad[0xf0];
    hkbAttachmentManager* m_attachmentManager;
    hkbPhysicsInterface* m_physicsInterface;
};

class hkbBehaviorGraph
{
public:
    void activateWithInternalState(const hkbContext& context, const hkbBehaviorGraphInternalState& internalState);

    char m_pad[0x1aa];
    hkBool m_isActive;
};

class hkbGeneratorOutput;
class hkbCharacter
{
public:
    void activateWithInternalState(const hkbBehaviorGraphInternalState& internalState);
    void allocateOutput();
    __forceinline hkbPhysicsInterface* physOrNull() const { if (m_world == 0) return 0; return m_world->getPhysicsInterface(); }
    __forceinline hkbAttachmentManager* attOrNull() const { if (m_world == 0) return 0; return m_world->getAttachmentManager(); }

    char m_pad0[0x30];
    hkbGeneratorOutput* m_generatorOutput;
    char m_pad1[0x80 - 0x38];
    hkbBehaviorGraph* m_behaviorGraph;
    char m_pad2[0xa0 - 0x88];
    hkbWorld* m_world;
};

// src: PC_PDB_2019 0x14187e8a0
void hkbCharacter::activateWithInternalState(const hkbBehaviorGraphInternalState& internalState)
{
    if (m_behaviorGraph && !m_behaviorGraph->m_isActive)
    {
        hkbContext context(this, physOrNull(), attOrNull());
        m_behaviorGraph->activateWithInternalState(context, internalState);

        hkbWorld* world = m_world;
        if (world)
        {
            for (int i = 0; i < world->getListeners().getSize(); ++i)
            {
                world->getListeners()[i]->characterActivatedCallback(this);
            }
        }
    }
    if (!m_generatorOutput)
    {
        allocateOutput();
    }
}
}   // namespace ns_hkbCharacter_activateWithInternalState

// @f4 0x14187ebb0  Havok/behavior/behavior/character/hkbCharacter.cpp:629
namespace ns_hkbCharacter_handleEvent {
// src: PC_PDB_2019 0x14187ebb0

class __declspec(align(4)) hkbEvent {
public:
	int m_id;
	int m_padding;
	__int64 m_data;
	void* m_sender;
	hkbEvent(const hkbEvent& other) : m_id(other.m_id), m_data(other.m_data), m_sender(other.m_sender) {}
};

class hkbCharacter;
class hkbContext;
class hkbPhysicsInterface;
class hkbBehaviorGraph;

class hkbContext {
public:
	hkbContext(hkbCharacter*, hkbPhysicsInterface*, hkbAttachmentManager*) throw();
	~hkbContext() throw();
	char m_storage[0x60];
};

class hkbNode {
public:
	virtual void slot0() = 0;
	virtual void slot1() = 0;
	virtual void getClassType() = 0;
	virtual void deleteThisReferencedObject() = 0;
	virtual void collectBindables() = 0;
	virtual void copyVariablesToMembers() = 0;
	virtual void copyVariableToEnable() = 0;
	virtual void activate() = 0;
	virtual void update() = 0;
	virtual void handleEvent(const hkbContext&, hkbEvent) = 0;
};

class hkbBehaviorGraph : public hkbNode {
public:
	char m_padding[0x1aa - 8];
	bool m_active;
};

class hkbProjectData {
public:
	char m_padding[0xf0];
	void* m_attachmentManager;
	void* m_physicsInterface;
};

class hkbCharacter {
public:
	char m_padding[128];
	hkbBehaviorGraph* m_behaviorGraph;
	char m_padding2[160 - 136];
	hkbProjectData* m_projectData;

	void handleEvent(hkbEvent e);
};

void hkbCharacter::handleEvent(hkbEvent e) {
	if (!m_behaviorGraph || !m_behaviorGraph->m_active)
		return;

	hkbProjectData* project = m_projectData;
	hkbPhysicsInterface* physics = nullptr;
	hkbAttachmentManager* attachment = nullptr;
	if (project) {
		attachment = static_cast<hkbAttachmentManager*>(project->m_attachmentManager);
		physics = static_cast<hkbPhysicsInterface*>(project->m_physicsInterface);
	}

	hkbContext context(this, physics, attachment);
	m_behaviorGraph->handleEvent(context, e);
}
}   // namespace ns_hkbCharacter_handleEvent

// @f4 0x14187fb50  Havok/behavior/behavior/character/hkbCharacter.cpp:778
namespace ns_hkbCharacter_ctor_hkFinishLoadedObjectFlag {


template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount;
    unsigned char m_padding0C_10[0x10 - 0x0c];
};

class hkbGeneratorOutput;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbCharacterSetup;
class hkbBehaviorGraph;
class hkbProjectData;
class hkbAnimationBindingSet;
class hkbSpatialQueryInterface;
class hkbWorld;
class hkbEventQueue;
class hkbProjectAssetManager;
class hkbCharacter : public hkReferencedObject
{
public:
    hkbCharacter(hkFinishLoadedObjectFlag flag);
    void setCapabilities(int capabilities);

    hkArray<hkbCharacter*> m_nearbyCharacters;
    unsigned long long m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkbRagdollDriver* m_ragdollDriver;
    hkbRagdollInterface* m_ragdollInterface;
    hkbCharacterControllerDriver* m_characterControllerDriver;
    hkbFootIkDriver* m_footIkDriver;
    hkbHandIkDriver* m_handIkDriver;
    hkbDockingDriver* m_dockingDriver;
    hkReferencedObject* m_aiControlDriver;
    hkbCharacterSetup* m_setup;
    hkbBehaviorGraph* m_behaviorGraph;
    hkbProjectData* m_projectData;
    hkbAnimationBindingSet* m_animationBindingSet;
    hkbSpatialQueryInterface* m_spatialQueryInterface;
    hkbWorld* m_world;
    hkArray<void*> m_boneAttachments;
    hkbEventQueue* m_eventQueue;
    void* m_characterLuaState;
    hkbProjectAssetManager* m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
};

// src: PC_PDB_2019 0x14187fb50
hkbCharacter::hkbCharacter(hkFinishLoadedObjectFlag flag)
    : m_name(flag)
{
    m_ragdollInterface = nullptr;
    m_aiControlDriver = nullptr;
    m_animationBindingSet = nullptr;
    if (flag.m_finishing)
    {
        if (m_capabilities == -1)
        {
            setCapabilities(0x7f);
        }
        else if (m_effectiveCapabilities == -1)
        {
            setCapabilities(m_capabilities);
        }
    }
}
}   // namespace ns_hkbCharacter_ctor_hkFinishLoadedObjectFlag

// @f4 0x141880380





class __declspec(novtable) hkaBoneAttachment : public hkReferencedObject
{
public:
    virtual ~hkaBoneAttachment();

    hkStringPtr m_originalSkeletonName;     // 0x10
    hkMatrix4f m_boneFromAttachment;        // 0x20
    hkRefVariant m_attachment;              // 0x60
    hkStringPtr m_name;                     // 0x68
    short m_boneIndex;                      // 0x70
};

// src: PC_PDB_2019 0x141880380
hkaBoneAttachment::~hkaBoneAttachment()
{
}
