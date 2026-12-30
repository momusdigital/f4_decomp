// Functions of shared/tesforms/character/BGSNote in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include "Setting.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/FormFactoryBase.h"
#include "shared/TESMagicTargetForm.h"
#include "MemoryManager.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSForcedLocRefType.h"
#include "types/BGSNativeTerminalForm.h"
#include "types/BGSPropertySheet.h"

// @f4 0x14056e330  shared/tesforms/character/BGSNote.cpp:68
namespace ns_BGSNote_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class DestructibleObjectData;
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSTerminal;

// A form's weight.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESWeightForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESWeightForm();
    virtual ~TESWeightForm();
    uint8_t pad08[0x8];
};
// A form's value.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESValueForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESValueForm();
    virtual ~TESValueForm();
    uint8_t pad08[0x8];
};
// A form's model.  src: PC_PDB_2019 (class name); virtual order src: modding community (CommonLibF4)
class TESModel : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESModel();
    virtual ~TESModel();
    uint8_t pad08[0x28];
};
// A form's icon.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESIcon : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESIcon();
    virtual ~TESIcon();
    uint8_t pad08[0x8];
};
// A form's pick-up and put-down sounds.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSPickupPutdownSounds : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSPickupPutdownSounds();
    virtual ~BGSPickupPutdownSounds();
    uint8_t pad08[0x10];
};
// A shared, case-insensitive string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

class BGSSoundDescriptorForm;
// A note or holotape.  src: PC_PDB_2019 (class name, bases and layout)
class BGSNote : public TESBoundObject, public TESWeightForm, public TESValueForm, public TESModel, public TESFullName,
                public TESIcon, public BGSPickupPutdownSounds {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNote();
    virtual ~BGSNote();

    BSFixedString ProgramFile;               // +F0
    union {
        BGSSoundDescriptorForm* pNoteSound;  // +F8
        uint64_t uiNoteFormID;               // +F8
    };
    char cType;                              // +100
    bool bHasBeenRead;                       // +101
};

// Builds an empty note.
// src: PC_PDB_2019 0x14056e330
BGSNote::BGSNote()
{
    formType = 0x32;
    cType = 1;
    bHasBeenRead = false;
    uiNoteFormID = 0;
}
}   // namespace ns_BGSNote_ctor

// @f4 0x14056e560  shared/tesforms/character/BGSNote.cpp:95
namespace ns_BGSNote_Load {
// Loads a note record from the plugin file chunk by chunk.

class TESFile
{
public:
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t m_currentform_sVCVersion;
    uint32_t m_currentchunkID;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS;

enum MEM_CONTEXT { MEM_CONTEXT_FORMS = 0x62 };

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abForce, const char* apFile, int aiLine)
    {
        ePrevious = (MEM_CONTEXT)etMemContextS;
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = ePrevious; }
    MEM_CONTEXT ePrevious;
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(uint64_t size, uint64_t align);
        ~AutoScrapBuffer();
        char* data;
    };
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* text);
    void* data;
};

class TESBoundObject
{
public:
    virtual void V000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V005();
    virtual void V006();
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
    virtual void LoadBounds(TESFile* file);
    virtual void SavePreviewTransform();
    virtual void LoadPattern(TESFile* file);
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void V050();
    virtual void V051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual bool SetFormEditorID(const char* id);
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void* GetObjectTemplate();

    uint64_t unk08[12];
};

class NoteWeightForm
{
public:
    virtual void Unk00();
    float    weight;             // +0x70
    uint32_t unk0c;
    uint8_t  sound[0x10];        // +0x78
};

class TESModel
{
public:
    virtual void Unk00();
    uint64_t unk08[5];
};

class TESFullName
{
public:
    virtual void Unk00();
    uint64_t strFullName;
};

class TESTexture
{
public:
    virtual void Unk00();
    uint64_t TextureName;
};

class BGSNote : public TESBoundObject, public NoteWeightForm, public TESModel, public TESFullName, public TESTexture
{
public:
    virtual bool Load(TESFile* apFile);

    uint64_t unkd8;
    uint64_t pickupSound;        // +0xe0
    uint64_t putdownSound;       // +0xe8
    BSFixedString text;          // +0xf0
    uint64_t data;               // +0xf8
    int8_t   type;               // +0x100
};

class TESForm
{
public:
    static void AddCompileIndex(uint32_t& id, TESFile* file);
};

uint32_t TESFile_GetTESForm(TESFile* file);
void    TESForm_LoadForm(BGSNote* form, TESFile* file);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void    TESForm_LoadVMData(BGSNote* form, TESFile* file);
void    BGSMod_Template_Items_Load(void* objectTemplate, TESFile* file);
void    TESForm_LoadSoundTagComponent(BGSNote* form, TESFile* file);
void    TESForm_LoadData(BGSNote* form, TESFile* file, void* a, void* b);
void    BGSNote_SetNoteType(BGSNote* form, uint8_t type);
void    TESValueForm_SetFormValue(void* sound, uint32_t value);
void    TESModel_LoadModelChunk(TESModel* model, TESFile* file);
void    TESFullName_LoadFullNameChunk(TESFullName* fullName, TESFile* file);
void    TESTexture_LoadTextureChunk(TESTexture* icon, TESFile* file);

// src: PC_PDB_2019 0x14056e560
bool BGSNote::Load(TESFile* apFile)
{
    AutoMemContext context(MEM_CONTEXT_FORMS, false, 0, 0);
    if (TESFile_GetTESForm(apFile) != 0x32)
        return false;
    TESForm_LoadForm(this, apFile);
    int32_t chunk = TESFile_GetTESChunk(apFile);
    while (chunk) {
        switch (chunk) {
        case 0x444e424f:
            LoadBounds(apFile);
            break;
        case 0x44494445:
            {
                AutoMemContext editorContext(MEM_CONTEXT_FORMS, false, 0, 0);
                MemoryManager::AutoScrapBuffer buffer(apFile->chunkSize, 8);
                char* text = buffer.data;
                TESFile_GetChunkData_uint(apFile, text, apFile->chunkSize);
                SetFormEditorID(text);
            }
            break;
        case 0x44414d56:
            TESForm_LoadVMData(this, apFile);
            break;
        case 0x4d414e59:
            {
                uint32_t uipickupTemp = 0;
                TESFile_GetChunkData_uint(apFile, &uipickupTemp, 4);
                pickupSound = uipickupTemp;
            }
            break;
        case 0x4d414e5a:
            {
                uint32_t uiputdownTemp = 0;
                TESFile_GetChunkData_uint(apFile, &uiputdownTemp, 4);
                putdownSound = uiputdownTemp;
            }
            break;
        case 0x41544144:
            if (apFile->version >= 0x41) {
                TESForm_LoadData(this, apFile, 0, 0);
                break;
            }
        case 0x4d414e44:
            {
                uint8_t ctype = 0;
                TESFile_GetChunkData_uint(apFile, &ctype, 1);
                BGSNote_SetNoteType(this, ctype);
                weight = 0.0f;
                TESValueForm_SetFormValue(sound, 0);
            }
            break;
        case 0x4c4c5546:
            TESFullName_LoadFullNameChunk(this, apFile);
            break;
        case 0x4d414e53:
            switch (type) {
            case 0:
                {
                    uint32_t itempint = 0;
                    TESFile_GetChunkData_uint(apFile, &itempint, 4);
                    if (type == 0)
                        data = itempint;
                }
                break;
            case 1:
            case 3:
                {
                    uint32_t uitempInt = 0;
                    TESFile_GetChunkData_uint(apFile, &uitempInt, 4);
                    TESForm::AddCompileIndex(uitempInt, apFile);
                    data = uitempInt;
                }
                break;
            }
            break;
        case 0x4d414e50:
            if (type == 2) {
                char cfile[0x104];
                TESFile_GetChunkData_uint(apFile, cfile, 0x104);
                text = cfile;
            }
            break;
        case 0x4e4f4349:
            TESTexture_LoadTextureChunk(this, apFile);
            break;
        case 0x4e525450:
            LoadPattern(apFile);
            break;
        case 0x50435453:
            TESForm_LoadSoundTagComponent(this, apFile);
            break;
        case 0x4c444f4d:
        case 0x54444f4d:
            TESModel_LoadModelChunk(this, apFile);
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f:
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    BGSMod_Template_Items_Load(objectTemplate, apFile);
            }
            break;
        }
        if (!TESFile_NextChunk(apFile))
            break;
        chunk = TESFile_GetTESChunk(apFile);
    }
    return true;
}
}   // namespace ns_BGSNote_Load

// @f4 0x14056ef00  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSNote_50_54_1_ctor {
// The constructor of ConcreteObjectFormFactory<BGSNote, 50, 54, 1>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 50 (0x32); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSNote;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSNote, 50, 54, 1>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSNote_50_54_1_ctor

// @f4 0x14056ef70
namespace ns_ConcreteObjectFormFactory_BGSNote_50_54_1_dtor {
// The destructor of ConcreteFormFactory<BGSNote, 50>: clears the factory slot of form type 50 (0x32), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSNote;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSNote_50_54_1_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSNote_50_54_1_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSNote, 50>::ConcreteObjectFormFactory_BGSNote_50_54_1_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSNote_50_54_1_dtor

// @f4 0x14056efe0
namespace ns_ConcreteFormFactory_BGSNote_50_scalar_deleting_dtor {
// Destroys, and when asked frees, ConcreteFormFactory<BGSNote, 50>: clears the factory slot of form type 50 (0x32), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSNote;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
    void* DeletingDestructor(uint32_t a_flags);
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}


extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

// Vtable slot 0 (the scalar deleting destructor): destroys the factory and, when bit 0 of the flags is set,
// returns its memory to the heap.
template <class T, uint32_t FORM_TYPE>
void* ConcreteFormFactory<T, FORM_TYPE>::DeletingDestructor(uint32_t a_flags)
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}

template void* ConcreteFormFactory<BGSNote, 50>::DeletingDestructor(uint32_t a_flags);
}   // namespace ns_ConcreteFormFactory_BGSNote_50_scalar_deleting_dtor

// @f4 0x142b6d560
namespace ns_atexit_sNoteFactory {
// Destroys the global ConcreteFormFactory<BGSNote, 50>: clears the factory slot of form type 50 (0x32), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSNote;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSNote (form type 50).
extern ConcreteFormFactory<BGSNote, 50> sNoteFactory;

// Destroys the global factory at shutdown.
void atexit_sNoteFactory()
{
    sNoteFactory.ConcreteFormFactory<BGSNote, 50>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sNoteFactory
