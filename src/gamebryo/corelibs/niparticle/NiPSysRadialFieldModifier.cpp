// Functions of gamebryo/corelibs/niparticle/NiPSysRadialFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141c771a0  gamebryo/corelibs/niparticle/NiPSysRadialFieldModifier.cpp:250
namespace ns_NiPSysRadialFieldModifier_LoadBinary {
// NiPSysRadialFieldModifier::LoadBinary (vtable slot 27): loads the base
// field-modifier data, then the radial type.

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
struct NiPSysRadialFieldModifier
{
	char pad00[0x50];
	uint32_t radialType;  // +0x50
};

void NiPSysFieldModifier_LoadBinary(NiPSysRadialFieldModifier* self, NiStream* stream);

void NiPSysRadialFieldModifier_LoadBinary(NiPSysRadialFieldModifier* self, NiStream& kStream)
{
	NiPSysFieldModifier_LoadBinary(self, &kStream);
	StreamRead(&kStream, &self->radialType, 4);
}
}   // namespace ns_NiPSysRadialFieldModifier_LoadBinary

// @f4 0x141c771f0  gamebryo/corelibs/niparticle/NiPSysRadialFieldModifier.cpp:257
void NiPSysFieldModifier_LinkObject();

void NiPSysRadialFieldModifier_LinkObject(void)
{
    NiPSysFieldModifier_LinkObject();
    return;
}

// @f4 0x141c77200  gamebryo/corelibs/niparticle/NiPSysRadialFieldModifier.cpp:262
void NiPSysFieldModifier_RegisterStreamables();

void NiPSysRadialFieldModifier_RegisterStreamables(void)
{
    NiPSysFieldModifier_RegisterStreamables();
    return;
}

// @f4 0x141c77210  gamebryo/corelibs/niparticle/NiPSysRadialFieldModifier.cpp:267
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x50.  src: reasoned name
struct Record {
    char unknown000[0x50];
    uint32_t value;

    void NiPSysRadialFieldModifier_SaveBinary(File* file);
};

void NiPSysFieldModifier_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiPSysRadialFieldModifier_SaveBinary(File* file)
{
    NiPSysFieldModifier_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}

// @f4 0x141c77260  gamebryo/corelibs/niparticle/NiPSysRadialFieldModifier.cpp:274
// NiPSysRadialFieldModifier::IsEqual (vtable slot 31): equal when the base
// field-modifier data matches.

struct NiPSysRadialFieldModifier;

bool NiPSysFieldModifier_IsEqual(NiPSysRadialFieldModifier* self, NiPSysRadialFieldModifier* other);

bool NiPSysRadialFieldModifier_IsEqual(NiPSysRadialFieldModifier* self, NiPSysRadialFieldModifier* other)
{
	if (!NiPSysFieldModifier_IsEqual(self, other))
		return false;
	return true;
}

// @f4 0x141c77760  gamebryo/corelibs/niparticle/NiPSysRadialFieldModifier.cpp:220
namespace ns_NiPSysRadialFieldModifier_ProcessClone {
// NiPSysRadialFieldModifier::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
void NiPSysModifier_ProcessClone(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct NiPSysRadialFieldModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void NiPSysRadialFieldModifier_ProcessClone(NiPSysRadialFieldModifier* self, NiCloningProcess& kCloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, &kCloning);
    NiObject* clone = 0;
    kCloning.cloneMap.Lookup((NiObject*)self, clone);
    NiPSysRadialFieldModifier* dest = (NiPSysRadialFieldModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = kCloning.cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace ns_NiPSysRadialFieldModifier_ProcessClone

// @f4 0x141c77870  gamebryo/corelibs/niparticle/NiPSysRadialFieldModifier.cpp:35
namespace ns_NiPSysRadialFieldModifier_ctor {
// The constructor of NiPSysRadialFieldModifier: builds the base part, sets its own vtable and clears the 32-bit value at +0x50.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141c80760, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base {
public:
    Base() { NiPSysFieldModifier_ctor(); }
    virtual ~Base();

    void NiPSysFieldModifier_ctor();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
};

// src: RTTI
class NiPSysRadialFieldModifier : public Base {
public:
    NiPSysRadialFieldModifier();
    virtual ~NiPSysRadialFieldModifier();

    uint32_t value;  // 50
};

NiPSysRadialFieldModifier::NiPSysRadialFieldModifier() : value(0)
{
}
}   // namespace ns_NiPSysRadialFieldModifier_ctor

// @f4 0x141c77b70  gamebryo/corelibs/niparticle/NiPSysRadialFieldModifier.cpp:247
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysRadialFieldModifier_CreateObject();

void CreateNS_NiPSysRadialFieldModifier_Create(void)
{
    NiPSysRadialFieldModifier_CreateObject();
    return;
}

// @f4 0x141c77b90
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysRadialFieldModifier_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c77bf0  gamebryo/corelibs/niparticle/NiPSysRadialFieldModifier.h:28
namespace ns_NiPSysRadialFieldModifier_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysRadialFieldModifier_ms_RTTI;

class NiPSysRadialFieldModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysRadialFieldModifier::GetRTTI() const
{
    return &NiPSysRadialFieldModifier_ms_RTTI;
}
}   // namespace ns_NiPSysRadialFieldModifier_GetRTTI

// @f4 0x141c77c00  gamebryo/corelibs/niparticle/NiPSysRadialFieldModifier.inl:21
struct Cls {
    uint8_t unk00[0x50];
    float value;
};

extern "C" float real_3f800000;

extern "C" void NiPSysRadialFieldModifier_SetRadialType(Cls* self, float v)
{
    self->value = v;
    float x = 0.0f;
    if (v >= 0.0f) {
        x = v;
    }
    float limit = real_3f800000;
    self->value = x;
    if (x > limit) {
        self->value = limit;
    } else {
        self->value = x;
    }
}

// @f4 0x142af3b70  gamebryo/corelibs/niparticle/NiPSysRadialFieldModifier.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysRadialFieldModifier_ms_RTTI;
extern TypeInfo NiPSysFieldModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysRadialFieldModifier type by name.  src: STRING "NiPSysRadialFieldModifier"
void init_NiPSysRadialFieldModifier_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysRadialFieldModifier_ms_RTTI, "NiPSysRadialFieldModifier", &NiPSysFieldModifier_ms_RTTI);
}
