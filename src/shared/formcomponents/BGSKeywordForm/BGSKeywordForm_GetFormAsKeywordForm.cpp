#include "f4_common.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"

class BGSKeyword;

// src: PC_PDB_2019 0x1401414d0
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
    static const BGSKeywordForm* GetFormAsKeywordFormConst(const TESForm* apForm);

    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
};

// src: PC_PDB_2019 0x1401414d0
BGSKeywordForm* BGSKeywordForm::GetFormAsKeywordForm(TESForm* apForm)
{
    return const_cast<BGSKeywordForm*>(GetFormAsKeywordFormConst(apForm));
}
