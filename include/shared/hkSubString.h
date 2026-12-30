#pragma once
#include "f4_common.h"

struct hkSubString {
    const char* m_start;
    const char* m_end;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int getInt() const;
    int length() const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void empty();
};
