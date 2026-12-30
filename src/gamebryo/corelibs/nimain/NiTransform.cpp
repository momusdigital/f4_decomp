// Functions of gamebryo/corelibs/nimain/NiTransform in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <math.h>
#include <DirectXMath.h>
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141b8fdd0  gamebryo/corelibs/nimain/NiTransform.cpp:38
namespace ns_NiTransform_MakeIdentity {
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPt)
    {
        x = arPt.x;
        y = arPt.y;
        z = arPt.z;
        return *this;
    }

    float x, y, z;
};

extern NiPoint3 NiPoint3_ZERO;      // NiPoint3::ZERO

class NiPoint4
{
public:
    __m128 m_pt;
};

class NiMatrix3
{
public:
    NiMatrix3(__m128 aRow0, __m128 aRow1, __m128 aRow2)
    {
        m_pEntry[0].m_pt = aRow0;
        m_pEntry[1].m_pt = aRow1;
        m_pEntry[2].m_pt = aRow2;
    }

    NiPoint4 m_pEntry[3];
};

// the identity rows (1,0,0,0) (0,1,0,0) (0,0,1,0)
extern const __m128 DirectX_g_XMIdentityR0;
extern const __m128 DirectX_g_XMIdentityR1;
extern const __m128 DirectX_g_XMIdentityR2;

class NiTransform
{
public:
    void MakeIdentity();

    NiMatrix3 m_Rotate;         // 0x00
    NiPoint3 m_Translate;       // 0x30
    float m_fScale;             // 0x3c
};

// src: PC_PDB_2019 0x141b8fdd0
void NiTransform::MakeIdentity()
{
    m_Rotate = NiMatrix3(DirectX_g_XMIdentityR0, DirectX_g_XMIdentityR1, DirectX_g_XMIdentityR2);
    m_Translate = NiPoint3_ZERO;
    m_fScale = 1.0f;
}
}   // namespace ns_NiTransform_MakeIdentity

// @f4 0x141b8ff80  gamebryo/corelibs/nimain/NiTransform.cpp:70
class NiTransform {
public:
    void TransformPoints(unsigned short count, const float* input, float* output) const;

private:
    float m_rotation[3][4];
    NiPoint3 m_translation;
    float m_scale;
};

// src: PC_PDB_2019 0x141b8ff80
void NiTransform::TransformPoints(unsigned short count, const float* input, float* output) const
{
    for (unsigned short i = 0; i < count; ++i, input += 3, output += 3) {
        output[0] = (input[0] * m_rotation[0][0] + input[1] * m_rotation[1][0] +
                     m_rotation[2][0] * input[2]) * m_scale + m_translation.x;
        output[1] = (input[1] * m_rotation[1][1] + m_rotation[0][1] * input[0] +
                     m_rotation[2][1] * input[2]) * m_scale + m_translation.y;
        output[2] = (input[1] * m_rotation[1][2] + input[0] * m_rotation[0][2] +
                     input[2] * m_rotation[2][2]) * m_scale + m_translation.z;
    }
}

// @f4 0x141b90070  gamebryo/corelibs/nimain/NiTransform.cpp:91
// Helpers that read a rotation matrix and a translation vector from the source cursor.
void NiMatrix3_LoadBinary(void* dest, void* owner);
void NiPoint3_LoadBinary(void* dest, void* owner);

// Read cursor stored by the source object. src: RTTI (virtual read at vtable slot 5)
struct LoadStream
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual uint64_t read(void* dst, uint32_t size) = 0;

    uint64_t bytesRead; // +0x08
};

// Source object that owns the read cursor. src: reasoned name
struct StreamOwner
{
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018;
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8;
    uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8;
    uint64_t unk0E0; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8;
    uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138;
    uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158;
    uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178;
    uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198;
    uint64_t unk1A0; uint64_t unk1A8; uint64_t unk1B0; uint64_t unk1B8;
    uint64_t unk1C0; uint64_t unk1C8; uint64_t unk1D0; uint64_t unk1D8;
    uint64_t unk1E0; uint64_t unk1E8; uint64_t unk1F0; uint64_t unk1F8;
    uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218;
    uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238;
    uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258;
    uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278;
    uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298;
    uint64_t unk2A0; uint64_t unk2A8; uint64_t unk2B0; uint64_t unk2B8;
    uint64_t unk2C0; uint64_t unk2C8; uint64_t unk2D0; uint64_t unk2D8;
    uint64_t unk2E0; uint64_t unk2E8; uint64_t unk2F0; uint64_t unk2F8;
    uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318;
    uint64_t unk320; uint64_t unk328; uint64_t unk330; uint64_t unk338;
    uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358;
    uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378;
    uint64_t unk380; uint64_t unk388; uint64_t unk390;

    LoadStream* stream; // +0x398
};

// Transform loaded from the cursor: rotation matrix, translation, uniform scale. src: reasoned name
struct Transform
{
    float m00, m01, m02, m10, m11, m12, m20, m21, m22; // +0x00
    float unk24, unk28, unk2C;                          // +0x24
    float posX, posY, posZ;                             // +0x30
    float scale;                                        // +0x3C
};

// Reads the matrix, translation and scale of a transform from the source cursor.
// src: reasoned name (helper calls and vtable slot at 0x141b90070)
void NiTransform_LoadBinary(Transform* self, StreamOwner* src)
{
    NiMatrix3_LoadBinary(self, src);
    NiPoint3_LoadBinary(&self->posX, src);
    LoadStream* stream = src->stream;
    stream->bytesRead += stream->read(&self->scale, 4);
}

// @f4 0x141b900c0  gamebryo/corelibs/nimain/NiTransform.cpp:99
extern "C" void NiMatrix3_SaveBinary(void* self);
extern "C" void NiPoint3_SaveBinary(void* self, void* param);

struct VTable {
    void* entries[6];
    uint64_t (*func30)(void* self, void* dest, uint32_t size);
};

struct Object {
    void* vtable;
    uint64_t unk08;
};

struct Stream {
    VTable* vtable;
    uint64_t offset;
};

struct Arg {
    uint8_t unk00[0x3a0];
    Stream* stream;
};

struct Target {
    uint8_t unk00[0x30];
    uint32_t unk30;
    uint8_t unk34[8];
    uint32_t unk3c;
};

extern "C" void NiTransform_SaveBinary(Target* self, Arg* arg)
{
    NiMatrix3_SaveBinary(self);
    NiPoint3_SaveBinary(&self->unk30, arg);
    Stream* stream = arg->stream;
    uint64_t written = stream->vtable->func30(stream, &self->unk3c, 4);
    stream->offset += written;
}

// @f4 0x142aee8f0  gamebryo/corelibs/nimain/NiTransform.cpp:24
extern __m128 xmm_00000000000000003f80000000000000;
extern __m128 xmm_000000003f8000000000000000000000;
extern __m128 xmm_0000000000000000000000003f800000;
extern __m128 xmm_3f800000000000000000000000000000;
extern __m128 NiTransform_IDENTITY;
extern __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x;
extern __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x;
extern __m128 NiTransform_IDENTITY_m_Translate_x;

__m128 init_NiTransform_IDENTITY()
{
    NiTransform_IDENTITY = xmm_0000000000000000000000003f800000;
    NiTransform_IDENTITY_m_Translate_x = xmm_3f800000000000000000000000000000;
    NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x = xmm_00000000000000003f80000000000000;
    NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x = xmm_000000003f8000000000000000000000;
    return xmm_3f800000000000000000000000000000;
}

// @f4 0x142aee930  gamebryo/corelibs/nimain/NiTransform.cpp:34
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float NiTransform_PlayerAdjust;
extern float NiTransform_PlayerAdjust_y;
extern float NiTransform_PlayerAdjust_z;

void init_NiTransform_PlayerAdjust()
{
    NiTransform_PlayerAdjust = NiPoint3_ZERO;
    NiTransform_PlayerAdjust_y = NiPoint3_ZERO_y;
    NiTransform_PlayerAdjust_z = NiPoint3_ZERO_z;
}

// @f4 0x142aee970  gamebryo/corelibs/nimain/NiTransform.cpp:31
extern __declspec(align(16)) unsigned char NiTransform_ZERO[];
extern __declspec(align(16)) unsigned char NiTransform_ZERO_m_Rotate_m_pEntry_1_v_x[];
extern __declspec(align(16)) unsigned char NiTransform_ZERO_m_Rotate_m_pEntry_2_v_x[];
extern __declspec(align(16)) unsigned char NiTransform_ZERO_m_Translate_x[];

// Zeroes four aligned 16-byte globals and returns 0.0f.
// Q14: each zero is spelled differently so cl keeps three separate xorps registers (as in the original).
float init_NiTransform_ZERO(void)
{
    __m128 zA = _mm_setzero_ps();
    __m128 zB = _mm_set1_ps(0.0f);
    __m128 zC = _mm_set_ps(0.0f, 0.0f, 0.0f, 0.0f);
    *(__m128*)NiTransform_ZERO = zA;
    *(__m128*)NiTransform_ZERO_m_Rotate_m_pEntry_1_v_x = zB;
    *(__m128*)NiTransform_ZERO_m_Rotate_m_pEntry_2_v_x = zC;
    *(__m128*)NiTransform_ZERO_m_Translate_x = zA;
    return _mm_cvtss_f32(zA);
}
