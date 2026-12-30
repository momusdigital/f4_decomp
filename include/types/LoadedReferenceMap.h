// LoadedReferenceMap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"

class TESObjectREFR;

class LoadedReferenceMap
{
public:
    void AddReference(TESObjectREFR *);
    bool RemoveReference(TESObjectREFR *);
    unsigned int GetCount();

    BSReadWriteLock Lock;   // 0x0
    __declspec(align(8)) uint8_t ReferenceMap[0x30];   // BSTHashMap<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTDe, 0x8
};   // 0x38
