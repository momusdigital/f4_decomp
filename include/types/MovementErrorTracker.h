// MovementErrorTracker: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

struct MovementErrorFrame;
class NiPoint3;

class BSPathingStreamRead;
class BSPathingStreamWrite;
class MovementErrorTracker
{
public:
    void Reset(const NiPoint3 &, float);
    void AddFrame(const NiPoint3 &, const NiPoint3 &, float);
    bool IsActorStuck() const;
    void AddNewFrameInternal(MovementErrorFrame &);

    BSTArray<MovementErrorFrame,BSTArrayHeapAllocator> Frames;   // 0x0
    float fTimeWindow;   // 0x18
    float fTotalTime;   // 0x1c
    float fTotalError;   // 0x20
    float fTotalErrorXY;   // 0x24
    float fTotalPredictedDisplacement;   // 0x28
    float fTotalActualDisplacement;   // 0x2c
    unsigned short ErrorBufferSize;   // 0x30
    unsigned short ErrorFrameCurrentIndex;   // 0x32
    bool Buffering;   // 0x34

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float QError() const;
    float QPredictedDisplacement() const;
    bool QBuffering() const;
    void Write(BSPathingStreamWrite &) const;
    void Read(BSPathingStreamRead &);
    void IncrementCurrentIndex();
    void WriteFrameBuffer(BSPathingStreamWrite &) const;
};   // 0x38
