// Functions of Havok/cloth/cloth/job/operatorsequence/hclOperatorSequenceJobCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hclClothInstance.h"

// @f4 0x141e201f0  Havok/cloth/cloth/job/operatorsequence/hclOperatorSequenceJobCpu.cpp:28
namespace ns_hclClothRunTimeSequence_ctor {
class hclClothInstance;
class hclWorld;
class hclOperatorExecutionData;
class hclOperator : public hkReferencedObject {
public:

    virtual hkBool spuSupported(const hclClothInstance*) const = 0;
    virtual unsigned int GetExecutionFlags() const = 0;
    hkStringPtr m_name;
    unsigned int m_type;
};
class hclClothState : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<unsigned int> m_operators;
};
class hclClothData : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<void*> m_simClothDatas,m_bufferDefinitions,m_transformSetDefinitions;
    hkArray<const hclOperator*> m_operators;
    hkArray<const hclClothState*> m_clothStateDatas;
};
class hclClothInstance : public hkReferencedObject {
public:
    const hclClothData* m_clothData;
    unsigned int m_currentState;
};
class hclOperatorExecutionData {
public:
    float m_timeStep;
    hclWorld* m_world;
    hclClothInstance* m_clothInstance;
    void* m_runtimeBuffer;
    hkBool m_onTheFlyNotifications;
    float m_stateTiming;
};
struct hclClothRunTimeSequence {
    struct Entry {
        Entry() : m_operator(0),m_operatorTypeAndFlags(0) {}
        Entry(const hclOperator* op,const hclClothInstance* instance) : m_operator(op) {
            if(op->spuSupported(instance)) {
                unsigned int type=op->m_type;
                m_operatorTypeAndFlags=(op->GetExecutionFlags()<<16)|type;
            } else m_operatorTypeAndFlags=op->m_type;
        }
        const hclOperator* m_operator;
        unsigned int m_operatorTypeAndFlags;
    };
    hclClothRunTimeSequence(const hclOperatorExecutionData& data);
    Entry m_entries[100];
    unsigned int m_numEntries;
};
// src: PC_PDB_2019 0x141e201f0
hclClothRunTimeSequence::hclClothRunTimeSequence(const hclOperatorExecutionData& data) {
    const hclClothData* clothData=data.m_clothInstance->m_clothData;
    const hclClothState* state=clothData->m_clothStateDatas[data.m_clothInstance->m_currentState];
    m_numEntries=state->m_operators.getSize();
    for(unsigned int i=0;i<m_numEntries;++i) {
        const hclOperator* op=clothData->m_operators[state->m_operators[i]];
        m_entries[i]=Entry(op,data.m_clothInstance);
    }
}
}   // namespace ns_hclClothRunTimeSequence_ctor

// @f4 0x141e202f0  Havok/cloth/cloth/job/operatorsequence/hclOperatorSequenceJobCpu.cpp:50
namespace ns_hclOperatorSequenceJob_ctor {
// src: PC_PDB_2019 0x141e202f0
struct hclOperatorExecutionData
{
    char data[0x28];
};

struct Head
{
    unsigned char f0;
    unsigned char f1;
    __forceinline Head() : f0(1), f1(8) {}
};

struct StateBase
{
    unsigned char state;
    __forceinline StateBase() : state(1) {}
};

struct Flags
{
    int a : 16;
    int b : 16;
};

class hclWorld;
struct hclOperatorSequenceJob : Head, StateBase
{
    char pad3;
    Flags flags;
    char pad8[8];
    void* m10;
    void* m_executionData_m_world;
    void* m_executionData_m_clothInstance;
    void* m_executionData_m_runtimeBuffer;
    void* m30;
    char pad38[8];
    int m_currentOperator;
    char pad44[0xc];
    void* m_clothNamePpu;

    hclOperatorSequenceJob(const hclOperatorExecutionData& src);
};

hclOperatorSequenceJob::hclOperatorSequenceJob(const hclOperatorExecutionData& data)
{
    flags.a = 0x60;
    flags.b = -1;
    m10 = *(void**)((char*)&data + 0x00);
    m_executionData_m_world = *(void**)((char*)&data + 0x08);
    m_executionData_m_clothInstance = *(void**)((char*)&data + 0x10);
    m_executionData_m_runtimeBuffer = *(void**)((char*)&data + 0x18);
    m30 = *(void**)((char*)&data + 0x20);
    m_currentOperator = -1;
    state = 2;
    void* p = *(void**)((char*)&data + 0x10);
    void* q = *(void**)((char*)p + 0x10);
    void* r = *(void**)((char*)q + 0x10);
    m_clothNamePpu = (void*)((unsigned __int64)r & ~1ui64);
}
}   // namespace ns_hclOperatorSequenceJob_ctor

// @f4 0x141e206a0  Havok/cloth/cloth/job/operatorsequence/hclOperatorSequenceJob.inl:16
struct Cls {
    void* unk00;
    uint32_t unk08;
};

struct Vtbl {
    uint8_t unk00[0x20];
    void* (*fn20)(void* self, void* out);
    uint32_t (*fn28)(void* self);
};

struct Obj {
    Vtbl* vtable;
    uint8_t unk08[0x10];
    uint32_t unk18;
};

extern "C" Cls* hclClothRunTimeSequence_Entry_ctor(Cls* self, Obj* obj)
{
    self->unk00 = obj;
    void* out;
    void* result = obj->vtable->fn20(obj, &out);
    if (*static_cast<uint8_t*>(result) != 0) {
        uint32_t ebx = obj->unk18;
        uint32_t eax = obj->vtable->fn28(obj);
        self->unk08 = (eax << 0x10) | ebx;
    } else {
        self->unk08 = obj->unk18;
    }
    return self;
}

// @f4 0x141e20720  Havok/cloth/cloth/job/operatorsequence/hclOperatorSequenceJob.h:26
namespace ns_hclClothRunTimeSequence_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hclClothRunTimeSequence_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x648);
}
}   // namespace ns_hclClothRunTimeSequence_operator_new

// @f4 0x141e20750  Havok/cloth/cloth/job/operatorsequence/hclOperatorSequenceJob.h:26
namespace ns_hclClothRunTimeSequence_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hclClothRunTimeSequence_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x648);
    }
}
}   // namespace ns_hclClothRunTimeSequence_operator_delete
