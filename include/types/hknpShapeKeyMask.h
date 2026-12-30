// hknpShapeKeyMask: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

struct hknpShapeKeyMask : public hkBaseObject
{
public:
    virtual ~hknpShapeKeyMask();
    virtual void setShapeKeyEnabled(unsigned int, bool);
    virtual bool commitChanges();
    virtual bool isShapeKeyEnabled(unsigned int) const;
    virtual int calcSize() const;
};   // 0x8
