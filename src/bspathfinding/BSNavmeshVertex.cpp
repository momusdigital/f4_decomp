// Functions of bspathfinding/BSNavmeshVertex in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x14255afc0  bspathfinding/BSNavmeshVertex.cpp:29
struct BSPathingStreamWrite {
    virtual void Finish();
    virtual void WriteFloat(float value);
};

struct BSNavmeshVertex {
    float Location_x;
    float Location_y;
    float Location_z;
    void BSNavmeshVertex_Write(BSPathingStreamWrite& writer) const;
};

void BSNavmeshVertex::BSNavmeshVertex_Write(BSPathingStreamWrite& arStream) const
{
    arStream.WriteFloat(Location_x);
    arStream.WriteFloat(Location_y);
    return arStream.WriteFloat(Location_z);
}

// @f4 0x14255b010  bspathfinding/BSNavmeshVertex.cpp:36
struct BSPathingStreamRead {
    virtual void Unused0();
    virtual void Transfer(void* value);
};

// Hands each of the record's three 32-bit values to the stream's second virtual function in turn.
void BSNavmeshVertex_Read(uint32_t* values, BSPathingStreamRead& arStream)
{
    arStream.Transfer(values);
    arStream.Transfer(values + 1);
    arStream.Transfer(values + 2);
}
