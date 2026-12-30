// Functions of game/ai/camera/PlayerCamera in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <float.h>
#include <new>
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "havok_base.h"
#include "Actor.h"
#include "shared/TESCameraState.h"
#include "BSTSingletonSDM.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"
#include "shared/HandleManager.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "hknpCollisionTypes.h"
#include "types/HUDModeType.h"
#include "types/NiNode.h"
#include "types/TESObjectCELL.h"
#include "types/ControlMap.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpBodyQualityIdBaseDiscriminant.h"
#include "types/hknpMaterialIdBaseDiscriminant.h"
#include "types/hknpMotionPropertiesIdBaseDiscriminant.h"
#include "types/hkLocalFrame.h"
#include "enums/CameraStates.h"
#include "types/hknpActivationMode.h"

// @f4 0x141248a50  game/ai/camera/PlayerCamera.cpp:206
namespace ns_PlayerCamera_ctor {
class TESObjectREFR;
class TESCameraState;
struct IdleInputEvent;
class UserEventEnabledEvent;
class OtherEventEnabledEvent;
class BSIdleInputWatcher;
class PlayerCamera;

// The value every handle starts from: the invalid handle.
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iHandle(BSUntypedPointerHandle_21_5_hNull) {}
    explicit BSUntypedPointerHandle(uint32_t handle) : iHandle(handle) {}
    // Handles are copied through their value so the copy stays in memory, as in the engine.
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iHandle(other.iHandle) {}

    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    explicit BSPointerHandle(uint32_t handle) : Handle(handle) {}
};

struct hknpBodyId {
    hkUint32 m_serialAndIndex;
};

class hknpShape : public hkReferencedObject {};
class hknpBSWorld : public hkReferencedObject {};

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}

    T* pObject;
};

// The heap block of a BSTSmallArray, with room for SIZE bytes in place. The top bit of the capacity marks the
// in-place buffer.
template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator {
public:
    BSTSmallArrayHeapAllocator() : capacityAndLocal(0x80000000) {}

    uint32_t capacityAndLocal;
    union {
        void* heap;
        char local[SIZE];
    } data;
};

// BSTArrayBase::BSTArrayBase
void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    BSTSmallArray() { BSTArrayBase_ctor(this); }
};

class TESCamera {
public:
    TESCamera();
    virtual ~TESCamera();

    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t spCameraRoot_m_pObject;
    uint64_t spCurrentState_pPtr;
    uint64_t unk30;
};

class BSInputEventReceiver {
public:
    BSInputEventReceiver() : uiCurrInputTimeCount(0xffffffff) {}
    virtual ~BSInputEventReceiver();

    uint32_t uiCurrInputTimeCount;
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

template <class T> struct BSTSDMTraits {};
template <class Traits> struct BSTSingletonSDMBase : public Traits {};

// The single instance is registered by the base constructor.
template <class T, template <class> class Buffer>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T> >, public Buffer<BSTSDMTraits<T> > {
public:
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_PlayerCamera = static_cast<T*>(this); }
};

enum BSEventNotifyControl { BSEventNotifyControl_Continue, BSEventNotifyControl_Stop };

template <class Event> class BSTEventSource;


template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
};

class BSIdleInputWatcher {
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    BSTEventSource<IdleInputEvent> idleInputSource;
};

class BSInputEnableManager {
public:
    void RegisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent>* sink);
    void RegisterForOtherEventEnabled(BSTEventSink<OtherEventEnabledEvent>* sink);
};

extern BSIdleInputWatcher* BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

extern SettingT<INISettingCollection> BSSceneGraph_fDefaultWorldFOV;   // BSSceneGraph::fDefaultWorldFOV
extern SettingT<INISettingCollection> BSSceneGraph_fDefault1stPersonFOV;   // BSSceneGraph::fDefault1stPersonFOV
extern SettingT<INISettingCollection> bDisableAutoVanityMode_G;

void InitCameraShake();

class PlayerCamera : public TESCamera,
                     public BSInputEventReceiver,
                     public BSTSingletonSDM<PlayerCamera, BSTSingletonSDMOpStaticBuffer>,
                     public BSTEventSink<IdleInputEvent>,
                     public BSTEventSink<UserEventEnabledEvent>,
                     public BSTEventSink<OtherEventEnabledEvent> {
public:
    PlayerCamera();
    virtual ~PlayerCamera();
    virtual BSEventNotifyControl ProcessEvent(const IdleInputEvent& event, BSTEventSource<IdleInputEvent>* source);
    virtual BSEventNotifyControl ProcessEvent(const UserEventEnabledEvent& event, BSTEventSource<UserEventEnabledEvent>* source);
    virtual BSEventNotifyControl ProcessEvent(const OtherEventEnabledEvent& event, BSTEventSource<OtherEventEnabledEvent>* source);

    BSPointerHandle<Actor> hCameraTarget;                                       // +0x64
    BSTSmallArray<BSTSmartPointer<TESCameraState>, 13> TempReturnStatesA;       // +0x68
    BSTSmartPointer<TESCameraState> CameraStatesA[13];                          // +0xe0
    hknpBodyId CameraBodyId;                                                    // +0x148
    hkRefPtr<hknpShape> spCameraShape;                                          // +0x150
    hkRefPtr<hknpBSWorld> spPhysicsWorld;                                       // +0x158
    BSPointerHandle<Actor> hSavedCollidedActor;                                 // +0x160
    BSPointerHandle<TESObjectREFR> hCollisionIgnoredReference;                  // +0x164
    float fWorldFOV;                // +0x168
    float f1stPersonFOV;            // +0x16c
    float fFOVAdjustCurrent;        // +0x170
    float fFOVAdjustTarget;         // +0x174
    float fFOVAdjustPerSec;         // +0x178
    float fFOVAnimatorAdjust;       // +0x17c
    float fCollisionDistPercent;    // +0x180
    float fCurPlayerVisible;        // +0x184
    NiPoint3 bufferedCameraPos;     // +0x188
    float fHeading;                 // +0x194
    float fTimeInPitchZero;         // +0x198
    float fOriginalPitchToZero;     // +0x19c
    uint32_t uiFurnitureCollisionGroup;   // +0x1a0
    bool bAllowAutoVanityMode;      // +0x1a4
    bool bBowZoomedIn;              // +0x1a5
    bool bFreeRotationReady;        // +0x1a6
    bool bCameraPosBuffered;        // +0x1a7
    bool bZeroOutPitch;             // +0x1a8
    bool bAdjustFOV;                // +0x1a9
    bool bTrailerCameraMode;        // +0x1aa
    bool bPipboyMode;               // +0x1ab
    bool bSavedFadeOutCloseActors;  // +0x1ac
};

// src: PC_PDB_2019 0x141248a50
PlayerCamera::PlayerCamera()
    : hSavedCollidedActor(0),
      fWorldFOV(BSSceneGraph_fDefaultWorldFOV.uValue.f),
      f1stPersonFOV(BSSceneGraph_fDefault1stPersonFOV.uValue.f),
      fFOVAdjustCurrent(0.0f),
      fFOVAdjustTarget(0.0f),
      fFOVAdjustPerSec(0.0f),
      fFOVAnimatorAdjust(0.0f),
      fCollisionDistPercent(1.0f),
      fCurPlayerVisible(1.0f),
      fHeading(0.0f),
      fTimeInPitchZero(0.0f),
      fOriginalPitchToZero(0.0f),
      uiFurnitureCollisionGroup(0xffffffff),
      bAllowAutoVanityMode(!bDisableAutoVanityMode_G.uValue.b),
      bBowZoomedIn(false),
      bFreeRotationReady(true),
      bCameraPosBuffered(false),
      bZeroOutPitch(false),
      bAdjustFOV(true),
      bTrailerCameraMode(false),
      bPipboyMode(false),
      bSavedFadeOutCloseActors(true)
{
    InitCameraShake();
    BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher->idleInputSource.RegisterSink(this);
    BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->RegisterForUserEventEnabled(this);
    BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->RegisterForOtherEventEnabled(this);
}
}   // namespace ns_PlayerCamera_ctor

// @f4 0x141248c10  game/ai/camera/PlayerCamera.cpp:215
namespace ns_PlayerCamera_dtor {
struct TESCameraState{virtual void Delete(unsigned);virtual void ShouldHandleEvent();virtual void slot2();virtual void slot3();virtual void slot4();virtual void slot5();virtual void slot6();virtual void slot7();virtual void slot8();virtual void Begin();virtual void Stop();unsigned long long unk08;long refs;void Drop(){if(!_InterlockedDecrement(&refs))Delete(1);}};
struct Smart{TESCameraState* ptr;void reset(){TESCameraState* old=ptr;if(old){ptr=0;old->Drop();}}};
struct hkReferencedObject{virtual void Delete(unsigned);virtual void slot1();virtual void getClassType();virtual void Release();union{long refs;struct{unsigned short count,flags;};};void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}};
void Reset(hkReferencedObject*& p){if(p)p->Drop();p=0;}
struct SmallStorage{unsigned capacity;union{Smart* heap;Smart local[13];};void BSTSmallArrayHeapAllocatorCore_Deallocate();Smart* data(){return capacity>>31?local:heap;}};
struct SmallArray:SmallStorage,BSTArrayBase{void BSTArray_dtor_TESCameraState();void clear(){if(data()){unsigned count=size;Smart* p=data();if(count)for(size_t n=count;n;--n,++p)if(p->ptr)p->ptr->Drop();BSTSmallArrayHeapAllocatorCore_Deallocate();size=0;}}};
extern void* PlayerCamera_vftable_TESCamera[];extern void* PlayerCamera_vftable_BSInputEventReceiver[];extern void* PlayerCamera_vftable_IdleInputEvent[];extern void* PlayerCamera_vftable_UserEventEnabledEvent[];extern void* PlayerCamera_vftable_OtherEventEnabledEvent[];extern void* BSTEventSink_OtherEventEnabledEvent_vftable[];extern void* BSTEventSink_UserEventEnabledEvent_vftable[];extern void* BSTEventSink_IdleInputEvent_vftable[];
struct TLS{unsigned unk00;};extern unsigned tls_index;extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext{unsigned previous;MemoryContext(unsigned value):previous(etMemContextS){etMemContextS=value;}~MemoryContext(){etMemContextS=previous;}};
struct EventSource{void BSTEventSource_IdleInputEvent_UnregisterSink(void*);};struct Events{unsigned long long unk00,unk08,unk10,unk18;EventSource source;};extern Events* BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;
struct EnableManager{void BSInputEnableManager_UnregisterForUserEventEnabled(void*);void BSInputEnableManager_UnregisterForOtherEventEnabled(void*);};extern EnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
void FreeCameraShake();extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
// src: PC_PDB_2019 0x141248c10
struct PlayerCamera{void** vtable;unsigned long long unk08,unk10,unk18,unk20;TESCameraState* current;unsigned long long unk30;void** receiver;unsigned long long unk40;void** idleSink;void** userSink;void** otherSink;unsigned singleton,target;SmallArray temp;Smart states[13];unsigned bodyId,unk14c;hkReferencedObject* shape;hkReferencedObject* world;void TESCamera_dtor();void PlayerCamera_dtor();};
void PlayerCamera::PlayerCamera_dtor(){
 vtable=PlayerCamera_vftable_TESCamera;receiver=PlayerCamera_vftable_BSInputEventReceiver;idleSink=PlayerCamera_vftable_IdleInputEvent;userSink=PlayerCamera_vftable_UserEventEnabledEvent;otherSink=PlayerCamera_vftable_OtherEventEnabledEvent;
 if(current)current->Stop();for(unsigned i=0;i<13;++i)states[i].reset();
 {MemoryContext memoryContext(0x36);Reset(shape);}
 temp.clear();if(BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher)BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher->source.BSTEventSource_IdleInputEvent_UnregisterSink(&idleSink);if(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager){BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->BSInputEnableManager_UnregisterForUserEventEnabled(&userSink);BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->BSInputEnableManager_UnregisterForOtherEventEnabled(&otherSink);}FreeCameraShake();
 Reset(world);Reset(shape);Smart* last=states+13;for(int i=12;i>=0;--i){--last;if(last->ptr)last->ptr->Drop();}temp.BSTArray_dtor_TESCameraState();otherSink=BSTEventSink_OtherEventEnabledEvent_vftable;userSink=BSTEventSink_UserEventEnabledEvent_vftable;idleSink=BSTEventSink_IdleInputEvent_vftable;BSTSingletonSDMBase_pinstanceS_PlayerCamera=0;TESCamera_dtor();
}
}   // namespace ns_PlayerCamera_dtor

// @f4 0x141248ee0  game/ai/camera/PlayerCamera.cpp:248
namespace ns_PlayerCamera_SetCameraRoot {
class TESCamera;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  ~MemoryContext() { etMemContextS = previous; }
};

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long refCount;
};

class NiNode : public NiRefObject {};

struct NiNodePtr {
  NiNode *ptr;
  NiNodePtr &operator=(NiNode *rhs) {
    NiNode *old = ptr;
    if (old != rhs) {
      if (rhs)
        _InterlockedIncrement(&rhs->refCount);
      ptr = rhs;
      if (old) {
        unsigned newRefCount = _InterlockedDecrement(&old->refCount);
        if (newRefCount == 0)
          old->DeleteThis();
      }
    }
    return *this;
  }
};

class BSInputEventUser {
public:
  virtual ~BSInputEventUser();
  bool inputEventHandlingEnabled;
  BSInputEventUser() : inputEventHandlingEnabled(true) {}
};

struct BSIntrusiveRefCounted {
  long refCount;
  BSIntrusiveRefCounted() : refCount(0) {}
};

class TESCameraState : public BSIntrusiveRefCounted, public BSInputEventUser {
public:
  TESCamera *camera;
  unsigned id;
  TESCameraState(TESCamera *owner, unsigned state) : camera(owner), id(state) {}
  static void *operator new(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
  }
  static void operator delete(void *);
};

struct CameraStatePtr {
  TESCameraState *ptr;
  CameraStatePtr &operator=(TESCameraState *rhs) {
    TESCameraState *old = ptr;
    if (rhs != old) {
      if (rhs)
        _InterlockedIncrement(&rhs->refCount);
      ptr = rhs;
      if (old) {
        unsigned newRefCount = _InterlockedDecrement(&old->refCount);
        if (newRefCount == 0)
          delete old;
      }
    }
    return *this;
  }
};

struct NiPoint3 {
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
};

class FirstPersonState : public TESCameraState {
public:
  virtual ~FirstPersonState();
  FirstPersonState(TESCamera *owner, unsigned state)
      : TESCameraState(owner, state), startPos(FLT_MAX, FLT_MAX, FLT_MAX), startW(0), sittingNode(0), cameraNode(0),
        headNode(0), neckNode(0), zoomA(1.0f), zoomB(1.0f), zoomC(0),
        offsetX(0), offsetY(0), fov(1.0f), flagA(false), flagB(false),
        flagC(true), flagD(false), flagE(false) {}
  NiPoint3 startPos;
  float startW;
  void *sittingNode;
  float quatW, quatX, quatY, quatZ;
  void *cameraNode, *headNode, *neckNode;
  float zoomA, zoomB, zoomC, offsetX, offsetY, fov;
  bool flagA, flagB, flagC, flagD, flagE;
};

class AutoVanityState : public TESCameraState {
public:
  virtual ~AutoVanityState();
  AutoVanityState(TESCamera *owner, unsigned state)
      : TESCameraState(owner, state), timer(0) {}
  unsigned timer;
};

class IronSightsState : public TESCameraState {
public:
  virtual ~IronSightsState();
  IronSightsState(TESCamera *owner, unsigned state)
      : TESCameraState(owner, state), weapon(0) {}
  NiAVObject* weapon;
};

struct StatePtr {
  void *ptr;
  StatePtr() : ptr(0) {}
};

class PlayerCameraTransitionState : public TESCameraState {
public:
  virtual ~PlayerCameraTransitionState();
  PlayerCameraTransitionState(TESCamera *owner, unsigned state)
      : TESCameraState(owner, state), fromState(0), time(0), toState(),
        target(), eInterpolation(0), flagA(false), flagB(false) {}
  void *fromState;
  unsigned time;
  StatePtr toState;
  StatePtr target;
  unsigned eInterpolation;
  bool flagA, flagB;
};

class ThirdPersonState : public TESCameraState {
public:
  virtual ~ThirdPersonState();
  char body[0x105];
  bool cleared;
  char tail[10];
};

extern TESCameraState *VATSCameraState_ctor(void *, TESCamera *, unsigned);
extern TESCameraState *FreeCameraState_ctor(void *, TESCamera *, unsigned);
extern TESCameraState *FurnitureCameraState_ctor(void *, TESCamera *, unsigned);
extern TESCameraState *TweenMenuCameraState_ctor(void *, TESCamera *, unsigned);
extern TESCameraState *ThirdPersonState_ctor(void *, TESCamera *, unsigned);
extern TESCameraState *HorseCameraState_ctor(void *, TESCamera *, unsigned);
extern TESCameraState *BleedoutCameraState_ctor(void *, TESCamera *, unsigned);
extern TESCameraState *DialogueCameraState_ctor(void *, TESCamera *, unsigned);

class TESCamera {
public:
  virtual ~TESCamera();
  virtual void SetCameraRoot(NiNode *apCameraRoot);
  void SetCameraState(TESCameraState *apNewState);
  char header[0x18];
  NiNodePtr spCameraRoot;
};

class PlayerCamera : public TESCamera {
public:
  virtual void SetCameraRoot(NiNode *apCameraRoot);
  char pad[0xb8];
  CameraStatePtr CameraStatesA[13];
};

// src: PC_PDB_2019 0x141248ee0
void PlayerCamera::SetCameraRoot(NiNode *apCameraRoot) {
  MemoryContext context(0x56);
  spCameraRoot = apCameraRoot;
  CameraStatesA[0] = new FirstPersonState(this, 0);
  CameraStatesA[1] = new AutoVanityState(this, 1);
  void *mem = TESCameraState::operator new(0x60);
  CameraStatesA[2] = mem ? VATSCameraState_ctor(mem, this, 2) : 0;
  mem = TESCameraState::operator new(0x58);
  CameraStatesA[3] = mem ? FreeCameraState_ctor(mem, this, 3) : 0;
  CameraStatesA[4] = new IronSightsState(this, 4);
  mem = TESCameraState::operator new(0x158);
  CameraStatesA[9] = mem ? FurnitureCameraState_ctor(mem, this, 9) : 0;
  CameraStatesA[5] = new PlayerCameraTransitionState(this, 5);
  mem = TESCameraState::operator new(0x58);
  CameraStatesA[6] = mem ? TweenMenuCameraState_ctor(mem, this, 6) : 0;
  mem = TESCameraState::operator new(0x138);
  CameraStatesA[7] = mem ? ThirdPersonState_ctor(mem, this, 7) : 0;
  static_cast<ThirdPersonState *>(CameraStatesA[7].ptr)->cleared = false;
  mem = TESCameraState::operator new(0x138);
  CameraStatesA[8] = mem ? ThirdPersonState_ctor(mem, this, 8) : 0;
  mem = TESCameraState::operator new(0x148);
  CameraStatesA[10] = mem ? HorseCameraState_ctor(mem, this, 10) : 0;
  mem = TESCameraState::operator new(0x1a0);
  CameraStatesA[11] = mem ? BleedoutCameraState_ctor(mem, this, 11) : 0;
  mem = TESCameraState::operator new(0x220);
  CameraStatesA[12] = mem ? DialogueCameraState_ctor(mem, this, 12) : 0;
  SetCameraState(CameraStatesA[0].ptr);
}
}   // namespace ns_PlayerCamera_SetCameraRoot

// @f4 0x141249d70  game/ai/camera/PlayerCamera.cpp:1220
namespace ns_PlayerCamera_GetCameraPosition {
// src: PC_PDB_2019 0x141249d70 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, virtual slots)


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (members, constructors, the copy constructor and assignment it declares, operator+=, operator*)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& pt)
    {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }

    NiPoint3 operator*(float fScalar) const { return NiPoint3(x * fScalar, y * fScalar, z * fScalar); }

    float x;
    float y;
    float z;
};

// NiPoint3::UNIT_Z (src: PDB 1.10.155), a static member the shared map does not name
extern NiPoint3 NiPoint3_UNIT_Z;

// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator+); a point held in one SSE register,
// 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(*this, pt)); }
};


// src: PDB 1.10.155 (members)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;    // 00
    NiPoint3 m_Translate;  // 30
    float m_fScale;        // 3C
};

// src: PDB 1.10.155 (member, GetWorldTranslate)
class NiAVObject : public NiRefObject
{
public:
    const NiPoint3& GetWorldTranslate() const { return m_kWorld.m_Translate; }

    uint8_t DoGetPathingLocation[0x60];
    NiTransform m_kWorld;  // 70
};

// src: PDB 1.10.155 (base)
class NiNode : public NiAVObject
{
};

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator=, Acquire, Release and their parameter, the
// conversion, operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* previous = m_pObject;
            m_pObject = Acquire(apObject);
            Release(previous);
        }
        return *this;
    }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, GetPtr, operator== with a pointer)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }

    bool operator==(const T* apPtr) const { return pPtr == apPtr; }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (base)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (GetSmartPointer and its parameters); a header template member the game keeps out of line
// (its copy for actors is 0x140023870, where this body is exact)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted, or none when its entry is free, of another age or of another object
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t DoGetNumericID[0x18];
};

// src: PDB 1.10.155 (members)
struct OBJ_REFR
{
    NiPoint3A Angle;     // 00
    NiPoint3A Location;  // 10
    uint8_t DoGetEulerAngles[0x10];
};

// src: PDB 1.10.155 (bases, member; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t DoGetAnimationSpeed[0x90];
    OBJ_REFR data;  // C0
    uint8_t DoGetLookingLocation[0x20];
};

// TESObjectREFR::pPlayerRefr (src: PDB 1.10.155), a static member the shared map does not name
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;


// src: PDB 1.10.155 (enumerator)
enum SIT_SLEEP_STATE
{
    SIT_SLEEP_NORMAL = 0
};

// src: PDB 1.10.155 (the destructor in slot 0, DoGetSitSleepState in slot 36, GetSitSleepState); the other slots by
// their offset
class ActorState
{
public:
    virtual ~ActorState();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation();
    virtual void DoGetSprinting();
    virtual void DoIsHovering();
    virtual void SetWeaponMagicDrawn();
    virtual void SetWeaponState();
    virtual void DoSetSitSleepState();
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const = 0;

    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }
};

// src: PDB 1.10.155 (bases, GetEyeLevel)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    float GetEyeLevel() const;
};

// src: PDB 1.10.155 (base)
class PlayerCharacter : public Actor
{
};

// pPlayer (src: PDB 1.10.155), the player character, a global the shared map does not name
extern NiPointer<PlayerCharacter> pPlayer_2;

class TESCameraState;

// src: PDB 1.10.155 (members; the size, 0x38)
class TESCamera
{
public:
    virtual ~TESCamera();

    uint8_t DoGetNumericID[0x18];
    NiPointer<NiNode> spCameraRoot;                                                  // 20
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> spCurrentState;  // 28
    uint8_t DoGetAnimationSpeed[0x8];
};

// src: PDB 1.10.155 (base, members, GetCameraPosition, Get1stPersonCameraPosition, QIsIn1stPerson, QCameraEquals)
class PlayerCamera : public TESCamera
{
public:
    bool GetCameraPosition(NiPoint3& arPosition, bool abAddPlayerPos);
    void Get1stPersonCameraPosition(NiPoint3& arPosition);

    bool QIsIn1stPerson() const { return QCameraEquals(0); }

    uint8_t DoGetCurrentSpeed[0x2C];
    BSPointerHandle<Actor> hCameraTarget;  // 64
    uint8_t DoGetMovementLength[0x78];
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> CameraStatesA[13];  // E0
    uint8_t unknown148[0x40];
    NiPoint3 bufferedCameraPos;  // 188
    uint8_t unknown194[0x13];
    bool bCameraPosBuffered;  // 1A7

private:
    bool QCameraEquals(unsigned int auiState) const;
};

// The player camera's instance: the pinstanceS of BSTSingletonSDMBase<BSTSDMTraits<PlayerCamera,
// BSTSingletonSDMOpStaticBuffer<PlayerCamera> > >::QInstancePtr (src: PDB 1.10.155), not named in the shared map
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

// src: PC_PDB_2019 0x14124e7f0 (function name, parameter name)
// Whether the camera is in the given state. A function of this unit (its own copy is at 0x14124e7f0, where this text
// is exact), defined here, written inline only so the checker accepts a second definition: the original unit defined
// it beside this function, and the compiler inlines it here, as in the game.
inline bool PlayerCamera::QCameraEquals(unsigned int auiState) const
{
    return spCurrentState.GetPtr() && spCurrentState == CameraStatesA[auiState].GetPtr();
}

// The camera's position, worked out once and kept until the buffer is cleared: for the player in first person (not
// sitting or sleeping), the first-person camera position (moved by the player's position when asked); else the camera
// root's world position; else the target's eye level above its position. Only the first two count as found.
bool PlayerCamera::GetCameraPosition(NiPoint3& arPosition, bool abAddPlayerPos)
{
    bool bfound = false;
    NiPointer<Actor> sptarget;
    if (bCameraPosBuffered)
    {
        arPosition = bufferedCameraPos;
        return true;
    }

    if (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCameraTarget, sptarget))
    {
        if (sptarget == TESObjectREFR_pPlayerRefr && BSTSingletonSDMBase_pinstanceS_PlayerCamera->QIsIn1stPerson() &&
            sptarget->GetSitSleepState() == SIT_SLEEP_NORMAL)
        {
            Get1stPersonCameraPosition(arPosition);
            if (abAddPlayerPos)
                arPosition += pPlayer_2->data.Location;
            bfound = true;
        }
        else if (spCameraRoot)
        {
            arPosition = spCameraRoot->GetWorldTranslate();
            bfound = true;
        }
        else
        {
            arPosition = sptarget->data.Location + NiPoint3_UNIT_Z * sptarget->GetEyeLevel();
        }
        bCameraPosBuffered = true;
        bufferedCameraPos = arPosition;
    }
    return bfound;
}
}   // namespace ns_PlayerCamera_GetCameraPosition

// @f4 0x14124a090  game/ai/camera/PlayerCamera.cpp:1326
namespace ns_PlayerCamera_UpdateCameraHeading {

// vtable stand-ins: only the slots this function calls are named
class TESForm {
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();
    virtual void Unk198();
    virtual float GetHeading() const;   // slot 199 (+0x638)
};

class Actor : public TESObjectREFR {
public:
    virtual void Unk200();
    virtual void Unk201();
    virtual void Unk202();
    virtual void Unk203();
    virtual void Unk204();
    virtual void Unk205();
    virtual void Unk206();
    virtual void Unk207();
    virtual void Unk208();
    virtual void Unk209();
    virtual void Unk210();
    virtual void Unk211();
    virtual void Unk212();
    virtual void Unk213();
    virtual void Unk214();
    virtual void Unk215();
    virtual void Unk216();
    virtual void Unk217();
    virtual void Unk218();
    virtual void Unk219();
    virtual void Unk220();
    virtual void Unk221();
    virtual void Unk222();
    virtual void Unk223();
    virtual void Unk224();
    virtual void Unk225();
    virtual void Unk226();
    virtual void Unk227();
    virtual void Unk228();
    virtual void Unk229();
    virtual void Unk230();
    virtual void Unk231();
    virtual void Unk232();
    virtual void Unk233();
    virtual void Unk234();
    virtual void Unk235();
    virtual void Unk236();
    virtual void Unk237();
    virtual void Unk238();
    virtual void Unk239();
    virtual void Unk240();
    virtual void Unk241();
    virtual void Unk242();
    virtual void Unk243();
    virtual void Unk244();
    virtual void Unk245();
    virtual void Unk246();
    virtual void Unk247();
    virtual void Unk248();
    virtual void Unk249();
    virtual void Unk250();
    virtual void Unk251();
    virtual void Unk252();
    virtual void Unk253();
    virtual void Unk254();
    virtual void Unk255();
    virtual void Unk256();
    virtual void Unk257();
    virtual void Unk258();
    virtual void Unk259();
    virtual void Unk260();
    virtual void Unk261();
    virtual void Unk262();
    virtual void Unk263();
    virtual void Unk264();
    virtual void Unk265();
    virtual void Unk266();
    virtual void Unk267();
    virtual void Unk268();
    virtual void Unk269();
    virtual void Unk270();
    virtual void Unk271();
    virtual void Unk272();
    virtual void Unk273();
    virtual void Unk274();
    virtual void Unk275();
    virtual void Unk276();
    virtual bool IsZeroHeadingMode() const;   // slot 277 (+0x8a8)

    bool UseScreenSpaceMovement() const;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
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
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// BSPointerHandleManager<>::HandleEntry (0x10)
struct HandleEntry {
    unsigned int iBits;            // 0x0
    unsigned int uiPad04;          // 0x4
    BSHandleRefObject* pObject;    // 0x8
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, NiPointer<Actor>& arSmartPointer)
{
    const unsigned int uiBits = arHandle.iBits;
    if (uiBits) {
        const unsigned int uiIndex = uiBits & 0x1FFFFF;
        const unsigned int uiAge = uiBits & 0x3E00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arSmartPointer = static_cast<Actor*>(rEntry.pObject);
        if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3E00000) != uiAge
            || (arSmartPointer.m_pObject->m_uiRefCount >> 11) != uiIndex)
            arSmartPointer = 0;
    } else {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        return BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(arHandle, arSmartPointer);
    }
};

class ThirdPersonState : public TESCameraState {
public:
    uint64_t uiUnk68;    // 0x68
    uint64_t uiUnk70;    // 0x70
    uint64_t uiUnk78;    // 0x78
    uint64_t uiUnk80;    // 0x80
    uint64_t uiUnk88;    // 0x88
    uint64_t uiUnk90;    // 0x90
    uint64_t uiUnk98;    // 0x98
    uint64_t uiUnkA0;    // 0xa0
    uint64_t uiUnkA8;    // 0xa8
    uint64_t uiUnkB0;    // 0xb0
    uint64_t uiUnkB8;    // 0xb8
    float fFreeRotationX;   // 0xc0
};

template <class T>
class BSTSmartPointer {
public:
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }
    T* pPtr;   // 0x0
};

class TESCamera {
public:
    virtual ~TESCamera();

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;   // 0x28
};

class PlayerCamera : public TESCamera {
public:
    void UpdateCameraHeading();

    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    unsigned int uiUnk60;   // 0x60
    ActorHandle hCameraTarget;   // 0x64
    uint64_t TempReturnStatesA[15];   // 0x68 (BSTSmallArray<BSTSmartPointer<TESCameraState>,13>, 0x78)
    BSTSmartPointer<TESCameraState> CameraStatesA[13];   // 0xe0
    uint64_t uiUnk148;   // 0x148
    uint64_t uiUnk150;   // 0x150
    uint64_t uiUnk158;   // 0x158
    unsigned int uiUnk160;   // 0x160
    unsigned int uiUnk164;   // 0x164
    float fWorldFOV;          // 0x168
    float f1stPersonFOV;      // 0x16c
    float fFOVAdjustCurrent;  // 0x170
    float fFOVAdjustTarget;   // 0x174
    float fFOVAdjustPerSec;   // 0x178
    float fFOVAnimatorAdjust; // 0x17c
    float fCollisionDistPercent;   // 0x180
    float fCurPlayerVisible;  // 0x184
    float fBufferedCameraPosX;   // 0x188
    float fBufferedCameraPosY;   // 0x18c
    float fBufferedCameraPosZ;   // 0x190
    float fHeading;           // 0x194
};

// src: PC_PDB_2019 0x14124a090
void PlayerCamera::UpdateCameraHeading()
{
    NiPointer<Actor> sptarget;
    BSTSmartPointer<TESCameraState> spFirstPersonState;
    if (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCameraTarget, sptarget)) {
        if (spCurrentState && spCurrentState == (spFirstPersonState = CameraStatesA[0])) {
            const float fOffset = spFirstPersonState->fUnk60;
            fHeading = sptarget->GetHeading() + fOffset;
        } else if (spCurrentState && spCurrentState->uiId >= 8) {
            if (sptarget->IsZeroHeadingMode())
                fHeading = 0.0f;
            else
                fHeading = (sptarget->UseScreenSpaceMovement() ? 0.0f : sptarget->GetHeading()) + static_cast<ThirdPersonState*>(static_cast<TESCameraState*>(spCurrentState))->fFreeRotationX;
        }
    }
}
}   // namespace ns_PlayerCamera_UpdateCameraHeading

// @f4 0x14124b180  game/ai/camera/PlayerCamera.cpp:1444
namespace ns_PlayerCamera_StartFurnitureMode {
class Actor;
class TESObjectREFR;
class TESFurniture;

template <unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
  unsigned value;
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refFields[0xe0 - 0x30];
  TESForm *objectReference;
  bool IsFurniture() const throw();
};
class TESFurniture : public TESForm {
public:
  bool IsWorkbench(const TESObjectREFR *apRef) const throw();
};
extern bool TESFurniture_IsFirstOnly(const TESObjectREFR &arRefrC) throw();
extern bool TESFurniture_IsThirdOnly(const TESObjectREFR &arRefrC) throw();

struct ActorState {
  void *vtable;
  unsigned flags1;
  unsigned reanimating : 1;
  unsigned weaponState : 3;
  unsigned wantBlocking : 1;
  unsigned flightBlocked : 1;
  unsigned recoil : 2;
  unsigned allowFlying : 1;
  unsigned staggered : 1;
  unsigned inWrongProcessLevel : 1;
  unsigned stance : 3;
  unsigned gunState : 4;
  unsigned interactingState : 2;
};
class Actor : public TESObjectREFR {
public:
  char actorFields[0x128 - sizeof(TESObjectREFR)];
  ActorState actorState;
};
class PlayerCharacter : public Actor {
public:
  void Show1stPerson(bool abFirstPerson) throw();
};
extern PlayerCharacter *pPlayer_2;

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  void Set(T *value) throw() {
    T *old = ptr;
    if (value != old) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old) {
        BSHandleRefObject *p = old;
        if (!(_InterlockedDecrement(&p->refCount) & 0x3ff))
          p->DeleteThis();
      }
    }
  }
  ~NiPointer() throw() {
    if (ptr) {
      BSHandleRefObject *p = ptr;
      if (!(_InterlockedDecrement(&p->refCount) & 0x3ff))
        p->DeleteThis();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > H;
  static bool GetSmartPointer(const H &h, NiPointer<T> &out);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const H &h, NiPointer<T> &out) {
  if (h.value) {
    unsigned index = h.value & 0x1fffff;
    unsigned age = h.value & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    out.Set(static_cast<T *>(entry.object));
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (static_cast<unsigned>(out.ptr->refCount) >> 11) != index)
      out.Set(0);
  } else
    out.Set(0);
  return out.ptr != 0;
}

template <class T> struct BSTSmartPointer {
  T *ptr;
};
struct CameraStateArray {
  unsigned BSTArray_Add_PlayerCamera(TESCameraState *aP0) throw();
  unsigned BSTArray_Add_PlayerCamera_2(const BSTSmartPointer<TESCameraState> &aValue) throw();
  char storage[0x78];
};
class FurnitureCameraState {
public:
  char stateFields[0x154];
  bool bPathTo;
  void SetFurniture(const TESObjectREFR *apFurniture) throw();
};

extern const HUDModeType &HUDMode_QFurnitureEnterExit() throw();
extern void SendHUDMessage_PushHudMode(const HUDModeType &arHUDMode) throw();

class TESCamera {
public:
  virtual ~TESCamera();
  char cameraFields[0x20];
  BSTSmartPointer<TESCameraState> currentState;
  void SetState(TESCameraState *apState) throw();
};

class PlayerCamera : public TESCamera {
public:
  char receivers[0x64 - 0x30];
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;
  CameraStateArray TempReturnStatesA;
  BSTSmartPointer<TESCameraState> CameraStatesA[13];
  char physics[0x1a4 - 0x148];
  bool bAllowAutoVanityMode;
  bool IsInFurnitureMode() const throw();
  TESCameraState *PushState(int aeState) throw();
  void StartFurnitureMode(const TESObjectREFR *apFurnitureREFR);
};

// src: PC_PDB_2019 0x14124b180
void PlayerCamera::StartFurnitureMode(const TESObjectREFR *apFurnitureREFR) {
  bool bFurniture = apFurnitureREFR->IsFurniture();
  if (!apFurnitureREFR || IsInFurnitureMode())
    return;
  if (currentState.ptr && currentState.ptr == CameraStatesA[7].ptr)
    return;
  TESFurniture *pFurniture =
      bFurniture ? static_cast<TESFurniture *>(apFurnitureREFR->objectReference) : 0;
  FurnitureCameraState *pFurnitureState =
      reinterpret_cast<FurnitureCameraState *>(CameraStatesA[9].ptr);
  if (bFurniture && pFurniture->IsWorkbench(apFurnitureREFR)) {
    TESCameraState *pWorkbenchState = CameraStatesA[8].ptr;
    if (currentState.ptr && currentState.ptr == CameraStatesA[6].ptr) {
      TempReturnStatesA.BSTArray_Add_PlayerCamera(pWorkbenchState);
    } else {
      TempReturnStatesA.BSTArray_Add_PlayerCamera_2(currentState);
      SetState(pWorkbenchState);
    }
    pFurnitureState->bPathTo = true;
    bAllowAutoVanityMode = false;
  } else {
    if (TESFurniture_IsFirstOnly(*apFurnitureREFR)) {
      NiPointer<Actor> spactor;
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCameraTarget, spactor);
      if (spactor.ptr && spactor.ptr->actorState.interactingState != 2)
        PushState(CS_FIRSTPERSON);
    } else {
      pPlayer_2->Show1stPerson(false);
      pFurnitureState->bPathTo = TESFurniture_IsThirdOnly(*apFurnitureREFR);
      PushState(CS_FURNITURE);
    }
    pFurnitureState->SetFurniture(apFurnitureREFR);
  }
  SendHUDMessage_PushHudMode(HUDMode_QFurnitureEnterExit());
}
}   // namespace ns_PlayerCamera_StartFurnitureMode

// @f4 0x14124b320  game/ai/camera/PlayerCamera.cpp:1513
namespace ns_PlayerCamera_StopFurnitureMode {
class Actor;
class TESObjectREFR;
class TESFurniture;

template <unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &o) : value(o.value) {}
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refFields[0xe0 - 0x30];
  TESForm *objectReference;
};
class TESFurniture : public TESForm {
public:
  bool IsWorkbench(const TESObjectREFR *apRef) const throw();
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class AIProcess {
public:
  RefHandle GetCurrentFurniture() const throw();
};
class Actor : public TESObjectREFR {
public:
  char actorFields[0x300 - sizeof(TESObjectREFR)];
  AIProcess *pCurrentProcess;
};
class PlayerCharacter : public Actor {};
extern PlayerCharacter *pPlayer_2;

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  void Set(T *value) throw() {
    if (ptr != value) {
      T *old = ptr;
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old) {
        BSHandleRefObject *p = old;
        if (!(_InterlockedDecrement(&p->refCount) & 0x3ff))
          p->DeleteThis();
      }
    }
  }
  ~NiPointer() throw() {
    if (ptr) {
      BSHandleRefObject *p = ptr;
      if (!(_InterlockedDecrement(&p->refCount) & 0x3ff))
        p->DeleteThis();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &h, NiPointer<T> &out);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const H &h, NiPointer<T> &out) {
  if (h.value) {
    unsigned index = h.value & 0x1fffff;
    unsigned age = h.value & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    out.Set(static_cast<T *>(entry.object));
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (static_cast<unsigned>(out.ptr->refCount) >> 11) != index)
      out.Set(0);
  } else
    out.Set(0);
  return out.ptr != 0;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                       *this);
  }
};
template <class T> struct BSTSmartPointer {
  T *ptr;
};
struct CameraStateArray {
  unsigned capacity;
  union {
    TESCameraState **data;
    TESCameraState *local[13];
  };
  unsigned size;
  TESCameraState *operator[](unsigned index) const {
    return (capacity & 0x80000000 ? local : data)[index];
  }
  void BSTArray_Remove_TESCameraState(unsigned, unsigned) throw();
  void RemoveState(TESCameraState *state) {
    unsigned found = ~0u;
    for (unsigned i = 0; i < size && found == ~0u; ++i)
      if ((*this)[i] == state)
        found = i;
    if (found != ~0u)
      BSTArray_Remove_TESCameraState(found, 1);
  }
};
class FurnitureCameraState {
public:
  char stateFields[0x154];
  bool bIgnoreFurnitureEnterStop;
};

extern const HUDModeType &HUDMode_QFurnitureEnterExit() throw();
extern void SendHUDMessage_PopHudMode(const HUDModeType &arHUDMode) throw();

class TESCamera {
public:
  virtual ~TESCamera();
  char cameraFields[0x20];
  BSTSmartPointer<TESCameraState> currentState;
  void SetState(TESCameraState *apState) throw();
};

extern Setting bDisableAutoVanityMode_G;
class PlayerCamera : public TESCamera {
public:
  char receivers[0x64 - 0x30];
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hCameraTarget;
  CameraStateArray TempReturnStatesA;
  BSTSmartPointer<TESCameraState> CameraStatesA[13];
  char physics[0x1a4 - 0x148];
  bool bAllowAutoVanityMode;
  void AllowAutoVanityMode(bool allow) {
    bAllowAutoVanityMode = allow && !bDisableAutoVanityMode_G.uValue.b;
  }
  bool IsInFurnitureMode() const throw();

private:
  TESCameraState *PopState() throw();

public:
  void StopAnimatedMode() throw();
  void SetCameraTarget(Actor *) throw();
  void SetCameraOverride(bool) throw();
  void StopFurnitureMode(bool);
};

extern bool Actor_GetMount(const Actor *, NiPointer<Actor> &) throw();

// src: PC_PDB_2019 0x14124b320
void PlayerCamera::StopFurnitureMode(bool abOnFurnitureEnter) {
  TESCameraState *state = CameraStatesA[9].ptr;
  if (currentState.ptr && currentState.ptr == CameraStatesA[7].ptr &&
      !abOnFurnitureEnter)
    StopAnimatedMode();
  if (IsInFurnitureMode() &&
      (!abOnFurnitureEnter || !reinterpret_cast<FurnitureCameraState *>(state)
                                   ->bIgnoreFurnitureEnterStop)) {
    if (currentState.ptr && currentState.ptr == CameraStatesA[9].ptr) {
      SetState(PopState());
    } else {
      TempReturnStatesA.RemoveState(state);
    }
  } else if (!abOnFurnitureEnter && CameraStatesA[8].ptr) {
    NiPointer<Actor> spcameraTarget;
    if (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
            hCameraTarget, spcameraTarget)) {
      NiPointer<Actor> playerMount;
      if (spcameraTarget.ptr != pPlayer_2 &&
          Actor_GetMount(pPlayer_2, playerMount) &&
          spcameraTarget.ptr == playerMount.ptr) {
        spcameraTarget.Set(pPlayer_2);
        SetCameraTarget(pPlayer_2);
        SetCameraOverride(false);
      }
      if (spcameraTarget.ptr->pCurrentProcess) {
        BSPointerHandleSmartPointer<TESObjectREFR> spfurniture(
            spcameraTarget.ptr->pCurrentProcess->GetCurrentFurniture());
        if (spfurniture.ptr) {
          TESFurniture *object =
              static_cast<TESFurniture *>(spfurniture.ptr->objectReference);
          if (object && object->IsWorkbench(spfurniture.ptr)) {
            SetState(PopState());
            AllowAutoVanityMode(true);
          }
        }
      }
    }
  }
  SendHUDMessage_PopHudMode(HUDMode_QFurnitureEnterExit());
}
}   // namespace ns_PlayerCamera_StopFurnitureMode

// @f4 0x14124bc70  game/ai/camera/PlayerCamera.cpp:2126
namespace ns_PlayerCamera_StartAnimatedMode {
// src: PC_PDB_2019 (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};


// src: PC_PDB_2019 (TESForm)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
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
    virtual void Unk190();
    virtual void Unk198();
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
    virtual void Unk260();
    virtual void Unk268();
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
    virtual void Unk380();
    virtual void Unk388();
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
    virtual NiAVObject* Get3D(bool abFirstPerson) const;

    TESFileArray* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

class TESObjectREFR;

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}



// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();

    void* pData;
};

// src: PC_PDB_2019 (BSUtilities)
class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTestScenegraph, bool abDepthFirst);
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            _InterlockedIncrement((long*)&pObject->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
            delete pOld;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (TESCameraState)
class TESCameraState
{
public:
    virtual ~TESCameraState();
    virtual void ShouldHandleEvent();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Begin();

    char pad008[0x8];
    unsigned int uiRefCount;
    void* rCamera;
    unsigned int uiID;
};

// src: PC_PDB_2019 (ThirdPersonState)
class ThirdPersonState : public TESCameraState
{
public:
    void SetAnimatedBone(NiAVObject* apBone, bool abApplyOffsets);
};

// src: PC_PDB_2019 (PlayerCameraTransitionState)
class PlayerCameraTransitionState : public TESCameraState
{
public:
    enum InterpolationType
    {
        kLinear = 0
    };

    void SetTargets(const BSTSmartPointer<TESCameraState>& arspStart, const BSTSmartPointer<TESCameraState>& arspEnd, unsigned int auiDuration,
                    InterpolationType aeType);

    char pad028[0x24];
    bool bUpdateStartState;
    bool bUpdateEndState;
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // AIProcess::GetOccupiedFurniture.
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentFurniture() const;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    char pad030[0x2d0];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter : public Actor
{
};

// src: PC_PDB_2019 (TESCamera)
class TESCamera
{
public:
    virtual ~TESCamera();

    char pad008[0x18];
    NiNode* spCameraRoot;
    BSTSmartPointer<TESCameraState> spCurrentState;
    char pad030[0x8];
};

// src: PC_PDB_2019 (PlayerCamera)
enum CameraStates
{
    kCameraState_Animated = 5
};

class PlayerCamera : public TESCamera
{
public:
    void StartAnimatedMode(const BSFixedString& arAnimatedBone, bool abApplyOffsets);
    static unsigned int SetReferenceCollisionGroupToCamera(TESObjectREFR& arRef);

private:
    TESCameraState* PushState(CameraStates aeState);

public:
    char pad038[0x2c];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;
    char pad068[0x78];
    BSTSmartPointer<TESCameraState> CameraStatesA[13];
    char pad148[0x1c];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCollisionIgnoredReference;
    char pad168[0x38];
    unsigned int uiFurnitureCollisionGroup;
    bool bAllowAutoVanityMode;
};

extern PlayerCharacter* pPlayer_2;
// The length of the camera transition into animated mode.
extern unsigned int iAnimatedTransitionMillis_G_uValue_str;

inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aHandle, spRef);
    return spRef;
}

// src: PC_PDB_2019 0x14124bc70
void PlayerCamera::StartAnimatedMode(const BSFixedString& arAnimatedBone, bool abApplyOffsets)
{
    if (spCurrentState && spCurrentState == CameraStatesA[5])
        return;
    if (spCurrentState && spCurrentState == CameraStatesA[3])
        return;

    NiAVObject* pRoot = pPlayer_2->Get3D(false);
    NiAVObject* pBone = pRoot ? BSUtilities::GetObjectByName(pRoot, BSFixedString(arAnimatedBone), true, true) : 0;
    if (pBone)
    {
        if (!abApplyOffsets)
        {
            ThirdPersonState* pThirdPerson = static_cast<ThirdPersonState*>(static_cast<TESCameraState*>(CameraStatesA[7]));
            PlayerCameraTransitionState* pTransition = static_cast<PlayerCameraTransitionState*>(static_cast<TESCameraState*>(CameraStatesA[5]));
            pThirdPerson->SetAnimatedBone(pBone, false);
            if (spCurrentState != pThirdPerson)
            {
                BSTSmartPointer<TESCameraState> spanimatedState(pThirdPerson);
                pTransition->SetTargets(spCurrentState, spanimatedState, iAnimatedTransitionMillis_G_uValue_str, PlayerCameraTransitionState::kLinear);
                pTransition->bUpdateStartState = false;
                pTransition->bUpdateEndState = true;
                pThirdPerson->Begin();
                PushState(kCameraState_Animated);
            }
            bAllowAutoVanityMode = false;
        }
        else if (spCurrentState && spCurrentState->uiID >= 8)
        {
            static_cast<ThirdPersonState*>(static_cast<TESCameraState*>(spCurrentState))->SetAnimatedBone(pBone, true);
        }

        NiPointer<Actor> spcameraTarget;
        if (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCameraTarget, spcameraTarget))
        {
            AIProcess* pProcess = spcameraTarget->pCurrentProcess;
            if (pProcess)
            {
                NiPointer<TESObjectREFR> spfurniture = LookupRefByHandle(pProcess->GetCurrentFurniture());
                if (spfurniture)
                {
                    uiFurnitureCollisionGroup = SetReferenceCollisionGroupToCamera(*spfurniture);
                    hCollisionIgnoredReference = pProcess->GetCurrentFurniture();
                }
            }
        }
    }
}
}   // namespace ns_PlayerCamera_StartAnimatedMode

// @f4 0x14124beb0  game/ai/camera/PlayerCamera.cpp:2182
namespace ns_PlayerCamera_StopAnimatedMode {
// "bDisableAutoVanityMode:Camera" (the dynamic initialiser at 0x142ac4640).
extern Setting bDisableAutoVanityMode_G;
// The handle manager's invalid handle.
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

class TESCamera;

// Gamebryo's intrusive pointer (NiTPointer<T>, exported as NiPointer<T>): it holds one reference of its object.
// Not in include/ yet.
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }

    T* m_pObject;
};

// bsmain/bspointerhandle.h: resolves a handle of the manager's type to a smart pointer.
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Q14: noalias (like throw() on out-of-line callees) states what the game's build knew from this function's body
    // (link-time code generation): the resolver writes only through its arguments and keeps no pointer to them, so the
    // caller may keep spignoreRef's pointer in a register across the next call.
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out) throw();
};

// The camera states of PlayerCamera::CameraStatesA (indices in the PDB's CameraStates enum).
enum CameraStates {
    kCameraState_ThirdPerson = 7,
};
// A camera state (BSInputEventUser derived, 12 virtual slots); the input event slots are not modelled here.
// bEnabled is set by the constructor; uiRefCount belongs to the BSTSmartPointer that holds the state.
class TESCameraState {
public:
    virtual ~TESCameraState() {}
    virtual bool ShouldHandleEvent(const void* e);                  // slot 1
    virtual void Begin();                                            // slot 9
    virtual void End();                                              // slot 10
    virtual void Update();                                           // slot 11

    bool bEnabled;              // 0x08
    unsigned int unk0C;         // 0x0C
    unsigned int uiRefCount;    // 0x10
    unsigned int unk14;         // 0x14
    TESCamera* pCamera;         // 0x18
    CameraStates eState;        // 0x20
};

class ThirdPersonState : public TESCameraState {
public:
    void SetAnimatedBone(NiAVObject* bone, bool abFirstPerson);     // 0x141252710
};

class TESCamera {
public:
    virtual ~TESCamera() {}
    virtual void SetCameraRoot(NiNode* apRoot);                    // slot 1
    virtual void SetEnabled(bool abEnabled);                        // slot 2
    virtual void Update();                                           // slot 3

    void SetCameraState(TESCameraState* apState);                   // 0x14082e930

    float RotationInput_x;                // 0x08
    float RotationInput_y;                // 0x0C
    float TranslationInput_x;                // 0x10
    float TranslationInput_y;                // 0x14
    float TranslationInput_z;                // 0x18
    unsigned int fZoomInput;         // 0x1C
    NiNode* spCameraRoot_m_pObject;                // 0x20
    TESCameraState* currentState;   // 0x28
    bool bEnabled;              // 0x30
};

// The player's camera. Layout from the PDB (432 bytes); the bases between TESCamera and hCameraTarget
// (BSInputEventReceiver, three BSTEventSink<...>, BSTSingletonSDM) and the two state arrays keep their size as
// unnamed fields until their types are in include/.
class PlayerCamera : public TESCamera {
public:
    void StopAnimatedMode();                                         // 0x14124beb0
    // The INI setting decides whether the auto vanity camera may start again (0x14124a850).
    void SetAllowAutoVanityMode(bool abAllow) { bAllowAutoVanityMode = abAllow && !bDisableAutoVanityMode_G.uValue.b; }

    static void RestoreReferenceCollisionGroup(TESObjectREFR& arRef, unsigned int auiGroup);   // 0x14124e660

private:
    TESCameraState* PopState();                                      // 0x14124e930

public:
    void* unk38;                // 0x38  BSInputEventReceiver
    void* unk40;                // 0x40
    void* unk48;                // 0x48  BSTEventSink<IdleInputEvent>
    void* unk50;                // 0x50  BSTEventSink<UserEventEnabledEvent>
    void* unk58;                // 0x58  BSTEventSink<OtherEventEnabledEvent>
    unsigned int unk60;         // 0x60  BSTSingletonSDM<PlayerCamera, ...>
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;               // 0x64
    unsigned int unk68;         // 0x68  TempReturnStatesA (BSTArray<..., BSTSmallArrayHeapAllocator<13>>)
    void* unk70;                // 0x70
    void* unk78;                // 0x78
    void* unk80;                // 0x80
    void* unk88;                // 0x88
    void* unk90;                // 0x90
    void* unk98;                // 0x98
    void* unkA0;                // 0xA0
    void* unkA8;                // 0xA8
    void* unkB0;                // 0xB0
    void* unkB8;                // 0xB8
    void* unkC0;                // 0xC0
    void* unkC8;                // 0xC8
    void* unkD0;                // 0xD0
    unsigned int TempReturnStatesA_iSize;         // 0xD8
    unsigned int unkDC;         // 0xDC
    TESCameraState* CameraStatesA[13];                                               // 0xE0  BSTSmartPointer<TESCameraState, ...>[13]
    NiPoint3 unk148;            // 0x148
    float unk154;               // 0x154
    float unk158;               // 0x158
    float unk15C;               // 0x15C
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSavedCollidedActor;         // 0x160
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCollisionIgnoredReference;   // 0x164
    float fWorldFOV;            // 0x168
    float f1stPersonFOV;        // 0x16C
    float fFOVAdjustCurrent;    // 0x170
    float fFOVAdjustTarget;     // 0x174
    float fFOVAdjustPerSec;     // 0x178
    float fFOVAnimatorAdjust;   // 0x17C
    float fCollisionDistPercent;   // 0x180
    float fCurPlayerVisible;    // 0x184
    NiPoint3 bufferedCameraPos; // 0x188
    float fHeading;             // 0x194
    float fTimeInPitchZero;     // 0x198
    float fOriginalPitchToZero; // 0x19C
    unsigned int uiFurnitureCollisionGroup;   // 0x1A0
    bool bAllowAutoVanityMode;  // 0x1A4
    bool bBowZoomedIn;          // 0x1A5
    bool bFreeRotationReady;    // 0x1A6
    bool bCameraPosBuffered;    // 0x1A7
    bool bZeroOutPitch;         // 0x1A8
    bool bAdjustFOV;            // 0x1A9
    bool bTrailerCameraMode;    // 0x1AA
    bool bPipboyMode;           // 0x1AB
    bool bSavedFadeOutCloseActors;   // 0x1AC
};


// Leaves the animated camera modes (the states from 8 up, played on top of the third person state): the
// furniture's animation bone is released, the third person state returns when the animated state was stacked on
// it, and the collision group taken from the furniture is given back to the reference the camera ignored.
// src: PC_PDB_2019 0x14124beb0
void PlayerCamera::StopAnimatedMode()
{
    TESCameraState* pState = currentState;
    if (!pState)
        return;
    // Q14: the range test reads the state as its index, the equality as the enumerator; both are needed for the two tests.
    if ((unsigned int)pState->eState >= 8 || pState->eState == kCameraState_ThirdPerson) {
        static_cast<ThirdPersonState*>(pState)->SetAnimatedBone(NULL, pState->eState != kCameraState_ThirdPerson);

        if (currentState->eState == kCameraState_ThirdPerson) {
            SetAllowAutoVanityMode(true);
            SetCameraState(PopState());
        }

        NiPointer<TESObjectREFR> spignoreRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCollisionIgnoredReference, spignoreRef);

        if (uiFurnitureCollisionGroup != -1 && spignoreRef.m_pObject)
            RestoreReferenceCollisionGroup(*spignoreRef.m_pObject, uiFurnitureCollisionGroup);

        // Q14: the handle is cleared through a reference, which keeps the two resets in this order.
        BSUntypedPointerHandle<21, 5>& hIgnored = hCollisionIgnoredReference;
        hIgnored = BSUntypedPointerHandle_21_5_hNull;
        uiFurnitureCollisionGroup = -1;
    }
}
}   // namespace ns_PlayerCamera_StopAnimatedMode

// @f4 0x14124caa0  game/ai/camera/PlayerCamera.cpp:1155
#pragma push_macro("g_vectorfConstants")
namespace ns_PlayerCamera_MovePhysicsBodyToWorld {
#define g_vectorfConstants g_vectorfConstants_2


extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks; // thread is inside a physics step

class hknpThreadSafetyCheck {
public:
  void acquireWriteAccess() throw();
  void releaseWriteAccess() throw();
  void acquireReadAccess() throw();
  void releaseReadAccess() throw();
};
struct hknpBodyCinfo;
struct hknpMotionId;
struct hknpMotionCinfo;
class hknpWorld : public hkReferencedObject {
public:
  char bodyManager[0x690 - sizeof(hkReferencedObject)];
  hknpThreadSafetyCheck check;
  enum AdditionMode { AddNow = 1 };
  enum AdditionFlagsEnum { NoFlags = 0 };
  hknpMotionId createMotion(const hknpMotionCinfo &) throw();
  hknpBodyId createBody(const hknpBodyCinfo &, AdditionMode,
                           unsigned char) throw();
  __forceinline hknpBodyId createBody(const hknpBodyCinfo &,
                                      const hknpMotionCinfo &) throw();
};
class hknpBSWorld : public hknpWorld {};
class bhkWorld {
public:
  char worldState[0x60];
  hknpBSWorld *world;
};

extern void hknpBSWorld_markForWrite(hknpBSWorld const *self);
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const *self);
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const *self);

struct WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock(bhkWorld *owner) : mode(Write) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = owner ? owner->world : 0;
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      world = 0;
      mode = None;
    }
  }
  WorldLock(hknpBSWorld *p) : mode(Write) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = p;
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      world = 0;
      mode = None;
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

class hknpShape : public hkReferencedObject {
public:
  enum ScaleMode { SCALE_SURFACE, SCALE_VERTICES };
};
struct hknpBodyQualityIdDiscriminant;
struct hknpBodyQualityId
    : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant> {
  hknpBodyQualityId() {}
  explicit hknpBodyQualityId(int value)
      : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant>(value) {}
};
struct hknpMaterialIdDiscriminant;
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> {
  hknpMaterialId() {}
  explicit hknpMaterialId(int value)
      : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant>(value) {}
};
struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {
  hknpMotionId() {}
  explicit hknpMotionId(int value)
      : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>(value) {}
  static hknpMotionId invalid() { return hknpMotionId(InvalidValue); }
};

enum hknpBodyFlags { HKNP_BODY_FLAG_BOUND = 0x10 };

struct hknpBodyCinfo {
  hknpBodyCinfo() throw();

  const hknpShape *m_shape;
  hkUint32 m_reservedBodyId;
  hknpMotionId m_motionId;
  hknpBodyQualityId m_qualityId;
  hknpMaterialId m_materialId;
  hkUint32 m_collisionFilterInfo;
  hkFlags<hknpBodyFlags, hkUint32> m_flags;
  hkReal m_collisionLookAheadDistance;
  hkStringPtr m_name;
  hkUlong m_userData;
  hkVector4f m_position;
  hkVector4f m_orientation;
  hkUint8 m_spuFlags;
  hkRefPtr<hkReferencedObject> m_localFrame;
};

struct hknpMotionPropertiesId
    : hkHandle<hkUint16, 0xffff, struct MotionPropertiesTag> {
  explicit hknpMotionPropertiesId(int id)
      : hkHandle<hkUint16, 0xffff, MotionPropertiesTag>(id) {}
};
struct hknpMotionCinfo {
public:
  hknpMotionPropertiesId m_motionPropertiesId;
  hkBool m_enableDeactivation;
  float m_inverseMass, m_massFactor, m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
  hkVector4f m_inverseInertiaLocal, m_centerOfMassWorld;
  hkQuaternionf m_orientation;
  hkVector4f m_linearVelocity, m_angularVelocity;
  hknpMotionCinfo() throw();
  void initializeWithMass(const hknpBodyCinfo *, int, float) throw();
};

class hknpSphereShape : public hknpShape {};
class PlayerCamera;
extern bhkWorld *TESObjectCELL_GetbhkWorld(TESObjectCELL *) throw();
extern void hknpWorld_destroyBodies(hknpWorld *, const hknpBodyId *, int, int) throw();
extern hknpSphereShape *hknpSphereShape_createSphereShape(const hkVector4f &, float) throw();
extern void hknpMotionCinfo_initializeAsKeyFramed(hknpMotionCinfo *, const hknpBodyCinfo *,
                          int) throw();

extern void hknpWorld_setBodyDeactivationEnabled(hknpWorld *, hknpBodyId, bool) throw();
extern void hknpBSWorld_activateBody(hknpBSWorld *, hknpBodyId) throw();
extern void PlayerCamera_UpdateCameraRigidBodyPos(PlayerCamera *) throw();
extern __m128 vBS2HkScaleSC_PlayerCamera, DirectX_g_XMMask3;
class TESObjectREFR;
class Actor;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> Handle;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};
class Actor : public TESObjectREFR {
public:
  char actorData[0xd0 - sizeof(TESObjectREFR)];
  __m128 location;
};
template <class T> class NiPointer;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  void Set(T *value) {
    T *old = ptr;
    if (value != old) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->release();
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &h, NiPointer<T> &out) {
    if (h.value) {
      unsigned index = h.value & 0x1fffff;
      unsigned age = h.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index)
        out.Set(0);
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
class PlayerCamera {
public:
  char states[0x64];
  Handle hCameraTarget;
  char remainingStates[0x148 - 0x68];
  hknpBodyId CameraBodyId;
  hkRefPtr<hknpShape> spCameraShape;
  hkRefPtr<hknpBSWorld> spPhysicsWorld;
  void MovePhysicsBodyToWorld(TESObjectCELL *, TESObjectCELL *);
};

inline hknpBodyId hknpWorld::createBody(const hknpBodyCinfo &body,
                                        const hknpMotionCinfo &motion) throw() {
  struct WriteAccess {
    hknpThreadSafetyCheck *check;
    WriteAccess(hknpWorld *w) : check(&w->check) {
      check->acquireWriteAccess();
    }
    ~WriteAccess() { check->releaseWriteAccess(); }
  } access(this);
  check.acquireReadAccess();
  check.releaseReadAccess();
  hknpBodyCinfo copy = body;
  copy.m_motionId = createMotion(motion);
  return createBody(copy, AddNow, NoFlags);
}
// src: PC_PDB_2019 0x14124caa0
void PlayerCamera::MovePhysicsBodyToWorld(TESObjectCELL *,
                                          TESObjectCELL *apNewCell) {
  if (!apNewCell)
    return;
  bhkWorld *world = TESObjectCELL_GetbhkWorld(apNewCell);
  if (!world || spPhysicsWorld.val() == world->world)
    return;
  if (spPhysicsWorld.val() && CameraBodyId.value() != 0x7fffffff) {
    {
      WorldLock lock(spPhysicsWorld.val());
      hknpWorld_destroyBodies(spPhysicsWorld.val(), &CameraBodyId, 1, hknpActivationMode::ACTIVATE);
    }
    CameraBodyId = hknpBodyId(0x7fffffff);
    spPhysicsWorld = 0;
  }
  WorldLock lock(world);
  spPhysicsWorld = world->world;
  if (!spCameraShape.val())
    spCameraShape.setAndDontIncrementRefCount(
        hknpSphereShape_createSphereShape(hkVector4f::getZero(), 0.001f));
  hknpBodyCinfo bodyCinfo;
  bodyCinfo.m_shape = spCameraShape.val();
  hknpMotionCinfo motionCinfo;
  hknpMotionCinfo_initializeAsKeyFramed(&motionCinfo, &bodyCinfo, 1);
  bodyCinfo.m_flags.orWith(static_cast<hknpBodyFlags>(0x04000000));
  bodyCinfo.m_collisionFilterInfo = 0x30024;
  NiPointer<Actor> sptarget;
  if (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
          hCameraTarget, sptarget) &&
      sptarget.ptr)
    bodyCinfo.m_position.m_quad = _mm_and_ps(
        _mm_mul_ps(sptarget.ptr->location, vBS2HkScaleSC_PlayerCamera), DirectX_g_XMMask3);
  CameraBodyId = world->world->createBody(bodyCinfo, motionCinfo);
  hknpWorld_setBodyDeactivationEnabled(spPhysicsWorld.val(), CameraBodyId, false);
  hknpBSWorld_activateBody(spPhysicsWorld.val(), CameraBodyId);
  PlayerCamera_UpdateCameraRigidBodyPos(this);
}
}   // namespace ns_PlayerCamera_MovePhysicsBodyToWorld
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14124d6f0  game/ai/camera/PlayerCamera.cpp:1857
namespace ns_PlayerCamera_SaveGame {
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* pSourceFiles;
  unsigned iFormFlags;
  unsigned iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveFormID(const TESForm *apForm, unsigned aiUnusuedMetaDataArg);
  void SaveDataEndian(const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);
  template <class T> void SaveData(const T *apData, unsigned auiSize, unsigned aiUnusuedMetaDataArg = 0) {
    if (auiSize == sizeof(T)) {
      T value = *apData;
      unsigned end = iBufferPosition + sizeof(T);
      if (end > iBufferSize)
        ExpandBuffer(end);
      *reinterpret_cast<T *>(pBuffer + iBufferPosition) = value;
      iBufferPosition = end;
    } else {
      SaveDataEndian(apData, auiSize, sizeof(T), aiUnusuedMetaDataArg);
    }
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  char *pBuffer;
  unsigned iBufferSize;
  unsigned iBufferPosition;
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class TESCamera;

class BSIntrusiveRefCounted {
public:
  long uiRefCount;
};

class BSInputEventUser {
public:
  virtual ~BSInputEventUser();
  virtual void ShouldHandleEvent();
  virtual void Reserved02();
  virtual void Reserved03();
  virtual void Reserved04();
  virtual void Reserved05();
  virtual void Reserved06();
  virtual void Reserved07();
  virtual void Reserved08();
  virtual void Reserved09();
  virtual void Reserved0A();
  virtual void Reserved0B();
  virtual void Reserved0C();
  virtual void Reserved0D();

  bool bInputEventHandlingEnabled;
};

class TESCameraState : public BSIntrusiveRefCounted, public BSInputEventUser {
public:
  virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);

  TESCamera *pCamera;
  unsigned uiID;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  BSTSmartPointer(const BSTSmartPointer &aRhs) : pPointer(aRhs.pPointer) {
    if (aRhs.pPointer)
      _InterlockedIncrement(&aRhs.pPointer->uiRefCount);
  }
  BSTSmartPointer &operator=(T *apPointer) {
    T *pOld = pPointer;
    if (apPointer != pOld) {
      if (apPointer)
        _InterlockedIncrement(&apPointer->uiRefCount);
      pPointer = apPointer;
      if (pOld) {
        if (_InterlockedDecrement(&pOld->uiRefCount) == 0)
          delete pOld;
      }
    }
    return *this;
  }
  T *operator->() const { return pPointer; }
  T *pPointer;
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  void *QBuffer() { return bLocal ? static_cast<void *>(Buffer) : pHeap; }
  unsigned uiCapacity : 31;
  unsigned bLocal : 1;
  union {
    void *pHeap;
    char Buffer[N];
  };
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  struct iterator {
    iterator() : pItem(0) {}
    iterator(T *apItem) : pItem(apItem) {}
    iterator &operator=(const iterator &aRhs) {
      if (this != &aRhs)
        pItem = aRhs.pItem;
      return *this;
    }
    T &operator*() const { return *pItem; }
    iterator &operator++() {
      ++pItem;
      return *this;
    }
    bool operator!=(const iterator &aRhs) const { return pItem != aRhs.pItem; }
    T *pItem;
  };
  T *QData() { return static_cast<T *>(this->QBuffer()); }
  iterator begin() {
    iterator it;
    it = iterator(size == 0 ? 0 : QData());
    return it;
  }
  iterator end() {
    iterator it;
    it = iterator(size == 0 ? 0 : QData() + size);
    return it;
  }
  unsigned Add(const T &aValue) {
    unsigned uiAllocSize = this->uiCapacity;
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned uiIndex = AddUninitialized(functor, uiAllocSize, sizeof(T));
    if (uiIndex != 0xffffffff)
      new (QData() + uiIndex) T(aValue);
    return uiIndex;
  }
};

namespace UserEvents {
enum INPUT_CONTEXT_ID { kLooksMenu = 10 };
}

class ControlMap {
public:
  bool PopInputContext(UserEvents::INPUT_CONTEXT_ID aeContext);
  void PushInputContext(UserEvents::INPUT_CONTEXT_ID aeNewActiveContext);
};
extern ControlMap *BSTSingletonSDMBase_pinstanceS_ControlMap;

class TESCamera {
public:
  virtual ~TESCamera();
  char cameraFields[0x20];
  BSTSmartPointer<TESCameraState> currentState;
  void SetState(TESCameraState *apState) { currentState = apState; }
};

class PlayerCamera : public TESCamera {
public:
  char receivers[0x64 - 0x30];
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCameraTarget;
  BSTArray<BSTSmartPointer<TESCameraState>, BSTSmallArrayHeapAllocator<104> > TempReturnStatesA;
  BSTSmartPointer<TESCameraState> CameraStatesA[13];
  char physics[0x160 - 0x148];
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSavedCollidedActor;
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCollisionIgnoredReference;
  float fWorldFOV;
  float f1stPersonFOV;
  float fFOVAdjustCurrent;
  float fFOVAdjustTarget;
  float fFOVAdjustPerSec;
  float fFOVAnimatorAdjust;
  float fCollisionDistPercent;
  float fCurPlayerVisible;
  float bufferedCameraPos[3];
  float fHeading;
  float fTimeInPitchZero;
  float fOriginalPitchToZero;
  unsigned uiFurnitureCollisionGroup;
  bool bAllowAutoVanityMode;
  bool bBowZoomedIn;
  bool bFreeRotationReady;
  bool bCameraPosBuffered;
  bool bZeroOutPitch;

  bool QCameraEquals(int aeState) const {
    return currentState.pPointer && currentState.pPointer == CameraStatesA[aeState].pPointer;
  }
  void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);

private:
  TESCameraState *PopState();
};

// src: PC_PDB_2019 0x14124d6f0
void PlayerCamera::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
  if (QCameraEquals(3))
    BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(UserEvents::kLooksMenu);

  bool bFirstPopped = QCameraEquals(1);
  bool bFirstPoppedAlt = QCameraEquals(6);
  bool bSecondPopped = false;
  bool bSecondPoppedAlt = false;
  if (bFirstPopped || bFirstPoppedAlt) {
    SetState(PopState());
    bSecondPopped = QCameraEquals(1);
    bSecondPoppedAlt = QCameraEquals(6);
    if (bSecondPopped || bSecondPoppedAlt)
      SetState(PopState());
  }

  apSaveGameBuffer->SaveData(&bAllowAutoVanityMode, sizeof(bAllowAutoVanityMode));
  apSaveGameBuffer->SaveData(&bFreeRotationReady, sizeof(bFreeRotationReady));
  apSaveGameBuffer->SaveData(&fWorldFOV, sizeof(fWorldFOV));
  apSaveGameBuffer->SaveData(&f1stPersonFOV, sizeof(f1stPersonFOV));
  {
    NiPointer<TESObjectREFR> spIgnored;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hIgnored(hCollisionIgnoredReference);
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hIgnored, spIgnored);
    apSaveGameBuffer->SaveFormID(spIgnored, 0);
  }
  apSaveGameBuffer->SaveData(&uiFurnitureCollisionGroup, sizeof(uiFurnitureCollisionGroup));

  CameraStatesA[0]->SaveGame(apSaveGameBuffer);
  CameraStatesA[8]->SaveGame(apSaveGameBuffer);
  CameraStatesA[1]->SaveGame(apSaveGameBuffer);
  CameraStatesA[2]->SaveGame(apSaveGameBuffer);
  CameraStatesA[3]->SaveGame(apSaveGameBuffer);
  CameraStatesA[4]->SaveGame(apSaveGameBuffer);
  CameraStatesA[9]->SaveGame(apSaveGameBuffer);
  CameraStatesA[6]->SaveGame(apSaveGameBuffer);
  CameraStatesA[10]->SaveGame(apSaveGameBuffer);
  CameraStatesA[5]->SaveGame(apSaveGameBuffer);
  CameraStatesA[11]->SaveGame(apSaveGameBuffer);
  CameraStatesA[7]->SaveGame(apSaveGameBuffer);
  CameraStatesA[12]->SaveGame(apSaveGameBuffer);

  unsigned uistateID = currentState->uiID;
  apSaveGameBuffer->SaveData(&uistateID, sizeof(uistateID));
  unsigned uinumTempStates = TempReturnStatesA.size;
  apSaveGameBuffer->SaveData(&uinumTempStates, sizeof(uinumTempStates));
  for (auto &rState : TempReturnStatesA) {
    uistateID = rState->uiID;
    apSaveGameBuffer->SaveData(&uistateID, sizeof(uistateID));
  }

  apSaveGameBuffer->SaveData(&fTimeInPitchZero, sizeof(fTimeInPitchZero));
  apSaveGameBuffer->SaveData(&fOriginalPitchToZero, sizeof(fOriginalPitchToZero));
  apSaveGameBuffer->SaveData(&bZeroOutPitch, sizeof(bZeroOutPitch));

  if (bSecondPopped) {
    TESCameraState *pState = CameraStatesA[1].pPointer;
    TempReturnStatesA.Add(currentState);
    SetState(pState);
  } else if (bSecondPoppedAlt) {
    TESCameraState *pState = CameraStatesA[6].pPointer;
    TempReturnStatesA.Add(currentState);
    SetState(pState);
  }
  if (bFirstPopped) {
    TESCameraState *pState = CameraStatesA[1].pPointer;
    TempReturnStatesA.Add(currentState);
    SetState(pState);
  } else if (bFirstPoppedAlt) {
    TESCameraState *pState = CameraStatesA[6].pPointer;
    TempReturnStatesA.Add(currentState);
    SetState(pState);
  }

  if (QCameraEquals(3))
    BSTSingletonSDMBase_pinstanceS_ControlMap->PushInputContext(UserEvents::kLooksMenu);
}
}   // namespace ns_PlayerCamera_SaveGame

// @f4 0x14124e110  game/ai/camera/PlayerCamera.cpp:2000
namespace ns_PlayerCamera_Revert {
// src: PC_PDB_2019 0x14124e110

class BGSLoadFormBuffer
{
public:
    unsigned char pad_0000[0x48];
    unsigned short usFlags;   // 0x48
    bool QLoadingGame() const { return ((usFlags >> 2) & 1) != 0; }
};

class TESCameraState
{
public:
    virtual ~TESCameraState();
    virtual void ShouldHandleEvent();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void Begin();
    virtual void End();
    virtual void Update();
    virtual void GetRotation();
    virtual void GetTranslation();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Revert(BGSLoadFormBuffer* apBuffer);
    unsigned char pad_0008[0x8];
    unsigned int uiRefCount;   // 0x10
};

template<class T> struct BSTSmartPointerIntrusiveRefCount {};

template<class T, template<class> class RC> class BSTSmartPointer
{
public:
    T* pPtr;
    BSTSmartPointer& operator=(T* p)
    {
        T* pOld = pPtr;
        if (pOld != p)
        {
            if (p) _InterlockedIncrement((long*)&p->uiRefCount);
            pPtr = p;
            if (pOld && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0) delete pOld;
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement((long*)&p->uiRefCount) == 0) delete p;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
};

typedef BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> TESCameraStatePtr;

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
    unsigned int uiCapacity;   // 0x0, bit 31 = local storage
    unsigned int pad_0004;
};

template<class T, int N> class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore
{
public:
    union { T* pHeap; void* kLocal[N]; } kData;
    unsigned int uiSize;
    T* GetData() { return (uiCapacity >> 31) ? (T*)&kData : kData.pHeap; }
    __forceinline void Clear()
    {
        if (GetData())
        {
            unsigned int n = uiSize;
            T* p = GetData();
            for (unsigned int i = 0; i < n; ++i)
                p[i].~T();
            Deallocate();
            uiSize = 0;
        }
    }
};


template<class T, class M> class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& arHandle, NiPointer<T>& arPtr);
    static BSPointerHandle<T, BSUntypedPointerHandle<21,5> > CreateHandle(T* apObj);
};

namespace UserEvents { enum INPUT_CONTEXT_ID { ICI_10 = 10 }; }
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;

void SetCameraShakeData(float afStrength, float afDuration);

extern SettingT<INISettingCollection> bDisableAutoVanityMode_G;
extern SettingT<INISettingCollection> BSSceneGraph_fDefaultWorldFOV;
extern SettingT<INISettingCollection> BSSceneGraph_fDefault1stPersonFOV;
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern Actor* pPlayer_2;
__forceinline BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > MakeActorHandle(Actor* p)
{
    if ((p->BSHandleRefObject::m_uiRefCount & 0x3ff) == 0)
    {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > h;
        h.iBits = BSUntypedPointerHandle_21_5_hNull;
        return h;
    }
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(p);
}

class TESCamera
{
public:
    void SetCameraState(TESCameraState* apState);
    unsigned char pad_0008[0x28];
    TESCameraStatePtr spCurrentState;   // 0x28
    unsigned char pad_0030[0x38 - 0x30];
};

class PlayerCamera : public TESCamera
{
public:
    void Revert(BGSLoadFormBuffer* apLoadGameBuffer);
    static void RestoreReferenceCollisionGroup(TESObjectREFR& arRef, unsigned int auiGroup);
    void SetAllowAutoVanityMode(bool ab) { if (ab) bAllowAutoVanityMode = bDisableAutoVanityMode_G.uValue.b == false; else bAllowAutoVanityMode = false; }

    unsigned char pad_0038[0x64 - 0x38];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hCameraTarget;   // 0x64
    BSTSmallArray<TESCameraStatePtr, 13> TempReturnStatesA;   // 0x68
    TESCameraStatePtr CameraStatesA[13];   // 0xe0
    unsigned char pad_0148[0x160 - 0x148];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hSavedCollidedActor;   // 0x160
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hCollisionIgnoredReference;   // 0x164
    float fWorldFOV;   // 0x168
    float f1stPersonFOV;
    float fFOVAdjustCurrent;
    float fFOVAdjustTarget;
    float fFOVAdjustPerSec;
    float fFOVAnimatorAdjust;
    float fCollisionDistPercent;
    float fCurPlayerVisible;
    float bufferedCameraPos[3];
    float fHeading;
    float fTimeInPitchZero;   // 0x198
    float fOriginalPitchToZero;
    unsigned int uiFurnitureCollisionGroup;   // 0x1a0
    bool bAllowAutoVanityMode;
    bool bBowZoomedIn;
    bool bFreeRotationReady;
    bool bCameraPosBuffered;
    bool bZeroOutPitch;
    bool bAdjustFOV;
    bool bTrailerCameraMode;
    bool bPipboyMode;
    bool bSavedFadeOutCloseActors;
};

void PlayerCamera::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (spCurrentState && spCurrentState == CameraStatesA[3])
        BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(UserEvents::ICI_10);

    SetCameraShakeData(0.0f, 0.0f);

    SetAllowAutoVanityMode(true);
    bBowZoomedIn = false;
    bFreeRotationReady = true;
    fWorldFOV = BSSceneGraph_fDefaultWorldFOV.uValue.f;
    f1stPersonFOV = BSSceneGraph_fDefault1stPersonFOV.uValue.f;
    fFOVAdjustCurrent = 0.0f;
    fFOVAdjustTarget = 0.0f;
    fFOVAdjustPerSec = 0.0f;
    fFOVAnimatorAdjust = 0.0f;
    bAdjustFOV = true;

    NiPointer<TESObjectREFR> spignoreRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCollisionIgnoredReference, spignoreRef);
    unsigned int& rGroup = uiFurnitureCollisionGroup;
    if (rGroup != 0xFFFFFFFF && spignoreRef)
        RestoreReferenceCollisionGroup(*spignoreRef, rGroup);
    hCollisionIgnoredReference.iBits = BSUntypedPointerHandle_21_5_hNull;
    rGroup = 0xFFFFFFFF;

    CameraStatesA[0]->Revert(apLoadGameBuffer);
    CameraStatesA[8]->Revert(apLoadGameBuffer);
    CameraStatesA[1]->Revert(apLoadGameBuffer);
    CameraStatesA[2]->Revert(apLoadGameBuffer);
    CameraStatesA[3]->Revert(apLoadGameBuffer);
    CameraStatesA[4]->Revert(apLoadGameBuffer);
    CameraStatesA[9]->Revert(apLoadGameBuffer);
    CameraStatesA[6]->Revert(apLoadGameBuffer);
    CameraStatesA[10]->Revert(apLoadGameBuffer);
    CameraStatesA[5]->Revert(apLoadGameBuffer);
    CameraStatesA[11]->Revert(apLoadGameBuffer);
    CameraStatesA[7]->Revert(apLoadGameBuffer);
    CameraStatesA[12]->Revert(apLoadGameBuffer);

    Actor* pPlayer = pPlayer_2;
    if (pPlayer)
    {
        hCameraTarget = MakeActorHandle(pPlayer);
    }

    spCurrentState = 0;
    TempReturnStatesA.Clear();

    if (apLoadGameBuffer->QLoadingGame())
        SetCameraState(CameraStatesA[0]);

    bZeroOutPitch = false;
    fTimeInPitchZero = 0.0f;
    fOriginalPitchToZero = 0.0f;
}
}   // namespace ns_PlayerCamera_Revert

// @f4 0x14124e410  game/ai/camera/PlayerCamera.cpp:2093
namespace ns_PlayerCamera_AllowCharacterRotation {
struct GlobalState
{
    uint8_t unk00[0x8a];
    uint8_t flag8a;
};

extern GlobalState* BSTSingletonSDMBase_pinstanceS_PlayerControls;

struct ThirdPersonState
{
    virtual void Release(int flags) = 0;
    virtual void ShouldHandleEvent() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void Begin() = 0;
    virtual void End() = 0;
    virtual void Update() = 0;
    virtual void GetRotation() = 0;
    virtual void GetTranslation() = 0;
    virtual void SaveGame() = 0;
    virtual void LoadGame() = 0;
    virtual void Revert() = 0;
    virtual void ProcessWeaponDrawnChange() = 0;
    virtual bool GetFreeRotationMode() const = 0;

    uint8_t data08[8];
    long refCount;
    uint8_t data14[0xc];
    uint32_t uiID;
    uint8_t data24[0x108];
    bool bAnimatorMode;
};

class Actor;
template<int IndexBits,int AgeBits> class BSUntypedPointerHandle { unsigned int value; };
typedef BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > ActorHandle;

class CameraStateRef {
public:
    ThirdPersonState* ptr;
    CameraStateRef(ThirdPersonState* p) : ptr(p) { if (ptr) _InterlockedIncrement(&ptr->refCount); }
    CameraStateRef(const CameraStateRef& r) : ptr(r.ptr) { if (r.ptr) _InterlockedIncrement(&r.ptr->refCount); }
    ThirdPersonState* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
    ~CameraStateRef() { if (ptr && !_InterlockedDecrement(&ptr->refCount)) ptr->Release(1); }
};

class PlayerCamera
{
public:
    bool AllowCharacterRotation() const;
    CameraStateRef GetThirdPersonState() const;
    uint8_t data00[0x28];
    CameraStateRef target;   // 0x28
    uint8_t data30[0x34];
    ActorHandle hCameraTarget;
    uint8_t tempReturnStates[0x78];
    ThirdPersonState* CameraStatesA[13];
    bool QCameraEquals(int i) const { return target.ptr && target.ptr == CameraStatesA[i]; }
    bool IsThirdPerson() const { return target.ptr ? target.ptr->uiID >= 8 : false; }
};

struct NiRefObject
{
    virtual void unk00() {}
    virtual void Release() {}
    void DecRef() { if (!(_InterlockedDecrement(&refCount) & 0x3ff)) Release(); }
    long refCount;
};

class Actor
{
public:
    uint8_t data00[0x20];
    NiRefObject refBase;
    bool UseScreenSpaceMovement() const;
};

template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->refBase.DecRef(); }
};
template<class T,class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const ActorHandle&, NiPointer<T>&);
};

inline CameraStateRef PlayerCamera::GetThirdPersonState() const {
    return target;
}

// src: PC_PDB_2019 0x14124e410
bool PlayerCamera::AllowCharacterRotation() const
{
    NiPointer<Actor> spactor;
    const bool blocked = (target.ptr && QCameraEquals(3)) ||
        (IsThirdPerson() && (BSTSingletonSDMBase_pinstanceS_PlayerControls->flag8a ||
          (GetThirdPersonState() && (GetThirdPersonState()->bAnimatorMode ||
            (GetThirdPersonState()->GetFreeRotationMode() &&
             BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer(hCameraTarget, spactor) &&
             !spactor.ptr->UseScreenSpaceMovement())))));
    return !blocked;
}
}   // namespace ns_PlayerCamera_AllowCharacterRotation

// @f4 0x14124ea20  game/ai/camera/PlayerCamera.cpp:1757
namespace ns_ShouldAdjust1stPersonFOVOnly {
class NiRefObject {
public:
    virtual void V00();
    virtual void DeleteThis();
    void DecRef() {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
    uint32_t m_uiRefCount;
};

class IAnimationGraphManagerHolder {
public:
    virtual void V00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl();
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
    virtual void V80();
    virtual bool Query(int what, uint8_t* out);
};

struct TrackedObject {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    NiRefObject ref;
    void* unk30;
    void* unk38;
    void* unk40;
    IAnimationGraphManagerHolder query;
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(uint32_t* handle, TrackedObject** out);

struct ObjectRef {
    ObjectRef(TrackedObject* p) : ptr(p) {}
    ~ObjectRef() { if (ptr) ptr->ref.DecRef(); }
    TrackedObject* ptr;
};

class HandleOwner {
public:
    bool ShouldAdjust1stPersonFOVOnly();
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2C;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3C;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4C;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5C;
    uint32_t unk60;
    uint32_t handle;
};

bool HandleOwner::ShouldAdjust1stPersonFOVOnly()
{
    TrackedObject* spactor = 0;
    uint8_t flag = 0;
    bool found = BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&handle, &spactor);
    ObjectRef held(spactor);
    bool result;
    if (found && held.ptr->query.Query(0x10, &flag) && flag)
        result = true;
    else
        result = false;
    return result;
}
}   // namespace ns_ShouldAdjust1stPersonFOVOnly

// @f4 0x141250390  Havok/physics/physics/dynamics/world/hknpWorld.inl:52
namespace ns_hknpWorld_createDynamicBody {
struct hknpMotionIdDiscriminant;
typedef hkHandle<hkUint8, 0xff, hknpBodyQualityIdBaseDiscriminant> hknpBodyQualityId;
typedef hkHandle<hkUint16, 0xffff, hknpMotionPropertiesIdBaseDiscriminant> hknpMotionPropertiesId;




struct hknpBodyCinfo {
    hknpBodyCinfo(const hknpBodyCinfo&);

    const hknpShape* m_shape;
    hknpBodyId m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hknpCollisionFlags m_flags;
    hkReal m_collisionLookAheadDistance;
    hkStringPtr m_name;
    hkUint64 m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkFlags<hknpBody::SpuFlagsEnum, hkUint8> m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};

struct hknpMotionCinfo {
    hknpMotionPropertiesId m_motionPropertiesId;
    hkBool m_enableDeactivation;
    hkReal m_inverseMass;
    hkReal m_massFactor;
    hkReal m_maxLinearAccelerationDistancePerStep;
    hkReal m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal;
    hkVector4f m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    class ScopedReadAccess {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

    class ScopedWriteAccess {
    public:
        explicit ScopedWriteAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
        ~ScopedWriteAccess() { m_check.releaseWriteAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

private:
    hkUint8 m_state[0x40];
};

class hknpWorld : public hkReferencedObject {
public:
    enum AdditionMode { DO_NOT_ADD_BODY, ADD_BODY_NOW, ADD_BODY_LATER };
    enum AdditionFlagsEnum { NO_ADDITION_FLAGS = 0 };
    typedef hkFlags<AdditionFlagsEnum, hkUint8> AdditionFlags;

    hknpBodyId createDynamicBody(const hknpBodyCinfo& bodyCinfo, const hknpMotionCinfo& motionCinfo,
                                 AdditionMode additionMode, AdditionFlags additionFlags);
    hknpMotionId createMotion(const hknpMotionCinfo& motionCinfo);
    hknpBodyId createBody(const hknpBodyCinfo& bodyCinfo, AdditionMode additionMode, AdditionFlags additionFlags);

private:
    hkUint8 m_stateBeforeThreadSafetyCheck[0x680];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x141250390
hknpBodyId hknpWorld::createDynamicBody(const hknpBodyCinfo& bodyCinfo, const hknpMotionCinfo& motionCinfo,
                                       AdditionMode additionMode, AdditionFlags additionFlags)
{
    const hknpThreadSafetyCheck::ScopedWriteAccess writeAccess(m_threadSafetyCheck);
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
    }

    hknpBodyCinfo bodyCinfoCopy(bodyCinfo);
    bodyCinfoCopy.m_motionId = createMotion(motionCinfo);
    return createBody(bodyCinfoCopy, additionMode, additionFlags);
}
}   // namespace ns_hknpWorld_createDynamicBody

// @f4 0x142ac4640  game/ai/camera/PlayerCamera.cpp:75
namespace ns_init_bDisableAutoVanityMode_G {
// src: PC_PDB_2019 0x142ac4640: bDisableAutoVanityMode_G. One definition, two functions: its dynamic initializer 0x142ac4640 and its atexit
// destructor 0x142bef390.
SettingT<INISettingCollection> bDisableAutoVanityMode_G("bDisableAutoVanityMode:Camera", false);
}   // namespace ns_init_bDisableAutoVanityMode_G

// @f4 0x142ac46a0  game/ai/camera/PlayerCamera.cpp:76
namespace ns_init_bForceAutoVanityMode_G {
// src: PC_PDB_2019 0x142ac46a0: bForceAutoVanityMode_G. One definition, two functions: its dynamic initializer 0x142ac46a0 and its atexit
// destructor 0x142bef3d0.
SettingT<INISettingCollection> bForceAutoVanityMode_G("bForceAutoVanityMode:Camera", false);
}   // namespace ns_init_bForceAutoVanityMode_G

// @f4 0x142ac4b10  game/ai/camera/PlayerCamera.cpp:84
namespace ns_init_fLookingSpeed_G {
// src: PC_PDB_2019 0x142ac4b10: fLookingSpeed_G. One definition, two functions: its dynamic initializer 0x142ac4b10 and its atexit
// destructor 0x142bef650.
SettingT<INISettingCollection> fLookingSpeed_G("fLookingSpeed:Camera", 0.1f);
}   // namespace ns_init_fLookingSpeed_G

// @f4 0x142ac4ce0  game/ai/camera/PlayerCamera.cpp:89
// src: PC_PDB_2019 0x142ac4ce0: iAnimatedTransitionMillis_G. One definition, two functions: its dynamic initializer 0x142ac4ce0 and its atexit
// destructor 0x142bef710.
SettingT<INISettingCollection> iAnimatedTransitionMillis_G("iAnimatedTransitionMillis:Camera", 1000);

// @f4 0x142ac4d40  game/ai/camera/PlayerCamera.cpp:88
namespace ns_init_iBleedoutTransitionMillis_G {
// src: PC_PDB_2019 0x142ac4d40: iBleedoutTransitionMillis_G. One definition, two functions: its dynamic initializer 0x142ac4d40 and its atexit
// destructor 0x142bef750.
SettingT<INISettingCollection> iBleedoutTransitionMillis_G("iBleedoutTransitionMillis:Camera", 500);
}   // namespace ns_init_iBleedoutTransitionMillis_G

// @f4 0x142ac4da0  game/ai/camera/PlayerCamera.cpp:90
namespace ns_init_iDialogueTransitionMillis_G {
// src: PC_PDB_2019 0x142ac4da0: iDialogueTransitionMillis_G. One definition, two functions: its dynamic initializer 0x142ac4da0 and its atexit
// destructor 0x142bef790.
SettingT<INISettingCollection> iDialogueTransitionMillis_G("iDialogueTransitionMillis:Camera", 500);
}   // namespace ns_init_iDialogueTransitionMillis_G

// @f4 0x142ac4e00  game/ai/camera/PlayerCamera.cpp:87
namespace ns_init_iHorseTransitionMillis_G {
// src: PC_PDB_2019 0x142ac4e00: iHorseTransitionMillis_G. One definition, two functions: its dynamic initializer 0x142ac4e00 and its atexit
// destructor 0x142bef7d0.
SettingT<INISettingCollection> iHorseTransitionMillis_G("iHorseTransitionMillis:Camera", 500);
}   // namespace ns_init_iHorseTransitionMillis_G

// @f4 0x142bef390
// src: PC_PDB_2019 0x142ac4640: bDisableAutoVanityMode_G. One definition, two functions: its dynamic initializer 0x142ac4640 and its atexit
// destructor 0x142bef390.
SettingT<INISettingCollection> bDisableAutoVanityMode_G("bDisableAutoVanityMode:Camera", false);

// @f4 0x142bef3d0
namespace ns_atexit_bForceAutoVanityMode_G {
// src: PC_PDB_2019 0x142ac46a0: bForceAutoVanityMode_G. One definition, two functions: its dynamic initializer 0x142ac46a0 and its atexit
// destructor 0x142bef3d0.
SettingT<INISettingCollection> bForceAutoVanityMode_G("bForceAutoVanityMode:Camera", false);
}   // namespace ns_atexit_bForceAutoVanityMode_G

// @f4 0x142bef410
// src: PC_PDB_2019 0x142ac4720: fCameraCasterBleedOutSize_G. One definition, two functions: its dynamic initializer 0x142ac4720 and its atexit
// destructor 0x142bef410.
SettingT<INISettingCollection> fCameraCasterBleedOutSize_G("fCameraCasterBleedOutSize:Camera", 17.0f);

// @f4 0x142bef450
// src: PC_PDB_2019 0x142ac4790: fCameraCasterDialogueSize_G. One definition, two functions: its dynamic initializer 0x142ac4790 and its atexit
// destructor 0x142bef450.
SettingT<INISettingCollection> fCameraCasterDialogueSize_G("fCameraCasterDialogueSize:Camera", 3.0f);

// @f4 0x142bef490
// src: PC_PDB_2019 0x142ac4800: fCameraCasterSize_G. One definition, two functions: its dynamic initializer 0x142ac4800 and its atexit
// destructor 0x142bef490.
SettingT<INISettingCollection> fCameraCasterSize_G("fCameraCasterSize:Camera", 15.0f);

// @f4 0x142bef4d0
// src: PC_PDB_2019 0x142ac4870: fCameraCasterTargetFurnitureSize_G. One definition, two functions: its dynamic initializer 0x142ac4870 and its atexit
// destructor 0x142bef4d0.
SettingT<INISettingCollection> fCameraCasterTargetFurnitureSize_G("fCameraCasterTargetFurnitureSize:Camera", 40.0f);

// @f4 0x142bef510
// src: PC_PDB_2019 0x142ac48e0: fCameraCasterTargetPASize_G. One definition, two functions: its dynamic initializer 0x142ac48e0 and its atexit
// destructor 0x142bef510.
SettingT<INISettingCollection> fCameraCasterTargetPASize_G("fCameraCasterTargetPASize:Camera", 15.0f);

// @f4 0x142bef550
// src: PC_PDB_2019 0x142ac4950: fCameraCasterTargetSize_G. One definition, two functions: its dynamic initializer 0x142ac4950 and its atexit
// destructor 0x142bef550.
SettingT<INISettingCollection> fCameraCasterTargetSize_G("fCameraCasterTargetSize:Camera", 8.0f);

// @f4 0x142bef590
// src: PC_PDB_2019 0x142ac49c0: fCharControllerCheckHeightOffset_G. One definition, two functions: its dynamic initializer 0x142ac49c0 and its atexit
// destructor 0x142bef590.
SettingT<INISettingCollection> fCharControllerCheckHeightOffset_G("fCharControllerCheckHeightOffset:Camera", 124.0f);

// @f4 0x142bef5d0
// src: PC_PDB_2019 0x142ac4a30: fDefaultEyeHeightSC. One definition, two functions: its dynamic initializer 0x142ac4a30 and its atexit
// destructor 0x142bef5d0.
SettingT<INISettingCollection> fDefaultEyeHeightSC("fDefaultEyeHeight:Camera", 120.0f);

// @f4 0x142bef610
// src: PC_PDB_2019 0x142ac4aa0: fHorseDismountYawCorrection. One definition, two functions: its dynamic initializer 0x142ac4aa0 and its atexit
// destructor 0x142bef610.
SettingT<INISettingCollection> fHorseDismountYawCorrection("fHorseDismountYawCorrection:Camera", 0.32f);

// @f4 0x142bef650
namespace ns_atexit_fLookingSpeed_G {
// src: PC_PDB_2019 0x142ac4b10: fLookingSpeed_G. One definition, two functions: its dynamic initializer 0x142ac4b10 and its atexit
// destructor 0x142bef650.
SettingT<INISettingCollection> fLookingSpeed_G("fLookingSpeed:Camera", 0.1f);
}   // namespace ns_atexit_fLookingSpeed_G

// @f4 0x142bef690
// src: PC_PDB_2019 0x142ac4bc0: fMinTimeInvisible_G. One definition, two functions: its dynamic initializer 0x142ac4bc0 and its atexit
// destructor 0x142bef690.
SettingT<INISettingCollection> fMinTimeInvisible_G("fMinTimeInvisible:Camera", 0.05f);

// @f4 0x142bef6d0
// src: PC_PDB_2019 0x142ac4c30: fPitchZeroBlendTime_G. One definition, two functions: its dynamic initializer 0x142ac4c30 and its atexit
// destructor 0x142bef6d0.
SettingT<INISettingCollection> fPitchZeroBlendTime_G("fPitchZeroBlendTime:Camera", 0.75f);

// @f4 0x142bef710
namespace ns_atexit_iAnimatedTransitionMillis_G {
// src: PC_PDB_2019 0x142ac4ce0: iAnimatedTransitionMillis_G. One definition, two functions: its dynamic initializer 0x142ac4ce0 and its atexit
// destructor 0x142bef710.
SettingT<INISettingCollection> iAnimatedTransitionMillis_G("iAnimatedTransitionMillis:Camera", 1000);
}   // namespace ns_atexit_iAnimatedTransitionMillis_G

// @f4 0x142bef750
namespace ns_atexit_iBleedoutTransitionMillis_G {
// src: PC_PDB_2019 0x142ac4d40: iBleedoutTransitionMillis_G. One definition, two functions: its dynamic initializer 0x142ac4d40 and its atexit
// destructor 0x142bef750.
SettingT<INISettingCollection> iBleedoutTransitionMillis_G("iBleedoutTransitionMillis:Camera", 500);
}   // namespace ns_atexit_iBleedoutTransitionMillis_G

// @f4 0x142bef790
// src: PC_PDB_2019 0x142ac4da0: iDialogueTransitionMillis_G. One definition, two functions: its dynamic initializer 0x142ac4da0 and its atexit
// destructor 0x142bef790.
SettingT<INISettingCollection> iDialogueTransitionMillis_G("iDialogueTransitionMillis:Camera", 500);

// @f4 0x142bef7d0
namespace ns_atexit_iHorseTransitionMillis_G {
// src: PC_PDB_2019 0x142ac4e00: iHorseTransitionMillis_G. One definition, two functions: its dynamic initializer 0x142ac4e00 and its atexit
// destructor 0x142bef7d0.
SettingT<INISettingCollection> iHorseTransitionMillis_G("iHorseTransitionMillis:Camera", 500);
}   // namespace ns_atexit_iHorseTransitionMillis_G
