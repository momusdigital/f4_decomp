#pragma once
// The members of MovementErrorTracker by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct MovementErrorTracker
{
    void *Frames_pBuffer;   // 0x00
    unsigned int Frames_iAllocSize;   // 0x08
    char pad0c[0x4];
    unsigned int Frames_iSize;   // 0x10
    char pad14[0x4];
    float fTimeWindow;   // 0x18
    float fTotalTime;   // 0x1c
    float fTotalError;   // 0x20
    float fTotalErrorXY;   // 0x24
    float fTotalPredictedDisplacement;   // 0x28
    float fTotalActualDisplacement;   // 0x2c
    unsigned short ErrorBufferSize;   // 0x30
    unsigned short ErrorFrameCurrentIndex;   // 0x32
    bool Buffering;   // 0x34
    char pad35[0x3];
};
}
