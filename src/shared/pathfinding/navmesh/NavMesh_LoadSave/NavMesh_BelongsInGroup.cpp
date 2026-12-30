#include "f4_common.h"
#include "TESForm.h"
#include "types/FORM.h"


extern unsigned int formEnumString_2_iFormString;

bool TESForm_FormIDMatchesWithoutIndex(const TESForm* form, unsigned int aiFormID);

class TESObjectCELL : public TESForm {
public:
    bool TESForm_FormIDMatchesWithoutIndex(unsigned int aiFormID) const;  // src: PC_PDB_2019 name TESForm::FormIDMatchesWithoutIndex
};

class NavMesh : public TESForm {
public:
    TESObjectCELL* GetParentCell();  // src: PC_PDB_2019 name NavMesh::GetSaveParentCell
    virtual bool BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
};

// src: PC_PDB_2019 0x140749df0
bool NavMesh::BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly)
{
    bool result = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString_2_iFormString) {
        TESObjectCELL* cell = GetParentCell();
        unsigned int groupType = apGroupFORM->iFormID;
        if (groupType == 6 || groupType - 8 <= 1) {
            if (groupType != 6 || abAllowParentGroups) {
                if (cell->TESForm_FormIDMatchesWithoutIndex(apGroupFORM->flags))
                    result = apGroupFORM->iFormID != 8;
            }
        } else if (abAllowParentGroups) {
            result = cell->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
        }
    }
    return result;
}
