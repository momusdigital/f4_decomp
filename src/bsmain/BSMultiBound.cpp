// Functions of bsmain/BSMultiBound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/Pointer.h"
#include "NiPointer.h"
#include "types/NiStream.h"
#include "types/BSMultiBoundShape.h"
#include "types/NiRTTI.h"

// @f4 0x141caa600  bsmain/BSMultiBound.cpp:70
namespace ns_BSMultiBound_CopyMembers {
uint64_t NiObject_CopyMembers();
class BSMultiBoundShape {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t CreateClone(uint64_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint64_t BSMultiBound_CopyMembers(uint64_t self, uint64_t pDest, uint64_t arCloneData)
{
    NiObject_CopyMembers();
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    const uint64_t callResult391 = reinterpret_cast<BSMultiBoundShape*>(value291)->CreateClone(arCloneData);
    const uint64_t value451 = *reinterpret_cast<const uint64_t*>(pDest + 0x18);
    if (!(value451 == callResult391)) {
        if (!(callResult391 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult391)->value);
        }
        *reinterpret_cast<uint64_t*>(pDest + 0x18) = callResult391;
        if (!(value451 == 0)) {
            const uint32_t atomicValue721 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value451)->value));
            if (!(atomicValue721 != 0)) {
                const uint64_t value781 = *reinterpret_cast<const uint64_t*>(value451);
                const uint64_t callResult811 = reinterpret_cast<NiRefObject*>(value451)->DeleteThis();
                return callResult811;
            } else {
                return callResult391;
            }
        } else {
            return callResult391;
        }
    } else {
        return callResult391;
    }
}
}   // namespace ns_BSMultiBound_CopyMembers

// @f4 0x141caa670  bsmain/BSMultiBound.cpp:86
void NiObject_LoadBinary(void*, void*);
void NiStream_ReadLinkID(void*);

void BSMultiBound_LoadBinary(void* apArg1, void* apArg2)
{
    NiObject_LoadBinary(apArg1, apArg2);
    NiStream_ReadLinkID(apArg2);
}

// @f4 0x141caa6a0  bsmain/BSMultiBound.cpp:97



// src: RTTI
class BSMultiBound : public NiRefObject
{
public:
    void LinkObject(NiStream& stream);

    uint32_t                     uiBoundFrameCount;
    NiPointer<BSMultiBoundShape> shape; // 0x18
};


void               NiObject_LinkObject(BSMultiBound* object, NiStream& stream); // the base class LinkObject
BSMultiBoundShape* NiStream_GetObjectFromLinkID(NiStream& stream);                       // next linked object from the stream

// Resolves the shape reference after loading.
// src: RTTI (BSMultiBound, virtual slot 28) + modding community (slot 28 of NiObject is LinkObject)
void BSMultiBound::LinkObject(NiStream& stream)
{
    NiObject_LinkObject(this, stream);
    shape = NiStream_GetObjectFromLinkID(stream);
}

// @f4 0x141caa700  bsmain/BSMultiBound.cpp:111
namespace ns_BSMultiBound_RegisterStreamables {
class BSMultiBound;
extern "C" bool NiObject_RegisterStreamables(void* self, void* arg);

extern "C" bool BSMultiBound_RegisterStreamables(BSMultiBound* self, void* arStream)
{
    if (!NiObject_RegisterStreamables(self, arStream)) {
        return false;
    }
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x18);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*VFunc)(void*, void*);
    VFunc func = reinterpret_cast<VFunc>(vtable[0xE8 / 8]);
    func(obj, arStream);
    return true;
}
}   // namespace ns_BSMultiBound_RegisterStreamables

// @f4 0x141caa750  bsmain/BSMultiBound.cpp:127
namespace ns_BSMultiBound_SaveBinary {
class NiStream;
struct BSMultiBound;

class NiStream
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void RegisterFixedString();
	virtual void RegisterSaveObject();
	virtual void ChangeObject();
	virtual void GetLinkIDFromObject();
	virtual void SaveLinkID(unsigned __int64);
};

struct BSMultiBound
{
	char pad00[0x18];
	unsigned __int64 spShape;
};

void NiObject_SaveBinary();

void BSMultiBound_SaveBinary(BSMultiBound* apThis, NiStream& arStream)
{
	NiObject_SaveBinary();
	arStream.SaveLinkID(apThis->spShape);
}
}   // namespace ns_BSMultiBound_SaveBinary

// @f4 0x141caa790  bsmain/BSMultiBound.cpp:139
namespace ns_BSMultiBound_IsEqual {
struct Arg1;
struct BSMultiBound;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
};

struct BSMultiBound
{
	char pad00[0x10];
	unsigned int uiBoundFrameCount;
	char pad14[0x4];
	unsigned __int64 spShape;
};

void NiObject_IsEqual();

unsigned char BSMultiBound_IsEqual(BSMultiBound* apThis, Arg1* apObject)
{
	NiObject_IsEqual();
	if (apThis->spShape == apObject->u18)
	{
	unsigned int u102 = apObject->u10;
	if (apThis->uiBoundFrameCount == u102)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_BSMultiBound_IsEqual

// @f4 0x141caa870  bsmain/BSMultiBound.cpp:37
namespace ns_BSMultiBound_ctor {
extern void* BSMultiBound_vftable[]; // ??_7BSMultiBound@@6B@

void NiObject_ctor(void* object); // base constructor

// A reference-counted object (count at 8; slot 1 destroys it).
struct BSMultiBoundShape
{
    virtual void unk00();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

// src: Bethesda's NiPointer
struct Pointer
{
    void Reset()
    {
        BSMultiBoundShape* old = ptr;
        if (old)
        {
            ptr = NULL;
            if (_InterlockedDecrement(&old->refCount) == 0)
            {
                old->DeleteThis();
            }
        }
    }

    BSMultiBoundShape* volatile ptr;
};

// src: RTTI
struct BSMultiBound
{
    BSMultiBound* BSMultiBound_ctor(); // constructor

    void**            vtable; // 0x00
    uint8_t           unk08[8];
    uint32_t          uiBoundFrameCount;  // 0x10
    uint8_t           unk14[4];
    Pointer data;   // 0x18
};

BSMultiBound* BSMultiBound::BSMultiBound_ctor()
{
    NiObject_ctor(this);
    vtable = BSMultiBound_vftable;
    data.ptr = NULL;
    uiBoundFrameCount = 0;
    data.Reset();
    return this;
}
}   // namespace ns_BSMultiBound_ctor

// @f4 0x141caa8c0  bsmain/BSMultiBound.cpp:46
namespace ns_BSMultiBound_dtor {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_46 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

extern unsigned char BSMultiBound_vftable[];
extern unsigned char NiRefObject_vftable[];
extern volatile long NiRefObject_ms_uiObjects;

uint64_t BSMultiBound_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSMultiBound_vftable);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    if (!(value231 == 0)) {
        *reinterpret_cast<uint64_t*>(self + 0x18) = 0;
        const uint32_t atomicValue401 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value231)->value));
        if (!(atomicValue401 != 0)) {
            const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<NiRefObject*>(value231)->DeleteThis();
        }
    }
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    if (!(value521 == 0)) {
        const uint32_t atomicValue611 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value521)->value));
        if (!(atomicValue611 != 0)) {
            const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value521);
            reinterpret_cast<DispatchInterface_46*>(value521)->DeleteThis();
        }
    }
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiRefObject_vftable);
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    return reinterpret_cast<uintptr_t>(NiRefObject_vftable);
}
}   // namespace ns_BSMultiBound_dtor

// @f4 0x141caa930  bsmain/BSMultiBound.cpp:185
namespace ns_BSMultiBound_GetPointWithin {
class BSMultiBoundShape {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void QType();
    virtual void QMultiBoundRadius();
    virtual void Slot42();
    virtual void Slot43();
    virtual void WithinFrustum();
    virtual void CompletelyWithinFrustum();
    virtual void GetNiBound();
    virtual bool GetPointWithin();
};

struct BSMultiBound {
    char unk00[0x18];
    BSMultiBoundShape* spShape;  // 18
    bool GetPointWithin() const;
};

// src: reasoned; slot 47 of the target, or false without one. Name unknown.
bool BSMultiBound::GetPointWithin() const
{
    BSMultiBoundShape* target = spShape;
    if (target) {
        return target->GetPointWithin();
    }
    return false;
}
}   // namespace ns_BSMultiBound_GetPointWithin

// @f4 0x141caa950  bsmain/BSMultiBound.cpp:161
void BSMultiBound_CreateObject();

void CreateNS_BSMultiBound_Create(void)
{
    BSMultiBound_CreateObject();
    return;
}

// @f4 0x141caa960  gamebryo/corelibs/nimain/nismartpointer.h:36
Pointer* NiPointer_BSMultiBoundShape_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x141caa970  gamebryo/corelibs/nimain/nismartpointer.h:119
namespace ns_NiPointer_BSMultiBoundShape_dtor {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void NiPointer_BSMultiBoundShape_dtor(NiRefObject** apObject)
{
	NiRefObject* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace ns_NiPointer_BSMultiBoundShape_dtor

// @f4 0x141caa990  gamebryo/corelibs/nimain/nismartpointer.h:179
namespace ns_NiPointer_BSMultiBoundShape_operator_eq {
class NiObject {
public:
    bool NiPointer_BSMultiBoundShape_operator_eq(const NiObject* other);

    void* vtable;
};

bool NiObject::NiPointer_BSMultiBoundShape_operator_eq(const NiObject* ptr)
{
    return vtable == ptr->vtable;
}
}   // namespace ns_NiPointer_BSMultiBoundShape_operator_eq

// @f4 0x141caa9a0
struct MemoryManager;
struct Object;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSMultiBound_dtor(Object* object);

Object* BSMultiBound_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    BSMultiBound_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}

// @f4 0x141caaa00  bsmain/BSMultiBound.h:41
namespace ns_BSMultiBound_GetRTTI {
extern const NiRTTI BSMultiBound_ms_RTTI;

class BSMultiBound {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMultiBound::GetRTTI() const
{
    return &BSMultiBound_ms_RTTI;
}
}   // namespace ns_BSMultiBound_GetRTTI

// @f4 0x141caaa10  bsmain/BSMultiBound.h:54
namespace ns_BSMultiBound_QBoundFrameCount {
struct BSMultiBound
{
    uint8_t unk00[0x10];
    uint32_t uiBoundFrameCount; // 0x10
    uint32_t QBoundFrameCount() const;
};

// Returns the 32-bit field at offset 0x10.
uint32_t BSMultiBound::QBoundFrameCount() const
{
    return uiBoundFrameCount;
}
}   // namespace ns_BSMultiBound_QBoundFrameCount

// @f4 0x142af45e0  bsmain/BSMultiBound.cpp:25
extern unsigned char NiObject_ms_RTTI;
extern unsigned char BSMultiBound_ms_RTTI;
extern void NiRTTI_ctor(void* registration, const char* name, void* type);
// src: executable string BSMultiBound identifies the registered type.
void RegisterBSMultiBoundType()
{
    NiRTTI_ctor(&BSMultiBound_ms_RTTI, "BSMultiBound", &NiObject_ms_RTTI);
}
