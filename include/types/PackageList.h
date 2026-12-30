// PackageList: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSimpleList.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"

class TESForm;
class TESPackage;

class PackageList
{
public:
    bool MovePackage(TESPackage *, bool);
    void InsertPackageAt(TESPackage *, TESPackage *, bool);
    void InitItem(TESForm *);
    static bool GetIsValidPackage(TESPackage *, BSStringT<char,-1,DynamicMemoryManagementPol> &, TESForm *);

    BSSimpleList<TESPackage *> listPackages;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool HasPackage(TESPackage *);
    void AddPackage(TESPackage *);
    void RemovePackage(TESPackage *);
    void FreePackageList();
    void Copy(PackageList *);
};   // 0x10
