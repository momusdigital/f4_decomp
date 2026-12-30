// hkcdPlanarEntityDebugger: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

struct hkGeometry;
class hkcdPlanarEntity;

class hkcdPlanarEntityDebugger : public hkReferencedObject
{
public:
    virtual ~hkcdPlanarEntityDebugger();
    virtual void addTrace(const char *, const hkcdPlanarEntity *);
    virtual int addGeometry(const char *, const hkGeometry *);
};   // 0x10
