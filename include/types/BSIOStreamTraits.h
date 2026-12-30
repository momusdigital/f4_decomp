// BSIOStreamTraits: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

struct BSIOStreamTraits
{
public:
    unsigned int Read(void *, unsigned int);
    unsigned int Write(const void *, unsigned int);
    unsigned int Seek(int, int);

    __declspec(align(8)) uint8_t spStream[0x8];   // BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>, 0x0
    bool bValid;   // 0x8
    BSFixedString FileName;   // 0x10
};   // 0x18
