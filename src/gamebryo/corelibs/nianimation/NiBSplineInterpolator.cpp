// Functions of gamebryo/corelibs/nianimation/NiBSplineInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <new>
#include "BSFixedString.h"
#include "shared/OwnedRef.h"
#include "shared/NiRefObj.h"
#include "NiPointer.h"
#include "fields/NiBSplineInterpolator.h"
#include "types/NiBSplineInterpolator.h"
#include "types/NiBSplineData.h"
#include "types/NiBSplineBasisData.h"
#include "types/NiRTTI.h"

// @f4 0x141c558f0  gamebryo/corelibs/nianimation/NiBSplineInterpolator.cpp:118
namespace ns_NiBSplineInterpolator_CopyMembers {
struct NiBSplineInterpolator;
struct Object2;
struct NiRefObject;
struct Object5;
struct NiBSplineBasisData;

struct NiBSplineInterpolator
{
    uint8_t pad0[0x18];
    int m_fStartTime; // +0x18
    int m_fEndTime; // +0x1c
    NiBSplineData* m_spData_m_pObject; // +0x20
    NiBSplineBasisData* m_spBasisData; // +0x28
    void CopyMembers(Object2* apArg2, void* apArg3);
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    int m1c; // +0x1c
    NiRefObject* m20; // +0x20
    NiBSplineBasisData* m28; // +0x28
};


struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct NiBSplineBasisData
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


Object5* NiObject_CreateSharedClone(void*, void*);
void* NiInterpolator_CopyMembers(void*, void*, void*);

void NiBSplineInterpolator::CopyMembers(Object2* pkDest, void* kCloning)
{
    NiInterpolator_CopyMembers(this, pkDest, kCloning);
    pkDest->m1c = m_fEndTime;
    (&pkDest->m18)[0] = m_fStartTime;
    if (pkDest->m20 != (void*)m_spData_m_pObject)
    {
        void* value4 = m_spData_m_pObject;
        NiRefObject* value5 = pkDest->m20;
        if (m_spData_m_pObject != 0)
        {
            void* value2 = m_spData_m_pObject;
            void* value3 = pkDest->m20;
            _InterlockedIncrement((long*)&m_spData_m_pObject->m_uiRefCount);
            value4 = value2;
            value5 = (NiRefObject*)value3;
        }
        pkDest->m20 = (NiRefObject*)value4;
        if (value5 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value5->m_uiRefCount);
            if (count0 == 0)
            {
                value5->DeleteThis();
            }
        }
    }
    if (m_spBasisData != 0)
    {
        Object5* result3 = (Object5*)(NiObject_CreateSharedClone(m_spBasisData, kCloning));
        if (pkDest->m28 != (void*)result3)
        {
            NiBSplineBasisData* value9 = pkDest->m28;
            if (result3 != 0)
            {
                void* value8 = pkDest->m28;
                _InterlockedIncrement((long*)&result3->m8);
                value9 = (NiBSplineBasisData*)value8;
            }
            pkDest->m28 = (NiBSplineBasisData*)result3;
            if (value9 != 0)
            {
                if (_InterlockedDecrement((long*)&value9->m_uiRefCount) == 0)
                {
                    value9->DeleteThis();
                }
            }
        }
    }
}
}   // namespace ns_NiBSplineInterpolator_CopyMembers

// @f4 0x141c559a0  gamebryo/corelibs/nianimation/NiBSplineInterpolator.cpp:140
// src: PC_PDB_2019 0x141c559a0 (declaration types; members are read and written at byte offsets)

bool NiInterpolator_LoadBinary(uint8_t*, uint8_t*);
uint8_t* NiStream_ResolveLinkID(uint8_t*);

void NiBSplineInterpolator_LoadBinary(uint8_t* self, uint8_t* kStream)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint64_t t3;
    uint64_t t4;
    uint64_t r5;
    uint8_t* resolveLinkID;
    uint64_t t7;
    int32_t interlockedDecrement;
    uint8_t* resolveLinkID2;
    uint64_t t10;
    int32_t interlockedDecrement2;
    NiInterpolator_LoadBinary(self, kStream);
    t0 = *(uint64_t*)(kStream + 0x398);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x28))(t0, (self + 0x18), 4);
    *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) + r2);
    t3 = *(uint64_t*)(kStream + 0x398);
    t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
    r5 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x28))(t3, (self + 0x1c), 4);
    *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8) + r5);
    resolveLinkID = NiStream_ResolveLinkID(kStream);
    t7 = *(uint64_t *)&((fields::NiBSplineInterpolator *)self)->m_spData_m_pObject;
    if ((t7 != (uint64_t)resolveLinkID)) {
        if (((uint64_t)resolveLinkID != (uint64_t)0)) {
            _InterlockedIncrement((long*)(resolveLinkID + 0x8));
            v0 = resolveLinkID;
        } else {
            v0 = 0;
        }
        *(uint64_t *)&((fields::NiBSplineInterpolator *)self)->m_spData_m_pObject = (uint64_t)v0;
        if ((t7 != (uint64_t)0)) {
            interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t7 + 0x8));
            if ((interlockedDecrement == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t7) + 0x8))();
            }
        }
    }
    resolveLinkID2 = NiStream_ResolveLinkID(kStream);
    t10 = *(uint64_t *)&((fields::NiBSplineInterpolator *)self)->m_spBasisData_m_pObject;
    if ((t10 != (uint64_t)resolveLinkID2)) {
        if (((uint64_t)resolveLinkID2 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(resolveLinkID2 + 0x8));
            v1 = resolveLinkID2;
        } else {
            v1 = 0;
        }
        *(uint64_t *)&((fields::NiBSplineInterpolator *)self)->m_spBasisData_m_pObject = (uint64_t)v1;
        if ((t10 != (uint64_t)0)) {
            interlockedDecrement2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t10 + 0x8));
            if ((interlockedDecrement2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t10) + 0x8))();
            }
        }
    }
}

// @f4 0x141c55a70  gamebryo/corelibs/nianimation/NiBSplineInterpolator.cpp:149
void NiInterpolator_LinkObject();

void NiBSplineInterpolator_LinkObject(void)
{
    NiInterpolator_LinkObject();
    return;
}

// @f4 0x141c55a80  gamebryo/corelibs/nianimation/NiBSplineInterpolator.cpp:154
namespace ns_NiBSplineInterpolator_RegisterStreamables {
struct NiBSplineInterpolator;
class NiBSplineData;
class NiBSplineBasisData;

struct NiBSplineInterpolator
{
	char pad00[0x20];
	NiBSplineData* m_spData;
	NiBSplineBasisData* m_spBasisData;
};

class NiBSplineData
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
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
	virtual void RegisterStreamables(unsigned __int64);
};

class NiBSplineBasisData
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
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
	virtual void RegisterStreamables(unsigned __int64);
};

unsigned char NiInterpolator_RegisterStreamables();

unsigned char NiBSplineInterpolator_RegisterStreamables(NiBSplineInterpolator* apThis, unsigned __int64 kStream)
{
	unsigned char registerStreamables = NiInterpolator_RegisterStreamables();
	if (!(unsigned char)registerStreamables)
	{
	return (unsigned char)registerStreamables;
	}
	NiBSplineData* p202 = apThis->m_spData;
	if (p202)
	{
	p202->RegisterStreamables(kStream);
	}
	NiBSplineBasisData* p282 = apThis->m_spBasisData;
	if (p282)
	{
	p282->RegisterStreamables(kStream);
	}
	return 1;
}
}   // namespace ns_NiBSplineInterpolator_RegisterStreamables

// @f4 0x141c55af0  gamebryo/corelibs/nianimation/NiBSplineInterpolator.cpp:168
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class SplineBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: Gamebryo (NiStream: slot 11 saves an object's link ID; its input stream at +0x398, output stream at +0x3A0)
class SplineStream {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10();
    virtual void SaveLinkID(const void* object);   // slot 11

    uint8_t unk008[0x390];
    SplineBinaryStream* input;    // 398
    SplineBinaryStream* output;   // 3A0
};

// src: modding community (NiStreamSaveBinary, inlined)
template <class T>
inline void SplineSaveBinary(SplineStream& stream, const T& value)
{
    SplineBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVNiBSplineInterpolator@@); the fields this function streams
struct NiBSplineInterpolatorStreamView {
    uint8_t unk00[0x18];
    float startTime;      // 18
    float endTime;        // 1C
    void* splineData;     // 20
    void* basisData;      // 28
};

void NiInterpolator_SaveBinary(NiBSplineInterpolatorStreamView* interpolator, SplineStream& stream);  // NiInterpolator::SaveBinary

// src: RTTI (slot 30 of NiBSplineInterpolator's vtable) and Gamebryo (NiBSplineInterpolator::SaveBinary): the base
// interpolator, the start and end times, then the links to the spline data and the basis data.
void SaveBinary(NiBSplineInterpolatorStreamView* interpolator, SplineStream& stream)
{
    NiInterpolator_SaveBinary(interpolator, stream);
    SplineSaveBinary(stream, interpolator->startTime);
    SplineSaveBinary(stream, interpolator->endTime);
    stream.SaveLinkID(interpolator->splineData);
    stream.SaveLinkID(interpolator->basisData);
}

// @f4 0x141c55c40  gamebryo/corelibs/nianimation/NiBSplineInterpolator.cpp:30
namespace ns_NiBSplineInterpolator_dtor {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiObject_Stub
{
public:
    virtual ~NiObject_Stub();
    char pad[8];
};


template <class T>
struct NiPtr
{
    T* p;
    NiPtr() throw() : p(0) {}
    ~NiPtr() throw()
    {
        T* object = p;
        if (object && AtomicDecrement(&object->refCount) == 0)
            object->DeleteThis();
    }
};

class NiBSplineData : public NiRefObj {};
class NiBSplineBasisData : public NiRefObj {};

// src: RTTI
class NiInterpolator_dtor_ : public NiObject_Stub
{
public:
    virtual ~NiInterpolator_dtor_();
    char pad2[8];
};

// src: PC_PDB_2019 0x141c55c40
class NiBSplineInterpolator : public NiInterpolator_dtor_
{
public:
    virtual ~NiBSplineInterpolator();

    float m_fStartTime;
    float m_fEndTime;
    NiPtr<NiBSplineData> m_spData;
    NiPtr<NiBSplineBasisData> m_spBasisData;
};

NiBSplineInterpolator::~NiBSplineInterpolator()
{
}
}   // namespace ns_NiBSplineInterpolator_dtor

// @f4 0x141c55ca0  gamebryo/corelibs/nianimation/NiBSplineInterpolator.cpp:96
namespace ns_NiBSplineInterpolator_GetControlPointCount {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t);
uint64_t NiBSplineBasisData_GetDegree3Basis(uint64_t);

uint32_t NiBSplineInterpolator_GetControlPointCount(int64_t *self,uint16_t usChannel)

{
  uint16_t value1;
  int value2;
  uint32_t *degree3Basis;

  value1 = (uint16_t)((*reinterpret_cast<const StoredCallback1*>((*self + 0x1e0)))((uint64_t)(self)));
  if ((usChannel < value1) && (self[4] != 0)) {
    value2 = (int)((*reinterpret_cast<const StoredCallback2*>((*self + 0x218)))((uint64_t)(self), (uint64_t)(usChannel)));
    if (value2 != 0xffff) {
      degree3Basis = (uint32_t *)NiBSplineBasisData_GetDegree3Basis((uint64_t)(self[5]));
      return *degree3Basis;
    }
  }
  return 0;
}
}   // namespace ns_NiBSplineInterpolator_GetControlPointCount

// @f4 0x141c55d10  gamebryo/corelibs/nianimation/NiBSplineInterpolator.cpp:74
class NiBSplineColorInterpolator;

bool NiBSplineInterpolator_UsesCompressedControlPoints(const NiBSplineColorInterpolator*)
{
    return false;
}

// @f4 0x141c55d20  gamebryo/corelibs/nianimation/NiBSplineInterpolator.cpp:80
namespace ns_NiBSplineInterpolator_GetAllocatedSize {
// src: PC_PDB_2019 0x141c55d20
class NiBSplineInterpolator
{
private:
    // src: Virtual slot order inferred from the calls below.
    virtual void UnidentifiedVirtualSlot00();
    virtual void UnidentifiedVirtualSlot01();
    virtual void UnidentifiedVirtualSlot02();
    virtual void UnidentifiedVirtualSlot03();
    virtual void UnidentifiedVirtualSlot04();
    virtual void UnidentifiedVirtualSlot05();
    virtual void UnidentifiedVirtualSlot06();
    virtual void UnidentifiedVirtualSlot07();
    virtual void UnidentifiedVirtualSlot08();
    virtual void UnidentifiedVirtualSlot09();
    virtual void UnidentifiedVirtualSlot10();
    virtual void UnidentifiedVirtualSlot11();
    virtual void UnidentifiedVirtualSlot12();
    virtual void UnidentifiedVirtualSlot13();
    virtual void UnidentifiedVirtualSlot14();
    virtual void UnidentifiedVirtualSlot15();
    virtual void UnidentifiedVirtualSlot16();
    virtual void UnidentifiedVirtualSlot17();
    virtual void UnidentifiedVirtualSlot18();
    virtual void UnidentifiedVirtualSlot19();
    virtual void UnidentifiedVirtualSlot20();
    virtual void UnidentifiedVirtualSlot21();
    virtual void UnidentifiedVirtualSlot22();
    virtual void UnidentifiedVirtualSlot23();
    virtual void UnidentifiedVirtualSlot24();
    virtual void UnidentifiedVirtualSlot25();
    virtual void UnidentifiedVirtualSlot26();
    virtual void UnidentifiedVirtualSlot27();
    virtual void UnidentifiedVirtualSlot28();
    virtual void UnidentifiedVirtualSlot29();
    virtual void UnidentifiedVirtualSlot30();
    virtual void UnidentifiedVirtualSlot31();
    virtual void UnidentifiedVirtualSlot32();
    virtual void UnidentifiedVirtualSlot33();
    virtual void UnidentifiedVirtualSlot34();
    virtual void UnidentifiedVirtualSlot35();
    virtual void UnidentifiedVirtualSlot36();
    virtual void UnidentifiedVirtualSlot37();
    virtual void UnidentifiedVirtualSlot38();
    virtual void UnidentifiedVirtualSlot39();
    virtual void UnidentifiedVirtualSlot40();
    virtual void UnidentifiedVirtualSlot41();
    virtual void UnidentifiedVirtualSlot42();
    virtual void UnidentifiedVirtualSlot43();
    virtual void UnidentifiedVirtualSlot44();
    virtual void UnidentifiedVirtualSlot45();
    virtual void UnidentifiedVirtualSlot46();
    virtual void UnidentifiedVirtualSlot47();
    virtual void UnidentifiedVirtualSlot48();
    virtual void UnidentifiedVirtualSlot49();
    virtual void UnidentifiedVirtualSlot50();
    virtual void UnidentifiedVirtualSlot51();
    virtual void UnidentifiedVirtualSlot52();
    virtual void UnidentifiedVirtualSlot53();
    virtual void UnidentifiedVirtualSlot54();
    virtual void UnidentifiedVirtualSlot55();
    virtual void UnidentifiedVirtualSlot56();
    virtual void UnidentifiedVirtualSlot57();
    virtual void UnidentifiedVirtualSlot58();
    virtual void UnidentifiedVirtualSlot59();
    virtual void UnidentifiedVirtualSlot60();

    // src: Reasoned names for the factors in the channel size.
    virtual unsigned int GetControlPointDimension(unsigned short usChannel) const;
    virtual unsigned int GetControlPointCount(unsigned short usChannel) const;

    virtual void UnidentifiedVirtualSlot63();
    virtual void UnidentifiedVirtualSlot64();

    // src: Reasoned name for the choice of control point storage.
    virtual bool IsCompressed() const;

public:
    virtual unsigned int GetAllocatedSize(unsigned short usChannel) const;
};

// src: PC_PDB_2019 0x141c55d20
unsigned int NiBSplineInterpolator::GetAllocatedSize(unsigned short usChannel) const
{
    if (IsCompressed())
    {
        return static_cast<unsigned int>(sizeof(short) * (GetControlPointCount(usChannel) * GetControlPointDimension(usChannel)));
    }

    return static_cast<unsigned int>(sizeof(float) * (GetControlPointCount(usChannel) * GetControlPointDimension(usChannel)));
}
}   // namespace ns_NiBSplineInterpolator_GetAllocatedSize

// @f4 0x141c55dc0  gamebryo/corelibs/nianimation/NiBSplineInterpolator.cpp:34
class NiBSplineColorInterpolator;

void NiBSplineInterpolator_Collapse(NiBSplineColorInterpolator*)
{
}

// @f4 0x141c55dd0  gamebryo/corelibs/nianimation/NiBSplineInterpolator.cpp:57
struct Self {
    long long unk00, unk08, unk10, unk18;
    long long value;
};

// src: reasoned - trivial 8-byte field getter at offset 0x20
long long NiBSplineInterpolator_GetData(Self* self)
{
    return self->value;
}

// @f4 0x141c55de0  gamebryo/corelibs/nianimation/NiBSplineInterpolator.cpp:63






// src: PC_PDB_2019 0x141c55de0 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types)
void NiBSplineInterpolator::SetData(NiBSplineData* data, NiBSplineBasisData* basisData)
{
    this->m_spData = data;
    this->m_spBasisData = basisData;
}

// @f4 0x141c55e90  gamebryo/corelibs/nianimation/NiBSplineInterpolator.cpp:39
class NiBSplineColorInterpolator;

void NiBSplineInterpolator_GuaranteeTimeRange(NiBSplineColorInterpolator*)
{
}

// @f4 0x141c55ea0  gamebryo/corelibs/nianimation/NiBSplineInterpolator.cpp:45
class NiBSplineColorInterpolator;

int NiBSplineInterpolator_GetSequenceInterpolator(const NiBSplineColorInterpolator*)
{
    return 0;
}

// @f4 0x141c55eb0  gamebryo/corelibs/nianimation/NiBSplineInterpolator.cpp:26
namespace ns_NiBSplineInterpolator_ctor {
void NiInterpolator_ctor(void* self);

extern char NiBSplineInterpolator_vftable;

struct Object {
    void* vtable;
    long refCount;
};

// src: RTTI
struct NiBSplineInterpolator {
    void* vtable;
    char unk08[0x10];
    float minValue;
    float maxValue;
    Object* first;
    Object* second;
};

NiBSplineInterpolator* NiBSplineInterpolator_ctor(NiBSplineInterpolator* self, Object* pkData, Object* pkBasisData)
{
    NiInterpolator_ctor(self);
    self->vtable = &NiBSplineInterpolator_vftable;
    self->minValue = 3.402823466e+38f;
    self->maxValue = -3.402823466e+38f;
    self->first = pkData;
    if (pkData)
        _InterlockedIncrement(&pkData->refCount);
    self->second = pkBasisData;
    if (pkBasisData)
        _InterlockedIncrement(&pkBasisData->refCount);
    return self;
}
}   // namespace ns_NiBSplineInterpolator_ctor

// @f4 0x141c55f20  gamebryo/corelibs/nianimation/NiBSplineInterpolator.cpp:233
namespace ns_NiBSplineInterpolator_GetActiveTimeRangeImpl {
struct NiBSplineInterpolator;
struct Arg1;
struct Arg2;

struct NiBSplineInterpolator
{
	char pad00[0x18];
	unsigned int m_fStartTime;
	unsigned int m_fEndTime;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
};

void NiBSplineInterpolator_GetActiveTimeRangeImpl(const NiBSplineInterpolator* apThis, Arg1* arBegin, Arg2* arEnd)
{
	arBegin->u0 = apThis->m_fStartTime;
	unsigned int u1c2 = apThis->m_fEndTime;
	arEnd->u0 = u1c2;
}
}   // namespace ns_NiBSplineInterpolator_GetActiveTimeRangeImpl

// @f4 0x141c55f30  gamebryo/corelibs/nimain/nismartpointer.h:106
struct RefObject
{
    void* m_vtable;
    long m_refCount;
};

RefObject** NiPointer_NiBSplineBasisData_ctor(RefObject** slot, RefObject* object)
{
    *slot = object;
    if (object)
        _InterlockedIncrement(&object->m_refCount);
    return slot;
}

// @f4 0x141c55f50  gamebryo/corelibs/nimain/nismartpointer.h:106
struct RefObj { void* vt; volatile long refCount; };
struct RefCountedPtr { RefObj* p; RefCountedPtr(RefObj* o); };
RefCountedPtr::RefCountedPtr(RefObj* o) : p(o) { if (p) _InterlockedIncrement(&p->refCount); }

// @f4 0x141c55f70  gamebryo/corelibs/nimain/nismartpointer.h:119
namespace ns_NiPointer_NiBSplineBasisData_dtor {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void NiPointer_NiBSplineBasisData_dtor(NiRefObject** apObject)
{
	NiRefObject* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace ns_NiPointer_NiBSplineBasisData_dtor

// @f4 0x141c55f90  gamebryo/corelibs/nimain/nismartpointer.h:119
namespace ns_NiPointer_NiBSplineData_dtor {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void NiPointer_NiBSplineData_dtor(NiRefObject** apObject)
{
	NiRefObject* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace ns_NiPointer_NiBSplineData_dtor

// @f4 0x141c55fb0  gamebryo/corelibs/nimain/nismartpointer.h:155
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
RefCell42a* NiPointer_NiBSplineBasisData_operator_assign(RefCell42a* self, RefCounted42a* next)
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

// @f4 0x141c55ff0  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiBSplineData_operator_assign_NiBSplineInterpolator(OwnedRef** destination, OwnedRef* const* source) {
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

// @f4 0x141c56050
namespace ns_NiBSplineInterpolator_scalar_deleting_dtor {
struct NiBSplineInterpolator;
struct NiBSplineBasisData;
struct NiBSplineData;

struct NiBSplineInterpolator
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    NiBSplineData* m_spData; // +0x20
    NiBSplineBasisData* m_spBasisData; // +0x28
};

struct NiBSplineBasisData
{
    virtual void vf0();
    virtual void* DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct NiBSplineData
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiBSplineInterpolator_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiInterpolator_dtor(void*);

void* NiBSplineInterpolator_scalar_deleting_dtor(NiBSplineInterpolator* apArg1, int apArg2)
{
    apArg1->m0 = NiBSplineInterpolator_vftable;
    if (apArg1->m_spBasisData != 0)
    {
        NiBSplineBasisData* value = apArg1->m_spBasisData;
        long count0 = _InterlockedDecrement((long*)&apArg1->m_spBasisData->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->m_spData != 0)
    {
        NiBSplineData* value3 = apArg1->m_spData;
        if (_InterlockedDecrement((long*)&apArg1->m_spData->m_uiRefCount) == 0)
        {
            value3->DeleteThis();
        }
    }
    NiInterpolator_dtor(apArg1);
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
}   // namespace ns_NiBSplineInterpolator_scalar_deleting_dtor

// @f4 0x141c56110  gamebryo/corelibs/nianimation/NiBSplineInterpolator.h:33
namespace ns_NiBSplineInterpolator_GetRTTI {
extern const NiRTTI NiBSplineInterpolator_ms_RTTI;

class NiBSplineInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineInterpolator::GetRTTI() const
{
    return &NiBSplineInterpolator_ms_RTTI;
}
}   // namespace ns_NiBSplineInterpolator_GetRTTI

// @f4 0x141c56120  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_NiBSplineBasisData_Release {
// NiPointer_NiBSplineBasisData_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class NiBSplineBasisData {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiBSplineBasisData_Release(NiBSplineBasisData* a_object);
};

void Object::NiPointer_NiBSplineBasisData_Release(NiBSplineBasisData* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->DeleteThis();
    }
}
}   // namespace ns_NiPointer_NiBSplineBasisData_Release

// @f4 0x142af2310  gamebryo/corelibs/nianimation/NiBSplineInterpolator.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineInterpolator_ms_RTTI;
extern TypeInfo NiInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineInterpolator type by name.  src: STRING "NiBSplineInterpolator"
void init_NiBSplineInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineInterpolator_ms_RTTI, "NiBSplineInterpolator", &NiInterpolator_ms_RTTI);
}
