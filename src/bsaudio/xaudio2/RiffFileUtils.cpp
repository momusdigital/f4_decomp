// Functions of bsaudio/xaudio2/RiffFileUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>

// @f4 0x141b031a0  bsaudio/xaudio2/RiffFileUtils.cpp:472
namespace ns_RiffFile_ScanRiff {
// src: PC_PDB_2019 0x141b031a0 RiffFile::ScanRiff (library brief, PDB facts drop edec9b8)
// Bethesda RiffFileUtils.obj, the game's own Visual C++ 2012 /O2 build. Stand-in types from the offsets used.

struct RiffHeader {            // the 12-byte RIFF file header
    unsigned int uiRiffId;
    unsigned int uiSize;
    unsigned int uiFormType;   // 'WAVE' or 'XWMA'
};
struct RiffChunkHeader {
    unsigned int uiId;
    unsigned int uiSize;
};
struct XAudio2CompatibleFormat {
    unsigned short wFormatTag;
};

namespace RiffFile {
struct RiffMetaData {
    XAudio2CompatibleFormat* pFormat;   // +0x00
    char pad08[0x1C];
    unsigned int uiSamples;             // +0x24
    char pad28[4];
    unsigned int uiDataSize;            // +0x2c
    char pad30[8];
    unsigned int uiFlags;               // +0x38: 1 valid, 2 RIFF header parsed, 4 format parsed
};
void ScanRiff(void* apRawBuffer, unsigned int auiBufferSize, unsigned int auiFileOffset, RiffMetaData& arResults, unsigned int& aruiBytesParsed);
}

// ParseChunk lives in an anonymous namespace (decorated ?ParseChunk@?A0xf866a25e@@...): called by address.
bool ParseChunk_RiffChunkHeader_uchar(RiffChunkHeader& arHeader, unsigned char* apData, unsigned int auiSize, unsigned int auiOffset, RiffFile::RiffMetaData& arResults);

void RiffFile::ScanRiff(void* apRawBuffer, unsigned int auiBufferSize, unsigned int auiFileOffset, RiffMetaData& arResults, unsigned int& aruiBytesParsed)
{
    unsigned int uiParsed = 0;
    bool bOk = apRawBuffer != 0;
    if (bOk) {
        unsigned int uiFlags = arResults.uiFlags;
        bool bHeaderParsed = ((uiFlags >> 1) & 1) != 0;
        if (!bHeaderParsed) {
            bOk = auiBufferSize > 0x3C;
            if (bOk) {
                unsigned int uiFormType = ((RiffHeader*)apRawBuffer)->uiFormType;
                uiParsed += sizeof(RiffHeader);
                bOk = uiFormType == 0x414D5758 || uiFormType == 0x45564157;   // 'XWMA', 'WAVE'
                uiFlags |= 2;
                arResults.uiFlags = uiFlags;
            }
        }
        while (bOk) {
            if (uiParsed + sizeof(RiffChunkHeader) >= auiBufferSize)
                break;
            RiffChunkHeader* pHeader = (RiffChunkHeader*)((unsigned char*)apRawBuffer + uiParsed);
            uiParsed += sizeof(RiffChunkHeader);
            bOk = ParseChunk_RiffChunkHeader_uchar(*pHeader, (unsigned char*)apRawBuffer + uiParsed, auiBufferSize - uiParsed, uiParsed + auiFileOffset, arResults);
            uiParsed += pHeader->uiSize;
        }
    }
    aruiBytesParsed = uiParsed;
    bool bFormatParsed = ((arResults.uiFlags >> 2) & 1) != 0;
    int bValid = 0;   // Q14: int, not bool: the original tests the full 32-bit register after seta
    if (bOk && bFormatParsed && arResults.uiSamples > 0) {
        bValid = 1;
        if (0x161 == arResults.pFormat->wFormatTag)   // WMA audio needs a data chunk
            bValid = arResults.uiDataSize > 0;
    }
    if (bValid)
        arResults.uiFlags |= 1;
    else
        arResults.uiFlags &= ~1u;
}
}   // namespace ns_RiffFile_ScanRiff

// @f4 0x141b032f0  bsaudio/xaudio2/RiffFileUtils.cpp:528
uint32_t RiffFile_QRiffChunkHeaderSize()
{
    return 8;
}

// @f4 0x141b03300  bsaudio/xaudio2/RiffFileUtils.cpp:556
namespace ns_RiffFile_WAVView_ctor {
namespace RiffFile {
class WAVView {
public:
    unsigned __int64 uiDataOffset,uiSampleCount;unsigned int uiSampleRate;unsigned short usBytesPerSample,usChannels;bool bIsValid;
    WAVView(const unsigned char* apBuffer,unsigned __int64 auiBufSize);
};
namespace {
enum ChunkID {RiffChunk=0x46464952,WaveType=0x45564157,FormatChunk=0x20746d66,DataChunk=0x61746164};
struct PCMFormat {
    unsigned short formatTag,channels;unsigned int sampleRate,bytesPerSecond;unsigned short blockAlign,bitsPerSample;
};
template<class T>inline T Read(const unsigned char*& cursor){T value=*reinterpret_cast<const T*>(cursor);cursor+=sizeof(T);return value;}
}
// src: PC_PDB_2019 0x141b03300
WAVView::WAVView(const unsigned char* apBuffer,unsigned __int64 auiBufSize):uiDataOffset(0),uiSampleCount(0),uiSampleRate(0),usBytesPerSample(0),usChannels(0),bIsValid(false) {
    bool valid=apBuffer && auiBufSize>12;
    const unsigned char* cursor=apBuffer;
    const unsigned char* end=apBuffer+auiBufSize;
    if(valid) {
        unsigned int id=Read<unsigned int>(cursor);
        unsigned int size=Read<unsigned int>(cursor);
        unsigned int wave=Read<unsigned int>(cursor);
        valid=id==RiffChunk && static_cast<unsigned __int64>(size)+8==auiBufSize && wave==WaveType;
    }
    bool haveFormat=false;
    while(valid) {
        if(cursor+8>=end)break;
        unsigned int id=Read<unsigned int>(cursor);
        unsigned int size=Read<unsigned int>(cursor);
        switch(id) {
        case FormatChunk:
            valid=cursor+size<end;
            if(valid) {
                const unsigned char* formatCursor=cursor;
                unsigned short formatTag=Read<unsigned short>(formatCursor);
                unsigned short channels=Read<unsigned short>(formatCursor);
                unsigned int sampleRate=Read<unsigned int>(formatCursor);
                unsigned int bytesPerSecond=Read<unsigned int>(formatCursor);
                unsigned short blockAlign=Read<unsigned short>(formatCursor);
                unsigned short bits=Read<unsigned short>(formatCursor);
                unsigned short bytesPerSample=static_cast<unsigned short>(bits>>3);
                if(!haveFormat && formatTag==1 && static_cast<int>(bits)%8==0 && channels*bytesPerSample==blockAlign && blockAlign*sampleRate==bytesPerSecond) {
                    valid=true;uiSampleRate=sampleRate;usBytesPerSample=bytesPerSample;usChannels=channels;haveFormat=true;
                }else valid=false;
            }
            break;
        case DataChunk:
            valid=haveFormat;
            if(haveFormat) {
                uiDataOffset=cursor-apBuffer;
                uiSampleCount=size/(usChannels*usBytesPerSample);
            }
            cursor=end;
            break;
        }
        cursor+=size;
    }
    bIsValid=valid;
}
}
}   // namespace ns_RiffFile_WAVView_ctor

// @f4 0x141b03500  bsaudio/xaudio2/RiffFileUtils.cpp:301
namespace ns_ParseChunk {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// The engine's dynamic array.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
struct Unknown_Array {
    void SetAllocSize(uint32_t newSize)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, newSize, sizeof(T));
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A RIFF sound file.  src: PC_PDB_2019 RiffFile
class RiffFile {
public:
    // The wave format, as XAudio2 takes it (52 bytes).  src: PC_PDB_2019 RiffFile::XAudio2CompatibleFormat
    union XAudio2CompatibleFormat;

    // What the chunks of a file describe.  src: PC_PDB_2019 RiffFile::RiffMetaData
    struct RiffMetaData {
        enum {
            FLAG_HAS_FORMAT = 4,
            FLAG_HAS_LOOP = 8
        };

        XAudio2CompatibleFormat& rFormatData;
        Unknown_Array<uint32_t> CuePointsA;
        uint32_t uiDataIndex;
        uint32_t uiDataSize;
        uint32_t uiDPDSIndex;
        uint32_t uiDPDSPackets;
        uint32_t uiPCMLoopBegin;
        uint32_t uiPCMLoopEnd;
        uint32_t uiFlags;
    };
};

static const uint32_t kUnknown_FormatSize = 52;

namespace {

// The header of a RIFF chunk.  src: PC_PDB_2019 0x141b03500 (parameter type)
struct RiffChunkHeader {
    uint32_t uiID;
    uint32_t uiSize;
};

// The chunk ids.
enum {
    RIFF_CHUNK_CUE = 0x20657563,
    RIFF_CHUNK_FMT = 0x20746d66,
    RIFF_CHUNK_DATA = 0x61746164,
    RIFF_CHUNK_SMPL = 0x6c706d73,
    RIFF_CHUNK_DPDS = 0x73647064
};

// The wave format tags.
enum {
    WAVE_FORMAT_PCM = 1,
    WAVE_FORMAT_WMAUDIO2 = 0x161,
    WAVE_FORMAT_XMA2 = 0x166,
    WAVE_FORMAT_EXTENSIBLE = 0xfffe
};

// One cue point of a cue chunk.
struct Unknown_CuePoint {
    uint32_t dwName;
    uint32_t dwPosition;
    uint32_t fccChunk;
    uint32_t dwChunkStart;
    uint32_t dwBlockStart;
    uint32_t dwSampleOffset;
};

// A cue chunk: the count, then the points.
struct Unknown_CueChunk {
    uint32_t dwCuePoints;
    Unknown_CuePoint Points[1];
};

// A sampler chunk; only its first loop is read.
struct Unknown_SamplerChunk {
    uint32_t dwManufacturer;
    uint32_t dwProduct;
    uint32_t dwSamplePeriod;
    uint32_t dwMIDIUnityNote;
    uint32_t dwMIDIPitchFraction;
    uint32_t dwSMPTEFormat;
    uint32_t dwSMPTEOffset;
    uint32_t cSampleLoops;
    uint32_t cbSamplerData;
    uint32_t dwIdentifier;
    uint32_t dwType;
    uint32_t dwStart;
    uint32_t dwEnd;
    uint32_t dwFraction;
    uint32_t dwPlayCount;
};

// Whether a format chunk of this size holds a format XAudio2 can play.
inline bool Unknown_IsValidFormat(const uint8_t* apBuffer, uint32_t auiSize)
{
    bool bValid = auiSize >= 14;
    if (bValid) {
        switch (*reinterpret_cast<const uint16_t*>(apBuffer)) {
        case WAVE_FORMAT_PCM:
            bValid = auiSize >= 16;
            break;
        case WAVE_FORMAT_WMAUDIO2:
            bValid = auiSize != 40;
            break;
        case WAVE_FORMAT_XMA2:
            bValid = auiSize == kUnknown_FormatSize;
            break;
        case WAVE_FORMAT_EXTENSIBLE:
            bValid = auiSize >= 40;
            break;
        default:
            bValid = false;
            break;
        }
    }
    return bValid;
}

// Reads one chunk of a RIFF sound file into the results.  False when the chunk is malformed.
// src: PC_PDB_2019 0x141b03500
bool ParseChunk(RiffChunkHeader& arChunkHdr, uint8_t* apBuffer, uint32_t auiBufSize, uint32_t auiCurrFilePos, RiffFile::RiffMetaData& arResults)
{
    bool bResult = true;
    switch (arChunkHdr.uiID) {
    case RIFF_CHUNK_CUE: {
        const Unknown_CueChunk* pCues = reinterpret_cast<const Unknown_CueChunk*>(apBuffer);
        uint32_t uiCount = pCues->dwCuePoints;
        if (uiCount) {
            Unknown_Array<uint32_t>& rCuePoints = arResults.CuePointsA;
            rCuePoints.SetAllocSize(uiCount);
            uint32_t uiPrevious = 0;
            bool bAscending = true;
            const Unknown_CuePoint* pPoint = pCues->Points;
            for (uint32_t i = 0; bAscending && i < pCues->dwCuePoints; ++i, ++pPoint) {
                uint32_t uiOffset = pPoint->dwSampleOffset;
                bAscending = uiOffset > uiPrevious;
                if (bAscending) {
                    Unknown_Functor functor;
                    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                    functor.allocator = &rCuePoints.allocator;
                    uint32_t index = rCuePoints.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), rCuePoints.allocator.capacity, sizeof(uint32_t));
                    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                    if (index != 0xffffffff) {
                        uint32_t* slot = static_cast<uint32_t*>(rCuePoints.allocator.data) + index;
                        if (slot) {
                            *slot = uiOffset;
                        }
                    }
                    uiPrevious = uiOffset;
                }
            }
        }
        break;
    }
    case RIFF_CHUNK_FMT: {
        uint32_t uiSize = arChunkHdr.uiSize;
        bResult = Unknown_IsValidFormat(apBuffer, uiSize);
        if (bResult) {
            uint32_t uiCopySize = kUnknown_FormatSize;
            memcpy_s(&arResults.rFormatData, kUnknown_FormatSize, apBuffer, uiSize < uiCopySize ? uiSize : uiCopySize);
            int iRemaining = static_cast<int>(kUnknown_FormatSize - arChunkHdr.uiSize);
            if (iRemaining > 0) {
                memset(reinterpret_cast<uint8_t*>(&arResults.rFormatData) + arChunkHdr.uiSize, 0, iRemaining);
            }
            arResults.uiFlags |= RiffFile::RiffMetaData::FLAG_HAS_FORMAT;
        }
        break;
    }
    case RIFF_CHUNK_DATA:
        bResult = (arResults.uiFlags >> 2) & 1;
        if (bResult) {
            arResults.uiDataIndex = auiCurrFilePos;
            arResults.uiDataSize = arChunkHdr.uiSize;
        }
        break;
    case RIFF_CHUNK_SMPL: {
        const Unknown_SamplerChunk* pSampler = reinterpret_cast<const Unknown_SamplerChunk*>(apBuffer);
        if (pSampler->cSampleLoops > 0) {
            arResults.uiPCMLoopBegin = pSampler->dwStart;
            arResults.uiPCMLoopEnd = pSampler->dwEnd;
            arResults.uiFlags |= RiffFile::RiffMetaData::FLAG_HAS_LOOP;
        }
        break;
    }
    case RIFF_CHUNK_DPDS:
        bResult = arChunkHdr.uiSize <= auiBufSize;
        if (bResult) {
            bResult = arResults.uiDataSize == 0;
            if (bResult) {
                arResults.uiDPDSIndex = auiCurrFilePos;
                arResults.uiDPDSPackets = arChunkHdr.uiSize >> 2;
            }
        }
        break;
    }
    return bResult;
}

}
}   // namespace ns_ParseChunk
