// BGSSoundKeywordMapping: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"

class BGSSoundDescriptorForm;
class TESFile;

class BGSSoundKeywordMapping : public TESForm
{
public:
    virtual ~BGSSoundKeywordMapping();
    virtual void ClearData();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();

    __declspec(align(8)) uint8_t KeywordSet[0x30];   // BSTSet<BGSKeyword *,BSTScatterTableDefaultHashPolicy>, 0x20
    __declspec(align(8)) uint8_t ReverbDescMap[0x30];   // BSTHashMap<unsigned int,BGSSoundDescriptorForm *,BSTDefaultScatterTable>, 0x50
    BGSSoundDescriptorForm *pDescriptor;   // 0x80
    BGSSoundDescriptorForm *pExteriorTail;   // 0x88
    BGSSoundDescriptorForm *pVATSDescriptor;   // 0x90
    float fVATSDescThreshold;   // 0x98
};   // 0xa0
