// hkbStateChooserWrapper: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbCustomIdSelector.h"

class hkbContext;
class hkbNode;
class hkbStateChooser;

class hkbStateChooserWrapper : public hkbCustomIdSelector
{
public:
    virtual ~hkbStateChooserWrapper();
    virtual bool canSelect(int);
    virtual int selectCustomId(const hkbContext &, const hkbNode &, int);

    hkbStateChooser *m_wrappedChooser;   // 0x10
};   // 0x18
