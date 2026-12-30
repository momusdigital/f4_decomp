// BGSSaveLoadReferencesMap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"

class BGSReconstructFormsInAllFilesMap;
class NiPoint3;
class TESObjectCELL;

class BGSSaveLoadReferencesMap
{
public:
    void Clear();
    void AddMovedReference(unsigned int);
    bool RemoveMovedReference(unsigned int);
    void AddReference(unsigned int, unsigned int, const NiPoint3 &);
    void AddReference(unsigned int, unsigned int);
    void RemoveReference(unsigned int, unsigned int, const NiPoint3 &);
    void RemoveReference(unsigned int, unsigned int);
    void LoadReferencesForCell(TESObjectCELL *, BGSReconstructFormsInAllFilesMap *);
    void LoadChangedReference(unsigned int, BGSReconstructFormsInAllFilesMap *);

    __declspec(align(8)) uint8_t MovedReferencesMap[0x30];   // BSTHashMap<unsigned int,unsigned int,BSTDefaultScatterTable>, 0x0
    __declspec(align(8)) uint8_t InteriorReferencesMap[0x30];   // BGSCellNumericIDArrayMap, 0x30
    __declspec(align(8)) uint8_t WorldspaceReferencesMap[0x30];   // BSTHashMap<unsigned int,BGSCellNumericIDArrayMap *,BSTDefaultScatterTable>, 0x60
    BSSpinLock Lock;   // 0x90

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetMovedReference(unsigned int) const;
};   // 0x98
