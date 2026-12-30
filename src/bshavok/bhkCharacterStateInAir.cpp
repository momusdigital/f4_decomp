// Functions of bshavok/bhkCharacterStateInAir in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/Vector4.h"
#include "Setting.h"
#include "types/hknpCharacterState.h"

// @f4 0x141e14dd0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_bhkCharacterStateInAir(const Vector4* r)
{
    const __m128 estimate = _mm_rsqrt_ps(r->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(r->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}

// @f4 0x141e14e00  bshavok/bhkCharacterStateInAir.cpp:34
struct bhkCharacterStateInAir
{
	void** pVtable;
	unsigned int m_memSizeAndRefCount;
	char pad0c[0x4];
	unsigned int fMaxVelocityDelta;
};
extern void* bhkCharacterStateInAir_vftable[];

bhkCharacterStateInAir* bhkCharacterStateInAir_ctor(bhkCharacterStateInAir* apThis)
{
	apThis->m_memSizeAndRefCount = 0xffff0001;
	apThis->fMaxVelocityDelta = 0x44fa0000;
	apThis->pVtable = bhkCharacterStateInAir_vftable;
	return apThis;
}

// @f4 0x141e14e30  bshavok/bhkCharacterStateInAir.cpp:43
class bhkCharacterStateInAir;

unsigned int bhkCharacterStateInAir_getType(const bhkCharacterStateInAir*)
{
    return hknpCharacterState::HK_CHARACTER_IN_AIR;
}

// @f4 0x141e15420
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCharacterStateInAir; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCharacterStateInAir(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 24 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}

// @f4 0x142b146f0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_bhkCharacterStateInAir;
extern float fBS2HkScaleSC_bhkCharacterStateInAir;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateInAir()
{
    fBS2HkScaleSC_bhkCharacterStateInAir = 1.0f / fHk2BSScaleSC_bhkCharacterStateInAir;
}

// @f4 0x142b14780  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_bhkCharacterStateInAir;
extern float vBS2HkScaleSC_bhkCharacterStateInAir;
extern float vBS2HkScaleSC_m128_f32_1_bhkCharacterStateInAir;
extern float vBS2HkScaleSC_m128_f32_2_bhkCharacterStateInAir;

void init_bhkConvert_vBS2HkScaleSC_bhkCharacterStateInAir()
{
	vBS2HkScaleSC_bhkCharacterStateInAir = fBS2HkScaleSC_bhkCharacterStateInAir;
	vBS2HkScaleSC_m128_f32_1_bhkCharacterStateInAir = fBS2HkScaleSC_bhkCharacterStateInAir;
	vBS2HkScaleSC_m128_f32_2_bhkCharacterStateInAir = fBS2HkScaleSC_bhkCharacterStateInAir;
}

// @f4 0x142c00920


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fInAirFallingCharGravityMult;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fInAirFallingCharGravityMult:Havok" (the key of the setting at fInAirFallingCharGravityMult)
void DestroyINISetting_fInAirFallingCharGravityMult_Havok()
{
	fInAirFallingCharGravityMult = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fInAirFallingCharGravityMult));
	Setting_dtor(&fInAirFallingCharGravityMult);
}
