// Functions of bsaudio/xaudio2/BSXAudio2DataSrc in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "BSScrapArray.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "types/BSAudioDataSrcBase.h"
#include "types/tWAVEFORMATEX.h"
#include "types/_GUID.h"
#include "types/WAVEFORMATEXTENSIBLE.h"
#include "types/XMA2WAVEFORMATEX.h"
#include "types/BSAudioInit.h"
#include "types/BSAudioManager.h"
#include "enums/BSResource.h"

// @f4 0x141af5810  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:719
namespace ns_BSXAudio2DataSrc_ReleaseStreamPacket {
// src: PC_PDB_2019 0x141af5810 (the function name and its parameter)


// src: PDB 1.10.155 (the intrusive ref-count policy struct)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (class template, member pPtr, the size, 0x8)
template <class T0, class AllocT>
class BSTSmartPointer
{
public:
    T0* pPtr;
};

class BSXAudio2DataSrc;


// src: PDB 1.10.155 (class template, bases, methods and their parameters; the size)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;

    unsigned int QAllocSize() const { return uiAllocSize; }
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
};

template <int I0>
class BSTSmallArrayHeapAllocator;

// src: PDB 1.10.155 (class template specialization, the extended-buffer union, QAllocSize and QBuffer, the size, 0x28)
template <>
class BSTSmallArrayHeapAllocator<32>
{
public:
    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[40];
    } ExtendedBuffer;

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
};

// src: PDB 1.10.155 (class template, bases, QAllocSize, AddUninitialized, operator[] and Add with their parameters)
template <class T0, class AllocT>
class BSTArray : public AllocT, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return AllocT::QAllocSize(); }
    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctor<AllocT> functor(this);
        return BSTArrayBase::AddUninitialized(functor, QAllocSize(), sizeof(T0));
    }
    T0& operator[](unsigned int uiIndex) { return static_cast<T0*>(AllocT::QBuffer())[uiIndex]; }
    unsigned int Add(const T0& aItem)
    {
        unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (&(*this)[uiIndex]) T0(aItem);
        return uiIndex;
    }
};

// src: PDB 1.10.155 (the memory contexts this function sets, with their literal values)
enum MEM_CONTEXT
{
    MC_AUDIO_VOICE = 0x30,
    MC_AUDIO_MUSIC = 0x31
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};


namespace BSResource
{
    // src: PDB 1.10.155 (base class, members uiFile, uiExt and uiDir, the size, 0xc)
    struct ID
    {
        unsigned int uiFile;
        unsigned int uiExt;
        unsigned int uiDir;
    };

    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1,
        EC_INVALID_PATH = 2,
        EC_FILE_ERROR = 3,
        EC_INVALID_TYPE = 4,
        EC_MEMORY_ERROR = 5,
        EC_BUSY = 6,
        EC_INVALID_PARAM = 7,
        EC_UNSUPPORTED = 8
    };

    class StreamBase;
    class AsyncStream;
}

namespace BSExternalAudioIO
{
    // src: PDB 1.10.155 (base class, members at their offsets, the size, 0x18)
    struct ExternalLoad : public BSIntrusiveRefCounted
    {
        unsigned int uiBufferSize;
        unsigned int uiSourceSize;
        unsigned int uiStreamOffset;
        void* pBuffer;
    };
}


template <class T0, int I1>
class BSTSmallArray;

// src: PDB 1.10.155 (class template, base class, the static platform extensions, members spAsyncStream and pExtPayload, the size, 0x20)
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





namespace RiffFile
{
    // src: PDB 1.10.155 (union of the two format types, the size, 0x34)
    union XAudio2CompatibleFormat
    {
        WAVEFORMATEXTENSIBLE WavFmt;
        XMA2WAVEFORMATEX XMA2Fmt;
    };

    // src: PDB 1.10.155 (members at their offsets, the flag helpers, the size, 0x40)
    struct RiffMetaData
    {
        RiffMetaData(const RiffMetaData&);
        RiffMetaData(XAudio2CompatibleFormat& arFormatData);
        RiffMetaData& operator=(const RiffMetaData&);

        bool QValid() const;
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

}

// src: PDB 1.10.155 (base class, virtual slots 1 to 3, the nested buffer and packet types, members at their offsets, the size, 0xe0)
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

    struct StreamPacket : public BSIntrusiveRefCounted
    {
        unsigned int uiPlaybackBufferUtilization;
        unsigned int uiDataOffset;
        unsigned int uiFlags;
        unsigned int uiReleasesQueued;
        unsigned int uiSubmitOrdinal;
        unsigned int pDPDSPackets[70];
        unsigned char pPlaybackBuffer[65536];
        unsigned char unknown10130[0x28];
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

    static void ReleaseStreamPacket(StreamPacket* apPacket);

    RiffFile::XAudio2CompatibleFormat XA2Format;
    RiffFile::RiffMetaData RiffData;
    unsigned char unknown098[0x28];
    unsigned int* pDPDSArray;
    XAud2SoundBuffer LeadBuff;
    AsyncOpenState eAsyncState;
};

extern BSSpinLock PacketLock;  // (anonymous namespace)::PacketLock (src: PDB 1.10.155; no map name)
extern BSTArray<BSXAudio2DataSrc::StreamPacket*, BSTSmallArrayHeapAllocator<32> > PacketPool;  // (anonymous namespace)::PacketPool, a BSTSmallArray<StreamPacket*, 4> in the PDB, read through its array base (src: PDB 1.10.155; no map name)

// src: PC_PDB_2019 0x141af5810
void BSXAudio2DataSrc::ReleaseStreamPacket(StreamPacket* apPacket)
{
    AutoMemContext memContext(MC_AUDIO_MUSIC, false, __FILE__, __LINE__);
    BSAutoLock<BSSpinLock> lock(&PacketLock);

    if (PacketPool.size >= 8)
    {
        if (apPacket)
            MemoryManager::Instance().Deallocate(apPacket, false);
    }
    else
    {
        PacketPool.Add(apPacket);
    }
}
}   // namespace ns_BSXAudio2DataSrc_ReleaseStreamPacket

// @f4 0x141af5f40  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:144
namespace ns_BSXAudio2DataSrc_DoQueuedSyncOpen {
// The memory context of the calling thread: allocations are tagged with it.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class MemoryManager {
public:
    // A scratch allocation that lives as long as the object.
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(uint64_t auiSize, uint64_t auiAlignment);
        ~AutoScrapBuffer();

        void* GetPtr() const { return pData; }

        void* pData;
    };
};

namespace BSContainer {
    enum ForEachResult {
        Continue = 0,
        Stop = 1
    };
}

namespace BSResource {
    enum ErrorCode {
        RC_OK = 0
    };

    enum SeekMode {
        SEEK_BEGIN = 0
    };

    struct FileID {
        uint32_t uiFile;
        uint32_t uiExt;
    };

    struct ID : FileID {
        uint32_t uiDir;
    };

    class AsyncStream;

    // A stream: its state bits sit in the low bits of the flags word, the reference count in the top 20 bits.
    class StreamBase {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;
        virtual void DoClose() = 0;

        void SetFlags(uint32_t auiFlags)
        {
            long previous;
            do {
                previous = iFlags;
            } while (_InterlockedCompareExchange(&iFlags, previous | auiFlags, previous) != previous);
        }

        void ClearFlags(uint32_t auiFlags)
        {
            long previous;
            do {
                previous = iFlags;
            } while (_InterlockedCompareExchange(&iFlags, previous & ~auiFlags, previous) != previous);
        }

        bool IsWritable() const { return (iFlags & 1) != 0; }

        void DecRef()
        {
            long current = iFlags;
            long previous;
            long replacement;
            do {
                previous = current;
                replacement = previous - 0x1000;
                current = _InterlockedCompareExchange(&iFlags, replacement, previous);
            } while (current != previous);
            if ((replacement & 0xfffff000) == 0)
                delete this;
        }

        uint32_t uiTotalSize;   // 08
        long iFlags;            // 0c
    };

    template <class T>
    class BSTSmartPointer {
    public:
        BSTSmartPointer() : pObject(0) {}
        ~BSTSmartPointer()
        {
            if (pObject)
                pObject->DecRef();
        }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    class Stream : public StreamBase {
    public:
        virtual void Unk18();
        virtual void Unk20();
        virtual void Unk28();
        virtual ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& arRead) const;
        virtual void Unk38();
        virtual void Unk40();
        virtual ErrorCode DoSeek(uint64_t auiOffset, SeekMode aeMode, uint64_t& arPos) const;
        virtual void Unk50();
        virtual void Unk58();
        virtual void Unk60();
        virtual void Unk68();
        virtual void Unk70();
        virtual void Unk78();
        virtual ErrorCode DoCreateAsync(BSTSmartPointer<AsyncStream>& arStream) const;

        __forceinline ErrorCode Open()
        {
            SetFlags(0xe);
            return DoOpen();
        }

        __forceinline void Close()
        {
            ClearFlags(0xe);
            DoClose();
        }
    };

    class AsyncStream : public StreamBase {
    public:
        __forceinline ErrorCode Open()
        {
            SetFlags(8);
            return DoOpen();
        }
    };
}

namespace RiffFile {
    struct XAudio2CompatibleFormat {
        uint16_t wFormatTag;        // 00
        uint16_t nChannels;         // 02
        uint32_t nSamplesPerSec;    // 04
        uint32_t nAvgBytesPerSec;   // 08
        uint16_t nBlockAlign;       // 0c
        uint16_t wBitsPerSample;    // 0e
        uint8_t pad10[0x28];
    };

    struct RiffMetaData {
        uint8_t pad00[0x20];
        uint32_t uiDataOffset;      // 20
        uint32_t uiDataSize;        // 24
        uint32_t uiDPDSOffset;      // 28
        uint32_t uiDPDSCount;       // 2c
        uint8_t pad30[8];
        uint8_t ucFlags;            // 38
        uint8_t pad39[7];
    };

    void ScanRiff(void* apData, uint32_t auiSize, uint32_t auiOffset, RiffMetaData& arData, uint32_t& arParsed);
    uint32_t QRiffChunkHeaderSize();
}

template <uint32_t N>
class BSTSmallArrayHeapAllocator {};

template <class T, class Allocator>
class BSTArray {
public:
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const;
};

class BSAudioManager {
public:
    uint8_t pad00[0x1f0];
    uint32_t uiStreamingThreshold;   // 1f0
};

BSAudioManager* BSAudioManager_QInstance();

class BSXAudio2DataSrc;

template <class T>
class BSAudioDataSrc {
public:
    // Finds the stream of a queued file.
    class SyncStreamFinder {
    public:
        SyncStreamFinder(const BSResource::ID& arID, BSResource::BSTSmartPointer<BSResource::Stream>& arStream)
            : eResult(BSResource::ErrorCode(1)), pID(&arID), pStream(&arStream) {}

        BSResource::ErrorCode eResult;
        const BSResource::ID* pID;
        BSResource::BSTSmartPointer<BSResource::Stream>* pStream;
        uint32_t uiExt;
    };

    bool GetStreaming() const { return (iFlags >> 25) & 1; }

    uint8_t pad00[0xc];
    uint32_t iFlags;                                                    // 0c
    BSResource::BSTSmartPointer<BSResource::AsyncStream> spAsyncStream;  // 10
    uint8_t pad18[8];
};

extern BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36> > BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA;
extern uint32_t BSXAudio2DataSrc_MusExt_AudID_uiExt;
extern uint32_t BSXAudio2DataSrc_WavExt_AudID_uiExt;

class BSXAudio2DataSrc : public BSAudioDataSrc<BSXAudio2DataSrc> {
public:
    struct XAud2SoundBuffer {
        uint32_t uiSize;
        void* pData;
    };

    bool DoQueuedSyncOpen(const BSResource::ID& arFileID);

    RiffFile::XAudio2CompatibleFormat XA2Format;   // 20
    RiffFile::RiffMetaData RiffData;               // 58
    uint8_t AsyncBuffer[0x28];                     // 98
    uint32_t* pDPDSArray;                          // c0
    XAud2SoundBuffer LeadBuff;                     // c8
    uint32_t eAsyncState;                          // d8
};

// Opens a queued sound file synchronously: reads its head, parses the RIFF chunks (and the tail chunks after the
// data), and keeps the decode table and the lead buffer.
// src: PC_PDB_2019 0x141af5f40
bool BSXAudio2DataSrc::DoQueuedSyncOpen(const BSResource::ID& arFileID)
{
    MemoryContextScope context(0x30);
    bool bResult = true;
    BSResource::BSTSmartPointer<BSResource::Stream> spstream;
    SyncStreamFinder finder(arFileID, spstream);
    BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA.ForEach(finder);
    if (finder.eResult == BSResource::RC_OK && *finder.pStream) {
        if (spstream->Open() == BSResource::RC_OK) {
            uint32_t uiSize = spstream->uiTotalSize;
            if (uiSize > BSAudioManager_QInstance()->uiStreamingThreshold) {
                if (finder.uiExt == BSXAudio2DataSrc_MusExt_AudID_uiExt || finder.uiExt == BSXAudio2DataSrc_WavExt_AudID_uiExt) {
                    uint32_t uiMax = finder.uiExt == BSXAudio2DataSrc_MusExt_AudID_uiExt ? uiSize / 2500 + 0x30080 : 0x30000;
                    if (uiMax < uiSize)
                        uiSize = uiMax;
                }
            }
            if (uiSize < spstream->uiTotalSize) {
                if (spstream->DoCreateAsync(spAsyncStream) == BSResource::RC_OK && spAsyncStream->Open() == BSResource::RC_OK) {
                    iFlags &= ~0x1000000;
                    iFlags |= 0x2000000;
                }
            } else {
                iFlags &= ~0x2000000;
                iFlags |= 0x1000000;
            }

            MemoryManager::AutoScrapBuffer buffer(uiSize, 8);
            uint64_t uiread = 0;
            if (!spstream->IsWritable() && spstream->DoRead(buffer.GetPtr(), uiSize, uiread) == BSResource::RC_OK && uiread == uiSize) {
                char* pData = (char*)buffer.GetPtr();
                if (*(uint32_t*)pData == 0x455a5546 || *(uint32_t*)pData == 0x46555a45) {
                    uint32_t uiSkip = ((uint32_t*)pData)[2] + 12;
                    pData += uiSkip;
                    uiSize -= uiSkip;
                }
                uint32_t uibytesParsed = 0;
                RiffFile::ScanRiff(pData, uiSize, 0, RiffData, uibytesParsed);
                uint32_t uiTail = (RiffData.ucFlags & 1) ? spstream->uiTotalSize - uibytesParsed : 0;
                if (uiTail > RiffFile::QRiffChunkHeaderSize()) {
                    {
                        MemoryManager::AutoScrapBuffer tailBuffer(uiTail, 8);
                        uint64_t ulout = 0;
                        if (spstream->DoSeek(uibytesParsed, BSResource::SEEK_BEGIN, ulout) == BSResource::RC_OK && ulout == uibytesParsed
                            && !spstream->IsWritable() && spstream->DoRead(tailBuffer.GetPtr(), uiTail, ulout) == BSResource::RC_OK
                            && ulout == uiTail) {
                            uint32_t uitailBytesParsed = 0;
                            RiffFile::ScanRiff(tailBuffer.GetPtr(), uiTail, uibytesParsed, RiffData, uitailBytesParsed);
                        }
                    }
                    bResult = true;
                }
                spstream->Close();
                if (RiffData.ucFlags & 1) {
                    if (0x161 == XA2Format.wFormatTag) {
                        uint32_t uiCount = RiffData.uiDPDSCount;
                        if (!uiCount || !XA2Format.nBlockAlign || RiffData.uiDataSize / XA2Format.nBlockAlign != uiCount) {
                            bResult = false;
                            goto done;
                        }
                        bResult = true;
                        pDPDSArray = new uint32_t[uiCount];
                        memcpy_s(pDPDSArray, RiffData.uiDPDSCount * sizeof(uint32_t), pData + RiffData.uiDPDSOffset, RiffData.uiDPDSCount * sizeof(uint32_t));
                    }
                    uiSize -= RiffData.uiDataOffset;
                    if (RiffData.uiDataSize < uiSize)
                        uiSize = RiffData.uiDataSize;
                    if (GetStreaming())
                        uiSize -= uiSize % (XA2Format.nBlockAlign * 3);
                    LeadBuff.uiSize = uiSize;
                    LeadBuff.pData = new char[uiSize];
                    memcpy_s(LeadBuff.pData, uiSize, pData + RiffData.uiDataOffset, uiSize);
                }
            } else {
                spstream->Close();
            }
done:;
        }
    }
    return (RiffData.ucFlags & 1) && bResult;
}
}   // namespace ns_BSXAudio2DataSrc_DoQueuedSyncOpen

// @f4 0x141af63c0  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:264
namespace ns_BSXAudio2DataSrc_DoStartAsyncOpen {
// src: PC_PDB_2019 0x141af63c0

extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

namespace BSContainer
{
enum ForEachResult
{
    kContinue = 0,
    kStop = 1
};
}

// src: PC_PDB_2019 (template class BSTSmartPointer; the intrusive policy keeps the count in the object)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSResource
{
// src: PC_PDB_2019 (structure BSResource::FileID, 8 bytes)
struct FileID
{
    uint32_t uiFile;   // 00
    uint32_t uiExt;    // 04
};

// src: PC_PDB_2019 (structure BSResource::ID, 12 bytes)
struct ID : public FileID
{
    uint32_t uiDir;    // 08
};

struct Info;

// src: PDB 1.10.155 (class BSResource::AsyncStream: virtual functions, uiTotalSize, uiFlags, uiMinPacketSize)
class AsyncStream
{
public:
    // src: PC_PDB_2019 (class BSResource::AsyncStream::PacketAlignedBuffer, 0x28 bytes); field names reasoned
    class PacketAlignedBuffer
    {
    public:
        PacketAlignedBuffer(void* apBuffer, uint32_t auiSize) : uiStart(0), uiBufferSize(auiSize), pBuffer(apBuffer), uiRead(0), pCurrent(apBuffer) {}

        uint64_t uiStart;        // 00
        uint32_t uiBufferSize;   // 08
        void* pBuffer;           // 10
        uint64_t uiRead;         // 18
        void* pCurrent;          // 20
    };

    virtual ~AsyncStream();
    virtual int DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey();
    virtual int DoGetInfo(Info* apInfo);
    virtual void DoClone(BSTSmartPointer<AsyncStream>& arspStream);
    virtual int DoStartRead(void* apBuffer, uint64_t auiOffset, uint64_t auiSize);
    virtual int DoStartPacketAlignedBufferedRead(PacketAlignedBuffer* apBuffer, uint64_t auiSize, uint64_t auiOffset);

    uint32_t uiTotalSize;       // 08
    uint32_t uiFlags;           // 0C
    uint32_t uiMinPacketSize;   // 10
};
}

// The small-array storage: capacity at +0, then the heap pointer or the local buffer.
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity;
    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const;   // out of line
};



// src: PC_PDB_2019 BSAudioManager::QPlatformInstance (no map name)
BSAudioManager* BSAudioManager_QInstance();

template <class T>
class BSAudioDataSrc
{
public:
    // src: PDB 1.10.155 (finder fields)
    class AsyncStreamFinder
    {
    public:
        int ErrCode;                                         // 00
        const BSResource::ID* rName;                         // 08
        BSTSmartPointer<BSResource::AsyncStream>* rspStream;   // 10
        uint32_t uiFoundExt;                                 // 18
    };

    unsigned char Unknown00[0x10];                           // 00 (layout not in the PDB data at hand)
    BSTSmartPointer<BSResource::AsyncStream> spAsyncStream;  // 10
    unsigned char Unknown18[0x8];                            // 18
};

// the audio file extensions searched for a stream (no map name)
extern BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36> > BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA;
extern uint32_t BSXAudio2DataSrc_WavExt_AudID_uiExt;   // WavExt.AudID.uiExt (no map name)
extern uint32_t BSXAudio2DataSrc_MusExt_AudID_uiExt;   // MusExt.AudID.uiExt (no map name)

class BSXAudio2DataSrc : public BSAudioDataSrc<BSXAudio2DataSrc>
{
public:
    // enumerators not in the PDB data at hand; 1 is set once the first read has started
    enum AsyncOpenState
    {
    };

    bool DoStartAsyncOpen(const BSResource::ID& arFileID);

    unsigned char XA2Format[0x38];                           // 20 RiffFile::XAudio2CompatibleFormat
    unsigned char RiffData[0x40];                            // 58 RiffFile::RiffMetaData
    BSResource::AsyncStream::PacketAlignedBuffer AsyncBuffer;   // 98
    uint32_t* pDPDSArray;                                    // C0
    unsigned char LeadBuff[0x10];                            // C8 BSXAudio2DataSrc::XAud2SoundBuffer
    AsyncOpenState eAsyncState;                              // D8
};

// src: PC_PDB_2019 0x141af63c0
bool BSXAudio2DataSrc::DoStartAsyncOpen(const BSResource::ID& arFileID)
{
    AsyncStreamFinder finder;
    MemoryContextScope kContext(0x30);
    bool bResult = false;

    finder.rName = &arFileID;
    finder.ErrCode = ::BSResource::EC_NOT_EXIST;
    finder.rspStream = &spAsyncStream;
    BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA.ForEach(finder);

    if (finder.ErrCode == ::BSResource::EC_NONE && finder.rspStream->pPtr != 0)
    {
        BSResource::AsyncStream* pStream = spAsyncStream.pPtr;
        long iPrevious;
        do
        {
            iPrevious = static_cast<long>(pStream->uiFlags);
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&pStream->uiFlags), iPrevious | 8, iPrevious) != iPrevious);

        if (pStream->DoOpen() == 0)
        {
            uint32_t uiSize = spAsyncStream->uiTotalSize;
            if (uiSize > BSAudioManager_QInstance()->InitSettings.uiStreamingThreshold)
            {
                if (finder.uiFoundExt == BSXAudio2DataSrc_MusExt_AudID_uiExt || finder.uiFoundExt == BSXAudio2DataSrc_WavExt_AudID_uiExt)
                {
                    const uint32_t uiCap = finder.uiFoundExt == BSXAudio2DataSrc_MusExt_AudID_uiExt ? uiSize / 2500 + 0x30080 : 0x30000;
                    if (uiCap < uiSize)
                        uiSize = uiCap;
                }
            }

            const uint32_t uiBufferSize = uiSize + 2 * spAsyncStream->uiMinPacketSize - uiSize % spAsyncStream->uiMinPacketSize;
            AsyncBuffer.uiBufferSize = uiBufferSize;
            const uint64_t uiAllocSize = uiBufferSize;   // Q14: a 64-bit copy of the size for Allocate's 64-bit parameter; passing the 32-bit value directly widens it late (other registers)
            AsyncBuffer.pBuffer = MemoryManager::Instance().Allocate(uiAllocSize, 0, false);

            BSResource::AsyncStream* pReadStream = spAsyncStream.pPtr;
            int iError;
            if (pReadStream->uiFlags & 1)
                iError = 8;
            else
                iError = pReadStream->DoStartPacketAlignedBufferedRead(&AsyncBuffer, uiSize, 0);

            eAsyncState = static_cast<AsyncOpenState>(1);
            bResult = iError == 0;
        }
    }
    return bResult;
}
}   // namespace ns_BSXAudio2DataSrc_DoStartAsyncOpen

// @f4 0x141af6570  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:296
namespace ns_BSXAudio2DataSrc_DoTestAsyncOpenReady {
class BSXAudio2DataSrc;
extern void* operator_new(size_t);
extern void* ourMalloc(size_t);
extern void ourFree_BGSProcedureRange(void*);
extern void operator_delete_BGSAIWorldLocation(void*);
extern unsigned RiffFile_QRiffChunkHeaderSize();
extern void BSCRC32_GenerateCRC_uint64(unsigned&, unsigned __int64, unsigned);

namespace BSResource {
class AsyncStream {
  public:
    struct PacketAlignedBuffer {
        unsigned __int64 resultOffset;
        unsigned bufferSize;
        void* packetBuffer;
        unsigned dataRequestSize, dataSize;
        void* dataStart;
        // A failed allocation skips construction and yields a null buffer.
        static void* operator new(size_t size) throw() { return operator_new(size); }
        __forceinline explicit PacketAlignedBuffer(unsigned bytes) {
            void* buffer = ourMalloc(bytes);
            resultOffset = 0;
            bufferSize = bytes;
            packetBuffer = buffer;
            dataStart = buffer;
            dataRequestSize = dataSize = 0;
        }
    };
    int startRead(PacketAlignedBuffer* buffer, unsigned __int64 size, unsigned __int64 offset) {
        return (flags & 1) ? 1 : methods->startRead(this, buffer, size, offset);
    }
    struct Methods {
        void* streamMethods[7];
        int (*startRead)(AsyncStream*, PacketAlignedBuffer*, unsigned __int64, unsigned __int64);
        void* writeMethods[3];
        int (*wait)(AsyncStream*, unsigned __int64&, bool);
    }* methods;
    unsigned totalSize, flags, minPacketSize;
};
}
typedef BSResource::AsyncStream::PacketAlignedBuffer PacketBuffer;
namespace RiffFile {
struct XAudio2CompatibleFormat {
    char format[56];
};
struct RiffMetaData {
    XAudio2CompatibleFormat* rFormatData;
    char CuePointsA[24];
    unsigned uiDataIndex, uiDataSize, uiDPDSIndex, uiDPDSPackets;
    unsigned uiPCMLoopBegin, uiPCMLoopEnd, uiFlags;
    bool valid() const { return (uiFlags & 1) != 0; }
    void invalidate() { uiFlags &= ~1u; }
};
}
// The results argument points to the embedded metadata.
extern void RiffFile_ScanRiff(void*, unsigned, unsigned, RiffFile::RiffMetaData&, unsigned&);

struct AudioPacketMap {
    struct Entry {
        const BSXAudio2DataSrc* key;
        PacketBuffer* buffer;
        Entry* next;
    };
    unsigned reserved, capacity, freeCount, freeIndex;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
    __forceinline bool get(const BSXAudio2DataSrc* key, PacketBuffer*& out) const {
        unsigned hash;
        BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(key), 0);
        Entry* found = 0;
        if (entries) {
            Entry* e = entries + (static_cast<size_t>(hash) & (capacity - 1));
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        bool present = found != 0;
        if (present)
            out = found->buffer;
        return present;
    }
    __forceinline void remove(const BSXAudio2DataSrc* key) {
        unsigned hash;
        BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(key), 0);
        if (!entries)
            return;
        Entry* e = entries + (static_cast<size_t>(hash) & (capacity - 1));
        if (!e->next)
            return;
        Entry* prev = 0;
        do {
            if (e->key == key) {
                Entry* next = e->next;
                if (next == sentinel) {
                    if (prev)
                        prev->next = sentinel;
                    e->next = 0;
                } else {
                    e->next = 0;
                    memcpy_s(e, sizeof(Entry), next, sizeof(Entry));
                    next->next = 0;
                }
                ++freeCount;
                return;
            }
            prev = e;
            e = e->next;
        } while (e != sentinel);
    }
};
extern AudioPacketMap TailReadMap_at_8;
extern BSSpinLock TailReadMapLock;
// The growth call receives the same map as insertion.
extern void BSTScatterTableBase_Rehash_BSXAudio2DataSrc(AudioPacketMap*);
struct PreviousValueHandler {};

static inline void initializeEntry(AudioPacketMap::Entry* entry, const BSXAudio2DataSrc* const& key,
                                   PacketBuffer* const& value, AudioPacketMap::Entry* next) {
    entry->key = key;
    entry->buffer = value;
    entry->next = next;
}

// The table and returned slot both point to packet entries.
extern AudioPacketMap::Entry* BSTScatterTableKernel_GetNewEntry_BSXAudio2DataSrc(AudioPacketMap* self, AudioPacketMap::Entry* apTable);

// The map receiver precedes the entry table, hash and key. The value is passed by reference.
// @f4-second-body 0x141af8380
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc(AudioPacketMap* self, AudioPacketMap::Entry* apTable, unsigned auiHashValue,
                   const BSXAudio2DataSrc* const& aKey, PacketBuffer* const& aValue,
                   PreviousValueHandler& arPreviousValueHandler) {
    typedef AudioPacketMap::Entry Entry;
    bool inserted = false;
    if (apTable) {
        Entry* slot = apTable + (size_t(auiHashValue) & (self->capacity - 1));
        if (!slot->next) {
            initializeEntry(slot, aKey, aValue, self->sentinel);
            --self->freeCount;
            inserted = true;
        } else {
            Entry* current = slot;
            do {
                if (current->key == aKey) {
                    current->buffer = aValue;
                    inserted = true;
                    break;
                }
                current = current->next;
            } while (current != self->sentinel);
            if (!inserted) {
                Entry* spare = BSTScatterTableKernel_GetNewEntry_BSXAudio2DataSrc(self, apTable);
                if (spare) {
                    unsigned hash;
                    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(slot->key), 0);
                    Entry* home = apTable + (size_t(hash) & (self->capacity - 1));
                    if (slot == home) {
                        // The resident owns this bucket. Chain the new entry behind it.
                        initializeEntry(spare, aKey, aValue, slot->next);
                        slot->next = spare;
                    } else {
                        // Move the displaced resident and relink its chain before reusing the bucket.
                        while (home->next != slot)
                            home = home->next;
                        memcpy_s(spare, sizeof(Entry), slot, sizeof(Entry));
                        home->next = spare;
                        initializeEntry(slot, aKey, aValue, self->sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}

class BSXAudio2DataSrc {
    void* audioMethods;
    unsigned refCount, flags;
    BSResource::AsyncStream* spAsyncStream;
    void* pExtPayload;
    RiffFile::XAudio2CompatibleFormat XA2Format;
    RiffFile::RiffMetaData RiffData;
    PacketBuffer AsyncBuffer;
    unsigned* pDPDSArray;
    char LeadBuff[16];
    enum AsyncOpenState { Closed, ReadHead, ReadTail, Ready } eAsyncState;

  public:
    bool DoTestAsyncOpenReady();
};
struct FuzHeader {
    unsigned type, version, lipSize;
};

// src: PC_PDB_2019 0x141af6570
bool BSXAudio2DataSrc::DoTestAsyncOpenReady() {
    unsigned __int64 uiread;
    if (spAsyncStream && !spAsyncStream->methods->wait(spAsyncStream, uiread, false)) {
        switch (eAsyncState) {
        case ReadHead: {
            if (AsyncBuffer.dataRequestSize < spAsyncStream->totalSize) {
                flags &= ~(1u << 24);
                flags |= 1u << 25;
            } else {
                flags &= ~(1u << 25);
                flags |= 1u << 24;
            }
            FuzHeader* header = static_cast<FuzHeader*>(AsyncBuffer.dataStart);
            if (header->type == 0x455a5546 || header->type == 0x46555a45) {
                unsigned skip = header->lipSize + sizeof(FuzHeader);
                AsyncBuffer.dataStart = static_cast<char*>(AsyncBuffer.dataStart) + skip;
                AsyncBuffer.dataRequestSize -= skip;
            }
            eAsyncState = Ready;
            unsigned uibytesParsed = 0;
            RiffFile_ScanRiff(AsyncBuffer.dataStart, AsyncBuffer.dataRequestSize, 0, RiffData, uibytesParsed);
            unsigned tail = RiffData.valid() ? spAsyncStream->totalSize - uibytesParsed : 0;
            if (tail > RiffFile_QRiffChunkHeaderSize()) {
                unsigned packet = spAsyncStream->minPacketSize;
                unsigned size = (2 * packet - tail % packet) + tail;
                PacketBuffer* pbuf = new PacketBuffer(size);
                if (!spAsyncStream->startRead(pbuf, tail, uibytesParsed)) {
                    BSAutoLock<BSSpinLock> guard(TailReadMapLock);
                    const BSXAudio2DataSrc* const key = this;
                    unsigned hash;
                    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(key), 0);
                    const unsigned hashValue = hash;
                    PreviousValueHandler handler;
                    while (
                        !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSXAudio2DataSrc_BSResource_BSXAudio2DataSrc(&TailReadMap_at_8, TailReadMap_at_8.entries, hashValue, key, pbuf, handler))
                        BSTScatterTableBase_Rehash_BSXAudio2DataSrc(&TailReadMap_at_8);
                    eAsyncState = ReadTail;
                } else {
                    ourFree_BGSProcedureRange(pbuf->packetBuffer);
                    operator_delete_BGSAIWorldLocation(pbuf);
                    RiffData.invalidate();
                }
            }
            break;
        }
        case ReadTail: {
            BSAutoLock<BSSpinLock> guard(TailReadMapLock);
            PacketBuffer* pbuf;
            if (TailReadMap_at_8.get(this, pbuf)) {
                unsigned uitailBytesParsed;
                RiffFile_ScanRiff(pbuf->dataStart, pbuf->dataRequestSize,
                              spAsyncStream->totalSize - pbuf->dataRequestSize, RiffData, uitailBytesParsed);
                ourFree_BGSProcedureRange(pbuf->packetBuffer);
                operator_delete_BGSAIWorldLocation(pbuf);
                TailReadMap_at_8.remove(this);
            } else {
                RiffData.invalidate();
            }
            eAsyncState = Ready;
            break;
        }
        }
    }
    return eAsyncState == Ready;
}
}   // namespace ns_BSXAudio2DataSrc_DoTestAsyncOpenReady

// @f4 0x141af74a0  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:1024
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSXAudio2StreamState_GetActivePackets {
#define BSTARRAY_SPECIAL_MEMBERS

class ScrapHeap;


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (data)
            size = 0;
    }

    bool SetAllocSize(uint32_t auiCapacity)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), capacity, auiCapacity, sizeof(T));
    }

    bool Insert(uint32_t auiIndex, const T& arItem)
    {
        if (!InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), data, capacity, auiIndex, sizeof(T)))
            return false;
        new (static_cast<T*>(data) + auiIndex) T(arItem);
        return true;
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class BSXAudio2DataSrc {
public:
    struct StreamPacket {
        uint32_t uiUnknown00;       // meaning unknown; the packet counts as active while uiUnknown10 is below it
        uint32_t uiUnknown04;       // meaning unknown
        uint32_t uiUnknown08;       // meaning unknown
        uint32_t uiFlags;           // name guessed
        uint32_t uiUnknown10;       // meaning unknown
        int32_t iSubmitOrdinal;     // name guessed: the sort key

    };
};


class BSXAudio2StreamEvent;



class BSXAudio2StreamState : public BSIntrusiveRefCounted, public BSTEventSource<BSXAudio2StreamEvent> {
public:
    void GetActivePackets(BSScrapArray<BSXAudio2DataSrc::StreamPacket*>& arOutArray) const;

    BSXAudio2DataSrc::StreamPacket* pStreamPacketA[3];
};

// src: PC_PDB_2019 0x141af74a0
void BSXAudio2StreamState::GetActivePackets(BSScrapArray<BSXAudio2DataSrc::StreamPacket*>& arOutArray) const
{
    arOutArray.Clear();
    arOutArray.SetAllocSize(3);

    for (BSXAudio2DataSrc::StreamPacket* pPacket : pStreamPacketA) {
        const bool bInUse = (pPacket->uiFlags & 2) != 0;
        if (bInUse && pPacket->uiUnknown10 < pPacket->uiUnknown00) {
            // sorted insert by submit ordinal
            uint32_t uiIndex = (uint32_t)-1;
            if (arOutArray.size == 0) {
                uiIndex = 0;
            } else {
                int32_t iLow = 0;
                int32_t iHigh = arOutArray.size - 1;
                while (iLow <= iHigh && uiIndex == (uint32_t)-1) {
                    int32_t iMid = iLow + ((iHigh - iLow) >> 1);
                    int32_t iCompare = pPacket->iSubmitOrdinal - arOutArray[iMid]->iSubmitOrdinal;
                    if (iCompare > 0)
                        iLow = iMid + 1;
                    else if (iCompare < 0)
                        iHigh = iMid - 1;
                    else
                        uiIndex = iMid;
                }
                if (uiIndex == (uint32_t)-1)
                    uiIndex = iLow;
            }
            if (uiIndex != (uint32_t)-1)
                arOutArray.Insert(uiIndex, pPacket);
        }
    }
}
}   // namespace ns_BSXAudio2StreamState_GetActivePackets
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141af8b10  bsaudio/bsaudiodatasrc.h:155
namespace ns_BSAudioDataSrc_BSXAudio2DataSrc_dtor {
namespace BSResource {
class StreamBase {
public:
    virtual ~StreamBase();

    void DecRef()
    {
        const long referenceStep = 0x1000;
        long observed = flags;
        long previous;
        long remaining;
        do {
            previous = observed;
            remaining = previous - referenceStep;
            observed = _InterlockedCompareExchange(&flags, remaining, previous);
        } while (observed != previous);
        if ((remaining & ~(referenceStep - 1)) == 0)
            delete this;
    }

private:
    unsigned int totalSize;
    volatile long flags;
};

class AsyncStream : public StreamBase {};
}

struct BSTSmartPointerIntrusiveRefCount {
    static void Release(BSResource::StreamBase* stream) { stream->DecRef(); }
};

template <class T, class RefCountPolicy> class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (pointer)
            RefCountPolicy::Release(pointer);
    }

private:
    T* pointer;
};

class BSAudioDataSrcBase {
public:
    virtual ~BSAudioDataSrcBase() {}
    virtual unsigned int GetDurationMS() const = 0;
    virtual unsigned int GetDecayMS() const = 0;
    virtual bool IsStreaming() const = 0;

private:
    unsigned char state[8];
};

class BSXAudio2DataSrc;

template <class T> class BSAudioDataSrc : public BSAudioDataSrcBase {
public:
    virtual ~BSAudioDataSrc();

private:
    BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> stream;
};

// src: PC_PDB_2019 0x141af8b10
template <> BSAudioDataSrc<BSXAudio2DataSrc>::~BSAudioDataSrc() {}
}   // namespace ns_BSAudioDataSrc_BSXAudio2DataSrc_dtor

// @f4 0x141af91d0
namespace ns_BSAudioDataSrc_BSXAudio2DataSrc_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141af91d0
// BSAudio/XAudio2/BSXAudio2DataSrc.cpp: BSAudioDataSrc<BSXAudio2DataSrc>::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace BSResource
{
class AsyncStream
{
public:
    virtual ~AsyncStream();

    // The reference count lives in the upper 20 bits of m_uiFlags; returns the remaining count bits.
    unsigned int DecRef()
    {
        unsigned int uiCurrent = m_uiFlags;
        unsigned int uiExpected;
        unsigned int uiNew;
        do
        {
            uiExpected = uiCurrent;
            uiNew = uiExpected - 0x1000;
            uiCurrent = (unsigned int)_InterlockedCompareExchange(reinterpret_cast<long*>(&m_uiFlags), (long)uiNew, (long)uiExpected);
        } while (uiCurrent != uiExpected);
        return uiNew & 0xFFFFF000;
    }

    unsigned int m_uiTotalSize;
    unsigned int m_uiFlags;
};
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* pPtr)
    {
        if (pPtr->DecRef() == 0)
            delete pPtr;
    }
};

template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld)
            RefManager<T>::Release(pOld);
    }

    T* pPtr;
};

namespace BSExternalAudioIO
{
struct ExternalLoad;
}

class BSXAudio2DataSrc;

class BSAudioDataSrcBase
{
public:
    virtual ~BSAudioDataSrcBase() {}

    unsigned int uiRefCount;
};

template <class T>
class BSAudioDataSrc : public BSAudioDataSrcBase
{
public:
    virtual ~BSAudioDataSrc() {}

    BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> spAsyncStream;
    BSExternalAudioIO::ExternalLoad* pExtPayload;
};

typedef BSAudioDataSrc<BSXAudio2DataSrc> XAudio2DataSrc;

void* BSAudioDataSrc_BSXAudio2DataSrc_scalar_deleting_dtor(XAudio2DataSrc* pSource, unsigned int uiFlags)
{
    pSource->XAudio2DataSrc::~XAudio2DataSrc();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pSource, false);
    return pSource;
}
}   // namespace ns_BSAudioDataSrc_BSXAudio2DataSrc_scalar_deleting_dtor
