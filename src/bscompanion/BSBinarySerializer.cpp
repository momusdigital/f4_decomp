// Functions of bscompanion/BSBinarySerializer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include <memory>
#include <stdint.h>

// @f4 0x141b0cad0  bscompanion/BSBinarySerializer.cpp:10
void* BSBinarySerializer_ctor(void** self, void* arByteBuffer) { *self = arByteBuffer; return self; }

// @f4 0x141b0cae0  bscompanion/BSBinarySerializer.cpp:19
void BSByteBuffer_Write(void* object, void* data, unsigned long long size);

struct BSBinarySerializer {
    void* rByteBuffer;  // 00
    unsigned long long Serialize(void* data, unsigned long long length) const;
};

// src: reasoned; BSByteBuffer_Write with one more byte than the length (the terminator), returning that size. Name unknown.
unsigned long long BSBinarySerializer::Serialize(void* apString, unsigned long long aStringSize) const
{
    unsigned long long size = aStringSize + 1;
    BSByteBuffer_Write(rByteBuffer, apString, size);
    return size;
}
