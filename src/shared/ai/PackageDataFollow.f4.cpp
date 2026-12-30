// Functions of shared/ai/PackageDataFollow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/PackageLocation.h"

// @f4 0x140723550  shared/ai/PackageDataFollow.cpp:50

// src: RTTI (TESPackageData)
class TESPackageData {
public:
    virtual ~TESPackageData() {}
};

// src: RTTI (TESFollowPackageData)
class TESFollowPackageData : public TESPackageData {
public:
    virtual ~TESFollowPackageData();

    PackageLocation* owned;
};

// src: RTTI (TESFollowPackageData vtable, then the TESPackageData base's)
TESFollowPackageData::~TESFollowPackageData()
{
    delete owned;
}
