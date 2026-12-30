// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "BSSimpleList.h"
#include "BSExtraData.h"

// @f4 0x14008b010  shared/extradata/ExtraDataList.cpp:6107

// ExtraDataList::GetByType (bound in the shared symbol map)
const BSExtraData* ExtraDataList_GetExtraData(const class ExtraDataList* apList, uint8_t aeType);

enum FORM_TYPE {
    kFormType_NPC = 0x2d,
    kFormType_ACHR = 0x41
};

// src: PC_PDB_2019 (class and member names).  Reasoned layout.
class TESForm {
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    uint8_t unk08[0x1a - 0x08];
    uint8_t cFormType;
};

class TESNPC : public TESForm {};

// src: PC_PDB_2019 (class and member names)
class Actor : public TESForm {
public:
    TESNPC* GetNPC() const;
};

// The form as T when its type is T's, else null.
template <class T, FORM_TYPE Type>
inline T* FormCast(TESForm* apForm)
{
    if (!apForm) {
        return nullptr;
    }
    return apForm->cFormType == Type ? static_cast<T*>(apForm) : nullptr;
}

// src: PC_PDB_2019 (class name).  Reasoned fields: the owning form and the owning actor's form ID.
class ExtraOwnership : public BSExtraData {
public:
    TESForm* pOwner;
    unsigned int uiOwnerActorID;
};

enum EXTRA_DATA_TYPE {
    kExtraData_Ownership = 0x21
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    TESNPC* GetOwnerAsNPC() const;
};

// src: PC_PDB_2019 0x14008b010
TESNPC* ExtraDataList::GetOwnerAsNPC() const
{
    TESNPC* pNPC = nullptr;
    const ExtraOwnership* pExtra = static_cast<const ExtraOwnership*>(ExtraDataList_GetExtraData(this, kExtraData_Ownership));
    if (pExtra) {
        TESForm* pOwner = pExtra->pOwner;
        Actor* pActor = nullptr;
        if (pExtra->uiOwnerActorID) {
            pActor = FormCast<Actor, kFormType_ACHR>(TESForm::GetFormByNumericID(pExtra->uiOwnerActorID));
        }
        if (pActor) {
            pNPC = pActor->GetNPC();
        } else {
            pNPC = FormCast<TESNPC, kFormType_NPC>(pOwner);
        }
    }
    return pNPC;
}
