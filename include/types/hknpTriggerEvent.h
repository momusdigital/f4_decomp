// hknpTriggerEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpBinaryBodyEvent.h"

class hkOstream;
class hknpWorld;

struct hknpTriggerEvent : public hknpBinaryBodyEvent
{
public:
    void printCommand(hknpWorld *, hkOstream &) const;

    uint8_t m_source[0x1];   // hkEnum<enum hknpTriggerEvent::Source,unsigned char>, 0x10
    uint8_t m_status[0x1];   // hkEnum<enum hknpTriggerEvent::Status,unsigned char>, 0x11
    unsigned int m_shapeKeys[2];   // 0x14
};   // 0x1c
