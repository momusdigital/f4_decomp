// Functions of bspathfinding/BSNavmeshTriangle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <new>
#include <stdint.h>
#include "types/BSNavmeshTriangle.h"

// @f4 0x14250fc20  bspathfinding/BSNavmeshTriangle.cpp:130
struct Stream
{
    virtual void v0();
    virtual void WriteFloat(float value);       // slot 1
    virtual void v2();
    virtual void v3();
    virtual void WriteUInt32(uint32_t value);   // slot 4
    virtual void v5();
    virtual void WriteUInt16(uint16_t value);   // slot 6
    virtual void v7();
    virtual void WriteUInt8(uint8_t value);     // slot 8
};

struct Data
{
    uint16_t first[3];      // 0x00
    uint16_t second[3];     // 0x06
    float scale;            // 0x0c
    uint32_t id;            // 0x10
    uint8_t flag;           // 0x14

    void BSNavmeshTriangle_Write(Stream* stream);
};

void Data::BSNavmeshTriangle_Write(Stream* aStream)
{
    const uint16_t* p = first;
    size_t n = 3;
    do { aStream->WriteUInt16(*p); ++p; --n; } while (n != 0);
    p = second;
    n = 3;
    do { aStream->WriteUInt16(*p); ++p; --n; } while (n != 0);
    aStream->WriteFloat(scale);
    aStream->WriteUInt8(flag);
    aStream->WriteUInt32(id);
}

// @f4 0x14250fcd0  bspathfinding/BSNavmeshTriangle.cpp:146
// Input stream with typed reads and the data version.
struct BSPathingStreamRead {
    virtual void v00();
    virtual void ReadFloat(float* value);
    virtual void v10();
    virtual void v18();
    virtual void ReadUInt32(uint32_t* value);
    virtual void v28();
    virtual void ReadUInt16(uint16_t* value);
    virtual void v38();
    virtual void ReadUInt8(uint8_t* value);
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void DoReadPathingRequest();
    virtual void DoReadPathingSolution();
    virtual void DoReadPlayIdleResult();
    virtual void v80();
    virtual void GetType();
    virtual uint32_t GetVersion();
};

extern float BSNavmeshTriangle_fMinHeightS;

struct LoadedEntry {
    uint16_t first[3];
    uint16_t second[3];
    float value;
    uint32_t flags;
    uint8_t options;
};

// Reads the entry; data older than version 0x3a has no value or options, so the value gets the default and the
// options are derived from the flags.
void BSNavmeshTriangle_Read(LoadedEntry* entry, BSPathingStreamRead& aStream)
{
    for (int i = 0; i < 3; ++i)
        aStream.ReadUInt16(&entry->first[i]);
    for (int i = 0; i < 3; ++i)
        aStream.ReadUInt16(&entry->second[i]);
    if (aStream.GetVersion() >= 0x3a) {
        aStream.ReadFloat(&entry->value);
        aStream.ReadUInt8(&entry->options);
    }
    aStream.ReadUInt32(&entry->flags);
    if (aStream.GetVersion() < 0x3a) {
        entry->value = BSNavmeshTriangle_fMinHeightS;
        entry->options = 0;
        if (entry->flags & 0x10)
            entry->options |= 1;
        if (entry->flags & 0x40)
            entry->options |= 2;
        if (entry->flags & 0x200)
            entry->options |= 4;
        if (entry->flags & 0x1000)
            entry->options |= 8;
    }
}

// @f4 0x14250fde0  bspathfinding/BSNavmeshTriangle.cpp:27

// src: PC_PDB_2019 0x14250fde0
int BSNavmeshTriangle::Rotate(int aiManualDir)
{
    const bool bFirstEdge = (TriangleFlags & 1) != 0;
    const bool bSecondEdge = (TriangleFlags & 2) != 0;
    const bool bThirdEdge = (TriangleFlags & 4) != 0;
    const unsigned short usFirstTriangle = Triangles[0];
    const unsigned short usSecondTriangle = Triangles[1];
    const unsigned short usThirdTriangle = Triangles[2];

    if (((TriangleFlags & 0x10000) == 0 && aiManualDir != -1) || aiManualDir == 1)
    {
        const unsigned short usFirstVertex = Vertices[0];
        Vertices[0] = Vertices[1];
        Vertices[1] = Vertices[2];
        Vertices[2] = usFirstVertex;

        if (bFirstEdge)
        {
            TriangleFlags |= 4;
            Triangles[2] = usFirstTriangle;  // Q14: Keep the store in both arms for register allocation.
        }
        else
        {
            TriangleFlags &= ~4u;
            Triangles[2] = usFirstTriangle;  // Q14: Keep the store in both arms for register allocation.
        }

        if (bSecondEdge)
        {
            TriangleFlags |= 1;
            Triangles[0] = usSecondTriangle;  // Q14: Keep the store in both arms for register allocation.
        }
        else
        {
            TriangleFlags &= ~1u;
            Triangles[0] = usSecondTriangle;  // Q14: Keep the store in both arms for register allocation.
        }

        if (bThirdEdge)
        {
            TriangleFlags |= 2;
            Triangles[1] = usThirdTriangle;  // Q14: Keep the store in both arms for register allocation.
        }
        else
        {
            TriangleFlags &= ~2u;
            Triangles[1] = usThirdTriangle;  // Q14: Keep the store in both arms for register allocation.
        }

        if (TriangleFlags & 0x20000)
            TriangleFlags = (TriangleFlags & ~0x20000u) | 0x10000;
        return 1;
    }
    else
    {
        const unsigned short usThirdVertex = Vertices[2];
        Vertices[2] = Vertices[1];
        Vertices[1] = Vertices[0];
        Vertices[0] = usThirdVertex;

        if (bFirstEdge)
        {
            TriangleFlags |= 2;
            Triangles[1] = usFirstTriangle;  // Q14: Keep the store in both arms for register allocation.
        }
        else
        {
            TriangleFlags &= ~2u;
            Triangles[1] = usFirstTriangle;  // Q14: Keep the store in both arms for register allocation.
        }

        if (bSecondEdge)
        {
            TriangleFlags |= 4;
            Triangles[2] = usSecondTriangle;  // Q14: Keep the store in both arms for register allocation.
        }
        else
        {
            TriangleFlags &= ~4u;
            Triangles[2] = usSecondTriangle;  // Q14: Keep the store in both arms for register allocation.
        }

        if (bThirdEdge)
        {
            TriangleFlags |= 1;
            Triangles[0] = usThirdTriangle;  // Q14: Keep the store in both arms for register allocation.
        }
        else
        {
            TriangleFlags &= ~1u;
            Triangles[0] = usThirdTriangle;  // Q14: Keep the store in both arms for register allocation.
        }

        if (TriangleFlags & 0x10000)
            TriangleFlags = (TriangleFlags & ~0x10000u) | 0x20000;
        return -1;
    }
}
