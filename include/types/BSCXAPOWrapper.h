// BSCXAPOWrapper: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/CXAPOBase.h"

class BSFixedString;
class BSIAudioEffectParameters;

class BSCXAPOWrapper : public CXAPOBase
{
public:
    virtual ~BSCXAPOWrapper();
    virtual unsigned int GetKey() const;
    virtual const BSFixedString &GetName() const;
    virtual void ResetState();
    virtual void DoApplyParams(const BSIAudioEffectParameters &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ApplyParams(const BSIAudioEffectParameters &);
};   // 0x30
