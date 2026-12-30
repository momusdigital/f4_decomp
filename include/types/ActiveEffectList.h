// ActiveEffectList: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class ActiveEffect;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;

class ActiveEffectList
{
public:
    void Insert(ActiveEffect &);
    void Remove(ActiveEffect &);
    void Save(BGSSaveFormBuffer *) const;
    void Load(BGSLoadFormBuffer *);
    void FinishLoad(BGSLoadFormBuffer *);
    void Revert(BGSLoadFormBuffer *);

    __declspec(align(8)) uint8_t DataA[0x18];   // BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAlloca, 0x0
    unsigned char ucIterating;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsInList(ActiveEffect *) const;
};   // 0x20
