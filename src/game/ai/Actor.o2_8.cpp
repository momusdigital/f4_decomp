// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_Actor
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "AIProcess.h"
extern "C" __declspec(align(16)) const int hkVector4fComparison_maskToComparison_Actor[16*4];

// @f4 0x140d729f0  game/ai/Actor.cpp:4911
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_Actor   // hkVector4fComparison mask table copy for this unit


extern float bhkCharacterController_fJumpFallVelocityMin;
extern const float fHk2BSScaleSC_Actor;

struct hknpCharacterState
{
    enum hknpCharacterStateType
    {
        HK_CHARACTER_ON_GROUND = 0,
        HK_CHARACTER_JUMPING = 1,
        HK_CHARACTER_IN_AIR = 2
    };
};

class hknpCharacterContext
{
public:
    hknpCharacterState::hknpCharacterStateType getState() const;
};

class bhkCharacterController
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158;
    hkVector4f kVelocity;
    uint64_t unk170, unk178, unk180, unk188, unk190, unk198, unk1A0, unk1A8;
    uint64_t unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8;
    uint64_t unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268;
    uint64_t unk270, unk278, unk280, unk288, unk290, unk298;
    hknpCharacterContext kContext;
};


class Actor
{
public:
    bool IsFalling();

    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    AIProcess* pCurrentProcess;
};

// Builds on earlier contributors' 143 B drafts (xmm1/xmm2 swap plateau); reading Z through a
// const pointer to the getComponent(2) result fixes the register order (found by permuter, 2026-12-04).
// src: PC_PDB_2019 0x140d729f0
bool Actor::IsFalling()
{
    bool bResult = false;
    if (pCurrentProcess)
    {
        bhkCharacterController* pController = pCurrentProcess->GetCharController();
        if (pController && pController->kContext.getState() == hknpCharacterState::HK_CHARACTER_IN_AIR)
        {
            const hkSimdFloat32 fVelZ = pController->kVelocity.getComponent(2);
            const hkSimdFloat32* pVelZ = &fVelZ;
            bResult = (pVelZ->getReal() * fHk2BSScaleSC_Actor) < -bhkCharacterController_fJumpFallVelocityMin;
        }
    }
    return bResult;
}
#pragma pop_macro("HK_MASKTOCMP_F")
