// HavokFileStreambufReader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStreamReader.h"

class BSFile;
class hkBool;
struct hkResult;

class HavokFileStreambufReader : public hkStreamReader
{
public:
    virtual ~HavokFileStreambufReader();
    virtual hkResult seek(int, int);
    virtual int tell() const;
    virtual int sysGetFileSize();
    virtual int read(void *, int);
    virtual hkBool isOk() const;

    BSFile *pFile;   // 0x10
    bool bOwned;   // 0x18
};   // 0x20
