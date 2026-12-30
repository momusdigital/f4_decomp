#pragma once
#include "f4_common.h"

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSSaveFormBuffer;
class IPackageData;
class TESFile;
class TESForm;
class BGSLoadFormBuffer;
class BGSPackageDataList
{
public:
    uint8_t pad00[0x18];

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Load(TESFile *, unsigned int);
    void InitItems(TESForm *);
    void Copy(const BGSPackageDataList &);
    IPackageData *GetByUID(unsigned char) const;
    void RemoveByUID(unsigned char);
    unsigned char Add(IPackageData *, unsigned char);
    unsigned char GetUIDForData(const IPackageData *) const;
    bool MoveTowardFront(const IPackageData *);
    void DeleteData();
    bool QUsesCurrLoc() const;
    void SaveGame(BGSSaveFormBuffer *, const BGSPackageDataList *);
    void SaveGameAllData(BGSSaveFormBuffer *);
    unsigned char GetNextUID();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Remove(const IPackageData *);
    bool SetByUID(unsigned char, IPackageData *);
    bool MoveTowardEnd(const IPackageData *);
    void LoadGame(BGSLoadFormBuffer *);
};
