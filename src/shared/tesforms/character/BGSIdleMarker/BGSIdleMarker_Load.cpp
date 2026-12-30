#include "f4_common.h"
#include "shared/ScrapBuffer.h"
#include "BSFixedString.h"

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
    CHUNK_KSIZ = 0x5A49534B,
    CHUNK_IDLF = 0x464C4449,
    CHUNK_IDLC = 0x434C4449,
    CHUNK_IDLA = 0x414C4449,
    CHUNK_IDLT = 0x544C4449,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_QNAM = 0x4D414E51,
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

class TESModel
{
public:
    virtual ~TESModel();
    void LoadModelChunk(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};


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

class TESIdleForm;
class BGSKeyword;

// src: symbol map (the game's global array operators)
void* operator new[](size_t size);
void operator delete[](void* memory);

// src: symbol map (LoadBGSIdleCollectionHelper::LoadIdleArray)
namespace LoadBGSIdleCollectionHelper
{
    void LoadIdleArray(TESFile* file, uint8_t count, TESIdleForm**& idles);
}

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

// src: symbol map (BGSKeywordForm::Load)
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    void Load(TESFile* file);

    BGSKeyword** m_keywords;    // 08
    uint32_t m_numKeywords;     // 10
    uint8_t pad14[0x20 - 0x14];
};

// src: RTTI (BGSIdleCollection)
class BGSIdleCollection
{
public:
    virtual ~BGSIdleCollection();

    uint8_t m_flags;            // 08 IDLF
    uint8_t m_idleCount;            // 09 IDLC
    TESIdleForm** m_idles;      // 10 IDLA
    float m_timer;              // 18 IDLT
};

// src: RTTI (BGSIdleMarker)
class BGSIdleMarker : public TESBoundObject, public BGSKeywordForm, public TESModel, public BGSIdleCollection
{
public:
    virtual bool Load(TESFile* file);

    TESForm* m_animArchType;    // d8 PNAM
    TESForm* m_flavorAnim;      // e0 QNAM
};

// src: symbol map (BGSIdleMarker::Load)
bool BGSIdleMarker::Load(TESFile* apFile)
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
        case CHUNK_KSIZ:
            BGSKeywordForm::Load(apFile);
            break;
        case CHUNK_MODL:
        case CHUNK_MODT:
            static_cast<TESModel*>(this)->LoadModelChunk(apFile);
            break;
        case CHUNK_IDLF:
            apFile->GetChunkData(&m_flags, sizeof(m_flags));
            break;
        case CHUNK_IDLC: {
            FormTypeScope scope(0x62);
            if (apFile->m_chunkSize == 1) {
                apFile->GetChunkData(&m_idleCount, sizeof(m_idleCount));
            } else {
                uint32_t count = 0;
                apFile->GetChunkData(&count, sizeof(count));
                m_idleCount = (uint8_t)count;
            }
            if (m_idleCount) {
                if (m_idles)
                    delete[] m_idles;
                m_idles = new TESIdleForm*[m_idleCount];
                memset(m_idles, 0, m_idleCount * sizeof(TESIdleForm*));
            }
            scope.Restore();
            break;
        }
        case CHUNK_IDLA:
            LoadBGSIdleCollectionHelper::LoadIdleArray(apFile, m_idleCount, m_idles);
            break;
        case CHUNK_IDLT:
            apFile->GetChunkData(&m_timer, sizeof(m_timer));
            break;
        case CHUNK_PNAM: {
            uint32_t formID = 0;
            apFile->GetChunkData(&formID, sizeof(formID));
            m_animArchType = (TESForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_QNAM: {
            uint32_t formID = 0;
            apFile->GetChunkData(&formID, sizeof(formID));
            m_flavorAnim = (TESForm*)(uintptr_t)formID;
            break;
        }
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
    return true;
}
