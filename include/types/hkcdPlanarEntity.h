// hkcdPlanarEntity: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkClass;
struct hkGeometry;
class hkcdPlanarEntityDebugger;

class hkcdPlanarEntity : public hkReferencedObject
{
public:
    virtual ~hkcdPlanarEntity();
    virtual void extractGeometry(hkGeometry &) const;
    static const hkClass &staticClass();
    const hkcdPlanarEntityDebugger *getDebugger() const;
    hkcdPlanarEntityDebugger *accessDebugger();
    void addTrace(const char *) const;

    __declspec(align(8)) uint8_t m_debugger[0x8];   // hkRefPtr<hkcdPlanarEntityDebugger>, 0x10
};   // 0x18
