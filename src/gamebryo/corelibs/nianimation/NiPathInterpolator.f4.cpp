// Functions of gamebryo/corelibs/nianimation/NiPathInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPointer.h"
#include "types/NiFloatData.h"

// @f4 0x141c22280  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:743
// src: PC_PDB_2019 0x141c22280 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts)




// src: PDB 1.10.155 (members, the virtual destructor, GetSequenceInterpolator and its parameters)
class NiInterpolator
{
public:
    virtual ~NiInterpolator();
    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime);

protected:
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (base)
class NiKeyBasedInterpolator : public NiInterpolator
{
};

// src: PDB 1.10.155 (base, members, SetPctData, GetSequenceInterpolator and its parameters, the local)
class NiPathInterpolator : public NiKeyBasedInterpolator
{
public:
    void SetPctData(NiFloatData* pPctData) { m_spPctData = pPctData; }

    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime);

private:
    uint8_t unknown018[0x8];
    unsigned int m_uiLastPctIdx;
    uint8_t unknown024[0xC];
    NiPointer<NiFloatData> m_spPctData;
};

// A copy of this interpolator for the time range from aStartTime to aEndTime, with its own copy of the percent keys in
// that range.
NiInterpolator* NiPathInterpolator::GetSequenceInterpolator(float aStartTime, float aEndTime)
{
    NiPathInterpolator* sequenceInterpolator =
        static_cast<NiPathInterpolator*>(NiInterpolator::GetSequenceInterpolator(aStartTime, aEndTime));
    if (m_spPctData && sequenceInterpolator)
    {
        NiPointer<NiFloatData> spnewPctData;
        m_spPctData->GetSequenceData(aStartTime, aEndTime, spnewPctData);
        sequenceInterpolator->SetPctData(spnewPctData);
        sequenceInterpolator->m_uiLastPctIdx = 0;
    }

    return sequenceInterpolator;
}
