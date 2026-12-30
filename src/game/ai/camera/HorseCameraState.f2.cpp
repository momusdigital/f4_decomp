// Functions of game/ai/camera/HorseCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdlib>
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "fields/HorseCameraState.h"
#include "types/ButtonEvent.h"

// @f4 0x141247800  game/ai/camera/HorseCameraState.cpp:187
namespace ns_HorseCameraState_HandleEvent {
extern "C" void BSFixedString_ctor_char(void* str, const char* text);
extern "C" void atexit_atonexit(void* cleanup);
extern "C" void ThirdPersonState_HandleEvent(void* state, const void* event);

extern uint8_t UserEvents_QTogglePOV_TogglePOVStr[];
extern uint32_t UserEvents_QTogglePOV_local_static_guard;
extern uint8_t atexit_UserEvents_QTogglePOV_TogglePOVStr;
extern uint64_t NiPoint2_ZERO;
extern const char str_TogglePOV[];

struct IDEvent
{
    virtual void unk00() = 0;
    virtual void HasIDCode() = 0;
    virtual uint64_t* GetName() = 0;
};


struct ThirdPersonState
{
    virtual void HandleEvent(const ButtonEvent* event);
    uint8_t pad08[0xb8];
    uint64_t mountHandle;
    float lastHorseHeading;
    bool atMaxHorseAngle;
};

struct HorseCameraState : ThirdPersonState
{
    virtual void HandleEvent(const ButtonEvent* apEvent);
};

// src: PC_PDB_2019 0x141247800
void HorseCameraState::HandleEvent(const ButtonEvent* apEvent)
{
    if (*(uint8_t*)((uint8_t*)this + 0x12e) != 0)
    {
        uint32_t flags = UserEvents_QTogglePOV_local_static_guard;
        if ((flags & 1) == 0)
        {
            flags |= 1;
            UserEvents_QTogglePOV_local_static_guard = flags;
            BSFixedString_ctor_char(UserEvents_QTogglePOV_TogglePOVStr, str_TogglePOV);
            atexit_atonexit(&atexit_UserEvents_QTogglePOV_TogglePOVStr);
        }

        uint64_t* eventName = ((IDEvent*)apEvent)->GetName();
        if (*eventName == *(uint64_t*)UserEvents_QTogglePOV_TogglePOVStr)
        {
            if (((fields::HorseCameraState *)apEvent)->AnimationRotation_m_fW == 0.0f &&
                ((fields::HorseCameraState *)apEvent)->AnimationRotation_m_fX >= 0.0f)
            {
                *(uint64_t*)((uint8_t*)this + 0xc0) = NiPoint2_ZERO;
                *(uint32_t*)((uint8_t*)apEvent + 0x24) = 2;
                return;
            }
        }
    }

    ThirdPersonState_HandleEvent(this, apEvent);
}
}   // namespace ns_HorseCameraState_HandleEvent

// @f4 0x141247c60  game/ai/camera/HorseCameraState.cpp:165
namespace ns_HorseCameraState_HandleLookInput {


// src: PC_PDB_2019 (NiPoint2, 8 bytes)
class NiPoint2
{
public:
    NiPoint2 operator*(const float& arScalar) const
    {
        const float afScalar = arScalar;
        NiPoint2 kResult;
        kResult.x = x * afScalar;
        kResult.y = y * afScalar;
        return kResult;
    }
    NiPoint2& operator+=(const NiPoint2& arOther)
    {
        x += arOther.x;
        y += arOther.y;
        return *this;
    }
    NiPoint2& operator*=(float afScalar)
    {
        x *= afScalar;
        y *= afScalar;
        return *this;
    }

    float x;
    float y;
};

// The form part of an actor (0x20 bytes) ahead of its reference count.
class TESFormBase
{
public:
    virtual ~TESFormBase();

    char cData08[0x20 - 0x08];
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESFormBase, public BSHandleRefObject
{
public:
    float GetLooking() const throw();
};

// src: PC_PDB_2019 (PlayerCamera)
class PlayerCamera
{
public:
    bool GetCameraTarget(NiPointer<Actor>& arspTarget) const throw();
};

extern float fFreeRotationSpeed_G_uValue_str;   // the look input scale
extern float appTimer_fRealTimeDelta;   // the look sensitivity
extern float fHorseMaxUpwardPitch_uValue_str;   // the highest pitch, in degrees
extern float DEG_TO_RAD_HorseCameraState;   // DEG_TO_RAD

// src: PC_PDB_2019 (HorseCameraState, 328 bytes, over ThirdPersonState: the camera at 0x18, the free rotation at
// 0xc0 and the pitch zoom offset at 0x100 belong to the base states)
class HorseCameraState
{
public:
    virtual ~HorseCameraState();

protected:
    virtual void HandleLookInput(const NiPoint2& arInput);

public:
    char cData08[0x18 - 0x08];
    PlayerCamera* pCamera;        // 0x18
    char cData20[0xc0 - 0x20];
    NiPoint2 kFreeRotation;       // 0xc0
    char cDataC8[0x100 - 0xc8];
    float fPitchZoomOffset;       // 0x100
};

// Turns the look input into camera rotation; the pitch follows the rider's look angle, clamped, and looking down
// moves the camera back.
// src: PC_PDB_2019 0x141247c60
void HorseCameraState::HandleLookInput(const NiPoint2& arInput)
{
    NiPointer<Actor> spTarget;
    if (pCamera->GetCameraTarget(spTarget))
    {
        NiPoint2 kScaled = arInput;
        NiPoint2 kInput = kScaled *= fFreeRotationSpeed_G_uValue_str;
        kFreeRotation += kInput * appTimer_fRealTimeDelta;
        kFreeRotation.y = -spTarget->GetLooking();
        const float fMaxPitch = DEG_TO_RAD_HorseCameraState * fHorseMaxUpwardPitch_uValue_str;
        if (kFreeRotation.y > fMaxPitch)
            kFreeRotation.y = fMaxPitch;
        else if (kFreeRotation.y < -1.5707964f)
            kFreeRotation.y = -1.5707964f;
        if (kFreeRotation.y < 0.0f)
            fPitchZoomOffset = kFreeRotation.y * -0.63661975f * 100.0f;
    }
}
}   // namespace ns_HorseCameraState_HandleLookInput
