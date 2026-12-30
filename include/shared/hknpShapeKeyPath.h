#pragma once
#include "f4_common.h"

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void reset();
    void appendSubKey(unsigned int, int);
    unsigned int makeKey(unsigned int, int) const;
    unsigned int getKey() const;
    int getKeySize() const;
};
