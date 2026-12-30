// ExtraInputEnableLayer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;

class ExtraInputEnableLayer : public BSExtraData
{
public:
    virtual ~ExtraInputEnableLayer();
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);

    __declspec(align(8)) uint8_t pLayer[0x8];   // BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>, 0x18
};   // 0x20
