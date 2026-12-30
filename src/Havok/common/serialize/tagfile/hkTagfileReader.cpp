// Functions of Havok/common/serialize/tagfile/hkTagfileReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <stdint.h>
#include <new>
#include <windows.h>

// @f4 0x1417e29a0  Havok/common/serialize/tagfile/hkTagfileReader.cpp:14
// src: PC_PDB_2019 0x1417e29a0

struct hkEnum_int {
    int m_storage;
};

struct hkStreamReader {
    void* vtable;
};

hkEnum_int* hkTagfileReader_detectFormat(hkEnum_int* result, hkStreamReader* stream)
{
    char buf[16];

    void** vtable = (void**)stream->vtable;
    if (((int(*)(hkStreamReader*, char*, int))vtable[7])(stream, buf, 16) != 16)
    {
        result->m_storage = 0;
        return result;
    }
    unsigned int dword0 = *(unsigned int*)(buf);
    unsigned int dword1 = *(unsigned int*)(buf + 4);
    int isBinary = 0;
    if (dword0 == 0xCAB00D1E)
    {
        if (dword1 == 0xD011FACE)
        {
            isBinary = 1;
        }
    }
    if (!isBinary)
    {
        unsigned int streama;
        ((unsigned char*)&streama)[0] = ((unsigned char*)&dword0)[3];
        ((unsigned char*)&streama)[1] = ((unsigned char*)&dword0)[2];
        ((unsigned char*)&streama)[2] = ((unsigned char*)&dword0)[1];
        ((unsigned char*)&streama)[3] = ((unsigned char*)&dword0)[0];
        if (streama == 0xCAB00D1E)
        {
            unsigned int streamb;
            ((unsigned char*)&streamb)[0] = ((unsigned char*)&dword1)[3];
            ((unsigned char*)&streamb)[1] = ((unsigned char*)&dword1)[2];
            ((unsigned char*)&streamb)[2] = ((unsigned char*)&dword1)[1];
            ((unsigned char*)&streamb)[3] = ((unsigned char*)&dword1)[0];
            if (streamb == 0xD011FACE)
            {
                isBinary = 1;
            }
        }
    }
    if (isBinary)
    {
        result->m_storage = 2;
        return result;
    }
    result->m_storage = 1;
    return result;
}
