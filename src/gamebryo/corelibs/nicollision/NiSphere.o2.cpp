// Functions of gamebryo/corelibs/nicollision/NiSphere in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141c026b0  gamebryo/corelibs/nicollision/NiSphere.cpp:32
namespace ns_NiSphere_LoadBinary {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;
};

// The file's stream sits at +0x398.  src: reasoned name
struct NiStream {
    char unknown000[0x398];
    NiBinaryStream* m_pkIstr;
};

// A record with a 4-byte field at +0xc.  src: reasoned name
struct NiSphere {
    char unknown000[0xc];
    uint32_t m_fRadius;

    void NiSphere_LoadBinary(NiStream& file);
};

void NiPoint3_LoadBinary(NiSphere* record, NiStream* file);

// Reads the field from the file after the shared setup.
void NiSphere::NiSphere_LoadBinary(NiStream& kStream)
{
    NiPoint3_LoadBinary(this, &kStream);
    NiBinaryStream* s = kStream.m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&m_fRadius, 4);
}
}   // namespace ns_NiSphere_LoadBinary

// @f4 0x141c02700  gamebryo/corelibs/nicollision/NiSphere.cpp:38
namespace ns_NiSphere_SaveBinary {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t m_uiAbsoluteCurrentPos;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct NiStream {
    char unknown000[0x3a0];
    NiBinaryStream* m_pkOstr;
};

// A record with a 4-byte field at +0xc.  src: reasoned name
struct NiSphere {
    char unknown000[0xc];
    uint32_t m_fRadius;

    void NiSphere_SaveBinary(NiStream& file);
};

void NiPoint3_SaveBinary(NiSphere* record, NiStream* file);

// Reads the field from the file after the shared setup.
void NiSphere::NiSphere_SaveBinary(NiStream& kStream)
{
    NiPoint3_SaveBinary(this, &kStream);
    NiBinaryStream* s = kStream.m_pkOstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&m_fRadius, 4);
}
}   // namespace ns_NiSphere_SaveBinary
