#include "f4_common.h"
#include "TESForm.h"
#include "BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount.h"
#include "TESObjectREFR.h"

class TESBoundObject : public TESForm {
};

// A weapon; only its equip index (reasoned name).
class TESObjectWEAP : public TESBoundObject {
public:
    char acUnknown20[0x2cf - 0x20];
    signed char cEquipIndex;              // 0x2cf
};

// One 0x58-byte biped object; only its item (reasoned).
struct BIPOBJECT {
    TESForm* Parent_pObject;                          // 0x00
    char acUnknown08[0x50];
};

// src: PC_PDB_2019 (class key); only what this function needs
class BipedAnim {
public:
    BIPOBJECT* GetObject(int aiIndex) { return &aObjects[aiIndex]; }

    char acUnknown00[0x10];
    BIPOBJECT aObjects[1];             // 0x10
};

extern int weaponToBipedObject[];       // the biped object of each weapon equip index

enum EXTRA_DATA_TYPE { kExtraFavorite = 0x49 };     // reasoned name

// src: PC_PDB_2019 (layout)
class BGSInventoryItem {
public:
    bool HasExtra(EXTRA_DATA_TYPE aeType) const;                                          // 0x1401a6d20

    TESBoundObject* pObject;              // 0x00
    void* spStackData;                    // 0x08
};

bool BGSInventoryItem_IsEquipped_uint(const BGSInventoryItem* apItem, unsigned int auiStack);               // BGSInventoryItem::IsEquipped

enum { kFormType_ARMO = 0x22, kFormType_WEAP = 0x2b };

// src: PC_PDB_2019 (layout)
class InitWornFunctor {
public:
    bool ItemQualifies(const BGSInventoryItem& arItem);

    TESObjectREFR& rRef;                                                      // 0x00
    const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& rspBipedAnim;   // 0x08
    ENUM_FORM_ID eTargetFormType;                                             // 0x10
    ENUM_FORM_ID eCurrentFormType;                                            // 0x14
    TESBoundObject* pCurrentObj;                                              // 0x18
    bool bFavorites;                                                          // 0x20
    bool bOK;                                                                 // 0x21
};

// src: PC_PDB_2019 0x14042bd80
bool InitWornFunctor::ItemQualifies(const BGSInventoryItem& arItem)
{
    bool bQualifies = false;
    if (bFavorites) {
        if (!eTargetFormType || eTargetFormType == arItem.pObject->cFormType) {
            bool bSlotTaken = false;
            if (arItem.pObject->cFormType == kFormType_WEAP && rspBipedAnim.pPtr) {
                signed char cIndex = static_cast<TESObjectWEAP*>(arItem.pObject)->cEquipIndex;
                BIPOBJECT* pObject = rspBipedAnim.pPtr->GetObject(weaponToBipedObject[cIndex]);
                bSlotTaken = (pObject && pObject->Parent_pObject) || cIndex == 8;
            }
            if (!bSlotTaken && arItem.HasExtra(kExtraFavorite))
                bQualifies = true;
        }
    } else if (BGSInventoryItem_IsEquipped_uint(&arItem, 0)) {
        if (arItem.pObject->GetFilledSlots() || arItem.pObject->cFormType == kFormType_ARMO)
            bQualifies = true;
    }
    return bQualifies;
}
