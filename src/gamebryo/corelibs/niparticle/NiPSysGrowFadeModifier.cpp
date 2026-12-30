// Functions of gamebryo/corelibs/niparticle/NiPSysGrowFadeModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/NiParticleSystem.h"
#include "types/NiRTTI.h"
#include "shared/BSStreamHeader.h"
#include "types/NiPSysModifier.h"

// @f4 0x141c739c0  gamebryo/corelibs/niparticle/NiPSysGrowFadeModifier.cpp:99
// Particle modifier that scales a particle by age: it grows from birth, then fades out.
// Class name from the RTTI vtable ??_7NiPSysGrowFadeModifier@@6B@.
class NiPSysGrowFadeModifier {
public:
    void CopyMembers(NiPSysGrowFadeModifier* pkDest);

    void* m_pkVTable;              // 0x00
    uint32_t m_uiUnk08;            // 0x08
    uint32_t m_uiUnk0C;            // 0x0C
    void* m_pkName;                // 0x10
    uint32_t m_uiOrder;            // 0x18
    uint32_t m_uiUnk1C;            // 0x1C
    NiParticleSystem* m_pkTarget;              // 0x20
    bool m_bActive;                // 0x28
    uint8_t m_ucUnk29;             // 0x29
    uint16_t m_usUnk2A;            // 0x2A
    uint32_t m_uiUnk2C;            // 0x2C
    float m_fGrowTime;             // 0x30
    uint16_t m_usGrowGeneration;   // 0x34
    float m_fFadeTime;             // 0x38
    uint16_t m_usFadeGeneration;   // 0x3C
    float m_fBaseScale;            // 0x40
};

// Copies the shared base state of a grow/fade modifier to a clone target.
void NiPSysModifier_CopyMembers(NiPSysGrowFadeModifier* pkSource, NiPSysGrowFadeModifier* pkDest);

// CopyMembers  // src: RTTI
void NiPSysGrowFadeModifier::CopyMembers(NiPSysGrowFadeModifier* pkDest)
{
    NiPSysModifier_CopyMembers(this, pkDest);
    pkDest->m_fGrowTime = m_fGrowTime;
    pkDest->m_usGrowGeneration = m_usGrowGeneration;
    pkDest->m_fFadeTime = m_fFadeTime;
    pkDest->m_usFadeGeneration = m_usFadeGeneration;
    pkDest->m_fBaseScale = m_fBaseScale;
}

// @f4 0x141c73a10  gamebryo/corelibs/niparticle/NiPSysGrowFadeModifier.cpp:120
namespace ns_NiPSysGrowFadeModifier_LoadBinary {
// NiPSysGrowFadeModifier::LoadBinary (vtable slot 27): loads the base
// modifier data, then the grow/fade times and generations and the base scale.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void NiStream_ReadLinkID(NiStream* stream);
void NiPoint3_LoadBinary(NiPoint3* point, NiStream* stream);
struct NiPSysGrowFadeModifier
{
	char pad00[0x30];
	float growTime;           // +0x30
	uint16_t growGeneration;  // +0x34
	char pad36[2];
	float fadeTime;           // +0x38
	uint16_t fadeGeneration;  // +0x3C
	char pad3E[2];
	float baseScale;          // +0x40
};

void NiPSysModifier_LoadBinary(NiPSysGrowFadeModifier* self, NiStream* stream);

void NiPSysGrowFadeModifier_LoadBinary(NiPSysGrowFadeModifier* self, NiStream& kStream)
{
	NiPSysModifier_LoadBinary(self, &kStream);
	StreamRead(&kStream, &self->growTime, 4);
	StreamRead(&kStream, &self->growGeneration, 2);
	StreamRead(&kStream, &self->fadeTime, 4);
	StreamRead(&kStream, &self->fadeGeneration, 2);
	StreamRead(&kStream, &self->baseScale, 4);
}
}   // namespace ns_NiPSysGrowFadeModifier_LoadBinary

// @f4 0x141c73ae0  gamebryo/corelibs/niparticle/NiPSysGrowFadeModifier.cpp:133
void NiPSysModifier_LinkObject();

void NiPSysGrowFadeModifier_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}

// @f4 0x141c73af0  gamebryo/corelibs/niparticle/NiPSysGrowFadeModifier.cpp:138
void NiPSysModifier_RegisterStreamables();

void NiPSysGrowFadeModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}

// @f4 0x141c73b00  gamebryo/corelibs/niparticle/NiPSysGrowFadeModifier.cpp:143
namespace ns_NiPSysGrowFadeModifier_SaveBinary {
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual bool IsOpen() const;
    virtual void Seek(int64_t offset);
    virtual uint64_t Tell() const;
    virtual void Flush();
    virtual uint64_t Read(void* data, uint32_t size);
    virtual uint64_t Write(const void* data, uint32_t size);

    uint64_t m_uiAbsoluteCurrentPos;
};


struct ObjectGroup;
struct StreamGroups
{
    uint32_t capacityAndFlags;
    union
    {
        ObjectGroup* inlineGroups[4];
        ObjectGroup** allocation;
    };
    uint32_t size;
};

template<class Value>
struct StreamArray
{
    void* dispatch;
    Value* data;
    uint32_t capacity;
    uint32_t freeIndex;
    uint32_t count;
    uint32_t growth;
};

struct StreamObject;
struct SearchPath;

struct NiStream
{
    void* dispatch;
    BSStreamHeader header;
    StreamGroups groups;
    uint32_t fileVersion;
    uint32_t userVersion;
    char fileName[260];
    bool saveLittleEndian;
    bool sourceLittleEndian;
    SearchPath* searchPath;
    StreamArray<StreamObject*> objects;
    StreamArray<uint32_t> objectSizes;
    StreamArray<StreamObject*> topLevelObjects;
    StreamArray<const char*> fixedStrings;
    NiBinaryStream* inputStream;
    NiBinaryStream* outputStream;

    template<class Field>
    void Write(const Field& field)
    {
        NiBinaryStream* output = outputStream;
        output->m_uiAbsoluteCurrentPos += output->Write(&field, sizeof(Field));
    }
};


struct NiPSysGrowFadeModifier : NiPSysModifier
{
    float m_fGrowTime;
    uint16_t m_usGrowGeneration;
    float m_fFadeTime;
    uint16_t m_usFadeGeneration;
    float m_fBaseScale;
};

void NiPSysModifier_SaveBinary(const NiPSysModifier* modifier, NiStream* stream);

void NiPSysGrowFadeModifier_SaveBinary(NiPSysGrowFadeModifier* modifier, NiStream& kStream)
{
    NiPSysModifier_SaveBinary(modifier, &kStream);
    kStream.Write(modifier->m_fGrowTime);
    kStream.Write(modifier->m_usGrowGeneration);
    kStream.Write(modifier->m_fFadeTime);
    kStream.Write(modifier->m_usFadeGeneration);
    kStream.Write(modifier->m_fBaseScale);
}
}   // namespace ns_NiPSysGrowFadeModifier_SaveBinary

// @f4 0x141c73e70  gamebryo/corelibs/niparticle/NiPSysGrowFadeModifier.cpp:39
struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned int u30;
	unsigned short u34;
	char pad36[0x2];
	unsigned int u38;
	unsigned short u3c;
	char pad3e[0x2];
	unsigned int u40;
};
extern void* NiPSysGrowFadeModifier_vftable[];
void NiPSysModifier_ctor(Object* apThis);

Object* NiPSysGrowFadeModifier_ctor(Object* apThis)
{
	NiPSysModifier_ctor(apThis);
	apThis->pVtable = NiPSysGrowFadeModifier_vftable;
	apThis->u30 = 0;
	apThis->u34 = 0;
	apThis->u38 = 0;
	apThis->u3c = 0;
	apThis->u40 = 0;
	return apThis;
}

// @f4 0x141c73eb0  gamebryo/corelibs/niparticle/NiPSysGrowFadeModifier.cpp:117
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysGrowFadeModifier_CreateObject();

void CreateNS_NiPSysGrowFadeModifier_Create(void)
{
    NiPSysGrowFadeModifier_CreateObject();
    return;
}

// @f4 0x141c73ed0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysGrowFadeModifier_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiPSysModifier_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x141c73f30  gamebryo/corelibs/niparticle/NiPSysGrowFadeModifier.h:23
namespace ns_NiPSysGrowFadeModifier_GetRTTI {
extern const NiRTTI NiPSysGrowFadeModifier_ms_RTTI;

class NiPSysGrowFadeModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysGrowFadeModifier::GetRTTI() const
{
    return &NiPSysGrowFadeModifier_ms_RTTI;
}
}   // namespace ns_NiPSysGrowFadeModifier_GetRTTI

// @f4 0x142af37f0  gamebryo/corelibs/niparticle/NiPSysGrowFadeModifier.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysGrowFadeModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysGrowFadeModifier type by name.  src: STRING "NiPSysGrowFadeModifier"
void init_NiPSysGrowFadeModifier_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysGrowFadeModifier_ms_RTTI, "NiPSysGrowFadeModifier", &NiPSysModifier_ms_RTTI);
}
