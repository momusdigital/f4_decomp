// ExtraSayTopicInfoOnceADay: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSSimpleList.h"

class SayOnceTopicInfos;

class ExtraSayTopicInfoOnceADay : public BSExtraData
{
public:
    virtual ~ExtraSayTopicInfoOnceADay();

    BSSimpleList<SayOnceTopicInfos *> *pListofSaidOnceTopicInfos;   // 0x18
};   // 0x20
