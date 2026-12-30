// Functions of gamebryo/corelibs/nianimation/NiRollController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include <DirectXMath.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "types/NiCloningProcess.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"
#include "types/NiCamera.h"
#include "types/NiUpdateData.h"
#include "types/NiFloatData.h"
#include "types/NiRTTI.h"

// @f4 0x141c44060  gamebryo/corelibs/nianimation/NiRollController.cpp:49
namespace ns_NiRollController_CreateClone {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};


// base class NiTimeController (ctor at 0x141ba68d0)
class NiTimeController_ctor_
{
public:
    NiTimeController_ctor_() throw();
    virtual ~NiTimeController_ctor_() throw();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }

    void NiFloatController_CopyMembers(NiTimeController_ctor_* clone, NiCloningProcess& cloning) throw();   // NiFloatController::CopyMembers

    char data08[0x48 - 0x8];
};

class NiInterpolator
{
public:
    virtual ~NiInterpolator() throw();
    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0) throw() : m_pObject(pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    T* m_pObject;
};

// src: RTTI
class NiInterpController : public NiTimeController_ctor_
{
public:
    NiInterpController() throw() {}
    virtual ~NiInterpController() throw();

    uint32_t f48;
};

// src: RTTI
class NiSingleInterpController : public NiInterpController
{
public:
    NiSingleInterpController() throw() {}
    virtual ~NiSingleInterpController() throw();

    NiPointer<NiInterpolator> m_spInterpolator;   // 0x50
};

// src: RTTI
class NiFloatController : public NiSingleInterpController
{
public:
    NiFloatController() throw() {}
    virtual ~NiFloatController() throw();
};

// src: RTTI
class NiRollController : public NiFloatController
{
public:
    NiRollController() throw() { f48 = 0; }
    virtual ~NiRollController() throw();

    NiRollController* CreateClone(NiCloningProcess& cloning);   // CreateClone
};

NiRollController* NiRollController::CreateClone(NiCloningProcess& kCloning)
{
    ScopedMemoryContext context(0x74);
    NiRollController* clone = new NiRollController;
    NiFloatController_CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace ns_NiRollController_CreateClone

// @f4 0x141c44150  gamebryo/corelibs/nianimation/NiRollController.cpp:64
void NiFloatController_LoadBinary();

void NiRollController_LoadBinary(void)
{
    NiFloatController_LoadBinary();
    return;
}

// @f4 0x141c44160  gamebryo/corelibs/nianimation/NiRollController.cpp:69
void NiFloatController_LinkObject();

void NiRollController_LinkObject(void)
{
    NiFloatController_LinkObject();
    return;
}

// @f4 0x141c44170  gamebryo/corelibs/nianimation/NiRollController.cpp:74
void NiFloatController_RegisterStreamables();

void NiRollController_RegisterStreamables(void)
{
    NiFloatController_RegisterStreamables();
    return;
}

// @f4 0x141c44180  gamebryo/corelibs/nianimation/NiRollController.cpp:79
void NiFloatController_SaveBinary();

void NiRollController_SaveBinary(void)
{
    NiFloatController_SaveBinary();
    return;
}

// @f4 0x141c44190  gamebryo/corelibs/nianimation/NiRollController.cpp:84
void NiFloatController_IsEqual();

void NiRollController_IsEqual(void)
{
    NiFloatController_IsEqual();
    return;
}

// @f4 0x141c441a0  gamebryo/corelibs/nianimation/NiRollController.cpp:61
namespace ns_NiRollController_CreateObject {
class NiFloatData;
struct NiRollController {
    void* vtable;
    uint8_t pad8[0x40];
    int m_uiLastIdx;
    uint8_t pad4c[0x4];
    NiFloatData* m_spFloatData_m_pObject;
};

extern int MemoryManager_Instance_uiinitFence;
extern int8_t MemoryManager_Instance_cbuffer[];
extern uint32_t NiRollController_vftable[];
extern __declspec(thread) int etMemContextS;
void NiTimeController_ctor(void*) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();
void* MemoryManager_Allocate(void*, size_t, uint32_t, bool) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

void* NiRollController_CreateObject()
{
    ContextGuard guard(0x74);
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    NiRollController* obj = (NiRollController*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (obj != nullptr)
    {
        NiTimeController_ctor(obj);
        obj->m_spFloatData_m_pObject = 0;
        (&obj->vtable)[0] = NiRollController_vftable;
        (&obj->m_uiLastIdx)[0] = 0;
        return obj;
    }
    return obj;
}
}   // namespace ns_NiRollController_CreateObject

// @f4 0x141c44260  gamebryo/corelibs/nianimation/NiRollController.cpp:26
namespace ns_NiRollController_Update {



class NiMatrix3 {
public:
    void SetRow(unsigned int uiRow, DirectX::FXMVECTOR kRow)
    {
        m_pEntry[uiRow][0] = DirectX::XMVectorGetX(kRow);
        m_pEntry[uiRow][1] = DirectX::XMVectorGetY(kRow);
        m_pEntry[uiRow][2] = DirectX::XMVectorGetZ(kRow);
        m_pEntry[uiRow][3] = DirectX::XMVectorGetW(kRow);
    }

    union {
        __declspec(align(16)) float m_pEntry[3][4];
        DirectX::XMVECTOR m_kRow[3];
    };
};

__forceinline DirectX::XMVECTOR NiXform(DirectX::FXMVECTOR kV, NiMatrix3 kM)
{
    DirectX::XMVECTOR v[3];
    v[0] = _mm_shuffle_ps(kV, kV, _MM_SHUFFLE(0, 0, 0, 0));
    v[1] = _mm_shuffle_ps(kV, kV, _MM_SHUFFLE(1, 1, 1, 1));
    v[2] = _mm_shuffle_ps(kV, kV, _MM_SHUFFLE(2, 2, 2, 2));
    v[0] = _mm_mul_ps(v[0], kM.m_kRow[0]);
    v[1] = _mm_mul_ps(v[1], kM.m_kRow[1]);
    v[2] = _mm_mul_ps(v[2], kM.m_kRow[2]);
    return _mm_add_ps(_mm_add_ps(v[0], v[1]), v[2]);
}

// Q14: DirectX::g_XMIdentityR2 and DirectX::g_XMNegateX have no names in the symbol map
extern const DirectX::XMVECTORF32 DirectX_g_XMIdentityR2;
extern const DirectX::XMVECTORF32 DirectX_g_XMNegateX;

// DirectX::XMMatrixRotationZ, with the two unnamed constants
inline DirectX::XMMATRIX NiMatrixRotationZ(float Angle)
{
    float SinAngle;
    float CosAngle;
    DirectX::XMScalarSinCos(&SinAngle, &CosAngle, Angle);

    DirectX::XMVECTOR vSin = _mm_set_ss(SinAngle);
    DirectX::XMVECTOR vCos = _mm_set_ss(CosAngle);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    DirectX::XMMATRIX M;
    M.r[0] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
    vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateX);
    M.r[1] = vCos;
    M.r[2] = DirectX_g_XMIdentityR2;
    return M;
}


class NiAVObject : public NiObjectNET {
public:
    const NiMatrix3& GetRotate() const { return m_kRotate; }

    NiNode* m_pkParent;
    NiMatrix3 m_kRotate;
};



class NiAnimationKey {
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };
};

class NiFloatKey : public NiAnimationKey {
public:
    static float GenInterp(float fTime, NiFloatKey* pkKeys, KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx,
        unsigned char ucSize);
};



class NiFloatController : public NiTimeController {
public:
    NiFloatKey* GetAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const;

    unsigned int m_uiLastIdx;
    NiPointer<NiFloatData> m_spFloatData;
};

class NiRollController : public NiFloatController {
public:
    virtual void Update(NiUpdateData& UpdateData);
};

// src: PC_PDB_2019 0x141c44260
void NiRollController::Update(NiUpdateData& UpdateData)
{
    if (!m_pkTarget || DontDoUpdate(UpdateData.fTime))
        return;

    unsigned int uiNumKeys;
    NiAnimationKey::KeyType eType;
    unsigned char ucSize;
    NiFloatKey* pkKeys = GetAnim(uiNumKeys, eType, ucSize);
    float fRoll = NiFloatKey::GenInterp(m_fScaledTime, pkKeys, eType, uiNumKeys, m_uiLastIdx, ucSize);

    NiAVObject* pkTarget = (NiAVObject*)m_pkTarget;
    DirectX::XMMATRIX kRoll = NiMatrixRotationZ(fRoll);
    DirectX::XMVECTOR kRow0 = NiXform(kRoll.r[0], pkTarget->m_kRotate);
    DirectX::XMVECTOR kRow1 = NiXform(kRoll.r[1], pkTarget->m_kRotate);
    DirectX::XMVECTOR kRow2 = NiXform(kRoll.r[2], pkTarget->m_kRotate);
    pkTarget->m_kRotate.m_pEntry[0][0] = DirectX::XMVectorGetX(kRow0);
    pkTarget->m_kRotate.m_pEntry[0][1] = DirectX::XMVectorGetY(kRow0);
    pkTarget->m_kRotate.m_pEntry[0][2] = DirectX::XMVectorGetZ(kRow0);
    pkTarget->m_kRotate.m_pEntry[0][3] = DirectX::XMVectorGetW(kRow0);
    pkTarget->m_kRotate.m_pEntry[1][0] = DirectX::XMVectorGetX(kRow1);
    _mm_store_ss(&pkTarget->m_kRotate.m_pEntry[1][1], _mm_shuffle_ps(kRow1, kRow1, _MM_SHUFFLE(1, 1, 1, 1)));
    _mm_store_ss(&pkTarget->m_kRotate.m_pEntry[1][2], _mm_shuffle_ps(kRow1, kRow1, _MM_SHUFFLE(2, 2, 2, 2)));
    _mm_store_ss(&pkTarget->m_kRotate.m_pEntry[1][3], _mm_shuffle_ps(kRow1, kRow1, _MM_SHUFFLE(3, 3, 3, 3)));
    pkTarget->m_kRotate.m_pEntry[2][0] = DirectX::XMVectorGetX(kRow2);
    pkTarget->m_kRotate.m_pEntry[2][1] = DirectX::XMVectorGetY(kRow2);
    pkTarget->m_kRotate.m_pEntry[2][2] = DirectX::XMVectorGetZ(kRow2);
    pkTarget->m_kRotate.m_pEntry[2][3] = DirectX::XMVectorGetW(kRow2);
}
}   // namespace ns_NiRollController_Update

// @f4 0x141c44410  gamebryo/corelibs/nianimation/NiRollController.cpp:61
// Same code as 0x14019c020 (matched). Original name unknown.
void NiRollController_CreateObject();

void CreateNS_NiRollController_Create(void)
{
    NiRollController_CreateObject();
    return;
}

// @f4 0x141c44420  gamebryo/corelibs/nianimation/NiFloatController.inl:19
extern uint8_t NiFloatController_vftable[];
void NiTimeController_ctor();

uint64_t * NiFloatController_ctor(uint64_t *self,int64_t pData)

{
  NiTimeController_ctor();
  *self = (uint64_t)NiFloatController_vftable;
  self[10] = pData;
  if (pData != 0) {
        _InterlockedIncrement((long *)((int *)(pData + 8)));
  }
  *(uint32_t *)(self + 9) = 0;
  return self;
}

// @f4 0x141c44470  gamebryo/corelibs/nianimation/NiRollController.inl:19
namespace ns_NiRollController_ctor {
struct NiFloatData
{
    void* vtable;
    volatile long refCount;
};

struct NiFloatDataPointer
{
    NiFloatData* object;

    void Init(NiFloatData* data)
    {
        object = data;
        if (object)
            _InterlockedIncrement((long*)&object->refCount);
    }
};

struct NiRollController
{
    const void* vtable;
    char timeControllerData[0x40];
    float lastValue;
    NiFloatDataPointer floatData;
};

extern const void* const NiFloatController_vftable; // NiFloatController vtable
extern const void* const NiRollController_vftable; // NiRollController vtable
void NiTimeController_ctor(NiRollController* controller); // NiTimeController::NiTimeController

// src: RTTI NiRollController; constructor taking the float data
NiRollController* NiRollController_ctor(NiRollController* controller, NiFloatData* pData)
{
    NiTimeController_ctor(controller);
    controller->vtable = &NiFloatController_vftable;
    controller->floatData.Init(pData);
    controller->lastValue = 0.0f;
    controller->vtable = &NiRollController_vftable;
    return controller;
}
}   // namespace ns_NiRollController_ctor

// @f4 0x141c444d0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiFloatController_dtor(void*, int);

void* NiFloatController_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiFloatController_dtor(apArg1, apArg2);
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

// @f4 0x141c44530
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiFloatController_dtor(void*, int);

void* NiRollController_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiFloatController_dtor(apArg1, apArg2);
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

// @f4 0x141c44590  gamebryo/corelibs/nianimation/NiFloatController.h:31
namespace ns_NiFloatController_GetRTTI {
extern const NiRTTI NiFloatController_ms_RTTI;

class NiFloatController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiFloatController::GetRTTI() const
{
    return &NiFloatController_ms_RTTI;
}
}   // namespace ns_NiFloatController_GetRTTI

// @f4 0x141c445a0  gamebryo/corelibs/nianimation/NiRollController.h:32
namespace ns_NiRollController_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiRollController_ms_RTTI;

class NiRollController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiRollController::GetRTTI() const
{
    return &NiRollController_ms_RTTI;
}
}   // namespace ns_NiRollController_GetRTTI

// @f4 0x141c445b0  gamebryo/corelibs/nianimation/NiRollController.inl:28
class NiRollController;

bool NiRollController_IsTransformController(const NiRollController*)
{
    return true;
}

// @f4 0x141c445c0  gamebryo/corelibs/nianimation/NiRollController.inl:23
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node NiAVObject_ms_RTTI;

bool NiRollController_TargetIsRequiredType(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &NiAVObject_ms_RTTI)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}

// @f4 0x142af1bd0  gamebryo/corelibs/nianimation/NiRollController.cpp:22
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiRollController_ms_RTTI;
extern TypeInfo NiFloatController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiRollController type by name.  src: STRING "NiRollController"
void init_NiRollController_ms_RTTI()
{
    NiRTTI_ctor(&NiRollController_ms_RTTI, "NiRollController", &NiFloatController_ms_RTTI);
}
