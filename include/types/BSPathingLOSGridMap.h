// BSPathingLOSGridMap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSReadWriteLock.h"

class BSPathingLocation;
class BSPathingStreamRead;
class BSPathingStreamWrite;

class BSPathingLOSGridMap
{
public:
    virtual ~BSPathingLOSGridMap();
    virtual void Read(BSPathingStreamRead &);
    virtual void Write(BSPathingStreamWrite &) const;
    void Initialize(const BSPathingLocation &, float);
    void Clear();
    void ClearSeen();
    void CopyTo(BSPathingLOSGridMap &) const;
    const BSPathingLocation &GetCenter() const;
    float GetRadius() const;
    bool IsLocationSeen(const BSPathingLocation &) const;
    bool SetLocationSeen(const BSPathingLocation &, bool);
    void IncRef();
    unsigned int DecRef();

    __declspec(align(8)) uint8_t NavMeshToLOSGridMap[0x30];   // BSTHashMap<unsigned int,BSPathingLOSGrid *,BSTDefaultScatterTable>, 0x8
    float fPercentSeen;   // 0x38
    BSPathingLocation Center;   // 0x40
    float fRadius;   // 0x70
    float fSightRadius;   // 0x74
    BSReadWriteLock Lock;   // 0x78
    unsigned int iRefCount;   // 0x80

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float GetSeenPercent() const;
};   // 0x88
