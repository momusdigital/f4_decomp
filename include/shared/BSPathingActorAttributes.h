#pragma once
#include "f4_common.h"

class BSPathingStreamWrite;
class BSPathingStreamRead;
class BSPathingActorAttributes {
public:
    float fRadius;
    float fHeight;
    float fFloatHeight;
    void* pLockData;
    uint32_t uiData;
    uint8_t ucTraversalFlags;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Write(BSPathingStreamWrite &) const;
    float QRadius() const;
    void SetRadius(float);
    void SetHeight(float);
    void SetLockHandlingType(int);
    void SetFlag(int);
    void SetTraversalFlags(const unsigned char);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Read(BSPathingStreamRead &);
    void SetBipedShape(float, float);
    void SetFloatHeight(float);
    bool QFlag(int) const;
    void SetTraversalFlag(const int);
    bool QAllowWarpOnConsecutiveFailure() const;
};
