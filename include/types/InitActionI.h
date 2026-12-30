// InitActionI: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class ExtraInitActions;
class TESObjectREFR;

class InitActionI
{
public:
    virtual ~InitActionI();
    virtual unsigned int OnInit(TESObjectREFR &);
    virtual unsigned int OnDetach(TESObjectREFR &);
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void LoadGame(BGSLoadFormBuffer *, ExtraInitActions &);
    virtual void OnFinishLoadGame(TESObjectREFR &);
    virtual unsigned int GetType() const;

    __declspec(align(8)) uint8_t upNext[0x8];   // std::unique_ptr<InitActionI,std::default_delete<InitActionI> >, 0x8
};   // 0x10
