// BGSSoundOutput: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "shared/BSISoundOutputModel.h"

class BGSAudioEffectChain;
class TESFile;

class BGSSoundOutput : public TESForm, public BSISoundOutputModel
{
public:
    // src: PC_PDB_2019
    enum SPEAKER_OUTPUT_MODE
    {
        USES_HRTF,
        USES_SPEAKER_BIAS,
        COUNT,
    };

    virtual ~BGSSoundOutput();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
    virtual bool DoGetAudibility(float) const;
    virtual float DoGetReverbSendLevel() const;

    void *pAttenuation;   // BGSSoundOutput::DynamicAttenuationCharacteristics *, 0x28
    void *pSpeakerOutputArrays;   // BGSSoundOutput::SpeakerArrays *, 0x30
    BGSAudioEffectChain *pEffectChain;   // 0x38
    unsigned int uiFlags;   // 0x40
    int eMode;   // 0x44
    unsigned short uiStaticAttenuation;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QUsesHRTF() const;
    bool QHasSpeakerBias() const;
    bool QCanRumble() const;
    bool QUseDoppler() const;
    bool QUseSoSDelay() const;
    const bool QPlayThroughController() const;
    unsigned char QReverbSendLevel() const;
    float GetMaxAudibleDistance() const;
};   // 0x50
