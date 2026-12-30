// hkObjectWriter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkClass;
class hkRelocationInfo;
struct hkResult;
class hkStreamWriter;

class hkObjectWriter : public hkReferencedObject
{
public:
    virtual ~hkObjectWriter();
    virtual hkResult writeObject(hkStreamWriter *, const void *, const hkClass &, hkRelocationInfo &);
    virtual hkResult writeRaw(hkStreamWriter *, const void *, int);
};   // 0x10
