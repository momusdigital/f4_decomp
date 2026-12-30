// src/f4staging/f4blk_140d80000_9_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"

// @f4 0x140d898a0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140d898a0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class AIProcess;

// src: PC_PDB_2019 (TESRace: only the head-forward axis word this function reads is known)
class TESRace
{
public:
    void* unk000;   // 0x0
    void* unk008;   // 0x8
    void* unk010;   // 0x10
    void* unk018;   // 0x18
    void* unk020;   // 0x20
    void* unk028;   // 0x28
    void* unk030;   // 0x30
    void* unk038;   // 0x38
    void* unk040;   // 0x40
    void* unk048;   // 0x48
    void* unk050;   // 0x50
    void* unk058;   // 0x58
    void* unk060;   // 0x60
    void* unk068;   // 0x68
    void* unk070;   // 0x70
    void* unk078;   // 0x78
    void* unk080;   // 0x80
    void* unk088;   // 0x88
    void* unk090;   // 0x90
    void* unk098;   // 0x98
    void* unk0A0;   // 0xa0
    void* unk0A8;   // 0xa8
    void* unk0B0;   // 0xb0
    void* unk0B8;   // 0xb8
    void* unk0C0;   // 0xc0
    void* unk0C8;   // 0xc8
    void* unk0D0;   // 0xd0
    void* unk0D8;   // 0xd8
    void* unk0E0;   // 0xe0
    void* unk0E8;   // 0xe8
    void* unk0F0;   // 0xf0
    void* unk0F8;   // 0xf8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    void* unk120;   // 0x120
    void* unk128;   // 0x128
    void* unk130;   // 0x130
    void* unk138;   // 0x138
    void* unk140;   // 0x140
    void* unk148;   // 0x148
    void* unk150;   // 0x150
    void* unk158;   // 0x158
    void* unk160;   // 0x160
    void* unk168;   // 0x168
    void* unk170;   // 0x170
    void* unk178;   // 0x178
    void* unk180;   // 0x180
    void* unk188;   // 0x188
    void* unk190;   // 0x190
    void* unk198;   // 0x198
    void* unk1A0;   // 0x1a0
    void* unk1A8;   // 0x1a8
    void* unk1B0;   // 0x1b0
    void* unk1B8;   // 0x1b8
    void* unk1C0;   // 0x1c0
    void* unk1C8;   // 0x1c8
    void* unk1D0;   // 0x1d0
    unsigned int uiHeadAxisFlags;   // 0x1d8: bits 5-6 select the head's forward axis (0 = x, 1 = y, 2 = z, 3 = none)
};

// src: PC_PDB_2019 (CombatUtilities::GetAimAnglesFromVector)
class CombatUtilities
{
public:
    static void GetAimAnglesFromVector(const NiPoint3& arVector, float& arfHeading, float& arfLooking);
};

NiAVObject* FUN_140e78520(AIProcess* apProcess);   // src: PC_PDB_2019 (AIProcess::GetTorsoNode)

// src: PC_PDB_2019 (Actor: the members this function uses at their offsets; the virtual is the target)
class Actor
{
public:
    virtual void GetEyeAngles(float& arfEyeHeading, float& arfEyeLooking) const;

    TESRace* GetRace() const { return pRace; }
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }
    float GetAimHeading() const;   // 0x140db6ec0
    float GetAimLooking() const;   // 0x140db7010

    void* unk08;   // 0x8
    void* unk010;   // 0x10
    void* unk018;   // 0x18
    void* unk020;   // 0x20
    void* unk028;   // 0x28
    void* unk030;   // 0x30
    void* unk038;   // 0x38
    void* unk040;   // 0x40
    void* unk048;   // 0x48
    void* unk050;   // 0x50
    void* unk058;   // 0x58
    void* unk060;   // 0x60
    void* unk068;   // 0x68
    void* unk070;   // 0x70
    void* unk078;   // 0x78
    void* unk080;   // 0x80
    void* unk088;   // 0x88
    void* unk090;   // 0x90
    void* unk098;   // 0x98
    void* unk0A0;   // 0xa0
    void* unk0A8;   // 0xa8
    void* unk0B0;   // 0xb0
    void* unk0B8;   // 0xb8
    void* unk0C0;   // 0xc0
    void* unk0C8;   // 0xc8
    void* unk0D0;   // 0xd0
    void* unk0D8;   // 0xd8
    void* unk0E0;   // 0xe0
    void* unk0E8;   // 0xe8
    void* unk0F0;   // 0xf0
    void* unk0F8;   // 0xf8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    void* unk120;   // 0x120
    void* unk128;   // 0x128
    void* unk130;   // 0x130
    void* unk138;   // 0x138
    void* unk140;   // 0x140
    void* unk148;   // 0x148
    void* unk150;   // 0x150
    void* unk158;   // 0x158
    void* unk160;   // 0x160
    void* unk168;   // 0x168
    void* unk170;   // 0x170
    void* unk178;   // 0x178
    void* unk180;   // 0x180
    void* unk188;   // 0x188
    void* unk190;   // 0x190
    void* unk198;   // 0x198
    void* unk1A0;   // 0x1a0
    void* unk1A8;   // 0x1a8
    void* unk1B0;   // 0x1b0
    void* unk1B8;   // 0x1b8
    void* unk1C0;   // 0x1c0
    void* unk1C8;   // 0x1c8
    void* unk1D0;   // 0x1d0
    void* unk1D8;   // 0x1d8
    void* unk1E0;   // 0x1e0
    void* unk1E8;   // 0x1e8
    void* unk1F0;   // 0x1f0
    void* unk1F8;   // 0x1f8
    void* unk200;   // 0x200
    void* unk208;   // 0x208
    void* unk210;   // 0x210
    void* unk218;   // 0x218
    void* unk220;   // 0x220
    void* unk228;   // 0x228
    void* unk230;   // 0x230
    void* unk238;   // 0x238
    void* unk240;   // 0x240
    void* unk248;   // 0x248
    void* unk250;   // 0x250
    void* unk258;   // 0x258
    void* unk260;   // 0x260
    void* unk268;   // 0x268
    void* unk270;   // 0x270
    void* unk278;   // 0x278
    void* unk280;   // 0x280
    void* unk288;   // 0x288
    void* unk290;   // 0x290
    void* unk298;   // 0x298
    void* unk2A0;   // 0x2a0
    void* unk2A8;   // 0x2a8
    void* unk2B0;   // 0x2b0
    void* unk2B8;   // 0x2b8
    void* unk2C0;   // 0x2c0
    void* unk2C8;   // 0x2c8
    void* unk2D0;   // 0x2d0
    void* unk2D8;   // 0x2d8
    void* unk2E0;   // 0x2e0
    void* unk2E8;   // 0x2e8
    void* unk2F0;   // 0x2f0
    void* unk2F8;   // 0x2f8
    AIProcess* pCurrentProcess;   // 0x300
    void* unk308;   // 0x308
    void* unk310;   // 0x310
    void* unk318;   // 0x318
    void* unk320;   // 0x320
    void* unk328;   // 0x328
    void* unk330;   // 0x330
    void* unk338;   // 0x338
    void* unk340;   // 0x340
    void* unk348;   // 0x348
    void* unk350;   // 0x350
    void* unk358;   // 0x358
    void* unk360;   // 0x360
    void* unk368;   // 0x368
    void* unk370;   // 0x370
    void* unk378;   // 0x378
    void* unk380;   // 0x380
    void* unk388;   // 0x388
    void* unk390;   // 0x390
    void* unk398;   // 0x398
    void* unk3A0;   // 0x3a0
    void* unk3A8;   // 0x3a8
    void* unk3B0;   // 0x3b0
    void* unk3B8;   // 0x3b8
    void* unk3C0;   // 0x3c0
    void* unk3C8;   // 0x3c8
    void* unk3D0;   // 0x3d0
    void* unk3D8;   // 0x3d8
    void* unk3E0;   // 0x3e0
    void* unk3E8;   // 0x3e8
    void* unk3F0;   // 0x3f0
    void* unk3F8;   // 0x3f8
    void* unk400;   // 0x400
    void* unk408;   // 0x408
    void* unk410;   // 0x410
    TESRace* pRace;   // 0x418
};

// src: PC_PDB_2019 0x140d898a0
void Actor::GetEyeAngles(float& arfEyeHeading, float& arfEyeLooking) const
{
    NiPoint3 eyeVector;
    NiPoint3 headForwardVector;
    // Q14: the node never aliases this function's frame, so the scheduler may store eyeVector.x before the
    // later matrix loads; without __restrict the store waits for the last load through the node (one slot off)
    NiAVObject* __restrict pHeadNode;
    int iEyeAxis;
    if (GetCurrentProcess())
    {
        pHeadNode = FUN_140e78520(GetCurrentProcess());
        if (pHeadNode)
        {
            iEyeAxis = (GetRace()->uiHeadAxisFlags >> 5) & 3;
            if (iEyeAxis != 3)
            {
                headForwardVector = NiPoint3::ZERO;
                (&headForwardVector.x)[iEyeAxis] = 1.0f;
                eyeVector = pHeadNode->m_kWorld.m_Rotate * headForwardVector;
                CombatUtilities::GetAimAnglesFromVector(eyeVector, arfEyeHeading, arfEyeLooking);
                return;
            }
        }
    }
    arfEyeHeading = GetAimHeading();
    arfEyeLooking = GetAimLooking();
}
}   // namespace f4m_140d898a0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
