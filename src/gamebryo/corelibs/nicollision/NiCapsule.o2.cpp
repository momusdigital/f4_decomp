// Functions of gamebryo/corelibs/nicollision/NiCapsule in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "types/NiSearchPath.h"
#include "BSFixedString.h"
#include "types/NiStream.h"

// @f4 0x141bfe3b0  gamebryo/corelibs/nicollision/NiCapsule.cpp:33
// Stand-in for the accumulator object reached through parameter 2 at offset 0x398.
// Only vtable slot 5 (byte 0x28) and the 64-bit running total at +0x08 are used;
// the class is never constructed, so no vftable is emitted.
class NiBinaryStream {
public:
    virtual void v00();
    virtual void v01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual __int64 DoRead(void* data, unsigned int size);
    __int64 m_uiAbsoluteCurrentPos;   // 0x08
};

// Stand-in for the object in parameter 1. NiSegment_LoadBinary consumes the six 4-byte
// fields at +0x00..+0x14; this function hands the 4-byte field at +0x18 to the
// accumulator.
struct State {
    int field00;   // 0x00
    int field04;   // 0x04
    int field08;   // 0x08
    int field0c;   // 0x0C
    int field10;   // 0x10
    int field14;   // 0x14
    int field18;   // 0x18
};

// Stand-in for parameter 2: only the pointer at +0x398 is read.

void NiSegment_LoadBinary(State* self, NiStream* arg);

// Registers the argument with the two sub-objects of the state, then accumulates the
// state's field at +0x18 into the object held at arg+0x398.
void NiCapsule_LoadBinary(State* self, NiStream& kStream)
{
    NiSegment_LoadBinary(self, &kStream);
    NiBinaryStream* acc = kStream.m_pkIstr;
    acc->m_uiAbsoluteCurrentPos += acc->DoRead(&self->field18, 4);
}

// @f4 0x141bfe400  gamebryo/corelibs/nicollision/NiCapsule.cpp:39
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x18.  src: reasoned name
struct NiCapsule {
    char unknown000[0x18];
    uint32_t m_fRadius;

    void NiCapsule_SaveBinary(File* file);
};

void NiSegment_SaveBinary(NiCapsule* record, File* file);

// Reads the field from the file after the shared setup.
void NiCapsule::NiCapsule_SaveBinary(File* kStream)
{
    NiSegment_SaveBinary(this, kStream);
    Stream* s = kStream->stream;
    s->position += s->Read(&m_fRadius, 4);
}
