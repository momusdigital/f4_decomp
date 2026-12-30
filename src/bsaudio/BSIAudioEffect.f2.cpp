// Functions of bsaudio/BSIAudioEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141aebc30  bsaudio/BSIAudioEffect.cpp:86
namespace ns_BSAudioEffects_BSOverdriveParams_IsEqual {
namespace BSAudioEffects
{
struct BSIAudioEffectParameters
{
	virtual int GetType() const = 0;
	virtual int GetParameterId() const = 0;
};

struct BSOverdriveParams : BSIAudioEffectParameters
{
	float fInGain;
	float fOutGain;
	float fLowThresh;
	float fHighThresh;

	virtual bool IsEqual(const BSIAudioEffectParameters& arOther) const;
};
}

// src: PC_PDB_2019 0x141aebc30
bool BSAudioEffects::BSOverdriveParams::IsEqual(const BSIAudioEffectParameters& arOther) const
{
	const int otherId = arOther.GetParameterId();
	const int ownId = GetParameterId();
	const BSOverdriveParams& other = static_cast<const BSOverdriveParams&>(arOther);
	bool result = otherId == ownId;
	if (result)
		result = fInGain == other.fInGain && fOutGain == other.fOutGain && fHighThresh == other.fHighThresh && fLowThresh == other.fLowThresh;
	return result;
}
}   // namespace ns_BSAudioEffects_BSOverdriveParams_IsEqual

// @f4 0x141aec2b0  bsaudio/BSIAudioEffect.cpp:191
namespace ns_BSAudioEffects_BSStateVariableFilterParams_IsEqual {
// src: PC_PDB_2019 0x141aec2b0

class BSIAudioEffectParameters
{
public:
    virtual ~BSIAudioEffectParameters();
    virtual int32_t GetType() const;
};

namespace BSAudioEffects
{
    class BSStateVariableFilterParams : public BSIAudioEffectParameters
    {
    public:
        enum FILTER_MODE
        {
            FILTER_MODE_LOWPASS = 0,
            FILTER_MODE_HIGHPASS = 1,
            FILTER_MODE_BANDPASS = 2
        };

        virtual bool IsEqual(const BSIAudioEffectParameters& arOther) const;

        float fCenterFreq;
        float fQValue;
        FILTER_MODE eFilterMode;
    };
}

bool BSAudioEffects::BSStateVariableFilterParams::IsEqual(const BSIAudioEffectParameters& arOther) const
{
    const BSStateVariableFilterParams& other = static_cast<const BSStateVariableFilterParams&>(arOther);
    bool bEqual = arOther.GetType() == GetType();
    if (bEqual)
    {
        bEqual = fCenterFreq == other.fCenterFreq
              && fQValue == other.fQValue
              && eFilterMode == other.eFilterMode;
    }
    return bEqual;
}
}   // namespace ns_BSAudioEffects_BSStateVariableFilterParams_IsEqual

// @f4 0x141aec840  bsaudio/BSIAudioEffect.cpp:283
namespace ns_BSAudioEffects_BSDelayEffectParams_IsEqual {
// src: PDB 1.10.155
struct BSIAudioEffectParameters
{
    virtual ~BSIAudioEffectParameters() {}
    virtual unsigned int GetKey() const = 0;
};

// src: PDB 1.10.155
struct BSDelayEffectParams : BSIAudioEffectParameters
{
    float WetPct;
    float FeedbackPct;
    unsigned int DelayMS;
};

bool BSAudioEffects_BSDelayEffectParams_IsEqual(BSDelayEffectParams *aThis, const BSIAudioEffectParameters& arOther)
{
    unsigned int otherKey = arOther.GetKey();
    bool result = (otherKey == aThis->GetKey());
    if (result)
    {
        const BSDelayEffectParams *other = static_cast<const BSDelayEffectParams *>(&arOther);
        result = aThis->WetPct == other->WetPct
              && aThis->FeedbackPct == other->FeedbackPct
              && aThis->DelayMS == other->DelayMS;
    }
    return result;
}
}   // namespace ns_BSAudioEffects_BSDelayEffectParams_IsEqual
