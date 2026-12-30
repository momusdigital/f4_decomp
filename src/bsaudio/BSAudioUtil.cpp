// Functions of bsaudio/BSAudioUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <math.h>
#include <string.h>

// @f4 0x141aedea0  bsaudio/BSAudioUtil.cpp:25
// src: reasoned; scales the float by 1000.0 and truncates it to an int. Name unknown.
int BSAudioUtil_SecondsToMilliseconds(float value)
{
    return (int)(value * 1000.0f);
}

// @f4 0x141aedec0  bsaudio/BSAudioUtil.cpp:34
// src: reasoned; clamps the value to 16 bits. Name unknown.
unsigned short BSAudioUtil_ClampFadeTimeMS(unsigned int value)
{
    return (unsigned short)(value > 0xffff ? 0xffff : value);
}

// @f4 0x141aedee0  bsaudio/BSAudioUtil.cpp:43
// src: reasoned; scales the float by 1000.0, truncates and clamps it to 0xffff. Name unknown.
unsigned int BSAudioUtil_ClampFadeTimeSeconds(float value)
{
    unsigned int v = (int)(value * 1000.0f);
    return v > 0xffff ? 0xffff : v;
}

// @f4 0x141aedf00  bsaudio/BSAudioUtil.cpp:51
extern const float fDecibelsPerMillibelC_BSAudioUtil;

// src: reasoned; the 16-bit value times the global factor. Name unknown.
float BSAudioUtil_MillibelsToDecibels(const unsigned short* value)
{
    return (float)*value * fDecibelsPerMillibelC_BSAudioUtil;
}

// @f4 0x141aedf20  bsaudio/BSAudioUtil.cpp:58
// src: reasoned; scales the float by 100.0 and truncates it to an unsigned value. Name unknown.
unsigned int BSAudioUtil_DecibelsToMillibels(float value)
{
    return (unsigned int)(value * 100.0f);
}

// @f4 0x141aedf40  bsaudio/BSAudioUtil.cpp:66
uint16_t BSAudioUtil_ClampAttenDecibels(float value)
{
    int64_t scaled = (int64_t)(value * 100.0f);
    uint16_t result = (uint16_t)scaled;
    if (result > 10000) {
        return 10000;
    }
    return result;
}

// @f4 0x141aedf70  bsaudio/BSAudioUtil.cpp:72
extern float real_3f800000;
extern float real_3727c5ac;
extern float real_44fa0000;

extern "C" float log10f(float x);

short BSAudioUtil_AmplitudeToMillibels(float x)
{
    if (x > real_3f800000) {
        x = real_3f800000;
    } else if (!(x >= real_3727c5ac)) {
        x = real_3727c5ac;
    }
    short r = (short)(int)(log10f(x) * real_44fa0000);
    if (r > 0) {
        return 0;
    }
    if (r < -10000) {
        r = -10000;
    }
    return r;
}

// @f4 0x141aedfd0  bsaudio/BSAudioUtil.cpp:81
extern "C" float __cdecl powf(float base, float exponent);

// src: reasoned; 10 to the power of value / 20 (decibels to a linear gain). Name unknown.
float BSAudioUtil_DecibelsToAmplitudeRatio(float value)
{
    return powf(10.0f, value * 0.05f);
}

// @f4 0x141aee030  bsaudio/BSAudioUtil.cpp:107
extern "C" float __cdecl powf(float base, float exponent);

// src: reasoned; maps x to (10^x - 1) / 9, so 0 gives 0 and 1 gives 1. Name unknown.
float BSAudioUtil_AudioSliderToVolume(float x)
{
    return (powf(10.0f, x) - 1.0f) * 0.111111112f;
}

// @f4 0x141aee060  bsaudio/BSAudioUtil.cpp:115
extern "C" float __cdecl logf(float value);

extern float SliderTranslationLogInvC;

// src: reasoned; the inverse curve: ln(9x + 1) times the global scale. Name unknown.
float BSAudioUtil_AudioVolumeToSlider(float x)
{
    return logf(x * 9.0f + 1.0f) * SliderTranslationLogInvC;
}

// @f4 0x141aee090  bsaudio/BSAudioUtil.cpp:17
namespace ns_BSISoundOutputModel_dtor {
// src: RTTI
class BSISoundOutputModel
{
public:
    BSISoundOutputModel() {}
    virtual ~BSISoundOutputModel();

    void BSISoundOutputModel_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSISoundOutputModel::BSISoundOutputModel_dtor()
{
    this->BSISoundOutputModel::BSISoundOutputModel();
}
}   // namespace ns_BSISoundOutputModel_dtor

// @f4 0x141aee0b0  bsaudio/BSAudioUtil.cpp:18
namespace ns_BSISoundOutputModel_BSIAttenuationCharacteristics_dtor {
// The destructor of BSISoundOutputModel::BSIAttenuationCharacteristics: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSISoundOutputModel {
// src: RTTI
class BSIAttenuationCharacteristics {
public:
    virtual ~BSIAttenuationCharacteristics();
};
}

BSISoundOutputModel::BSIAttenuationCharacteristics::~BSIAttenuationCharacteristics()
{
}
}   // namespace ns_BSISoundOutputModel_BSIAttenuationCharacteristics_dtor

// @f4 0x141aee0c0  bscore/bscoremath.inl:47
// src: reasoned; clamps the 16-bit value to [low, high]. Name unknown.
void BSClamp_short(short* value, short low, short high)
{
    if (*value > high) {
        *value = high;
    } else if (*value < low) {
        *value = low;
    }
}

// @f4 0x142aebae0  bsaudio/BSAudioUtil.cpp:100
extern float real_41200000;
extern float real_3f800000;
extern float SliderTranslationLogInvC;

// Stores 1 / ln of the constant at 0x142c52e94.
void init_SliderTranslationLogInvC()
{
    SliderTranslationLogInvC = real_3f800000 / logf(real_41200000);
}
