// Functions of gamebryo/corelibs/niparticle/NiPSysModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <atomic>
#include <intrin.h>
#include "NiRefObject.h"
#include <stddef.h>
#include "NiObject.h"
#include <new>
#include "shared/FixedString.h"
#include "shared/Member10_Object.h"
#include "BSFixedString.h"
#include "shared/NiBinaryStream.h"
#include "types/NiRTTI.h"

// @f4 0x141c64e00  gamebryo/corelibs/niparticle/NiPSysModifier.cpp:65
namespace ns_NiPSysModifier_CopyMembers {
struct NiPSysModifier;
struct Arg1;

struct NiPSysModifier
{
	char pad00[0x10];
	Member10_Object k10;
	unsigned int u18;
	char pad1c[0xc];
	unsigned char m_bActive;
    void CopyMembers(Arg1* apArg1);
};


struct Arg1
{
	char pad00[0x10];
	BSFixedString k10;
	unsigned int u18;
	char pad1c[0xc];
	unsigned char u28;
};

void NiObject_CopyMembers();
void BSFixedString_operator_assign(void*, void*);

void NiPSysModifier::CopyMembers(Arg1* pkDest)
{
	NiObject_CopyMembers();
	BSFixedString_operator_assign(&pkDest->k10, &k10);
	pkDest->u18 = u18;
	unsigned char u282 = m_bActive;
	pkDest->u28 = (unsigned char)u282;
}
}   // namespace ns_NiPSysModifier_CopyMembers

// @f4 0x141c64e40  gamebryo/corelibs/niparticle/NiPSysModifier.cpp:92
namespace ns_NiPSysModifier_LoadBinary {
// NiPSysModifier::LoadBinary (vtable slot 27): loads the base object data,
// then the name, order, target system link and active flag.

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

struct NiPSysModifier
{
	char pad00[0x10];
	BSFixedString name;  // +0x10
	uint32_t order;      // +0x18
	char pad1C[0x28 - 0x1C];
	bool active;         // +0x28
};

void NiObject_LoadBinary(NiPSysModifier* self, NiStream* stream);
void NiStream_LoadFixedString(NiStream* stream, BSFixedString* str);
void NiStream_LoadCStringAsFixedString(NiStream* stream, BSFixedString* str);

void NiPSysModifier_LoadBinary(NiPSysModifier* self, NiStream& kStream)
{
	NiObject_LoadBinary(self, &kStream);
	if (kStream.fileVersion < 0x14010001)
		NiStream_LoadCStringAsFixedString(&kStream, &self->name);
	else
		NiStream_LoadFixedString(&kStream, &self->name);
	StreamRead(&kStream, &self->order, 4);
	NiStream_ReadLinkID(&kStream);
	char value;
	StreamRead(&kStream, &value, 1);
	self->active = value != 0;
}
}   // namespace ns_NiPSysModifier_LoadBinary

// @f4 0x141c64ee0  gamebryo/corelibs/niparticle/NiPSysModifier.cpp:112
void NiObject_LinkObject(void*, void*);
void NiStream_GetObjectFromLinkID(void*);

void NiPSysModifier_LinkObject(void* apArg1, void* apArg2)
{
    NiObject_LinkObject(apArg1, apArg2);
    NiStream_GetObjectFromLinkID(apArg2);
}

// @f4 0x141c64f10  gamebryo/corelibs/niparticle/NiPSysModifier.cpp:119
namespace ns_NiPSysModifier_RegisterStreamables {
// Registers a particle-system modifier with the stream: its base object, then its name.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    bool NiObject_RegisterStreamables(NiStream& stream);   // NiObject::RegisterStreamables, the base class's own

    unsigned char unknown008[0x8];
};


// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiPSysModifier); the name field as the NIF format names it (NifTools nif.xml).
class NiPSysModifier : public NiObject
{
public:
    bool NiPSysModifier_RegisterStreamables(NiStream& stream);

    BSFixedString name;
};

bool NiPSysModifier::NiPSysModifier_RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::NiObject_RegisterStreamables(kStream))
        return false;
    kStream.RegisterFixedString(name);
    return true;
}
}   // namespace ns_NiPSysModifier_RegisterStreamables

// @f4 0x141c64f60  gamebryo/corelibs/niparticle/NiPSysModifier.cpp:129
namespace ns_NiPSysModifier_SaveBinary {
struct LinkedObject;
struct BinaryOutput;
struct NiStream;

typedef size_t (*WriteBytes)(BinaryOutput*, const void*, uint32_t);
typedef void (*WriteLink)(NiStream*, LinkedObject*);

struct BinaryOutput
{
    const char* dispatch;
    size_t bytesWritten;

    size_t Write(const void* data, uint32_t size)
    {
        return (*reinterpret_cast<const WriteBytes*>(dispatch + 0x30))(this, data, size);
    }
};

struct NiStream
{
    const char* dispatch;

    BinaryOutput* Output()
    {
        return *reinterpret_cast<BinaryOutput**>(reinterpret_cast<char*>(this) + 0x3a0);
    }

    void Link(LinkedObject* link)
    {
        (*reinterpret_cast<const WriteLink*>(dispatch + 0x58))(this, link);
    }
};


struct NiPSysModifier
{
    void* dispatch;
    uint32_t m_uiRefCount;
    uint32_t objectFlags;
    BSFixedString m_kName;
    uint32_t m_uiOrder;
    LinkedObject* m_pkTarget;
    bool m_bActive;
};

void NiObject_SaveBinary(NiPSysModifier* record, NiStream* writer);
void NiStream_SaveFixedString(NiStream* writer, BSFixedString* name);

void NiPSysModifier_SaveBinary(NiPSysModifier* record, NiStream& kStream)
{
    NiObject_SaveBinary(record, &kStream);
    NiStream_SaveFixedString(&kStream, &record->m_kName);

    BinaryOutput* output = kStream.Output();
    output->bytesWritten += output->Write(&record->m_uiOrder, sizeof(record->m_uiOrder));
    kStream.Link(record->m_pkTarget);

    const bool enabled = record->m_bActive;
    output = kStream.Output();
    output->bytesWritten += output->Write(&enabled, sizeof(enabled));
}
}   // namespace ns_NiPSysModifier_SaveBinary

// @f4 0x141c64ff0  gamebryo/corelibs/niparticle/NiPSysModifier.cpp:140
namespace ns_NiPSysModifier_IsEqual {
// NiPSysModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the name, order and active flag are the same.

struct NiPSysModifier
{
	char pad00[0x10];
	void* m_kName_pData;  // +0x10
	uint32_t m_uiOrder;  // +0x18
	char pad1C[0xC];
	bool m_bActive;  // +0x28
};

bool NiObject_IsEqual(NiPSysModifier* self, NiPSysModifier* other);

bool NiPSysModifier_IsEqual(NiPSysModifier* self, NiPSysModifier* pkObject)
{
	return NiObject_IsEqual(self, pkObject) && self->m_kName_pData == pkObject->m_kName_pData
		&& self->m_uiOrder == pkObject->m_uiOrder
		&& self->m_bActive == pkObject->m_bActive;
}
}   // namespace ns_NiPSysModifier_IsEqual

// @f4 0x141c65050  gamebryo/corelibs/niparticle/NiPSysModifier.cpp:45
class NiPSysMeshEmitter;

void NiPSysModifier_Initialize(NiPSysMeshEmitter*)
{
}

// @f4 0x141c65060  gamebryo/corelibs/niparticle/NiPSysModifier.cpp:50
class NiPSysMeshEmitter;

void NiPSysModifier_HandleReset(NiPSysMeshEmitter*)
{
}

// @f4 0x141c65070  gamebryo/corelibs/niparticle/NiPSysModifier.cpp:55
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    void* unk20;
};

void NiPSysModifier_SetSystemPointer(C* self, void* value)
{
    self->unk20 = value;
}

// @f4 0x141c65080  gamebryo/corelibs/niparticle/NiPSysModifier.cpp:74
class LocalNiObject
{
public:
    virtual void Unknown000();
    virtual void Unknown008();
    virtual void Unknown010();
    virtual void Unknown018();
    virtual void Unknown020();
    virtual void Unknown028();
    virtual void Unknown030();
    virtual void Unknown038();
    virtual void Unknown040();
    virtual void Unknown048();
    virtual void Unknown050();
    virtual void Unknown058();
    virtual void Unknown060();
    virtual void Unknown068();
    virtual void Unknown070();
    virtual void Unknown078();
    virtual void Unknown080();
    virtual void Unknown088();
    virtual void Unknown090();
    virtual void Unknown098();
    virtual void Unknown0A0();
    virtual void Unknown0A8();
    virtual void Unknown0B0();
    virtual void Unknown0B8();
    virtual void Unknown0C0();
    virtual void Unknown0C8();
    virtual void Unknown0D0();
    virtual void Unknown0D8();
    virtual void Unknown0E0();
    virtual void Unknown0E8();
    virtual void Unknown0F0();
    virtual void Unknown0F8();
    virtual void Unknown100();
    virtual void Unknown108();
    virtual void Unknown110();
    virtual void Unknown118();
    virtual void Unknown120();
    virtual void Unknown128();
    virtual void Unknown130();
    virtual void Unknown138();
    virtual void Unknown140();
    virtual void Unknown148();
    virtual void Unknown150();
    virtual void Unknown158();
    virtual void SetEmitterObject(LocalNiObject* object);   // 0x160
};

struct CloneEntry
{
    void* key;                          // 0x00
    LocalNiObject* value;          // 0x08
    CloneEntry* next;         // 0x10
};

struct CloningProcess
{
    char pad00[0xc];
    uint32_t capacity;                  // 0x0C
    char pad10[0x8];
    CloneEntry* sentinel;     // 0x18
    char pad20[0x8];
    CloneEntry* entries;      // 0x28
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);

static inline CloneEntry* Find(CloningProcess* map, CloneEntry* entries, uint32_t hash, void* key)
{
    CloneEntry* result = 0;
    if (entries)
    {
        CloneEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    return result;
}

static inline bool GetAt(CloningProcess* map, void* key, LocalNiObject*& value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    CloneEntry* entry = Find(map, map->entries, hash, key);
    if (!entry)
        return false;
    value = entry->value;
    return true;
}

// src: RTTI (NiPSysEmitter, virtual slot 32: ProcessClone)
class NiPSysEmitter
{
public:
    char pad00[0x20];
    LocalNiObject* emitterObject;  // 0x20

    void NiPSysModifier_ProcessClone(CloningProcess* cloning);
};

void NiObject_ProcessClone(NiPSysEmitter* emitter, CloningProcess* cloning);

// ProcessClone: after the base step, points the clone at the clone of the emitter object.
void NiPSysEmitter::NiPSysModifier_ProcessClone(CloningProcess* cloning)
{
    NiObject_ProcessClone(this, cloning);
    LocalNiObject* clone = 0;
    GetAt(cloning, this, clone);
    LocalNiObject* destination = clone;
    GetAt(cloning, emitterObject, clone);
    destination->SetEmitterObject(clone);
}

// @f4 0x141c65180  gamebryo/corelibs/niparticle/NiPSysModifier.cpp:36
namespace ns_NiPSysModifier_ctor {

struct NiPSysModifier
{
	void** pVtable;
	char pad08[0x8];
	BSFixedString m_kName;
	unsigned int m_uiOrder;
	char pad1c[0x4];
	unsigned __int64 m_pkTarget;
	unsigned char m_bActive;
};
void NiObject_ctor(NiPSysModifier* apThis);
extern void* NiPSysModifier_vftable[];
void BSFixedString_ctor(void* apThis);

NiPSysModifier* NiPSysModifier_ctor(NiPSysModifier* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = NiPSysModifier_vftable;
	BSFixedString_ctor(&apThis->m_kName);
	apThis->m_uiOrder = 0xbb8;
	apThis->m_pkTarget = 0;
	apThis->m_bActive = 1;
	return apThis;
}
}   // namespace ns_NiPSysModifier_ctor

// @f4 0x141c651d0  gamebryo/corelibs/niparticle/NiPSysModifier.cpp:30
namespace ns_NiPSysModifier_ctor_BSFixedString {
// vftable of NiPSysModifier.  src: RTTI
extern const void* const NiPSysModifier_vftable[];

// BSFixedString constructor and assignment from a C string.
void BSFixedString_ctor(FixedString* string);
void BSFixedString_operator_assign(FixedString* string, const char* text);

// Stand-in for NiPSysModifier.
class NiParticleSystem;
struct NiPSysModifier {
    const void* const* vftable;  // 00
    char pad08[8];
    FixedString name;   // 10
    uint32_t m_uiOrder;              // 18
    char pad1c[4];
    NiParticleSystem* m_pkTarget;                // 20
    bool m_bActive;                 // 28

    NiPSysModifier* NiPSysModifier_ctor_BSFixedString(const char* name, uint32_t order);
};
// NiObject constructor.
void NiObject_ctor(NiPSysModifier* object);

// src: RTTI - NiPSysModifier constructor (name, order).
NiPSysModifier* NiPSysModifier::NiPSysModifier_ctor_BSFixedString(const char* kName, uint32_t uiOrder)
{
    NiObject_ctor(this);
    vftable = NiPSysModifier_vftable;
    BSFixedString_ctor(&name);
    m_uiOrder = uiOrder;
    m_pkTarget = NULL;
    m_bActive = true;
    BSFixedString_operator_assign(&name, kName);
    return this;
}
}   // namespace ns_NiPSysModifier_ctor_BSFixedString

// @f4 0x141c65250  gamebryo/corelibs/niparticle/NiPSysModifier.cpp:40
uint64_t BSFixedString_dtor(uint64_t);

extern unsigned char NiPSysModifier_vftable[];
extern unsigned char NiRefObject_vftable[];
extern volatile long NiRefObject_ms_uiObjects;

uint64_t NiPSysModifier_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 16) - 0x10) = reinterpret_cast<uintptr_t>(NiPSysModifier_vftable);
    BSFixedString_dtor((self + 16));
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiRefObject_vftable);
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    return reinterpret_cast<uintptr_t>(NiRefObject_vftable);
}

// @f4 0x141c65290
namespace ns_NiPSysModifier_scalar_deleting_dtor {
struct NiPSysModifier;

struct NiPSysModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char NiPSysModifier_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*, int);

void* NiPSysModifier_scalar_deleting_dtor(NiPSysModifier* apArg1, int apArg2)
{
    apArg1->m0 = NiPSysModifier_vftable;
    BSFixedString_dtor(&apArg1->m10, apArg2);
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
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
}   // namespace ns_NiPSysModifier_scalar_deleting_dtor

// @f4 0x141c65310  gamebryo/corelibs/niparticle/NiPSysModifier.h:31
namespace ns_NiPSysModifier_GetRTTI {
extern const NiRTTI NiPSysModifier_ms_RTTI;

class NiPSysModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysModifier::GetRTTI() const
{
    return &NiPSysModifier_ms_RTTI;
}
}   // namespace ns_NiPSysModifier_GetRTTI

// @f4 0x141c65320  gamebryo/corelibs/niparticle/NiPSysModifier.inl:26
struct NiPSysModifier;

struct NiPSysModifier
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    void SetName();
};

void BSFixedString_operator_assign(void*);

void NiPSysModifier::SetName()
{
    BSFixedString_operator_assign(&m10);
}

// @f4 0x142af2b90  gamebryo/corelibs/niparticle/NiPSysModifier.cpp:22
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysModifier_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysModifier type by name.  src: STRING "NiPSysModifier"
void init_NiPSysModifier_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysModifier_ms_RTTI, "NiPSysModifier", &NiObject_ms_RTTI);
}
