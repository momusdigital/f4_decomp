// Functions of game/ai/camera/PlayerCameraTransitionState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <float.h>
#include "shared/RefCounted.h"
#include "shared/TESCamera.h"
#include "NiPoint3.h"

// @f4 0x1412504e0  game/ai/camera/PlayerCameraTransitionState.cpp:22
namespace ns_PlayerCameraTransitionState_SetTargets {
// src: PC_PDB_2019 0x1412504e0

struct BSTSmartPointerIntrusiveRefCount {};

class TESCameraState {
public:
    void** vtbl;            // +0
    char pad08[8];          // +8
    volatile long refCount; // +0x10
};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr; // +0

    BSTSmartPointer() throw() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& o) throw() : ptr(o.ptr)
    {
        if (o.ptr) _InterlockedIncrement(&(o.ptr)->refCount);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& o) throw()
    {
        T* p = o.ptr;
        T* old = ptr;
        if (p != old)
        {
            if (p) _InterlockedIncrement(&(p)->refCount);
            ptr = p;
            if (old && _InterlockedDecrement(&(old)->refCount) == 0)
                ((void (**)(void*, int))*(void***)old)[0](old, 1);
        }
        return *this;
    }
    ~BSTSmartPointer() throw() {}
    operator bool() const throw() { return ptr != 0; }
};

class PlayerCameraTransitionState {
public:
    enum InterpolationType { INTERP_LINEAR = 0 };

    char pad00[0x28];                          // +0x00
    unsigned __int64 uiStartTime;              // +0x28
    unsigned int uiDuration;                   // +0x30
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> spStartState; // +0x38
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> spEndState;   // +0x40
    InterpolationType eInterpolation;          // +0x48
    bool bUpdateStartState;                    // +0x4c
    bool bUpdateEndState;                      // +0x4d

    void SetTargets(const BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>& arStartState,
                    const BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>& arEndState,
                    unsigned int auiDuration, InterpolationType aeInterpType);
};

void PlayerCameraTransitionState::SetTargets(
    const BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>& arStartState,
    const BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>& arEndState,
    unsigned int auiDuration, InterpolationType aeInterpType)
{
    if (!arStartState || !arEndState)
    {
        bUpdateStartState = false;
        bUpdateEndState = false;
        return;
    }

    spStartState = arStartState;
    spEndState = arEndState;

    uiDuration = auiDuration;
    eInterpolation = aeInterpType;
    bUpdateStartState = false;
    bUpdateEndState = false;
}
}   // namespace ns_PlayerCameraTransitionState_SetTargets

// @f4 0x1412505b0  game/ai/camera/PlayerCameraTransitionState.cpp:44
namespace ns_PlayerCameraTransitionState_GetRotation {
uint64_t TESCamera_GetCameraRoot(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};
uint64_t NiQuaternion_FromRotation(uint64_t, uint64_t);

extern uint32_t NiQuaternion_IDENTITY;
extern uint32_t NiQuaternion_IDENTITY_m_fX;
extern uint32_t NiQuaternion_IDENTITY_m_fY;
extern uint32_t NiQuaternion_IDENTITY_m_fZ;

uint64_t PlayerCameraTransitionState_GetRotation(uint64_t self, uint64_t arRotation)
{
    uint64_t spcameraRoot;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    spcameraRoot = 0;
    const uint64_t callResult271 = TESCamera_GetCameraRoot(value61, reinterpret_cast<uintptr_t>(&spcameraRoot));
    if (!(static_cast<uint8_t>(callResult271) == 0)) {
        const uint64_t value361 = spcameraRoot;
        const uint64_t callResult481 = NiQuaternion_FromRotation(arRotation, (value361 + 0x70));
        const uint64_t value901 = spcameraRoot;
        if (!(value901 == 0)) {
            const uint32_t atomicValue1001 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value901)->value));
            if (!(atomicValue1001 != 0)) {
                const uint64_t value1061 = *reinterpret_cast<const uint64_t*>(value901);
                const uint64_t callResult1091 = reinterpret_cast<NiRefObject*>(value901)->DeleteThis();
                return callResult1091;
            } else {
                return callResult481;
            }
        } else {
            return callResult481;
        }
    } else {
        const uint32_t value551 = NiQuaternion_IDENTITY;
        *reinterpret_cast<uint32_t*>(arRotation) = value551;
        const uint32_t value631 = NiQuaternion_IDENTITY_m_fX;
        *reinterpret_cast<uint32_t*>(arRotation + 0x4) = value631;
        const uint32_t value721 = NiQuaternion_IDENTITY_m_fY;
        *reinterpret_cast<uint32_t*>(arRotation + 0x8) = value721;
        const uint32_t value811 = NiQuaternion_IDENTITY_m_fZ;
        *reinterpret_cast<uint32_t*>(arRotation + 0xc) = value811;
        const uint64_t value901 = spcameraRoot;
        if (!(value901 == 0)) {
            const uint32_t atomicValue1001 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value901)->value));
            if (!(atomicValue1001 != 0)) {
                const uint64_t value1061 = *reinterpret_cast<const uint64_t*>(value901);
                const uint64_t callResult1091 = reinterpret_cast<NiRefObject*>(value901)->DeleteThis();
                return callResult1091;
            } else {
                return static_cast<uint64_t>(value811);
            }
        } else {
            return static_cast<uint64_t>(value811);
        }
    }
}
}   // namespace ns_PlayerCameraTransitionState_GetRotation

// @f4 0x141250630  game/ai/camera/PlayerCameraTransitionState.cpp:55
namespace ns_PlayerCameraTransitionState_GetTranslation {
extern "C" bool TESCamera_GetCameraRoot(void* self, void** out);
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;


struct PlayerCameraTransitionState {
    uint8_t unk00[0x18];
    void* rCamera;
};

extern "C" void PlayerCameraTransitionState_GetTranslation(const PlayerCameraTransitionState* self, NiPoint3& arTranslation)
{
    void* spcameraRoot = nullptr;
    bool ok = TESCamera_GetCameraRoot(self->rCamera, &spcameraRoot);
    void* rc = spcameraRoot;
    if (ok) {
        arTranslation.x = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rc) + 0xa0);
        arTranslation.y = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rc) + 0xa4);
        arTranslation.z = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rc) + 0xa8);
    } else {
        arTranslation.x = NiPoint3_ZERO;
        arTranslation.y = NiPoint3_ZERO_y;
        arTranslation.z = NiPoint3_ZERO_z;
    }
    if (rc != nullptr) {
        RefCounted* r = reinterpret_cast<RefCounted*>(rc);
        long count40 = _InterlockedDecrement(&r->refCount);
        if (count40 == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace ns_PlayerCameraTransitionState_GetTranslation

// @f4 0x141250990  game/ai/camera/PlayerCameraTransitionState.cpp:37
namespace ns_PlayerCameraTransitionState_Begin {
// Begins the transition: the value at +0x28 takes the value of a global time.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern uint64_t appTimer_uiLastTime;   // a global time


// src: RTTI (TESCameraState); camera after CommonLibF4 TESCamera.h
class TESCameraState
{
public:
    virtual ~TESCameraState();

    unsigned char unknown008[0x10];
    TESCamera* camera;   // 018
};

// src: RTTI (PlayerCameraTransitionState)
class PlayerCameraTransitionState : public TESCameraState
{
public:
    void Begin();   // PlayerCameraTransitionState's Begin (src: CommonLibF4 TESCamera.h, slot 09)

    unsigned char unknown020[0x8];
    uint64_t uiStartTime;   // 028
};

void PlayerCameraTransitionState::Begin()
{
    uiStartTime = appTimer_uiLastTime;
}
}   // namespace ns_PlayerCameraTransitionState_Begin
