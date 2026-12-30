// hkIstream: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkBool;
class hkStreamReader;

class hkIstream : public hkReferencedObject
{
public:
    virtual ~hkIstream();
    hkBool isOk() const;
    int getline(char *, int, char);
    int read(void *, int);
    hkStreamReader *getStreamReader();
    void setStreamReader(hkStreamReader *);

    __declspec(align(8)) uint8_t m_streamReader[0x8];   // hkRefPtr<hkStreamReader>, 0x10
};   // 0x18
