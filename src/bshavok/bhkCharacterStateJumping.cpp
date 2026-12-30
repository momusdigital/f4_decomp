// Functions of bshavok/bhkCharacterStateJumping in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "types/hknpCharacterState.h"

// @f4 0x141e15580  bshavok/bhkCharacterStateJumping.cpp:18
struct bhkCharacterStateJumping
{
	void** pVtable;
	unsigned int m_memSizeAndRefCount;
};
extern void* bhkCharacterStateJumping_vftable[];

bhkCharacterStateJumping* bhkCharacterStateJumping_ctor(bhkCharacterStateJumping* apThis)
{
	apThis->m_memSizeAndRefCount = 0xffff0001;
	apThis->pVtable = bhkCharacterStateJumping_vftable;
	return apThis;
}

// @f4 0x141e155a0  bshavok/bhkCharacterStateJumping.cpp:26
class bhkCharacterStateJumping;

unsigned int bhkCharacterStateJumping_getType(const bhkCharacterStateJumping*)
{
    return hknpCharacterState::HK_CHARACTER_JUMPING;
}

// @f4 0x141e157b0
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCharacterStateJumping; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCharacterStateJumping(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 16 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}

// @f4 0x142b147b0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_bhkCharacterStateJumping;
extern float fBS2HkScaleSC_bhkCharacterStateJumping;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateJumping()
{
    fBS2HkScaleSC_bhkCharacterStateJumping = 1.0f / fHk2BSScaleSC_bhkCharacterStateJumping;
}

// @f4 0x142b147d0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_bhkCharacterStateJumping;
extern float vBS2HkScaleSC_bhkCharacterStateJumping;
extern float vBS2HkScaleSC_m128_f32_1_bhkCharacterStateJumping;
extern float vBS2HkScaleSC_m128_f32_2_bhkCharacterStateJumping;

void init_bhkConvert_vBS2HkScaleSC_bhkCharacterStateJumping()
{
	vBS2HkScaleSC_bhkCharacterStateJumping = fBS2HkScaleSC_bhkCharacterStateJumping;
	vBS2HkScaleSC_m128_f32_1_bhkCharacterStateJumping = fBS2HkScaleSC_bhkCharacterStateJumping;
	vBS2HkScaleSC_m128_f32_2_bhkCharacterStateJumping = fBS2HkScaleSC_bhkCharacterStateJumping;
}
