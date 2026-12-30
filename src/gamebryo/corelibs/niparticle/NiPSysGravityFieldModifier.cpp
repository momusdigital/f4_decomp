// Functions of gamebryo/corelibs/niparticle/NiPSysGravityFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "types/NiRTTI.h"
#include "types/NiCloningProcess.h"

// @f4 0x141c72760  gamebryo/corelibs/niparticle/NiPSysGravityFieldModifier.cpp:162
namespace ns_NiPSysGravityFieldModifier_CreateClone {
// NiPSysGravityFieldModifier::CreateClone (vtable slot 26): makes a new modifier
// on the game heap (memory context 0x3E), copies the base field-modifier
// members, then sets the clone's gravity axis from the original's.

extern __declspec(thread) uint32_t etMemContextS;



struct NiPSysGravityFieldModifier
{
	void* vtbl;
	char pad08[0x48];
	NiPoint3 gravityAxis;  // +0x50
	char pad5C[0xC];
};

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
NiPSysGravityFieldModifier* NiPSysGravityFieldModifier_ctor(void* memory);
void NiPSysFieldModifier_CopyMembers(void* self, void* clone, void* cloning);
void NiPSysGravityFieldModifier_SetDirection(NiPSysGravityFieldModifier* self, const NiPoint3* gravityAxis);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct ContextSave_NiPSysGravityFieldModifier_CreateClone
{
	explicit ContextSave_NiPSysGravityFieldModifier_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

NiObject* NiPSysGravityFieldModifier_CreateClone(NiPSysGravityFieldModifier* self, NiCloningProcess& kCloning)
{
	ContextSave_NiPSysGravityFieldModifier_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysGravityFieldModifier), 0, false);
	NiPSysGravityFieldModifier* clone;
	if (memory)
		clone = NiPSysGravityFieldModifier_ctor(memory);
	else
		clone = 0;
	NiPSysFieldModifier_CopyMembers(self, clone, &kCloning);
	NiPSysGravityFieldModifier_SetDirection(clone, &self->gravityAxis);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysGravityFieldModifier_CreateClone

// @f4 0x141c72830  gamebryo/corelibs/niparticle/NiPSysGravityFieldModifier.cpp:166
struct NiPSysGravityFieldModifier;


struct NiPSysGravityFieldModifier
{
	char pad00[0x50];
	NiPoint3 m_kDirection;
    void CopyMembers(unsigned __int64 auiArg1);
};

void NiPSysFieldModifier_CopyMembers();
void NiPSysGravityFieldModifier_SetDirection(unsigned __int64, void*);

void NiPSysGravityFieldModifier::CopyMembers(unsigned __int64 auiArg1)
{
	NiPSysFieldModifier_CopyMembers();
	NiPSysGravityFieldModifier_SetDirection(auiArg1, &m_kDirection);
}

// @f4 0x141c72870  gamebryo/corelibs/niparticle/NiPSysGravityFieldModifier.cpp:204
namespace ns_NiPSysGravityFieldModifier_LoadBinary {
// NiPSysGravityFieldModifier::LoadBinary (vtable slot 27): loads the base
// field-modifier data and the direction, then sets the direction.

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
struct NiPSysGravityFieldModifier
{
	char pad00[0x50];
	NiPoint3 direction;  // +0x50
};

void NiPSysFieldModifier_LoadBinary(NiPSysGravityFieldModifier* self, NiStream* stream);
void NiPSysGravityFieldModifier_SetDirection(NiPSysGravityFieldModifier* self, const NiPoint3* direction);

void NiPSysGravityFieldModifier_LoadBinary(NiPSysGravityFieldModifier* self, NiStream& kStream)
{
	NiPSysFieldModifier_LoadBinary(self, &kStream);
	NiPoint3_LoadBinary(&self->direction, &kStream);
	NiPSysGravityFieldModifier_SetDirection(self, &self->direction);
}
}   // namespace ns_NiPSysGravityFieldModifier_LoadBinary

// @f4 0x141c728c0  gamebryo/corelibs/niparticle/NiPSysGravityFieldModifier.cpp:215
void NiPSysFieldModifier_LinkObject();

void NiPSysGravityFieldModifier_LinkObject(void)
{
    NiPSysFieldModifier_LinkObject();
    return;
}

// @f4 0x141c728d0  gamebryo/corelibs/niparticle/NiPSysGravityFieldModifier.cpp:220
void NiPSysFieldModifier_RegisterStreamables();

void NiPSysGravityFieldModifier_RegisterStreamables(void)
{
    NiPSysFieldModifier_RegisterStreamables();
    return;
}

// @f4 0x141c728e0  gamebryo/corelibs/niparticle/NiPSysGravityFieldModifier.cpp:225
namespace ns_NiPSysGravityFieldModifier_SaveBinary {
// Writes a gravity field modifier: its base class's data, then its direction.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiStream;

// Layout after CommonLibF4 NiPoint3.h.
class NiPoint3
{
public:
    void SaveBinary(NiStream& stream);   // writes the point

    float x;
    float y;
    float z;
};

// src: RTTI (NiPSysFieldModifier)
class NiPSysFieldModifier
{
public:
    void SaveBinary(NiStream& stream);   // NiPSysFieldModifier::SaveBinary, the base class's own

    unsigned char unknown000[0x50];
};

// src: RTTI (NiPSysGravityFieldModifier); the field as the NIF format names it (NifTools nif.xml).
class NiPSysGravityFieldModifier : public NiPSysFieldModifier
{
public:
    void SaveBinary(NiStream& stream);

    NiPoint3 direction;
};

void NiPSysGravityFieldModifier::SaveBinary(NiStream& kStream)
{
    NiPSysFieldModifier::SaveBinary(kStream);
    direction.SaveBinary(kStream);
}
}   // namespace ns_NiPSysGravityFieldModifier_SaveBinary

// @f4 0x141c72a10  gamebryo/corelibs/niparticle/NiPSysGravityFieldModifier.cpp:29
// The virtual table of NiPSysGravityFieldModifier, written into the object before the derived members.
// src: RTTI
extern "C" uint8_t NiPSysGravityFieldModifier_vftable[];

extern "C" void NiPSysFieldModifier_ctor_char(void* self, void* arg2, void* arg3, void* arg4, float value5, uint8_t flag6, float value7);
extern "C" void NiPSysGravityFieldModifier_SetDirection(void* self, void* vector);

// Initializes the field modifier: base state, virtual table, then the gravity direction.  src: RTTI (class key)
void* NiPSysGravityFieldModifier_Init(void* self, void* pcName, void* pkFieldObj, void* fMagnitude, float value5, uint8_t flag6,
                                      float value7, void* vector)
{
    NiPSysFieldModifier_ctor_char(self, pcName, pkFieldObj, fMagnitude, value5, flag6, value7);
    *(void**)self = NiPSysGravityFieldModifier_vftable;
    NiPSysGravityFieldModifier_SetDirection(self, vector);
    return self;
}

// @f4 0x141c72e60  gamebryo/corelibs/niparticle/NiPSysGravityFieldModifier.cpp:173
namespace ns_NiPSysGravityFieldModifier_ProcessClone {
// NiPSysGravityFieldModifier::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.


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

struct NiPSysGravityFieldModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void NiPSysGravityFieldModifier_ProcessClone(NiPSysGravityFieldModifier* self, NiCloningProcess& kCloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, &kCloning);
    NiObject* clone = 0;
    kCloning.cloneMap.Lookup((NiObject*)self, clone);
    NiPSysGravityFieldModifier* dest = (NiPSysGravityFieldModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = kCloning.cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace ns_NiPSysGravityFieldModifier_ProcessClone

// @f4 0x141c733e0  gamebryo/corelibs/niparticle/NiPSysGravityFieldModifier.cpp:201
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysGravityFieldModifier_CreateObject();

void CreateNS_NiPSysGravityFieldModifier_Create(void)
{
    NiPSysGravityFieldModifier_CreateObject();
    return;
}

// @f4 0x141c73400
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysGravityFieldModifier_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c73460  gamebryo/corelibs/niparticle/NiPSysGravityFieldModifier.h:28
namespace ns_NiPSysGravityFieldModifier_GetRTTI {
extern const NiRTTI NiPSysGravityFieldModifier_ms_RTTI;

class NiPSysGravityFieldModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysGravityFieldModifier::GetRTTI() const
{
    return &NiPSysGravityFieldModifier_ms_RTTI;
}
}   // namespace ns_NiPSysGravityFieldModifier_GetRTTI

// @f4 0x142af3710  gamebryo/corelibs/niparticle/NiPSysGravityFieldModifier.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysGravityFieldModifier_ms_RTTI;
extern TypeInfo NiPSysFieldModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysGravityFieldModifier type by name.  src: STRING "NiPSysGravityFieldModifier"
void init_NiPSysGravityFieldModifier_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysGravityFieldModifier_ms_RTTI, "NiPSysGravityFieldModifier", &NiPSysFieldModifier_ms_RTTI);
}
