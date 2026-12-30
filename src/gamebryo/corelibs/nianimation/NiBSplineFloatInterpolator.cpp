// Functions of gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <cfloat>
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "types/NiBSplineData.h"
#include "types/NiBSplineBasisData.h"
#include "types/NiRTTI.h"
#include "types/NiBSplineFloatInterpolator.h"

// @f4 0x141c38640  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.cpp:144
namespace ns_NiBSplineFloatInterpolator_CopyMembers {
struct NiBSplineFloatInterpolator;
struct Arg1;

struct NiBSplineFloatInterpolator
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int m_kFloatCPHandle;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
};

void NiBSplineInterpolator_CopyMembers();

void NiBSplineFloatInterpolator::CopyMembers(Arg1* pkDest)
{
	NiBSplineInterpolator_CopyMembers();
	pkDest->u30 = u30;
	unsigned int u342 = m_kFloatCPHandle;
	pkDest->u34 = u342;
}
}   // namespace ns_NiBSplineFloatInterpolator_CopyMembers

// @f4 0x141c38680  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.cpp:160
namespace ns_NiBSplineFloatInterpolator_LoadBinary {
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

// src: RTTI (.?AVNiBSplineFloatInterpolator@@); the two fields this function streams

void NiBSplineInterpolator_LoadBinary(NiBSplineFloatInterpolator* object, NiStream& stream);  // the base class's LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by NiBSplineFloatInterpolator) and RTTI. Streams the base part, then
// the fields at +0x30 and +0x34.
void LoadBinary(NiBSplineFloatInterpolator* object, NiStream& kStream)
{
    NiBSplineInterpolator_LoadBinary(object, kStream);
    PairLoadBinary(kStream, object->m_fFloatValue);
    PairLoadBinary(kStream, object->m_kFloatCPHandle);
}
}   // namespace ns_NiBSplineFloatInterpolator_LoadBinary

// @f4 0x141c386f0  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.cpp:167
void NiBSplineInterpolator_LinkObject();

void NiBSplineFloatInterpolator_LinkObject(void)
{
    NiBSplineInterpolator_LinkObject();
    return;
}

// @f4 0x141c38700  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.cpp:172
unsigned char NiBSplineInterpolator_RegisterStreamables();

bool NiBSplineFloatInterpolator_RegisterStreamables()
{
    unsigned char result = NiBSplineInterpolator_RegisterStreamables();
    return result != 0;
}

// @f4 0x141c38720  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.cpp:181
namespace ns_NiBSplineFloatInterpolator_SaveBinary {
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

// src: RTTI (.?AVNiBSplineFloatInterpolator@@); the two fields this function streams

void NiBSplineInterpolator_SaveBinary(NiBSplineFloatInterpolator* object, NiStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiBSplineFloatInterpolator) and RTTI. Streams the base part, then
// the fields at +0x30 and +0x34.
void SaveBinary(NiBSplineFloatInterpolator* object, NiStream& kStream)
{
    NiBSplineInterpolator_SaveBinary(object, kStream);
    PairSaveBinary(kStream, object->m_fFloatValue);
    PairSaveBinary(kStream, object->m_kFloatCPHandle);
}
}   // namespace ns_NiBSplineFloatInterpolator_SaveBinary

// @f4 0x141c387e0  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.cpp:156
namespace ns_NiBSplineFloatInterpolator_CreateObject {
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
    kBSplineFloatInterpolator = 0x74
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
};


class NiBSplineInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiBSplineInterpolator(NiBSplineData* data, NiBSplineBasisData* basis);

private:
    char interpState[32];
};

class NiBSplineFloatInterpolator : public NiBSplineInterpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBSplineFloatInterpolator();

private:
    NiBSplineFloatInterpolator()
        : NiBSplineInterpolator(nullptr, nullptr),
          m_fFloatValue(0.0f), m_kFloatCPHandle(0xffff) {}

    float m_fFloatValue;
    unsigned int m_kFloatCPHandle;
};

// src: PC_PDB_2019 0x141c387e0
NiObject* NiBSplineFloatInterpolator::CreateObject()
{
    AutoMemContext context(kBSplineFloatInterpolator);
    NiBSplineFloatInterpolator* object = new NiBSplineFloatInterpolator;
    return object;
}
}   // namespace ns_NiBSplineFloatInterpolator_CreateObject

// @f4 0x141c388a0  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.cpp:27
namespace ns_NiBSplineFloatInterpolator_ctor_NiBSplineData {
struct NiBSplineFloatInterpolator;

struct NiBSplineFloatInterpolator
{
	void** pVtable;
	char pad08[0x28];
	unsigned int m_fFloatValue;
	unsigned int m_kFloatCPHandle;
};

extern void* NiBSplineFloatInterpolator_vftable[];
void NiBSplineInterpolator_ctor(NiBSplineFloatInterpolator*, unsigned __int64, unsigned __int64);

NiBSplineFloatInterpolator* NiBSplineFloatInterpolator_ctor_NiBSplineData(NiBSplineFloatInterpolator* apThis, unsigned __int64 pkData, unsigned int kFloatCPHandle, unsigned __int64 pkBasisData)
{
	NiBSplineInterpolator_ctor(apThis, pkData, pkBasisData);
	apThis->m_fFloatValue = 0;
	apThis->pVtable = NiBSplineFloatInterpolator_vftable;
	apThis->m_kFloatCPHandle = (unsigned int)kFloatCPHandle;
	return apThis;
}
}   // namespace ns_NiBSplineFloatInterpolator_ctor_NiBSplineData

// @f4 0x141c388e0  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.cpp:34
namespace ns_NiBSplineFloatInterpolator_ctor_float {
struct NiBSplineFloatInterpolator;

struct NiBSplineFloatInterpolator
{
	void** pVtable;
	char pad08[0x28];
	float m_fFloatValue;
	unsigned int m_kFloatCPHandle;
};

extern void* NiBSplineFloatInterpolator_vftable[];
void NiBSplineInterpolator_ctor(NiBSplineFloatInterpolator*, unsigned int, unsigned int);

NiBSplineFloatInterpolator* NiBSplineFloatInterpolator_ctor_float(NiBSplineFloatInterpolator* apThis, float kPoseValue)
{
	NiBSplineInterpolator_ctor(apThis, 0, 0);
	apThis->m_kFloatCPHandle = 0xffff;
	apThis->m_fFloatValue = kPoseValue;
	apThis->pVtable = NiBSplineFloatInterpolator_vftable;
	return apThis;
}
}   // namespace ns_NiBSplineFloatInterpolator_ctor_float

// @f4 0x141c389d0  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.cpp:38
class NiBSplineCompFloatInterpolator;

bool NiBSplineFloatInterpolator_IsFloatValueSupported(const NiBSplineCompFloatInterpolator*)
{
    return true;
}

// @f4 0x141c389e0  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.cpp:105
class Data_141c389e0 {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    volatile long refCount;  // 08
};

struct Interpolator_141c389e0 {
    char unk00[0x20];
    Data_141c389e0* data;   // 20
    char unk28[8];
    float value;            // 30
    unsigned int cache;     // 34
};

// src: modding community (NiFloatInterpolator::SetPoseValue shape): stores the pose value and drops the key data. Name unknown.
void NiBSplineFloatInterpolator_SetPoseValue(Interpolator_141c389e0* interpolator, float value)
{
    interpolator->value = value;
    Data_141c389e0* data = interpolator->data;
    if (data) {
        interpolator->cache = 0xffff;
        interpolator->data = 0;
        if (_InterlockedDecrement(&data->refCount) == 0) {
            data->DeleteThis();
        }
    }
}

// @f4 0x141c38a20  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.cpp:43
class NiBSplineCompFloatInterpolator;

unsigned int NiBSplineFloatInterpolator_GetChannelCount(const NiBSplineCompFloatInterpolator*)
{
    return 1u;
}

// @f4 0x141c38a30  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.cpp:88
namespace ns_NiBSplineFloatInterpolator_GetDimension {
class NiBSplineCompFloatInterpolator
{
public:
    int NiBSplineFloatInterpolator_GetDimension(unsigned short value);
};

// Whether the supplied 16-bit value is zero.
int NiBSplineCompFloatInterpolator::NiBSplineFloatInterpolator_GetDimension(unsigned short usChannel)
{
    unsigned short a = 0;
    unsigned short b = 0;
    return (a == b) && (b == usChannel);
}
}   // namespace ns_NiBSplineFloatInterpolator_GetDimension

// @f4 0x141c38a50  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.cpp:97
// Channel numbers of NiBSplineCompFloatInterpolator.
enum BSplineCompFloatInterpolatorChannel { FLOAT_CHANNEL };

// NiBSplineFloatInterpolator_GetDegree: NiBSplineCompFloatInterpolator, virtual function slot 63; returns 3 for the first channel and 0 for any other.  src: RTTI (class and slot), placeholder name
uint32_t NiBSplineFloatInterpolator_GetDegree(void* self, uint16_t channel)
{
    if (FLOAT_CHANNEL == channel)
        return 3;
    return 0;
}

// @f4 0x141c38a70  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.cpp:75

bool NiBSplineFloatInterpolator_GetChannelPosed(NiBSplineFloatInterpolator* object, uint16_t index)
{
    uint16_t expectedIndex = 0;
    if (expectedIndex == index)
        return object->GetControlPointCount(expectedIndex) == expectedIndex;
    return false;
}

// @f4 0x141c38ab0  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.cpp:114
namespace ns_NiBSplineFloatInterpolator_GetControlHandle {
// The data handle of a channel: the handle for channel 0, the only one; 0xFFFF (none) for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineFloatInterpolator); Handle as nif.xml (NifTools) names it
class NiBSplineFloatInterpolator
{
public:
    virtual ~NiBSplineFloatInterpolator();
    uint32_t NiBSplineFloatInterpolator_GetControlHandle(uint16_t channel) const;

    unsigned char unknown008[0x2C];
    uint32_t handle;    // 034
};

uint32_t NiBSplineFloatInterpolator::NiBSplineFloatInterpolator_GetControlHandle(uint16_t usChannel) const
{
    if (usChannel != 0)
        return 0xFFFF;
    return handle;
}
}   // namespace ns_NiBSplineFloatInterpolator_GetControlHandle

// @f4 0x141c38ad0  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.cpp:126
namespace ns_NiBSplineFloatInterpolator_SetControlHandle {
// Sets the data handle of a channel; only channel 0 has one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineFloatInterpolator); Handle as nif.xml (NifTools) names it
class NiBSplineFloatInterpolator
{
public:
    virtual ~NiBSplineFloatInterpolator();
    void NiBSplineFloatInterpolator_SetControlHandle(uint32_t newHandle, uint16_t channel);

    unsigned char unknown008[0x2C];
    uint32_t handle;    // 034
};

void NiBSplineFloatInterpolator::NiBSplineFloatInterpolator_SetControlHandle(uint32_t kControlHandle, uint16_t usChannel)
{
    if (usChannel == 0)
        handle = kControlHandle;
}
}   // namespace ns_NiBSplineFloatInterpolator_SetControlHandle

// @f4 0x141c38af0  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.cpp:156
void NiBSplineFloatInterpolator_CreateObject();

void CreateNS_NiBSplineFloatInterpolator_Create(void)
{
    NiBSplineFloatInterpolator_CreateObject();
    return;
}

// @f4 0x141c38b00
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBSplineInterpolator_dtor(void*, int);

void* NiBSplineFloatInterpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiBSplineInterpolator_dtor(apArg1, apArg2);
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

// @f4 0x141c38b60  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.h:24
namespace ns_NiBSplineFloatInterpolator_GetRTTI {
extern const NiRTTI NiBSplineFloatInterpolator_ms_RTTI;

class NiBSplineFloatInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineFloatInterpolator::GetRTTI() const
{
    return &NiBSplineFloatInterpolator_ms_RTTI;
}
}   // namespace ns_NiBSplineFloatInterpolator_GetRTTI

// @f4 0x141c38b70  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.h:64
void NiInterpolator_Update_NiColorA();

void NiBSplineFloatInterpolator_Update_NiColorA(void)
{
    NiInterpolator_Update_NiColorA();
    return;
}

// @f4 0x141c38b80  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.h:63
void NiInterpolator_Update_NiPoint3();

void NiBSplineFloatInterpolator_Update_NiPoint3(void)
{
    NiInterpolator_Update_NiPoint3();
    return;
}

// @f4 0x141c38b90  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.h:62
void NiInterpolator_Update_NiQuatTransform();

void NiBSplineFloatInterpolator_Update_NiQuatTransform(void)
{
    NiInterpolator_Update_NiQuatTransform();
    return;
}

// @f4 0x141c38ba0  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.h:65
void NiInterpolator_Update_NiQuaternion();

void NiBSplineFloatInterpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x141c38bb0  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.h:61
void NiInterpolator_Update_bool();

void NiBSplineFloatInterpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
    return;
}

// @f4 0x142af1700  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineFloatInterpolator_ms_RTTI;
extern TypeInfo NiBSplineInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineFloatInterpolator type by name.  src: STRING "NiBSplineFloatInterpolator"
void init_NiBSplineFloatInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineFloatInterpolator_ms_RTTI, "NiBSplineFloatInterpolator", &NiBSplineInterpolator_ms_RTTI);
}
