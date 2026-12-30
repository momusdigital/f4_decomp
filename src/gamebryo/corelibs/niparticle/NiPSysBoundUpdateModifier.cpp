// Functions of gamebryo/corelibs/niparticle/NiPSysBoundUpdateModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <type_traits>
#include "NiObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>
#include "NiBound.h"
#include "types/NiParticleSystem.h"

// @f4 0x141c6b550  gamebryo/corelibs/niparticle/NiPSysBoundUpdateModifier.cpp:364
namespace ns_NiPSysBoundUpdateModifier_CreateClone {
// NiPSysBoundUpdateModifier::CreateClone (vtable slot 26): makes a new modifier
// on the game heap (memory context 0x3E), copies the base modifier members, then
// sets the update skip count through its setter.

extern __declspec(thread) uint32_t etMemContextS;

struct NiCloningProcess;

class NiBound;
struct NiPSysBoundUpdateModifier
{
	void* vtbl;
	char pad08[0x28];
	uint16_t updateSkip;    // +0x30
	uint16_t updateCount;   // +0x32
	char pad34[4];
	NiBound* system;           // +0x38
};

extern void* NiPSysBoundUpdateModifier_vftable;  // NiPSysBoundUpdateModifier vtable

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifier_ctor(void* memory);
void NiPSysModifier_CopyMembers(void* self, void* clone, void* cloning);
void NiPSysBoundUpdateModifier_SetUpdateSkip(NiPSysBoundUpdateModifier* self, uint16_t updateSkip);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct ContextSave_NiPSysBoundUpdateModifier_CreateClone
{
	explicit ContextSave_NiPSysBoundUpdateModifier_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

NiObject* NiPSysBoundUpdateModifier_CreateClone(NiPSysBoundUpdateModifier* self, NiCloningProcess& kCloning)
{
	ContextSave_NiPSysBoundUpdateModifier_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysBoundUpdateModifier), 0, false);
	NiPSysBoundUpdateModifier* clone;
	if (memory) {
		NiPSysModifier_ctor(memory);
		clone = (NiPSysBoundUpdateModifier*)memory;
		clone->vtbl = &NiPSysBoundUpdateModifier_vftable;
		clone->updateSkip = 0;
		clone->updateCount = 0;
		clone->system = 0;
	} else
		clone = 0;
	NiPSysModifier_CopyMembers(self, clone, &kCloning);
	NiPSysBoundUpdateModifier_SetUpdateSkip(clone, self->updateSkip);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysBoundUpdateModifier_CreateClone

// @f4 0x141c6b630  gamebryo/corelibs/niparticle/NiPSysBoundUpdateModifier.cpp:368
namespace ns_NiPSysBoundUpdateModifier_CopyMembers {
struct NiPSysBoundUpdateModifier;

struct NiPSysBoundUpdateModifier
{
	char pad00[0x30];
	unsigned short m_sUpdateSkip;
    void CopyMembers(unsigned __int64 auiArg1);
};

void NiPSysModifier_CopyMembers();
void NiPSysBoundUpdateModifier_SetUpdateSkip(unsigned __int64, unsigned int);

void NiPSysBoundUpdateModifier::CopyMembers(unsigned __int64 pkDest)
{
	NiPSysModifier_CopyMembers();
	NiPSysBoundUpdateModifier_SetUpdateSkip(pkDest, m_sUpdateSkip);
}
}   // namespace ns_NiPSysBoundUpdateModifier_CopyMembers

// @f4 0x141c6b670  gamebryo/corelibs/niparticle/NiPSysBoundUpdateModifier.cpp:381
namespace ns_NiPSysBoundUpdateModifier_LoadBinary {
// NiPSysBoundUpdateModifier::LoadBinary (vtable slot 27): loads the base
// modifier data, then the update skip count and applies it.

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
struct NiPSysBoundUpdateModifier
{
	char pad00[0x30];
	uint16_t updateSkip;  // +0x30
};

void NiPSysModifier_LoadBinary(NiPSysBoundUpdateModifier* self, NiStream* stream);
void NiPSysBoundUpdateModifier_SetUpdateSkip(NiPSysBoundUpdateModifier* self, uint16_t skip);

void NiPSysBoundUpdateModifier_LoadBinary(NiPSysBoundUpdateModifier* self, NiStream& stream)
{
	NiPSysModifier_LoadBinary(self, &stream);
	if (stream.fileVersion <= 0x0A010064) {
		uint16_t skip;
		StreamRead(&stream, &skip, 2);
		NiPSysBoundUpdateModifier_SetUpdateSkip(self, skip);
	} else {
		StreamRead(&stream, &self->updateSkip, 2);
		NiPSysBoundUpdateModifier_SetUpdateSkip(self, self->updateSkip);
	}
}
}   // namespace ns_NiPSysBoundUpdateModifier_LoadBinary

// @f4 0x141c6b700  gamebryo/corelibs/niparticle/NiPSysBoundUpdateModifier.cpp:400
void NiPSysModifier_LinkObject();

void NiPSysBoundUpdateModifier_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}

// @f4 0x141c6b710  gamebryo/corelibs/niparticle/NiPSysBoundUpdateModifier.cpp:405
namespace ns_NiPSysBoundUpdateModifier_RegisterStreamables {
// src: PC_PDB_2019 0x141c6b710
class NiStream;

class NiPSysModifier
{
public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

class NiPSysBoundUpdateModifier : public NiPSysModifier
{
public:
    virtual bool RegisterStreamables(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x141c6b710
bool NiPSysBoundUpdateModifier::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifier::RegisterStreamables(kStream);
}
}   // namespace ns_NiPSysBoundUpdateModifier_RegisterStreamables

// @f4 0x141c6b720  gamebryo/corelibs/niparticle/NiPSysBoundUpdateModifier.cpp:410
uint64_t NiPSysModifier_SaveBinary();
class DispatchInterface_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiPSysBoundUpdateModifier_SaveBinary(uint64_t self, uint64_t kStream)
{
    NiPSysModifier_SaveBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_2c*>(value2)->Invoke(self + 0x30, 2);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    return callResult2;
}

// @f4 0x141c6b770  gamebryo/corelibs/niparticle/NiPSysBoundUpdateModifier.cpp:417
namespace ns_NiPSysBoundUpdateModifier_IsEqual {
// NiPSysBoundUpdateModifier::IsEqual (vtable slot 31): equal when the base
// modifier data matches and both use the same update skip count.

struct NiPSysBoundUpdateModifier
{
	char pad00[0x30];
	uint16_t updateSkip;  // +0x30
};

bool NiPSysModifier_IsEqual(NiPSysBoundUpdateModifier* self, NiPSysBoundUpdateModifier* other);

bool NiPSysBoundUpdateModifier_IsEqual(NiPSysBoundUpdateModifier* self, NiPSysBoundUpdateModifier* pkObject)
{
	if (!NiPSysModifier_IsEqual(self, pkObject))
		return false;
	if (pkObject->updateSkip != self->updateSkip)
		return false;
	return true;
}
}   // namespace ns_NiPSysBoundUpdateModifier_IsEqual

// @f4 0x141c6b7b0  gamebryo/corelibs/niparticle/NiPSysBoundUpdateModifier.cpp:378
namespace ns_NiPSysBoundUpdateModifier_CreateObject {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class NiPSysModifier_ctor_ : public NiObject
{
protected:
    NiPSysModifier_ctor_() throw();
public:
    char pad10[0x20];
};

class NiBound;

class NiPSysBoundUpdateModifier : public NiPSysModifier_ctor_
{
public:
    NiPSysBoundUpdateModifier() throw() : m_sUpdateSkip(0), m_usUpdateCount(0), m_pkSkipBounds(0) {}
    virtual void Update();

    static NiObject* CreateObject();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    short m_sUpdateSkip;            // 0x30
    uint16_t m_usUpdateCount;       // 0x32
    NiBound* m_pkSkipBounds;        // 0x38
};

// src: PC_PDB_2019 0x141c6b7b0
NiObject* NiPSysBoundUpdateModifier::CreateObject()
{
    ScopedMemoryContext context(0x3e);
    return new NiPSysBoundUpdateModifier;
}
}   // namespace ns_NiPSysBoundUpdateModifier_CreateObject

// @f4 0x141c6b870  gamebryo/corelibs/niparticle/NiPSysBoundUpdateModifier.cpp:32
namespace ns_NiPSysBoundUpdateModifier_ctor_char {
// src: symbol map (??0BSFixedString@@QEAA@PEBD@Z)
class BSFixedString
{
public:
	BSFixedString(const char* string) throw();
	~BSFixedString() throw();

	const char* data;
};

// Stand-in for NiPSysModifier (src: RTTI); its constructor is NiPSysModifier_ctor_BSFixedString.
class NiPSysModifier_ctor_BSFixedString_
{
public:
	NiPSysModifier_ctor_BSFixedString_(const BSFixedString& name, uint32_t order) throw();
	virtual ~NiPSysModifier_ctor_BSFixedString_();

	char pad08[0x30 - 0x8];
};

// src: RTTI (class name)
class NiBound;
class NiPSysBoundUpdateModifier : public NiPSysModifier_ctor_BSFixedString_
{
public:
	NiPSysBoundUpdateModifier(const char* name, uint16_t order) throw();
	virtual ~NiPSysBoundUpdateModifier();

	uint16_t updateSkip;	// 0x30
	uint16_t counter;		// 0x32
	char pad34[4];
	NiBound* bound;			// 0x38
};

void NiPSysBoundUpdateModifier_SetUpdateSkip(NiPSysBoundUpdateModifier* self, uint16_t order) throw();

NiPSysBoundUpdateModifier::NiPSysBoundUpdateModifier(const char* pcName, uint16_t sUpdateSkip) throw()
	: NiPSysModifier_ctor_BSFixedString_(BSFixedString(pcName), 0x1b58)
{
	counter = 0;
	bound = 0;
	updateSkip = sUpdateSkip;
	NiPSysBoundUpdateModifier_SetUpdateSkip(this, sUpdateSkip);
}
}   // namespace ns_NiPSysBoundUpdateModifier_ctor_char

// @f4 0x141c6b8e0  gamebryo/corelibs/niparticle/NiPSysBoundUpdateModifier.cpp:37
namespace ns_NiPSysBoundUpdateModifier_dtor {
// The vftable stamped onto this object.  src: RTTI (??_7NiPSysBoundUpdateModifier@@6B@)
extern "C" char NiPSysBoundUpdateModifier_vftable;
// The shared scrap heap and its one-time initialisation state.  src: reasoned name
extern "C" char MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
extern "C" void MemoryManager_Deallocate(void* heap, void* member, uint32_t zero);
extern "C" void NiPSysModifier_dtor(void* self);

// NiPSysBoundUpdateModifier.  src: RTTI
struct NiPSysBoundUpdateModifier {
    void* vtable;                 // 0x00
    uint8_t pad08[0x30];          // 0x08 .. 0x37
    NiBound* member38;               // 0x38
};

// Destroy: restore the vftable, ensure the scrap heap is up, deregister the
// bound object, then chain to the base destructor.  src: reasoned name
void DestroyNiPSysBoundUpdateModifier(NiPSysBoundUpdateModifier* self)
{
    void* member = self->member38;
    self->vtable = &NiPSysBoundUpdateModifier_vftable;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, member, 0);
    NiPSysModifier_dtor(self);
}
}   // namespace ns_NiPSysBoundUpdateModifier_dtor

// @f4 0x141c6bdf0  gamebryo/corelibs/niparticle/NiPSysBoundUpdateModifier.cpp:347
// Sets the modifier's particle system: clears the byte at +0x19D of the old system, sets it on the new one, then
// sets the system as any particle-system modifier.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



// src: RTTI (NiPSysModifier); the field as the NIF format names it (src: nif.xml (NifTools), Target).
class NiPSysModifier : public NiObject
{
public:
    void SetSystemPointer(NiParticleSystem* system);   // sets the modifier's particle system

    unsigned char unknown010[0x10];
    NiParticleSystem* target;   // 020
};

// src: RTTI (NiPSysBoundUpdateModifier)
class NiPSysBoundUpdateModifier : public NiPSysModifier
{
public:
    void SetSystemPointer(NiParticleSystem* system);
};

void NiPSysBoundUpdateModifier::SetSystemPointer(NiParticleSystem* system)
{
    if (target)
        target->m_bDynamicBounds = false;
    if (system)
        system->m_bDynamicBounds = true;
    NiPSysModifier::SetSystemPointer(system);
}

// @f4 0x141c6be20  gamebryo/corelibs/niparticle/NiPSysBoundUpdateModifier.cpp:43
namespace ns_NiPSysBoundUpdateModifier_ctor {
struct NiPSysBoundUpdateModifier
{
	void** pVtable;
	char pad08[0x28];
	unsigned int u30;
	char pad34[0x4];
	unsigned __int64 m_pkSkipBounds;
};
extern void* NiPSysBoundUpdateModifier_vftable[];
void NiPSysModifier_ctor(NiPSysBoundUpdateModifier* apThis);

NiPSysBoundUpdateModifier* NiPSysBoundUpdateModifier_ctor(NiPSysBoundUpdateModifier* apThis)
{
	NiPSysModifier_ctor(apThis);
	apThis->pVtable = NiPSysBoundUpdateModifier_vftable;
	apThis->u30 = 0;
	apThis->m_pkSkipBounds = 0;
	return apThis;
}
}   // namespace ns_NiPSysBoundUpdateModifier_ctor

// @f4 0x141c6c5c0  gamebryo/corelibs/niparticle/NiPSysBoundUpdateModifier.cpp:378
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysBoundUpdateModifier_CreateObject();

void CreateNS_NiPSysBoundUpdateModifier_Create(void)
{
    NiPSysBoundUpdateModifier_CreateObject();
    return;
}

// @f4 0x141c6c5d0
namespace ns_NiPSysBoundUpdateModifier_scalar_deleting_dtor {
// The engine heap: the one-time setup state and the manager block.  src: modding community
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The base modifier's destructor.  src: shared symbol map (NiPSysModifier vtable)
void NiPSysModifier_dtor(void* modifier);

// Returns a block to the engine heap, setting it up the first time.  src: modding community
inline void FreeBlock(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, false);
}


// The bound-update modifier of a particle system.  src: RTTI (??_7NiPSysBoundUpdateModifier@@6B@)
class NiParticleSystem;
class NiPSysBoundUpdateModifier {
public:
    virtual void Update(float deltaTime);
    ~NiPSysBoundUpdateModifier();

    uint32_t refCount;      // 0x08
    uint32_t unk0C;         // 0x0c
    void* name;             // 0x10
    void* unk18;            // 0x18
    NiParticleSystem* target;           // 0x20
    uint32_t unk28;         // 0x28
    uint32_t unk2C;         // 0x2c
    uint16_t boundCount;    // 0x30
    uint16_t m_usUpdateCount;         // 0x32
    uint32_t unk34;         // 0x34
    NiBound* bounds;        // 0x38
};

NiPSysBoundUpdateModifier::~NiPSysBoundUpdateModifier()
{
    FreeBlock(bounds);
    NiPSysModifier_dtor(this);
}

// src: RTTI (slot 0 of ??_7NiPSysBoundUpdateModifier@@6B@: the deleting destructor)
void* NiPSysBoundUpdateModifier_scalar_deleting_dtor(NiPSysBoundUpdateModifier* self, uint32_t flags)
{
    self->~NiPSysBoundUpdateModifier();

    if (flags & 1)
        FreeBlock(self);

    return self;
}
}   // namespace ns_NiPSysBoundUpdateModifier_scalar_deleting_dtor

// @f4 0x141c6c6c0  gamebryo/corelibs/niparticle/NiPSysBoundUpdateModifier.h:31
namespace ns_NiPSysBoundUpdateModifier_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysBoundUpdateModifier_ms_RTTI;

class NiPSysBoundUpdateModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysBoundUpdateModifier::GetRTTI() const
{
    return &NiPSysBoundUpdateModifier_ms_RTTI;
}
}   // namespace ns_NiPSysBoundUpdateModifier_GetRTTI

// @f4 0x141c6c6d0  gamebryo/corelibs/niparticle/BSStripPSysData.h:141
namespace ns_BSStripPSysData_StripData_NextIndex {
struct WrappedRange
{
    char reserved[0x10];
    int count;
};

// src: reasoned name (next index, wrapped into [0, count) with a non-negative modulo)
int WrappedRange_Next(const WrappedRange* range, int aiIndex)
{
    int wrapped = (aiIndex + 1) % range->count;
    if (wrapped < 0)
        wrapped += range->count;
    return wrapped;
}
}   // namespace ns_BSStripPSysData_StripData_NextIndex

// @f4 0x141c6c6f0  gamebryo/corelibs/nimain/win32/NiMath.inl:137
// Returns the smaller of two signed values.
int NiMin(int a, int b)
{
    return a < b ? a : b;
}

// @f4 0x141c6c700  gamebryo/corelibs/niparticle/BSStripPSysData.h:132
namespace ns_BSStripPSysData_StripData_NormalizeIndex {
struct WrappedRange
{
    char reserved[0x10];
    int count;
};

// src: reasoned name (index wrapped into [0, count) with a non-negative modulo)
int WrappedRange_Wrap(const WrappedRange* range, int aiIndex)
{
    int wrapped = aiIndex % range->count;
    if (wrapped < 0)
        wrapped += range->count;
    return wrapped;
}
}   // namespace ns_BSStripPSysData_StripData_NormalizeIndex

// @f4 0x141c6c720  gamebryo/corelibs/nimain/NiParticlesData.h:172
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    char unk20;
};

void* NiParticlesData_QBound(C* self)
{
    return &self->unk20;
}

// @f4 0x141c6c730  gamebryo/corelibs/niparticle/NiParticleSystem.inl:121
struct Obj {
    char m_pad[0x19d];
    unsigned char m_value;
};

void NiParticleSystem_SetDynamicBounds(Obj* self, unsigned char v) { self->m_value = v; }

// @f4 0x141c6c740  gamebryo/corelibs/niparticle/NiPSysBoundUpdateModifier.inl:21
namespace ns_NiPSysBoundUpdateModifier_SetUpdateSkip {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager*, unsigned*);
void* MemoryManager_Allocate(HeapManager*, size_t, unsigned, bool);
void MemoryManager_Deallocate(HeapManager*, void*, bool);

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};
extern const NiPoint3 NiPoint3_ZERO;

struct NiBound {
    NiPoint3 center;
    float radius;
    NiBound() : center(NiPoint3_ZERO), radius(0.0f) {}
    void clear() {
        center = NiPoint3_ZERO;
        radius = 0.0f;
    }
    static void* operator new[](size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete[](void* data) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
    }
};
struct NiPSysBoundUpdateModifier {
    char modifierData[0x30];
    short updateSkip;
    NiBound* bounds;
    void SetUpdateSkip(short updateSkip);
};

void NiPSysBoundUpdateModifier::SetUpdateSkip(short sUpdateSkip) {
    this->updateSkip = sUpdateSkip;
    delete[] bounds;
    short count = sUpdateSkip > 1 ? sUpdateSkip : short(1);
    bounds = new NiBound[count];
    for (int i = 0; i < count; ++i)
        bounds[i].clear();
}
}   // namespace ns_NiPSysBoundUpdateModifier_SetUpdateSkip

// @f4 0x142af2ff0  gamebryo/corelibs/niparticle/NiPSysBoundUpdateModifier.cpp:26
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysBoundUpdateModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysBoundUpdateModifier type by name.  src: STRING "NiPSysBoundUpdateModifier"
void init_NiPSysBoundUpdateModifier_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysBoundUpdateModifier_ms_RTTI, "NiPSysBoundUpdateModifier", &NiPSysModifier_ms_RTTI);
}
