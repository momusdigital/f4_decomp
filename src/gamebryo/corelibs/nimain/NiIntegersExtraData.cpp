// Functions of gamebryo/corelibs/nimain/NiIntegersExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "shared/NiBinaryStream.h"
#include "shared/NiIntegersExtraData.h"

// @f4 0x141bc44a0  gamebryo/corelibs/nimain/NiIntegersExtraData.cpp:90
namespace ns_NiIntegersExtraData_CopyMembers {
void* NiMalloc_uint64(size_t size);

struct NiIntegersExtraData {
    void NiIntegersExtraData_CopyMembers(NiIntegersExtraData* copy);

    uint8_t unk00[0x18];
    uint32_t m_uiSize;
    uint32_t unk1c;
    uint32_t* m_piValue;
};

void NiExtraData_CopyMembers(NiIntegersExtraData* data, NiIntegersExtraData* copy);

// Copies the base part, then duplicates the index array into copy.
void NiIntegersExtraData::NiIntegersExtraData_CopyMembers(NiIntegersExtraData* pDest) {
    NiExtraData_CopyMembers(this, pDest);
    if (m_piValue && m_uiSize) {
        pDest->m_uiSize = m_uiSize;
        pDest->m_piValue = static_cast<uint32_t*>(NiMalloc_uint64(static_cast<size_t>(m_uiSize) * sizeof(uint32_t)));
        for (uint32_t i = 0; i < m_uiSize; ++i) {
            pDest->m_piValue[i] = m_piValue[i];
        }
    } else {
        pDest->m_piValue = 0;
        pDest->m_uiSize = 0;
    }
}
}   // namespace ns_NiIntegersExtraData_CopyMembers

// @f4 0x141bc4530  gamebryo/corelibs/nimain/NiIntegersExtraData.cpp:120
namespace ns_NiIntegersExtraData_LoadBinary {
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

// src: RTTI (.?AVNiIntegersExtraData@@); the array this function loads (count and data)
struct NiIntegersExtraData {
    void* vtable;
    void* unk08;
    void* m_kName;
    uint32_t m_uiSize;  // 18
    uint32_t unk1C;
    int32_t* m_piValue;   // 20
};

void NiExtraData_LoadBinary(NiIntegersExtraData* data, NiStream& stream);  // NiExtraData::LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by NiIntegersExtraData) and RTTI. Loads the base part and
// the element count, then allocates and reads the elements (no block for an empty array).
void LoadBinary(NiIntegersExtraData* data, NiStream& kStream)
{
    NiExtraData_LoadBinary(data, kStream);
    PairLoadBinary(kStream, data->m_uiSize);
    if (data->m_uiSize) {
        data->m_piValue = static_cast<int32_t*>(NiMalloc_uint64(data->m_uiSize * sizeof(int32_t)));
        NiBinaryStream* input = kStream.m_pkIstr;
        input->m_uiAbsoluteCurrentPos += input->Read(data->m_piValue, data->m_uiSize * sizeof(int32_t));
    } else {
        data->m_piValue = 0;
    }
}
}   // namespace ns_NiIntegersExtraData_LoadBinary

// @f4 0x141bc45d0  gamebryo/corelibs/nimain/NiIntegersExtraData.cpp:136
void NiExtraData_LinkObject();

void NiIntegersExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}

// @f4 0x141bc45e0  gamebryo/corelibs/nimain/NiIntegersExtraData.cpp:141
void NiExtraData_RegisterStreamables();

void NiIntegersExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}

// @f4 0x141bc45f0  gamebryo/corelibs/nimain/NiIntegersExtraData.cpp:146
namespace ns_NiIntegersExtraData_SaveBinary {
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

// src: RTTI (.?AVNiIntegersExtraData@@); the array this function saves (count and data)
struct NiIntegersExtraData {
    void* vtable;
    void* unk08;
    void* m_kName;
    uint32_t m_uiSize;  // 18
    uint32_t unk1C;
    int32_t* m_piValue;   // 20
};

void NiExtraData_SaveBinary(NiIntegersExtraData* data, NiStream& stream);  // NiExtraData::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiIntegersExtraData) and RTTI. Saves the base part, the
// element count, then the elements in one block.
void SaveBinary(NiIntegersExtraData* data, NiStream& kStream)
{
    NiExtraData_SaveBinary(data, kStream);
    PairSaveBinary(kStream, data->m_uiSize);
    PairSaveBinaryArray(kStream, data->m_piValue, data->m_uiSize);
}
}   // namespace ns_NiIntegersExtraData_SaveBinary

// @f4 0x141bc4670  gamebryo/corelibs/nimain/NiIntegersExtraData.cpp:154
namespace ns_NiIntegersExtraData_IsEqual {
// src: RTTI (NiIntegersExtraData) and Gamebryo's NiIntegersExtraData::IsEqual: equal when the other object exists,
// has the same number of integers, and both arrays are missing or hold the same values.

class NiObject
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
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
    virtual bool IsEqual(NiObject* pObject);   // slot 31
};

// src: RTTI (NiIntegersExtraData)
class NiIntegersExtraData : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pObject);

    char unk08[0x18 - 0x08];
    uint32_t m_uiSize;   // 18
    int32_t* m_piValue;  // 20
};

bool NiIntegersExtraData::IsEqual(NiObject* pObject)
{
    if (!pObject)
        return false;

    NiIntegersExtraData* pExtra = (NiIntegersExtraData*)pObject;

    if (m_uiSize != pExtra->m_uiSize)
        return false;

    if ((m_piValue && !pExtra->m_piValue) || (!m_piValue && pExtra->m_piValue))
        return false;

    if (m_piValue) {
        for (uint32_t i = 0; i < m_uiSize; i++) {
            if (m_piValue[i] != pExtra->m_piValue[i])
                return false;
        }
    }

    return true;
}
}   // namespace ns_NiIntegersExtraData_IsEqual

// @f4 0x141bc46d0  gamebryo/corelibs/nimain/NiIntegersExtraData.cpp:117
namespace ns_NiIntegersExtraData_CreateObject {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// The engine's heap.  src: reasoned name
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

// src: RTTI NiIntegersExtraData
extern void* NiIntegersExtraData_vftable[];

// A count and an array of values.  src: RTTI NiIntegersExtraData
struct NiIntegersExtraData : ExtraDataBase {
    NiIntegersExtraData()
    {
        NiExtraData_ctor(this);
        vtable = NiIntegersExtraData_vftable;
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

// Creates a NiIntegersExtraData with the thread context set to 0x3c.
NiIntegersExtraData* NiIntegersExtraData_CreateObject()
{
    ContextScope scope(0x3c);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiIntegersExtraData), 0, false);
    if (memory)
        return new (memory) NiIntegersExtraData();
    return nullptr;
}
}   // namespace ns_NiIntegersExtraData_CreateObject

// @f4 0x141bc4790  gamebryo/corelibs/nimain/NiIntegersExtraData.cpp:24
namespace ns_NiIntegersExtraData_ctor_uint {
struct NiIntegersExtraData;

struct NiIntegersExtraData
{
	void** pVtable;
	char pad08[0x18];
	unsigned __int64 m_piValue;
};

extern void* NiIntegersExtraData_vftable[];
void NiExtraData_ctor();
void NiIntegersExtraData_SetArray(NiIntegersExtraData*, unsigned int, unsigned __int64);

NiIntegersExtraData* NiIntegersExtraData_ctor_uint(NiIntegersExtraData* apThis, unsigned int uiSize, unsigned __int64 piValue)
{
	NiExtraData_ctor();
	apThis->m_piValue = 0;
	apThis->pVtable = NiIntegersExtraData_vftable;
	NiIntegersExtraData_SetArray(apThis, (unsigned int)uiSize, piValue);
	return apThis;
}
}   // namespace ns_NiIntegersExtraData_ctor_uint

// @f4 0x141bc47f0  gamebryo/corelibs/nimain/NiIntegersExtraData.cpp:31
namespace ns_NiIntegersExtraData_SetArray {
void NiFree(void* ptr);
void* NiMalloc_uint64(size_t bytes);

struct NiIntegersExtraData {
    char reserved0[0x18];
    uint32_t m_uiSize;      // +0x18
    char reserved1[4];
    void* m_piValue;          // +0x20
    void SetArray(uint32_t count, const int* src);
};

void NiIntegersExtraData::SetArray(uint32_t uiSize, const int* piValue)
{
    NiFree(m_piValue);
    if (piValue != 0 && uiSize != 0) {
        uint32_t n = uiSize;
        m_uiSize = uiSize;
        m_piValue = NiMalloc_uint64((size_t)uiSize * 4);
        if (n != 0) {
            for (uint32_t i = 0; i < n; ++i)
                ((int*)m_piValue)[i] = piValue[i];
        }
    } else {
        m_uiSize = 0;
        m_piValue = 0;
    }
}
}   // namespace ns_NiIntegersExtraData_SetArray

// @f4 0x141bc48e0  gamebryo/corelibs/nimain/NiStream.inl:28
namespace ns_NiStreamLoadBinary_int_uint {
// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Reads count values from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<int>(NiStream& stream, int* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}
}   // namespace ns_NiStreamLoadBinary_int_uint

// @f4 0x141bc4910  gamebryo/corelibs/nimain/NiStream.inl:55
namespace ns_NiStreamSaveBinary_int_uint {
// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<int>(NiStream& stream, int* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}
}   // namespace ns_NiStreamSaveBinary_int_uint

// @f4 0x141bc4940  gamebryo/corelibs/nimain/NiIntegersExtraData.inl:18
namespace ns_NiIntegersExtraData_ctor {
extern void* NiIntegersExtraData_vftable[];struct NiIntegersExtraData{void* vtable;void* field8;void* field10;unsigned count;void* data;void NiExtraData_ctor();NiIntegersExtraData* NiIntegersExtraData_ctor();};NiIntegersExtraData* NiIntegersExtraData::NiIntegersExtraData_ctor(){NiExtraData_ctor();vtable=NiIntegersExtraData_vftable;data=0;count=0;return this;}
}   // namespace ns_NiIntegersExtraData_ctor

// @f4 0x141bc4970  gamebryo/corelibs/nimain/NiIntegersExtraData.inl:24
extern "C" void* NiIntegersExtraData_vftable;
extern "C" void NiFree_NiMemoryDefines(void* ptr);
extern "C" void NiExtraData_dtor(void* self);

extern "C" void NiIntegersExtraData_dtor(NiIntegersExtraData* self)
{
    self->vtable = &NiIntegersExtraData_vftable;
    NiFree_NiMemoryDefines(self->unk20);
    self->unk20 = nullptr;
    NiExtraData_dtor(self);
}

// @f4 0x141bc49b0
extern "C" void* NiIntegersExtraData_vftable;
extern "C" void NiFree_NiMemoryDefines(void* ptr);
extern "C" void NiExtraData_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" NiIntegersExtraData* NiIntegersExtraData_scalar_deleting_dtor(NiIntegersExtraData* self, uint32_t flags)
{
    self->vtable = &NiIntegersExtraData_vftable;
    NiFree_NiMemoryDefines(self->unk20);
    self->unk20 = nullptr;
    NiExtraData_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}

// @f4 0x141bc4a30  gamebryo/corelibs/nimain/NiIntegersExtraData.h:23
namespace ns_NiIntegersExtraData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiIntegersExtraData_ms_RTTI;

class NiIntegersExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiIntegersExtraData::GetRTTI() const
{
    return &NiIntegersExtraData_ms_RTTI;
}
}   // namespace ns_NiIntegersExtraData_GetRTTI

// @f4 0x142aef5f0  gamebryo/corelibs/nimain/NiIntegersExtraData.cpp:19
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiIntegersExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiIntegersExtraData type by name.  src: STRING "NiIntegersExtraData"
void init_NiIntegersExtraData_ms_RTTI()
{
    NiRTTI_ctor(&NiIntegersExtraData_ms_RTTI, "NiIntegersExtraData", &NiExtraData_ms_RTTI);
}
