// hkbEventSequencedData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbSequencedData.h"

class hkbContext;
class hkbEventQueue;
class hkbSequence;
class hkbSymbolIdMap;

class hkbEventSequencedData : public hkbSequencedData
{
public:
    virtual ~hkbEventSequencedData();
    virtual void update(hkbSequence *, const hkbContext &, float, hkbEventQueue &, hkbSymbolIdMap *, hkbSymbolIdMap *, int &);

    __declspec(align(8)) uint8_t m_events[0x10];   // hkArray<hkbEventSequencedData::SequencedEvent,hkContainerHeapAllocator>, 0x10
};   // 0x20
