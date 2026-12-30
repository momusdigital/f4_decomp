// hkbCustomIdSelector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkbContext;
class hkbNode;

class hkbCustomIdSelector : public hkReferencedObject
{
public:
    virtual ~hkbCustomIdSelector();
    virtual bool canSelect(int);
    virtual int selectCustomId(const hkbContext &, const hkbNode &, int);
};   // 0x10
