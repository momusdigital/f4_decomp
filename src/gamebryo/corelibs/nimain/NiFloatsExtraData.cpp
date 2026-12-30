// Functions of gamebryo/corelibs/nimain/NiFloatsExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <new>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include "types/NiCloningProcess.h"
#include "NiExtraData.h"
#include "types/NiRTTI.h"

// @f4 0x141bd16b0  gamebryo/corelibs/nimain/NiFloatsExtraData.cpp:91
// src: PC_PDB_2019 0x141bd16b0
// NiFloatsExtraData::CopyMembers (Gamebryo/CoreLibs/NiMain/NiFloatsExtraData.cpp): clones the float array.

void* NiMalloc(size_t stSizeInBytes);



// src: PC_PDB_2019 (NiFloatsExtraData)
class NiFloatsExtraData : public NiExtraData
{
public:
    void CopyMembers(NiFloatsExtraData* pDest, NiCloningProcess& kCloning);

    unsigned int m_uiSize;
    float* m_pfValue;
};

void NiFloatsExtraData::CopyMembers(NiFloatsExtraData* pDest, NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pDest, kCloning);

    if (m_pfValue && m_uiSize)
    {
        pDest->m_uiSize = m_uiSize;
        pDest->m_pfValue = (float*)NiMalloc(m_uiSize * sizeof(float));
        for (unsigned int i = 0; i < m_uiSize; i++)
            pDest->m_pfValue[i] = m_pfValue[i];
    }
    else
    {
        pDest->m_pfValue = 0;
        pDest->m_uiSize = 0;
    }
}

// @f4 0x141bd1740  gamebryo/corelibs/nimain/NiFloatsExtraData.cpp:121
namespace ns_NiFloatsExtraData_LoadBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class NiBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct NiStream {
    uint8_t unk000[0x398];
    NiBinaryStream* m_pkIstr;   // 398
    NiBinaryStream* m_pkOstr;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStream* input = stream.m_pkIstr;
    input->m_uiAbsoluteCurrentPos += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(NiStream& stream, const T& value)
{
    NiBinaryStream* output = stream.m_pkOstr;
    output->m_uiAbsoluteCurrentPos += output->Write(&value, sizeof(T));
}

void* NiMalloc_uint64(size_t size);  // NiMalloc (engine heap)

// src: RTTI (.?AVNiFloatsExtraData@@); the array this function loads (count and data)
struct NiFloatsExtraData {
    void* vtable;
    void* unk08;
    void* m_kName;
    uint32_t m_uiSize;  // 18
    uint32_t unk1C;
    float* m_pfValue;     // 20
};

void NiExtraData_LoadBinary(NiFloatsExtraData* data, NiStream& stream);  // NiExtraData::LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by NiFloatsExtraData) and RTTI. Loads the base part and
// the element count, then allocates and reads the elements (no block for an empty array).
void LoadBinary(NiFloatsExtraData* data, NiStream& kStream)
{
    NiExtraData_LoadBinary(data, kStream);
    PairLoadBinary(kStream, data->m_uiSize);
    if (data->m_uiSize) {
        data->m_pfValue = static_cast<float*>(NiMalloc_uint64(data->m_uiSize * sizeof(float)));
        NiBinaryStream* input = kStream.m_pkIstr;
        input->m_uiAbsoluteCurrentPos += input->Read(data->m_pfValue, data->m_uiSize * sizeof(float));
    } else {
        data->m_pfValue = 0;
    }
}
}   // namespace ns_NiFloatsExtraData_LoadBinary

// @f4 0x141bd17e0  gamebryo/corelibs/nimain/NiFloatsExtraData.cpp:137
void NiExtraData_LinkObject();

void NiFloatsExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}

// @f4 0x141bd17f0  gamebryo/corelibs/nimain/NiFloatsExtraData.cpp:142
void NiExtraData_RegisterStreamables();

void NiFloatsExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}

// @f4 0x141bd1800  gamebryo/corelibs/nimain/NiFloatsExtraData.cpp:147
namespace ns_NiFloatsExtraData_SaveBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class NiBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct NiStream {
    uint8_t unk000[0x398];
    NiBinaryStream* m_pkIstr;   // 398
    NiBinaryStream* m_pkOstr;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStream* input = stream.m_pkIstr;
    input->m_uiAbsoluteCurrentPos += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(NiStream& stream, const T& value)
{
    NiBinaryStream* output = stream.m_pkOstr;
    output->m_uiAbsoluteCurrentPos += output->Write(&value, sizeof(T));
}

// src: modding community (NiStreamSaveBinary for an array, inlined: one Write of the whole block)
template <class T>
inline void PairSaveBinaryArray(NiStream& stream, const T* values, uint32_t count)
{
    NiBinaryStream* output = stream.m_pkOstr;
    output->m_uiAbsoluteCurrentPos += output->Write(values, static_cast<uint32_t>(sizeof(T)) * count);
}

// src: RTTI (.?AVNiFloatsExtraData@@); the array this function saves (count and data)
struct NiFloatsExtraData {
    void* vtable;
    void* unk08;
    void* m_kName;
    uint32_t m_uiSize;  // 18
    uint32_t unk1C;
    float* m_pfValue;     // 20
};

void NiExtraData_SaveBinary(NiFloatsExtraData* data, NiStream& stream);  // NiExtraData::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiFloatsExtraData) and RTTI. Saves the base part, the
// element count, then the elements in one block.
void SaveBinary(NiFloatsExtraData* data, NiStream& kStream)
{
    NiExtraData_SaveBinary(data, kStream);
    PairSaveBinary(kStream, data->m_uiSize);
    PairSaveBinaryArray(kStream, data->m_pfValue, data->m_uiSize);
}
}   // namespace ns_NiFloatsExtraData_SaveBinary

// @f4 0x141bd18f0  gamebryo/corelibs/nimain/NiFloatsExtraData.cpp:118
namespace ns_NiFloatsExtraData_CreateObject {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;


extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The extra-data base part; its constructor is the shared one.  src: RTTI NiExtraData
struct ExtraDataBase {
    void** vtable;
    char unknown008[0x10];
};

void NiExtraData_ctor(ExtraDataBase* base) throw();

// src: RTTI NiFloatsExtraData
extern void* NiFloatsExtraData_vftable[];

// A count and an array of values.  src: RTTI NiFloatsExtraData
struct NiFloatsExtraData : ExtraDataBase {
    NiFloatsExtraData()
    {
        NiExtraData_ctor(this);
        vtable = NiFloatsExtraData_vftable;
        values = 0;
        count = 0;
    }

    uint32_t count;
    void* values;
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(etMemContextS) { etMemContextS = id; }
    ~ContextScope() { etMemContextS = saved; }
};

// Creates a NiFloatsExtraData with the thread context set to 0x3c.
NiFloatsExtraData* NiFloatsExtraData_CreateObject()
{
    ContextScope scope(0x3c);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiFloatsExtraData), 0, false);
    if (memory)
        return new (memory) NiFloatsExtraData();
    return nullptr;
}
}   // namespace ns_NiFloatsExtraData_CreateObject

// @f4 0x141bd19b0  gamebryo/corelibs/nimain/NiFloatsExtraData.cpp:25
namespace ns_NiFloatsExtraData_ctor_uint {
struct NiFloatsExtraData;

struct NiFloatsExtraData
{
	void** pVtable;
	char pad08[0x18];
	unsigned __int64 m_pfValue;
};

extern void* NiFloatsExtraData_vftable[];
void NiExtraData_ctor();
void NiFloatsExtraData_SetArray(NiFloatsExtraData*, unsigned int, unsigned __int64);

NiFloatsExtraData* NiFloatsExtraData_ctor_uint(NiFloatsExtraData* apThis, unsigned int uiSize, unsigned __int64 pfValue)
{
	NiExtraData_ctor();
	apThis->m_pfValue = 0;
	apThis->pVtable = NiFloatsExtraData_vftable;
	NiFloatsExtraData_SetArray(apThis, (unsigned int)uiSize, pfValue);
	return apThis;
}
}   // namespace ns_NiFloatsExtraData_ctor_uint

// @f4 0x141bd1a10  gamebryo/corelibs/nimain/NiFloatsExtraData.cpp:32
namespace ns_NiFloatsExtraData_SetArray {
// src: PC_PDB_2019 0x141bd1a10

void NiFree(void* pvMem);
void* NiMalloc(size_t stSizeInBytes);

class NiFloatsExtraData {
public:
    uint8_t unk00[0x18];
    uint32_t m_uiSize; // +0x18
    uint32_t unk1c;    // +0x1c
    float* m_pfValue;  // +0x20

    void SetArray(uint32_t uiSize, const float* pfValue);
};

void NiFloatsExtraData::SetArray(uint32_t uiSize, const float* pfValue) {
    NiFree(m_pfValue);
    if (pfValue && uiSize) {
        m_uiSize = uiSize;
        m_pfValue = static_cast<float*>(NiMalloc(static_cast<size_t>(uiSize) << 2));
        for (uint32_t i = 0; i < uiSize; ++i) {
            m_pfValue[i] = pfValue[i];
        }
    } else {
        m_uiSize = 0;
        m_pfValue = nullptr;
    }
}
}   // namespace ns_NiFloatsExtraData_SetArray

// @f4 0x141bd1b50  gamebryo/corelibs/nimain/NiFloatsExtraData.cpp:61
namespace ns_NiFloatsExtraData_SetValue {
struct NiFloatsExtraData {
    char unk00[0x18];
    unsigned int m_uiSize;  // 18
    unsigned int unk1c;  // 1c
    float* m_pfValue;       // 20
    bool SetValue(unsigned int i, float value);
};

// src: reasoned; stores value i when it is in range; true on success. Name unknown.
bool NiFloatsExtraData::SetValue(unsigned int uiIndex, float fValue)
{
    if (uiIndex < m_uiSize) {
        m_pfValue[uiIndex] = fValue;
        return true;
    }
    return false;
}
}   // namespace ns_NiFloatsExtraData_SetValue

// @f4 0x141bd1b70  gamebryo/corelibs/nimain/NiFloatsExtraData.cpp:72
namespace ns_NiFloatsExtraData_GetValue {
struct NiFloatsExtraData {
    char unk00[0x18];
    unsigned int m_uiSize;  // 18
    unsigned int unk1c;  // 1c
    float* m_pfValue;       // 20
    float GetValue(unsigned int i) const;
};

// src: reasoned; value i, or 0 out of range. Name unknown.
float NiFloatsExtraData::GetValue(unsigned int uiIndex) const
{
    if (uiIndex < m_uiSize) {
        return m_pfValue[uiIndex];
    }
    return 0.0f;
}
}   // namespace ns_NiFloatsExtraData_GetValue

// @f4 0x141bd1b90  gamebryo/corelibs/nimain/NiFloatsExtraData.cpp:118
void NiFloatsExtraData_CreateObject();

void CreateNS_NiFloatsExtraData_Create(void)
{
    NiFloatsExtraData_CreateObject();
    return;
}

// @f4 0x141bd1ba0  gamebryo/corelibs/nimain/NiFloatsExtraData.inl:18
namespace ns_NiFloatsExtraData_ctor {
extern void* NiFloatsExtraData_vftable[];struct NiFloatsExtraData{void* vtable;void* field8;void* field10;unsigned count;void* data;void NiExtraData_ctor();NiFloatsExtraData* NiFloatsExtraData_ctor();};NiFloatsExtraData* NiFloatsExtraData::NiFloatsExtraData_ctor(){NiExtraData_ctor();vtable=NiFloatsExtraData_vftable;data=0;count=0;return this;}
}   // namespace ns_NiFloatsExtraData_ctor

// @f4 0x141bd1bd0  gamebryo/corelibs/nimain/NiFloatsExtraData.inl:24
uint64_t NiFree_NiMemoryDefines(uint64_t);
uint64_t NiExtraData_dtor(uint64_t);

extern unsigned char NiFloatsExtraData_vftable[];

uint64_t NiFloatsExtraData_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiFloatsExtraData_vftable);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    NiFree_NiMemoryDefines(value2);
    *reinterpret_cast<uint64_t*>(self + 0x20) = 0;
    return NiExtraData_dtor(self);
}

// @f4 0x141bd1c10
namespace ns_NiFloatsExtraData_scalar_deleting_dtor {
struct NiFloatsExtraData;

struct NiFloatsExtraData
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m_pfValue; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiFloatsExtraData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree_NiMemoryDefines(void*, int);
void* NiExtraData_dtor(void*);

void* NiFloatsExtraData_scalar_deleting_dtor(NiFloatsExtraData* apArg1, int apArg2)
{
    apArg1->m0 = NiFloatsExtraData_vftable;
    NiFree_NiMemoryDefines(apArg1->m_pfValue, apArg2);
    apArg1->m_pfValue = 0;
    NiExtraData_dtor(apArg1);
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
}   // namespace ns_NiFloatsExtraData_scalar_deleting_dtor

// @f4 0x141bd1c90  gamebryo/corelibs/nimain/NiFloatsExtraData.h:24
namespace ns_NiFloatsExtraData_GetRTTI {
extern const NiRTTI NiFloatsExtraData_ms_RTTI;

class NiFloatsExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiFloatsExtraData::GetRTTI() const
{
    return &NiFloatsExtraData_ms_RTTI;
}
}   // namespace ns_NiFloatsExtraData_GetRTTI

// @f4 0x142aeff20  gamebryo/corelibs/nimain/NiFloatsExtraData.cpp:19
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFloatsExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatsExtraData type by name.  src: STRING "NiFloatsExtraData"
void init_NiFloatsExtraData_ms_RTTI()
{
    NiRTTI_ctor(&NiFloatsExtraData_ms_RTTI, "NiFloatsExtraData", &NiExtraData_ms_RTTI);
}
