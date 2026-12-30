// BGSListForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "ENUM_FORM_ID.h"
#include "TESForm.h"

class BGSLoadFormBuffer;
class TESFile;
class TESForm;

class BGSListForm : public TESForm
{
public:
    virtual ~BGSListForm();
    virtual void ClearData();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
    int GetItemIndex(const TESForm *) const;
    const TESForm *GetItemAtIndex(unsigned int) const;
    TESForm *GetItemAtIndex(unsigned int);
    TESForm *GetItemAtFormListIndex(unsigned int);
    bool ContainsOnlyType(ENUM_FORM_ID) const;
    unsigned int QSizeOfArray() const;
    void RemoveAllScriptAddedForms();
    void AddScriptAddedForm(TESForm *);
    void RemoveScriptAddedForm(TESForm *);
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual void Revert(BGSLoadFormBuffer *);

    BSTArray<TESForm *,BSTArrayHeapAllocator> ArrayOfForms;   // 0x20
    BSTArray<unsigned int,BSTArrayHeapAllocator> *pScriptAddedTempFormA;   // 0x38
    unsigned int iScriptAddedFormCount;   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool ContainsItem(const TESForm *) const;
    unsigned int QScriptAddedTempFormCount() const;
    TESForm *FindItemAtIndex(unsigned int) const;
};   // 0x48
