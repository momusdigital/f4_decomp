// hkbBoolVariableSequencedData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbSequencedData.h"

class hkbContext;
class hkbEventQueue;
class hkbSequence;
class hkbSymbolIdMap;

class hkbBoolVariableSequencedData : public hkbSequencedData
{
public:
    virtual ~hkbBoolVariableSequencedData();
    virtual void update(hkbSequence *, const hkbContext &, float, hkbEventQueue &, hkbSymbolIdMap *, hkbSymbolIdMap *, int &);

    __declspec(align(8)) uint8_t m_samples[0x10];   // hkArray<hkbBoolVariableSequencedData::Sample,hkContainerHeapAllocator>, 0x10
    int m_variableIndex;   // 0x20
};   // 0x28
