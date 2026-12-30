// hkMemoryTrack: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkMemoryTrack
{
public:
    void clear();
    void write(const void *, int);
    void unloadReadSectors();
    void appendByMove(hkMemoryTrack *);
    int getSize() const;
    int getAvailable() const;
    void read(void *, int);

    int m_numBytesPerSector;   // 0x0
    int m_numBytesLastSector;   // 0x4
    int m_numBytesRead;   // 0x8
    int m_numSectorsUnloaded;   // 0xc
    __declspec(align(8)) uint8_t m_sectors[0x10];   // hkArray<unsigned char *,hkContainerHeapAllocator>, 0x10
};   // 0x20
