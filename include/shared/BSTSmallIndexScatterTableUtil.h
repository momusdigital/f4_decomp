#pragma once
#include "f4_common.h"

struct BSTSmallIndexScatterTableUtil {

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void InitializeToUnoccupied(unsigned int *, unsigned int);
    static unsigned int ResizeTable(unsigned int *&, unsigned int, unsigned int);
    static unsigned int *NewTable(unsigned int);
    static void DeleteTable(unsigned int *);
};
