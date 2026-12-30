#pragma once
#include "f4_common.h"

// src: Gamebryo (NiTMapItem)
template <class TKEY, class TVAL>
class NiTMapItem
{
public:
    NiTMapItem* m_pkNext;
    TKEY m_key;
    TVAL m_val;
};
