// Functions of shared/tesforms/gameplay/BGSFootstep in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <stdint.h>
#include <new>
#include "TESForm.h"
#include "shared/IFormFactory.h"
#include "types/BGSImpactDataSet.h"

// @f4 0x1404a9f80  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int BGSFootstep_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x1404a9fe0  bsmain/Setting.h:728
// BGSFootstep_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t BGSFootstep_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::BGSFootstep_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}

// @f4 0x1404aa020  shared/tesforms/gameplay/BGSFootstep.cpp:27
namespace ns_BGSFootstep_ctor {
struct BSFixedString
{
	char data[0x8];
};

struct BGSFootstep
{
	void** pVtable;
	char pad08[0x12];
	unsigned char cFormType;
	char pad1b[0x5];
	BSFixedString TagString;
	unsigned __int64 pImpactSet;
};
void TESForm_ctor(BGSFootstep* apThis);
extern void* BGSFootstep_vftable[];
void BSFixedString_ctor(void* apThis);

BGSFootstep* BGSFootstep_ctor(BGSFootstep* apThis)
{
	TESForm_ctor(apThis);
	apThis->pVtable = BGSFootstep_vftable;
	BSFixedString_ctor(&apThis->TagString);
	apThis->pImpactSet = 0;
	apThis->cFormType = 0x72;
	return apThis;
}
}   // namespace ns_BGSFootstep_ctor

// @f4 0x1404aa060  shared/tesforms/gameplay/BGSFootstep.cpp:33
namespace ns_BGSFootstep_InitializeData {
// The BGSFootstep vtable.  src: data in the executable
extern "C" char BGSFootstep_vftable[];

// The base-form constructor.  src: traced callee
extern "C" void TESForm_ctor(void* self);

// The base-form destructor.  src: traced callee
extern "C" void TESForm_dtor(void* self);

// The BSFixedString default constructor.  src: traced callee
extern "C" void BSFixedString_ctor(void* str);

// A fixed string (8-byte pointer).  src: reasoned name
struct BSFixedString {
    void* m_pData;
    ~BSFixedString();
};

// Builds and destroys a temporary BGSFootstep.  src: reasoned name
void BGSFootstep_InitializeData()
{
    uint8_t buf[0x30];

    TESForm_ctor(buf);
    *(void**)buf = BGSFootstep_vftable;
    BSFixedString_ctor(buf + 0x20);
    *(uint64_t*)(buf + 0x28) = 0;
    buf[0x1a] = 0x72;

    ((BSFixedString*)(buf + 0x20))->~BSFixedString();
    TESForm_dtor(buf);
}
}   // namespace ns_BGSFootstep_InitializeData

// @f4 0x1404aa330  shared/tesforms/gameplay/BGSFootstep.cpp:87
namespace ns_BGSFootstep_InitItemImpl {
// Finishes initializing a footstep form the first time: unless form flag bit 3 is already set, turns the form ID
// stored in the impact set slot into the impact data set it names, then calls the form step that sets that flag.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    bool TestFlag(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }
    TESFile* GetFile(int index);                                    // name from the shared symbol map
    static void AddCompileIndex(unsigned int& formID, TESFile* file);   // name from the shared symbol map
    static TESForm* TESForm_GetFormByNumericID(uint32_t formID);
    void SetInitialized(bool value);

    unsigned char unknown008[0x8];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
    unsigned char unknown014[0xC];
};


// src: RTTI (BGSFootstep); fields after CommonLibF4 TESForms.h.
class BGSFootstep : public TESForm
{
public:
    void InitItemImpl();

    BSFixedString tagString;
    BGSImpactDataSet* impactSet;
};

void BGSFootstep::InitItemImpl()
{
    if (!TestFlag(3))
    {
        uint32_t itempInt = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(impactSet));
        if (itempInt)
        {
            TESForm::AddCompileIndex(itempInt, GetFile(-1));
            impactSet = dynamic_cast<BGSImpactDataSet*>(TESForm::TESForm_GetFormByNumericID(itempInt));
        }
        SetInitialized(true);
    }
}
}   // namespace ns_BGSFootstep_InitItemImpl

// @f4 0x1404aa3a0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSFootstep_114_ctor {
class BGSFootstep;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void *factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void *factory);

template <class Form, uint32_t Type> class ConcreteFormFactory {
public:
  ConcreteFormFactory(const char *name);
  virtual ~ConcreteFormFactory();
  const char *name;
};

// src: RTTI for ConcreteFormFactory<BGSFootstep, 114>; registers the named form
// factory.
template <>
ConcreteFormFactory<BGSFootstep, 114>::ConcreteFormFactory(const char *name)
    : name(name) {
  IFormFactory_RegisterFormFactory(114, this);
}
}   // namespace ns_ConcreteFormFactory_BGSFootstep_114_ctor

// @f4 0x1404aa410  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSFootstep_114_dtor {
class BGSFootstep;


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
ConcreteFormFactory<BGSFootstep, 114>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(114);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSFootstep_114_dtor

// @f4 0x1404aa470
namespace ns_BGSFootstep_dtor {
struct BGSFootstep {
    uint8_t pad0[0x20];
    uintptr_t vtable;
};

void BSFixedString_dtor(BGSFootstep* obj);
void TESForm_dtor(BGSFootstep* obj);

void BGSFootstep_dtor(BGSFootstep* obj)
{
    BSFixedString_dtor(reinterpret_cast<BGSFootstep*>(reinterpret_cast<uintptr_t>(obj) + 0x20));
    TESForm_dtor(obj);
}
}   // namespace ns_BGSFootstep_dtor

// @f4 0x1404aa490
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSFootstep_114_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSFootstep;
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

ConcreteFormFactory<BGSFootstep, 114>* ConcreteFormFactory_BGSFootstep_114_scalar_deleting_dtor(ConcreteFormFactory<BGSFootstep, 114>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSFootstep, 114>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSFootstep_114_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404aa500
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSFootstep_114_73_6_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSFootstep;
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

ConcreteFormFactory<BGSFootstep, 114>* ConcreteObjectFormFactory_BGSFootstep_114_73_6_scalar_deleting_dtor(ConcreteFormFactory<BGSFootstep, 114>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSFootstep, 114>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSFootstep_114_73_6_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404aa570
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* ptr);
void TESForm_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BGSFootstep_scalar_deleting_dtor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 0x20);
    TESForm_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x1404aa5e0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSFootstep_114_Create {
// src: the import's mangled name
class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

extern void* BGSFootstep_vftable[]; // ??_7BGSFootstep@@6B@

class BGSFootstep;
void TESForm_ctor(BGSFootstep* form) throw(); // TESForm constructor

// src: Bethesda's BSFixedString
struct BSFixedString
{
    void BSFixedString_ctor() throw(); // default constructor
    void* data;
};

// src: RTTI
class BGSImpactDataSet;
class BGSFootstep
{
public:
    BGSFootstep() throw()
    {
        TESForm_ctor(this);
        vtable = BGSFootstep_vftable;
        tag.BSFixedString_ctor();
        impactSet = NULL;
        formType = 0x72;
    }

    void**        vtable;      // 0x00
    uint8_t       unk08[0x12];
    uint8_t       formType;    // 0x1A
    uint8_t       unk1B[5];
    BSFixedString tag;         // 0x20
    BGSImpactDataSet*         impactSet;   // 0x28
};

// The form factory's create function: allocates and constructs a BGSFootstep.
BGSFootstep* ConcreteFormFactory_BGSFootstep_114_Create()
{
    void* memory = MemoryManager::GetSingleton().Allocate(sizeof(BGSFootstep), 0, false);
    return new (memory) BGSFootstep();
}
}   // namespace ns_ConcreteFormFactory_BGSFootstep_114_Create

// @f4 0x1404aa660  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSFootstep_114_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSFootstep factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSFootstepFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x72);
}
}   // namespace ns_ConcreteFormFactory_BGSFootstep_114_GetFormID

// @f4 0x1404aa670  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSFootstep_114_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSFootstep_114_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSFootstep_114_GetFormName

// @f4 0x1404aa680  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSFootstep_114_73_6_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSFootstep factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSFootstepFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSFootstep_114_73_6_GetObjectCategory

// @f4 0x1404aa690  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSFootstep_114_73_6_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSFootstep_114_73_6_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSFootstep_114_73_6_GetObjectName

// @f4 0x1404aa6a0  shared/formcomponents/TESForm.h:234
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSFootstep factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSFootstepFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x49);
}

// @f4 0x1404aa6b0  shared/tesforms/gameplay/BGSFootstep.h:34
namespace ns_BGSFootstep_SetImpactSet {
class BGSImpactDataSet;
struct BGSFootstep {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t TagString;
    void* pImpactSet;
    void SetImpactSet(BGSImpactDataSet* value);
};

void BGSFootstep::SetImpactSet(BGSImpactDataSet* apImpactSet) {
    pImpactSet = apImpactSet;
}
}   // namespace ns_BGSFootstep_SetImpactSet

// @f4 0x1404aa6c0  shared/tesforms/gameplay/BGSFootstep.h:31
struct BGSFootstep;

struct BGSFootstep
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    void SetTag();
};

void BSFixedString_operator_assign(void*);

void BGSFootstep::SetTag()
{
    BSFixedString_operator_assign(&m20);
}

// @f4 0x1429cfc40  shared/tesforms/gameplay/BGSFootstep.cpp:21
namespace ns_init_sFootstepFactory {
extern void* sFootstepFactory;
extern void* ConcreteObjectFormFactory_BGSFootstep_114_73_6_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sFootstepFactory();
int atexit_atonexit(void (*apFunc)());

void init_sFootstepFactory()
{
	IFormFactory_RegisterFormFactory(0x72, &sFootstepFactory);
	sFootstepFactory = ConcreteObjectFormFactory_BGSFootstep_114_73_6_vftable;
	atexit_atonexit(atexit_sFootstepFactory);
}
}   // namespace ns_init_sFootstepFactory

// @f4 0x142b6b990
namespace ns_atexit_sFootstepFactory {
// Registers the BGSFootstep form factory and hands the registered factory to
// the form-manager setup routine.  src: RTTI (ConcreteFormFactory<BGSFootstep>
// vtable referenced here) and the callee addresses.

extern void* sFootstepFactory;       // global BGSFootstep factory slot
extern char ConcreteFormFactory_BGSFootstep_114_vftable[];      // vtable of ConcreteFormFactory<BGSFootstep, 0xHC>

void IFormFactory_UnregisterFormFactory(unsigned char formType);
void IFormFactory_dtor(void* factory);

void atexit_sFootstepFactory()
{
    sFootstepFactory = ConcreteFormFactory_BGSFootstep_114_vftable;
    IFormFactory_UnregisterFormFactory(0x72);
    IFormFactory_dtor(&sFootstepFactory);
}
}   // namespace ns_atexit_sFootstepFactory
