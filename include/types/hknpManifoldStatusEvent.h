// hknpManifoldStatusEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpBinaryBodyEvent.h"

class hkOstream;
struct hknpManifoldCollisionCache;
class hknpWorld;

struct hknpManifoldStatusEvent : public hknpBinaryBodyEvent
{
public:
    void printCommand(hknpWorld *, hkOstream &) const;

    unsigned int m_shapeKeys[2];   // 0x10
    uint8_t m_status[0x1];   // hkEnum<enum hknpManifoldStatusEvent::Status,unsigned char>, 0x18
    hknpManifoldCollisionCache *m_manifoldCache;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const char *getStatusAsString() const;
};   // 0x28
