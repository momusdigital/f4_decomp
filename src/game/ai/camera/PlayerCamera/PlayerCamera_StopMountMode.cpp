#include "f4_common.h"
#include "Actor.h"
#include "Setting.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "types/BSInputEventReceiver.h"
#include "types/UserEventEnabledEvent.h"
#include "types/OtherEventEnabledEvent.h"
#include "types/NiNode.h"
#include "types/BaseExtraList.h"


struct IdleInputEvent;

template <class T, template <class> class Op>
class BSTSingletonSDMBase {
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer {
};

template <class T, template <class> class Op = BSTSingletonSDMOpStaticBuffer>
class BSTSingletonSDM : public BSTSingletonSDMBase<T, Op> {
};

class TESCameraState;

template <>
class BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer() : pPtr(NULL) {}
    BSTSmartPointer(TESCameraState* p);
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) { Acquire(); }
    ~BSTSmartPointer() { Release(); }

    operator TESCameraState*() const { return pPtr; }
    TESCameraState* operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer& other) const { return pPtr == other.pPtr; }
    bool operator==(TESCameraState* p) const { return pPtr == p; }
    bool operator!=(TESCameraState* p) const { return pPtr != p; }

    TESCameraState* pPtr;

private:
    void Acquire();
    void Release();
};

class TESCameraState {
public:
    virtual ~TESCameraState();
    uint64_t unk08;
    uint32_t m_uiRefCount;
    uint32_t pad14;

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int DecRef() { return static_cast<unsigned int>(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount))); }
};

inline BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(TESCameraState* p) : pPtr(p) {
    if (p) {
        p->IncRef();
    }
}

inline void BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::Acquire() {
    if (pPtr) {
        pPtr->IncRef();
    }
}

inline void BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::Release() {
    TESCameraState* p = pPtr;
    if (p && p->DecRef() == 0) {
        delete p;
    }
}

class TESCamera {
public:
    virtual ~TESCamera();
    virtual void SetCameraRoot(NiNode* apRoot);
    virtual void SetEnabled(bool abEnabled);
    virtual void Update();

protected:
    void SetState(TESCameraState* apNewState);
public:

    uint8_t pad08[0x20];
    BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> spCurrentState;
    uint8_t pad30[0x8];
};

template <>
class BSTSmallArrayHeapAllocator<104> {
public:
    void* QBuffer() { return (uiAllocSize & 0x80000000u) ? buffer : pData; }
    const void* QBuffer() const { return (uiAllocSize & 0x80000000u) ? buffer : pData; }

    uint32_t uiAllocSize;
    union {
        void* pData;
        uint8_t buffer[104];
    };
};

template <>
class BSTSmallArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, 13>
    : public BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104> > {
public:
    typedef BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> Elem;
    Elem& operator[](uint32_t i) { return reinterpret_cast<Elem*>(QBuffer())[i]; }
    const Elem& operator[](uint32_t i) const { return reinterpret_cast<const Elem*>(QBuffer())[i]; }
    uint32_t QSize() const { return size; }
};

struct NiPoint2 {
    NiPoint2() {}
    NiPoint2(float ax, float ay) : x(ax), y(ay) {}
    float x;
    float y;
};

class ThirdPersonState : public TESCameraState {
public:
    uint8_t pad18[0xc0 - 0x18];
    NiPoint2 fFreeRotation;
};

class HorseCameraState : public ThirdPersonState {
public:
    void SetMount(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMount);
};

class PlayerCameraTransitionState : public TESCameraState {
public:
    enum InterpolationType {
        kInterp_0 = 0
    };
    void SetTargets(
        const BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>& spFrom,
        const BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>& spTo,
        unsigned int uiTimeMillis,
        InterpolationType eInterp);
};


template <class T, class HM>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* pObj);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* pLock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* pLock);

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& lock) : pLock(&lock) { BSReadWriteLock_LockForRead(pLock); }
    ~BSAutoReadLock() { if (pLock) BSReadWriteLock_UnlockRead(pLock); }
private:
    BSReadWriteLock* pLock;
};


class ExtraDataList {
public:
    uint32_t m_uiRefCount;
    BaseExtraList base;
    BSReadWriteLock lock;

    bool HasType(uint8_t type) const {
        BSAutoReadLock autoLock(const_cast<BSReadWriteLock&>(lock));
        return base.HasExtra(type);
    }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
ActorHandle* Actor_GetMountHandle(const Actor* pActor, ActorHandle* pOut);
void HorseCameraState_SetMount(HorseCameraState* pState, const ActorHandle* pHandle);

// the player singleton pointer
struct PlayerPointer {
    operator Actor*() const { return pPlayer; }
    Actor* operator->() const { return pPlayer; }
    Actor* pPlayer;   // 0x0
};
extern PlayerPointer pPlayer_2;
extern uint32_t hPlayer_2;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern SettingT<INISettingCollection> bDisableAutoVanityMode_G;
extern SettingT<INISettingCollection> iHorseTransitionMillis_G;
extern SettingT<INISettingCollection> fHorseDismountYawCorrection;

class PlayerCamera;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

class PlayerCamera
    : public TESCamera,
      public BSInputEventReceiver,
      public BSTEventSink<IdleInputEvent>,
      public BSTEventSink<UserEventEnabledEvent>,
      public BSTEventSink<OtherEventEnabledEvent>,
      public BSTSingletonSDM<PlayerCamera> {
public:
    void StopMountMode();

private:
    TESCameraState* PopState();
    void SetAllowAutoVanityMode(bool abAllow) {
        bAllowAutoVanityMode = abAllow && !bDisableAutoVanityMode_G.uValue.b;
    }

    uint32_t pad60;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;
    BSTSmallArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, 13> TempReturnStatesA;
    BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> CameraStatesA[13];
    uint8_t pad148[0x1a4 - 0x148];
    bool bAllowAutoVanityMode;
    uint8_t pad1a5[0x1b0 - 0x1a5];
};

inline ActorHandle GetActorHandle(Actor* pActor) {
    if ((pActor->BSHandleRefObject::GetRefCount() & 0x3ff) == 0) {
        ActorHandle h;
        h.iBits = BSUntypedPointerHandle_21_5_hNull;
        return h;
    }
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(pActor);
}

// src: PC_PDB_2019 0x14124b860
void PlayerCamera::StopMountMode() {
    uint32_t count = TempReturnStatesA.QSize();
    TESCameraState* pHorseState = CameraStatesA[10];
    uint32_t uiMountStateIndex = 0xFFFFFFFF;
    for (uint32_t i = 0; i < count && uiMountStateIndex == 0xFFFFFFFF; ++i) {
        if (TempReturnStatesA[i] == pHorseState) {
            uiMountStateIndex = i;
        }
    }

    if (uiMountStateIndex != 0xFFFFFFFF) {
        for (;;) {
            if (spCurrentState == CameraStatesA[1]) {
                if (spCurrentState) {
                    bool bFlag = (pPlayer_2->uiFlags >> 1) & 1;
                    if (!bFlag && pPlayer_2->spExtraList.pPtr->HasType(0xa9)) {
                        ActorHandle hMount;
                        if (hCameraTarget.iBits == Actor_GetMountHandle(pPlayer_2, &hMount)->iBits) {
                            hCameraTarget.iBits = hPlayer_2;
                        }
                    }
                    SetState(PopState());
                }
            } else if (spCurrentState == CameraStatesA[6]) {
                if (spCurrentState) {
                    SetState(PopState());
                    BSTSingletonSDMBase_pinstanceS_PlayerCamera->SetAllowAutoVanityMode(true);
                }
            } else {
                break;
            }
        }
        pHorseState = CameraStatesA[10];
    }

    if (!spCurrentState || spCurrentState != pHorseState) {
        return;
    }

    BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> spLastSaved(PopState());
    if (pPlayer_2) {
        hCameraTarget = GetActorHandle(pPlayer_2);
    }

    TESCameraState* pThird = CameraStatesA[8];
    if (spLastSaved.pPtr == pThird) {
        static_cast<ThirdPersonState*>(pThird)->fFreeRotation = NiPoint2(fHorseDismountYawCorrection.uValue.f, 0.0f);
    }

    if (pPlayer_2->nKnockState == 0) {
        PlayerCameraTransitionState* pTrans = static_cast<PlayerCameraTransitionState*>(CameraStatesA[5].pPtr);
        pTrans->SetTargets(spCurrentState, spLastSaved, static_cast<unsigned int>(iHorseTransitionMillis_G.uValue.i), PlayerCameraTransitionState::kInterp_0);
        SetState(pTrans);
    } else {
        SetState(pThird);
    }
    {
        ActorHandle hNull;
        hNull.iBits = BSUntypedPointerHandle_21_5_hNull;
        HorseCameraState_SetMount(static_cast<HorseCameraState*>(CameraStatesA[10].pPtr), &hNull);
    }
}
