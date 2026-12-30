// Functions of game/ai/ActivateChoiceListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "ENUM_FORM_ID.h"
#include "TESForm.h"
#include "Actor.h"
#include "types/BGSEntryPointFunctionDataActivateChoice.h"
#include "types/IMultiActivateUser.h"

// @f4 0x140832870  game/ai/ActivateChoiceListener.cpp:27
namespace ns_ActivateChoiceListener_UpdatePickRef {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    bool operator!=(const BSUntypedPointerHandle& arHandle) const { return m_uiHandle != arHandle.m_uiHandle; }

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;


template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    T* get() const { return m_pObject; }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (the smart pointer
    // stays in a register across later calls instead of being re-read from the stack); noalias makes callers here
    // assume the same.
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};



class TESBoundObject : public TESForm {
};


class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance() {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0) {
            delete pData;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};


class PlayerCharacter : public Actor {
public:
    Actor* GetActorDoingPlayerCommand();
    bool CloseEnoughForPlayerToActivate(const TESObjectREFR* apRef) const;
};

// The player (set at run time).
extern PlayerCharacter* pPlayer_2;


class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        ENTRY_POINT_0E = 0xE
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    void* GetData() { return (uiCapacityAndLocal & 0x80000000) != 0 ? &pLocalOrHeap : pLocalOrHeap; }

    uint32_t uiCapacityAndLocal;
    void* pLocalOrHeap;
    void* pLocal1;
    void* pLocal2;
    void* pLocal3;
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore {
public:
    void Free() {
        if (GetData()) {
            Deallocate();
            uiSize = 0;
        }
    }

    uint32_t uiSize;
};

struct PickRefUpdateEvent {
    ObjectRefHandle Handle;
    bool HasChanged;
    bool ActivateDistChange;
    bool ConnectionTypeChange;
};


class ActivateChoiceListener : public IMultiActivateUser {
public:
    virtual void UpdatePickRef(const PickRefUpdateEvent& arEvent);

    BSTSmallArray<BGSEntryPointFunctionDataActivateChoice*, 4> ActivateChoiceListA;
    float SkipDefaultChoice;
};

// src: PC_PDB_2019 0x140832870
void ActivateChoiceListener::UpdatePickRef(const PickRefUpdateEvent& arEvent)
{
    NiPointer<TESObjectREFR> sppickRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arEvent.Handle, sppickRef);
    if (sppickRef) {
        ActivateChoiceListA.Free();
        SkipDefaultChoice = 0.0f;
        Actor* pActor = pPlayer_2->GetActorDoingPlayerCommand();
        if (!pActor || pActor == sppickRef || pPlayer_2->CloseEnoughForPlayerToActivate(sppickRef)) {
            BGSObjectInstance pickRefInstance(sppickRef, nullptr);
            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_0E, pPlayer_2, &pickRefInstance,
                                            &ActivateChoiceListA, sppickRef.get(), &SkipDefaultChoice);
        }
    }
}
}   // namespace ns_ActivateChoiceListener_UpdatePickRef
