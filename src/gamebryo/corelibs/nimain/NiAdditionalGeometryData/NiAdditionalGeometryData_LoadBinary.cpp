// Streaming load of the additional geometry data: a revision id, the vertex count,
// then one entry per data stream and finally, if the file carries one, the data block
// those streams describe. Every value comes straight off the stream in file order,
// so the order of the reads below is the layout of the file.

#include "f4_common.h"
#include "NiObject.h"

// The stream's underlying byte source. Read fills the buffer and returns how many
// bytes it took; written counts the bytes consumed so far.
class NiBinaryStream {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void*, unsigned);
    size_t m_uiAbsoluteCurrentPos;
};

class NiStream {
public:
    char pad0[0x398];
    NiBinaryStream* reader;     // +0x398: the byte source the loader reads through
};


// Reads n bytes into data and accounts for them on the stream.
inline void ReadBytes(NiStream& stream, void* data, unsigned n) {
    NiBinaryStream* reader = stream.reader;
    reader->m_uiAbsoluteCurrentPos += reader->Read(data, n);
}

class NiAdditionalGeometryData : public NiObject {
public:
    // A single-byte set of flags, so the flag byte has its own initialisation.
    class NiTFlagsU8 {
    public:
        unsigned char m_uFlags;
        NiTFlagsU8() : m_uFlags(0) {}
        void SetFlags(unsigned char flags) { m_uFlags = flags; }
    };

    // One geometry stream: how it is read, its size, and where it lands in the block.
    class NiAGDDataStream {
    public:
        NiTFlagsU8 m_uFlags;          // +0
        unsigned char m_uiType;       // +1
        unsigned char m_uiUnitSize;   // +2
        unsigned char m_uiStride;     // +3
        unsigned int m_uiTotalSize;   // +4
        unsigned int m_uiBlockOffset; // +8
        NiAGDDataStream() : m_uiType(0), m_uiUnitSize(0), m_uiStride(0),
                            m_uiTotalSize(0), m_uiBlockOffset(0) {
            m_uFlags.SetFlags(2);
        }
        void LoadBinary(NiStream&);
    };

    // The packed block the streams read from.
    class NiAGDDataBlock {
    public:
        unsigned int m_uiDataBlockSize;
        char pad4[4];
        unsigned char* m_pucDataBlock;
        bool m_bOwnData;
        bool m_bBSHeap;
        bool m_bIsTempData;
        void LoadBinary(NiStream&, NiAGDDataStream*, unsigned, unsigned short);
    };

    unsigned int m_uiRevID;                  // +0x10
    unsigned short m_usVertexCount;          // +0x14
    unsigned char m_uiDataStreamCount;       // +0x16
    bool bIsBSPackedAGD;                     // +0x17
    NiAGDDataStream* m_pkDataStreamEntries;  // +0x18
    NiAGDDataBlock DataBlock;                // +0x20

    virtual void LoadBinary(NiStream&);
};

// The memory manager the loader allocates the stream array from.
extern "C" void MemoryManager_UpdateInitState(void*, int*);
extern "C" void* MemoryManager_Allocate(void*, size_t, unsigned, bool);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
inline void* operator new[](size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, n, 0, false);
}

// src: PC_PDB_2019 0x141bd8de0
void NiAdditionalGeometryData::LoadBinary(NiStream& kStream) {
    NiObject::LoadBinary(kStream);

    ReadBytes(kStream, &m_usVertexCount, 2);

    // The stream count is stored wider in the file than it is kept here.
    unsigned int uivalue;
    ReadBytes(kStream, &uivalue, 4);
    m_uiDataStreamCount = (unsigned char)uivalue;

    if (m_uiDataStreamCount) {
        m_pkDataStreamEntries = new NiAGDDataStream[m_uiDataStreamCount];
        for (unsigned int i = 0; i < m_uiDataStreamCount; ++i)
            m_pkDataStreamEntries[i].LoadBinary(kStream);
    }

    unsigned int uiBlockCount = 0;
    ReadBytes(kStream, &uiBlockCount, 4);
    if (uiBlockCount) {
        // A block is only present when the file says so.
        bool bValid;
        ReadBytes(kStream, &bValid, 1);
        if (bValid)
            DataBlock.LoadBinary(kStream, m_pkDataStreamEntries, m_uiDataStreamCount, m_usVertexCount);
    }
}
