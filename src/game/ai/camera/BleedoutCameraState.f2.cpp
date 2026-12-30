// Functions of game/ai/camera/BleedoutCameraState in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "Actor.h"
#include "NiAVObject.h"
#include "types/PlayerCamera.h"

// @f4 0x141242bf0  game/ai/camera/BleedoutCameraState.cpp:171
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BleedoutCameraState_UpdateTranslation {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


class NiPoint4 {
public:
    float x;   // 0x0
    float y;   // 0x4
    float z;   // 0x8
    float w;   // 0xc
};

class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];   // 0x0
};

inline NiPoint3 operator*(const NiPoint3& arPoint, const NiMatrix3& arMatrix)
{
    return NiPoint3(arPoint.x * arMatrix.m_pEntry[0].x + arPoint.y * arMatrix.m_pEntry[1].x + arPoint.z * arMatrix.m_pEntry[2].x,
                    arPoint.x * arMatrix.m_pEntry[0].y + arPoint.y * arMatrix.m_pEntry[1].y + arPoint.z * arMatrix.m_pEntry[2].y,
                    arPoint.x * arMatrix.m_pEntry[0].z + arPoint.y * arMatrix.m_pEntry[1].z + arPoint.z * arMatrix.m_pEntry[2].z);
}


class TESCameraState {
public:
    virtual ~TESCameraState();

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    PlayerCamera* pCamera;   // 0x18
    unsigned int uiId;   // 0x20
    unsigned int uiUnk24;   // 0x24
};

class ThirdPersonState : public TESCameraState {
public:
    uint64_t uiUnk28;   // 0x28
    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    uint64_t uiUnk60;   // 0x60
    uint64_t uiUnk68;   // 0x68
    uint64_t uiUnk70;   // 0x70
    uint64_t uiUnk78;   // 0x78
    uint64_t uiUnk80;   // 0x80
    uint64_t uiUnk88;   // 0x88
    uint64_t uiUnk90;   // 0x90
    uint64_t uiUnk98;   // 0x98
    uint64_t uiUnkA0;   // 0xa0
    uint64_t uiUnkA8;   // 0xa8
    uint64_t uiUnkB0;   // 0xb0
    uint64_t uiUnkB8;   // 0xb8
    uint64_t uiUnkC0;   // 0xc0
    uint64_t uiUnkC8;   // 0xc8
    uint64_t uiUnkD0;   // 0xd0
    uint64_t uiUnkD8;   // 0xd8
    uint64_t uiUnkE0;   // 0xe0
    uint64_t uiUnkE8;   // 0xe8
    uint64_t uiUnkF0;   // 0xf0
    uint64_t uiUnkF8;   // 0xf8
    uint64_t uiUnk100;   // 0x100
    uint64_t uiUnk108;   // 0x108
    uint64_t uiUnk110;   // 0x110
    uint64_t uiUnk118;   // 0x118
    uint64_t uiUnk120;   // 0x120
    uint64_t uiUnk128;   // 0x128
    uint64_t uiUnk130;   // 0x130
    uint64_t uiUnk138;   // 0x138
};

class BleedoutCameraState : public ThirdPersonState {
public:
    void GetTargetPos(NiPoint3& arTranslation) const;
private:
    bool UpdateTranslation(NiPoint3& arTranslation, const NiMatrix3& arRotation) const;
public:
    NiMatrix3 RotationMtx;   // 0x140
    float fZoom;             // 0x170
    float fPitch;            // 0x174
    float fYaw;              // 0x178
    float fRandHeading;      // 0x17c
};

extern NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO

// src: PC_PDB_2019 0x141242bf0
bool BleedoutCameraState::UpdateTranslation(NiPoint3& arTranslation, const NiMatrix3& arRotation) const
{
    GetTargetPos(arTranslation);
    if (arTranslation == NiPoint3_ZERO)
        return true;
    arTranslation += NiPoint3(0.0f, -fZoom, 0.0f) * arRotation;
    NiPoint3 casterOrigin = arTranslation;
    GetTargetPos(casterOrigin);
    Actor* pnotUsedForBleedout = 0;
    if (pCamera->ApplyCameraCaster(casterOrigin, arTranslation, pnotUsedForBleedout, 0))
        return false;
    return true;
}
}   // namespace ns_BleedoutCameraState_UpdateTranslation
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
