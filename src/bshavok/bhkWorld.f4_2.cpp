// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x141d6e1c0  bshavok/bhkWorld.cpp:846
#pragma push_macro("g_vectorfConstants")
#define g_vectorfConstants g_vectorfConstants_2

class NiObject {
protected:
    NiObject();
public:
    virtual ~NiObject();
    unsigned refCount;
};
struct hknpWorldCinfo;
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *self);
extern void BSTArrayBase_ctor(BSTArrayBase *self);
struct StepListenerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    StepListenerArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};
class BSReadWriteLock {
public:
    unsigned writerThread;
    volatile unsigned lock;
    BSReadWriteLock();
};
class bhkCharProxyManager {
public:
    bhkCharProxyManager();
    char managerData[0x70];
};
class bhkCharRigidBodyManager {
public:
    bhkCharRigidBodyManager();
    char managerData[0x70];
};
class hclWorld : public hkReferencedObject {
public:
    struct Options { bool enableOnTheFlyNotifications; Options(); };
    hclWorld(const Options &options);
    char worldData[0xa0 - sizeof(hkReferencedObject)];
};
class hclBSWorld : public hclWorld {
public:
    virtual ~hclBSWorld();
    BSReadWriteLock lock;
    hclBSWorld(const Options &options) : hclWorld(options) {}
    static void *operator new(size_t size) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size)); }
};
class hknpBSWorld : public hkReferencedObject {
public:
    char worldState[0x330 - sizeof(hkReferencedObject)];
    float tau;
    char solverData[12];
    hkSimdFloat32 damping;
};
class bhkTrapListener;
class bhkWorld : public NiObject {
public:
    hkRefPtr<hkReferencedObject> spTaskQueue;
    StepListenerArray StepListenerA;
    hkRefPtr<hkReferencedObject> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock, CharRigidBodyManagerLock, StepListenerALock;
    hkVector4f Origin;
    hkRefPtr<hknpBSWorld> spWorldNP;
    bhkCharProxyManager CharProxyManager;
    bhkCharRigidBodyManager CharRigidBodyManager;
    hkRefPtr<hclBSWorld> spClothWorld;
    char *pClothStepBuffer;
    int iClothStepBufferSize, eAdditionMode;
    bhkTrapListener* pTrapListener;
    float fOriginalTau, fOriginalDamping;
    bool bGlobalWindActivated, bAdded, bEnabled;
    bhkWorld(const hknpWorldCinfo &arhknpWInfo);
    virtual ~bhkWorld();
    virtual void Init(const hknpWorldCinfo &arhknpWInfo);
};
extern unsigned bhkWorld_iCount;
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext() : previous(etMemContextS) { etMemContextS = 0x33; }
    ~MemoryContext() { etMemContextS = previous; }
};

// src: PC_PDB_2019 0x141d6e1c0
bhkWorld::bhkWorld(const hknpWorldCinfo &arhknpWInfo)
  : Origin(hkVector4f::getConstant<HK_QUADREAL_0>()), eAdditionMode(2), pTrapListener(0),
    bGlobalWindActivated(true), bAdded(false), bEnabled(false) {
    ++bhkWorld_iCount;
    MemoryContext context;
    hclWorld::Options options;
    options.enableOnTheFlyNotifications = true;
    spClothWorld.setAndDontIncrementRefCount(new hclBSWorld(options));
    pClothStepBuffer = 0;
    iClothStepBufferSize = 0;
    // The partial vtable omits slots before Init. Match the direct ctor call.
    bhkWorld::Init(arhknpWInfo);
    fOriginalTau = spWorldNP->tau;
    fOriginalDamping = spWorldNP->damping.getReal();
}
#pragma pop_macro("g_vectorfConstants")
