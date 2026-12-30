// BGSDamageType: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"

class ActorValueInfo;
class TESFile;

class BGSDamageType : public TESForm
{
public:
    virtual ~BGSDamageType();
    const ActorValueInfo *QResistance() const;
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();

    __declspec(align(8)) uint8_t kData[0x10];   // BGSDamageType::Data, 0x20
};   // 0x30
