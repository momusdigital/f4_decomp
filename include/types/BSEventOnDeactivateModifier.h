// BSEventOnDeactivateModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkbEventProperty.h"
#include "types/hkbModifier.h"

class hkbContext;

class BSEventOnDeactivateModifier : public hkbModifier
{
public:
    virtual ~BSEventOnDeactivateModifier();
    virtual void deactivate(const hkbContext &);

    hkbEventProperty m_event;   // 0x58
};   // 0x68
