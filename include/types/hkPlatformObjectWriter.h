// hkPlatformObjectWriter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkObjectWriter.h"

class hkClass;
class hkObjectCopier;
class hkRelocationInfo;
struct hkResult;
class hkStreamWriter;
class hkStructureLayout;

class hkPlatformObjectWriter : public hkObjectWriter
{
public:
    virtual ~hkPlatformObjectWriter();
    virtual hkResult writeObject(hkStreamWriter *, const void *, const hkClass &, hkRelocationInfo &);
    virtual hkResult writeRaw(hkStreamWriter *, const void *, int);
    const hkStructureLayout &getLayout() const;

    hkObjectCopier *m_copier;   // 0x10
    void *m_cache;   // hkPlatformObjectWriter::Cache *, 0x18
};   // 0x20
