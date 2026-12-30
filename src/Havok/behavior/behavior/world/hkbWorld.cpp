// Functions of Havok/behavior/behavior/world/hkbWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <cstdint>
#include <windows.h>
#include <Windows.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/StackAlloc.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkFixedArray.h"
#include "shared/hkObj.h"
#include "shared/hkRefObj.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbEvent.h"
#include "shared/hkStringMapOperations.h"
#include "types/hkbWorldListener.h"
#include "types/hkbSceneModifier.h"
#include "types/hkbSymbolLinker.h"
#include "types/hkThreadPool.h"
#include "types/hkbPhysicsInterface.h"
#include "types/hkbAttachmentManager.h"
#include "types/hkbEventQueue.h"

// @f4 0x1418c1e10  Havok/behavior/behavior/world/hkbWorld.cpp:154
namespace ns_hkbWorld_getUp {
struct hkbWorld;

struct hkbWorld
{
    uint8_t pad0[0xe0];
    unsigned char me0; // +0xe0
    void* getUp();
};


void* hkbWorld::getUp()
{
    return &me0;
}
}   // namespace ns_hkbWorld_getUp

// @f4 0x1418c1e20  Havok/behavior/behavior/world/hkbWorld.cpp:159
namespace ns_hkbWorld_setUp {
class hkbCharacter;


// Symbol names and their ids, as the behaviour linker keeps them.
class hkStringPtr;

// Four-float vector of the SSE build the behaviour world keeps its directions in.
typedef __m128 hkVector4f;

class hkbWorld : public hkReferencedObject
{
public:
    void setUp(const hkVector4f& up);

    hkArray<hkRefPtr<hkbSceneModifier> > m_sceneModifiers;  // 0x10
    hkArray<hkbCharacter*> m_characters;                    // 0x20
    hkArray<hkbWorldListener*> m_listeners;                 // 0x30
    hkbSymbolLinker m_eventLinker;                          // 0x40
    hkbSymbolLinker m_variableLinker;                       // 0x68
    hkbSymbolLinker m_attributeLinker;                      // 0x90
    hkbSymbolLinker m_characterPropertyLinker;              // 0xb8
    hkVector4f m_up;                                        // 0xe0
};

// src: PC_PDB_2019 0x1418c1e20
void hkbWorld::setUp(const hkVector4f& up)
{
    m_up = up;
}
}   // namespace ns_hkbWorld_setUp

// @f4 0x1418c1e40  Havok/behavior/behavior/world/hkbWorld.cpp:192
namespace ns_hkbWorld_addCharacter {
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

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};


class hkbWorld;

class hkbCharacter : public hkReferencedObject
{
public:
    void setWorld(hkbWorld* world);
    void activate();
};

class hkbWorldListener
{
public:
    virtual void Slot0();
    virtual void characterAddedCallback(hkbCharacter* character);
};

template <class T>
struct hkArray
{
    void pushBack(T v)
    {
        if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = v;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbWorld : public hkReferencedObject
{
public:
    void addCharacter(hkbCharacter* character, bool activateCharacter);

    char pad10[0x10];
    hkArray<hkbCharacter*> m_characters;        // 0x20
    hkArray<hkbWorldListener*> m_listeners;     // 0x30
};

// src: PC_PDB_2019 0x1418c1e40
void hkbWorld::addCharacter(hkbCharacter* character, bool activateCharacter)
{
    if (character)
    {
        character->addReference();
        m_characters.pushBack(character);
        character->setWorld(this);
        if (activateCharacter)
            character->activate();
        for (int i = 0; i < m_listeners.m_size; i++)
            m_listeners.m_data[i]->characterAddedCallback(character);
    }
}
}   // namespace ns_hkbWorld_addCharacter

// @f4 0x1418c1f20  Havok/behavior/behavior/world/hkbWorld.cpp:217
namespace ns_hkbWorld_removeCharacter {
class hkbWorld;
class hkbCharacter;

class hkbAttachmentManager {
public:
    void detachCharacter(hkbCharacter* character);
};

class hkbCharacter : public hkReferencedObject {
public:
    void deactivate(bool deactivateBehavior);
    void setWorld(hkbWorld* world);
};

class hkbWorldListener {
public:
    virtual ~hkbWorldListener();
    virtual void characterAdded(hkbCharacter* character);
    virtual void characterRemoved(hkbCharacter* character);
};

class hkbWorld : public hkReferencedObject {
public:
    void removeCharacter(hkbCharacter* character, bool deactivate, bool deactivateBehavior);

private:
    char m_worldStateBeforeCharacters[0x10];
    hkArray<hkbCharacter*> m_characters;
    hkArray<hkbWorldListener*> m_listeners;
    char m_worldStateBeforeAttachmentManager[0xb0];
    hkbAttachmentManager* m_attachmentManager;
};

// src: PC_PDB_2019 0x1418c1f20
void hkbWorld::removeCharacter(hkbCharacter* character, bool deactivateCharacter, bool cleanupCharacterOutput)
{
    const int characterIndex = m_characters.indexOf(character);
    if (m_attachmentManager)
        m_attachmentManager->detachCharacter(character);
    m_characters.removeAt(characterIndex);
    if (deactivateCharacter)
        character->deactivate(cleanupCharacterOutput);
    for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->characterRemoved(character);
    character->setWorld(nullptr);
    character->removeReference();
}
}   // namespace ns_hkbWorld_removeCharacter

// @f4 0x1418c2060  Havok/behavior/behavior/world/hkbWorld.cpp:251
struct ItemArray {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void** items;
    int count;
};

void hkbCharacter_activate(void* item);

void hkbWorld_activateAllCharacters(ItemArray* array)
{
    int count = array->count;
    for (int i = 0; i < count; ++i) {
        hkbCharacter_activate(array->items[i]);
    }
}

// @f4 0x1418c20b0  Havok/behavior/behavior/world/hkbWorld.cpp:261
void hkbCharacter_deactivate(void* item, int arg);

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void** items;
    int count;
};

void hkbWorld_deactivateAllCharacters(Container* container)
{
    int64_t count = container->count;
    for (int64_t i = 0; i < count; ++i) {
        hkbCharacter_deactivate(container->items[i], 0);
    }
}

// @f4 0x1418c2100  Havok/behavior/behavior/world/hkbWorld.cpp:271
namespace ns_hkbWorld_addListener {
class hkbWorldListener;
struct PtrArray {
    void** data;
    uint32_t size;
    uint32_t capacity;
};

struct hkbWorld {
    uint8_t unk00[0x30];
    PtrArray array;
    void addListener(hkbWorldListener* value);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, PtrArray* array, uint32_t allocatorTag);

void hkbWorld::addListener(hkbWorldListener* listener)
{
    PtrArray* array = &this->array;

    if (array->size == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    array->data[(int64_t)(int32_t)array->size] = listener;
    array->size++;
}
}   // namespace ns_hkbWorld_addListener

// @f4 0x1418c21c0  Havok/behavior/behavior/world/hkbWorld.cpp:284
struct Obj
{
    char pad[48];
    char f;
    void* hkbWorld_getListeners();
};

void* Obj::hkbWorld_getListeners()
{
    return &f;
}

// @f4 0x1418c21d0  Havok/behavior/behavior/world/hkbWorld.cpp:396
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern const char str_Et[];  // "Et"
extern const char str_TthkbWorld_step[];  // "TthkbWorld::step"
extern unsigned hkMonitorStream_m_instance;

struct hkJobQueue;

class hkbWorld  // src: PC_PDB_2019 0x1418c21d0
{
public:
    virtual void step(float deltaTime, hkJobQueue* jobQueue, hkThreadPool* threadPool);  // src: PC_PDB_2019 0x1418c21d0
};

extern "C" {
void hkbWorld_stepSingleThreaded(hkbWorld* world, float deltaTime);                              // hkbWorld::stepSingleThreaded
void hkbWorld_stepMultithreaded(hkbWorld* world, float deltaTime, hkJobQueue* jobQueue, hkThreadPool* threadPool);  // hkbWorld::stepMultithreaded
}

void hkbWorld::step(float deltaTime, hkJobQueue* jobQueue, hkThreadPool* threadPool)  // src: PC_PDB_2019 0x1418c21d0
{
    unsigned __int64* pValue = (unsigned __int64*)TlsGetValue(hkMonitorStream_m_instance);
    unsigned __int64* cur = (unsigned __int64*)pValue[1];
    if ((unsigned __int64)cur < pValue[3])
    {
        *cur = (unsigned __int64)str_TthkbWorld_step;
        unsigned __int64 cycle = __rdtsc();
        unsigned __int64* next = cur + 2;
        *((unsigned int*)next - 2) = (unsigned int)cycle;
        pValue[1] = (unsigned __int64)next;
    }

    if (jobQueue != nullptr && threadPool != nullptr)
        hkbWorld_stepMultithreaded(this, deltaTime, jobQueue, threadPool);
    else
        hkbWorld_stepSingleThreaded(this, deltaTime);

    pValue = (unsigned __int64*)TlsGetValue(hkMonitorStream_m_instance);
    cur = (unsigned __int64*)pValue[1];
    if ((unsigned __int64)cur < pValue[3])
    {
        *cur = (unsigned __int64)str_Et;
        unsigned __int64 cycle = __rdtsc();
        unsigned __int64* next = cur + 2;
        *((unsigned int*)next - 2) = (unsigned int)cycle;
        pValue[1] = (unsigned __int64)next;
    }
}

// @f4 0x1418c22b0  Havok/behavior/behavior/world/hkbWorld.cpp:413
namespace ns_hkbWorld_stepSingleThreaded {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) throw() {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() throw() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

class hkbCharacter;
class hkbBehaviorGraph;


class hkbBehaviorGraph {
public:
    void generate(const hkbContext &context, hkbGeneratorOutput &output, bool setCharacterPose, float timeOffset,
                  bool doUpdateActiveNodesFirst);
};

class hkbWorldListener {
public:
    virtual void f0();
    virtual void characterAddedCallback();
    virtual void characterRemovedCallback();
    virtual void characterBehaviorChangedCallback();
    virtual void activeNodesChangedCallback();
    virtual void characterActivatedCallback();
    virtual void characterDeactivatedCallback();
    virtual void eventRaisedCallback();
    virtual void postGenerateCallback(hkbCharacter *character, float deltaTime);
};

class hkbPhysicsInterface {
public:
    virtual void f0();
    virtual void f1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void createRagdollInterface();
    virtual void createCharacterController();
    virtual void createRagdollController();
    virtual void isRigidBodyInWorld();
    virtual void isCollisionEnabled();
    virtual void getGravity();
    virtual void step();
    virtual void postStep();
};

struct GenerateWorkingData {
    char m_pad[0x10];
    hkbBehaviorGraph *m_behaviorGraph;
    char m_pad2[0x60 - 0x18];
};

struct StepWorkingData {
    hkbContext *m_contexts;
    hkbGeneratorOutput *m_generatorOutputs;
    GenerateWorkingData *m_generateWorkingData;
    hkInt32 m_numCharacters;
    hkReal m_deltaTime;
};

class hkbWorld : public hkReferencedObject {
public:
    void stepSingleThreaded(hkReal deltaTime);

protected:
    void allocateWorkingData(hkReal deltaTime);
    void deallocateWorkingData();
    void updateAllCharacters(hkReal deltaTime);
    void applySceneModifiers(hkbContext *contexts, hkbGeneratorOutput *generatorOutputs, hkReal deltaTime,
                             int numCharacters);
    void copyPoseToCharacters(hkbContext *contexts, hkbGeneratorOutput *generatorOutputs, hkReal deltaTime,
                              int numCharacters);
    void transferSharedEvents();

public:
    hkArray<hkRefPtr<hkReferencedObject> > m_sceneModifiers;
    hkArray<hkbCharacter *> m_characters;
    hkArray<hkbWorldListener *> m_listeners;
    char m_pad[0xf8 - 0x40];
    hkbPhysicsInterface *m_physicsInterface;
    StepWorkingData *m_workingData;
    char m_pad2[0x12c - 0x108];
    hkReal m_deltaTime;
    hkUint8 m_simulationState;
};

// src: PC_PDB_2019 0x1418c22b0
void hkbWorld::stepSingleThreaded(hkReal deltaTime) {
    if (m_simulationState != 1 && m_simulationState != 3) {
        m_deltaTime = deltaTime;
        hkMonitorStream::getInstance().timer("TtstepSt");
        allocateWorkingData(deltaTime);
        updateAllCharacters(deltaTime);
        for (int i = 0; i < m_workingData->m_numCharacters; i++) {
            m_workingData->m_generateWorkingData[i].m_behaviorGraph->generate(
                m_workingData->m_contexts[i], m_workingData->m_generatorOutputs[i], false, 0.0f, false);
        }
        applySceneModifiers(m_workingData->m_contexts, m_workingData->m_generatorOutputs,
                            m_workingData->m_deltaTime, m_workingData->m_numCharacters);
        copyPoseToCharacters(m_workingData->m_contexts, m_workingData->m_generatorOutputs, deltaTime,
                             m_workingData->m_numCharacters);
        transferSharedEvents();
        deallocateWorkingData();
        if (m_simulationState == 2)
            m_simulationState = 1;
        if (m_physicsInterface)
            m_physicsInterface->postStep();
        hkMonitorStream::getInstance().timer(str_Et);
    }
    hkMonitorStream::getInstance().timer("TtpostGenCb");
    for (int i = 0; i < m_listeners.getSize(); i++) {
        for (int j = 0; j < m_characters.getSize(); j++)
            m_listeners[i]->postGenerateCallback(m_characters[j], deltaTime);
    }
    hkMonitorStream::getInstance().timer(str_Et);
}
}   // namespace ns_hkbWorld_stepSingleThreaded

// @f4 0x1418c2540  Havok/behavior/behavior/world/hkbWorld.cpp:482
namespace ns_hkbWorld_stepMultithreaded {
struct hkbWorld;
struct Object2;
struct Object3;
struct hkThreadPool;

struct hkbWorld
{
    uint8_t pad0[0x12c];
    float m_previousTimestep;
    void stepMultithreaded(float apArg2, void* apArg3, hkThreadPool& apArg4);
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8;
    uint8_t pad10[0x8];
    void* m18;
};

struct Object3
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    void* m10;
};

struct hkThreadPool
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void processJobQueue(void*, int);
    virtual void processTaskQueue();
    virtual void isProcessing();
    virtual void waitForCompletion();
};

extern int hkMonitorStream_m_instance;
extern unsigned char str_lt[];
extern unsigned char str_LthkbWorld_stepMultithreaded[];
extern unsigned char str_Stbegin[];
extern unsigned char str_Ststage1[];
extern unsigned char str_Ststage2[];
extern unsigned char str_Ststage3[];
extern void* imp_TlsGetValue[];

void hkbWorld_beginStepMultithreaded(hkbWorld*, float);
unsigned char hkbWorld_getMoreJobsMultithreaded(hkbWorld*, void*);
void hkJobQueue_processAllJobs(void*, unsigned char);

void hkbWorld::stepMultithreaded(float deltaTime, void* jobQueue, hkThreadPool& threadPool)
{
    Object2* tls;
    Object3* entry;
    uint64_t stamp;
    unsigned char more;

    m_previousTimestep = deltaTime;

    tls = (Object2*)((void* (*)(int))imp_TlsGetValue[0])(hkMonitorStream_m_instance);
    if (tls->m8 < tls->m18)
    {
        entry = tls->m8;
        entry->m0 = str_LthkbWorld_stepMultithreaded;
        entry->m10 = str_Stbegin;
        stamp = __rdtsc();
        entry->m8 = (int)stamp;
        tls->m8 = (Object3*)((uint8_t*)entry + 0x18);
    }

    hkbWorld_beginStepMultithreaded(this, deltaTime);

    tls = (Object2*)((void* (*)(int))imp_TlsGetValue[0])(hkMonitorStream_m_instance);
    if (tls->m8 < tls->m18)
    {
        entry = tls->m8;
        entry->m0 = str_Ststage1;
        stamp = __rdtsc();
        entry->m8 = (int)stamp;
        tls->m8 = (Object3*)((uint8_t*)entry + 0x10);
    }

    int count = 0;
    more = hkbWorld_getMoreJobsMultithreaded(this, jobQueue);
    if (more != 0)
    {
        void* stage2 = str_Ststage2;
        void* stage3 = str_Ststage3;
        do
        {
            threadPool.processJobQueue(jobQueue, 15);
            hkJobQueue_processAllJobs(jobQueue, 1);
            threadPool.waitForCompletion();
            count = count + 1;
            if (count == 1)
            {
                tls = (Object2*)((void* (*)(int))imp_TlsGetValue[0])(hkMonitorStream_m_instance);
                entry = tls->m8;
                if (entry < tls->m18)
                {
                    entry->m0 = stage2;
                    stamp = __rdtsc();
                    entry->m8 = (int)stamp;
                    tls->m8 = (Object3*)((uint8_t*)entry + 0x10);
                }
            }
            else if (count == 2)
            {
                tls = (Object2*)((void* (*)(int))imp_TlsGetValue[0])(hkMonitorStream_m_instance);
                entry = tls->m8;
                if (entry < tls->m18)
                {
                    entry->m0 = stage3;
                    stamp = __rdtsc();
                    entry->m8 = (int)stamp;
                    tls->m8 = (Object3*)((uint8_t*)entry + 0x10);
                }
            }
            more = hkbWorld_getMoreJobsMultithreaded(this, jobQueue);
        } while (more != 0);
    }

    tls = (Object2*)((void* (*)(int))imp_TlsGetValue[0])(hkMonitorStream_m_instance);
    if (tls->m8 < tls->m18)
    {
        entry = tls->m8;
        entry->m0 = str_lt;
        stamp = __rdtsc();
        entry->m8 = (int)stamp;
        tls->m8 = (Object3*)((uint8_t*)entry + 0x10);
    }
}
}   // namespace ns_hkbWorld_stepMultithreaded

// @f4 0x1418c2730  Havok/behavior/behavior/world/hkbWorld.cpp:520
namespace ns_hkbWorld_beginStepMultithreaded {
struct hkbWorld;

struct hkbWorld
{
    uint8_t pad0[0x118];
    unsigned char m_enableMultithreadedUpdate; // +0x118
    unsigned char m_multithreadingStage; // +0x119
    void beginStepMultithreaded(float apArg2);
};

void hkbWorld_allocateWorkingData(void*);
void hkbWorld_updateAllCharacters(void*, float);

void hkbWorld::beginStepMultithreaded(float deltaTime)
{
    hkbWorld_allocateWorkingData(this);
    if (m_enableMultithreadedUpdate != 0)
    {
        m_multithreadingStage = 1;
        return;
    }
    hkbWorld_updateAllCharacters(this, deltaTime);
    m_multithreadingStage = 2;
}
}   // namespace ns_hkbWorld_beginStepMultithreaded

// @f4 0x1418c2790  Havok/behavior/behavior/world/hkbWorld.cpp:535
namespace ns_hkbWorld_getMoreJobsMultithreaded {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
class hkMonitorStream {
  struct TimerCommand {
    const char *m_command;
    unsigned m_time0, m_time1;
  };
  char *m_start, *m_end, *m_capacity, *m_capacityMinus16;

public:
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
  void timer(const char *label) {
    if (m_end < m_capacityMinus16) {
      TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end);
      command->m_command = label;
      command->m_time0 = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(command + 1);
    }
  }
};
class hkbCharacter;
class hkbContext {
public:
  hkbCharacter *m_character;
  char state[88];
};
struct GenerateWorkingData {
  char state[96];
};
class hkbBehaviorGraph;
class hkbWorldListener {
public:
  virtual ~hkbWorldListener();
  virtual void characterAddedCallback(hkbCharacter *);
  virtual void characterRemovedCallback(hkbCharacter *);
  virtual void characterBehaviorChangedCallback(hkbCharacter *,
                                                hkbBehaviorGraph *);
  virtual void activeNodesChangedCallback(hkbCharacter *);
  virtual void characterActivatedCallback(hkbCharacter *);
  virtual void characterDeactivatedCallback(hkbCharacter *);
  virtual void eventRaisedCallback(hkbCharacter *, const hkbEvent &, bool);
  virtual void postGenerateCallback(hkbCharacter *, float);
};
class hkbPhysicsInterface : public hkReferencedObject {
public:
  virtual class hkbRagdollInterface *
  createRagdollInterface(const class hkbCharacterSetup *,
                         const class hkRootLevelContainer &) const = 0;
  virtual class hkbCharacterController *createCharacterController(
      const struct hkbCharacterControllerSetup &,
      const struct hkbCharacterControllerInstanceSetup &) const = 0;
  virtual class hkbRagdollController *createRagdollController(
      const struct hkbRagdollControllerSetup &,
      const struct hkbRagdollControllerInstanceSetup &) const = 0;
  virtual hkBool isRigidBodyInWorld(void *) const = 0;
  virtual hkBool isCollisionEnabled(unsigned, unsigned) const = 0;
  virtual void getGravity(hkVector4f &) const = 0;
  virtual void step(float) = 0;
  virtual void endFrame();
};
struct __declspec(align(16)) hkbBehaviorJob {
  unsigned char subType, type, spu;
  unsigned short size;
  short threadAffinity;
  void *internal;
  GenerateWorkingData *m_behaviorGenerateData;
  hkbBehaviorJob(unsigned char sub, unsigned short bytes)
      : subType(sub), type(7), spu(2), size(bytes), threadAffinity(-1),
        m_behaviorGenerateData(0) {}
};
struct hkbUpdateCharacterJob : hkbBehaviorJob {
  __declspec(align(16)) hkbCharacter &m_character;
  hkbContext &m_context;
  float m_deltaTime;
  hkbUpdateCharacterJob(hkbCharacter &character, hkbContext &context,
                        float deltaTime)
      : hkbBehaviorJob(2, sizeof(*this)), m_character(character),
        m_context(context), m_deltaTime(deltaTime) {}
};
class hkJobQueue {
public:
  struct JobQueueEntry {};
  enum JobPriority { HIGH, LOW };
  void addJob(JobQueueEntry &, JobPriority);
  void add(hkbBehaviorJob &job) {
    addJob(reinterpret_cast<JobQueueEntry &>(job), LOW);
  }
};
class hkbWorld {
  struct StepWorkingData {
    hkbContext *m_contexts;
    hkbGeneratorOutput *m_generatorOutputs;
    GenerateWorkingData *m_generateWorkingData;
    int m_numCharacters;
    float m_deltaTime;
  };
  char sceneState[32];
  hkArray<hkbCharacter *> m_characters;
  hkArray<hkbWorldListener *> m_listeners;
  char linkersAndAttachments[184];
  hkbPhysicsInterface *m_physicsInterface;
  StepWorkingData *m_workingData;
  char eventState[16];
  hkBool m_enableMultithreadedUpdate;
  signed char m_multithreadingStage;
  hkBool m_isMultithreading;
  char stateAndTiming[21];
  unsigned char m_simulationState;

protected:
  void applySceneModifiers(hkbContext *, hkbGeneratorOutput *, float, int);
  void copyPoseToCharacters(hkbContext *, hkbGeneratorOutput *, float, int);
  void transferSharedEvents();
  void deallocateWorkingData();

public:
  bool getMoreJobsMultithreaded(hkJobQueue &);
};

// src: PC_PDB_2019 0x1418c2790
bool hkbWorld::getMoreJobsMultithreaded(hkJobQueue &jobQueue) {
  switch (m_multithreadingStage) {
  case 0:
    m_isMultithreading = false;
    return false;
  case 1:
    m_isMultithreading = true;
    for (int i = 0; i < m_workingData->m_numCharacters; ++i) {
      hkbCharacter &character = *m_workingData->m_contexts[i].m_character;
      hkbUpdateCharacterJob job(character, m_workingData->m_contexts[i],
                                m_workingData->m_deltaTime);
      jobQueue.add(job);
    }
    break;
  case 2:
    m_isMultithreading = true;
    for (int i = 0; i < m_workingData->m_numCharacters; ++i) {
      hkbBehaviorJob job(0, sizeof(hkbBehaviorJob));
      job.m_behaviorGenerateData = &m_workingData->m_generateWorkingData[i];
      jobQueue.add(job);
    }
    break;
  case 3: {
    m_isMultithreading = false;
    float deltaTime = m_workingData->m_deltaTime;
    applySceneModifiers(m_workingData->m_contexts,
                        m_workingData->m_generatorOutputs, deltaTime,
                        m_workingData->m_numCharacters);
    copyPoseToCharacters(m_workingData->m_contexts,
                         m_workingData->m_generatorOutputs, deltaTime,
                         m_workingData->m_numCharacters);
    transferSharedEvents();
    deallocateWorkingData();
    if (m_simulationState == 2)
      m_simulationState = 1;
    if (m_physicsInterface)
      m_physicsInterface->endFrame();
    hkMonitorStream::getInstance().timer("TtpostGenCb");
    for (int i = 0; i < m_listeners.getSize(); ++i)
      for (int j = 0; j < m_characters.getSize(); ++j)
        m_listeners[i]->postGenerateCallback(m_characters[j], deltaTime);
    hkMonitorStream::getInstance().timer(str_Et);
    m_multithreadingStage = 0;
    return false;
  }
  }
  ++m_multithreadingStage;
  return true;
}
}   // namespace ns_hkbWorld_getMoreJobsMultithreaded

// @f4 0x1418c2ad0  Havok/behavior/behavior/world/hkbWorld.cpp:164
namespace ns_hkbWorld_setPhysicsInterface {



class hkbSceneModifier : public hkReferencedObject
{
public:
    enum { FOOT_IK = 2, HAND_IK = 5 };
};
class hkbFootIkSceneModifier : public hkbSceneModifier
{
public:
    hkbPhysicsInterface* m_physicsInterface; // +0x10
};
class hkbHandIkSceneModifier : public hkbSceneModifier
{
public:
    hkbPhysicsInterface* m_physicsInterface; // +0x10
};


class hkbWorld : public hkReferencedObject
{
public:
    void setPhysicsInterface(hkbPhysicsInterface* physicsInterface);
    hkArray<hkRefPtr<hkbSceneModifier> > m_sceneModifiers; // +0x10
    char pad20[0xf0 - 0x20];
    hkbAttachmentManager* m_attachmentManager;             // +0xf0
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;      // +0xf8
};

void hkbWorld::setPhysicsInterface(hkbPhysicsInterface* physicsInterface)
{
    m_physicsInterface = physicsInterface;
    if (m_attachmentManager)
        m_attachmentManager->setPhysicsInterface(physicsInterface);
    if (m_sceneModifiers.getSize() > 0)
    {
        static_cast<hkbFootIkSceneModifier*>((hkbSceneModifier*)m_sceneModifiers[hkbSceneModifier::FOOT_IK])->m_physicsInterface = m_physicsInterface;
        static_cast<hkbHandIkSceneModifier*>((hkbSceneModifier*)m_sceneModifiers[hkbSceneModifier::HAND_IK])->m_physicsInterface = m_physicsInterface;
    }
}
}   // namespace ns_hkbWorld_setPhysicsInterface

// @f4 0x1418c2d20  Havok/behavior/behavior/world/hkbWorld.cpp:346
struct SubObject;

struct Owner
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    SubObject* unk80;
};

struct SubObject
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
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint8_t unk1a8;
    uint8_t unk1a9;
    uint8_t unk1aa;
    uint8_t enabled;
};

void hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors(Owner* owner);
void hkbBehaviorLinkingUtils_removeAnnotationTriggers(SubObject* sub);

void hkbWorld_unlink(void* unused, Owner* owner)
{
    SubObject* sub = owner->unk80;
    if (sub != 0 && sub->enabled != 0)
    {
        hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors(owner);
        hkbBehaviorLinkingUtils_removeAnnotationTriggers(sub);
    }
}

// @f4 0x1418c2d60  Havok/behavior/behavior/world/hkbWorld.cpp:362
namespace ns_hkbWorld_getEventId {
struct hkbWorld;

struct hkbWorld
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    void getEventId(void* apArg2);
};

void hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void*, void*, __int64);

void hkbWorld::getEventId(void* name)
{
    hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&m50, name, -1);
}
}   // namespace ns_hkbWorld_getEventId

// @f4 0x1418c2d80  Havok/behavior/behavior/world/hkbWorld.cpp:367
namespace ns_hkbWorld_getEventName {
struct hkbWorld
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_sceneModifiers_m_data;
    uint64_t unk18;
    uint64_t m_characters_m_data;
    uint64_t unk28;
    uint64_t m_listeners_m_data;
    uint64_t unk38;
    uint64_t* m_eventLinker_m_idToNameMap_m_data;
    int32_t m_eventLinker_m_idToNameMap_m_size;
    uint64_t getEventName(int32_t index) const;
};

uint64_t hkbWorld::getEventName(int32_t id) const
{
    if (id < 0 || id >= m_eventLinker_m_idToNameMap_m_size)
        return 0;
    return m_eventLinker_m_idToNameMap_m_data[id] & 0xfffffffffffffffe;
}
}   // namespace ns_hkbWorld_getEventName

// @f4 0x1418c2db0  Havok/behavior/behavior/world/hkbWorld.cpp:379
namespace ns_hkbWorld_getVariableId {
template <class OPS, class A>
class hkCachedHashMap {
public:
    uintptr_t getWithDefault(uintptr_t key, uintptr_t def) const;
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};
class hkbSymbolLinker : public hkReferencedObject {
public:
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_nameToIdMap;   // 10
    uint64_t unk20;
};
class hkbWorld : public hkReferencedObject {
public:
    int getVariableId(const char* name) const;
    uint64_t m_sceneModifiers_m_data;
    uint64_t unk18;
    uint64_t m_characters_m_data;
    uint64_t unk28;
    uint64_t m_listeners_m_data;
    uint64_t unk38;
    uint64_t m_eventLinker_m_idToNameMap_m_data;
    uint64_t unk48;
    uint64_t m_eventLinker_m_nameToIdMap_m_map_m_elem;
    uint64_t unk58;
    uint64_t unk60;
    hkbSymbolLinker m_variableLinker;   // 68
};

// src: PC_PDB_2019 0x1418c2db0
int hkbWorld::getVariableId(const char* name) const {
    return static_cast<int>(m_variableLinker.m_nameToIdMap.getWithDefault(reinterpret_cast<uintptr_t>(name), static_cast<uintptr_t>(-1)));
}
}   // namespace ns_hkbWorld_getVariableId

// @f4 0x1418c2dd0  Havok/behavior/behavior/world/hkbWorld.cpp:384
namespace ns_hkbWorld_getVariableName {
struct hkbWorld
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_sceneModifiers_m_data;
    uint64_t unk18;
    uint64_t m_characters_m_data;
    uint64_t unk28;
    uint64_t m_listeners_m_data;
    uint64_t unk38;
    uint64_t m_eventLinker_m_idToNameMap_m_data;
    uint64_t unk48;
    uint64_t m_eventLinker_m_nameToIdMap_m_map_m_elem;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t* m_variableLinker_m_idToNameMap_m_data;
    int32_t m_variableLinker_m_idToNameMap_m_size;
    uint64_t getVariableName(int32_t index);
};

uint64_t hkbWorld::getVariableName(int32_t id)
{
    if (id < 0 || id >= m_variableLinker_m_idToNameMap_m_size)
        return 0;
    return m_variableLinker_m_idToNameMap_m_data[id] & 0xfffffffffffffffe;
}
}   // namespace ns_hkbWorld_getVariableName

// @f4 0x1418c3300  Havok/behavior/behavior/world/hkbWorld.cpp:810
namespace ns_hkbWorld_deallocateWorkingData {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
extern void hkMapBase_clearAndDeallocate_uint64(void *self, hkMemoryAllocator &alloc);
extern void hkMapBase_dtor_uint64(void *self);
extern void hkbContext_dtor(void *self);

struct GenerateWorkingData {
  char state[0x60];
};
struct OutputEntry {
  void *m_data;
  hkBool m_owned;
  char pad[7];
};
class hkbWorld {
  struct StepWorkingData {
    hkbContext *m_contexts;
    OutputEntry *m_outputs;
    GenerateWorkingData *m_generateWorkingData;
    int m_numCharacters;
    float m_deltaTime;
  };
  char pad[0x100];
  StepWorkingData *m_workingData;

protected:
  void deallocateWorkingData();
};

// src: PC_PDB_2019 0x1418c3300
void hkbWorld::deallocateWorkingData() {
  if (m_workingData->m_numCharacters > 0) {
    for (int i = 0; i < m_workingData->m_numCharacters; ++i) {
      GenerateWorkingData &data = m_workingData->m_generateWorkingData[i];
      hkMapBase_clearAndDeallocate_uint64(&data, hkContainerHeapAllocator_s_alloc);
      hkMapBase_dtor_uint64(&data);
    }
    const int numData = m_workingData->m_numCharacters;
    GenerateWorkingData *dataArray = m_workingData->m_generateWorkingData;
    hkMemoryRouter::getInstance().heap().blockFree(dataArray, numData * (int)sizeof(GenerateWorkingData));
    for (int i = 0; i < m_workingData->m_numCharacters; ++i) {
      const OutputEntry &entry = m_workingData->m_outputs[i];
      if (entry.m_owned) {
        void *p = entry.m_data;
        hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), p);
      }
    }
    const int numOut = m_workingData->m_numCharacters;
    OutputEntry *outArray = m_workingData->m_outputs;
    hkMemoryRouter::getInstance().heap().blockFree(outArray, numOut * (int)sizeof(OutputEntry));
    for (int i = 0; i < m_workingData->m_numCharacters; ++i) {
      hkbContext_dtor(&m_workingData->m_contexts[i]);
    }
    const int numCtx = m_workingData->m_numCharacters;
    hkbContext *ctxArray = m_workingData->m_contexts;
    hkMemoryRouter::getInstance().heap().blockFree(ctxArray, numCtx * (int)sizeof(hkbContext));
  }
  StepWorkingData *workingData = m_workingData;
  hkMemoryRouter::getInstance().heap().blockFree(workingData, sizeof(StepWorkingData));
  m_workingData = 0;
}
}   // namespace ns_hkbWorld_deallocateWorkingData

// @f4 0x1418c34d0  Havok/behavior/behavior/world/hkbWorld.cpp:843
namespace ns_hkbWorld_updateAllCharacters {
class hkbCharacter;
class hkbWorld;
struct hkbContext;
extern void hkbWorld_updateCharacter(float deltaTime, const hkbContext& context, hkbCharacter& character, hkbWorld* world);
struct hkbContext { hkbCharacter* m_character; char pad[0x58]; };
struct StepWorkingData { hkbContext* m_contexts; void* a; void* b; int m_numCharacters; float m_deltaTime; };
class hkbWorld {
public:
    void updateAllCharacters(float deltaTime);
    char pad[0x100];
    StepWorkingData* m_workingData;
};

// src: PC_PDB_2019 0x1418c34d0
void hkbWorld::updateAllCharacters(float deltaTime)
{
    for (int i = 0; i < m_workingData->m_numCharacters; i++) {
        hkbWorld_updateCharacter(deltaTime, m_workingData->m_contexts[i], *m_workingData->m_contexts[i].m_character, this);
    }
}
}   // namespace ns_hkbWorld_updateAllCharacters

// @f4 0x1418c3560  Havok/behavior/behavior/world/hkbWorld.cpp:851
namespace ns_hkbWorld_updateCharacter {
class hkbWorld;
struct Object;
struct Object2;
struct hkbCharacter;
struct hkbBehaviorGraph;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

class hkbRagdollDriver;
struct hkbCharacter
{
    uint8_t pad0[0x40];
    hkbRagdollDriver* m_ragdollDriver; // +0x40
    uint8_t pad48[0x38];
    hkbBehaviorGraph* m_behaviorGraph; // +0x80
    uint8_t pad88[0x30];
    hkbEventQueue* m_eventQueue; // +0xb8
};

struct hkbBehaviorGraph
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void* update(void*, float);
};


extern int hkMonitorStream_m_instance;
void* hkbRagdollDriver_preGenerate(void*, void*, float);
void* hkbBehaviorGraph_handleEvents(void*, void*, void*);
void* hkbWorld_notifyListenersOfEvents(void*, void*, void*, unsigned char);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void hkbWorld_updateCharacter(float deltaTime, void* context, hkbCharacter& character, hkbWorld* world)
{
    Object* result = TlsGetValue(hkMonitorStream_m_instance);
    if (result->m8 < result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "TthkbWorld::updateCharacter";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    hkbBehaviorGraph* value6 = character.m_behaviorGraph;
    void* value7 = character.m_eventQueue;
    if (world != 0)
    {
        void* value3 = value6;
        void* value4 = value7;
        hkbWorld_notifyListenersOfEvents(world, &character, value7, 0);
        value6 = (hkbBehaviorGraph*)value3;
        value7 = value4;
    }
    hkbBehaviorGraph_handleEvents(value6, context, value7);
    value6->update(context, deltaTime);
    if (world != 0)
    {
        hkbWorld_notifyListenersOfEvents(world, &character, value7, 1);
    }
    hkbBehaviorGraph_handleEvents(value6, context, value7);
    if (character.m_ragdollDriver != 0)
    {
        hkbRagdollDriver_preGenerate(character.m_ragdollDriver, context, 0.0f);
    }
    Object* result8 = TlsGetValue(hkMonitorStream_m_instance);
    if (result8->m8 < result8->m18)
    {
        Object2* value14 = result8->m8;
        result8->m8->m0 = "Et";
        value14->m8 = (int)__rdtsc();
        result8->m8 = (Object2*)&value14->m10;
    }
}
}   // namespace ns_hkbWorld_updateCharacter

// @f4 0x1418c42c0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbSceneModifier {
// hkArrayUtil_destruct_hkRefPtr_hkbSceneModifier: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;


// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkbSceneModifier(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkbSceneModifier<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbSceneModifier

// @f4 0x1418c4350  Havok/common/base/memory/router/hkMemoryRouter.h:320
namespace ns_hkAllocateChunk_hkbWorld_StepWorkingData {
// src: PC_PDB_2019 0x1418c4350

// The per-thread allocator index and the allocator interface it hands out.
extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual void* Alloc(int numBytes, int alignment);
    virtual void* AllocateChunk(int numBytes);
};

struct hkThreadLocalAllocator
{
    unsigned char m_unk000[0x58];   // 0x00
    hkMemoryAllocator* m_allocator;  // 0x58
};

namespace hkbWorld
{

struct StepWorkingData
{
    void* m_contexts;             // 0x00
    void* m_generatorOutputs;     // 0x08
    void* m_generateWorkingData;  // 0x10
    int m_numCharacters;          // 0x18
    float m_deltaTime;            // 0x1c
};

}  // namespace hkbWorld

template <typename T>
T* hkAllocateChunk(int numberOfObjects, int cl)
{
    hkThreadLocalAllocator* tls = (hkThreadLocalAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return (T*)tls->m_allocator->AllocateChunk(numberOfObjects * (int)sizeof(T));
}

template hkbWorld::StepWorkingData* hkAllocateChunk<hkbWorld::StepWorkingData>(int numberOfObjects,
                                                                               int chunkLimit);
}   // namespace ns_hkAllocateChunk_hkbWorld_StepWorkingData

// @f4 0x1418c4380  Havok/common/base/memory/router/hkMemoryRouter.h:320
namespace ns_hkAllocateChunk_hkbBehaviorGraph_GenerateWorkingData {
// src: PC_PDB_2019 0x1418c4380
// Allocates a chunk of hkbContext objects from the thread-local memory manager.

extern unsigned int hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkMemoryAllocator
{
    virtual void* v00();
    virtual void* allocate(unsigned int bytes);
};

struct ThreadData
{
    char before[0x58];
    hkMemoryAllocator* manager;
};

void* hkAllocateChunk_hkbBehaviorGraph_GenerateWorkingData(int numberOfObjects, int cl)
{
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    (void)cl;
    return data->manager->allocate((unsigned int)(numberOfObjects * 96));
}
}   // namespace ns_hkAllocateChunk_hkbBehaviorGraph_GenerateWorkingData

// @f4 0x1418c43b0  Havok/common/base/memory/router/hkMemoryRouter.h:320
namespace ns_hkAllocateChunk_hkbContext {
// src: PC_PDB_2019 0x1418c43b0
// Allocates a chunk of hkbContext objects from the thread-local memory manager.

extern unsigned int hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkMemoryAllocator
{
    virtual void* v00();
    virtual void* allocate(unsigned int bytes);
};

struct ThreadData
{
    char before[0x58];
    hkMemoryAllocator* manager;
};

void* hkAllocateChunk_hkbBehaviorGraph_GenerateWorkingData(int numberOfObjects, int cl)
{
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    (void)cl;
    return data->manager->allocate((unsigned int)(numberOfObjects * 96));
}
}   // namespace ns_hkAllocateChunk_hkbContext

// @f4 0x1418c43e0  Havok/common/base/memory/router/hkMemoryRouter.h:320
namespace ns_hkAllocateChunk_hkbGeneratorOutput {
// src: PC_PDB_2019 0x1418c43e0

// The per-thread allocator index and the allocator interface it hands out.
extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual void* Alloc(int numBytes, int alignment);
    virtual void* AllocateChunk(int numBytes);
};

struct hkThreadLocalAllocator
{
    unsigned char m_unk000[0x58];   // 0x00
    hkMemoryAllocator* m_allocator;  // 0x58
};

namespace hkbWorld
{

struct GeneratorOutput
{
    void* m_tracks;      // 0x00
    bool m_deleteTracks;  // 0x08
};

}  // namespace hkbWorld

template <typename T>
T* hkAllocateChunk(int numberOfObjects, int cl)
{
    hkThreadLocalAllocator* tls = (hkThreadLocalAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return (T*)tls->m_allocator->AllocateChunk(numberOfObjects * (int)sizeof(T));
}

template hkbWorld::GeneratorOutput* hkAllocateChunk<hkbWorld::GeneratorOutput>(int numberOfObjects,
                                                                               int chunkLimit);
}   // namespace ns_hkAllocateChunk_hkbGeneratorOutput

// @f4 0x1418c4410  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkbCharacter {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkbCharacter;

class hkLifoAllocator {
public:
    uint8_t pad00[0x10];
    int m_slabSize;
    uint8_t pad14[0x04];
    void* m_cur;
    void* m_end;

    void* allocate(int numBytes) {
        char* cur = static_cast<char*>(m_cur);
        char* next = cur + numBytes;
        if (numBytes <= m_slabSize && next <= m_end) {
            m_cur = next;
            return cur;
        }
        return allocateFromNewSlab(numBytes);
    }

protected:
    void* allocateFromNewSlab(int numBytes);
};

// src: PC_PDB_2019 0x1418c4410
template <typename T>
T* hkAllocateStack(int n, const char* what) {
    (void)what;
    hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = ((n * static_cast<int>(sizeof(T))) + 127) & ~127;
    return static_cast<T*>(alloc->allocate(numBytes));
}

template hkbCharacter** hkAllocateStack<hkbCharacter*>(int n, const char* what);
}   // namespace ns_hkAllocateStack_hkbCharacter

// @f4 0x1418c4460  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkbSceneModifier {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1418c4460)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkbSceneModifier(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkbSceneModifier

// @f4 0x1418c44b0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkbSceneCharacters_SceneCharacterInfo {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_hkbSceneCharacters_SceneCharacterInfo(int n)
{
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(n * 24);
}
}   // namespace ns_hkAllocateStack_hkbSceneCharacters_SceneCharacterInfo

// @f4 0x1418c4500  Havok/common/base/memory/router/hkMemoryRouter.h:327
namespace ns_hkDeallocateChunk_hkbWorld_StepWorkingData {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* arg, uint32_t offset);
};

struct ThreadData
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
    hkMemoryAllocator* dispatcher;
};

void hkDeallocateChunk_hkbWorld_StepWorkingData(void* ptr, uint32_t numberOfObjects)
{
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    data->dispatcher->blockFree(ptr, numberOfObjects << 5);
}
}   // namespace ns_hkDeallocateChunk_hkbWorld_StepWorkingData

// @f4 0x1418c4540  Havok/common/base/memory/router/hkMemoryRouter.h:327
namespace ns_hkDeallocateChunk_hkbBehaviorGraph_GenerateWorkingData {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* arg, uint32_t count);
};

struct TlsBlock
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
    hkMemoryAllocator* target;
};

void hkDeallocateChunk_hkbBehaviorGraph_GenerateWorkingData(void* ptr, uint32_t numberOfObjects)
{
    TlsBlock* tlsBlock = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    tlsBlock->target->blockFree(ptr, numberOfObjects * 96);
}
}   // namespace ns_hkDeallocateChunk_hkbBehaviorGraph_GenerateWorkingData

// @f4 0x1418c4580  Havok/common/base/memory/router/hkMemoryRouter.h:327
namespace ns_hkDeallocateChunk_hkbContext {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void invoke(void* arg, uint32_t count);
};

struct TlsBlock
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
    hkMemoryAllocator* target;
};

void hkDeallocateChunk_hkbContext(void* ptr, uint32_t numberOfObjects)
{
    TlsBlock* tlsBlock = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    tlsBlock->target->invoke(ptr, numberOfObjects * 96);
}
}   // namespace ns_hkDeallocateChunk_hkbContext

// @f4 0x1418c45c0  Havok/common/base/memory/router/hkMemoryRouter.h:327
namespace ns_hkDeallocateChunk_hkbGeneratorOutput {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator
{
    virtual void unk00() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree(void* arg, uint32_t tableIndex) = 0;
};

struct ThreadContext
{
    void* m_data;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    hkMemoryAllocator* dispatcher;
};

void hkDeallocateChunk_hkbGeneratorOutput(void* ptr, uint32_t numberOfObjects)
{
    ThreadContext* context = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    context->dispatcher->blockFree(ptr, numberOfObjects << 4);
}
}   // namespace ns_hkDeallocateChunk_hkbGeneratorOutput

// @f4 0x1418c4600  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkbCharacter {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1418c4600)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hkbCharacter(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbCharacter

// @f4 0x1418c4670  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkbSceneModifier {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1418c4670)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hkbSceneModifier(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbSceneModifier

// @f4 0x1418c46e0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkbSceneCharacters_SceneCharacterInfo {
extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

void hkLifoAllocator_slowBlockFree(void* allocator, void* memory, int size);

namespace hkbSceneCharacters {

struct SceneCharacterInfo
{
    long long m_a;
    long long m_b;
    long long m_c;
};

}

template <class T> void hkDeallocateStack(T* memory, int count);

// src: PC_PDB_2019 0x1418c46e0
template <>
void hkDeallocateStack<hkbSceneCharacters::SceneCharacterInfo>(hkbSceneCharacters::SceneCharacterInfo* memory, int count)
{
    int bytes = (count * (int)sizeof(hkbSceneCharacters::SceneCharacterInfo) + 127) & ~127;
    void* allocator = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (bytes + 15) & ~15;
    if (bytes <= *(int*)((char*)allocator + 0x10))
    {
        void* newTop = (char*)memory + aligned;
        if (newTop == *(void**)((char*)allocator + 0x18) &&
            *(void**)((char*)allocator + 0x28) != memory)
        {
            *(void**)((char*)allocator + 0x18) = memory;
            return;
        }
    }
    hkLifoAllocator_slowBlockFree(allocator, memory, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbSceneCharacters_SceneCharacterInfo

// @f4 0x1418c4910  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_hkbSceneModifier_ctor {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }

};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};
class hkbSceneModifier;

// src: PC_PDB_2019 0x1418c4910
template <>
hkLocalBuffer<hkbSceneModifier*>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (capacity * static_cast<int>(sizeof(hkbSceneModifier*)) + 127) & ~127;
    m_data = reinterpret_cast<hkbSceneModifier**>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace ns_hkLocalBuffer_hkbSceneModifier_ctor

// @f4 0x1418c4970  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_hkbSceneCharacters_SceneCharacterInfo_ctor {
// src: PC_PDB_2019 0x1418c4970

extern "C" DWORD hkMemoryRouter_s_memoryRouter;

namespace hkbSceneCharacters
{
struct SceneCharacterInfo
{
    unsigned char m_storage[24];
};
}

class hkLifoAllocator
{
public:
    void* allocate(int byteCount)
    {
        int rounded = (byteCount + 0x7f) & ~0x7f;
        char* block = m_current;
        char* next = block + rounded;
        if (rounded <= m_slabSize && next <= m_slabEnd)
        {
            m_current = next;
            return block;
        }
        return allocateFromNewSlab(rounded);
    }

protected:
    void* allocateFromNewSlab(int byteCount);

private:
    unsigned char m_reserved[0x10];
    int m_slabSize;
    unsigned char m_reserved2[4];
    char* m_current;
    char* m_slabEnd;
};

template<class T>
class hkLocalBuffer
{
public:
    hkLocalBuffer(int capacity, const char* what);

    T* m_data;
    int m_size;
};

template<class T>
hkLocalBuffer<T>::hkLocalBuffer(int capacity, const char* what)
{
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    m_data = (T*)allocator->allocate((int)sizeof(T) * capacity);
    m_size = capacity;
}

template hkLocalBuffer<hkbSceneCharacters::SceneCharacterInfo>::hkLocalBuffer(int, const char*);
}   // namespace ns_hkLocalBuffer_hkbSceneCharacters_SceneCharacterInfo_ctor

// @f4 0x1418c49e0  Havok/common/base/container/pointermap/hklocalpointermap.h:21
namespace ns_hkLocalPointerMap_hkbCharacter_int_hkContainerHeapAllocator_ctor {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

struct hkLocalPointerMap {
    char pad[0x10];
    void* m_storage;
    int m_sizeInBytes;

    void* init(void* buf, int bytes);   // src: reasoned
    hkLocalPointerMap* hkLocalPointerMap_hkbCharacter_int_hkContainerHeapAllocator_ctor(int numKeys);
};
int hkMapBase_getSizeInBytesFor(int numKeys);
void hkMapBase_init_uint64(void* self, void* buf, int bytes);

hkLocalPointerMap* hkLocalPointerMap::hkLocalPointerMap_hkbCharacter_int_hkContainerHeapAllocator_ctor(int numKeys)
{
    int bytes = hkMapBase_getSizeInBytesFor(numKeys);
    m_sizeInBytes = bytes;
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    m_storage = stack->fastBlockAlloc(bytes);
    hkMapBase_init_uint64(this, m_storage, m_sizeInBytes);
    return this;
}
}   // namespace ns_hkLocalPointerMap_hkbCharacter_int_hkContainerHeapAllocator_ctor

// @f4 0x1418c4a60  Havok/common/base/container/pointermap/hklocalpointermap.h:21
namespace ns_hkLocalPointerMap_ctor_hkbCharacter {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

struct hkLocalPointerMap {
    char pad[0x10];
    void* m_storage;
    int m_sizeInBytes;

    void* init(void* buf, int bytes);   // src: reasoned
    hkLocalPointerMap* hkLocalPointerMap_ctor(int numKeys);
};
int hkMapBase_getSizeInBytesFor(int numKeys);
void hkMapBase_init_uint64(void* self, void* buf, int bytes);

hkLocalPointerMap* hkLocalPointerMap::hkLocalPointerMap_ctor(int numKeys)
{
    int bytes = hkMapBase_getSizeInBytesFor(numKeys);
    m_sizeInBytes = bytes;
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    m_storage = stack->fastBlockAlloc(bytes);
    hkMapBase_init_uint64(this, m_storage, m_sizeInBytes);
    return this;
}
}   // namespace ns_hkLocalPointerMap_ctor_hkbCharacter

// @f4 0x1418c4ce0
namespace ns_hkbSharedEventQueue_ctor {
struct hkbSharedEventQueue;

struct hkbSharedEventQueue
{
    void* m_queue_m_data; // +0x0
    int m_queue_m_size; // +0x8
    unsigned int m_queue_m_capacityAndFlags; // +0xc
    unsigned char m10; // +0x10
};

void hkCriticalSection_ctor(void*, int);

void* hkbSharedEventQueue_ctor(hkbSharedEventQueue* apArg1)
{
    apArg1->m_queue_m_capacityAndFlags = 0x80000000;
    apArg1->m_queue_m_data = 0;
    apArg1->m_queue_m_size = 0;
    hkCriticalSection_ctor(&apArg1->m10, 0);
    return apArg1;
}
}   // namespace ns_hkbSharedEventQueue_ctor

// @f4 0x1418c4d50  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkbSceneCharacters {
// src: PC_PDB_2019 0x140060630 (twin 0x1418c4d50)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkbSceneCharacters

// @f4 0x1418c4db0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbWorldListener_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418c4db0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbWorldListener_hkContainerHeapAllocator_dtor

// @f4 0x1418c4e10  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbSharedEventQueue_QueueEntry_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418c4e10)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[5];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbSharedEventQueue_QueueEntry_hkContainerHeapAllocator_dtor

// @f4 0x1418c4e70  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRefPtr_hkbSceneModifier_hkContainerHeapAllocator_dtor {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}


// src: PC_PDB_2019 0x1418c4e70
template <>
hkArray<hkRefPtr<hkbSceneModifier>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkbSceneModifier_hkContainerHeapAllocator_dtor

// @f4 0x1418c5040  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_hkbSceneModifier_dtor {
// src: PC_PDB_2019 0x1418c5040

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern int hkMemoryRouter_s_memoryRouter;

class Buffer;

class hkLifoAllocator {
public:
    char m_pad[0x10];
    int m_maxSize;
    char* m_current;
    char* m_end;
    char* m_field28;

protected:
    void slowBlockFree(void* ptr, int size);

    friend void hkLocalBuffer_hkbSceneModifier_dtor(Buffer* self);
};

class Buffer {
public:
    void* m_data;
    int m_size;
};

void hkLocalBuffer_hkbSceneModifier_dtor(Buffer* self) {
    int count = self->m_size;
    char* data = static_cast<char*>(self->m_data);
    int size = (count * static_cast<int>(sizeof(void*)) + 0x7f) & ~0x7f;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (size + 0xf) & ~0xf;
    if (size > allocator->m_maxSize || data + aligned != allocator->m_current ||
        allocator->m_field28 == data) {
        allocator->slowBlockFree(data, aligned);
        return;
    }
    allocator->m_current = data;
}
}   // namespace ns_hkLocalBuffer_hkbSceneModifier_dtor

// @f4 0x1418c50b0  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_hkbSceneCharacters_SceneCharacterInfo_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocatorState {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocatorState* allocator, void* p, int numBytes);

namespace hkbSceneCharacters
{
struct SceneCharacterInfo
{
    char data[24];
};
}

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    ~hkLocalBuffer();
};

// src: PC_PDB_2019 0x1418c50b0
template <>
hkLocalBuffer<hkbSceneCharacters::SceneCharacterInfo>::~hkLocalBuffer()
{
    int count = m_size;
    hkbSceneCharacters::SceneCharacterInfo* data = m_data;
    unsigned long tlsIndex = hkMemoryRouter_s_memoryRouter;
    int scaledCount = count + count * 2;
    int numBytes = scaledCount * 8 + 127;
    numBytes &= 0xffffff80;
    hkLifoAllocatorState* allocator = static_cast<hkLifoAllocatorState*>(TlsGetValue(tlsIndex));
    int alignedBytes = (numBytes + 15) & 0xfffffff0;
    if (numBytes <= allocator->m_slabSize &&
        reinterpret_cast<char*>(data) + alignedBytes == allocator->m_cur &&
        allocator->m_firstNonLifoEnd != data) {
        allocator->m_cur = data;
    } else {
        hkLifoAllocator_slowBlockFree(allocator, data, alignedBytes);
    }
}
}   // namespace ns_hkLocalBuffer_hkbSceneCharacters_SceneCharacterInfo_dtor

// @f4 0x1418c5120  Havok/common/base/container/pointermap/hklocalpointermap.h:28
namespace ns_hkLocalPointerMap_hkbCharacter_int_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1418c5120
extern "C" void hkMapBase_clearAndDeallocate_uint64(void* self, void* alloc);
extern "C" void hkLifoAllocator_slowBlockFree(void* arena, void* p, int n);
extern "C" void hkMapBase_dtor_uint64(void* self);
extern "C" void* (__stdcall *imp_TlsGetValue)(unsigned long idx);
extern "C" unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
struct TlsArena { char pad[0x10]; int limit; char pad2[0x4]; void* end; char pad3[0x8]; void* cur; };
class hkbCharacter;
struct hkContainerHeapAllocator {};
template<class T, class I, class A> struct hkLocalPointerMap {
    void* reserved0;
    void* reserved1;
    void* data;
    int size;
    ~hkLocalPointerMap();
};
typedef hkLocalPointerMap<const hkbCharacter*, int, hkContainerHeapAllocator> Map;
Map::~hkLocalPointerMap() {
    hkMapBase_clearAndDeallocate_uint64(this, hkContainerHeapAllocator_s_alloc);
    int n = ((int)size + 0x7f) & 0xffffff80;
    void* p = data;
    TlsArena* a = (TlsArena*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int rounded = (n + 0xf) & 0xfffffff0;
    if (n <= a->limit && (char*)p + rounded == a->end && a->cur != p) {
        a->end = p;
    } else {
        hkLifoAllocator_slowBlockFree(a, p, rounded);
    }
    hkMapBase_clearAndDeallocate_uint64(this, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(this);
}
}   // namespace ns_hkLocalPointerMap_hkbCharacter_int_hkContainerHeapAllocator_dtor

// @f4 0x1418c51b0  Havok/common/base/container/pointermap/hklocalpointermap.h:28
namespace ns_hkLocalPointerMap_dtor_hkbCharacter {
// src: PC_PDB_2019 0x1418c51b0
extern "C" void hkMapBase_clearAndDeallocate_uint64(void* self, void* alloc);
extern "C" void hkLifoAllocator_slowBlockFree(void* arena, void* p, int n);
extern "C" void hkMapBase_dtor_uint64(void* self);
extern "C" void* (__stdcall *imp_TlsGetValue)(unsigned long idx);
extern "C" unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
struct TlsArena { char pad[0x10]; int limit; char pad2[0x4]; void* end; char pad3[0x8]; void* cur; };
class hkbCharacter;
class hkbEventQueue;
struct hkContainerHeapAllocator {};
template<class T, class I, class A> struct hkLocalPointerMap {
    void* reserved0;
    void* reserved1;
    void* data;
    int size;
    ~hkLocalPointerMap();
};
typedef hkLocalPointerMap<const hkbCharacter*, hkbEventQueue*, hkContainerHeapAllocator> Map;
Map::~hkLocalPointerMap() {
    hkMapBase_clearAndDeallocate_uint64(this, hkContainerHeapAllocator_s_alloc);
    int n = ((int)size + 0x7f) & 0xffffff80;
    void* p = data;
    TlsArena* a = (TlsArena*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int rounded = (n + 0xf) & 0xfffffff0;
    if (n <= a->limit && (char*)p + rounded == a->end && a->cur != p) {
        a->end = p;
    } else {
        hkLifoAllocator_slowBlockFree(a, p, rounded);
    }
    hkMapBase_clearAndDeallocate_uint64(this, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(this);
}
}   // namespace ns_hkLocalPointerMap_dtor_hkbCharacter

// @f4 0x1418c5240  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_hkbCharacter_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x1418c5270  Havok/common/base/container/pointermap/hkpointermap.h:123
namespace ns_hkPointerMap_hkbCharacter_hkbEventQueue_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_hkbCharacter_hkbEventQueue_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_hkbCharacter_hkbEventQueue_hkContainerHeapAllocator_dtor

// @f4 0x1418c52a0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbSceneModifier_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbSceneModifier_dtor

// @f4 0x1418c5300  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbUnloadedAnimationListener_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbUnloadedAnimationListener_dtor

// @f4 0x1418c53a0
namespace ns_hkbSceneCharacters_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkMapBase_clearAndDeallocate_uint64(void* object, void* allocator);
void hkMapBase_dtor_uint64(void* object);

struct hkbSceneCharacters {
    uint64_t m_characterOutputs_m_map_m_elem;
    uint64_t unk08;
    void* m_characterInfos_m_data;
    uint32_t m_characterInfos_m_size;
    int32_t m_characterInfos_m_capacityAndFlags;
};

void hkbSceneCharacters_dtor(hkbSceneCharacters* buffer)
{
    int32_t count = buffer->m_characterInfos_m_capacityAndFlags;
    buffer->m_characterInfos_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(buffer->m_characterInfos_m_data, bytes);
    }
    buffer->m_characterInfos_m_data = 0;
    buffer->m_characterInfos_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    hkMapBase_clearAndDeallocate_uint64(buffer, &hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(buffer);
}
}   // namespace ns_hkbSceneCharacters_dtor

// @f4 0x1418c5420
namespace ns_hkbSharedEventQueue_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

typedef void (*DeleteFn)(void*);

extern uint32_t hkContainerHeapAllocator_s_alloc;
extern "C" {
    extern DeleteFn imp_DeleteCriticalSection;
}

struct hkbSharedEventQueue {
    void* m_queue_m_data;
    uint32_t m_queue_m_size;
    int32_t m_queue_m_capacityAndFlags;
    CRITICAL_SECTION criticalSection;
};

void hkbSharedEventQueue_dtor(hkbSharedEventQueue* buffer)
{
    imp_DeleteCriticalSection(&buffer->criticalSection);

    int32_t count = buffer->m_queue_m_capacityAndFlags;
    buffer->m_queue_m_size = 0;

    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 40;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(buffer->m_queue_m_data, bytes);
    }

    buffer->m_queue_m_data = 0;
    buffer->m_queue_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkbSharedEventQueue_dtor

// @f4 0x1418c5490  Havok/behavior/behavior/utils/hkbSceneModifierUtils.h:60
namespace ns_hkbAttachmentFixupSceneModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbAttachmentFixupSceneModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbAttachmentFixupSceneModifier_operator_new

// @f4 0x1418c54c0  Havok/behavior/behavior/attachment/hkbAttachmentManager.h:28
namespace ns_hkbAttachmentManager_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbAttachmentManager_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x20));
  return;
}
}   // namespace ns_hkbAttachmentManager_operator_new

// @f4 0x1418c54f0  Havok/behavior/behavior/utils/hkbSceneModifierUtils.h:45
namespace ns_hkbAttachmentSceneModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbAttachmentSceneModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbAttachmentSceneModifier_operator_new

// @f4 0x1418c5520  Havok/behavior/behavior/utils/hkbSceneModifierUtils.h:94
namespace ns_hkbCharacterControllerSceneModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbCharacterControllerSceneModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbCharacterControllerSceneModifier_operator_new

// @f4 0x1418c5560  Havok/behavior/behavior/utils/hkbSceneModifierUtils.h:143
namespace ns_hkbDockingSceneModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbDockingSceneModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbDockingSceneModifier_operator_new

// @f4 0x1418c5590  Havok/behavior/behavior/utils/hkbSceneModifierUtils.h:113
namespace ns_hkbFootIkSceneModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbFootIkSceneModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbFootIkSceneModifier_operator_new

// @f4 0x1418c55c0  Havok/behavior/behavior/utils/hkbSceneModifierUtils.h:133
namespace ns_hkbHandIkFixupSceneModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbHandIkFixupSceneModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbHandIkFixupSceneModifier_operator_new

// @f4 0x1418c55f0  Havok/behavior/behavior/utils/hkbSceneModifierUtils.h:123
namespace ns_hkbHandIkSceneModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbHandIkSceneModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbHandIkSceneModifier_operator_new

// @f4 0x1418c5620  Havok/behavior/behavior/utils/hkbSceneModifierUtils.h:76
namespace ns_hkbRagdollSceneModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbRagdollSceneModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbRagdollSceneModifier_operator_new

// @f4 0x1418c5650  Havok/behavior/behavior/event/hkbSharedEventQueue.h:24
namespace ns_hkbSharedEventQueue_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbSharedEventQueue_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x38));
  return;
}
}   // namespace ns_hkbSharedEventQueue_operator_new

// @f4 0x1418c5690  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.h:162
namespace ns_hkbBehaviorGraph_GenerateWorkingData_operator_delete {

struct hkMemoryRouter
{
	uint64_t unk00[11];
	hkMemoryAllocator* heap;  // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkbAttachmentManager
{
public:
	static void operator delete(void* p, size_t);

	uint8_t raw[0x60];
};

// src: PC_PDB_2019 0x1418c5690
void hkbAttachmentManager::operator delete(void* p, size_t)
{
	if (p) {
		hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
		router->heap->blockFree(p, sizeof(hkbAttachmentManager));
	}
}
}   // namespace ns_hkbBehaviorGraph_GenerateWorkingData_operator_delete

// @f4 0x1418c56d0  Havok/behavior/behavior/attachment/hkbAttachmentManager.h:28
namespace ns_hkbAttachmentManager_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbAttachmentManager_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x20));
  }
  return;
}
}   // namespace ns_hkbAttachmentManager_operator_delete

// @f4 0x1418c5710  Havok/behavior/behavior/context/hkbContext.h:51
namespace ns_hkbContext_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbContext_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x60));
  }
  return;
}
}   // namespace ns_hkbContext_operator_delete

// @f4 0x1418c5750  Havok/behavior/behavior/utils/hkbSceneModifierUtils.h:143
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbDockingSceneModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418c57a0  Havok/behavior/behavior/utils/hkbSceneModifierUtils.h:113
namespace ns_hkbFootIkSceneModifier_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbFootIkSceneModifier_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbFootIkSceneModifier_operator_delete

// @f4 0x1418c57f0  Havok/behavior/behavior/utils/hkbSceneModifierUtils.h:133
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbHandIkFixupSceneModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418c5840  Havok/behavior/behavior/utils/hkbSceneModifierUtils.h:123
namespace ns_hkbHandIkSceneModifier_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbHandIkSceneModifier_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbHandIkSceneModifier_operator_delete

// @f4 0x1418c5890  Havok/behavior/behavior/utils/hkbSceneModifierUtils.h:35
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbSceneModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418c58e0  Havok/behavior/behavior/event/hkbSharedEventQueue.h:24
namespace ns_hkbSharedEventQueue_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbSharedEventQueue_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x38));
  }
  return;
}
}   // namespace ns_hkbSharedEventQueue_operator_delete

// @f4 0x1418c5920  Havok/behavior/behavior/world/hkbWorld.h:64
namespace ns_hkbWorld_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbWorld_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbWorld_operator_delete

// @f4 0x1418c5a70
namespace ns_hkRefPtr_hkbSceneModifier_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1418c5a70

struct hkRefPtr {
    hkRefObj* m_pntr;
};

hkRefPtr* target(hkRefPtr* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace ns_hkRefPtr_hkbSceneModifier_scalar_deleting_dtor

// @f4 0x1418c5ae0
namespace ns_hkbBehaviorGraph_GenerateWorkingData_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMapBase_dtor_uint64(uint64_t);
extern void hkMapBase_clearAndDeallocate_uint64(uint64_t, uint64_t);

int64_t hkbBehaviorGraph_GenerateWorkingData_scalar_deleting_dtor(int64_t argument1,uint32_t argument2)
{
  int64_t value1;

  hkMapBase_clearAndDeallocate_uint64((uint64_t)(argument1), (uint64_t)(hkContainerHeapAllocator_s_alloc));
  hkMapBase_dtor_uint64((uint64_t)(argument1));
  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x60));
  }
  return argument1;
}
}   // namespace ns_hkbBehaviorGraph_GenerateWorkingData_scalar_deleting_dtor

// @f4 0x1418c5b40
namespace ns_hkbAttachmentManager_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkbAttachmentManager_dtor(void* object);

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t size);
};

struct TlsBlock
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    hkMemoryAllocator* context;
};

void* hkbAttachmentManager_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkbAttachmentManager_dtor(object);

    if ((flags & 1) != 0 && object != 0)
    {
        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->context->blockFree(object, 0x20);
    }

    return object;
}
}   // namespace ns_hkbAttachmentManager_scalar_deleting_dtor

// @f4 0x1418c5b90
namespace ns_hkbContext_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkbContext_dtor(void* arg, uint32_t flags);

struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* arg, uint32_t size);
};

struct TlsData {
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
    hkMemoryAllocator* unk58;
};

void* hkbContext_scalar_deleting_dtor(void* arg, uint32_t flags)
{
    hkbContext_dtor(arg, flags);
    if ((flags & 1) != 0 && arg != 0) {
        TlsData* tls = (TlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->unk58->blockFree(arg, 0x60);
    }
    return arg;
}
}   // namespace ns_hkbContext_scalar_deleting_dtor

// @f4 0x1418c5be0
namespace ns_hkbDockingSceneModifier_scalar_deleting_dtor {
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
}   // namespace ns_hkbDockingSceneModifier_scalar_deleting_dtor

// @f4 0x1418c5c40
namespace ns_hkbFootIkSceneModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t pad0c;
};
class hkbFootIkSceneModifier : public hkReferencedObject {
public:
    virtual ~hkbFootIkSceneModifier() {}
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSizeAndFlags == 0xffff ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
    }
    void* hkbFootIkSceneModifier_scalar_deleting_dtor(unsigned int flags);   // scalar deleting destructor (unnamed)
};

// unnamed scalar deleting destructor of hkbFootIkSceneModifier
void* hkbFootIkSceneModifier::hkbFootIkSceneModifier_scalar_deleting_dtor(unsigned int flags) {
    this->hkbFootIkSceneModifier::~hkbFootIkSceneModifier();
    if (flags & 1)
        hkbFootIkSceneModifier::operator delete(this, sizeof(hkbFootIkSceneModifier));
    return this;
}
}   // namespace ns_hkbFootIkSceneModifier_scalar_deleting_dtor

// @f4 0x1418c5ca0
namespace ns_hkbHandIkFixupSceneModifier_scalar_deleting_dtor {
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
}   // namespace ns_hkbHandIkFixupSceneModifier_scalar_deleting_dtor

// @f4 0x1418c5d00
namespace ns_hkbHandIkSceneModifier_scalar_deleting_dtor {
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
}   // namespace ns_hkbHandIkSceneModifier_scalar_deleting_dtor

// @f4 0x1418c5d60
namespace ns_hkbSceneModifier_scalar_deleting_dtor {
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
}   // namespace ns_hkbSceneModifier_scalar_deleting_dtor

// @f4 0x1418c5dc0
namespace ns_hkbSharedEventQueue_scalar_deleting_dtor {
struct hkbSharedEventQueue;
struct hkMemoryAllocator;
struct Object3;
struct Object4;

struct hkbSharedEventQueue
{
    void* m_queue_m_data; // +0x0
    int m_queue_m_size; // +0x8
    int m_queue_m_capacityAndFlags; // +0xc
    unsigned char m10; // +0x10
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*, int);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hkbSharedEventQueue_scalar_deleting_dtor(hkbSharedEventQueue* apArg1, int apArg2)
{
    DeleteCriticalSection(&apArg1->m10, apArg2);
    int value2 = apArg1->m_queue_m_capacityAndFlags;
    apArg1->m_queue_m_size = 0;
    if (value2 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_queue_m_data, ((value2 & 0x3fffffff) + (value2 & 0x3fffffff) * 4) * 8);
    }
    apArg1->m_queue_m_data = 0;
    apArg1->m_queue_m_capacityAndFlags = 0x80000000;
    if ((apArg2 & 1) != 0)
    {
        Object3* result3 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result3->m58->blockFree(apArg1, 0x38);
    }
    return apArg1;
}
}   // namespace ns_hkbSharedEventQueue_scalar_deleting_dtor

// @f4 0x1418c5e50
namespace ns_hkbWorld_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbWorld_dtor(void* self);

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
    hkbWorld_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x140 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbWorld_scalar_deleting_dtor

// @f4 0x1418c5ed0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbSceneCharacters_SceneCharacterInfo_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkbSceneCharacters_SceneCharacterInfo_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkbSceneCharacters_SceneCharacterInfo_clearAndDeallocate

// @f4 0x1418c5f30  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbWorldListener_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkbWorldListener_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkbWorldListener_clearAndDeallocate

// @f4 0x1418c5f90  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbSharedEventQueue_QueueEntry_clearAndDeallocate {

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArrayBase_hkbSharedEventQueue_QueueEntry_clearAndDeallocate(Buffer* buffer, hkMemoryAllocator* alloc)
{
    buffer->field08 = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 40;
        alloc->bufFree(buffer->data, bytes);
    }
    int32_t* countSlot = &buffer->count;
    void** dataSlot = &buffer->data;
    *countSlot = static_cast<int32_t>(0x80000000u);
    *dataSlot = 0;
}
}   // namespace ns_hkArrayBase_hkbSharedEventQueue_QueueEntry_clearAndDeallocate

// @f4 0x1418c5fe0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRefPtr_hkbSceneModifier_clearAndDeallocate {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};


struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1418c5fe0
void hkArrayBase::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbSceneModifier_clearAndDeallocate

// @f4 0x1418c60b0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbSceneCharacters_SceneCharacterInfo_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hkbSceneCharacters { struct SceneCharacterInfo; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1418c60b0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbSceneCharacters::SceneCharacterInfo*>::_pushBack(hkMemoryAllocator& alloc, hkbSceneCharacters::SceneCharacterInfo* const& t);
}   // namespace ns_hkArrayBase_hkbSceneCharacters_SceneCharacterInfo_pushBack

// @f4 0x1418c6100  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbWorldListener_pushBack {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1418c6100
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbWorldListener*>::_pushBack(hkMemoryAllocator& alloc, hkbWorldListener* const& t);
}   // namespace ns_hkArrayBase_hkbWorldListener_pushBack

// @f4 0x1418c6150  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkRefPtr_hkbSceneModifier_pushBack {


template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};


template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _pushBack(hkMemoryAllocator& alloc, const T& t);
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArrayBase<hkRefPtr<hkbSceneModifier>>;
}   // namespace ns_hkArrayBase_hkRefPtr_hkbSceneModifier_pushBack

// @f4 0x1418c6220  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkRefPtr_hkbSceneModifier_clear {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x1418c6220
void hkArrayBase::clear() {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbSceneModifier_clear

// @f4 0x1418c62d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbSceneCharacters {
// src: PC_PDB_2019 0x140060630 (twin 0x1418c62d0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkbSceneCharacters

// @f4 0x1418c6330  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbWorldListener_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1418c6330)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbWorldListener_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1418c6390  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbSharedEventQueue {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418c6390)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[5];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkbSharedEventQueue

// @f4 0x1418c63f0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbSceneModifier {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};




namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}


// src: PC_PDB_2019 0x1418c63f0
template <>
void hkArray<hkRefPtr<hkbSceneModifier>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkbSceneModifier>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbSceneModifier

// @f4 0x1418c6620  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkbSceneCharacters {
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
}   // namespace ns_hkArray_pushBack_hkbSceneCharacters

// @f4 0x1418c6680  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbWorldListener_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hkbWorldListener_hkContainerHeapAllocator_pushBack

// @f4 0x1418c66e0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkRefPtr_hkbSceneModifier_hkContainerHeapAllocator_pushBack {

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr != 0)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void pushBack(const T& t);
};

// src: PC_PDB_2019 0x1418c66e0
template <typename T, typename A>
void hkArray<T, A>::pushBack(const T& e)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = e;
	++m_size;
}

template class hkArray<hkRefPtr<hkbSceneModifier>, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_hkRefPtr_hkbSceneModifier_hkContainerHeapAllocator_pushBack
