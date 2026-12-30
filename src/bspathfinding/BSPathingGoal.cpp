// Functions of bspathfinding/BSPathingGoal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x1425035e0  bspathfinding/BSPathingGoal.cpp:132
float BSPathingGoal_SetFaceTarget(uint64_t self, uint64_t arTarget)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arTarget);
    if (!(value1 == 0)) {
        if (!(value1 == 1)) {
            if (!((value1 + 0xfffffffeu) > 1)) {
                const uint32_t value221 = *reinterpret_cast<const uint32_t*>(arTarget + 0x4);
                *reinterpret_cast<uint32_t*>(self) = value221;
                const uint32_t value271 = *reinterpret_cast<const uint32_t*>(arTarget + 0x8);
                *reinterpret_cast<uint32_t*>(self + 0x4) = value271;
                const uint32_t value331 = *reinterpret_cast<const uint32_t*>(arTarget + 0xc);
                *reinterpret_cast<uint32_t*>(self + 0x8) = value331;
                const uint32_t value391 = *reinterpret_cast<const uint32_t*>(arTarget);
                const uint8_t value551 = *reinterpret_cast<const uint8_t*>(self + 0x3b);
                *reinterpret_cast<uint8_t*>(self + 0x3b) = (static_cast<uint8_t>((value391 == 2) ? 8 : 12) | (static_cast<uint8_t>(static_cast<uint32_t>(value551)) & 0xf3));
            }
        } else {
            *reinterpret_cast<uint8_t*>(self + 0x3b) = (*reinterpret_cast<const uint8_t*>(self + 0x3b) & 0xf7);
            *reinterpret_cast<uint8_t*>(self + 0x3b) = (*reinterpret_cast<const uint8_t*>(self + 0x3b) | 4);
            const uint32_t value781 = *reinterpret_cast<const uint32_t*>(arTarget + 0x10);
            *reinterpret_cast<uint32_t*>(self) = value781;
        }
    } else {
        *reinterpret_cast<uint8_t*>(self + 0x3b) = (*reinterpret_cast<const uint8_t*>(self + 0x3b) & 0xf3);
    }
    const float value891 = *reinterpret_cast<const float*>(arTarget + 0x18);
    const float value941 = *reinterpret_cast<const float*>(arTarget + 0x14);
    if (!(value941 >= value891)) {
        *reinterpret_cast<float*>(self + 0xc) = value941;
    } else {
        *reinterpret_cast<float*>(self + 0xc) = value891;
    }
    return value891;
}

// @f4 0x1425038b0  bspathfinding/BSPathingGoal.cpp:158
// Fills a light description from a light's settings: the light kind (bits 2-3 of +0x3b) picks the output type
// (0, 1 with the first value as radius, or 2/3 with the position), and the intensity (+0xc) goes to both output
// slots. Real names unknown.

struct Vector3u
{
    uint32_t x, y, z;
};

struct LightSource
{
    Vector3u position;   // 00
    float intensity;              // 0c
    char unk10[0x3b - 0x10];
    uint8_t flags;                // 3b
};

struct LightDesc
{
    uint32_t type;                // 00
    Vector3u position;   // 04
    uint32_t radius;              // 10
    float intensity0;             // 14
    float intensity1;             // 18
};

void FillLightDesc(const LightSource& light, LightDesc& arOutFaceTarget)
{
    switch (light.flags & 0xc) {
    case 0:
        arOutFaceTarget.type = 0;
        break;
    case 4:
        arOutFaceTarget.type = 1;
        arOutFaceTarget.radius = light.position.x;
        break;
    case 8:
    case 0xc:
        arOutFaceTarget.type = ((light.flags & 0xc) != 8) + 2;
        arOutFaceTarget.position = light.position;
        break;
    }
    arOutFaceTarget.intensity0 = arOutFaceTarget.intensity1 = light.intensity;
}

// @f4 0x142503970  bspathfinding/BSPathingGoal.cpp:23
uint64_t BSPathingLocation_Write(uint64_t);
class BSPathingStreamWrite {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_3f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_5b {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_69 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_81 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t BSPathingGoal_Write(uint64_t self, uint64_t arStream)
{
    BSPathingLocation_Write((self + 16));
    const float value3 = *reinterpret_cast<const float*>(self + 0x44);
    reinterpret_cast<BSPathingStreamWrite*>(arStream)->Invoke(value3);
    const float value6 = *reinterpret_cast<const float*>(self + 0x40);
    reinterpret_cast<DispatchInterface_32*>(arStream)->Invoke(value6);
    const float value9 = *reinterpret_cast<const float*>(self);
    reinterpret_cast<DispatchInterface_3f*>(arStream)->Invoke(value9);
    const float value12 = *reinterpret_cast<const float*>(self + 0x4);
    reinterpret_cast<DispatchInterface_4d*>(arStream)->Invoke(value12);
    const float value15 = *reinterpret_cast<const float*>(self + 0x8);
    reinterpret_cast<DispatchInterface_5b*>(arStream)->Invoke(value15);
    const float value18 = *reinterpret_cast<const float*>(self + 0xc);
    reinterpret_cast<DispatchInterface_69*>(arStream)->Invoke(value18);
    const float value21 = *reinterpret_cast<const float*>(self + 0x48);
    return reinterpret_cast<DispatchInterface_81*>(arStream)->Invoke(value21);
}

// @f4 0x142503a00  bspathfinding/BSPathingGoal.cpp:36
class BSPathingStreamRead {
public:
    virtual void Unk00();
    virtual void Serialize(void* value);
};

struct BSPathingGoal {
    float TargetPoint_x;
    float TargetPoint_y;
    float TargetPoint_z;
    float fTargetAngleTolerance;
    char sub[0x30];
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
    void Read(BSPathingStreamRead& s);
};

void BSPathingLocation_Read(void* sub);

void BSPathingGoal::Read(BSPathingStreamRead& arStream) {
    BSPathingLocation_Read(sub);
    arStream.Serialize(&fGoalRadius);
    arStream.Serialize(&fZDelta);
    arStream.Serialize(&TargetPoint_x);
    arStream.Serialize(&TargetPoint_y);
    arStream.Serialize(&TargetPoint_z);
    arStream.Serialize(&fTargetAngleTolerance);
    arStream.Serialize(&fNormalizedSpeedAtGoal);
}
