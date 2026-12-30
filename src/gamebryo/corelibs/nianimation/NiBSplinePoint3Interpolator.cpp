// Functions of gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <cfloat>
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include "shared/NiBinaryStream.h"
#include "BSFixedString.h"
#include "types/NiBSplineData.h"
#include "types/NiBSplineBasisData.h"
#include "types/NiRTTI.h"
#include "types/NiNode.h"
#include "types/NiSwitchNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/NiTriStrips.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/BSLines.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiCloningProcess.h"

// @f4 0x141c38cc0  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.cpp:147
namespace ns_NiBSplinePoint3Interpolator_CopyMembers {
struct NiBSplinePoint3Interpolator;
struct Arg1;

struct NiBSplinePoint3Interpolator
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
};

void NiBSplineInterpolator_CopyMembers();

void NiBSplinePoint3Interpolator::CopyMembers(Arg1* pkDest)
{
	NiBSplineInterpolator_CopyMembers();
	pkDest->u30 = u30;
	pkDest->u34 = u34;
	pkDest->u38 = u38;
	unsigned int u3c2 = u3c;
	pkDest->u3c = u3c2;
}
}   // namespace ns_NiBSplinePoint3Interpolator_CopyMembers

// @f4 0x141c38d00  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.cpp:163
namespace ns_NiBSplinePoint3Interpolator_LoadBinary {
// NiBSplinePoint3Interpolator, virtual function slot 27.  src: RTTI (owner field)
// Helpers are bound to their addresses in the shared symbol map.
void NiBSplineInterpolator_LoadBinary(void* a1, void* a2);
void NiPoint3_LoadBinary(void* a1, void* a2);

// The spline basis object stored on a data source at +0x398.  src: RTTI + executable offsets
struct NiBinaryStream {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void Seek() = 0;
    virtual void GetPosition() = 0;
    virtual void GetBufferInfo() = 0;
    virtual size_t AccumulateControlPoints(float* out, int count) = 0; // vtable +0x28
    size_t m_uiAbsoluteCurrentPos; // +8
};

// The data object handed to the interpolator.  src: executable offsets
struct SplineDataSource {
    char _pad[0x398];
    NiBinaryStream* basis; // +0x398
};

// The point-3 spline interpolator.  src: RTTI (owner)
struct NiBSplinePoint3Interpolator {
    char _base[0x30];
    char _controlPoints[0x0c]; // +0x30
    float m_value;             // +0x3c
};

void NiBSplinePoint3Interpolator__Update(NiBSplinePoint3Interpolator* self, SplineDataSource* kStream)
{
    NiBSplineInterpolator_LoadBinary(self, kStream);
    NiPoint3_LoadBinary(self->_controlPoints, kStream);

    NiBinaryStream* basis = kStream->basis;
    basis->m_uiAbsoluteCurrentPos += basis->AccumulateControlPoints(&self->m_value, 4);
}
}   // namespace ns_NiBSplinePoint3Interpolator_LoadBinary

// @f4 0x141c38d50  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.cpp:171
void NiBSplineInterpolator_LinkObject();

void NiBSplinePoint3Interpolator_LinkObject(void)
{
    NiBSplineInterpolator_LinkObject();
    return;
}

// @f4 0x141c38d60  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.cpp:176
unsigned char NiBSplineInterpolator_RegisterStreamables();

bool NiBSplinePoint3Interpolator_RegisterStreamables()
{
    unsigned char result = NiBSplineInterpolator_RegisterStreamables();
    return result != 0;
}

// @f4 0x141c38d80  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.cpp:185
namespace ns_NiBSplinePoint3Interpolator_SaveBinary {
// Writes a point B-spline interpolator: its base class's data, its constant value, then its control-point
// handle.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class NiStream;




// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiBSplineInterpolator)
class NiBSplineInterpolator : public NiObject
{
public:
    void NiBSplineInterpolator_SaveBinary(NiStream& stream);   // NiBSplineInterpolator::SaveBinary, the base class's own
};

// Layout after CommonLibF4 NiPoint3.h.
class NiPoint3
{
public:
    void NiPoint3_SaveBinary(NiStream& stream);   // writes the point

    float x;
    float y;
    float z;
};

// src: RTTI (NiBSplinePoint3Interpolator); its two fields as the NIF format names them (NifTools nif.xml).
class NiBSplinePoint3Interpolator : public NiBSplineInterpolator
{
public:
    void NiBSplinePoint3Interpolator_SaveBinary(NiStream& stream);

    unsigned char unknown010[0x20];
    NiPoint3 value;
    uint32_t handle;
};

void NiBSplinePoint3Interpolator::NiBSplinePoint3Interpolator_SaveBinary(NiStream& kStream)
{
    NiBSplineInterpolator::NiBSplineInterpolator_SaveBinary(kStream);
    value.NiPoint3_SaveBinary(kStream);
    kStream.ostr->Write(&handle, sizeof(handle));
}
}   // namespace ns_NiBSplinePoint3Interpolator_SaveBinary

// @f4 0x141c38e40  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.cpp:159
namespace ns_NiBSplinePoint3Interpolator_CreateObject {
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
    kBSplinePoint3Interpolator = 0x74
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

struct NiPoint3
{
    NiPoint3() : x(0.0f), y(0.0f), z(0.0f) {}
    float x, y, z;
};

class NiBSplinePoint3Interpolator : public NiBSplineInterpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBSplinePoint3Interpolator();

private:
    NiBSplinePoint3Interpolator()
        : NiBSplineInterpolator(nullptr, nullptr), m_kPoint3CPHandle(0xffff), m_kPoint3Value() {}

    NiPoint3 m_kPoint3Value;
    unsigned int m_kPoint3CPHandle;
};

// src: PC_PDB_2019 0x141c38e40
NiObject* NiBSplinePoint3Interpolator::CreateObject()
{
    AutoMemContext context(kBSplinePoint3Interpolator);
    NiBSplinePoint3Interpolator* object = new NiBSplinePoint3Interpolator;
    return object;
}
}   // namespace ns_NiBSplinePoint3Interpolator_CreateObject

// @f4 0x141c38f00  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.cpp:27
namespace ns_NiBSplinePoint3Interpolator_ctor_NiBSplineData {
class NiBSplineBasisData;
class NiBSplineData;
extern void* NiBSplinePoint3Interpolator_vftable[]; // ??_7NiBSplinePoint3Interpolator@@6B@

struct NiBSplinePoint3Interpolator;
void NiBSplineInterpolator_ctor(NiBSplinePoint3Interpolator* object, void* data, void* basis); // base constructor

// src: RTTI
struct NiBSplinePoint3Interpolator
{
    NiBSplinePoint3Interpolator* NiBSplinePoint3Interpolator_ctor_NiBSplineData(NiBSplineData* data, uint32_t handle, NiBSplineBasisData* basis); // constructor

    void**   vtable; // 0x00
    uint8_t  m_uiRefCount[0x28];
#pragma pack(push, 4)
    struct Cache
    {
        void Clear()
        {
            unk00 = NULL;
            m_uiRefCount = 0;
        }
        void*    unk00; // 0x30
        uint32_t m_uiRefCount; // 0x38
    } cache;
#pragma pack(pop)
    uint32_t handle; // 0x3c
};

NiBSplinePoint3Interpolator* NiBSplinePoint3Interpolator::NiBSplinePoint3Interpolator_ctor_NiBSplineData(NiBSplineData* pkData, uint32_t kPoint3CPHandle, NiBSplineBasisData* pkBasisData)
{
    NiBSplineInterpolator_ctor(this, pkData, pkBasisData);
    vtable = NiBSplinePoint3Interpolator_vftable;
    cache.Clear();
    handle = kPoint3CPHandle;
    return this;
}
}   // namespace ns_NiBSplinePoint3Interpolator_ctor_NiBSplineData

// @f4 0x141c38f50  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.cpp:34
namespace ns_NiBSplinePoint3Interpolator_ctor_NiPoint3 {
struct NiBSplinePoint3Interpolator;
struct NiPoint3;

struct NiBSplinePoint3Interpolator
{
	void** pVtable;
	char pad08[0x28];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
};

struct NiPoint3
{
	unsigned int x;
	unsigned int y;
	unsigned int z;
};

extern void* NiBSplinePoint3Interpolator_vftable[];
void NiBSplineInterpolator_ctor(NiBSplinePoint3Interpolator*, unsigned int, unsigned int);

NiBSplinePoint3Interpolator* NiBSplinePoint3Interpolator_ctor_NiPoint3(NiBSplinePoint3Interpolator* apThis, const NiPoint3& kPoseValue)
{
	NiBSplineInterpolator_ctor(apThis, 0, 0);
	apThis->pVtable = NiBSplinePoint3Interpolator_vftable;
	apThis->u30 = kPoseValue.x;
	apThis->u34 = kPoseValue.y;
	apThis->u38 = kPoseValue.z;
	apThis->u3c = 0xffff;
	return apThis;
}
}   // namespace ns_NiBSplinePoint3Interpolator_ctor_NiPoint3

// @f4 0x141c39080  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.cpp:38
class NiBSplineCompPoint3Interpolator;

bool NiBSplinePoint3Interpolator_IsPoint3ValueSupported(const NiBSplineCompPoint3Interpolator*)
{
    return true;
}

// @f4 0x141c39090  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.cpp:107
struct Vec3 { float x, y, z; };

class Refd
{
public:
    virtual void Dummy() {}
    virtual void Destroy() {}

    volatile long refCount;
};

struct Holder
{
    char pad[0x20];
    Refd* object;
    uint64_t pad2;
    Vec3 pos;
    uint32_t index;

    void NiBSplinePoint3Interpolator_SetPoseValue(const Vec3* p);
};

void Holder::NiBSplinePoint3Interpolator_SetPoseValue(const Vec3* p)
{
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
    Refd* o = object;
    if (o) {
        index = 0xffff;
        object = 0;
        if (_InterlockedDecrement((long*)&o->refCount) == 0)
            o->Destroy();
    }
}

// @f4 0x141c390e0  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.cpp:43
class NiBSplineCompPoint3Interpolator;

unsigned int NiBSplinePoint3Interpolator_GetChannelCount(const NiBSplineCompPoint3Interpolator*)
{
    return 1u;
}

// @f4 0x141c390f0  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.cpp:90
namespace ns_NiBSplinePoint3Interpolator_GetDimension {
class NiBSplinePoint3Interpolator;
// Channel numbers of NiBSplineCompPoint3Interpolator.
enum BSplineCompPoint3InterpolatorChannel { POINT3_CHANNEL };

// NiBSplinePoint3Interpolator_GetDimension: NiBSplineCompPoint3Interpolator, virtual function slot 62; returns 3 for the first channel and 0 for any other.  src: RTTI (class and slot), placeholder name
uint32_t NiBSplinePoint3Interpolator_GetDimension(const NiBSplinePoint3Interpolator* self, uint16_t usChannel)
{
    if (POINT3_CHANNEL == usChannel)
        return 3;
    return 0;
}
}   // namespace ns_NiBSplinePoint3Interpolator_GetDimension

// @f4 0x141c39110  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.cpp:99
namespace ns_NiBSplinePoint3Interpolator_GetDegree {
class NiBSplinePoint3Interpolator;
// Channel numbers of NiBSplineCompPoint3Interpolator.
enum BSplineCompPoint3InterpolatorChannel { POINT3_CHANNEL };

// NiBSplinePoint3Interpolator_GetDegree: NiBSplineCompPoint3Interpolator, virtual function slot 63; returns 3 for the first channel and 0 for any other.  src: RTTI (class and slot), placeholder name
uint32_t NiBSplinePoint3Interpolator_GetDegree(const NiBSplinePoint3Interpolator* self, uint16_t usChannel)
{
    if (POINT3_CHANNEL == usChannel)
        return 3;
    return 0;
}
}   // namespace ns_NiBSplinePoint3Interpolator_GetDegree

// @f4 0x141c39130  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.cpp:77
namespace ns_NiBSplinePoint3Interpolator_GetChannelPosed {
struct NiBSplinePoint3Interpolator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual int unknown1e8(uint32_t value);
};

bool NiBSplinePoint3Interpolator_GetChannelPosed(NiBSplinePoint3Interpolator* object, uint16_t usChannel)
{
    uint16_t expectedIndex = 0;
    if (expectedIndex == usChannel)
        return object->unknown1e8(expectedIndex) == expectedIndex;
    return false;
}
}   // namespace ns_NiBSplinePoint3Interpolator_GetChannelPosed

// @f4 0x141c39170  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.cpp:116
namespace ns_NiBSplinePoint3Interpolator_GetControlHandle {
// The data handle of a channel: the handle for channel 0, the only one; 0xFFFF (none) for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplinePoint3Interpolator); Handle as nif.xml (NifTools) names it
class NiBSplinePoint3Interpolator
{
public:
    virtual ~NiBSplinePoint3Interpolator();
    uint32_t GetControlHandle(uint16_t channel) const;

    unsigned char unknown008[0x34];
    uint32_t handle;    // 03C
};

uint32_t NiBSplinePoint3Interpolator::GetControlHandle(uint16_t usChannel) const
{
    if (usChannel != 0)
        return 0xFFFF;
    return handle;
}
}   // namespace ns_NiBSplinePoint3Interpolator_GetControlHandle

// @f4 0x141c39190  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.cpp:129
// Sets the data handle of a channel; only channel 0 has one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplinePoint3Interpolator); Handle as nif.xml (NifTools) names it
class NiBSplinePoint3Interpolator
{
public:
    virtual ~NiBSplinePoint3Interpolator();
    void SetControlHandle(uint32_t newHandle, uint16_t channel);

    unsigned char unknown008[0x34];
    uint32_t handle;    // 03C
};

void NiBSplinePoint3Interpolator::SetControlHandle(uint32_t newHandle, uint16_t channel)
{
    if (channel == 0)
        handle = newHandle;
}

// @f4 0x141c391b0  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.cpp:159
void NiBSplinePoint3Interpolator_CreateObject();

void CreateNS_NiBSplinePoint3Interpolator_Create(void)
{
    NiBSplinePoint3Interpolator_CreateObject();
    return;
}

// @f4 0x141c391c0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBSplineInterpolator_dtor(void*, int);

void* NiBSplinePoint3Interpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c39220  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.h:27
namespace ns_NiBSplinePoint3Interpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBSplinePoint3Interpolator_ms_RTTI;

class NiBSplinePoint3Interpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplinePoint3Interpolator::GetRTTI() const
{
    return &NiBSplinePoint3Interpolator_ms_RTTI;
}
}   // namespace ns_NiBSplinePoint3Interpolator_GetRTTI

// @f4 0x141c39230  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.h:66
void NiInterpolator_Update();

void NiBSplinePoint3Interpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}

// @f4 0x141c39240  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.h:67
void NiInterpolator_Update_NiColorA();

void NiBSplinePoint3Interpolator_Update_NiColorA(void)
{
    NiInterpolator_Update_NiColorA();
    return;
}

// @f4 0x141c39250  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.h:65
void NiInterpolator_Update_NiQuatTransform();

void NiBSplinePoint3Interpolator_Update_NiQuatTransform(void)
{
    NiInterpolator_Update_NiQuatTransform();
    return;
}

// @f4 0x141c39260  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.h:68
void NiInterpolator_Update_NiQuaternion();

void NiBSplinePoint3Interpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x141c39270  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.h:64
void NiInterpolator_Update_bool();

void NiBSplinePoint3Interpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
    return;
}

// @f4 0x142af1720  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplinePoint3Interpolator_ms_RTTI;
extern TypeInfo NiBSplineInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplinePoint3Interpolator type by name.  src: STRING "NiBSplinePoint3Interpolator"
void init_NiBSplinePoint3Interpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplinePoint3Interpolator_ms_RTTI, "NiBSplinePoint3Interpolator", &NiBSplineInterpolator_ms_RTTI);
}
