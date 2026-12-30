// Functions of shared/tesforms/gameplay/BGSInstanceNamingRules in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "Setting.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BSStringT.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/BSFixedStringCS.h"
#include "shared/BGSLocalizedString.h"

// @f4 0x1402d37f0  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:286

// src: PC_PDB_2019 0x1402d37f0 (function name and parameters)
// src: PDB 1.10.155 (class, member and method names and layouts of the stand-in types below)

template <class T> class BSScrapArray;
class TESBoundObject;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}



// src: PDB 1.10.155 (keyword-form interface: destructor, HasKeyword and CollectAllKeywords slots; size 0x8)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
    virtual void CollectAllKeywords(BSScrapArray<BGSKeyword const*>& arOutKeywordA, const TBO_InstanceData* apData) const;
};

// src: PDB 1.10.155 (class BGSKeywordForm: bases, primary slots 2-7, members; size 0x20)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual ~BGSKeywordForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm* apOwner);
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual BGSKeyword* GetDefaultKeyword() const;
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
    virtual void CollectAllKeywords(BSScrapArray<BGSKeyword const*>& arOutKeywordA, const TBO_InstanceData* apData) const;

    template <class TFunctor>
    void ForEachKeyword(const TFunctor& arFunctor) const
    {
        for (unsigned int uiIndex = 0; uiIndex < uiNumKeywords; ++uiIndex)
        {
            if (arFunctor(pKeywordsA[uiIndex]) == BSContainer::Stop)
                uiIndex = uiNumKeywords;
        }

        if (BGSKeyword* pDefaultKeyword = GetDefaultKeyword())
            arFunctor(pDefaultKeyword);
    }

    BGSKeyword** pKeywordsA;       // 10
    unsigned int uiNumKeywords;    // 18
};

// src: PDB 1.10.155 (class TESBoundObject: base; size 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

namespace BGSMod
{
    namespace Filter
    {
        enum OP
        {
            OP_FLOAT = 0,
            OP_INT = 1,
            OP_NONE = 0xff
        };

        // src: PDB 1.10.155 (union BGSMod::Filter::TypeUnion: members; size 0x8)
        union TypeUnion
        {
            const char* pcString;
            float f;
            int i;
        };

        // src: PDB 1.10.155 (class BGSMod::Filter::Value: members at their offsets; size 0x10)
        class Value
        {
        public:
            OP eOP;                 // 00
            uint8_t unknown004[0x4];
            TypeUnion uValue;       // 08
        };
    }

    namespace Property
    {
        class Mod;

        // src: PDB 1.10.155 (class BGSMod::Property::BridgeI: virtual slots 0 to 10; size 0x8)
        class BridgeI
        {
        public:
            virtual unsigned int GetPropertyCount() const = 0;
            virtual unsigned int GetPropertyIndex(const char* apPropertyName) const = 0;
            virtual const char* GetPropertyName(unsigned int auiIndex) const = 0;
            virtual const char* GetPropertyDisplayName(unsigned int auiIndex) const = 0;
            virtual const SettingT<GameSettingCollection>* GetPropertyDisplayNameGS(unsigned int auiIndex) const = 0;
            virtual float GetPropertyDisplayScale(unsigned int auiIndex) const = 0;
            virtual bool GetPropertyHigherIsBad(unsigned int auiIndex) const = 0;
            virtual const char* GetViewablePropertyName(unsigned int auiIndex) const = 0;
            virtual void ApplyMods(void* apInstanceData, const BGSObjectInstanceExtra& arExtra, const TESBoundObject* apObj) const = 0;
            virtual void ApplyMods(void* apInstanceData, const Mod* apMod, const TESBoundObject* apObj, unsigned int auiIndex) const = 0;
            virtual bool GetPropertyValue(unsigned int auiIndex, const TBO_InstanceData& arData, Filter::Value& arDest) const = 0;
        };
    }
}

enum OBJECT_TYPE
{
};

enum OBJECT_CATEGORY_TYPE
{
};

// src: PDB 1.10.155 (class IFormFactory: virtual slots 0 to 7, GetFormFactory; size 0x8)
class IFormFactory
{
public:
    virtual ~IFormFactory();
    virtual TESForm* Create() = 0;
    virtual const char* GetFormName() const = 0;
    virtual ENUM_FORM_ID GetFormID() const = 0;
    virtual const char* GetObjectName() const;
    virtual OBJECT_TYPE GetObjectType() const;
    virtual OBJECT_CATEGORY_TYPE GetObjectCategory() const;
    virtual const BGSMod::Property::BridgeI* GetPropertyBridge() const;

    static IFormFactory* GetFormFactory(unsigned char aucType);
};

// src: PDB 1.10.155 (static GetFullName)
class TESFullName
{
public:
    static const char* GetFullName(const TESForm* apObj);
};



// src: PDB 1.10.155 (class template BSStringT specialized for char: members, operator+=; size 0x10)
template <>
class BSStringT<char, -1, DynamicMemoryManagementPol>
{
public:
    BSStringT& operator+=(const char* apString);

    char* pString;                 // 00
    unsigned short sLen;           // 08
    unsigned short sMaxLen;        // 0a
};

// src: PDB 1.10.155 (class BGSInstanceNamingRules: base, member eType; size 0x130)
class BGSInstanceNamingRules : public TESForm
{
public:
    // src: PDB 1.10.155 (class BGSInstanceNamingRules::RuleData: members at their offsets, operator values; size 0x38)
    class RuleData
    {
    public:
        enum Operator
        {
            OP_GTE = 0,
            OP_GT = 1,
            OP_LTE = 2,
            OP_LT = 3,
            OP_EQ = 4,
            OP_COUNT = 5
        };

        BGSLocalizedString strText;                    // 00
        BGSKeywordForm KeywordList;                    // 08
        float fCompareVal;                             // 28
        unsigned char ucPropertyBridgeArrayIndex;      // 2c
        unsigned char ucOperator;                      // 2d
        uint8_t unknown02e[0xa];
    };

    ENUM_FORM_ID eType;       // 20
};

extern char str_empty_11[];    // str_empty_11

struct HasKeywordFunctor
{
    bool& bok;
    const BGSKeywordForm*& pkeywordForm;
    TBO_InstanceData*& apInstanceData;

    BSContainer::ForEachResult operator()(const BGSKeyword* apKeyword) const
    {
        bok = pkeywordForm->HasKeyword(apKeyword, apInstanceData);
        return bok ? BSContainer::Continue : BSContainer::Stop;
    }
};

// The lambda of BGSInstanceNamingRules::GenerateName, written out as the closure the compiler generates (its captures
// and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (class key and size, captures' names, kinds and order, constructor parameters)
class lambda_95f940ff4680e8a1e5c3d56585f46a6c
{
public:
    lambda_95f940ff4680e8a1e5c3d56585f46a6c(bool& _Bok, const BGSKeywordForm*& _PkeywordForm, TBO_InstanceData*& _ApInstanceData,
                                           const BGSInstanceNamingRules* _This, const TESBoundObject& _ArObj,
                                           BSStringT<char, -1, DynamicMemoryManagementPol>& _ArOut, bool& _BvalidName);

    BSContainer::ForEachResult operator()(const BGSInstanceNamingRules::RuleData& arData) const;

    bool& bok;                                                      // 00
    const BGSKeywordForm*& pkeywordForm;                            // 08
    TBO_InstanceData*& apInstanceData;                              // 10
    const BGSInstanceNamingRules* __this;                           // 18
    const TESBoundObject& arObj;                                    // 20
    BSStringT<char, -1, DynamicMemoryManagementPol>& arOut;         // 28
    bool& bvalidName;                                               // 30
};

// src: PC_PDB_2019 0x1402d37f0 (the lambda's call operator)
BSContainer::ForEachResult lambda_95f940ff4680e8a1e5c3d56585f46a6c::operator()(const BGSInstanceNamingRules::RuleData& arData) const
{
    BSContainer::ForEachResult eResult;
    if (arData.KeywordList.uiNumKeywords == 0)
    {
        bok = true;
    }
    else
    {
        HasKeywordFunctor kFunctor = { bok, pkeywordForm, apInstanceData };
        arData.KeywordList.ForEachKeyword(kFunctor);
    }

    if (bok)
    {
        IFormFactory* pFormFactory = IFormFactory::GetFormFactory(static_cast<unsigned char>(__this->eType));
        if (pFormFactory)
        {
            const BGSMod::Property::BridgeI* pPropertyBridge = pFormFactory->GetPropertyBridge();
            if (pPropertyBridge)
            {
                const unsigned int uiPropertyCount = pPropertyBridge->GetPropertyCount();
                if (arData.ucPropertyBridgeArrayIndex < uiPropertyCount)
                {
                    bok = false;
                    BGSMod::Filter::Value rdestFilterValue;
                    rdestFilterValue.eOP = BGSMod::Filter::OP_NONE;
                    rdestFilterValue.uValue.pcString = 0;
                    if (pPropertyBridge->GetPropertyValue(arData.ucPropertyBridgeArrayIndex, *apInstanceData, rdestFilterValue))
                    {
                        const float fValue = rdestFilterValue.eOP == BGSMod::Filter::OP_FLOAT ? rdestFilterValue.uValue.f : static_cast<float>(rdestFilterValue.uValue.i);
                        switch (arData.ucOperator)
                        {
                        case BGSInstanceNamingRules::RuleData::OP_GTE:
                            bok = fValue >= arData.fCompareVal;
                            break;
                        case BGSInstanceNamingRules::RuleData::OP_GT:
                            bok = fValue > arData.fCompareVal;
                            break;
                        case BGSInstanceNamingRules::RuleData::OP_LTE:
                            bok = fValue <= arData.fCompareVal;
                            break;
                        case BGSInstanceNamingRules::RuleData::OP_LT:
                            bok = fValue < arData.fCompareVal;
                            break;
                        case BGSInstanceNamingRules::RuleData::OP_EQ:
                            bok = fValue == arData.fCompareVal;
                            break;
                        }
                }
                }
            }
        }
    }

    if (bok)
    {
        const char* pcText = arData.strText.QString();
        if (pcText && *pcText == '*')
            pcText = TESFullName::GetFullName(&arObj);

        bok = false;
        for (const char* pcCurr = pcText; !bok && pcCurr && *pcCurr; ++pcCurr)
            bok = *pcCurr != ' ' && *pcCurr != '-';

        if (bok)
        {
            if (arOut.sLen != 0)
                arOut += str_empty_11;
            arOut += pcText;
            bvalidName = true;
        }

        eResult = BSContainer::Stop;
    }
    else
    {
        eResult = BSContainer::Continue;
    }
    return eResult;
}
