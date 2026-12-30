// Functions of game/ai/camera/HorseCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include <math.h>
#include "types/PlayerCamera.h"
#include "shared/NiQuaternion.h"

// @f4 0x141247db0  game/ai/camera/HorseCameraState.cpp:107
bool Actor_QSupportsMountDirectControl(Actor* apActor);
float Actor_GetDesiredSpeed(Actor* apActor);
struct BSHandleEntry
{
    BSHandleRefObject* pObject;
    uint32_t uiHandleBits;
    uint32_t uiPad;
};

class HandleManager
{
public:
    static BSHandleEntry* GetEntries();
    static void LockForRead();
    static void UnlockRead();
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiBits = arHandle.iBits;
        if (uiBits == 0)
        {
            arSmartPointer = 0;
            return false;
        }
        uint32_t uiIndex = uiBits & 0x1FFFFFu;
        uint32_t uiAge = uiBits & 0x3E00000u;
        Manager::LockForRead();
        BSHandleEntry& rEntry = Manager::GetEntries()[uiIndex];
        T* pFound = 0;
        if ((rEntry.uiHandleBits & 0x4000000u) != 0 &&
            (rEntry.uiHandleBits & 0x3E00000u) == uiAge &&
            rEntry.pObject != 0)
        {
            uint32_t uiRefIndex = (rEntry.pObject->m_uiRefCount >> 11) & 0x1FFFFFu;
            if (uiRefIndex == uiIndex)
            {
                pFound = static_cast<T*>(static_cast<TESObjectREFR*>(rEntry.pObject));
            }
        }
        arSmartPointer = pFound;
        Manager::UnlockRead();
        return arSmartPointer != 0;
    }
};
template bool BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<Actor>& arSmartPointer);

void BSWrap(float& arValue, float afMin, float afMax);
extern float g_fHorseMaxAngleSetting;
static const float fHorseMaxAngleRadsC = g_fHorseMaxAngleSetting;
static inline float GetHeading(Actor* apActor)
{
    return ((float (*)(Actor*))(*(void***)apActor)[0x638 / 8])(apActor);
}
class TESCameraState
{
public:
    virtual ~TESCameraState() {}
    bool bEnabled;
    unsigned int unk0C;
    unsigned int uiRefCount;
    unsigned int unk14;
    PlayerCamera* pCamera;
    unsigned int eState;
    unsigned int unk24;
};
class ThirdPersonState : public TESCameraState
{
public:
    NiQuaternion rotation;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unkA0;
    unsigned __int64 unkA8;
    unsigned __int64 unkB0;
    unsigned __int64 unkB8;
    float fHeadingOffset;
    float fLookingAngle;
    unsigned __int64 AnimatedBoneName_pData;
    unsigned __int64 p3rdPersonCameraObj;
    unsigned __int64 p3rdPersonFOVControl;
    unsigned __int64 spAnimatedBone_m_pObject;
    unsigned __int64 unkE8;
    unsigned __int64 unkF0;
    unsigned __int64 unkF8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
};
class HorseCameraState : public ThirdPersonState
{
protected:
    virtual void UpdateRotation();
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMount;
    float fLastHorseHeading;
    bool bAtMaxHorseAngle;
};
static const float kPi = 3.1415927f;
static const float kTwoPi = 6.2831855f;
// src: PC_PDB_2019 0x141247db0
void HorseCameraState::UpdateRotation()
{
    NiPointer<Actor> sptarget;
    NiPointer<Actor> spmount;
    if (!pCamera->GetCameraTarget(sptarget))
        return;
    if (!BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hMount, spmount))
        return;
    float fHeading = GetHeading(spmount);
    if (Actor_GetDesiredSpeed(spmount) != 0.0f && Actor_QSupportsMountDirectControl(spmount)) {
        float fDelta = fLastHorseHeading - fHeading;
        if (fDelta > kPi)
            fDelta = fmodf(fDelta - -kPi, kTwoPi) - kPi;
        else if (fDelta < -kPi)
            fDelta = fmodf(fDelta - -kPi, kTwoPi) + kPi;
        fHeadingOffset += fDelta;
        if (fabsf(fHeadingOffset) > fHorseMaxAngleRadsC && fDelta == 0.0f) {
            const float fMinAngle = -fHorseMaxAngleRadsC;
            if (fHeadingOffset > fHorseMaxAngleRadsC)
                fHeadingOffset = fHorseMaxAngleRadsC;
            else if (fHeadingOffset < fMinAngle)
                fHeadingOffset = fMinAngle;
        }
        rotation.FromEulerAnglesXYZ(-fLookingAngle, 0.0f, fHeading + fHeadingOffset);
        if (fabsf(fHeadingOffset) > fHorseMaxAngleRadsC) {
            const float fMinAngle = -fHorseMaxAngleRadsC;
            if (fHeadingOffset > fHorseMaxAngleRadsC)
                fHeadingOffset = fHorseMaxAngleRadsC;
            else if (fHeadingOffset < fMinAngle)
                fHeadingOffset = fMinAngle;
            bAtMaxHorseAngle = true;
        } else {
            bAtMaxHorseAngle = false;
        }
        fLastHorseHeading = fHeading;
    } else {
        BSWrap(fHeadingOffset, -kPi, kPi);
        rotation.FromEulerAnglesXYZ(-fLookingAngle, 0.0f, fHeading + fHeadingOffset);
    }
}
