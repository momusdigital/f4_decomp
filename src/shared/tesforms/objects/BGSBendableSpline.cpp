// Functions of shared/tesforms/objects/BGSBendableSpline in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <string.h>
#include "shared/IFormFactory.h"
#include "shared/ScrapBuffer.h"
#include "shared/TESModel.h"
#include "BSFixedString.h"

// @f4 0x1402e6d00  shared/tesforms/objects/BGSBendableSpline.cpp:45
namespace ns_BGSBendableSpline_ctor {
extern "C" {
extern const unsigned char BGSBendableSpline_vftable[];
extern float fDefaultSplineColorR_uValue_str;
extern float fDefaultSplineColorG_uValue_str;
extern float fDefaultSplineColorB_uValue_str;
extern float fDefaultSplineWindSensibility_uValue_str;
extern float fDefaultSplineFlexibility_uValue_str;
}

struct VftableWriter
{
    const void** slot;
    explicit VftableWriter(const void** s) : slot(s)
    {
        *slot = BGSBendableSpline_vftable;
    }
};

struct FloatWriter
{
    float* slot;
    explicit FloatWriter(float* s) : slot(s)
    {
        *slot = fDefaultSplineFlexibility_uValue_str;
    }
};

struct TESBoundObject
{
    TESBoundObject();
};

struct BGSBendableSpline : TESBoundObject
{
    BGSBendableSpline();
};

// src: PC_PDB_2019 0x1402e6d00
BGSBendableSpline::BGSBendableSpline()
{
    VftableWriter writer((const void**)this);
    char* self = (char*)this;
    *(unsigned __int64*)(self + 0x6C) = 4;
    *(float*)(self + 0x68) = 1.0f;
    *(unsigned __int64*)(self + 0x74) = 0;
    *(float*)(self + 0x70) = fDefaultSplineColorR_uValue_str;
    *(float*)(self + 0x74) = fDefaultSplineColorG_uValue_str;
    *(float*)(self + 0x78) = fDefaultSplineColorB_uValue_str;
    *(float*)(self + 0x7C) = fDefaultSplineWindSensibility_uValue_str;
    FloatWriter lastFloat((float*)(self + 0x80));
    *(void**)(self + 0x88) = nullptr;
    *(unsigned char*)(self + 0x1A) = 0x35;
}
}   // namespace ns_BGSBendableSpline_ctor

// @f4 0x1402e6db0  shared/tesforms/objects/BGSBendableSpline.cpp:56
namespace ns_BGSBendableSpline_Load {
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
    CHUNK_TNAM = 0x4D414E54,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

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
    void SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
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



class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void fn05();
    virtual void fn06();
    virtual void GetFullNameLength();
    virtual const char* GetFullName();                           // slot 8
    void TESFullName_LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

class BGSTextureSet;

// DNAM of a bendable spline.  src: reasoned name (0x1c bytes; plugins before form version 0x83 store the first
// 0x14 bytes only)
struct SplineData
{
    uint32_t m_values[0x1c / 4];
};

// src: RTTI (BGSBendableSpline)
class BGSBendableSpline : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    uint8_t pad20[0x68 - 0x20];
    SplineData m_data;              // 68 DNAM
    BGSTextureSet* m_textureSet;    // 88 TNAM
};

// src: symbol map (BGSBendableSpline::Load)
bool BGSBendableSpline::Load(TESFile* apFile)
{
    LoadForm(apFile);
    SetInitialized(false);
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
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->BGSMod_Template_Items_Load(apFile);
            break;
        }
        case CHUNK_DNAM:
            if (apFile->m_formVersion < 0x83)
                apFile->GetChunkData(&m_data, 0x14);
            else
                apFile->GetChunkData(&m_data, sizeof(m_data));
            break;
        case CHUNK_TNAM: {
            uint32_t uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            m_textureSet = (BGSTextureSet*)(uintptr_t)uiid;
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
    return true;
}
}   // namespace ns_BGSBendableSpline_Load

// @f4 0x1402e6fe0  shared/tesforms/objects/BGSBendableSpline.cpp:105
namespace ns_BGSBendableSpline_InitItemImpl {
class TESFile;
class BGSTextureSet;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
};

class BGSTextureSet : public TESForm
{
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId);
void SetDwordBitAt10Mask8(uint32_t* object, bool value) throw();

// src: RTTI (class name), virtual function slot 22
class BGSBendableSpline : public TESForm
{
public:
    void InitItemImpl();

    char pad08[0x88 - 0x08];
    union
    {
        uint32_t textureSetId;      // 0x88
        BGSTextureSet* textureSet;
    };
};

void BGSBendableSpline::InitItemImpl()
{
    if (textureSet)
    {
        uint32_t uitempint = textureSetId;
        if (uitempint)
        {
            AddCompileIndex(uitempint, GetFile(-1));
            textureSet = dynamic_cast<BGSTextureSet*>(TESForm_GetFormByNumericID(uitempint));
        }
    }
    SetDwordBitAt10Mask8((uint32_t*)this, true);
}
}   // namespace ns_BGSBendableSpline_InitItemImpl

// @f4 0x1402e7160  shared/formcomponents/TESForm.h:1165
namespace ns_TESForm_InitItemTT_BGSTextureSet {
// src: PDB 1.10.155
class BGSTextureSet : public TESForm {
public:
    virtual ~BGSTextureSet();
};

struct TESFile; // src: PDB 1.10.155

// Callees // src: PDB 1.10.155
extern TESFile * __fastcall TESForm_GetFile(TESForm *apOwner, int32_t aIndex); // src: PDB 1.10.155 TESForm::GetFile
extern void __fastcall TESForm_AddCompileIndex(uint32_t *auiID, TESFile *apFile); // src: PDB 1.10.155 TESForm::AddCompileIndex
extern TESForm * __fastcall TESForm_GetFormByNumericID(uint32_t formID); // src: PDB 1.10.155 TESForm::GetFormByNumericID

// TESForm_InitItemTT_BGSTextureSet // src: PDB 1.10.155 TESForm::InitItemTT<BGSTextureSet,TESForm::DefaultFormIDResolver<BGSTextureSet>>
bool TESForm_InitItemTT_BGSTextureSet(BGSTextureSet **apData, uint32_t *auiID, TESForm *apOwner) {
    uint32_t formID = *(uint32_t *)apData;
    *auiID = formID;
    if (formID == 0 || apOwner == nullptr) {
        return true;
    }

    TESFile *file = TESForm_GetFile(apOwner, -1);
    TESForm_AddCompileIndex(auiID, file);
    TESForm *formByNumericID = TESForm_GetFormByNumericID(*auiID);
    if ((*apData = dynamic_cast<BGSTextureSet *>(formByNumericID)) != nullptr) {
        return true;
    }
    return false;
}
}   // namespace ns_TESForm_InitItemTT_BGSTextureSet

// @f4 0x1402e71e0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSBendableSpline_53_ctor {
class BGSBendableSpline;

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
ConcreteFormFactory<BGSBendableSpline, 53>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(53, this);
}
}   // namespace ns_ConcreteFormFactory_BGSBendableSpline_53_ctor

// @f4 0x1402e7250  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSBendableSpline_53_dtor {
class BGSBendableSpline;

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
ConcreteFormFactory<BGSBendableSpline, 53>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(53);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSBendableSpline_53_dtor

// @f4 0x1402e72b0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSTextureSet_operator_call {
// src: RTTI
class BGSTextureSet : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSTextureSet.
BGSTextureSet* TESForm_DefaultFormIDResolver_BGSTextureSet_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSTextureSet*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSTextureSet_operator_call

// @f4 0x1402e72e0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSBendableSpline_53_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSBendableSpline;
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

ConcreteFormFactory<BGSBendableSpline, 53>* ConcreteFormFactory_BGSBendableSpline_53_scalar_deleting_dtor(ConcreteFormFactory<BGSBendableSpline, 53>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSBendableSpline, 53>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSBendableSpline_53_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e7350
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSBendableSpline {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSBendableSpline;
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

ConcreteFormFactory<BGSBendableSpline, 53>* ConcreteObjectFormFactory_scalar_deleting_dtor_BGSBendableSpline(ConcreteFormFactory<BGSBendableSpline, 53>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSBendableSpline, 53>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSBendableSpline
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e73c0
namespace ns_BGSBendableSpline_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESBoundObject_dtor(void* object);

// src: RTTI (BGSBendableSpline, vtable slot 0 is its scalar deleting destructor)
class BGSBendableSpline
{
public:
	virtual ~BGSBendableSpline() { TESBoundObject_dtor(this); }

	void* BGSBendableSpline_scalar_deleting_dtor(unsigned int flags);
};

void* BGSBendableSpline::BGSBendableSpline_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSBendableSpline::~BGSBendableSpline();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSBendableSpline_scalar_deleting_dtor

// @f4 0x1402e7420  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSBendableSpline_53_Create {
class MemoryManager;
class BGSBendableSpline;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSBendableSpline* BGSBendableSpline_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSBendableSpline, static_cast<ENUM_FORM_ID>(53)> {
public:
    virtual BGSBendableSpline* Create();
};

// src: RTTI identifies the form factory specialization.
BGSBendableSpline* ConcreteFormFactory<BGSBendableSpline, static_cast<ENUM_FORM_ID>(53)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x90;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return BGSBendableSpline_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSBendableSpline_53_Create

// @f4 0x1402e7470  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSBendableSpline_53_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSBendableSpline factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSBendableSplineFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x35);
}
}   // namespace ns_ConcreteFormFactory_BGSBendableSpline_53_GetFormID

// @f4 0x1402e7480  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSBendableSpline_53_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSBendableSpline_53_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSBendableSpline_53_GetFormName

// @f4 0x1402e7490  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSBendableSpline_53_105_4_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSBendableSpline factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSBendableSplineFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSBendableSpline_53_105_4_GetObjectCategory

// @f4 0x1402e74a0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSBendableSpline_53_105_4_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSBendableSpline_53_105_4_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSBendableSpline_53_105_4_GetObjectName

// @f4 0x1402e74b0  shared/formcomponents/TESForm.h:234
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSBendableSpline factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_BGSBendableSpline_53_105_4_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(105);
}

// @f4 0x1429c11b0  shared/tesforms/objects/BGSBendableSpline.cpp:25
extern void* sBendableSplineFactory;
extern void* ConcreteObjectFormFactory_BGSBendableSpline_53_105_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sBendableSplineFactory();
int atexit_atonexit(void (*apFunc)());

void init_sBendableSplineFactory()
{
	IFormFactory_RegisterFormFactory(0x35, &sBendableSplineFactory);
	sBendableSplineFactory = ConcreteObjectFormFactory_BGSBendableSpline_53_105_4_vftable;
	atexit_atonexit(atexit_sBendableSplineFactory);
}
