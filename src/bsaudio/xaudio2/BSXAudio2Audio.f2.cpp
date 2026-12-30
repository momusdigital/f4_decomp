// Functions of bsaudio/xaudio2/BSXAudio2Audio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "types/XAUDIO2FX_REVERB_I3DL2_PARAMETERS.h"
#include "enums/XAPO_BUFFER_FLAGS.h"

// @f4 0x141af40f0  bsaudio/xaudio2/BSXAudio2Audio.cpp:135
// The input/output buffer description of an audio processing object.
struct XAPO_PROCESS_BUFFER_PARAMETERS
{
    const float* pBuffer;
    uint32_t BufferFlags;
    uint32_t ValidFrameCount;
};

// src: RTTI (MonitorAPO, an audio processing object; slot 10 of its vtable is Process)
struct MonitorAPO
{
    void* vtable;
    void* m_pRegistrationProperties;
    void* m_pfnMatrixMixFunction;
    void* m_pfl32MatrixCoefficients;
    uint32_t m_nSrcFormatType;
    int32_t m_fIsScalarMatrix;
    int32_t m_fIsLocked;
    int32_t m_lReferenceCount;
    uint32_t channelCount;
    float peak;
    float decay;

    void Process(uint32_t inputCount, const XAPO_PROCESS_BUFFER_PARAMETERS* inputs, uint32_t outputCount, XAPO_PROCESS_BUFFER_PARAMETERS* outputs,
                       int32_t enabled);
};

// Tracks the peak magnitude of the valid input samples; the stored peak falls off
// by the decay factor and drops to zero once it is under 0.001.
void MonitorAPO::Process(uint32_t auiInputParamCount, const XAPO_PROCESS_BUFFER_PARAMETERS* apInputParams, uint32_t auiOutputParamCount,
                               XAPO_PROCESS_BUFFER_PARAMETERS* apOutputParams, int32_t abIsEnabled)
{
    float current = 0.0f;
    if (abIsEnabled && auiInputParamCount && apInputParams && apInputParams->BufferFlags == XAPO_BUFFER_VALID)
    {
        const float* samples = apInputParams->pBuffer;
        uint32_t sampleCount = apInputParams->ValidFrameCount * channelCount;
        for (uint32_t i = 0; i < sampleCount; ++i)
        {
            float magnitude = fabsf(*samples);
            current = current > magnitude ? current : magnitude;
            ++samples;
        }
    }
    float decayed = decay * peak;
    if (!(decayed >= 0.001f))
        decayed = 0.0f;
    peak = current > decayed ? current : decayed;
}

// @f4 0x141af4560  sdk/directx/include/xaudio2fx.h:323
// src: PC_PDB_2019 0x141af4560

struct XAUDIO2FX_REVERB_PARAMETERS {
	float WetDryMix;
	unsigned int ReflectionsDelay;
	unsigned char ReverbDelay;
	unsigned char RearDelay;
	unsigned char PositionLeft;
	unsigned char PositionRight;
	unsigned char PositionMatrixLeft;
	unsigned char PositionMatrixRight;
	unsigned char EarlyDiffusion;
	unsigned char LateDiffusion;
	unsigned char LowEQGain;
	unsigned char LowEQCutoff;
	unsigned char HighEQGain;
	unsigned char HighEQCutoff;
	float RoomFilterFreq;
	float RoomFilterMain;
	float RoomFilterHF;
	float ReflectionsGain;
	float ReverbGain;
	float DecayTime;
	float Density;
	float RoomSize;
	int DisableLateField;
};


void ReverbConvertI3DL2ToNative(const XAUDIO2FX_REVERB_I3DL2_PARAMETERS* pI3DL2, XAUDIO2FX_REVERB_PARAMETERS* pNative)
{
	float reflectionsDelay;
	float reverbDelay;

	pNative->RearDelay = 5;
	pNative->PositionLeft = 6;
	pNative->PositionRight = 6;
	pNative->PositionMatrixLeft = 27;
	pNative->PositionMatrixRight = 27;
	pNative->RoomSize = 100.0f;
	pNative->LowEQCutoff = 4;
	pNative->HighEQCutoff = 6;

	pNative->RoomFilterMain = (float)pI3DL2->Room / 100.0f;
	pNative->RoomFilterHF = (float)pI3DL2->RoomHF / 100.0f;

	if (pI3DL2->DecayHFRatio >= 1.0f) {
		int index = (int)(-4.0f * log10f(pI3DL2->DecayHFRatio));
		if (index < -8)
			index = -8;
		pNative->LowEQGain = (unsigned char)((index < 0) ? index + 8 : 8);
		pNative->HighEQGain = 8;
		pNative->DecayTime = pI3DL2->DecayTime * pI3DL2->DecayHFRatio;
	} else {
		int index = (int)(4.0f * log10f(pI3DL2->DecayHFRatio));
		if (index < -8)
			index = -8;
		pNative->LowEQGain = 8;
		pNative->HighEQGain = (unsigned char)((index < 0) ? index + 8 : 8);
		pNative->DecayTime = pI3DL2->DecayTime;
	}

	reflectionsDelay = pI3DL2->ReflectionsDelay * 1000.0f;
	if (reflectionsDelay >= 300.0f)
		reflectionsDelay = 299.0f;
	else if (reflectionsDelay <= 1.0f)
		reflectionsDelay = 1.0f;
	pNative->ReflectionsDelay = (unsigned int)reflectionsDelay;

	reverbDelay = pI3DL2->ReverbDelay * 1000.0f;
	if (reverbDelay >= 85.0f)
		reverbDelay = 84.0f;
	pNative->ReverbDelay = (unsigned char)reverbDelay;

	pNative->ReflectionsGain = (float)pI3DL2->Reflections / 100.0f;
	pNative->ReverbGain = (float)pI3DL2->Reverb / 100.0f;
	pNative->EarlyDiffusion = (unsigned char)(15.0f * pI3DL2->Diffusion / 100.0f);
	pNative->LateDiffusion = pNative->EarlyDiffusion;
	pNative->Density = pI3DL2->Density;
	pNative->RoomFilterFreq = pI3DL2->HFReference;
	pNative->WetDryMix = pI3DL2->WetDryMix;
}
