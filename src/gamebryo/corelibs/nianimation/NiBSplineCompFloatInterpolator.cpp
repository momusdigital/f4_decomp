// Functions of gamebryo/corelibs/nianimation/NiBSplineCompFloatInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <stdint.h>
#include "NiObjectNET.h"
#include "types/NiBSplineFloatInterpolator.h"

// @f4 0x141c371c0  gamebryo/corelibs/nianimation/NiBSplineCompFloatInterpolator.cpp:130
namespace ns_NiBSplineCompFloatInterpolator_CopyMembers {
struct NiBSplineCompFloatInterpolator;
struct Arg1;

struct NiBSplineCompFloatInterpolator
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
};

void NiBSplineFloatInterpolator_CopyMembers();

void NiBSplineCompFloatInterpolator::CopyMembers(Arg1* pkDest)
{
	NiBSplineFloatInterpolator_CopyMembers();
	pkDest->u38 = u38;
	unsigned int u3c2 = u3c;
	pkDest->u3c = u3c2;
}
}   // namespace ns_NiBSplineCompFloatInterpolator_CopyMembers

// @f4 0x141c37200  gamebryo/corelibs/nianimation/NiBSplineCompFloatInterpolator.cpp:147
namespace ns_NiBSplineCompFloatInterpolator_LoadBinary {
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

// A record with a 8-byte field at +0x38.  src: reasoned name
struct NiBSplineCompFloatInterpolator {
    char unknown000[0x38];
    uint64_t m_afCompScalars;

    void NiBSplineCompFloatInterpolator_LoadBinary(NiStream& file);
};

void NiBSplineFloatInterpolator_LoadBinary(NiBSplineCompFloatInterpolator* record, NiStream* file);

// Reads the field from the file after the shared setup.
void NiBSplineCompFloatInterpolator::NiBSplineCompFloatInterpolator_LoadBinary(NiStream& kStream)
{
    NiBSplineFloatInterpolator_LoadBinary(this, &kStream);
    NiBinaryStream* s = kStream.m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&m_afCompScalars, 8);
}
}   // namespace ns_NiBSplineCompFloatInterpolator_LoadBinary

// @f4 0x141c37250  gamebryo/corelibs/nianimation/NiBSplineCompFloatInterpolator.cpp:153
void NiBSplineFloatInterpolator_LinkObject();

void NiBSplineCompFloatInterpolator_LinkObject(void)
{
    NiBSplineFloatInterpolator_LinkObject();
    return;
}

// @f4 0x141c37260  gamebryo/corelibs/nianimation/NiBSplineCompFloatInterpolator.cpp:158
unsigned char NiBSplineFloatInterpolator_RegisterStreamables();

bool NiBSplineCompFloatInterpolator_RegisterStreamables()
{
    unsigned char result = NiBSplineFloatInterpolator_RegisterStreamables();
    return result != 0;
}

// @f4 0x141c37280  gamebryo/corelibs/nianimation/NiBSplineCompFloatInterpolator.cpp:167
namespace ns_NiBSplineCompFloatInterpolator_SaveBinary {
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

// A record with a 8-byte field at +0x38.  src: reasoned name
struct NiBSplineCompFloatInterpolator {
    char unknown000[0x38];
    uint64_t m_afCompScalars;

    void NiBSplineCompFloatInterpolator_SaveBinary(NiStream& file);
};

void NiBSplineFloatInterpolator_SaveBinary(NiBSplineCompFloatInterpolator* record, NiStream* file);

// Reads the field from the file after the shared setup.
void NiBSplineCompFloatInterpolator::NiBSplineCompFloatInterpolator_SaveBinary(NiStream& kStream)
{
    NiBSplineFloatInterpolator_SaveBinary(this, &kStream);
    NiBinaryStream* s = kStream.m_pkOstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&m_afCompScalars, 8);
}
}   // namespace ns_NiBSplineCompFloatInterpolator_SaveBinary

// @f4 0x141c373f0  gamebryo/corelibs/nianimation/NiBSplineCompFloatInterpolator.cpp:28
namespace ns_NiBSplineCompFloatInterpolator_ctor_NiBSplineData {
struct NiBSplineCompFloatInterpolator
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 m_afCompScalars;
};
void NiBSplineFloatInterpolator_ctor_NiBSplineData(NiBSplineCompFloatInterpolator* apThis);
extern void* NiBSplineCompFloatInterpolator_vftable[];

NiBSplineCompFloatInterpolator* NiBSplineCompFloatInterpolator_ctor_NiBSplineData(NiBSplineCompFloatInterpolator* apThis)
{
	NiBSplineFloatInterpolator_ctor_NiBSplineData(apThis);
	apThis->pVtable = NiBSplineCompFloatInterpolator_vftable;
	apThis->m_afCompScalars = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace ns_NiBSplineCompFloatInterpolator_ctor_NiBSplineData

// @f4 0x141c37430  gamebryo/corelibs/nianimation/NiBSplineCompFloatInterpolator.cpp:37
namespace ns_NiBSplineCompFloatInterpolator_ctor_float {
struct NiBSplineCompFloatInterpolator
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 m_afCompScalars;
};
void NiBSplineFloatInterpolator_ctor_float(NiBSplineCompFloatInterpolator* apThis);
extern void* NiBSplineCompFloatInterpolator_vftable[];

NiBSplineCompFloatInterpolator* NiBSplineCompFloatInterpolator_ctor_float(NiBSplineCompFloatInterpolator* apThis)
{
	NiBSplineFloatInterpolator_ctor_float(apThis);
	apThis->pVtable = NiBSplineCompFloatInterpolator_vftable;
	apThis->m_afCompScalars = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace ns_NiBSplineCompFloatInterpolator_ctor_float

// @f4 0x141c375a0  gamebryo/corelibs/nianimation/NiBSplineCompFloatInterpolator.cpp:117
class NiBSplineCompFloatInterpolator;

bool NiBSplineCompFloatInterpolator_UsesCompressedControlPoints(const NiBSplineCompFloatInterpolator*)
{
    return true;
}

// @f4 0x141c375b0  gamebryo/corelibs/nianimation/NiBSplineCompFloatInterpolator.cpp:143
void NiBSplineCompFloatInterpolator_CreateObject();

void CreateNS_NiBSplineCompFloatInterpolator_Create(void)
{
    NiBSplineCompFloatInterpolator_CreateObject();
    return;
}

// @f4 0x141c375c0
void NiBSplineInterpolator_dtor();

void NiBSplineCompFloatInterpolator_dtor(void)
{
    NiBSplineInterpolator_dtor();
    return;
}

// @f4 0x141c375d0
void NiBSplineInterpolator_dtor();

void NiBSplineFloatInterpolator_dtor(void)
{
    NiBSplineInterpolator_dtor();
    return;
}

// @f4 0x141c375e0
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

struct Object;

void NiBSplineInterpolator_dtor(Object* object);

// Deleting destructor: destroys the object and frees it when asked to.
Object* NiBSplineCompFloatInterpolator_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    NiBSplineInterpolator_dtor(object);
    if (flags & 1)
        MemoryManager_Deallocate(GetMemoryManager(), object, false);
    return object;
}

// @f4 0x141c37640  gamebryo/corelibs/nianimation/NiBSplineCompFloatInterpolator.h:24
namespace ns_NiBSplineCompFloatInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBSplineCompFloatInterpolator_ms_RTTI;

class NiBSplineCompFloatInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineCompFloatInterpolator::GetRTTI() const
{
    return &NiBSplineCompFloatInterpolator_ms_RTTI;
}
}   // namespace ns_NiBSplineCompFloatInterpolator_GetRTTI

// @f4 0x141c37650  gamebryo/corelibs/nianimation/NiBSplineCompFloatInterpolator.h:51
void NiInterpolator_Update_NiColorA();

void NiBSplineCompFloatInterpolator_Update_NiColorA(void)
{
    NiInterpolator_Update_NiColorA();
    return;
}

// @f4 0x141c37660  gamebryo/corelibs/nianimation/NiBSplineCompFloatInterpolator.h:50
namespace ns_NiBSplineCompFloatInterpolator_Update_NiPoint3 {
// src: PC_PDB_2019 0x141c37660

class NiInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);
};


class NiBSplineCompFloatInterpolator : public NiBSplineFloatInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue) override;
};

// src: PC_PDB_2019 0x141c37660
bool NiBSplineCompFloatInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue)
{
    return NiInterpolator::Update(fTime, pkInterpTarget, kValue);
}
}   // namespace ns_NiBSplineCompFloatInterpolator_Update_NiPoint3

// @f4 0x141c37670  gamebryo/corelibs/nianimation/NiBSplineCompFloatInterpolator.h:49
void NiInterpolator_Update_NiQuatTransform();

void NiBSplineCompFloatInterpolator_Update_NiQuatTransform(void)
{
    NiInterpolator_Update_NiQuatTransform();
    return;
}

// @f4 0x141c37680  gamebryo/corelibs/nianimation/NiBSplineCompFloatInterpolator.h:52
void NiInterpolator_Update_NiQuaternion();

void NiBSplineCompFloatInterpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x141c37690  gamebryo/corelibs/nianimation/NiBSplineCompFloatInterpolator.h:48
void NiInterpolator_Update_bool();

void NiBSplineCompFloatInterpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
    return;
}

// @f4 0x142af1650  gamebryo/corelibs/nianimation/NiBSplineCompFloatInterpolator.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineCompFloatInterpolator_ms_RTTI;
extern TypeInfo NiBSplineFloatInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineCompFloatInterpolator type by name.  src: STRING "NiBSplineCompFloatInterpolator"
void init_NiBSplineCompFloatInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineCompFloatInterpolator_ms_RTTI, "NiBSplineCompFloatInterpolator", &NiBSplineFloatInterpolator_ms_RTTI);
}
