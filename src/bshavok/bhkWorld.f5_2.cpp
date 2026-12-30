// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSReadWriteLock.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <new>
#include <intrin.h>
#include "shared/BSTArrayIteratorBase.h"
#include "NiPointer.h"
#include "shared/BSTArrayIterator.h"
#include "types/bhkNPCollisionObject.h"
#include "types/bhkTrapListener.h"

// @f4 0x141d6ec00  bshavok/bhkWorld.cpp:1418
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// The thread's current memory context id and the "physics world already locked by this thread" flag
// (thread-local, +0x9c0 and +0x1539 in the TLS block; no symbols in the map).
extern __declspec(thread) unsigned etMemContextS;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

struct BSMemoryContextScope {
    explicit BSMemoryContextScope(unsigned auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~BSMemoryContextScope() { etMemContextS = uiPrevious; }
    unsigned uiPrevious;
};

// Havok monitor stream (hkMonitorStream.h); the timer macros write a name and a time stamp.
extern unsigned long hkMonitorStream_m_instance;
struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    struct TimerCommand {
        const char* m_commandAndMonitor;
        unsigned m_time0;
    };
    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }
    bool memoryAvailable() { return m_end < m_capacityMinus16; }
    void timer(const char* name)
    {
        if (memoryAvailable()) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = name;
            h->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
};

struct hkTaskGraph {
    hkTaskGraph()
        : m_nodes(0), m_numNodes(0), m_nodesCapacityAndFlags(0x80000000), m_deps(0), m_numDeps(0), m_depsCapacityAndFlags(0x80000000)
    {
    }
    ~hkTaskGraph();
    void* m_nodes;
    int m_numNodes;
    int m_nodesCapacityAndFlags;
    void* m_deps;
    int m_numDeps;
    int m_depsCapacityAndFlags;
};

extern void BSReadWriteLock_LockForWrite(BSReadWriteLock* self);  // BSReadWriteLock::LockForWrite
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock* self);  // BSReadWriteLock::UnlockWrite
extern void BSReadWriteLock_LockForRead(BSReadWriteLock* self);  // BSReadWriteLock::LockForRead
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* self);  // BSReadWriteLock::UnlockRead

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { BSReadWriteLock_LockForRead(pLock); }
    ~BSAutoReadLock()
    {
        if (pLock)
            BSReadWriteLock_UnlockRead(pLock);
    }

private:
    BSReadWriteLock* pLock;
};

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { BSReadWriteLock_LockForWrite(pLock); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            BSReadWriteLock_UnlockWrite(pLock);
    }

private:
    BSReadWriteLock* pLock;
};




// BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>>>::DestructItems (kept out of line by the game)
extern void BSTArray_DestructItems_NiPointer_bhkNPCollisionObject(void* self, unsigned int aiStartIndex, unsigned int aiCount);

// bscore/bstarray.h: the kit declares the allocator and BSTArrayBase; the array template itself is written here.
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;

    ~BSTArray()
    {
        if (data) {
            DestructRange(0, size);
            Deallocate();
            size = 0;
        }
    }
    T& operator[](unsigned auiIndex) { return static_cast<T*>(data)[auiIndex]; }
    Iterator begin() { return Iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    Iterator end() { return Iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
    // __forceinline: the game has Clear inline in SetSize(0); plain inline leaves a call
    __forceinline void Clear()
    {
        if (data) {
            DestructRange(0, size);
            size = 0;
        }
    }
    // __forceinline: the game has SetSize inline in bhkWorld::Update; plain inline leaves a call (match depends on it)
    __forceinline bool SetSize(unsigned auiNewSize)
    {
        if (auiNewSize == 0) {
            Clear();
        } else if (auiNewSize != size) {
            if (auiNewSize > capacity) {
                bool bResult;
                if (capacity == 0)
                    bResult = Allocate(auiNewSize, sizeof(T));
                else
                    bResult = Reallocate(auiNewSize, size, 0, 0, sizeof(T));
                if (!bResult)
                    return false;
                ConstructRange(size, auiNewSize - size);
            } else if (auiNewSize < size) {
                BSTArray_DestructItems_NiPointer_bhkNPCollisionObject(this, auiNewSize, size - auiNewSize);
            } else {
                ConstructRange(size, auiNewSize - size);
            }
        }
        size = auiNewSize;
        return true;
    }

private:
    // __forceinline: the game has the element-destroy loop inline in Clear (SetSize(0)); plain inline leaves a call
    __forceinline void DestructRange(unsigned auiStart, unsigned auiCount)
    {
        T* pItem = static_cast<T*>(data) + auiStart;
        for (unsigned i = 0; i < auiCount; ++i, ++pItem)
            pItem->~T();
    }
    void ConstructRange(unsigned auiStart, unsigned auiCount)
    {
        T* pItem = static_cast<T*>(data) + auiStart;
        for (unsigned i = 0; i < auiCount; ++i, ++pItem)
            new (pItem) T;
    }
};

typedef BSTArray<NiPointer<bhkNPCollisionObject> > CollisionObjectArray;

struct hknpSolverData;

// bhkIWorldStepListener: the per-step callbacks, in vtable order (slots +0x8 to +0x50).
class bhkIWorldStepListener {
public:
    virtual ~bhkIWorldStepListener();
    virtual void BeforeWholePhysicsUpdateTasks(unsigned auiThreads, hkTaskGraph& arTaskGraph);
    virtual void BeforeWholePhysicsUpdate();
    virtual void BeforeAnyPhysicsStepTasks(unsigned auiThreads, hkTaskGraph& arTaskGraph, float afFraction, float afDelta);
    virtual void BeforeAnyPhysicsStep(float afFraction, float afDelta);
    virtual void BetweenPhysicsCollideAndSolveTasks(unsigned auiThreads, hkTaskGraph& arTaskGraph, hknpSolverData* apCollideData, float afFraction, float afDelta);
    virtual void BetweenPhysicsCollideAndSolve(hknpSolverData* apCollideData, float afFraction, float afDelta);
    virtual void AfterAnyPhysicsStepTasks(unsigned auiThreads, hkTaskGraph& arTaskGraph, float afFraction, float afDelta);
    virtual void AfterAnyPhysicsStep(float afFraction, float afDelta);
    virtual void AfterWholePhysicsUpdateTasks(unsigned auiThreads, hkTaskGraph& arTaskGraph);
    virtual void AfterWholePhysicsUpdate();

    BSTArray<CollisionObjectArray>* pCollisionObjectArrays;  // 0x8
};

class bhkCharProxyManager : public bhkIWorldStepListener {
public:
    char managerState[0x60];
};
class bhkCharRigidBodyManager : public bhkIWorldStepListener {
public:
    char managerState[0x60];
};


class hkbnpPhysicsInterface {
public:
    virtual void f00();
    virtual void f08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void createRagdollInterface();
    virtual void createCharacterController();
    virtual void createRagdollController();
    virtual void isRigidBodyInWorld();
    virtual void isCollisionEnabled();
    virtual void getGravity();
    virtual void step();
    virtual void PostStep();  // +0x58
};

class hknpBSWorld {
public:
    char worldState[0x6d8];
    BSReadWriteLock worldLock;  // 0x6d8
};

namespace BSJobs {
class JobList;
}

class bhkMultithreadedSystem {
public:
    char systemState[0x40];
    BSJobs::JobList* pJobList;  // 0x40
};

class hkTaskQueue;
class hclBSWorld;

// The hkRefPtr members are written as the plain pointers they hold (the kit forbids a private hkRefPtr).
class bhkWorld : public NiObject {
public:
    virtual bool Update(unsigned auiUpdateFlags);

    hkTaskQueue* spTaskQueue;                         // 0x10
    BSTArray<bhkIWorldStepListener*> StepListenerA;            // 0x18
    hkbnpPhysicsInterface* spBehaviorInterface;       // 0x30
    BSReadWriteLock CharProxyManagerLock;                      // 0x38
    BSReadWriteLock CharRigidBodyManagerLock;                  // 0x40
    BSReadWriteLock StepListenerALock;                         // 0x48
    float Origin[4];                                           // 0x50
    hknpBSWorld* spWorldNP;                           // 0x60
    bhkCharProxyManager CharProxyManager;                      // 0x68
    bhkCharRigidBodyManager CharRigidBodyManager;              // 0xd8
    hclBSWorld* spClothWorld;                         // 0x148
    char* pClothStepBuffer;                                    // 0x150
    int iClothStepBufferSize;                                  // 0x158
    int eAdditionMode;                                         // 0x15c
    bhkTrapListener* pTrapListener;                            // 0x160
    float fOriginalTau;                                        // 0x168
    float fOriginalDamping;                                    // 0x16c
    bool bGlobalWindActivated;                                 // 0x170
    bool bAdded;                                               // 0x171
    bool bEnabled;                                             // 0x172
};

class bhkWorldLock {
public:
    enum Mode { Read, Write, None };
    explicit bhkWorldLock(bhkWorld* apWorld, Mode aeMode = Write) : eMode(aeMode)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            pWorld = apWorld->spWorldNP;
            if (pWorld)
                BSReadWriteLock_LockForWrite(&pWorld->worldLock);
        } else {
            pWorld = 0;
            eMode = None;
        }
    }
    ~bhkWorldLock()
    {
        if (pWorld) {
            if (eMode == Read)
                BSReadWriteLock_UnlockRead(&pWorld->worldLock);
            else
                BSReadWriteLock_UnlockWrite(&pWorld->worldLock);
        }
    }

private:
    hknpBSWorld* pWorld;
    Mode eMode;
};

struct StepInput {
    float fDeltaTime;        // 0x00
    void* pStepAllocator;    // 0x08
    unsigned uiNumThreads;   // 0x10
    unsigned uiFlags;        // 0x14
};

// The step lambdas' closures (captures in capture order) and the StepHelper instances they are passed to.
struct BeforeWholeUpdateStep {
    BeforeWholeUpdateStep() {}  // a capture-less closure is not initialized (no byte store in the listing)
};
struct BeforeAnyStep {
    BeforeAnyStep() {}  // a capture-less closure is not initialized (no byte store in the listing)
};
struct CollideStep {
    hknpBSWorld* pWorld;
    StepInput* pStepInput;
    hknpSolverData** ppCollideData;
};
struct BetweenCollideAndSolveStep {
    BetweenCollideAndSolveStep() {}  // a capture-less closure is not initialized (no byte store in the listing)
};
struct SolveStep {
    hknpBSWorld* pWorld;
    hknpSolverData** ppCollideData;
};
struct AfterAnyStep {
    AfterAnyStep() {}  // a capture-less closure is not initialized (no byte store in the listing)
};
struct AfterWholeUpdateStep {
    AfterWholeUpdateStep() {}  // a capture-less closure is not initialized (no byte store in the listing)
};

extern void StepHelper_lambda_9506c988(hkTaskGraph&, BSJobs::JobList*, unsigned, bool, const BeforeWholeUpdateStep&);
extern void StepHelper_lambda_eb280a05(hkTaskGraph&, BSJobs::JobList*, unsigned, bool, const BeforeAnyStep&);
extern void StepHelper_lambda_d99e8107(hkTaskGraph&, BSJobs::JobList*, unsigned, bool, const CollideStep&);
extern void StepHelper_lambda_b42a698c(hkTaskGraph&, BSJobs::JobList*, unsigned, bool, const BetweenCollideAndSolveStep&);
extern void StepHelper_lambda_e182d59b(hkTaskGraph&, BSJobs::JobList*, unsigned, bool, const SolveStep&);
extern void StepHelper_lambda_a931b903(hkTaskGraph&, BSJobs::JobList*, unsigned, bool, const AfterAnyStep&);
extern void StepHelper_lambda_6bb8fd84(hkTaskGraph&, BSJobs::JobList*, unsigned, bool, const AfterWholeUpdateStep&);

extern void bhkWorld_AddPhysicsStepListener(bhkWorld* self, bhkIWorldStepListener& arListener);  // bhkWorld::AddPhysicsStepListener
extern void bhkWorld_ScaleSolverInfo(bhkWorld* self);                                     // bhkWorld::ScaleSolverInfo
extern void bhkMultithreadedSystem_AcquireMTResources(bhkMultithreadedSystem* self, bool abLargerSPUBufferSize);  // AcquireMTResources
extern unsigned int bhkMultithreadedSystem_QMaxNumHavokJobThreads(const bhkMultithreadedSystem* self);         // QMaxNumHavokJobThreads
// callees.h guesses DrawFootIKGeometry(hkbCharacter&, const hkQsTransformf&) for this address ("unproven"); the
// listing passes no arguments and widens al into AcquireMTResources' bool, so it is a bool() function.
extern bool bhkVisualDebugger_QIsActive();
// callees.h guesses BSJobs::SetPrioritize(bool) ("unproven"); the listing passes no arguments and compares eax
// with the thread count, so it returns an unsigned count.
extern unsigned BSJobs_GetNumJobThreads();
extern void bhkCharRigidBodyManager_UnregisterAllCharRigidBodyControllers(bhkCharRigidBodyManager* self);  // UnregisterAllCharRigidBodyControllers
extern void bhkCharProxyManager_UnregisterAllCharProxyControllers(bhkCharProxyManager* self);      // UnregisterAllCharProxyControllers
extern float BSRandom_Float(float aMin, float aMax);        // BSRandom::Float

extern bhkMultithreadedSystem* BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem;
extern BSTArray<CollisionObjectArray> TheadLocalColObjDeferredReleaseA;
extern float bhkWorld_fCurrentPickTime;
extern unsigned bhkWorld_iCurrentPickCount;
extern float bhkWorld_fStepTimeS;
extern float bhkWorld_fPhysicsUpdateRemainderS;
extern float bhkWorld_fPhysicsUpdateTimeS;
extern unsigned bhkWorld_uiNumPhysicsStepsS;
extern void* pStepLocalAlloc;
extern float fMaxRandomDelay_uValue_str;
extern bool bhkWorld_bWorldUpdatedLastFrame;

static inline float Clamp(float afValue, float afMin, float afMax)
{
    return afValue > afMax ? afMax : (afValue < afMin ? afMin : afValue);
}

// src: PC_PDB_2019 0x141d6ec00
bool bhkWorld::Update(unsigned auiUpdateFlags)
{
    BSMemoryContextScope memoryContext(0x33);
    hkMonitorStream& rootStream = hkMonitorStream::getInstance();
    rootStream.timer("TtbhkWorld::Update");
    bool bUpdated = false;
    bhkWorld_fCurrentPickTime = 0.0f;
    bhkWorld_iCurrentPickCount = 0;
    bhkWorld_AddPhysicsStepListener(this, CharProxyManager);
    bhkWorld_AddPhysicsStepListener(this, CharRigidBodyManager);
    if (bEnabled && bhkWorld_fStepTimeS > 0.0f) {
        bhkWorldLock worldLock(this);
        hknpBSWorld* pworld = spWorldNP;
        bhkMultithreadedSystem* pMTSystem = BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem;
        bhkMultithreadedSystem_AcquireMTResources(pMTSystem, bhkVisualDebugger_QIsActive());
        unsigned uiSteps = bhkWorld_uiNumPhysicsStepsS;
        float fDelta = bhkWorld_fStepTimeS;
        float fTotal = bhkWorld_fPhysicsUpdateTimeS;
        float fStepped = static_cast<float>(uiSteps) * fDelta;
        bhkWorld_fPhysicsUpdateRemainderS += fTotal - fStepped;
        bhkWorld_ScaleSolverInfo(this);
        unsigned uiThreads = bhkMultithreadedSystem_QMaxNumHavokJobThreads(BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem);
        unsigned uiJobThreads = BSJobs_GetNumJobThreads();
        if (uiJobThreads < uiThreads)
            uiThreads = uiJobThreads;
        TheadLocalColObjDeferredReleaseA.SetSize(uiThreads + 1);

        StepInput stepInput;
        stepInput.fDeltaTime = fDelta;
        stepInput.pStepAllocator = pStepLocalAlloc;
        stepInput.uiFlags = 0;
        stepInput.uiNumThreads = uiThreads + 1;
        hkTaskGraph taskGraph;
        BSJobs::JobList* pJobList = BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem->pJobList;
        {
            hkMonitorStream& stream = hkMonitorStream::getInstance();
            stream.timer("TtPhysicsStepListeners-BeforeWholePhysicsUpdate");
            {
                BSAutoReadLock listenerLock(StepListenerALock);
                for (unsigned i = 0; i < StepListenerA.size; ++i) {
                    bhkIWorldStepListener* pListener = StepListenerA[i];
                    pListener->pCollisionObjectArrays = &TheadLocalColObjDeferredReleaseA;
                    pListener->BeforeWholePhysicsUpdateTasks(uiThreads, taskGraph);
                    StepHelper_lambda_9506c988(taskGraph, pJobList, uiThreads, true, BeforeWholeUpdateStep());
                    StepListenerA[i]->BeforeWholePhysicsUpdate();
                }
            }
            stream.timer("Et");
        }
        hknpSolverData* pcollideData;
        // Q14: the listing builds the solve closure once, after the loop's zero-trip test and before the first pass
        // (the collide closure is rebuilt on every pass). A closure declared before a plain for loop is stored before
        // the test, and one declared in the body is stored on every pass, so the loop is written in its tested form.
        unsigned uiStep = 0;
        if (uiStep < uiSteps) {
        SolveStep solve = { pworld, &pcollideData };
        do {
            ++uiStep;
            float fFraction = Clamp(static_cast<float>(uiStep) * fDelta / fTotal, 0.0f, 1.0f);
            {
                hkMonitorStream& stream = hkMonitorStream::getInstance();
                stream.timer("TtPhysicsStepListeners-BeforeAnyPhysicsStep");
                {
                    BSAutoReadLock listenerLock(StepListenerALock);
                    for (unsigned i = 0; i < StepListenerA.size; ++i) {
                        StepListenerA[i]->BeforeAnyPhysicsStepTasks(uiThreads, taskGraph, fFraction, fDelta);
                        StepHelper_lambda_eb280a05(taskGraph, pJobList, uiThreads, true, BeforeAnyStep());
                        StepListenerA[i]->BeforeAnyPhysicsStep(fFraction, fDelta);
                    }
                }
                stream.timer("Et");
            }
            pcollideData = 0;
            {
                hkMonitorStream& stream = hkMonitorStream::getInstance();
                stream.timer("TtCollide");
                CollideStep collide = { pworld, &stepInput, &pcollideData };
                StepHelper_lambda_d99e8107(taskGraph, pJobList, uiThreads, true, collide);
                stream.timer("Et");
            }
            {
                hkMonitorStream& stream = hkMonitorStream::getInstance();
                stream.timer("TtPhysicsStepListeners-BetweenPhysicsCollideAndSolve");
                {
                    BSAutoReadLock listenerLock(StepListenerALock);
                    for (unsigned i = 0; i < StepListenerA.size; ++i) {
                        StepListenerA[i]->BetweenPhysicsCollideAndSolveTasks(uiThreads, taskGraph, pcollideData, fFraction, fDelta);
                        StepHelper_lambda_b42a698c(taskGraph, pJobList, uiThreads, true, BetweenCollideAndSolveStep());
                        StepListenerA[i]->BetweenPhysicsCollideAndSolve(pcollideData, fFraction, fDelta);
                    }
                }
                stream.timer("Et");
            }
            {
                hkMonitorStream& stream = hkMonitorStream::getInstance();
                stream.timer("TtSolve");
                StepHelper_lambda_e182d59b(taskGraph, pJobList, uiThreads, true, solve);
                stream.timer("Et");
            }
            {
                hkMonitorStream& stream = hkMonitorStream::getInstance();
                stream.timer("TtPhysicsStepListeners-AfterAnyPhysicsStep");
                {
                    BSAutoReadLock listenerLock(StepListenerALock);
                    for (unsigned i = 0; i < StepListenerA.size; ++i) {
                        StepListenerA[i]->AfterAnyPhysicsStepTasks(uiThreads, taskGraph, fFraction, fDelta);
                        StepHelper_lambda_a931b903(taskGraph, pJobList, uiThreads, true, AfterAnyStep());
                        StepListenerA[i]->AfterAnyPhysicsStep(fFraction, fDelta);
                    }
                }
                stream.timer("Et");
            }
        } while (uiStep < uiSteps);
        }
        {
            hkMonitorStream& stream = hkMonitorStream::getInstance();
            stream.timer("TtPhysicsStepListeners-AfterWholePhysicsUpdate");
            {
                BSAutoReadLock listenerLock(StepListenerALock);
                for (unsigned i = 0; i < StepListenerA.size; ++i) {
                    StepListenerA[i]->AfterWholePhysicsUpdateTasks(uiThreads, taskGraph);
                    StepHelper_lambda_6bb8fd84(taskGraph, pJobList, uiThreads, true, AfterWholeUpdateStep());
                    StepListenerA[i]->AfterWholePhysicsUpdate();
                }
            }
            stream.timer("Et");
        }
        if (!(auiUpdateFlags & 1)) {
            if (pTrapListener)
                pTrapListener->Update(fStepped);
        }
        {
            BSAutoWriteLock listenerLock(StepListenerALock);
            if (StepListenerA.data)
                StepListenerA.size = 0;
        }
        {
            BSAutoWriteLock managerLock(CharRigidBodyManagerLock);
            bhkCharRigidBodyManager_UnregisterAllCharRigidBodyControllers(&CharRigidBodyManager);
        }
        {
            BSAutoWriteLock managerLock(CharProxyManagerLock);
            bhkCharProxyManager_UnregisterAllCharProxyControllers(&CharProxyManager);
        }
        if (spBehaviorInterface)
            spBehaviorInterface->PostStep();
        for (CollisionObjectArray& rarray : TheadLocalColObjDeferredReleaseA)
            rarray.Clear();
        bUpdated = true;
    }
    if (fMaxRandomDelay_uValue_str > 0.0f)
        Sleep(static_cast<int>(BSRandom_Float(0.0f, fMaxRandomDelay_uValue_str)));
    bhkWorld_bWorldUpdatedLastFrame = bUpdated;
    rootStream.timer("Et");
    return bUpdated;
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
