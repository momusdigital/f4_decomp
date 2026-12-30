// ExtraReferenceHandles: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BSExtraData;

class ExtraReferenceHandles : public BSExtraData
{
public:
    virtual ~ExtraReferenceHandles();
    virtual bool CompareImpl(const BSExtraData &) const;

    __declspec(align(4)) uint8_t hOriginalRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x18
    __declspec(align(4)) uint8_t hContainerRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x1c
};   // 0x20
