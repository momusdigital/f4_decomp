// Functions of shared/ai/PackageDataUseItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/PackageLocation.h"

// @f4 0x140723c40  shared/ai/PackageDataUseItem.cpp:35

// src: RTTI (TESPackageData)
class TESPackageData {
public:
    virtual ~TESPackageData() {}
};

// src: RTTI (TESUseItemPackageData)
class TESUseItemPackageData : public TESPackageData {
public:
    virtual ~TESUseItemPackageData();

    PackageLocation* owned;
};

// src: RTTI (TESUseItemPackageData vtable, then the TESPackageData base's)
TESUseItemPackageData::~TESUseItemPackageData()
{
    delete owned;
}
