// Functions of shared/audio/BGSAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1408307d0  shared/audio/BGSAudio.cpp:281
namespace ns_HandleThresholdMinChange {
// src: reasoned name. A setting holder with its value at +8.
struct DecibelSetting {
    char unk00[8];
    float value;  // 08
};

float BSAudioUtil_DecibelsToAmplitudeRatio(float decibels);  // converts the clamped value
extern float fSidechainThresholdMinAmp;  // the converted value

// src: reasoned name. Clamps the setting's value to [-100, 0] and stores its conversion.
void HandleThresholdMinChange(DecibelSetting* arSetting)
{
    float value = arSetting->value;
    fSidechainThresholdMinAmp = BSAudioUtil_DecibelsToAmplitudeRatio(value > 0.0f ? 0.0f : (value < -100.0f ? -100.0f : value));
}
}   // namespace ns_HandleThresholdMinChange

// @f4 0x140830810  shared/audio/BGSAudio.cpp:283
namespace ns_HandleThresholdMaxChange {
// src: reasoned name. A setting holder with its value at +8.
struct DecibelSetting {
    char unk00[8];
    float value;  // 08
};

float BSAudioUtil_DecibelsToAmplitudeRatio(float decibels);  // converts the clamped value
extern float fSidechainThresholdMaxAmp;  // the converted value

// src: reasoned name. Clamps the setting's value to [-100, 0] and stores its conversion.
void HandleThresholdMaxChange(DecibelSetting* arSetting)
{
    float value = arSetting->value;
    fSidechainThresholdMaxAmp = BSAudioUtil_DecibelsToAmplitudeRatio(value > 0.0f ? 0.0f : (value < -100.0f ? -100.0f : value));
}
}   // namespace ns_HandleThresholdMaxChange
