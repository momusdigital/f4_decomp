// Functions of bsmain/BSPSysScaleModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>
#include "shared/OwnedRef.h"
#include "fields/BSPSysScaleModifier.h"
#include "types/BSTableCurve.h"
#include "types/NiParticleSystem.h"
#include "types/NiRTTI.h"
#include "types/NiParticleInfo.h"
#include "shared/NiQuaternion.h"
#include "NiPoint3.h"
#include "shared/NiColorA.h"

// @f4 0x141cfe280  bsmain/BSPSysScaleModifier.cpp:80
uint64_t NiPSysModifier_CopyMembers();
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_3d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void BSPSysScaleModifier_CopyMembers(uint64_t self, uint64_t pkDest)
{
    NiPSysModifier_CopyMembers();
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(pkDest + 0x30);
    const uint64_t value251 = *reinterpret_cast<const uint64_t*>(self + 0x30);
    if (!(value211 == value251)) {
        if (!(value251 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value251)->value);
        }
        *reinterpret_cast<uint64_t*>(pkDest + 0x30) = value251;
        if (!(value211 == 0)) {
            const uint32_t atomicValue521 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value211)->value));
            if (!(atomicValue521 != 0)) {
                const uint64_t value581 = *reinterpret_cast<const uint64_t*>(value211);
                reinterpret_cast<DispatchInterface_3d*>(value211)->Invoke();
            }
        }
    }
}

// @f4 0x141cfe2e0  bsmain/BSPSysScaleModifier.cpp:91
namespace ns_BSPSysScaleModifier_LoadBinary {
struct BSPSysScaleModifier;
struct Object2;
struct BSTableCurve;

struct BSPSysScaleModifier
{
    uint8_t pad0[0x30];
    BSTableCurve* spTableCurve; // +0x30
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct BSTableCurve
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiPSysModifier_LoadBinary(void*, void*);
Object2* BSTableCurve_ctor(void*);
void BSTableCurve_LoadBinary(void*, void*);

void BSPSysScaleModifier_LoadBinary(BSPSysScaleModifier* apArg1, void* kStream)
{
    NiPSysModifier_LoadBinary(apArg1, kStream);
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result3 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x20, 0, 0);
    Object2* value5 = (Object2*)result3;
    if (result3 != 0)
    {
        Object2* result4 = BSTableCurve_ctor(result3);
        value5 = result4;
    }
    if (apArg1->spTableCurve != (void*)value5)
    {
        BSTableCurve* value7 = apArg1->spTableCurve;
        if (value5 != 0)
        {
            void* value6 = apArg1->spTableCurve;
            _InterlockedIncrement((long*)&value5->m8);
            value7 = (BSTableCurve*)value6;
        }
        apArg1->spTableCurve = (BSTableCurve*)value5;
        if (value7 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value7->m_uiRefCount);
            if (count0 == 0)
            {
                value7->DeleteThis();
            }
        }
    }
    BSTableCurve_LoadBinary(apArg1->spTableCurve, kStream);
}
}   // namespace ns_BSPSysScaleModifier_LoadBinary

// @f4 0x141cfe380  bsmain/BSPSysScaleModifier.cpp:99
void NiPSysModifier_LinkObject();

void BSPSysScaleModifier_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}

// @f4 0x141cfe390  bsmain/BSPSysScaleModifier.cpp:104
void NiPSysModifier_RegisterStreamables();

void BSPSysScaleModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}

// @f4 0x141cfe3a0  bsmain/BSPSysScaleModifier.cpp:109
namespace ns_BSPSysScaleModifier_SaveBinary {
// The effect modifier that owns the emitter this virtual slot forwards to.
// src: RTTI (BSPSysScaleModifier, virtual function slot 30)
struct BSPSysScaleModifier {
    char pad00[0x30];  // +0x00
    BSTableCurve* emitter;     // +0x30
};

// Sets up the modifier from its creation data.  src: reasoned name
extern "C" void NiPSysModifier_SaveBinary(BSPSysScaleModifier* self, void* data);

// Forwards the creation data to the modifier's emitter.  src: reasoned name
extern "C" void BSTableCurve_SaveBinary(void* emitter, void* data);

// Initialises the scale modifier.  src: reasoned name
void InitializeScaleModifier(BSPSysScaleModifier* self, void* kStream)
{
    NiPSysModifier_SaveBinary(self, kStream);
    BSTableCurve_SaveBinary(self->emitter, kStream);
}
}   // namespace ns_BSPSysScaleModifier_SaveBinary

// @f4 0x141cfe3e0  bsmain/BSPSysScaleModifier.cpp:116
extern uint64_t NiPSysModifier_IsEqual(void);

uint8_t BSPSysScaleModifier_IsEqual(int64_t self,int64_t pkObject)
{
  uint64_t equal;

  equal = NiPSysModifier_IsEqual();
  if ((char)equal == '\0') {
    return (uint8_t)(equal);
  }
  return (*(int64_t *)(pkObject + 0x30) == *(int64_t *)&((fields::BSPSysScaleModifier *)self)->spTableCurve_m_pObject);
}

// @f4 0x141cfe420  bsmain/BSPSysScaleModifier.cpp:88
namespace ns_BSPSysScaleModifier_CreateObject {
// BSPSysScaleModifier::CreateObject  // src: PDB 1.10.155
// Creates a scale modifier through the game's memory manager.

extern unsigned tls_index;                  // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;    // thread-local memory-manager marker  // src: PDB 1.10.155

extern const unsigned char BSPSysScaleModifier_vftable[];     // BSPSysScaleModifier vftable  // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];           // MemoryManager instance buffer  // src: PDB 1.10.155
extern unsigned MemoryManager_Instance_uiinitFence;                  // MemoryManager init fence  // src: PDB 1.10.155

void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);              // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(unsigned char* buffer, unsigned size, unsigned alignment, bool clear);  // MemoryManager::Allocate  // src: PDB 1.10.155
void NiPSysModifier_ctor(void* object);                                        // NiPSysModifier::NiPSysModifier  // src: PDB 1.10.155

struct BSPSysScaleModifier
{
    const void* volatile vftable;       // 0x00
    char pad[0x28];                     // 0x08
    void* volatile tableCurveObject;    // 0x30  NiPointer<BSTableCurve>::m_pObject
};

// Saves the thread-local memory-manager marker on construction.
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x3b; }
};

void* BSPSysScaleModifier_CreateObject()
{
    Marker marker;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    BSPSysScaleModifier* object = (BSPSysScaleModifier*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x38, 0, false);
    if (object != nullptr)
    {
        NiPSysModifier_ctor(object);
        object->vftable = BSPSysScaleModifier_vftable;
        object->tableCurveObject = nullptr;
        etMemContextS = marker.saved;
        return object;
    }

    etMemContextS = marker.saved;
    return object;
}
}   // namespace ns_BSPSysScaleModifier_CreateObject

// @f4 0x141cfe4e0  bsmain/BSPSysScaleModifier.cpp:30
extern uint8_t BSPSysScaleModifier_vftable[];
uint64_t BSFixedString_ctor_char(uint64_t);
void NiPSysModifier_ctor_BSFixedString(uint64_t, uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);

uint64_t * BSPSysScaleModifier_ctor_char(uint64_t *self,uint64_t pcName,int64_t apTableCurve)

{
  uint64_t value1;
  uint8_t auStackX_8 [8];

  value1 = BSFixedString_ctor_char((uint64_t)(auStackX_8));
  NiPSysModifier_ctor_BSFixedString((uint64_t)(self),(uint64_t)(value1),(uint64_t)(3000));
  BSFixedString_dtor((uint64_t)(auStackX_8));
  *self = (uint64_t)BSPSysScaleModifier_vftable;
  self[6] = apTableCurve;
  if (apTableCurve != 0) {
        _InterlockedIncrement((long *)((int *)(apTableCurve + 8)));
  }
  return self;
}

// @f4 0x141cfe540  bsmain/BSPSysScaleModifier.cpp:44
namespace ns_BSPSysScaleModifier_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// src: RTTI (??_7BSPSysScaleModifier@@6B@ at BSPSysScaleModifier_vftable, the vtable this teardown installs).
extern const void* BSPSysScaleModifier_vftable;

// A BSPSysScaleModifier: the base part (torn down by NiPSysModifier_dtor) up to +0x30, then a reference-counted pointer of its own.
struct BSPSysScaleModifier
{
	const void* m_vtable;  // 00
	uint64_t unk08;  // 08
	uint64_t m_kName_pData;  // 10
	uint64_t unk18;  // 18
	uint64_t m_pkTarget;  // 20
	uint64_t unk28;  // 28
	NiPointer<NiRefObject> m_object30;  // 30

	void* BSPSysScaleModifier_dtor();
	void* NiPSysModifier_dtor();
};

// The destructor written out: installs the class's vtable, sets the pointer at +0x30 to null (releasing what it
// held), the member's own release (now of null), then the base part's teardown.
void* BSPSysScaleModifier::BSPSysScaleModifier_dtor()
{
	m_vtable = &BSPSysScaleModifier_vftable;
	NiRefObject* old = m_object30.m_object;
	if (old) {
		m_object30.m_object = 0;
		old->DecRefCount();
	}
	m_object30.Release();
	return NiPSysModifier_dtor();
}
}   // namespace ns_BSPSysScaleModifier_dtor

// @f4 0x141cfe5b0  bsmain/BSPSysScaleModifier.cpp:57
namespace ns_BSPSysScaleModifier_Update {

// src: reasoned layout. The particle data a modifier updates.
struct NiPSysData {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint16_t m_usActive;       // 14
    uint16_t unk16;
    void* unk018;
    void* unk020;
    void* unk028;
    NiQuaternion* m_pkRotations;
    NiPoint3* pPositions;
    NiColorA* pColors;
    void* m_pfRadii;
    float* m_pfSizes;               // 50
    void* m_pfRotationAngles;
    NiPoint3* m_pkRotationAxes;
    NiColorA* m_pkSubTextureOffsets;
    void* m_pucTextureIndices;
    void* unk078;
    void* unk080;
    void* unk088;
    NiParticleInfo* m_pkParticleInfo;  // 90
};

class BSScaleCurve;
float BSTableCurve_GetSample(BSScaleCurve* curve, float time);  // samples the scale curve

// src: RTTI (.?AVBSPSysScaleModifier@@); fields from this function
class BSPSysScaleModifier {
public:
    virtual ~BSPSysScaleModifier();

    void* unk08;
    void* m_kName_pData;
    void* unk18;
    NiParticleSystem* m_pkTarget;
    void* unk28;
    BSScaleCurve* scales;  // 30
};

// src: RTTI (slot 40 of BSPSysScaleModifier's vtable) and a reasoned name. Sets every active particle's size from the
// scale curve at the particle's relative age.
bool Update(BSPSysScaleModifier* modifier, float time, NiPSysData* pkData)
{
    float* sizes = pkData->m_pfSizes;
    if (sizes) {
        uint32_t count = pkData->m_usActive;
        for (uint32_t i = 0; i < count; ++i) {
            const NiParticleInfo& particle = pkData->m_pkParticleInfo[i];
            sizes[i] = BSTableCurve_GetSample(modifier->scales, particle.m_fAge / particle.m_fLifeSpan);
        }
    }
    return true;
}
}   // namespace ns_BSPSysScaleModifier_Update

// @f4 0x141cfe650  bsmain/BSPSysScaleModifier.cpp:37
namespace ns_BSPSysScaleModifier_ctor {
struct BSPSysScaleModifier
{
	void** pVtable;
	char pad08[0x28];
	volatile unsigned __int64 uiValue;
};
extern void* BSPSysScaleModifier_vftable[];
void NiPSysModifier_ctor(BSPSysScaleModifier* apThis);

BSPSysScaleModifier* BSPSysScaleModifier_ctor(BSPSysScaleModifier* apThis)
{
	NiPSysModifier_ctor(apThis);
	apThis->pVtable = BSPSysScaleModifier_vftable;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace ns_BSPSysScaleModifier_ctor

// @f4 0x141cfe680  bsmain/BSPSysScaleModifier.cpp:88
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPSysScaleModifier_CreateObject();

void CreateNS_BSPSysScaleModifier_Create(void)
{
    BSPSysScaleModifier_CreateObject();
    return;
}

// @f4 0x141cfe6d0  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSTableCurve_operator_assign_BSPSysScaleModifier(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x141cfe710  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSTableCurve_operator_assign_BSPSysScaleModifier_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x141cfe770
namespace ns_BSPSysScaleModifier_scalar_deleting_dtor {
extern "C" const void* const BSPSysScaleModifier_vftable[];
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

struct BSTableCurve
{
    virtual void unk00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct BSPSysScaleModifier
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t unk18;
    uint64_t m_pkTarget;
    uint64_t unk28;
    BSTableCurve* spTableCurve;
};

extern "C" void NiPSysModifier_dtor(BSPSysScaleModifier* object);
void MemoryManager_UpdateInitState(void*, int*);
extern "C" void MemoryManager_Deallocate(uint64_t* heap, BSPSysScaleModifier* object, int mode);

void* BSPSysScaleModifier_scalar_deleting_dtor(BSPSysScaleModifier* object, uint32_t flags)
{
    object->vtable = BSPSysScaleModifier_vftable;

    BSTableCurve* handle = object->spTableCurve;
    if (handle)
    {
        object->spTableCurve = 0;
        long count0 = _InterlockedDecrement(&handle->m_uiRefCount);
        if (count0 == 0)
            handle->DeleteThis();
    }

    handle = object->spTableCurve;
    if (handle)
    {
        if (_InterlockedDecrement(&handle->m_uiRefCount) == 0)
            handle->DeleteThis();
    }

    NiPSysModifier_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer), object, 0);
    }

    return object;
}
}   // namespace ns_BSPSysScaleModifier_scalar_deleting_dtor

// @f4 0x141cfe820  bsmain/BSPSysScaleModifier.h:32
namespace ns_BSPSysScaleModifier_GetRTTI {
extern const NiRTTI BSPSysScaleModifier_ms_RTTI;

class BSPSysScaleModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysScaleModifier::GetRTTI() const
{
    return &BSPSysScaleModifier_ms_RTTI;
}
}   // namespace ns_BSPSysScaleModifier_GetRTTI

// @f4 0x141cfe830  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_BSTableCurve_Release {
// NiPointer_BSTableCurve_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class BSTableCurve {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_BSTableCurve_Release(BSTableCurve* a_object);
};

void Object::NiPointer_BSTableCurve_Release(BSTableCurve* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->DeleteThis();
    }
}
}   // namespace ns_NiPointer_BSTableCurve_Release

// @f4 0x142af59c0  bsmain/BSPSysScaleModifier.cpp:22
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPSysScaleModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysScaleModifier type by name.  src: STRING "BSPSysScaleModifier"
void init_BSPSysScaleModifier_ms_RTTI()
{
    NiRTTI_ctor(&BSPSysScaleModifier_ms_RTTI, "BSPSysScaleModifier", &NiPSysModifier_ms_RTTI);
}
