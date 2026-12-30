// Functions of Havok/common/scenedata/classes/reflections/hkxVertexAnimationReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141a98970  Havok/common/scenedata/classes/reflections/hkxVertexAnimationReflection.cpp:123
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int value) : value(value) {}
    int value;
};

class hkxVertexBuffer
{
public:
    hkxVertexBuffer(hkFinishLoadedObjectFlag flag);
};

class hkxVertexAnimation
{
public:
    hkxVertexAnimation(hkFinishLoadedObjectFlag flag) : vertexBuffer(flag) {}
    virtual void unknown000();
    uint8_t unknown008[0x10];
    hkxVertexBuffer vertexBuffer;
};

void finishLoadedObjecthkxVertexAnimation(void* p, int finishing)
{
    if (p == nullptr)
        return;
    new (p) hkxVertexAnimation(hkFinishLoadedObjectFlag(finishing));
}
