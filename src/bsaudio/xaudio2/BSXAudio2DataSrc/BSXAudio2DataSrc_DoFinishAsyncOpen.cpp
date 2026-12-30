#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include <string.h>

void* operator new[](size_t auiSize);

enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

namespace BSResource
{
    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual int DoOpen() = 0;
        virtual void DoClose() = 0;

        // Game copy: 0x14002e780.
        void Close()
        {
            long lOld;
            do
            {
                lOld = flags;
            } while (_InterlockedCompareExchange(&flags, lOld & ~0xE, lOld) != lOld);
            DoClose();
        }

        void IncRef()
        {
            long observed = flags;
            long previous;
            do {
                previous = observed;
                observed = _InterlockedCompareExchange(&flags, previous + 0x1000, previous);
            } while (observed != previous);
        }

        unsigned long DecRef()
        {
            long observed = flags;
            long previous, next;
            do {
                previous = observed;
                next = previous - 0x1000;
                observed = _InterlockedCompareExchange(&flags, next, previous);
            } while (observed != previous);
            return next & 0xfffff000;
        }

        uint32_t uiTotalSize;
        long flags;
    };

    class Stream : public StreamBase {};

    namespace AsyncStream
    {
        // Field names are guesses from their use here.
        struct PacketAlignedBuffer
        {
            uint64_t uiUnknown00;   // meaning unknown
            uint64_t uiUnknown08;   // meaning unknown
            uint8_t* pBuffer;
            uint32_t uiDataSize;
            uint32_t uiBufferSize;
            uint8_t* pData;
        };
    }
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    // Game copy for Stream: 0x1401b66d0.
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (apPtr != pPtr)
        {
            T* pOld = pPtr;
            if (apPtr)
                apPtr->IncRef();
            pPtr = apPtr;
            if (pOld && !pOld->DecRef())
                delete pOld;
        }
        return *this;
    }

    T* pPtr;
};

namespace RiffFile
{
    // Field names are guesses (audio format header order).
    struct XAudio2CompatibleFormat
    {
        uint16_t usFormatTag;
        uint16_t usChannels;
        uint32_t uiSamplesPerSec;
        uint32_t uiAvgBytesPerSec;
        uint16_t usBlockAlign;
        uint16_t usBitsPerSample;
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiUnknown30;   // meaning unknown
    };

    // Field names past the format reference are guesses from their use here.
    struct RiffMetaData
    {
        XAudio2CompatibleFormat& rFormat;
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint32_t uiDataOffset;
        uint32_t uiDataSize;
        uint32_t uiDPDSOffset;
        uint32_t uiDPDSCount;
        uint64_t uiUnknown30;   // meaning unknown
        uint32_t bValid : 1;   // guessed name
    };
}

class BSAudioDataSrcBase
{
public:
    virtual ~BSAudioDataSrcBase();

    uint32_t uiUnknown08;   // meaning unknown
    uint32_t uiUnknownFlags : 24;   // meaning unknown
    uint32_t bReleaseStream : 1;    // guessed name
    uint32_t bAlignToBlock : 1;     // guessed name
    uint32_t uiUnknownFlags2 : 6;   // meaning unknown
    BSTSmartPointer<BSResource::Stream> spStream;
    uint64_t uiUnknown18;   // meaning unknown
};

template <class T>
class BSAudioDataSrc : public BSAudioDataSrcBase
{
};

class BSXAudio2DataSrc : public BSAudioDataSrc<BSXAudio2DataSrc>
{
public:
    struct XAud2SoundBuffer
    {
        uint32_t uiBytes;     // guessed name
        uint8_t* pData;  // guessed name
    };
    enum AsyncOpenState
    {
    };

    bool DoFinishAsyncOpen();

    RiffFile::XAudio2CompatibleFormat XA2Format;
    RiffFile::RiffMetaData RiffData;
    BSResource::AsyncStream::PacketAlignedBuffer AsyncBuffer;
    unsigned int* pDPDSArray;
    XAud2SoundBuffer LeadBuff;
    AsyncOpenState eAsyncState;
};

template <class T> inline T Min(T a, T b) { return a < b ? a : b; }

// src: PC_PDB_2019 0x141af69c0
bool BSXAudio2DataSrc::DoFinishAsyncOpen()
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(48), false, 0, 0);
    bool result = RiffData.bValid;
    if (result)
    {
        uint8_t* pData = AsyncBuffer.pData;
        if (0x161 == XA2Format.usFormatTag)
        {
            uint32_t count = RiffData.uiDPDSCount;
            if (count && XA2Format.usBlockAlign && RiffData.uiDataSize / XA2Format.usBlockAlign == count)
            {
                result = true;
                pDPDSArray = new unsigned int[count];
                memcpy_s(pDPDSArray, RiffData.uiDPDSCount * sizeof(unsigned int), pData + RiffData.uiDPDSOffset,
                         RiffData.uiDPDSCount * sizeof(unsigned int));
            }
            else
            {
                result = false;
            }
        }
        if (result)
        {
            uint32_t bytes = Min(RiffData.uiDataSize, AsyncBuffer.uiDataSize - RiffData.uiDataOffset);
            memmove_s(AsyncBuffer.pBuffer, AsyncBuffer.uiBufferSize, pData + RiffData.uiDataOffset, bytes);
            LeadBuff.uiBytes = bytes;
            bool bAlign = bAlignToBlock;
            if (bAlign)
                LeadBuff.uiBytes = bytes - bytes % (XA2Format.usBlockAlign * 3);
            LeadBuff.pData = AsyncBuffer.pBuffer;
        }
    }
    if (bReleaseStream)
    {
        spStream->Close();
        spStream = 0;
    }
    return result;
}
