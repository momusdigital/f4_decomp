// hknpBroadPhaseConfig: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hknpBody;
struct hknpBodyId;

class hknpBroadPhaseConfig : public hkReferencedObject
{
public:
    virtual ~hknpBroadPhaseConfig();
    virtual int getNumLayers() const;
    virtual void getLayer();
    virtual void getLayerIndices(const hknpBodyId *, int, hknpBody *, unsigned char *) const;
};   // 0x10
