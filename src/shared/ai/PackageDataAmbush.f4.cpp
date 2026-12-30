// Functions of shared/ai/PackageDataAmbush in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/PackageLocation.h"

// @f4 0x14071fa40  shared/ai/PackageDataAmbush.cpp:35

// src: RTTI (TESPackageData)
class TESPackageData {
public:
    virtual ~TESPackageData() {}
};

// src: RTTI (TESAmbushPackageData)
class TESAmbushPackageData : public TESPackageData {
public:
    virtual ~TESAmbushPackageData();

    PackageLocation* owned;
};

// src: RTTI (TESAmbushPackageData vtable, then the TESPackageData base's)
TESAmbushPackageData::~TESAmbushPackageData()
{
    delete owned;
}
