// Functions of gamebryo/corelibs/nimain/NiCullingProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "types/NiCamera.h"
#include "types/NiPlane.h"
#include "types/NiFrustumPlanes.h"
#include "types/NiVisibleArray.h"

// @f4 0x141bc4a40  gamebryo/corelibs/nimain/NiCullingProcess.cpp:49
namespace ns_NiCullingProcess_dtor {
// src: RTTI
class NiCullingProcess
{
public:
    NiCullingProcess() {}
    virtual ~NiCullingProcess();

    void NiCullingProcess_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void NiCullingProcess::NiCullingProcess_dtor()
{
    this->NiCullingProcess::NiCullingProcess();
}
}   // namespace ns_NiCullingProcess_dtor

// @f4 0x141bc4a60  gamebryo/corelibs/nimain/NiCullingProcess.cpp:31
namespace ns_NiCullingProcess_ctor {
class NiPlane {
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
    NiPlane();
};
class NiFrustum {
public:
    float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
    bool m_bOrtho;
    NiFrustum(float,float,float,float,float,float,bool);
};
class NiFrustumPlanes {
public:
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes, m_uiBasePlaneStates;
    unsigned int m_Pad[2];
    NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiBasePlaneStates(0x3f) {}
};
class NiCullingProcess {
public:
    virtual ~NiCullingProcess();
    const bool m_bUseVirtualAppend;
    NiVisibleArray* m_pkVisibleSet;
    const NiCamera* m_pkCamera;
    NiFrustum m_kFrustum;
    NiFrustumPlanes m_kPlanes;
    NiFrustumPlanes kCustomCullPlanes;
    bool m_bCameraRelatedUpdates, bUpdateAccumulateFlag, bIgnorePreprocess, bCustomCullPlanes;
    NiCullingProcess(NiVisibleArray* pkVisibleSet);
};
// src: PC_PDB_2019 0x141bc4a60
NiCullingProcess::NiCullingProcess(NiVisibleArray* pkVisibleSet)
    : m_bUseVirtualAppend(false), m_pkVisibleSet(pkVisibleSet), m_pkCamera(0),
      m_kFrustum(0,0,0,0,0,0,false),
      m_bCameraRelatedUpdates(true), bUpdateAccumulateFlag(false), bIgnorePreprocess(false), bCustomCullPlanes(false)
{}
}   // namespace ns_NiCullingProcess_ctor

// @f4 0x141bc4b60  gamebryo/corelibs/nimain/NiCullingProcess.cpp:54
class NiCullingProcess;

void NiCullingProcess_Process_NiCamera(NiCullingProcess*)
{
}

// @f4 0x141bc4b70  gamebryo/corelibs/nimain/NiCullingProcess.cpp:97
// A seven-word block copied into the owner before the sub-object is updated.
struct Block7 {
    int a0;
    int a1;
    int a2;
    int a3;
    int a4;
    int a5;
    int a6;
};

// The payload reached through the owner's data pointer.
struct HolderBlock {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    uint64_t q3;
    uint64_t q4;
    uint64_t q5;
    uint64_t q6;
    uint64_t q7;
    uint64_t q8;
    uint64_t q9;
    uint64_t q10;
    uint64_t q11;
    uint64_t q12;
    uint64_t q13;
    uint32_t transform;
};

// The sub-object following the copied block.
struct SubObject {
    uint32_t d0;
    uint32_t d1;
    uint32_t d2;
    uint32_t d3;
    uint32_t d4;
    uint32_t d5;
    uint32_t d6;
    uint32_t d7;
    uint32_t d8;
    uint32_t d9;
    uint32_t d10;
    uint32_t d11;
    uint32_t d12;
    uint32_t d13;
    uint32_t d14;
    uint32_t d15;
    uint32_t d16;
    uint32_t d17;
    uint32_t d18;
    uint32_t d19;
    uint32_t d20;
    uint32_t d21;
    uint32_t d22;
    uint32_t d23;
};

void NiFrustumPlanes_Set_NiFrustum(void* out, const Block7* block, const uint32_t* transform);

struct Owner {
    void* unk00;
    void* unk08;
    void* unk10;
    HolderBlock* holder;
    Block7 block;
    SubObject sub;
    uint32_t state;
};

// NiCullingProcess_SetFrustum: copies the incoming block, updates the sub-object, then marks the owner ready.
void NiCullingProcess_SetFrustum(Owner* owner, const Block7& in) {
    HolderBlock* holder = owner->holder;
    if (holder) {
        owner->block = in;
        NiFrustumPlanes_Set_NiFrustum(&owner->sub, &owner->block, &holder->transform);
        owner->state = 0x3f;
    }
}

// @f4 0x141bc4be0  gamebryo/corelibs/nimain/NiCullingProcess.cpp:43
namespace ns_NiCullingProcess_ctor_bool {
// src: PC_PDB_2019 0x141bc4be0
struct NiPlane { float v[4]; NiPlane(); };
struct NiFrustum {
    float l, r, t, b, n, f; bool o;
    NiFrustum(float l_, float r_, float t_, float b_, float n_, float f_, bool o_);
};
struct NiFrustumPlanes {
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBaseActive;
    unsigned int pad[2];
    NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiBaseActive(0x3f) {}
};
class NiCullingProcess {
public:
    virtual ~NiCullingProcess();
    const bool m_bUseVirtualAppend;
    NiVisibleArray* m_pkVisibleSet;
    const NiCamera* m_pkCamera;
    NiFrustum m_kFrustum;
    NiFrustumPlanes m_kPlanes;
    NiFrustumPlanes kCustomCullPlanes;
    bool m_bCameraRelatedUpdates;
    bool bUpdateAccumulateFlag;
    bool bIgnorePreprocess;
    bool bCustomCullPlanes;
protected:
    NiCullingProcess(NiVisibleArray* pkVisibleSet, bool bUseVirtualAppend);
};

NiCullingProcess::NiCullingProcess(NiVisibleArray* pkVisibleSet, bool bUseVirtualAppend)
    : m_bUseVirtualAppend(bUseVirtualAppend), m_pkVisibleSet(pkVisibleSet), m_pkCamera(0),
      m_kFrustum(0, 0, 0, 0, 0, 0, false),
      m_bCameraRelatedUpdates(true), bUpdateAccumulateFlag(false), bIgnorePreprocess(false), bCustomCullPlanes(false)
{
    m_pkVisibleSet = pkVisibleSet;
    m_pkCamera = 0;
}
}   // namespace ns_NiCullingProcess_ctor_bool

// @f4 0x141bc4e00  gamebryo/corelibs/nimain/NiCullingProcess.cpp:63
namespace ns_NiCullingProcess_Process {
struct NiCullingProcess {
    uint8_t unknownPrefix[0x9c];
    int32_t m_kPlanes_m_uiActivePlanes;
    uint8_t unknownMiddle[0x7e];
    uint8_t bIgnorePreprocess;
};

struct NiAVObject {
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57(NiCullingProcess* cullingProcess);
    uint8_t unknownPrefix[0x100];
    uint64_t flags;
};

void NiCullingProcess_DoCulling(NiCullingProcess* cullingProcess, NiAVObject* object);

void NiCullingProcess_Process(NiCullingProcess* cullingProcess, NiAVObject* pkObject)
{
    uint64_t flags = pkObject->flags;
    const bool hasBit26 = ((flags >> 26) & 1) != 0;
    if (hasBit26 && cullingProcess->bIgnorePreprocess == 0) {
        const bool hasBit39 = ((flags >> 39) & 1) != 0;
        if (hasBit39) {
            return;
        }
    } else {
        const bool hasBit11 = ((flags >> 11) & 1) != 0;
        if (!hasBit11 && cullingProcess->m_kPlanes_m_uiActivePlanes != 0) {
            return NiCullingProcess_DoCulling(cullingProcess, pkObject);
        }
    }
    pkObject->VirtualSlot57(cullingProcess);
}
}   // namespace ns_NiCullingProcess_Process

// @f4 0x141bc4e60
namespace ns_NiCullingProcess_scalar_deleting_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Scene-graph culling pass.
class NiCullingProcess
{
public:
    virtual ~NiCullingProcess() {}

    NiCullingProcess* NiCullingProcess_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: destroys the process and frees it when asked to.
NiCullingProcess* NiCullingProcess::NiCullingProcess_scalar_deleting_dtor(uint32_t flags)
{
    this->NiCullingProcess::~NiCullingProcess();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_NiCullingProcess_scalar_deleting_dtor

// @f4 0x141bc4eb0  gamebryo/corelibs/nimain/NiFrustumPlanes.inl:88


// NiFrustumPlanes::DisablePlane  // src: PDB 1.10.155
void NiFrustumPlanes_DisablePlane(NiFrustumPlanes* this_, int ePlane)
{
    this_->m_uiActivePlanes &= ~(1 << ePlane);
}

// @f4 0x141bc4ed0  gamebryo/corelibs/nimain/NiFrustumPlanes.inl:98
// src: REASONED sets the field to the observed constant.
void SetDwordAt60To3F(uint32_t* fields) {
    fields[24] = 0x3f;
}

// @f4 0x141bc4ee0  gamebryo/corelibs/nimain/NiCullingProcess.h:44
namespace ns_NiCullingProcess_GetRTTI {
class NiRTTI;
extern char NiCullingProcess_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* NiCullingProcess_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::NiCullingProcess_GetRTTI() const
{
    return &NiCullingProcess_ms_RTTI;
}
}   // namespace ns_NiCullingProcess_GetRTTI

// @f4 0x141bc4ef0  gamebryo/corelibs/nimain/NiFrustumPlanes.inl:72
struct Object
{
    bool NiFrustumPlanes_IsAnyPlaneActive() const;

    uint8_t unk00[0x60];
    uint32_t value; // 0x60
};

// Whether the field is set.
bool Object::NiFrustumPlanes_IsAnyPlaneActive() const
{
    return value ? true : false;
}

// @f4 0x141bc4f00  gamebryo/corelibs/nimain/NiFrustumPlanes.inl:52
// The object only exposes one word to this function: a 32-bit flag word at offset 0x60.
// The 96 bytes before it are never touched and are not modelled.
struct FlagWordObject
{
    uint64_t pad00;
    uint64_t pad08;
    uint64_t pad10;
    uint64_t pad18;
    uint64_t pad20;
    uint64_t pad28;
    uint64_t pad30;
    uint64_t pad38;
    uint64_t pad40;
    uint64_t pad48;
    uint64_t pad50;
    uint64_t pad58;
    uint32_t flags;
};

static_assert(offsetof(FlagWordObject, flags) == 0x60, "");

// NiFrustumPlanes_IsPlaneActive  src: unknown
// Whether the bit at the given index of the object's flag word is set.
unsigned char NiFrustumPlanes_IsPlaneActive(const FlagWordObject* obj, unsigned int index)
{
    unsigned int word = obj->flags;
    return (word & (1u << index)) != 0;
}

// @f4 0x141bc4f10  gamebryo/corelibs/nimain/NiAVObject.h:211
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t NiAVObject_QPreProcessedNode() const;
};

// The 1-bit field at bit 26.
uint32_t Flags::NiAVObject_QPreProcessedNode() const
{
    return (bits >> 26) & 1;
}

// @f4 0x141bc4f20  gamebryo/corelibs/nimain/NiAVObject.inl:134
uint64_t NiAVObject_SetAccumulated(uint64_t self, uint64_t abAccumulated)
{
    if (!(static_cast<uint8_t>(abAccumulated) == 0)) {
        *reinterpret_cast<uint64_t*>(self + 0x108) = (*reinterpret_cast<const uint64_t*>(self + 0x108) | 0x40000000000ULL);
        return 0x40000000000ULL;
    }
    *reinterpret_cast<uint64_t*>(self + 0x108) = (*reinterpret_cast<const uint64_t*>(self + 0x108) & 0xfffffbffffffffffULL);
    return 0xfffffbffffffffffULL;
}

// @f4 0x141bc4f50  gamebryo/corelibs/nimain/NiCullingProcess.h:109
struct FlagSource
{
    uint8_t unk00[0x11d];
    uint8_t enabled;
};

struct FlagTarget
{
    uint8_t unk00[0x108];
    uint64_t flags;
};

void NiCullingProcess_SetAccumulated(FlagSource* source, FlagTarget* target, bool set)
{
    if (!source->enabled)
        return;

    if (set)
        target->flags |= 0x40000000000ULL;
    else
        target->flags &= 0xfffffbffffffffffULL;
}

// @f4 0x142aef610  gamebryo/corelibs/nimain/NiCullingProcess.cpp:20
extern unsigned char NiCullingProcess_ms_RTTI;
extern void NiRTTI_ctor(void* type, const char* name, void* parent);

// src: STRING "NiCullingProcess".
void RegisterNiCullingProcessType()
{
    NiRTTI_ctor(&NiCullingProcess_ms_RTTI, "NiCullingProcess", 0);
}
