// PathingRequestFly: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/PathingRequest.h"

class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class TESIdleForm;

class PathingRequestFly : public PathingRequest
{
public:
    virtual ~PathingRequestFly();
    virtual void CopyTo(BSPathingRequest *) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);

    __declspec(align(4)) uint8_t hRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x140
    const TESIdleForm *pIdle;   // 0x148
    float fIdleTargetSpeed;   // 0x150
    float fHeightOffsetMin;   // 0x154
    float fHeightOffsetMax;   // 0x158
    bool bUseHeightOffset;   // 0x15c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const TESIdleForm *QIdle() const;
    void SetUseHeightOffset(bool);
    void SetHeightOffsetMin(float);
    void SetHeightOffsetMax(float);
};   // 0x160
