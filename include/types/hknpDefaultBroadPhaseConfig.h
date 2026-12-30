// hknpDefaultBroadPhaseConfig: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpBroadPhaseConfig.h"

class hknpBody;
struct hknpBodyId;

class hknpDefaultBroadPhaseConfig : public hknpBroadPhaseConfig
{
public:
    virtual ~hknpDefaultBroadPhaseConfig();
    virtual int getNumLayers() const;
    virtual void getLayerIndices(const hknpBodyId *, int, hknpBody *, unsigned char *) const;

    __declspec(align(8)) uint8_t m_layers[0x20];   // hknpBroadPhaseConfig::Layer[32], 0x10
};   // 0x30
