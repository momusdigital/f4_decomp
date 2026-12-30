// Functions of Havok/common/base/system/io/writer/hkStreamWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416dc4c0  Havok/common/base/system/io/writer/hkStreamWriter.cpp:12
namespace ns_hkStreamWriter_seekTellSupported {
// src: PC_PDB_2019 0x1416dc4c0
// hkStreamWriter::isBuffered - reports false by default.


class hkStreamWriter
{
public:
	virtual hkBool isBuffered() const;
};

hkBool hkStreamWriter::isBuffered() const
{
	return hkBool(false);
}
}   // namespace ns_hkStreamWriter_seekTellSupported

// @f4 0x1416dc4d0  Havok/common/base/system/io/writer/hkStreamWriter.cpp:17
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkStreamWriter_seek(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}

// @f4 0x1416dc4e0  Havok/common/base/system/io/writer/hkStreamWriter.cpp:23
namespace ns_hkStreamWriter_tell {
// src: PC_PDB_2019 0x1416dc4e0  hkStreamWriter::tell
struct hkStreamWriter
{
    void** vtbl;              // 0x00
    int tell() const;
};

int hkStreamWriter::tell() const
{
    return -1;
}
}   // namespace ns_hkStreamWriter_tell

// @f4 0x1416dc4f0  Havok/common/base/system/io/writer/hkStreamWriter.cpp:29
namespace ns_hkStreamWriter_isBuffered {
// src: PC_PDB_2019 0x1416dc4f0

class hkBool {
public:
    char m_bool;
};

class hkStreamWriter {
public:
    virtual hkBool isBuffered() const;
};

hkBool hkStreamWriter::isBuffered() const {
    hkBool result;
    result.m_bool = 0;
    return result;
}
}   // namespace ns_hkStreamWriter_isBuffered
