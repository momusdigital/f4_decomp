// Functions of shared/tesforms/objects/TESObjectANIO in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "shared/IFormFactory.h"

// @f4 0x14032d4d0  shared/tesforms/objects/TESObjectANIO.cpp:29
namespace ns_TESObjectANIO_ctor {
struct TESObjectANIO;

struct TESObjectANIO
{
    void* m0; // +0x0
    uint8_t pad8[0x12];
    unsigned char cFormType; // +0x1a
    uint8_t pad1b[0x5];
    void* m20; // +0x20
    uint8_t pad28[0x38];
    unsigned char m60; // +0x60
    uint8_t pad61[0x7];
    unsigned char m68; // +0x68
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char TESObjectANIO_vftable_TESForm[];
extern unsigned char TESObjectANIO_vftable_BGSModelMaterialSwap[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BGSModelMaterialSwap_ctor(void*);
void* TESForm_ctor(void*);
void* BSFixedString_ctor(void*);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_assign(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void* TESObjectANIO_ctor(TESObjectANIO* apArg1)
{
    TESForm_ctor(apArg1);
    BGSModelMaterialSwap_ctor(&apArg1->m20);
    apArg1->m0 = TESObjectANIO_vftable_TESForm;
    apArg1->m20 = TESObjectANIO_vftable_BGSModelMaterialSwap;
    BSFixedString_ctor(&apArg1->m60);
    BSFixedString_ctor(&apArg1->m68);
    apArg1->cFormType = 0x56;
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_operator_assign(&apArg1->m68, BSFixedString_QEmptyString_empty);
    return apArg1;
}
}   // namespace ns_TESObjectANIO_ctor

// @f4 0x14032d570  shared/tesforms/objects/TESObjectANIO.cpp:36
uint64_t TESForm_ClearData();
uint64_t BSFixedString_dtor(uint64_t);
uint64_t BGSModelMaterialSwap_dtor(uint64_t);
uint64_t TESForm_dtor(uint64_t);

extern unsigned char TESObjectANIO_vftable_TESForm[];
extern unsigned char TESObjectANIO_vftable_BGSModelMaterialSwap[];

uint64_t TESObjectANIO_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(TESObjectANIO_vftable_TESForm);
    *reinterpret_cast<uint64_t*>(self + 0x20) = reinterpret_cast<uintptr_t>(TESObjectANIO_vftable_BGSModelMaterialSwap);
    TESForm_ClearData();
    BSFixedString_dtor(self + 0x68);
    BSFixedString_dtor(self + 0x60);
    BGSModelMaterialSwap_dtor(self + 0x20);
    return TESForm_dtor(self);
}

// @f4 0x14032d900  shared/tesforms/objects/TESObjectANIO.cpp:42
namespace ns_TESObjectANIO_InitItemImpl {
// Initializes the animated object's form once: when it is not yet initialized, SetInitialized is called with true.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESForm), members after CommonLibF4 TESForms.h
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    bool IsInitialized() const { return (formFlags & (1u << 3)) != 0; }   // src: CommonLibF4 TESForms.h
    void SetInitialized(bool value);

    TESFileArray* sourceFiles;      // 08 (TESFileContainer)
    uint32_t formFlags;     // 10
    uint32_t formID;        // 14
};

// src: RTTI (TESObjectANIO; TESForm first)
class TESObjectANIO : public TESForm
{
public:
    void InitItemImpl();   // src: CommonLibF4 TESForms.h (TESForm slot 16; vtable from the f4decomp symbol map)
};

void TESObjectANIO::InitItemImpl()
{
    if (!IsInitialized())
        SetInitialized(true);
}
}   // namespace ns_TESObjectANIO_InitItemImpl

// @f4 0x14032d9c0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESObjectANIO_86_ctor {
class TESObjectANIO;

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
ConcreteFormFactory<TESObjectANIO, 86>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(86, this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectANIO_86_ctor

// @f4 0x14032da30  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESObjectANIO_86_dtor {
class TESObjectANIO;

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
ConcreteFormFactory<TESObjectANIO, 86>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(86);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectANIO_86_dtor

// @f4 0x14032daa0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESObjectANIO_86_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectANIO;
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

ConcreteFormFactory<TESObjectANIO, 86>* ConcreteFormFactory_TESObjectANIO_86_scalar_deleting_dtor(ConcreteFormFactory<TESObjectANIO, 86>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectANIO, 86>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESObjectANIO_86_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14032db10
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESObjectANIO_86_28_4_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectANIO;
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

ConcreteFormFactory<TESObjectANIO, 86>* ConcreteObjectFormFactory_TESObjectANIO_86_28_4_scalar_deleting_dtor(ConcreteFormFactory<TESObjectANIO, 86>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectANIO, 86>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectANIO_86_28_4_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14032db80
namespace ns_TESObjectANIO_scalar_deleting_dtor {
struct MemoryManager;
struct StringEntry;
struct MaterialSwap;
class TESObjectANIO;

struct ModelComponent
{
    const void* dispatchTable;
    StringEntry* meshPath;
    void* textureData;
    void* modelData;
    void* textureSwaps;
    uint32_t textureSwapCount;
    uint32_t modelFlags;
    MaterialSwap* materialSwap;
    void* modelCache;
};

extern const void* TESObjectANIO_vftable_BGSModelMaterialSwap;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void TESForm_ClearData(TESObjectANIO* object);
void BSFixedString_dtor(StringEntry** string);
void BGSModelMaterialSwap_dtor(ModelComponent* model);
void TESForm_dtor(TESObjectANIO* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

class TESFileArray;
class TESObjectANIO
{
public:
    virtual ~TESObjectANIO()
    {
        model.dispatchTable = &TESObjectANIO_vftable_BGSModelMaterialSwap;
        TESForm_ClearData(this);
        BSFixedString_dtor(&animationName);
        BSFixedString_dtor(&attachmentName);
        BGSModelMaterialSwap_dtor(&model);
        TESForm_dtor(this);
    }

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formState;
    ModelComponent model;
    StringEntry* attachmentName;
    StringEntry* animationName;
};

TESObjectANIO* TESObjectANIO_scalar_deleting_dtor(TESObjectANIO* object, uint32_t flags)
{
    object->TESObjectANIO::~TESObjectANIO();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_TESObjectANIO_scalar_deleting_dtor

// @f4 0x14032dc20  shared/formcomponents/TESForm.h:210
class MemoryManager;
class TESObjectANIO;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectANIO* TESObjectANIO_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectANIO, static_cast<ENUM_FORM_ID>(86)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectANIO* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectANIO* ConcreteFormFactory<TESObjectANIO, static_cast<ENUM_FORM_ID>(86)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x70;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return TESObjectANIO_ctor(storage);
    }
    return nullptr;
}

// @f4 0x14032dc70  shared/tesforms/objects/TESObjectANIO.h:63
namespace ns_TESObjectANIO_GetFormEditorID {
extern const char str_empty[]; // the shared empty string ""

// src: modding community (BSFixedString-style string holder)
const char* BSFixedString_QString(void* str);

// src: RTTI
class TESObjectANIO
{
public:
    const char* GetFormEditorID();

    uint8_t unk00[0x60];
    uint8_t animFile[0x10]; // 0x60
};

// Virtual slot 58: the animation file name, or "" when none is set.
const char* TESObjectANIO::GetFormEditorID()
{
    if (BSFixedString_QString(animFile))
    {
        return BSFixedString_QString(animFile);
    }
    return str_empty;
}
}   // namespace ns_TESObjectANIO_GetFormEditorID

// @f4 0x14032dcb0  shared/tesforms/objects/TESObjectANIO.h:61
namespace ns_TESObjectANIO_GetFormEditorIDLength {
struct TESObjectANIO;

struct TESObjectANIO
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

int BSFixedString_QLength(void*);

void TESObjectANIO_GetFormEditorIDLength(TESObjectANIO* apArg1)
{
    BSFixedString_QLength(&apArg1->m60);
}
}   // namespace ns_TESObjectANIO_GetFormEditorIDLength

// @f4 0x14032dcc0  shared/formcomponents/TESForm.h:219
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectANIO factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectANIOFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x56);
}

// @f4 0x14032dcd0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESObjectANIO_86_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESObjectANIO_86_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESObjectANIO_86_GetFormName

// @f4 0x14032dce0  shared/formcomponents/TESForm.h:235
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectANIO factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectANIOFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}

// @f4 0x14032dcf0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESObjectANIO_86_28_4_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESObjectANIO_86_28_4_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectANIO_86_28_4_GetObjectName

// @f4 0x14032dd00  shared/formcomponents/TESForm.h:234
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, TESObjectANIO factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_TESObjectANIO_86_28_4_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(28);
}

// @f4 0x1429c4e50  shared/tesforms/objects/TESObjectANIO.cpp:24
namespace ns_init_sAnimObjectFactory {
// Static initializer of the TESObjectANIO object factory: constructs it in place (registering it for form type
// 0x56) and registers its exit-time teardown.

class TESObjectANIO;  // src: RTTI
class IFormFactory;

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory* a_factory) throw();

class __declspec(novtable) IFormFactory  // src: RTTI
{
public:
	virtual void* Create();
};

template <class T, int FORM_TYPE>
class __declspec(novtable) ConcreteFormFactory : public IFormFactory  // src: RTTI
{
public:
	ConcreteFormFactory() { IFormFactory_RegisterFormFactory((uint8_t)FORM_TYPE, this); }

	virtual void* Create();
};

template <class T, int FORM_TYPE, int UNK1, int UNK2>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE>  // src: RTTI
{
public:
	virtual void* Create();
};

extern ConcreteObjectFormFactory<TESObjectANIO, 0x56, 0x1C, 4> sAnimObjectFactory;

void atexit_sAnimObjectFactory();
int atexit_atonexit(void (*a_func)());

void init_sAnimObjectFactory()
{
	new (&sAnimObjectFactory) ConcreteObjectFormFactory<TESObjectANIO, 0x56, 0x1C, 4>();
	atexit_atonexit(atexit_sAnimObjectFactory);
}
}   // namespace ns_init_sAnimObjectFactory
