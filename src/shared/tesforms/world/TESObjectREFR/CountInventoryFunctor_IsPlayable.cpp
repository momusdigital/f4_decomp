// CountInventoryFunctor::IsPlayable: whether an item counts as playable: it needs a name, then its own type's
// playable flag decides.
#include "f4_common.h"
#include "TESForm.h"

class TBO_InstanceData;

// src: PC_PDB_2019 (class key); only what this function needs
class TESFullName {
public:
    static unsigned int GetFullNameLength(TESForm* apForm);                               // 0x1401598c0
};

class TESBoundObject : public TESForm {
};

// Armor: its record flags at 0x154 (bit 1: playable, reasoned).
class TESObjectARMO : public TESBoundObject {
public:
    unsigned int QArmorFlags() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x154); }
    bool QPlayable() const { return ((QArmorFlags() >> 1) & 1) != 0; }
};

// Weapon flags (bit 20: not playable, reasoned).
typedef unsigned int WeaponFlags;     // bit 20: not playable

class TESObjectWEAP : public TESBoundObject {
public:
    // src: PC_PDB_2019 (class key); only what this function needs
    class InstanceData {
    public:
        WeaponFlags QFlags() const { return *reinterpret_cast<const WeaponFlags*>(reinterpret_cast<const char*>(this) + 0x110); }
    };

    // the base weapon's own instance data (at 0x198)
    WeaponFlags QFlags() const { return *reinterpret_cast<const WeaponFlags*>(reinterpret_cast<const char*>(this) + 0x2a8); }
};

// Ammo: its flags at 0x16c (bit 1: not playable, reasoned).
class TESAmmo : public TESBoundObject {
public:
    unsigned char QAmmoFlags() const { return *(reinterpret_cast<const unsigned char*>(this) + 0x16c); }
    bool QPlayable() const { return !((QAmmoFlags() >> 1) & 1); }
};

// src: PC_PDB_2019 (layout)
class CountInventoryFunctor {
public:
    bool IsPlayable(TESBoundObject* apObj, const TBO_InstanceData* apData);

    TESBoundObject* pObject;              // 0x00
    unsigned int uiCount;                 // 0x08
    bool bOnlyCountPlayable;              // 0x0c
    bool bOnlyCountEquipped;              // 0x0d
};

enum {
    kFormType_ARMO = 0x22,
    kFormType_WEAP = 0x2b,
    kFormType_AMMO = 0x2c
};

// src: PC_PDB_2019 0x14042ba40
bool CountInventoryFunctor::IsPlayable(TESBoundObject* apObj, const TBO_InstanceData* apData)
{
    bool bPlayable = true;
    if (!TESFullName::GetFullNameLength(apObj)) {
        bPlayable = false;
    } else {
        switch (apObj->cFormType) {
        default:
            if (!apObj->GetPlayable(apData))
                bPlayable = false;
            break;
        case kFormType_AMMO:
            if (!static_cast<TESAmmo*>(apObj)->QPlayable())
                bPlayable = false;
            break;
        case kFormType_ARMO:
            if (!static_cast<TESObjectARMO*>(apObj)->QPlayable())
                bPlayable = false;
            break;
        case kFormType_WEAP: {
            bool bNotPlayable;
            if (apData)
                bNotPlayable = ((reinterpret_cast<const TESObjectWEAP::InstanceData*>(apData)->QFlags() >> 20) & 1) != 0;
            else
                bNotPlayable = ((static_cast<TESObjectWEAP*>(apObj)->QFlags() >> 20) & 1) != 0;
            if (bNotPlayable)
                bPlayable = false;
            break;
        }
        }
    }
    return bPlayable;
}
