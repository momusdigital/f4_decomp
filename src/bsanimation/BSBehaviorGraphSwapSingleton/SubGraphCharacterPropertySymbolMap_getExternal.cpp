#include "f4_common.h"
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x1416f5220
// `anonymous namespace'::SubGraphCharacterPropertySymbolMap::getExternal (BSAnimation/BSBehaviorGraphSwapSingleton.cpp):
// maps a sub-graph character property ID to the parent character's ID with the same property name (-1 if none).

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    const char* pData;
};

bool operator==(const BSFixedString& arLHS, const char* apRHS);

extern const char str_empty[];   // ""


// src: Havok (hkArray<hkStringPtr>, reduced)
struct hkStringPtrArray
{
    int getSize() const { return m_size; }
    const hkStringPtr& operator[](int i) const { return m_data[i]; }

    hkStringPtr* m_data;          // 00
    int m_size;                   // 08
    int m_capacityAndFlags;       // 0C
};

// src: Havok (hkbCharacterStringData, reduced)
struct hkbCharacterStringData
{
    char unk00[0x40];
    hkStringPtrArray m_characterPropertyNames;   // 40
};

// src: Havok (hkbCharacterSetup, reduced)
struct hkbCharacterSetup
{
    char unk00[0x68];
    hkbCharacterStringData* m_stringData;        // 68
};

// src: Havok (hkbSymbolIdMap, reduced)
class hkbSymbolIdMap
{
public:
    virtual ~hkbSymbolIdMap();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual int getExternal(int internalId) const;   // 04
};

// src: Havok (hkbCharacter, reduced)
struct hkbCharacter
{
    char unk00[0xC8];
    hkbCharacterSetup* m_setup;                  // C8
    char unkD0[0x108 - 0xD0];
    hkbSymbolIdMap* m_characterPropertyIdMap;    // 108
};

// src: PC_PDB_2019 (BShkbAnimationGraph, reduced)
struct BShkbAnimationGraph
{
    char unk00[0x248];
    hkbCharacter* pCharacter;                    // 248
};

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::SubGraphCharacterPropertySymbolMap)
    class SubGraphCharacterPropertySymbolMap : public hkbSymbolIdMap
    {
    public:
        virtual int getExternal(int aiInternalID) const throw();

        char unk08[0x30 - 0x08];
        BShkbAnimationGraph* pParentGraph;       // 30
        hkbCharacter* pSubGraphCharacter;        // 38
        char unk40[0x48 - 0x40];
        hkbCharacter* pIDMapCharacter;           // 48
    };

    int SubGraphCharacterPropertySymbolMap::getExternal(int aiInternalID) const throw()
    {
        hkbSymbolIdMap* pIdMap = pIDMapCharacter->m_characterPropertyIdMap;
        int iID = pIdMap ? pIdMap->getExternal(aiInternalID) : aiInternalID;

        hkbCharacterSetup* pSubSetup = pSubGraphCharacter->m_setup;
        const char* pName;
        if (pSubSetup && pSubSetup->m_stringData && iID < pSubSetup->m_stringData->m_characterPropertyNames.getSize())
            pName = pSubSetup->m_stringData->m_characterPropertyNames[iID].cString();
        else
            pName = str_empty;
        BSFixedString characterPropertyName(pName);

        hkbCharacter* pParent = pParentGraph->pCharacter;
        hkbCharacterStringData* pParentData;
        if (pParent && pParent->m_setup)
            pParentData = pParent->m_setup->m_stringData;
        else
            pParentData = 0;
        int iResult = -1;
        for (int i = 0; pParentData && i < pParentData->m_characterPropertyNames.getSize() && iResult == -1; ++i)
        {
            if (characterPropertyName == pParentData->m_characterPropertyNames[i].cString())
                iResult = i;
        }
        return iResult;
    }
}
