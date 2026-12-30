#pragma once
#include "f4_common.h"

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int Read(unsigned __int64 auiNumBytes, unsigned char* apBuffer) const;   // +0x20
};
