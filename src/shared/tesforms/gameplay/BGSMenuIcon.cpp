// Functions of shared/tesforms/gameplay/BGSMenuIcon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "shared/IFormFactory.h"
#include "shared/ScrapBuffer.h"

// @f4 0x1404b4780  shared/tesforms/gameplay/BGSMenuIcon.cpp:30
namespace ns_BGSMenuIcon_ctor {
extern "C" void TESForm_ctor(void* self);
extern "C" void TESIcon_ctor(void* self);
extern "C" void TESForm_InitializeData(void* self);
extern "C" void* BGSMenuIcon_vftable_TESForm;
extern "C" void* BGSMenuIcon_vftable_TESIcon;

struct BGSMenuIcon {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t cFormType;
    uint8_t unk1b[0x5];
    void* vtable20;
};

extern "C" BGSMenuIcon* BGSMenuIcon_ctor(BGSMenuIcon* self)
{
    TESForm_ctor(self);
    TESIcon_ctor(&self->vtable20);
    self->vtable = &BGSMenuIcon_vftable_TESForm;
    self->vtable20 = &BGSMenuIcon_vftable_TESIcon;
    TESForm_InitializeData(self);
    self->cFormType = 0x0A;
    return self;
}
}   // namespace ns_BGSMenuIcon_ctor

// @f4 0x1404b47d0  shared/tesforms/gameplay/BGSMenuIcon.cpp:39
namespace ns_BGSMenuIcon_dtor {
struct BGSMenuIcon
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
};
extern void* BGSMenuIcon_vftable_TESForm[];
extern void* BGSMenuIcon_vftable_TESIcon[];
void TESForm_ClearData(BGSMenuIcon* apThis);
void TESTexture_dtor(void* apThis);
void TESForm_dtor(BGSMenuIcon* apThis);

void BGSMenuIcon_dtor(BGSMenuIcon* apThis)
{
	apThis->pVtable = BGSMenuIcon_vftable_TESForm;
	apThis->pVtable20 = BGSMenuIcon_vftable_TESIcon;
	TESForm_ClearData(apThis);
	TESTexture_dtor(&apThis->pVtable20);
	TESForm_dtor(apThis);
}
}   // namespace ns_BGSMenuIcon_dtor

// @f4 0x1404b4820  shared/tesforms/gameplay/BGSMenuIcon.cpp:47
namespace ns_BGSMenuIcon_Load {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_ICON = 0x4E4F4349,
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
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
    bool TESFile_GetChunkData_uint(void* buffer, uint32_t size);             // reads the current chunk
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

    void TESForm_LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void TESForm_LoadVMData(TESFile* file);                            // loads VMAD
    void TESForm_LoadSoundTagComponent(TESFile* file);                            // loads STCP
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
class TESTexture
{
public:
    virtual ~TESTexture();
    static void LoadTextureChunk(TESTexture* texture, TESFile* file);

    const char* textureName;        // 08 (a BSFixedString)
};

// src: PC_PDB_2019
class TESIcon : public TESTexture
{
};

// src: PC_PDB_2019
class BGSMenuIcon : public TESForm, public TESIcon
{
public:
    virtual bool Load(TESFile* file);
};

// src: PC_PDB_2019 (BGSMenuIcon::Load)
bool BGSMenuIcon::Load(TESFile* apFile)
{
    FormTypeScope outer(0x62);
    if (apFile->GetTESForm() != 0xa) {
        outer.Restore();
        return false;
    }
    TESForm_LoadForm(apFile);
    ChunkID chunk = apFile->TESFile_GetTESChunk();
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
            apFile->TESFile_GetChunkData_uint(editorID, apFile->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            TESForm_LoadVMData(apFile);
            break;
        case CHUNK_ICON:
            TESTexture::LoadTextureChunk(this, apFile);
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
            TESForm_LoadSoundTagComponent(apFile);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->TESFile_GetTESChunk();
    }
    outer.Restore();
    return true;
}
}   // namespace ns_BGSMenuIcon_Load

// @f4 0x1404b4a00  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSMenuIcon_10_ctor {
class BGSMenuIcon;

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
ConcreteFormFactory<BGSMenuIcon, 10>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(10, this);
}
}   // namespace ns_ConcreteFormFactory_BGSMenuIcon_10_ctor

// @f4 0x1404b4a70  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSMenuIcon_10_dtor {
class BGSMenuIcon;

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
ConcreteFormFactory<BGSMenuIcon, 10>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(10);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSMenuIcon_10_dtor

// @f4 0x1404b4ae0
namespace ns_ConcreteFormFactory_BGSMenuIcon_10_scalar_deleting_dtor {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(void* factory);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* initFlag);
void MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);

class BGSMenuIcon {  // src: RTTI
};

template <typename FormT, int FormType>
class ConcreteFormFactory {  // src: RTTI
public:
    virtual ~ConcreteFormFactory() {
        IFormFactory_UnregisterFormFactory(static_cast<uint8_t>(FormType));
        IFormFactory_dtor(this);
    }

    static void FreeMemory(void* ptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
    }
};

ConcreteFormFactory<BGSMenuIcon, 10>* ConcreteFormFactory_BGSMenuIcon_10_scalar_deleting_dtor(
    ConcreteFormFactory<BGSMenuIcon, 10>* self,
    uint32_t flags) {  // src: RTTI
    self->ConcreteFormFactory<BGSMenuIcon, 10>::~ConcreteFormFactory();
    if (flags & 1) {
        ConcreteFormFactory<BGSMenuIcon, 10>::FreeMemory(self);
    }
    return self;
}
}   // namespace ns_ConcreteFormFactory_BGSMenuIcon_10_scalar_deleting_dtor

// @f4 0x1404b4b50
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_BGSMenuIcon_10_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSMenuIcon; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSMenuIcon(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_BGSMenuIcon_10_vftable;
    IFormFactory_UnregisterFormFactory(10);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}

// @f4 0x1404b4bc0
namespace ns_BGSMenuIcon_scalar_deleting_dtor {
struct BGSMenuIcon;

struct BGSMenuIcon
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BGSMenuIcon_vftable_TESForm[];
extern unsigned char BGSMenuIcon_vftable_TESIcon[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* TESForm_dtor(void*);
void* TESForm_ClearData(BGSMenuIcon*, int);
void* TESTexture_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSMenuIcon_scalar_deleting_dtor(BGSMenuIcon* apArg1, int apArg2)
{
    apArg1->m0 = BGSMenuIcon_vftable_TESForm;
    apArg1->m20 = BGSMenuIcon_vftable_TESIcon;
    TESForm_ClearData(apArg1, apArg2);
    TESTexture_dtor(&apArg1->m20);
    TESForm_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSMenuIcon_scalar_deleting_dtor

// @f4 0x1404b4c50  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSMenuIcon_10_Create {
extern "C" void MemoryManager_UpdateInitState(void* self, void* src);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool a4);
extern "C" void TESForm_ctor(void* self);
extern "C" void TESIcon_ctor(void* self);
extern "C" void TESForm_InitializeData(void* self);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint8_t BGSMenuIcon_vftable_TESForm;
extern "C" uint8_t BGSMenuIcon_vftable_TESIcon;

struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t cFormType;
};

extern "C" TESForm* ConcreteFormFactory_BGSMenuIcon_10_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    TESForm* obj = static_cast<TESForm*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (obj != nullptr) {
        TESForm_ctor(obj);
        TESIcon_ctor(reinterpret_cast<uint8_t*>(obj) + 0x20);
        *reinterpret_cast<void**>(obj) = &BGSMenuIcon_vftable_TESForm;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x20) = &BGSMenuIcon_vftable_TESIcon;
        TESForm_InitializeData(obj);
        obj->cFormType = 0xa;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSMenuIcon_10_Create

// @f4 0x1404b4ce0  shared/formcomponents/TESForm.h:219
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMenuIcon factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMenuIconFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0xa);
}

// @f4 0x1404b4cf0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSMenuIcon_10_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSMenuIcon_10_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSMenuIcon_10_GetFormName

// @f4 0x1404b4d00  shared/formcomponents/TESForm.h:235
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMenuIcon factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMenuIconFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x9);
}

// @f4 0x1404b4d10  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSMenuIcon_10_37_9_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSMenuIcon_10_37_9_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMenuIcon_10_37_9_GetObjectName

// @f4 0x1404b4d20  shared/formcomponents/TESForm.h:234
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSMenuIcon factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSMenuIconFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x25);
}

// @f4 0x1429cfec0  shared/tesforms/gameplay/BGSMenuIcon.cpp:25
extern void* sMenuIconFactory;
extern void* ConcreteObjectFormFactory_BGSMenuIcon_10_37_9_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sMenuIconFactory();
int atexit_atonexit(void (*apFunc)());

void init_sMenuIconFactory()
{
	IFormFactory_RegisterFormFactory(0xa, &sMenuIconFactory);
	sMenuIconFactory = ConcreteObjectFormFactory_BGSMenuIcon_10_37_9_vftable;
	atexit_atonexit(atexit_sMenuIconFactory);
}
