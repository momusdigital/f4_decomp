// Functions of bsaudio/xaudio2/BSXAudio2AudioEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <string.h>
#include "types/XAPO_REGISTRATION_PROPERTIES.h"

// @f4 0x141b03d50  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:386

class CXAPOBase
{
public:
    CXAPOBase(const XAPO_REGISTRATION_PROPERTIES* pRegistrationProperties);
    virtual ~CXAPOBase();
    virtual void Process();

private:
    char m_Data[0x28];
};

extern XAPO_REGISTRATION_PROPERTIES BSStateVariableFilter_XAPO_RegPropC;

const float PI = 3.14159274f; // Q14: a named constant keeps pi out of a hoisted register

namespace {

class BSStateVariableFilter_XAPO : public CXAPOBase
{
public:
    BSStateVariableFilter_XAPO() :
        CXAPOBase(&BSStateVariableFilter_XAPO_RegPropC),
        fFrequency(0.0f),
        fQ(1.0f),
        fGain(0.0f),
        uiFilterType(0)
    {
        memset(fState, 0, sizeof(fState));
        fF = sinf(fFrequency * PI * (1.0f / 48000.0f)) * 2.0f;
    }

    virtual void Process();

    double fState[8]; // Q14: 8-byte elements make the 64-byte clear expand inline
    float fFrequency;
    float fF;
    float fQ;
    float fGain;
    unsigned int uiFilterType;
};

template <class T, int N>
class BSCXAPOCache
{
public:
    BSCXAPOCache();

    T Entries[N];
};

// src: PC_PDB_2019 0x141b03d50
template <>
BSCXAPOCache<BSStateVariableFilter_XAPO, 16>::BSCXAPOCache()
{
}

}
