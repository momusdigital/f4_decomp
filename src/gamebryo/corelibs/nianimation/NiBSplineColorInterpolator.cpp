// Functions of gamebryo/corelibs/nianimation/NiBSplineColorInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include <float.h>
#include "NiObject.h"
#include "shared/NiBinaryStream.h"
#include "BSFixedString.h"
#include "shared/NiColorA.h"
#include "types/NiBSplineBasisData.h"

// @f4 0x141c36410  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.cpp:147
namespace ns_NiBSplineColorInterpolator_CopyMembers {
struct NiBSplineColorInterpolator;
struct Arg1;

struct NiBSplineColorInterpolator
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int m_kColorACPHandle;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
};

void NiBSplineInterpolator_CopyMembers();

void NiBSplineColorInterpolator::CopyMembers(Arg1* pkDest)
{
	NiBSplineInterpolator_CopyMembers();
	pkDest->u30 = u30;
	pkDest->u34 = u34;
	pkDest->u38 = u38;
	pkDest->u3c = u3c;
	unsigned int u402 = m_kColorACPHandle;
	pkDest->u40 = u402;
}
}   // namespace ns_NiBSplineColorInterpolator_CopyMembers

// @f4 0x141c36460  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.cpp:162
namespace ns_NiBSplineColorInterpolator_LoadBinary {
// Reads a B-spline color interpolator: its base data, its constant color, then its color channel's handle.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).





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

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiBSplineInterpolator)
class NiBSplineInterpolator : public NiObject
{
public:
    void LoadBinary(NiStream& stream);   // NiBSplineInterpolator::LoadBinary, the base class's own
};

// Layout after CommonLibF4 NiColor.h.
class NiColorA
{
public:
    void LoadBinary(NiStream& stream);   // reads the color

    float r;
    float g;
    float b;
    float a;
};

// src: RTTI (NiBSplineColorInterpolator); its two fields as the NIF format names them (NifTools nif.xml).
class NiBSplineColorInterpolator : public NiBSplineInterpolator
{
public:
    void NiBSplineColorInterpolator_LoadBinary(NiStream& stream);

    unsigned char unknown010[0x20];
    NiColorA value;
    uint32_t handle;
};

void NiBSplineColorInterpolator::NiBSplineColorInterpolator_LoadBinary(NiStream& kStream)
{
    NiBSplineInterpolator::LoadBinary(kStream);
    value.LoadBinary(kStream);
    kStream.istr->Read(&handle, sizeof(handle));
}
}   // namespace ns_NiBSplineColorInterpolator_LoadBinary

// @f4 0x141c364b0  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.cpp:170
void NiBSplineInterpolator_LinkObject();

void NiBSplineColorInterpolator_LinkObject(void)
{
    NiBSplineInterpolator_LinkObject();
    return;
}

// @f4 0x141c364c0  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.cpp:175
unsigned char NiBSplineInterpolator_RegisterStreamables();

bool NiBSplineColorInterpolator_RegisterStreamables()
{
    unsigned char result = NiBSplineInterpolator_RegisterStreamables();
    return result != 0;
}

// @f4 0x141c364e0  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.cpp:184
namespace ns_NiBSplineColorInterpolator_SaveBinary {
// Writes a B-spline color interpolator: its base data, its constant color, then its color channel's handle.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).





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

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiBSplineInterpolator)
class NiBSplineInterpolator : public NiObject
{
public:
    void SaveBinary(NiStream& stream);   // NiBSplineInterpolator::SaveBinary, the base class's own
};

// Layout after CommonLibF4 NiColor.h.
class NiColorA
{
public:
    void SaveBinary(NiStream& stream);   // writes the color

    float r;
    float g;
    float b;
    float a;
};

// src: RTTI (NiBSplineColorInterpolator); its two fields as the NIF format names them (NifTools nif.xml).
class NiBSplineColorInterpolator : public NiBSplineInterpolator
{
public:
    void NiBSplineColorInterpolator_SaveBinary(NiStream& stream);

    unsigned char unknown010[0x20];
    NiColorA value;
    uint32_t handle;
};

void NiBSplineColorInterpolator::NiBSplineColorInterpolator_SaveBinary(NiStream& kStream)
{
    NiBSplineInterpolator::SaveBinary(kStream);
    value.SaveBinary(kStream);
    kStream.ostr->Write(&handle, sizeof(handle));
}
}   // namespace ns_NiBSplineColorInterpolator_SaveBinary

// @f4 0x141c36660  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.cpp:27
extern uint8_t NiBSplineColorInterpolator_vftable[];
void NiBSplineInterpolator_ctor(uint64_t, uint64_t, uint64_t);

uint64_t *
NiBSplineColorInterpolator_ctor_NiBSplineData(uint64_t *self,uint64_t pkData,uint32_t kColorACPHandle,uint64_t pkBasisData)

{
  NiBSplineInterpolator_ctor((uint64_t)(self),(uint64_t)(pkData),(uint64_t)(pkBasisData));
  *self = (uint64_t)NiBSplineColorInterpolator_vftable;
  self[6] = 0;
  self[7] = 0;
  *(uint32_t *)(self + 8) = kColorACPHandle;
  return self;
}

// @f4 0x141c366b0  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.cpp:34
namespace ns_NiBSplineColorInterpolator_ctor_NiColorA {
// Constructor of NiBSplineColorInterpolator from a default color: no spline data or basis yet, the default value
// copied, and the control-point handle invalid.  src: RTTI (class and vtable name)


class __declspec(novtable) NiBSplineInterpolator
{
public:
	// The NiBSplineInterpolator constructor (data, basis data), by placeholder.
	NiBSplineInterpolator(void* a_data, void* a_basisData) { NiBSplineInterpolator_ctor(a_data, a_basisData); }

	virtual void Unk00();

	void NiBSplineInterpolator_ctor(void* a_data, void* a_basisData);

	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t m_spData_m_pObject;  // 20
	uint64_t m_spBasisData_m_pObject;  // 28
};

class NiBSplineColorInterpolator : public NiBSplineInterpolator  // src: RTTI
{
public:
	NiBSplineColorInterpolator(const NiColorA& a_defaultValue);

	virtual void Unk00();

	NiColorA defaultValue;     // 30
	uint32_t colorCPHandle;    // 40
};

NiBSplineColorInterpolator::NiBSplineColorInterpolator(const NiColorA& kPoseValue) :
	NiBSplineInterpolator(0, 0),
	defaultValue(kPoseValue),
	colorCPHandle(0xFFFF)
{
}
}   // namespace ns_NiBSplineColorInterpolator_ctor_NiColorA

// @f4 0x141c36800  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.cpp:38
class NiBSplineColorInterpolator;

bool NiBSplineColorInterpolator_IsColorAValueSupported(const NiBSplineColorInterpolator*)
{
    return true;
}

// @f4 0x141c36810  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.cpp:108
namespace ns_NiBSplineColorInterpolator_SetPoseValue {
// Reference-counted object: the count at +0x08, DeleteThis in vtable slot 1.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

// Four 32-bit values copied as a block.
struct NiColorA {
    float left;
    float right;
    float top;
    float bottom;
};

// Stand-in: a cached object at +0x20, a rectangle at +0x30 and an index at +0x40.
struct NiBSplineColorInterpolator {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    NiRefObject* m_spData;
    NiBSplineBasisData* m_spBasisData;
    NiColorA m_kColorAValue;
    uint32_t m_kColorACPHandle;

    void NiBSplineColorInterpolator_SetPoseValue(const NiColorA& value);
};

void NiBSplineColorInterpolator::NiBSplineColorInterpolator_SetPoseValue(const NiColorA& rkPoseValue)
{
    m_kColorAValue.left = rkPoseValue.left;
    m_kColorAValue.right = rkPoseValue.right;
    m_kColorAValue.top = rkPoseValue.top;
    m_kColorAValue.bottom = rkPoseValue.bottom;
    NiRefObject* current = m_spData;
    if (current) {
        m_kColorACPHandle = 0xFFFF;
        m_spData = 0;
        if (_InterlockedDecrement(&current->refCount) == 0)
            current->DeleteThis();
    }
}
}   // namespace ns_NiBSplineColorInterpolator_SetPoseValue

// @f4 0x141c36860  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.cpp:43
class NiBSplineColorInterpolator;

unsigned int NiBSplineColorInterpolator_GetChannelCount(const NiBSplineColorInterpolator*)
{
    return 1u;
}

// @f4 0x141c36870  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.cpp:91
namespace ns_NiBSplineColorInterpolator_GetDimension {
// The number of values in a key on a channel: 4 for channel 0, the only one; 0 for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineColorInterpolator)
class NiBSplineColorInterpolator
{
public:
    virtual ~NiBSplineColorInterpolator();
    uint32_t GetDimension(uint16_t channel) const;
};

uint32_t NiBSplineColorInterpolator::GetDimension(uint16_t usChannel) const
{
    if (0 == usChannel)
        return 4;
    return 0;
}
}   // namespace ns_NiBSplineColorInterpolator_GetDimension

// @f4 0x141c36890  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.cpp:100
namespace ns_NiBSplineColorInterpolator_GetDegree {
// The curve degree on a channel: cubic (3) for channel 0, the only one; 0 for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineColorInterpolator)
class NiBSplineColorInterpolator
{
public:
    virtual ~NiBSplineColorInterpolator();
    uint32_t GetDegree(uint16_t channel) const;
};

uint32_t NiBSplineColorInterpolator::GetDegree(uint16_t usChannel) const
{
    if (0 == usChannel)
        return 3;
    return 0;
}
}   // namespace ns_NiBSplineColorInterpolator_GetDegree

// @f4 0x141c368b0  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.cpp:78
// The check slot at 0x1e8.  src: reasoned name
struct CheckVTable {
    void* unknown[0x3d];
    int32_t (*Test)(void* self, uint32_t value);  // 0x1e8
};

// The object carrying the check table.  src: reasoned name
struct CheckObject {
    CheckVTable* vtable;  // 0x00
};

// Tells whether the object reports no match for the zero id.
// src: reasoned name
bool CheckObject_IsEmpty(CheckObject* self, uint16_t id)
{
    for (uint16_t zero = 0; zero == id; ++zero)
        return self->vtable->Test(self, 0) == 0;

    return false;
}

// @f4 0x141c368f0  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.cpp:117
namespace ns_NiBSplineColorInterpolator_GetControlHandle {
// The data handle of a channel: the handle for channel 0, the only one; 0xFFFF (none) for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineColorInterpolator); the handle is named in our own words, as nif.xml names the same field of the float and point3 B-spline
// interpolators
class NiBSplineColorInterpolator
{
public:
    virtual ~NiBSplineColorInterpolator();
    uint32_t GetControlHandle(uint16_t channel) const;

    unsigned char unknown008[0x38];
    uint32_t handle;    // 040
};

uint32_t NiBSplineColorInterpolator::GetControlHandle(uint16_t usChannel) const
{
    if (usChannel != 0)
        return 0xFFFF;
    return handle;
}
}   // namespace ns_NiBSplineColorInterpolator_GetControlHandle

// @f4 0x141c36910  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.cpp:129
namespace ns_NiBSplineColorInterpolator_SetControlHandle {
// Sets the data handle of a channel; only channel 0 has one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineColorInterpolator); the handle is named in our own words, as nif.xml names the same field of the float and point3 B-spline
// interpolators
class NiBSplineColorInterpolator
{
public:
    virtual ~NiBSplineColorInterpolator();
    void SetControlHandle(uint32_t newHandle, uint16_t channel);

    unsigned char unknown008[0x38];
    uint32_t handle;    // 040
};

void NiBSplineColorInterpolator::SetControlHandle(uint32_t kControlHandle, uint16_t usChannel)
{
    if (usChannel == 0)
        handle = kControlHandle;
}
}   // namespace ns_NiBSplineColorInterpolator_SetControlHandle

// @f4 0x141c36930  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.cpp:158
void NiBSplineColorInterpolator_CreateObject();

void CreateNS_NiBSplineColorInterpolator_Create(void)
{
    NiBSplineColorInterpolator_CreateObject();
    return;
}

// @f4 0x141c36940
void NiBSplineInterpolator_dtor();

void NiBSplineColorInterpolator_dtor(void)
{
    NiBSplineInterpolator_dtor();
    return;
}

// @f4 0x141c36950  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiBSplineData_operator_assign_NiBSplineColorInterpolator(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x141c369c0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBSplineInterpolator_dtor(void*, int);

void* NiBSplineColorInterpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c36a30  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.h:27
namespace ns_NiBSplineColorInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBSplineColorInterpolator_ms_RTTI;

class NiBSplineColorInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineColorInterpolator::GetRTTI() const
{
    return &NiBSplineColorInterpolator_ms_RTTI;
}
}   // namespace ns_NiBSplineColorInterpolator_GetRTTI

// @f4 0x141c36a40  gamebryo/corelibs/nimain/nismartpointer.h:82
// NiPointer_NiBSplineData_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class NiBSplineData {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiBSplineData_Release(NiBSplineData* a_object);
};

void Object::NiPointer_NiBSplineData_Release(NiBSplineData* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->DeleteThis();
    }
}

// @f4 0x141c36a60  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.h:65
void NiInterpolator_Update();

void NiBSplineColorInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}

// @f4 0x141c36a70  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.h:66
void NiInterpolator_Update_NiPoint3();

void NiBSplineColorInterpolator_Update_NiPoint3(void)
{
    NiInterpolator_Update_NiPoint3();
    return;
}

// @f4 0x141c36a80  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.h:67
void NiInterpolator_Update_NiQuatTransform();

void NiBSplineColorInterpolator_Update_NiQuatTransform(void)
{
    NiInterpolator_Update_NiQuatTransform();
    return;
}

// @f4 0x141c36a90  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.h:68
void NiInterpolator_Update_NiQuaternion();

void NiBSplineColorInterpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x141c36aa0  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.h:64
void NiInterpolator_Update_bool();

void NiBSplineColorInterpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
    return;
}

// @f4 0x142af1610  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineColorInterpolator_ms_RTTI;
extern TypeInfo NiBSplineInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineColorInterpolator type by name.  src: STRING "NiBSplineColorInterpolator"
void init_NiBSplineColorInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineColorInterpolator_ms_RTTI, "NiBSplineColorInterpolator", &NiBSplineInterpolator_ms_RTTI);
}
