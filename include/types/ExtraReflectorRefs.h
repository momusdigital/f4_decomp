// ExtraReflectorRefs: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BSExtraData;
class TESForm;
class TESObjectREFR;

class ExtraReflectorRefs : public BSExtraData
{
public:
    virtual ~ExtraReflectorRefs();
    void InitItem(TESForm *);
    void Copy(BSExtraData *);
    void ClearReferenceData();
    void AddReference(TESObjectREFR *);

    __declspec(align(8)) uint8_t RefList[0x18];   // BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocato, 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void RemoveReference(TESObjectREFR *);
};   // 0x30
