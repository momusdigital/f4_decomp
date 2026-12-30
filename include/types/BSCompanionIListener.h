// BSCompanionIListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSCompanionConnection;

class BSCompanionIListener
{
public:
    virtual ~BSCompanionIListener();
    virtual BSCompanionConnection *Accept(bool &);
    static BSCompanionIListener *Create();
};   // 0x8
