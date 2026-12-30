// Functions of shared/tesforms/character/BGSAttractionRule in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "shared/ScrapBuffer.h"
#include "TESForm.h"
#include "shared/IFormFactory.h"

// @f4 0x1402a25c0  shared/tesforms/character/BGSAttractionRule.cpp:28
namespace ns_BGSAttractionRule_ctor {
extern "C" void* BGSAttractionRule_vftable;
extern "C" void TESForm_ctor(void* self);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void TESForm_InitializeData(void* self);
extern "C" void TESForm_SetInitialized(void* self, bool flag);

struct BGSAttractionRule {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t cFormType;
    uint8_t unk1b[0x5];
    void* unk20;
    uint32_t Data_fMaxDelay;
    uint16_t unk2c;
    uint8_t unk2e[0x2];
    uint8_t unk30[0x10];
};

extern "C" BGSAttractionRule* BGSAttractionRule_ctor(BGSAttractionRule* self)
{
    TESForm_ctor(self);
    self->vtable = &BGSAttractionRule_vftable;
    self->unk20 = nullptr;
    self->Data_fMaxDelay = 0;
    self->unk2c = 0;
    BSFixedString_ctor(self->unk30);
    self->cFormType = 0x97;
    TESForm_InitializeData(self);
    TESForm_SetInitialized(self, true);
    return self;
}
}   // namespace ns_BGSAttractionRule_ctor

// @f4 0x1402a2620  shared/tesforms/character/BGSAttractionRule.cpp:36
namespace ns_BGSAttractionRule_dtor {
uint64_t TESForm_ClearData();
uint64_t BSFixedString_dtor(uint64_t);
uint64_t TESForm_dtor(uint64_t);

extern unsigned char BGSAttractionRule_vftable[];

uint64_t BGSAttractionRule_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSAttractionRule_vftable);
    TESForm_ClearData();
    BSFixedString_dtor(self + 0x30);
    return TESForm_dtor(self);
}
}   // namespace ns_BGSAttractionRule_dtor

// @f4 0x1402a2660  shared/tesforms/character/BGSAttractionRule.cpp:42
namespace ns_BGSAttractionRule_InitializeData {
void TESForm_InitializeData();

void BGSAttractionRule_InitializeData(void)
{
    TESForm_InitializeData();
    return;
}
}   // namespace ns_BGSAttractionRule_InitializeData

// @f4 0x1402a2670  shared/tesforms/character/BGSAttractionRule.cpp:56
namespace ns_BGSAttractionRule_ClearData {
void TESForm_ClearData();

void BGSAttractionRule_ClearData(void)
{
    TESForm_ClearData();
    return;
}
}   // namespace ns_BGSAttractionRule_ClearData

// @f4 0x1402a2680  shared/tesforms/character/BGSAttractionRule.cpp:65
namespace ns_BGSAttractionRule_Load {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_AORD = 0x44524F41,
    CHUNK_AOR2 = 0x32524F41,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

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
    virtual void ClearData();
    virtual void Load();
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

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};

struct OldAttractionRuleData
{
    float m_radius;
    float m_minDelay;
    float m_maxDelay;
};

struct ATTRACTION_RULE_DATA
{
    float fRadius;         // 20
    float fMinDelay;       // 24
    float fMaxDelay;       // 28
    bool bRequiresLOS; // 2c
};

class BGSAttractionRule : public TESForm
{
public:
    bool Load(TESFile* file);

    ATTRACTION_RULE_DATA m_data;  // 20
};

// src: RTTI (BGSAttractionRule vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSAttractionRule::Load(TESFile* apFile)
{
    FormTypeScope scope(0x62);
    LoadForm(apFile);
    ChunkID chunk = apFile->GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(apFile);
            break;
        case CHUNK_EDID: {
            FormTypeScope editorScope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(apFile->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            apFile->GetChunkData(editorID, apFile->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            editorScope.Restore();
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(apFile);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->BGSMod_Template_Items_Load(apFile);
            break;
        }
        case CHUNK_AORD: {
            OldAttractionRuleData oldData;
            oldData.m_radius = 0.0f;
            oldData.m_minDelay = 0.0f;
            oldData.m_maxDelay = 0.0f;
            apFile->GetChunkData(&oldData, sizeof(oldData));
            m_data.fRadius = oldData.m_radius;
            m_data.fMaxDelay = oldData.m_maxDelay;
            m_data.bRequiresLOS = false;
            m_data.fMinDelay = oldData.m_minDelay;
            break;
        }
        case CHUNK_AOR2:
            apFile->GetChunkData(&m_data, sizeof(m_data));
            break;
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
    scope.Restore();
    return true;
}
}   // namespace ns_BGSAttractionRule_Load

// @f4 0x1402a28c0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSAttractionRule_151_ctor {
extern const unsigned char ConcreteFormFactory_BGSAttractionRule_151_vftable[];
extern "C" void IFormFactory_RegisterFormFactory(unsigned char formType, void* factory);

// ConcreteFormFactory<BGSAttractionRule,151>  // src: PDB 1.10.155
struct ConcreteFormFactory
{
    const unsigned char* vftable; // 0x00  // src: PDB 1.10.155
    const char* pName;            // 0x08  // src: PDB 1.10.155
};

// ConcreteFormFactory<BGSAttractionRule,151>::ConcreteFormFactory  // src: PDB 1.10.155
ConcreteFormFactory* ConcreteFormFactory_BGSAttractionRule_151_ctor(ConcreteFormFactory* self, const char* apName)
{
    self->pName = apName;
    self->vftable = ConcreteFormFactory_BGSAttractionRule_151_vftable;
    IFormFactory_RegisterFormFactory(0x97, self);
    return self;
}
}   // namespace ns_ConcreteFormFactory_BGSAttractionRule_151_ctor

// @f4 0x1402a2950  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSAttractionRule_151_dtor {
class BGSAttractionRule;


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
ConcreteFormFactory<BGSAttractionRule, 151>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(151);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSAttractionRule_151_dtor

// @f4 0x1402a29b0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSAttractionRule_151_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSAttractionRule;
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

ConcreteFormFactory<BGSAttractionRule, 151>* ConcreteFormFactory_BGSAttractionRule_151_scalar_deleting_dtor(ConcreteFormFactory<BGSAttractionRule, 151>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAttractionRule, 151>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSAttractionRule_151_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402a2a20
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSAttractionRule {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSAttractionRule;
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

ConcreteFormFactory<BGSAttractionRule, 151>* ConcreteObjectFormFactory_scalar_deleting_dtor_BGSAttractionRule(ConcreteFormFactory<BGSAttractionRule, 151>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAttractionRule, 151>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSAttractionRule
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402a2a90
namespace ns_BGSAttractionRule_scalar_deleting_dtor {
struct MemoryManager;
struct BGSAttractionRule;
struct InternedString;

extern const void* BGSAttractionRule_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void TESForm_ClearData(BGSAttractionRule* rule);
void BSFixedString_dtor(InternedString* text);
void TESForm_dtor(BGSAttractionRule* rule);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct BGSAttractionRule
{
    static const size_t NameOffset = 0x30;

    const void* const* vtable;

    InternedString* GetNameStorage()
    {
        char* storage = reinterpret_cast<char*>(this);
        return reinterpret_cast<InternedString*>(storage + NameOffset);
    }

    BGSAttractionRule* BGSAttractionRule_scalar_deleting_dtor(uint32_t destructionFlags);
};

BGSAttractionRule* BGSAttractionRule::BGSAttractionRule_scalar_deleting_dtor(uint32_t destructionFlags)
{
    vtable = BGSAttractionRule_vftable;
    TESForm_ClearData(this);
    BSFixedString_dtor(GetNameStorage());
    TESForm_dtor(this);
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSAttractionRule_scalar_deleting_dtor

// @f4 0x1402a2b00  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSAttractionRule_151_Create {
struct Result1;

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
	unsigned __int64 u20;
	unsigned int u28;
	unsigned short u2c;
	char pad2e[0x2];
	Member30_Result1 k30;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BGSAttractionRule_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void TESForm_ctor(Result1*);
void BSFixedString_ctor(void*);
void TESForm_InitializeData(Result1*);
void TESForm_SetInitialized(Result1*, unsigned char);

Result1* ConcreteFormFactory_BGSAttractionRule_151_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false));
	if (r1)
	{
	TESForm_ctor(r1);
	r1->pVtable = BGSAttractionRule_vftable;
	r1->u20 = 0;
	r1->u28 = 0;
	r1->u2c = 0;
	BSFixedString_ctor(&r1->k30);
	r1->u1a = 0x97;
	TESForm_InitializeData(r1);
	TESForm_SetInitialized(r1, 1);
	return r1;
	}
	return r1;
}
}   // namespace ns_ConcreteFormFactory_BGSAttractionRule_151_Create

// @f4 0x1402a2b90  shared/tesforms/character/BGSAttractionRule.h:71
namespace ns_BGSAttractionRule_GetFormEditorID {
struct BGSAttractionRule;

struct BGSAttractionRule
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void* BSFixedString_QString(void*);

void BGSAttractionRule_GetFormEditorID(BGSAttractionRule* apArg1)
{
    BSFixedString_QString(&apArg1->m30);
}
}   // namespace ns_BGSAttractionRule_GetFormEditorID

// @f4 0x1402a2ba0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSAttractionRule_151_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSAttractionRule factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSAttractionRuleFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x97);
}
}   // namespace ns_ConcreteFormFactory_BGSAttractionRule_151_GetFormID

// @f4 0x1402a2bb0  shared/formcomponents/TESForm.h:215
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSAttractionRule_151_GetFormName(UnkObject* self) {
    return self->unk08;
}

// @f4 0x1402a2bc0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSAttractionRule_151_120_4_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSAttractionRule factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSAttractionRuleFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSAttractionRule_151_120_4_GetObjectCategory

// @f4 0x1402a2bd0  shared/formcomponents/TESForm.h:233
struct Object
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteObjectFormFactory_BGSAttractionRule_151_120_4_GetObjectName(const Object* object)
{
    return object->value;
}

// @f4 0x1402a2be0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSAttractionRule_151_120_4_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSAttractionRule factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSAttractionRuleFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x78);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSAttractionRule_151_120_4_GetObjectType

// @f4 0x1429bf940  shared/tesforms/character/BGSAttractionRule.cpp:23
namespace ns_init_sAttractionRuleFactory {
extern void* sAttractionRuleFactory;
extern void* ConcreteObjectFormFactory_BGSAttractionRule_151_120_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sAttractionRuleFactory();
int atexit_atonexit(void (*apFunc)());

void init_sAttractionRuleFactory()
{
	IFormFactory_RegisterFormFactory(0x97, &sAttractionRuleFactory);
	sAttractionRuleFactory = ConcreteObjectFormFactory_BGSAttractionRule_151_120_4_vftable;
	atexit_atonexit(atexit_sAttractionRuleFactory);
}
}   // namespace ns_init_sAttractionRuleFactory
