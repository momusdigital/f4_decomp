// Functions of game/misc/Main in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <new>
#include <windows.h>
#include <string.h>
#include <intrin.h>
#include "shared/BSTMessageQueue.h"
#include "BSTEventSink.h"
#include "Actor.h"
#include "NiPointer.h"
#include "types/PositionPlayerEvent.h"
#include "types/BSPackedTask.h"
#include "types/ScrapHeap.h"
#include "types/BSSaveDataSystemUtilityImage.h"

// @f4 0x140d35c10  game/misc/Main.cpp:3197
namespace ns_Main_ctor {
// src: PC_PDB_2019 0x140d35c10

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    BSTArrayHeapAllocatorPart() { BSTArrayHeapAllocator_ctor(this); }
};

struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { BSTArrayBase_ctor(this); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocatorPart, public BSTArrayBasePart {
};


template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* apSink);
};

struct BGSFootstepEvent;

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class ScrapHeap {
public:
    ScrapHeap(size_t auiMaxSize, size_t auiPageSize);
    virtual ~ScrapHeap();
    static uint32_t QMaxMemory();

    char pad08[0x88];
};


template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    BSTCommonMessageQueue() : uiLock(0) {}

    uint32_t uiLock;
};

template <class T>
class BSTCommonScrapHeapMessageQueue : public BSTCommonMessageQueue<T> {
public:
    struct Node;

    BSTCommonScrapHeapMessageQueue(ScrapHeap* apHeap) : pHeap(apHeap), pHead(0), ppTail(&pHead) {}
    virtual ~BSTCommonScrapHeapMessageQueue();
    virtual bool Push(const T& arMessage);
    virtual bool TryPush(const T& arMessage);
    virtual bool Pop(T& arMessage);
    virtual bool TryPop(T& arMessage);

    ScrapHeap* pHeap;
    Node* pHead;
    Node** ppTail;
};

class BSPackedTaskQueue {
public:
    typedef void (*UnpackFunc)(const BSPackedTask&);

    BSPackedTaskQueue(ScrapHeap* apHeap, UnpackFunc apUnpackFunc) : kQueue(apHeap), pUnpackFunc(apUnpackFunc) {}

    BSTCommonScrapHeapMessageQueue<BSPackedTask> kQueue;
    UnpackFunc pUnpackFunc;
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& arTask);
    static void Instantiate(BSPackedTaskQueue& arQueue, BSPackedTaskQueue& arSecondaryQueue);
};

namespace DrawWorld {
    void Init();
}

namespace BSMusicManager {
    void InitSDM();
}

namespace BGSAudioMonitors {
    void InitSDM();
}

namespace RadioManager {
    void InitSDM();
}

void SetThreadName(unsigned long auiThreadID, const char* const apName);

class TESPageCache;

class BGSImpactManager : public BSTEventSink<BGSFootstepEvent> {
public:
    BGSImpactManager();
    virtual int ProcessEvent(const BGSFootstepEvent& arEvent, void* apSource);
};

class BGSFootstepManager {
public:
    BGSFootstepManager();
    virtual ~BGSFootstepManager();

    BSTEventSource<BGSFootstepEvent> FootstepEventSource;
};

extern BGSFootstepManager* BSTSingletonSDMBase_pinstanceS_BGSFootstepManager;
extern BGSImpactManager* BSTSingletonSDMBase_pinstanceS_BGSImpactManager;
extern char BSTSingletonSDMOpStaticBuffer_BGSFootstepManager_QBuffer_cBuffer[];
extern char BSTSingletonSDMOpStaticBuffer_BGSImpactManager_QBuffer_cBuffer[];

struct BSSaveDataSystemUtilityImage {
    BSSaveDataSystemUtilityImage() : pData(0), uiSize(0), pTexture(0) {}

    void* pData;
    uint32_t uiSize;
    void* pTexture;
};

class Main : public BSTEventSink<PositionPlayerEvent> {
public:
    Main(HWND__* ahWnd, HINSTANCE__* ahInstance);
    virtual ~Main();
    virtual int ProcessEvent(const PositionPlayerEvent& arEvent, void* apSource);

    void Main_AudioInit();

    BSTArray<BSTTuple<float, BSPointerHandle<Actor> > > sortedVisibleHighActorsA;
    uint32_t uiLocalMapRenderDelay;
    bool bQuitGame;
    bool bResetGame;
    bool bFullReset;
    bool bGameActive;
    bool bOnIdle;
    bool bReloadContent;
    bool bFreezeTime;
    bool bFreezeNextFrame;
    HWND__* hWnd;
    HINSTANCE__* hInstance;
    uint32_t iThreadID;
    ScrapHeap PackedTaskHeap;
    BSPackedTaskQueue TaskQueue;
    ScrapHeap SecondaryPackedTaskHeap;
    BSPackedTaskQueue SecondaryTaskQueue;
    TESPageCache* pPageCache;
    bool bInMenuMode;
    bool bInDialog;
    bool bRenderingMenuBG;
    bool bSignOutPending;
    BSSaveDataSystemUtilityImage pSaveDataBackgroundImages[3];
    BSSaveDataSystemUtilityImage pSaveDataIconImages[3];
};

Main::Main(HWND__* ahWnd, HINSTANCE__* ahInstance)
    : PackedTaskHeap(ScrapHeap::QMaxMemory(), 0x10000),
      TaskQueue(&PackedTaskHeap, TaskQueueInterface::TaskUnpackFunc),
      SecondaryPackedTaskHeap(ScrapHeap::QMaxMemory(), 0x10000),
      SecondaryTaskQueue(&SecondaryPackedTaskHeap, TaskQueueInterface::TaskUnpackFunc),
      pPageCache(0),
      bInMenuMode(false),
      bInDialog(false),
      bRenderingMenuBG(false),
      bSignOutPending(false)
{
    uiLocalMapRenderDelay = 0;
    bQuitGame = false;
    bResetGame = false;
    bFullReset = false;
    bGameActive = false;
    bOnIdle = false;
    bReloadContent = false;
    bFreezeTime = false;
    bFreezeNextFrame = false;
    DrawWorld::Init();
    TaskQueueInterface::Instantiate(TaskQueue, SecondaryTaskQueue);
    iThreadID = GetCurrentThreadId();
    hWnd = ahWnd;
    hInstance = ahInstance;
    SetThreadName(iThreadID, "Main");
    {
        MemoryContextScope context(0x2f);
        if (!BSTSingletonSDMBase_pinstanceS_BGSFootstepManager)
            BSTSingletonSDMBase_pinstanceS_BGSFootstepManager = new (BSTSingletonSDMOpStaticBuffer_BGSFootstepManager_QBuffer_cBuffer) BGSFootstepManager;
        if (!BSTSingletonSDMBase_pinstanceS_BGSImpactManager)
            BSTSingletonSDMBase_pinstanceS_BGSImpactManager = new (BSTSingletonSDMOpStaticBuffer_BGSImpactManager_QBuffer_cBuffer) BGSImpactManager;
        BSTSingletonSDMBase_pinstanceS_BGSFootstepManager->FootstepEventSource.RegisterSink(BSTSingletonSDMBase_pinstanceS_BGSImpactManager);
    }
    {
        MemoryContextScope context(0x2e);
        Main_AudioInit();
        BSMusicManager::InitSDM();
        BGSAudioMonitors::InitSDM();
        RadioManager::InitSDM();
    }
}
}   // namespace ns_Main_ctor

// @f4 0x140d35e60  game/misc/Main.cpp:3272
namespace ns_Main_dtor {
// src: PC_PDB_2019 0x140d35e60

void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    ~BSTArrayHeapAllocatorPart() { BSTArrayHeapAllocator_dtor(this); }
};

struct BSTArrayBasePart : BSTArrayBase {
    ~BSTArrayBasePart() { BSTArrayBase_dtor(this); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocatorPart, public BSTArrayBasePart {
public:
    ~BSTArray()
    {
        if (this->data) {
            Deallocate();
            size = 0;
        }
    }
};



template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& arEvent, void* apSource) = 0;
};

template <class Event>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<Event>* apSink);
};

struct BGSFootstepEvent;

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};


struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(*this)); }

    char data[0x80];
};

template <class T>
class BSTCommonScrapHeapMessageQueue {
public:
    virtual ~BSTCommonScrapHeapMessageQueue();
    virtual bool Push(const T& arMessage);
    virtual bool TryPush(const T& arMessage);
    virtual bool Pop(T& arMessage);
    virtual bool TryPop(T& arMessage);

    char pad08[0x28];
};

class BSPackedTaskQueue {
public:
    ~BSPackedTaskQueue() {
        BSPackedTask task;
        while (kQueue.TryPop(task)) {
        }
    }

    BSTCommonScrapHeapMessageQueue<BSPackedTask> kQueue;
};

class TESPageCache {
public:
    ~TESPageCache();
    void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

class BGSImpactManager : public BSTEventSink<BGSFootstepEvent> {
public:
    virtual ~BGSImpactManager();
};

class BGSFootstepManager {
public:
    virtual ~BGSFootstepManager();

    BSTEventSource<BGSFootstepEvent> FootstepEventSource;
};

extern BGSFootstepManager* BSTSingletonSDMBase_pinstanceS_BGSFootstepManager;
extern BGSImpactManager* BSTSingletonSDMBase_pinstanceS_BGSImpactManager;
extern void* Main_pLandLOD;
extern void* Main_pObjectLOD;
extern void* Main_pWaterLOD;
extern NiPointer<NiRefObject> Main_spWorldRoot;
extern NiPointer<NiRefObject> Main_spSkyRoot;
extern NiPointer<NiRefObject> Main_spWeatherRoot;
extern NiPointer<NiRefObject> Main_spFog;

class ArchiveManager {
public:
    static void CloseAll();
};

namespace BGSAnimSoundStateManager {
    void KillSDM();
}

class TaskQueueInterface {
public:
    static void Shutdown();
};

namespace DrawWorld {
    void Shutdown();
}


struct HWND__;
struct HINSTANCE__;

class Main : public BSTEventSink<PositionPlayerEvent> {
public:
    virtual ~Main();
    virtual int ProcessEvent(const PositionPlayerEvent& arEvent, void* apSource);

    BSTArray<BSTTuple<float, BSPointerHandle<Actor> > > sortedVisibleHighActorsA;
    uint32_t uiLocalMapRenderDelay;
    bool bQuitGame;
    bool bResetGame;
    bool bFullReset;
    bool bGameActive;
    bool bOnIdle;
    bool bReloadContent;
    bool bFreezeTime;
    bool bFreezeNextFrame;
    HWND__* hWnd;
    HINSTANCE__* hInstance;
    uint32_t iThreadID;
    ScrapHeap PackedTaskHeap;
    BSPackedTaskQueue TaskQueue;
    ScrapHeap SecondaryPackedTaskHeap;
    BSPackedTaskQueue SecondaryTaskQueue;
    TESPageCache* pPageCache;
    bool bInMenuMode;
    bool bInDialog;
    bool bRenderingMenuBG;
    bool bSignOutPending;
    BSSaveDataSystemUtilityImage pSaveDataBackgroundImages[3];
    BSSaveDataSystemUtilityImage pSaveDataIconImages[3];
};

Main::~Main()
{
    ArchiveManager::CloseAll();
    Main_pLandLOD = 0;
    Main_pObjectLOD = 0;
    Main_pWaterLOD = 0;
    BSTSingletonSDMBase_pinstanceS_BGSFootstepManager->FootstepEventSource.UnregisterSink(BSTSingletonSDMBase_pinstanceS_BGSImpactManager);
    if (BSTSingletonSDMBase_pinstanceS_BGSFootstepManager) {
        BSTSingletonSDMBase_pinstanceS_BGSFootstepManager->~BGSFootstepManager();
        BSTSingletonSDMBase_pinstanceS_BGSFootstepManager = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_BGSImpactManager) {
        BSTSingletonSDMBase_pinstanceS_BGSImpactManager->~BGSImpactManager();
        BSTSingletonSDMBase_pinstanceS_BGSImpactManager = 0;
    }
    BGSAnimSoundStateManager::KillSDM();
    Main_spWorldRoot = 0;
    Main_spSkyRoot = 0;
    Main_spWeatherRoot = 0;
    Main_spFog = 0;
    TaskQueueInterface::Shutdown();
    DrawWorld::Shutdown();
    delete pPageCache;
}
}   // namespace ns_Main_dtor
