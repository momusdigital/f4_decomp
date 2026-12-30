// Functions of directx/feb10/audio/xaudio2/leap/xapo/source/base/xapobase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>
#include <stdarg.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "fields/CXAPOBase.h"
#include "types/tWAVEFORMATEX.h"
#include "types/_GUID.h"
#include "types/CXAPOBase.h"
#include "types/XAPO_REGISTRATION_PROPERTIES.h"
#include "types/XMA2WAVEFORMATEX.h"
#include "enums/OAPIPELINE.h"

// @f4 0x141b00e8c  dxsdk/audio/xaudio2/leap/xapo/source/base/xapobase.cpp:855
namespace ns_CXAPOBase_ProcessThru {
extern float real_3f800000;

struct PackedU64
{
    uint32_t lo;
    uint32_t hi;
};

struct MixParameters
{
    void* pInputBuffer;
    void* pOutputBuffer;
    float* pMatrixCoefficients;
    uint64_t unknown18;
    uint32_t srcFormatType;
    PackedU64 inFramesTimesChannels;
    PackedU64 inputChannelCount;
    PackedU64 outputChannelCount;
    int mixWithDestination;
    int isScalarMatrix;
};

class XAPO_REGISTRATION_PROPERTIES;
struct CXAPOBase
{
    void* vftable;
    XAPO_REGISTRATION_PROPERTIES* m_pRegistrationProperties;
    void (*m_pfnMatrixMixFunction)(MixParameters*);
    float* m_pfl32MatrixCoefficients;
    uint32_t m_nSrcFormatType;
    int m_fIsScalarMatrix;
    int m_fIsLocked;
    long m_lReferenceCount;
    void ProcessThru(void* pInputBuffer, void* pOutputBuffer,
                   unsigned int InputFrameCount, unsigned short InputChannelCount,
                   unsigned short OutputChannelCount, int fMixWithDestination);
};

void CXAPOBase::ProcessThru(void* pInputBuffer, void* pOutputBuffer,
                   unsigned int InputFrameCount, unsigned short InputChannelCount,
                   unsigned short OutputChannelCount, int fMixWithDestination)
{
    CXAPOBase& self = *this;
    if (pInputBuffer != pOutputBuffer)
    {
        float fl32Volume = real_3f800000;
        MixParameters MatrixParameters;
        MatrixParameters.pInputBuffer = pInputBuffer;
        MatrixParameters.pOutputBuffer = pOutputBuffer;
        MatrixParameters.pMatrixCoefficients = &fl32Volume;
        if (self.m_pfl32MatrixCoefficients != 0)
            MatrixParameters.pMatrixCoefficients = self.m_pfl32MatrixCoefficients;
        MatrixParameters.unknown18 = 0;
        MatrixParameters.srcFormatType = self.m_nSrcFormatType;
        *(uint64_t*)&MatrixParameters.inFramesTimesChannels =
            (uint64_t)((uint32_t)InputChannelCount * InputFrameCount);
        *(uint64_t*)&MatrixParameters.inputChannelCount = (uint64_t)InputChannelCount;
        *(uint64_t*)&MatrixParameters.outputChannelCount = (uint64_t)OutputChannelCount;
        MatrixParameters.mixWithDestination = fMixWithDestination;
        MatrixParameters.isScalarMatrix = self.m_fIsScalarMatrix;
        self.m_pfnMatrixMixFunction(&MatrixParameters);
    }
}
}   // namespace ns_CXAPOBase_ProcessThru

// @f4 0x141b00f18  dxsdk/audio/xaudio2/leap/xapo/source/base/xapobase.cpp:827
namespace ns_CXAPOBase_UnlockForProcess {
// src: PC_PDB_2019 0x141b00f18 CXAPOBase::UnlockForProcess (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route). Stand-in CXAPOBase layout (offsets from the verified constructor 0x141b016c4).

extern "C" __declspec(dllimport) void __stdcall CoTaskMemFree(void*);

class CXAPOBase
{
public:
    virtual void UnlockForProcess();
    const XAPO_REGISTRATION_PROPERTIES* m_pRegistrationProperties;
    void* m_pfnMatrixMixFunction;
    void* m_pfl8ChannelMatrix;
    uint32_t m_SrcFormatType;
    int m_fIsScalarMatrix;
    int m_fIsLocked;
    long m_lReferenceCount;
};

void CXAPOBase::UnlockForProcess()
{
    m_fIsLocked = 0;
    if (m_pfl8ChannelMatrix) {
        CoTaskMemFree(m_pfl8ChannelMatrix);
        m_pfl8ChannelMatrix = 0;
    }
    m_pfnMatrixMixFunction = 0;
    m_SrcFormatType = 7;
    m_fIsScalarMatrix = 1;
}
}   // namespace ns_CXAPOBase_UnlockForProcess

// @f4 0x141b0101c  dxsdk/audio/shared/channelmatrix.cpp:95
// src: PC_PDB_2019 0x141b0101c BubbleSort (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code (xapobase.obj), Visual C++ 2005 SP1 /O1 /MD (kit route). Static in the PDB.

void BubbleSort(float* rgfltInp, int* rgiInMap, int cNum)
{
    bool fSwapped;
    do {
        fSwapped = false;
        for (int i = 0; i < cNum - 1; i++) {
            if (rgfltInp[i] > rgfltInp[i + 1]) {
                std::swap(rgfltInp[i], rgfltInp[i + 1]);
                std::swap(rgiInMap[i], rgiInMap[i + 1]);
                fSwapped = true;
            }
        }
    } while (fSwapped);
}

// @f4 0x141b0109c  dxsdk/audio/shared/wavehlp.cpp:1175
#pragma push_macro("FALSE")
#pragma push_macro("TRUE")
#pragma push_macro("WAVE_FORMAT_EXTENSIBLE")
namespace ns_XAPOBaseWaveHlpNameSpace_IsValidExtensibleWaveFormat {
typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long DWORD;
#define FALSE 0
#define TRUE 1
#define WAVE_FORMAT_EXTENSIBLE 0xFFFE

#pragma pack(push, 1)
typedef struct tWAVEFORMATEX
{
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
} WAVEFORMATEX;

struct WAVEFORMATEXTENSIBLE
{
    WAVEFORMATEX Format;
    union
    {
        WORD wValidBitsPerSample;
        WORD wSamplesPerBlock;
        WORD wReserved;
    } Samples;
    DWORD dwChannelMask;
    DWORD SubFormatData1;
    WORD SubFormatData2;
    WORD SubFormatData3;
    BYTE SubFormatData4[8];
};
#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace
{

// src: reasoned name (sits among the wave format helpers of this namespace)
// A format without a channel mask is accepted; otherwise the mask needs one bit per channel.
BOOL IsValidChannelMask(const WAVEFORMATEX* pFormat)
{
    BOOL isValid = TRUE;
    if (pFormat->cbSize < sizeof(WAVEFORMATEXTENSIBLE) - sizeof(WAVEFORMATEX))
    {
        isValid = FALSE;
    }
    else
    {
        DWORD mask = reinterpret_cast<const WAVEFORMATEXTENSIBLE*>(pFormat)->dwChannelMask;
        if (mask != 0)
        {
        WORD bits = 0;
        while (mask != 0)
        {
            ++bits;
            mask &= mask - 1;
        }
        if (bits != pFormat->nChannels)
            isValid = FALSE;
        }
    }
    return isValid;
}

}
}   // namespace ns_XAPOBaseWaveHlpNameSpace_IsValidExtensibleWaveFormat
#pragma pop_macro("FALSE")
#pragma pop_macro("TRUE")
#pragma pop_macro("WAVE_FORMAT_EXTENSIBLE")

// @f4 0x141b010d4  dxsdk/audio/shared/wavehlp.cpp:1122
#pragma push_macro("FALSE")
#pragma push_macro("TRUE")
#pragma push_macro("WAVE_FORMAT_EXTENSIBLE")
namespace ns_XAPOBaseWaveHlpNameSpace_IsValidXWMAWaveFormat {
typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long DWORD;
#define FALSE 0
#define TRUE 1
#define WAVE_FORMAT_EXTENSIBLE 0xFFFE

#pragma pack(push, 1)
typedef struct tWAVEFORMATEX
{
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
} WAVEFORMATEX;

struct WAVEFORMATEXTENSIBLE
{
    WAVEFORMATEX Format;
    union
    {
        WORD wValidBitsPerSample;
        WORD wSamplesPerBlock;
        WORD wReserved;
    } Samples;
    DWORD dwChannelMask;
    DWORD SubFormatData1;
    WORD SubFormatData2;
    WORD SubFormatData3;
    BYTE SubFormatData4[8];
};
#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace
{

// src: reasoned name (sits among the wave format helpers of this namespace)
BOOL IsValidWmaWaveFormat(const WAVEFORMATEX* pFormat)
{
    BOOL isValid = TRUE;
    if (pFormat->wBitsPerSample != 16)
        isValid = FALSE;
    if (pFormat->wFormatTag == WAVE_FORMAT_EXTENSIBLE)
    {
        if (reinterpret_cast<const WAVEFORMATEXTENSIBLE*>(pFormat)->Samples.wValidBitsPerSample != 16)
            isValid = FALSE;
    }
    if (pFormat->nBlockAlign == 0)
        isValid = FALSE;
    if (pFormat->nAvgBytesPerSec == 0)
        isValid = FALSE;
    return isValid;
}

}
}   // namespace ns_XAPOBaseWaveHlpNameSpace_IsValidXWMAWaveFormat
#pragma pop_macro("FALSE")
#pragma pop_macro("TRUE")
#pragma pop_macro("WAVE_FORMAT_EXTENSIBLE")

// @f4 0x141b0110c  dxsdk/audio/shared/wavehlp.cpp:1021
#pragma push_macro("FALSE")
#pragma push_macro("TRUE")
namespace ns_XAPOBaseWaveHlpNameSpace_IsValidXma2WaveFormat {
typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long DWORD;
#define FALSE 0
#define TRUE 1

#pragma pack(push, 1)
typedef struct tWAVEFORMATEX
{
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
} WAVEFORMATEX;

#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace
{

// src: reasoned name (sits next to IsValidXmaWaveFormat and checks the XMA2 fields)
BOOL IsValidXma2WaveFormat(const WAVEFORMATEX* pFormat)
{
    const XMA2WAVEFORMATEX* pXma2 = reinterpret_cast<const XMA2WAVEFORMATEX*>(pFormat);
    BOOL isValid = TRUE;
    if (pFormat->nBlockAlign != pFormat->nChannels * 2)
        isValid = FALSE;
    if (pFormat->wBitsPerSample != 16)
        isValid = FALSE;
    if (pFormat->cbSize != sizeof(XMA2WAVEFORMATEX) - sizeof(WAVEFORMATEX))
    {
        isValid = FALSE;
    }
    else
    {
        if (pXma2->EncoderVersion < 3)
            isValid = FALSE;
        if (pXma2->BlockCount == 0)
            isValid = FALSE;
        if (pXma2->BytesPerBlock == 0 || pXma2->BytesPerBlock > 0x7ff800)
            isValid = FALSE;
        DWORD mask = pXma2->ChannelMask;
        if (mask != 0)
        {
            WORD bits = 0;
            do
            {
                ++bits;
                mask &= mask - 1;
            } while (mask != 0);
            if (bits != pFormat->nChannels)
                isValid = FALSE;
        }
        if (pXma2->NumStreams != (pFormat->nChannels + 1) / 2)
            isValid = FALSE;
        if (pXma2->PlayBegin + pXma2->PlayLength > pXma2->SamplesEncoded)
            isValid = FALSE;
        if (pXma2->LoopBegin + pXma2->LoopLength > pXma2->SamplesEncoded)
            isValid = FALSE;
    }
    return isValid;
}

}
}   // namespace ns_XAPOBaseWaveHlpNameSpace_IsValidXma2WaveFormat
#pragma pop_macro("FALSE")
#pragma pop_macro("TRUE")

// @f4 0x141b011c8  dxsdk/audio/shared/wavehlp.cpp:915
namespace ns_XAPOBaseWaveHlpNameSpace_IsValidXmaWaveFormat {
// src: PC_PDB_2019 0x141b011c8 XAPOBaseWaveHlpNameSpace::IsValidXmaWaveFormat(pFormat)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD. Stand-in layouts.

#pragma pack(push, 1)
struct XMASTREAMFORMAT { uint32_t PseudoBytesPerSec; uint32_t SampleRate; uint32_t LoopStart; uint32_t LoopEnd; uint8_t SubframeData; uint8_t Channels; uint16_t ChannelMask; };
struct XMAWAVEFORMAT { uint16_t FormatTag; uint16_t BitsPerSample; uint16_t EncodeOptions; uint16_t LargestSkip; uint16_t NumStreams; uint8_t LoopCount; uint8_t Version; XMASTREAMFORMAT XmaStreams[1]; };
#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace {
int IsValidXmaWaveFormat(const tWAVEFORMATEX* pFormat)
{
    int result;
    if (pFormat->cbSize < 0x20) {
        result = 0;
    } else {
        const XMAWAVEFORMAT* pXma = (const XMAWAVEFORMAT*)pFormat;
        result = 1;
        if (pXma->BitsPerSample != 0x10) result = 0;
        if (pXma->Version != 2) result = 0;
        if (pXma->NumStreams == 0) result = 0;
        uint32_t rate = pXma->XmaStreams[0].SampleRate;
        if (rate == 0) result = 0;
        for (int i = 0; i < pXma->NumStreams; i++) {
            const XMASTREAMFORMAT* s = &pXma->XmaStreams[i];
            if (s->SampleRate != rate) result = 0;
            if ((s->SubframeData & 0xf) > 4) result = 0;
            if ((s->SubframeData & 0xf0) > 0x30) result = 0;
            if (s->Channels != 1 && s->Channels != 2) result = 0;
            uint16_t m = s->ChannelMask;
            if (m != 0) {
                uint16_t n = 0;
                for (; m != 0; m &= m - 1) n++;
                if (n != s->Channels) result = 0;
            }
        }
    }
    return result;
}
}
}   // namespace ns_XAPOBaseWaveHlpNameSpace_IsValidXmaWaveFormat

// @f4 0x141b01288  dxsdk/audio/shared/wavehlp.cpp:828
#pragma push_macro("FALSE")
#pragma push_macro("TRUE")
namespace ns_XAPOBaseWaveHlpNameSpace_IsValidAdpcmWaveFormat {
typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long DWORD;
#define FALSE 0
#define TRUE 1

#pragma pack(push, 1)
typedef struct tWAVEFORMATEX
{
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
} WAVEFORMATEX;

struct ADPCMCOEFSET
{
    short iCoef1;
    short iCoef2;
};

struct ADPCMWAVEFORMAT
{
    WAVEFORMATEX wfx;
    WORD wSamplesPerBlock;
    WORD wNumCoef;
    ADPCMCOEFSET aCoef[7];
};
#pragma pack(pop)

extern const short g_pAdpcmCoefficients1[7];
extern const short g_pAdpcmCoefficients2[7];

namespace XAPOBaseWaveHlpNameSpace
{

// src: reasoned name (sits among the wave format helpers and checks the ADPCM fields)
BOOL IsValidAdpcmWaveFormat(const WAVEFORMATEX* pFormat)
{
    const ADPCMWAVEFORMAT* pAdpcm = reinterpret_cast<const ADPCMWAVEFORMAT*>(pFormat);
    BOOL isValid = TRUE;
    if (pFormat->nChannels != 1 && pFormat->nChannels != 2)
        isValid = FALSE;
    if (pFormat->wBitsPerSample != 4)
        isValid = FALSE;
    if (pFormat->cbSize != 32)
        isValid = FALSE;
    if (isValid)
    {
        if (pAdpcm->wNumCoef != 7)
        {
            isValid = FALSE;
        }
        else
        {
            for (int i = 0; i < 7; ++i)
            {
                if (pAdpcm->aCoef[i].iCoef1 != g_pAdpcmCoefficients1[i])
                    isValid = FALSE;
                if (pAdpcm->aCoef[i].iCoef2 != g_pAdpcmCoefficients2[i])
                    isValid = FALSE;
            }
        }
        if (pAdpcm->wSamplesPerBlock != (pFormat->nBlockAlign - 7 * pFormat->nChannels) * 8 / (4 * pFormat->nChannels) + 2)
            isValid = FALSE;
        if (pAdpcm->wSamplesPerBlock == 0)
            isValid = FALSE;
    }
    return isValid;
}

}
}   // namespace ns_XAPOBaseWaveHlpNameSpace_IsValidAdpcmWaveFormat
#pragma pop_macro("FALSE")
#pragma pop_macro("TRUE")

// @f4 0x141b01344  dxsdk/audio/shared/wavehlp.cpp:765
#pragma push_macro("FALSE")
#pragma push_macro("TRUE")
#pragma push_macro("WAVE_FORMAT_EXTENSIBLE")
namespace ns_XAPOBaseWaveHlpNameSpace_IsValidFloatWaveFormat {
typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long DWORD;
#define FALSE 0
#define TRUE 1
#define WAVE_FORMAT_EXTENSIBLE 0xFFFE

#pragma pack(push, 1)
typedef struct tWAVEFORMATEX
{
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
} WAVEFORMATEX;

struct WAVEFORMATEXTENSIBLE
{
    WAVEFORMATEX Format;
    union
    {
        WORD wValidBitsPerSample;
        WORD wSamplesPerBlock;
        WORD wReserved;
    } Samples;
    DWORD dwChannelMask;
    DWORD SubFormatData1;
    WORD SubFormatData2;
    WORD SubFormatData3;
    BYTE SubFormatData4[8];
};
#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace
{

// src: reasoned name (sits among the wave format helpers of this namespace)
BOOL IsValidFloatWaveFormat(const WAVEFORMATEX* pFormat)
{
    BOOL isValid = TRUE;
    if (pFormat->wBitsPerSample != 32)
        isValid = FALSE;
    if (pFormat->wFormatTag == WAVE_FORMAT_EXTENSIBLE)
    {
        const WAVEFORMATEXTENSIBLE* pExtensible = reinterpret_cast<const WAVEFORMATEXTENSIBLE*>(pFormat);
        if (pExtensible->Samples.wValidBitsPerSample != 32 && pExtensible->Samples.wValidBitsPerSample != 0)
            isValid = FALSE;
    }
    if (pFormat->nBlockAlign != pFormat->nChannels * pFormat->wBitsPerSample / 8)
        isValid = FALSE;
    if (pFormat->nAvgBytesPerSec != pFormat->nSamplesPerSec * pFormat->nBlockAlign)
        isValid = FALSE;
    return isValid;
}

}
}   // namespace ns_XAPOBaseWaveHlpNameSpace_IsValidFloatWaveFormat
#pragma pop_macro("FALSE")
#pragma pop_macro("TRUE")
#pragma pop_macro("WAVE_FORMAT_EXTENSIBLE")

// @f4 0x141b013a4  dxsdk/audio/shared/wavehlp.cpp:691
#pragma push_macro("FALSE")
#pragma push_macro("TRUE")
#pragma push_macro("WAVE_FORMAT_EXTENSIBLE")
namespace ns_XAPOBaseWaveHlpNameSpace_IsValidPcmWaveFormat {
typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long DWORD;
#define FALSE 0
#define TRUE 1
#define WAVE_FORMAT_EXTENSIBLE 0xFFFE

#pragma pack(push, 1)
typedef struct tWAVEFORMATEX
{
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
} WAVEFORMATEX;

struct WAVEFORMATEXTENSIBLE
{
    WAVEFORMATEX Format;
    union
    {
        WORD wValidBitsPerSample;
        WORD wSamplesPerBlock;
        WORD wReserved;
    } Samples;
    DWORD dwChannelMask;
    DWORD SubFormatData1;
    WORD SubFormatData2;
    WORD SubFormatData3;
    BYTE SubFormatData4[8];
};
#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace
{

// src: reasoned name (sits among the wave format helpers of this namespace)
BOOL IsValidPcmWaveFormat(const WAVEFORMATEX* pFormat)
{
    BOOL isValid = TRUE;
    if (pFormat->wBitsPerSample != 8 && pFormat->wBitsPerSample != 16 && pFormat->wBitsPerSample != 24 &&
        pFormat->wBitsPerSample != 32)
        isValid = FALSE;
    if (pFormat->wFormatTag == WAVE_FORMAT_EXTENSIBLE)
    {
        const WAVEFORMATEXTENSIBLE* pExtensible = reinterpret_cast<const WAVEFORMATEXTENSIBLE*>(pFormat);
        if (pExtensible->Samples.wValidBitsPerSample != 0 && pExtensible->Samples.wValidBitsPerSample != 8 &&
            pExtensible->Samples.wValidBitsPerSample != 16 && pExtensible->Samples.wValidBitsPerSample != 20 &&
            pExtensible->Samples.wValidBitsPerSample != 24 && pExtensible->Samples.wValidBitsPerSample != 32)
            isValid = FALSE;
        if (pExtensible->Samples.wValidBitsPerSample > pFormat->wBitsPerSample)
            isValid = FALSE;
    }
    if (pFormat->nBlockAlign != pFormat->nChannels * pFormat->wBitsPerSample / 8)
        isValid = FALSE;
    if (pFormat->nAvgBytesPerSec != pFormat->nSamplesPerSec * pFormat->nBlockAlign)
        isValid = FALSE;
    return isValid;
}

}
}   // namespace ns_XAPOBaseWaveHlpNameSpace_IsValidPcmWaveFormat
#pragma pop_macro("FALSE")
#pragma pop_macro("TRUE")
#pragma pop_macro("WAVE_FORMAT_EXTENSIBLE")

// @f4 0x141b01454  dxsdk/audio/shared/wavehlp.cpp:588
namespace ns_XAPOBaseWaveHlpNameSpace_ChannelMaskFromWaveFormat {
// DirectX SDK XMA 1 stream and file headers.
struct XmaStreamFormat
{
    uint32_t pseudoBytesPerSecond, sampleRate, loopStart, loopEnd;
    uint8_t subframeData, channels;
    uint16_t channelMask;
};
struct XmaWaveFormat
{
    uint16_t formatTag, bitsPerSample, encodeOptions, largestSkip, numStreams;
    uint8_t loopCount, version;
    XmaStreamFormat streams[1];
};
// The Windows multimedia SDK packs these format headers on byte boundaries.
#pragma pack(push, 1)

struct WaveFormatExtensible
{
    tWAVEFORMATEX format;
    uint16_t validBitsPerSample;
    uint32_t channelMask;
    uint8_t subFormatGuid[16];
};

struct Xma2WaveFormat
{
    tWAVEFORMATEX format;
    uint16_t numStreams;
    uint32_t channelMask, samplesEncoded, bytesPerBlock;
    uint32_t playBegin, playLength, loopBegin, loopLength;
    uint8_t loopCount, encoderVersion;
    uint16_t blockCount;
};
#pragma pack(pop)

extern const uint32_t ChannelMaskTable[8];

namespace XAPOBaseWaveHlpNameSpace
{
    // The Windows SDK xapobase.lib names this helper and its eight-entry speaker-mask table.
    inline unsigned long GetPseudoChannelMask(unsigned long channels)
    {
        unsigned long mask = 0;
        if (channels >= 1 && channels <= 8)
            mask = ChannelMaskTable[channels - 1];
        return mask;
    }
}

// src: XMA stream masks and the WAVEFORMATEXTENSIBLE speaker layout.
namespace XAPOBaseWaveHlpNameSpace
{
unsigned long ChannelMaskFromWaveFormat(const tWAVEFORMATEX* pFormat, int bGenerateIfNecessary)
{
    uint32_t mask = 0;
    if (pFormat->wFormatTag == 0x165) {
        const XmaWaveFormat* xma = reinterpret_cast<const XmaWaveFormat*>(pFormat);
        for (int i = 0; i < xma->numStreams; ++i) {
            uint16_t bits = xma->streams[i].channelMask;
            mask |= (bits & 0xff) | (bits >> 8);
        }
    } else if (pFormat->wFormatTag == 0x166) {
        mask = reinterpret_cast<const Xma2WaveFormat*>(pFormat)->channelMask;
    } else if (pFormat->wFormatTag == 0xfffe) {
        mask = reinterpret_cast<const WaveFormatExtensible*>(pFormat)->channelMask;
    } else if (pFormat->nChannels == 1) {
        mask = 4;
    } else if (pFormat->nChannels == 2) {
        mask = 3;
    } else if (bGenerateIfNecessary) {
        mask = XAPOBaseWaveHlpNameSpace::GetPseudoChannelMask(pFormat->nChannels);
    }
    return mask;
}
}
}   // namespace ns_XAPOBaseWaveHlpNameSpace_ChannelMaskFromWaveFormat

// @f4 0x141b014dc  dxsdk/audio/shared/wavehlp.cpp:116
namespace ns_XAPOBaseWaveHlpNameSpace_GetWaveFormatSize {
typedef int32_t BOOL;

// Wave format tags.  src: Windows mmreg.h
enum WaveFormatTags {
    WAVE_FORMAT_PCM = 0x0001,
    WAVE_FORMAT_XMA2 = 0x0165,
};

#pragma pack(push, 1)


// The PCM wave format that has no extra-size field.  src: Windows mmreg.h (PCMWAVEFORMAT)
struct PcmWaveFormat {
    uint16_t wFormatTag;
    uint16_t nChannels;
    uint32_t nSamplesPerSec;
    uint32_t nAvgBytesPerSec;
    uint16_t nBlockAlign;
    uint16_t wBitsPerSample;
};

#pragma pack(pop)

// Size in bytes of a wave format: XMA2 formats take 0x20 bytes, a PCM format takes the size of the extended header
// when bFlag is set and of the plain PCM header otherwise, and every other format the header plus its extra bytes.
// src: PC_PDB_2019 0x141b014dc
size_t XAPOBaseWaveHlpNameSpace_GetWaveFormatSize(const tWAVEFORMATEX* pFormatSource, BOOL nAccess)
{
    if (pFormatSource->wFormatTag == WAVE_FORMAT_XMA2) {
        return 0x20;
    }
    if (pFormatSource->wFormatTag == WAVE_FORMAT_PCM) {
        return nAccess ? sizeof(tWAVEFORMATEX) : sizeof(PcmWaveFormat);
    }
    return sizeof(tWAVEFORMATEX) + pFormatSource->cbSize;
}
}   // namespace ns_XAPOBaseWaveHlpNameSpace_GetWaveFormatSize

// @f4 0x141b0150c  dxsdk/audio/shared/wavehlp.cpp:86
namespace ns_XAPOBaseWaveHlpNameSpace_CompareMemoryOffset {
// src: PC_PDB_2019 0x141b0150c XAPOBaseWaveHlpNameSpace::CompareMemoryOffset (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, built with Visual C++ 2005 SP1 /O1 /MD (kit route). The callee is the static CRT's memcmp-style compare.

uint64_t memcmp_2(uint64_t, uint64_t, uint64_t);

namespace XAPOBaseWaveHlpNameSpace {
uint32_t CompareMemoryOffset(uint64_t pv1, uint64_t pv2, uint64_t nSize, uint64_t nOffset)
{
    uint64_t memcmp;
    memcmp = memcmp_2((pv1 + nOffset), (pv2 + nOffset), (nSize - nOffset));
    return (uint32_t)((uint32_t)memcmp == 0);
}
}
}   // namespace ns_XAPOBaseWaveHlpNameSpace_CompareMemoryOffset

// @f4 0x141b01544  dxsdk/sdk/inc/strsafe.h:8951
namespace ns_StringVPrintfWorkerA {
// src: PC_PDB_2019 0x141b01544 StringVPrintfWorkerA (library brief, PDB facts drop edec9b8); the strsafe.h worker used by the
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).
long StringVPrintfWorkerA(char* pszDest, size_t cchDest, size_t* pcchNewDestLength, const char* pszFormat, va_list argList)
{
    long hr = 0;
    size_t cchMax = cchDest - 1;
    size_t cchNewDestLength = 0;
    int iRet = _vsnprintf(pszDest, cchMax, pszFormat, argList);

    if ((iRet < 0) || (((size_t)iRet) > cchMax))
    {
        pszDest[cchMax] = '\0';
        cchNewDestLength = cchMax;
        hr = (long)0x8007007A;
    }
    else if (((size_t)iRet) == cchMax)
    {
        pszDest[cchMax] = '\0';
        cchNewDestLength = cchMax;
    }
    else
    {
        cchNewDestLength = (size_t)iRet;
    }

    if (pcchNewDestLength)
    {
        *pcchNewDestLength = cchNewDestLength;
    }
    return hr;
}
}   // namespace ns_StringVPrintfWorkerA

// @f4 0x141b016c4  dxsdk/audio/xaudio2/leap/xapo/source/base/xapobase.cpp:154
// src: PC_PDB_2019 0x141b016c4 CXAPOBase::CXAPOBase (library brief, PDB facts drop edec9b8); written as a free function over
// byte offsets of the object (Q4/Q9 debt). DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

uint64_t CXAPOBase_ctor(uint8_t* self, uint64_t pRegistrationProperties)
{
    *(uint64_t *)&((fields::CXAPOBase *)self)->m_pRegistrationProperties = pRegistrationProperties;
    ((fields::CXAPOBase *)self)->m_nSrcFormatType = 7;
    *(uint64_t *)&((fields::CXAPOBase *)self)->m_pfnMatrixMixFunction = (uint64_t)0;
    *(uint64_t *)&((fields::CXAPOBase *)self)->m_pfl32MatrixCoefficients = (uint64_t)0;
    *(uint32_t *)&((fields::CXAPOBase *)self)->m_fIsScalarMatrix = 1;
    *(uint32_t *)&((fields::CXAPOBase *)self)->m_lReferenceCount = 1;
    *(uint32_t *)&((fields::CXAPOBase *)self)->m_fIsLocked = 0;
    return (uint64_t)self;
}

// @f4 0x141b016ec  dxsdk/audio/shared/channelmatrix.cpp:130
extern "C" __declspec(dllimport) void* __stdcall GetProcessHeap();
extern "C" __declspec(dllimport) void* __stdcall HeapAlloc(void* heap, unsigned long flags, size_t bytes);
extern "C" __declspec(dllimport) int __stdcall HeapFree(void* heap, unsigned long flags, void* block);

void BubbleSort_xapobase(float* fltValues, int* pIndices, int cCount);

// src: PC_PDB_2019 0x141b016ec
long SetMixFromAngles(int cSrcChannels, int cDstChannels, float* fltSrcAngles, float* fltDstAngles, float* fltMixMtx)
{
    long hr = 0;
    int* pSrcMap = 0;
    int* pDstMap = 0;
    float* pDstSum = 0;

    pSrcMap = (int*)HeapAlloc(GetProcessHeap(), 0, cSrcChannels * sizeof(int));
    if (!pSrcMap)
    {
        hr = 0x8007000e;
        goto lerror;
    }

    pDstMap = (int*)HeapAlloc(GetProcessHeap(), 0, cDstChannels * sizeof(int));
    if (!pDstMap)
    {
        hr = 0x8007000e;
        goto lerror;
    }

    pDstSum = (float*)HeapAlloc(GetProcessHeap(), 0, cDstChannels * sizeof(float));
    if (!pDstSum)
    {
        hr = 0x8007000e;
        goto lerror;
    }

    for (int i = 0; i < cSrcChannels; ++i)
        pSrcMap[i] = i;
    for (int i = 0; i < cDstChannels; ++i)
        pDstMap[i] = i;

    BubbleSort_xapobase(fltSrcAngles, pSrcMap, cSrcChannels);
    BubbleSort_xapobase(fltDstAngles, pDstMap, cDstChannels);

    int iSrcFirst = cSrcChannels;
    int iDstFirst = cDstChannels;
    for (int i = 0; i < cSrcChannels; ++i)
    {
        if (fltSrcAngles[i] >= 0.0f)
        {
            iSrcFirst = i;
            break;
        }
    }

    for (int i = 0; i < cDstChannels; ++i)
    {
        if (fltDstAngles[i] >= 0.0f)
        {
            iDstFirst = i;
            break;
        }
    }

    int cValidDst = cDstChannels - iDstFirst;

    for (int i = 0; i < cDstChannels; ++i)
    {
        pDstSum[i] = 0.0f;
        for (int j = 0; j < cSrcChannels; ++j)
            fltMixMtx[i * cSrcChannels + j] = 0.0f;
    }

    if (cValidDst > 0)
    {
        for (int iSrc = iSrcFirst; iSrc < cSrcChannels; iSrc++)
        {
            int iDst = iDstFirst;
            for (; iDst < cDstChannels; ++iDst)
            {
                if (fltSrcAngles[iSrc] <= fltDstAngles[iDst])
                    break;
            }

            int iDstNext = iDstFirst + (iDst - iDstFirst) % cValidDst;
            int iDstPrev = iDstFirst + (iDst - iDstFirst + cValidDst - 1) % cValidDst;

            float fltDiff = fltDstAngles[iDstNext] - fltDstAngles[iDstPrev];
            float fltSpan = fltDiff - floorf(fltDiff / 360.0f) * 360.0f;

            float fltDelta = fltSrcAngles[iSrc] - fltDstAngles[iDstPrev];
            float fltOffset = fltDelta - floorf(fltDelta / 360.0f) * 360.0f;

            if (iDstPrev == iDstNext)
            {
                fltMixMtx[pDstMap[iDstPrev] * cSrcChannels + pSrcMap[iSrc]] = 1.0f;
                pDstSum[pDstMap[iDstPrev]] += 1.0f;
            }
            else
            {
                if (fltSpan == 0.0f)
                {
                    hr = 0x80070057;
                    goto lerror;
                }

                double dAngle = (fltOffset / fltSpan) * 3.1415926535 * 0.5;
                float fltPrev = (float)cos(dAngle);
                if (fltPrev < 0.0f)
                    fltPrev = 0.0f;
                float fltNext = (float)sin(dAngle);
                if (fltNext < 0.0f)
                    fltNext = 0.0f;
                if (cDstChannels == 1)
                {
                    fltPrev = fltNext = 1.0f;
                }

                fltMixMtx[pDstMap[iDstPrev] * cSrcChannels + pSrcMap[iSrc]] = fltPrev;
                fltMixMtx[pDstMap[iDstNext] * cSrcChannels + pSrcMap[iSrc]] = fltNext;
                pDstSum[pDstMap[iDstPrev]] += fltPrev;
                pDstSum[pDstMap[iDstNext]] += fltNext;
            }
        }

        float fltMax = 0.0f;
        for (int i = 0; i < cDstChannels; ++i)
        {
            if (pDstSum[i] > fltMax)
                fltMax = pDstSum[i];
        }

        if (fltMax != 0.0f)
        {
            for (int d = 0; d < cDstChannels; ++d)
            {
                for (int s = 0; s < cSrcChannels; ++s)
                {
                    fltMixMtx[d * cSrcChannels + s] = (float)(int)((fltMixMtx[d * cSrcChannels + s] / fltMax) * 1000.0f + 0.5f) / 1000.0f;
                }
            }
        }
    }

lerror:
    HeapFree(GetProcessHeap(), 0, pSrcMap);
    HeapFree(GetProcessHeap(), 0, pDstMap);
    HeapFree(GetProcessHeap(), 0, pDstSum);
    return hr;
}

// @f4 0x141b01c24  dxsdk/audio/shared/wavehlp.cpp:551
namespace ns_XAPOBaseWaveHlpNameSpace_GuidFromWaveFormat {
// src: PC_PDB_2019 0x141b01c24 XAPOBaseWaveHlpNameSpace::GuidFromWaveFormat (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

#pragma pack(push, 1)
struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint64_t Data4; };   // Q14: Data4 held as one 8-byte field (guiddef.h has unsigned char[8]); with the array VS2005 /GS treats the local as a buffer and adds a cookie the game lacks
struct WAVEFORMATEXTENSIBLE { tWAVEFORMATEX Format; uint16_t wValidBitsPerSample; uint32_t dwChannelMask; _GUID SubFormat; };
#pragma pack(pop)
extern _GUID XAPOBaseWaveHlpNameSpace_g_guidWaveFormatExtensibleBase;

namespace XAPOBaseWaveHlpNameSpace {
_GUID GuidFromWaveFormat(const tWAVEFORMATEX* pFormat)
{
    if (pFormat->wFormatTag == 0xfffe)
        return ((const WAVEFORMATEXTENSIBLE*)pFormat)->SubFormat;
    _GUID guid = XAPOBaseWaveHlpNameSpace_g_guidWaveFormatExtensibleBase;
    guid.Data1 = pFormat->wFormatTag;
    return guid;
}
}
}   // namespace ns_XAPOBaseWaveHlpNameSpace_GuidFromWaveFormat

// @f4 0x141b01c5c  dxsdk/audio/shared/wavehlp.cpp:514
namespace ns_XAPOBaseWaveHlpNameSpace_TagFromWaveFormat {
// src: PC_PDB_2019 0x141b01c5c XAPOBaseWaveHlpNameSpace::TagFromWaveFormat(pFormat) (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route). Stand-in layouts of the wave format records.

#pragma pack(push, 1)
struct GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
struct WAVEFORMATEXTENSIBLE { tWAVEFORMATEX Format; uint16_t wValidBitsPerSample; uint32_t dwChannelMask; GUID SubFormat; };
#pragma pack(pop)
extern uint8_t XAPOBaseWaveHlpNameSpace_g_guidWaveFormatExtensibleBase_Data2[];
uint64_t memcmp_2(const void*, const void*, uint32_t);

namespace XAPOBaseWaveHlpNameSpace {
uint16_t TagFromWaveFormat(const tWAVEFORMATEX* pFormat)
{
    uint32_t tag = pFormat->wFormatTag;   // Q14: widened local, compared as 16 bits, keeps the tag in eax for the return
    if ((uint16_t)tag == 0xfffe) {
        const WAVEFORMATEXTENSIBLE* pExt = (const WAVEFORMATEXTENSIBLE*)pFormat;
        if ((uint32_t)memcmp_2(&pExt->SubFormat.Data2, XAPOBaseWaveHlpNameSpace_g_guidWaveFormatExtensibleBase_Data2, 0xc) == 0)
            return (uint16_t)pExt->SubFormat.Data1;
        return 0;
    }
    return (uint16_t)tag;
}
}
}   // namespace ns_XAPOBaseWaveHlpNameSpace_TagFromWaveFormat

// @f4 0x141b01c98  dxsdk/audio/shared/wavehlp.cpp:374
namespace ns_XAPOBaseWaveHlpNameSpace_AllocateWaveFormatCopy {
// src: PC_PDB_2019 0x141b01c98 XAPOBaseWaveHlpNameSpace::AllocateWaveFormatCopy (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

#pragma pack(push, 1)
#pragma pack(pop)

void* AllocateDefaultAlignedBytes(uint64_t);

namespace XAPOBaseWaveHlpNameSpace {

tWAVEFORMATEX* AllocateWaveFormatCopy(const tWAVEFORMATEX* pFormatSource)
{
    uint64_t nCopySize;
    uint64_t nAllocSize;
    if (pFormatSource->wFormatTag == 0x165) {
        nCopySize = 0x20;
    } else if (pFormatSource->wFormatTag == 1) {
        nCopySize = 0x10;
    } else {
        nCopySize = 0x12 + (uint64_t)pFormatSource->cbSize;
    }
    if (pFormatSource->wFormatTag == 0x165) {
        nAllocSize = 0x20;
    } else if (pFormatSource->wFormatTag == 1) {
        nAllocSize = 0x12;
    } else {
        nAllocSize = 0x12 + (uint64_t)pFormatSource->cbSize;
    }
    tWAVEFORMATEX* p = (tWAVEFORMATEX*)AllocateDefaultAlignedBytes(nAllocSize);
    if (p) {
        memcpy(p, pFormatSource, nCopySize);
        memset((uint8_t*)p + nCopySize, 0, nAllocSize - nCopySize);
    }
    return p;
}
}
}   // namespace ns_XAPOBaseWaveHlpNameSpace_AllocateWaveFormatCopy

// @f4 0x141b01d38  dxsdk/audio/shared/wavehlp.cpp:335
namespace ns_XAPOBaseWaveHlpNameSpace_WaveFormatCopy {
// src: PC_PDB_2019 0x141b01d38 XAPOBaseWaveHlpNameSpace::WaveFormatCopy (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).
#pragma pack(push, 1)
#pragma pack(pop)


namespace XAPOBaseWaveHlpNameSpace {
void WaveFormatCopy(const tWAVEFORMATEX* pFormatSource, tWAVEFORMATEX* pFormatDest, unsigned __int64* pnSizeDest)
{
    unsigned __int64 nSizeOld = *pnSizeDest;
    unsigned __int64 nSize;
    if (pFormatSource->wFormatTag == 0x165) {
        nSize = 0x20;
    } else if (pFormatSource->wFormatTag == 1) {
        nSize = 0x12;
    } else {
        nSize = sizeof(tWAVEFORMATEX) + pFormatSource->cbSize;
    }
    *pnSizeDest = nSize;
    if (nSize <= nSizeOld) { // Q14: operand order
        unsigned __int64 nCopy;
        if (pFormatSource->wFormatTag == 0x165) {
            nCopy = 0x20;
        } else if (pFormatSource->wFormatTag == 1) {
            nCopy = 0x10;
        } else {
            nCopy = sizeof(tWAVEFORMATEX) + pFormatSource->cbSize;
        }
        memcpy(pFormatDest, pFormatSource, nCopy);
        memset((uint8_t*)pFormatDest + nCopy, 0, nSizeOld - nCopy);
    }
}
}
}   // namespace ns_XAPOBaseWaveHlpNameSpace_WaveFormatCopy

// @f4 0x141b01dc8  dxsdk/audio/shared/wavehlp.cpp:174
namespace ns_XAPOBaseWaveHlpNameSpace_WaveFormatInitialize {
// 0x141b01dc8 (388 B) XAPOBaseWaveHlpNameSpace::WaveFormatInitialize  // src: PDB 1.10.155
// DirectX SDK XAPO helper (xapobase.obj), Visual C++ 2005 SP1.
// src: Windows SDK mmreg.h / guiddef.h (tWAVEFORMATEX, WAVEFORMATEXTENSIBLE, ADPCMWAVEFORMAT, GUID)

typedef unsigned short WORD;
typedef unsigned long DWORD;

typedef _GUID GUID;

#pragma pack(push, 1)
#pragma pack(pop)
typedef tWAVEFORMATEX WAVEFORMATEX;

struct WAVEFORMATEXTENSIBLE
{
    WAVEFORMATEX Format;
    union
    {
        WORD wValidBitsPerSample;
        WORD wSamplesPerBlock;
        WORD wReserved;
    } Samples;
    DWORD dwChannelMask;
    GUID SubFormat;
};

#pragma pack(push, 2)
struct ADPCMCOEFSET
{
    short iCoef1;
    short iCoef2;
};

struct ADPCMWAVEFORMAT
{
    WAVEFORMATEX wfx;
    WORD wSamplesPerBlock;
    WORD wNumCoef;
    ADPCMCOEFSET aCoef[7];
};
#pragma pack(pop)

extern const GUID XAPOBaseWaveHlpNameSpace_g_guidWaveFormatExtensibleBase;          // {00000000-0000-0010-8000-00aa00389b71} wave-format GUID template
extern const short g_pAdpcmCoefficients1[7];      // standard ADPCM iCoef1 values
extern const short g_pAdpcmCoefficients2[7];      // standard ADPCM iCoef2 values
extern const DWORD ChannelMaskTable[8];      // SPEAKER_MONO .. SPEAKER_7POINT1_SURROUND by channel count - 1

namespace XAPOBaseWaveHlpNameSpace
{
    inline GUID GuidFromTag(WORD wFormatTag)
    {
        GUID guid = XAPOBaseWaveHlpNameSpace_g_guidWaveFormatExtensibleBase;
        guid.Data1 = wFormatTag;
        return guid;
    }

    void WaveFormatInitialize(WAVEFORMATEX* pOutputFormat, size_t nFormatSize, WORD wFormatTag, WORD nChannels,
                              DWORD nSamplesPerSec, WORD wBitsPerSample, WORD wValidBitsPerSample,
                              DWORD dwChannelMask, WORD wSamplesPerAdpcmBlock)
    {
        WORD wBits = (wFormatTag == 2) ? 4 : ((wFormatTag == 3) ? 32 : 0);
        if (wBitsPerSample != 0)
            wBits = wBitsPerSample;

        pOutputFormat->cbSize = (WORD)(nFormatSize - sizeof(WAVEFORMATEX));
        pOutputFormat->wBitsPerSample = wBits;
        pOutputFormat->nChannels = nChannels;
        pOutputFormat->nSamplesPerSec = nSamplesPerSec;

        if (wFormatTag != 2)
        {
            pOutputFormat->nBlockAlign = (WORD)(wBits * nChannels / 8);
            pOutputFormat->nAvgBytesPerSec = pOutputFormat->nBlockAlign * nSamplesPerSec;
        }
        else
        {
            ADPCMWAVEFORMAT* pAdpcm = (ADPCMWAVEFORMAT*)pOutputFormat;
            pOutputFormat->nBlockAlign = (WORD)(nChannels * 7 + (wSamplesPerAdpcmBlock - 2) * nChannels * 4 / 8);
            pOutputFormat->nAvgBytesPerSec = pOutputFormat->nBlockAlign * nSamplesPerSec / wSamplesPerAdpcmBlock;
            pAdpcm->wNumCoef = 7;
            pAdpcm->wSamplesPerBlock = wSamplesPerAdpcmBlock;
            for (int i = 0; i < 7; i++)
            {
                pAdpcm->aCoef[i].iCoef1 = g_pAdpcmCoefficients1[i];
                pAdpcm->aCoef[i].iCoef2 = g_pAdpcmCoefficients2[i];
            }
        }

        if (nFormatSize != sizeof(WAVEFORMATEXTENSIBLE))
        {
            pOutputFormat->wFormatTag = wFormatTag;
        }
        else
        {
            WAVEFORMATEXTENSIBLE* pFormatEx = (WAVEFORMATEXTENSIBLE*)pOutputFormat;
            pOutputFormat->wFormatTag = 0xfffe;
            if (wValidBitsPerSample != 0)
                wBits = wValidBitsPerSample;
            pFormatEx->SubFormat = GuidFromTag(wFormatTag);
            pFormatEx->Samples.wValidBitsPerSample = wBits;
            if (dwChannelMask == 0xffffffff)
            {
                DWORD dwMask = 0;
                if ((DWORD)(nChannels - 1) <= 7)
                    dwMask = ChannelMaskTable[(DWORD)(nChannels - 1)];
                pFormatEx->dwChannelMask = dwMask;
            }
            else
            {
                pFormatEx->dwChannelMask = dwChannelMask;
            }
        }
    }
}
}   // namespace ns_XAPOBaseWaveHlpNameSpace_WaveFormatInitialize

// @f4 0x141b01fa0  dxsdk/sdk/inc/strsafe.h:4715
namespace ns_StringCbPrintfA {
// src: PC_PDB_2019 0x141b01fa0 StringCbPrintfA (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

// strsafe.h helpers (STRSAFEWORKERAPI static __inline); the original inlines both into StringCbPrintfA.
static __inline long StringVPrintfWorkerA(char* pszDest, size_t cchDest, size_t* pcchNewDestLength, const char* pszFormat, va_list argList)
{
    long hr = 0;
    size_t cchMax = cchDest - 1;
    size_t cchNewDestLength = 0;
    int iRet = _vsnprintf(pszDest, cchMax, pszFormat, argList);

    if ((iRet < 0) || (((size_t)iRet) > cchMax))
    {
        pszDest[cchMax] = '\0';
        cchNewDestLength = cchMax;
        hr = (long)0x8007007A;
    }
    else if (((size_t)iRet) == cchMax)
    {
        pszDest[cchMax] = '\0';
        cchNewDestLength = cchMax;
    }
    else
    {
        cchNewDestLength = (size_t)iRet;
    }

    if (pcchNewDestLength)
    {
        *pcchNewDestLength = cchNewDestLength;
    }
    return hr;
}

static __inline long StringValidateDestA(const char* pszDest, size_t cchDest, const size_t cchMax)
{
    long hr = 0;

    if ((cchDest == 0) || (cchDest > cchMax))
    {
        hr = (long)0x80070057;
    }
    return hr;
}

long StringCbPrintfA(char* pszDest, unsigned __int64 cbDest, const char* pszFormat, ...)
{
    size_t cchDest = cbDest / sizeof(char);
    long hr = StringValidateDestA(pszDest, cchDest, 2147483647);

    if (hr >= 0)
    {
        va_list argList;
        va_start(argList, pszFormat);
        hr = StringVPrintfWorkerA(pszDest, cchDest, 0, pszFormat, argList);
        va_end(argList);
    }
    return hr;
}
}   // namespace ns_StringCbPrintfA

// @f4 0x141b02058  dxsdk/audio/shared/channelmatrix.cpp:239
namespace ns_SetMixFromChannelMask {
extern "C" __declspec(dllimport) void* __stdcall GetProcessHeap();
extern "C" __declspec(dllimport) void* __stdcall HeapAlloc(void* heap, unsigned long flags, size_t bytes);
extern "C" __declspec(dllimport) int __stdcall HeapFree(void* heap, unsigned long flags, void* block);

int SetMixFromAngles(int cSrcChannels, int cDstChannels, float* fltSrcAngles, float* fltDstAngles, float* fltMixMtx);

static inline int CountChannels(unsigned int mask)
{
    int count = 0;
    while (mask)
    {
        mask &= mask - 1;
        count++;
    }
    return count;
}

// src: PDB 1.10.155
long SetMixFromChannelMask(int cSrcChannels, int cDstChannels, unsigned int srcMask, unsigned int dstMask, float* fltMixMtx)
{
    if (cSrcChannels == 0 || cDstChannels == 0)
        return 0x80070057;

    if (srcMask != 0 && cSrcChannels != CountChannels(srcMask))
        return 0x80070057;
    if (dstMask != 0 && cDstChannels != CountChannels(dstMask))
        return 0x80070057;

    int fCommon = (srcMask == 0x3f || srcMask == 0x60f) && (dstMask == 0x3f || dstMask == 0x60f);
    if (srcMask == 0 || dstMask == 0)
        fCommon = 1;

    if (fCommon)
    {
        memset(fltMixMtx, 0, cSrcChannels * cDstChannels * sizeof(float));
        int count = cSrcChannels;
        if (cDstChannels < cSrcChannels)
            count = cDstChannels;
        for (int i = 0; i < count; ++i)
            fltMixMtx[i * (cSrcChannels + 1)] = 1.0f;
        return 0;
    }

    if (srcMask == 4)
    {
        fltMixMtx[0] = 1.0f;
        if (cDstChannels > 1)
        {
            fltMixMtx[1] = 1.0f;
            for (int i = 2; i < cDstChannels; ++i)
                fltMixMtx[i] = 0.0f;
        }
        return 0;
    }

    float rgfltSpeakerDirection[11] = {
        330.0f, 30.0f, 0.0f, -360.0f, 225.0f, 135.0f, 345.0f, 15.0f, 180.0f, 250.0f, 110.0f
    };

    long hr;
    unsigned int bit = 1;
    int cSrcCount = 0;
    int cDstCount = 0;
    float* pDstAngles = 0;
    float* pSrcAngles = (float*)HeapAlloc(GetProcessHeap(), 0, cSrcChannels * sizeof(float));
    if (!pSrcAngles)
    {
        hr = 0x8007000e;
        goto lerror;
    }
    pDstAngles = (float*)HeapAlloc(GetProcessHeap(), 0, cDstChannels * sizeof(float));
    if (!pDstAngles)
    {
        hr = 0x8007000e;
        goto lerror;
    }

    for (unsigned int i = 0; i < 11; ++i)
    {
        if (srcMask & bit)
        {
            if (cSrcCount == cSrcChannels)
            {
                hr = 0x80070057;
                goto lerror;
            }
            pSrcAngles[cSrcCount++] = rgfltSpeakerDirection[i];
        }
        if (dstMask & bit)
        {
            if (cDstCount == cDstChannels)
            {
                hr = 0x80070057;
                goto lerror;
            }
            pDstAngles[cDstCount++] = rgfltSpeakerDirection[i];
        }
        bit <<= 1;
    }

    for (int i = cSrcCount; i < cSrcChannels; ++i)
        pSrcAngles[i] = -360.0f;
    for (int i = cDstCount; i < cDstChannels; ++i)
        pDstAngles[i] = -360.0f;

    hr = SetMixFromAngles(cSrcChannels, cDstChannels, pSrcAngles, pDstAngles, fltMixMtx);
    if (hr < 0)
        goto lerror;

    int iSrc = 0;
    int iDst = 0;
    bit = 1;
    for (unsigned int i = 0; i < 11; ++i)
    {
        if (i < 11 && rgfltSpeakerDirection[i] >= 0.0f)
            goto loopend;

        if ((srcMask & bit) && (dstMask & bit))
            fltMixMtx[iDst * cSrcChannels + iSrc] = 1.0f;

        if (!(srcMask & bit) && (dstMask & bit))
        {
            if (!(bit & 8))
            {
                hr = 0x80004001;
                goto lerror;
            }
        }
        if ((srcMask & bit) && !(dstMask & bit))
        {
            if (bit & 8)
            {
                if (cSrcChannels == 1)
                {
                    for (int d = 0; d < cDstChannels; ++d)
                        fltMixMtx[d] = 1.0f / (float)cDstChannels;
                }
                else
                {
                    float fltLfe = 1.0f / (float)(cSrcChannels - 1);
                    for (int d = 0; d < cDstChannels; ++d)
                    {
                        for (int s = 0; s < cSrcChannels; ++s)
                        {
                            if (s == iSrc)
                                fltMixMtx[d * cSrcChannels + s] = fltLfe / ((float)cDstChannels + fltLfe);
                            else
                                fltMixMtx[d * cSrcChannels + s] = ((float)cDstChannels * fltMixMtx[d * cSrcChannels + s]) / ((float)cDstChannels + fltLfe);
                        }
                    }
                }
            }
            else
            {
                hr = 0x80004001;
                goto lerror;
            }
        }

    loopend:
        if (srcMask & bit)
            ++iSrc;
        if (dstMask & bit)
            ++iDst;
        bit <<= 1;
    }

lerror:
    HeapFree(GetProcessHeap(), 0, pSrcAngles);
    HeapFree(GetProcessHeap(), 0, pDstAngles);
    return hr;
}
}   // namespace ns_SetMixFromChannelMask

// @f4 0x141b02510  dxsdk/audio/shared/wavehlp.cpp:1370
namespace ns_XAPOBaseWaveHlpNameSpace_PrintWaveFormatDetails {
// src: PC_PDB_2019 0x141b02510 XAPOBaseWaveHlpNameSpace::PrintWaveFormatDetails (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

#pragma pack(push, 1)
#pragma pack(pop)

long StringCbPrintfA(char* pszDest, unsigned __int64 cbDest, const char* pszFormat, ...);

namespace XAPOBaseWaveHlpNameSpace {
unsigned short TagFromWaveFormat(const tWAVEFORMATEX* pFormat);

void PrintWaveFormatDetails(const tWAVEFORMATEX* pFormat, char* pOutputString, unsigned __int64 nOutputStringSize)
{
    unsigned short tag = TagFromWaveFormat(pFormat);
    if (tag == 0x165) {
        StringCbPrintfA(pOutputString, nOutputStringSize, "XMA1");
        return;
    }
    const char* channels;
    if (pFormat->nChannels == 1) channels = "Mono";
    else if (pFormat->nChannels == 2) channels = "Stereo";
    else if (pFormat->nChannels == 3) channels = "2.1";
    else if (pFormat->nChannels == 4) channels = "Quad";
    else if (pFormat->nChannels == 5) channels = "4.1";
    else if (pFormat->nChannels == 6) channels = "5.1";
    else if (pFormat->nChannels == 7) channels = "6.1";
    else channels = (pFormat->nChannels == 8) ? "7.1" : "ManyChannels";
    const char* type;
    if (tag == 3) type = "Float";
    else if (tag == 2) type = "Adpcm";
    else if (tag == 0x166) type = "XMA2";
    else if (tag == 0x161) type = "WMAStd";
    else if (tag == 0x162) type = "WMAPro";
    else if (tag == 0x164) type = "WMASpdif";
    else if (tag == 0x92) type = "AC3Spdif";
    else if (tag != 1) type = "Unknown";
    else if (pFormat->wBitsPerSample == 8) type = "Pcm8Bit";
    else if (pFormat->wBitsPerSample == 16) type = "Pcm16Bit";
    else if (pFormat->wBitsPerSample == 24) type = "Pcm24Bit";
    else type = (pFormat->wBitsPerSample == 32) ? "Pcm32Bit" : "BadBitsPerSample";
    StringCbPrintfA(pOutputString, nOutputStringSize, "%luk%s%s", pFormat->nSamplesPerSec / 1000, type, channels);
}
}
}   // namespace ns_XAPOBaseWaveHlpNameSpace_PrintWaveFormatDetails

// @f4 0x141b026d4  dxsdk/audio/shared/wavehlp.cpp:1333
namespace ns_XAPOBaseWaveHlpNameSpace_WaveFillSilence {
// src: PC_PDB_2019 0x141b026d4 XAPOBaseWaveHlpNameSpace::WaveFillSilence (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

#pragma pack(push, 1)
#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace {
uint16_t TagFromWaveFormat(const tWAVEFORMATEX* pFormat);
}

namespace XAPOBaseWaveHlpNameSpace {
void WaveFillSilence(void* pvBuffer, unsigned __int64 nSizeInBytes, const tWAVEFORMATEX* pFormat)
{
    uint32_t fill;
    if (TagFromWaveFormat(pFormat) == 1 || TagFromWaveFormat(pFormat) == 3) {
        fill = (pFormat->wBitsPerSample == 8) ? 0x80 : 0;   // 8-bit PCM silence is 0x80
    } else {
        fill = 0;
    }
    memset(pvBuffer, fill, nSizeInBytes);
}
}
}   // namespace ns_XAPOBaseWaveHlpNameSpace_WaveFillSilence

// @f4 0x141b02738  dxsdk/audio/shared/wavehlp.cpp:1222
namespace ns_XAPOBaseWaveHlpNameSpace_IsValidWaveFormat {
// src: PC_PDB_2019 0x141b02738 XAPOBaseWaveHlpNameSpace::IsValidWaveFormat(pFormat)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD. Stand-in layouts.

#pragma pack(push, 1)
#pragma pack(pop)

int XAPOBaseWaveHlpNameSpace_IsValidXma2WaveFormat(const tWAVEFORMATEX*);
int XAPOBaseWaveHlpNameSpace_IsValidXmaWaveFormat(const tWAVEFORMATEX*);
int XAPOBaseWaveHlpNameSpace_IsValidXWMAWaveFormat(const tWAVEFORMATEX*);
int XAPOBaseWaveHlpNameSpace_IsValidFloatWaveFormat(const tWAVEFORMATEX*);
int XAPOBaseWaveHlpNameSpace_IsValidAdpcmWaveFormat(const tWAVEFORMATEX*);
int XAPOBaseWaveHlpNameSpace_IsValidPcmWaveFormat(const tWAVEFORMATEX*);
int XAPOBaseWaveHlpNameSpace_IsValidExtensibleWaveFormat(const tWAVEFORMATEX*);

namespace XAPOBaseWaveHlpNameSpace {
unsigned short TagFromWaveFormat(const tWAVEFORMATEX* pFormat);
void PrintWaveFormatDetails(const tWAVEFORMATEX* pFormat, char* pBuffer, size_t cchBuffer);

int IsValidWaveFormat(const tWAVEFORMATEX* pFormat)
{
    int result = 1;
    char szFormat[0x40];
    if (pFormat->wFormatTag != 0x165) {
        if (pFormat->nChannels == 0) result = 0;
        if (pFormat->nSamplesPerSec == 0) result = 0;
    }
    switch (TagFromWaveFormat(pFormat)) {
    case 1:
        if (!XAPOBaseWaveHlpNameSpace_IsValidPcmWaveFormat(pFormat)) result = 0;
        break;
    case 3:
        if (!XAPOBaseWaveHlpNameSpace_IsValidFloatWaveFormat(pFormat)) result = 0;
        break;
    case 2:
        if (!XAPOBaseWaveHlpNameSpace_IsValidAdpcmWaveFormat(pFormat)) result = 0;
        break;
    case 0x161:
    case 0x162:
        if (!XAPOBaseWaveHlpNameSpace_IsValidXWMAWaveFormat(pFormat)) result = 0;
        break;
    case 0x165:
        if (!XAPOBaseWaveHlpNameSpace_IsValidXmaWaveFormat(pFormat)) result = 0;
        break;
    case 0x166:
        if (!XAPOBaseWaveHlpNameSpace_IsValidXma2WaveFormat(pFormat)) result = 0;
        break;
    }
    if (pFormat->wFormatTag == 0xfffe)
        if (!XAPOBaseWaveHlpNameSpace_IsValidExtensibleWaveFormat(pFormat)) result = 0;
    if (!result && pFormat->wFormatTag != 0x165)
        PrintWaveFormatDetails(pFormat, szFormat, sizeof(szFormat));
    return result;
}
}
}   // namespace ns_XAPOBaseWaveHlpNameSpace_IsValidWaveFormat

// @f4 0x141b0284c  dxsdk/audio/shared/wavehlp.cpp:418
namespace ns_XAPOBaseWaveHlpNameSpace_WaveFormatExtensibleCopy {
// src: PC_PDB_2019 0x141b0284c XAPOBaseWaveHlpNameSpace::WaveFormatExtensibleCopy (PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).
#pragma pack(push, 1)
struct WAVEFORMATEXTENSIBLE { tWAVEFORMATEX Format; uint16_t wValidBitsPerSample; uint32_t dwChannelMask; _GUID SubFormat; };
#pragma pack(pop)
extern _GUID XAPOBaseWaveHlpNameSpace_g_guidWaveFormatExtensibleBase;
unsigned long XAPOBaseWaveHlpNameSpace_ChannelMaskFromWaveFormat(const tWAVEFORMATEX* pFormat, int bGenerateIfNecessary);   // XAPOBaseWaveHlpNameSpace::ChannelMaskFromWaveFormat (PDB hint, not in the symbol map)

namespace XAPOBaseWaveHlpNameSpace {
void WaveFormatCopy(const tWAVEFORMATEX* pFormatSource, tWAVEFORMATEX* pFormatDest, unsigned __int64* pnSizeDest);
// Q14: the original inlines GuidFromWaveFormat's non-extensible path (it never calls 0x141b01c24) and reuses the tag read
// before WaveFormatCopy; a by-value helper on that tag reproduces the frame (a local _GUID in the body adds a /GS cookie).
static inline _GUID SubFormatFromTag(uint16_t wFormatTag)
{
    _GUID guid = XAPOBaseWaveHlpNameSpace_g_guidWaveFormatExtensibleBase;
    guid.Data1 = wFormatTag;
    return guid;
}

void WaveFormatExtensibleCopy(const tWAVEFORMATEX* pFormatSource, WAVEFORMATEXTENSIBLE* pFormatDest, unsigned __int64* pnSizeDest, int bGenerateIfNecessary)
{
    uint16_t tag = pFormatSource->wFormatTag;   // Q14: read once before the copy, as in the original
    WaveFormatCopy(pFormatSource, &pFormatDest->Format, pnSizeDest);
    if (tag != 0xfffe) {
        pFormatDest->Format.wFormatTag = 0xfffe;
        pFormatDest->Format.cbSize = 22;
        pFormatDest->wValidBitsPerSample = pFormatSource->wBitsPerSample;
        pFormatDest->dwChannelMask = XAPOBaseWaveHlpNameSpace_ChannelMaskFromWaveFormat(pFormatSource, bGenerateIfNecessary);
        pFormatDest->SubFormat = SubFormatFromTag(tag);
        *pnSizeDest = sizeof(WAVEFORMATEXTENSIBLE);
    }
}
}
}   // namespace ns_XAPOBaseWaveHlpNameSpace_WaveFormatExtensibleCopy

// @f4 0x141b028c8  dxsdk/audio/shared/wavehlp.cpp:276
namespace ns_XAPOBaseWaveHlpNameSpace_AllocateWaveFormatInitialize {
// src: PC_PDB_2019 0x141b028c8 XAPOBaseWaveHlpNameSpace::AllocateWaveFormatInitialize
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

#pragma pack(push, 1)
#pragma pack(pop)

void* AllocateDefaultAlignedBytes(uint64_t);

namespace XAPOBaseWaveHlpNameSpace {
void WaveFormatInitialize(tWAVEFORMATEX*, uint64_t, uint16_t, uint16_t, unsigned long, uint16_t, uint16_t, unsigned long, uint16_t);

tWAVEFORMATEX* AllocateWaveFormatInitialize(uint64_t nFormatSize, uint16_t wFormatTag, uint16_t nChannels, unsigned long nSamplesPerSec, uint16_t wBitsPerSample, uint16_t wValidBitsPerSample, unsigned long dwChannelMask, uint16_t wSamplesPerAdpcmBlock)
{
    if (wFormatTag == 2) {
        nFormatSize = 0x32;
    } else {
        if (nFormatSize == 0) {
            nFormatSize = 0x12;
        }
        if (nChannels > 2 || dwChannelMask != 0 || (wValidBitsPerSample != 0 && wValidBitsPerSample != wBitsPerSample) || (wFormatTag == 1 && wBitsPerSample > 0x10)) {
            nFormatSize = 0x28;
        }
    }
    tWAVEFORMATEX* p = (tWAVEFORMATEX*)AllocateDefaultAlignedBytes(nFormatSize);
    if (p) {
        WaveFormatInitialize(p, nFormatSize, wFormatTag, nChannels, nSamplesPerSec, wBitsPerSample, wValidBitsPerSample, dwChannelMask, wSamplesPerAdpcmBlock);
    }
    return p;
}
}
}   // namespace ns_XAPOBaseWaveHlpNameSpace_AllocateWaveFormatInitialize

// @f4 0x141b029b0  dxsdk/audio/xaudio2/leap/xapo/source/base/xapobase.cpp:615
namespace ns_CXAPOBase_LockForProcess {
typedef long HRESULT;
typedef int BOOL;
typedef unsigned short WORD;
typedef unsigned long DWORD;
typedef unsigned int UINT32;

extern "C" __declspec(dllimport) void* __stdcall CoTaskMemAlloc(size_t cb);
extern "C" __declspec(dllimport) void __stdcall CoTaskMemFree(void* pv);

#pragma pack(push, 1)
typedef struct tWAVEFORMATEX
{
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
} WAVEFORMATEX;


typedef struct
{
    WAVEFORMATEX Format;
    union
    {
        WORD wValidBitsPerSample;
        WORD wSamplesPerBlock;
        WORD wReserved;
    } Samples;
    DWORD dwChannelMask;
    _GUID SubFormat;
} WAVEFORMATEXTENSIBLE;
#pragma pack(pop)

#pragma pack(push, 1)
struct XAPO_REGISTRATION_PROPERTIES
{
    _GUID clsid;
    wchar_t FriendlyName[256];
    wchar_t CopyrightInfo[256];
    UINT32 MajorVersion;
    UINT32 MinorVersion;
    UINT32 Flags;
    UINT32 MinInputBufferCount;
    UINT32 MaxInputBufferCount;
    UINT32 MinOutputBufferCount;
    UINT32 MaxOutputBufferCount;
};

struct XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS
{
    const WAVEFORMATEX* pFormat;
    UINT32 MaxFrameCount;
};
#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace
{
    WORD TagFromWaveFormat(const WAVEFORMATEX* pFormat);
}

extern const float real_00000000;
extern const UINT32 ChannelMaskTable[8];

// src: PC_PDB_2019 0x141b02058
HRESULT SetMixFromChannelMask(int InputChannelCount, int OutputChannelCount, UINT32 InputChannelMask, UINT32 OutputChannelMask, float* pMatrixCoefficients);
void* OAPIPELINE_GetOptimalMatrixMixFunction(UINT32 SrcFormatType, size_t InputChannelCount, size_t OutputChannelCount, UINT32 MatrixFlags);

struct IXAPO
{
    virtual long LockForProcess(UINT32 InputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters, UINT32 OutputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters) = 0;
};

class CXAPOBase : public IXAPO
{
public:
    virtual long LockForProcess(UINT32 InputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters, UINT32 OutputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters);

    const XAPO_REGISTRATION_PROPERTIES* m_pRegistrationProperties;  // 08
    void* m_pfnMatrixMixFunction;                                   // 10
    float* m_pfl32MatrixCoefficients;                               // 18
    UINT32 m_nSrcFormatType;                                        // 20
    BOOL m_fIsScalarMatrix;                                         // 24
    BOOL m_fIsLocked;                                               // 28
    long m_lReferenceCount;                                         // 2C
};

// src: PC_PDB_2019 0x141b029b0
long CXAPOBase::LockForProcess(UINT32 InputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters, UINT32 OutputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters)
{
    for (size_t u = 0; u < InputLockedParameterCount; ++u)
    {
        if (m_pRegistrationProperties->Flags & 2)
        {
            XAPOBaseWaveHlpNameSpace::TagFromWaveFormat(pInputLockedParameters[u].pFormat);
            XAPOBaseWaveHlpNameSpace::TagFromWaveFormat(pOutputLockedParameters[u].pFormat);
        }
    }

    HRESULT hr = 0;
    if (2 == (m_pRegistrationProperties->Flags & 2))
    {
        UINT32 nInputChannels = pInputLockedParameters[0].pFormat->nChannels;
        UINT32 nOutputChannels = pOutputLockedParameters[0].pFormat->nChannels;

        m_pfl32MatrixCoefficients = (float*)CoTaskMemAlloc(nInputChannels * nOutputChannels * sizeof(float));
        if (m_pfl32MatrixCoefficients == 0)
        {
            hr = (HRESULT)0x8007000E;
        }
        else
        {
            const WAVEFORMATEX* pInputFormat = pInputLockedParameters[0].pFormat;
            WORD wBitsPerSample = pInputFormat->wBitsPerSample;
            WORD wValidBitsPerSample = wBitsPerSample;
            UINT32 dwInputChannelMask = 0;
            if (pInputFormat->wFormatTag == 0xFFFE)
            {
                dwInputChannelMask = ((const WAVEFORMATEXTENSIBLE*)pInputFormat)->dwChannelMask;
                wValidBitsPerSample = ((const WAVEFORMATEXTENSIBLE*)pInputFormat)->Samples.wValidBitsPerSample;
            }

            const WAVEFORMATEX* pOutputFormat = pOutputLockedParameters[0].pFormat;
            UINT32 dwOutputChannelMask = 0;
            if (pOutputFormat->wFormatTag == 0xFFFE)
                dwOutputChannelMask = ((const WAVEFORMATEXTENSIBLE*)pOutputFormat)->dwChannelMask;

            // Q14: the WORD casts and the unsigned constant are chosen for the bytes (mov eax, ebp / add eax, -1)
            if (dwInputChannelMask == 0 && (unsigned short)nInputChannels - 1U <= 7)
                dwInputChannelMask = ChannelMaskTable[(unsigned short)nInputChannels - 1U];
            if (dwOutputChannelMask == 0 && (unsigned short)nOutputChannels - 1U <= 7)
                dwOutputChannelMask = ChannelMaskTable[(unsigned short)nOutputChannels - 1U];

            hr = SetMixFromChannelMask(nInputChannels, nOutputChannels, dwInputChannelMask, dwOutputChannelMask, m_pfl32MatrixCoefficients);
            if (hr >= 0)
            {
                m_fIsScalarMatrix = 0;

                UINT32 uMatrixFlags = 4;
                if (nInputChannels == nOutputChannels)
                {
                    uMatrixFlags = 7;
                    for (size_t uOutput = 0; uOutput < nOutputChannels; ++uOutput)
                    {
                        for (size_t uInput = 0; uInput < nInputChannels; ++uInput)
                        {
                            if (uInput != uOutput)
                            {
                                if (m_pfl32MatrixCoefficients[uOutput * nInputChannels + uInput] != real_00000000)
                                    uMatrixFlags &= ~3;
                            }
                            else if (m_pfl32MatrixCoefficients[uOutput * nInputChannels + uInput] != m_pfl32MatrixCoefficients[0])
                            {
                                uMatrixFlags &= ~1;
                            }
                        }
                    }
                }

                if (uMatrixFlags & 1)
                {
                    CoTaskMemFree(m_pfl32MatrixCoefficients);
                    m_pfl32MatrixCoefficients = 0;
                    m_fIsScalarMatrix = 1;
                }

                if (XAPOBaseWaveHlpNameSpace::TagFromWaveFormat(pInputLockedParameters[0].pFormat) == 1)
                {
                    if (wBitsPerSample == 32)
                    {
                        if (wValidBitsPerSample == 32)
                        {
                            m_pfnMatrixMixFunction = OAPIPELINE_GetOptimalMatrixMixFunction(OAPIPELINE::PCM_INT32, nInputChannels, nOutputChannels, uMatrixFlags);
                            m_nSrcFormatType = 6;
                        }
                        else if (wValidBitsPerSample == 24)
                        {
                            m_pfnMatrixMixFunction = OAPIPELINE_GetOptimalMatrixMixFunction(OAPIPELINE::PCM_INT24IN32, nInputChannels, nOutputChannels, uMatrixFlags);
                            m_nSrcFormatType = 5;
                        }
                        else
                        {
                            m_pfnMatrixMixFunction = OAPIPELINE_GetOptimalMatrixMixFunction(OAPIPELINE::PCM_INT20IN32, nInputChannels, nOutputChannels, uMatrixFlags);
                            m_nSrcFormatType = 3;
                        }
                    }
                    else if (wBitsPerSample == 24)
                    {
                        if (wValidBitsPerSample == 24)
                        {
                            m_pfnMatrixMixFunction = OAPIPELINE_GetOptimalMatrixMixFunction(OAPIPELINE::PCM_INT24IN24, nInputChannels, nOutputChannels, uMatrixFlags);
                            m_nSrcFormatType = 4;
                        }
                        else
                        {
                            m_pfnMatrixMixFunction = OAPIPELINE_GetOptimalMatrixMixFunction(OAPIPELINE::PCM_INT20IN24, nInputChannels, nOutputChannels, uMatrixFlags);
                            m_nSrcFormatType = 2;
                        }
                    }
                    else if (wBitsPerSample == 16)
                    {
                        m_pfnMatrixMixFunction = OAPIPELINE_GetOptimalMatrixMixFunction(OAPIPELINE::PCM_INT16, nInputChannels, nOutputChannels, uMatrixFlags);
                        m_nSrcFormatType = 1;
                    }
                    else
                    {
                        m_pfnMatrixMixFunction = OAPIPELINE_GetOptimalMatrixMixFunction(OAPIPELINE::PCM_INT8, nInputChannels, nOutputChannels, uMatrixFlags);
                        m_nSrcFormatType = 0;
                    }
                }
                else
                {
                    m_pfnMatrixMixFunction = OAPIPELINE_GetOptimalMatrixMixFunction(OAPIPELINE::PCM_FLOAT32, nInputChannels, nOutputChannels, uMatrixFlags);
                    m_nSrcFormatType = 7;
                }
            }
        }

        if (hr < 0)
        {
            if (m_pfl32MatrixCoefficients != 0)
            {
                CoTaskMemFree(m_pfl32MatrixCoefficients);
                m_pfl32MatrixCoefficients = 0;
            }
            m_pfnMatrixMixFunction = 0;
            m_fIsScalarMatrix = 0;
            m_nSrcFormatType = 7;
        }
    }

    if (hr >= 0)
        m_fIsLocked = 1;
    return hr;
}
}   // namespace ns_CXAPOBase_LockForProcess

// @f4 0x141b02c84  dxsdk/audio/xaudio2/leap/xapo/source/base/xapobase.cpp:359
namespace ns_CXAPOBase_ValidateFormatPair {
// src: PC_PDB_2019 0x141b02c84 CXAPOBase::ValidateFormatPair (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route). Stand-in types.

#pragma pack(push, 1)
struct tWAVEFORMATEX
{
    uint16_t wFormatTag;
    uint16_t nChannels;
    uint32_t nSamplesPerSec;
    uint32_t nAvgBytesPerSec;
    uint16_t nBlockAlign;
    uint16_t wBitsPerSample;
    uint16_t cbSize;
};
struct tWAVEFORMATEXTENSIBLE
{
    tWAVEFORMATEX Format;
    uint16_t wValidBitsPerSample;
};
#pragma pack(pop)

struct XAPO_REGISTRATION_PROPERTIES
{
    uint8_t clsid[16];
    wchar_t FriendlyName[256];
    wchar_t CopyrightInfo[256];
    uint32_t MajorVersion;
    uint32_t MinorVersion;
    uint32_t Flags;   // +0x418: 1 channels, 2 frame rate, 4 bits per sample must match
};

class CXAPOBase
{
public:
    virtual void UnlockForProcess();
    const XAPO_REGISTRATION_PROPERTIES* m_pRegistrationProperties;
protected:
    long ValidateFormatPair(const tWAVEFORMATEX* pSupportedFormat, tWAVEFORMATEX* pRequestedFormat, int fOverwrite);
};

long CXAPOBase::ValidateFormatPair(const tWAVEFORMATEX* pSupportedFormat, tWAVEFORMATEX* pRequestedFormat, int fOverwrite)
{
    long hr = 0;
    if (m_pRegistrationProperties->Flags & 1) {
        if (pRequestedFormat->nChannels != pSupportedFormat->nChannels) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pRequestedFormat->nChannels = pSupportedFormat->nChannels;
        }
    }
    if (m_pRegistrationProperties->Flags & 2) {
        if (pRequestedFormat->nSamplesPerSec != pSupportedFormat->nSamplesPerSec) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pRequestedFormat->nSamplesPerSec = pSupportedFormat->nSamplesPerSec;
        }
    }
    if (m_pRegistrationProperties->Flags & 4) {
        if (pRequestedFormat->wBitsPerSample != pSupportedFormat->wBitsPerSample) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pRequestedFormat->wBitsPerSample = pSupportedFormat->wBitsPerSample;
        }
        const tWAVEFORMATEXTENSIBLE* pS = (const tWAVEFORMATEXTENSIBLE*)pSupportedFormat;
        tWAVEFORMATEXTENSIBLE* pR = (tWAVEFORMATEXTENSIBLE*)pRequestedFormat;
        if (pSupportedFormat->wFormatTag == 0xfffe) {
            if (pRequestedFormat->wFormatTag == 0xfffe) {
                if (pR->wValidBitsPerSample != pS->wValidBitsPerSample) {
                    hr = (long)0x88970001;
                    if (fOverwrite)
                        pR->wValidBitsPerSample = pS->wValidBitsPerSample;
                }
            } else if (pRequestedFormat->wBitsPerSample != pS->wValidBitsPerSample) {
                hr = (long)0x88970001;
            }
        } else if (pRequestedFormat->wFormatTag == 0xfffe) {
            if (pR->wValidBitsPerSample != pSupportedFormat->wBitsPerSample) {
                hr = (long)0x88970001;
                if (fOverwrite)
                    pR->wValidBitsPerSample = pSupportedFormat->wBitsPerSample;
            }
        }
    }
    return hr;
}
}   // namespace ns_CXAPOBase_ValidateFormatPair

// @f4 0x141b02d3c  dxsdk/audio/xaudio2/leap/xapo/source/base/xapobase.cpp:259
// src: PC_PDB_2019 0x141b02d3c CXAPOBase::ValidateFormatDefault (PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route). Stand-in types.
#pragma pack(push, 1)
struct WAVEFORMATEXTENSIBLE { tWAVEFORMATEX Format; uint16_t wValidBitsPerSample; uint32_t dwChannelMask; _GUID SubFormat; };
#pragma pack(pop)
extern _GUID XAPOBaseWaveHlpNameSpace_g_guidWaveFormatExtensibleBase;

namespace XAPOBaseWaveHlpNameSpace {
int IsValidWaveFormat(const tWAVEFORMATEX* pFormat);
uint16_t TagFromWaveFormat(const tWAVEFORMATEX* pFormat);
}

// Q14: the original builds the IEEE-float SubFormat from the base wave-format GUID with Data1 = tag; a by-value
// helper reproduces it without a body-local GUID (which would add a /GS cookie). Same helper as WaveFormatExtensibleCopy.
static inline _GUID SubFormatFromTag(uint16_t wFormatTag)
{
    _GUID guid = XAPOBaseWaveHlpNameSpace_g_guidWaveFormatExtensibleBase;
    guid.Data1 = wFormatTag;
    return guid;
}


long CXAPOBase::ValidateFormatDefault(tWAVEFORMATEX* pFormat, int fOverwrite)
{
    long hr = 0;
    if (!XAPOBaseWaveHlpNameSpace::IsValidWaveFormat(pFormat)) {
        hr = (long)0x80070057;
    } else {
        if (XAPOBaseWaveHlpNameSpace::TagFromWaveFormat(pFormat) != 3) {
            hr = (long)0x88970001;
            if (fOverwrite) {
                if (pFormat->wFormatTag == 0xfffe)
                    ((WAVEFORMATEXTENSIBLE*)pFormat)->SubFormat = SubFormatFromTag(3);
                else
                    pFormat->wFormatTag = 3;
            }
        }
        if (pFormat->nChannels < 1) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pFormat->nChannels = 1;
        } else if (pFormat->nChannels > 0x40) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pFormat->nChannels = 0x40;
        }
        if (pFormat->nSamplesPerSec < 1000) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pFormat->nSamplesPerSec = 1000;
        } else if (pFormat->nSamplesPerSec > 200000) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pFormat->nSamplesPerSec = 200000;
        }
        if (pFormat->wBitsPerSample != 0x20) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pFormat->wBitsPerSample = 0x20;
        }
        if (pFormat->wFormatTag == 0xfffe) {
            if (((WAVEFORMATEXTENSIBLE*)pFormat)->wValidBitsPerSample != 0x20) {
                hr = (long)0x88970001;
                if (fOverwrite)
                    ((WAVEFORMATEXTENSIBLE*)pFormat)->wValidBitsPerSample = 0x20;
            }
        }
    }
    return hr;
}

// @f4 0x141b02e34  dxsdk/audio/xaudio2/leap/xapo/source/base/xapobase.cpp:98
namespace ns_XAPOAllocateWaveFormatExtensibleCopy {
// src: PC_PDB_2019 0x141b02e34 XAPOAllocateWaveFormatExtensibleCopy (PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).
#pragma pack(push, 1)
struct WAVEFORMATEXTENSIBLE { tWAVEFORMATEX Format; uint16_t wValidBitsPerSample; uint32_t dwChannelMask; _GUID SubFormat; };
#pragma pack(pop)
extern _GUID XAPOBaseWaveHlpNameSpace_g_guidWaveFormatExtensibleBase;
unsigned long XAPOBaseWaveHlpNameSpace_ChannelMaskFromWaveFormat(const tWAVEFORMATEX* pFormat, int bGenerateIfNecessary);
extern "C" __declspec(dllimport) void* __stdcall CoTaskMemAlloc(size_t);

// Q14: by-value helper for the SubFormat (base wave-format GUID with Data1 = tag); a body-local GUID adds a /GS cookie.
static inline _GUID SubFormatFromTag(uint16_t wFormatTag)
{
    _GUID guid = XAPOBaseWaveHlpNameSpace_g_guidWaveFormatExtensibleBase;
    guid.Data1 = wFormatTag;
    return guid;
}

tWAVEFORMATEX* XAPOAllocateWaveFormatExtensibleCopy(const tWAVEFORMATEX* pSourceFormat)
{
    size_t nDestSize;
    if (pSourceFormat->wFormatTag == 0x165) {
        nDestSize = 0x20;
    } else if (pSourceFormat->wFormatTag == 1) {
        nDestSize = 0x12;
    } else {
        nDestSize = 0x12 + (size_t)pSourceFormat->cbSize;
    }
    if (nDestSize < 0x28) { // Q14: a separate clamp to sizeof(WAVEFORMATEXTENSIBLE) after the chain, as the original branches
        nDestSize = 0x28;
    }
    WAVEFORMATEXTENSIBLE* p = (WAVEFORMATEXTENSIBLE*)CoTaskMemAlloc(nDestSize);
    if (p) {
        size_t nCopy;
        if (pSourceFormat->wFormatTag == 0x165) {
            nCopy = 0x20;
        } else if (pSourceFormat->wFormatTag == 1) {
            nCopy = 0x10;
        } else {
            nCopy = 0x12 + (size_t)pSourceFormat->cbSize;
        }
        memcpy(p, pSourceFormat, nCopy);
        memset((uint8_t*)p + nCopy, 0, nDestSize - nCopy);
        if (pSourceFormat->wFormatTag != 0xfffe) {
            p->wValidBitsPerSample = pSourceFormat->wBitsPerSample;
            p->dwChannelMask = XAPOBaseWaveHlpNameSpace_ChannelMaskFromWaveFormat(pSourceFormat, 1);
            p->Format.cbSize = 22;
            p->Format.wFormatTag = 0xfffe;
            p->SubFormat = SubFormatFromTag(pSourceFormat->wFormatTag);
        }
    }
    return (tWAVEFORMATEX*)p;
}
}   // namespace ns_XAPOAllocateWaveFormatExtensibleCopy

// @f4 0x141b02f28  dxsdk/audio/shared/wavehlp.cpp:475
namespace ns_XAPOBaseWaveHlpNameSpace_AllocateWaveFormatExtensibleCopy {
// src: PC_PDB_2019 0x141b02f28 XAPOBaseWaveHlpNameSpace::AllocateWaveFormatExtensibleCopy (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

#pragma pack(push, 1)
struct GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
struct WAVEFORMATEXTENSIBLE { tWAVEFORMATEX Format; uint16_t wValidBitsPerSample; uint32_t dwChannelMask; GUID SubFormat; };
#pragma pack(pop)

void* AllocateDefaultAlignedBytes(uint64_t);

namespace XAPOBaseWaveHlpNameSpace {
void WaveFormatExtensibleCopy(const tWAVEFORMATEX*, WAVEFORMATEXTENSIBLE*, uint64_t*, int);

WAVEFORMATEXTENSIBLE* AllocateWaveFormatExtensibleCopy(const tWAVEFORMATEX* pFormatSource, int bGenerateIfNecessary)
{
    uint64_t nDestSize;
    uint64_t nSize; // Q14: temporary for the pre-clamp size
    if (pFormatSource->wFormatTag == 0x165) {
        nSize = 0x20;
    } else if (pFormatSource->wFormatTag == 1) {
        nSize = 0x12;
    } else {
        nSize = 0x12 + (uint64_t)pFormatSource->cbSize;
    }
    nDestSize = (nSize < 0x28) ? 0x28 : nSize; // Q14
    WAVEFORMATEXTENSIBLE* p = (WAVEFORMATEXTENSIBLE*)AllocateDefaultAlignedBytes(nDestSize);
    if (p) {
        WaveFormatExtensibleCopy(pFormatSource, p, &nDestSize, bGenerateIfNecessary);
    }
    return p;
}
}
}   // namespace ns_XAPOBaseWaveHlpNameSpace_AllocateWaveFormatExtensibleCopy

// @f4 0x141b02fa8  dxsdk/audio/xaudio2/leap/xapo/source/base/xapobase.cpp:550
// src: PC_PDB_2019 0x141b02fa8 CXAPOBase::IsOutputFormatSupported (PDB name)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD. Stand-in types.

#pragma pack(push, 1)
#pragma pack(pop)

extern "C" __declspec(dllimport) void __stdcall CoTaskMemFree(void*);

namespace XAPOBaseWaveHlpNameSpace
{
    int IsValidWaveFormat(const tWAVEFORMATEX* pFormat);
}
tWAVEFORMATEX* XAPOAllocateWaveFormatExtensibleCopy(const tWAVEFORMATEX* pFormat);


long CXAPOBase::IsOutputFormatSupported(const tWAVEFORMATEX* pInputFormat, const tWAVEFORMATEX* pRequestedOutputFormat, tWAVEFORMATEX** ppSupportedOutputFormat)
{
    int fAllocated = 0;
    tWAVEFORMATEX* pSupported = (tWAVEFORMATEX*)pRequestedOutputFormat;
    long hr = ValidateFormatDefault((tWAVEFORMATEX*)pInputFormat, 0);
    if (hr < 0) {
        hr = (long)0x80070057;
    } else {
        if (!XAPOBaseWaveHlpNameSpace::IsValidWaveFormat(pRequestedOutputFormat))
            hr = (long)0x80070057;
        if (hr >= 0) {
            if (ppSupportedOutputFormat) {
                pSupported = XAPOAllocateWaveFormatExtensibleCopy(pRequestedOutputFormat);
                fAllocated = 1;
                hr = pSupported ? 0 : (long)0x8007000e;
            }
        }
        if (hr >= 0) {
            hr = ValidateFormatDefault(pSupported, fAllocated);
            if (hr >= 0)
                hr = ValidateFormatPair(pInputFormat, pSupported, fAllocated);
        }
        if (hr >= 0) {
            if (fAllocated)
                CoTaskMemFree(pSupported);
        } else if (fAllocated && pSupported) {
            if (hr == (long)0x88970001)
                *ppSupportedOutputFormat = pSupported;
            else
                CoTaskMemFree(pSupported);
        }
    }
    return hr;
}

// @f4 0x141b030a4  dxsdk/audio/xaudio2/leap/xapo/source/base/xapobase.cpp:472
// src: PC_PDB_2019 0x141b030a4 CXAPOBase::IsInputFormatSupported (PDB name)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD. Stand-in types.

#pragma pack(push, 1)
#pragma pack(pop)

extern "C" __declspec(dllimport) void __stdcall CoTaskMemFree(void*);

namespace XAPOBaseWaveHlpNameSpace
{
    int IsValidWaveFormat(const tWAVEFORMATEX* pFormat);
}
tWAVEFORMATEX* XAPOAllocateWaveFormatExtensibleCopy(const tWAVEFORMATEX* pFormat);


long CXAPOBase::IsInputFormatSupported(const tWAVEFORMATEX* pOutputFormat, const tWAVEFORMATEX* pRequestedInputFormat, tWAVEFORMATEX** ppSupportedInputFormat)
{
    int fAllocated = 0;
    tWAVEFORMATEX* pSupported = (tWAVEFORMATEX*)pRequestedInputFormat;
    long hr = ValidateFormatDefault((tWAVEFORMATEX*)pOutputFormat, 0);
    if (hr < 0) {
        hr = (long)0x80070057;
    } else {
        if (!XAPOBaseWaveHlpNameSpace::IsValidWaveFormat(pRequestedInputFormat))
            hr = (long)0x80070057;
        if (hr >= 0) {
            if (ppSupportedInputFormat) {
                pSupported = XAPOAllocateWaveFormatExtensibleCopy(pRequestedInputFormat);
                fAllocated = 1;
                hr = pSupported ? 0 : (long)0x8007000e;
            }
        }
        if (hr >= 0) {
            hr = ValidateFormatDefault(pSupported, fAllocated);
            if (hr >= 0)
                hr = ValidateFormatPair(pOutputFormat, pSupported, fAllocated);
        }
        if (hr >= 0) {
            if (fAllocated)
                CoTaskMemFree(pSupported);
        } else if (fAllocated && pSupported) {
            if (hr == (long)0x88970001)
                *ppSupportedInputFormat = pSupported;
            else
                CoTaskMemFree(pSupported);
        }
    }
    return hr;
}
