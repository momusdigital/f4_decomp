#pragma once
#include "f4_common.h"

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    T* m_pBase;                // 0x08
    unsigned short m_usMaxSize;
    unsigned short m_usSize;   // 0x12
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};
