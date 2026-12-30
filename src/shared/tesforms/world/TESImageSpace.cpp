// Functions of shared/tesforms/world/TESImageSpace in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "shared/IFormFactory.h"
#include "shared/NiColor.h"

// @f4 0x1403995e0  shared/tesforms/world/TESImageSpace.cpp:31
namespace ns_TESImageSpace_ctor {
// addr: 0x1403995e0
// src: PC_PDB_2019 0x1403995e0
// src: RTTI class TESImageSpace (TESImageSpace constructor; member names follow the image space data layout)

extern void TESForm_ctor(void* self);   // TESForm constructor
extern void ImageSpaceBaseData_ctor(void* self);   // ImageSpaceBaseData constructor
extern void TESTexture_ctor(void* self);   // TESTexture constructor
extern void* TESImageSpace_vftable[];            // TESImageSpace vftable


struct ImageSpaceHDR
{
    float eyeAdaptSpeed;
    float bloomBlurRadius;
    float bloomThreshold;
    float bloomScale;
    float receiveBloomThreshold;
    float white;
    float sunlightScale;
    float skyScale;
    float eyeAdaptStrength;
};

struct ImageSpaceCinematic
{
    float saturation;
    float brightness;
    float contrast;
};

struct ImageSpaceTint
{
    float amount;
    NiColor color;
};

struct ImageSpaceDepthOfField
{
    float strength;
    float distance;
    float range;
    float vignetteRadius;
    float vignetteStrength;
    uint32_t mode;
};

struct ImageSpaceBaseData
{
    ImageSpaceHDR hdr;
    ImageSpaceCinematic cinematic;
    ImageSpaceTint tint;
    ImageSpaceDepthOfField dof;
};

class NiTexture;
struct TESImageSpace
{
    void** vtable;
    uint8_t pad08[0x12];
    uint8_t cFormType;
    uint8_t pad1b[0x05];
    ImageSpaceBaseData Data;   // 20
    uint8_t lutTexture[0x10];            // 78 TESTexture
    NiTexture* spLutTexture;                  // 88 NiPointer<NiTexture>
};

TESImageSpace* TESImageSpace_ctor(TESImageSpace* self)
{
    TESForm_ctor(self);
    self->vtable = TESImageSpace_vftable;
    ImageSpaceBaseData_ctor(&self->Data);
    TESTexture_ctor(self->lutTexture);
    self->spLutTexture = 0;
    self->cFormType = 0x5c;
    NiColor* tintColor = &self->Data.tint.color;
    tintColor->r = 0.0f;
    tintColor->g = 0.0f;
    tintColor->b = 0.0f;
    self->Data.hdr.eyeAdaptSpeed = 3.0f;
    self->Data.hdr.bloomBlurRadius = 7.0f;
    self->Data.hdr.bloomThreshold = 0.6f;
    self->Data.hdr.bloomScale = 0.5f;
    self->Data.hdr.receiveBloomThreshold = 0.15f;
    self->Data.hdr.white = 0.15f;
    self->Data.hdr.skyScale = 1.5f;
    self->Data.hdr.sunlightScale = 1.8f;
    self->Data.hdr.eyeAdaptStrength = 3.0f;
    self->Data.cinematic.saturation = 0.9f;
    self->Data.cinematic.brightness = 1.5f;
    self->Data.cinematic.contrast = 1.1f;
    self->Data.tint.amount = 0.0f;
    self->Data.dof.strength = 0.0f;
    self->Data.dof.distance = 0.0f;
    self->Data.dof.range = 0.0f;
    self->Data.dof.vignetteStrength = 0.0f;
    self->Data.dof.mode = 0;
    return self;
}
}   // namespace ns_TESImageSpace_ctor

// @f4 0x1403996a0  shared/tesforms/world/TESImageSpace.cpp:43
namespace ns_TESImageSpace_dtor {
struct TESImageSpace;
struct NiTexture;

struct TESImageSpace
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    unsigned char m78; // +0x78
    uint8_t pad79[0xf];
    NiTexture* spLutTexture; // +0x88
};

struct NiTexture
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern unsigned char TESImageSpace_vftable[];
void TESForm_dtor(void*);
void TESForm_ClearData(void*);
void TESTexture_dtor(void*);

void TESImageSpace_dtor(TESImageSpace* apArg1)
{
    apArg1->m0 = TESImageSpace_vftable;
    if (apArg1->spLutTexture != 0)
    {
        NiTexture* value = apArg1->spLutTexture;
        apArg1->spLutTexture = 0;
        long count0 = _InterlockedDecrement((long*)&value->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis();
        }
    }
    TESForm_ClearData(apArg1);
    if (apArg1->spLutTexture != 0)
    {
        NiTexture* value4 = apArg1->spLutTexture;
        if (_InterlockedDecrement((long*)&apArg1->spLutTexture->m_uiRefCount) == 0)
        {
            value4->DeleteThis();
        }
    }
    TESTexture_dtor(&apArg1->m78);
    TESForm_dtor(apArg1);
}
}   // namespace ns_TESImageSpace_dtor

// @f4 0x140399b20  shared/tesforms/world/TESImageSpace.cpp:51
namespace ns_TESImageSpace_InitializeData {
#pragma pack(push, 1)
struct TESImageSpace
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned __int64 u4c;
	unsigned __int64 u54;
	unsigned __int64 u5c;
	unsigned __int64 u64;
	char pad6c[0x4];
	unsigned __int64 u70;
};
#pragma pack(pop)

void TESImageSpace_InitializeData(TESImageSpace* apThis)
{
	apThis->u20 = 0x40400000;
	apThis->u24 = 0x40e00000;
	apThis->u28 = 0x3f19999a;
	apThis->u2c = 0x3f000000;
	apThis->u30 = 0x3e19999a;
	apThis->u54 = 0;
	apThis->u5c = 0;
	apThis->u64 = 0;
	apThis->u70 = 0;
	apThis->u34 = 0x3e19999a;
	apThis->u3c = 0x3fc00000;
	apThis->u38 = 0x3fe66666;
	apThis->u40 = 0x40400000;
	apThis->u44 = 0x3f666666;
	apThis->u48 = 0x3fc00000;
	apThis->u4c = 0x3f8ccccd;
}
}   // namespace ns_TESImageSpace_InitializeData

// @f4 0x140399b90  shared/tesforms/world/TESImageSpace.cpp:156
namespace ns_TESImageSpace_MakeDefaultInterior {
#pragma pack(push, 1)
struct TESImageSpace
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned __int64 u4c;
	unsigned __int64 u54;
	unsigned __int64 u5c;
	unsigned __int64 u64;
	char pad6c[0x4];
	unsigned __int64 u70;
    void MakeDefaultInterior();
};
#pragma pack(pop)

void TESImageSpace::MakeDefaultInterior()
{
	u20 = 0x40400000;
	u24 = 0x40e00000;
	u28 = 0x3f19999a;
	u2c = 0x3f000000;
	u30 = 0x3e19999a;
	u54 = 0;
	u5c = 0;
	u64 = 0;
	u70 = 0;
	u34 = 0x3e19999a;
	u3c = 0x3fc00000;
	u38 = 0x3fe66666;
	u40 = 0x40400000;
	u44 = 0x3f666666;
	u48 = 0x3fc00000;
	u4c = 0x3f8ccccd;
}
}   // namespace ns_TESImageSpace_MakeDefaultInterior

// @f4 0x140399c00  shared/tesforms/world/TESImageSpace.cpp:161
#pragma pack(push, 1)
struct TESImageSpace
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned __int64 u4c;
	unsigned __int64 u54;
	unsigned __int64 u5c;
	unsigned __int64 u64;
	char pad6c[0x4];
	unsigned __int64 u70;
    void MakeDefaultExterior();
};
#pragma pack(pop)

void TESImageSpace::MakeDefaultExterior()
{
	u20 = 0x40400000;
	u24 = 0x40e00000;
	u28 = 0x3f19999a;
	u2c = 0x3f000000;
	u30 = 0x3e19999a;
	u54 = 0;
	u5c = 0;
	u64 = 0;
	u70 = 0;
	u34 = 0x3e19999a;
	u3c = 0x3fc00000;
	u38 = 0x3fe66666;
	u40 = 0x40400000;
	u44 = 0x3f666666;
	u48 = 0x3fc00000;
	u4c = 0x3f8ccccd;
}

// @f4 0x140399c70  shared/tesforms/world/TESImageSpace.cpp:196
namespace ns_TESImageSpace_GetImagespaceLUTTexture {
// src: PC_PDB_2019 0x140399c70 (declaration types; members are read and written at byte offsets)

extern uint8_t str_empty[];
extern uint8_t str_Textures[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
bool BSStringT_char_1_DynamicMemoryManagementPol_Set(uint8_t*, uint8_t*, uint64_t);
uint32_t BSFixedString_QLength(uint8_t*);
uint8_t* BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(uint8_t*, uint8_t*);
uint8_t* BSFixedString_QString(uint8_t*);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
void BSFixedString_ctor(uint8_t*);
void BSFixedString_ctor_char(uint8_t*, uint8_t*);

uint8_t* TESImageSpace_GetImagespaceLUTTexture(uint8_t* self, uint8_t* a1)
{
    uint64_t strfilename[2];
    uint64_t v0;
    uint32_t length;
    uint8_t* string;
    uint64_t t2;
    length = BSFixedString_QLength((self + 0x80));
    if ((length == 0)) {
        BSFixedString_ctor(a1);
        return a1;
    } else {
        *(uint64_t*)(strfilename) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)strfilename + 0x8) = 0;
        BSStringT_char_1_DynamicMemoryManagementPol_Set(((uint8_t*)strfilename), str_Textures, (uint64_t)0);
        string = BSFixedString_QString((self + 0x80));
        BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(((uint8_t*)strfilename), string);
        t2 = *(uint64_t*)(strfilename);
        BSFixedString_ctor_char(a1, (uint8_t*)((t2 != (uint64_t)0) ? t2 : (uint64_t)str_empty));
        if ((t2 != (uint64_t)0)) {
            if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t2, false);
            v0 = t2;
        } else {
            v0 = (uint64_t)0;
        }
        return a1;
    }
}
}   // namespace ns_TESImageSpace_GetImagespaceLUTTexture

// @f4 0x140399d40  shared/tesforms/world/TESImageSpace.cpp:210
namespace ns_TESImageSpace_GetImageSpaceLUTData {
extern "C" void* TESImageSpace_GetImagespaceLUTTexture(void* self, void* out);
extern "C" void BSFixedString_operator_assign_2(void* self, void* p);
extern "C" void BSFixedString_dtor(void* out);

struct Local { void* a; };

struct Self {
    void* f00; void* f08; void* f10; void* f18; float f20;
};

Self* TESImageSpace_GetImageSpaceLUTData(Self* self, Self* out)
{
    Local local;
    void* p = TESImageSpace_GetImagespaceLUTTexture(self, &local);
    BSFixedString_operator_assign_2(out, p);
    BSFixedString_dtor(&local);
    out->f20 = 1.0f;
    *(long long*)((char*)out + 0x24) = 0;
    *(int*)((char*)out + 0x2c) = 0;
    return out;
}
}   // namespace ns_TESImageSpace_GetImageSpaceLUTData

// @f4 0x140399d90  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESImageSpace_92_ctor {
class TESImageSpace;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESImageSpace, 92>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(92, this);
}
}   // namespace ns_ConcreteFormFactory_TESImageSpace_92_ctor

// @f4 0x140399e00  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESImageSpace_92_dtor {
class TESImageSpace;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESImageSpace, 92>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(92);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESImageSpace_92_dtor

// @f4 0x140399e60
namespace ns_ConcreteFormFactory_TESImageSpace_92_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for TESImageSpace (form type 0x5c).
struct TESImageSpaceFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_TESImageSpace_92_vftable; // ConcreteFormFactory<TESImageSpace, 92> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(TESImageSpaceFormFactory* factory);

// src: RTTI ConcreteFormFactory<TESImageSpace,92> (scalar deleting destructor)
TESImageSpaceFormFactory* TESImageSpaceFormFactory_DeletingDestructor(TESImageSpaceFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_TESImageSpace_92_vftable;
    IFormFactory_UnregisterFormFactory(0x5c);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_TESImageSpace_92_scalar_deleting_dtor

// @f4 0x140399ed0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESImageSpace_92_59_6_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESImageSpace;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESImageSpace, 92>* ConcreteObjectFormFactory_TESImageSpace_92_59_6_scalar_deleting_dtor(ConcreteFormFactory<TESImageSpace, 92>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESImageSpace, 92>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESImageSpace_92_59_6_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140399f40
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESImageSpace_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESImageSpace_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESImageSpace_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x140399fa0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESImageSpace_92_Create {
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void* MemoryManager_Allocate(Cache* cache, int size, int a3, int a4);
void TESImageSpace_ctor(void* entry);

// Allocates a 0xC0-byte cache entry and hands it to the initializer.
void ConcreteFormFactory_TESImageSpace_92_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* entry = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x90, 0, 0);
    if (entry)
        TESImageSpace_ctor(entry);
}
}   // namespace ns_ConcreteFormFactory_TESImageSpace_92_Create

// @f4 0x140399ff0  shared/formcomponents/TESForm.h:219
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESImageSpace factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESImageSpaceFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x5c);
}

// @f4 0x14039a000  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESImageSpace_92_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESImageSpace_92_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESImageSpace_92_GetFormName

// @f4 0x14039a010  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESImageSpace_92_59_6_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESImageSpace factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESImageSpaceFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace ns_ConcreteObjectFormFactory_TESImageSpace_92_59_6_GetObjectCategory

// @f4 0x14039a020  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESImageSpace_92_59_6_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESImageSpace_92_59_6_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESImageSpace_92_59_6_GetObjectName

// @f4 0x14039a030  shared/formcomponents/TESForm.h:234
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESImageSpace factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESImageSpaceFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x3b);
}

// @f4 0x1429cb350  shared/tesforms/world/TESImageSpace.cpp:26
extern void *sImageSpaceFactory;
extern const unsigned __int64 ConcreteObjectFormFactory_TESImageSpace_92_59_6_vftable;

void __fastcall IFormFactory_RegisterFormFactory(unsigned __int8 type, void *factory);
void __fastcall atexit_atonexit(void (*destructor)(void));
void __fastcall atexit_sImageSpaceFactory(void);

void __fastcall init_sImageSpaceFactory(void)
{
	IFormFactory_RegisterFormFactory(0x5Cu, &sImageSpaceFactory);
	sImageSpaceFactory = (void *)&ConcreteObjectFormFactory_TESImageSpace_92_59_6_vftable;
	atexit_atonexit(atexit_sImageSpaceFactory);
}
