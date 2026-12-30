// Functions of shared/facegen/BSFaceGenManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "NiExtraData.h"
#include "Setting.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "types/NiCamera.h"

// @f4 0x140678580  shared/facegen/BSFaceGenManager.cpp:277
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, size_t aSize, unsigned auiAlignment, bool abAlignmentRequired);
extern unsigned BSFaceGenUtils_QCustomizationBufferSize();
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};
class PendingCustomizationPool {
    char recordsAndQueues[0x3000];
public:
    PendingCustomizationPool();
};
template<class T, unsigned Capacity> struct BSTCommonStaticMessageQueue {
    virtual ~BSTCommonStaticMessageQueue();
    __declspec(align(128)) char poolStorage[sizeof(PendingCustomizationPool)];
    PendingCustomizationPool *pool;
    BSTCommonStaticMessageQueue() {
        PendingCustomizationPool *storage = reinterpret_cast<PendingCustomizationPool*>(poolStorage);
        pool = storage ? (new (storage) PendingCustomizationPool, storage) : 0;
    }
};
struct PendingArena {
    void *head;
    void **tail;
    void *currentPage, *end, *nextFree, *current;
    unsigned count;
    PendingArena() : head(0), tail(&head), currentPage(0), end(0), nextFree(0), current(0), count(0) {}
};
namespace BSFaceGenUtils {
class FaceGenData {
public:
    long refCount;
    char faceState[564];
    FaceGenData();
};
}
class BSFaceGenModelMap {
    char modelCache[64];
public:
    BSFaceGenModelMap();
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
struct NPCArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
    NPCArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&elements);
    }
};
extern bool BSFaceGenManager_bDisableCustomFaceGeneration_uValue_str;
extern unsigned BSFaceGenManager_uiNumActorsAllowedToMorph_uValue_str;
class BSFaceGenManager;
extern BSFaceGenManager *BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
class FaceGenSingleton {
    char singletonState;
protected:
    FaceGenSingleton(BSFaceGenManager *manager) { BSTSingletonSDMBase_pinstanceS_BSFaceGenManager = manager; }
};
struct BSNonReentrantSpinLock {
    unsigned lock;
    BSNonReentrantSpinLock() : lock(0) {}
};
struct TextureUpdateLock : BSSpinLock {
    TextureUpdateLock() { owningThread = 0; lockCount = 0; }
};
class TESNPC;
class BSFaceGenManager : FaceGenSingleton {
public:
    struct PendingCustomizationData {
        void *pNPC, *spGeom, *spPendingHeadData, *pOnFinish, *pOnFinishData;
        bool bUpdateBodyTint, bInitialize, bBlocking;
        BSFaceGenUtils::FaceGenData *spFaceGenData;
        PendingCustomizationData() : pNPC(0), spGeom(0), spPendingHeadData(0),
            pOnFinish(0), pOnFinishData(0), bUpdateBodyTint(false), bInitialize(false),
            bBlocking(false), spFaceGenData(0) {}
    };
private:
    bool bCustomFaceGenerationDisabled;
    unsigned uiNumActorsToMorph;
    BSNonReentrantSpinLock PendingCustomizationOverflowLock;
    BSTCommonStaticMessageQueue<PendingCustomizationData, 128> PendingCustomizationQueue;
    PendingArena PendingCustomizationOverflowA;
    PendingCustomizationData CurrentPendingCustomization, NextPendingCustomization;
    TextureUpdateLock PendingCustomizationTextureUpdateLock;
    void *pCustomizationBuffer;
    BSFaceGenUtils::FaceGenData OwnCustomizationData;
    TESNPC* pCachedNPC;
    BSFaceGenUtils::FaceGenData *spCachedFaceGenData;
    NPCArray CachedNPCsA;
    unsigned uiCurrentPresetPreloading, uiPresetPreloadingPivot, ePendingState;
    bool bEmotions;
    NiCamera* pWorldCamera;
    BSFaceGenModelMap ModelMap;
    bool bUseProceduralEyeBlinking;
    unsigned iCycleCtrlID;
    bool bCyclePositive, bPlayerIsGeneratingTextures;
public:
    BSFaceGenManager();
};

// src: PC_PDB_2019 0x140678580
BSFaceGenManager::BSFaceGenManager()
    : FaceGenSingleton(this), bCustomFaceGenerationDisabled(BSFaceGenManager_bDisableCustomFaceGeneration_uValue_str),
      uiNumActorsToMorph(BSFaceGenManager_uiNumActorsAllowedToMorph_uValue_str), PendingCustomizationTextureUpdateLock(),
      spCachedFaceGenData(0), uiCurrentPresetPreloading(-1), uiPresetPreloadingPivot(0),
      ePendingState(0), bEmotions(true), pWorldCamera(0), bUseProceduralEyeBlinking(true),
      iCycleCtrlID(0), bCyclePositive(false), bPlayerIsGeneratingTextures(false)
{
    _InterlockedIncrement(&OwnCustomizationData.refCount);
    MemoryContext context(77);
    size_t size = BSFaceGenUtils_QCustomizationBufferSize();
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    pCustomizationBuffer = MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), size, 16, true);
}
