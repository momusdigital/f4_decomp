// hkStaticClassNameRegistry: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkClassNameRegistry.h"

class hkClass;

class hkStaticClassNameRegistry : public hkClassNameRegistry
{
public:
    virtual ~hkStaticClassNameRegistry();
    virtual const char *getName() const;
    virtual const hkClass *getClassByName(const char *) const;
    void checkIfReady() const;

    const char *m_name;   // 0x10
    const hkClass **m_classes;   // 0x18
    int m_classVersion;   // 0x20
    unsigned int m_ready;   // 0x24
};   // 0x28
