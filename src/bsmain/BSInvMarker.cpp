// Functions of bsmain/BSInvMarker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <string.h>
#include "Setting.h"
#include <stdlib.h>
#include <intrin.h>
#include "BSTArray.h"
#include "types/InvMarkerData.h"
#include "types/BSInvMarker.h"

// @f4 0x141cfc620  bsmain/BSInvMarker.cpp:180

// src: PC_PDB_2019 0x141cfc620
uint16_t InvMarkerData::ClampRotation(float radians)
{
    const float fullTurn = 6.2831853071795864769f;
    while (!(radians >= 0.0f))
        radians += fullTurn;
    while (radians >= fullTurn)
        radians -= fullTurn;
    return static_cast<uint16_t>(radians * 1000.0f);
}

// @f4 0x141cfc660  bsmain/BSInvMarker.cpp:203
// A game object that caches an angle as a 16-bit milliradian count.
struct AngleStorage {
    uint32_t reserved;
    int16_t angle;  // offset 4
    void InvMarkerData_SetXRot(float radians);
};

void AngleStorage::InvMarkerData_SetXRot(float radians) {
    const float kFullTurn = 6.283185307179586f;  // 2*pi
    const float kUnitsPerRadian = 1000.0f;
    while (!(radians >= 0.0f))
        radians += kFullTurn;
    while (radians >= kFullTurn)
        radians -= kFullTurn;
    angle = static_cast<int16_t>(static_cast<int64_t>(radians * kUnitsPerRadian));
}

// @f4 0x141cfc6b0  bsmain/BSInvMarker.cpp:213
extern float NI_TWO_PI_BSInvMarker; // two pi


// InvMarkerData::SetYRot  // src: PDB 1.10.155
void InvMarkerData::SetYRot(float afRot)
{
    const float twoPi = NI_TWO_PI_BSInvMarker;
    while (!(afRot >= 0.0f))
        afRot += twoPi;
    while (afRot >= twoPi)
        afRot -= twoPi;
    usYRot = (uint16_t)(afRot * 1000.0f);
}

// @f4 0x141cfc700  bsmain/BSInvMarker.cpp:223
namespace ns_InvMarkerData_SetZRot {
class InvMarkerData {
    float zoom;
    uint16_t rotationX;
    uint16_t rotationY;
    uint16_t rotationZ;

    uint16_t ClampRotation(float afRot)
    {
        const float fullTurn = 6.2831853071795864769f;
        while (!(afRot >= 0.0f))
            afRot += fullTurn;
        while (afRot >= fullTurn)
            afRot -= fullTurn;
        return static_cast<uint16_t>(afRot * 1000.0f);
    }

public:
    void SetZRot(float radians);
};

// src: PC_PDB_2019 0x141cfc700
void InvMarkerData::SetZRot(float afRot)
{
    rotationZ = ClampRotation(afRot);
}
}   // namespace ns_InvMarkerData_SetZRot

// @f4 0x141cfc750  bsmain/BSInvMarker.cpp:232
// Stores a float value through the destination pointer.
void InvMarkerData_SetScale(float* dst, float value)
{
    *dst = value;
}

// @f4 0x141cfc760  bsmain/BSInvMarker.cpp:241
namespace ns_InvMarkerData_LoadBinary {
class NiBinaryStream
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Write(const void* data, uint32_t size);

    uint64_t m_uiAbsoluteCurrentPos;      // 0x08
};

struct NiStream
{
    char pad[0x398];
    NiBinaryStream* m_pkIstr;   // 0x398
};

struct InvMarkerData
{
    uint32_t fScale;     // 0x00
    uint16_t usXRot;     // 0x04
    uint16_t usYRot;     // 0x06
    uint16_t usZRot;     // 0x08
    void LoadBinary(NiStream& context);
};

void InvMarkerData::LoadBinary(NiStream& arStream)
{
    NiBinaryStream* s = arStream.m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Write(&usXRot, 2);
    s = arStream.m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Write(&usYRot, 2);
    s = arStream.m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Write(&usZRot, 2);
    s = arStream.m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Write(&fScale, 4);
}
}   // namespace ns_InvMarkerData_LoadBinary

// @f4 0x141cfc810  bsmain/BSInvMarker.cpp:254
namespace ns_InvMarkerData_SaveBinary {
// Binary input stream; Read returns the number of bytes read.
class NiBinaryStream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual size_t Read(void* buffer, size_t size);   // 0x30

    uint64_t m_uiAbsoluteCurrentPos;                                // 0x08
};

struct NiStream
{
    char pad000[0x3A0];
    NiBinaryStream* m_pkOstr;                     // 0x3A0

    template <class T>
    void LoadBinary(T& value)
    {
        NiBinaryStream* stream = m_pkOstr;
        stream->m_uiAbsoluteCurrentPos += stream->Read(&value, sizeof(T));
    }
};

struct InvMarkerData
{
    uint32_t fScale;      // 0x00
    uint16_t usXRot;      // 0x04
    uint16_t usYRot;     // 0x06
    uint16_t usZRot;      // 0x08
    void SaveBinary(NiStream& stream);
};

// Loads the record's fields from the stream (the three shorts first, then the value).
void InvMarkerData::SaveBinary(NiStream& arStream)
{
    arStream.LoadBinary(usXRot);
    arStream.LoadBinary(usYRot);
    arStream.LoadBinary(usZRot);
    arStream.LoadBinary(fScale);
}
}   // namespace ns_InvMarkerData_SaveBinary

// @f4 0x141cfc8c0  bsmain/BSInvMarker.cpp:52
namespace ns_BSInvMarker_CreateClone {
class BSInvMarker;

BSInvMarker* BSInvMarker_CreateClone(BSInvMarker* self)
{
    return self;
}
}   // namespace ns_BSInvMarker_CreateClone

// @f4 0x141cfc8d0  bsmain/BSInvMarker.cpp:61
namespace ns_BSInvMarker_CopyMembers {
struct InvMarkerData
{
    float yaw; // +0x0
    uint16_t pitch; // +0x4
    uint16_t roll; // +0x6
    uint16_t zoom; // +0x8

    InvMarkerData(const InvMarkerData& other)
        : yaw(other.yaw), pitch(other.pitch), roll(other.roll), zoom(other.zoom)
    {
    }

    InvMarkerData& operator=(const InvMarkerData& other)
    {
        yaw = other.yaw;
        pitch = other.pitch;
        roll = other.roll;
        zoom = other.zoom;
        return *this;
    }
};

void NiExtraData_CopyMembers(void) throw();

void BSInvMarker_CopyMembers(int64_t self, int64_t pDest)
{
    NiExtraData_CopyMembers();
    InvMarkerData data = *(InvMarkerData*)(self + 0x18);
    *(InvMarkerData*)(pDest + 0x18) = data;
}
}   // namespace ns_BSInvMarker_CopyMembers

// @f4 0x141cfc920  bsmain/BSInvMarker.cpp:75
namespace ns_BSInvMarker_LoadBinary {
// Byte source the stream reads from: slot 5 reads a block, position at 0x08.
class NiBinaryStream {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(void* buffer, uint64_t size);

    uint64_t m_uiAbsoluteCurrentPos;
};

class NiStream {
public:
    uint64_t unk000[115];
    NiBinaryStream* m_pkIstr;     // 0x398
};

static inline void ReadBytes(NiStream* stream, void* buffer, uint64_t size)
{
    NiBinaryStream* r = stream->m_pkIstr;
    r->m_uiAbsoluteCurrentPos += r->DoRead(buffer, size);
}

struct BSInvMarker {
    uint8_t unk00[0x18];
    float Mark_fScale;
    uint16_t Mark_usXRot;
    uint16_t Mark_usYRot;
    uint16_t Mark_usZRot;
};

extern float real_3f800000;

struct Payload {
    float value;
    uint16_t first;
    uint16_t second;
    uint16_t third;

    Payload() : value(real_3f800000), first(0), second(0), third(0) {}
};

void NiExtraData_LoadBinary(BSInvMarker* self, NiStream* stream);

void BSInvMarker_LoadBinary(BSInvMarker* self, NiStream& arStream)
{
    NiExtraData_LoadBinary(self, &arStream);
    Payload loadMark;
    ReadBytes(&arStream, &loadMark.first, 2);
    ReadBytes(&arStream, &loadMark.second, 2);
    ReadBytes(&arStream, &loadMark.third, 2);
    ReadBytes(&arStream, &loadMark.value, 4);
    self->Mark_fScale = loadMark.value;
    self->Mark_usXRot = loadMark.first;
    self->Mark_usYRot = loadMark.second;
    self->Mark_usZRot = loadMark.third;
}
}   // namespace ns_BSInvMarker_LoadBinary

// @f4 0x141cfca10  bsmain/BSInvMarker.cpp:88
void NiExtraData_LinkObject();

void BSInvMarker_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}

// @f4 0x141cfca20  bsmain/BSInvMarker.cpp:100
void NiExtraData_RegisterStreamables();

void BSInvMarker_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}

// @f4 0x141cfca30  bsmain/BSInvMarker.cpp:109
namespace ns_BSInvMarker_SaveBinary {
struct Arg;


// An object with a member at +0x18.  src: reasoned name
struct BSInvMarker {
    char unknown000[0x18];
    InvMarkerData Mark;

    void BSInvMarker_SaveBinary(Arg* arg);
};

void NiExtraData_SaveBinary(BSInvMarker* owner, Arg* arg);
void InvMarkerData_SaveBinary(InvMarkerData* member, Arg* arg);

// Lets the object and then its member handle the argument.
void BSInvMarker::BSInvMarker_SaveBinary(Arg* arStream)
{
    NiExtraData_SaveBinary(this, arStream);
    InvMarkerData_SaveBinary(&Mark, arStream);
}
}   // namespace ns_BSInvMarker_SaveBinary

// @f4 0x141cfca70  bsmain/BSInvMarker.cpp:121
void NiExtraData_IsEqual();

void BSInvMarker_IsEqual(void)
{
    NiExtraData_IsEqual();
    return;
}

// @f4 0x141cfca80  bsmain/BSInvMarker.cpp:134
namespace ns_BSInvMarker_CreateObject {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
extern uint8_t atexit_BSFixedString_QEmptyString_empty_address;
extern uint8_t BSInvMarker_TagS;

void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

struct Marker
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
};

void NiExtraData_ctor(Marker* marker);
extern const void* const BSInvMarker_vftable[];
void NiExtraData_SetName(Marker* marker, const void* arg);

struct Object
{
    const char* value;
};

extern Object BSFixedString_QEmptyString_empty;
void BSFixedString_ctor_char(Object* str, const char* value);
void atexit_atonexit(const void* obj);

Marker* BSInvMarker_CreateObject()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    Marker* marker = (Marker*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, 0);
    if (marker)
    {
        NiExtraData_ctor(marker);
        marker->vtable = BSInvMarker_vftable;
        marker->unk20 = 0;
        marker->unk18 = 0x3f800000;
        NiExtraData_SetName(marker, &BSInvMarker_TagS);
    }
    else
    {
        marker = 0;
    }

    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty_address);
    }

    NiExtraData_SetName(marker, &BSFixedString_QEmptyString_empty);
    return marker;
}
}   // namespace ns_BSInvMarker_CreateObject

// @f4 0x141cfcb50  bsmain/BSInvMarker.cpp:34
namespace ns_BSInvMarker_ctor {
struct BSInvMarker;

struct BSInvMarker
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned short Mark_usZRot;
};

extern char BSInvMarker_TagS[];
extern void* BSInvMarker_vftable[];
void NiExtraData_ctor();
void NiExtraData_SetName(BSInvMarker*, void*);

BSInvMarker* BSInvMarker_ctor(BSInvMarker* apThis)
{
	NiExtraData_ctor();
	apThis->pVtable = BSInvMarker_vftable;
	apThis->u18 = 0x3f800000;
	apThis->Mark_usZRot = 0;
	NiExtraData_SetName(apThis, BSInvMarker_TagS);
	return apThis;
}
}   // namespace ns_BSInvMarker_ctor

// @f4 0x141cfcbe0  bsmain/BSInvMarker.cpp:141
namespace ns_CreateNS_BSInvMarker_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSInvMarker_CreateObject();

void CreateNS_BSInvMarker_Create(void)
{
    BSInvMarker_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSInvMarker_Create

// @f4 0x141cfcc60
namespace ns_BSInvMarker_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiExtraData_dtor(void* object);

// src: RTTI (BSInvMarker, vtable slot 0 is its scalar deleting destructor)
class BSInvMarker
{
public:
	virtual ~BSInvMarker() { NiExtraData_dtor(this); }

	void* BSInvMarker_scalar_deleting_dtor(unsigned int flags);
};

void* BSInvMarker::BSInvMarker_scalar_deleting_dtor(unsigned int flags)
{
	this->BSInvMarker::~BSInvMarker();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSInvMarker_scalar_deleting_dtor

// @f4 0x141cfccc0  bsmain/BSInvMarker.h:96

class NiRTTI;

extern const NiRTTI BSInvMarker_ms_RTTI;

// src: RTTI identifies the receiver of BSInvMarker_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI*BSInvMarker::GetRTTI() const
{
    return &BSInvMarker_ms_RTTI;
}


// @f4 0x141cfccd0  bsmain/BSInvMarker.h:112
namespace ns_BSInvMarker_SetMark {
struct InvMarkerData;
struct BSInvMarker;

struct InvMarkerData
{
	unsigned int fScale;
	unsigned short usXRot;
	unsigned short usYRot;
	unsigned short usZRot;
};

struct BSInvMarker
{
	char pad00[0x18];
	unsigned int Mark_fScale;
	unsigned short Mark_usXRot;
	unsigned short Mark_usYRot;
	unsigned short Mark_usZRot;
    void SetMark(const InvMarkerData& apArg1);
};

void BSInvMarker::SetMark(const InvMarkerData& arMark)
{
	Mark_usXRot = (unsigned short)arMark.usXRot;
	Mark_usYRot = (unsigned short)arMark.usYRot;
	Mark_usZRot = (unsigned short)arMark.usZRot;
	unsigned int v0 = arMark.fScale;
	Mark_fScale = v0;
}
}   // namespace ns_BSInvMarker_SetMark

// @f4 0x141cfccf0  bsmain/BSInvMarker.h:106
namespace ns_BSInvMarker_Tag {
extern char BSInvMarker_TagS;

class BGSProcedureRangeExecState
{
public:
    const void* BSInvMarker_Tag() const;
};

const void* BGSProcedureRangeExecState::BSInvMarker_Tag() const
{
    return &BSInvMarker_TagS;
}
}   // namespace ns_BSInvMarker_Tag

// @f4 0x142af58c0  bsmain/BSInvMarker.cpp:28
class BSFixedString;

extern BSFixedString BSInvMarker_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSInvMarker_TagS();

// src: The initializer's string literal supplies the name.
void InitializeINVFixedString()
{
    BSFixedString_ctor_char(&BSInvMarker_TagS, "INV");
    atexit_atonexit(atexit_BSInvMarker_TagS);
}

// @f4 0x142af58f0  bsmain/BSInvMarker.cpp:25
namespace ns_init_BSInvMarker_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSInvMarker_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSInvMarker type by name.  src: STRING "BSInvMarker"
void init_BSInvMarker_ms_RTTI()
{
    NiRTTI_ctor(&BSInvMarker_ms_RTTI, "BSInvMarker", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSInvMarker_ms_RTTI

// @f4 0x142bfec30
namespace ns_atexit_BSInvMarker_TagS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSInvMarker_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSInvMarker_TagS() { BSFixedString_dtor(&BSInvMarker_TagS); }
}   // namespace ns_atexit_BSInvMarker_TagS
