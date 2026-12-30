// Functions of gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <xmmintrin.h>
#include <type_traits>
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "shared/Point3.h"
#include "shared/FixedString.h"
#include "types/NiPoint3Interpolator.h"
#include "types/NiInterpolator.h"
#include "types/NiRTTI.h"

// @f4 0x141c3aac0  gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller.cpp:152
extern "C" {
    void NiExtraDataController_CopyMembers(void* param_rcx, void* param_rdx);
}

struct UnkObject {
    uint8_t unk00[0x60];
    uint32_t unk60;
};

void NiFloatsExtraDataPoint3Controller_CopyMembers(UnkObject* self, UnkObject* target) {
    NiExtraDataController_CopyMembers(self, target);
    uint32_t val = self->unk60;
    target->unk60 = val;
}

// @f4 0x141c3aaf0  gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller.cpp:165
namespace ns_NiFloatsExtraDataPoint3Controller_LoadBinary {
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

// A record with a 4-byte field at +0x60.  src: reasoned name
struct NiFloatsExtraDataPoint3Controller {
    char unknown000[0x60];
    uint32_t m_iFloatsExtraDataIndex;

    void NiFloatsExtraDataPoint3Controller_LoadBinary(NiStream& file);
};

void NiExtraDataController_LoadBinary(NiFloatsExtraDataPoint3Controller* record, NiStream* file);

// Reads the field from the file after the shared setup.
void NiFloatsExtraDataPoint3Controller::NiFloatsExtraDataPoint3Controller_LoadBinary(NiStream& kStream)
{
    NiExtraDataController_LoadBinary(this, &kStream);
    NiBinaryStream* s = kStream.m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&m_iFloatsExtraDataIndex, 4);
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_LoadBinary

// @f4 0x141c3ab40  gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller.cpp:172
void NiExtraDataController_LinkObject();

void NiFloatsExtraDataPoint3Controller_LinkObject(void)
{
    NiExtraDataController_LinkObject();
    return;
}

// @f4 0x141c3ab50  gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller.cpp:177
void NiExtraDataController_RegisterStreamables();

void NiFloatsExtraDataPoint3Controller_RegisterStreamables(void)
{
    NiExtraDataController_RegisterStreamables();
    return;
}

// @f4 0x141c3ab60  gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller.cpp:182
namespace ns_NiFloatsExtraDataPoint3Controller_SaveBinary {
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

// A record with a 4-byte field at +0x60.  src: reasoned name
struct NiFloatsExtraDataPoint3Controller {
    char unknown000[0x60];
    uint32_t m_iFloatsExtraDataIndex;

    void NiFloatsExtraDataPoint3Controller_SaveBinary(NiStream& file);
};

void NiExtraDataController_SaveBinary(NiFloatsExtraDataPoint3Controller* record, NiStream* file);

// Reads the field from the file after the shared setup.
void NiFloatsExtraDataPoint3Controller::NiFloatsExtraDataPoint3Controller_SaveBinary(NiStream& kStream)
{
    NiExtraDataController_SaveBinary(this, &kStream);
    NiBinaryStream* s = kStream.m_pkOstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&m_iFloatsExtraDataIndex, 4);
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_SaveBinary

// @f4 0x141c3abb0  gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller.cpp:189
struct ComparedRecord;
bool NiExtraDataController_IsEqual(const ComparedRecord* a_left, const ComparedRecord* a_right);

// A record compared field by field: the base comparison, then the value at +0x60.
struct ComparedRecord
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
	void* m_unk38;
	void* m_unk40;
	void* m_unk48;
	void* m_unk50;
	void* m_unk58;
	int m_unk60;

	unsigned char NiFloatsExtraDataPoint3Controller_IsEqual(const ComparedRecord* a_other) const;
};

// Equal when the base comparison holds and the values at +0x60 are the same.
unsigned char ComparedRecord::NiFloatsExtraDataPoint3Controller_IsEqual(const ComparedRecord* a_other) const
{
	if (!NiExtraDataController_IsEqual(this, a_other))
		return false;
	return m_unk60 == a_other->m_unk60;
}

// @f4 0x141c3abf0  gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller.cpp:162
namespace ns_NiFloatsExtraDataPoint3Controller_CreateObject {

struct FloatsExtraDataController
{
    const void* dispatch;
    std::aligned_storage<0x58, 8>::type controllerState;
    int32_t extraDataIndex;
    FixedString extraDataName;
};

extern const void* const NiFloatsExtraDataPoint3Controller_vftable[];
extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void NiExtraDataController_ctor(FloatsExtraDataController* controller);
void BSFixedString_ctor(FixedString* name);

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t value)
    {
        previous = etMemContextS;
        etMemContextS = value;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

FloatsExtraDataController* NiFloatsExtraDataPoint3Controller_CreateObject()
{
    AllocationContext context;
    context.Enter(0x74);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    FloatsExtraDataController* controller = static_cast<FloatsExtraDataController*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(FloatsExtraDataController), 0, false));

    if (controller)
    {
        NiExtraDataController_ctor(controller);
        controller->dispatch = NiFloatsExtraDataPoint3Controller_vftable;
        controller->extraDataIndex = -1;
        BSFixedString_ctor(&controller->extraDataName);
        context.Leave();
        return controller;
    }
    context.Leave();
    return 0;
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_CreateObject

// @f4 0x141c3acb0  gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller.cpp:31
namespace ns_NiFloatsExtraDataPoint3Controller_ctor_BSFixedString {
struct Object;

struct Member68_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x58];
	unsigned int u60;
	char pad64[0x4];
	Member68_Object k68;
};

extern void* NiFloatsExtraDataPoint3Controller_vftable[];
void NiExtraDataController_ctor_BSFixedString();
void BSFixedString_ctor(void*);

Object* NiFloatsExtraDataPoint3Controller_ctor_BSFixedString(Object* apThis, void*, int iFloatsExtraDataIndex)
{
	NiExtraDataController_ctor_BSFixedString();
	apThis->u60 = (unsigned int)iFloatsExtraDataIndex;
	apThis->pVtable = NiFloatsExtraDataPoint3Controller_vftable;
	BSFixedString_ctor(&apThis->k68);
	return apThis;
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_ctor_BSFixedString

// @f4 0x141c3acf0  gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller.cpp:40
uint64_t BSFixedString_dtor(uint64_t);
uint64_t NiExtraDataController_dtor(uint64_t);

extern unsigned char NiFloatsExtraDataPoint3Controller_vftable[];

uint64_t NiFloatsExtraDataPoint3Controller_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 0x68) - 0x68) = reinterpret_cast<uintptr_t>(NiFloatsExtraDataPoint3Controller_vftable);
    BSFixedString_dtor((self + 0x68));
    return NiExtraDataController_dtor(self);
}

// @f4 0x141c3ad20  gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller.cpp:105
namespace ns_NiFloatsExtraDataPoint3Controller_Update {
// Slot 42 of the NiFloatsExtraDataPoint3Controller vtable (src: RTTI). The controller
// refreshes the float value it drives and writes the resulting point into a point array.

extern float NiInterpController_INVALID_TIME;

struct NiInterpolator {
    void** vtable;
};

struct PointArray {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t count;
    uint32_t unk1c;
    float* data;
};

class NiObjectNET;
struct NiFloatsExtraDataPoint3Controller {
    void* vtable;
    void* unk08;
    uint16_t m_uFlags;
    uint16_t unk12;
    uint32_t m_fFrequency;
    uint32_t m_fPhase;
    uint32_t m_fLoKeyTime;
    uint32_t m_fHiKeyTime;
    uint32_t m_fStartTime;
    float m_fLastTime;
    uint32_t m_fWeightedLastTime;
    float m_fScaledTime;
    uint32_t unk34;
    NiObjectNET* m_pkTarget;
    uint32_t unk40;
    uint32_t unk44;
    NiInterpolator* m_spInterpolator;
    uint32_t unk50;
    uint32_t unk54;
    PointArray* m_spExtraData;
    uint32_t m_iFloatsExtraDataIndex;
};

bool NiTimeController_DontDoUpdate(NiFloatsExtraDataPoint3Controller* self, float value);
bool NiFloatsExtraData_SetValue(PointArray* points, uint32_t index, float value);

typedef bool (*IsReadyFn)(NiInterpolator*);
typedef bool (*GetPointFn)(NiInterpolator*, float, void*, Point3*);

void NiFloatsExtraDataPoint3Controller_Update(NiFloatsExtraDataPoint3Controller* self, float* UpdateData)
{
    bool valueSet = (self->m_uFlags >> 5) & 1;

    if (valueSet) {
        self->m_fScaledTime = NiInterpController_INVALID_TIME;
    } else if (NiTimeController_DontDoUpdate(self, *UpdateData)) {
        if (!self->m_spInterpolator)
            return;
        if (!((IsReadyFn)self->m_spInterpolator->vtable[0x1c8 / 8])(self->m_spInterpolator))
            return;
    }

    if (!self->m_spInterpolator)
        return;

    Point3 kValue;
    if (!((GetPointFn)self->m_spInterpolator->vtable[0x150 / 8])(self->m_spInterpolator, self->m_fScaledTime, self->m_pkTarget, &kValue))
        return;

    PointArray* points = self->m_spExtraData;
    if (points) {
        NiFloatsExtraData_SetValue(points, self->m_iFloatsExtraDataIndex, kValue.x);
        NiFloatsExtraData_SetValue(points, self->m_iFloatsExtraDataIndex + 1, kValue.y);
        NiFloatsExtraData_SetValue(points, self->m_iFloatsExtraDataIndex + 2, kValue.z);
    }
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_Update

// @f4 0x141c3adf0  gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller.cpp:45
namespace ns_NiFloatsExtraDataPoint3Controller_CreatePoseInterpolator {
class MemoryManager;
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiFloatsExtraData;
float NiFloatsExtraData_GetValue(NiFloatsExtraData* data, uint32_t index);   // the float at that index

// src: Gamebryo (NiPoint3)
struct NiPoint3Value {
    float x;
    float y;
    float z;

    NiPoint3Value(float px, float py, float pz) throw() : x(px), y(py), z(pz) {}
};

NiPoint3Interpolator* NiPoint3Interpolator_ctor_NiPoint3(void* memory, const NiPoint3Value& value);   // NiPoint3Interpolator's constructor; returns it

// src: RTTI (.?AVNiFloatsExtraDataPoint3Controller@@); the fields this function reads
struct NiFloatsExtraDataPoint3Controller {
    uint8_t unk00[0x58];
    NiFloatsExtraData* m_spExtraData;   // 58
    uint32_t m_iFloatsExtraDataIndex;            // 60 (the first of three floats)
};

// src: RTTI (slot 58 of NiFloatsExtraDataPoint3Controller's vtable) and Gamebryo (CreatePoseInterpolator): a new
// point interpolator on the engine heap holding the three controlled floats.
NiPoint3Interpolator* CreatePoseInterpolator(NiFloatsExtraDataPoint3Controller* controller)
{
    NiFloatsExtraData* data = controller->m_spExtraData;
    float z = NiFloatsExtraData_GetValue(data, controller->m_iFloatsExtraDataIndex + 2);
    float y = NiFloatsExtraData_GetValue(data, controller->m_iFloatsExtraDataIndex + 1);
    float x = NiFloatsExtraData_GetValue(data, controller->m_iFloatsExtraDataIndex);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false);
    if (memory) {
        return NiPoint3Interpolator_ctor_NiPoint3(memory, NiPoint3Value(x, y, z));
    }
    return 0;
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_CreatePoseInterpolator

// @f4 0x141c3aec0  gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller.cpp:58
namespace ns_NiFloatsExtraDataPoint3Controller_SynchronizePoseInterpolator {
// src: modding community (Gamebryo NiRTTI: name, then the base class's RTTI)
struct ColorControllerRTTI {
    const char* name;                  // 00
    const ColorControllerRTTI* base;   // 08
};

extern ColorControllerRTTI NiPoint3Interpolator_ms_RTTI;  // NiPoint3Interpolator::ms_RTTI (the class the interpolator must derive from)

// src: modding community (Gamebryo NiObject: GetRTTI is vtable slot 2)
class NiInterpolator {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual const ColorControllerRTTI* GetRTTI();  // slot 2
};

// src: reasoned layout: NiFloatsExtraData (an array of floats)
struct FloatsExtraDataView;

// src: RTTI (.?AVNiFloatsExtraDataController@@); fields from this function, names from the modding community
class NiObjectNET;
class NiTimeController;
struct NiFloatsExtraDataPoint3Controller {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext;
    NiInterpolator* m_spInterpolator;
    void* m_kExtraDataName;
    FloatsExtraDataView* m_spExtraData;  // 58
    int m_iFloatsExtraDataIndex;        // 60
};

// src: modding community (Gamebryo NiIsKindOf, inlined)
inline bool IsKindOf(const ColorControllerRTTI* rtti, NiInterpolator* object)
{
    if (!object) {
        return false;
    }
    for (const ColorControllerRTTI* r = object->GetRTTI(); r; r = r->base) {
        if (r == rtti) {
            return true;
        }
    }
    return false;
}

float NiFloatsExtraData_GetValue(FloatsExtraDataView* data, int index);           // NiFloatsExtraData::GetValue (modding-community name)
// src: Gamebryo (NiPoint3)
struct Point3PoseValue {
    float x;
    float y;
    float z;

    Point3PoseValue(float px, float py, float pz) throw() : x(px), y(py), z(pz) {}
};

void NiPoint3Interpolator_SetPoseValue(NiInterpolator* interpolator, const Point3PoseValue& value);  // NiPoint3Interpolator::SetPoseValue (modding-community name)

// src: modding community (NiInterpController slot 59, overridden by NiFloatsExtraDataPoint3Controller) and RTTI. Gives
// the interpolator (when it is a NiPoint3Interpolator) the three controlled floats as its pose value.
void NiFloatsExtraDataPoint3Controller_SynchronizePoseInterpolator(NiFloatsExtraDataPoint3Controller* controller, NiInterpolator* pkInterp)
{
    NiInterpolator* target;
    if (!pkInterp) {
        target = 0;
    } else {
        bool kind = IsKindOf(&NiPoint3Interpolator_ms_RTTI, pkInterp);
        target = kind ? pkInterp : 0;
    }
    FloatsExtraDataView* data = controller->m_spExtraData;
    float z = NiFloatsExtraData_GetValue(data, controller->m_iFloatsExtraDataIndex + 2);
    float y = NiFloatsExtraData_GetValue(data, controller->m_iFloatsExtraDataIndex + 1);
    float x = NiFloatsExtraData_GetValue(data, controller->m_iFloatsExtraDataIndex);
    NiPoint3Interpolator_SetPoseValue(target, Point3PoseValue(x, y, z));
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_SynchronizePoseInterpolator

// @f4 0x141c3af90  gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller.cpp:77
namespace ns_NiFloatsExtraDataPoint3Controller_CreateBlendInterpolator {
class NiFloatsExtraDataPoint3Controller;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

struct NiBlendInterpolator
{
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    char data[0x58];
};

NiBlendInterpolator* NiBlendPoint3Interpolator_ctor(void* memory, uint8_t flag, float value, uint8_t other);

NiBlendInterpolator* NiFloatsExtraDataPoint3Controller_CreateBlendInterpolator(const NiFloatsExtraDataPoint3Controller* self, void* usIndex, bool bManagerControlled, void* bAccumulateAnimations, float fWeightThreshold, uint8_t ucArraySize)
{
    void* memory = new NiBlendInterpolator;
    if (memory)
        return NiBlendPoint3Interpolator_ctor(memory, bManagerControlled, fWeightThreshold, ucArraySize);
    return 0;
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_CreateBlendInterpolator

// @f4 0x141c3b000  gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller.cpp:86
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class BSFixedString {
public:
    BSFixedString(const char* apString = nullptr) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString&& arOther) throw();
    const char* QString() const throw();
    const char* m_data;
};

void* NiMalloc(size_t stSizeInBytes) throw();
void NiFree(void* pvMem) throw();
int FormatTextBuffer(char* acBuffer, size_t stBufferSize, const char* pcFormat, ...) throw();

class NiFloatsExtraDataController {
public:
    char pad[0x48];
    BSFixedString m_kExtraDataName;
    char pad2[0x08];
    int m_iFloatsExtraDataIndex;
    BSFixedString m_kCtlrID;

    virtual const char* GetCtlrID();
};

// src: PC_PDB_2019 0x141c3b000
const char* NiFloatsExtraDataController::GetCtlrID() {
    if (m_kCtlrID.QString()) {
        return m_kCtlrID.QString();
    }
    m_kCtlrID = BSFixedString(nullptr);
    const char* pcName = m_kExtraDataName.QString();
    if (pcName) {
        size_t stLen = strlen(pcName) + 15;
        char* pcBuffer = (char*)NiMalloc(stLen);
        FormatTextBuffer(pcBuffer, stLen, "%s[%d]", pcName, m_iFloatsExtraDataIndex);
        m_kCtlrID = BSFixedString(pcBuffer);
        NiFree(pcBuffer);
    }
    return m_kCtlrID.QString();
}

// @f4 0x141c3b100  gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller.cpp:36
namespace ns_NiFloatsExtraDataPoint3Controller_ctor {
struct BSFixedString
{
	char data[0x8];
};

struct NiFloatsExtraDataPoint3Controller
{
	void** pVtable;
	char pad08[0x58];
	unsigned int m_iFloatsExtraDataIndex;
	char pad64[0x4];
	BSFixedString m_kCtlrID;
};
void NiExtraDataController_ctor(NiFloatsExtraDataPoint3Controller* apThis);
extern void* NiFloatsExtraDataPoint3Controller_vftable[];
void BSFixedString_ctor(void* apThis);

NiFloatsExtraDataPoint3Controller* NiFloatsExtraDataPoint3Controller_ctor(NiFloatsExtraDataPoint3Controller* apThis)
{
	NiExtraDataController_ctor(apThis);
	apThis->m_iFloatsExtraDataIndex = 0xffffffff;
	apThis->pVtable = NiFloatsExtraDataPoint3Controller_vftable;
	BSFixedString_ctor(&apThis->m_kCtlrID);
	return apThis;
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_ctor

// @f4 0x141c3b140  gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller.cpp:138
namespace ns_NiFloatsExtraDataPoint3Controller_InterpolatorIsCorrectType {

struct NiFloatsExtraDataPoint3Controller {
    uint64_t unk00;  // 00

    void NiFloatsExtraDataPoint3Controller_InterpolatorIsCorrectType(NiInterpolator* a_object);
};

void NiFloatsExtraDataPoint3Controller::NiFloatsExtraDataPoint3Controller_InterpolatorIsCorrectType(NiInterpolator* pkInterpolator)
{
    pkInterpolator->IsPoint3ValueSupported();
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_InterpolatorIsCorrectType

// @f4 0x141c3b160  gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller.cpp:162
void NiFloatsExtraDataPoint3Controller_CreateObject();

void CreateNS_NiFloatsExtraDataPoint3Controller_Create(void)
{
    NiFloatsExtraDataPoint3Controller_CreateObject();
    return;
}

// @f4 0x141c3b170
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiFloatsExtraDataPoint3Controller_vftable[];
void BSFixedString_dtor(void* ptr);
void NiExtraDataController_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiFloatsExtraDataPoint3Controller_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = NiFloatsExtraDataPoint3Controller_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 104);
    NiExtraDataController_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x141c3b1e0  gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller.h:23
namespace ns_NiFloatsExtraDataPoint3Controller_GetRTTI {
extern const NiRTTI NiFloatsExtraDataPoint3Controller_ms_RTTI;

class NiFloatsExtraDataPoint3Controller {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiFloatsExtraDataPoint3Controller::GetRTTI() const
{
    return &NiFloatsExtraDataPoint3Controller_ms_RTTI;
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_GetRTTI

// @f4 0x142af17f0  gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller.cpp:24
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFloatsExtraDataPoint3Controller_ms_RTTI;
extern TypeInfo NiExtraDataController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatsExtraDataPoint3Controller type by name.  src: STRING "NiFloatsExtraDataPoint3Controller"
void init_NiFloatsExtraDataPoint3Controller_ms_RTTI()
{
    NiRTTI_ctor(&NiFloatsExtraDataPoint3Controller_ms_RTTI, "NiFloatsExtraDataPoint3Controller", &NiExtraDataController_ms_RTTI);
}
