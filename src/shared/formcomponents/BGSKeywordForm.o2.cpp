// Functions of shared/formcomponents/BGSKeywordForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x140141320  shared/formcomponents/BGSKeywordForm.cpp:225
class BGSKeyword;
class BGSKeywordForm;

class IKeywordFormBase
{
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const class TBO_InstanceData* apData) const = 0;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    virtual BGSKeywordForm* GetKeywordData() const;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
    virtual BGSKeyword* GetDefaultKeyword() const;

    bool HasKeywordInArray(const BGSKeyword* apKeyword) const
    {
        bool bFound = false;
        for (uint32_t i = 0; i < uiNumKeywords && !bFound; ++i)
            bFound = pKeywordsA[i] == apKeyword;
        return bFound;
    }

    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

// src: PC_PDB_2019 0x140141320
bool BGSKeywordForm::HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const
{
    const BGSKeywordForm* pForm;
    if (apData)
    {
        const BGSKeywordForm* pDataForm = apData->GetKeywordData();
        const BGSKeywordForm* pSelf = this;
        pForm = pDataForm ? pDataForm : pSelf;
    }
    else
        pForm = this;
    const BGSKeyword* pDefault = pForm->GetDefaultKeyword();
    return apKeyword && ((pDefault && pDefault == apKeyword) || pForm->HasKeywordInArray(apKeyword));
}
