// TESLeveledList: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "ENUM_FORM_ID.h"

class BaseFormComponent;
class ContainerItemExtra;
struct INSTANCE_FILTER;
struct LEVELED_OBJECT;
class TESForm;
class TESGlobal;

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESLeveledList : public BaseFormComponent
{
public:
    virtual ~TESLeveledList();
    virtual unsigned char GetChanceNone();
    virtual bool GetMultCalc();
    virtual int GetMaxLevelDifference();
    virtual const char *GetOverrideName();
    virtual bool GetCanContainFormsOfType(ENUM_FORM_ID) const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    void SetChanceNone(unsigned char);
    bool GetCalcAllBelow();
    bool GetUseAll();
    TESGlobal *GetSpecialGlobal() const;
    void SetSpecialGlobal(TESGlobal *);
    unsigned int QMaxListIndex() const;
    void AddKeywordChancesToInstanceFilter(INSTANCE_FILTER &) const;
    void FreeLeveledList();
    LEVELED_OBJECT *AddLeveledObject(unsigned short, unsigned short, unsigned char, TESForm *, ContainerItemExtra *);
    void AppendPointerToScriptAddedList(LEVELED_OBJECT *);
    virtual void CopyComponent(BaseFormComponent *);
    virtual void InitComponent(TESForm *);
    static TESLeveledList *GetFormAsLeveledList(TESForm *);
    bool HasObject(unsigned int);
    void RemoveAllScriptAddedLeveledObjects();
    void AddScriptAddedLeveledObject(TESForm *, unsigned short, unsigned short, TESForm *);
    void CalculateCurrentForm(unsigned short, TESForm *&, unsigned short &, ContainerItemExtra *&, INSTANCE_FILTER &, bool, int, bool, bool);
    void AllocateNewLeveledListArray(unsigned char);

    TESGlobal *pChanceGlobal;   // 0x8
    void *pKeywordChanceA;   // BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator> *, 0x10
    LEVELED_OBJECT *pLeveledListA;   // 0x18
    LEVELED_OBJECT **pScriptAddedListA;   // 0x20
    unsigned char ucScriptListCount;   // 0x28
    unsigned char ucBaseListCount;   // 0x29
    unsigned char cChanceNone;   // 0x2a
    unsigned char cLLFlags;   // 0x2b
    unsigned char cMaxUseAllCount;   // 0x2c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned char QLeveledListSize() const;
    unsigned char QScriptAddedListSize() const;
    void *QKeywordChanceData() const;
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);
    void Revert(BGSLoadFormBuffer *);
};   // 0x30
