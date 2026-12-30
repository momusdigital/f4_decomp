// Functions of bsmain/BSParentVelocityModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <stdlib.h>
#include "fields/BSParentVelocityModifier.h"
#include "types/NiPSysModifier.h"
#include "types/NiRTTI.h"
#include "types/BSParentVelocityModifier.h"

// @f4 0x141cfbeb0  bsmain/BSParentVelocityModifier.cpp:151
namespace ns_BSParentVelocityModifier_CreateClone {
struct BSParentVelocityModifier;
struct Result2;

struct BSParentVelocityModifier
{
	char pad00[0x38];
	unsigned int u38;
};

struct Result2
{
	char pad00[0x38];
	unsigned int u38;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
Result2* BSParentVelocityModifier_ctor(unsigned __int64);
void NiPSysModifier_CopyMembers(BSParentVelocityModifier*, Result2*, unsigned __int64);

Result2* BSParentVelocityModifier_CreateClone(BSParentVelocityModifier* apThis, unsigned __int64 arCloneData)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x58, 0, false);
	Result2* v0;
	if (r1)
	{
	Result2* r2 = BSParentVelocityModifier_ctor(r1);
	v0 = r2;
	}
	else
	{
	v0 = 0;
	}
	NiPSysModifier_CopyMembers(apThis, v0, arCloneData);
	v0->u38 = apThis->u38;
	return v0;
}
}   // namespace ns_BSParentVelocityModifier_CreateClone

// @f4 0x141cfbf40  bsmain/BSParentVelocityModifier.cpp:162
namespace ns_BSParentVelocityModifier_CopyMembers {
struct BSParentVelocityModifier;
struct Arg1;

struct BSParentVelocityModifier
{
	char pad00[0x38];
	unsigned int fDamping;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x38];
	unsigned int u38;
};

void NiPSysModifier_CopyMembers();

void BSParentVelocityModifier::CopyMembers(Arg1* apDest)
{
	NiPSysModifier_CopyMembers();
	unsigned int u382 = fDamping;
	apDest->u38 = u382;
}
}   // namespace ns_BSParentVelocityModifier_CopyMembers

// @f4 0x141cfbf70  bsmain/BSParentVelocityModifier.cpp:190
namespace ns_BSParentVelocityModifier_LoadBinary {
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

// A record with a 4-byte field at +0x38.  src: reasoned name
struct BSParentVelocityModifier {
    char unknown000[0x38];
    uint32_t fDamping;

    void BSParentVelocityModifier_LoadBinary(NiStream& file);
};

void NiPSysModifier_LoadBinary(BSParentVelocityModifier* record, NiStream* file);

// Reads the field from the file after the shared setup.
void BSParentVelocityModifier::BSParentVelocityModifier_LoadBinary(NiStream& arStream)
{
    NiPSysModifier_LoadBinary(this, &arStream);
    NiBinaryStream* s = arStream.m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&fDamping, 4);
}
}   // namespace ns_BSParentVelocityModifier_LoadBinary

// @f4 0x141cfbfc0  bsmain/BSParentVelocityModifier.cpp:201
void NiPSysModifier_LinkObject();

void BSParentVelocityModifier_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}

// @f4 0x141cfbfd0  bsmain/BSParentVelocityModifier.cpp:211
void NiPSysModifier_RegisterStreamables();

void BSParentVelocityModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}

// @f4 0x141cfbfe0  bsmain/BSParentVelocityModifier.cpp:220
namespace ns_BSParentVelocityModifier_SaveBinary {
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

// A record with a 4-byte field at +0x38.  src: reasoned name
struct BSParentVelocityModifier {
    char unknown000[0x38];
    uint32_t fDamping;

    void BSParentVelocityModifier_SaveBinary(NiStream& file);
};

void NiPSysModifier_SaveBinary(BSParentVelocityModifier* record, NiStream* file);

// Reads the field from the file after the shared setup.
void BSParentVelocityModifier::BSParentVelocityModifier_SaveBinary(NiStream& arStream)
{
    NiPSysModifier_SaveBinary(this, &arStream);
    NiBinaryStream* s = arStream.m_pkOstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&fDamping, 4);
}
}   // namespace ns_BSParentVelocityModifier_SaveBinary

// @f4 0x141cfc080  bsmain/BSParentVelocityModifier.cpp:180
namespace ns_BSParentVelocityModifier_CreateObject {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSParentVelocityModifier_ctor(void*);

void BSParentVelocityModifier_CreateObject()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 88, 0, 0);
    if (result != 0) {
        BSParentVelocityModifier_ctor(result);
    }
}
}   // namespace ns_BSParentVelocityModifier_CreateObject

// @f4 0x141cfc0e0  bsmain/BSParentVelocityModifier.cpp:33
namespace ns_BSParentVelocityModifier_ctor {
// BSParentVelocityModifier::BSParentVelocityModifier  // src: PDB 1.10.155
// Constructs a parent velocity modifier with zeroed history.

extern const unsigned char BSParentVelocityModifier_vftable[];     // BSParentVelocityModifier vftable  // src: PDB 1.10.155

void NiPSysModifier_ctor(void* object);               // NiPSysModifier::NiPSysModifier  // src: PDB 1.10.155

struct NiPoint3                                 // src: PDB 1.10.155
{
    float x;
    float y;
    float z;
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

extern const NiPoint3 NiPoint3_ZERO;            // NiPoint3::ZERO  // src: PDB 1.10.155

struct BSParentVelocityModifier                 // src: PDB 1.10.155
{
    const void* vftable;        // 0x00
    char pad_08[0x10];          // 0x08
    int m_uiOrder;              // 0x18
    char pad_1c[0x14];          // 0x1c
    float fLastTimeDelta;       // 0x30
    float fTimeLast;            // 0x34
    float fDamping;             // 0x38
    NiPoint3 pntLast;           // 0x3c
    NiPoint3 velLast;           // 0x48
};

BSParentVelocityModifier* BSParentVelocityModifier_ctor(BSParentVelocityModifier* self)
{
    NiPSysModifier_ctor(self);
    self->m_uiOrder = 3000;
    self->vftable = BSParentVelocityModifier_vftable;
    self->pntLast = NiPoint3_ZERO;
    self->velLast = NiPoint3_ZERO;
    *reinterpret_cast<__int64*>(&self->fTimeLast) = 0;
    self->fLastTimeDelta = 0.0f;
    return self;
}
}   // namespace ns_BSParentVelocityModifier_ctor

// @f4 0x141cfc170  bsmain/BSParentVelocityModifier.cpp:47
namespace ns_BSParentVelocityModifier_ctor_char {
// src: symbol map (??0BSFixedString@@QEAA@PEBD@Z)
class BSFixedString
{
public:
	BSFixedString(const char* string) throw();
	~BSFixedString() throw();

	const char* data;
};

// Stand-in for NiPSysModifier (src: RTTI); its constructor is NiPSysModifier_ctor_BSFixedString.
class NiPSysModifier_ctor_BSFixedString_
{
public:
	NiPSysModifier_ctor_BSFixedString_(const BSFixedString& name, uint32_t order) throw();
	virtual ~NiPSysModifier_ctor_BSFixedString_();

	char pad08[0x30 - 0x8];
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

#pragma pack(push, 4)
// src: RTTI (class name)
class BSParentVelocityModifier : public NiPSysModifier_ctor_BSFixedString_
{
public:
	BSParentVelocityModifier(const char* name) throw();
	virtual ~BSParentVelocityModifier();

	uint32_t damping;		// 0x30
	uint64_t pad34;			// 0x34 (packed)
	float a[3];				// 0x3c
	float b[3];				// 0x48
};
#pragma pack(pop)

BSParentVelocityModifier::BSParentVelocityModifier(const char* pcName) throw()
	: NiPSysModifier_ctor_BSFixedString_(BSFixedString(pcName), 3000)
{
	a[0] = NiPoint3_ZERO;
	a[1] = NiPoint3_ZERO_y;
	a[2] = NiPoint3_ZERO_z;
	b[0] = NiPoint3_ZERO;
	b[1] = NiPoint3_ZERO_y;
	b[2] = NiPoint3_ZERO_z;
	pad34 = 0;
	damping = 0;
}
}   // namespace ns_BSParentVelocityModifier_ctor_char

// @f4 0x141cfc470  bsmain/BSParentVelocityModifier.cpp:62
namespace ns_BSParentVelocityModifier_Initialize {
// BSParentVelocityModifier_Initialize: 144 bytes, BSParentVelocityModifier, virtual function slot 41.
// Real name (PC_PDB_2019): BSParentVelocityModifier::Initialize
// Declaration: virtual void BSParentVelocityModifier::Initialize(NiPSysData* apData, unsigned short aiNewParticle, NiPoint3* apVerts)
// Decorated: ?Initialize@BSParentVelocityModifier@@UEAAXPEAVNiPSysData@@GPEAVNiPoint3@@@Z
// Original source file: BSMain/BSParentVelocityModifier.cpp
// Tag it: // src: PC_PDB_2019 0x141cfc470   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x141cfc470` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

// src: PC_PDB_2019 0x141cfc470

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(fScalar * x, fScalar * y, fScalar * z); }
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3& operator+=(const NiPoint3& pt) { x += pt.x; y += pt.y; z += pt.z; return *this; }
    NiPoint3& operator-=(const NiPoint3& pt) { x -= pt.x; y -= pt.y; z -= pt.z; return *this; }
};

class __declspec(align(16)) NiParticleInfo
{
public:
    NiPoint3 m_kVelocity;
    float m_fAge;
    float m_fLifeSpan;
    float m_fLastUpdate;
    unsigned short m_usGeneration;
    unsigned short m_usCode;
};

class NiPSysData
{
public:
    char pad[0x90];
    NiParticleInfo* m_pkParticleInfo;
};

class NiPSysSystem;


class BSParentVelocityModifier : public NiPSysModifier
{
public:
    virtual void Initialize(NiPSysData* apData, unsigned short aiNewParticle, NiPoint3* apVerts);

    float fLastTimeDelta;
    float fTimeLast;
    float fDamping;
    NiPoint3 pntLast;
    NiPoint3 velLast;
};

void BSParentVelocityModifier::Initialize(NiPSysData* apData, unsigned short aiNewParticle, NiPoint3* apVerts)
{
    NiParticleInfo& kInfo = apData->m_pkParticleInfo[aiNewParticle];
    kInfo.m_kVelocity = velLast + kInfo.m_kVelocity;
    apVerts[aiNewParticle] -= velLast * fLastTimeDelta;
}
}   // namespace ns_BSParentVelocityModifier_Initialize

// @f4 0x141cfc510  bsmain/BSParentVelocityModifier.cpp:138
namespace ns_BSParentVelocityModifier_HandleReset {
extern float NiPoint3_ZERO; // NiPoint3::ZERO
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

// src: RTTI
class BSParentVelocityModifier
{
public:
    void HandleReset();

    uint8_t  unk00[0x3C];
    NiPoint3 velocity; // 0x3C
};

// Virtual slot 42: clears the stored parent velocity.
void BSParentVelocityModifier::HandleReset()
{
    velocity.x = NiPoint3_ZERO;
    velocity.y = NiPoint3_ZERO_y;
    velocity.z = NiPoint3_ZERO_z;
}
}   // namespace ns_BSParentVelocityModifier_HandleReset

// @f4 0x141cfc540  bsmain/BSParentVelocityModifier.cpp:183
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSParentVelocityModifier_ctor(void*);

void CreateNS_BSParentVelocityModifier_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 88, 0, 0);
    if (result != 0) {
        BSParentVelocityModifier_ctor(result);
    }
}

// @f4 0x141cfc5a0
namespace ns_BSParentVelocityModifier_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* BSParentVelocityModifier_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiPSysModifier_dtor(apArg1, apArg2);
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
}   // namespace ns_BSParentVelocityModifier_scalar_deleting_dtor

// @f4 0x141cfc600  bsmain/BSParentVelocityModifier.h:44
extern const NiRTTI BSParentVelocityModifier_ms_RTTI;


// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSParentVelocityModifier::GetRTTI() const
{
    return &BSParentVelocityModifier_ms_RTTI;
}

// @f4 0x141cfc610  bsmain/BSParentVelocityModifier.h:60
// movss dword ptr [rcx + 0x38], xmm1. // src: reasoned name

void BSParentVelocityModifier_SetPercentage(void* self, float afDamping)
{
    ((fields::BSParentVelocityModifier *)self)->fDamping = afDamping;
}

// @f4 0x142af58a0  bsmain/BSParentVelocityModifier.cpp:24
namespace ns_init_BSParentVelocityModifier_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSParentVelocityModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSParentVelocityModifier type by name.  src: STRING "BSParentVelocityModifier"
void init_BSParentVelocityModifier_ms_RTTI()
{
    NiRTTI_ctor(&BSParentVelocityModifier_ms_RTTI, "BSParentVelocityModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace ns_init_BSParentVelocityModifier_ms_RTTI
