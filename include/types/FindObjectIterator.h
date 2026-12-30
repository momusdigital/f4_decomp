// FindObjectIterator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "ENUM_FORM_ID.h"
#include "NiPoint3.h"

class TESBoundObject;

class FindObjectIterator
{
public:
    ENUM_FORM_ID eFormType;   // 0x0
    TESBoundObject *pObject;   // 0x8
    __declspec(align(4)) uint8_t hActivatingRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x10
    __declspec(align(4)) uint8_t hCurrentRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x14
    float fCurrentDistanceSquared;   // 0x18
    __declspec(align(8)) uint8_t ObjectArray[0x20];   // BSScrapArray<FindObjectIterator::ObjectData>, 0x20
    NiPoint3 SearchCenter;   // 0x40
    float fSearchRadius;   // 0x4c
};   // 0x50
