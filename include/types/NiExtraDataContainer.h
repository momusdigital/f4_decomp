// NiExtraDataContainer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiExtraData.h"
#include "NiPointer.h"

class BSFixedString;
class NiCloningProcess;
class NiExtraData;
class NiStream;

class NiExtraDataContainer
{
public:
    NiExtraDataContainer *Clone(NiCloningProcess &);
    unsigned int GetSize() const;
    NiExtraData *GetAt(unsigned int) const;
    NiExtraData *FindExtra(const BSFixedString &) const;
    int FindIndex(const BSFixedString &) const;
    bool RemoveExtra(const BSFixedString &);
    void MoveExtras(NiExtraDataContainer &);
    void LinkObject(NiStream &, unsigned int);
    void SaveBinary(NiStream &);
    void CheckLargeSize() const;

    BSTArray<NiPointer<NiExtraData>,BSTArrayHeapAllocator> ExtraA;   // 0x0
    BSReadWriteLock Lock;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ProcessClone(NiCloningProcess &);
    bool Remove(unsigned int);
    void Add(NiExtraData *);
    void RegisterStreamables(NiStream &);
};   // 0x20
