// Functions of shared/tesforms/character/BGSIdleMarker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include <string.h>
#include "shared/IFormFactory.h"

// @f4 0x140567a00  shared/tesforms/character/BGSIdleMarker.cpp:37
namespace ns_BGSIdleMarker_ctor {
uint64_t TESBoundObject_ctor();
uint64_t BGSKeywordForm_ctor(uint64_t);
uint64_t TESModel_ctor(uint64_t);
uint64_t BGSIdleCollection_ctor(uint64_t);

extern unsigned char BGSIdleMarker_vftable_TESBoundObject[];
extern unsigned char BGSIdleMarker_vftable_BaseFormComponent[];
extern unsigned char BGSIdleMarker_vftable_IKeywordFormBase[];
extern unsigned char BGSIdleMarker_vftable_TESModel[];
extern unsigned char BGSIdleMarker_vftable_BGSIdleCollection[];

uint64_t BGSIdleMarker_ctor(uint64_t self)
{
    TESBoundObject_ctor();
    BGSKeywordForm_ctor(self + 0x68);
    TESModel_ctor(self + 0x88);
    BGSIdleCollection_ctor(self + 0xb8);
    *reinterpret_cast<uint8_t*>(self + 0x1a) = 0x31;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSIdleMarker_vftable_TESBoundObject);
    *reinterpret_cast<uint64_t*>(self + 0x68) = reinterpret_cast<uintptr_t>(BGSIdleMarker_vftable_BaseFormComponent);
    *reinterpret_cast<uint64_t*>(self + 0x70) = reinterpret_cast<uintptr_t>(BGSIdleMarker_vftable_IKeywordFormBase);
    *reinterpret_cast<uint64_t*>(self + 0x88) = reinterpret_cast<uintptr_t>(BGSIdleMarker_vftable_TESModel);
    *reinterpret_cast<uint64_t*>(self + 0xb8) = reinterpret_cast<uintptr_t>(BGSIdleMarker_vftable_BGSIdleCollection);
    *reinterpret_cast<uint64_t*>(self + 0xd8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0xe0) = static_cast<uint64_t>(0);
    return self;
}
}   // namespace ns_BGSIdleMarker_ctor

// @f4 0x140567ab0  shared/tesforms/character/BGSIdleMarker.cpp:45
namespace ns_BGSIdleMarker_dtor {
uint64_t BGSIdleCollection_dtor(uint64_t);
uint64_t TESModel_dtor(uint64_t);
uint64_t BGSKeywordForm_dtor(uint64_t);
uint64_t TESBoundObject_dtor(uint64_t);

extern unsigned char BGSIdleMarker_vftable_TESBoundObject[];
extern unsigned char BGSIdleMarker_vftable_BaseFormComponent[];
extern unsigned char BGSIdleMarker_vftable_IKeywordFormBase[];
extern unsigned char BGSIdleMarker_vftable_TESModel[];
extern unsigned char BGSIdleMarker_vftable_BGSIdleCollection[];

uint64_t BGSIdleMarker_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 0xb8) - 0xb8) = reinterpret_cast<uintptr_t>(BGSIdleMarker_vftable_TESBoundObject);
    *reinterpret_cast<uint64_t*>((self + 0xb8) - 0x50) = reinterpret_cast<uintptr_t>(BGSIdleMarker_vftable_BaseFormComponent);
    *reinterpret_cast<uint64_t*>((self + 0xb8) - 0x48) = reinterpret_cast<uintptr_t>(BGSIdleMarker_vftable_IKeywordFormBase);
    *reinterpret_cast<uint64_t*>((self + 0xb8) - 0x30) = reinterpret_cast<uintptr_t>(BGSIdleMarker_vftable_TESModel);
    *reinterpret_cast<uint64_t*>((self + 0xb8)) = reinterpret_cast<uintptr_t>(BGSIdleMarker_vftable_BGSIdleCollection);
    BGSIdleCollection_dtor((self + 0xb8));
    TESModel_dtor(self + 0x88);
    BGSKeywordForm_dtor(self + 0x68);
    return TESBoundObject_dtor(self);
}
}   // namespace ns_BGSIdleMarker_dtor

// @f4 0x140567ee0  shared/tesforms/character/BGSIdleMarker.cpp:50
namespace ns_BGSIdleMarker_InitItemImpl {
struct TESForm;

struct ModelNode
{
    void** vtable;
};

union KeywordSlot
{
    uint32_t formID;
    TESForm* form;
};

struct BGSIdleMarker
{
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint32_t flags10;
    uint32_t iFormID;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t pKeywordsA;
    uint64_t unk80;
    ModelNode node88;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t pIdleArray;
    uint64_t unkD0;
    KeywordSlot keyword1;
    KeywordSlot keyword2;

    void InitItemImpl();
};

extern bool bLoadMarkers_uValue_str;
extern void* TESForm_RTTI_Type_Descriptor;   // RTTI type descriptor of TESForm (src: RTTI)
extern void* BGSKeyword_RTTI_Type_Descriptor;   // RTTI type descriptor of BGSKeyword (src: RTTI)

int BSFixedString_QLength(void* object);
void* TESForm_GetFile(BGSIdleMarker* self, int32_t value);
void TESForm_AddCompileIndex(uint32_t* formID, void* handle);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void TESForm_SetInitialized(BGSIdleMarker* self, bool value);

// Runtime helper of the cast operator: object, base offset, source and target type descriptors, is-reference.
extern "C" void* RTDynamicCast(void* object, int32_t baseOffset, void* sourceType, void* targetType, int32_t isReference);

void BGSIdleMarker::InitItemImpl()
{
    uint8_t flags = (uint8_t)(this->flags10 >> 3);
    if (flags & 1)
        return;

    if (bLoadMarkers_uValue_str)
    {
        if (!BSFixedString_QLength(&this->cModel_pData))
            ((void (*)(ModelNode*, const char*))this->node88.vtable[8])(&this->node88, "marker_idle.nif");
    }

    uint32_t formID = this->keyword1.formID;
    if (formID)
    {
        TESForm_AddCompileIndex(&formID, TESForm_GetFile(this, -1));
        this->keyword1.form = (TESForm*)RTDynamicCast(TESForm_GetFormByNumericID(formID), 0, &TESForm_RTTI_Type_Descriptor, &BGSKeyword_RTTI_Type_Descriptor, 0);
    }

    formID = this->keyword2.formID;
    if (formID)
    {
        TESForm_AddCompileIndex(&formID, TESForm_GetFile(this, -1));
        this->keyword2.form = (TESForm*)RTDynamicCast(TESForm_GetFormByNumericID(formID), 0, &TESForm_RTTI_Type_Descriptor, &BGSKeyword_RTTI_Type_Descriptor, 0);
    }

    TESForm_SetInitialized(this, true);
}
}   // namespace ns_BGSIdleMarker_InitItemImpl

// @f4 0x140567ff0  shared/tesforms/character/BGSIdleMarker.cpp:120
namespace ns_BGSIdleMarker_Clone3D {
class MemoryManager;
void BGSIdleMarker_Clone3D(uint8_t *self,uint8_t *a1,uint8_t *a2);
class MemoryManager {
    friend void BGSIdleMarker_Clone3D(uint8_t *self,uint8_t *a1,uint8_t *a2);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern char bLoadMarkers_uValue_str;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void TESBoundObject_Clone3DMarker(uint8_t *, uint8_t *, uint8_t *, uint8_t *, char *, float);

uint64_t BSFixedString_ctor(uint8_t *);
uint64_t BSFixedString_ctor_char(uint8_t *, char *);
void BSFixedString_dtor(uint8_t *);

uint8_t NiObjectNET_SetName_2(uint64_t, uint64_t);
uint64_t BSFadeNode_ctor(uint8_t *);

inline uint32_t decref_17(int64_t * v1, int64_t * v2)
{
    uint32_t count = _InterlockedDecrement((long *)&*v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v2 + 8))(v2);
    }
    return count;
}

void BGSIdleMarker_Clone3D(uint8_t *self,uint8_t *a1,uint8_t *arsp3d)
{
    int64_t *v1;
    int64_t *v2;
    uint64_t v3;
    uint32_t v4;
    char *v5;
    uint8_t *v6;
    uint8_t *this_00;
    int64_t *v7;
    uint64_t v8;
    uint64_t home_20;
    uint8_t s28[16];

    v2 = *(int64_t **)arsp3d;
    v7 = (int64_t *)0x0;
    if (v2 != (int64_t *)0x0) {
        *(uint64_t *)arsp3d = 0;
        v1 = v2 + 1;
        decref_17(v1, v2);
    }
    if (bLoadMarkers_uValue_str != '\0') {
        v4 = ((BSFixedString *)((uint8_t *)(self + 0x90)))->QLength();
        if (v4 != 0) {
            v5 = (char *)(*(uint64_t (**)(uint8_t *))(*(int64_t *)(self + 0x88) + 0x38))(self + 0x88);
        }
        else {
            v5 = "marker_idle.nif";
        }
        v6 = (uint8_t *)BSFixedString_ctor((uint8_t *)(&home_20));
        TESBoundObject_Clone3DMarker(self,(uint8_t *)0x0,arsp3d,v6,v5,1.0f);
        v6 = (uint8_t *)(&home_20);
    }
    else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x1c0, 0x10, true)));
        if (this_00 != (uint8_t *)0x0) {
            v7 = (int64_t *)BSFadeNode_ctor(this_00);
        }
        v2 = *(int64_t **)arsp3d;
        if (v2 != v7) {
            if (v7 != (int64_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v7 + 1));
            }
            *(int64_t **)arsp3d = v7;
            if (v2 != (int64_t *)0x0) {
                v7 = v2 + 1;
                if (_InterlockedDecrement((long *)&*v7) == 0) {
                    (*(void (**)(int64_t *))(*v2 + 8))(v2);
                }
            }
        }
        v3 = *(uint64_t *)arsp3d;
        v5 = (char *)(*(uint64_t (**)(uint8_t *))(*(int64_t *)self + 0x1d0))(self);
        v8 = BSFixedString_ctor_char(s28,v5);
        NiObjectNET_SetName_2(v3,v8);
        v6 = s28;
    }
    BSFixedString_dtor(v6);
    return;
}
}   // namespace ns_BGSIdleMarker_Clone3D

// @f4 0x140568140  shared/tesforms/character/BGSIdleMarker.cpp:145
void TESObject_ClearRequesterHandle();

void BGSIdleMarker_UnClone3D(void)
{
    TESObject_ClearRequesterHandle();
    return;
}

// @f4 0x140568150  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSIdleMarker_49_ctor {
class BGSIdleMarker;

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
ConcreteFormFactory<BGSIdleMarker, 49>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(49, this);
}
}   // namespace ns_ConcreteFormFactory_BGSIdleMarker_49_ctor

// @f4 0x1405681c0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSIdleMarker_49_dtor {
class BGSIdleMarker;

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
ConcreteFormFactory<BGSIdleMarker, 49>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(49);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSIdleMarker_49_dtor

// @f4 0x1405682c0
namespace ns_ConcreteObjectFormFactory_BGSIdleMarker_49_30_4_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSIdleMarker (form type 0x31).
struct BGSIdleMarkerFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_BGSIdleMarker_49_vftable; // ConcreteFormFactory<BGSIdleMarker, 49> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSIdleMarkerFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<BGSIdleMarker, 49, 30, 4> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
BGSIdleMarkerFormFactory* ConcreteObjectFormFactory_BGSIdleMarker_ScalarDeletingDestructor(BGSIdleMarkerFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_BGSIdleMarker_49_vftable;
    IFormFactory_UnregisterFormFactory(0x31);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSIdleMarker_49_30_4_scalar_deleting_dtor

// @f4 0x140568330
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSIdleMarker_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSIdleMarker_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSIdleMarker_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1405683a0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSIdleMarker_49_Create {
class MemoryManager;
class BGSIdleMarker;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSIdleMarker* BGSIdleMarker_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSIdleMarker, static_cast<ENUM_FORM_ID>(49)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSIdleMarker* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSIdleMarker* ConcreteFormFactory<BGSIdleMarker, static_cast<ENUM_FORM_ID>(49)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0xe8;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSIdleMarker_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSIdleMarker_49_Create

// @f4 0x1405683f0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSIdleMarker_49_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSIdleMarker;

const ENUM_FORM_ID kIDLM = static_cast<ENUM_FORM_ID>(0x31);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSIdleMarker, kIDLM>*)
{
    return kIDLM;
}
}   // namespace ns_ConcreteFormFactory_BGSIdleMarker_49_GetFormID

// @f4 0x140568400  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSIdleMarker_49_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSIdleMarker_49_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSIdleMarker_49_GetFormName

// @f4 0x140568410  shared/tesforms/character/BGSIdleMarker.h:52
namespace ns_BGSIdleMarker_GetIgnoredBySandbox {
// src: RTTI .?AVBGSIdleMarker@@; slot 39 of its vtable reads one bit of the marker's flags. Its real name is not known
// yet.
class BGSIdleMarker {
public:
    virtual uint32_t GetIgnoredBySandbox();  // vtable slot 39

    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t pKeywordsA;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unkB0;
    uint64_t unkB8;
    uint8_t flags;  // C0
};

// Returns flag bit 4 of the marker as 0 or 1.
uint32_t BGSIdleMarker::GetIgnoredBySandbox()
{
    return (flags >> 4) & 1;
}
}   // namespace ns_BGSIdleMarker_GetIgnoredBySandbox

// @f4 0x140568420  shared/formcomponents/BGSIdleCollection.h:104
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned char u8;
};

unsigned int BGSIdleCollection_GetNoSandboxAllowed(Object* apThis)
{

	return (apThis->u8 >> 4) & 1;
}

// @f4 0x140568430  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSIdleMarker_49_30_4_GetObjectCategory {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSIdleMarker;

const OBJECT_CATEGORY_TYPE kBGSIdleMarkerObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(4);
typedef ConcreteObjectFormFactory<
    BGSIdleMarker, static_cast<ENUM_FORM_ID>(0x31),
    static_cast<OBJECT_TYPE>(30), kBGSIdleMarkerObjectCategory> BGSIdleMarkerObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const BGSIdleMarkerObjectFactory*)
{
    return kBGSIdleMarkerObjectCategory;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSIdleMarker_49_30_4_GetObjectCategory

// @f4 0x140568440  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSIdleMarker_49_30_4_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSIdleMarker_49_30_4_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSIdleMarker_49_30_4_GetObjectName

// @f4 0x140568450  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSIdleMarker_49_30_4_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSIdleMarker;

const OBJECT_TYPE kBGSIdleMarkerObjectType = static_cast<OBJECT_TYPE>(30);
typedef ConcreteObjectFormFactory<
    BGSIdleMarker, static_cast<ENUM_FORM_ID>(0x31),
    kBGSIdleMarkerObjectType, static_cast<OBJECT_CATEGORY_TYPE>(4)> BGSIdleMarkerObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSIdleMarkerObjectFactory*)
{
    return kBGSIdleMarkerObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSIdleMarker_49_30_4_GetObjectType

// @f4 0x1429d3bf0  shared/tesforms/character/BGSIdleMarker.cpp:32
extern void* sIdleMarkerFactory;
extern void* ConcreteObjectFormFactory_BGSIdleMarker_49_30_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sIdleMarkerFactory();
int atexit_atonexit(void (*apFunc)());

void init_sIdleMarkerFactory()
{
	IFormFactory_RegisterFormFactory(0x31, &sIdleMarkerFactory);
	sIdleMarkerFactory = ConcreteObjectFormFactory_BGSIdleMarker_49_30_4_vftable;
	atexit_atonexit(atexit_sIdleMarkerFactory);
}
