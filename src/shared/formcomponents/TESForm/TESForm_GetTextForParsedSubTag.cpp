#include "f4_common.h"
#include "TESForm.h"

// src: PC_PDB_2019 0x140154510 (callee symbol)
class TESFullName
{
public:
    static char const* GetFullName(TESForm const* form);
};

// src: PC_PDB_2019 0x140154510
char const* TESForm::GetTextForParsedSubTag(BSFixedString const& aSubTag) const
{
    return TESFullName::GetFullName(this);
}
