// hkIArchive: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkBool;
class hkStreamReader;

class hkIArchive : public hkReferencedObject
{
public:
    virtual ~hkIArchive();
    signed char read8();
    unsigned char read8u();
    unsigned short read16u();
    int read32();
    unsigned __int64 read64u();
    float readFloat32();
    void readArray8u(unsigned char *, int);
    void readArrayFloat32(double *, int);
    void readArrayFloat32(float *, int);
    void readArrayGeneric(void *, int, int);
    int readRaw(void *, int);
    hkBool isOk() const;
    hkStreamReader *getStreamReader();
    void setStreamReader(hkStreamReader *);

    __declspec(align(8)) uint8_t m_streamReader[0x8];   // hkRefPtr<hkStreamReader>, 0x10
    hkBool m_byteSwap;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int read32u();
};   // 0x20
