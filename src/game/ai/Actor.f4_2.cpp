// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include "BSExtraData.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiExtraData.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "shared/XMMATRIX.h"
#include "IMovementInterface.h"
#include "shared/SubgraphIdentifier.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"

// @f4 0x140d76000  game/ai/Actor.cpp:27408
namespace ns_Actor_InitHavok {
class Actor;
extern __declspec(thread) unsigned int etMemContextS;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// Helper names invented here: ScopedMemoryContext, WorldLock, CollisionFilter, CameraManager,
// DeadHavokParams, LiveHavokParams, EmptyInteractionLambda, HandleEntry, HavokToWorld.
struct ScopedMemoryContext {
    unsigned int uiPrevious;
    explicit ScopedMemoryContext(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }
};

class hknpBSWorld {
  public:
    unsigned char pad0[0x10];
    unsigned char m_worldData;
};
extern void hknpBSWorld_markForWrite(const hknpBSWorld *self);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *self);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *self);

class bhkWorld {
  public:
    unsigned char pad0[0x60];
    hknpBSWorld *spWorldNP;
};

struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld *pWorld;
    Mode eMode;
    explicit WorldLock(bhkWorld *apOwner) : eMode(Write) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            pWorld = apOwner ? apOwner->spWorldNP : 0;
            if (pWorld)
                hknpBSWorld_markForWrite(pWorld);
        } else {
            pWorld = 0;
            eMode = None;
        }
    }
    ~WorldLock() {
        if (pWorld) {
            if (eMode == Read)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }
};

class __declspec(align(16)) hkVector4f {
  public:
    __m128 m_quad;
    __forceinline void set(float a, float b, float c, float d) { m_quad = _mm_setr_ps(a, b, c, d); }
};

class __declspec(align(16)) hkTransformf {
  public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_translation;
};

class CFilter {
  public:
    union {
        unsigned int uiFilter;
        struct {
            unsigned short usFlags;
            unsigned short usSystemGroup;
        };
    };
    CFilter() : uiFilter(0) {}
    explicit CFilter(unsigned int auiFilter) : uiFilter(auiFilter) {}
};

class NiIntegerExtraData : public NiExtraData {
  public:
    int m_iValue;
};

class BSXFlags : public NiIntegerExtraData {
  public:
    static BSXFlags *Find(class NiObjectNET *apObject);
};

class NiObjectNET : public NiRefObject {
  public:
    bool RemoveExtraData(const BSFixedString &kKey);
    bool AddExtraData(NiExtraData *pkExtra);
    NiExtraData *GetExtraData(const BSFixedString &kKey) const;
};

class NiAVObject : public NiObjectNET {};
class NiNode : public NiAVObject {};

class BGSLoadGameSubBuffer {
  public:
    void *pBuffer;
};
class RagDollData;
class BGSObjectInstanceExtra;

struct DismemberedLimb {
    unsigned char pad0[0x24];
    unsigned char cLimb;
    unsigned char pad1[0xb];
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  public:
    T &operator[](unsigned int i) { return static_cast<T *>(data)[i]; }
};

class ExtraDismemberedLimbs : public BSExtraData {
  public:
    unsigned short sLimbs;
    unsigned short AppliedTo3D;
    bool bEaten;
    BSTArray<DismemberedLimb *> DismemberedLimbs;
};

class ExtraDataList {
  public:
    const BGSLoadGameSubBuffer &GetSavedHavokData() const;
    RagDollData *GetRagDollData();
};

class TESForm {
  public:
    virtual ~TESForm();
    unsigned char pad0[0xc];
    unsigned int iFormID;
    unsigned char padFormEnd[0x8];
};

class TESObjectCELL : public TESForm {
  public:
    unsigned char pad1[0x24];
    unsigned char cCellState;
    bhkWorld *GetHavokWorld();
    float GetExteriorWaterHeight();
};

class TESDataHandler {
  public:
    bool IsFormIDCreated(unsigned int aiFormID);
};

struct CollisionFilter {
    unsigned char pad0[0x1c];
    unsigned int uiNextGroup;
    unsigned int GetNextSystemGroup() {
        uiNextGroup = (uiNextGroup + 1) & 0xffff;
        if (uiNextGroup == 0)
            uiNextGroup = 10;
        return uiNextGroup;
    }
};

struct CameraManager {
    unsigned char pad0[0xa0];
    class Actor *pTarget;
};

struct LOADED_REF_DATA {
    unsigned char pad0[0x20];
    union {
        unsigned short iFlags;
        unsigned char cFlags;
    };
    bool QActive() const { return cFlags & 1; }
};

class BSHandleRefObject {
  public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct ObjectRefHandle {
    unsigned int iBits;
};

class BSAnimationGraphManager;
template <class T> struct BSTSmartPointerIntrusiveRefCount {};
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
  public:
    T *pPtr;
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer &rhs) : pPtr(rhs.pPtr) {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer() { Release(pPtr); }
    static void Release(T *apPtr) {
        if (apPtr && _InterlockedDecrement(reinterpret_cast<long *>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
    BSTSmartPointer &operator=(T *apRhs) {
        T *pOld = pPtr;
        if (apRhs != pOld) {
            if (apRhs)
                _InterlockedIncrement(reinterpret_cast<long *>(&apRhs->uiRefCount));
            pPtr = apRhs;
            Release(pOld);
        }
        return *this;
    }
    T *operator->() const { return pPtr; }
    operator T *() const { return pPtr; }
};

class BSAnimationGraphManager {
  public:
    virtual ~BSAnimationGraphManager();
    unsigned int uiRefCount;
};

class IAnimationGraphManagerHolder {
  public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager> &aspOut) const;
};

class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
  public:
    unsigned char padRef1[0x18];
    IAnimationGraphManagerHolder animGraph; // 0x48
    unsigned char padRef2[0x68];
    TESObjectCELL *pParentCell;             // 0xb8
    unsigned char padRef3[0x20];
    TESForm *pObjectReference;              // 0xe0
    unsigned char padRef4[0x8];
    LOADED_REF_DATA *pLoadedData;           // 0xf0
    BGSInventoryList* pInventoryList;                   // 0xf8
    ExtraDataList *spExtraList;             // 0x100
    unsigned char padRef5[0x8];             // 0x108..0x110

    bool GetEditorDead() const;
    virtual NiAVObject *Get3D() const;
    void InitModHavok(NiAVObject *apRoot);
    static void InitModHavok(bhkWorld *apWorld, NiAVObject *apRoot, const BGSObjectInstanceExtra *apExtra, bool abFormal);
    void UpdateReference3DStencilRef();
    bool Is3DActive() const {
        if (pLoadedData)
            return pLoadedData->QActive();
        return false;
    }


};

struct BIPOBJECT {
    unsigned char pad0[0x10];
    BGSObjectInstanceExtra *pModExtra; // 0x10
    unsigned char pad1[0x18];
    NiAVObject *spPartClone;           // 0x30
    unsigned char pad2[0x20];
};

class BipedAnim : public BSIntrusiveRefCounted {
  public:
    ~BipedAnim();
    static void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    NiNode* pRoot;                       // 0x08
    BIPOBJECT object[44];              // 0x10
    unsigned char pad1[0xf28];
};

class hknpCharacterState {
  public:
    enum hknpCharacterStateType {
        HK_CHARACTER_INVALID = 11
    };
};

class hknpCharacterContext {
  public:
    hknpCharacterState::hknpCharacterStateType getState() const;
};

class bhkCharacterStateChangeEvent {
  public:
    hknpCharacterState::hknpCharacterStateType eOldState;
    hknpCharacterState::hknpCharacterStateType eNewState;
};

class bhkNPCollisionObject : public NiRefObject {
  public:
    NiAVObject *m_pSceneObject; // 0x10
    CFilter GetCollisionFilterInfo() const;
    bool GetTransform(hkTransformf &arTransf) const;
    bool SetTransform(const hkTransformf &arTransf);
    bool SetAngularVelocity(const hkVector4f &arAngVel);

    void AddToWorld(bhkWorld *apWorld) {
        struct Vt {
            void *pad[0x168 / 8];
            void (*fn)(bhkNPCollisionObject *, bhkWorld *);
        };
        (*reinterpret_cast<Vt **>(this))->fn(this, apWorld);
    }
    void SetCollisionFilterInfo(CFilter aFilter) {
        struct Vt {
            void *pad[0x180 / 8];
            void (*fn)(bhkNPCollisionObject *, CFilter);
        };
        (*reinterpret_cast<Vt **>(this))->fn(this, aFilter);
    }
};

class bhkCharacterController : public bhkNPCollisionObject {
  public:
    unsigned char pad0[0x18];               // 0x18..0x30
    unsigned char moveFinishSource[0xb0];   // 0x30..0xe0
    unsigned char stateChangeSource[0x1c0]; // 0xe0..0x2a0
    hknpCharacterContext Context;           // 0x2a0
    unsigned char pad1[0x5f];               // 0x2a1..0x300
    unsigned int iFlags;                    // 0x300
    hknpCharacterState::hknpCharacterStateType eWantState; // 0x304
    unsigned char pad2[0x18];               // 0x308..0x320
    float fWaterHeight;                     // 0x320
    unsigned char pad3[0xbc];               // 0x324..0x3e0
    void *pUserData;                        // 0x3e0
    unsigned char pad4[0x68];               // 0x3e8..0x450

    static void RemoveCharConWorldObjFrom3D(NiAVObject &ar3d);
    void SetTrueState(hknpCharacterState::hknpCharacterStateType aeType);
    void SetImmobile(bool abImmobile);
    void SetLinearVelocity(const NiPoint3 &arLinVel);
    void SetNiObject(NiAVObject *apObject);
    void SetCollisionGroup(unsigned int aiGroup);
};

class __declspec(align(16)) bhkCharacterControllerCinfo {
  public:
    virtual ~bhkCharacterControllerCinfo();
    NiAVObject *pObject;               // 0x08
    CFilter iColFilter;                // 0x10
    bhkWorld *pWorld;                  // 0x18
    unsigned char pad0[0x80];          // 0x20..0xa0
};

class __declspec(align(16)) bhkCharRigidBodyControllerCinfo : public bhkCharacterControllerCinfo {
  public:
    bhkCharRigidBodyControllerCinfo();
    virtual ~bhkCharRigidBodyControllerCinfo();
    unsigned char rbPad[0xa0];         // 0xa0..0x140
};

class __declspec(align(16)) bhkCharProxyControllerCinfo : public bhkCharacterControllerCinfo {
  public:
    bhkCharProxyControllerCinfo();
    virtual ~bhkCharProxyControllerCinfo();
    unsigned char proxyPad[0xb0];      // 0xa0..0x150
};

class bhkCharRigidBodyController : public bhkCharacterController {
  public:
    static void *operator new(size_t n);
    bhkCharRigidBodyController(const bhkCharRigidBodyControllerCinfo &arInfo);
    unsigned char rbBodyPad[0x8a0 - sizeof(bhkCharacterController)];
};

class hknpCharacterProxyListener {
  public:
    virtual ~hknpCharacterProxyListener();
    void *pad;
};

class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController {
  public:
    static void *operator new(size_t n);
    bhkCharProxyController(bhkCharProxyControllerCinfo &arInfo);
    unsigned char proxyBodyPad[0x8c0 - sizeof(bhkCharacterController) - 0x10];
};

class bhkRagdollPenetrationUtil {
  public:
    virtual ~bhkRagdollPenetrationUtil();
    static void *operator new(size_t n);
    bhkRagdollPenetrationUtil();
    unsigned int uiRefCount;           // 0x08
    unsigned char pad0[0x40];          // 0x10..0x50
    bool Initialize(NiAVObject *apRoot, int aiGroup);
};

class TESRace {
  public:
    unsigned char pad0[0x1a0];
    unsigned int iFlags;               // 0x1a0
    bool HasFlag(unsigned int bit) const { return (iFlags >> bit) & 1; }
};

class AIProcess {
  public:
    unsigned char pad0[0xdf];
    unsigned char ucProcessLevel;      // 0xdf

    bhkCharacterController *GetCharController();
    void SetCharController(NiPointer<bhkCharacterController> apControl);
    bool GetRagdollPenetrationUtil(BSTSmartPointer<bhkRagdollPenetrationUtil> &arOut) const;
    void SetRagdollPenetrationUtil(BSTSmartPointer<bhkRagdollPenetrationUtil> &arIn);
    bhkNPCollisionObject *GetPoseBound() const;
    void SetupCharacterControllerForSitSleep(class Actor &arActor, TESObjectREFR *apFurniture, unsigned int aiFurnitureID);
    void RefreshClothExtraDataCache(const class Actor &arActor);
};

namespace TESHavokUtilities {
bool NotifyReferenceOfDynamicMovement(const TESObjectREFR &arRefr, bool aEnable);
}

namespace PowerArmor {
bool QActorInPowerArmor(const class Actor &arActor);
}

namespace RagdollSystemUtils {
struct HasRagdollFunctor {
    bool bSuccess;
    HasRagdollFunctor() : bSuccess(false) {}
};
struct SetRagdollGraphSyncFunctor {
    bool bSuccess;
    const bool bGraphSync;
    explicit SetRagdollGraphSyncFunctor(bool abSync) : bSuccess(false), bGraphSync(abSync) {}
};
struct AddRagdollToWorldFunctor {
    bool bSuccess;
    AddRagdollToWorldFunctor() : bSuccess(false) {}
};
} // namespace RagdollSystemUtils

class NiCamera;
class NiUpdateData {
  public:
    float fTime;
    NiCamera *pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
    NiUpdateData() : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};

// Q14: constructor initializes closure fields directly, eliminating 5 assignment temps so fWater stays in Pool #1.
struct DeadHavokParams {
    bhkWorld *pWorld;
    unsigned int uiGroup;
    bool bFlag;
    hkVector4f *pInitialVel;
    NiUpdateData *pNiUpdateData;
    DeadHavokParams(bhkWorld *w, unsigned int g, bool f, hkVector4f *v, NiUpdateData *u)
        : pWorld(w), uiGroup(g), bFlag(f), pInitialVel(v), pNiUpdateData(u) {}
};

struct LiveHavokParams {
    int *pMotionPropId;
    int *pDefaultLayer;
    unsigned int *pDefaultActorGroup;
    bool *pRagdollWithNoInitialPose;
    NiUpdateData *pNiUpdateData;
    hkVector4f *pInitialVel;
    void *pWorldBase;
};

struct EmptyInteractionLambda {};

extern BSFixedString BSXFlags_TagS;
extern BSFixedString BSDismembermentLimbExtraData_sTag;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern float fBS2HkScaleSC_Actor;
extern CollisionFilter *BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
extern Actor *TESObjectREFR_pPlayerRefr;
extern bool bhkCharacterController_bUseCharacterRBS_uValue_str;
extern CameraManager *BSTSingletonSDMBase_pinstanceS_VATS;
extern bool bUseCustomCCShapes_uValue_str;
extern unsigned int Main_iSceneIsComplex;
extern NiPoint3 NiPoint3_ZERO;
extern hkVector4f g_vectorfConstants_2_m128_f32_0;
extern hkVector4f g_vectorfConstants_29_m128_f32_0;
extern hkVector4f g_vectorfConstants_30_m128_f32_0;
extern hkVector4f g_vectorfConstants_31_m128_f32_0;

extern void BSVisit_TraverseScenegraphNPCollision_lambda_4a732a31(NiAVObject *apRoot, const DeadHavokParams &arParams);
extern void BSVisit_TraverseScenegraphNPCollision_lambda_547add61(NiAVObject *apRoot, LiveHavokParams *apParams);
extern hknpCharacterState::hknpCharacterStateType GetCCWantState(const Actor &arActor);
extern void FillCharacterControllerCInfo(const Actor &arActor, bhkCharacterControllerCinfo &arInfo, bool abAllowCustomShapes);
extern void BSTEventSource_bhkCharacterMoveFinishEvent_UnregisterSink(void *self, void *pSink);
extern void BSTEventSource_bhkCharacterStateChangeEvent_UnregisterSink(void *self, void *pSink);
extern void BSTEventSource_bhkCharacterMoveFinishEvent_RegisterSink(void *self, void *pSink);
extern void BSTEventSource_bhkCharacterStateChangeEvent_RegisterSink(void *self, void *pSink);
extern void BSTEventSource_bhkCharacterStateChangeEvent_Notify(void *self, const bhkCharacterStateChangeEvent &arEvent);
extern void BipedAnim_InitHavok(BipedAnim *&apBiped, int aeBipedObject, NiAVObject *ap3d);
extern ObjectRefHandle *AIProcess_GetOccupiedFurniture(const AIProcess *self, ObjectRefHandle *apRet);
struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spOut = static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (static_cast<unsigned int>(spOut->m_uiRefCount) >> 11) != iIndex) {
            spOut = 0;
        }
    } else {
        spOut = 0;
    }
    return spOut != 0;
}
extern unsigned int AIProcess_GetOccupiedFurnitureMarkerID(const AIProcess *self);
extern void TESObjectREFR_ForEachInteraction_lambda_9a100de1(const TESObjectREFR *self, EmptyInteractionLambda lam);
extern ExtraDismemberedLimbs *ExtraDataList_GetDismembermentExtra(ExtraDataList *self);
extern NiNode *AIProcess_GetDamageNode(const AIProcess *self, int aeIndex);
extern bool RemoveCollisionFromChildren(const bhkWorld *apWorld, NiNode &arParent, int aeLimb);
extern bool IAnimationGraphManagerHolder_Retarget3D(IAnimationGraphManagerHolder *self, bool abRemapBones);
extern void BSAnimationGraphManager_ForEachAnimationGraph_HasRagdollFunctor(BSAnimationGraphManager *self, RagdollSystemUtils::HasRagdollFunctor &arFunctor);
extern void BSAnimationGraphManager_ForEachAnimationGraph_SetRagdollGraphSyncFunctor(BSAnimationGraphManager *self, RagdollSystemUtils::SetRagdollGraphSyncFunctor &arFunctor);
extern void BSAnimationGraphManager_ForEachAnimationGraph_AddRagdollToWorldFunctor(BSAnimationGraphManager *self, RagdollSystemUtils::AddRagdollToWorldFunctor &arFunctor);

class Perks;
class Actor : public TESObjectREFR {
  public:
    struct RagdollInstantData {
        TESObjectREFR *pTarget;
        bool bChangeMotionOnAttachments;
        bool bSetUnlockedBoneConstraintsEnabled;
        bool bWarnOnFailure;
        RagdollInstantData()
            : pTarget(0), bChangeMotionOnAttachments(false), bSetUnlockedBoneConstraintsEnabled(false),
              bWarnOnFailure(true) {}
    };

    unsigned char padAct0[0x24];       // 0x110..0x134
    unsigned int uiActorStateFlags;    // 0x134
    unsigned char padAct1[0x18];       // 0x138..0x150
    unsigned char moveFinishSink[0x10]; // 0x150
    unsigned char stateChangeSink[0x10]; // 0x160
    unsigned char padAct2[0x160];      // 0x170..0x2d0
    unsigned int m_uFlags;             // 0x2d0
    bool QMovable() const { return (m_uFlags >> 1) & 1; }
    unsigned char padAct3[0x2c];       // 0x2d4..0x300
    AIProcess *pCurrentProcess;        // 0x300
    unsigned char padAct4[0x70];       // 0x308..0x378
    unsigned int eCriticalStage;       // 0x378
    unsigned char padAct5[0x9c];       // 0x37c..0x418
    TESRace *pRace;                    // 0x418
    Perks* pPerks;                      // 0x420
    BipedAnim *spBiped;                // 0x428
    unsigned char padAct6[0xc];        // 0x430..0x43c
    unsigned int uiFlags;              // 0x43c

    virtual void InitHavok();

    NiAVObject *GetRoot3D() const;
    bool ShouldSwimAtSurface() const;
    bool ShouldBeRagdolled() const;
    void RagdollInstant(const RagdollInstantData &arData);

    bool IsDead(bool abNotEssential) const {
        struct Vt {
            void *pad[0x600 / 8];
            bool (*fn)(const Actor *, bool);
        };
        return (*reinterpret_cast<Vt *const *>(this))->fn(this, abNotEssential);
    }
    NiAVObject *Get3DVirtual() const {
        struct Vt {
            void *pad[0x460 / 8];
            NiAVObject *(*fn)(const Actor *);
        };
        return (*reinterpret_cast<Vt *const *>(this))->fn(this);
    }
    void Update3DPosition(bool abWarp) {
        struct Vt {
            void *pad[0x558 / 8];
            void (*fn)(Actor *, bool);
        };
        (*reinterpret_cast<Vt **>(this))->fn(this, abWarp);
    }
};

// Q14: __forceinline Havok-to-world scale helper (same pattern as Actor::ProcessInWater 0x140d9c410).
static __forceinline float HavokToWorld(float v) { return fBS2HkScaleSC_Actor * v; }

// Our helper name: runs a functor over the holder's animation graphs.
template <class Holder>
static __forceinline void ForEachAnimationGraph(Holder &arHolder, RagdollSystemUtils::HasRagdollFunctor &arFunctor) {
    BSTSmartPointer<BSAnimationGraphManager> spManager;
    if (arHolder.GetAnimationGraphManagerImpl(spManager))
        BSAnimationGraphManager_ForEachAnimationGraph_HasRagdollFunctor(spManager, arFunctor);
}
template <class Holder>
static __forceinline void ForEachAnimationGraph(Holder &arHolder, RagdollSystemUtils::SetRagdollGraphSyncFunctor &arFunctor) {
    BSTSmartPointer<BSAnimationGraphManager> spManager;
    if (arHolder.GetAnimationGraphManagerImpl(spManager))
        BSAnimationGraphManager_ForEachAnimationGraph_SetRagdollGraphSyncFunctor(spManager, arFunctor);
}
template <class Holder>
static __forceinline void ForEachAnimationGraph(Holder &arHolder, RagdollSystemUtils::AddRagdollToWorldFunctor &arFunctor) {
    BSTSmartPointer<BSAnimationGraphManager> spManager;
    if (arHolder.GetAnimationGraphManagerImpl(spManager))
        BSAnimationGraphManager_ForEachAnimationGraph_AddRagdollToWorldFunctor(spManager, arFunctor);
}

// Our helper name: starts the live-actor Havok setup with its closure.
static __forceinline void InitLiveHavok(NiAVObject *apRoot, int *apMotionPropId, int *apLayer, unsigned int *apGroup, bool *apNoPose, NiUpdateData *apUpdate, hkVector4f *apVel, void *apWorldBase) {
    LiveHavokParams params;
    params.pMotionPropId = apMotionPropId;
    params.pDefaultLayer = apLayer;
    params.pDefaultActorGroup = apGroup;
    params.pRagdollWithNoInitialPose = apNoPose;
    params.pNiUpdateData = apUpdate;
    params.pInitialVel = apVel;
    params.pWorldBase = apWorldBase;
    BSVisit_TraverseScenegraphNPCollision_lambda_547add61(apRoot, &params);
}

// Our helper name: the reference for the furniture the process is using.
static __forceinline NiPointer<TESObjectREFR> GetCurrentFurniture(const AIProcess *apProcess) {
    ObjectRefHandle hFurniture;
    ObjectRefHandle *pHandle = AIProcess_GetOccupiedFurniture(apProcess, &hFurniture);
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(*pHandle, spRef);
    return spRef;
}

// src: PC_PDB_2019 0x140d76000
void Actor::InitHavok() {
    ScopedMemoryContext kMemContext(0x38);
    if (!pCurrentProcess || (pCurrentProcess->ucProcessLevel > 1 && !GetEditorDead()))
        return;

    TESObjectCELL *pCell = pParentCell;
    if (!pCell)
        return;
    if ((unsigned char)(pCell->cCellState - 7) > 1)
        return;
    if (Is3DActive())
        return;

    bhkWorld *pw = pCell->GetHavokWorld();
    NiAVObject *pRoot3D = GetRoot3D();
    NiAVObject *p3D = TESObjectREFR::Get3D();
    if (p3D != pRoot3D && p3D && pRoot3D) {
        BSXFlags *pFlags3D = BSXFlags::Find(p3D);
        BSXFlags *pFlagsRoot = BSXFlags::Find(pRoot3D);
        if (pFlags3D && pFlags3D != pFlagsRoot) {
            if (pFlagsRoot)
                pRoot3D->RemoveExtraData(BSXFlags_TagS);
            pRoot3D->AddExtraData(pFlags3D);
        }
    }

    if (GetEditorDead() && pw) {
        WorldLock kLock(pw);
        if (p3D)
            bhkCharacterController::RemoveCharConWorldObjFrom3D(*p3D);
        bool bFlag = pObjectReference && BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(pObjectReference->iFormID);
        hkVector4f initialVel;
        initialVel.set(0.0f, 0.0f, HavokToWorld(-1.0f), 0.0f);
        bFlag = bFlag && spExtraList->GetSavedHavokData().pBuffer == 0 && spExtraList->GetRagDollData() == 0;
        NiUpdateData updateData;
        unsigned int uiGroup = BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->GetNextSystemGroup();
        TESHavokUtilities::NotifyReferenceOfDynamicMovement(*this, true);
        BSVisit_TraverseScenegraphNPCollision_lambda_4a732a31(pRoot3D, DeadHavokParams(pw, uiGroup, bFlag, &initialVel, &updateData));
        InitModHavok(pRoot3D);
        if (pLoadedData)
            pLoadedData->iFlags |= 1;
        return;
    }

    switch (eCriticalStage) {
    case 2:
    case 4:
        return;
    default:
        break;
    }

    bhkCharacterController *pCharCtrl = pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
    hknpCharacterState::hknpCharacterStateType eOldState = GetCCWantState(*this);
    if (pCharCtrl) {
        BSTEventSource_bhkCharacterMoveFinishEvent_UnregisterSink(pCharCtrl->moveFinishSource, moveFinishSink);
        BSTEventSource_bhkCharacterStateChangeEvent_UnregisterSink(pCharCtrl->stateChangeSource, stateChangeSink);
        eOldState = pCharCtrl->Context.getState();
    }

    TESRace *pRaceLocal = pRace;
    int edefaultLayer = (pRaceLocal && pRaceLocal->HasFlag(18)) ? 0x21 : 8;

    if (!pCharCtrl) {
        if (this != TESObjectREFR_pPlayerRefr && bhkCharacterController_bUseCharacterRBS_uValue_str && (!pRaceLocal || !pRaceLocal->HasFlag(24)) &&
            this != BSTSingletonSDMBase_pinstanceS_VATS->pTarget) {
            bhkCharRigidBodyControllerCinfo info;
            info.pWorld = pw;
            FillCharacterControllerCInfo(*this, info, bUseCustomCCShapes_uValue_str);
            pCharCtrl = new bhkCharRigidBodyController(info);
        } else {
            bhkCharProxyControllerCinfo info;
            FillCharacterControllerCInfo(*this, info, bUseCustomCCShapes_uValue_str);
            pCharCtrl = new bhkCharProxyController(info);
        }

        if (pRaceLocal && pObjectReference) {
            if (pRaceLocal->HasFlag(10))
                pCharCtrl->iFlags |= 0x10004000;
            else
                pCharCtrl->iFlags &= ~0x10004000;
        }

        pCurrentProcess->SetCharController(NiPointer<bhkCharacterController>(pCharCtrl));
        float fWater = pCell->GetExteriorWaterHeight();
        pCharCtrl->pUserData = this;
        pCharCtrl->fWaterHeight = HavokToWorld(fWater);
        if (Main_iSceneIsComplex)
            pCharCtrl->iFlags |= 0x100000;
        else
            pCharCtrl->iFlags &= ~0x100000;
        if (!PowerArmor::QActorInPowerArmor(*this))
            pCharCtrl->iFlags |= 0x200000;

        hknpCharacterState::hknpCharacterStateType eWant = GetCCWantState(*this);
        pCharCtrl->eWantState = eWant;
        pCharCtrl->SetTrueState(eWant);

        if (!QMovable()) {
            WorldLock kLock(pw);
            pCharCtrl->SetImmobile(true);
            pCharCtrl->SetLinearVelocity(NiPoint3_ZERO);
            pCharCtrl->SetAngularVelocity(g_vectorfConstants_2_m128_f32_0);
        }

        if (ShouldSwimAtSurface())
            pCharCtrl->iFlags |= 0x80000000;
    }

    if (TESObjectREFR::Get3D())
        bhkCharacterController::RemoveCharConWorldObjFrom3D(*TESObjectREFR::Get3D());

    // Q14: raw pointer with explicit addref/scoped single-load release instead of a 1-member smart pointer
    // so spbiped stays in the pointer coloring list and coalesces into rbx (same pattern as 0x140c57280/0x14042fde0).
    BipedAnim *spbiped = spBiped;
    if (spbiped)
        _InterlockedIncrement(reinterpret_cast<long *>(&spbiped->uiRefCount));
    {
    BipedAnim *pBiped = spbiped;
    if (pBiped) {
        for (unsigned int i = 0; i < 44; i++) {
            if (pBiped->object[i].pModExtra)
                TESObjectREFR::InitModHavok(pw, pBiped->object[i].spPartClone, pBiped->object[i].pModExtra, false);
            BipedAnim_InitHavok(spbiped, i, pBiped->object[i].spPartClone);
        }
    }

    InitModHavok(pRoot3D);

    BSTSmartPointer<bhkRagdollPenetrationUtil> spragdollDetection;
    if (!pCurrentProcess || !pCurrentProcess->GetRagdollPenetrationUtil(spragdollDetection)) {
        spragdollDetection = new bhkRagdollPenetrationUtil();
        pCurrentProcess->SetRagdollPenetrationUtil(spragdollDetection);
    }

    bhkNPCollisionObject *pPoseBound = pCurrentProcess->GetPoseBound();
    if (pPoseBound && pw) {
        pPoseBound->AddToWorld(pw);
        WorldLock kLock(pw);
        pPoseBound->SetCollisionFilterInfo(
            CFilter(((unsigned int)pCharCtrl->GetCollisionFilterInfo().usSystemGroup << 16) | 8));
        hkTransformf poseBoundTransf;
        pPoseBound->GetTransform(poseBoundTransf);
        poseBoundTransf.m_col0.m_quad = g_vectorfConstants_29_m128_f32_0.m_quad;
        poseBoundTransf.m_col1.m_quad = g_vectorfConstants_30_m128_f32_0.m_quad;
        poseBoundTransf.m_col2.m_quad = g_vectorfConstants_31_m128_f32_0.m_quad;
        pPoseBound->SetTransform(poseBoundTransf);
    }

    NiAVObject *pOldNiObj = pCharCtrl->m_pSceneObject;
    bool bShouldRagdoll = ShouldBeRagdolled();
    BSTSmartPointer<bhkRagdollPenetrationUtil> spragdollPenUtil;
    if (bShouldRagdoll && pCurrentProcess && pCurrentProcess->GetRagdollPenetrationUtil(spragdollPenUtil)) {
        edefaultLayer = !IsDead(true) ? 8 : 0x20;
        bhkCharacterController *pCC2 = pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
        int iGroup = (pCC2 ? pCC2->GetCollisionFilterInfo() : CFilter(0)).usSystemGroup;
        bhkRagdollPenetrationUtil *pPen = spragdollPenUtil;
        pPen->Initialize(Get3DVirtual(), iGroup);
    }

    bool bIsDead = IsDead(true);
    if (pOldNiObj != pRoot3D)
        pCharCtrl->SetNiObject(pRoot3D);

    Update3DPosition(false);

    if ((uiActorStateFlags & 0xc0000) != 0) {
        AIProcess *pProc = pCurrentProcess;
        if (pProc) {
            NiPointer<TESObjectREFR> spcurrfur(GetCurrentFurniture(pProc));
            unsigned int uiMarker = AIProcess_GetOccupiedFurnitureMarkerID(pProc);
            pProc->SetupCharacterControllerForSitSleep(*this, spcurrfur, uiMarker);
        }
    }

    TESObjectREFR_ForEachInteraction_lambda_9a100de1(this, EmptyInteractionLambda());

    if (pw) {
        WorldLock kLock(pw);
        int motionPropId = bShouldRagdoll ? 1 : 2;
        bhkCharacterController *pCC2 = pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
        unsigned int defaultActorGroup = (pCC2 ? pCC2->GetCollisionFilterInfo() : CFilter(0)).usSystemGroup;
        pCharCtrl->SetCollisionGroup(defaultActorGroup);
        hkVector4f initialVel;
        initialVel.set(0.0f, 0.0f, HavokToWorld(-1.0f), 0.0f);
        bool ragdollWithNoInitialPose =
            bShouldRagdoll && spExtraList->GetSavedHavokData().pBuffer == 0 && spExtraList->GetRagDollData() == 0;
        NiUpdateData updateData;
        InitLiveHavok(pRoot3D, &motionPropId, &edefaultLayer, &defaultActorGroup, &ragdollWithNoInitialPose,
                      &updateData, &initialVel, &pw->spWorldNP->m_worldData);
    }

    ExtraDismemberedLimbs *pDism = ExtraDataList_GetDismembermentExtra(spExtraList);
    if (pDism && pCurrentProcess) {
        // Q14: C++11 [&] loop-lambda idiom (as in 0x140eadcd0) captures pw by reference so post-lock reloads match.
        auto removeLimb = [&](DismemberedLimb *pLimb) {
            NiNode *pNode = AIProcess_GetDamageNode(pCurrentProcess, pLimb->cLimb);
            if (pNode) {
                NiIntegerExtraData *pExtra = reinterpret_cast<NiIntegerExtraData *>(pNode->GetExtraData(BSDismembermentLimbExtraData_sTag));
                if (!pExtra || pExtra->m_iValue != pLimb->cLimb)
                    RemoveCollisionFromChildren(pw, *pNode, pLimb->cLimb);
            }
        };
        unsigned int uiCount = pDism->DismemberedLimbs.size;
        for (unsigned int i = 0; i < uiCount; i++) {
            removeLimb(pDism->DismemberedLimbs[i]);
        }
    }

    IAnimationGraphManagerHolder_Retarget3D(&animGraph, false);
    RagdollSystemUtils::HasRagdollFunctor hasRagdollFunct;
    ForEachAnimationGraph(animGraph, hasRagdollFunct);

    RagdollInstantData data;
    if (!hasRagdollFunct.bSuccess) {
        TESHavokUtilities::NotifyReferenceOfDynamicMovement(*this, bIsDead);
        if (!bShouldRagdoll) {
            uiFlags |= 0x100;
        } else {
            uiFlags &= ~0x100;
        }
    } else {
        RagdollSystemUtils::SetRagdollGraphSyncFunctor syncFunc(bShouldRagdoll);
        ForEachAnimationGraph(animGraph, syncFunc);
        if (bShouldRagdoll) {
            data.bSetUnlockedBoneConstraintsEnabled = bIsDead;
            data.bChangeMotionOnAttachments = true;
            RagdollSystemUtils::AddRagdollToWorldFunctor attemptAddRagdoll;
            ForEachAnimationGraph(animGraph, attemptAddRagdoll);
        }
    }
    if (bShouldRagdoll)
        RagdollInstant(data);

    if (!Is3DActive())
        UpdateReference3DStencilRef();
    if (pLoadedData)
        pLoadedData->iFlags |= 1;

    BSTEventSource_bhkCharacterMoveFinishEvent_RegisterSink(pCharCtrl->moveFinishSource, moveFinishSink);
    BSTEventSource_bhkCharacterStateChangeEvent_RegisterSink(pCharCtrl->stateChangeSource, stateChangeSink);
    hknpCharacterState::hknpCharacterStateType eNewState = pCharCtrl->Context.getState();
    if (eOldState != hknpCharacterState::HK_CHARACTER_INVALID && eOldState != eNewState) {
        bhkCharacterStateChangeEvent stateChange;
        stateChange.eOldState = eOldState;
        stateChange.eNewState = eNewState;
        BSTEventSource_bhkCharacterStateChangeEvent_Notify(pCharCtrl->stateChangeSource, stateChange);
    }

    pCurrentProcess->RefreshClothExtraDataCache(*this);
    }
    BipedAnim *pRelBiped = spbiped;
    if (pRelBiped && _InterlockedDecrement(reinterpret_cast<long *>(&pRelBiped->uiRefCount)) == 0)
        delete pRelBiped;
}
}   // namespace ns_Actor_InitHavok

// @f4 0x140d7cc70  game/ai/Actor.cpp:30727
namespace ns_Actor_UpdateMotionDrivenState {
class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            delete this;
    }

    volatile long iRefCount;   // 08
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            p->DecRefCount();
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class IMovementInterface {
public:
    virtual ~IMovementInterface();
    virtual void SetAnimationDriven();
    virtual void SetMotionDriven();
    virtual void SetAnimationDrivenAllowRotation();
    virtual bool IsMotionDriven() const;
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void RegisterInterface();
    virtual void Unk02();
    virtual IMovementInterface* QueryInterface(const void* apID);
};

extern const char IMovementMotionDrivenControl_TypeString[];
extern const char IMovementQueryTweenerState_TypeString[];
extern bool bAllowGraphDrivenS_uValue_str;

class AIProcess {
public:
    void GetLastGraphMotionVariables(bool& abAnimationDriven, bool& abGraphDriven) const;
    void SetLastGraphMotionVariables(bool abAnimationDriven, bool abGraphDriven);
};

struct BSAnimationGraphEvent;
template <class T> class BSTEventSource;
enum BSEventNotifyControl { BSEventNotifyControl_Continue = 0 };

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& aEvent, BSTEventSource<T>* apSource) = 0;
};

struct BSActiveGraphIfInactiveEvent;

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arGraph) const;
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void DoFailedToLoadGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager();
    virtual void ShouldUpdateAnimation();
    virtual void GetGraphVariableCacheSize();
    virtual void Unk16();
    virtual bool GetGraphVariableCacheBool(int aiIndex, bool& abValue) const;
};

namespace AnimationSystemUtils {
    const BSAnimationGraphEvent& QMotionDrivenEvent();
    const BSAnimationGraphEvent& QAnimationDrivenEvent();
    const BSAnimationGraphEvent& QAllowRotationEvent();
}

class TESForm {
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk050();
    virtual void Unk051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk076();
    virtual void Unk077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk112();
    virtual void Unk113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk139();
    virtual void Unk140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Unk161();
    virtual void Unk162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual void IsInCombat();
    virtual void UpdateCombat();
    virtual void StopCombat();
    virtual void GetUsesAttackPercents();
    virtual void GetPowerAttackPercent();
    virtual void WeaponSwingCallBack();
    virtual void SetActorStartingPosition();
    virtual void SetLifeState();
    virtual void HasBeenAttacked();
    virtual void SetBeenAttacked();
    virtual void UseSkill();
    virtual void IsAtPoint();
    virtual void IsInFaction();
    virtual void HasPerkEntries();
    virtual void ForEachPerkEntry();
    virtual void ApplyPerksFromBase();
    virtual void StartPowerAttackCoolDown();
    virtual void IsPowerAttackCoolingDown();
    virtual void HandleHealthDamage();
    virtual void QSpeakingDone();
    virtual void SetSpeakingDone();
    virtual void CalculateLOSLocation();
    virtual void CreateMovementController();
    virtual bool IsInScene277() const;
    virtual void GetSpeakingAnimArchType();
    virtual void KillImpl();
    virtual void DoReparentWeapon();
    virtual void DrinkPotion();
    virtual void CheckCast();
    virtual void CheckTempModifiers();
    virtual void SetLastRiddenMount();
    virtual void QLastRiddenMount();
    virtual void CalculateCachedOwnerIsUndead();
    virtual void CalculateCachedOwnerIsNPC();
    virtual void SetSneaking();
    virtual void ResetHavokPhysics();
    virtual void ShouldDoCharacterUpdate();
    virtual bool IsInFurniture291() const;

    char pad08[0x38 - 8];
};

class TESObjectREFR : public TESForm, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public IAnimationGraphManagerHolder {
public:
    char pad50[0x300 - 0x50];
};

class ActorMover;
class BGSKeyword;
class Actor : public TESObjectREFR {
public:
    virtual void UpdateMotionDrivenState();
    bool IsGraphSetGraphDriven() const;
    void ForceUpdateCachedMovementType();

protected:
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent& aEvent, BSTEventSource<BSAnimationGraphEvent>* apSource);

public:
    AIProcess* pCurrentProcess;                                     // 300
    ActorMover* pActorMover;                                              // 308
    BGSKeyword* pSpeakingAnimArchType;                                    // 310
    BSTSmartPointer<MovementControllerNPC> spMovementController;    // 318
};

// src: PC_PDB_2019 0x140d7cc70
void Actor::UpdateMotionDrivenState()
{
    if (!spMovementController)
        return;
    IMovementInterface* pmovement = spMovementController->QueryInterface(IMovementMotionDrivenControl_TypeString);
    if (!pmovement)
        return;

    bool bwantMotionDriven = true;
    bool bisMotionDriven = pmovement->IsMotionDriven();
    bool blastAnimationDriven = false;
    bool blastGraphDriven = false;
    pCurrentProcess->GetLastGraphMotionVariables(blastAnimationDriven, blastGraphDriven);
    bool bwantAnimationSynced = false;
    bool bisGraphDriven = IsGraphSetGraphDriven() && !IsInScene277() && !IsInFurniture291() && bAllowGraphDrivenS_uValue_str;
    if (blastGraphDriven != bisGraphDriven)
        ForceUpdateCachedMovementType();

    BSTSmartPointer<BSAnimationGraphManager> spanimGraph;
    if (GetAnimationGraphManagerImpl(spanimGraph)) {
        bool bwantAnimationDriven = false;
        bool bvar7 = false;
        if (GetGraphVariableCacheBool(1, bwantAnimationDriven)) {
            GetGraphVariableCacheBool(7, bvar7);
            bwantMotionDriven = !bwantAnimationDriven && !bvar7;
        }
        if (GetGraphVariableCacheBool(0, bwantAnimationSynced))
            bwantMotionDriven = !bwantAnimationDriven && !bvar7 && !bwantAnimationSynced;
    }
    bool bisAllowingRotation = false;
    GetGraphVariableCacheBool(8, bisAllowingRotation);
    bool bwantAllowRotation = spMovementController && spMovementController->QueryInterface(IMovementQueryTweenerState_TypeString) && bwantMotionDriven;

    if (blastGraphDriven != bisGraphDriven || bisMotionDriven != bwantMotionDriven || blastAnimationDriven != bwantAnimationSynced || bisAllowingRotation != bwantAllowRotation) {
        const BSAnimationGraphEvent& event = bwantMotionDriven ? AnimationSystemUtils::QMotionDrivenEvent()
            : bwantAnimationSynced ? AnimationSystemUtils::QAllowRotationEvent() : AnimationSystemUtils::QAnimationDrivenEvent();
        Actor::ProcessEvent(event, 0);
        pCurrentProcess->SetLastGraphMotionVariables(bwantAnimationSynced, bisGraphDriven);
    }
}
}   // namespace ns_Actor_UpdateMotionDrivenState

// @f4 0x140d7ceb0  game/ai/Actor.cpp:6165
namespace ns_Actor_UpdateMovement_Primary {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    bool IsOk() const;
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    float x, y, z;
};

extern const NiPoint3 NiPoint3_ZERO; // NiPoint3::ZERO.

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    explicit NiPoint3A(const NiPoint3& other) : NiPoint3(other) {}
    NiPoint3A& operator=(const NiPoint3& other)
    {
        NiPoint3::operator=(other);
        return *this;
    }
    NiPoint3A& operator=(const NiPoint3A& other)
    {
        _mm_store_ps(&x, _mm_load_ps(&other.x));
        return *this;
    }

    NiPoint3A operator*(float scale) const
    {
        NiPoint3A result;
        _mm_store_ps(&result.x, _mm_mul_ps(_mm_set1_ps(scale), _mm_load_ps(&x)));
        return result;
    }
};

struct MovementHandlerOutputDataSmallDelta {
    MovementHandlerOutputDataSmallDelta()
        : movementAngles(NiPoint3_ZERO), rotationSpeed(NiPoint3_ZERO), speed(0.0f), acceleration(0.0f)
    {}

    NiPoint3A movementAngles;
    NiPoint3A rotationSpeed;
    float speed;
    __declspec(align(16)) float acceleration;
};

struct MovementTweenerOutputData {
    MovementTweenerOutputData() : additiveVelocity(NiPoint3_ZERO), additiveRotation(NiPoint3_ZERO) {}

    NiPoint3 additiveVelocity;
    NiPoint3 additiveRotation;
};

struct ActorMovementData {
    ActorMovementData()
        : movementAngles(NiPoint3_ZERO), rotationSpeed(NiPoint3_ZERO), speed(0.0f), additiveVelocity(NiPoint3_ZERO),
          additiveRotation(NiPoint3_ZERO)
    {}

    NiPoint3A movementAngles;
    NiPoint3A rotationSpeed;
    float speed;
    __declspec(align(16)) NiPoint3 additiveVelocity;
    NiPoint3 additiveRotation;
};

extern const BSFixedString FixedStrings_strSpeed;

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    static void operator delete(void*);
    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* value)
    {
        if (value && value->DecRef() == 0)
            delete value;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}
    ~BSTSmartPointer() { RefCount::Release(ptr); }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

class IAnimationGraphManagerHolder {
public:
    enum GraphVariable { kUseGraphSpeed = 9 };

    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString&);
    virtual void UpdateAnimationGraphManager();
    virtual void ModifyInitialAnimationStateImpl(bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>&) const;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager>&);
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void BuildAnimationGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager();
    virtual void ResetAnimationGraph();
    virtual void SetGraphVariable();
    virtual void GetGraphVariableFloat();
    virtual bool GetGraphVariableBool(GraphVariable, bool&) const;
    virtual bool GetGraphVariableBoolByName(const BSFixedString&, bool&) const;
    virtual bool GetGraphVariableImpl(const BSFixedString&, float&) const;
};

class MovementControllerAI {
public:
    virtual ~MovementControllerAI();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface*);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
    virtual IMovementInterface* GetInterface(const BSFixedString&);
    virtual void UnregisterInterface(const BSFixedString&);
    virtual void Update();
    virtual void UpdateController();
    virtual void UpdateSmallDelta(float, MovementHandlerOutputDataSmallDelta&, MovementTweenerOutputData&);
};

class MovementControllerNPC : public MovementControllerAI {};

class AIProcess {
public:
    void SetDesiredSpeed(float);
    void SetDirection(float);
    void SetPitch(float);
    void SetPitchRotationSpeed(float);
    void SetRoll(float);
    void SetRollRotationSpeed(float);
    void SetHeadingRotationSpeed(float);
    void SetAnimationSpeed(float);
    void SetMovementOutputData(const ActorMovementData&);
};

enum SIT_SLEEP_STATE { kSitting = 3 };
enum FLY_STATE : unsigned { kNotFlying = 0, kPerched = 5 };

class ActorState {
public:
    SIT_SLEEP_STATE GetSitSleepState() const { return methods->DoGetSitSleepState(this); }
    bool IsFlying() const { return flyState != kNotFlying && flyState != kPerched; }

private:
    struct VTable {
        void (*otherMethods[0x120 / sizeof(void*)])();
        SIT_SLEEP_STATE (*DoGetSitSleepState)(const ActorState*);
    };

    const VTable* methods;
    unsigned : 14;
    FLY_STATE flyState : 3;
    unsigned : 15;
    uint32_t actionState;
};

class TESObjectREFR {
public:
    float GetScale() const;

protected:
    unsigned char beforeGraphHolder[0x48];
    IAnimationGraphManagerHolder graphHolder;
    unsigned char referenceData[0x110 - 0x50];
};

class Actor : public TESObjectREFR {
public:
    void UpdateMovement_Primary(float deltaTime);
    bool GetTransformFromGraph() const;
    bool GetKnockedDownMovementDelta(NiPoint3&);
    bool IsOnMount() const;
    bool IsBeingRidden() const;

protected:
    void AdjustSpeedToSyncToFurnitureEntry(float&);

private:
    struct VTable {
        void (*beforeApply[0x568 / sizeof(void*)])();
        void (*ApplyMovementData)(Actor*, float, const NiPoint3A&, const NiPoint3&);
        void (*beforeModify[(0x928 - 0x570) / sizeof(void*)])();
        void (*ModifyMovementData)(Actor*, float, NiPoint3&, NiPoint3&);
    };

    const VTable& GetMovementVirtuals() const { return **reinterpret_cast<const VTable* const*>(this); }

    unsigned char magicTarget[0x18];
    ActorState actorState;
    unsigned char beforeProcess[0x300 - 0x138];
    AIProcess* pCurrentProcess;
    unsigned char beforeMovementController[0x318 - 0x308];
    BSTSmartPointer<MovementControllerNPC> spMovementController;
};

namespace MovementUtils {
void ComputeDirectionFromEulerAngles(const NiPoint3&, NiPoint3&);
}

extern "C" void StoreMovementDeltaDerivedInfoOnProcess(Actor*, float, const NiPoint3&, const NiPoint3&);
extern __declspec(thread) unsigned int etMemContextS;

enum MemoryContext { kMovementMemory = 0x4c };

class AutoMemContext {
public:
    explicit AutoMemContext(MemoryContext context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

private:
    unsigned int previous;
};

// src: PC_PDB_2019 0x140d7ceb0
void Actor::UpdateMovement_Primary(float afTimeDelta)
{
    NiPoint3 moveDelta(NiPoint3_ZERO);
    NiPoint3 angleDelta(NiPoint3_ZERO);
    const bool transformFromGraph = GetTransformFromGraph();
    MovementHandlerOutputDataSmallDelta data;
    MovementTweenerOutputData tweenerOutput;
    const bool isKnockedDown = GetKnockedDownMovementDelta(moveDelta);

    if (!isKnockedDown && (!IsOnMount() || actorState.GetSitSleepState() != kSitting)) {
        BSTSmartPointer<BSAnimationGraphManager> spanimGraphManager;
        if (graphHolder.GetAnimationGraphManagerImpl(spanimGraphManager)) {
            bool bspeedSynced = false;
            graphHolder.GetGraphVariableBool(IAnimationGraphManagerHolder::kUseGraphSpeed, bspeedSynced);
            if (bspeedSynced) {
                float fspeed = 0.0f;
                graphHolder.GetGraphVariableImpl(FixedStrings_strSpeed, fspeed);
                fspeed *= GetScale();
                pCurrentProcess->SetDesiredSpeed(fspeed);
            }

            {
                AutoMemContext memoryContext(kMovementMemory);
                spMovementController->UpdateSmallDelta(afTimeDelta, data, tweenerOutput);
                if (!data.movementAngles.IsOk())
                    data.movementAngles = NiPoint3_ZERO;
                if (!data.rotationSpeed.IsOk())
                    data.rotationSpeed = NiPoint3_ZERO;
            }

            pCurrentProcess->SetDesiredSpeed(data.speed);
            pCurrentProcess->SetDirection(data.movementAngles.z);
            if (IsBeingRidden() || actorState.IsFlying()) {
                pCurrentProcess->SetPitch(data.movementAngles.x);
                pCurrentProcess->SetPitchRotationSpeed(data.rotationSpeed.x);
                if (actorState.IsFlying()) {
                    pCurrentProcess->SetRoll(data.movementAngles.y);
                    pCurrentProcess->SetRollRotationSpeed(data.rotationSpeed.y);
                }
            }
            pCurrentProcess->SetRoll(data.movementAngles.y);
            pCurrentProcess->SetHeadingRotationSpeed(data.rotationSpeed.z);
        }

        MovementUtils::ComputeDirectionFromEulerAngles(data.movementAngles, moveDelta);
        if (!transformFromGraph)
            AdjustSpeedToSyncToFurnitureEntry(data.speed);

        const float distance = data.speed >= 5.0f ? data.speed * afTimeDelta : 0.0f;
        moveDelta *= distance;
        angleDelta = data.rotationSpeed * afTimeDelta;

        if (!transformFromGraph) {
            if (pCurrentProcess)
                pCurrentProcess->SetAnimationSpeed(data.speed);
            GetMovementVirtuals().ModifyMovementData(this, afTimeDelta, moveDelta, angleDelta);
            moveDelta += tweenerOutput.additiveVelocity * afTimeDelta;
            angleDelta += tweenerOutput.additiveRotation * afTimeDelta;
        } else {
            ActorMovementData moveData;
            moveData.movementAngles = data.movementAngles;
            moveData.rotationSpeed = data.rotationSpeed;
            moveData.speed = data.speed;
            moveData.additiveVelocity = tweenerOutput.additiveVelocity;
            moveData.additiveRotation = tweenerOutput.additiveRotation;
            pCurrentProcess->SetMovementOutputData(moveData);
        }
    } else if (isKnockedDown) {
        pCurrentProcess->SetMovementOutputData(ActorMovementData());
    }

    if (!transformFromGraph)
        GetMovementVirtuals().ApplyMovementData(this, afTimeDelta, NiPoint3A(moveDelta), angleDelta);
    else if (isKnockedDown)
        StoreMovementDeltaDerivedInfoOnProcess(this, afTimeDelta, moveDelta, angleDelta);
}
}   // namespace ns_Actor_UpdateMovement_Primary

// @f4 0x140d7d580  game/ai/Actor.cpp:6547
namespace ns_Actor_PotentiallyFixRagdollState {
class NiAVObject;
class bhkWorld;

class NiPoint4 {
public:
    struct NiPoint4Struct {
        float x, y, z, w;
    };
    union {
        NiPoint4Struct v;
        float pt[4];
    };
};
class __declspec(align(16)) NiMatrix3 {
public:
    NiPoint4 entry[3];
};

extern void DirectX_XMScalarSinCos(float *pSin, float *pCos, float Value) throw();
extern const __m128 DirectX_g_XMNegateX;
extern const __m128 DirectX_g_XMIdentityR2;
static inline void XMStoreFloat3x4A(NiMatrix3 *pDestination, const XMMATRIX &M) {
    _mm_store_ps(&pDestination->entry[0].v.x, M.r[0]);
    _mm_store_ps(&pDestination->entry[1].v.x, M.r[1]);
    _mm_store_ps(&pDestination->entry[2].v.x, M.r[2]);
}
static inline XMMATRIX XMMatrixRotationZ(float Angle) {
    float fSinAngle, fCosAngle;
    DirectX_XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);
    __m128 vSin = _mm_set_ss(fSinAngle);
    __m128 vCos = _mm_set_ss(fCosAngle);
    XMMATRIX M;
    __m128 vTemp = _mm_unpacklo_ps(vCos, vSin);
    M.r[0] = vTemp;
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(3, 2, 0, 1));
    M.r[1] = _mm_mul_ps(vTemp, DirectX_g_XMNegateX);
    M.r[2] = DirectX_g_XMIdentityR2;
    M.r[3] = DirectX_g_XMIdentityR2;
    return M;
}

class CFilter {
public:
    CFilter() : uiFilter(0) {}
    unsigned short GetSystemGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }
    unsigned uiFilter;
};

class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const throw();
};

class bhkRagdollPenetrationUtil {
public:
    virtual ~bhkRagdollPenetrationUtil() throw();
    long uiRefCount;
};

template <class T> struct BSTSmartPointer {
    T *pObject;
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T *p = pObject;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    T *operator->() const { return pObject; }
};

class AIProcess;
class Actor;
class TESObjectREFR;

extern NiAVObject *TESObjectREFR_Get3D(TESObjectREFR const *self) throw();
extern bool AIProcess_GetRagdollPenetrationUtil(AIProcess const *self, BSTSmartPointer<bhkRagdollPenetrationUtil> &arRagdollPen) throw();
extern bhkNPCollisionObject *AIProcess_GetCharController(AIProcess *self) throw();
extern bool bhkRagdollPenetrationUtil_Initialize(bhkRagdollPenetrationUtil *self, NiAVObject *apRoot, int aiGroup) throw();
extern void bhkCharacterController_SetWorld(bhkNPCollisionObject *self, bhkWorld *apWorld) throw();
extern void AIProcess_ComputeLastTimeProcessed(AIProcess *self) throw();
extern void AIProcess_SetDyingTimer(AIProcess *self, float afTimer) throw();
extern float fDyingTimer_uValue_str;

struct RagdollInstantData {
    Actor *pActor;
    bool b0;
    bool b1;
    bool b2;
};
extern void Actor_RagdollInstant(Actor *self, const RagdollInstantData &arData) throw();

struct ActorVTable {
    void *pad0[0x68 / 8];
    bool (*AddChange)(Actor *, unsigned int);
    void *pad1[(0x638 - 0x70) / 8];
    float (*GetHeading)(const Actor *);
    void *pad2[(0x828 - 0x640) / 8];
    void (*SetLifeState)(Actor *, int);
};

class TESObjectREFR {
public:
    ActorVTable *vtable;
};

class Actor : public TESObjectREFR {
public:
    char pad[0x2d0 - 8];
    unsigned int m_uFlags;
    char pad2[0x300 - 0x2d4];
    AIProcess *pCurrentProcess;

    bool GetFlag(unsigned int bit) const { return ((m_uFlags >> bit) & 1) != 0; }
    __forceinline unsigned int GetCollisionGroup() {
        bhkNPCollisionObject *controller = pCurrentProcess ? AIProcess_GetCharController(pCurrentProcess) : 0;
        return (controller ? controller->GetCollisionFilterInfo() : CFilter()).GetSystemGroup();
    }
    void PotentiallyFixRagdollState();
};

// src: PC_PDB_2019 0x140d7d580
void Actor::PotentiallyFixRagdollState() {
    if (GetFlag(11) && pCurrentProcess) {
        NiAVObject *p3D = TESObjectREFR_Get3D(this);
        if (p3D) {
            BSTSmartPointer<bhkRagdollPenetrationUtil> spragdollPenUtil;
            if (pCurrentProcess && AIProcess_GetRagdollPenetrationUtil(pCurrentProcess, spragdollPenUtil))
                bhkRagdollPenetrationUtil_Initialize(spragdollPenUtil.pObject, p3D, GetCollisionGroup());
            vtable->SetLifeState(this, 1);
            bhkNPCollisionObject *controller = pCurrentProcess ? AIProcess_GetCharController(pCurrentProcess) : 0;
            if (controller)
                bhkCharacterController_SetWorld(controller, 0);
            NiMatrix3 rot;
            XMStoreFloat3x4A(&rot, XMMatrixRotationZ(-vtable->GetHeading(this)));
            vtable->AddChange(this, 4);
            AIProcess_ComputeLastTimeProcessed(pCurrentProcess);
            RagdollInstantData data;
            data.b0 = false;
            data.b1 = false;
            data.b2 = true;
            data.pActor = this;
            Actor_RagdollInstant(this, data);
            AIProcess_SetDyingTimer(pCurrentProcess, fDyingTimer_uValue_str);
            m_uFlags &= ~0x800u;
        }
    }
}
}   // namespace ns_Actor_PotentiallyFixRagdollState

// @f4 0x140d7ddf0  game/ai/Actor.cpp:30606
namespace ns_Actor_UpdateAnimationMovement {
// Actor::UpdateAnimationMovement (0x140d7ddf0): moves a living, standing actor by its animation (scaled for
// VATS), and updates its 3D and muzzle flashes when the game updates 3D.

extern __declspec(thread) unsigned int etMemContextS;   // the thread's memory context

// Sets the thread's memory context while it lives.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }
    unsigned int uiSaved;
};

class NiCamera;
class Actor;
class TESObjectREFR;

class NiAVObject
{
public:
    struct NiUpdateData
    {
        NiUpdateData(float afTime, unsigned int auiFlags) : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiUpdateFlags(0), uiRenderObjects(0) {}
        float fTime;                    // 00
        NiCamera* pCamera;              // 08
        unsigned int uiFlags;           // 10
        unsigned int uiUpdateFlags;     // 14
        unsigned int uiRenderObjects;   // 18
    };
    void Update(NiUpdateData& arData);   // Update
};

namespace Main
{
    NiCamera* WorldRootCamera();   // MenuRootCamera
}

class VATS
{
public:
    float GetUpdateMult(const TESObjectREFR* apRef) const;   // GetUpdateMult

    char cPad00[0x40];
    unsigned int eMode;         // 40
    char cPad44[0x90 - 0x44];
    Actor* pTarget;             // 90
};
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;     // VATS::pinstanceS

class bhkCharacterController
{
public:
    char cPad000[0x37c];
    float fFallDistance;        // 37c
};

struct UpdateMuzzleFlashLambda
{
    Actor* pActor;
};

class AIProcess
{
public:
    bhkCharacterController* AIProcess_GetCharController();        // GetCharController
    bool GetLookAt() const;
    void DisableLookAt(Actor* apActor);             // DisableLookAt
    int ForEachMuzzleFlash(UpdateMuzzleFlashLambda& arFunctor);   // ForEachMuzzleFlash<lambda>

    char cPad00[0xdf];
    unsigned char cProcessLevel;    // df
};

class ActorState
{
public:
    virtual ~ActorState();
    virtual void AS001();
    virtual void AS002();
    virtual void AS003();
    virtual void AS004();
    virtual void AS005();
    virtual void AS006();
    virtual void AS007();
    virtual void AS008();
    virtual void AS009();
    virtual void AS010();
    virtual void AS011();
    virtual void AS012();
    virtual void AS013();
    virtual void AS014();
    virtual void AS015();
    virtual void AS016();
    virtual void AS017();
    virtual void AS018();
    virtual void AS019();
    virtual void AS020();
    virtual void AS021();
    virtual void AS022();
    virtual void AS023();
    virtual void AS024();
    virtual void AS025();
    virtual void AS026();
    virtual void AS027();
    virtual void AS028();
    virtual void AS029();
    virtual void AS030();
    virtual void AS031();
    virtual void AS032();
    virtual void AS033();
    virtual void AS034();
    virtual void AS035();
    virtual int GetFlyState() const;   // 120

    unsigned int GetSitSleepState() const { return (uiFlags01 >> 17) & 0xf; }
    unsigned int GetKnockState() const { return (uiFlags01 >> 21) & 0xf; }

    unsigned int uiFlags01;     // 08
};

class TESRace
{
public:
    char cPad000[0x1ac];
    unsigned int eSize;         // 1ac
};

class GameFlags
{
public:
    bool QFlag1() const { return ((uiFlags >> 1) & 1) != 0; }

    char cPad000[0x360];
    unsigned int uiFlags;       // 360
};
extern GameFlags* pSaveLoadGame;

extern float appTimer_fDelta;         // the frame time
extern float fAIMaxLargeCreatureHeadTrackDistance_uValue_str;         // the fall distance limit for large races
extern float fAIMaxHeadTrackDistanceFromPC_uValue_str;         // the fall distance limit
extern float fCellAppTime;         // the 3D update time

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void VA005();
    virtual void VA006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void VA050();
    virtual void VA051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void VA076();
    virtual void VA077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void VA112();
    virtual void VA113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void VA139();
    virtual NiAVObject* Get3D() const;          // 460
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void VB161();
    virtual void VB162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void VB179();
    virtual void VB180();
    virtual void VB181();
    virtual void VB182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDead(bool abNotEssential) const;    // 600
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual void IsInCombat();
    virtual void UpdateCombat();
    virtual void StopCombat();
    virtual void GetUsesAttackPercents();
    virtual void GetPowerAttackPercent();
    virtual void WeaponSwingCallBack();
    virtual void SetActorStartingPosition();
    virtual void SetLifeState();
    virtual void HasBeenAttacked();
    virtual void SetBeenAttacked();
    virtual void UseSkill();
    virtual void IsAtPoint();
    virtual void IsInFaction();
    virtual void HasPerkEntries();
    virtual void ForEachPerkEntry();
    virtual void ApplyPerksFromBase();
    virtual void StartPowerAttackCoolDown();
    virtual void IsPowerAttackCoolingDown();
    virtual void HandleHealthDamage();
    virtual void QSpeakingDone();
    virtual void SetSpeakingDone();
    virtual void CalculateLOSLocation();
    virtual void CreateMovementController();
    virtual void ShouldPivotToFaceCamera();
    virtual void GetSpeakingAnimArchType();
    virtual void KillImpl();
    virtual void DoReparentWeapon();
    virtual void DrinkPotion();
    virtual void CheckCast();
    virtual void CheckTempModifiers();
    virtual void SetLastRiddenMount();
    virtual void QLastRiddenMount();
    virtual void CalculateCachedOwnerIsUndead();
    virtual void CalculateCachedOwnerIsNPC();
    virtual void SetSneaking();
    virtual void ResetHavokPhysics();
    virtual void ShouldDoCharacterUpdate();
    virtual void GetAnimationCanBeInterpolated();
    virtual void GetResponseString();
    virtual void ModifyMovementData();
    virtual void UpdateCombatControllerSettings();
    virtual void UpdateFadeSettings();
    virtual void ComputeMotionFeedbackSpeedAndDirection();
    virtual void UpdateFeedbackGraphSpeedAndDirection();
    virtual void UpdateActor3DPosition();
    virtual void PrecacheData();
    virtual void WornArmorChanged();
    virtual void UpdateMovement(float afDelta, bool abForce);   // 968

    char cPad008[0x128 - 0x08];
};

class Actor : public TESObjectREFR
{
public:
    void UpdateAnimationMovement(float afDelta);
    int GetProcessLevel() const { return currentProcess ? currentProcess->cProcessLevel : -1; }

    ActorState kActorState;         // 128
    char cPad138[0x2d0 - 0x138];
    unsigned int uiActorFlags;      // 2d0
    char cPad2d4[0x300 - 0x2d4];
    AIProcess* currentProcess;      // 300
    char cPad308[0x418 - 0x308];
    TESRace* pRace;                 // 418
};

// src: PC_PDB_2019 0x140d7ddf0
void Actor::UpdateAnimationMovement(float afDelta)
{
    const bool bCanMove = !IsDead(true) && kActorState.GetSitSleepState() != 1 &&
                          (kActorState.GetKnockState() == 0 || kActorState.GetKnockState() == 7) && kActorState.GetFlyState() != 7;
    float fDelta = appTimer_fDelta;
    VATS* pVATS = BSTSingletonSDMBase_pinstanceS_VATS;
    if (pVATS->eMode == 1 && this == pVATS->pTarget)
        fDelta *= pVATS->GetUpdateMult(this);
    if (bCanMove && GetProcessLevel() == 0)
    {
        bhkCharacterController* pController = currentProcess->AIProcess_GetCharController();
        if (pController && pController->fFallDistance >= 0.0f &&
            !(pController->fFallDistance > (pRace->eSize == 3 ? fAIMaxLargeCreatureHeadTrackDistance_uValue_str : fAIMaxHeadTrackDistanceFromPC_uValue_str)))
            UpdateMovement(fDelta, false);
        else if (currentProcess->GetLookAt())
            currentProcess->DisableLookAt(this);
    }

    MemoryContextScope kScope(0x65);
    if (!pSaveLoadGame->QFlag1())
    {
        uiActorFlags |= 1;
    }
    else
    {
        NiAVObject* p3D = Get3D();
        if (p3D)
        {
            NiAVObject::NiUpdateData kData(fCellAppTime, 0x301);
            kData.pCamera = Main::WorldRootCamera();
            p3D->Update(kData);
            UpdateMuzzleFlashLambda kLambda = { this };
            currentProcess->ForEachMuzzleFlash(kLambda);
        }
    }
}
}   // namespace ns_Actor_UpdateAnimationMovement

// @f4 0x140db80d0  game/ai/Actor.cpp:31102
namespace ns_Actor_SetSwimming {
class BGSAction;
class TESIdleForm;
class PlayerCharacter;
namespace BSStringPool { struct Entry; }



class ActorState {
public:
    virtual ~ActorState();

protected:
    enum { kSwimming = 0x400 };
    bool DoGetMoveModeBits(unsigned short mode) const;
    bool DoSetMoveModeBits(unsigned short mode);
    bool DoClearMoveModeBits(unsigned short mode);

private:
    unsigned int stateFlags[2];
};

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    BSStringPool::Entry* entry;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
    T* object;
};

class ActionInput {
public:
    enum ACTIONPRIORITY { kTry = 2 };

    struct Data {
        Data() : weight(0.0f) {}
        float weight;
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY priority, TESObjectREFR* subject, BGSAction* action, TESObjectREFR* target, Data data);

private:
    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> ref;
    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> targetRef;
    BGSAction* action;
    ACTIONPRIORITY priority;
    Data data;
};

class ActionOutput {
public:
    ActionOutput()
        : sequenceType(kNoSequence), idleSequence(nullptr), selectedIdle(nullptr), sequenceIndex(0)
    {}

private:
    enum SequenceType { kNoSequence };
    BSFixedString animEvent;
    BSFixedString targetAnimEvent;
    SequenceType sequenceType;
    TESIdleForm* idleSequence;
    TESIdleForm* selectedIdle;
    unsigned int sequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput {
public:
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* subject, BGSAction* action, TESObjectREFR* target, Data data)
        : ActionInput(priority, subject, action, target, data), flags(0)
    {}

    virtual ~BGSActionData() {}

private:
    unsigned int flags;
};

class TESActionData : public BGSActionData {
public:
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* subject, BGSAction* action, TESObjectREFR* target, Data data)
        : BGSActionData(priority, subject, action, target, data)
    {}

    virtual ~TESActionData() {}
    virtual bool DoIt();
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    bool SetSwimming(bool swimming);
    bool UseScreenSpaceMovement() const;
    void ForceUpdateCachedMovementType();
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_2;
extern BGSAction* ActionSwimStart_pForm;
extern BGSAction* ActionSwimStop_pForm;
void SetDwordAtBA4To3F000000(unsigned int* player);

// src: PC_PDB_2019 0x140db80d0
bool Actor::SetSwimming(bool abTF)
{
    const bool wasSwimming = DoGetMoveModeBits(kSwimming);
    if (abTF)
        DoSetMoveModeBits(kSwimming);
    else
        DoClearMoveModeBits(kSwimming);

    if (wasSwimming != abTF) {
        BGSAction* action;
        if (abTF) {
            action = ActionSwimStart_pForm;
        } else {
            action = ActionSwimStop_pForm;
            if (this == TESObjectREFR_pPlayerRefr && !UseScreenSpaceMovement())
                SetDwordAtBA4To3F000000(reinterpret_cast<unsigned int*>(pPlayer_2));
        }

        TESActionData actionData(ActionInput::kTry, this, action, nullptr, ActionInput::Data());
        const bool completed = actionData.DoIt();
        ForceUpdateCachedMovementType();
        return completed;
    }
    return true;
}
}   // namespace ns_Actor_SetSwimming

// @f4 0x140db85b0  game/ai/Actor.cpp:6915
namespace ns_Actor_SetSneaking {
class Actor;
class SpellItem;
class TESBoundObject;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_refCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount()
    {
        _InterlockedIncrement(&m_refCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* object) : m_pObject(object)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }

    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    T* m_pObject;
};

// Opaque sub-object at offset 0x48 of a reference.
struct IAnimationGraphManagerHolder
{
    uint64_t unk00;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    IAnimationGraphManagerHolder unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t pParentCell;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t data_pObjectReference;
    uint64_t unk0E8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
    };

    // src: PC_PDB_2019 0x140560d00
    static bool HandleEntryPoint(ENTRY_POINT entryPoint, Actor* perkOwner, ...);
};

namespace TESObjectREFR_Events
{
    // src: PC_PDB_2019 0x140435a70
    void SendEnterSneaking(const NiPointer<TESObjectREFR>& ref);
}

extern uint64_t FixedStrings_strIsInSneak;

void IAnimationGraphManagerHolder_SetGraphVariable_bool(IAnimationGraphManagerHolder* owner, uint64_t* value, bool set);

class Actor : public TESObjectREFR
{
public:
    virtual bool SetSneaking(bool sneaking);

    // src: PC_PDB_2019 0x1400243e0
    bool IsSneaking() const
    {
        return moveState == 1;
    }

    // src: PC_PDB_2019 0x140e13ba0
    void ApplySpell(SpellItem* spell, Actor* target, TESBoundObject* source);

    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    uint64_t unk128;
    uint32_t unk130;
    uint32_t unk134Low : 11;
    uint32_t moveState : 3;
};

// src: PC_PDB_2019 0x140db85b0
bool Actor::SetSneaking(bool abSneaking)
{
    if (abSneaking != IsSneaking())
    {
        IAnimationGraphManagerHolder_SetGraphVariable_bool(&unk048, &FixedStrings_strIsInSneak, abSneaking);
        if (abSneaking)
        {
            SpellItem* pspell = 0;
            BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(0x45), this, &pspell);
            if (pspell)
            {
                ApplySpell(pspell, this, 0);
            }
            NiPointer<TESObjectREFR> ref(this);
            TESObjectREFR_Events::SendEnterSneaking(ref);
        }
        moveState = abSneaking ? 1 : 0;
    }
    return true;
}
}   // namespace ns_Actor_SetSneaking

// @f4 0x140db8940  game/ai/Actor.cpp:31391
namespace ns_Actor_SetupTweenerForNextIdleTargetLocAndOrient_SubgraphIdentifier {
class ScrapHeap;

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

class BSScrapArrayAllocator
{
public:
    void Deallocate();

protected:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

// The shared array-base header does not declare these lifetime operations.
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray()
    {
        if (this->data) {
            const unsigned int count = size;
            if (count) {
                T* item = static_cast<T*>(this->data);
                size_t remaining = count;
                do {
                    item->~T();
                    ++item;
                } while (--remaining);
            }
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

namespace AnimationSystemUtils {
struct UtilsClipData {
    ~UtilsClipData();
    unsigned char clipFields[0x20];
};

bool GetStoredClipInfoFromEvent(const SubgraphIdentifier& subgraph, const BSFixedString& graphName,
                                const BSFixedString& eventName, BSScrapArray<UtilsClipData>& clips);
}

struct __declspec(align(16)) IdleMovementData
{
    IdleMovementData();
    unsigned char movementFields[0xd0];
};

struct IdleResultMovementData : IdleMovementData
{
    IdleResultMovementData() : idleFormID(0) {}

    BSFixedString idleName;
    unsigned int idleFormID;
};


class TESIdleForm : public TESForm
{
public:
    unsigned char conditionsAndIdleLinks[0x28];
    BSFixedString animEvent;
    BSFixedString animGraphName;
    BSFixedString formEditorID;
};


namespace MovementTweenerAnimationUtils {
bool GetAnimationMovementData(const TESObjectREFR& actor, unsigned int idleFormID, const BSFixedString& idleName,
                              const BSScrapArray<AnimationSystemUtils::UtilsClipData>& clips,
                              IdleResultMovementData& movement, bool includeMotion);
}

class Actor : public TESObjectREFR
{
public:
    bool SetupTweenerForNextIdleTargetLocAndOrient(IdleResultMovementData* movement, const NiPoint3& location,
                                                 const NiPoint3& orientation);
    bool SetupTweenerForNextIdleTargetLocAndOrient(const TESIdleForm& idle, const SubgraphIdentifier& subgraph,
                                                 const NiPoint3& location, const NiPoint3& orientation);
};

// src: PC_PDB_2019 0x140db8940
bool Actor::SetupTweenerForNextIdleTargetLocAndOrient(const TESIdleForm& arIdle, const SubgraphIdentifier& arSubGraphID,
                                                    const NiPoint3& arTargetLocation, const NiPoint3& arTargetOrient)
{
    BSScrapArray<AnimationSystemUtils::UtilsClipData> clipData;
    IdleResultMovementData idleData;
    return AnimationSystemUtils::GetStoredClipInfoFromEvent(arSubGraphID, arIdle.animGraphName, arIdle.animEvent, clipData) &&
           MovementTweenerAnimationUtils::GetAnimationMovementData(*this, arIdle.GetFormID(), arIdle.formEditorID, clipData,
                                                                  idleData, true) &&
           SetupTweenerForNextIdleTargetLocAndOrient(&idleData, arTargetLocation, arTargetOrient);
}
}   // namespace ns_Actor_SetupTweenerForNextIdleTargetLocAndOrient_SubgraphIdentifier

// @f4 0x140db8c40  game/ai/Actor.cpp:31421
namespace ns_Actor_SetupTweenerForNextIdleTargetLocAndOrient_IdleResultMovementData {
class NiPoint3 {
public:
    float x, y, z;

    explicit NiPoint3(const __m128& vector) : x(vector.m128_f32[0]), y(vector.m128_f32[1]), z(vector.m128_f32[2]) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

class NiMatrix3 {
public:
    NiPoint3 Rotate(const __m128& vector) const
    {
        const __m128 x = _mm_shuffle_ps(vector, vector, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 y = _mm_shuffle_ps(vector, vector, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 z = _mm_shuffle_ps(vector, vector, _MM_SHUFFLE(2, 2, 2, 2));
        const __m128 xTerm = _mm_mul_ps(x, columns[0]);
        const __m128 yTerm = _mm_mul_ps(y, columns[1]);
        const __m128 zTerm = _mm_mul_ps(z, columns[2]);
        const __m128 transformed = _mm_add_ps(_mm_add_ps(yTerm, xTerm), zTerm);
        return NiPoint3(transformed);
    }

private:
    __m128 columns[3];
};

struct IdleResultMovementData {
    char beforeTranslation[0x30];
    __m128 translation;
    char beforeRotation[0x10];
    NiPoint3 rotation;
};

class MovementCorrection {
public:
    MovementCorrection();
    ~MovementCorrection();
    void SetupCorrectionTargetPosVelAndIdle(const IdleResultMovementData&, const NiPoint3&, const NiPoint3&,
                                           const NiPoint3&, const NiPoint3&);

private:
    __declspec(align(16)) char correctionData[0x90];
};

class BSFixedString;
struct IMovementInterface {
    virtual ~IMovementInterface();
};

class IMovementSetTweener : public IMovementInterface {
public:
    virtual bool SetTweenerData(const MovementCorrection&) = 0;
};

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface*) = 0;
    virtual const IMovementInterface* GetInterfaceConst(const BSFixedString&) const = 0;
    virtual IMovementInterface* GetInterface(const BSFixedString&) = 0;
};

class MovementControllerNPC : public IMovementControllerRegisterInterface {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    bool HasValue() const { return pointer != nullptr; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class IMovementState {
public:
    void GetCCRotation(NiMatrix3&) const;

protected:
    virtual ~IMovementState();
};

class ActorState : public IMovementState {};

// Interface key initialized from "IMovementSetTweener".
extern "C" BSFixedString IMovementSetTweener_TypeString;

class Actor {
public:
    bool SetupTweenerForNextIdleTargetLocAndOrient(IdleResultMovementData*, const NiPoint3&, const NiPoint3&);

private:
    char beforeActorState[0x128];
    ActorState actorState;
    char beforeMovementController[0x318 - 0x130];
    BSTSmartPointer<MovementControllerNPC> movementController;
};

// src: PC_PDB_2019 0x140db8c40
bool Actor::SetupTweenerForNextIdleTargetLocAndOrient(IdleResultMovementData* apIdleData, const NiPoint3& arTargetLocation,
                                                    const NiPoint3& arTargetOrient)
{
    bool success = false;
    if (movementController.HasValue() && apIdleData) {
        IMovementInterface* movementInterface = movementController->GetInterface(IMovementSetTweener_TypeString);
        if (IMovementSetTweener* tweener = static_cast<IMovementSetTweener*>(movementInterface)) {
            NiMatrix3 currentCCOrient;
            actorState.GetCCRotation(currentCCOrient);
            const NiPoint3 idleEndVel = currentCCOrient.Rotate(apIdleData->translation);
            const NiPoint3 idleEndRotSpeed = apIdleData->rotation;
            MovementCorrection correction;
            correction.SetupCorrectionTargetPosVelAndIdle(*apIdleData, arTargetLocation, arTargetOrient, idleEndVel,
                                                         idleEndRotSpeed);
            success = tweener->SetTweenerData(correction);
        }
    }
    return success;
}
}   // namespace ns_Actor_SetupTweenerForNextIdleTargetLocAndOrient_IdleResultMovementData

// @f4 0x140db8ed0  game/ai/Actor.cpp:36907
namespace ns_Actor_UnequipArmorFromSlot {
enum BIPED_OBJECT : int32_t {};

class TESBoundObject {
public:
    virtual void V00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void V05(); virtual void V06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual bool IsBoundObject();  // 0x170
};

class TBO_InstanceData;
class BGSObjectInstance {
public:
    TESBoundObject* pObject;  // 00
    TBO_InstanceData* pInstanceData;      // 08
};

struct BIPOBJECT {
    BGSObjectInstance item;   // 00
    uint8_t pad10[0x48];      // 10..58
};

class BipedAnim {
public:
    ~BipedAnim();

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            this->~BipedAnim();
            MemoryManager::Instance().Deallocate(this, false);
        }
    }

    long uiRefCount;          // 00
    uint8_t pad04[0x0c];      // 04..10
    BIPOBJECT object[44];     // 10 (stride 0x58)
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(nullptr)
    {
        if (arOther.pObject) {
            pObject = arOther.pObject;
            pObject->IncRef();
        }
    }

    ~BSTSmartPointer()
    {
        if (pObject) {
            pObject->DecRef();
        }
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class BGSInventoryItem {
public:
    class StackDataCompareFunctor {
    public:
        virtual bool Compare() = 0;
    };

    class FindEquippedStackFunctor : public StackDataCompareFunctor {
    public:
        FindEquippedStackFunctor() {}
        virtual bool Compare();
    };

    class StackDataWriteFunctor {
    public:
        StackDataWriteFunctor() : bWriteOccurred(true), bUnk09(false) {}
        virtual void Write() = 0;

        bool bWriteOccurred;  // 08
        bool bUnk09;          // 09
    };

    class SetFlagFunctor : public StackDataWriteFunctor {
    public:
        SetFlagFunctor(uint32_t auiFlag, bool abSet) : uiFlag(auiFlag), bSet(abSet) {}
        virtual void Write();

        uint32_t uiFlag;      // 10
        bool bSet;            // 14
    };
};

class BGSInventoryList {
public:
    static bool StandardObjectCompareCallbackFn(TESBoundObject*, TESBoundObject*);
};

class BGSEquipSlot;
class Actor;

class ActorEquipManager {
public:
    bool UnequipObject(
        Actor* apActor,
        const BGSObjectInstance& arObject,
        unsigned int auiCount,
        const BGSEquipSlot* apSlot,
        unsigned int auiQueueEquip,
        bool abForceEquip,
        bool abPlaySounds,
        bool abApplyNow,
        bool abLocked,
        const BGSEquipSlot* apSlotToReplace);
};

extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

class TESObjectREFR {
public:
    virtual void V00();
    void FindAndWriteStackDataForInventoryItem(
        TESBoundObject* apObject,
        BGSInventoryItem::StackDataCompareFunctor& arCompare,
        BGSInventoryItem::StackDataWriteFunctor& arWrite,
        bool (*apCallback)(TESBoundObject*, TESBoundObject*),
        bool abUnk);
};

class Actor : public TESObjectREFR {
public:
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void V05(); virtual void V06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void V32(); virtual void V33(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy();
    virtual void PreModelLoaderQueueing(); virtual void V4C(); virtual void V4D(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight(); virtual void RemoveItem();
    virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void V70(); virtual void V71(); virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent(); virtual void V74(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster();
    virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D();
    virtual void Release3DRelatedData(); virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void V8B();
    virtual void V8C(); virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad(); virtual void GetTESModel();
    virtual void GetVisualsRace(); virtual void GetPhysicsTransform(); virtual void GetBoundMin(); virtual void GetBoundMax(); virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData(); virtual void OnHeadInitialized(); virtual void InitNonNPCAnimation(); virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData(); virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert(); virtual void UpdateAnimation();
    virtual void CollectPickNodes(); virtual void VA1();
    virtual const BSTSmartPointer<BipedAnim>& GetBiped();  // A2 (0x510)
    virtual void UnequipArmorFromSlot(BIPED_OBJECT aeSlot, bool abUnk);
};

void Actor::UnequipArmorFromSlot(BIPED_OBJECT aeBipedObject, bool aMarkAsReequippable)
{
    BSTSmartPointer<BipedAnim> spBiped = GetBiped();
    if (spBiped) {
        BIPOBJECT* pBipObj = &spBiped->object[aeBipedObject];
        if (pBipObj) {
            TESBoundObject* pObj = pBipObj->item.pObject;
            if (pObj) {
                if (aMarkAsReequippable) {
                    BGSInventoryItem::FindEquippedStackFunctor findEquippedStack;
                    BGSInventoryItem::SetFlagFunctor setShouldEquip(4, true);
                    if (pBipObj->item.pObject->IsBoundObject()) {
                        FindAndWriteStackDataForInventoryItem(
                            pObj,
                            findEquippedStack,
                            setShouldEquip,
                            BGSInventoryList::StandardObjectCompareCallbackFn,
                            false);
                    }
                }
                BSTSingletonSDMBase_pinstanceS_ActorEquipManager->UnequipObject(
                    this,
                    pBipObj->item,
                    0,
                    nullptr,
                    0xFFFFFFFFu,
                    false,
                    false,
                    true,
                    false,
                    nullptr);
            }
        }
    }
}
}   // namespace ns_Actor_UnequipArmorFromSlot

// @f4 0x140dca5c0  game/ai/Actor.cpp:22586
namespace ns_Actor_lambda_b643950f_operator_call {
// Per-object visitor used when a limb is dismembered: for each piece of geometry skinned to the limb,
// either hides it in place or clones it onto the dismembered skeleton.

// src: RTTI
class NiObject;
// src: RTTI
class NiObjectNET;
// src: RTTI
class NiAVObject;
// src: RTTI
class NiNode;
class NiCloningProcess;
// src: RTTI
class bhkWorld;

// Virtual function table of the scene-graph objects, as far as this visitor uses it.
struct SceneVtbl {
    void* slots00[2];
    // src: PC_PDB_2019 0x140398650
    const void* (*GetRTTI)(const NiObject* self);                        // slot 2
    void* slots03[42];
    // src: PC_PDB_2019 0x141ba3d30
    void (*SetAppCulled)(NiAVObject* self, bool culled);                 // slot 45
    void* slots2E[12];
    // src: PC_PDB_2019 0x141b98a10
    void (*AttachChild)(NiNode* self, NiAVObject* child, bool firstFree) throw(); // slot 58
};

// src: PC_PDB_2019 0x141b94be0
class NiObject {
public:
    SceneVtbl* vtbl;

    NiObject* Clone(NiCloningProcess& process) throw();  // src: PC_PDB_2019 0x141b94be0
};

class NiObjectNET : public NiObject {
};

// src: RTTI
class NiAVObject : public NiObjectNET {
};

// src: RTTI
class NiNode : public NiAVObject {
};

// src: PC_PDB_2019 0x141c0f840
class NiControllerManager {
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* object);  // src: PC_PDB_2019 0x141c0f840
};

// src: RTTI
class TESObjectCELL {
public:
    // src: symbol map 0x1403b49a0
    bhkWorld* GetHavokWorld() throw();
};

// src: PC_PDB_2019 0x140d9cc00
class Actor {
public:
    char pad00[0xb8];
    TESObjectCELL* parentCell;  // 0xb8

    bool IsSkinnedToLimb(NiAVObject* object, unsigned char partType);  // src: PC_PDB_2019 0x140d9cc00
};

// src: PC_PDB_2019 BGSBodyPart
class BGSBodyPart {
public:
    static void HideShowMeatcap(NiAVObject* object, unsigned int partType, unsigned int meatcapType, bool show, bool force) throw();  // src: PC_PDB_2019 0x14055d120
    static void ShowLimb(unsigned char partType, NiAVObject* object) throw();  // src: PC_PDB_2019 0x14055d0e0
};

// src: PC_PDB_2019 BipedAnim
class BipedAnim {
public:
    static void AddMissingBones(NiNode* skeleton, NiAVObject* object, NiNode* source) throw();  // src: PC_PDB_2019 0x1401c1d50
    static void AttachToSkeleton(NiNode* skeleton, NiAVObject* object, NiNode* root, bool flag) throw();  // src: PC_PDB_2019 0x1401c19e0
};

namespace BSClothUtils {
    // src: PC_PDB_2019 0x141daaf90
    bool RemoveClothFromWorld(NiAVObject& object) throw();
}

// src: symbol map
// src: symbol map
template <class K> struct BSTScatterTableDefaultHashPolicy;
// src: symbol map
// src: symbol map
// src: symbol map
template <class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits;

// src: symbol map
template <class Traits>
class BSTScatterTableBase {
public:
    explicit BSTScatterTableBase(void* eol) : capacity(0), free(0), good(0), sentinel(eol), entries(0) {}

protected:
    // src: PC_PDB_2019 0x140195230
    ~BSTScatterTableBase() throw();

public:
    uint32_t pad00;
    uint32_t capacity;  // 0x04
    uint32_t free;      // 0x08
    uint32_t good;      // 0x0c
    void* sentinel;     // 0x10
    uint64_t pad18;
    void* entries;      // 0x20
};

struct HashMapHead {
    uint64_t pad00;
};

template <class K, class V>
class HashMap
    : public HashMapHead,
      public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<K>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 256> > {
public:
    explicit HashMap(void* eol)
        : BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
              BSTScatterTableDefaultHashPolicy<K>,
              BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 256> >(eol) {}
};

extern uint32_t BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;   // end-of-list sentinel of the object map
extern uint32_t BSTScatterTableKernel_deadbeef_NiObject_bool_256;   // end-of-list sentinel of the processed set
extern uint32_t NiObjectNET_ms_eCopyType;   // default copy type
extern char NiObjectNET_ms_cAppendCharacter;       // default append character
extern char BSFlattenedBoneTree_ms_RTTI;       // RTTI of the objects this visitor skips

// The state of one clone operation.
// src: PC_PDB_2019 NiCloningProcess
class NiCloningProcess {
public:
    NiCloningProcess()
        : cloneMap(&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), processMap(&BSTScatterTableKernel_deadbeef_NiObject_bool_256), copyType(NiObjectNET_ms_eCopyType), appendChar(NiObjectNET_ms_cAppendCharacter)
    {
        scaleZ = 1.0f;
        scaleY = 1.0f;
        scaleX = 1.0f;
    }

    HashMap<NiObject*, NiObject*> cloneMap;  // 0x00
    HashMap<NiObject*, bool> processMap;     // 0x30
    uint32_t copyType;                                 // 0x60
    char appendChar;                                   // 0x64
    float scaleX;                                      // 0x68
    float scaleY;                                      // 0x6c
    float scaleZ;                                      // 0x70
};

// Captures of the visitor that moves each cloned piece into the havok world of the new skeleton.
struct GeometryVisitor {
    bhkWorld* world;
    NiNode* sourceRoot;
    NiNode* skeleton;
    NiCloningProcess* cloneProcess;
    void* extra;
};

void BSVisit_TraverseScenegraphGeometries_lambda_dd887424(NiAVObject* root, GeometryVisitor& visitor) throw();
void BGSBodyPart_HideLimb(unsigned char partType, NiAVObject* object) throw();

struct BodyPart {
    char pad00[0x120];
    unsigned char partType;  // 0x120
};

enum VisitControl {
    kVisitStop = 0,
    kVisitContinue = 1
};

// Captures of the dismemberment visitor.
struct Closure {
    NiAVObject** skipObject;      // 0x00
    Actor* actor;                 // 0x08
    BodyPart** part;    // 0x10
    bool* hideOnly;               // 0x18
    bool* cripple;                // 0x20
    int* meatcap;                 // 0x28
    NiNode** sourceRoot;          // 0x30
    NiNode** skeleton;            // 0x38
    void* extra;                  // 0x40
};

// src: PC_PDB_2019 0x140dca5c0
VisitControl Actor_lambda_b643950f_operator_call(Closure* self, NiAVObject* pobj)
{
    if (pobj == *self->skipObject) {
        return kVisitContinue;
    }
    if (pobj && pobj->vtbl->GetRTTI(pobj) == &BSFlattenedBoneTree_ms_RTTI) {
        return kVisitContinue;
    }
    if (!self->actor->IsSkinnedToLimb(pobj, (*self->part)->partType)) {
        return kVisitContinue;
    }

    NiControllerManager* manager = NiControllerManager::GetNiControllerManager(pobj);
    if (*self->hideOnly) {
        if (*self->cripple) {
            BGSBodyPart_HideLimb((*self->part)->partType, pobj);
            if (*self->meatcap != 0) {
                BGSBodyPart::HideShowMeatcap(pobj, (*self->part)->partType, 0x65, false, false);
            }
        }
        if (*self->meatcap == 0) {
            pobj->vtbl->SetAppCulled(pobj, true);
        }
    } else if (*self->cripple && !manager) {
        NiCloningProcess cloneProcess;
        NiAVObject* clone = (NiAVObject*)pobj->Clone(cloneProcess);
        BSClothUtils::RemoveClothFromWorld(*pobj);

        bhkWorld* world = 0;
        TESObjectCELL* cell = self->actor->parentCell;
        if (cell) {
            world = cell->GetHavokWorld();
        }
        GeometryVisitor visitor;
        visitor.world = world;
        visitor.sourceRoot = *self->sourceRoot;
        visitor.skeleton = *self->skeleton;
        visitor.cloneProcess = &cloneProcess;
        visitor.extra = self->extra;
        BSVisit_TraverseScenegraphGeometries_lambda_dd887424(clone, visitor);

        BGSBodyPart_HideLimb((*self->part)->partType, pobj);
        BGSBodyPart::ShowLimb((*self->part)->partType, clone);
        BipedAnim::AddMissingBones(*self->skeleton, clone, *self->sourceRoot);
        (*self->skeleton)->vtbl->AttachChild(*self->skeleton, clone, true);
        BipedAnim::AttachToSkeleton(*self->skeleton, clone, *self->skeleton, false);
        BGSBodyPart::HideShowMeatcap(clone, (*self->part)->partType, 0x64, false, false);
        BGSBodyPart::HideShowMeatcap(pobj, (*self->part)->partType, 0x65, false, false);
    }
    return kVisitContinue;
}
}   // namespace ns_Actor_lambda_b643950f_operator_call

// @f4 0x140dca9d0  game/ai/Actor.cpp:24509
namespace ns_CalcCameraShotDirection {
extern const NiPoint3 NiPoint3_ZERO;
extern const __m128 DirectX_g_XMIdentityR2, DirectX_g_XMNegateX;
extern void DirectX_XMScalarSinCos(float *, float *, float);
struct NiPoint3A {
  __m128 point;
  float NiPoint3_GetZAngleFromVector() const;
  void set(const NiPoint3 &p) {
    point.m128_f32[0] = p.x;
    point.m128_f32[1] = p.y;
    point.m128_f32[2] = p.z;
  }
  NiPoint3A operator-(const NiPoint3A &p) const {
    NiPoint3A v = {_mm_sub_ps(point, p.point)};
    return v;
  }
};
struct RotationMatrix {
  __m128 r[4];
  static RotationMatrix aroundZ(float angle) {
    RotationMatrix matrix;
    float sine, cosine;
    DirectX_XMScalarSinCos(&sine, &cosine, angle);
    __m128 vSin = _mm_set_ss(sine), vCos = _mm_set_ss(cosine);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    matrix.r[0] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, 0xe1);
    matrix.r[1] = _mm_mul_ps(vCos, DirectX_g_XMNegateX);
    matrix.r[2] = DirectX_g_XMIdentityR2;
    matrix.r[3] = _mm_set_ps(1, 0, 0, 0);
    return matrix;
  }
};
struct NiMatrix3 {
  __declspec(align(16)) float rows[3][4];
  void makeZRotation(float angle) {
    RotationMatrix m = RotationMatrix::aroundZ(angle);
    _mm_store_ps(rows[0], m.r[0]);
    _mm_store_ps(rows[1], m.r[1]);
    _mm_store_ps(rows[2], m.r[2]);
  }
};
struct BSHandleRefObject {
  virtual void destroy();
  virtual void deleteThis();
  volatile long count;
  void release() {
    long refs = _InterlockedDecrement(&count);
    if (!(refs & 0x3ff))
      deleteThis();
  }
};
struct Actor;
struct RefMethods {
  void *beforeHeading[199];
  float (*heading)(Actor *);
};
struct TESObjectREFR {
  RefMethods *methods;
  char formState[0x18];
  BSHandleRefObject ref;
  char objectState[0xa0];
  NiPoint3A position;
};
struct Actor : TESObjectREFR {};
struct RefPointer {
  TESObjectREFR *ptr;
  RefPointer() : ptr(0) {}
  ~RefPointer() {
    if (ptr)
      ptr->ref.release();
  }
  void set(TESObjectREFR *other) {
    if (ptr == other)
      return;
    TESObjectREFR *old = ptr;
    if (other)
      _InterlockedIncrement(&other->ref.count);
    ptr = other;
    if (old)
      old->ref.release();
  }
};
struct PlayerCamera {
  bool QCameraEquals(unsigned);
  void GetDialogueCameraPrimary(RefPointer &);
};
struct PlayerSingleton {
  char state[0x38];
  TESObjectREFR *player;
};
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern PlayerSingleton *pCameraPathManager;

// src: PC_PDB_2019 0x140dca9d0
void CalcCameraShotDirection(NiPoint3A &arDirection, Actor *apFrom,
                             TESObjectREFR *apTarget, float afModAngleRad) {
  if (apFrom) {
    NiMatrix3 rot;
    RefPointer spprimaryCameraRef;
    if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(12))
      BSTSingletonSDMBase_pinstanceS_PlayerCamera->GetDialogueCameraPrimary(spprimaryCameraRef);
    else
      spprimaryCameraRef.set(pCameraPathManager->player);
    if (spprimaryCameraRef.ptr == apFrom && apTarget && apFrom != apTarget) {
      NiPoint3A vecFromPrimary = apTarget->position - apFrom->position;
      rot.makeZRotation(-(vecFromPrimary.NiPoint3_GetZAngleFromVector() + afModAngleRad));
    } else if (apTarget && spprimaryCameraRef.ptr == apTarget &&
               apFrom != apTarget) {
      NiPoint3A vecToPrimary = apTarget->position - apFrom->position;
      rot.makeZRotation(-(vecToPrimary.NiPoint3_GetZAngleFromVector() - afModAngleRad));
    } else {
      rot.makeZRotation(-(apFrom->methods->heading(apFrom) + afModAngleRad));
    }
    arDirection.point = _mm_load_ps(rot.rows[1]);
  } else
    arDirection.set(NiPoint3_ZERO);
}
}   // namespace ns_CalcCameraShotDirection

// @f4 0x140de65a0  game/ai/Actor.cpp:23784
namespace ns_ProcessDamageImpactsVisitor_operator_call {
class Actor;
class HitData;
class TESObjectREFR;
class GrenadeProjectile;
class bhkNPCollisionObject;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = apObject;
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject; // 00
};

extern __m128 DirectX_g_XMInfinity;

class NiPoint3A
{
public:
    // Length of the vector, masked to zero where it compares equal to the
    // reference constant.
    float Length() const
    {
        __m128 v = _mm_load_ps(&x);
        __m128 sq = _mm_mul_ps(v, v);
        __m128 t = _mm_shuffle_ps(sq, sq, 0x66);
        sq = _mm_add_ss(sq, t);
        t = _mm_shuffle_ps(t, t, 0x55);
        sq = _mm_add_ss(sq, t);
        sq = _mm_shuffle_ps(sq, sq, 0);
        __m128 len = _mm_sqrt_ps(sq);
        return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(DirectX_g_XMInfinity, len), len));
    }

    float x;   // 00
    float y;   // 04
    float z;   // 08
    float pad; // 0C
};

class NiAVObject;

class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();

    uint32_t m_uiRefCount;    // 08
    NiAVObject* pSceneObject; // 10
};

class bhkPhysicsSystem;
class bhkNPCollisionObject : public NiCollisionObject
{
public:
    float GetMass() const;

    uint64_t unk18;               // 18 not identified yet
    bhkPhysicsSystem* spSystem;               // 20
    unsigned int uiSystemBodyIdx; // 28
};

struct DamageImpactData
{
    NiPoint3A kLocation;            // 00
    NiPoint3A kNormal;              // 10
    NiPoint3A kVelocity;            // 20
    bhkNPCollisionObject* spColObj; // 30
};

class TESForm
{
public:
    virtual void FormV00(); virtual void FormV01(); virtual void FormV02(); virtual void FormV03();
    virtual void FormV04(); virtual void FormV05(); virtual void FormV06(); virtual void FormV07();
    virtual void FormV08(); virtual void FormV09(); virtual void FormV0A(); virtual void FormV0B();
    virtual void FormV0C(); virtual void FormV0D(); virtual void FormV0E(); virtual void FormV0F();
    virtual void FormV10(); virtual void FormV11(); virtual void FormV12(); virtual void FormV13();
    virtual void FormV14(); virtual void FormV15(); virtual void FormV16(); virtual void FormV17();
    virtual void FormV18(); virtual void FormV19(); virtual void FormV1A(); virtual void FormV1B();
    virtual void FormV1C(); virtual void FormV1D(); virtual void FormV1E(); virtual void FormV1F();
    virtual void FormV20(); virtual void FormV21(); virtual void FormV22(); virtual void FormV23();
    virtual void FormV24(); virtual void FormV25(); virtual void FormV26(); virtual void FormV27();
    virtual void FormV28(); virtual void FormV29(); virtual void FormV2A(); virtual void FormV2B();
    virtual void FormV2C(); virtual void FormV2D(); virtual void FormV2E(); virtual void FormV2F();
    virtual void FormV30(); virtual void FormV31(); virtual void FormV32(); virtual void FormV33();
    virtual void FormV34(); virtual void FormV35(); virtual void FormV36(); virtual void FormV37();
    virtual void FormV38(); virtual void FormV39(); virtual void FormV3A(); virtual void FormV3B();
    virtual void FormV3C(); virtual void FormV3D(); virtual void FormV3E(); virtual void FormV3F();
    virtual void FormV40(); virtual void FormV41(); virtual void FormV42(); virtual void FormV43();
    virtual void FormV44(); virtual void FormV45(); virtual void FormV46(); virtual void FormV47();
    virtual void FormV48(); virtual void FormV49(); virtual void FormV4A(); virtual void FormV4B();
    virtual void FormV4C(); virtual void FormV4D(); virtual void FormV4E(); virtual void FormV4F();
    virtual void FormV50(); virtual void FormV51(); virtual void FormV52(); virtual void FormV53();
    virtual void FormV54(); virtual void FormV55(); virtual void FormV56(); virtual void FormV57();
    virtual void FormV58(); virtual void FormV59(); virtual void FormV5A(); virtual void FormV5B();
    virtual void FormV5C(); virtual void FormV5D(); virtual void FormV5E(); virtual void FormV5F();
    virtual void FormV60(); virtual void FormV61(); virtual void FormV62(); virtual void FormV63();
    virtual void FormV64(); virtual void FormV65(); virtual void FormV66(); virtual void FormV67();
    virtual void FormV68(); virtual void FormV69(); virtual void FormV6A(); virtual void FormV6B();
    virtual void FormV6C(); virtual void FormV6D(); virtual void FormV6E(); virtual void FormV6F();
    virtual void FormV70(); virtual void FormV71(); virtual void FormV72(); virtual void FormV73();
    virtual void FormV74(); virtual void FormV75(); virtual void FormV76(); virtual void FormV77();
    virtual void FormV78(); virtual void FormV79(); virtual void FormV7A(); virtual void FormV7B();
    virtual void FormV7C(); virtual void FormV7D(); virtual void FormV7E(); virtual void FormV7F();
    virtual void FormV80(); virtual void FormV81(); virtual void FormV82(); virtual void FormV83();
    virtual void FormV84(); virtual void FormV85(); virtual void FormV86(); virtual void FormV87();
    virtual void FormV88(); virtual void FormV89(); virtual void FormV8A(); virtual void FormV8B();
    virtual void FormV8C(); virtual void FormV8D(); virtual void FormV8E(); virtual void FormV8F();
    virtual void FormV90(); virtual void FormV91(); virtual void FormV92(); virtual void FormV93();
    virtual void FormV94(); virtual void FormV95(); virtual void FormV96(); virtual void FormV97();
    virtual void FormV98(); virtual void FormV99(); virtual void FormV9A(); virtual void FormV9B();
    virtual void FormV9C(); virtual void FormV9D(); virtual void FormV9E(); virtual void FormV9F();
    virtual void FormVA0(); virtual void FormVA1(); virtual void FormVA2(); virtual void FormVA3();
    virtual void FormVA4(); virtual void FormVA5(); virtual void FormVA6(); virtual void FormVA7();
    virtual void FormVA8(); virtual void FormVA9(); virtual void FormVAA(); virtual void FormVAB();
    virtual void FormVAC(); virtual void FormVAD(); virtual void FormVAE(); virtual void FormVAF();
    virtual void FormVB0(); virtual void FormVB1(); virtual void FormVB2(); virtual void FormVB3();
    virtual void FormVB4(); virtual void FormVB5();

    uint64_t unk08[3]; // 08 not identified yet
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount; // 08
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual GrenadeProjectile* AsGrenadeProjectile(); // B6

    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);
};

class GrenadeProjectile : public TESObjectREFR
{
public:
    virtual void RefrVB7(); virtual void RefrVB8(); virtual void RefrVB9(); virtual void RefrVBA();
    virtual void RefrVBB(); virtual void RefrVBC(); virtual void RefrVBD(); virtual void RefrVBE();
    virtual void RefrVBF(); virtual void RefrVC0(); virtual void RefrVC1(); virtual void RefrVC2();
    virtual void RefrVC3(); virtual void RefrVC4(); virtual void RefrVC5(); virtual void RefrVC6();
    virtual bool CanReportCollision(); // C7

    void ReportCollision(Actor* apActor, const NiPoint3A& arLocation, const NiPoint3A& arNormal);
};

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle; // 00
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Fills the smart pointer from the handle and does not keep its address;
    // the game's code relies on that (callers keep the result in a register).
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& arSmartPointerOut);
};

class HitData
{
public:
    HitData();
    ~HitData();

    void InitializeImpactData(TESObjectREFR* apSource, Actor* apTarget, float afDamage,
                              DamageImpactData* apData);

    uint64_t unk00[18]; // 00 not identified yet
    float fTotalDamage; // 90
    uint32_t unk94[19]; // 94 not identified yet
};

class Actor
{
public:
    void HitMe(const HitData& arHitData);
};

class PlayerCharacter
{
public:
    ObjectRefHandle QGrabbedRef() const { return hGrabbedRef; }

    uint8_t unk000[0xB5C];       // 000 not identified yet
    ObjectRefHandle hGrabbedRef; // B5C
};

namespace TESHavokUtilities
{
float GetDamageForImpact(float afMass, float afSpeed);
const bool IsTelekinesisObject(bhkNPCollisionObject* apColObj);
bool IsPlayerGrabThrownObject(bhkNPCollisionObject* apColObj);
}

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

extern PlayerCharacter* pPlayer_2;
extern Actor* TESObjectREFR_pPlayerRefr;

namespace
{
class ProcessDamageImpactsVisitor
{
public:
    BSContainer::ForEachResult operator()(bhkNPCollisionObject*, DamageImpactData* apData);

    Actor* pActor; // 00
};

// Handles one queued physics impact against the visitor's actor: a grenade
// that hit the actor is told about the collision, and any other object that
// is not held or thrown by the player deals impact damage based on its mass
// and speed.
// src: PC_PDB_2019 0x140de65a0
BSContainer::ForEachResult ProcessDamageImpactsVisitor::operator()(bhkNPCollisionObject*,
                                                                   DamageImpactData* apData)
{
    if (apData)
    {
        NiAVObject* pObject = apData->spColObj ? apData->spColObj->pSceneObject : 0;
        NiPointer<TESObjectREFR> spRef;
        NiPointer<TESObjectREFR> spgrab;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
            pPlayer_2->QGrabbedRef(), spgrab);
        if (pObject)
        {
            spRef = TESObjectREFR::FindReferenceFor3D(pObject);
            if (spRef && spRef != spgrab)
            {
                GrenadeProjectile* pGrenade = spRef->AsGrenadeProjectile();
                if (pGrenade)
                {
                    if (pGrenade->CanReportCollision())
                        pGrenade->ReportCollision(pActor, apData->kLocation, apData->kNormal);
                }
                else if (!TESHavokUtilities::IsPlayerGrabThrownObject(apData->spColObj) &&
                         (pActor != TESObjectREFR_pPlayerRefr ||
                          !TESHavokUtilities::IsTelekinesisObject(apData->spColObj)))
                {
                    float fDamage = TESHavokUtilities::GetDamageForImpact(
                        apData->spColObj->GetMass(), apData->kVelocity.Length());
                    HitData hitData;
                    hitData.InitializeImpactData(spRef, pActor, fDamage, apData);
                    if (hitData.fTotalDamage > 0.0f)
                        pActor->HitMe(hitData);
                }
            }
        }
    }
    return BSContainer::kContinue;
}
}
}   // namespace ns_ProcessDamageImpactsVisitor_operator_call
