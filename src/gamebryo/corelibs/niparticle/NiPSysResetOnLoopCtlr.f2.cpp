// Functions of gamebryo/corelibs/niparticle/NiPSysResetOnLoopCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include <math.h>
#include <cmath>

// @f4 0x141c77e40  gamebryo/corelibs/niparticle/NiPSysResetOnLoopCtlr.cpp:29
// The sentinel value marking an unset timer.  src: reasoned name
extern "C" float real_ff7fffff;

// Checks the controller state for the current time.  src: traced callee
extern "C" bool NiTimeController_DontDoUpdate(void* self, float time);

// The reset target.  src: reasoned name
struct ResetTarget {
    uint8_t pad00[0x19c];  // 0x19c
    uint8_t reset;         // 0x19c
};

// The controller being updated.  src: reasoned name
struct NiPSysResetOnLoopCtlr {
    uint8_t pad00[0x10];  // 0x010
    uint16_t m_uFlags;       // 0x010
    uint8_t pad12[0x1e];  // 0x012
    float m_fScaledTime;        // 0x030
    uint8_t pad34[0x04];  // 0x034
    ResetTarget* m_pkTarget;  // 0x038
    uint8_t pad40[0x08];  // 0x040
    float m_fLastScaledTime;       // 0x048
};

// Resets the loop controller when the time wraps.  src: reasoned name
void NiPSysResetOnLoopCtlr_Update(NiPSysResetOnLoopCtlr* self, float* UpdateData)
{
    self->m_uFlags &= 0xfff9;

    if (self->m_pkTarget == NULL)
        return;

    if (NiTimeController_DontDoUpdate(self, *UpdateData))
        return;

    if (real_ff7fffff == self->m_fLastScaledTime)
        self->m_fLastScaledTime = self->m_fScaledTime;

    if (self->m_fLastScaledTime > self->m_fScaledTime)
        self->m_pkTarget->reset = 1;

    self->m_fLastScaledTime = self->m_fScaledTime;
}

// @f4 0x142af3c00  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysResetOnLoopCtlr;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysResetOnLoopCtlr()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysResetOnLoopCtlr = result;
}

// @f4 0x142af3c20  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysResetOnLoopCtlr;

void init_ISQRT_FACTOR_NiPSysResetOnLoopCtlr()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysResetOnLoopCtlr = result;
}
