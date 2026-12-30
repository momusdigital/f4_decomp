// ExtraInitActions: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class InitActionI;
class TESObjectREFR;

class ExtraInitActions : public BSExtraData
{
public:
    virtual ~ExtraInitActions();
    InitActionI *Find(unsigned int) const;
    bool Remove(InitActionI *);
    static void RemoveAction(TESObjectREFR &, InitActionI *);
    static ExtraInitActions *GetOrCreate(TESObjectREFR &);
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);

    __declspec(align(8)) uint8_t upHead[0x8];   // std::unique_ptr<InitActionI,std::default_delete<InitActionI> >, 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QEmpty() const;
    void OnInit(TESObjectREFR &);
    void OnDetach(TESObjectREFR &);
    void FinishLoadGame(TESObjectREFR &);
};   // 0x20
