// BGSPackageDataNameMap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"

class TESFile;

class BGSPackageDataNameMap : public BSIntrusiveRefCounted
{
public:
    bool Compare(BGSPackageDataNameMap &) const;
    void Copy(BGSPackageDataNameMap &);
    const char *GetName(unsigned char) const;
    void SetPublic(unsigned char, bool);
    void Load(TESFile *);

    __declspec(align(8)) uint8_t NameMap[0x18];   // BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>, 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool Remove(unsigned char);
    void SetName(unsigned char, const char *);
};   // 0x20
