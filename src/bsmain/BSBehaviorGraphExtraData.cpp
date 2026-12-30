// Functions of bsmain/BSBehaviorGraphExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "Setting.h"
#include "NiObject.h"
#include "NiExtraData.h"
#include "MemoryManager.h"
#include "shared/FixedString.h"
#include "BSFixedString.h"

// @f4 0x141ccb550  bsmain/BSBehaviorGraphExtraData.cpp:39
namespace ns_BSBehaviorGraphExtraData_CreateClone {
class BSBehaviorGraphExtraData;

BSBehaviorGraphExtraData* BSBehaviorGraphExtraData_CreateClone(BSBehaviorGraphExtraData* self)
{
    return self;
}
}   // namespace ns_BSBehaviorGraphExtraData_CreateClone

// @f4 0x141ccb560  bsmain/BSBehaviorGraphExtraData.cpp:47
// Does nothing (an empty override or callback).
void BSBehaviorGraphExtraData_CopyMembers()
{
}

// @f4 0x141ccb570  bsmain/BSBehaviorGraphExtraData.cpp:57
extern "C" void NiExtraData_LoadBinary(void* self);
extern "C" void NiStream_LoadFixedString(void* self, void* out);

struct Cls {
    uint8_t unk00[0x18];
    uint64_t unk18;
    uint64_t unk20;
};

struct Cls_arg {
    uint8_t unk00[0x398];
    void* unk398;
};

extern "C" void BSBehaviorGraphExtraData_LoadBinary(Cls* self, Cls_arg* arg)
{
    NiExtraData_LoadBinary(self);
    NiStream_LoadFixedString(arg, &self->unk18);
    void* p = arg->unk398;
    void** vtbl = *reinterpret_cast<void***>(p);
    uint64_t r = reinterpret_cast<uint64_t(__fastcall*)(void*, void*, uint32_t)>(vtbl[5])(p, &self->unk20, 1);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(p) + 8) += r;
}

// @f4 0x141ccb5c0  bsmain/BSBehaviorGraphExtraData.cpp:68
void NiExtraData_LinkObject();

void BSBehaviorGraphExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}

// @f4 0x141ccb5d0  bsmain/BSBehaviorGraphExtraData.cpp:78
namespace ns_BSBehaviorGraphExtraData_RegisterStreamables {
// The engine's object stream; only the slot used here is named.
class NiStream
{
public:
    virtual ~NiStream();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual bool RegisterFixedString(const void* str);
};

bool NiExtraData_RegisterStreamables(void* object, NiStream* stream);   // the base class's RegisterStreamables

// RegisterStreamables of an object that keeps a second fixed string at +0x18: registers the base class's
// streamables, then the string.
bool BSBehaviorGraphExtraData_RegisterStreamables(void** object, NiStream& arStream)
{
    bool registered = NiExtraData_RegisterStreamables(object, &arStream);
    if (registered) {
        arStream.RegisterFixedString(object + 3);
    }
    return registered;
}
}   // namespace ns_BSBehaviorGraphExtraData_RegisterStreamables

// @f4 0x141ccb620  bsmain/BSBehaviorGraphExtraData.cpp:90
namespace ns_BSBehaviorGraphExtraData_SaveBinary {
// src: modding community (NiBinaryStream: Write in slot 6, absolute position at 0x08)
class NiBinaryStream
{
public:
    virtual void     Unk00();
    virtual void     Unk01();
    virtual void     Seek();
    virtual void     GetPosition();
    virtual void     GetBufferInfo();
    virtual void     DoRead();
    virtual uint64_t Write(const void* buffer, uint32_t bytes); // slot 6

    uint64_t absolutePosition; // 0x08
};

// Writes one value and advances the stream's position.
template <class T>
inline void SaveBinary(NiBinaryStream* stream, const T& value)
{
    stream->absolutePosition += stream->Write(&value, sizeof(T));
}

// src: modding community (NiStream: the output stream at 0x3A0)
struct NiStream
{
    uint8_t         unk000[0x3A0];
    NiBinaryStream* output; // 0x3A0
};

// src: RTTI
class BSBehaviorGraphExtraData
{
public:
    void LocalSaveBinary(NiStream& stream);

    uint8_t unk00[0x18];
    uint8_t behaviorGraphFile[8]; // 0x18
    bool    controlsBaseSkeleton; // 0x20
};

void NiExtraData_SaveBinary(BSBehaviorGraphExtraData* data, NiStream* stream); // NiExtraData::SaveBinary
void NiStream_SaveFixedString(NiStream* stream, void* str);                     // saves a fixed string

// Virtual slot 30 (SaveBinary): the base part, the graph file name and the skeleton flag.
void BSBehaviorGraphExtraData::LocalSaveBinary(NiStream& arStream)
{
    NiExtraData_SaveBinary(this, &arStream);
    NiStream_SaveFixedString(&arStream, behaviorGraphFile);
    SaveBinary(arStream.output, controlsBaseSkeleton);
}
}   // namespace ns_BSBehaviorGraphExtraData_SaveBinary

// @f4 0x141ccb670  bsmain/BSBehaviorGraphExtraData.cpp:101
namespace ns_BSBehaviorGraphExtraData_IsEqual {
// src: PC_PDB_2019 0x141ccb670


class BSBehaviorGraphExtraData : public NiExtraData
{
public:
    virtual bool IsEqual(NiObject* apObject) override;
};

// src: PC_PDB_2019 0x141ccb670
bool BSBehaviorGraphExtraData::IsEqual(NiObject* apObject)
{
    return NiExtraData::IsEqual(apObject);
}
}   // namespace ns_BSBehaviorGraphExtraData_IsEqual

// @f4 0x141ccb680  bsmain/BSBehaviorGraphExtraData.cpp:111
namespace ns_BSBehaviorGraphExtraData_CreateObject {
struct BehaviorGraph;

struct BehaviorGraphExtraData
{
    const void* dispatch;
    uint32_t references;
    FixedString name;
    FixedString graphName;
    BehaviorGraph* graph;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const BSBehaviorGraphExtraData_vftable[];
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern FixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];

void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*cleanup)());
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);
void NiExtraData_ctor(BehaviorGraphExtraData* data);
void NiExtraData_SetName(BehaviorGraphExtraData* data, const FixedString& name);
void BSFixedString_ctor(FixedString* name);
void BSFixedString_ctor_char(FixedString* name, const char* text);

inline BehaviorGraphExtraData* InitializeGraphData(BehaviorGraphExtraData* data)
{
    NiExtraData_ctor(data);
    data->dispatch = BSBehaviorGraphExtraData_vftable;
    BSFixedString_ctor(&data->graphName);
    return data;
}

BehaviorGraphExtraData* BSBehaviorGraphExtraData_CreateObject()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BehaviorGraphExtraData* memory = static_cast<BehaviorGraphExtraData*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BehaviorGraphExtraData), 0, false));
    BehaviorGraphExtraData* data = memory ? InitializeGraphData(memory) : 0;

    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    NiExtraData_SetName(data, BSFixedString_QEmptyString_empty);
    return data;
}
}   // namespace ns_BSBehaviorGraphExtraData_CreateObject

// @f4 0x141ccb730  bsmain/BSBehaviorGraphExtraData.cpp:31
namespace ns_BSBehaviorGraphExtraData_dtor {
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

// Stand-in for BSExtraData; its destructor is NiExtraData_dtor.
class ExtraDataBase_NiExtraData_dtor
{
public:
    virtual ~ExtraDataBase_NiExtraData_dtor() throw();

    char pad08[0x18 - 8];
};

// src: RTTI (class name)
class BSBehaviorGraphExtraData : public ExtraDataBase_NiExtraData_dtor
{
public:
    virtual ~BSBehaviorGraphExtraData() throw();

    BSFixedString behaviorGraphName;    // 0x18
};

BSBehaviorGraphExtraData::~BSBehaviorGraphExtraData() throw()
{
}
}   // namespace ns_BSBehaviorGraphExtraData_dtor

// @f4 0x141ccb780  bsmain/BSBehaviorGraphExtraData.cpp:119
// Same code as 0x14019c020 (matched). Original name unknown.
void BSBehaviorGraphExtraData_CreateObject();

void CreateNS_BSBehaviorGraphExtraData_Create(void)
{
    BSBehaviorGraphExtraData_CreateObject();
    return;
}

// @f4 0x141ccb790  bsmain/BSBehaviorGraphExtraData.h:62
namespace ns_BSBehaviorGraphExtraData_ctor {

struct BSBehaviorGraphExtraData
{
	void** pVtable;
	char pad08[0x10];
	BSFixedString GraphPath;
};
void NiExtraData_ctor(BSBehaviorGraphExtraData* apThis);
extern void* BSBehaviorGraphExtraData_vftable[];
void BSFixedString_ctor(void* apThis);

BSBehaviorGraphExtraData* BSBehaviorGraphExtraData_ctor(BSBehaviorGraphExtraData* apThis)
{
	NiExtraData_ctor(apThis);
	apThis->pVtable = BSBehaviorGraphExtraData_vftable;
	BSFixedString_ctor(&apThis->GraphPath);
	return apThis;
}
}   // namespace ns_BSBehaviorGraphExtraData_ctor

// @f4 0x141ccb7c0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSBehaviorGraphExtraData_vftable[];
void BSFixedString_dtor(void* ptr);
void NiExtraData_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSBehaviorGraphExtraData_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = BSBehaviorGraphExtraData_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 24);
    NiExtraData_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x141ccb830  bsmain/BSBehaviorGraphExtraData.h:39
namespace ns_BSBehaviorGraphExtraData_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSBehaviorGraphExtraData_ms_RTTI;

class BSBehaviorGraphExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSBehaviorGraphExtraData::GetRTTI() const
{
    return &BSBehaviorGraphExtraData_ms_RTTI;
}
}   // namespace ns_BSBehaviorGraphExtraData_GetRTTI

// @f4 0x141ccb840  bsmain/BSBehaviorGraphExtraData.h:58
class BSBehaviorGraphExtraData;

bool BSBehaviorGraphExtraData_KeepForExport(const BSBehaviorGraphExtraData*)
{
    return true;
}

// @f4 0x142af4c10  bsmain/BSBehaviorGraphExtraData.cpp:27
namespace ns_init_BSBehaviorGraphExtraData_TagS {
class BSFixedString;

extern BSFixedString BSBehaviorGraphExtraData_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSBehaviorGraphExtraData_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBGEDFixedString()
{
    BSFixedString_ctor_char(&BSBehaviorGraphExtraData_TagS, "BGED");
    atexit_atonexit(atexit_BSBehaviorGraphExtraData_TagS);
}
}   // namespace ns_init_BSBehaviorGraphExtraData_TagS

// @f4 0x142af4c40  bsmain/BSBehaviorGraphExtraData.cpp:24
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSBehaviorGraphExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBehaviorGraphExtraData type by name.  src: STRING "BSBehaviorGraphExtraData"
void init_BSBehaviorGraphExtraData_ms_RTTI()
{
    NiRTTI_ctor(&BSBehaviorGraphExtraData_ms_RTTI, "BSBehaviorGraphExtraData", &NiExtraData_ms_RTTI);
}

// @f4 0x142bfe6a0
namespace ns_atexit_BSBehaviorGraphExtraData_TagS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSBehaviorGraphExtraData_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSBehaviorGraphExtraData_TagS() { BSFixedString_dtor(&BSBehaviorGraphExtraData_TagS); }
}   // namespace ns_atexit_BSBehaviorGraphExtraData_TagS
