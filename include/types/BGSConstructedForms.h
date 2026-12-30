// BGSConstructedForms: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

struct ConstructFormData;

class TESForm;
class BGSConstructedForms
{
public:
    void SetAllocSize(unsigned int);

    BSTArray<ConstructFormData,BSTArrayHeapAllocator> FormsArray[3];   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Clear();
    void AddFormData(ConstructFormData &);
    bool FindForm(unsigned int) const;
    bool FindForm(TESForm *) const;
};   // 0x48
