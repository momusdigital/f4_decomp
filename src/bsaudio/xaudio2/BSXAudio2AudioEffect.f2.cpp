// Functions of bsaudio/xaudio2/BSXAudio2AudioEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "enums/XAPO_BUFFER_FLAGS.h"

// @f4 0x141b04da0  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:67
struct XAPO_PROCESS_BUFFER_PARAMETERS {
  float *pBuffer;
  unsigned BufferFlags;
  unsigned ValidFrameCount;
};

struct BSOverdrive_XAPO {
  void *effectState[6];
  unsigned channels;
  float inputGain, outputGain, lower, upper, curvature, linearGain;
  void Process(unsigned inputs, const XAPO_PROCESS_BUFFER_PARAMETERS *input, unsigned outputs,
               XAPO_PROCESS_BUFFER_PARAMETERS *output, int enabled);
};

// src: RTTI BSOverdrive_XAPO and its XAPO processing slot
void BSOverdrive_XAPO::Process(unsigned auiInputParamCount, const XAPO_PROCESS_BUFFER_PARAMETERS *apInputParams,
                               unsigned auiOutputParamCount, XAPO_PROCESS_BUFFER_PARAMETERS *apOutputParams,
                               int abIsEnabled) {
  if (!abIsEnabled || !auiInputParamCount || !apInputParams || apInputParams->BufferFlags != XAPO_BUFFER_VALID)
    return;
  float *sample = apInputParams->pBuffer;
  unsigned count = apInputParams->ValidFrameCount * channels;
  for (unsigned i = 0; i < count; ++i, ++sample) {
    float &current = *sample;
    float x = *sample; x *= inputGain;
    float magnitude = fabsf(x);
    float y;
    if (magnitude < lower) {
      y = x * linearGain;
    } else if (magnitude > upper) {
      y = x < 0.0f ? -1.0f : 1.0f;
    } else {
      magnitude -= lower;
      float curve = (magnitude * curvature - 2.0f) * magnitude - upper;
      y = x < 0.0f ? curve : -curve;
    }
    current = y * outputGain;
  }
}
