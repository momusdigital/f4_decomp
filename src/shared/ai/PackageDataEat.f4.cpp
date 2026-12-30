// Functions of shared/ai/PackageDataEat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <stddef.h>
#include "types/PackageLocation.h"

// @f4 0x140722e10  shared/ai/PackageDataEat.cpp:35

// src: RTTI (TESPackageData)
class TESPackageData {
public:
    virtual ~TESPackageData() {}
};

// src: RTTI (TESEatPackageData)
class TESEatPackageData : public TESPackageData {
public:
    virtual ~TESEatPackageData();

    PackageLocation* owned;
};

// src: RTTI (TESEatPackageData vtable, then the TESPackageData base's)
TESEatPackageData::~TESEatPackageData()
{
    delete owned;
}
