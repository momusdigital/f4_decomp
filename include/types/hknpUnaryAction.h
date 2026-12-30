// hknpUnaryAction: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"
#include "types/hknpAction.h"

struct hknpBodyId;

class hkClass;
class hknpUnaryAction : public hknpAction
{
public:
    virtual ~hknpUnaryAction();
    virtual void getBodies(const hknpBodyId *&, int &) const;
    virtual void removeBody(hknpBodyId);

    hknpBodyId m_bodyId;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x20
