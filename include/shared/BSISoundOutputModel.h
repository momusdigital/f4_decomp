#pragma once
#include "f4_common.h"

class BSIAudioEffectChain;
class BSISoundOutputModel {
public:
    virtual ~BSISoundOutputModel();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetUseDoppler() const;
    unsigned short GetStaticAttenuation() const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetUsesHRTF() const;
    bool GetAttenuatesWithDistance() const;
    bool GetUseSoSDelay() const;
    bool GetAudibility(float) const;
    void *GetAttenuation() const;
    float GetReverbSendLevel() const;
    bool GetSupportsMonitor(unsigned int) const;
    const BSIAudioEffectChain *GetEffectChain() const;
};
