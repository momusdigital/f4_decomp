// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include <type_traits>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x14008d110  shared/extradata/ExtraDataList.cpp:8808
namespace ns_ExtraDataList_GetIsPlayableDroppedWeapon {
class TBO_InstanceData;
class TESObjectCELL;

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
    static bool GetIsPlayableDroppedWeapon(const class TESObjectREFR& arDroppedItem);
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class TESForm {
public:
    virtual ~TESForm();

    uint8_t unk08[0x1a - 0x08];
    uint8_t cFormType;
};

enum FORM_TYPE {
    kFormType_WEAP = 0x2b
};

// src: PC_PDB_2019 (class names).  Reasoned layout: the weapon's own instance data and its animation type.
class TESObjectWEAP : public TESForm {
public:
    enum {
        kFlag_NotPlayable = 1 << 20
    };
    enum WEAPON_TYPE {
        kType_Grenade = 8
    };

    struct InstanceData {
        bool IsNotPlayable() const { return ((uiFlags >> 20) & 1) != 0; }

        uint8_t unk00[0x110];
        uint32_t uiFlags;
    };

    uint8_t unk20[0x198 - 0x20];
    InstanceData kWeaponData;
    uint8_t unk2ac[0x2cf - 0x2ac];
    uint8_t cType;
};

// src: PC_PDB_2019 (class and field names).  Reasoned layout.
class TESObjectREFR {
public:
    uint8_t unk00[0xe0];
    TESForm* pBaseObject;
    uint8_t unke8[0x100 - 0xe8];
    ExtraDataList* pExtraList;
};

// src: PC_PDB_2019 0x14008d110
bool ExtraDataList::GetIsPlayableDroppedWeapon(const TESObjectREFR& arDroppedItem)
{
    TESForm* pBase = arDroppedItem.pBaseObject;
    if (pBase && pBase->cFormType == kFormType_WEAP) {
        const TESObjectWEAP* pWeapon = static_cast<const TESObjectWEAP*>(pBase);
        if (pWeapon->cType != TESObjectWEAP::kType_Grenade) {
            const TESObjectWEAP::InstanceData* pData =
                reinterpret_cast<const TESObjectWEAP::InstanceData*>(arDroppedItem.pExtraList->GetInstanceData());
            const bool bNotPlayable = pData ? pData->IsNotPlayable() : pWeapon->kWeaponData.IsNotPlayable();
            if (!bNotPlayable) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_ExtraDataList_GetIsPlayableDroppedWeapon

// @f4 0x14008d590  shared/extradata/ExtraDataList.cpp:9086
namespace ns_ExtraDataList_HasLocationRefType {
// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
const BSExtraData* ExtraDataList_GetExtraData(const class ExtraDataList* apList, uint8_t aeType);

class BGSLocationRefType;

// The engine's array as these extras hold it: data, capacity, size.  src: PC_PDB_2019 (class name)
template <class T>
struct ExtraArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    // The index of the first element whose key is akKey, or -1.
    template <class K>
    int Find(const K& akKey) const
    {
        int iIndex = -1;
        for (uint32_t i = 0; i < size && iIndex == -1; ++i) {
            const bool cond326 = static_cast<const T*>(data)[i] == akKey;
            if (cond326) {
                iIndex = static_cast<int>(i);
            }
        }
        return iIndex;
    }

};

// src: PC_PDB_2019 (class name).  Reasoned field.
class ExtraLocationRefType : public BSExtraData {
public:
    ExtraArray<const BGSLocationRefType*> kTypes;
};

enum EXTRA_DATA_TYPE {
    kExtraData_LocationRefType = 0x8b
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    bool HasLocationRefType(const BGSLocationRefType* apType) const;
};

// src: PC_PDB_2019 0x14008d590
bool ExtraDataList::HasLocationRefType(const BGSLocationRefType* apType) const
{
    const ExtraLocationRefType* pExtra = static_cast<const ExtraLocationRefType*>(ExtraDataList_GetExtraData(this, kExtraData_LocationRefType));
    if (pExtra) {
        if (apType) {
            const int iIndex = pExtra->kTypes.Find(apType);
            const bool bResult = iIndex != -1;
            return bResult;
        }
        return true;
    }
    return false;
}
}   // namespace ns_ExtraDataList_HasLocationRefType
