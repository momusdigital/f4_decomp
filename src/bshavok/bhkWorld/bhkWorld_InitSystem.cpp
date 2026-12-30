#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include <new>
#include "NiObject.h"
#include "hknpCollisionTypes.h"
#include "types/hknpBackfaceCollisionModifier.h"

extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};


class NiStream {
public:
    static int RegisterLoader(const char* apName, NiObject* (*apCreate)());
};

NiObject* CreateNS_bhkNPCollisionObject_Create();
NiObject* CreateNS_bhkPhysicsSystem_Create();
NiObject* CreateNS_bhkRagdollSystem_Create();
NiObject* CreateNS_BSClothExtraData_Create();

int BSprintf(const char* apFormat, ...);


class hkMemorySystem {
public:
    enum FlagBits { FLAG_PERSISTENT = 1, FLAG_TEMPORARY = 2, FLAG_ALL = 3 };
    typedef hkFlags<FlagBits, int> Flags;

    struct FrameInfo {
        FrameInfo(int aiSolverBufferSize);
        int m_solverBufferSize;
    };

    virtual ~hkMemorySystem();
    virtual hkMemoryRouter* mainInit(const FrameInfo& arInfo, Flags aFlags = FLAG_ALL);
    virtual void mainQuit();
    virtual void threadInit();
    virtual void threadQuit();
    virtual void setHeapSoftLimit();
    virtual void getHeapSoftLimit();
    virtual void solverCanAllocSingleBlock();
    virtual void heapCanAllocTotal();
    virtual void printStatistics();
    virtual void getMemoryStatistics();
    virtual void getUncachedLockedHeapAllocator();
    virtual void garbageCollectThread();
    virtual void garbageCollectShared();
    virtual void garbageCollect();
};

void hkMemorySystem_replaceInstance(hkMemorySystem* apSystem);

class bhkMemorySystem : public hkMemorySystem {
public:
    bhkMemorySystem();
};

namespace hkBaseSystem {
    hkResult init(hkMemoryRouter* apRouter, void (*apErrorReport)(const char*, void*), void* apErrorReportObject);
}

class bhkThreadMemoryRouter {
public:
    static void SetMainInit();
};

namespace bhkVisualDebugger {
    void AddThread();
}

namespace bhkCollisionQuery {
    void InitSDM();
}

namespace BSConnectPoint {
    void RegisterLoaders();
}

class bhkCharacterController {
public:
    static void InitSDM();
};

class bhkMultithreadedSystem {
public:
    bhkMultithreadedSystem();
};

class bhkBipedOrientationController {
public:
    bhkBipedOrientationController();
};

class bhkCollisionFilter {
public:
    bhkCollisionFilter();
};

class hknpShapeCodec : public hkReferencedObject {
};

class hknpBSShapeCodec : public hknpShapeCodec {
public:
    hknpBSShapeCodec() : cType(3) {}
    virtual void overrideInitialFilterData();

    uint8_t cType;
};



template <int N>
class bhkBlockStreamAllocator : public hkReferencedObject {
public:
    bhkBlockStreamAllocator();

    char cData[0x28];
};

class hclBSClothParameterizedWindAction : public hkReferencedObject {
public:
    hclBSClothParameterizedWindAction(const hkVector4f& arDirection);
    virtual void apply();
    virtual void getSpuDispatchId();
    virtual void isActive();
    virtual void SetWeight(float afWeight);

    char cData[0x50];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return ((T*)Allocator::data)[auiIndex]; }
    bool SetSize(uint32_t auiSize);
};

extern const char str_bhkNPCollisionObject[21];   // "bhkNPCollisionObject"
extern const char str_bhknpCollisionObject[21];   // "bhknpCollisionObject"
extern const char str_bhkPhysicsSystem[17];   // "bhkPhysicsSystem"
extern const char str_bhkRagdollSystem[17];   // "bhkRagdollSystem"
extern const char str_BSClothExtraData[17];   // "BSClothExtraData"
extern bool hkBaseSystemIsInitialized;
extern int iSolverBufferSizeSC;
extern hkMemorySystem* pmemSysS;
extern char memSysBuffAS[];
extern bhkMultithreadedSystem* BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem;
extern char BSTSingletonSDMOpStaticBuffer_bhkMultithreadedSystem_QBuffer_cBuffer[];
extern bhkBipedOrientationController* BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_bhkBipedOrientationController[];
extern bhkCollisionFilter* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
extern char BSTSingletonSDMOpStaticBuffer_bhkCollisionFilter_QBuffer_cBuffer[];
extern hknpBSShapeCodec* BSTSingletonSDMBase_pinstanceS_hknpBSShapeCodec;
extern char BSTSingletonSDMOpStaticBuffer_hknpBSShapeCodec_QBuffer_cBuffer[];
extern hknpBackfaceCollisionModifier* BSTSingletonSDMBase_pinstanceS_hknpBackfaceCollisionModifier;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_hknpBackfaceCollisionModifier[];
extern bhkBlockStreamAllocator<2048>* pPersistentStreamAlloc;
extern bhkBlockStreamAllocator<2048>* pStepLocalAlloc;
extern bhkCollisionFilter* bhkWorld_pFilter;
extern uint32_t bhkWorld_uiactionPoolSize;
extern BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>, BSTArrayHeapAllocator> bhkWorld_WindActionPoolA;
extern float fMaxWindActionTimingDifference_uValue_str;
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;

// src: PC_PDB_2019 (bhkWorld::InitSystem, BSHavok/bhkWorld.cpp)
class bhkWorld {
public:
    static void InitSystem();
};

void bhkWorld::InitSystem()
{
    MemoryContextScope scope(0x33);
    bool bInit = !hkBaseSystemIsInitialized;
    if (!bInit)
        return;

    _mm_setcsr(_mm_getcsr() | 0x8000);

    pmemSysS = new (memSysBuffAS) bhkMemorySystem();
    hkMemorySystem_replaceInstance(pmemSysS);

    hkMemorySystem::FrameInfo frameInfo(iSolverBufferSizeSC);
    hkMemoryRouter* pRouter = pmemSysS->mainInit(frameInfo, hkMemorySystem::FLAG_ALL);
    bhkThreadMemoryRouter::SetMainInit();
    hkBaseSystem::init(pRouter, (void (*)(const char*, void*))BSprintf, 0);
    bhkVisualDebugger::AddThread();

    NiStream::RegisterLoader(str_bhkNPCollisionObject, CreateNS_bhkNPCollisionObject_Create);
    NiStream::RegisterLoader(str_bhknpCollisionObject, CreateNS_bhkNPCollisionObject_Create);
    NiStream::RegisterLoader(str_bhkPhysicsSystem, CreateNS_bhkPhysicsSystem_Create);
    NiStream::RegisterLoader(str_bhkRagdollSystem, CreateNS_bhkRagdollSystem_Create);
    NiStream::RegisterLoader(str_BSClothExtraData, CreateNS_BSClothExtraData_Create);

    if (!BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem)
        BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem = new (BSTSingletonSDMOpStaticBuffer_bhkMultithreadedSystem_QBuffer_cBuffer) bhkMultithreadedSystem();
    if (!BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController)
        BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController = new (BSTSingletonSDMOpStaticBuffer_cBuffer_bhkBipedOrientationController) bhkBipedOrientationController();
    if (!BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter)
        BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter = new (BSTSingletonSDMOpStaticBuffer_bhkCollisionFilter_QBuffer_cBuffer) bhkCollisionFilter();

    bhkCharacterController::InitSDM();
    bhkCollisionQuery::InitSDM();
    BSConnectPoint::RegisterLoaders();

    if (!BSTSingletonSDMBase_pinstanceS_hknpBSShapeCodec)
        BSTSingletonSDMBase_pinstanceS_hknpBSShapeCodec = new (BSTSingletonSDMOpStaticBuffer_hknpBSShapeCodec_QBuffer_cBuffer) hknpBSShapeCodec();
    if (!BSTSingletonSDMBase_pinstanceS_hknpBackfaceCollisionModifier)
        BSTSingletonSDMBase_pinstanceS_hknpBackfaceCollisionModifier = new (BSTSingletonSDMOpStaticBuffer_cBuffer_hknpBackfaceCollisionModifier) hknpBackfaceCollisionModifier();

    pPersistentStreamAlloc = new bhkBlockStreamAllocator<2048>();
    pStepLocalAlloc = new bhkBlockStreamAllocator<2048>();

    bhkWorld_pFilter = BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
    if (pmemSysS && hkMemoryRouter::getInstancePtr())
        pmemSysS->garbageCollect();

    bhkWorld_uiactionPoolSize = 10;
    bhkWorld_WindActionPoolA.SetSize(bhkWorld_uiactionPoolSize);

    float fStep = fMaxWindActionTimingDifference_uValue_str / (float)bhkWorld_uiactionPoolSize;
    for (uint32_t i = 0; i < bhkWorld_uiactionPoolSize; ++i) {
        bhkWorld_WindActionPoolA[i].setAndDontIncrementRefCount(new hclBSClothParameterizedWindAction(g_vectorfConstants_2_m128_f32_0));
        bhkWorld_WindActionPoolA[i]->SetWeight((float)i * fStep);
    }
}
