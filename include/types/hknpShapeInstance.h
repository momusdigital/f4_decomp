// hknpShapeInstance: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkTransformf.h"
#include "types/hkVector4f.h"

class hkAabb;
class hkTransformf;
class hkVector4f;
class hknpShape;

class hkClass;
struct hknpShapeInstance
{
public:
    void setShape(const hknpShape *);
    void setTransform(const hkTransformf &);
    void setScale(const hkVector4f &, int);
    void setEnabled(bool);
    void setLeafIndex(int);
    int getFlags() const;
    const hknpShape *getShape() const;
    const hkTransformf &getTransform() const;
    const hkVector4f &getScale() const;
    int getScaleMode() const;
    unsigned short getShapeTag() const;
    bool isEnabled() const;
    void getFullTransform(hkTransformf &) const;
    void getFullTransformInverse(hkTransformf &) const;
    void calculateAabb(hkAabb &) const;
    static void setEmpty(hknpShapeInstance &, unsigned int);
    static unsigned int getNext(const hknpShapeInstance &);
    static unsigned int isEmpty(const hknpShapeInstance &);
    void setFlags(int);

    hkTransformf m_transform;   // 0x0
    hkVector4f m_scale;   // 0x40
    __declspec(align(8)) uint8_t m_shape[0x8];   // hkRefPtr<hknpShape const >, 0x50
    unsigned short m_shapeTag;   // 0x58
    unsigned short m_destructionTag;   // 0x5a
    unsigned char m_padding[30];   // 0x5c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x80
