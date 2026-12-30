// BSInstanceTriShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/BSTriShape.h"

class NiRTTI;

class BSInstanceTriShape : public BSTriShape
{
public:
    virtual ~BSInstanceTriShape();
    virtual void BeginAddingInstances(unsigned int);
    virtual void AddInstances(unsigned int, unsigned short *);
    virtual void DoneAddingInstances(BSTArray<unsigned int,BSTArrayHeapAllocator> &);
    virtual bool GetIsAddingInstances() const;
    virtual unsigned int AddGroup(unsigned int, unsigned short *, unsigned int, float);
    virtual void RemoveGroup(unsigned int);
    virtual const NiRTTI *GetRTTI() const;
};   // 0x170
