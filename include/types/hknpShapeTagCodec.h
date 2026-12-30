// hknpShapeTagCodec: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hknpBody;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeTagPathEntry;

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual ~hknpShapeTagCodec();
    virtual void overrideInitialFilterData(int, const hknpBody *, const hknpShape *, hknpQueryFilterData *) const;
    virtual void decode(unsigned short, int, const hknpBody *, const hknpShape *, const hknpShape *, unsigned int, const hknpShape *, hknpQueryFilterData *) const;
    void decode(const hknpShapeTagPathEntry *, int, unsigned short, int, const hknpBody *, const hknpShape *, const hknpShape *, unsigned int, const hknpShape *, hknpQueryFilterData *) const;
    void decodeImpl(const hknpShapeTagPathEntry *, int, unsigned short, int, const hknpBody *, const hknpShape *, const hknpShape *, unsigned int, const hknpShape *, hknpQueryFilterData *) const;

    uint8_t m_type[0x1];   // hkEnum<enum hknpShapeTagCodec::Type,unsigned char>, 0x10
};   // 0x18
