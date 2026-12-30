// Functions of gamebryo/corelibs/niparticle/NiPSysGravityModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiAVObject.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <atomic>
#include <new>
#include "shared/VirtualObject.h"
#include "shared/NiBinaryStream.h"
#include "shared/FixedString.h"
#include "fields/NiPSysGravityModifier.h"
#include "types/NiNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/BSLines.h"
#include "types/NiCloningProcess.h"
#include "types/NiRTTI.h"
#include "types/NiSwitchNode.h"
#include "types/NiTriStrips.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/bhkNPCollisionObject.h"

// @f4 0x141c5eeb0  gamebryo/corelibs/niparticle/NiPSysGravityModifier.cpp:309
namespace ns_NiPSysGravityModifier_CreateClone {
// NiPSysGravityModifier::CreateClone (vtable slot 26): makes a new modifier on
// the game heap (memory context 0x3E), copies the base modifier members, then
// copies the gravity axis, decay, strength, force type, turbulence, scale and world-aligned flag.

extern __declspec(thread) uint32_t etMemContextS;



struct NiPSysGravityModifier
{
	void* vtbl;
	char pad08[0x30];
	NiPoint3 gravityAxis;  // +0x38
	float decay;                       // +0x44
	float strength;                    // +0x48
	uint32_t forceType;                // +0x4C
	float turbulence;                  // +0x50
	float scale;                       // +0x54
	bool worldAligned;                 // +0x58
};

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
NiPSysGravityModifier* NiPSysGravityModifier_ctor(void* memory);
void NiPSysModifier_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct ContextSave_NiPSysGravityModifier_CreateClone
{
	explicit ContextSave_NiPSysGravityModifier_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

NiObject* NiPSysGravityModifier_CreateClone(NiPSysGravityModifier* self, NiCloningProcess& kCloning)
{
	ContextSave_NiPSysGravityModifier_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysGravityModifier), 0, false);
	NiPSysGravityModifier* clone;
	if (memory)
		clone = NiPSysGravityModifier_ctor(memory);
	else
		clone = 0;
	NiPSysModifier_CopyMembers(self, clone, &kCloning);
	clone->gravityAxis = self->gravityAxis;
	clone->decay = self->decay;
	clone->strength = self->strength;
	clone->forceType = self->forceType;
	clone->turbulence = self->turbulence;
	clone->scale = self->scale;
	clone->worldAligned = self->worldAligned;
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysGravityModifier_CreateClone

// @f4 0x141c5efb0  gamebryo/corelibs/niparticle/NiPSysGravityModifier.cpp:313
namespace ns_NiPSysGravityModifier_CopyMembers {
struct NiPSysGravityModifier;
struct Arg1;

struct NiPSysGravityModifier
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned char m_bWorldAligned;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned char u58;
};

void NiPSysModifier_CopyMembers();

void NiPSysGravityModifier::CopyMembers(Arg1* pkDest)
{
	NiPSysModifier_CopyMembers();
	pkDest->u38 = u38;
	pkDest->u3c = u3c;
	pkDest->u40 = u40;
	pkDest->u44 = u44;
	pkDest->u48 = u48;
	pkDest->u4c = u4c;
	pkDest->u50 = u50;
	pkDest->u54 = u54;
	unsigned char u582 = m_bWorldAligned;
	pkDest->u58 = (unsigned char)u582;
}
}   // namespace ns_NiPSysGravityModifier_CopyMembers

// @f4 0x141c5f010  gamebryo/corelibs/niparticle/NiPSysGravityModifier.cpp:356
namespace ns_NiPSysGravityModifier_LoadBinary {
// NiPSysGravityModifier::LoadBinary (vtable slot 27): loads the base
// modifier data, the gravity object link, axis, decay, strength, force type,
// turbulence (10.0.1.14 and up) and the world-aligned flag.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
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
struct NiPSysGravityModifier
{
	char pad00[0x38];
	NiPoint3 gravityAxis;   // +0x38
	float decay;            // +0x44
	float strength;         // +0x48
	uint32_t forceType;     // +0x4C
	float turbulence;       // +0x50
	float turbulenceScale;  // +0x54
	bool worldAligned;      // +0x58
};

void NiPSysModifier_LoadBinary(NiPSysGravityModifier* self, NiStream* stream);

void NiPSysGravityModifier_LoadBinary(NiPSysGravityModifier* self, NiStream& kStream)
{
	NiPSysModifier_LoadBinary(self, &kStream);
	NiStream_ReadLinkID(&kStream);
	NiPoint3_LoadBinary(&self->gravityAxis, &kStream);
	StreamRead(&kStream, &self->decay, 4);
	StreamRead(&kStream, &self->strength, 4);
	StreamRead(&kStream, &self->forceType, 4);
	if (kStream.fileVersion >= 0x0A00010E) {
		StreamRead(&kStream, &self->turbulence, 4);
		StreamRead(&kStream, &self->turbulenceScale, 4);
	}
	StreamRead(&kStream, &self->worldAligned, 1);
}
}   // namespace ns_NiPSysGravityModifier_LoadBinary

// @f4 0x141c5f120  gamebryo/corelibs/niparticle/NiPSysGravityModifier.cpp:374
// Links a particle gravity modifier after loading: its base class's links, then its gravity object.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class NiStream;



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

    NiObject* GetObjectFromLinkID();   // the next linked object of the stream being loaded

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiPSysModifier)
class NiPSysModifier : public NiObject
{
public:
    void LinkObject(NiStream& stream);   // NiPSysModifier::LinkObject, the base class's own
};

// src: RTTI (NiPSysGravityModifier); the field as the NIF format names it (NifTools nif.xml).
class NiPSysGravityModifier : public NiPSysModifier
{
public:
    void LinkObject(NiStream& stream);

    unsigned char unknown010[0x20];
    NiAVObject* gravityObject;
};

void NiPSysGravityModifier::LinkObject(NiStream& stream)
{
    NiPSysModifier::LinkObject(stream);
    gravityObject = static_cast<NiAVObject*>(stream.GetObjectFromLinkID());
}

// @f4 0x141c5f160  gamebryo/corelibs/niparticle/NiPSysGravityModifier.cpp:381
void NiPSysModifier_RegisterStreamables();

void NiPSysGravityModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}

// @f4 0x141c5f170  gamebryo/corelibs/niparticle/NiPSysGravityModifier.cpp:386
namespace ns_NiPSysGravityModifier_SaveBinary {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback5)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback6)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback7)(uint64_t, uint64_t, uint64_t);
void NiPSysModifier_SaveBinary();
void NiPoint3_SaveBinary(uint64_t, uint64_t);

void NiPSysGravityModifier_SaveBinary(int64_t self,int64_t *kStream)

{

  int64_t *value1;

  int64_t value2;

  NiPSysModifier_SaveBinary();

  (*reinterpret_cast<const StoredCallback1*>((*kStream + 0x58)))((uint64_t)(kStream), (uint64_t)(*(uint64_t *)&((fields::NiPSysGravityModifier *)self)->m_pkGravityObj));

  NiPoint3_SaveBinary((uint64_t)(self + 0x38),(uint64_t)(kStream));

  value1 = (int64_t *)kStream[0x74];

  value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(self + 0x44), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = (int64_t *)kStream[0x74];

  value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(self + 0x48), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = (int64_t *)kStream[0x74];

  value2 = (*reinterpret_cast<const StoredCallback4*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(self + 0x4c), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = (int64_t *)kStream[0x74];

  value2 = (*reinterpret_cast<const StoredCallback5*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(self + 0x50), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = (int64_t *)kStream[0x74];

  value2 = (*reinterpret_cast<const StoredCallback6*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(self + 0x54), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = (int64_t *)kStream[0x74];

  value2 = (*reinterpret_cast<const StoredCallback7*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(self + 0x58), (uint64_t)(1));

  value1[1] = value1[1] + value2;

  return;

}
}   // namespace ns_NiPSysGravityModifier_SaveBinary

// @f4 0x141c5f3e0  gamebryo/corelibs/niparticle/NiPSysGravityModifier.cpp:33
namespace ns_NiPSysGravityModifier_ctor_char {
struct SceneObject;
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
enum GravityForceType {
    PlanarForce,
    SphericalForce
};
class NiPSysGravityModifier;
FixedString* BSFixedString_ctor_char(FixedString*, const char*);
void BSFixedString_dtor(FixedString*);
void NiPSysModifier_ctor_BSFixedString(NiPSysGravityModifier*, const FixedString*, uint32_t);

class NiPSysGravityModifier {
public:
    virtual ~NiPSysGravityModifier();

    NiPSysGravityModifier(SceneObject* object, const NiPoint3& axis, float decay,
                          float strength, GravityForceType force, float turbulence, float scale)
        : gravityObject(object), gravityAxis(axis), decay(decay), strength(strength),
          force(force), turbulence(turbulence), scale(scale), worldAligned(false)
    {
    }

    NiPSysGravityModifier* NiPSysGravityModifier_ctor_char(const char* name, SceneObject* object,
                                       const NiPoint3& axis, float decay, float strength,
                                       GravityForceType force, float turbulence, float scale);

private:
    FixedString name;
    uint32_t order;
    void* particleSystem;
    bool active;
    void* modifierState;
    SceneObject* gravityObject;
    NiPoint3 gravityAxis;
    float decay;
    float strength;
    GravityForceType force;
    float turbulence;
    float scale;
    bool worldAligned;
};

NiPSysGravityModifier* NiPSysGravityModifier::NiPSysGravityModifier_ctor_char(
    const char* pcName, SceneObject* pkGravityObj, const NiPoint3& kGravityAxis, float fDecay,
    float fStrength, GravityForceType eType, float fTurbulence, float fScale)
{
    FixedString modifierName;
    NiPSysModifier_ctor_BSFixedString(this, BSFixedString_ctor_char(&modifierName, pcName), 4000);
    BSFixedString_dtor(&modifierName);
    this->NiPSysGravityModifier::NiPSysGravityModifier(pkGravityObj, kGravityAxis, fDecay, fStrength, eType,
                                                      fTurbulence, fScale);
    return this;
}
}   // namespace ns_NiPSysGravityModifier_ctor_char

// @f4 0x141c601d0  gamebryo/corelibs/niparticle/NiPSysGravityModifier.cpp:326
namespace ns_NiPSysGravityModifier_ProcessClone {
// NiPSysGravityModifier::ProcessClone (vtable slot 32): the clone takes the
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

struct NiPSysGravityModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void NiPSysGravityModifier_ProcessClone(NiPSysGravityModifier* self, NiCloningProcess& kCloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, &kCloning);
    NiObject* clone = 0;
    kCloning.cloneMap.Lookup((NiObject*)self, clone);
    NiPSysGravityModifier* dest = (NiPSysGravityModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = kCloning.cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace ns_NiPSysGravityModifier_ProcessClone

// @f4 0x141c602e0  gamebryo/corelibs/niparticle/NiPSysGravityModifier.cpp:41
namespace ns_NiPSysGravityModifier_ctor {
// src: PC_PDB_2019 0x141c602e0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class NiPSysModifier
{
protected:
    NiPSysModifier();
    virtual ~NiPSysModifier();
    uint8_t pad08[0x28];
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& a) : unk00(a.unk00), unk04(a.unk04), unk08(a.unk08) {}

    float unk00;
    float unk04;
    float unk08;
};

struct NiPSysGravityModifier_ForceType
{
    NiPSysGravityModifier_ForceType() : unk00(0) {}

    uint32_t unk00;   // 00
};

extern NiPoint3 NiPoint3_UNIT_X;

class NiPSysGravityModifier : public NiPSysModifier
{
public:
protected:
    NiPSysGravityModifier();

public:
    NiAVObject* m_pkGravityObj;   // 30
    NiPoint3 m_kGravityAxis;   // 38 NiPoint3
    float m_fDecay;   // 44
    float m_fStrength;   // 48
    NiPSysGravityModifier_ForceType m_eType;   // 4C NiPSysGravityModifier::ForceType
    float m_fTurbulence;   // 50
    float m_fScale;   // 54
    bool m_bWorldAligned;   // 58
};

NiPSysGravityModifier::NiPSysGravityModifier()
    : NiPSysModifier(), m_pkGravityObj(0), m_kGravityAxis(NiPoint3_UNIT_X), m_fDecay(0.0f), m_fStrength(1.0f), m_eType(), m_fTurbulence(0.0f), m_fScale(1.0f), m_bWorldAligned(false)
{
}
}   // namespace ns_NiPSysGravityModifier_ctor

// @f4 0x141c60350  gamebryo/corelibs/niparticle/NiPSysGravityModifier.cpp:353
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysGravityModifier_CreateObject();

void CreateNS_NiPSysGravityModifier_Create(void)
{
    NiPSysGravityModifier_CreateObject();
    return;
}

// @f4 0x141c60360  gamebryo/corelibs/nisystem/nibinaryloadsave.h:77
namespace ns_NiBinaryStreamLoadEnum_NiPSysGravityModifier_ForceType {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoadEnum_NiPSysGravityModifier_ForceType(NiBinaryStream* is, void* pValue)
{
	is->m_uiAbsoluteCurrentPos += is->Read(pValue, 4);
}
}   // namespace ns_NiBinaryStreamLoadEnum_NiPSysGravityModifier_ForceType

// @f4 0x141c60380  gamebryo/corelibs/nisystem/nibinaryloadsave.h:130
struct PositionTrackingStream {
    typedef size_t (*Transfer)(PositionTrackingStream*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord(PositionTrackingStream* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}

// @f4 0x141c603a0  gamebryo/corelibs/nimain/NiStream.inl:42
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiStreamLoadEnum_NiPSysGravityModifier_ForceType(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}

// @f4 0x141c603d0  gamebryo/corelibs/nimain/NiStream.inl:69
namespace ns_NiStreamSaveEnum_NiPSysGravityModifier_ForceType {
struct NiStream
{
    uint8_t unknown000[0x3a0];
    VirtualObject* m_pkOstr;
};

void NiStreamSaveEnum_NiPSysGravityModifier_ForceType(NiStream* kStream, void* context)
{
    VirtualObject* vo = kStream->m_pkOstr;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveEnum_NiPSysGravityModifier_ForceType

// @f4 0x141c60410
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysGravityModifier_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c60470  gamebryo/corelibs/niparticle/NiPSysGravityModifier.h:28
namespace ns_NiPSysGravityModifier_GetRTTI {
extern const NiRTTI NiPSysGravityModifier_ms_RTTI;

class NiPSysGravityModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysGravityModifier::GetRTTI() const
{
    return &NiPSysGravityModifier_ms_RTTI;
}
}   // namespace ns_NiPSysGravityModifier_GetRTTI

// @f4 0x141c60480  gamebryo/corelibs/niparticle/NiPSysGravityModifier.h:73
struct C {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    unsigned char unk58;
};

unsigned char NiPSysGravityModifier_GetWorldAligned(C* self)
{
    return self->unk58;
}

// @f4 0x141c60490  gamebryo/corelibs/nimain/win32/NiMath.inl:70
void expf_2();

void NiExp(void)
{
    expf_2();
    return;
}

// @f4 0x141c604a0  gamebryo/corelibs/niparticle/NiParticleInfo.h:73
struct NiParticleInfo {
    long long unk00;
    long long unk08;
    unsigned char pad10;
    unsigned char pad11;
    unsigned char pad12;
    unsigned char pad13;
    float m_fLastUpdate;
    float QLastUpdate();
};

float NiParticleInfo::QLastUpdate()
{
    return m_fLastUpdate;
}

// @f4 0x142af2550  gamebryo/corelibs/niparticle/NiPSysGravityModifier.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysGravityModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysGravityModifier type by name.  src: STRING "NiPSysGravityModifier"
void init_NiPSysGravityModifier_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysGravityModifier_ms_RTTI, "NiPSysGravityModifier", &NiPSysModifier_ms_RTTI);
}
