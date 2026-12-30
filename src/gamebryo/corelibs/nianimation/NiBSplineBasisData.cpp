// Functions of gamebryo/corelibs/nianimation/NiBSplineBasisData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include <stddef.h>
#include <new>
#include <string.h>
#include "types/NiRTTI.h"
#include "types/NiBSplineBasisData.h"

// @f4 0x141c34d30  gamebryo/corelibs/nianimation/NiBSplineBasisData.cpp:64
namespace ns_NiBSplineBasisData_LoadBinary {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;
};

// The file's stream sits at +0x398.  src: reasoned name
struct NiStream {
    char unknown000[0x398];
    NiBinaryStream* m_pkIstr;
};

// A record with a 4-byte field at +0x10.  src: reasoned name
struct NiBSplineBasisData {
    char unknown000[0x10];
    uint32_t m_kBasisDegree3_m_iQuantity;

    void NiBSplineBasisData_LoadBinary(NiStream& file);
};

void NiObject_LoadBinary(NiBSplineBasisData* record, NiStream* file);

// Reads the field from the file after the shared setup.
void NiBSplineBasisData::NiBSplineBasisData_LoadBinary(NiStream& kStream)
{
    NiObject_LoadBinary(this, &kStream);
    NiBinaryStream* s = kStream.m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&m_kBasisDegree3_m_iQuantity, 4);
}
}   // namespace ns_NiBSplineBasisData_LoadBinary

// @f4 0x141c34d80  gamebryo/corelibs/nianimation/NiBSplineBasisData.cpp:70
void NiObject_LinkObject();

void NiBSplineBasisData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}

// @f4 0x141c34d90  gamebryo/corelibs/nianimation/NiBSplineBasisData.cpp:75
void NiObject_RegisterStreamables();

void NiBSplineBasisData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}

// @f4 0x141c34da0  gamebryo/corelibs/nianimation/NiBSplineBasisData.cpp:80
namespace ns_NiBSplineBasisData_SaveBinary {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t m_uiAbsoluteCurrentPos;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct NiStream {
    char unknown000[0x3a0];
    NiBinaryStream* m_pkOstr;
};

// A record with a 4-byte field at +0x10.  src: reasoned name
struct NiBSplineBasisData {
    char unknown000[0x10];
    uint32_t m_kBasisDegree3_m_iQuantity;

    void NiBSplineBasisData_SaveBinary(NiStream& file);
};

void NiObject_SaveBinary(NiBSplineBasisData* record, NiStream* file);

// Reads the field from the file after the shared setup.
void NiBSplineBasisData::NiBSplineBasisData_SaveBinary(NiStream& kStream)
{
    NiObject_SaveBinary(this, &kStream);
    NiBinaryStream* s = kStream.m_pkOstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&m_kBasisDegree3_m_iQuantity, 4);
}
}   // namespace ns_NiBSplineBasisData_SaveBinary

// @f4 0x141c34df0  gamebryo/corelibs/nianimation/NiBSplineBasisData.cpp:86
// IsEqual-style compare: equal when the base data matches and both hold the
// same 32-bit value at +0x10.

struct Obj
{
	char pad00[0x10];
	uint32_t value;  // +0x10
};

bool NiObject_IsEqual(Obj* self, Obj* other);

bool NiBSplineBasisData_IsEqual(Obj* self, Obj* other)
{
	if (!NiObject_IsEqual(self, other))
		return false;
	return other->value == self->value;
}

// @f4 0x141c34e30  gamebryo/corelibs/nianimation/NiBSplineBasisData.cpp:60
namespace ns_NiBSplineBasisData_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kBSplineBasisData = 0x74
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

protected:
    __declspec(nothrow) NiObject();
};

template <class T, unsigned int DIM>
class NiBSplineBasis
{
public:
    NiBSplineBasis() : m_uiPoints(0), m_fMin(T(-1)), m_fMax(T(0)), m_uiColumns(DIM) {}

private:
    unsigned int m_uiPoints;
    char padding[16];
    T m_fMin;
    T m_fMax;
    unsigned int m_uiColumns;
};

class NiBSplineBasisData : public NiObject
{
public:
    static NiObject* CreateObject();
    virtual ~NiBSplineBasisData();

private:
    NiBSplineBasisData() : m_kBasisDegree3() {}

    NiBSplineBasis<float, 3> m_kBasisDegree3;
};

// src: PC_PDB_2019 0x141c34e30
NiObject* NiBSplineBasisData::CreateObject()
{
    AutoMemContext context(kBSplineBasisData);
    NiBSplineBasisData* object = new NiBSplineBasisData;
    return object;
}
}   // namespace ns_NiBSplineBasisData_CreateObject

// @f4 0x141c34ef0  gamebryo/corelibs/nianimation/NiBSplineBasisData.cpp:47
namespace ns_NiBSplineBasisData_CreateClone {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* NiBSplineBasisData_vftable[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiObject_ctor(void* mem);
void NiObject_CopyMembers(void* self, void* dst, void* arg);
}

extern "C" extern __declspec(thread) uint32_t etMemContextS;

struct TlsGuard {
    uint32_t prev;
    TlsGuard(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~TlsGuard() { etMemContextS = prev; }
};

struct Basis {
    uint32_t uiQuantity;
    float fBasis[4];
    float fLast;
    uint32_t uiMin;
    uint32_t uiMax;
};

struct BaseObj {
    void* vtbl;
    uint64_t pad08;
    BaseObj() { NiObject_ctor(this); }
};

struct NiBSplineBasisData : public BaseObj {
    Basis m_kBasisDegree3;
    NiBSplineBasisData() {
        vtbl = NiBSplineBasisData_vftable;
    }
};

// Clones a NiBSplineBasisData instance under TLS category 0x74 and copies its basis state.
// src: PC_PDB_2019 0x141c34ef0
NiBSplineBasisData* CreateClone(NiBSplineBasisData* self, void* kCloning) {
    TlsGuard guard(0x74);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x30, 0, false);
    NiBSplineBasisData* obj = mem ? new (mem) NiBSplineBasisData() : 0;
    if (obj) {
        obj->m_kBasisDegree3.uiQuantity = 0;
        obj->m_kBasisDegree3.fLast = -1.0f;
        obj->m_kBasisDegree3.uiMin = 0;
        obj->m_kBasisDegree3.uiMax = 3;
    }
    NiObject_CopyMembers(self, obj, kCloning);
    obj->m_kBasisDegree3 = self->m_kBasisDegree3;
    return obj;
}
}   // namespace ns_NiBSplineBasisData_CreateClone

// @f4 0x141c35010  gamebryo/corelibs/nianimation/NiBSplineBasisData.cpp:51
namespace ns_NiBSplineBasisData_CopyMembers {
struct NiBSplineBasisData;
struct Arg1;

struct NiBSplineBasisData
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int m_kBasisDegree3_m_iMax;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
};

void NiObject_CopyMembers();

void NiBSplineBasisData::CopyMembers(Arg1* pkDest)
{
	NiObject_CopyMembers();
	pkDest->u10 = u10;
	pkDest->u14 = u14;
	pkDest->u18 = u18;
	pkDest->u1c = u1c;
	pkDest->u20 = u20;
	pkDest->u24 = u24;
	pkDest->u28 = u28;
	unsigned int u2c2 = m_kBasisDegree3_m_iMax;
	pkDest->u2c = u2c2;
}
}   // namespace ns_NiBSplineBasisData_CopyMembers

// @f4 0x141c35070  gamebryo/corelibs/nianimation/NiBSplineBasisData.cpp:24
namespace ns_NiBSplineBasisData_ctor {
struct NiBSplineBasisData
{
	void** pVtable;
	char pad08[0x8];
	unsigned int m_kBasisDegree3_m_iQuantity;
	char pad14[0x10];
	unsigned int m_kBasisDegree3_m_fLastTime;
	unsigned int m_kBasisDegree3_m_iMin;
	unsigned int m_kBasisDegree3_m_iMax;
};
extern void* NiBSplineBasisData_vftable[];
void NiObject_ctor(NiBSplineBasisData* apThis);

NiBSplineBasisData* NiBSplineBasisData_ctor(NiBSplineBasisData* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = NiBSplineBasisData_vftable;
	apThis->m_kBasisDegree3_m_fLastTime = 0xbf800000;
	apThis->m_kBasisDegree3_m_iQuantity = 0;
	apThis->m_kBasisDegree3_m_iMin = 0;
	apThis->m_kBasisDegree3_m_iMax = 3;
	return apThis;
}
}   // namespace ns_NiBSplineBasisData_ctor

// @f4 0x141c35110  gamebryo/corelibs/nianimation/NiBSplineBasisData.cpp:41
// lea rax, [rcx + 0x10]. // src: reasoned name

void* NiBSplineBasisData_GetDegree3Basis(void* self)
{
    return (char*)self + 0x10;
}

// @f4 0x141c35120  gamebryo/corelibs/nianimation/NiBSplineBasisData.cpp:60
void NiBSplineBasisData_CreateObject();

void CreateNS_NiBSplineBasisData_Create(void)
{
    NiBSplineBasisData_CreateObject();
    return;
}

// @f4 0x141c35130  gamebryo/corelibs/nianimation/nibsplinebasis.inl:29
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields14And1CAnd0And18(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 20) = 0xbf800000;
    *reinterpret_cast<uint32_t*>(fields + 28) = 0x3;
    *reinterpret_cast<uint32_t*>(fields + 0) = 0;
    *reinterpret_cast<uint32_t*>(fields + 24) = 0;
    return fields;
}

// @f4 0x141c35150  gamebryo/corelibs/nianimation/nibsplinebasis.inl:38
// Does nothing (an empty override or callback).
void NiBSplineBasis_float_3_dtor()
{
}

// @f4 0x141c35160
extern volatile long NiRefObject_ms_uiObjects;
extern const void* const NiRefObject_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiBSplineBasisData; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiBSplineBasisData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}

// @f4 0x141c351c0  gamebryo/corelibs/nianimation/NiBSplineBasisData.h:38
extern const NiRTTI NiBSplineBasisData_ms_RTTI;


// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineBasisData::GetRTTI() const
{
    return &NiBSplineBasisData_ms_RTTI;
}

// @f4 0x141c351d0  gamebryo/corelibs/nianimation/nibsplinebasis.inl:142
// src: REASONED compares the two referenced 32-bit values.
bool MatchReferencedDwords(const uint32_t* left, const uint32_t* right) {
    return *left == *right;
}

// @f4 0x141c351e0  gamebryo/corelibs/nianimation/nibsplinebasis.inl:155
namespace ns_NiBSplineBasis_float_3_LoadBinary {
struct NiBinaryStream;
typedef size_t (*ReadBytes)(NiBinaryStream* stream, void* destination, size_t size);

struct InputStreamDispatch
{
    void (*streamOperations[5])();
    ReadBytes read;
};

struct NiBinaryStream
{
    const InputStreamDispatch* dispatch;
    size_t m_uiAbsoluteCurrentPos;
};

struct NiStream
{
    uint8_t serializationState[0x398];
    NiBinaryStream* m_pkIstr;
};

void NiBSplineBasis_float_3_LoadBinary(uint32_t* value, NiStream* kStream)
{
    NiBinaryStream* stream = kStream->m_pkIstr;
    stream->m_uiAbsoluteCurrentPos += stream->dispatch->read(stream, value, sizeof(*value));
}
}   // namespace ns_NiBSplineBasis_float_3_LoadBinary

// @f4 0x141c35210  gamebryo/corelibs/nianimation/nibsplinebasis.inl:149
class DispatchInterface_1c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiBSplineBasis_float_3_SaveBinary(uint64_t self, uint64_t kStream)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_1c*>(value1)->Invoke(self, 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    return callResult1;
}

// @f4 0x142af15d0  gamebryo/corelibs/nianimation/NiBSplineBasisData.cpp:20
namespace ns_init_NiBSplineBasisData_ms_RTTI {

extern NiRTTI NiBSplineBasisData_ms_RTTI;
extern const NiRTTI NiObject_ms_RTTI;
extern void NiRTTI_ctor(NiRTTI* type, const char* name, const NiRTTI* base);

void init_NiBSplineBasisData_ms_RTTI() {
    NiRTTI_ctor(&NiBSplineBasisData_ms_RTTI, "NiBSplineBasisData", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiBSplineBasisData_ms_RTTI
