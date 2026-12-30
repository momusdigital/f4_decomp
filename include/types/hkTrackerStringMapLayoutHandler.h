// hkTrackerStringMapLayoutHandler: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkTrackerLayoutHandler.h"

class hkTrackerLayoutCalculator;
class hkTrackerTypeTreeNode;

class hkTrackerStringMapLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual ~hkTrackerStringMapLayoutHandler();
    virtual unsigned __int64 getSize(const hkTrackerTypeTreeNode *, hkTrackerLayoutCalculator *);
};   // 0x10
