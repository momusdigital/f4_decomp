// Functions of directx/feb10/audio/xaudio2/leap/xapo/source/base/xapobase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x141b00d90  dxsdk/audio/xaudio2/leap/xapo/source/base/xapobase.cpp:1007
struct XAPOParameterState
{
    void* vftable;                                // 0x00
    unsigned char* m_pParameterBlocks;            // 0x08
    void* volatile m_pCurrentParameters;          // 0x10
    unsigned char* m_pCurrentParametersInternal;  // 0x18
    unsigned int m_uCurrentParametersIndex;       // 0x20
    unsigned int m_uParameterBlockByteSize;       // 0x24
    int m_fNewerResultsReady;                     // 0x28
    void GetParameters(void* pParameters, unsigned int ParameterByteSize);
};

// src: PC_PDB_2019 0x141b00d90
void XAPOParameterState::GetParameters(void* pParameters, unsigned int ParameterByteSize)
{
    if (m_fNewerResultsReady == 1)
    {
        void* prev;
        do
        {
            unsigned char* oldp = m_pParameterBlocks + m_uCurrentParametersIndex * m_uParameterBlockByteSize;
            unsigned char* newp = m_pParameterBlocks + (m_uCurrentParametersIndex ^ 1) * m_uParameterBlockByteSize;
            prev = _InterlockedCompareExchangePointer(&m_pCurrentParameters, newp, oldp);
            if (prev == (void*)-1)
                _mm_pause();
        } while (prev == (void*)-1);
        m_uCurrentParametersIndex ^= 1;
        m_fNewerResultsReady = 0;
    }
    memcpy(pParameters, m_pParameterBlocks + (m_uCurrentParametersIndex ^ 1) * m_uParameterBlockByteSize, ParameterByteSize);
}

// @f4 0x141b00e20  dxsdk/audio/xaudio2/leap/xapo/source/base/xapobase.cpp:964
class CXAPOBase
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
	virtual void GetRegistrationProperties();
	virtual void IsInputFormatSupported();
	virtual void IsOutputFormatSupported();
	virtual void Initialize();
	virtual void Reset();
	virtual void LockForProcess();
	virtual void UnlockForProcess();
	virtual void Process();
	virtual void CalcInputFrames();
	virtual void CalcOutputFrames();
	virtual void ValidateFormatDefault();
	virtual void Unk0E();
	virtual void OnSetParameters(const void* pParameters, unsigned int ParameterByteSize);  // 78
	uint8_t unk08[0x28];
};

struct IXAPOParameters
{
	virtual void SetParameters(const void* pParameters, unsigned int ParameterByteSize) = 0;
};

class CXAPOParametersBase : public CXAPOBase, public IXAPOParameters
{
public:
	virtual void SetParameters(const void* pParameters, unsigned int ParameterByteSize);

	unsigned char* m_pParameterBlocks;            // 38
	void* m_pCurrentParameters;             // 40
	unsigned char* m_pCurrentParametersInternal;  // 48
	unsigned int m_uCurrentParametersIndex;       // 50
	unsigned int m_uParameterBlockByteSize;       // 54
};

// src: PC_PDB_2019 0x141b00e20
void CXAPOParametersBase::SetParameters(const void* pParameters, unsigned int ParameterByteSize)
{
	OnSetParameters(pParameters, ParameterByteSize);
	if (m_pCurrentParametersInternal == 0)
		m_pCurrentParametersInternal = (unsigned char*)_InterlockedExchangePointer(&m_pCurrentParameters, (void*)-1);
	memcpy(m_pCurrentParametersInternal, pParameters, ParameterByteSize);
	memcpy(m_pParameterBlocks + m_uParameterBlockByteSize * 2, pParameters, ParameterByteSize);
}
