// Functions of shared/tesforms/character/BGSVoiceType in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include <string.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/IFormFactory.h"
#include "fields/BGSVoiceType.h"

// @f4 0x1405a1270  shared/tesforms/character/BGSVoiceType.cpp:43
namespace ns_BGSVoiceType_ctor {
extern uint8_t BGSVoiceType_vftable[];
void TESForm_ctor();

uint64_t * BGSVoiceType_ctor(uint64_t *self)

{
  TESForm_ctor();
  *self = (uint64_t)BGSVoiceType_vftable;
  self[5] = 0;
  *(uint32_t *)(self + 6) = 0;
  *(uint8_t *)(self + 4) = 0;
  ((fields::BGSVoiceType *)self)->cFormType = 0x65;
  return self;
}
}   // namespace ns_BGSVoiceType_ctor

// @f4 0x1405a12b0  shared/tesforms/character/BGSVoiceType.cpp:50
namespace ns_BGSVoiceType_dtor {
struct BGSVoiceType;

struct BGSVoiceType
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 cFormEditorID_pString;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BGSVoiceType_vftable[];
void TESForm_ClearData();
void MemoryManager_UpdateInitState(void*, void*);
void TESForm_dtor(BGSVoiceType*);

void BGSVoiceType_dtor(BGSVoiceType* apThis)
{
	apThis->pVtable = BGSVoiceType_vftable;
	TESForm_ClearData();
	unsigned __int64 u282 = apThis->cFormEditorID_pString;
	if (u282)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u282, false);
	apThis->cFormEditorID_pString = 0;
	}
	TESForm_dtor(apThis);
}
}   // namespace ns_BGSVoiceType_dtor

// @f4 0x1405a1330  shared/tesforms/character/BGSVoiceType.cpp:60
struct PluginFile
{
    int32_t lastError;
    PluginFile* parent;
    unsigned long long map00,map08,map10,map18,map20,map28;
    void* pageCache;
    void* lockedFile;
    void* file;
    void* formUserDataBits;
    void* formVersionBits;
    void* formIDBits;
    char filename[260];
    char directory[260];
    char* buffer;
    uint32_t bufferCapacity;
    uint32_t firstCellOffset;
    uint32_t currentCellOffset;
    void* currentCell;
    uint32_t currentReferenceOffset;
    uint32_t formType;
    uint32_t formSize;
    uint32_t formFlags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t versionControlRevision;
    uint32_t chunkType;
    uint32_t chunkSize;
};


extern __declspec(thread) int etMemContextS;
struct AllocationContext{int previous;void Enter(int n){previous=etMemContextS;etMemContextS=n;}void Leave(){etMemContextS=previous;}};
struct ScratchChunk{void* data;};void MemoryManager_AutoScrapBuffer_ctor_uint64(ScratchChunk*,uint64_t,uint64_t);void MemoryManager_AutoScrapBuffer_dtor(ScratchChunk*);
struct VoiceData{void* owner;void* location;unsigned char rank,minimum,flags,maximum;};
struct Voice{void** dispatch;unsigned long long unk08,unk10,unk18;VoiceData data;bool BGSVoiceType_Load(PluginFile*);};
unsigned TESFile_GetTESForm(PluginFile*);void TESForm_LoadForm(Voice*,PluginFile*);void TESForm_SetInitialized(Voice*,bool);int TESFile_GetTESChunk(PluginFile*);bool TESFile_NextChunk(PluginFile*);bool TESFile_GetChunkData_uint(PluginFile*,void*,unsigned);void TESForm_LoadVMData(Voice*,PluginFile*);void TESForm_LoadSoundTagComponent(Voice*,PluginFile*);void TESFile_GetChunkDataStructStream_ENCOUNTER_ZONE_DATA(PluginFile*,VoiceData*);void BGSMod_Template_Items_Load(void*,PluginFile*);
// src: PC_PDB_2019 0x1405a1330
bool Voice::BGSVoiceType_Load(PluginFile* file){
 if(TESFile_GetTESForm(file)!=0x65)return false;TESForm_LoadForm(this,file);int chunk=TESFile_GetTESChunk(file);
 typedef void(*Read)(Voice*,PluginFile*);typedef void(*Name)(Voice*,const char*);typedef void*(*Template)(Voice*);
 while(chunk){switch(chunk){
 case 0x44414d56:TESForm_LoadVMData(this,file);break;
 case 0x444e424f:reinterpret_cast<Read>(dispatch[43])(this,file);break;
 case 0x44494445:{AllocationContext context;context.Enter(98);ScratchChunk text;MemoryManager_AutoScrapBuffer_ctor_uint64(&text,file->chunkSize,8);char* name=(char*)text.data;TESFile_GetChunkData_uint(file,name,file->chunkSize);reinterpret_cast<Name>(dispatch[59])(this,name);MemoryManager_AutoScrapBuffer_dtor(&text);context.Leave();break;}
 case 0x4d414e44:TESFile_GetChunkData_uint(file,&data,1);break;
 case 0x4554424f:case 0x4c4d424f:case 0x544c424f:{void* t=reinterpret_cast<Template>(dispatch[68])(this);if(t)BGSMod_Template_Items_Load(t,file);break;}
 case 0x50435453:TESForm_LoadSoundTagComponent(this,file);break;
 case 0x4e525450:reinterpret_cast<Read>(dispatch[45])(this,file);break;
 }if(!TESFile_NextChunk(file))break;chunk=TESFile_GetTESChunk(file);}TESForm_SetInitialized(this,true);return true;
}

// @f4 0x1405a1540  shared/tesforms/character/BGSVoiceType.cpp:37
extern "C" {
    extern void* DefaultFemaleVoice_pForm;
    extern void* DefaultMaleVoice_pForm;
}

extern "C" void* BGSVoiceType_QDefaultVoiceType(uint32_t input)
{
    void* result = DefaultFemaleVoice_pForm;

    if (input == 0)
    {
        result = DefaultMaleVoice_pForm;
    }

    return result;
}

// @f4 0x1405a1560  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSVoiceType_101_ctor {
class BGSVoiceType;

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
ConcreteFormFactory<BGSVoiceType, 101>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(101, this);
}
}   // namespace ns_ConcreteFormFactory_BGSVoiceType_101_ctor

// @f4 0x1405a15d0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSVoiceType_101_dtor {
class BGSVoiceType;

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
ConcreteFormFactory<BGSVoiceType, 101>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(101);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSVoiceType_101_dtor

// @f4 0x1405a1630
namespace ns_ConcreteFormFactory_BGSVoiceType_101_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_BGSVoiceType_101_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfBGSVoiceType; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfBGSVoiceType(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_BGSVoiceType_101_vftable;
    IFormFactory_UnregisterFormFactory(101);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSVoiceType_101_scalar_deleting_dtor

// @f4 0x1405a16a0
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_BGSVoiceType_101_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSVoiceType; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSVoiceType(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_BGSVoiceType_101_vftable;
    IFormFactory_UnregisterFormFactory(101);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}

// @f4 0x1405a1710
namespace ns_BGSVoiceType_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSVoiceType_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSVoiceType_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSVoiceType_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSVoiceType_scalar_deleting_dtor

// @f4 0x1405a1770  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSVoiceType_101_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void TESForm_ctor(TESForm*) throw();

class TESFileArray;
class __declspec(novtable) TESForm {
public:
    TESForm() { TESForm_ctor(this); }
    virtual ~TESForm();
    TESFileArray* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

template<class Char, int N> class DynamicMemoryManagementPol {};
template<class Char, int N, template<class, int> class Policy>
class BSStringT : public Policy<Char, N> {
    Char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
};

class BGSVoiceType : public TESForm {
    unsigned char Data;
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
public:
    BGSVoiceType() { formType = 101; Data = 0; }
    virtual ~BGSVoiceType();
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};

template<class Form, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<class Form, int FormID>
// src: PC_PDB_2019 0x1405a1770
TESForm* ConcreteFormFactory<Form, FormID>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Form), 0, false);
    return new (storage) Form;
}

template TESForm* ConcreteFormFactory<BGSVoiceType, 101>::Create();
}   // namespace ns_ConcreteFormFactory_BGSVoiceType_101_Create

// @f4 0x1405a17f0  shared/tesforms/character/BGSVoiceType.h:68
extern const char str_empty[]; // ""

// Reasoned: the name at 0x28, or "" when there is none.
struct BGSVoiceType_GetFormEditorID_Object
{
    const char* BGSVoiceType_GetFormEditorID() const;

    uint8_t     unk00[0x28];
    const char* name; // 0x28
};

const char* BGSVoiceType_GetFormEditorID_Object::BGSVoiceType_GetFormEditorID() const
{
    return (uintptr_t)name >= 1 ? name : str_empty;
}

// @f4 0x1405a1810  shared/formcomponents/TESForm.h:219
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSVoiceType;

const ENUM_FORM_ID kVTYP = static_cast<ENUM_FORM_ID>(0x65);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSVoiceType, kVTYP>*)
{
    return kVTYP;
}

// @f4 0x1405a1820  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSVoiceType_101_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSVoiceType_101_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSVoiceType_101_GetFormName

// @f4 0x1405a1830  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSVoiceType_101_48_5_GetObjectCategory {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSVoiceType;

const OBJECT_CATEGORY_TYPE kBGSVoiceTypeObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    BGSVoiceType, static_cast<ENUM_FORM_ID>(0x65),
    static_cast<OBJECT_TYPE>(48), kBGSVoiceTypeObjectCategory> BGSVoiceTypeObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const BGSVoiceTypeObjectFactory*)
{
    return kBGSVoiceTypeObjectCategory;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSVoiceType_101_48_5_GetObjectCategory

// @f4 0x1405a1840  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSVoiceType_101_48_5_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSVoiceType_101_48_5_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSVoiceType_101_48_5_GetObjectName

// @f4 0x1405a1850  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSVoiceType_101_48_5_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSVoiceType;

const OBJECT_TYPE kBGSVoiceTypeObjectType = static_cast<OBJECT_TYPE>(48);
typedef ConcreteObjectFormFactory<
    BGSVoiceType, static_cast<ENUM_FORM_ID>(0x65),
    kBGSVoiceTypeObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> BGSVoiceTypeObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSVoiceTypeObjectFactory*)
{
    return kBGSVoiceTypeObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSVoiceType_101_48_5_GetObjectType

// @f4 0x1405a1860  shared/tesforms/character/BGSVoiceType.h:65
namespace ns_BGSVoiceType_SetFormEditorID {
// Sets a voice type's editor ID: the string takes a copy of the text (its length measured).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h and BSStringT.h.
template <class CharT>
class BSStringT
{
public:
    void Set(const CharT* string, uint32_t length);   // copies the text; a length of 0 measures it

    CharT* _data;
    uint16_t _size;
    uint16_t _capacity;
};

// src: RTTI (BGSVoiceType)
class BGSVoiceType
{
public:
    virtual ~BGSVoiceType();
    bool SetFormEditorID(const char* editorID);   // SetFormEditorID (src: CommonLibF4 TESForms.h, slot 0x3B)

    unsigned char unknown008[0x20];
    BSStringT<char> formEditorID;
};

bool BGSVoiceType::SetFormEditorID(const char* apEditorID)
{
    formEditorID.Set(apEditorID, 0);
    return true;
}
}   // namespace ns_BGSVoiceType_SetFormEditorID

// @f4 0x1429d5670  shared/tesforms/character/BGSVoiceType.cpp:32
namespace ns_init_DefaultFemaleVoice {
extern unsigned char DefaultFemaleVoice[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_DefaultFemaleVoice();

void init_DefaultFemaleVoice()
{
    BGSDefaultObject_ctor(DefaultFemaleVoice, "DefaultFemaleVoice_DO", 0x65, "Default female voice type.");
    atexit_atonexit(atexit_DefaultFemaleVoice);
}
}   // namespace ns_init_DefaultFemaleVoice

// @f4 0x1429d56b0  shared/tesforms/character/BGSVoiceType.cpp:33
extern unsigned char DefaultMaleVoice[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_DefaultMaleVoice();

void init_DefaultMaleVoice()
{
    BGSDefaultObject_ctor(DefaultMaleVoice, "DefaultMaleVoice_DO", 0x65, "Default male voice type.");
    atexit_atonexit(atexit_DefaultMaleVoice);
}

// @f4 0x1429d56f0  shared/tesforms/character/BGSVoiceType.cpp:28
namespace ns_init_sVoiceTypeFactory {
extern void* sVoiceTypeFactory;
extern void* ConcreteObjectFormFactory_BGSVoiceType_101_48_5_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sVoiceTypeFactory();
int atexit_atonexit(void (*apFunc)());

void init_sVoiceTypeFactory()
{
	IFormFactory_RegisterFormFactory(0x65, &sVoiceTypeFactory);
	sVoiceTypeFactory = ConcreteObjectFormFactory_BGSVoiceType_101_48_5_vftable;
	atexit_atonexit(atexit_sVoiceTypeFactory);
}
}   // namespace ns_init_sVoiceTypeFactory

// @f4 0x142b6e100
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultFemaleVoice;
void BGSDefaultObject_dtor(void *object);

void atexit_DefaultFemaleVoice() { BGSDefaultObject_dtor(&DefaultFemaleVoice); }

// @f4 0x142b6e110
namespace ns_atexit_DefaultMaleVoice {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultMaleVoice;
void BGSDefaultObject_dtor(void *object);

void atexit_DefaultMaleVoice() { BGSDefaultObject_dtor(&DefaultMaleVoice); }
}   // namespace ns_atexit_DefaultMaleVoice
