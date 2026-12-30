// Functions of game/ai/combat/Explosion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/RefCounted.h"
#include "TESObjectREFR.h"

// @f4 0x140fafd30  game/ai/combat/Explosion.cpp:1999
extern "C" float appTimer_fDelta;
extern "C" float fHitEffectThresholdMod_uValue_str;
extern "C" void* TESObjectLIGH_GenDynamic(void* a, void* b, void* c, int d, uint8_t e, uint8_t f, void* g, float h, uint8_t i);

class NiLight;
struct Explosion {
    uint8_t unk00[0xe0];
    uint8_t* data_pObjectReference;
    uint8_t unk_e8[0x4a0];
    void* spLight;
};

extern "C" void Explosion_AttachLight(Explosion* self)
{
    if (appTimer_fDelta < fHitEffectThresholdMod_uValue_str) {
        void** vtbl = *reinterpret_cast<void***>(self);
        void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(self);
        if (r != nullptr) {
            uint8_t* p = self->data_pObjectReference;
            void* rdi = *reinterpret_cast<void**>(p + 0xd8);
            if (rdi != nullptr) {
                void** vtbl2 = *reinterpret_cast<void***>(self);
                void* r2 = reinterpret_cast<void*(*)(void*)>(vtbl2[0x8c])(self);
                void* rax = TESObjectLIGH_GenDynamic(rdi, self, r2, 0, 1, 0, nullptr, 0.0f, 0);
                void* rcx = self->spLight;
                if (rcx != rax) {
                    if (rax != nullptr) {
                        _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
                    }
                    self->spLight = rax;
                    if (rcx != nullptr) {
                        if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx)->refCount) == 0) {
                            reinterpret_cast<TESObjectREFR*>(rcx)->GetFormComponentType();
                        }
                    }
                }
            }
        }
    }
}
