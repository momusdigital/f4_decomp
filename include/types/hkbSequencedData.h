// hkbSequencedData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkbContext;
class hkbEventQueue;
class hkbSequence;
class hkbSymbolIdMap;

class hkbSequencedData : public hkReferencedObject
{
public:
    virtual ~hkbSequencedData();
    virtual void update(hkbSequence *, const hkbContext &, float, hkbEventQueue &, hkbSymbolIdMap *, hkbSymbolIdMap *, int &);
};   // 0x10
