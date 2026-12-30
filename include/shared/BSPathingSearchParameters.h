#pragma once
#include "f4_common.h"

// The parameters of a search.  src: PC_PDB_2019 BSPathingSearchParameters
class BSPathingStreamWrite;
class BSPathingStreamRead;
struct BSPathingSearchParameters {
    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    uint16_t uiRetryCount;
    uint16_t uiFlags;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned short QFlags() const;
    bool QFlag(int) const;
    void SetFlag(int);
    void ClearFlag(int);
    void Write(BSPathingStreamWrite &) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Read(BSPathingStreamRead &);
};
