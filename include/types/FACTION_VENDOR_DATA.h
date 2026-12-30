// FACTION_VENDOR_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/FACTION_VENDOR_DATA_VALUES.h"

class BGSListForm;
class PackageLocation;
class TESCondition;
class TESObjectREFR;

struct FACTION_VENDOR_DATA
{
public:
    FACTION_VENDOR_DATA_VALUES VendorValues;   // 0x0
    PackageLocation *pVendorLocation;   // 0x10
    TESCondition *pVendorConditions;   // 0x18
    BGSListForm *pVendorSellBuyList;   // 0x20
    TESObjectREFR *pMerchantContainer;   // 0x28
    unsigned int uiLastDayReset;   // 0x30
};   // 0x38
