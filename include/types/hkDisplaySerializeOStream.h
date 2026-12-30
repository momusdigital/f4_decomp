// hkDisplaySerializeOStream: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkOArchive.h"

class hkAabb;
class hkDisplayGeometry;
struct hkGeometry;
class hkTransformf;
class hkVector4f;

class hkDisplaySerializeOStream : public hkOArchive
{
public:
    virtual ~hkDisplaySerializeOStream();
    void writeQuadVector4(const hkVector4f &);
    void writeTransform(const hkTransformf &);
    void writeGeometry(const hkGeometry &);
    void writeDisplayGeometry(hkDisplayGeometry *);
    void writeHash(const unsigned __int64 &);
    void writeAabb(const hkAabb &);
    static unsigned int computeBytesRequired(hkDisplayGeometry *);
    static unsigned int computeBytesRequired(const hkGeometry &);
};   // 0x20
