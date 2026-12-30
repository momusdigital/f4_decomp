// Functions of shared/ai/PackageDataEscort in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/PackageLocation.h"

// @f4 0x140723190  shared/ai/PackageDataEscort.cpp:51

// src: RTTI (TESPackageData)
class TESPackageData {
public:
    virtual ~TESPackageData() {}
};

// src: RTTI (TESEscortPackageData)
class TESEscortPackageData : public TESPackageData {
public:
    virtual ~TESEscortPackageData();

    PackageLocation* owned;
};

// src: RTTI (TESEscortPackageData vtable, then the TESPackageData base's)
TESEscortPackageData::~TESEscortPackageData()
{
    delete owned;
}
