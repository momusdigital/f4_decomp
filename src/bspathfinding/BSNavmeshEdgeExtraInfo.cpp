// Functions of bspathfinding/BSNavmeshEdgeExtraInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14255b060  bspathfinding/BSNavmeshEdgeExtraInfo.cpp:32
struct BSPathingStreamWrite {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Write(uint32_t value);
};

void BSNavmeshTriangleEdgePortal_Write(void* member, BSPathingStreamWrite* stream);

// Writes the object's first 32-bit value to the stream (its fifth virtual function), then the member at +0x4 with
// BSNavmeshTriangleEdgePortal_Write.
void BSNavmeshEdgeExtraInfo_Write(uint32_t* object, BSPathingStreamWrite& arStream)
{
    arStream.Write(object[0]);
    BSNavmeshTriangleEdgePortal_Write(object + 1, &arStream);
}

// @f4 0x14255b0a0  bspathfinding/BSNavmeshEdgeExtraInfo.cpp:41
struct BSPathingStreamRead {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Read(uint32_t* value);
};

void BSNavmeshTriangleEdgePortal_Read(void* member, BSPathingStreamRead* stream);

// Reads the object's first 32-bit value from the stream (its fifth virtual function), then the member at +0x4
// (BSNavmeshTriangleEdgePortal_Read).
void BSNavmeshEdgeExtraInfo_Read(uint32_t* object, BSPathingStreamRead& arStream)
{
    uint32_t value;
    arStream.Read(&value);
    object[0] = value;
    BSNavmeshTriangleEdgePortal_Read(object + 1, &arStream);
}

// @f4 0x14255b0f0  bspathfinding/BSNavmeshEdgeExtraInfo.cpp:52
struct BSNavmeshEdgeExtraInfo;

struct BSNavmeshEdgeExtraInfo
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
};

void BSNavmeshTriangleEdgePortal_FixupNumericID(void*);

void BSNavmeshEdgeExtraInfo_FixupNumericID(BSNavmeshEdgeExtraInfo* apArg1)
{
    BSNavmeshTriangleEdgePortal_FixupNumericID(&apArg1->m4);
}
