// Functions of bshavok/bhkCharacterStateFloating in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "types/hknpCharacterState.h"

// @f4 0x141e14ac0  bshavok/bhkCharacterStateFloating.cpp:23
struct bhkCharacterStateFloating
{
	void** pVtable;
	unsigned int m_memSizeAndRefCount;
};
extern void* bhkCharacterStateFloating_vftable[];

bhkCharacterStateFloating* bhkCharacterStateFloating_ctor(bhkCharacterStateFloating* apThis)
{
	apThis->m_memSizeAndRefCount = 0xffff0001;
	apThis->pVtable = bhkCharacterStateFloating_vftable;
	return apThis;
}

// @f4 0x141e14ae0  bshavok/bhkCharacterStateFloating.cpp:26
class bhkCharacterStateFloating;

unsigned int bhkCharacterStateFloating_getType(const bhkCharacterStateFloating*)
{
    return hknpCharacterState::HK_CHARACTER_USER_STATE_1;
}

// @f4 0x141e14d40
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCharacterStateFloating; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCharacterStateFloating(void* object, uint32_t flags) {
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

// @f4 0x142b146d0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_bhkCharacterStateFloating;
extern float fBS2HkScaleSC_bhkCharacterStateFloating;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateFloating()
{
    fBS2HkScaleSC_bhkCharacterStateFloating = 1.0f / fHk2BSScaleSC_bhkCharacterStateFloating;
}
