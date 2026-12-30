// hkcdShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkcdShape : public hkReferencedObject
{
public:
    virtual ~hkcdShape();

    uint8_t m_type[0x1];   // hkEnum<enum hkcdShapeType::ShapeTypeEnum,unsigned char>, 0x10
    uint8_t m_dispatchType[0x1];   // hkEnum<enum hkcdShapeDispatchType::ShapeDispatchTypeEnum,unsigned char>, 0x11
    unsigned char m_bitsPerKey;   // 0x12
    uint8_t m_shapeInfoCodecType[0x1];   // hkEnum<enum hkcdShapeInfoCodecType::ShapeInfoCodecTypeEnum,unsigned char>, 0x13
};   // 0x18
