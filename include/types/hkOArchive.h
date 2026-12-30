// hkOArchive: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkBool;
class hkStreamWriter;

class hkOArchive : public hkReferencedObject
{
public:
    virtual ~hkOArchive();
    void write8u(unsigned char);
    void write32u(unsigned int);
    void writeArrayFloat32(const double *, int);
    void writeArrayFloat32(const float *, int);
    void writeArrayGeneric(const void *, int, int);
    int writeRaw(const void *, int);
    void setByteSwap(hkBool);
    hkBool isOk() const;
    hkStreamWriter *getStreamWriter();
    void setStreamWriter(hkStreamWriter *);

    __declspec(align(8)) uint8_t m_writer[0x8];   // hkRefPtr<hkStreamWriter>, 0x10
    hkBool m_byteSwap;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void write16(short);
    void write16u(unsigned short);
    void write32(int);
    void write64(__int64);
    void write64u(unsigned __int64);
    void writeFloat32(float);
    void writeDouble64(double);
    void writeArray16u(const unsigned short *, int);
    void writeArray32(const int *, int);
    void writeArray32u(const unsigned int *, int);
    void writeArray64(const __int64 *, int);
    void writeArray64u(const unsigned __int64 *, int);
    hkBool getByteSwap() const;
};   // 0x20
