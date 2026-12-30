#pragma once
#include "f4_common.h"

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};
