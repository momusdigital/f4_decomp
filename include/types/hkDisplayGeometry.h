// hkDisplayGeometry: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkTransformf.h"

struct hkGeometry;
class hkTransformf;

class hkDisplayGeometry : public hkReferencedObject
{
public:
    virtual ~hkDisplayGeometry();
    virtual void buildGeometry();
    virtual void getWireframeGeometry();
    hkGeometry *getGeometry();
    const hkGeometry *getGeometry() const;
    const hkTransformf &getTransform() const;
    void setTransform(const hkTransformf &);
    int getType() const;

    hkGeometry *m_geometry;   // 0x10
    hkTransformf m_transform;   // 0x20
    int m_type;   // 0x60
};   // 0x70
