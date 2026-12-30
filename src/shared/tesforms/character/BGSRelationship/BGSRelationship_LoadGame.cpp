#include "TESForm.h"
#include "Setting.h"
#include <typeinfo>
#include "types/BGSAssociationType.h"

// src: PC_PDB_2019 0x140588df0

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 aulValue, unsigned int auiSeed);
}

class TESNPC;

class BGSLoadGameBuffer {
public:
    bool LoadFormID(unsigned int& aruiFormID);
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiEndianSize);

    unsigned char unknown0[0x40];
    unsigned int uiFlags;   // 0x40: bit 1 = the form's packed data was saved

    bool QFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

bool TESForm_IsCreated(const TESForm* apForm);
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

class BGSRelationship;

// Every relationship, keyed by its two NPCs' form IDs (larger one high).
class RelationshipMap {
public:
    struct NoOpPreviousValueFunctor {
    };

    bool BSTScatterTableKernel_SetAt_uint64_BGSRelationship_NoOpPreviousValueFunctor(void* apEntries, unsigned int auiHash, const unsigned __int64& arKey, BGSRelationship* const& arValue, NoOpPreviousValueFunctor& arFunctor);
    void BSTScatterTableBase_Rehash_BGSRelationship();

    void Insert(const unsigned __int64& arKey, BGSRelationship* const& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        NoOpPreviousValueFunctor kFunctor;
        const unsigned int uiKeyHash = uiHash;
        while (!BSTScatterTableKernel_SetAt_uint64_BGSRelationship_NoOpPreviousValueFunctor(pEntries, uiKeyHash, arKey, arValue, kFunctor)) {
            BSTScatterTableBase_Rehash_BGSRelationship();
        }
    }

    unsigned char unknown0[0x20];
    void* pEntries;   // 0x20
};

extern RelationshipMap BGSRelationship_RelationshipMap_at_8;

class BGSRelationship : public TESForm {
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    TESNPC* pNPC1;                      // 0x20
    TESNPC* pNPC2;                      // 0x28
    BGSAssociationType* pAssocType;     // 0x30
    unsigned int uiPackedData;          // 0x38
};

void BGSRelationship::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    MemoryContextScope Context(0x62);
    TESForm::LoadGame(apLoadGameBuffer);
    if (TESForm_IsCreated(this)) {
        unsigned int uitempID1 = 0;
        apLoadGameBuffer->LoadFormID(uitempID1);
        pNPC1 = reinterpret_cast<TESNPC*>(static_cast<unsigned __int64>(uitempID1));
        unsigned int uitempID2 = 0;
        apLoadGameBuffer->LoadFormID(uitempID2);
        pNPC2 = reinterpret_cast<TESNPC*>(static_cast<unsigned __int64>(uitempID2));
        {
            unsigned int uiAssocID = 0;
            apLoadGameBuffer->LoadFormID(uiAssocID);
            pAssocType = dynamic_cast<BGSAssociationType*>(TESForm_GetFormByNumericID(uiAssocID));
        }
        if (pNPC1 && pNPC2) {
            BGSRelationship* pThis = this;
            unsigned int uiLow = uitempID2;
            unsigned int uiHigh = uitempID1;
            if (uiHigh < uiLow) {
                uiLow = uitempID1;
                uiHigh = uitempID2;
            }
            unsigned __int64 uiKey = (static_cast<unsigned __int64>(uiHigh) << 32) | uiLow;
            BGSRelationship_RelationshipMap_at_8.Insert(uiKey, pThis);
        }
    }
    if (apLoadGameBuffer->QFlag(1)) {
        apLoadGameBuffer->LoadDataEndian(&uiPackedData, 4, 4);
    }
}
