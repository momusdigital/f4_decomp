#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include "types/NiNode.h"
#include "types/BaseExtraList.h"
#include "types/ControlMap.h"

class TESCameraState;
class BGSLoadFormBuffer;

template <>
class BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther);

    operator TESCameraState*() const { return pPtr; }
    TESCameraState* operator->() const { return pPtr; }

    TESCameraState* pPtr;   // 0x0
};

class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apBuffer, unsigned int auiSize, unsigned int auiCount);
    template <class T, class H>
    bool LoadFormID(BSPointerHandle<T, H>& arHandle);
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class TESCameraState {
public:
    virtual ~TESCameraState();
    virtual void Begin();
    virtual void End();
    virtual void Update(BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>& arpnextState);
    virtual void GetRotation(void* arRotation) const;
    virtual void GetTranslation(void* arTranslation) const;
    virtual void SaveGame(void* apSaveGameBuffer);
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);   // 0x78

    uint64_t uiUnk08;        // 0x8
    uint32_t m_uiRefCount;   // 0x10
    uint32_t uiUnk14;        // 0x14
    uint64_t uiUnk18;        // 0x18
    unsigned int uiId;       // 0x20

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
};

inline BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(const BSTSmartPointer& arOther)
    : pPtr(arOther.pPtr)
{
    if (arOther.pPtr) {
        arOther.pPtr->IncRef();
    }
}

typedef BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> TESCameraStatePtr;

class TESCamera {
public:
    virtual ~TESCamera();
    virtual void SetCameraRoot(NiNode* apRoot);
    virtual void SetEnabled(bool abEnabled);
    virtual void Update();

    void SetCameraState(TESCameraState* apState);

    uint8_t pad08[0x20];
    TESCameraStatePtr spCurrentState;   // 0x28
    uint8_t pad30[0x8];
};

template <>
class BSTSmallArrayHeapAllocator<104> {
public:
    uint32_t QAllocSize() const { return uiAllocSize & 0x7FFFFFFFu; }
    void* QBuffer() { return (uiAllocSize & 0x80000000u) ? buffer : pData; }

    uint32_t uiAllocSize;
    union {
        void* pData;
        uint8_t buffer[104];
    };
};

template <>
class BSTArray<TESCameraStatePtr, BSTSmallArrayHeapAllocator<104> >
    : public BSTSmallArrayHeapAllocator<104>, public BSTArrayBase {
public:
    template <class U>
    uint32_t Add(U aItem);

    uint32_t Add(const TESCameraStatePtr& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104> >(this), QAllocSize(), sizeof(TESCameraStatePtr));
        if (uiIndex != 0xFFFFFFFFu) {
            TESCameraStatePtr* pItem = static_cast<TESCameraStatePtr*>(QBuffer()) + uiIndex;
            if (pItem) {
                new (pItem) TESCameraStatePtr(arItem);
            }
        }
        return uiIndex;
    }
};

template <>
class BSTSmallArray<TESCameraStatePtr, 13> : public BSTArray<TESCameraStatePtr, BSTSmallArrayHeapAllocator<104> > {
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

namespace UserEvents {
    enum INPUT_CONTEXT_ID {
        kVATS = 10
    };
}


// the player singleton pointer
struct MountAccess {
    ActorHandle Actor_GetMountHandle() const;
};
struct PlayerPointer {
    operator Actor*() const { return pPlayer; }
    Actor* operator->() const { return pPlayer; }
    Actor* pPlayer;   // 0x0
};
extern PlayerPointer pPlayer_2;
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern SettingT<INISettingCollection> bDisableAutoVanityMode_G;

class PlayerCamera : public TESCamera {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

private:
    bool QCameraEquals(uint32_t auiState) const { return spCurrentState ? spCurrentState == CameraStatesA[auiState] : false; }
    bool IsInThirdPerson() const { return spCurrentState ? spCurrentState->uiId >= 8 : false; }
    void SetAllowAutoVanityMode(bool abAllow) {
        bAllowAutoVanityMode = abAllow && !bDisableAutoVanityMode_G.uValue.b;
    }

    uint8_t pad38[0x64 - 0x38];
    ActorHandle hCameraTarget;                                                             // 0x64
    BSTSmallArray<TESCameraStatePtr, 13> TempReturnStatesA;                                // 0x68
    TESCameraStatePtr CameraStatesA[13];                                                   // 0xe0
    uint8_t pad148[0x164 - 0x148];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCollisionIgnoredReference;   // 0x164
    float fWorldFOV;                                                                       // 0x168
    float f1stPersonFOV;                                                                   // 0x16c
    uint8_t pad170[0x198 - 0x170];
    float fTimeInPitchZero;                                                                // 0x198
    float fOriginalPitchToZero;                                                            // 0x19c
    uint32_t uiFurnitureCollisionGroup;                                                    // 0x1a0
    bool bAllowAutoVanityMode;                                                             // 0x1a4
    bool bBowZoomedIn;                                                                     // 0x1a5
    bool bFreeRotationReady;                                                               // 0x1a6
    bool bCameraPosBuffered;                                                               // 0x1a7
    bool bZeroOutPitch;                                                                    // 0x1a8
};

// src: PC_PDB_2019 0x14124dd50
void PlayerCamera::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    apLoadGameBuffer->LoadDataEndian(&bAllowAutoVanityMode, sizeof(bAllowAutoVanityMode), sizeof(bAllowAutoVanityMode));
    SetAllowAutoVanityMode(bAllowAutoVanityMode);
    apLoadGameBuffer->LoadDataEndian(&bFreeRotationReady, sizeof(bFreeRotationReady), sizeof(bFreeRotationReady));
    apLoadGameBuffer->LoadDataEndian(&fWorldFOV, sizeof(fWorldFOV), sizeof(fWorldFOV));
    apLoadGameBuffer->LoadDataEndian(&f1stPersonFOV, sizeof(f1stPersonFOV), sizeof(f1stPersonFOV));
    apLoadGameBuffer->LoadFormID(hCollisionIgnoredReference);
    apLoadGameBuffer->LoadDataEndian(&uiFurnitureCollisionGroup, sizeof(uiFurnitureCollisionGroup), sizeof(uiFurnitureCollisionGroup));

    CameraStatesA[0]->LoadGame(apLoadGameBuffer);
    CameraStatesA[8]->LoadGame(apLoadGameBuffer);
    CameraStatesA[1]->LoadGame(apLoadGameBuffer);
    CameraStatesA[2]->LoadGame(apLoadGameBuffer);
    CameraStatesA[3]->LoadGame(apLoadGameBuffer);
    CameraStatesA[4]->LoadGame(apLoadGameBuffer);
    CameraStatesA[9]->LoadGame(apLoadGameBuffer);
    CameraStatesA[6]->LoadGame(apLoadGameBuffer);
    CameraStatesA[10]->LoadGame(apLoadGameBuffer);
    CameraStatesA[5]->LoadGame(apLoadGameBuffer);
    CameraStatesA[11]->LoadGame(apLoadGameBuffer);
    CameraStatesA[7]->LoadGame(apLoadGameBuffer);
    CameraStatesA[12]->LoadGame(apLoadGameBuffer);

    uint32_t uistateID = 0;
    apLoadGameBuffer->LoadDataEndian(&uistateID, sizeof(uistateID), sizeof(uistateID));
    SetCameraState(CameraStatesA[uistateID]);

    uint32_t uinumTempStates = 0;
    apLoadGameBuffer->LoadDataEndian(&uinumTempStates, sizeof(uinumTempStates), sizeof(uinumTempStates));
    for (uint32_t i = 0; i < uinumTempStates; ++i) {
        apLoadGameBuffer->LoadDataEndian(&uistateID, sizeof(uistateID), sizeof(uistateID));
        TempReturnStatesA.Add(CameraStatesA[uistateID]);
    }

    apLoadGameBuffer->LoadDataEndian(&fTimeInPitchZero, sizeof(fTimeInPitchZero), sizeof(fTimeInPitchZero));
    apLoadGameBuffer->LoadDataEndian(&fOriginalPitchToZero, sizeof(fOriginalPitchToZero), sizeof(fOriginalPitchToZero));
    apLoadGameBuffer->LoadDataEndian(&bZeroOutPitch, sizeof(bZeroOutPitch), sizeof(bZeroOutPitch));

    if (uistateID == 1 && TempReturnStatesA.size == 0) {
        TempReturnStatesA.Add(CameraStatesA[0].pPtr);
    }

    if (spCurrentState && spCurrentState == CameraStatesA[3]) {
        BSTSingletonSDMBase_pinstanceS_ControlMap->PushInputContext(UserEvents::kVATS);
    }

    if (IsInThirdPerson()) {
        bool bFlag = (pPlayer_2->uiFlags >> 1) & 1;
        if (!bFlag && pPlayer_2->spExtraList.pPtr->HasType(0xa9)) {
            hCameraTarget = reinterpret_cast<const MountAccess*>(pPlayer_2.pPlayer)->Actor_GetMountHandle();
        }
    }
}
