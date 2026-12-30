// ContainerItemExtra: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESFile;
class TESForm;
class TESGlobal;

class TESFaction;
class TESNPC;
class ContainerItemExtra
{
public:
    bool Load(TESFile *);
    void InitItem(TESForm *);
    bool Compare(const ContainerItemExtra *) const;
    void Copy(const ContainerItemExtra *);
    bool IsDefault() const;
    void AdjustHealthPercent(float);

    TESForm *pOwnerForm;   // 0x0
    union
    {
        TESGlobal *pOwnerGlobal;   // 0x8
        int iOwnerRank;   // 0x8
        void *pUnion;   // 0x8
    };
    float fHealthMult;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsEmpty() const;
    TESForm *GetOwnerForm();
    TESNPC *GetOwnerNPC();
    void SetOwnerNPC(TESNPC *);
    TESGlobal *GetOwnerGlobal();
    void SetOwnerGlobal(TESGlobal *);
    TESFaction *GetOwnerFaction();
    void SetOwnerFaction(TESFaction *);
    int GetOwnerFactionRank();
    void SetOwnerFactionRank(int);
    static bool CanFormHaveHealthData(TESForm *);
};   // 0x18
