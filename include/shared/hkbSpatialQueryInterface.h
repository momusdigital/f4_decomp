#pragma once
#include "f4_common.h"
#include "shared/hkaRaycastInterface.h"

class hkbSpatialQueryInterface : public hkaRaycastInterface
{
public:

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void markForRead() const;
    void unmarkForRead() const;
};
