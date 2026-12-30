// Functions of bsaudio/xaudio2/BSXAudio2DataSrc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <atomic>
#include <intrin.h>
#include <emmintrin.h>
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <type_traits>
#include "BSScrapArray.h"
#include <math.h>
#include <xmmintrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BucketNode.h"
#include "shared/HashMap.h"
#include "shared/HashMapCtl.h"
#include "shared/OwnedObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/ResourceId.h"
#include "enums/BSContainer.h"
#include "enums/BSXAudio2LoopState.h"

// @f4 0x141af5ab0  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:79
namespace ns_BSXAudio2DataSrc_KillSDM {
extern long TailReadMapLock;
extern long TailReadMapLock_uiLockCount;
extern uint8_t TailReadMap_at_8[];

void BSSpinLock_Lock(long*, int);
void BSTScatterTableBase_KillTable_lambda_7e3a8f9c(uint8_t*, uint8_t*, bool);

void BSXAudio2DataSrc_KillSDM()
{
    BSSpinLock_Lock(&TailReadMapLock, 0);
    uint8_t storage[8];
    BSTScatterTableBase_KillTable_lambda_7e3a8f9c(TailReadMap_at_8, storage, true);
    long count = TailReadMapLock_uiLockCount;
    long remaining = count - 1;
    if (remaining == 0)
    {
        TailReadMapLock = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&TailReadMapLock_uiLockCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&TailReadMapLock_uiLockCount);
    }
}
}   // namespace ns_BSXAudio2DataSrc_KillSDM

// @f4 0x141af5da0  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:783
namespace ns_BSXAudio2DataSrc_GetStorageSize {
struct BSXAudio2DataSrc {
    char m_pad[0xc8];
    int LeadBuff_uiSize;
};

int BSXAudio2DataSrc_GetStorageSize(const BSXAudio2DataSrc* self) { return self->LeadBuff_uiSize; }
}   // namespace ns_BSXAudio2DataSrc_GetStorageSize

// @f4 0x141af5db0  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:786
namespace ns_BSXAudio2DataSrc_GetDurationMS {
// src: Windows SDK (WAVEFORMATEX followed by the XMA2 fields of XMA2WAVEFORMATEX), reproduced for this file
struct XAudio2CompatibleFormat {
    uint16_t WavFmt_Format_wFormatTag;           // 00
    uint16_t WavFmt_Format_nChannels;            // 02
    uint32_t samplesPerSec;       // 04
    uint32_t avgBytesPerSec;      // 08
    uint16_t WavFmt_Format_nBlockAlign;          // 0C
    uint16_t WavFmt_Format_wBitsPerSample;       // 0E
    uint16_t extraSize;           // 10
    uint16_t streamCount;         // 12
    uint32_t WavFmt_dwChannelMask;         // 14
    uint32_t WavFmt_SubFormat_Data1;      // 18
};

// src: RTTI (.?AVBSXAudio2DataSrc@@); fields from this function
class BSXAudio2DataSrc {
public:
    virtual ~BSXAudio2DataSrc();

    void* unk08;
    void* spAsyncStream_pPtr;
    void* pExtPayload;
    XAudio2CompatibleFormat format;           // 20
    uint32_t unk3C;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4C;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5C;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t RiffData_CuePointsA_iAllocSize;
    uint32_t unk6C;
    uint32_t RiffData_CuePointsA_iSize;
    uint32_t unk74;
    uint32_t RiffData_uiDataIndex;
    uint32_t dataSize;            // 7C
    uint32_t RiffData_uiDPDSIndex;
    uint32_t packetCount;         // 84
    uint32_t RiffData_uiPCMLoopBegin;
    uint32_t RiffData_uiPCMLoopEnd;
    uint32_t RiffData_uiFlags;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t unk9C;
    uint32_t AsyncBuffer_uiBufferSize;
    uint32_t unkA4;
    uint32_t unkA8;
    uint32_t unkAC;
    uint32_t AsyncBuffer_uiDataRequestSize;
    uint32_t AsyncBuffer_uiDataSize;
    uint32_t unkB8;
    uint32_t unkBC;
    uint32_t* packetCumulativeBytes;  // C0
};

// src: RTTI (slot 2 of BSXAudio2DataSrc's vtable) and a reasoned name. The sound's length in milliseconds: its sample
// count (from the PCM data size, the last xWMA packet's cumulative byte count, or the XMA2 header) over the sample rate.
uint32_t GetDurationMS(const BSXAudio2DataSrc* source)
{
    uint32_t samples = 0;
    switch (source->format.WavFmt_Format_wFormatTag) {
    case 0x0001:  // WAVE_FORMAT_PCM
        samples = source->dataSize / source->format.WavFmt_Format_nBlockAlign;
        break;
    case 0x0161:  // WAVE_FORMAT_WMAUDIO2
        samples = (source->packetCumulativeBytes[source->packetCount - 1] * 8) /
                  (source->format.WavFmt_Format_wBitsPerSample * source->format.WavFmt_Format_nChannels);
        break;
    case 0x0166:  // WAVE_FORMAT_XMA2
        samples = source->format.WavFmt_SubFormat_Data1;
        break;
    }
    return (uint32_t)(1000.0f / (float)source->format.samplesPerSec * (float)samples);
}
}   // namespace ns_BSXAudio2DataSrc_GetDurationMS

// @f4 0x141af5e40  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:790
namespace ns_BSXAudio2DataSrc_GetDecayMS {
extern "C" unsigned int BSXAudio2DataSrc_GetTotalSamples(void*);
extern const float real_447a0000;

struct BSXAudio2DataSrc
{
    char pad00[0x20];
    unsigned short type;
    unsigned short f22;
    int f24;
    char pad28[4];
    unsigned short f2c;
    unsigned short f2e;
    char pad30[8];
    int f38;
    char pad3c[0x0c];
    int f48;
    int f4c;
    char pad50[0x2c];
    int RiffData_uiDataSize;
    char pad80[4];
    int RiffData_uiDPDSPackets;
    char pad88[4];
    int RiffData_uiPCMLoopEnd;
    int flags;
    char pad94[0x2c];
    int* table;
};

extern "C" unsigned int BSXAudio2DataSrc_GetDecayMS(BSXAudio2DataSrc* self)
{
    unsigned short t = self->type;
    int total = 0;
    switch (t)
    {
    case 1:
    {
        unsigned char low = (unsigned char)((unsigned int)self->flags >> 3);
        if ((low & 1) != 0)
            total = self->RiffData_uiPCMLoopEnd;
        else
            total = (int)BSXAudio2DataSrc_GetTotalSamples(self);
        break;
    }
    case 0x166:
        total = self->f4c + self->f48;
        break;
    }
    unsigned int result = 0;
    if (total)
    {
        switch (t)
        {
        case 1:
            result = (unsigned int)self->RiffData_uiDataSize / self->f2c;
            break;
        case 0x161:
        {
            unsigned int idx = (unsigned int)self->RiffData_uiDPDSPackets - 1;
            unsigned int* arr = (unsigned int*)self->table;
            unsigned int f2e2 = self->f2e;
            unsigned int v = arr[idx] << 3;
            unsigned int c = self->f22;
            result = v / (f2e2 * c);
            break;
        }
        case 0x166:
            result = (unsigned int)self->f38;
            break;
        }
        if ((unsigned int)total != result)
        {
            float f = (float)(unsigned __int64)(unsigned int)self->f24;
            float t = (float)(unsigned __int64)(unsigned int)total;
            float k = real_447a0000 / f;
            result = (unsigned int)(k * t) + 1;
        }
        else
            result = 0;
    }
    return result;
}
}   // namespace ns_BSXAudio2DataSrc_GetDecayMS

// @f4 0x141af6b90  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:740
namespace ns_BSXAudio2DataSrc_InitWithExternalData {
// src: PC_PDB_2019 0x141af6b90 (the function name, its parameter and its local)

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types in this file)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155
template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace BSResource
{
    // src: PDB 1.10.155
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PDB 1.10.155
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    class StreamBase;
    class AsyncStream;
}

namespace BSExternalAudioIO
{
    // src: PDB 1.10.155
    struct ExternalLoad : public BSIntrusiveRefCounted
    {
        unsigned int uiBufferSize;
        unsigned int uiSourceSize;
        unsigned int uiStreamOffset;
        void* pBuffer;
    };
}

namespace BSResource
{
    // src: PDB 1.10.155
    class AsyncStream
    {
    public:
        struct PacketAlignedBuffer
        {
            PacketAlignedBuffer(void* apPacketBuffer, unsigned int auiBufferSize);
            PacketAlignedBuffer();

            unsigned __int64 uiResultOffset;
            unsigned int uiBufferSize;
            void* pPacketBuffer;
            unsigned int uiDataRequestSize;
            unsigned int uiDataSize;
            void* pDataStart;
        };
    };
}

// src: PDB 1.10.155
class BSAudioDataSrcBase : public BSIntrusiveRefCounted
{
public:
    BSAudioDataSrcBase();

    virtual ~BSAudioDataSrcBase();
    virtual unsigned int GetStorageSize() const = 0;
    virtual unsigned int GetDurationMS() const = 0;
    virtual unsigned int GetDecayMS() const = 0;

    void SetAsSample() { uiFlags &= ~0x02000000; uiFlags |= 0x01000000; }
    void SetAsStream();
    void SetHasInteriorLoopData();
    bool QIsSample() const;
    bool QIsStream() const;
    bool QIsReady() const;
    bool QContainsInteriorLoopData() const;

    unsigned int uiFlags;
};

template <class T0, int I1>
class BSTSmallArray;

// src: PDB 1.10.155
template <class T0>
class BSAudioDataSrc : public BSAudioDataSrcBase
{
public:
    BSAudioDataSrc();

    virtual ~BSAudioDataSrc();

    static BSTSmallArray<BSResource::ID, 3> PlatformExtensionsA;

    BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> spAsyncStream;
    BSExternalAudioIO::ExternalLoad* pExtPayload;
};

// src: PDB 1.10.155
struct _GUID
{
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

// The wave-format structures are byte-packed: the PDB gives tWAVEFORMATEX a size of 0x12 and XMA2WAVEFORMATEX
// its NumStreams at 0x12, which natural alignment cannot give.
#pragma pack(push, 1)

// src: PDB 1.10.155
struct tWAVEFORMATEX
{
    unsigned short wFormatTag;
    unsigned short nChannels;
    unsigned long nSamplesPerSec;
    unsigned long nAvgBytesPerSec;
    unsigned short nBlockAlign;
    unsigned short wBitsPerSample;
    unsigned short cbSize;
};

// src: PDB 1.10.155
struct WAVEFORMATEXTENSIBLE
{
    tWAVEFORMATEX Format;
    union
    {
        unsigned short wValidBitsPerSample;
        unsigned short wSamplesPerBlock;
        unsigned short wReserved;
    } Samples;
    unsigned long dwChannelMask;
    _GUID SubFormat;
};

// src: PDB 1.10.155
struct XMA2WAVEFORMATEX
{
    tWAVEFORMATEX wfx;
    unsigned short NumStreams;
    unsigned long ChannelMask;
    unsigned long SamplesEncoded;
    unsigned long BytesPerBlock;
    unsigned long PlayBegin;
    unsigned long PlayLength;
    unsigned long LoopBegin;
    unsigned long LoopLength;
    unsigned char LoopCount;
    unsigned char EncoderVersion;
    unsigned short BlockCount;
};

#pragma pack(pop)

namespace RiffFile
{
    // src: PDB 1.10.155
    union XAudio2CompatibleFormat
    {
        WAVEFORMATEXTENSIBLE WavFmt;
        XMA2WAVEFORMATEX XMA2Fmt;
    };

    // src: PDB 1.10.155
    struct RiffMetaData
    {
        RiffMetaData(const RiffMetaData&);
        RiffMetaData(XAudio2CompatibleFormat& arFormatData);
        RiffMetaData& operator=(const RiffMetaData&);

        bool QValid() const { return (uiFlags & 1) != 0; }
        void SetValid(bool abValid);
        void SetBaseRiffRead();
        bool QBaseRiffRead() const;
        void SetFormatRead();
        bool QFormatRead() const;
        void SetFoundPCMLoop();
        bool QFoundPCMLoop() const;
        bool QIsXMA2() const;
        bool QIsxWMA() const;
        void SetNeedsEndian(bool abNeedsEndian);
        bool QNeedsEndian() const;
        bool QAudioDataNeedsEndian() const;

        XAudio2CompatibleFormat& rFormatData;
        BSTArray<unsigned int, BSTArrayHeapAllocator> CuePointsA;
        unsigned int uiDataIndex;
        unsigned int uiDataSize;
        unsigned int uiDPDSIndex;
        unsigned int uiDPDSPackets;
        unsigned int uiPCMLoopBegin;
        unsigned int uiPCMLoopEnd;
        unsigned int uiFlags;
    };

    void ScanRiff(void* apRawBuffer, unsigned int auiBufferSize, unsigned int auiFileOffset, RiffMetaData& arResults, unsigned int& aruiBytesParsed);
}

// src: PDB 1.10.155
class BSXAudio2DataSrc : public BSAudioDataSrc<BSXAudio2DataSrc>
{
public:
    enum AsyncOpenState
    {
        AOS_NONE = 0,
        AOS_READING_HEAD = 1,
        AOS_READING_TAIL = 2,
        AOS_FINISHED = 3,
        AOS_COUNT = 4
    };

    struct XAud2SoundBuffer
    {
        XAud2SoundBuffer();

        unsigned int uiSize;
        unsigned char* pbBuffer;
    };

    BSXAudio2DataSrc(const BSXAudio2DataSrc&);
    BSXAudio2DataSrc();
    BSXAudio2DataSrc& operator=(const BSXAudio2DataSrc&);

    virtual ~BSXAudio2DataSrc();
    virtual unsigned int GetStorageSize() const;
    virtual unsigned int GetDurationMS() const;
    virtual unsigned int GetDecayMS() const;

    static const unsigned int uiStreamBufferCountC;
    static const unsigned int uiStreamBufferSizeC;
    static const unsigned int uiStreamSizeC;

    bool InitWithExternalData(BSExternalAudioIO::ExternalLoad* apPayload);

    RiffFile::XAudio2CompatibleFormat XA2Format;
    RiffFile::RiffMetaData RiffData;
    BSResource::AsyncStream::PacketAlignedBuffer AsyncBuffer;
    unsigned int* pDPDSArray;
    XAud2SoundBuffer LeadBuff;
    AsyncOpenState eAsyncState;
};

// src: PC_PDB_2019 0x141af6b90
bool BSXAudio2DataSrc::InitWithExternalData(BSExternalAudioIO::ExternalLoad* apPayload)
{
    bool bResult = false; // Q14: the result returned at the single exit, kept for the bytes (the PDB lists no such local); the early-return form measured 275 B against 312 B
    pExtPayload = apPayload;

    if (apPayload && apPayload->pBuffer)
    {
        unsigned int uibytesParsed = 0;
        RiffFile::ScanRiff(apPayload->pBuffer, apPayload->uiBufferSize, 0, RiffData, uibytesParsed);
        bResult = RiffData.QValid();
        if (bResult)
        {
            unsigned char* pBuffer = static_cast<unsigned char*>(apPayload->pBuffer); // the payload buffer viewed as bytes, read again after the array allocation and the copy (written at each use it is 310 B against 312 B)

            if (0x161 == XA2Format.WavFmt.Format.wFormatTag) // WAVE_FORMAT_WMAUDIO2 (xWMA)
            {
                bResult = RiffData.uiDPDSPackets && XA2Format.WavFmt.Format.nBlockAlign &&
                    RiffData.uiDataSize / XA2Format.WavFmt.Format.nBlockAlign == RiffData.uiDPDSPackets;
                if (bResult)
                {
                    pDPDSArray = new unsigned int[RiffData.uiDPDSPackets];
                    memcpy_s(pDPDSArray, RiffData.uiDPDSPackets * sizeof(unsigned int),
                        pBuffer + RiffData.uiDPDSIndex, RiffData.uiDPDSPackets * sizeof(unsigned int));
                }
            }

            if (bResult)
            {
                LeadBuff.uiSize = RiffData.uiDataSize;
                LeadBuff.pbBuffer = pBuffer + RiffData.uiDataIndex;
                SetAsSample();
            }
        }
    }

    return bResult;
}
}   // namespace ns_BSXAudio2DataSrc_InitWithExternalData

// @f4 0x141af6cd0  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:443
namespace ns_BSXAudio2DataSrc_GetLoopPoints {
// Reports a start/end range for the object depending on its type (+0x20): type 1 uses its explicit range when flag
// bit 3 (+0x90) is set, otherwise 0 to BSXAudio2DataSrc_GetTotalSamples; type 0x166 uses offset/length at +0x48. Real name unknown.

struct Ranged
{
    void GetRange(uint32_t& start, uint32_t& end);
    uint32_t BSXAudio2DataSrc_GetTotalSamples();

    bool HasExplicitRange() const { return (flags >> 3) & 1; }

    char unk00[0x20];
    uint16_t type;            // 20
    char unk22[0x48 - 0x22];
    uint32_t offset;          // 48
    uint32_t length;          // 4c
    char unk50[0x88 - 0x50];
    uint32_t rangeStart;      // 88
    uint32_t rangeEnd;        // 8c
    uint32_t flags;           // 90
};

void Ranged::GetRange(uint32_t& arLoopStart, uint32_t& arLoopEnd)
{
    switch (type) {
    case 1:
        if (HasExplicitRange()) {
            arLoopStart = rangeStart;
            arLoopEnd = rangeEnd;
        } else {
            arLoopStart = 0;
            arLoopEnd = BSXAudio2DataSrc_GetTotalSamples();
        }
        break;
    case 0x166:
        arLoopStart = offset;
        arLoopEnd = length + offset;
        break;
    }
}
}   // namespace ns_BSXAudio2DataSrc_GetLoopPoints

// @f4 0x141af6d40  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:479
namespace ns_BSXAudio2DataSrc_GetTotalSamples {
struct XAudio2CompatibleFormat
{
    unsigned short formatTag;
    unsigned short channels;
    unsigned int samplesPerSecond;
    unsigned int averageBytesPerSecond;
    unsigned short blockAlign;
    unsigned short bitsPerSample;
    unsigned short extensionSize;
    unsigned short numStreams;
    unsigned int channelMask;
    unsigned int samplesEncoded;
};

class BSXAudio2DataSrc
{
public:
    unsigned int GetTotalSamples() const;

private:
    unsigned char audioSourceState[0x20];
    XAudio2CompatibleFormat format;
    unsigned char streamState[0x40];
    unsigned int audioBytes;
    unsigned int xmaBlockSize;
    unsigned int packetCount;
    unsigned char packetStreamState[0x38];
    const unsigned int* decodedPacketCumulativeBytes;
};

// src: PC_PDB_2019 0x141af6d40
unsigned int BSXAudio2DataSrc::GetTotalSamples() const
{
    unsigned int samples = 0;
    switch (format.formatTag) {
    case 0x166: // XMA2
        samples = format.samplesEncoded;
        break;
    case 0x161: // WMAudio2
        samples = decodedPacketCumulativeBytes[packetCount - 1] * 8 / (format.channels * format.bitsPerSample);
        break;
    case 0x1: // PCM
        samples = audioBytes / format.blockAlign;
        break;
    }
    return samples;
}
}   // namespace ns_BSXAudio2DataSrc_GetTotalSamples

// @f4 0x141af6da0  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:508
namespace ns_BSXAudio2DataSrc_GetPlayBegin {
// Reasoned: a typed value (16-bit type at 0x20); the payload at 0x40 for types 1, 0x161 and 0x166, else 0.
struct BSXAudio2DataSrc
{
    uint32_t BSXAudio2DataSrc_GetPlayBegin() const;

    uint8_t  unk00[0x20];
    uint16_t type;  // 0x20
    uint8_t  unk22[0x1e];
    uint32_t XA2Format_XMA2Fmt_PlayBegin; // 0x40
};

uint32_t BSXAudio2DataSrc::BSXAudio2DataSrc_GetPlayBegin() const
{
    switch (type)
    {
    case 1:
        return 0;
    case 0x161:
        return 0;
    case 0x166:
        return XA2Format_XMA2Fmt_PlayBegin;
    }
    return 0;
}
}   // namespace ns_BSXAudio2DataSrc_GetPlayBegin

// @f4 0x141af6dd0  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:532
namespace ns_BSXAudio2DataSrc_GetDataOffsetForSample {
struct BSXAudio2DataSrc
{
    uint8_t unknown000[0x20];
    uint16_t XA2Format_WavFmt_Format_wFormatTag;
    uint16_t XA2Format_WavFmt_Format_nChannels;
    uint8_t unknown024[0x8];
    uint16_t XA2Format_WavFmt_Format_nBlockAlign;
    uint16_t XA2Format_WavFmt_Format_wBitsPerSample;
    uint8_t unknown030[0x54];
    uint32_t RiffData_uiDPDSPackets;
    uint8_t unknown088[0x38];
    uint32_t* pDPDSArray;
    uint32_t GetDataOffsetForSample(uint32_t value);
};

uint32_t BSXAudio2DataSrc::GetDataOffsetForSample(uint32_t auiSampleIndex)
{
    uint32_t result = 0;
    switch (XA2Format_WavFmt_Format_wFormatTag)
    {
    case 1:
        result = XA2Format_WavFmt_Format_nBlockAlign * auiSampleIndex;
        break;
    case 0x161:
        {
            uint32_t scaled = (XA2Format_WavFmt_Format_wBitsPerSample * XA2Format_WavFmt_Format_nChannels >> 3) * auiSampleIndex;
            uint32_t count = RiffData_uiDPDSPackets - 1;
            uint32_t index = 0;
            if (count != 0)
            {
                uint32_t* current = pDPDSArray;
                do
                {
                    if (*current > scaled)
                        break;
                    ++index;
                    ++current;
                } while (index < count);
            }
            return index * XA2Format_WavFmt_Format_nBlockAlign;
        }
    }
    return result;
}
}   // namespace ns_BSXAudio2DataSrc_GetDataOffsetForSample

// @f4 0x141af6e40  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:571
namespace ns_BSXAudio2DataSrc_GetSampleIndexForDataOffset {
struct XAudio2CompatibleFormat
{
    unsigned short wFormatTag;
    unsigned short nChannels;
    unsigned int nSamplesPerSec;
    unsigned int nAvgBytesPerSec;
    unsigned short nBlockAlign;
    unsigned short wBitsPerSample;
    unsigned short cbSize;
};

class BSXAudio2DataSrc
{
public:
    unsigned int GetSampleIndexForDataOffset(unsigned int auiDataOffset) const;

private:
    unsigned char pad00[0x20];
    XAudio2CompatibleFormat XA2Format;
    unsigned char pad34[0xc0 - 0x20 - 0x14];
    unsigned int* pDPDSArray;
};

// src: PC_PDB_2019 0x141af6e40
unsigned int BSXAudio2DataSrc::GetSampleIndexForDataOffset(unsigned int auiDataOffset) const
{
    unsigned int result = 0;

    switch (XA2Format.wFormatTag)
    {
    case 1:
        result = auiDataOffset / (unsigned int)XA2Format.nBlockAlign;
        break;

    case 0x161:
    {
        int bytesPerBlock = (XA2Format.nChannels * XA2Format.wBitsPerSample) >> 3;
        unsigned int block = auiDataOffset / (unsigned int)XA2Format.nBlockAlign;
        if (block != 0)
            result = pDPDSArray[block - 1];
        result = result / bytesPerBlock;
        break;
    }
    }

    return result;
}
}   // namespace ns_BSXAudio2DataSrc_GetSampleIndexForDataOffset

// @f4 0x141af6eb0  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:604
namespace ns_BSXAudio2DataSrc_SamplesToMilliseconds {
class BSXAudio2DataSrc;
struct Format {
    char unk00[0x24];
    unsigned int rate;  // 24
};

// src: reasoned; converts a sample count to milliseconds at the format rate. Name unknown.
unsigned int BSXAudio2DataSrc_SamplesToMilliseconds(void* format, unsigned int auiSamples)
{
    return (unsigned int)(1000.0f / (float)static_cast<Format*>(format)->rate * (float)auiSamples);
}
}   // namespace ns_BSXAudio2DataSrc_SamplesToMilliseconds

// @f4 0x141af6ef0  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:615
namespace ns_BSXAudio2DataSrc_MillisecondsToSamples {
extern float fSecondsPerMillisecondC_BSXAudio2DataSrc;

// Stand-in for the owning object: the value used as scale is at offset 0x24.
struct BSXAudio2DataSrc {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t uiRefCount;
    uint32_t uiFlags;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t XA2Format_WavFmt_Format_nSamplesPerSec;

    int64_t BSXAudio2DataSrc_MillisecondsToSamples(uint32_t a2);
};

int64_t BSXAudio2DataSrc::BSXAudio2DataSrc_MillisecondsToSamples(uint32_t auiMilliseconds) {
    return (int64_t)(XA2Format_WavFmt_Format_nSamplesPerSec * fSecondsPerMillisecondC_BSXAudio2DataSrc * auiMilliseconds);
}
}   // namespace ns_BSXAudio2DataSrc_MillisecondsToSamples

// @f4 0x141af6f20  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:625
namespace ns_BSXAudio2DataSrc_AlignForFormat {
struct BSXAudio2DataSrc
{
    uint8_t unknown000[0x20];
    uint16_t XA2Format_WavFmt_Format_wFormatTag;
    void AlignForFormat(uint32_t* value, bool roundUp);
};

void BSXAudio2DataSrc::AlignForFormat(uint32_t* auirBufferPosition, bool abPad)
{
    uint32_t alignment = 0;
    switch (XA2Format_WavFmt_Format_wFormatTag)
    {
    case 1:
    case 0x161:
        alignment = 0;
        break;
    case 0x166:
        alignment = 0x80;
        break;
    default:
        return;
    }

    if (alignment != 0)
    {
        uint32_t aligned = *auirBufferPosition - (*auirBufferPosition & (alignment - 1));
        if (abPad)
        {
            aligned += alignment;
        }
        *auirBufferPosition = aligned;
    }
}
}   // namespace ns_BSXAudio2DataSrc_AlignForFormat

// @f4 0x141af6f60  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:652
namespace ns_BSXAudio2DataSrc_StartReadFromStream {
extern __declspec(thread) int etMemContextS;

struct Marker
{
    int saved;
    Marker(int tag) : saved(etMemContextS) { etMemContextS = tag; }
};

namespace BSResource
{
    struct AsyncStream
    {
        struct PacketAlignedBuffer
        {
            unsigned __int64 uiResultOffset;
            unsigned int uiBufferSize;
            void *pPacketBuffer;
            unsigned int uiDataRequestSize;
            unsigned int uiDataSize;
            void *pDataStart;
        };

        virtual ~AsyncStream();
        virtual int DoOpen();
        virtual void DoClose();
        virtual unsigned __int64 DoGetKey();
        virtual int DoGetInfo(void*);
        virtual void DoClone(void*);
        virtual int DoStartRead(void*, unsigned __int64, unsigned __int64);
        virtual int DoStartPacketAlignedBufferedRead(PacketAlignedBuffer* aBuffer, unsigned __int64 aSize, unsigned __int64 aOffset);
        virtual int DoStartWrite(const void*, unsigned __int64, unsigned __int64);
        virtual int DoTruncate(unsigned __int64);
        virtual int DoPrefetchAt(unsigned __int64, unsigned __int64, unsigned int);
        virtual int DoWait(unsigned __int64* aBytesRead, bool abFlag);

        unsigned int uiTotalSize;
        unsigned int uiFlags;
        unsigned int uiMinPacketSize;
    };
}

namespace RiffFile
{
    struct WaveFmt
    {
        unsigned short wFormatTag;
        unsigned short nChannels;
        unsigned int nSamplesPerSec;
        unsigned int nAvgBytesPerSec;
        unsigned short nBlockAlign;
        unsigned short wBitsPerSample;
        unsigned short cbSize;
    };

    union XAudio2CompatibleFormat
    {
        WaveFmt Format;
        unsigned char pad[56];
    };

    struct RiffMetaData
    {
        void* rFormatData;
        void* cuePoints[3];
        unsigned int uiDataIndex;
        unsigned int uiDataSize;
    };
}

class BSXAudio2DataSrc
{
public:
    struct StreamPacket
    {
        unsigned int uiRefCount;
        unsigned int uiPlaybackBufferUtilization;
        unsigned int uiDataOffset;
        unsigned int uiFlags;
        unsigned int uiReleasesQueued;
        unsigned int uiSubmitOrdinal;
        unsigned int pDPDSPackets[70];
        unsigned char pPlaybackBuffer[65536];
        BSResource::AsyncStream::PacketAlignedBuffer AlignedReadBuffer;
    };

    bool StartReadFromStream(StreamPacket& arPacket);

    void* vtable;
    unsigned int uiFlags;
    unsigned int padC;
    BSResource::AsyncStream* spAsyncStream;
    void* pExtPayload;
    RiffFile::XAudio2CompatibleFormat XA2Format;
    RiffFile::RiffMetaData RiffData;
};

// src: PC_PDB_2019 0x141af6f60
bool BSXAudio2DataSrc::StartReadFromStream(StreamPacket& arPacket)
{
    Marker marker(0x30);

    unsigned int uiDataOffset2 = this->RiffData.uiDataIndex + arPacket.uiDataOffset;
    unsigned __int64 v8 = arPacket.AlignedReadBuffer.uiBufferSize - 2 * this->spAsyncStream->uiMinPacketSize;
    v8 -= v8 % this->XA2Format.Format.nBlockAlign;
    unsigned __int64 v7 = this->RiffData.uiDataSize - arPacket.uiDataOffset;
    if (v8 < v7)
    {
        v7 = v8;
    }
    arPacket.uiPlaybackBufferUtilization = (unsigned int)v7;

    unsigned __int64 bytesRead;
    Marker waitMarker(0x30);
    int err = this->spAsyncStream->DoWait(&bytesRead, false);
    etMemContextS = waitMarker.saved;

    if (err == 0)
    {
        BSResource::AsyncStream* pPtr = this->spAsyncStream;
        if ((pPtr->uiFlags & 1) == 0 && pPtr->DoStartPacketAlignedBufferedRead(&arPacket.AlignedReadBuffer, v7, uiDataOffset2) == 0)
        {
            etMemContextS = marker.saved;
            return true;
        }
    }

    etMemContextS = marker.saved;
    return false;
}
}   // namespace ns_BSXAudio2DataSrc_StartReadFromStream

// @f4 0x141af7050  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:677
namespace ns_BSXAudio2DataSrc_TestReadFromStream {
struct Local8;
struct BSXAudio2DataSrc;
class AsyncStream;

struct Local8
{
	char pad00[0x8];
};

struct BSXAudio2DataSrc
{
	char pad00[0x10];
	AsyncStream* spAsyncStream;
    unsigned char TestReadFromStream();
};

class AsyncStream
{

public:
	virtual void V0();
	virtual void DoOpen();
	virtual void DoClose();
	virtual void DoGetKey();
	virtual void DoGetInfo();
	virtual void DoClone();
	virtual void DoStartRead();
	virtual void DoStartPacketAlignedBufferedRead();
	virtual void DoStartWrite();
	virtual void DoTruncate();
	virtual void DoPrefetchAt();
	virtual unsigned int DoWait(void*, unsigned int);
};

extern __declspec(thread) unsigned int etMemContextS;

unsigned char BSXAudio2DataSrc::TestReadFromStream()
{
	Local8 uidummy;
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x30;
	unsigned int r0 = spAsyncStream->DoWait(&uidummy, 0);
	etMemContextS = v0;
	return !(unsigned int)r0;
}
}   // namespace ns_BSXAudio2DataSrc_TestReadFromStream

// @f4 0x141af70b0  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:689
namespace ns_BSXAudio2DataSrc_IsLastStreamPacket {
// src: reasoned; a range (count at +4, start at +8)
struct StreamPacket {
    unsigned int uiRefCount;  // 00
    unsigned int count;  // 04
    unsigned int start;  // 08
};

struct BSXAudio2DataSrc {
    char unk00[0x10];
    void* spAsyncStream;          // 10
    char unk18[0x64];
    unsigned int RiffData_uiDataSize;  // 7c
    bool IsLastStreamPacket(const StreamPacket* range) const;
};

// src: reasoned; true when the buffer has data and the range ends at or past the limit. Name unknown.
bool BSXAudio2DataSrc::IsLastStreamPacket(const StreamPacket* arPacket) const
{
    return spAsyncStream && arPacket->start + arPacket->count >= RiffData_uiDataSize;
}
}   // namespace ns_BSXAudio2DataSrc_IsLastStreamPacket

// @f4 0x141af70d0  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:943
namespace ns_BSXAudio2StreamState_OnPacketReady {
extern "C" void BSTEventSource_BSXAudio2StreamEvent_Notify(void* self, void* arg);

struct BSXAudio2StreamState {
    uint8_t unk00[8];
    uint8_t unk08[0x78];
    uint32_t uiCurrentDataOffset;
    uint8_t unk84[4];
    uint32_t uiLoopStartDataOffset;
    uint32_t uiLoopEndDataOffset;
    volatile long refCount;
    uint8_t LoopState;
};

struct StreamPacket {
    uint8_t unk00[4];
    uint32_t uiPlaybackBufferUtilization;
    uint8_t unk08[0xc];
    uint32_t unk14;
};

extern "C" void BSXAudio2StreamState_OnPacketReady(BSXAudio2StreamState* self, StreamPacket* arPacket)
{
    _InterlockedIncrement(&self->refCount);
    uint32_t eax = static_cast<uint32_t>(self->refCount);
    arPacket->unk14 = eax;
    struct Local {
        StreamPacket* ptr;
        uint32_t count;
    } local;
    local.ptr = arPacket;
    local.count = 1;
    BSTEventSource_BSXAudio2StreamEvent_Notify(&self->unk08, &local);
    uint32_t edx = self->uiCurrentDataOffset;
    uint32_t ecx = arPacket->uiPlaybackBufferUtilization + edx;
    if (self->LoopState == Prologue) {
        uint32_t eax2 = self->uiLoopStartDataOffset;
        if (edx <= eax2 && ecx > eax2) {
            self->LoopState = Active;
        }
    }
    if (self->LoopState == Active) {
        uint32_t eax3 = self->uiLoopEndDataOffset;
        if (edx < eax3 && ecx >= eax3) {
            self->uiCurrentDataOffset = self->uiLoopStartDataOffset;
            return;
        }
    }
    self->uiCurrentDataOffset = ecx;
}
}   // namespace ns_BSXAudio2StreamState_OnPacketReady

// @f4 0x141af7180  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:820
namespace ns_BSXAudio2StreamState_ctor {
struct SoundBuffer;
extern SoundBuffer *BSXAudio2DataSrc_GetStreamPacket();
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);

struct AudioQueue {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase entries;
  AudioQueue() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&entries);
  }
};

enum WaveEncoding { Pcm = 1, Wma = 0x161, Xma2 = 0x166 };

struct WaveData {
  char resource[0x20];
  unsigned short format, channels;
  unsigned sampleRate, bytesPerSecond;
  unsigned short blockAlign, bitsPerSample;
  char extendedFormat[0x18];
  unsigned xmaLoopBegin, xmaLoopLength;
  char sampleInfo[0x2c];
  unsigned dataSize;
  unsigned packetPosition, packets;
  unsigned loopBegin, loopEnd, flags;
  char streamInfo[0x2c];
  const unsigned *packetEnds;

  bool hasLoop() const { return ((flags >> 3) & 1) != 0; }
  void loop(unsigned &begin, unsigned &end) const {
    end = begin = 0;
    switch (format) {
    case Pcm:
      if (hasLoop()) {
        begin = loopBegin;
        end = loopEnd;
      } else {
        begin = 0;
        end = dataSize / blockAlign;
      }
      break;
    case Xma2:
      begin = xmaLoopBegin;
      end = begin + xmaLoopLength;
      break;
    }
  }

  unsigned byteOffset(unsigned sample) const {
    unsigned result = 0;
    switch (format) {
    case Pcm:
      result = sample * blockAlign;
      break;
    case Wma: {
      const unsigned offset = sample * ((bitsPerSample * channels) >> 3);
      unsigned i = 0;
      while (i < packets - 1 && packetEnds[i] <= offset)
        ++i;
      result = i * blockAlign;
      break;
    }
    }
    return result;
  }
};

struct StreamEvents {
  struct LockState {
    volatile BSSpinLock lock;
    LockState() {
      lock.owningThread = 0;
      lock.lockCount = 0;
    }
  };
  LockState state;
  AudioQueue listeners, pendingAdds, pendingRemovals;
  bool notifying;
  StreamEvents() : notifying(false) {}
};

// src: the XAudio2 game sound constructs and retains this stream data source.
struct BSXAudio2DataSrc {
  unsigned refs;
  StreamEvents events;
  SoundBuffer *buffers[3];
  WaveData *wave;
  unsigned streamOffset, packetIndex, loopStart, loopEnd, bytesRead;
  unsigned char current, previous, finished, enabled;

  BSXAudio2DataSrc(WaveData *source, bool useLoop);
};

BSXAudio2DataSrc::BSXAudio2DataSrc(WaveData *arDataSrc, bool abIsLooping)
    : refs(0), wave(arDataSrc), streamOffset(0), packetIndex(-1), loopStart(-1),
      loopEnd(-1), bytesRead(0), current(0), previous(255), finished(0),
      enabled(1) {
  for (unsigned i = 0; i < 3; ++i)
    buffers[i] = BSXAudio2DataSrc_GetStreamPacket();
  if (abIsLooping) {
    unsigned begin, end;
    wave->loop(begin, end);
    loopStart = wave->byteOffset(begin);
    loopEnd = wave->byteOffset(end);
  }
}
}   // namespace ns_BSXAudio2StreamState_ctor

// @f4 0x141af7390  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:835
namespace ns_BSXAudio2StreamState_dtor {
extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

class AsyncStream {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused0A();
    virtual int Fetch(void* out, int flags);
};

struct BSXAudio2DataSrc {
    uint64_t unk00;
    uint64_t unk08;
    AsyncStream* spAsyncStream;
};

struct StreamPacket {
    long refs;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t uiFlags;
    uint32_t count;
};

void BSXAudio2DataSrc_ReleaseStreamPacket(StreamPacket* counter);

class BSSpinLock {
public:
    void BSTEventSource_BSXAudio2StreamEvent_dtor();
    uint64_t unk00;
};

class BSXAudio2StreamState {
public:
    void BSXAudio2StreamState_dtor();

    uint64_t unk00;
    BSSpinLock base;
    uint64_t pSinksA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    StreamPacket* counters[3];
    BSXAudio2DataSrc* rDataSrc;
    uint64_t unk80;
    uint64_t unk88;
    uint32_t uiSubmitOrdinal;
    uint8_t LoopState;
    int8_t slot;
};

void BSXAudio2StreamState::BSXAudio2StreamState_dtor()
{
    if (slot >= 0) {
        BSXAudio2DataSrc* source = rDataSrc;
        ContextSave context(0x30);
        uint32_t scratch;
        int result = source->spAsyncStream->Fetch(&scratch, 0);
        context.Restore();
        if (result == 0) {
            _InterlockedDecrement(&counters[slot]->refs);
            slot = -1;
        }
    }
    StreamPacket** it = counters;
    StreamPacket** end = it + 3;
    while (it != end) {
        StreamPacket* counter = *it;
        uint32_t count = counter->count;
        if (count) {
            uint64_t n = count;
            do {
                _InterlockedDecrement(&counter->refs);
                _InterlockedDecrement((long*)&counter->count);
                --n;
            } while (n);
            if (counter->refs == 0)
                counter->uiFlags &= 0xfffffffd;
        }
        BSXAudio2DataSrc_ReleaseStreamPacket(counter);
        ++it;
    }
    base.BSTEventSource_BSXAudio2StreamEvent_dtor();
}
}   // namespace ns_BSXAudio2StreamState_dtor

// @f4 0x141af7460  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:1011
namespace ns_BSXAudio2StreamState_GetActivePacketCount {
struct BSXAudio2StreamState {
    uint8_t unk00[0x60];
    uint8_t unk60[0x18];
};

struct Elem {
    uint8_t unk00[0xc];
    uint32_t flags;
};

extern "C" uint32_t BSXAudio2StreamState_GetActivePacketCount(BSXAudio2StreamState* self)
{
    uint8_t* begin = self->unk60;
    uint8_t* end = begin + 0x18;
    uint32_t count = 0;
    if (begin != end) {
        do {
            Elem* elem = *reinterpret_cast<Elem**>(begin);
            uint32_t v = elem->flags;
            v = v >> 1;
            if (static_cast<uint8_t>(v) & 1) {
                ++count;
            }
            begin += 8;
        } while (begin != end);
    }
    return count;
}
}   // namespace ns_BSXAudio2StreamState_GetActivePacketCount

// @f4 0x141af7620  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:997
namespace ns_BSXAudio2StreamState_RegisterForStreamEvents {
struct BSXAudio2StreamState;

struct BSXAudio2StreamState
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    void RegisterForStreamEvents();
};

void BSTEventSource_BSXAudio2StreamEvent_RegisterSink(void*);

void BSXAudio2StreamState::RegisterForStreamEvents()
{
    BSTEventSource_BSXAudio2StreamEvent_RegisterSink(&m8);
}
}   // namespace ns_BSXAudio2StreamState_RegisterForStreamEvents

// @f4 0x141af7630  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:1004
namespace ns_BSXAudio2StreamState_UnregisterForStreamEvents {
struct BSXAudio2StreamState;

struct BSXAudio2StreamState
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    void UnregisterForStreamEvents();
};

void BSTEventSource_BSXAudio2StreamEvent_UnregisterSink(void*);

void BSXAudio2StreamState::UnregisterForStreamEvents()
{
    BSTEventSource_BSXAudio2StreamEvent_UnregisterSink(&m8);
}
}   // namespace ns_BSXAudio2StreamState_UnregisterForStreamEvents

// @f4 0x141af7640  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:852
namespace ns_BSXAudio2StreamState_Update {
struct StreamPacket {
  long users;
  unsigned length, offset, flags;
  long completed;
  char bufferState[0x11c];
  unsigned char data[0x10000];
  char ioState[0x20];
  unsigned char *samples;
};
struct BufferEvent {
  StreamPacket *buffer;
  unsigned kind;
};
struct BSSpinLock {
  char queueState[0x58];
};
void BSTEventSource_BSXAudio2StreamEvent_Notify(BSSpinLock *, const BufferEvent &);
struct AsyncStream {
  struct Methods {
    void *base[11];
    int (*poll)(AsyncStream *, unsigned *, bool);
  } *methods;
};
struct BSXAudio2DataSrc {
  void *streamState[2];
  AsyncStream *spAsyncStream;
  char format[0x14];
  unsigned short XA2Format_WavFmt_Format_nBlockAlign;
  char waveState[0x4e];
  unsigned length;
  char sampleInfo[0x48];
  unsigned LeadBuff_uiSize;
  const unsigned char *LeadBuff_pbBuffer;
};
extern __declspec(thread) unsigned etMemContextS;
struct BSXAudio2StreamState {
  void *engine;
  BSSpinLock mLock;
  StreamPacket *buffers[3];
  BSXAudio2DataSrc *rDataSrc;
  unsigned uiCurrentDataOffset;
  int iDesiredDataOffset;
  unsigned loopStart, loopEnd, sequence;
  bool LoopState;
  signed char cActivePacketIndex;
  bool refillFromMemory, stopping;
};
void BSXAudio2StreamState_OnPacketReady(BSXAudio2StreamState *, StreamPacket *);
bool BSXAudio2DataSrc_StartReadFromStream(BSXAudio2DataSrc *, StreamPacket *);
// src: the three streaming buffers, completion callbacks and queued audio reads
void UpdateAudioStreamBuffers(BSXAudio2StreamState *pump) {
  if (pump->cActivePacketIndex >= 0) {
    BSXAudio2DataSrc *stream = pump->rDataSrc;
    unsigned saved = etMemContextS;
    etMemContextS = 0x30;
    unsigned read;
    int status = stream->spAsyncStream->methods->poll(stream->spAsyncStream, &read, false);
    etMemContextS = saved;
    if (status == 0) {
      StreamPacket *b = pump->buffers[pump->cActivePacketIndex];
      if (!pump->stopping && !pump->refillFromMemory && pump->iDesiredDataOffset < 0)
        BSXAudio2StreamState_OnPacketReady(pump, b);
      _InterlockedDecrement(&b->users);
      pump->cActivePacketIndex = -1;
    }
  }
  for (StreamPacket *b : pump->buffers) {
    unsigned completed = b->completed;
    if (completed) {
      size_t left = completed;
      do {
        _InterlockedDecrement(&b->users);
        _InterlockedDecrement(&b->completed);
      } while (--left);
      if (!b->users) {
        b->flags &= ~2u;
        BufferEvent event = {b, 2};
        BSTEventSource_BSXAudio2StreamEvent_Notify(&pump->mLock, event);
      }
    }
  }
  if (pump->refillFromMemory) {
    if (pump->cActivePacketIndex >= 0)
      return;
    pump->uiCurrentDataOffset = 0;
    pump->refillFromMemory = false;
    const unsigned char *source = pump->rDataSrc->LeadBuff_pbBuffer;
    unsigned length = pump->rDataSrc->LeadBuff_uiSize;
    unsigned chunk = 0x10000 - 0x10000u % pump->rDataSrc->XA2Format_WavFmt_Format_nBlockAlign;
    for (StreamPacket *b : pump->buffers) {
      if (!b->users && pump->uiCurrentDataOffset < length) {
        unsigned available = length - pump->uiCurrentDataOffset;
        unsigned count = chunk < available ? chunk : available;
        b->length = count;
        memcpy_s(b->data, sizeof(b->data), source + pump->uiCurrentDataOffset, count);
        b->samples = b->data;
        b->offset = pump->uiCurrentDataOffset;
        BSXAudio2StreamState_OnPacketReady(pump, b);
      }
    }
  } else if (!pump->stopping) {
    for (unsigned i = 0; pump->cActivePacketIndex < 0 && i < 3; ++i) {
      StreamPacket *b = pump->buffers[i];
      unsigned offset = pump->iDesiredDataOffset < 0
                            ? pump->uiCurrentDataOffset
                            : static_cast<unsigned>(pump->iDesiredDataOffset);
      if (!b->users && offset < pump->rDataSrc->length) {
        b->offset = offset;
        if (BSXAudio2DataSrc_StartReadFromStream(pump->rDataSrc, b)) {
          BufferEvent event = {b, 0};
          BSTEventSource_BSXAudio2StreamEvent_Notify(&pump->mLock, event);
          if (pump->iDesiredDataOffset >= 0) {
            pump->uiCurrentDataOffset = offset;
            pump->iDesiredDataOffset = -1;
          }
          pump->cActivePacketIndex = static_cast<signed char>(i);
          _InterlockedIncrement(&b->users);
        }
      }
    }
  }
}
}   // namespace ns_BSXAudio2StreamState_Update

// @f4 0x141af78f0  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:969
namespace ns_BSXAudio2StreamState_ResetStream {
// src: reasoned layout from this function
struct BSXAudio2StreamState {
    char unk00[0x84];
    int iDesiredDataOffset;        // 84
    char unk88[0xe];
    bool bResetQueued;     // 96
    void ResetStream();
};

// src: reasoned; marks the voice pending with no index. Name unknown.
void BSXAudio2StreamState::ResetStream()
{
    bResetQueued = true;
    iDesiredDataOffset = -1;
}
}   // namespace ns_BSXAudio2StreamState_ResetStream

// @f4 0x141af7910  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:977
namespace ns_BSXAudio2StreamState_Seek {
struct StreamPacket
{
    uint8_t unknown000[0xc];
    uint32_t flags;
};

struct BSXAudio2DataSrc
{
    uint8_t unknown000[0x7c];
    uint32_t count;
};

class BSXAudio2StreamState
{
public:
    void BSXAudio2StreamState_Seek(uint32_t index);

    uint8_t unknown000[0x60];
    StreamPacket* items[3];
    BSXAudio2DataSrc* rDataSrc;
    uint8_t unknown080[0x4];
    uint32_t iDesiredDataOffset;
    uint8_t unknown088[0xe];
    uint8_t bResetQueued;
};

void BSXAudio2StreamState::BSXAudio2StreamState_Seek(uint32_t auiDataOffset)
{
    if (auiDataOffset >= rDataSrc->count)
        return;
    StreamPacket** begin = items;
    iDesiredDataOffset = auiDataOffset;
    bResetQueued = 0;
    StreamPacket** end = begin + 3;
    for (; begin != end; ++begin)
        (*begin)->flags &= ~1u;
}
}   // namespace ns_BSXAudio2StreamState_Seek

// @f4 0x141af7960  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:49
namespace ns_TrackInstance {
// Does nothing (an empty override or callback).
void TrackInstance()
{
}
}   // namespace ns_TrackInstance

// @f4 0x141af7970  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:82
namespace ns_BSXAudio2DataSrc_lambda_7e3a8f9c_operator_call {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

inline void Free(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
}

struct Block
{
    char pad00[0x10];
    void* data;     // 0x10
};

void BSXAudio2DataSrc_lambda_7e3a8f9c_operator_call(void* a, void* b, Block* apBuf)
{
    void* data = apBuf->data;
    Free(data);
    Free(apBuf);
}
}   // namespace ns_BSXAudio2DataSrc_lambda_7e3a8f9c_operator_call

// @f4 0x141af7a50  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSXAudio2DataSrc: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSXAudio2DataSrc(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x141af7a70  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BSXAudio2DataSrc_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*,const void*,uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_BSXAudio2DataSrc_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, (const void*)(*aData), aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BSXAudio2DataSrc_BSIntToType

// @f4 0x141af7ab0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSXAudio2DataSrc {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry64* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *arKey) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSXAudio2DataSrc

// @f4 0x141af7c70  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSXAudio2StreamEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x141af7cc0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSXAudio2StreamEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSXAudio2StreamEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSXAudio2StreamEvent

// @f4 0x141af7d10  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_BSXAudio2DataSrc {
struct StreamPacket {
    std::aligned_storage<0x14, 4>::type recordState;
    uint32_t key;
};

struct SortedRecords {
    void* allocator;
    StreamPacket** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    int32_t count;
    int32_t FindFirstGreaterEqualSorted_BSXAudio2DataSrc(StreamPacket* const& target) const;
};

int32_t SortedRecords::FindFirstGreaterEqualSorted_BSXAudio2DataSrc(StreamPacket* const& arValue) const
{
    int32_t found = -1;
    int32_t lower = 0;
    if (count) {
        int32_t upper = count - 1;
        while (lower <= upper) {
            if (found != -1)
                return found;
            int32_t middle = lower + ((upper - lower) >> 1);
            int32_t order = static_cast<int32_t>(arValue->key - entries[static_cast<uint32_t>(middle)]->key);
            if (order > 0)
                lower = middle + 1;
            else if (order < 0)
                upper = middle - 1;
            else
                found = middle;
        }
        if (found != -1)
            return found;
    }
    return lower;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSXAudio2DataSrc

// @f4 0x141af7da0  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BSXAudio2DataSrc_StreamPacket_BSScrapArrayAllocator_lambda_a15649cd_bool {

// src: PC_PDB_2019 0x141af7da0
class BSXAudio2DataSrc
{
public:
    struct StreamPacket : BSIntrusiveRefCounted
    {
        unsigned int uiPlaybackBufferUtilization;
        unsigned int uiDataOffset;
        unsigned int uiFlags;
        unsigned int uiReleasesQueued;
        unsigned int uiSubmitOrdinal;
    };
};

// src: PC_PDB_2019 0x141af7da0
struct lambda_a15649cd3bd64d96caa58509ada9ff45
{
    int operator()(const BSXAudio2DataSrc::StreamPacket* packet,
                   const BSXAudio2DataSrc::StreamPacket* value) const
    {
        return static_cast<int>(value->uiSubmitOrdinal - packet->uiSubmitOrdinal);
    }
};

template <class T, class Compare, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
                                         const Value& arValue,
                                         const Compare& arFunctor,
                                         bool& arbFoundExact);

// src: PC_PDB_2019 0x141af7da0
template <>
unsigned int FindFirstGreaterEqualSorted(
    const BSTArray<BSXAudio2DataSrc::StreamPacket*, BSScrapArrayAllocator>& arArray,
    BSXAudio2DataSrc::StreamPacket* const& arValue,
    const lambda_a15649cd3bd64d96caa58509ada9ff45& arFunctor,
    bool& arbFoundExact)
{
    arbFoundExact = false;
    const auto count = arArray.size;
    const int noMatch = -1;
    int found = noMatch;
    unsigned int insertionPoint;
    if (count != 0) {
        int upper = static_cast<int>(count - 1);
        if (upper >= 0) {
            int lower = 0;
            do {
                if (found != noMatch) {
                    return static_cast<unsigned int>(found);
                }
                const auto items = static_cast<BSXAudio2DataSrc::StreamPacket* const*>(arArray.data);
                const unsigned int middle = lower + ((upper - lower) >> 1);
                const int order = arFunctor(items[middle], arValue);
                if (order > 0) {
                    lower = middle + 1;
                } else if (order < 0) {
                    upper = middle - 1;
                } else {
                    found = middle;
                    arbFoundExact = true;
                }
            } while (lower <= upper);
            if (found != noMatch) {
                return static_cast<unsigned int>(found);
            }
            insertionPoint = static_cast<unsigned int>(lower);
        } else {
            insertionPoint = 0;
        }
    } else {
        insertionPoint = 0;
    }
    return insertionPoint;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSXAudio2DataSrc_StreamPacket_BSScrapArrayAllocator_lambda_a15649cd_bool

// @f4 0x141af7e40  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_AsyncStreamFinder {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// A heap block with room for N bytes in place: the top bit of the capacity word says the data is the local buffer.
// src: PC_PDB_2019 (class name)
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    enum {
        kLocal = 0x80000000
    };

    void* GetData() const { return (uiCapacity & kLocal) ? const_cast<char*>(kLocalData) : pHeapData; }

    unsigned int uiCapacity;
    union {
        void* pHeapData;
        char kLocalData[N];
    };
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<const T> begin() const
    {
        return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->GetData()));
    }
    BSTArrayIterator<const T> end() const
    {
        return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->GetData()) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

namespace BSResource {
    enum ErrorCode {
        RE_NONE = 0
    };

    // src: PC_PDB_2019 (class and member names).  Reasoned fields: file name and extension hashes.
    struct FileID {
        FileID(unsigned int auiFile, unsigned int auiExt);

        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PC_PDB_2019 (class and member names)
    struct ID : public FileID {
        ID(unsigned int auiFile, unsigned int auiExt, unsigned int auiDir) : FileID(auiFile, auiExt), uiDir(auiDir) {}

        unsigned int uiDir;
    };

    class AsyncStream;
}

// src: PC_PDB_2019 (class names)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSResource {
    ErrorCode GetAsyncStream(const ID& arID, BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>& arspStream);
}

class BSXAudio2DataSrc;

// src: PC_PDB_2019 (class names)
template <class T>
class BSAudioDataSrc {
public:
    // Opens the first of a sound's candidate files that exists.  src: PC_PDB_2019 (class name).  Reasoned fields.
    class AsyncStreamFinder {
    public:
        BSContainer::ForEachResult operator()(const BSResource::ID& arID)
        {
            BSContainer::ForEachResult result = BSContainer::Continue;
            const BSResource::ID kCandidate(pBaseID->uiFile, arID.uiExt, pBaseID->uiDir);
            eResult = BSResource::GetAsyncStream(kCandidate, rspStream);
            if (eResult == BSResource::RE_NONE && rspStream.pPtr) {
                uiFoundExt = arID.uiExt;
                result = BSContainer::Stop;
            }
            return result;
        }

        BSResource::ErrorCode eResult;
        const BSResource::ID* pBaseID;
        BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>& rspStream;
        unsigned int uiFoundExt;
    };
};

// src: PC_PDB_2019 0x141af7e40
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    auto current = begin();
    const auto last = end();
    while (current != last) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
        ++current;
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36> >::ForEach(
    BSAudioDataSrc<BSXAudio2DataSrc>::AsyncStreamFinder&) const;
}   // namespace ns_BSTArray_ForEach_AsyncStreamFinder

// @f4 0x141af7f40  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_SyncStreamFinder {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer {
public:
    operator bool() const { return pointer != nullptr; }

private:
    T* pointer;
};

namespace BSResource {
class Stream;
enum ErrorCode { kSuccess = 0 };

class FileID {
public:
    FileID(unsigned file, unsigned extension);

    unsigned file;
    unsigned extension;
};

struct ID : FileID {
    ID(unsigned file, unsigned extension, unsigned directory) : FileID(file, extension), directory(directory) {}

    unsigned directory;
};

typedef BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;
ErrorCode GetStream(const ID& id, StreamPtr& stream);
}

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BSXAudio2DataSrc;
template <class T> class BSAudioDataSrc {
public:
    class SyncStreamFinder {
    public:
        BSContainer::ForEachResult operator()(const BSResource::ID& alternative)
        {
            BSContainer::ForEachResult result = BSContainer::kContinue;
            BSResource::ID id(source.file, alternative.extension, source.directory);
            error = BSResource::GetStream(id, stream);
            if (error == BSResource::kSuccess && stream) {
                result = BSContainer::kStop;
                extension = alternative.extension;
            }
            return result;
        }

    private:
        BSResource::ErrorCode error;
        const BSResource::ID& source;
        BSResource::StreamPtr& stream;
        unsigned extension;
    };
};

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    const void* GetData() const { return capacityAndLocalFlag & 0x80000000 ? local : heap; }
private:
    unsigned capacityAndLocalFlag;
    union {
        const void* heap;
        unsigned char local[Bytes];
    };
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    const T* begin() const
    {
        if (size == 0)
            return nullptr;
        return static_cast<const T*>(this->GetData());
    }
    const T* end() const
    {
        if (size == 0)
            return nullptr;
        return static_cast<const T*>(this->GetData()) + size;
    }

public:
    template <class Visitor> BSContainer::ForEachResult ForEach(Visitor& visitor) const;
};

typedef BSAudioDataSrc<BSXAudio2DataSrc>::SyncStreamFinder SyncStreamFinder;

// src: PC_PDB_2019 0x141af7f40
template <>
template <>
BSContainer::ForEachResult BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36>>::ForEach<SyncStreamFinder>(
    SyncStreamFinder& visitor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (const BSResource::ID* entry = begin(), *last = end(); entry != last; ++entry) {
        result = visitor(*entry);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_SyncStreamFinder

// @f4 0x141af8060  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc {
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc(HashMapCtl* map, BucketNode** apTable, unsigned int auiHashValue,
                   const unsigned long long* aKey, unsigned long long* aValue)
{
    BucketNode* hit = NULL;
    if (apTable != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & auiHashValue);
        BucketNode* nd = (BucketNode*)((unsigned char*)apTable + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *aKey;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *aValue = hit->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc

// @f4 0x141af80d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSXAudio2StreamEvent_ArrayEqualFunctor {
struct BSTEventSinkBSXAudio2StreamEvent;  // BSTEventSink<BSXAudio2StreamEvent>

// BSTArray<BSTEventSink<BSXAudio2StreamEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSXAudio2StreamEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSXAudio2StreamEvent>*, BSTEventSink<BSXAudio2StreamEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSXAudio2StreamEventEqualFunctor {
    bool operator()(const BSTEventSinkBSXAudio2StreamEvent* a, const BSTEventSinkBSXAudio2StreamEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSXAudio2StreamEventPtrArray& arArray, BSTEventSinkBSXAudio2StreamEvent*& arValue, BSTEventSinkBSXAudio2StreamEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSXAudio2StreamEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSXAudio2StreamEvent_ArrayEqualFunctor

// @f4 0x141af8130  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSXAudio2StreamEvent {
struct BSTEventSinkBSXAudio2StreamEvent;  // BSTEventSink<BSXAudio2StreamEvent>

// BSTArray<BSTEventSink<BSXAudio2StreamEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSXAudio2StreamEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSXAudio2StreamEventPtrArray& arArray, BSTEventSinkBSXAudio2StreamEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSXAudio2StreamEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSXAudio2StreamEvent

// @f4 0x141af8190  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSXAudio2DataSrc_AsyncStream {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BSXAudio2DataSrc_AsyncStream(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSXAudio2DataSrc_AsyncStream

// @f4 0x141af8250  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_lambda_7e3a8f9c {
struct OwnedObject;
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);
void MemoryManager_UpdateInitState(uint64_t*, int*);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct PacketAlignedBuffer {
    uint64_t uiResultOffset;
    uint64_t unk08;
    void* pPacketBuffer;
};

struct PairEntry {
    void* key;
    PacketAlignedBuffer* object;
    int64_t unk10;
};

struct PairTable {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PairEntry* entries;
};

int BSTScatterTableBase_KillTable_lambda_7e3a8f9c(PairTable* self, void* aFunctor, bool abFreeMemory)
{
    PairEntry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                PacketAlignedBuffer* object = entry->object;
                void* inner = object->pPacketBuffer;
                if (MemoryManager_Instance_uiinitFence != 2)
                {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)inner, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)object, 0);
                entry->unk10 = 0;
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            PairEntry* released = self->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_7e3a8f9c

// @f4 0x141af8380  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSXAudio2DataSrc(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSXAudio2DataSrc(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc

// @f4 0x141af84f0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc {
void BSTScatterTableBase_Rehash_BSXAudio2DataSrc(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSXAudio2DataSrc(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc

// @f4 0x141af8580  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_BSXAudio2DataSrc {
int FindFirstGreaterEqualSorted_BSXAudio2DataSrc(void* object, void* value);
void BSTArray_BSXAudio2DataSrc_StreamPacket_BSScrapArrayAllocator_Insert(void* object, int index, void* value);

int SortedInsert_BSXAudio2DataSrc(void* arArray, void* arValue)
{
    int index = FindFirstGreaterEqualSorted_BSXAudio2DataSrc(arArray, arValue);
    if (index != -1)
        BSTArray_BSXAudio2DataSrc_StreamPacket_BSScrapArrayAllocator_Insert(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_BSXAudio2DataSrc

// @f4 0x141af85e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSXAudio2DataSrc {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_BSXAudio2DataSrc(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_BSXAudio2DataSrc

// @f4 0x141af8610  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_BSXAudio2StreamEvent_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSTEventSink_BSXAudio2StreamEvent_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSTEventSink_BSXAudio2StreamEvent_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSTEventSink_BSXAudio2StreamEvent_BSTArrayHeapAllocator_ctor

// @f4 0x141af8630  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_ctor(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0x30);
    return self;
}
}   // namespace ns_BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_ctor

// @f4 0x141af86d0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSXAudio2StreamEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141AF86D0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141AF86D0();
};

// Starts unlocked with empty lists.
LockedLists141AF86D0::LockedLists141AF86D0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSXAudio2StreamEvent_ctor

// @f4 0x141af8840  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BSXAudio2DataSrc_StreamPacket_4_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_BSXAudio2DataSrc_StreamPacket_4_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_BSXAudio2DataSrc_StreamPacket_4_ctor

// @f4 0x141af8870  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BSResource_ID_3_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* BSTSmallArray_BSResource_ID_3_ctor(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0x30);
    return self;
}
}   // namespace ns_BSTSmallArray_BSResource_ID_3_ctor

// @f4 0x141af89b0  bsaudio/xaudio2/RiffFileUtils.h:45
namespace ns_RiffFile_RiffMetaData_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace RiffFile {
struct XAudio2CompatibleFormat;
}

namespace RiffFile {
// The chunks read from the header of a RIFF sound file.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class RiffMetaData {
public:
    RiffMetaData(XAudio2CompatibleFormat& format);

    XAudio2CompatibleFormat* format;
    BSTArray cuePoints;
    void* data;
    uint64_t dataSize;
    void* loopData;
    uint32_t loopCount;
};

// src: modding community (Buffout 4 PDB)
RiffMetaData::RiffMetaData(XAudio2CompatibleFormat& format) : format(&format), data(0), dataSize(0), loopData(0), loopCount(0)
{
}
}
}   // namespace ns_RiffFile_RiffMetaData_ctor

// @f4 0x141af8a40  bsaudio/bsaudiodatasrc.h:189
namespace ns_BSAudioDataSrc_SupportedAudioExtension_ctor {
namespace BSResource {
class ID
{
public:
	ID(const char* a_name);
	uint32_t file;
	uint32_t extension;
	uint32_t directory;
};
}

template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
	uint32_t capacity : 31;
	uint32_t local : 1;
	union {
		void* heap;
		char buffer[N];
	};
	BSTSmallArrayHeapAllocator() : capacity(0), local(1) {}
	void* GetData() { return local ? buffer : heap; }
};

struct IdArray
{
	BSTSmallArrayHeapAllocator<36> allocator;
	BSTArrayBase base;
};

extern IdArray BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA;

// src: reasoned name (constructor at 0x141af8a40): a resource id that records itself in the global id list when it is made.
class RegisteredId : public BSResource::ID
{
public:
	RegisteredId(const char* a_name);
};

RegisteredId::RegisteredId(const char* apExtString) : BSResource::ID(apExtString)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<36> > functor(&BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA.allocator);
	uint32_t index = BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA.base.AddUninitialized(functor, BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA.allocator.capacity, sizeof(BSResource::ID));
	if (index != 0xffffffff) {
		BSResource::ID* slot = (BSResource::ID*)BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA.allocator.GetData() + index;
		if (slot)
			*slot = *this;
	}
}
}   // namespace ns_BSAudioDataSrc_SupportedAudioExtension_ctor

// @f4 0x141af8b70  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSXAudio2DataSrc {
// The storage of a small array: inline while the top capacity bit is set, otherwise on the heap.
struct SmallArrayAllocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint8_t localData[0x20];
    };

    void* GetData() { return (capacity & 0x80000000) ? localData : heapData; }
};

struct SmallArray {
    SmallArrayAllocator allocator;
    BSTArrayBase count;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* array);

// src: reasoned name (destroys a small array of trivially destructible items)
void BSTArray_dtor_BSXAudio2DataSrc(SmallArray* array)
{
    if (array->allocator.GetData()) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&array->allocator);
        array->count.size = 0;
    }
    BSTArrayBase_dtor(&array->count);
}
}   // namespace ns_BSTArray_dtor_BSXAudio2DataSrc

// @f4 0x141af8bb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_BSXAudio2StreamEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBSXAudio2StreamEvent;  // BSTEventSink<BSXAudio2StreamEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSXAudio2StreamEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSXAudio2StreamEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BSXAudio2StreamEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSXAudio2StreamEventPtrArray::BSTArray_BSTEventSink_BSXAudio2StreamEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BSXAudio2StreamEvent_BSTArrayHeapAllocator_dtor

// @f4 0x141af8bf0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_dtor {
// BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray::BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_dtor

// @f4 0x141af8c80
namespace ns_BSTEventSource_BSXAudio2StreamEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSXAudio2StreamEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSXAudio2StreamEvent_dtor

// @f4 0x141af8d50  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSXAudio2DataSrc {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSXAudio2DataSrc(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSXAudio2DataSrc(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BSXAudio2DataSrc(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSXAudio2DataSrc

// @f4 0x141af8e50
namespace ns_BSTSmallArray_BSXAudio2DataSrc_StreamPacket_4_dtor {
// BSTSmallArray_BSXAudio2DataSrc_StreamPacket_4_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_BSXAudio2DataSrc_StreamPacket_4_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray::BSTSmallArray_BSXAudio2DataSrc_StreamPacket_4_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_BSXAudio2DataSrc_StreamPacket_4_dtor

// @f4 0x141af8e90
namespace ns_BSTSmallArray_BSResource_ID_3_dtor {
// BSTSmallArray_BSResource_ID_3_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_BSResource_ID_3_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray::BSTSmallArray_BSResource_ID_3_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_BSResource_ID_3_dtor

// @f4 0x141af8ee0
namespace ns_RiffFile_RiffMetaData_dtor {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void RiffFile_RiffMetaData_dtor(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	BSTArrayBase_dtor(&pArray->kBase);
	BSTArrayHeapAllocator_dtor(&pArray->kAlloc);
}
}   // namespace ns_RiffFile_RiffMetaData_dtor

// @f4 0x141af8f30  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BSXAudio2DataSrc {
// BSResource::StreamBase layout and vftable.  // src: PDB 1.10.155
struct StreamVftable
{
    void (__fastcall *dtr)(void *pThis, int deleteFlag);
};

struct AsyncStream
{
    StreamVftable *vftable; // +0x0
    long           uiTotalSize; // +0x8
    long           uiFlags;     // +0xc
};

struct SmartPtr
{
    AsyncStream *pPtr; // +0x0
};

// BSTSmartPointer<BSResource::AsyncStream,BSTSmartPointerIntrusiveRefCount>::operator=  // src: PDB 1.10.155
SmartPtr *BSTSmartPointer_operator_assign_BSXAudio2DataSrc(SmartPtr *pThis, AsyncStream *apRhs)
{
    AsyncStream *pOld = pThis->pPtr;
    if (apRhs != pOld)
    {
        if (apRhs != nullptr)
        {
            long uiFlags = apRhs->uiFlags;
            long prevFlags;
            do
            {
                prevFlags = uiFlags;
                uiFlags = _InterlockedCompareExchange(&apRhs->uiFlags, uiFlags + 0x1000, uiFlags);
            } while (uiFlags != prevFlags);
        }
        pThis->pPtr = apRhs;
        if (pOld != nullptr)
        {
            long uiFlags = pOld->uiFlags;
            long prevFlags;
            long newFlags;
            do
            {
                prevFlags = uiFlags;
                newFlags = uiFlags - 0x1000;
                uiFlags = _InterlockedCompareExchange(&pOld->uiFlags, newFlags, uiFlags);
            } while (uiFlags != prevFlags);
            if ((newFlags & 0xfffff000) == 0)
            {
                pOld->vftable->dtr(pOld, 1);
            }
        }
    }
    return pThis;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSXAudio2DataSrc

// @f4 0x141af90c0  bsaudio/bsaudiodatasrc.h:109
namespace ns_BSAudioDataSrc_StreamFinder_operator_call_AsyncStreamFinder {
extern "C" void BSResource_FileID_ctor_uint(void* self, uint32_t a, uint32_t b);
extern "C" int32_t BSResource_GetAsyncStream(void* self, void* ptr);

struct Obj {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
};

struct Arg {
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" int32_t BSAudioDataSrc_StreamFinder_operator_call_AsyncStreamFinder(Obj* self, Arg* arExtID)
{
    uint64_t* p = reinterpret_cast<uint64_t*>(self->unk08);
    uint32_t a = *p;
    uint32_t b = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 8);
    uint32_t c = arExtID->unk04;

    uint8_t curName[16];
    BSResource_FileID_ctor_uint(curName, a, c);
    *reinterpret_cast<uint32_t*>(curName + 8) = b;
    int32_t result = BSResource_GetAsyncStream(curName, self->unk10);
    self->unk00 = result;

    if (result == 0) {
        uint64_t* q = reinterpret_cast<uint64_t*>(self->unk10);
        if (*q != 0) {
            self->unk18 = arExtID->unk04;
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSAudioDataSrc_StreamFinder_operator_call_AsyncStreamFinder

// @f4 0x141af9140  bsaudio/bsaudiodatasrc.h:109
namespace ns_BSAudioDataSrc_StreamFinder_operator_call_SyncStreamFinder {
extern "C" void BSResource_FileID_ctor_uint(void* self, uint32_t a, uint32_t b);
extern "C" int32_t BSResource_GetStream(void* self, void* ptr);

struct Obj {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
};

struct Arg {
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" int32_t BSAudioDataSrc_StreamFinder_operator_call_SyncStreamFinder(Obj* self, Arg* arExtID)
{
    uint64_t* p = reinterpret_cast<uint64_t*>(self->unk08);
    uint32_t a = *p;
    uint32_t b = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 8);
    uint32_t c = arExtID->unk04;

    uint8_t curName[16];
    BSResource_FileID_ctor_uint(curName, a, c);
    *reinterpret_cast<uint32_t*>(curName + 8) = b;
    int32_t result = BSResource_GetStream(curName, self->unk10);
    self->unk00 = result;

    if (result == 0) {
        uint64_t* q = reinterpret_cast<uint64_t*>(self->unk10);
        if (*q != 0) {
            self->unk18 = arExtID->unk04;
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSAudioDataSrc_StreamFinder_operator_call_SyncStreamFinder

// @f4 0x141af9280
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_36 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_36(void** self, uint32_t flags) {
    *self = BSTArrayBase_IAllocatorFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_36

// @f4 0x141af92d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSXAudio2DataSrc {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSXAudio2DataSrc(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSXAudio2DataSrc

// @f4 0x141af9320
namespace ns_BSAudioDataSrcBase_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (.?AVBSAudioDataSrcBase@@)
class BSAudioDataSrcBase : public BSIntrusiveRefCounted {
public:
    virtual ~BSAudioDataSrcBase() {}
};

// src: RTTI (slot 0 of BSAudioDataSrcBase's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSAudioDataSrcBase* object, unsigned int flags)
{
    object->BSAudioDataSrcBase::~BSAudioDataSrcBase();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSAudioDataSrcBase_scalar_deleting_dtor

// @f4 0x141af9370
namespace ns_BSXAudio2DataSrc_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSXAudio2DataSrc;

void BSXAudio2DataSrc_dtor(BSXAudio2DataSrc* object);  // BSXAudio2DataSrc's destructor

// src: RTTI (slot 0 of BSXAudio2DataSrc's vtable, .?AVBSXAudio2DataSrc@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSXAudio2DataSrc* object, unsigned int flags)
{
    BSXAudio2DataSrc_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSXAudio2DataSrc_scalar_deleting_dtor

// @f4 0x141af93d0
namespace ns_BSXAudio2DataSrc_StreamPacket_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSXAudio2DataSrc_StreamPacket_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSXAudio2DataSrc_StreamPacket_scalar_deleting_dtor

// @f4 0x141af9450  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSXAudio2DataSrc_StreamPacket_BSTSmallArrayHeapAllocator_32_Add {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<32> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to four pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x28
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_BSXAudio2DataSrc_StreamPacket_BSTSmallArrayHeapAllocator_32_Add(SmallPointerArray* array, void* const& aValue)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSXAudio2DataSrc_StreamPacket_BSTSmallArrayHeapAllocator_32_Add

// @f4 0x141af94d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_BSXAudio2StreamEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkBSXAudio2StreamEvent;  // BSTEventSink<BSXAudio2StreamEvent>

// BSTArray<BSTEventSink<BSXAudio2StreamEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSXAudio2StreamEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSXAudio2StreamEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSXAudio2StreamEventPtrArray::Add(BSTEventSinkBSXAudio2StreamEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSXAudio2StreamEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSXAudio2StreamEvent**>(data)[index]) BSTEventSinkBSXAudio2StreamEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_BSXAudio2StreamEvent_BSTArrayHeapAllocator_Add

// @f4 0x141af9530  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_Add {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_36_vftable;
uint32_t BSTArrayBase_AddUninitialized(void* base, void* functor, uint32_t capacity, uint32_t elemSize);

struct Functor {
    void* vftable;
    void* allocator;
};

struct ID {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct Array {
    uint32_t m_o0;
    uint32_t m_o4;
    union {
        ID m_o8_inline[1];
        ID* m_o8_heap;
    };
};

uint32_t BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_Add(Array* self, const ID* aValue) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_36_vftable;
    functor.allocator = self;

    uint32_t idx = BSTArrayBase_AddUninitialized((char*)self + 0x30, &functor, self->m_o0 & 0x7FFFFFFF, 0xC);
    if (idx != 0xFFFFFFFF) {
        ID* data = (self->m_o0 & 0x80000000) ? self->m_o8_inline : self->m_o8_heap;
        ID* elem = &data[idx];
        if (elem) {
            elem->a = aValue->a;
            elem->b = aValue->b;
            elem->c = aValue->c;
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_Add

// @f4 0x141af95c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSXAudio2DataSrc {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x20>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_BSXAudio2DataSrc();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_BSXAudio2DataSrc()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_BSXAudio2DataSrc

// @f4 0x141af9600  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSXAudio2StreamEvent {
struct BSTEventSinkBSXAudio2StreamEvent;  // BSTEventSink<BSXAudio2StreamEvent>

// BSTArray<BSTEventSink<BSXAudio2StreamEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSXAudio2StreamEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSXAudio2StreamEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSXAudio2StreamEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSXAudio2StreamEvent

// @f4 0x141af9640  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_AddUninitialized {
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_36_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSizeC(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_36_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x30)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xc);
}
}   // namespace ns_BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_AddUninitialized

// @f4 0x141af9680  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_36_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_36_Allocate(Obj* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, auiSize, auiElemSize, 36); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_36_Allocate

// @f4 0x141af9690  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSXAudio2DataSrc {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSXAudio2DataSrc(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSXAudio2DataSrc

// @f4 0x141af96f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSXAudio2DataSrc {
// BSTArray_Clear_BSXAudio2DataSrc: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

struct SmallArray {
    void BSTArray_Clear_BSXAudio2DataSrc(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray::BSTArray_Clear_BSXAudio2DataSrc(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSXAudio2DataSrc

// @f4 0x141af9730  bscore/BSTArray.inl:1188
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSXAudio2DataSrc_StreamPacket_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSXAudio2DataSrc_StreamPacket_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}

// @f4 0x141af9760  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_BSXAudio2StreamEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkBSXAudio2StreamEvent;  // BSTEventSink<BSXAudio2StreamEvent>

// BSTArray<BSTEventSink<BSXAudio2StreamEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSXAudio2StreamEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSXAudio2StreamEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_BSXAudio2StreamEvent_BSTArrayHeapAllocator_Clear

// @f4 0x141af9790  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_Clear {
// BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
};

struct SmallArray {
    void BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray::BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_Clear(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_Clear

// @f4 0x141af9800  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_36_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_36_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_36_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_36_Deallocate

// @f4 0x141af9810  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSXAudio2DataSrc {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSXAudio2DataSrc(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSXAudio2DataSrc

// @f4 0x141af9870  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSXAudio2DataSrc_StreamPacket_32()
{
}

// @f4 0x141af9880  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSXAudio2DataSrc_StreamPacket_BSScrapArrayAllocator {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSXAudio2DataSrc_StreamPacket_BSScrapArrayAllocator()
{
}
}   // namespace ns_BSTArray_DestructItems_BSXAudio2DataSrc_StreamPacket_BSScrapArrayAllocator

// @f4 0x141af9890  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSXAudio2StreamEvent()
{
}

// @f4 0x141af98a0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_DestructItems()
{
}
}   // namespace ns_BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_DestructItems

// @f4 0x141af98b0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSXAudio2DataSrc {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BSXAudio2DataSrc(void*);

void BSTHashMapBase_GetAt_BSXAudio2DataSrc(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BSXAudio2DataSrc(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSXAudio2DataSrc

// @f4 0x141af98c0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc_2 {
struct RegistryEntry
{
    const void* key;
    void* value;
    RegistryEntry* next;
};

struct RegistryBuckets
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t probeHint;
    RegistryEntry* sentinel;
};

RegistryEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc_2(const RegistryBuckets* table, RegistryEntry* apTable,
                             uint32_t aHashValue, const void* const& aKey)
{
    RegistryEntry* match = 0;
    if (apTable)
    {
        size_t mask = table->capacity - 1;
        RegistryEntry* entry = apTable + (mask & static_cast<size_t>(aHashValue));
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return match;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc_2

// @f4 0x141af9920  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSXAudio2DataSrc {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BSXAudio2DataSrc(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSXAudio2DataSrc

// @f4 0x141af99e0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSXAudio2DataSrc {
// BSTScatterTableEntry<BSXAudio2DataSrc*, BSResource::AsyncStream::PacketAlignedBuffer*>: one slot of the hash table.
struct BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntry {
    void* key;
    void* value;
    BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntry* next;
};

// BSTScatterTableKernel for keys BSXAudio2DataSrc* and values BSResource::AsyncStream::PacketAlignedBuffer*: the counts of a hash table.
struct BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntry* GetNewEntry(BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntry* BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntryKernel::GetNewEntry(BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntry* apTable)
{
    BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSXAudio2DataSrc

// @f4 0x141af9a60  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BSXAudio2DataSrc_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_BSXAudio2DataSrc_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSXAudio2DataSrc_Hash

// @f4 0x141af9af0  bscore/BSTArray.inl:745
namespace ns_BSTArray_BSXAudio2DataSrc_StreamPacket_BSScrapArrayAllocator_Insert {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void** data;
    uint32_t capacity;
};

struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase {
    bool InsertPointer(uint32_t index, void* const& value);
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                   void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// src: RTTI BSScrapArrayAllocator; REASONED inserts a pointer into the scrap-allocated array.
bool ScrapPointerArray::InsertPointer(uint32_t aiIndex, void* const& aValue) {
    const uint32_t currentCapacity = capacity;
    void** entries = data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    const bool inserted = BSTArrayBase_InsertUninitialized(this, allocator, entries, currentCapacity, aiIndex, sizeof(void*));
    if (inserted) {
        void** destination = data + aiIndex;
        if (destination) {
            *destination = aValue;
        }
    }
    return inserted;
}
}   // namespace ns_BSTArray_BSXAudio2DataSrc_StreamPacket_BSScrapArrayAllocator_Insert

// @f4 0x141af9b70  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_BSXAudio2DataSrc {
uint64_t BSTArrayBase_InsertUninitialized(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

uint64_t BSTArray_InsertUninitialized_BSXAudio2DataSrc(uint64_t self, uint64_t aiIndex)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    localState1.value2 = self;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    const uint64_t callResult1 = BSTArrayBase_InsertUninitialized((self + 0x18), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(aiIndex), 8);
    return callResult1;
}
}   // namespace ns_BSTArray_InsertUninitialized_BSXAudio2DataSrc

// @f4 0x141af9bb0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSXAudio2StreamEvent {
struct BSTEventSinkBSXAudio2StreamEvent;  // BSTEventSink<BSXAudio2StreamEvent>

// BSTArray<BSTEventSink<BSXAudio2StreamEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSXAudio2StreamEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSXAudio2StreamEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSXAudio2StreamEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSXAudio2StreamEvent

// @f4 0x141af9be0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSXAudio2DataSrc {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSXAudio2DataSrc()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSXAudio2DataSrc

// @f4 0x141af9bf0  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSXAudio2StreamEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSXAudio2StreamEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSXAudio2StreamEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSXAudio2StreamEvent_Notify

// @f4 0x141afa1f0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSXAudio2StreamEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BSXAudio2StreamEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSXAudio2StreamEvent_RegisterSink

// @f4 0x141afa3a0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSXAudio2DataSrc {

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSXAudio2DataSrc(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSXAudio2DataSrc

// @f4 0x141afa4b0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BSXAudio2DataSrc {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BSXAudio2DataSrc(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BSXAudio2DataSrc(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BSXAudio2DataSrc(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSXAudio2DataSrc

// @f4 0x141afa500  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSXAudio2DataSrc {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSXAudio2DataSrc(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSXAudio2DataSrc(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BSXAudio2DataSrc(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSXAudio2DataSrc

// @f4 0x141afa520  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSXAudio2StreamEvent {
void BSTArray_RemoveFast_BSXAudio2StreamEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSXAudio2StreamEvent

// @f4 0x141afa580  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BSXAudio2DataSrc {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSXAudio2DataSrc(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BSXAudio2DataSrc(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BSXAudio2DataSrc(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSXAudio2DataSrc

// @f4 0x141afa5e0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSXAudio2DataSrc {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSXAudio2DataSrc(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSXAudio2DataSrc(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_BSXAudio2DataSrc

// @f4 0x141afa650  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc_2 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSXAudio2DataSrc(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSXAudio2DataSrc(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc_2

// @f4 0x141afa7a0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSXAudio2DataSrc(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSXAudio2DataSrc(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc_2

// @f4 0x141afa8d0  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSXAudio2StreamEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_BSXAudio2StreamEvent(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_BSXAudio2StreamEvent_UnregisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_BSXAudio2StreamEvent(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSXAudio2StreamEvent_UnregisterSink

// @f4 0x142aebf40  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:72
namespace ns_init_BSXAudio2DataSrc_FuzExt {
namespace BSResource { struct ID { unsigned file; unsigned ext; unsigned dir; ID(const char* name) throw(); }; }
template <unsigned N> class BSTSmallArrayHeapAllocator
{
public:
    unsigned capacity;
    union { void* pData; char local[N]; } data;
};
extern BSResource::ID BSXAudio2DataSrc_FuzExt;
extern BSTSmallArrayHeapAllocator<36> BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA;
extern BSTArrayBase BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_iSize;
// src: PC_PDB_2019 0x142aebf40
void init_BSXAudio2DataSrc_FuzExt()
{
    new (&BSXAudio2DataSrc_FuzExt) BSResource::ID(".fuz");
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<36> > f(&BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA);
    unsigned idx = BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_iSize.AddUninitialized(f, BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA.capacity & 0x7fffffff, 12);
    if (idx != 0xffffffff)
    {
        char* base = BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA.data.local;
        if (!(BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA.capacity & 0x80000000))
            base = (char*)BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA.data.pData;
        BSResource::ID* e = (BSResource::ID*)(base + (unsigned __int64)idx * 12);
        if (e)
            *e = BSXAudio2DataSrc_FuzExt;
    }
}
}   // namespace ns_init_BSXAudio2DataSrc_FuzExt

// @f4 0x142aebff0  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:73
namespace ns_init_BSXAudio2DataSrc_MusExt {
extern const char str_xwm[];
extern uint32_t BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA;
extern uint64_t BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_ExtendedBuffer_Core_Buffer_InternalA_0;
extern uint8_t BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_iSize[];
extern uint32_t BSXAudio2DataSrc_MusExt;
extern uint32_t BSXAudio2DataSrc_MusExt_AudID_uiExt;
extern uint32_t BSXAudio2DataSrc_MusExt_AudID_uiDir;
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_36_vftable;

extern "C" void* BSResource_ID_ctor_char_BSResourceID(void* id, const char* name);
extern "C" uint32_t BSTArrayBase_AddUninitialized(void* array, void* functor, uint32_t capacity, uint32_t itemSize);

struct MusExtAllocatorFunctor
{
    const void* vtable;
    void* allocator;
};

// src: PC_PDB_2019 0x142aebff0
void init_BSXAudio2DataSrc_MusExt()
{
    BSResource_ID_ctor_char_BSResourceID(&BSXAudio2DataSrc_MusExt, str_xwm);

    uint32_t capacity = BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA;
    MusExtAllocatorFunctor allocator;
    allocator.vtable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_36_vftable;
    allocator.allocator = &BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA;

    uint32_t index = BSTArrayBase_AddUninitialized(BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_iSize, &allocator, capacity & 0x7FFFFFFFu, 0xCu);
    if (index == 0xFFFFFFFFu)
        return;

    uint64_t* bufferPtr = &BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_ExtendedBuffer_Core_Buffer_InternalA_0;
    uint64_t buffer = (uint64_t)bufferPtr;
    if ((BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA & 0x80000000u) == 0)
        buffer = BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_ExtendedBuffer_Core_Buffer_InternalA_0;

    uint8_t* slot = (uint8_t*)buffer + (uint64_t)index * 12u;
    if (slot == nullptr)
        return;

    *(uint32_t*)slot = BSXAudio2DataSrc_MusExt;
    *(uint32_t*)(slot + 4) = BSXAudio2DataSrc_MusExt_AudID_uiExt;
    *(uint32_t*)(slot + 8) = BSXAudio2DataSrc_MusExt_AudID_uiDir;
}
}   // namespace ns_init_BSXAudio2DataSrc_MusExt

// @f4 0x142aec0a0  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:67
namespace ns_init_BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA {
struct GlobalObject;
extern GlobalObject BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_iSize;
void BSTArrayBase_ctor(GlobalObject* object);
void atexit_BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA()
{
    BSTArrayBase_ctor(&BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_iSize);
    return atexit_atonexit(atexit_BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA);
}
}   // namespace ns_init_BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA

// @f4 0x142aec0c0  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:71
extern "C" {
extern const char str_wav[];           // ".wav"
extern const unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_36_vftable[];  // allocator functor vftable
extern unsigned BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA;
extern unsigned __int64 BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_ExtendedBuffer_Core_Buffer_InternalA_0;
extern unsigned char BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_iSize[];
extern unsigned BSXAudio2DataSrc_WavExt;
extern unsigned BSXAudio2DataSrc_WavExt_AudID_uiExt;
extern unsigned BSXAudio2DataSrc_WavExt_AudID_uiDir;
void BSResource_ID_ctor_char_BSResourceID(void* id, const char* extension);  // BSResource::ID::ID
unsigned int BSTArrayBase_AddUninitialized(void* array, void* functor, unsigned int capacity, unsigned int itemSize);  // BSTArrayBase::AddUninitialized
}

// The 31-bit allocation size and the internal-buffer flag.  // src: PDB 1.10.155
struct SmallArrayCore {
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
};

// The allocator callback passed to AddUninitialized.  // src: PDB 1.10.155
struct AllocatorFunctor {
    const unsigned char* vftable;
    void* allocator;

    explicit AllocatorFunctor(void* a) : vftable(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_36_vftable), allocator(a) {}
};


// dynamic initializer for 'BSXAudio2DataSrc::WavExt'  // src: PC_PDB_2019 0x142aec0c0
void init_BSXAudio2DataSrc_WavExt()
{
    BSResource_ID_ctor_char_BSResourceID(&BSXAudio2DataSrc_WavExt, str_wav);

    const SmallArrayCore& core = *(const SmallArrayCore*)&BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA;
    AllocatorFunctor functor(&BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA);
    unsigned int index = BSTArrayBase_AddUninitialized(
        BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_iSize, &functor, core.uiAllocSize, sizeof(ResourceId));

    if (index != 0xFFFFFFFFu) {
        void* buffer = (void*)&BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_ExtendedBuffer_Core_Buffer_InternalA_0;
        if (!core.uiUsingInternalBuffer)
            buffer = *(void**)&BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_ExtendedBuffer_Core_Buffer_InternalA_0;
        unsigned int* entry = (unsigned int*)buffer + (unsigned __int64)index * 3;
        if (entry != nullptr) {
            entry[0] = BSXAudio2DataSrc_WavExt;
            entry[1] = BSXAudio2DataSrc_WavExt_AudID_uiExt;
            entry[2] = BSXAudio2DataSrc_WavExt_AudID_uiDir;
        }
    }
}

// @f4 0x142aec170  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:29
namespace ns_init_PacketLock {
extern uint32_t PacketLock_uiLockCount;

void init_PacketLock()
{
    PacketLock_uiLockCount = 0;
}
}   // namespace ns_init_PacketLock

// @f4 0x142aec180  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:31
namespace ns_init_PacketPool {
struct GlobalObject;
extern GlobalObject PacketPool_iSize;
void BSTArrayBase_ctor(GlobalObject* object);
void atexit_PacketPool();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_PacketPool()
{
    BSTArrayBase_ctor(&PacketPool_iSize);
    return atexit_atonexit(atexit_PacketPool);
}
}   // namespace ns_init_PacketPool

// @f4 0x142aec1a0  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:33
namespace ns_init_TailReadMap {
void atexit_TailReadMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_TailReadMap()
{
    atexit_atonexit(atexit_TailReadMap);
}
}   // namespace ns_init_TailReadMap

// @f4 0x142aec1b0  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:32
namespace ns_init_TailReadMapLock {
extern uint32_t TailReadMapLock_uiLockCount;

void init_TailReadMapLock()
{
    TailReadMapLock_uiLockCount = 0;
}
}   // namespace ns_init_TailReadMapLock

// @f4 0x142bfcf10
namespace ns_atexit_BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA {
extern uint32_t BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA;
extern uint64_t BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_ExtendedBuffer_Core_Buffer_InternalA_0;
extern uint32_t BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_iSize;

void BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_DestructItems(uint32_t* object, uint32_t mode, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(uint32_t* object);
void BSTArrayBase_dtor(uint32_t* state);

void atexit_BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA()
{
    if ((BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA & 0x80000000u) != 0 || BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_ExtendedBuffer_Core_Buffer_InternalA_0 != 0)
    {
        BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_DestructItems(&BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA, 0, BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_iSize);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA);
        BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_iSize = 0;
    }
    BSTArrayBase_dtor(&BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_iSize);
}
}   // namespace ns_atexit_BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA

// @f4 0x142bfcf70
extern uint32_t PacketPool;
extern uint64_t PacketPool_ExtendedBuffer_Core_Buffer_InternalA_0;
extern uint32_t PacketPool_iSize;

void BSTArray_DestructItems_BSXAudio2DataSrc_StreamPacket_32(uint32_t* object, uint32_t mode, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(uint32_t* object);
void BSTArrayBase_dtor(uint32_t* state);

void atexit_PacketPool()
{
    if ((PacketPool & 0x80000000u) != 0 || PacketPool_ExtendedBuffer_Core_Buffer_InternalA_0 != 0)
    {
        BSTArray_DestructItems_BSXAudio2DataSrc_StreamPacket_32(&PacketPool, 0, PacketPool_iSize);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&PacketPool);
        PacketPool_iSize = 0;
    }
    BSTArrayBase_dtor(&PacketPool_iSize);
}

// @f4 0x142bfcfd0
namespace ns_atexit_TailReadMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TailReadMap_at_8;
void BSTScatterTableBase_dtor_BSXAudio2DataSrc(void *object);

void atexit_TailReadMap() { BSTScatterTableBase_dtor_BSXAudio2DataSrc(&TailReadMap_at_8); }
}   // namespace ns_atexit_TailReadMap
