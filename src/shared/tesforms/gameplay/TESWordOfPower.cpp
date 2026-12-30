// Functions of shared/tesforms/gameplay/TESWordOfPower in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include "shared/IFormFactory.h"
#include "shared/ScrapBuffer.h"
#include "shared/BGSLocalizedString.h"

// @f4 0x14055a6c0  shared/tesforms/gameplay/TESWordOfPower.cpp:34
namespace ns_TESWordOfPower_ctor {

struct BGSLocalizedString
{
	char data[0x8];
};

struct TESWordOfPower
{
	void** pVtable;
	char pad08[0x12];
	unsigned char cFormType;
	char pad1b[0x5];
	void** pVtable20;
	BGSLocalizedString strFullName;
	BGSLocalizedString Translation;
};
void TESForm_ctor(TESWordOfPower* apThis);
extern void* TESFullName_vftable[];
void BGSLocalizedString_ctor(void* apThis);
extern void* TESWordOfPower_vftable_TESForm[];
extern void* TESWordOfPower_vftable_TESFullName[];

TESWordOfPower* TESWordOfPower_ctor(TESWordOfPower* apThis)
{
	TESForm_ctor(apThis);
	apThis->pVtable20 = TESFullName_vftable;
	BGSLocalizedString_ctor(&apThis->strFullName);
	apThis->pVtable = TESWordOfPower_vftable_TESForm;
	apThis->pVtable20 = TESWordOfPower_vftable_TESFullName;
	BGSLocalizedString_ctor(&apThis->Translation);
	apThis->cFormType = 0x7a;
	return apThis;
}
}   // namespace ns_TESWordOfPower_ctor

// @f4 0x14055a720  shared/tesforms/gameplay/TESWordOfPower.cpp:40
namespace ns_TESWordOfPower_dtor {

struct BGSLocalizedString
{
	char data[0x8];
};

struct TESWordOfPower
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
	BGSLocalizedString strFullName;
	BGSLocalizedString Translation;
};
extern void* TESWordOfPower_vftable_TESForm[];
extern void* TESWordOfPower_vftable_TESFullName[];
void BSFixedStringCS_dtor(void* apThis);
extern void* BaseFormComponent_vftable[];
void TESForm_dtor(TESWordOfPower* apThis);

void TESWordOfPower_dtor(TESWordOfPower* apThis)
{
	apThis->pVtable = TESWordOfPower_vftable_TESForm;
	apThis->pVtable20 = TESWordOfPower_vftable_TESFullName;
	BSFixedStringCS_dtor(&apThis->Translation);
	BSFixedStringCS_dtor(&apThis->strFullName);
	apThis->pVtable20 = BaseFormComponent_vftable;
	TESForm_dtor(apThis);
}
}   // namespace ns_TESWordOfPower_dtor

// @f4 0x14055a770  shared/tesforms/gameplay/TESWordOfPower.cpp:50
namespace ns_TESWordOfPower_Load {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_FULL = 0x4C4C5546,
    CHUNK_TNAM = 0x4D414E54,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_HNAM = 0x4D414E48,
};

class TESFile
{
public:
    uint8_t GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void BGSMod_Template_Items_Load(TESFile* file);                            // loads an object template chunk
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
    virtual void InitializeData();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadBoundData(TESFile* file);
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf032();
    virtual void vf033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void LoadVMData(TESFile* file);                            // loads VMAD
    void LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID

// src: PC_PDB_2019
class TESFullName
{
public:
    virtual ~TESFullName();
    static void LoadFullNameChunk(TESFullName* fullName, TESFile* file);

    const char* strFullName;        // 08 (a BGSLocalizedString)
};

// src: PC_PDB_2019
class BGSLocalizedString
{
public:
    void LoadChunk(TESFile& file);

    const char* m_data;
};

// src: PC_PDB_2019
class TESWordOfPower : public TESForm, public TESFullName
{
public:
    virtual bool Load(TESFile* file);

    BGSLocalizedString Translation;         // 30 TNAM
};

// src: PC_PDB_2019 (TESWordOfPower::Load)
bool TESWordOfPower::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() != 0x7a)
        return false;
    LoadForm(apFile);
    ChunkID chunk = apFile->GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(apFile);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(apFile->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            apFile->GetChunkData(editorID, apFile->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(apFile);
            break;
        case CHUNK_FULL:
            TESFullName::LoadFullNameChunk(this, apFile);
            break;
        case CHUNK_TNAM:
            Translation.LoadChunk(*apFile);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->BGSMod_Template_Items_Load(apFile);
            break;
        }
        case CHUNK_STCP:
            LoadSoundTagComponent(apFile);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->GetTESChunk();
    }
    TESForm_SetInitialized(true);
    return true;
}
}   // namespace ns_TESWordOfPower_Load

// @f4 0x14055a970  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESWordOfPower_122_ctor {
class TESWordOfPower;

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
ConcreteFormFactory<TESWordOfPower, 122>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(122, this);
}
}   // namespace ns_ConcreteFormFactory_TESWordOfPower_122_ctor

// @f4 0x14055a9e0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESWordOfPower_122_dtor {
class TESWordOfPower;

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
ConcreteFormFactory<TESWordOfPower, 122>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(122);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESWordOfPower_122_dtor

// @f4 0x14055aac0
namespace ns_ConcreteObjectFormFactory_TESWordOfPower_122_78_9_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for TESWordOfPower (form type 0x7a).
struct TESWordOfPowerFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_TESWordOfPower_122_vftable; // ConcreteFormFactory<TESWordOfPower, 122> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(TESWordOfPowerFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<TESWordOfPower, 122, 78, 9> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
TESWordOfPowerFormFactory* ConcreteObjectFormFactory_TESWordOfPower_ScalarDeletingDestructor(TESWordOfPowerFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_TESWordOfPower_122_vftable;
    IFormFactory_UnregisterFormFactory(0x7a);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteObjectFormFactory_TESWordOfPower_122_78_9_scalar_deleting_dtor

// @f4 0x14055ab30
namespace ns_TESWordOfPower_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// TESWordOfPower (src: RTTI)
struct TESWordOfPower {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableTESFullName;
    char member28[8];
    char member30[8];
};

// src: RTTI vtable ??_7BaseFormComponent@@6B@
extern const void* const BaseFormComponent_vftable[];
// src: RTTI vtable ??_7TESWordOfPower@@6B@
extern const void* const TESWordOfPower_vftable_TESForm[];
// src: RTTI vtable ??_7TESWordOfPower@@6BTESFullName@@@
extern const void* const TESWordOfPower_vftable_TESFullName[];
void BSFixedStringCS_dtor(void* object);
void TESForm_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the TESWordOfPower vtable)
TESWordOfPower* TESWordOfPower_ScalarDeletingDestructor(TESWordOfPower* object, uint32_t flags)
{
    object->vtable = TESWordOfPower_vftable_TESForm;
    object->vtableTESFullName = TESWordOfPower_vftable_TESFullName;
    BSFixedStringCS_dtor(object->member30);
    BSFixedStringCS_dtor(object->member28);
    object->vtableTESFullName = BaseFormComponent_vftable;
    TESForm_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESWordOfPower_scalar_deleting_dtor

// @f4 0x14055abc0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESWordOfPower_122_Create {
struct Result1;

struct Member28_Result1
{
	char data[0x8];
};

struct Member30_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	void** pVtable20;
	Member28_Result1 k28;
	Member30_Result1 k30;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* TESFullName_vftable[];
extern void* TESWordOfPower_vftable_TESForm[];
extern void* TESWordOfPower_vftable_TESFullName[];
void MemoryManager_UpdateInitState(void*, void*);
void TESForm_ctor(Result1*);
void BGSLocalizedString_ctor(void*);

Result1* ConcreteFormFactory_TESWordOfPower_122_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false));
	if (r1)
	{
	TESForm_ctor(r1);
	r1->pVtable20 = TESFullName_vftable;
	BGSLocalizedString_ctor(&r1->k28);
	r1->pVtable = TESWordOfPower_vftable_TESForm;
	r1->pVtable20 = TESWordOfPower_vftable_TESFullName;
	BGSLocalizedString_ctor(&r1->k30);
	r1->u1a = 0x7a;
	return r1;
	}
	return r1;
}
}   // namespace ns_ConcreteFormFactory_TESWordOfPower_122_Create

// @f4 0x14055ac50  shared/formcomponents/TESForm.h:219
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESWordOfPower;

const ENUM_FORM_ID kWOOP = static_cast<ENUM_FORM_ID>(0x7A);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESWordOfPower, kWOOP>*)
{
    return kWOOP;
}

// @f4 0x14055ac60  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESWordOfPower_122_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESWordOfPower_122_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESWordOfPower_122_GetFormName

// @f4 0x14055ac70  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESWordOfPower_122_78_9_GetObjectCategory {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESWordOfPower;

const OBJECT_CATEGORY_TYPE kTESWordOfPowerObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(9);
typedef ConcreteObjectFormFactory<
    TESWordOfPower, static_cast<ENUM_FORM_ID>(0x7A),
    static_cast<OBJECT_TYPE>(78), kTESWordOfPowerObjectCategory> TESWordOfPowerObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESWordOfPowerObjectFactory*)
{
    return kTESWordOfPowerObjectCategory;
}
}   // namespace ns_ConcreteObjectFormFactory_TESWordOfPower_122_78_9_GetObjectCategory

// @f4 0x14055ac80  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESWordOfPower_122_78_9_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESWordOfPower_122_78_9_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESWordOfPower_122_78_9_GetObjectName

// @f4 0x14055ac90  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_TESWordOfPower_122_78_9_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESWordOfPower;

const OBJECT_TYPE kTESWordOfPowerObjectType = static_cast<OBJECT_TYPE>(78);
typedef ConcreteObjectFormFactory<
    TESWordOfPower, static_cast<ENUM_FORM_ID>(0x7A),
    kTESWordOfPowerObjectType, static_cast<OBJECT_CATEGORY_TYPE>(9)> TESWordOfPowerObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESWordOfPowerObjectFactory*)
{
    return kTESWordOfPowerObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_TESWordOfPower_122_78_9_GetObjectType

// @f4 0x1429d2a40  shared/tesforms/gameplay/TESWordOfPower.cpp:29
extern void* sWordOfPowerFactory;
extern void* ConcreteObjectFormFactory_TESWordOfPower_122_78_9_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sWordOfPowerFactory();
int atexit_atonexit(void (*apFunc)());

void init_sWordOfPowerFactory()
{
	IFormFactory_RegisterFormFactory(0x7a, &sWordOfPowerFactory);
	sWordOfPowerFactory = ConcreteObjectFormFactory_TESWordOfPower_122_78_9_vftable;
	atexit_atonexit(atexit_sWordOfPowerFactory);
}
