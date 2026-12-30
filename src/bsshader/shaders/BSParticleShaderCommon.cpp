// Functions of bsshader/shaders/BSParticleShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <new>
#include <process.h>
#include <stdlib.h>
#include <intrin.h>
#include <math.h>
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>
#include <algorithm>

// @f4 0x14291ba80  bsshader/shaders/BSParticleShaderCommon.cpp:29
extern const char str_Add_your_constant_to_BSLightingShaderTec[];

const char* BSParticleShaderTechniques_GetString(uint32_t auiIndex)
{
    switch (auiIndex)
    {
    case 0: return "Particles";
    case 1: return "ParticlesGryColor";
    case 2: return "ParticlesGryAlpha";
    case 3: return "ParticlesGryColorAlpha";
    case 4: return "EnvCubeSnow";
    case 5: return "EnvCubeRain";
    default: return str_Add_your_constant_to_BSLightingShaderTec;
    }
}

// @f4 0x14291bb00  bsshader/shaders/BSParticleShaderCommon.cpp:47
extern const char str_Velocity[];  // "Velocity"
extern const char str_WorldViewProj[];  // "WorldViewProj"
extern const char str_Add_your_constant_to_BSLightingShaderVer[];  // "Add-your-constant-to-BSLightingShaderVertexConstants::GetString()"
extern const char str_ScaleAdjust[];  // "ScaleAdjust"
extern const char str_fVars0[];  // "fVars0"
extern const char str_fVars1[];  // "fVars1"
extern const char str_fVars2[];  // "fVars2"
extern const char str_fVars3[];  // "fVars3"
extern const char str_fVars4[];  // "fVars4"
extern const char str_Color1[];  // "Color1"
extern const char str_Color2[];  // "Color2"
extern const char str_Color3[];  // "Color3"
extern const char str_Acceleration[];  // "Acceleration"
extern const char str_Wind[];  // "Wind"

// BSLightingShaderVertexConstants::GetString  // src: STRING "Add-your-constant-to-BSLightingShaderVertexConstants::GetString()"
const char* BSLightingShaderVertexConstants_GetString(uint32_t auiIndex)
{
    switch (auiIndex) {
    case 0: return str_WorldViewProj;
    case 1: return str_fVars0;
    case 2: return str_fVars1;
    case 3: return str_fVars2;
    case 4: return str_fVars3;
    case 5: return str_fVars4;
    case 6: return str_Color1;
    case 7: return str_Color2;
    case 8: return str_Color3;
    case 9: return str_Velocity;
    case 10: return str_Acceleration;
    case 11: return str_ScaleAdjust;
    case 12: return str_Wind;
    default: return str_Add_your_constant_to_BSLightingShaderVer;
    }
}

// @f4 0x14291bbd0  bsshader/shaders/BSParticleShaderCommon.cpp:72
// src: reasoned name unknown; kept as the placeholder.
// Maps a 13-value kind to a category: kind 0 -> 4, kinds 1-12 -> 1, anything else -> 0.

uint32_t BSParticleShaderVertexConstants_GetSize(uint32_t auiIndex)
{
    switch (auiIndex)
    {
    case 0:
        return 4;
    case 1:
        return 1;
    case 2:
        return 1;
    case 3:
        return 1;
    case 4:
        return 1;
    case 5:
        return 1;
    case 6:
        return 1;
    case 7:
        return 1;
    case 8:
        return 1;
    case 9:
        return 1;
    case 10:
        return 1;
    case 11:
        return 1;
    case 12:
        return 1;
    default:
        return 0;
    }
}

// @f4 0x14291bc40  bsshader/shaders/BSParticleShaderCommon.cpp:97
// BSParticleShaderPixelConstants_GetString: returns the name of a shader constant by its index; an index without a name gets the text asking
// for the constant to be added.

const char* BSParticleShaderPixelConstants_GetString(uint32_t auiIndex)
{
    switch (auiIndex)
    {
    case 0:
        return "ColorScale";
    default:
        return "Add-your-constant-to-BSLightingShaderPixelConstants::GetString()";
    }
}

// @f4 0x14291bc60  bsshader/shaders/BSParticleShaderCommon.cpp:109
// Returns 1 when the given value is zero, 0 otherwise.
int BSParticleShaderPixelConstants_GetSize(int auiIndex)
{
    return auiIndex == 0;
}

// @f4 0x14291bc70  bsshader/shaders/BSParticleShaderCommon.cpp:121
extern const char str_Add_your_constant_to_BSLightingShaderSam[];

// The name of texture slot index (0 "SourceTexture", 1 "GrayscaleTexture").
const char* BSParticleShaderSamplers_GetString(uint32_t auiIndex)
{
    switch (auiIndex) {
    case 0:
        return "SourceTexture";
    case 1:
        return "GrayscaleTexture";
    }
    return str_Add_your_constant_to_BSLightingShaderSam;
}

// @f4 0x14291bca0  bsshader/shaders/BSParticleShaderCommon.cpp:140
// A preprocessor define handed to the shader compiler (the layout of D3D_SHADER_MACRO): name and value.
struct ShaderMacro
{
	const char* m_name;        // 00
	const char* m_definition;  // 08

	ShaderMacro() {}
	ShaderMacro(const char* a_name, const char* a_definition) : m_name(a_name), m_definition(a_definition) {}
};

// Fills the defines of one shader variant (1 to 5) and ends the list with an empty entry; returns the list.
// Fills the defines of one shader variant (1 to 5) and ends the list with an empty entry; returns the list.
ShaderMacro* BSParticleShaderMacros_Get(unsigned int auiTechniqueID, ShaderMacro* apMacros)
{
	unsigned int count = 0;
	switch (auiTechniqueID)
	{
	case 1:
		count = 1;
		apMacros[0].m_name = "GRAYSCALE_TO_COLOR";
		apMacros[0].m_definition = "";
		break;
	case 2:
		count = 1;
		apMacros[0].m_name = "GRAYSCALE_TO_ALPHA";
		apMacros[0].m_definition = "";
		break;
	case 3:
		apMacros[count].m_name = "GRAYSCALE_TO_COLOR";
		apMacros[count++].m_definition = "";
		apMacros[count].m_name = "GRAYSCALE_TO_ALPHA";
		apMacros[count++].m_definition = "";
		break;
	case 4:
		apMacros[count++] = ShaderMacro("ENVCUBE", "");
		apMacros[count++] = ShaderMacro("SNOW", "");
		break;
	case 5:
		apMacros[count++] = ShaderMacro("ENVCUBE", "");
		apMacros[count++] = ShaderMacro("RAIN", "");
		break;
	}
	apMacros[count].m_name = 0;
	apMacros[count].m_definition = 0;
	return apMacros;
}

// @f4 0x14291bdb0  bsshader/shaders/BSParticleShaderCommon.cpp:180
uint32_t BSParticleShaderMacros_GetVertexShaderID(uint32_t auiID)
{
    uint32_t result = auiID;
    if (auiID - 1 <= 2)
    {
        result = 0;
    }
    return result;
}

// @f4 0x14291bdd0  bsshader/shaders/BSParticleShaderCommon.cpp:194
// Returns argument 1 unchanged.
int BSParticleShaderMacros_GetPixelShaderID(unsigned int auiID) { return auiID; }

// @f4 0x14291bde0  bsshader/shaders/BSParticleShaderCommon.cpp:200
// mov eax, 7. // src: reasoned name

int BSParticleShaderMacros_GetShaderVersion(void)
{
    return 7;
}

// @f4 0x14291cb80
class Task {
public:
    virtual void Unk00();
    virtual int Run(void* argument);  // slot 1
};
struct Job {
    char pad00[8];
    int32_t result;          // 08
    char pad0c[4];
    Task* task;    // 10
    void* argument;          // 18
    int32_t state;           // 20
    char pad24[0xc];
    CRITICAL_SECTION* lock;  // 30
};

// Runs the job's task (slot 1) with its argument, marking it running (1) and then done (2) under its lock.
int Umbra_Thread_run_helper(Job* job)
{
    EnterCriticalSection(job->lock);
    job->state = 1;
    LeaveCriticalSection(job->lock);
    job->result = job->task->Run(job->argument);
    EnterCriticalSection(job->lock);
    job->state = 2;
    LeaveCriticalSection(job->lock);
    return 0;
}

// @f4 0x14291cfa0
// Builds the final padded block(s) of a 64-byte-block hash: the trailing bytes, a 0x80 marker, zero fill and the
// message length in bits as a big-endian 64-bit value. Returns the number of 64-byte blocks written.
size_t Umbra_sha1Hash_helper(const uint8_t* data, size_t length, uint8_t* out)
{
    size_t remaining = length & 0x3f;
    size_t extraBlock = remaining + 9 > 0x40;
    size_t blocks = extraBlock + 1;
    size_t padding = blocks * 0x40 - remaining - 9;
    const uint8_t* tail = data + (length & ~static_cast<size_t>(0x3f));
    while (remaining)
    {
        *out++ = *tail++;
        --remaining;
    }
    *out++ = 0x80;
    for (size_t i = 0; i < padding; ++i)
        *out++ = 0;
    uint64_t bits = length * 8;
    *out++ = static_cast<uint8_t>(bits >> 56);
    *out++ = static_cast<uint8_t>(bits >> 48);
    *out++ = static_cast<uint8_t>(bits >> 40);
    *out++ = static_cast<uint8_t>(bits >> 32);
    *out++ = static_cast<uint8_t>(bits >> 24);
    *out++ = static_cast<uint8_t>(bits >> 16);
    *out++ = static_cast<uint8_t>(bits >> 8);
    *out = static_cast<uint8_t>(bits);
    return blocks;
}

// @f4 0x14291da00
namespace f4m_14291da00 {
// src: REASONED rotates the 32-bit value left by the requested count.
uint32_t RotateDwordLeft(uint32_t value, int count) {
    return _rotl(value, count);
}
}   // namespace f4m_14291da00

// @f4 0x14291dab0
// Returns the bits of a float as an integer.
uint32_t FloatToBits(float value)
{
    return *reinterpret_cast<uint32_t*>(&value);
}

// @f4 0x14291dac0
// Umbra float vector and axis-aligned box.
struct UmbraVec3
{
    float x, y, z;
};

struct UmbraAABB
{
    UmbraVec3 mn, mx;
};

inline int SignBit(const float& value, int mask)
{
    return (*reinterpret_cast<const int*>(&value) >> 31) & mask;
}

// src: reasoned name (sets one bit for each box plane the point lies outside of)
int UmbraAABB_ComputeOutcode(const UmbraAABB& box, const UmbraVec3& p)
{
    float maxX = box.mx.x - p.x;
    float maxY = box.mx.y - p.y;
    float maxZ = box.mx.z - p.z;
    float minX = p.x - box.mn.x;
    float minY = p.y - box.mn.y;
    float minZ = p.z - box.mn.z;
    return SignBit(maxX, 1) | SignBit(maxY, 2) | SignBit(maxZ, 4) | SignBit(minX, 8) | SignBit(minY, 0x10) |
           SignBit(minZ, 0x20);
}

// @f4 0x14291f520
// Target: SignedTetrahedronVolume (235 bytes)
// Signed volume (scalar triple product) of points a,b,c relative to d.
struct V { float x, y, z;
  V operator-(const V& o) const { V r; r.x = x - o.x; r.y = y - o.y; r.z = z - o.z; return r; }
};
float SignedTetrahedronVolume(const V& a, const V& b, const V& c, const V& d)
{
    V A = a - d, B = b - d, C = c - d;
    return A.x * (B.y * C.z - B.z * C.y) + B.x * (C.y * A.z - C.z * A.y) + C.x * (A.y * B.z - A.z * B.y);
}

// @f4 0x14291f610
// Reasoned layouts: three floats; a box as its min and max corners.
struct Vec3 {
    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vec3(const Vec3& o) : x(o.x), y(o.y), z(o.z) {}

    float& operator[](int i) { return (&x)[i]; }
    const float& operator[](int i) const { return (&x)[i]; }

    float x, y, z;
};

struct Box {
    Vec3 kMin;  // 00
    Vec3 kMax;  // 0C
};

// The box corners nearest to and farthest along a direction.
struct BoxExtremes {
    BoxExtremes(const Vec3& arNear, const Vec3& arFar) : kNear(arNear), kFar(arFar) {}

    Vec3 kNear;  // 00
    Vec3 kFar;   // 0C
};

// src: PC_PDB_2019 0x14291f610 (no symbol): for each axis, the corner component the direction points away from
// (near) and towards (far); a negative direction component is detected from its sign bit.
BoxExtremes GetBoxExtremesAlong(const Box& arBox, const Vec3& arDir)
{
    Vec3 kNear;
    Vec3 kFar;
    for (int i = 0; i < 3; ++i) {
        float fComponent = arDir[i];
        if ((*reinterpret_cast<unsigned int*>(&fComponent) & 0x80000000) == 0) {
            kNear[i] = arBox.kMin[i];
            kFar[i] = arBox.kMax[i];
        } else {
            kFar[i] = arBox.kMin[i];
            kNear[i] = arBox.kMax[i];
        }
    }
    return BoxExtremes(kNear, kFar);
}

// @f4 0x14291f7f0
extern const __m128 Umbra_RasterizerImpl_processTileBlocks_data; // the listing's per-sample offset vector, bound by address

inline unsigned coveredRow(__m128 a, __m128 b, __m128 c, __m128 d) {
    return _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a, b), c), d));
}

// src: unnamed (no pdb.json); the 4x4 tile edge-sample block of the rasterizer family (submitted/0x142921bb0 inlines
// the same block): four edges, four rows, one 16-bit coverage mask
unsigned GetTileCoverageMask4x4(const __m128 &position, const __m128 &slopeX, const __m128 &slopeY) {
    const __m128 aBase = _mm_shuffle_ps(position, position, 0x00);
    const __m128 aX = _mm_shuffle_ps(slopeX, slopeX, 0x00);
    const __m128 aY = _mm_shuffle_ps(slopeY, slopeY, 0x00);
    const __m128 a = _mm_add_ps(_mm_mul_ps(aX, Umbra_RasterizerImpl_processTileBlocks_data), aBase);
    const __m128 a1 = _mm_add_ps(a, aY);
    const __m128 a2 = _mm_add_ps(a1, aY);
    const __m128 a3 = _mm_add_ps(a2, aY);
    const __m128 bBase = _mm_shuffle_ps(position, position, 0x55);
    const __m128 bX = _mm_shuffle_ps(slopeX, slopeX, 0x55);
    const __m128 bY = _mm_shuffle_ps(slopeY, slopeY, 0x55);
    const __m128 b = _mm_add_ps(_mm_mul_ps(bX, Umbra_RasterizerImpl_processTileBlocks_data), bBase);
    const __m128 b1 = _mm_add_ps(b, bY);
    const __m128 b2 = _mm_add_ps(b1, bY);
    const __m128 b3 = _mm_add_ps(b2, bY);
    const __m128 cBase = _mm_shuffle_ps(position, position, 0xaa);
    const __m128 cX = _mm_shuffle_ps(slopeX, slopeX, 0xaa);
    const __m128 cY = _mm_shuffle_ps(slopeY, slopeY, 0xaa);
    const __m128 c = _mm_add_ps(_mm_mul_ps(cX, Umbra_RasterizerImpl_processTileBlocks_data), cBase);
    const __m128 c1 = _mm_add_ps(c, cY);
    const __m128 c2 = _mm_add_ps(c1, cY);
    const __m128 c3 = _mm_add_ps(c2, cY);
    const __m128 dBase = _mm_shuffle_ps(position, position, 0xff);
    const __m128 dX = _mm_shuffle_ps(slopeX, slopeX, 0xff);
    const __m128 dY = _mm_shuffle_ps(slopeY, slopeY, 0xff);
    const __m128 d = _mm_add_ps(_mm_mul_ps(dX, Umbra_RasterizerImpl_processTileBlocks_data), dBase);
    const __m128 d1 = _mm_add_ps(d, dY);
    const __m128 d2 = _mm_add_ps(d1, dY);
    const __m128 d3 = _mm_add_ps(d2, dY);
    const unsigned row0 = coveredRow(a, b, c, d);
    const unsigned row1 = coveredRow(a1, b1, c1, d1);
    const unsigned row2 = coveredRow(a2, b2, c2, d2);
    const unsigned row3 = coveredRow(a3, b3, c3, d3);
    return ((((((row3 << 4) | row2) << 4) | row1) << 4) | row0);
}

// @f4 0x1429202a0
// Clears the bits in [first, last) of a packed bit array.
void ClearBitRangeRaster(uint32_t* bits, int first, int last)
{
    int remaining = last - first;
    uint32_t* word = bits + (first >> 5);
    int shift = first & 0x1f;
    uint32_t mask = ~((1u << shift) - 1);
    if (mask != 0xffffffffu && ((first ^ last) & 0xffffffe0) != 0)
    {
        *word++ &= ~mask;
        remaining += shift - 0x20;
        mask = 0xffffffffu;
    }
    if (remaining >= 0x20)
    {
        uint64_t count = (uint32_t)remaining >> 5;
        __stosd((unsigned long*)word, 0, count);
        word += count;
        remaining -= (int)count * 0x20;
    }
    if (remaining != 0)
        *word &= ~(((1u << (last & 0x1f)) - 1) & mask);
}
