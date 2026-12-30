// Functions of shared/tesforms/world/BGSLightingTemplate in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/ScrapBuffer.h"
#include "shared/TESModel.h"
#include "BSFixedString.h"

// @f4 0x1403791f0  shared/tesforms/world/BGSLightingTemplate.cpp:48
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
    CHUNK_DALC = 0x434C4144,
    CHUNK_WGDR = 0x52444757,
};

class TESFile
{
public:
    uint32_t GetTESForm();                                      // form type of the current record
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
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void LoadVMData(TESFile* file);                            // loads VMAD
    void LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void LoadData(TESFile* file, void* data, uint16_t size); // copies the chunk into data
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

// src: symbol map (BGSDirectionalAmbientLightingColors::Load)
class BGSDirectionalAmbientLightingColors
{
public:
    void Load(TESFile* file);

    uint8_t pad00[0x20];
};

class BGSGodRays;

// DATA of a lighting template (0x8c bytes).  src: reasoned name (the fallbacks after loading fill the "far" and
// "high" fog values from the near ones)
struct INTERIOR_DATA
{
    uint8_t pad00[0x08];
    uint32_t iFogColorNear;        // 08
    uint8_t pad0c[0x48 - 0x0c];
    uint32_t iFogColorFar;         // 48
    uint8_t pad4c[0x5c - 0x4c];
    float fFogHeightMid;                // 5c
    float fFogHeightRange;                 // 60
    uint32_t iFogColorHighNear;    // 64
    uint32_t iFogColorHighFar;     // 68
    uint8_t pad6c[0x80 - 0x6c];
    float fFogFarHeightMid;            // 80
    float fFogFarHeightRange;             // 84
    uint8_t pad88[0x8c - 0x88];
};

// src: RTTI (BGSLightingTemplate)
class BGSLightingTemplate : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    INTERIOR_DATA m_data;                                    // 20 DATA
    BGSGodRays* m_godRays;                                  // b0 WGDR
    BGSDirectionalAmbientLightingColors m_directionalAmbient;   // b8 DALC
};

// src: symbol map (BGSLightingTemplate::Load)
bool BGSLightingTemplate::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() != 0x70)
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
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->BGSMod_Template_Items_Load(apFile);
            break;
        }
        case CHUNK_DATA: {
            const uint32_t chunkSize = apFile->m_chunkSize;
            const uint16_t size = (uint16_t)chunkSize < sizeof(m_data) ? (uint16_t)chunkSize : (uint16_t)sizeof(m_data);
            LoadData(apFile, &m_data, size);
            break;
        }
        case CHUNK_DALC:
            m_directionalAmbient.Load(apFile);
            break;
        case CHUNK_WGDR: {
            uint32_t tempID = 0;
            apFile->GetChunkData(&tempID, sizeof(tempID));
            m_godRays = (BGSGodRays*)(uintptr_t)tempID;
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
    if (m_data.iFogColorFar == 0)
        m_data.iFogColorFar = m_data.iFogColorNear;
    if (m_data.iFogColorHighNear == 0)
        m_data.iFogColorHighNear = m_data.iFogColorNear;
    if (m_data.iFogColorHighFar == 0)
        m_data.iFogColorHighFar = m_data.iFogColorFar;
    if (0.0f == m_data.fFogFarHeightMid && 0.0f == m_data.fFogFarHeightRange) {
        m_data.fFogFarHeightMid = m_data.fFogHeightMid;
        m_data.fFogFarHeightRange = m_data.fFogHeightRange;
    }
    return true;
}
