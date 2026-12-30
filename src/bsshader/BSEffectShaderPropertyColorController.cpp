// Functions of bsshader/BSEffectShaderPropertyColorController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x1428c6140  bsshader/BSEffectShaderPropertyColorController.cpp:23
namespace ns_BSEffectShaderPropertyColorController_CreateClone {
extern __declspec(thread) uint32_t etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
extern void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern void MemoryManager_Deallocate(void* pool, void* block, int flags) throw();
extern const void* const BSEffectShaderPropertyColorController_vftable[];

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

class BSEffectShaderPropertyColorController;
extern void NiPoint3InterpController_ctor(BSEffectShaderPropertyColorController* controller) throw();
extern void NiPoint3InterpController_CopyMembers(BSEffectShaderPropertyColorController* source, BSEffectShaderPropertyColorController* clone, void* cloning) throw();

// src: RTTI (class key)
class BSEffectShaderPropertyColorController {
public: // members
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, 0);
    }
    BSEffectShaderPropertyColorController()
    {
        NiPoint3InterpController_ctor(this);
        controlledVariable = 0;
        vtable = BSEffectShaderPropertyColorController_vftable;
    }
    BSEffectShaderPropertyColorController* CreateClone(void* cloning);

    const void* const* vtable;
    char baseData[0x48];
    uint32_t controlledVariable;
    uint32_t pad54;
};

// src: RTTI (vtable slot of BSEffectShaderPropertyColorController, NiObject clone)
BSEffectShaderPropertyColorController* BSEffectShaderPropertyColorController::CreateClone(void* kCloning)
{
    ScopedMemoryContext context(0x3b);
    BSEffectShaderPropertyColorController* clone = new BSEffectShaderPropertyColorController;
    NiPoint3InterpController_CopyMembers(this, clone, kCloning);
    clone->controlledVariable = controlledVariable;
    return clone;
}
}   // namespace ns_BSEffectShaderPropertyColorController_CreateClone

// @f4 0x1428c6220  bsshader/BSEffectShaderPropertyColorController.cpp:31
extern "C" {
    void NiPoint3InterpController_CopyMembers(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint32_t unk_field_50;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
};

void BSEffectShaderPropertyColorController_CopyMembers(TargetObject* self, TargetObject* target) {
    NiPoint3InterpController_CopyMembers(self);
    target->unk_field_50 = self->unk_field_50;
}

// @f4 0x1428c6250  bsshader/BSEffectShaderPropertyColorController.cpp:44
extern "C" void NiPoint3InterpController_LoadBinary(void* self, void* arg);

// The output stream: a virtual write at vtable +0x28 and a byte counter at +0x08.
// src: reasoned name
struct OutputStream
{
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual uint64_t Write(void* data, uint32_t size);  // 0x28

    uint64_t m_uiOffset;  // 0x08
};

// The argument: the stream pointer sits at 0x398.  src: reasoned name
struct WriteArg
{
    uint8_t m_auGap00[0x398];
    OutputStream* m_pStream;  // 0x398
};

// The writer: the bytes at 0x50 are appended to the stream.  src: reasoned name
struct WrittenObject
{
    uint8_t m_auGap00[0x50];
    uint32_t m_uiField50;  // 0x50
};

// src: reasoned name — writes the object's 4-byte field to the argument's stream.
void BSEffectShaderPropertyColorController_LoadBinary(WrittenObject* self, WriteArg* arg)
{
    NiPoint3InterpController_LoadBinary(self, arg);

    OutputStream* stream = arg->m_pStream;
    stream->m_uiOffset += stream->Write(&self->m_uiField50, 4);
}

// @f4 0x1428c62a0  bsshader/BSEffectShaderPropertyColorController.cpp:57
void NiPoint3InterpController_LinkObject();

void BSEffectShaderPropertyColorController_LinkObject(void)
{
    NiPoint3InterpController_LinkObject();
    return;
}

// @f4 0x1428c62b0  bsshader/BSEffectShaderPropertyColorController.cpp:67
void NiPoint3InterpController_RegisterStreamables();

void BSEffectShaderPropertyColorController_RegisterStreamables(void)
{
    NiPoint3InterpController_RegisterStreamables();
    return;
}

// @f4 0x1428c62c0  bsshader/BSEffectShaderPropertyColorController.cpp:78
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x50.  src: reasoned name
struct Record {
    char unknown000[0x50];
    uint32_t value;

    void BSEffectShaderPropertyColorController_SaveBinary(File* file);
};

void NiPoint3InterpController_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::BSEffectShaderPropertyColorController_SaveBinary(File* file)
{
    NiPoint3InterpController_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}

// @f4 0x1428c6310  bsshader/BSEffectShaderPropertyColorController.cpp:90
void NiPoint3InterpController_IsEqual();

void BSEffectShaderPropertyColorController_IsEqual(void)
{
    NiPoint3InterpController_IsEqual();
    return;
}

// @f4 0x1428c6320  bsshader/BSEffectShaderPropertyColorController.cpp:24
namespace ns_BSEffectShaderPropertyColorController_CreateObject {
// BSEffectShaderPropertyColorController::CreateObject  // src: PDB 1.10.155
// Creates a color controller through the game's memory manager.

extern unsigned tls_index;                  // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;    // thread-local memory-manager marker  // src: PDB 1.10.155

extern const unsigned char BSEffectShaderPropertyColorController_vftable[];     // BSEffectShaderPropertyColorController vftable  // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];           // MemoryManager instance buffer  // src: PDB 1.10.155
extern unsigned MemoryManager_Instance_uiinitFence;                  // MemoryManager init fence  // src: PDB 1.10.155

void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);              // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(unsigned char* buffer, unsigned size, unsigned alignment, bool clear);  // MemoryManager::Allocate  // src: PDB 1.10.155
void NiPoint3InterpController_ctor(void* object);                                        // NiPoint3InterpController constructor  // src: PDB 1.10.155

struct BSEffectShaderPropertyColorController // src: PDB 1.10.155
{
    const void* vftable;        // 0x00
    char pad[0x48];             // 0x08
    unsigned int uiType;        // 0x50
};

// Saves the thread-local memory-manager marker on construction.
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x3b; }
};

void* BSEffectShaderPropertyColorController_CreateObject()
{
    Marker marker;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    BSEffectShaderPropertyColorController* object = (BSEffectShaderPropertyColorController*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (object != nullptr)
    {
        NiPoint3InterpController_ctor(object);
        object->uiType = 0;
        object->vftable = BSEffectShaderPropertyColorController_vftable;
        etMemContextS = marker.saved;
        return object;
    }

    etMemContextS = marker.saved;
    return object;
}
}   // namespace ns_BSEffectShaderPropertyColorController_CreateObject

// @f4 0x1428c63e0  bsshader/BSEffectShaderPropertyColorController.cpp:112
namespace ns_BSEffectShaderPropertyColorController_ctor {
// The constructor of BSEffectShaderPropertyColorController: builds the base part, sets its own vtable and clears the 32-bit value at +0x50.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141c56350, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base {
public:
    Base() { NiPoint3InterpController_ctor(); }
    virtual ~Base();

    void NiPoint3InterpController_ctor();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
};

// src: RTTI
class BSEffectShaderPropertyColorController : public Base {
public:
    BSEffectShaderPropertyColorController();
    virtual ~BSEffectShaderPropertyColorController();

    uint32_t value;  // 50
};

BSEffectShaderPropertyColorController::BSEffectShaderPropertyColorController() : value(0)
{
}
}   // namespace ns_BSEffectShaderPropertyColorController_ctor

// @f4 0x1428c6410  bsshader/BSEffectShaderPropertyColorController.cpp:141
namespace ns_BSEffectShaderPropertyColorController_Update {
// src: RTTI (BSEffectShaderPropertyColorController, virtual slot 42 = Update).
// Samples the color interpolator, clamps negative channels to zero and writes
// the color to the effect material's base color or to the property at the
// variable's offset.

struct NiColor
{
    float r, g, b;
    NiColor() : r(0), g(0), b(0) {}
};

struct NiInterpolator;
struct BSEffectShaderProperty;

struct NiInterpolatorVtbl
{
    void* slots0[42];
    bool (*Update)(NiInterpolator* self, float time, BSEffectShaderProperty* target, NiColor* value); // +0x150
    void* slots43[14];
    bool (*AlwaysUpdate)(NiInterpolator* self); // +0x1c8
};

struct NiInterpolator
{
    NiInterpolatorVtbl* vtbl;
};

struct BSEffectShaderMaterial
{
    uint8_t pad0[0x48];
    float baseColorR;   // +0x48
    float baseColorG;   // +0x4c
    float baseColorB;   // +0x50
};

struct BSEffectShaderProperty
{
    void* vtbl;
    uint8_t pad8[0x50];
    BSEffectShaderMaterial* material;   // +0x58
};

struct NiUpdateData
{
    float time;
};

struct BSEffectShaderPropertyColorController
{
    void* vtbl;
    uint8_t pad8[8];
    uint16_t flags;             // +0x10
    uint8_t pad12[0x1e];
    float scaledTime;           // +0x30
    uint8_t pad34[4];
    BSEffectShaderProperty* target; // +0x38
    uint8_t pad40[8];
    NiInterpolator* interp;     // +0x48
    uint32_t variable;          // +0x50

    void Update(NiUpdateData& data);
};

extern float NiInterpController_INVALID_TIME;
extern uint32_t BSEffectShaderPropertyColorController_uiOffsetTableA[];
bool NiTimeController_DontDoUpdate(BSEffectShaderPropertyColorController* self, float time);

void BSEffectShaderPropertyColorController::Update(NiUpdateData& UpdateData)
{
    if ((bool)((flags >> 5) & 1))
    {
        scaledTime = NiInterpController_INVALID_TIME;
    }
    else if (NiTimeController_DontDoUpdate(this, UpdateData.time))
    {
        if (!interp || !interp->vtbl->AlwaysUpdate(interp))
            return;
    }
    if (!interp)
        return;
    NiColor col;
    if (interp->vtbl->Update(interp, scaledTime, target, &col))
    {
        if (!(col.r >= 0.0f))
            col.r = 0.0f;
        if (!(col.g >= 0.0f))
            col.g = 0.0f;
        if (!(col.b >= 0.0f))
            col.b = 0.0f;
        uint32_t var = variable;
        if (var == 0)
        {
            BSEffectShaderProperty* prop = target;
            prop->material->baseColorR = col.r;
            prop->material->baseColorG = col.g;
            prop->material->baseColorB = col.b;
        }
        else
        {
            uint32_t offset = BSEffectShaderPropertyColorController_uiOffsetTableA[var];
            *(NiColor*)((uint8_t*)target + offset) = col;
        }
    }
}
}   // namespace ns_BSEffectShaderPropertyColorController_Update

// @f4 0x1428c6560  bsshader/BSEffectShaderPropertyColorController.cpp:184
extern unsigned int BSEffectShaderPropertyColorController_uiOffsetTableA;

void BSEffectShaderPropertyColorController_InitSDM()
{
    BSEffectShaderPropertyColorController_uiOffsetTableA = 0xffffffff;
}

// @f4 0x1428c6580  bsshader/BSEffectShaderPropertyColorController.cpp:122
namespace ns_BSEffectShaderPropertyColorController_InterpTargetIsCorrectType {
struct TypeInfo { const char* name; const TypeInfo* base; };
extern TypeInfo BSEffectShaderProperty_ms_RTTI;
struct NiObjectNET
{
    virtual void slot0();
    virtual void DeleteThis();
    virtual TypeInfo* GetType();
};
struct BSEffectShaderPropertyColorController
{
    bool BSEffectShaderPropertyColorController_InterpTargetIsCorrectType(NiObjectNET* target) const;
};
bool BSEffectShaderPropertyColorController::BSEffectShaderPropertyColorController_InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (pkTarget)
    {
        const TypeInfo* type = pkTarget->GetType();
        if (type)
        {
            do
            {
                if (type == &BSEffectShaderProperty_ms_RTTI)
                    return true;
                type = type->base;
            } while (type);
        }
    }
    return false;
}
}   // namespace ns_BSEffectShaderPropertyColorController_InterpTargetIsCorrectType

// @f4 0x1428c65d0  bsshader/BSEffectShaderPropertyColorController.cpp:132
namespace ns_BSEffectShaderPropertyColorController_GetTargetPoint3Value {

extern const uint32_t BSEffectShaderPropertyColorController_uiOffsetTableA[];

struct BSEffectShaderPropertyColorController {
    char unknown0[0x38];
    const unsigned char* property;
    char unknown1[0x10];
    uint32_t colorIndex;

    void GetTargetPoint3Value(NiPoint3& color) const;
};

void BSEffectShaderPropertyColorController::GetTargetPoint3Value(NiPoint3& kValue) const
{
    const uint32_t offset = BSEffectShaderPropertyColorController_uiOffsetTableA[colorIndex];
    const NiPoint3& source = *reinterpret_cast<const NiPoint3*>(property + offset);
    kValue.x = source.x;
    kValue.y = source.y;
    kValue.z = source.z;
}
}   // namespace ns_BSEffectShaderPropertyColorController_GetTargetPoint3Value

// @f4 0x1428c6600  bsshader/BSEffectShaderPropertyColorController.cpp:24
namespace ns_CreateNS_BSEffectShaderPropertyColorController_Create {
void BSEffectShaderPropertyColorController_CreateObject();

void CreateNS_BSEffectShaderPropertyColorController_Create(void)
{
    BSEffectShaderPropertyColorController_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSEffectShaderPropertyColorController_Create

// @f4 0x1428c6610
namespace ns_BSEffectShaderPropertyColorController_dtor {
struct NiInterpolator
{
	virtual ~NiInterpolator() {}
	virtual void DeleteThis() {}
	long m_uiRefCount;

	void DecRef()
	{
		if ( _InterlockedDecrement( &m_uiRefCount ) == 0 )
		{
			DeleteThis();
		}
	}
};

struct BSEffectShaderPropertyColorController
{
	uint64_t unk_field_1;
	uint64_t unk_field_2;
	uint64_t unk_field_3;
	uint64_t unk_field_4;
	uint64_t unk_field_5;
	uint64_t unk_field_6;
	uint64_t unk_field_7;
	uint64_t m_pkTarget;
	uint64_t m_spNext;
	NiInterpolator* m_spInterpolator;
};

extern "C" void NiTimeController_dtor(void* param);

void BSEffectShaderPropertyColorController_dtor(BSEffectShaderPropertyColorController* container)
{
	NiInterpolator* ptr = container->m_spInterpolator;
	if ( ptr )
	{
		ptr->DecRef();
	}
	NiTimeController_dtor(container);
}
}   // namespace ns_BSEffectShaderPropertyColorController_dtor

// @f4 0x1428c6640
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void NiTimeController_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSEffectShaderPropertyColorController_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[9]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    NiTimeController_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x1428c66b0  bsshader/BSEffectShaderPropertyColorController.h:59
namespace ns_BSEffectShaderPropertyColorController_GetCtlrID {
extern void* BSEffectShaderPropertyColorController_GetCtlrID_pID2Str[];
struct BSEffectShaderPropertyColorController {
    char pad00[0x50];
    uint32_t uiType;  // 50
};

// Looks up the object's kind (+0x50) in the table at 0x1438cb2c0.
void* BSEffectShaderPropertyColorController_GetCtlrID(BSEffectShaderPropertyColorController* object)
{
    return BSEffectShaderPropertyColorController_GetCtlrID_pID2Str[object->uiType];
}
}   // namespace ns_BSEffectShaderPropertyColorController_GetCtlrID

// @f4 0x1428c66c0  bsshader/BSEffectShaderPropertyColorController.h:28
class NiRTTI;
class BSEffectShaderPropertyColorController;
extern const NiRTTI BSEffectShaderPropertyColorController_ms_RTTI;

// src: RTTI identifies the receiver of BSEffectShaderPropertyColorController_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSEffectShaderPropertyColorController_GetRTTI(const BSEffectShaderPropertyColorController*)
{
    return &BSEffectShaderPropertyColorController_ms_RTTI;
}

// @f4 0x1428c66d0  bsshader/BSEffectShaderPropertyColorController.h:102
namespace ns_BSEffectShaderPropertyColorController_QTarget {
extern uint32_t BSEffectShaderPropertyColorController_uiOffsetTableA[];
struct BSEffectShaderPropertyColorController {
    char pad00[0x38];
    char* m_pkTarget;     // 38
    char pad40[0x10];
    uint32_t uiType;  // 50
    char* QTarget();
};

// base (+0x38) plus the offset the table at 0x1467332d8 gives for the kind (+0x50).
char* BSEffectShaderPropertyColorController::QTarget()
{
    return m_pkTarget + BSEffectShaderPropertyColorController_uiOffsetTableA[uiType];
}
}   // namespace ns_BSEffectShaderPropertyColorController_QTarget

// @f4 0x1428c66f0  bsshader/BSEffectShaderPropertyColorController.h:90
namespace ns_BSEffectShaderPropertyColorController_QType {
struct BSEffectShaderPropertyColorController {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t m_pkTarget;
    uint64_t m_spNext;
    uint64_t m_spInterpolator;
    int uiType;
    int QType();
};

int BSEffectShaderPropertyColorController::QType() {
    return uiType;
}
}   // namespace ns_BSEffectShaderPropertyColorController_QType

// @f4 0x1428c6700  bsshader/BSEffectShaderPropertyColorController.h:96
namespace ns_BSEffectShaderPropertyColorController_SetType {
struct BSEffectShaderPropertyColorController {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t m_pkTarget;
    uint64_t m_spNext;
    uint64_t m_spInterpolator;
    int uiType;
    void SetType(unsigned int value);
};

void BSEffectShaderPropertyColorController::SetType(unsigned int auiType) {
    uiType = auiType;
}
}   // namespace ns_BSEffectShaderPropertyColorController_SetType

// @f4 0x142b4fc00  bsshader/BSEffectShaderPropertyColorController.cpp:22
namespace ns_init_BSEffectShaderPropertyColorController_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSEffectShaderPropertyColorController_ms_RTTI;
extern TypeInfo NiPoint3InterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSEffectShaderPropertyColorController type by name.  src: STRING "BSEffectShaderPropertyColorController"
void init_BSEffectShaderPropertyColorController_ms_RTTI()
{
    NiRTTI_ctor(&BSEffectShaderPropertyColorController_ms_RTTI, "BSEffectShaderPropertyColorController", &NiPoint3InterpController_ms_RTTI);
}
}   // namespace ns_init_BSEffectShaderPropertyColorController_ms_RTTI
