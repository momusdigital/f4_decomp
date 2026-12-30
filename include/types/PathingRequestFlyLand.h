// PathingRequestFlyLand: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/PathingRequestFly.h"

class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;

class PathingRequestFlyLand : public PathingRequestFly
{
public:
    virtual ~PathingRequestFlyLand();
    virtual void CopyTo(BSPathingRequest *) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);

    __declspec(align(4)) uint8_t hLandingRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x160
    NiPoint3 GroundLocation;   // 0x164
    int eLandingType;   // 0x170
    float SearchRadius;   // 0x174
    float SphereRadius;   // 0x178
    unsigned short MaxSearchAttempts;   // 0x17c
    bool bSearchOverrideGoalAngle;   // 0x17e

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetLandingType(int);
};   // 0x180
