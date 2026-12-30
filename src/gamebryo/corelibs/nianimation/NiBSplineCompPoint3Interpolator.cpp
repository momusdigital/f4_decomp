// Functions of gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <stdint.h>
#include "types/NiBSplineData.h"
#include "types/NiBSplineBasisData.h"

// @f4 0x141c37790  gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator.cpp:132
namespace ns_NiBSplineCompPoint3Interpolator_CopyMembers {
struct NiBSplineCompPoint3Interpolator;
struct Arg1;

struct NiBSplineCompPoint3Interpolator
{
	char pad00[0x40];
	unsigned int u40;
	unsigned int u44;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x40];
	unsigned int u40;
	unsigned int u44;
};

void NiBSplinePoint3Interpolator_CopyMembers();

void NiBSplineCompPoint3Interpolator::CopyMembers(Arg1* pkDest)
{
	NiBSplinePoint3Interpolator_CopyMembers();
	pkDest->u40 = u40;
	unsigned int u442 = u44;
	pkDest->u44 = u442;
}
}   // namespace ns_NiBSplineCompPoint3Interpolator_CopyMembers

// @f4 0x141c377d0  gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator.cpp:149
namespace ns_NiBSplineCompPoint3Interpolator_LoadBinary {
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

// A record with a 8-byte field at +0x40.  src: reasoned name
struct NiBSplineCompPoint3Interpolator {
    char unknown000[0x40];
    uint64_t m_afCompScalars;

    void NiBSplineCompPoint3Interpolator_LoadBinary(NiStream& file);
};

void NiBSplinePoint3Interpolator_LoadBinary(NiBSplineCompPoint3Interpolator* record, NiStream* file);

// Reads the field from the file after the shared setup.
void NiBSplineCompPoint3Interpolator::NiBSplineCompPoint3Interpolator_LoadBinary(NiStream& kStream)
{
    NiBSplinePoint3Interpolator_LoadBinary(this, &kStream);
    NiBinaryStream* s = kStream.m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&m_afCompScalars, 8);
}
}   // namespace ns_NiBSplineCompPoint3Interpolator_LoadBinary

// @f4 0x141c37820  gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator.cpp:155
void NiBSplinePoint3Interpolator_LinkObject();

void NiBSplineCompPoint3Interpolator_LinkObject(void)
{
    NiBSplinePoint3Interpolator_LinkObject();
    return;
}

// @f4 0x141c37830  gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator.cpp:160
unsigned char NiBSplinePoint3Interpolator_RegisterStreamables();

bool NiBSplineCompPoint3Interpolator_RegisterStreamables()
{
    unsigned char result = NiBSplinePoint3Interpolator_RegisterStreamables();
    return result != 0;
}

// @f4 0x141c37850  gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator.cpp:169
namespace ns_NiBSplineCompPoint3Interpolator_SaveBinary {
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

// A record with a 8-byte field at +0x40.  src: reasoned name
struct NiBSplineCompPoint3Interpolator {
    char unknown000[0x40];
    uint64_t m_afCompScalars;

    void NiBSplineCompPoint3Interpolator_SaveBinary(NiStream& file);
};

void NiBSplinePoint3Interpolator_SaveBinary(NiBSplineCompPoint3Interpolator* record, NiStream* file);

// Reads the field from the file after the shared setup.
void NiBSplineCompPoint3Interpolator::NiBSplineCompPoint3Interpolator_SaveBinary(NiStream& kStream)
{
    NiBSplinePoint3Interpolator_SaveBinary(this, &kStream);
    NiBinaryStream* s = kStream.m_pkOstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&m_afCompScalars, 8);
}
}   // namespace ns_NiBSplineCompPoint3Interpolator_SaveBinary

// @f4 0x141c37900  gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator.cpp:145
namespace ns_NiBSplineCompPoint3Interpolator_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        const unsigned int fence = MemoryManager_Instance_uiinitFence;
        if (fence != 2)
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
    kBSplineCompPoint3Interpolator = 0x74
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


class NiBSplinePoint3Interpolator : public NiBSplineInterpolator
{
public:
    __declspec(nothrow) NiBSplinePoint3Interpolator(NiBSplineData* data, unsigned int handle, NiBSplineBasisData* basis);
    virtual ~NiBSplinePoint3Interpolator();

private:
    NiPoint3 m_kPoint3Value;
    unsigned int m_kPoint3CPHandle;
};

class NiBSplineCompPoint3Interpolator : public NiBSplinePoint3Interpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBSplineCompPoint3Interpolator();

private:
    NiBSplineCompPoint3Interpolator()
        : NiBSplinePoint3Interpolator(nullptr, 0xffff, nullptr)
    {
        for (int i = 0; i < 2; ++i)
            m_afCompScalars[i] = FLT_MAX;
    }

    float m_afCompScalars[2];
};

// src: PC_PDB_2019 0x141c37900
NiObject* NiBSplineCompPoint3Interpolator::CreateObject()
{
    AutoMemContext context(kBSplineCompPoint3Interpolator);
    NiBSplineCompPoint3Interpolator* object = new NiBSplineCompPoint3Interpolator;
    return object;
}
}   // namespace ns_NiBSplineCompPoint3Interpolator_CreateObject

// @f4 0x141c379c0  gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator.cpp:28
namespace ns_NiBSplineCompPoint3Interpolator_ctor_NiBSplineData {
struct NiBSplineCompPoint3Interpolator
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 m_afCompScalars;
};
void NiBSplinePoint3Interpolator_ctor_NiBSplineData(NiBSplineCompPoint3Interpolator* apThis);
extern void* NiBSplineCompPoint3Interpolator_vftable[];

NiBSplineCompPoint3Interpolator* NiBSplineCompPoint3Interpolator_ctor_NiBSplineData(NiBSplineCompPoint3Interpolator* apThis)
{
	NiBSplinePoint3Interpolator_ctor_NiBSplineData(apThis);
	apThis->pVtable = NiBSplineCompPoint3Interpolator_vftable;
	apThis->m_afCompScalars = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace ns_NiBSplineCompPoint3Interpolator_ctor_NiBSplineData

// @f4 0x141c37a00  gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator.cpp:37
namespace ns_NiBSplineCompPoint3Interpolator_ctor_NiPoint3 {
struct NiBSplineCompPoint3Interpolator
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 m_afCompScalars;
};
void NiBSplinePoint3Interpolator_ctor_NiPoint3(NiBSplineCompPoint3Interpolator* apThis);
extern void* NiBSplineCompPoint3Interpolator_vftable[];

NiBSplineCompPoint3Interpolator* NiBSplineCompPoint3Interpolator_ctor_NiPoint3(NiBSplineCompPoint3Interpolator* apThis)
{
	NiBSplinePoint3Interpolator_ctor_NiPoint3(apThis);
	apThis->pVtable = NiBSplineCompPoint3Interpolator_vftable;
	apThis->m_afCompScalars = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace ns_NiBSplineCompPoint3Interpolator_ctor_NiPoint3

// @f4 0x141c37bb0  gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator.cpp:119
class NiBSplineCompPoint3Interpolator;

bool NiBSplineCompPoint3Interpolator_UsesCompressedControlPoints(const NiBSplineCompPoint3Interpolator*)
{
    return true;
}

// @f4 0x141c37bc0  gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator.cpp:145
void NiBSplineCompPoint3Interpolator_CreateObject();

void CreateNS_NiBSplineCompPoint3Interpolator_Create(void)
{
    NiBSplineCompPoint3Interpolator_CreateObject();
    return;
}

// @f4 0x141c37bd0
void NiBSplineInterpolator_dtor();

void NiBSplineCompPoint3Interpolator_dtor(void)
{
    NiBSplineInterpolator_dtor();
    return;
}

// @f4 0x141c37be0
void NiBSplineInterpolator_dtor();

void NiBSplinePoint3Interpolator_dtor(void)
{
    NiBSplineInterpolator_dtor();
    return;
}

// @f4 0x141c37bf0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBSplineInterpolator_dtor(void*, int);

void* NiBSplineCompPoint3Interpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c37c50  gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator.h:27
namespace ns_NiBSplineCompPoint3Interpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBSplineCompPoint3Interpolator_ms_RTTI;

class NiBSplineCompPoint3Interpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineCompPoint3Interpolator::GetRTTI() const
{
    return &NiBSplineCompPoint3Interpolator_ms_RTTI;
}
}   // namespace ns_NiBSplineCompPoint3Interpolator_GetRTTI

// @f4 0x141c37c60  gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator.h:53
void NiInterpolator_Update();

void NiBSplineCompPoint3Interpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}

// @f4 0x141c37c70  gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator.h:54
void NiInterpolator_Update_NiColorA();

void NiBSplineCompPoint3Interpolator_Update_NiColorA(void)
{
    NiInterpolator_Update_NiColorA();
    return;
}

// @f4 0x141c37c80  gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator.h:52
void NiInterpolator_Update_NiQuatTransform();

void NiBSplineCompPoint3Interpolator_Update_NiQuatTransform(void)
{
    NiInterpolator_Update_NiQuatTransform();
    return;
}

// @f4 0x141c37c90  gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator.h:55
void NiInterpolator_Update_NiQuaternion();

void NiBSplineCompPoint3Interpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x141c37ca0  gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator.h:51
void NiInterpolator_Update_bool();

void NiBSplineCompPoint3Interpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
    return;
}

// @f4 0x142af1670  gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineCompPoint3Interpolator_ms_RTTI;
extern TypeInfo NiBSplinePoint3Interpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineCompPoint3Interpolator type by name.  src: STRING "NiBSplineCompPoint3Interpolator"
void init_NiBSplineCompPoint3Interpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineCompPoint3Interpolator_ms_RTTI, "NiBSplineCompPoint3Interpolator", &NiBSplinePoint3Interpolator_ms_RTTI);
}
