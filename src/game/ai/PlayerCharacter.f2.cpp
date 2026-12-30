// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "BSTArray.h"
#include "ActorState.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <type_traits>
#include "Actor.h"
#include "NiPoint3A.h"
#include <string.h>
#include "NiAVObject.h"
#include "BSTSingletonImplicit.h"
#include "OBJ_REFR.h"
#include "shared/HandleManager.h"
#include "shared/TESObjectWEAP.h"
#include "shared/XPChangeData.h"
#include "shared/BGSEquipIndex.h"
#include "BSTEventSink.h"
#include "shared/NiColor.h"
#include "shared/NiColorA.h"
#include "fields/PlayerCharacter.h"
#include "types/MenuTopicManager.h"
#include "types/bhkCharacterController.h"
#include "types/BGSMessage.h"
#include "types/UI.h"
#include "types/BGSScene.h"
#include "types/MapMarkerData.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/TESObjectCELL.h"
#include "types/BGSEntryPoint.h"

// @f4 0x140e9ea70  game/ai/PlayerCharacter.cpp:14029
namespace ns_PlayerCharacter_UpdateISM {
// addr: 0x140e9ea70
// src: PC_PDB_2019 0x140e9ea70
// src: public symbol name, PC_PDB_2019 0x140e9ea70

struct TESImageSpaceModifier;

// ImageSpaceModifierInstanceForm
struct LocalImageSpaceModifierInstanceForm
{
    char pad00[0x10];
    float strength;
};

// Trigger
LocalImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm_Trigger(TESImageSpaceModifier* aModifier, float aValue, void* aTarget);

// Stop
void ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(TESImageSpaceModifier* aModifier);

// FormatTextBuffer
int BSsprintf_char_uint64(char* aBuffer, unsigned __int64 aBufferSize, const char* aFormat, ...);

// Look up image space modifier by editor id
TESImageSpaceModifier* TESForm_GetFormByEditorID_char(char* aEditorID);

// PlayerCharacter
struct PlayerCharacter
{
    char pad00[0x780];
    BSTArrayHeapAllocator modifierStorage;
    BSTArrayBase modifierCount;
    BSTArrayHeapAllocator instanceStorage;
    BSTArrayBase instanceCount;
    void UpdateISM(unsigned short aIndex, float afValue);
};

// PlayerCharacter::UpdateISM
void PlayerCharacter::UpdateISM(unsigned short aIndex, float afValue)
{
    if (aIndex >= modifierCount.size)
        return;

    if (((TESImageSpaceModifier**)modifierStorage.data)[aIndex] == 0 && afValue != 0.0f) {
        char ismFormID[0x20];
        BSsprintf_char_uint64(ismFormID, 0x20, "Animation_%02u", aIndex);
        TESImageSpaceModifier** slot = (TESImageSpaceModifier**)modifierStorage.data;
        slot[aIndex] = TESForm_GetFormByEditorID_char(ismFormID);
    }

    LocalImageSpaceModifierInstanceForm** instances = (LocalImageSpaceModifierInstanceForm**)instanceStorage.data;
    LocalImageSpaceModifierInstanceForm* instance = instances[aIndex];
    if (instance == 0) {
        TESImageSpaceModifier** modifiers = (TESImageSpaceModifier**)modifierStorage.data;
        if (((void**)modifierStorage.data)[aIndex] == instance || afValue == 0.0f)
            return;
        instances[aIndex] = ImageSpaceModifierInstanceForm_Trigger(modifiers[aIndex], afValue, 0);
    } else {
        instance->strength = afValue;
        if (afValue == 0.0f) {
            ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(((TESImageSpaceModifier**)modifierStorage.data)[aIndex]);
            ((LocalImageSpaceModifierInstanceForm**)instanceStorage.data)[aIndex] = 0;
        }
    }
}
}   // namespace ns_PlayerCharacter_UpdateISM

// @f4 0x140ea1ca0  game/ai/PlayerCharacter.cpp:6557
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" uint16_t Actor_GetLevel(void* self);
extern "C" float GamePlayFormulas_GetRequiredExperiencePoints(uint32_t index);
extern "C" void PlayerCharacter_BeginLevelUp(void* self);
extern "C" void PlayerCharacter_FinishLevelUp(void* self);

struct Cls {
    uint8_t unk00[0x58];
    void* unk58;
};

extern "C" bool PlayerCharacter_UpdateLevel(Cls* self)
{
    void* obj = BSTSingletonImplicit_ActorValue_QInstance();
    void** vtbl = *reinterpret_cast<void***>(&self->unk58);
    float f = reinterpret_cast<float(*)(void*, void*)>(vtbl[1])(&self->unk58, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xd0));
    uint16_t idx = Actor_GetLevel(self);
    float limit = GamePlayFormulas_GetRequiredExperiencePoints(static_cast<uint32_t>(idx) + 1);
    bool result = f >= limit;
    if (result) {
        for (;;) {
            PlayerCharacter_BeginLevelUp(self);
            void* obj2 = BSTSingletonImplicit_ActorValue_QInstance();
            void** vtbl2 = *reinterpret_cast<void***>(&self->unk58);
            float f2 = reinterpret_cast<float(*)(void*, void*)>(vtbl2[1])(&self->unk58, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj2) + 0xd0));
            uint16_t idx2 = Actor_GetLevel(self);
            float limit2 = GamePlayFormulas_GetRequiredExperiencePoints(static_cast<uint32_t>(idx2) + 1);
            if (f2 < limit2) {
                break;
            }
        }
        PlayerCharacter_FinishLevelUp(self);
    }
    return result;
}

// @f4 0x140ea2360  game/ai/PlayerCharacter.cpp:11457
#pragma push_macro("F4_PSLOT")
#pragma push_macro("F4_SSLOT")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_StartDialogueRotation {
#define NIPOINT3_SPECIAL_MEMBERS

// ---- callees ----------------------------------------------------------------
void MenuTopicManager_ResetLookTimer(void* pMenuTopicManager);
void* MenuTopicManager_GetActorIsInDialogue(void* pMenuTopicManager);
float Actor_GetLooking(void* pActor);
bool Actor_IsPointInAimCone(void* pActor, NiPoint3A* pkLocation, float fAngle);
float NiPoint3_GetZAngleFromVector(NiPoint3* pkVector);
float asinf_2(float fValue);   // arc sine

// ---- data -------------------------------------------------------------------

extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;   // MenuTopicManager::pinstanceS
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;       // TESObjectREFR::pPlayerRefr
extern TESObjectREFR* pPlayer_2;       // pPlayer.m_pObject
extern bool bPlayDialogueRotationsS_uValue_str;                 // bPlayDialogueRotations
extern const float fDialogueRotationSecs_uValue_str;          // fDialogueRotationSecs
extern const float fDialogueRotationPitchOffset_uValue_str;          // fDialogueRotationPitchOffset
extern const float fDialogueRotationPitchOffsetFurniture_uValue_str;          // fDialogueRotationPitchOffsetFurniture
extern const float DEG_180_PlayerCharacter;          // DEG_180
extern const float DEG_360_PlayerCharacter;          // DEG_360
extern const float DEG_45_PlayerCharacter;          // DEG_45
extern const __m128 DirectX_g_XMInfinity;         // g_XMInfinity
extern const float xmm_80000000800000008000000080000000;          // sign mask (-0.0f)
extern unsigned __int64 appTimer_uiLastTime;     // appTimer.uiLastTime
extern NiPoint2 DialogueRotationInterp_Start_x;             // DialogueRotationInterp.Start
extern NiPoint2 DialogueRotationInterp_Finish_x;             // DialogueRotationInterp.Finish
extern float DialogueRotationInterp_fDuration;                // DialogueRotationInterp.fDuration
extern float DialogueRotationInterp_fStartTime;                // DialogueRotationInterp.fStartTime
extern bool DialogueRotationInterp_bFinished;                 // DialogueRotationInterp.bFinished
extern const NiPoint2 NiPoint2_ZERO;       // NiPoint2::ZERO


// ActorState.h leaves slot 36 (+0x120), the sit/sleep query, without a signature; it returns the
// SIT_SLEEP_STATE as a 32-bit value.
class ActorStateSitQuery {
public:
#define F4_SSLOT(n) virtual void q##n() = 0;
    F4_SSLOT(0) F4_SSLOT(1) F4_SSLOT(2) F4_SSLOT(3) F4_SSLOT(4) F4_SSLOT(5) F4_SSLOT(6) F4_SSLOT(7)
    F4_SSLOT(8) F4_SSLOT(9) F4_SSLOT(10) F4_SSLOT(11) F4_SSLOT(12) F4_SSLOT(13) F4_SSLOT(14) F4_SSLOT(15)
    F4_SSLOT(16) F4_SSLOT(17) F4_SSLOT(18) F4_SSLOT(19) F4_SSLOT(20) F4_SSLOT(21) F4_SSLOT(22) F4_SSLOT(23)
    F4_SSLOT(24) F4_SSLOT(25) F4_SSLOT(26) F4_SSLOT(27) F4_SSLOT(28) F4_SSLOT(29) F4_SSLOT(30) F4_SSLOT(31)
    F4_SSLOT(32) F4_SSLOT(33) F4_SSLOT(34) F4_SSLOT(35)
#undef F4_SSLOT
    virtual int DoGetSitSleepState() = 0;   // slot 36 (+0x120)
};

inline int GetSitSleepState(ActorState* pkState)
{
    return reinterpret_cast<ActorStateSitQuery*>(pkState)->DoGetSitSleepState();
}

class PlayerCharacter : public TESObjectREFR {
public:
#define F4_PSLOT(n) virtual void p##n() = 0;
    F4_PSLOT(74) F4_PSLOT(75) F4_PSLOT(76) F4_PSLOT(77) F4_PSLOT(78) F4_PSLOT(79) F4_PSLOT(80) F4_PSLOT(81)
    F4_PSLOT(82) F4_PSLOT(83) F4_PSLOT(84) F4_PSLOT(85) F4_PSLOT(86) F4_PSLOT(87) F4_PSLOT(88) F4_PSLOT(89)
    F4_PSLOT(90) F4_PSLOT(91) F4_PSLOT(92) F4_PSLOT(93) F4_PSLOT(94) F4_PSLOT(95) F4_PSLOT(96) F4_PSLOT(97)
    F4_PSLOT(98) F4_PSLOT(99) F4_PSLOT(100) F4_PSLOT(101) F4_PSLOT(102) F4_PSLOT(103) F4_PSLOT(104) F4_PSLOT(105)
    F4_PSLOT(106) F4_PSLOT(107) F4_PSLOT(108) F4_PSLOT(109) F4_PSLOT(110) F4_PSLOT(111) F4_PSLOT(112) F4_PSLOT(113)
    F4_PSLOT(114) F4_PSLOT(115) F4_PSLOT(116) F4_PSLOT(117) F4_PSLOT(118) F4_PSLOT(119) F4_PSLOT(120) F4_PSLOT(121)
    F4_PSLOT(122)
#undef F4_PSLOT
    virtual NiPoint3* GetLookingAtLocation(NiPoint3* pkOut) = 0;   // slot 123 (+0x3d8)
#define F4_PSLOT(n) virtual void p##n() = 0;
    F4_PSLOT(124) F4_PSLOT(125) F4_PSLOT(126) F4_PSLOT(127) F4_PSLOT(128) F4_PSLOT(129) F4_PSLOT(130) F4_PSLOT(131)
    F4_PSLOT(132) F4_PSLOT(133) F4_PSLOT(134) F4_PSLOT(135) F4_PSLOT(136) F4_PSLOT(137) F4_PSLOT(138) F4_PSLOT(139)
    F4_PSLOT(140) F4_PSLOT(141) F4_PSLOT(142) F4_PSLOT(143) F4_PSLOT(144) F4_PSLOT(145) F4_PSLOT(146) F4_PSLOT(147)
    F4_PSLOT(148) F4_PSLOT(149) F4_PSLOT(150) F4_PSLOT(151) F4_PSLOT(152) F4_PSLOT(153) F4_PSLOT(154) F4_PSLOT(155)
    F4_PSLOT(156) F4_PSLOT(157) F4_PSLOT(158) F4_PSLOT(159) F4_PSLOT(160) F4_PSLOT(161) F4_PSLOT(162) F4_PSLOT(163)
    F4_PSLOT(164) F4_PSLOT(165) F4_PSLOT(166) F4_PSLOT(167) F4_PSLOT(168) F4_PSLOT(169) F4_PSLOT(170) F4_PSLOT(171)
    F4_PSLOT(172) F4_PSLOT(173) F4_PSLOT(174) F4_PSLOT(175) F4_PSLOT(176) F4_PSLOT(177) F4_PSLOT(178) F4_PSLOT(179)
    F4_PSLOT(180) F4_PSLOT(181) F4_PSLOT(182) F4_PSLOT(183) F4_PSLOT(184) F4_PSLOT(185) F4_PSLOT(186) F4_PSLOT(187)
    F4_PSLOT(188) F4_PSLOT(189) F4_PSLOT(190) F4_PSLOT(191) F4_PSLOT(192) F4_PSLOT(193) F4_PSLOT(194) F4_PSLOT(195)
    F4_PSLOT(196) F4_PSLOT(197) F4_PSLOT(198)
#undef F4_PSLOT
    virtual float GetHeading() = 0;   // slot 199 (+0x638)

    void StartDialogueRotation(TESObjectREFR* apRef, bool abForce);

    unsigned char pad_0110[0x18];
    ActorState kActorState;   // 0x128
};

// src: PC_PDB_2019 0x140ea2360
void PlayerCharacter::StartDialogueRotation(TESObjectREFR* apRef, bool abForce)
{
    TESObjectREFR* pSpeaker = apRef;
    if (pSpeaker == nullptr)
        pSpeaker = (TESObjectREFR*)MenuTopicManager_GetActorIsInDialogue(BSTSingletonSDMBase_pinstanceS_MenuTopicManager);

    if (!bPlayDialogueRotationsS_uValue_str || pSpeaker == nullptr || pSpeaker == TESObjectREFR_pPlayerRefr)
        return;

    TESObjectREFR* pDialogueActor = pSpeaker->cFormType == 0x41 ? pSpeaker : nullptr;

    if (pDialogueActor == nullptr && BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen)
        return;

    if (GetSitSleepState(&this->kActorState) != 0)
        return;

    if (!abForce && BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen
        && Actor_IsPointInAimCone(pPlayer_2, &pSpeaker->data.Location, DEG_45_PlayerCharacter))
        return;

    NiPoint3 kLookAt;
    NiPoint3* pLookAt = this->GetLookingAtLocation(&kLookAt);
    float fX = pLookAt->x;
    float fY = pLookAt->y;
    float fZ = pLookAt->z;
    fY = BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen ? this->data.Location.y : fY;
    fX = BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen ? this->data.Location.x : fX;

    NiPoint3* pSpeakerLookAt = ((PlayerCharacter*)pSpeaker)->GetLookingAtLocation(&kLookAt);
    __declspec(align(16)) NiPoint3 speakerToPlayerVec(pSpeakerLookAt->x - fX, pSpeakerLookAt->y - fY, pSpeakerLookAt->z - fZ);

    float fLooking = Actor_GetLooking(this);
    float fHeading = this->GetHeading();

    NiPoint2 targetRotation;
    NiPoint2 currRotation;
    currRotation.x = fHeading;
    currRotation.y = fLooking;

    if (speakerToPlayerVec.x != 0.0f || speakerToPlayerVec.y != 0.0f)
    {
        __m128 kVec = _mm_load_ps(&speakerToPlayerVec.x);
        __m128 kSq = _mm_mul_ps(kVec, kVec);
        __m128 kTmp = _mm_shuffle_ps(kSq, kSq, _MM_SHUFFLE(1, 2, 1, 2));
        kSq = _mm_add_ss(kSq, kTmp);
        kTmp = _mm_shuffle_ps(kTmp, kTmp, _MM_SHUFFLE(1, 1, 1, 1));
        kSq = _mm_add_ss(kSq, kTmp);
        kSq = _mm_shuffle_ps(kSq, kSq, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 kLen = _mm_sqrt_ps(kSq);
        __m128 kDivisor = _mm_and_ps(_mm_cmpneq_ps(kLen, DirectX_g_XMInfinity), kLen);
        float fSinPitch = _mm_cvtss_f32(_mm_div_ss(_mm_shuffle_ps(kVec, kVec, _MM_SHUFFLE(2, 2, 2, 2)), kDivisor));
        float fAsin = asinf_2(fSinPitch);
        float fZAngle = NiPoint3_GetZAngleFromVector(&speakerToPlayerVec);
        float fPitch = -fAsin;

        targetRotation.x = fZAngle;
        if (fZAngle - fHeading > DEG_180_PlayerCharacter)
        {
            do
                fZAngle -= DEG_360_PlayerCharacter;
            while (fZAngle - fHeading > DEG_180_PlayerCharacter);
            targetRotation.x = fZAngle;
        }
        if (fZAngle - fHeading < -DEG_180_PlayerCharacter)
        {
            do
                fZAngle += DEG_360_PlayerCharacter;
            while (fZAngle - fHeading < -DEG_180_PlayerCharacter);
            targetRotation.x = fZAngle;
        }

        TESObjectREFR* pFurniture = pSpeaker->cFormType == 0x41 ? pSpeaker : nullptr;
        if (pFurniture != nullptr && GetSitSleepState(&((PlayerCharacter*)pFurniture)->kActorState) != 0)
            fPitch += fDialogueRotationPitchOffsetFurniture_uValue_str;
        else
            fPitch += fDialogueRotationPitchOffset_uValue_str;
        targetRotation.y = fPitch;

        if (!_finite(fZAngle) || !_finite(fPitch) || _isnan(fZAngle) || _isnan(fPitch))
            targetRotation = NiPoint2_ZERO;

        float fDuration = fDialogueRotationSecs_uValue_str * 1000.0f;
        DialogueRotationInterp_Start_x = currRotation;
        DialogueRotationInterp_Finish_x = targetRotation;
        DialogueRotationInterp_fStartTime = (float)appTimer_uiLastTime - fDuration * 0.0f;
        DialogueRotationInterp_fDuration = fDuration;
        DialogueRotationInterp_bFinished = false;
        MenuTopicManager_ResetLookTimer(BSTSingletonSDMBase_pinstanceS_MenuTopicManager);
    }
}
}   // namespace ns_PlayerCharacter_StartDialogueRotation
#pragma pop_macro("F4_PSLOT")
#pragma pop_macro("F4_SSLOT")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140ea28c0  game/ai/PlayerCharacter.cpp:11551
namespace ns_PlayerCharacter_GetDialogueViewingOffsetAngle {

class TESObjectREFR {
public:
    const NiPoint3& GetLookingAtLocation(NiPoint3& result) const
    {
        return *dispatch->getLookingAtLocation(this, &result);
    }

private:
    struct Dispatch {
        const void* precedingEntries[123];
        NiPoint3* (*getLookingAtLocation)(const TESObjectREFR*, NiPoint3*);
    };
    const Dispatch* dispatch;
};

class MenuTopicManager {
public:
    TESObjectREFR* GetActorIsInDialogue();

    char dialogueData[0x4c];
    bool dialogueActive;
};

class PlayerCamera {
public:
    char cameraData[0x194];
    float yaw;
};

extern "C" MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern "C" PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern "C" bool DialogueRotationInterp_bFinished;

class PlayerCharacter : public TESObjectREFR {
public:
    float GetDialogueViewingOffsetAngle();
};

// src: PC_PDB_2019 0x140ea28c0
float PlayerCharacter::GetDialogueViewingOffsetAngle()
{
    float viewingOffset = FLT_MAX;
    if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->dialogueActive && DialogueRotationInterp_bFinished) {
        TESObjectREFR* speaker = BSTSingletonSDMBase_pinstanceS_MenuTopicManager->GetActorIsInDialogue();
        if (speaker) {
            NiPoint3 lookAtLocations[2];
            const NiPoint3& playerLookAt = GetLookingAtLocation(lookAtLocations[0]);
            const NiPoint3 lookDelta = speaker->GetLookingAtLocation(lookAtLocations[1]) - playerLookAt;
            if (lookDelta.x != 0.0f || lookDelta.y != 0.0f) {
                const float yaw = BSTSingletonSDMBase_pinstanceS_PlayerCamera->yaw;
                viewingOffset = lookDelta.GetZAngleFromVector() - yaw;
                const float pi = 3.14159265358979323846f;
                const float twoPi = 2.0f * pi;
                if (viewingOffset > pi)
                    viewingOffset = fmodf(viewingOffset - (-pi), twoPi) - pi;
                else if (viewingOffset < -pi)
                    viewingOffset = fmodf(viewingOffset - (-pi), twoPi) + pi;
            }
        }
    }
    return viewingOffset;
}
}   // namespace ns_PlayerCharacter_GetDialogueViewingOffsetAngle

// @f4 0x140ea6af0  game/ai/PlayerCharacter.cpp:7863
namespace ns_PlayerCharacter_GetHeading {
extern "C" float Actor_GetHeading(void* self);
extern "C" float fmodf_2(float x, float y);
extern "C" float DEG_360_PlayerCharacter;

struct PlayerCharacter {
    uint8_t unk00[0xBC0];
    float fSitHeadingDelta;
};

extern "C" float PlayerCharacter_GetHeading(PlayerCharacter* self)
{
    float v = Actor_GetHeading(self);
    v += self->fSitHeadingDelta;
    float r = fmodf_2(v, DEG_360_PlayerCharacter);
    if (r < 0.0f) {
        r += DEG_360_PlayerCharacter;
    }
    return r;
}
}   // namespace ns_PlayerCharacter_GetHeading

// @f4 0x140eb0260  game/ai/PlayerCharacter.cpp:10074
namespace ns_PlayerCharacter_ModGrabUserRotation {
extern "C" float fmodf_2(float x, float y);
extern "C" float DEG_360_PlayerCharacter;

struct PlayerCharacter {
    uint8_t unk00[0xb50];
    float f0b50[1];
};

extern "C" void PlayerCharacter_ModGrabUserRotation(PlayerCharacter* self, uint8_t ucAxis, float aAngle)
{
    float period = DEG_360_PlayerCharacter;
    float v = aAngle + self->f0b50[ucAxis];
    float r = fmodf_2(v, period);
    if (r < 0.0f) {
        r = r + DEG_360_PlayerCharacter;
    }
    self->f0b50[ucAxis] = r;
}
}   // namespace ns_PlayerCharacter_ModGrabUserRotation

// @f4 0x140eb1cd0  game/ai/PlayerCharacter.cpp:10890
namespace ns_PlayerCharacter_ModStealWarning {
class PlayerCharacter;
extern float real_bf800000;
extern float fWarningTimer_uValue_str;

void PlayerCharacter_ModStealWarning(void *object) {
  char *bytes = static_cast<char *>(object);
  float limit = real_bf800000;
  ++*reinterpret_cast<uint32_t *>(bytes + 0xa08);
  if (limit == *reinterpret_cast<const float *>(bytes + 0xa0c)) {
    *reinterpret_cast<float *>(bytes + 0xa0c) = fWarningTimer_uValue_str;
  }
}
}   // namespace ns_PlayerCharacter_ModStealWarning

// @f4 0x140eb1d00  game/ai/PlayerCharacter.cpp:10898
extern float real_bf800000;
extern float fWarningTimer_uValue_str;

float PlayerCharacter_ModPickPocketWarning(uint64_t self)
{
    const float value1 = real_bf800000;
    *reinterpret_cast<uint32_t*>(self + 0xa10) = (*reinterpret_cast<const uint32_t*>(self + 0xa10) + 1);
    const float value141 = *reinterpret_cast<const float*>(self + 0xa14);
    if (value1 != value141) {
        return value1;
    } else {
        const float value231 = fWarningTimer_uValue_str;
        *reinterpret_cast<float*>(self + 0xa14) = value231;
        return value231;
    }
}

// @f4 0x140eb1d30  game/ai/PlayerCharacter.cpp:10905
extern "C" {
    extern float AITimer_fTimer;
}

struct Target {
    uint8_t unk00[0xa18];
    float value;
};

extern "C" bool PlayerCharacter_QWarnToLeave(Target* self)
{
    float val = self->value;
    float sub = AITimer_fTimer;
    val -= sub;
    if (!(val <= 0.0f))
    {
        return false;
    }
    return true;
}

// @f4 0x140eb1e40  game/ai/PlayerCharacter.cpp:10969
namespace ns_PlayerCharacter_IsStandingOnFurniture {
class Actor;
class PlayerCharacter;
class TESObjectREFR;

class NiRefObject
{
public:
    virtual void unk00();
    virtual void deleteThis();
    long m_uiRefCount;

    void addRef()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void release()
    {
        long remaining = _InterlockedExchangeAdd(&m_uiRefCount, -1) - 1;
        if ((remaining & 0x3ff) == 0)
            deleteThis();
    }
};

class TESObjectREFR
{
public:
    char unk00[0x20];
    NiRefObject handleRefObject;
    char unk30[0xa8];
    float height;
};

class Actor
{
public:
    char unk00[0xd8];
    float height;
};

class PlayerCharacter : public Actor
{
public:
    bool IsStandingOnFurniture();
};

class bhkNPCollisionObject
{
public:
    char unk00[0x10];
    NiAVObject* sceneObject;
};

bhkCharacterController* Actor_GetCharController(const Actor* actor);
bhkNPCollisionObject* bhkCharacterController_GetSupportBody(const bhkCharacterController* controller);
TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject* object);
bool TESObjectREFR_IsFurniture(const TESObjectREFR* reference);

// src: PC_PDB_2019 0x140eb1e40
bool PlayerCharacter::IsStandingOnFurniture()
{
    bool result = false;
    bhkCharacterController* controller = Actor_GetCharController(this);
    if (controller)
    {
        bhkNPCollisionObject* supportBody = bhkCharacterController_GetSupportBody(controller);
        NiAVObject* sceneObject = supportBody ? supportBody->sceneObject : 0;
        TESObjectREFR* reference = TESObjectREFR_FindReferenceFor3D(sceneObject);
        if (reference)
        {
            reference->handleRefObject.addRef();
            if (TESObjectREFR_IsFurniture(reference))
            {
                float supportHeight = reference->height + 20.0f;
                if (supportHeight < this->height)
                    result = true;
            }
            reference->handleRefObject.release();
        }
    }
    return result;
}
}   // namespace ns_PlayerCharacter_IsStandingOnFurniture

// @f4 0x140eb2ea0  game/ai/PlayerCharacter.cpp:3751
namespace ns_PlayerCharacter_ShowStealthMeter {
class Actor;
class ActorValueInfo;
class ActorValue {
public:
    char actorValues[0x228];
    ActorValueInfo* pSNEAK;
};
namespace PowerArmor { bool QActorInPowerArmor(const Actor&); }
class ActorState {
public:
    char movementState[12];
    unsigned flags;
    bool HasMoveModeBits(unsigned short bits) const { return DoGetMoveModeBits(bits); }
protected:
    bool DoGetMoveModeBits(unsigned short) const;
};
class Actor {
public:
    struct VTable {
        void* precedingMethods[254];
        bool (*IsInCombat)(const Actor*);
        void* combatMethods[9];
        void (*UseSkill)(Actor*, ActorValueInfo*, float, TESForm*);
    };
    const VTable* methods;
    char referenceState[0x128-8];
    ActorState state;
    bool GetMoving() const;
    bool IsOnMount() const;
    bool IsSneaking() const {
        return (state.flags & 0x3800) == 0x800 &&
            (!state.HasMoveModeBits(0x400) || PowerArmor::QActorInPowerArmor(*this)) && !IsOnMount();
    }
};
class PlayerCharacter : public Actor {
public:
    void ShowStealthMeter(float afDelta);
};
class CombatManager {
public:
    float GetTargetLostPercentage(Actor*) const;
    float GetStealthPoints(Actor*) const;
};
class ProcessLists {
public:
    int RequestHighestDetectionLevelAgainstActor(Actor*, unsigned&);
};
extern BSFixedString* BSFixedString_ctor_char(BSFixedString*, const char*);
extern BSFixedString* BSFixedString_ctor_2(BSFixedString*, const BSFixedString&);
extern void BSFixedString_dtor(BSFixedString*);
class TutorialEvent {
public:
    BSFixedString name;
    BGSMessage* data;
    explicit TutorialEvent(const BSFixedString& key) { BSFixedString_ctor_2(&name, key); data = 0; }
    ~TutorialEvent() { BSFixedString_dtor(&name); }
};
template<class T> class BSTEventSource {
public:
    void Notify(const T&) throw(); // Q14: the event notification has no unwind frame.
};
struct ScriptEventSourceHolder {
    char precedingSources[0x120];
    BSTEventSource<TutorialEvent> tutorials;
};
extern ScriptEventSourceHolder* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern PlayerCharacter* pPlayer_2;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern CombatManager* BSTSingletonSDMBase_pinstanceS_CombatManager;
enum DetectionState { Hidden, Detected, Caution, Danger };
extern DetectionState elastKnownSneakMode;
extern Setting* SneakModeTextA[];
extern float fSneakVisualBaseValue_uValue_str;
namespace SendHUDMessage {
    void ShowStealthMeter(const char*, float, bool);
    void HideStealthMeter();
}
namespace GamePlayFormulas {
    float GetSneakPerSecondSkillUsage(int);
}

// src: PC_PDB_2019 0x140eb2ea0
void PlayerCharacter::ShowStealthMeter(float afDelta) {
    unsigned uiLOSCount = 1;
    bool stationary = false;
    bool warning = false;
    int detection;
    if (methods->IsInCombat(this)) {
        float lost = BSTSingletonSDMBase_pinstanceS_CombatManager->GetTargetLostPercentage(pPlayer_2);
        if (lost < 1.0f) {
            detection = static_cast<int>(lost * 100.0f);
            elastKnownSneakMode = Danger;
        } else {
            if (elastKnownSneakMode != Caution) {
                BSFixedString key;
                {
                    TutorialEvent event(*BSFixedString_ctor_char(&key, "DetectionStateCautionEntered"));
                    BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->tutorials.Notify(event);
                }
                BSFixedString_dtor(&key);
            }
            detection = static_cast<int>(BSTSingletonSDMBase_pinstanceS_CombatManager->GetStealthPoints(this));
            elastKnownSneakMode = Caution;
        }
        warning = true;
    } else {
        detection = BSTSingletonSDMBase_pinstanceS_ProcessLists->RequestHighestDetectionLevelAgainstActor(pPlayer_2, uiLOSCount);
        elastKnownSneakMode = detection > 0 ? Detected : Hidden;
        if (detection < 0)
            detection *= static_cast<unsigned>(100.0f / fSneakVisualBaseValue_uValue_str);
        stationary = !GetMoving();
    }
    const char* text = SneakModeTextA[elastKnownSneakMode]->uValue.str;
    if (detection > 100)
        detection = 100;
    else if (detection < 0)
        detection = 0;
    float percent = static_cast<float>(detection);
    if (IsSneaking())
        SendHUDMessage::ShowStealthMeter(text, percent, warning);
    else
        SendHUDMessage::HideStealthMeter();
    if (IsSneaking() && uiLOSCount && !stationary) {
        ActorValueInfo* skill = BSTSingletonImplicit<ActorValue>::QInstance().pSNEAK;
        methods->UseSkill(this, skill, GamePlayFormulas::GetSneakPerSecondSkillUsage(detection) * afDelta, 0);
    }
}
}   // namespace ns_PlayerCharacter_ShowStealthMeter

// @f4 0x140eb33d0  game/ai/PlayerCharacter.cpp:10701
namespace ns_PlayerCharacter_GetTimerforAction {
extern float real_bf800000;

struct PlayerActionObject
{
    float fTimer;
    float unk04[2];
};

// Reasoned: the indexed value (12-byte entries at 0xa64), or the default when negative.
struct PlayerCharacter
{
    float PlayerCharacter_GetTimerforAction(int32_t index) const;

    uint8_t             unk00[0xa64];
    PlayerActionObject entries[1]; // 0xa64
};

float PlayerCharacter::PlayerCharacter_GetTimerforAction(int32_t aeAction) const
{
    float v = entries[aeAction].fTimer;
    if (v < 0.0f)
        return real_bf800000;
    return v;
}
}   // namespace ns_PlayerCharacter_GetTimerforAction

// @f4 0x140eb3850  game/ai/PlayerCharacter.cpp:12034
namespace ns_PlayerCharacter_UpdateLowHealthIMod {
class PlayerCharacter;
extern uint8_t bLowHealthIModEnabled_uValue_str;
extern float fPlayerHealthHeartbeatSlow_uValue_str;
extern bool bshouldPlayLowHealthIMod;
extern float real_bf800000;
extern float fLowHealthIModTimer;

bool PlayerCharacter_UpdateLowHealthIMod(PlayerCharacter* object, float afHealthPct)
{
    bool enabled = bLowHealthIModEnabled_uValue_str != 0 && afHealthPct <= fPlayerHealthHeartbeatSlow_uValue_str;
    if (enabled != bshouldPlayLowHealthIMod)
    {
        bshouldPlayLowHealthIMod = enabled;
        if (enabled)
            fLowHealthIModTimer = real_bf800000;
    }
    return enabled;
}
}   // namespace ns_PlayerCharacter_UpdateLowHealthIMod

// @f4 0x140eb71f0  game/ai/PlayerCharacter.cpp:14007
namespace ns_PlayerCharacter_CloseEnoughForPlayerToActivate {
extern float fActivatePickLength_G_uValue_str;


extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;




struct PlayerCharacter
{
    uint8_t pad[0xd0];
    NiPoint3A Location;
    uint8_t pad2[0xbf4];
    float fTelekinesisDistance;

    bool CloseEnoughForPlayerToActivate(const TESObjectREFR* apRef) const;
};

const BSFixedString& InterfaceStrings_QWorkshopMenu();

// src: PC_PDB_2019 0x140eb71f0
bool PlayerCharacter::CloseEnoughForPlayerToActivate(const TESObjectREFR* apRef) const
{
    bool result = false;
    if (apRef != nullptr)
    {
        UI* ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
        if (!ui->GetMenuOpen(InterfaceStrings_QWorkshopMenu()))
        {
            float telek = fTelekinesisDistance;
            float range = fActivatePickLength_G_uValue_str;
            __m128 delta = _mm_sub_ps(_mm_load_ps(&apRef->data.Location.x), _mm_load_ps(&this->Location.x));
            if (range <= telek)
                range = telek;
            float dx = delta.m128_f32[0];
            float dy = delta.m128_f32[1];
            float dz = delta.m128_f32[2];
            float dist2 = dy * dy;
            dist2 += dx * dx;
            dist2 += dz * dz;
            if (range * range >= dist2)
                result = true;
        }
    }
    return result;
}
}   // namespace ns_PlayerCharacter_CloseEnoughForPlayerToActivate

// @f4 0x140eb91e0  game/ai/PlayerCharacter.cpp:15548
namespace ns_PlayerCharacter_UpdateDialogueMenuFOV {

class PlayerCamera {
public:
  char pad0[0x168];
  float worldFOV;
  bool QFirstPerson() const { return QCameraEquals(0); }

private:
  bool QCameraEquals(unsigned int auiState) const;
};

class MenuTopicManager {
public:
  char pad0[0x51];
  bool bShutMenu;
};

class PlayerCharacter {
public:
  virtual void Slot00();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Slot05();
  virtual void Slot06();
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
  virtual void Slot32();
  virtual void Slot33();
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
  virtual void Slot4C();
  virtual void Slot4D();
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
  virtual BGSScene *GetCurrentScene();
  bool UpdateDialogueMenuFOV(bool abClose);
  char pad8[0xcdc - 8];
  float fDialogueFOVChangeRate;
};

extern PlayerCharacter *pPlayer_2;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern SettingT<GameSettingCollection> fDialogueMenuFOV;
extern SettingT<GameSettingCollection> fDialogueChangeRateFOV;
extern SettingT<INISettingCollection> BSSceneGraph_fDefaultWorldFOV, BSSceneGraph_fDefault1stPersonFOV;

// src: PC_PDB_2019 0x140eb91e0
bool PlayerCharacter::UpdateDialogueMenuFOV(bool abClose) {
  float frate = 0.0f;
  float targetFOV = fDialogueMenuFOV.uValue.f;
  float sceneFOV = pPlayer_2->GetCurrentScene()
                       ? pPlayer_2->GetCurrentScene()->GetMaxDialogueFOV(frate)
                       : 0.0f;
  float defaultFOV = BSSceneGraph_fDefaultWorldFOV.uValue.f;
  if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->QFirstPerson())
    defaultFOV = BSSceneGraph_fDefault1stPersonFOV.uValue.f;
  if (sceneFOV != 0.0f) {
    targetFOV = sceneFOV;
    if (frate > 0.0f)
      fDialogueFOVChangeRate = frate;
  }
  float fov = BSTSingletonSDMBase_pinstanceS_PlayerCamera->worldFOV;
  if (!abClose) {
    if (fov != targetFOV) {
      if (fov < targetFOV) {
        fov += fDialogueFOVChangeRate;
        if (fov > targetFOV)
          fov = targetFOV;
      } else {
        fov -= fDialogueFOVChangeRate;
        if (fov < targetFOV)
          fov = targetFOV;
      }
      BSTSingletonSDMBase_pinstanceS_PlayerCamera->worldFOV = fov;
      return false;
    }
  } else {
    if (fov != defaultFOV) {
      if (fov < defaultFOV) {
        fov += fDialogueFOVChangeRate;
        if (fov > defaultFOV)
          fov = defaultFOV;
      } else {
        fov -= fDialogueFOVChangeRate;
        if (fov < defaultFOV)
          fov = defaultFOV;
      }
      BSTSingletonSDMBase_pinstanceS_PlayerCamera->worldFOV = fov;
      return false;
    }
    fDialogueFOVChangeRate = fDialogueChangeRateFOV.uValue.f;
    BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bShutMenu = true;
  }
  return true;
}
}   // namespace ns_PlayerCharacter_UpdateDialogueMenuFOV

// @f4 0x140eba310  game/ai/PlayerCharacter.cpp:16450
namespace ns_PlayerCharacter_SetVATSCriticalCharge {
// src: PC_PDB_2019 0x140eba310

extern float fVATSCriticalChargeLimit_uValue_str;

class PlayerCharacter
{
public:
	char pad[0xd48];
	float VATSCriticalCharge;

	void SetVATSCriticalCharge(float afCharge);
};

void PlayerCharacter::SetVATSCriticalCharge(float afCharge)
{
	float fMaxCharge = fVATSCriticalChargeLimit_uValue_str;

	if (afCharge > fMaxCharge)
	{
		afCharge = fMaxCharge;
	}
	else if (afCharge < 0.0f)
	{
		afCharge = 0.0f;
	}

	VATSCriticalCharge = afCharge;
}
}   // namespace ns_PlayerCharacter_SetVATSCriticalCharge

// @f4 0x140eba430  game/ai/PlayerCharacter.cpp:16620
extern "C" {
extern int iTerminalLockoutTime_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_Calendar;
extern float real_3991c087;

void BGSEntryPoint_HandleEntryPoint(int index, void* entity, float* value);
float Calendar_GetTimeScale(void* global);
float Calendar_GetHoursPassedExact(void* global);
void BSTArray_Add_PlayerCharacter(void* out, uint32_t* value, float amount);
}

struct Entity
{
    uint8_t unk00[0xdb0];
    uint32_t unkdb0;
};

void PlayerCharacter_LockOutOfTerminal(Entity* entity, uint32_t* input)
{
    float raw = (float)iTerminalLockoutTime_uValue_str;
    float limit = raw < 0.0f ? 0.0f : raw;

    BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::MOD_TERMINAL_LOCKOUT_TIME, entity, &limit);

    void* global = BSTSingletonSDMBase_pinstanceS_Calendar;
    uint32_t value = *input;
    float scaled = Calendar_GetTimeScale(global) * limit * real_3991c087;
    float result = Calendar_GetHoursPassedExact(global) + scaled;
    BSTArray_Add_PlayerCharacter(&entity->unkdb0, &value, result);
}

// @f4 0x140ebd2f0  game/ai/PlayerCharacter.cpp:12066
// src: PC_PDB_2019 0x140ebd2f0 (declaration types; members are read and written at byte offsets)

extern float real_3fc00000;
extern float fSortActorDistanceListTimer_uValue_str;
extern float fChaseDetectionTimerSetting_uValue_str;
extern float fConcussionIModInterval_uValue_str;
extern float fLowHealthIModTimer;
extern float fConcussionIModTimer;
extern float fLowHealthIModInterval_uValue_str;
extern float appTimer_fDelta;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern uint64_t BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern uint64_t BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern uint8_t bshouldPlayLowHealthIMod;
extern uint8_t bShouldPlayConcussionIMod;
float TESObjectREFR_GetWeightInContainer(uint8_t*);
float Actor_GetHealthPercentage(uint8_t*);
float AIProcess_GetGreetingTimer(uint8_t*);
float AIProcess_GetDetectionModifierTimer(uint8_t*);
uint8_t* ImageSpaceModifierInstanceForm_Trigger(uint8_t*, float, uint8_t*);
uint8_t* TESImageSpaceModifier_GetConcussion();
void AIProcess_SetDetectionModifier(uint8_t*, float);
void AIProcess_SetGreetingTimer(uint64_t, float);
void AIProcess_ModDetectionModifierTimer(uint8_t*);
void AIProcess_HandleExtraArrow3DUpdate(uint8_t*, uint8_t*, bool);
void AIProcess_UpdateTimers(uint8_t*, uint8_t*, float);
void PlayerCharacter_CheckGetAwayFromGuards(uint8_t*);
void PlayerCharacter_UpdateTopicInfoSayOnce(uint8_t*);
void PlayerCharacter_UpdateRepeatableSpeechChallengeTopicInfo(uint8_t*);
void FireLowHealthIMod(float);
void ProcessLists_RebuildActorsCloseToPlayer(uint8_t*);

void PlayerCharacter_UpdateTimers(uint8_t* self, float afDelta)
{
    float v0;
    float v1;
    float v2;
    float v3;
    float v4;
    float v5;
    float v6;
    float v7;
    float v8;
    float v9;
    float v10;
    float v11;
    float v12;
    float t0;
    float t1;
    uint64_t t2;
    float detectionModifierTimer;
    uint64_t t4;
    float t5;
    float t6;
    float t7;
    float t8;
    uint64_t t9;
    float t10;
    float t11;
    float healthPercentage;
    float t13;
    float t14;
    uint8_t* concussion;
    float t16;
    uint64_t t17;
    float greetingTimer;
    uint64_t t19;
    float t20;
    float greetingTimer2;
    float t22;
    float t23;
    float t24;
    t0 = ((fields::PlayerCharacter *)self)->fTimeronAction;
    if (!(t0 <= 0.0f)) {
        t1 = appTimer_fDelta;
        ((fields::PlayerCharacter *)self)->fTimeronAction = (t0 - t1);
        v0 = (t0 - t1);
    } else {
        *(uint32_t *)&((fields::PlayerCharacter *)self)->iActionValue = 0;
        v0 = t0;
    }
    t2 = *(uint64_t *)&((fields::PlayerCharacter *)self)->pCurrentProcess;
    detectionModifierTimer = AIProcess_GetDetectionModifierTimer((uint8_t*)t2);
    t4 = *(uint64_t *)&((fields::PlayerCharacter *)self)->pCurrentProcess;
    if (!(detectionModifierTimer <= 0.0f)) {
        AIProcess_ModDetectionModifierTimer((uint8_t*)t4);
    } else {
        AIProcess_SetDetectionModifier((uint8_t*)t4, 0.0f);
    }
    if (((uint8_t)(*(uint8_t*)(self + 0xdfe) & (uint8_t)0x8) != (uint8_t)0x0)) {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)BSTSingletonSDMBase_pinstanceS_MenuTopicManager + 0x4c) == (uint8_t)0x0)) {
            t5 = ((fields::PlayerCharacter *)self)->fChaseTimer;
            if (!(t5 > 0.0f)) {
                PlayerCharacter_CheckGetAwayFromGuards(self);
                v1 = fChaseDetectionTimerSetting_uValue_str;
            } else {
                v1 = (t5 - appTimer_fDelta);
            }
            ((fields::PlayerCharacter *)self)->fChaseTimer = v1;
        }
    }
    t6 = ((fields::PlayerCharacter *)self)->fStealWarningTimer;
    if (!(t6 <= 0.0f)) {
        ((fields::PlayerCharacter *)self)->fStealWarningTimer = (t6 - afDelta);
        v2 = (t6 - afDelta);
    } else {
        *(uint32_t *)&((fields::PlayerCharacter *)self)->fStealWarningTimer = 0xbf800000u;
        v2 = t6;
    }
    t7 = ((fields::PlayerCharacter *)self)->fPickPocketWarningTimer;
    if (!(t7 <= 0.0f)) {
        ((fields::PlayerCharacter *)self)->fPickPocketWarningTimer = (t7 - afDelta);
        v3 = (t7 - afDelta);
    } else {
        *(uint32_t *)&((fields::PlayerCharacter *)self)->fPickPocketWarningTimer = 0xbf800000u;
        v3 = t7;
    }
    t8 = ((fields::PlayerCharacter *)self)->fSortActorDistanceTimer;
    if (!(t8 > 0.0f)) {
        ProcessLists_RebuildActorsCloseToPlayer((uint8_t*)BSTSingletonSDMBase_pinstanceS_ProcessLists);
        v4 = fSortActorDistanceListTimer_uValue_str;
    } else {
        v4 = (t8 - afDelta);
    }
    t9 = *(uint64_t *)&((fields::PlayerCharacter *)self)->pCurrentProcess;
    ((fields::PlayerCharacter *)self)->fSortActorDistanceTimer = v4;
    AIProcess_HandleExtraArrow3DUpdate((uint8_t*)t9, self, true);
    PlayerCharacter_UpdateTopicInfoSayOnce(self);
    PlayerCharacter_UpdateRepeatableSpeechChallengeTopicInfo(self);
    if (((uint8_t)((uint8_t)*(uint8_t*)(self + 0xdfe) & (uint8_t)0x1) == (uint8_t)0x0)) {
        if (((uint8_t)(*(uint8_t*)(self + 0xdfd) & (uint8_t)0x80) == (uint8_t)0x0)) {
            if (((uint8_t)((uint8_t)*(uint8_t*)(self + 0xdfe) & (uint8_t)0x2) == (uint8_t)0x0)) {
                AIProcess_UpdateTimers((uint8_t*)*(uint64_t *)&((fields::PlayerCharacter *)self)->pCurrentProcess, self, afDelta);
            }
        }
    }
    TESObjectREFR_GetWeightInContainer(self);
    t10 = ((fields::PlayerCharacter *)self)->fPowerAttackTimer;
    if (!(t10 <= 0.0f)) {
        if (!((t10 - afDelta) >= 0.0f)) {
            v5 = 0.0f;
        } else {
            v5 = (t10 - afDelta);
        }
        ((fields::PlayerCharacter *)self)->fPowerAttackTimer = v5;
        v6 = v5;
    } else {
        v6 = t10;
    }
    if ((bshouldPlayLowHealthIMod != (uint8_t)0x0)) {
        t11 = fLowHealthIModTimer;
        fLowHealthIModTimer = (t11 - afDelta);
        if (!((t11 - afDelta) > 0.0f)) {
            healthPercentage = Actor_GetHealthPercentage(self);
            FireLowHealthIMod(healthPercentage);
            t13 = fLowHealthIModInterval_uValue_str;
            fLowHealthIModTimer = t13;
            v7 = t13;
        } else {
            v7 = (t11 - afDelta);
        }
        v8 = v7;
    } else {
        v8 = v6;
    }
    if ((bShouldPlayConcussionIMod != (uint8_t)0x0)) {
        t14 = fConcussionIModTimer;
        fConcussionIModTimer = (t14 - afDelta);
        if (!((t14 - afDelta) >= 0.0f)) {
            concussion = TESImageSpaceModifier_GetConcussion();
            ImageSpaceModifierInstanceForm_Trigger(concussion, real_3fc00000, 0);
            t16 = fConcussionIModInterval_uValue_str;
            fConcussionIModTimer = t16;
            v9 = t16;
        } else {
            v9 = (t14 - afDelta);
        }
        v10 = v9;
    } else {
        v10 = v8;
    }
    t17 = *(uint64_t *)&((fields::PlayerCharacter *)self)->pCurrentProcess;
    greetingTimer = AIProcess_GetGreetingTimer((uint8_t*)t17);
    if (!(greetingTimer <= 0.0f)) {
        t19 = *(uint64_t *)&((fields::PlayerCharacter *)self)->pCurrentProcess;
        t20 = appTimer_fDelta;
        greetingTimer2 = AIProcess_GetGreetingTimer((uint8_t*)t19);
        AIProcess_SetGreetingTimer(*(uint64_t *)&((fields::PlayerCharacter *)self)->pCurrentProcess, (greetingTimer2 - t20));
    } else {
        ((fields::PlayerCharacter *)self)->hHelloActor_iBits = BSUntypedPointerHandle_21_5_hNull;
    }
    t22 = ((fields::PlayerCharacter *)self)->fDialogueCameraResumeTimer;
    if (!(t22 <= 0.0f)) {
        ((fields::PlayerCharacter *)self)->fDialogueCameraResumeTimer = (t22 - afDelta);
        v11 = (t22 - afDelta);
    } else {
        *(uint32_t *)&((fields::PlayerCharacter *)self)->fDialogueCameraResumeTimer = 0xbf800000u;
        v11 = t22;
    }
    t23 = ((fields::PlayerCharacter *)self)->fFireWeaponEventTimer;
    if (!(t23 <= 0.0f)) {
        t24 = appTimer_fDelta;
        ((fields::PlayerCharacter *)self)->fFireWeaponEventTimer = (t23 - t24);
        v12 = (t23 - t24);
    } else {
        v12 = t23;
    }
}

// @f4 0x140ebdf00  game/ai/PlayerCharacter.cpp:14189
namespace ns_PlayerCharacter_UpdateNearbyMapMarkers {
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) throw()
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() throw() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const throw() { return pObject; }
};

struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  float w;
  __m128 Packed() const { return _mm_load_ps(&x); }
  NiPoint3A operator-(const NiPoint3A &other) const {
    NiPoint3A result;
    _mm_store_ps(&result.x, _mm_sub_ps(Packed(), other.Packed()));
    return result;
  }
  float SqrLength() const {
    __m128 sq = _mm_mul_ps(Packed(), Packed());
    __m128 yz = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    return _mm_cvtss_f32(_mm_add_ss(sq, yz));
  }
};

class TESWorldSpace;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xd0 - 0x30];
  NiPoint3A location;
  bool TestFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
  MapMarkerData *GetMapMarkerData() throw();
  TESWorldSpace *GetWorldspace() throw();
  float GetRadius() const throw();
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >>
         11) != iIndex) {
      aHandle.uiHandle = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

template <class Event> class BSTEventSource {
public:
  void Notify(const Event &arEvent) throw();
};

namespace TravelMarkerStateChange {
struct Event {
  Event(const unsigned &handle, MapMarkerData *apMarkerData) throw() {
    pMarkerData = apMarkerData;
    hMarker = handle;
    eState = 0;
    bFlag = true;
  }
  unsigned int hMarker;
  MapMarkerData *pMarkerData;
  int eState;
  bool bFlag;
};
} // namespace TravelMarkerStateChange

extern BSTEventSource<TravelMarkerStateChange::Event> &TravelMarkerStateChange_QEventSource() throw();

class Actor : public TESObjectREFR {
public:
  void RewardExperience(float, bool, TESObjectREFR *, TESObjectWEAP *) throw();
};
template <class T> struct BSTOptional {
  T value;
  bool engaged;
  void Reset() {
    if (engaged) {
      engaged = false;
      value.~T();
    }
  }
};
namespace SendHUDMessage {
void ShowLocationName(const char *) throw();
void ShowDiscoveryNotification(const MapMarkerData &,
                               const XPChangeData &) throw();
} // namespace SendHUDMessage
class BGSEntryPoint {
public:
  enum ENTRY_POINT { ModifyDiscoveryExperience = 0x78 };
  static bool HandleEntryPoint(ENTRY_POINT, Actor *, ...) throw();
};
class BSPrecisionTimer {
public:
  static __int64 GetTimer() throw();
};
extern BSSpinLock MapMarkerLock;
extern TESObjectREFR *pPlayer_2;
extern unsigned S112;
extern __int64 timeout, timeout_iTargetTime;
extern unsigned timeout_uiUpdateCount;
extern bool timeout_bStopped;
extern float fMapMarkerUpdateTime_uValue_str, BSPrecisionTimer_fFrequencyMS;
extern int iXPRewardDiscoverMapMarker_uValue_str;
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
class PlayerCharacter : public Actor {
public:
  char actorState[0x738 - 0xe0];
  BSTArray<BSPointerHandle<TESObjectREFR>> CurrentMapMarkers;
  char playerState[0xa54 - 0x750];
  unsigned uiMapMarkerIterator;
  char locationState[0xde0 - 0xa58];
  BSTOptional<XPChangeData> syncedXPChange;
  char discoveryState[0xdfc - 0xde0 - sizeof(BSTOptional<XPChangeData>)];
  bool insideMemoryHUDMode : 1;
  bool xpSyncedWithHUDNotification : 1;

protected:
  void UpdateNearbyMapMarkers() throw();
};
// src: PC_PDB_2019 0x140ebdf00
void PlayerCharacter::UpdateNearbyMapMarkers() throw() {
  BSAutoLock<BSSpinLock> guard(MapMarkerLock);
  TESWorldSpace *world = pPlayer_2->GetWorldspace();
  if (world) {
    unsigned index = uiMapMarkerIterator;
    if (!(S112 & 1)) {
      S112 |= 1;
      timeout = 0;
      timeout_iTargetTime = 0;
    }
    float budget = fMapMarkerUpdateTime_uValue_str;
    timeout_uiUpdateCount = 0;
    timeout_bStopped = false;
    timeout = BSPrecisionTimer::GetTimer();
    timeout_iTargetTime = static_cast<__int64>(BSPrecisionTimer_fFrequencyMS * budget);
    for (; index < CurrentMapMarkers.size; ++index) {
      NiPointer<TESObjectREFR> spref;
      BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::
          GetSmartPointer(CurrentMapMarkers[index], spref);
      if (spref && !spref.pObject->TestFlag(11) &&
          spref.pObject->GetWorldspace() == world) {
        MapMarkerData *marker = spref.pObject->GetMapMarkerData();
        if (marker) {
          float distanceSq = (spref.pObject->location - location).SqrLength();
          float radius = spref.pObject->GetRadius();
          if (distanceSq < radius * radius) {
            if (marker->GetVisible() && marker->GetTravelLoc()) {
              SendHUDMessage::ShowLocationName(marker->GetLocationName());
            } else {
              marker->SetVisible(true);
              marker->SetTravelLoc(true);
              spref.pObject->AddChange(0x80000000);
              float fvalue = static_cast<float>(iXPRewardDiscoverMapMarker_uValue_str);
              BGSEntryPoint::HandleEntryPoint(
                  BGSEntryPoint::ModifyDiscoveryExperience, this, &fvalue);
              xpSyncedWithHUDNotification = true;
              RewardExperience(fvalue, false, 0, 0);
              SendHUDMessage::ShowDiscoveryNotification(*marker,
                                                        syncedXPChange.value);
              xpSyncedWithHUDNotification = false;
              syncedXPChange.Reset();
              const unsigned handle = CurrentMapMarkers[index].uiHandle;
              TravelMarkerStateChange_QEventSource().Notify(
                  TravelMarkerStateChange::Event(handle, marker));
            }
          }
        }
      }
      if (!timeout_bStopped && ++timeout_uiUpdateCount >= 5) {
        timeout_uiUpdateCount = 0;
        timeout_bStopped =
            BSPrecisionTimer::GetTimer() - timeout > timeout_iTargetTime;
      }
      if (timeout_bStopped)
        break;
    }
    uiMapMarkerIterator = index < CurrentMapMarkers.size ? index : 0;
  }
}
}   // namespace ns_PlayerCharacter_UpdateNearbyMapMarkers

// @f4 0x140ec07c0  game/ai/PlayerCharacter.cpp:13760
namespace ns_PlayerCharacter_UpdateControllerSprint {
extern "C" long _InterlockedDecrement(volatile long*);

class Actor;
class ActorValueInfo;
class PlayerCharacter;

// src: reasoned names for the currently opaque parts of the object layouts
template <size_t Size, size_t Alignment = 8>
struct OpaqueLayout {
    typename std::aligned_storage<Size, Alignment>::type storage;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : pointer(nullptr) {}
    void Release()
    {
        if (pointer) {
            BSHandleRefObject* handle = &pointer->handleRefObject;
            if ((_InterlockedDecrement(&handle->refCount) & 0x3ff) == 0)
                handle->DeleteThis();
        }
    }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};


extern const BGSEquipIndex BGSEquipIndex_INVALID;

// src: PDB 1.10.155
struct ActorVTable {
    OpaqueLayout<0x470> precedingSlots;
    bool (*Is3rdPersonVisible)(const Actor*);
};

class Actor {
public:
    bool GetControllingActor(NiPointer<Actor>& actor);
    bool GetWantSprinting() const;
    bool CanRun() const;
    bool UseScreenSpaceMovement() const;
    const ActorValueInfo& GetActionCostActorValue() const;
    bool IsOverEncumbered() const;
    bool IsAttacking(BGSEquipIndex equipIndex) const;
    bool IsFalling();

protected:
    const ActorVTable* actorVTable;
    OpaqueLayout<0x18> formData;
public:
    BSHandleRefObject handleRefObject;
protected:
    OpaqueLayout<0x28> referenceEventSources;
    ActorValueOwner actorValueOwner;
    OpaqueLayout<0x70> referenceDataBeforeLocation;
    NiPoint3 location;
    OpaqueLayout<0x58, 4> referenceAndActorState;
    unsigned int : 11;
    unsigned int nStance : 3;
    unsigned int : 18;
    OpaqueLayout<0x358> remainingActorData;
};

class PlayerCharacter : public Actor {
protected:
    void UpdateControllerSprint();

private:
    OpaqueLayout<0x970> playerData;
    unsigned char : 3;
    unsigned char bSprintToggled : 1;
    unsigned char : 4;
};

enum DEFAULT_OBJECT {
    kSprintStart = 0x36,
    kSprintStop = 0x37
};

namespace ActionInput {
enum ACTIONPRIORITY {
    kTry = 2
};
}

// src: PDB 1.10.155
class PlayerControls {
public:
    bool DoAction(DEFAULT_OBJECT action, ActionInput::ACTIONPRIORITY priority);

    OpaqueLayout<0x44, 4> controlsBeforeMoveInput;
    float moveX;
    float moveY;
};

class TES {
public:
    OpaqueLayout<0x58> worldData;
    TESObjectCELL* interiorCell;
};

// src: reasoned name for the visitor that captures the player
struct SprintCellVisitor {
    PlayerCharacter* player;
};

extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern TES* tes_2;
extern const float DEG_TO_RAD_PlayerCharacter;
extern SettingT<INISettingCollection> fSprintStopSpeedPercentageThreshold_G;
extern SettingT<INISettingCollection> fSprintStopDirectionThresholdDegrees_G;
extern float fPlayerDisableSprintingLoadingCellDistance_uValue_str;

namespace PowerArmor {
bool QActorInPowerArmor(const Actor& actor);
void PlaySoundAtPlayer(BGSSoundDescriptorForm& sound);
}

BGSSoundDescriptorForm* PowerArmor_GetBatteryDrainSound();
BGSSoundDescriptorForm* PowerArmor_GetBatteryRechargeSound();
void TES_ForEachLoadedCell_lambda_50357a28(TES* tes, const SprintCellVisitor& visitor, const NiPoint3& center, float radius);

// src: PC_PDB_2019 0x140ec07c0
void PlayerCharacter::UpdateControllerSprint()
{
    NiPointer<Actor> spactor;
    if (GetControllingActor(spactor)) {
        const bool wasSprinting = spactor->GetWantSprinting();
        PlayerControls* controls = BSTSingletonSDMBase_pinstanceS_PlayerControls;
        const bool canSprint =
            CanRun() && static_cast<float>(sqrt(controls->moveX * controls->moveX + controls->moveY * controls->moveY)) >
                            fSprintStopSpeedPercentageThreshold_G.uValue.f;

        const float pi = 3.1415927f;
        const float twoPi = 6.2831855f;
        float direction;
        if (actorVTable->Is3rdPersonVisible(this) && UseScreenSpaceMovement()) {
            direction = 0.0f;
        } else {
            direction = atan2f(controls->moveX, controls->moveY);
            if (direction > pi)
                direction = fmodf(direction - -pi, twoPi) - pi;
            else if (!(direction >= -pi))
                direction = fmodf(direction - -pi, twoPi) + pi;
        }

        const ActorValueInfo& actionCost = GetActionCostActorValue();
        const bool hasActionPoints = actorValueOwner.GetActorValue(actionCost) > 0.0f;
        bSprintToggled = bSprintToggled && canSprint && !spactor->IsOverEncumbered() &&
                         !(static_cast<float>(fabs(direction)) >=
                           fSprintStopDirectionThresholdDegrees_G.uValue.f * DEG_TO_RAD_PlayerCharacter) &&
                         nStance != 1 && !spactor->IsAttacking(BGSEquipIndex_INVALID) && hasActionPoints;

        if (bSprintToggled && !tes_2->interiorCell && fPlayerDisableSprintingLoadingCellDistance_uValue_str > 0.0f) {
            SprintCellVisitor visitor = {this};
            TES_ForEachLoadedCell_lambda_50357a28(tes_2, visitor, location, fPlayerDisableSprintingLoadingCellDistance_uValue_str);
        }

        const bool sprinting = bSprintToggled && !spactor->IsFalling();
        if (wasSprinting != sprinting) {
            if (sprinting) {
                if (PowerArmor::QActorInPowerArmor(*this) && PowerArmor_GetBatteryDrainSound())
                    PowerArmor::PlaySoundAtPlayer(*PowerArmor_GetBatteryDrainSound());
                BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(kSprintStart, ActionInput::kTry);
            } else {
                if (PowerArmor::QActorInPowerArmor(*this) && PowerArmor_GetBatteryRechargeSound())
                    PowerArmor::PlaySoundAtPlayer(*PowerArmor_GetBatteryRechargeSound());
                BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(kSprintStop, ActionInput::kTry);
            }
        }
    }
    spactor.Release();
}
}   // namespace ns_PlayerCharacter_UpdateControllerSprint

// @f4 0x140ec1700  game/ai/PlayerCharacter.cpp:15745
namespace ns_PlayerCharacter_FilterControllerOutput {
struct __declspec(align(16)) MovementData
{
    NiPoint3A MovementRotation;
    NiPoint3A RotationSpeed;
    float fMovementSpeed;
};

// The known fields of the camera, controls and world. No complete shared layouts yet.
class TESCameraState
{
public:
    virtual ~TESCameraState();
    long* RefCount() { return reinterpret_cast<long*>(reinterpret_cast<char*>(this) + 0x10); }
    unsigned int QID() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x20); }
    float AngleZ() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0xF4); }
};

class PlayerCamera
{
public:
    bool AllowCharacterRotation() const;
    bool IsCameraDrivingLooking() const;
    TESCameraState* CurrentState() const
    {
        return *reinterpret_cast<TESCameraState* const*>(reinterpret_cast<const char*>(this) + 0x28);
    }
    bool IsFreeRotation() const
    {
        const TESCameraState* state = CurrentState();
        return state ? state->QID() >= 8 : false;
    }
private:
    friend class PlayerCharacter;
    bool QCameraEquals(unsigned int state) const;
};

class PlayerControls
{
public:
    bool IsTogglingPOV() const { return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(this) + 0x8A); }
};

class TESWorldRoot
{
public:
    float CurrentFOV() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x15C); }
};

struct MenuOpenCloseEvent;
struct MenuModeChangeEvent;
struct UserEventEnabledEvent;
struct OtherEventEnabledEvent;
struct TESHitEvent;
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; }

class IMovementPlayerControlsFilter
{
public:
    virtual void FilterControllerOutput(const MovementData &arPreviousFrameData, MovementData &arInOutData, float afTimeDelta) const = 0;
};

class PlayerCharacter : public Actor,
    public BSTEventSink<MenuOpenCloseEvent>,
    public BSTEventSink<MenuModeChangeEvent>,
    public BSTEventSink<UserEventEnabledEvent>,
    public BSTEventSink<OtherEventEnabledEvent>,
    public BSTEventSink<TESHitEvent>,
    public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
    public IMovementPlayerControlsFilter
{
public:
    virtual void FilterControllerOutput(const MovementData &arPreviousFrameData, MovementData &arInOutData, float afTimeDelta) const;
private:
    bool ShouldPivotToFaceCamera() const
    {
        typedef bool (*PivotTest)(const Actor*);
        const Actor* actor = this;
        PivotTest const* methods = *reinterpret_cast<PivotTest const* const*>(actor);
        return methods[277](actor);
    }
};

extern const float real_40490fdb;
extern float DEG_TO_RAD_PlayerCharacter;
extern float fPitchSpeedRatioSC_uValue_str;
extern float fIronSightsPitchSpeedRatio_uValue_str;
extern float fIronSightsFOVRotateMult_uValue_str;
extern float fHorseClampAngle_uValue_str;
extern float fDefaultFOV_uValue_str;

extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern PlayerControls *BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern TESWorldRoot *Main_spWorldRoot;

void BSWrap(float& arValue, float afMin, float afMax);
extern "C" {
bool Actor_IsOnMount(const Actor *apActor);

}

// src: PC_PDB_2019 0x140ec1700
void PlayerCharacter::FilterControllerOutput(const MovementData &arPreviousFrameData, MovementData &arInOutData, float afTimeDelta) const
{
    if (!BSTSingletonSDMBase_pinstanceS_PlayerCamera->AllowCharacterRotation())
        arInOutData.RotationSpeed.z = 0.0f;
    if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->IsCameraDrivingLooking())
        arInOutData.RotationSpeed.x = 0.0f;

    float fTimeScale = 1.0f;

    unsigned int uiGunState = nGunState;

    if (!((uiGunState - 6) & 0xFFFFFFFD))
    {
        float fFOVScale;
        if (fDefaultFOV_uValue_str > 0.0f)
            fFOVScale = fIronSightsFOVRotateMult_uValue_str * Main_spWorldRoot->CurrentFOV() / fDefaultFOV_uValue_str;
        else
            fFOVScale = 1.0f;

        float fPitchRatio = fIronSightsPitchSpeedRatio_uValue_str * fFOVScale;
        arInOutData.RotationSpeed.z = fFOVScale * arInOutData.RotationSpeed.z;
        arInOutData.RotationSpeed.x = fPitchRatio * arInOutData.RotationSpeed.x;
    }
    else
    {
        arInOutData.RotationSpeed.x = fPitchSpeedRatioSC_uValue_str * arInOutData.RotationSpeed.x;
    }

    if (BSTSingletonSDMBase_pinstanceS_PlayerControls->IsTogglingPOV() || BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(3))
    {
        _mm_store_ps(&arInOutData.MovementRotation.x, _mm_load_ps(&arPreviousFrameData.MovementRotation.x));
        arInOutData.fMovementSpeed = 0.0f;
    }
    else if (Actor_IsOnMount(this))
    {

        bool bTurning = arPreviousFrameData.fMovementSpeed >= 5.0f
            && real_40490fdb - fabsf(arPreviousFrameData.MovementRotation.z) < DEG_TO_RAD_PlayerCharacter * fHorseClampAngle_uValue_str;

        BSWrap(arInOutData.MovementRotation.z, -3.1415927f, real_40490fdb);
        if (fabsf(arInOutData.MovementRotation.z) > 1.5707964f)
            arInOutData.MovementRotation.z = 3.1415927f;

        if (fabsf(arInOutData.MovementRotation.z) > 1.5707964f
            && arPreviousFrameData.fMovementSpeed >= 5.0f
            && !bTurning)
        {
            if (arInOutData.MovementRotation.z > 1.5707964f)
                arInOutData.MovementRotation.z = 1.5707964f;
            else if (arInOutData.MovementRotation.z < -1.5707964f)
                arInOutData.MovementRotation.z = -1.5707964f;
        }
    }

    if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->IsFreeRotation()
        && ShouldPivotToFaceCamera())
    {
        float fObjectAngleZ = data.Angle.z;

        TESCameraState *pState = BSTSingletonSDMBase_pinstanceS_PlayerCamera->CurrentState();
        if (pState != nullptr)
            _InterlockedIncrement(pState->RefCount());
        float fCameraAngleZ = pState->AngleZ();
        if (_InterlockedDecrement(pState->RefCount()) == 0)
            delete pState;

        float fAngleZ = fCameraAngleZ - fObjectAngleZ;
        if (fAngleZ > 3.1415927f)
            fAngleZ = fmodf(fAngleZ - -3.1415927f, 6.2831855f) - 3.1415927f;
        else if (fAngleZ < -3.1415927f)
            fAngleZ = fmodf(fAngleZ - -3.1415927f, 6.2831855f) + 3.1415927f;

        if (afTimeDelta > 0.0f)
            fTimeScale = afTimeDelta;

        float fAngleSpeed = fAngleZ / fTimeScale;
        if (fAngleSpeed > 12.566371f)
            arInOutData.RotationSpeed.z = arInOutData.RotationSpeed.z + 12.566371f;
        else if (fAngleSpeed < -12.566371f)
            arInOutData.RotationSpeed.z = arInOutData.RotationSpeed.z - 12.566371f;
        else
            arInOutData.RotationSpeed.z = fAngleSpeed + arInOutData.RotationSpeed.z;

        arInOutData.MovementRotation.z = arInOutData.MovementRotation.z
            - afTimeDelta * arInOutData.RotationSpeed.z * 3.0f;
    }
}
}   // namespace ns_PlayerCharacter_FilterControllerOutput

// @f4 0x140ec1b40  game/ai/PlayerCharacter.cpp:15829
namespace ns_PlayerCharacter_DampenInput {
class TESRace;
class MenuOpenCloseEvent;
class MenuModeChangeEvent;
class UserEventEnabledEvent;
class OtherEventEnabledEvent;
class TESHitEvent;
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; }
struct MovementData;

// Player movement dampening settings (names from their atexit destroy functions).
extern SettingT<INISettingCollection> bDampenThirdPlayerControlsSC;
extern SettingT<INISettingCollection> bDampenFirstPlayerControlsSC;
extern SettingT<INISettingCollection> fPlayerThirdAccelerationDampenTimeS;   // fPlayerThirdAccelerationDampenTime_Controls
extern SettingT<INISettingCollection> fPlayerThirdDecelerationDampenTimeS;   // fPlayerThirdDecelerationDampenTime_Controls
extern SettingT<INISettingCollection> fPlayerThirdPowerArmorAccelerationDampenTimeS;   // fPlayerThirdPowerArmorAccelerationDampenTime_Controls
extern SettingT<INISettingCollection> fPlayerThirdPowerArmorDecelerationDampenTimeS;   // fPlayerThirdPowerArmorDecelerationDampenTime_Controls
extern SettingT<INISettingCollection> fPlayerFirstAccelerationDampenTimeS;   // fPlayerFirstAccelerationDampenTime_Controls
extern SettingT<INISettingCollection> fPlayerFirstDecelerationDampenTimeS;   // fPlayerFirstDecelerationDampenTime_Controls
extern SettingT<INISettingCollection> fPlayerFirstPowerArmorAccelerationDampenTimeS;   // fPlayerFirstPowerArmorAccelerationDampenTime_Controls
extern SettingT<INISettingCollection> fPlayerFirstPowerArmorDecelerationDampenTimeS;   // fPlayerFirstPowerArmorDecelerationDampenTime_Controls

namespace Movement
{
    // 0x70 bytes, zeroed by its constructor. Rows 0-3 are translation speeds, rows 4-6 rotation speeds
    // (from MaxSpeeds::ModifyTranslationSpeeds / ModifyRotationSpeeds).
    struct MaxSpeeds
    {
        enum { DIRECTION_FORWARD = 2 };   // name is a guess
        enum { SPEED_RUN = 2 };           // name is a guess (ModifyRunTranslationSpeeds scales column 2)

        MaxSpeeds()
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    fSpeeds[i][j] = 0.0f;
        }

        float fSpeeds[7][4];   // name is a guess
    };
}

class BGSMovementType
{
public:
    enum BaseMoveType { BASE_MOVE_DEFAULT = 0 };   // name is a guess

    // The TESForm part and the name come first: meaning unknown here.
    uint64_t uiUnknown0, uiUnknown8, uiUnknown10, uiUnknown18, uiUnknown20;
    Movement::MaxSpeeds kMaxSpeeds;   // +28 (name is a guess; zeroed by the constructor)
};

class TESRace
{
public:
    BGSMovementType* GetBaseMovementType(BGSMovementType::BaseMoveType aeType) const;
};

class TESObjectREFR
{
public:
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual ~TESObjectREFR();
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual void UnknownVirtual420();
    virtual void UnknownVirtual428();
    virtual void UnknownVirtual430();
    virtual void UnknownVirtual438();
    virtual void UnknownVirtual440();
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual void UnknownVirtual458();
    virtual void UnknownVirtual460();
    virtual void UnknownVirtual468();
    virtual bool IsInThirdPerson() const;     // name is a guess: picks the third person settings
    virtual void UnknownVirtual478();
    virtual void UnknownVirtual480();
    virtual TESRace* GetVisualRace() const;   // name is a guess: power armor race, else the base race

    // meaning unknown
    uint64_t uiUnknown8, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
    uint64_t uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60;
    uint64_t uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90;
    uint64_t uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8, uiUnknownC0;
    uint64_t uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0;
    uint64_t uiUnknownF8, uiUnknown100, uiUnknown108;
};


struct IMovementState
{
public:
    virtual ~IMovementState();

protected:
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual8() const = 0;
    virtual void UnknownVirtual10() const = 0;
    virtual void UnknownVirtual18() const = 0;
    virtual void UnknownVirtual20() const = 0;
    virtual float DoGetMovementSpeed() const = 0;   // name is a guess (Do* like DoGetCurrentMaxSpeeds)
    virtual void UnknownVirtual30() const = 0;
    virtual void UnknownVirtual38() const = 0;
    virtual void UnknownVirtual40() const = 0;
    virtual void UnknownVirtual48() const = 0;
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& arSpeeds) const = 0;
};

class ActorState : public IMovementState
{
public:
    uint64_t uiUnknown8;   // meaning unknown
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    // meaning unknown (event sinks, event sources and Actor members up to 0x490)
    uint64_t uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150, uiUnknown158, uiUnknown160;
    uint64_t uiUnknown168, uiUnknown170, uiUnknown178, uiUnknown180, uiUnknown188, uiUnknown190;
    uint64_t uiUnknown198, uiUnknown1A0, uiUnknown1A8, uiUnknown1B0, uiUnknown1B8, uiUnknown1C0;
    uint64_t uiUnknown1C8, uiUnknown1D0, uiUnknown1D8, uiUnknown1E0, uiUnknown1E8, uiUnknown1F0;
    uint64_t uiUnknown1F8, uiUnknown200, uiUnknown208, uiUnknown210, uiUnknown218, uiUnknown220;
    uint64_t uiUnknown228, uiUnknown230, uiUnknown238, uiUnknown240, uiUnknown248, uiUnknown250;
    uint64_t uiUnknown258, uiUnknown260, uiUnknown268, uiUnknown270, uiUnknown278, uiUnknown280;
    uint64_t uiUnknown288, uiUnknown290, uiUnknown298, uiUnknown2A0, uiUnknown2A8, uiUnknown2B0;
    uint64_t uiUnknown2B8, uiUnknown2C0, uiUnknown2C8, uiUnknown2D0, uiUnknown2D8, uiUnknown2E0;
    uint64_t uiUnknown2E8, uiUnknown2F0, uiUnknown2F8, uiUnknown300, uiUnknown308, uiUnknown310;
    uint64_t uiUnknown318, uiUnknown320, uiUnknown328, uiUnknown330, uiUnknown338, uiUnknown340;
    uint64_t uiUnknown348, uiUnknown350, uiUnknown358, uiUnknown360, uiUnknown368, uiUnknown370;
    uint64_t uiUnknown378, uiUnknown380, uiUnknown388, uiUnknown390, uiUnknown398, uiUnknown3A0;
    uint64_t uiUnknown3A8, uiUnknown3B0, uiUnknown3B8, uiUnknown3C0, uiUnknown3C8, uiUnknown3D0;
    uint64_t uiUnknown3D8, uiUnknown3E0, uiUnknown3E8, uiUnknown3F0, uiUnknown3F8, uiUnknown400;
    uint64_t uiUnknown408, uiUnknown410, uiUnknown418, uiUnknown420, uiUnknown428, uiUnknown430;
    uint64_t uiUnknown438, uiUnknown440, uiUnknown448, uiUnknown450, uiUnknown458, uiUnknown460;
    uint64_t uiUnknown468, uiUnknown470, uiUnknown478, uiUnknown480, uiUnknown488;
};

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
}


class IMovementPlayerControlsFilter
{
public:
    virtual ~IMovementPlayerControlsFilter();

protected:
    virtual void FilterControllerOutput(const MovementData& arInput, MovementData& arOutput, float afDelta) const = 0;
    virtual bool ShouldPlayLargeDeltas() const = 0;
    virtual void UnknownVirtual18() const = 0;   // placeholder, unused here
    virtual bool DampenRotationInput() const = 0;
    virtual bool DampenInput(float& arAcceleration, float& arDeceleration) const = 0;
};

class PlayerCharacter :
    public Actor,
    public BSTEventSink<MenuOpenCloseEvent>,
    public BSTEventSink<MenuModeChangeEvent>,
    public BSTEventSink<UserEventEnabledEvent>,
    public BSTEventSink<OtherEventEnabledEvent>,
    public BSTEventSink<TESHitEvent>,
    public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
    public IMovementPlayerControlsFilter
{
protected:
    virtual bool DampenInput(float& arAcceleration, float& arDeceleration) const;
};

// src: PC_PDB_2019 0x140ec1b40
bool PlayerCharacter::DampenInput(float& arAcceleration, float& arDeceleration) const
{
    bool bThirdPerson = IsInThirdPerson();
    if (!((bThirdPerson && bDampenThirdPlayerControlsSC.uValue.b) || (!bThirdPerson && bDampenFirstPlayerControlsSC.uValue.b)))
        return false;

    bool bPowerArmor = PowerArmor::QActorInPowerArmor(*this);
    float fAccelerationTime;
    float fDecelerationTime;
    if (bThirdPerson)
    {
        if (bPowerArmor)
        {
            fAccelerationTime = fPlayerThirdPowerArmorAccelerationDampenTimeS.uValue.f;
            fDecelerationTime = fPlayerThirdPowerArmorDecelerationDampenTimeS.uValue.f;
        }
        else
        {
            fAccelerationTime = fPlayerThirdAccelerationDampenTimeS.uValue.f;
            fDecelerationTime = fPlayerThirdDecelerationDampenTimeS.uValue.f;
        }
    }
    else if (bPowerArmor)
    {
        fAccelerationTime = fPlayerFirstPowerArmorAccelerationDampenTimeS.uValue.f;
        fDecelerationTime = fPlayerFirstPowerArmorDecelerationDampenTimeS.uValue.f;
    }
    else
    {
        fAccelerationTime = fPlayerFirstAccelerationDampenTimeS.uValue.f;
        fDecelerationTime = fPlayerFirstDecelerationDampenTimeS.uValue.f;
    }

    if (fAccelerationTime < FLT_EPSILON)
        fAccelerationTime = 0.1f;
    if (fDecelerationTime < FLT_EPSILON)
        fAccelerationTime = 0.1f;   // the game resets the acceleration time here as well

    float fSpeed = DoGetMovementSpeed();
    TESRace* pRace = GetVisualRace();
    BGSMovementType* pMovementType = pRace ? pRace->GetBaseMovementType(BGSMovementType::BASE_MOVE_DEFAULT) : 0;
    if (pMovementType)
    {
        arAcceleration = pMovementType->kMaxSpeeds.fSpeeds[Movement::MaxSpeeds::DIRECTION_FORWARD][Movement::MaxSpeeds::SPEED_RUN] / fAccelerationTime;
        float fMaxSpeed = pMovementType->kMaxSpeeds.fSpeeds[Movement::MaxSpeeds::DIRECTION_FORWARD][Movement::MaxSpeeds::SPEED_RUN];
        arDeceleration = (fMaxSpeed > fSpeed ? fMaxSpeed : fSpeed) / fDecelerationTime;
    }
    else
    {
        Movement::MaxSpeeds maxSpeeds;
        if (DoGetCurrentMaxSpeeds(maxSpeeds))
        {
            float fMaxSpeed = maxSpeeds.fSpeeds[Movement::MaxSpeeds::DIRECTION_FORWARD][Movement::MaxSpeeds::SPEED_RUN];
            arAcceleration = fMaxSpeed / fAccelerationTime;
            arDeceleration = (fMaxSpeed > fSpeed ? fMaxSpeed : fSpeed) / fDecelerationTime;
        }
        else
        {
            arAcceleration = fSpeed * 10.0f;
            arDeceleration = fSpeed * 10.0f;
            return true;
        }
    }
    return true;
}
}   // namespace ns_PlayerCharacter_DampenInput

// @f4 0x140ec69e0  game/ai/PlayerCharacter.cpp:11985
namespace ns_FireLowHealthIMod {
// src: PC_PDB_2019 0x140ec69e0

class TESImageSpaceModifier;

class BGSDefaultObjectManager {
public:
    char pad[0x5b0];
    TESImageSpaceModifier* lowHealthIMod;
};


class ImageSpaceModifierInstanceForm {
public:
    static ImageSpaceModifierInstanceForm* Trigger(TESImageSpaceModifier*, float, NiAVObject*);
};

extern "C" TESImageSpaceModifier* pLowHealthIMod;
extern "C" bool bshouldFlerp;
extern "C" unsigned S100_PlayerCharacter;
extern "C" float flerpRatio;

extern "C" float fPlayerHealthHeartbeatSlow_uValue_str;
extern "C" float fPlayerHealthHeartbeatFast_uValue_str;
extern "C" float fLowHealthIModStrengthMax_uValue_str;
extern "C" float fLowHealthIModStrengthMin_uValue_str;
extern "C" float real_3f800000;

void FireLowHealthIMod(float afHealthPct)
{
    if (!pLowHealthIMod)
        pLowHealthIMod = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().lowHealthIMod;

    unsigned guard = S100_PlayerCharacter;
    bool shouldFlerp;
    if (!(guard & 1)) {
        guard |= 1;
        S100_PlayerCharacter = guard;
        shouldFlerp = (fPlayerHealthHeartbeatSlow_uValue_str != fPlayerHealthHeartbeatFast_uValue_str) && (fLowHealthIModStrengthMax_uValue_str != fLowHealthIModStrengthMin_uValue_str);
        bshouldFlerp = shouldFlerp;
    } else {
        shouldFlerp = bshouldFlerp;
    }

    float ratio;
    if (!(guard & 2)) {
        guard |= 2;
        S100_PlayerCharacter = guard;
        ratio = shouldFlerp ? (fLowHealthIModStrengthMax_uValue_str - fLowHealthIModStrengthMin_uValue_str) / (fPlayerHealthHeartbeatFast_uValue_str - fPlayerHealthHeartbeatSlow_uValue_str)
                            : real_3f800000;
        flerpRatio = ratio;
    } else {
        ratio = flerpRatio;
    }

    if (pLowHealthIMod) {
        float value = fLowHealthIModStrengthMax_uValue_str;
        if (shouldFlerp) {
            if (afHealthPct > fPlayerHealthHeartbeatSlow_uValue_str)
                afHealthPct = fPlayerHealthHeartbeatSlow_uValue_str;
            else if (afHealthPct < fPlayerHealthHeartbeatFast_uValue_str)
                afHealthPct = fPlayerHealthHeartbeatFast_uValue_str;
            value = (afHealthPct - fPlayerHealthHeartbeatSlow_uValue_str) * ratio + fLowHealthIModStrengthMin_uValue_str;
        }
        ImageSpaceModifierInstanceForm::Trigger(pLowHealthIMod, value, 0);
    }
}
}   // namespace ns_FireLowHealthIMod

// @f4 0x140ec70e0  game/ai/PlayerCharacter.cpp:15387
namespace ns_HandleShowTutorialMenu {
// src: PC_PDB_2019 0x140ec70e0 (`anonymous namespace'::HandleShowTutorialMenu, Game/AI/PlayerCharacter.cpp)

enum DEFAULT_OBJECT
{
};

class ActorValueInfo;

class ActorValue
{
public:
    char pad000[0xd8];
    ActorValueInfo* pTutorialValue;  // d8, the value whose tutorial waits for a positive percentage
};



class TaskQueueInterface
{
public:
    void QueueTutorialMenu(DEFAULT_OBJECT aeMessage);
};

class TutorialMenu
{
public:
    static void OpenTutorialMenu(DEFAULT_OBJECT aeMessage);
};

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;                    // UI::pinstanceS
extern TaskQueueInterface* TaskQueueInterface_pInstance;    // TaskQueueInterface singleton

bool HandleShowTutorialMenu(const ActorValueInfo& arInfo, float afPercentage, float afThreshold, DEFAULT_OBJECT aeMessage)
{
    if ((&arInfo != BSTSingletonImplicit<ActorValue>::QInstance().pTutorialValue || afPercentage > 0.0f) && afPercentage < afThreshold) {
        if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->uiMenuMode > 0) {
            TutorialMenu::OpenTutorialMenu(aeMessage);
            return true;
        }
        else {
            TaskQueueInterface_pInstance->QueueTutorialMenu(aeMessage);
            return true;
        }
    }
    return false;
}
}   // namespace ns_HandleShowTutorialMenu

// @f4 0x140ec71e0  game/ai/PlayerCharacter.cpp:15945

extern "C" void ChangeColorSaturation(NiColor* self, float sat) {
    float g = self->g;
    float r = self->r;
    float b = self->b;
    float lum = sqrtf(g * g * 0.89f + r * r * 0.75f + b * b * 0.8f);
    self->r = (r - lum) * sat + lum;
    self->g = (g - lum) * sat + lum;
    self->b = (b - lum) * sat + lum;
}

// @f4 0x140ec72e0  game/ai/PlayerCharacter.cpp:15964
namespace ns_PlayerCharacter_lambda_81515686_operator_call {
extern SettingT<INISettingCollection> strPipboyScreenGlowEffect;
extern SettingT<INISettingCollection> fPipboyEffectColorSaturationMesh;
extern SettingT<INISettingCollection> bPipboyEffectColorOnLight;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorR;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorG;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorB;

struct NiNode;
struct NiAVObject;
struct BSGeometry;
struct BSShaderMaterial;
extern const char *BSFixedString_QString(const BSFixedString *);

struct NiObjectMethods {
  void *objectMethods[4];
  NiNode *(*IsNode)(NiAVObject *);
  void *sceneObjectMethods[3];
  BSGeometry *(*IsGeometry)(NiAVObject *);
  void *updateMethods[36];
  void (*SetAppCulled)(NiAVObject *, bool);
};
struct NiAVObject {
  NiObjectMethods *methods;
  unsigned __int64 referenceState;
  BSFixedString m_kName;
  char transformAndProperties[0x108 - 0x18];
  unsigned __int64 m_uFlags;
};
struct BSShaderMaterial {
  enum Type { Base, Effect, Lighting, Water };
  struct Methods {
    void *materialMethods[6];
    Type (*GetType)(BSShaderMaterial *);
  } *methods;
  char materialState[0x30];
};
struct BSEffectShaderMaterial : BSShaderMaterial {
  NiColorA kFalloffData;
  NiColorA kBaseColor;
};
struct BSShaderProperty {
  char propertyState[0x58];
  BSShaderMaterial *pMaterial;
};
struct BSGeometry {
  char geometryState[0x130];
  BSShaderProperty *spProperties[2];
};

struct lambda_815156861e4a7d0cbf51d9cce21b3f54 {
  const bool &recurse;
  const bool &show;
  int operator()(NiAVObject *apChild) const;
};
extern void NiNode_ForEachChild_lambda_81515686(NiNode *,
                          const lambda_815156861e4a7d0cbf51d9cce21b3f54 &);

static inline float clampChannel(float channel) {
  if (channel > 1.0f)
    return 1.0f;
  if (channel < 0.0f)
    return 0.0f;
  return channel;
}

// src: PC_PDB_2019 0x140ec72e0
int lambda_815156861e4a7d0cbf51d9cce21b3f54::operator()(
    NiAVObject *apChild) const {
  if (apChild) {
    if (apChild->methods->IsNode(apChild)) {
      if (recurse) {
        bool nestedRecurse = recurse;
        bool nestedShow = show;
        NiNode *node = apChild->methods->IsNode(apChild);
        if (node) {
          lambda_815156861e4a7d0cbf51d9cce21b3f54 visit = {nestedRecurse,
                                                           nestedShow};
          NiNode_ForEachChild_lambda_81515686(node, visit);
        }
      }
    } else {
      const char *prefix = strPipboyScreenGlowEffect.uValue.str;
      size_t length = strlen(prefix);
      if (_strnicmp(BSFixedString_QString(&apChild->m_kName), prefix, length) == 0 &&
          ((static_cast<unsigned char>(apChild->m_uFlags) & 1) != 0) == show) {
        if (show && bPipboyEffectColorOnLight.uValue.b) {
          BSGeometry *shape = apChild->methods->IsGeometry(apChild);
          if (shape && shape->spProperties[1]) {
            BSShaderMaterial *material = shape->spProperties[1]->pMaterial;
            if (material && material->methods->GetType(material) ==
                                BSShaderMaterial::Effect) {
              float r = fPipboyEffectColorR.uValue.f;
              float g = fPipboyEffectColorG.uValue.f;
              float b = fPipboyEffectColorB.uValue.f;
              float brightness =
                  sqrtf(r * r * 0.75f + g * g * 0.89f + b * b * 0.8f);
              r = (r - brightness) * fPipboyEffectColorSaturationMesh.uValue.f +
                  brightness;
              g = (g - brightness) * fPipboyEffectColorSaturationMesh.uValue.f +
                  brightness;
              b = (b - brightness) * fPipboyEffectColorSaturationMesh.uValue.f +
                  brightness;
              r = clampChannel(r);
              g = clampChannel(g);
              b = clampChannel(b);
              BSEffectShaderMaterial *effect =
                  static_cast<BSEffectShaderMaterial *>(material);
              effect->kBaseColor.r = r;
              effect->kBaseColor.g = g;
              effect->kBaseColor.b = b;
            }
          }
        }
        apChild->methods->SetAppCulled(apChild, !show);
      }
    }
  }
  return 1;
}
}   // namespace ns_PlayerCharacter_lambda_81515686_operator_call

// @f4 0x140ec7590  game/ai/PlayerCharacter.cpp:16852
namespace ns_PerkUtilities_CheckComponentRadarDistance {
struct TESObjectREFR
{
    void** vtable;
};

extern float fPerkComponentRadarCheckDistance_uValue_str;
extern float fPerkComponentRadarDeactivateDistance_uValue_str;
extern unsigned char PerkUtilities_HighlightedObjectMap_at_8[];
extern void* volatile pPlayer_2;

void* TESObjectREFR_GetHandle(__int64, void*);
unsigned char BSTScatterTableBase_QContainsKeyImpl_VatsEffectTarget(__int64, __int64);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(__int64, __int64);
float CombatUtilities_CalculateBoundDistanceSquared(__int64, __int64);

bool PerkUtilities_CheckComponentRadarDistance(TESObjectREFR& arRef, float afRadarDistance)
{
    uint64_t handle;
    bool result = false;
    __int64 ref = (__int64)&arRef;
    __int64 vtable = (__int64)arRef.vtable;

    float threshold;
    float boundDistance;

    float radius = afRadarDistance;
    if (((__int64 (*)())*(__int64*)(vtable + 0x460))() != 0)
    {
        float base = fPerkComponentRadarCheckDistance_uValue_str;
        float dist2 = CombatUtilities_CalculateDistanceSquared_NiPoint3(ref, (__int64)pPlayer_2 + 0xd0);
        threshold = base + radius;
        threshold = threshold * threshold;
        if (dist2 < threshold)
        {
            void* handleOut = TESObjectREFR_GetHandle(ref, &handle);
            if (BSTScatterTableBase_QContainsKeyImpl_VatsEffectTarget((__int64)PerkUtilities_HighlightedObjectMap_at_8, (__int64)handleOut) != 0)
            {
                threshold = fPerkComponentRadarDeactivateDistance_uValue_str;
                threshold = threshold + radius;
            }
            else
            {
                threshold = radius;
            }
            boundDistance = CombatUtilities_CalculateBoundDistanceSquared((__int64)pPlayer_2, ref);
            threshold = threshold * threshold;
            if (threshold > boundDistance)
                result = true;
        }
    }
    return result;
}
}   // namespace ns_PerkUtilities_CheckComponentRadarDistance

// @f4 0x140ec9100  shared/fileio/TES.h:712
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_lambda_09d1b657_operator_call {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


struct CellCoord
{
    CellCoord(int aiX, int aiY) : x(aiX), y(aiY) {}

    int x;
    int y;
};

struct CellVisibilityFunctor;
int PlayerCharacter_lambda_50357a28_operator_call(const CellVisibilityFunctor* apFunctor, TESObjectCELL* apCell);

// src: PC_PDB_2019 0x140ec9100
class lambda_09d1b6570448e4977e391e4cdb580d88
{
public:
    const CellCoord* pkCenterCell;
    const NiPoint3* pkPosition;
    const float* pfRadius;
    const CellVisibilityFunctor* pkVisitor;

    int operator()(TESObjectCELL* arCell) const;
};

// src: PC_PDB_2019 0x140ec9100
int lambda_09d1b6570448e4977e391e4cdb580d88::operator()(TESObjectCELL* arCell) const
{
    const CellCoord kCellCoord(arCell->GetDataX(), arCell->GetDataY());
    const NiPoint3 kClosestPoint(
        (kCellCoord.x > pkCenterCell->x) ? static_cast<float>(kCellCoord.x << 12)
            : ((kCellCoord.x < pkCenterCell->x) ? static_cast<float>((kCellCoord.x + 1) << 12) : pkPosition->x),
        (kCellCoord.y > pkCenterCell->y) ? static_cast<float>(kCellCoord.y << 12)
            : ((kCellCoord.y < pkCenterCell->y) ? static_cast<float>((kCellCoord.y + 1) << 12) : pkPosition->y),
        pkPosition->z);

    if ((kClosestPoint - *pkPosition).SqrXYLength() <= *pfRadius * *pfRadius)
        return PlayerCharacter_lambda_50357a28_operator_call(pkVisitor, arCell);

    return 1;
}
}   // namespace ns_PlayerCharacter_lambda_09d1b657_operator_call
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140ecefb0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_81515686 {
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorR;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorG;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorB;
extern SettingT<INISettingCollection> bPipboyEffectColorOnLight;
extern SettingT<INISettingCollection> fPipboyEffectColorSaturationMesh;
extern SettingT<INISettingCollection> strPipboyScreenGlowEffect;

class BSShaderMaterial
{
public:
    virtual void Reserved00();
    virtual void Create();
    virtual void CopyMembers();
    virtual void ComputeCRC32();
    virtual void GetDefault();
    virtual void Reserved28();
    virtual int GetFeature() const;
};

class BSEffectShaderMaterial : public BSShaderMaterial
{
public:
    uint8_t materialData[0x40];
    float baseColorR;
    float baseColorG;
    float baseColorB;
};

class BSShaderProperty
{
public:
    uint8_t propertyData[0x58];
    BSEffectShaderMaterial* material;
};

class BSGeometry;
class NiNode;

class NiAVObject
{
public:
    virtual void Reserved00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Reserved18();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void ReservedA0();
    virtual void ReservedA8();
    virtual void ReservedB0();
    virtual void ReservedB8();
    virtual void ReservedC0();
    virtual void ReservedC8();
    virtual void ReservedD0();
    virtual void ReservedD8();
    virtual void ReservedE0();
    virtual void ReservedE8();
    virtual void ReservedF0();
    virtual void ReservedF8();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(bool culled);

    void* reserved08;
    BSFixedString name;
    uint8_t objectData[0xf0];
    uint8_t flags;
};

class BSGeometry : public NiAVObject
{
public:
    uint8_t geometryData[0x28];
    BSShaderProperty* shaderProperty;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// Applies the Pip-Boy screen glow colour to every glow mesh below a node and shows or hides it.
struct GlowMeshVisitor
{
    const bool* recurse;
    const bool* show;

    BSContainer::ForEachResult operator()(NiAVObject* child) const;
};

class NiNode : public NiAVObject
{
public:
    BSContainer::ForEachResult ForEachChild(const GlowMeshVisitor& visitor) const;

    uint8_t nodeData[0x18];
    NiAVObject** children;
    uint16_t childCapacity;
    uint16_t childCount;
};

inline void UpdateGlowMeshes(NiAVObject* object, bool recurse, bool show)
{
    if (NiNode* node = object->IsNode()) {
        GlowMeshVisitor visitor = { &recurse, &show };
        node->ForEachChild(visitor);
    }
}

inline float ClampChannel(float value)
{
    if (value > 1.0f)
        value = 1.0f;
    else if (value < 0.0f)
        value = 0.0f;
    return value;
}

inline BSContainer::ForEachResult GlowMeshVisitor::operator()(NiAVObject* child) const
{
    if (child->IsNode()) {
        if (*recurse)
        {
            const bool recurseChildren = *recurse;
            const bool showChildren = *show;
            UpdateGlowMeshes(child, recurseChildren, showChildren);
        }
        return BSContainer::Continue;
    }

    const char* prefix = strPipboyScreenGlowEffect.uValue.str;
    if (_strnicmp(child->name.QString(), prefix, strlen(prefix)) == 0 && (child->flags & 1) == *show) {
        if (*show && bPipboyEffectColorOnLight.uValue.b) {
            BSGeometry* geometry = child->IsGeometry();
            if (geometry && geometry->shaderProperty) {
                BSEffectShaderMaterial* material = geometry->shaderProperty->material;
                if (material && material->GetFeature() == 1) {
                    float red = fPipboyEffectColorR.uValue.f;
                    float green = fPipboyEffectColorG.uValue.f;
                    float blue = fPipboyEffectColorB.uValue.f;
                    const float luminance = sqrtf(red * red * 0.75f + green * green * 0.89f + blue * blue * 0.8f);
                    const float saturation = fPipboyEffectColorSaturationMesh.uValue.f;
                    red = (red - luminance) * saturation + luminance;
                    green = (green - luminance) * saturation + luminance;
                    blue = (blue - luminance) * saturation + luminance;
                    red = ClampChannel(red);
                    green = ClampChannel(green);
                    blue = ClampChannel(blue);
                    material->baseColorR = red;
                    material->baseColorG = green;
                    material->baseColorB = blue;
                }
            }
        }
        child->SetAppCulled(!*show);
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult NiNode::ForEachChild(const GlowMeshVisitor& aFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (uint32_t index = 0; result == BSContainer::Continue && index < childCount; ++index) {
        NiAVObject* child = children[index];
        if (child)
            result = aFunctor(child);
    }
    return result;
}
}   // namespace ns_NiNode_ForEachChild_lambda_81515686
