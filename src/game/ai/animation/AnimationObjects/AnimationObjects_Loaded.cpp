#define BSSPINLOCK_INLINE_LOCK
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSNonReentrantSpinLock.h"
#include "BSPointerHandle.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "NiExtraData.h"
#include "types/NiNode.h"
#include "types/BSInputEnableLayer.h"
#include "NiObject.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "types/TESModel.h"
#include "types/TESObjectANIO.h"

class AnimationObject;
enum BIPED_OBJECT { BIPED_NONE = -1 };
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_MID = 3 };
enum MEM_CONTEXT { MC_GAME_ACTOR = 0x65 };

namespace UserEvents {
    enum SENDER_ID { SENDER_ID_GAMEPLAY = 1 };
    enum USER_EVENT_FLAG { USER_EVENT_FLAG_POVSWITCH = 1u << 5 };
}






template<> class BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> {
public:
    BSInputEnableLayer* operator->() const { return pPtr; }
    operator BSInputEnableLayer*() const { return pPtr; }
    BSInputEnableLayer* pPtr;
};

class BSInputEnableManager {
public:
    bool AllocateNewLayer(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arspLayer, const char* apDebugName);
    bool GetLayerFromIDAlways(unsigned int auiLayerID, BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arspLayer);
private:
    void EnableUserEvent(unsigned int auiLayerID, unsigned int auiUserEventFlag, bool abEnable, UserEvents::SENDER_ID aeSender);
public:
    void EnableUserEventFlag(unsigned int auiLayerID, unsigned int auiUserEventFlag, bool abEnable, UserEvents::SENDER_ID aeSender)
    {
        EnableUserEvent(auiLayerID, auiUserEventFlag, abEnable, aeSender);
    }
};



class IOTask {
public:
    virtual ~IOTask();
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        long count0 = _InterlockedDecrement(&iRefCount);
        if (count0 == 0)
            delete this;
    }

    uint64_t unk08, unk10, unk18, unk20, unk28;
    long iRefCount;
};

class QueuedAnimationObject : public IOTask {};

class SimpleAnimationGraphManagerHolder {
public:
    virtual ~SimpleAnimationGraphManagerHolder();
protected:
    bool CreateBackgroundSimpleManager(NiAVObject& arRoot, IO_TASK_PRIORITY aePriority);

    uint64_t spAnimationGraphManager;
    uint64_t spLoadingTask;
};

class AnimationObject : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted {
public:
    // Q14: public forwarder for the protected member this unit calls
    bool CreateSimpleManager(NiAVObject& arRoot, IO_TASK_PRIORITY aePriority) { return CreateBackgroundSimpleManager(arRoot, aePriority); }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    TESObjectANIO* pTESAnimObject;
    NiAVObject* spLoaded3D;
    NiPointer<QueuedAnimationObject> spQueuedAnimObj;
    NiAVObject* BackupCheckOnRelease;
    bool bAttachVisible;
    bool bLoadOnFinishLoadSave;
};
static_assert(offsetof(AnimationObject, uiRefCount) == 0x18, "AnimationObject uiRefCount");
static_assert(offsetof(AnimationObject, hRef) == 0x1c, "AnimationObject hRef");
static_assert(offsetof(AnimationObject, spLoaded3D) == 0x28, "AnimationObject spLoaded3D");
static_assert(offsetof(AnimationObject, spQueuedAnimObj) == 0x30, "AnimationObject spQueuedAnimObj");
static_assert(offsetof(AnimationObject, bLoadOnFinishLoadSave) == 0x41, "AnimationObject bLoadOnFinishLoadSave");

template<> class BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount> {
public:
    AnimationObject* operator->() const { return pPtr; }
    operator AnimationObject*() const { return pPtr; }
    AnimationObject* pPtr;
};

class BipedAnim : public BSIntrusiveRefCounted {
public:
    ~BipedAnim();
    // Q14: stand-in class allocator (the engine's heap), as the release in the listing shows
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    static NiExtraData* FindParentExtra(NiAVObject* apObject);
    static NiAVObject* LoadAndAttachAddOn(TESModel* apModel, BIPED_OBJECT aeSlot, TESObjectREFR* apRef, BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspBiped, NiAVObject* apObject);
    static void AttachToParent(NiNode* apParent, NiNode* apChild, NiNode* apAttachNode, BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspBiped, BIPED_OBJECT aeSlot);
    NiAVObject* ApplySkinnedObjects(NiNode* apNode, BIPED_OBJECT aeSlot, bool abFirstPerson);

    NiNode* pRoot;
};
static_assert(offsetof(BipedAnim, pRoot) == 8, "BipedAnim pRoot");

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void unknownVirtual250(); virtual void unknownVirtual258(); virtual void unknownVirtual260();
    virtual void unknownVirtual268(); virtual void unknownVirtual270(); virtual void unknownVirtual278();
    virtual void unknownVirtual280(); virtual void unknownVirtual288(); virtual void unknownVirtual290();
    virtual void unknownVirtual298(); virtual void unknownVirtual2a0(); virtual void unknownVirtual2a8();
    virtual void unknownVirtual2b0(); virtual void unknownVirtual2b8(); virtual void unknownVirtual2c0();
    virtual void unknownVirtual2c8(); virtual void unknownVirtual2d0(); virtual void unknownVirtual2d8();
    virtual void unknownVirtual2e0(); virtual void unknownVirtual2e8(); virtual void unknownVirtual2f0();
    virtual void unknownVirtual2f8(); virtual void unknownVirtual300(); virtual void unknownVirtual308();
    virtual void unknownVirtual310(); virtual void unknownVirtual318(); virtual void unknownVirtual320();
    virtual void unknownVirtual328(); virtual void unknownVirtual330(); virtual void unknownVirtual338();
    virtual void unknownVirtual340(); virtual void unknownVirtual348(); virtual void unknownVirtual350();
    virtual void unknownVirtual358(); virtual void unknownVirtual360(); virtual void unknownVirtual368();
    virtual void unknownVirtual370(); virtual void unknownVirtual378(); virtual void unknownVirtual380();
    virtual void unknownVirtual388(); virtual void unknownVirtual390(); virtual void unknownVirtual398();
    virtual void unknownVirtual3a0(); virtual void unknownVirtual3a8(); virtual void unknownVirtual3b0();
    virtual void unknownVirtual3b8(); virtual void unknownVirtual3c0(); virtual void unknownVirtual3c8();
    virtual void unknownVirtual3d0(); virtual void unknownVirtual3d8(); virtual void unknownVirtual3e0();
    virtual void unknownVirtual3e8(); virtual void unknownVirtual3f0(); virtual void unknownVirtual3f8();
    virtual void unknownVirtual400(); virtual void unknownVirtual408(); virtual void unknownVirtual410();
    virtual void unknownVirtual418(); virtual void unknownVirtual420(); virtual void unknownVirtual428();
    virtual void unknownVirtual430(); virtual void unknownVirtual438(); virtual void unknownVirtual440();
    virtual void unknownVirtual448(); virtual void unknownVirtual450(); virtual void unknownVirtual458();
    virtual NiAVObject* Get3D() const;
    virtual void unknownVirtual468(); virtual void unknownVirtual470(); virtual void unknownVirtual478();
    virtual void unknownVirtual480(); virtual void unknownVirtual488(); virtual void unknownVirtual490();
    virtual void unknownVirtual498(); virtual void unknownVirtual4a0(); virtual void unknownVirtual4a8();
    virtual void unknownVirtual4b0(); virtual void unknownVirtual4b8(); virtual void unknownVirtual4c0();
    virtual void unknownVirtual4c8(); virtual void unknownVirtual4d0(); virtual void unknownVirtual4d8();
    virtual void unknownVirtual4e0(); virtual void unknownVirtual4e8(); virtual void unknownVirtual4f0();
    virtual void unknownVirtual4f8(); virtual void unknownVirtual500();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBipedSmartPtr(bool abFirstPerson) const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped() const;
    virtual void unknownVirtual518(); virtual void unknownVirtual520(); virtual void unknownVirtual528();
    virtual void unknownVirtual530(); virtual void unknownVirtual538(); virtual void unknownVirtual540();
    virtual void unknownVirtual548(); virtual void unknownVirtual550(); virtual void unknownVirtual558();
    virtual void unknownVirtual560(); virtual void unknownVirtual568(); virtual void unknownVirtual570();
    virtual void unknownVirtual578(); virtual void unknownVirtual580(); virtual void unknownVirtual588();
    virtual void unknownVirtual590(); virtual void unknownVirtual598(); virtual void unknownVirtual5a0();
    virtual void unknownVirtual5a8(); virtual void unknownVirtual5b0(); virtual void unknownVirtual5b8();
    virtual void unknownVirtual5c0(); virtual void unknownVirtual5c8(); virtual void unknownVirtual5d0();
    virtual void unknownVirtual5d8(); virtual void unknownVirtual5e0(); virtual void unknownVirtual5e8();
    virtual void unknownVirtual5f0(); virtual void unknownVirtual5f8(); virtual void unknownVirtual600();
    virtual void unknownVirtual608(); virtual void unknownVirtual610(); virtual void unknownVirtual618();
    virtual void unknownVirtual620(); virtual void unknownVirtual628(); virtual void unknownVirtual630();
    virtual void unknownVirtual638(); virtual void unknownVirtual640(); virtual void unknownVirtual648();
    virtual void unknownVirtual650(); virtual void unknownVirtual658(); virtual void unknownVirtual660();
    virtual void unknownVirtual668(); virtual void unknownVirtual670(); virtual void unknownVirtual678();
    virtual void unknownVirtual680(); virtual void unknownVirtual688(); virtual void unknownVirtual690();
    virtual void unknownVirtual698(); virtual void unknownVirtual6a0(); virtual void unknownVirtual6a8();
    virtual void unknownVirtual6b0(); virtual void unknownVirtual6b8(); virtual void unknownVirtual6c0();
    virtual void unknownVirtual6c8(); virtual void unknownVirtual6d0(); virtual void unknownVirtual6d8();
    virtual void unknownVirtual6e0(); virtual void unknownVirtual6e8(); virtual void unknownVirtual6f0();
    virtual void unknownVirtual6f8(); virtual void unknownVirtual700(); virtual void unknownVirtual708();
    virtual void unknownVirtual710(); virtual void unknownVirtual718(); virtual void unknownVirtual720();
    virtual void unknownVirtual728(); virtual void unknownVirtual730(); virtual void unknownVirtual738();
    virtual void unknownVirtual740(); virtual void unknownVirtual748(); virtual void unknownVirtual750();
    virtual void unknownVirtual758(); virtual void unknownVirtual760(); virtual void unknownVirtual768();
    virtual void unknownVirtual770(); virtual void unknownVirtual778(); virtual void unknownVirtual780();
    virtual void unknownVirtual788(); virtual void unknownVirtual790(); virtual void unknownVirtual798();
    virtual void unknownVirtual7a0(); virtual void unknownVirtual7a8(); virtual void unknownVirtual7b0();
    virtual void unknownVirtual7b8(); virtual void unknownVirtual7c0(); virtual void unknownVirtual7c8();
    virtual void unknownVirtual7d0();
    virtual void UpdateAnimation();

private:
    static TESObjectREFR* pPlayerRefr;
    friend class AnimationObjects;
};

class PlayerCharacter : public TESObjectREFR {};

template<class Handle> class BSPointerHandleManager {
public:
    struct Entry { unsigned int iHandleEntryBits; NiPointer<BSHandleRefObject> spPointer; };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template<class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};
template<class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
            aHandle.iBits = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

namespace BSResource { enum ErrorCode { RC_OK = 0 }; }
namespace BSModelDB {
    namespace DBTraits {
        struct ArgsType {
            unsigned int uiLODFadeMult;
            unsigned int uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    }
    BSResource::ErrorCode Demand(const char* apName, NiPointer<NiNode>& arspModel, const DBTraits::ArgsType& arArgs);
}

class BGSSaveLoadGame {
public:
    bool GetIsLoading() const { return ((iGlobalFlags >> 1) & 1) != 0; }

    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040;
    uint64_t unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088;
    uint64_t unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0;
    uint64_t unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160;
    uint64_t unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8;
    uint64_t unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0;
    uint64_t unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280;
    uint64_t unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8;
    uint64_t unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8, unk300, unk308, unk310;
    uint64_t unk318, unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358;
    unsigned int iGlobalFlags;
};
static_assert(offsetof(BGSSaveLoadGame, iGlobalFlags) == 0x360, "BGSSaveLoadGame iGlobalFlags");

template<class K> struct BSTScatterTableDefaultHashPolicy {};
template<class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits {};

template<class Traits>
class BSTScatterTableBase {
public:
    BSTScatterTableBase() {}
protected:
    ~BSTScatterTableBase();
public:
    unsigned int uiPad00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    const void* pSentinel;
    void* pAllocator;
    void* pEntries;
};

struct NiCloneMapPolicy {
    uint64_t uiPolicy;
};

template<class V>
struct NiCloneMap : public NiCloneMapPolicy,
    public BSTScatterTableBase<BSTScatterTableTraits<NiObject*, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject*>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, V, BSTScatterTableDefaultKVStorage> >, 256> > {
    NiCloneMap() {}
};

extern const char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256[];
extern const char BSTScatterTableKernel_deadbeef_NiObject_bool_256[];
extern unsigned int NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;
class NiCloningProcess {
public:
    NiCloningProcess() {}

    NiCloneMap<NiObject*> m_kCloneMap;
    NiCloneMap<bool> m_kProcessMap;
    unsigned int m_eCopyType;
    unsigned char m_cAppendChar;
    float m_kScale[3];
};
static_assert(sizeof(NiCloningProcess) == 0x78, "NiCloningProcess size");

// Q14: the shared BSAutoLock with a policy for the non-reentrant lock, whose header has no members yet; the wait is the
// shared BSSpinLock one
template<class T>
struct NonReentrantLockPolicy {
    static void Lock(T& arLock)
    {
        BSSpinLock::SpinWait wait;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&arLock.uiLock), 1, 0) != 0)
            wait();
        _mm_mfence();
    }
    static void Unlock(T& arLock)
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&arLock.uiLock), 0);
    }
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

// Q14: stand-in for the engine's scoped memory context (saves, sets and restores the thread's context)
class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT aeContext) : eOldContext(etMemContextS) { etMemContextS = aeContext; }
    ~AutoMemContext() { etMemContextS = eOldContext; }
private:
    MEM_CONTEXT eOldContext;
};

// Q14: owning copy of a biped smart pointer (the shared specialization has its layout only)
struct BipedAnimPtr : public BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> {
    explicit BipedAnimPtr(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspOther)
    {
        pPtr = arspOther.pPtr;
        if (arspOther.pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&arspOther.pPtr->uiRefCount));
    }
    ~BipedAnimPtr()
    {
        BipedAnim* pBiped = pPtr;
        if (pBiped && pBiped->DecRef() == 0)
            delete pBiped;
    }
};

extern BGSSaveLoadGame* pSaveLoadGame;
extern NiPointer<PlayerCharacter> pPlayer;
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern BSFixedString BSBehaviorGraphExtraData_TagS;
// Q14: the traversal's empty visitor object (a lambda in the original source)
struct SceneVisitor {};
extern void BSVisit_TraverseScenegraphAVObjects_lambda_29f7c148(NiAVObject* apRoot, const SceneVisitor& arVisitor);

class AnimationObjects : public BSTSingletonSDM<AnimationObjects, BSTSingletonSDMOpStaticBuffer> {
public:
    bool Loaded(QueuedAnimationObject* apQueuedAnimObj, bool abFinishLoadGame);

    // Q14: element access through the array buffer, reloaded at each use as the original does
    AnimationObject* Entry(unsigned int auiIndex) { return static_cast<BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>*>(AnimObject.data)[auiIndex]; }

    __forceinline void RemoveAnimFast(unsigned int auiIndex) {
        BSTArray<BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>& rArr = AnimObject;
        unsigned int uiRemaining = rArr.size - auiIndex - 1;
        unsigned int uiMove = uiRemaining < 1 ? uiRemaining : 1;
        AnimationObject* pObject = static_cast<BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>*>(rArr.data)[auiIndex];
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
        rArr.MoveItems(rArr.data, auiIndex, rArr.size - uiMove, uiMove, sizeof(BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>));
        --rArr.size;
    }
    BSTArray<BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> AnimObject;
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> pInputEnableLayer;
    unsigned int iInputLayerID;
    BSNonReentrantSpinLock ObjectALock;
};
static_assert(offsetof(AnimationObjects, ObjectALock) == 0x2c && sizeof(AnimationObjects) == 0x30, "AnimationObjects layout");

// Q14: the scene-object pointer assignment written out (the body of NiPointer's operator=: new reference first, old one\n// released after); the shared NiPointer<NiAVObject>::operator= is not inlined here, so spLoaded3D is held as a raw pointer
inline void AssignSceneObject(NiAVObject*& arpDestination, NiAVObject* apObject)
{
    if (arpDestination != apObject) {
        NiAVObject* pOld = arpDestination;
        if (apObject) apObject->IncRefCount();
        arpDestination = apObject;
        if (pOld) pOld->DecRefCount();
    }
}

// src: PC_PDB_2019 0x140f8d5d0
bool AnimationObjects::Loaded(QueuedAnimationObject* apQueuedAnimObj, bool abFinishLoadGame)
{
    AutoMemContext memContext(MC_GAME_ACTOR);
    BSAutoLock<BSNonReentrantSpinLock, NonReentrantLockPolicy> autoLock(ObjectALock);

    bool bRemoved = false;
    unsigned int uiIndex = 0;
    const unsigned int uiCount = AnimObject.size;
    for (; uiIndex < AnimObject.size; ++uiIndex) {
        if (Entry(uiIndex) && Entry(uiIndex)->spQueuedAnimObj == apQueuedAnimObj) {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Entry(uiIndex)->hRef, spref);
        TESObjectREFR* pRef = spref;
        NiPointer<NiAVObject> sp3D(pRef ? pRef->Get3D() : 0);

        if (!abFinishLoadGame && pSaveLoadGame->GetIsLoading()) {
            Entry(uiIndex)->bLoadOnFinishLoadSave = true;
        } else if (!sp3D) {
            Entry(uiIndex)->spQueuedAnimObj = 0;
            RemoveAnimFast(uiIndex);
            bRemoved = true;
        } else {
            Entry(uiIndex)->spQueuedAnimObj = 0;
            const char* pModelName = Entry(uiIndex)->pTESAnimObject->GetModel();
            NiPointer<NiNode> spparentNode;
            BSModelDB::DBTraits::ArgsType argstype;
            argstype.uiLODFadeMult = 3;
            argstype.uiLoadLevel = 0;
            argstype.bPrepareAfterLoad = true;
            argstype.bFaceGenModel = false;
            argstype.bUseErrorMarker = true;
            argstype.bCreateFadeNode = false;
            argstype.bLoadTextures = true;
            argstype.bPerformProcess = true;
            NiExtraData* pParentExtra = 0;
            NiExtraData* pExtraData = 0;
            BipedAnimPtr spbipedAnim(spref->GetBiped());
            if (BSModelDB::Demand(pModelName, spparentNode, argstype) == BSResource::RC_OK) {
                pParentExtra = BipedAnim::FindParentExtra(spparentNode);
                pExtraData = spparentNode->GetExtraData(BSBehaviorGraphExtraData_TagS);
            }
            NiCloningProcess cloneData;
            AnimationObject* _ao = Entry(uiIndex);
            cloneData.m_kCloneMap.pSentinel = BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
            _ao->BackupCheckOnRelease = sp3D;
            cloneData.m_kProcessMap.pSentinel = BSTScatterTableKernel_deadbeef_NiObject_bool_256;
            cloneData.m_kCloneMap.uiSize = 0; cloneData.m_kCloneMap.uiFree = 0; cloneData.m_kCloneMap.uiLastFree = 0;
            cloneData.m_kCloneMap.pEntries = 0;
            cloneData.m_kProcessMap.uiSize = 0; cloneData.m_kProcessMap.uiFree = 0; cloneData.m_kProcessMap.uiLastFree = 0;
            cloneData.m_kProcessMap.pEntries = 0;
            cloneData.m_eCopyType = NiObjectNET_ms_eCopyType;
            cloneData.m_cAppendChar = NiObjectNET_ms_cAppendCharacter;
            cloneData.m_kScale[2] = 1.0f; cloneData.m_kScale[1] = 1.0f; cloneData.m_kScale[0] = 1.0f;
            NiObject* pClone = spparentNode->Clone();
            NiNode* pCloneNode = pClone ? pClone->IsNode() : 0;
            if (!pParentExtra) {
                const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& rPlayerBiped = pPlayer->GetBipedSmartPtr(true);
                const bool bFirstPerson = (spbipedAnim.pPtr == rPlayerBiped.pPtr);
                AnimationObject* pObject = Entry(uiIndex);
                AssignSceneObject(pObject->spLoaded3D, spbipedAnim.pPtr->ApplySkinnedObjects(pCloneNode, BIPED_NONE, bFirstPerson));
                if (!Entry(uiIndex)->spLoaded3D) {
                    AssignSceneObject(Entry(uiIndex)->spLoaded3D, pCloneNode);
                    BipedAnim::AttachToParent(spbipedAnim.pPtr->pRoot, pCloneNode, 0, spbipedAnim, BIPED_NONE);
                }
            } else {
                {
                    AnimationObject* pObject = Entry(uiIndex);
                    TESObjectANIO* pForm = pObject->pTESAnimObject;
                    AssignSceneObject(pObject->spLoaded3D, BipedAnim::LoadAndAttachAddOn(pForm ? pForm : 0, BIPED_NONE, spref, spbipedAnim, 0));
                }
                if (pClone)
                    delete pClone;
            }
            if (pExtraData) {
                AnimationObject* pObject = Entry(uiIndex);
                pObject->CreateSimpleManager(*pObject->spLoaded3D, IO_TASK_PRIORITY_MID);
            }
            {
                NiAVObject* pLoaded3D = Entry(uiIndex)->spLoaded3D;
                if (pLoaded3D)
                    pLoaded3D->SetName(BSFixedString(pModelName));
            }
            AnimationObject* pObject = Entry(uiIndex);
            if (!pObject->bAttachVisible && pObject->spLoaded3D)
                pObject->spLoaded3D->SetAppCulled(true);
            BSVisit_TraverseScenegraphAVObjects_lambda_29f7c148(Entry(uiIndex)->spLoaded3D, SceneVisitor());
            TESObjectREFR* pActor = spref->cFormType == 0x41 ? static_cast<TESObjectREFR*>(spref) : 0;
            if (pActor)
                pActor->UpdateAnimation();
            if (spref == TESObjectREFR::pPlayerRefr) {
                if (!pInputEnableLayer) {
                    if (iInputLayerID != 0x7fffffff)
                        BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->GetLayerFromIDAlways(iInputLayerID, pInputEnableLayer);
                    else
                        BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->AllocateNewLayer(pInputEnableLayer, "Animation objects");
                }
                if (pInputEnableLayer) {
                    BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->EnableUserEventFlag(pInputEnableLayer->uiLayerID, UserEvents::USER_EVENT_FLAG_POVSWITCH, false, UserEvents::SENDER_ID_GAMEPLAY);
                    if (pInputEnableLayer)
                        iInputLayerID = pInputEnableLayer->uiLayerID;
                }
            }
        }
            break;
        }
    }
    return bRemoved;
}
