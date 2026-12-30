// FormComponentCollection: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BaseFormComponent;
class TESForm;

class FormComponentCollection
{
public:
    void InitFormComponentArray(TESForm *);
    void InitializeDataAllComponents();
    void ClearDataAllComponents();
    void InitAllComponents(TESForm *);

    BaseFormComponent *pFCArray[46];   // 0x0
};   // 0x170
