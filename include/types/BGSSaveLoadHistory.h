// BGSSaveLoadHistory: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class BGSSaveLoadFile;

class BGSSaveLoadHistory
{
public:
    void Clear(bool);
    void AddNote(const char *, ...);
    void AddNoteVarArgs(const char *, char *);
    void Save(BGSSaveLoadFile *);
    void Load(BGSSaveLoadFile *);
    void Rewind(unsigned int);
    void AddHistory(BGSSaveLoadHistory *);
    unsigned int GetCount();
    const char *GetNote(unsigned int);
    void Swap(BGSSaveLoadHistory &);

    BSTArray<char *,BSTArrayHeapAllocator> Notes;   // 0x0
};   // 0x18
