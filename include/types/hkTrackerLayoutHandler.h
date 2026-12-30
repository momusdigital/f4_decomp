// hkTrackerLayoutHandler: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkTrackerLayoutCalculator;
class hkTrackerTypeTreeNode;

class hkTrackerLayoutHandler : public hkReferencedObject
{
public:
    virtual ~hkTrackerLayoutHandler();
    virtual void getReferences();
    virtual unsigned __int64 getSize(const hkTrackerTypeTreeNode *, hkTrackerLayoutCalculator *);
};   // 0x10
