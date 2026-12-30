#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// The engine's global operator new goes through its memory manager.
inline void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }

extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

// src: PC_PDB_2019 (class BSIntrusiveRefCounted, 4 bytes)
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t uiRefCount;
};

namespace BSResource
{
namespace AsyncStream
{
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
}
}

class BSXAudio2DataSrc
{
public:
    // src: PC_PDB_2019 (struct BSXAudio2DataSrc::StreamPacket, 65880 bytes)
    struct StreamPacket : public BSIntrusiveRefCounted
    {
        StreamPacket()
            : uiPlaybackBufferUtilization(0), uiDataOffset(0), uiFlags(0), uiReleasesQueued(0), uiSubmitOrdinal(0),
              AlignedReadBuffer(pPlaybackBuffer, sizeof(pPlaybackBuffer))
        {
        }

        uint32_t uiPlaybackBufferUtilization;                       // 04
        uint32_t uiDataOffset;                                      // 08
        uint32_t uiFlags;                                           // 0C
        uint32_t uiReleasesQueued;                                  // 10
        uint32_t uiSubmitOrdinal;                                   // 14
        uint32_t pDPDSPackets[70];                                  // 18
        unsigned char pPlaybackBuffer[65536];                       // 130
        BSResource::AsyncStream::PacketAlignedBuffer AlignedReadBuffer;   // 10130
    };

    static StreamPacket* GetStreamPacket();
};

// The small-array storage: capacity at +0 (its top bit set while the elements use the local buffer at +8).
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return (uiCapacity & 0x80000000) ? kData.cLocalBuffer : kData.pHeapBuffer; }

    uint32_t uiCapacity;
    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
};

// the pool of released stream packets (no map name)
extern BSTSmallArray<BSXAudio2DataSrc::StreamPacket*, 4> PacketPool;
extern BSSpinLock PacketLock;   // its lock (no map name)

// src: PC_PDB_2019 0x141af5950
BSXAudio2DataSrc::StreamPacket* BSXAudio2DataSrc::GetStreamPacket()
{
    MemoryContextScope kContext(0x31);
    BSAutoLock<BSSpinLock> kLock(PacketLock);

    StreamPacket* pPacket;
    if (PacketPool.size == 0)
    {
        pPacket = new StreamPacket();
    }
    else
    {
        pPacket = static_cast<StreamPacket**>(PacketPool.QBuffer())[PacketPool.size - 1];
        --PacketPool.size;
        if (pPacket)
            ::new (pPacket) StreamPacket();   // a reused packet is constructed afresh
    }
    return pPacket;
}
