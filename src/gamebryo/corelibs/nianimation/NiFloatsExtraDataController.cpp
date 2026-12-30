// Functions of gamebryo/corelibs/nianimation/NiFloatsExtraDataController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <xmmintrin.h>
#include <type_traits>
#include <stdint.h>
#include "shared/InstancePool.h"
#include "shared/PoolState.h"
#include "BSFixedString.h"
#include "shared/NameString.h"
#include "types/NiRTTI.h"
#include "types/NiFloatInterpolator.h"
#include "types/NiFloatsExtraData.h"

// @f4 0x141c3a370  gamebryo/corelibs/nianimation/NiFloatsExtraDataController.cpp:141
extern "C" {
    void NiExtraDataController_CopyMembers(void* param_rcx, void* param_rdx);
}

struct UnkObject {
    uint8_t unk00[0x60];
    uint32_t unk60;
};

void NiFloatsExtraDataController_CopyMembers(UnkObject* self, UnkObject* target) {
    NiExtraDataController_CopyMembers(self, target);
    uint32_t val = self->unk60;
    target->unk60 = val;
}

// @f4 0x141c3a3a0  gamebryo/corelibs/nianimation/NiFloatsExtraDataController.cpp:154
namespace ns_NiFloatsExtraDataController_LoadBinary {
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
struct NiFloatsExtraDataController {
    char unknown000[0x60];
    uint32_t m_iFloatsExtraDataIndex;

    void NiFloatsExtraDataController_LoadBinary(NiStream& file);
};

void NiExtraDataController_LoadBinary(NiFloatsExtraDataController* record, NiStream* file);

// Reads the field from the file after the shared setup.
void NiFloatsExtraDataController::NiFloatsExtraDataController_LoadBinary(NiStream& kStream)
{
    NiExtraDataController_LoadBinary(this, &kStream);
    NiBinaryStream* s = kStream.m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&m_iFloatsExtraDataIndex, 4);
}
}   // namespace ns_NiFloatsExtraDataController_LoadBinary

// @f4 0x141c3a3f0  gamebryo/corelibs/nianimation/NiFloatsExtraDataController.cpp:161
void NiExtraDataController_LinkObject();

void NiFloatsExtraDataController_LinkObject(void)
{
    NiExtraDataController_LinkObject();
    return;
}

// @f4 0x141c3a400  gamebryo/corelibs/nianimation/NiFloatsExtraDataController.cpp:166
void NiExtraDataController_RegisterStreamables();

void NiFloatsExtraDataController_RegisterStreamables(void)
{
    NiExtraDataController_RegisterStreamables();
    return;
}

// @f4 0x141c3a410  gamebryo/corelibs/nianimation/NiFloatsExtraDataController.cpp:171
namespace ns_NiFloatsExtraDataController_SaveBinary {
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
struct NiFloatsExtraDataController {
    char unknown000[0x60];
    uint32_t m_iFloatsExtraDataIndex;

    void NiFloatsExtraDataController_SaveBinary(NiStream& file);
};

void NiExtraDataController_SaveBinary(NiFloatsExtraDataController* record, NiStream* file);

// Reads the field from the file after the shared setup.
void NiFloatsExtraDataController::NiFloatsExtraDataController_SaveBinary(NiStream& kStream)
{
    NiExtraDataController_SaveBinary(this, &kStream);
    NiBinaryStream* s = kStream.m_pkOstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&m_iFloatsExtraDataIndex, 4);
}
}   // namespace ns_NiFloatsExtraDataController_SaveBinary

// @f4 0x141c3a460  gamebryo/corelibs/nianimation/NiFloatsExtraDataController.cpp:178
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

	unsigned char NiFloatsExtraDataController_IsEqual(const ComparedRecord* a_other) const;
};

// Equal when the base comparison holds and the values at +0x60 are the same.
unsigned char ComparedRecord::NiFloatsExtraDataController_IsEqual(const ComparedRecord* a_other) const
{
	if (!NiExtraDataController_IsEqual(this, a_other))
		return false;
	return m_unk60 == a_other->m_unk60;
}

// @f4 0x141c3a4a0  gamebryo/corelibs/nianimation/NiFloatsExtraDataController.cpp:151
namespace ns_NiFloatsExtraDataController_CreateObject {
extern const unsigned char NiFloatsExtraDataController_vftable[];        // NiFloatsExtraDataController vtable
extern unsigned char MemoryManager_Instance_cbuffer[];              // MemoryManager cbuffer
extern unsigned MemoryManager_Instance_uiinitFence;                     // MemoryManager initFence
extern "C" __declspec(thread) int etMemContextS;   // dynamic-initialization guard

extern "C" {
void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned int* fence);              // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(unsigned char* buffer, unsigned int size, unsigned int alignment, bool flag);  // MemoryManager::Allocate
void NiExtraDataController_ctor(void* self);                                             // NiExtraDataController::NiExtraDataController
void BSFixedString_ctor_char(void* string, const char* value);                        // BSFixedString::BSFixedString
}


struct NiFloatsExtraDataController          // src: PDB 1.10.155
{
    const unsigned char* m_vftable;         // 0x00
    unsigned char m_pad08[0x58];
    int m_iFloatsExtraDataIndex;            // 0x60
    BSFixedString m_kCtlrID;                // 0x68

    static NiFloatsExtraDataController* CreateObject();   // src: PDB 1.10.155
};

// Saves the thread-local allocation tag when constructed.
struct AllocationTagScope
{
    int saved;
    AllocationTagScope(int tag) : saved(etMemContextS) { etMemContextS = tag; }
};

// NiFloatsExtraDataController::CreateObject  // src: PDB 1.10.155
NiFloatsExtraDataController* NiFloatsExtraDataController::CreateObject()
{
    AllocationTagScope scope(0x74);

    if (MemoryManager_Instance_uiinitFence != 2u)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    NiFloatsExtraDataController* object =
        (NiFloatsExtraDataController*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x70u, 0u, false);
    if (object != nullptr)
    {
        NiExtraDataController_ctor(object);
        object->m_vftable = NiFloatsExtraDataController_vftable;
        object->m_iFloatsExtraDataIndex = -1;
        BSFixedString_ctor_char(&object->m_kCtlrID, nullptr);
        etMemContextS = scope.saved;
        return object;
    }

    etMemContextS = scope.saved;
    return object;
}
}   // namespace ns_NiFloatsExtraDataController_CreateObject

// @f4 0x141c3a560  gamebryo/corelibs/nianimation/NiFloatsExtraDataController.cpp:31
namespace ns_NiFloatsExtraDataController_ctor_BSFixedString {
extern "C" void NiExtraDataController_ctor_BSFixedString(void* self);
extern "C" void BSFixedString_ctor_char(void* self, uint32_t value);
extern "C" void* NiFloatsExtraDataController_vftable;

struct NiFloatsExtraDataController {
    void* vtable;
    uint8_t unk08[0x58];
    uint32_t m_iFloatsExtraDataIndex;
    uint8_t unk64[0x4];
    uint8_t unk68[0x10];
};

extern "C" NiFloatsExtraDataController* NiFloatsExtraDataController_ctor_BSFixedString(NiFloatsExtraDataController* self, uint32_t kFloatsExtraDataName, int iFloatsExtraDataIndex)
{
    NiExtraDataController_ctor_BSFixedString(self);
    self->vtable = &NiFloatsExtraDataController_vftable;
    self->m_iFloatsExtraDataIndex = iFloatsExtraDataIndex;
    BSFixedString_ctor_char(&self->unk68, 0);
    return self;
}
}   // namespace ns_NiFloatsExtraDataController_ctor_BSFixedString

// @f4 0x141c3a5b0  gamebryo/corelibs/nianimation/NiFloatsExtraDataController.cpp:40
extern "C" {
    void BSFixedString_dtor(void* param);
    void NiExtraDataController_dtor(void* param);
}

extern "C" {
    void* NiFloatsExtraDataController_vftable[];
}

void NiFloatsExtraDataController_dtor(void* param) {
    *(void**)param = NiFloatsExtraDataController_vftable;
    BSFixedString_dtor((uint8_t*)param + 0x68);
    NiExtraDataController_dtor(param);
}

// @f4 0x141c3a5e0  gamebryo/corelibs/nianimation/NiFloatsExtraDataController.cpp:97
extern float NiInterpController_INVALID_TIME;extern float real_437f0000;struct Target{void* field0;void* field8;void* field10;void* field18;void* field20;unsigned short field28;unsigned char value;};struct Interpolator{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();virtual void v36();virtual void v37();virtual void v38();virtual void v39();virtual void v40();virtual void v41();virtual void v42();virtual void v43();virtual bool Update(float,Target*,float&);virtual void v45();virtual void v46();virtual void v47();virtual void v48();virtual void v49();virtual void v50();virtual void v51();virtual void v52();virtual void v53();virtual void v54();virtual void v55();virtual void v56();virtual bool AlwaysUpdate();};struct Values{void NiFloatsExtraData_SetValue(unsigned,float);};struct Controller{void* vtable;void* field08;unsigned short flags;unsigned short field12;unsigned field14;void* field18;void* field20;void* field28;float time;unsigned field34;Target* target;void* field40;Interpolator* interpolator;void* field50;Values* values;unsigned index;bool NiTimeController_DontDoUpdate(float);void NiFloatsExtraDataController_Update(float&);};void Controller::NiFloatsExtraDataController_Update(float& input){bool b=(flags&0x20)!=0;if((unsigned char)b&1)time=NiInterpController_INVALID_TIME;else if(NiTimeController_DontDoUpdate(input)){if(!interpolator || !interpolator->AlwaysUpdate())return;}if(interpolator){float value;if(interpolator->Update(time,target,value)){if(values)values->NiFloatsExtraData_SetValue(index,value);}}}

// @f4 0x141c3a670  gamebryo/corelibs/nianimation/NiFloatsExtraDataController.cpp:45
namespace ns_NiFloatsExtraDataController_CreatePoseInterpolator {
class MemoryManager;
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

float NiFloatsExtraData_GetValue(NiFloatsExtraData* data, uint32_t index);       // the float at that index
NiFloatInterpolator* NiFloatInterpolator_ctor_float(void* memory, float value);       // NiFloatInterpolator's constructor; returns it

// src: RTTI (.?AVNiFloatsExtraDataController@@); the fields this function reads
struct NiFloatsExtraDataController {
    uint8_t unk00[0x58];
    NiFloatsExtraData* m_spExtraData;   // 58
    uint32_t m_iFloatsExtraDataIndex;            // 60
};

// src: RTTI (slot 58 of NiFloatsExtraDataController's vtable) and Gamebryo (CreatePoseInterpolator): a new float
// interpolator on the engine heap holding the controlled float's current value.
NiFloatInterpolator* CreatePoseInterpolator(NiFloatsExtraDataController* controller)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false);
    if (memory) {
        return NiFloatInterpolator_ctor_float(memory, NiFloatsExtraData_GetValue(controller->m_spExtraData, controller->m_iFloatsExtraDataIndex));
    }
    return 0;
}
}   // namespace ns_NiFloatsExtraDataController_CreatePoseInterpolator

// @f4 0x141c3a6f0  gamebryo/corelibs/nianimation/NiFloatsExtraDataController.cpp:54
namespace ns_NiFloatsExtraDataController_SynchronizePoseInterpolator {
// src: modding community (Gamebryo NiRTTI: name, then the base class's RTTI)
struct ColorControllerRTTI {
    const char* name;                  // 00
    const ColorControllerRTTI* base;   // 08
};

extern ColorControllerRTTI NiFloatInterpolator_ms_RTTI;  // NiFloatInterpolator::ms_RTTI (the class the interpolator must derive from)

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
struct NiFloatsExtraDataController {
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
void NiFloatInterpolator_SetPoseValue(NiInterpolator* interpolator, float value);  // NiFloatInterpolator::SetPoseValue (modding-community name)

// src: modding community (NiInterpController slot 59, overridden by NiFloatsExtraDataController) and RTTI. Gives the
// interpolator (when it is a NiFloatInterpolator) the controlled float of the extra data as its pose value.
void NiFloatsExtraDataController_SynchronizePoseInterpolator(NiFloatsExtraDataController* controller, NiInterpolator* pkInterp)
{
    NiInterpolator* target;
    if (!pkInterp) {
        target = 0;
    } else {
        bool kind = IsKindOf(&NiFloatInterpolator_ms_RTTI, pkInterp);
        target = kind ? pkInterp : 0;
    }
    NiFloatInterpolator_SetPoseValue(target, NiFloatsExtraData_GetValue(controller->m_spExtraData, controller->m_iFloatsExtraDataIndex));
}
}   // namespace ns_NiFloatsExtraDataController_SynchronizePoseInterpolator

// @f4 0x141c3a770  gamebryo/corelibs/nianimation/NiFloatsExtraDataController.cpp:69
// Thread-safe singleton state for the floats extra-data controller.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

// src: modding community (engine runtime helpers)
void MemoryManager_UpdateInitState(void* singleton, int* guard);
void* MemoryManager_Allocate(void* singleton, unsigned int size, unsigned int flags, unsigned int extra);
void* NiBlendFloatInterpolator_ctor_bool(void* object, bool enabled, float value, unsigned char index);

// NiFloatsExtraDataController_CreateBlendInterpolator: 99 bytes, NiFloatsExtraDataController virtual slot 60.
// Creates a controller-owned float record from the supplied value and index.
void* NiFloatsExtraDataController_CreateBlendInterpolator(int slot, int flags, bool enabled, int reserved, float value, unsigned char index) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    void* record = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x50, 0, 0);
    if (record) {
        return NiBlendFloatInterpolator_ctor_bool(record, enabled, value, index);
    }
    return nullptr;
}

// @f4 0x141c3a7e0  gamebryo/corelibs/nianimation/NiFloatsExtraDataController.cpp:78
namespace ns_NiFloatsExtraDataController_GetCtlrID {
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

// src: PC_PDB_2019 0x141c3a7e0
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
}   // namespace ns_NiFloatsExtraDataController_GetCtlrID

// @f4 0x141c3a8e0  gamebryo/corelibs/nianimation/NiFloatsExtraDataController.cpp:36
namespace ns_NiFloatsExtraDataController_ctor {
extern "C" void NiExtraDataController_ctor(void* self);
extern "C" void BSFixedString_ctor_char(void* self, uint32_t value);
extern "C" void* NiFloatsExtraDataController_vftable;

struct NiFloatsExtraDataController {
    void* vtable;
    uint8_t unk08[0x58];
    uint32_t m_iFloatsExtraDataIndex;
    uint8_t unk64[4];
    uint64_t m_kCtlrID_pData;
};

extern "C" NiFloatsExtraDataController* NiFloatsExtraDataController_ctor(NiFloatsExtraDataController* self)
{
    NiExtraDataController_ctor(self);
    self->m_iFloatsExtraDataIndex = 0xFFFFFFFF;
    self->vtable = &NiFloatsExtraDataController_vftable;
    BSFixedString_ctor_char(&self->m_kCtlrID_pData, 0);
    return self;
}
}   // namespace ns_NiFloatsExtraDataController_ctor

// @f4 0x141c3a920  gamebryo/corelibs/nianimation/NiFloatsExtraDataController.cpp:127
// NiFloatsExtraDataController_InterpolatorIsCorrectType: calls virtual function 47 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();  // 178
};

struct Object {
    uint64_t unk00;  // 00

    void NiFloatsExtraDataController_InterpolatorIsCorrectType(Inner* a_object);
};

void Object::NiFloatsExtraDataController_InterpolatorIsCorrectType(Inner* a_object)
{
    a_object->Unk2F();
}

// @f4 0x141c3a940  gamebryo/corelibs/nianimation/NiFloatsExtraDataController.cpp:151
void NiFloatsExtraDataController_CreateObject();

void CreateNS_NiFloatsExtraDataController_Create(void)
{
    NiFloatsExtraDataController_CreateObject();
    return;
}

// @f4 0x141c3a950
namespace ns_NiFloatsExtraDataController_scalar_deleting_dtor {
// NiFloatsExtraDataController_scalar_deleting_dtor: NiFloatsExtraDataController, virtual function slot 0 (the deleting destructor).
// Releases the extra-data name, runs the NiExtraDataController teardown, then returns the object
// to its pool when bit 0 of a_flags asks for it.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);


void BSFixedString_dtor(NameString* a_name);

class NiFloatsExtraDataController;

void NiExtraDataController_dtor(NiFloatsExtraDataController* a_controller);

class NiFloatsExtraDataController
{
public:
    virtual ~NiFloatsExtraDataController() {}

    NiFloatsExtraDataController* NiFloatsExtraDataController_scalar_deleting_dtor(unsigned int a_flags);

    unsigned char pad08[0x60];
    NameString extraDataName;
};

NiFloatsExtraDataController* NiFloatsExtraDataController::NiFloatsExtraDataController_scalar_deleting_dtor(unsigned int a_flags)
{
    this->NiFloatsExtraDataController::~NiFloatsExtraDataController();
    BSFixedString_dtor(&extraDataName);
    NiExtraDataController_dtor(this);
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_NiFloatsExtraDataController_scalar_deleting_dtor

// @f4 0x141c3a9d0  gamebryo/corelibs/nianimation/NiFloatsExtraDataController.h:23
namespace ns_NiFloatsExtraDataController_GetRTTI {
extern const NiRTTI NiFloatsExtraDataController_ms_RTTI;

class NiFloatsExtraDataController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiFloatsExtraDataController::GetRTTI() const
{
    return &NiFloatsExtraDataController_ms_RTTI;
}
}   // namespace ns_NiFloatsExtraDataController_GetRTTI

// @f4 0x142af17d0  gamebryo/corelibs/nianimation/NiFloatsExtraDataController.cpp:24
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFloatsExtraDataController_ms_RTTI;
extern TypeInfo NiExtraDataController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatsExtraDataController type by name.  src: STRING "NiFloatsExtraDataController"
void init_NiFloatsExtraDataController_ms_RTTI()
{
    NiRTTI_ctor(&NiFloatsExtraDataController_ms_RTTI, "NiFloatsExtraDataController", &NiExtraDataController_ms_RTTI);
}
