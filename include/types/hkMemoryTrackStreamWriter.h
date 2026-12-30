// hkMemoryTrackStreamWriter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStreamWriter.h"

class hkBool;
class hkMemoryTrack;
struct hkResult;

class hkMemoryTrackStreamWriter : public hkStreamWriter
{
public:
    virtual ~hkMemoryTrackStreamWriter();
    virtual void clear();
    virtual int write(const void *, int);
    virtual hkBool isOk() const;
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int, int);
    virtual int tell() const;

    hkMemoryTrack *m_track;   // 0x10
    int m_ownerShip;   // 0x18
};   // 0x20
