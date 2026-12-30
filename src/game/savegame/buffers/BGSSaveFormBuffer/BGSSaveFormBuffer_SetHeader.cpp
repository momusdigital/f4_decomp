#include "f4_common.h"

// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)
#include <pshpack1.h>
#include "ENUM_FORM_ID.h"
#include "TESForm.h"
#include "shared/BGSChangeFlags.h"
#include "types/BGSSaveLoadFormInfo.h"
#include "types/BGSSaveGameBuffer.h"



class BGSNumericIDIndex
{
public:
    void SetNumericID(unsigned int id);
};


class BGSSaveLoadFormHeader
{
public:
    BGSNumericIDIndex NumericIDIndex;
    uint8_t unknown001[2];
    BGSChangeFlags ChangeFlags;
    BGSSaveLoadFormInfo FormInfo;
    uint8_t Version;
};


class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    BGSSaveLoadFormHeader Header;
    uint8_t unknown021[7];
    TESForm* pForm;
public:
    void SetHeader(unsigned int formID, BGSChangeFlags changeFlags, ENUM_FORM_ID formType, uint8_t version);
};

#include <poppack.h>

void BGSSaveFormBuffer::SetHeader(unsigned int aiFormID, BGSChangeFlags aiChangeFlags, ENUM_FORM_ID aeFormType, uint8_t acVersion)
{
    Header.NumericIDIndex.SetNumericID(aiFormID);
    Header.ChangeFlags = aiChangeFlags;
    Header.FormInfo.SetFormType(aeFormType);
    Header.Version = acVersion;
}
