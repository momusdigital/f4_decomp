// Functions of shared/tesforms/gameplay/BGSMusicTrackFormWrapper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <stddef.h>
#include "BSTArray.h"
#include <stdlib.h>
#include <intrin.h>
#include "shared/FactoryCreator.h"
#include "shared/IFormFactory.h"
#include "shared/ScrapBuffer.h"
#include "shared/TESModel.h"

// @f4 0x1404ba6a0  shared/tesforms/gameplay/BGSMusicTrackFormWrapper.cpp:26
struct TESForm
{
  TESForm();
  virtual void UpdateForm();
  uint64_t SourceFiles_pArray;
  uint64_t field10;
  uint8_t field18;
  uint8_t field19;
  uint8_t cFormType;
  uint8_t field1b;
  uint32_t field1c;
};

struct BSIMusicTrack
{
  BSIMusicTrack() : eTrackStatus(0) {}
  virtual void UpdateTrack();
  uint32_t eTrackStatus;
};

struct BGSMusicTrackFormWrapper : TESForm, BSIMusicTrack
{
  BGSMusicTrackFormWrapper();
  uint64_t pTrackImpl;
};

// src: RTTI
BGSMusicTrackFormWrapper::BGSMusicTrackFormWrapper() : TESForm(), BSIMusicTrack()
{
  pTrackImpl = 0;
  cFormType = 0x78;
}

// @f4 0x1404ba6e0  shared/tesforms/gameplay/BGSMusicTrackFormWrapper.cpp:32
extern "C" void* BGSMusicTrackFormWrapper_vftable_TESForm;
extern "C" void* BGSMusicTrackFormWrapper_vftable_BSIMusicTrack;
extern "C" void* BSIMusicTrack_vftable;
extern "C" void BGSMusicTrackFormWrapper_ClearData(void* self);
extern "C" void TESForm_dtor(void* self);

extern "C" void BGSMusicTrackFormWrapper_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &BGSMusicTrackFormWrapper_vftable_TESForm;
    *reinterpret_cast<void**>(p + 0x20) = &BGSMusicTrackFormWrapper_vftable_BSIMusicTrack;
    BGSMusicTrackFormWrapper_ClearData(self);
    *reinterpret_cast<void**>(p + 0x20) = &BSIMusicTrack_vftable;
    TESForm_dtor(self);
}

// @f4 0x1404ba730  shared/tesforms/gameplay/BGSMusicTrackFormWrapper.cpp:72
namespace ns_BGSMusicTrackFormWrapper_Load {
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
    CHUNK_CNAM = 0x4D414E43,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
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
    void SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void LoadVMData(TESFile* file);                            // loads VMAD
    void LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};


class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    uint8_t pad08[0x10 - 0x08];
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

class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish();
    virtual void GetDurationImpl();
    virtual void GetType();
    virtual void TestCanPlay();
    virtual void GetMusicStatus();
    virtual void DoSetDuckingAttenuation();
    virtual void DoClearDucking();
    virtual void InitItem();
    virtual void Load(TESFile* file);                             // slot 12
};

class MusicTrackCreator
{
public:
    virtual ~MusicTrackCreator();
    virtual BSIMusicTrack* Create();                              // slot 1
};

struct MusicTrackCreatorEntry
{
    uint32_t key;
    MusicTrackCreator* value;
    MusicTrackCreatorEntry* next;
};

struct MusicTrackCreatorHash;
void BSCRC32_GenerateCRC_2(MusicTrackCreatorHash* hash, uint32_t key, uint32_t seed);

struct MusicTrackCreatorHash
{
    MusicTrackCreatorHash() {}
    uint32_t m_value;
};

class MusicTrackFactory
{
public:
    static MusicTrackFactory* BSTSingletonImplicit_QInstance_BSIMusicTrack();                    // singleton

    MusicTrackCreatorEntry* Find(const uint32_t& key)
    {
        MusicTrackCreatorHash hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        if (!m_entries)
            return 0;
        MusicTrackCreatorEntry* entry = &m_entries[hash.m_value & (m_capacity - 1)];
        MusicTrackCreatorEntry* found = 0;
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != m_eolist);
        }
        return found;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;                // 0c
    uint8_t pad10[0x18 - 0x10];
    MusicTrackCreatorEntry* m_eolist;   // 18
    uint8_t pad20[0xe0 - 0x20];
    MusicTrackCreatorEntry* m_entries;  // e0
};

class BGSMusicTrackFormWrapper : public TESForm
{
public:
    bool Load(TESFile* file);

    uint8_t pad20[0x30 - 0x20];
    BSIMusicTrack* m_track;             // 30
};

// src: RTTI (BGSMusicTrackFormWrapper vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSMusicTrackFormWrapper::Load(TESFile* apFile)
{
    bool result = true;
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
        case CHUNK_CNAM: {
            uint32_t uitempint = 0;
            apFile->GetChunkData(&uitempint, 4);
            BSIMusicTrack* track = 0;
            MusicTrackCreatorEntry* entry = MusicTrackFactory::BSTSingletonImplicit_QInstance_BSIMusicTrack()->Find(uitempint);
            if (entry && entry->value)
                track = entry->value->Create();
            m_track = track;
            if (track)
                track->Load(apFile);
            else
                result = false;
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
    return result;
}
}   // namespace ns_BGSMusicTrackFormWrapper_Load

// @f4 0x1404ba9d0  shared/tesforms/gameplay/BGSMusicTrackFormWrapper.cpp:50
namespace ns_BGSMusicTrackFormWrapper_InitItemImpl {
// Finishes initializing a music track wrapper the first time: unless form flag bit 3 is already set, hands this
// form to its track's slot 0B and then calls the form step that sets that flag.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESForm
{
public:
    virtual ~TESForm();

    bool TestFlag(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }
    void SetInitialized(bool value);

    unsigned char unknown008[0x8];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
    unsigned char unknown014[0xC];
};

// BSIMusicTrack's slots 00-0A after CommonLibF4 TESForms.h; slot 0B named by its offset.
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool immediate, float fadeTime);
    virtual float GetDurationImpl() const;
    virtual uint32_t GetType() const;
    virtual bool TestCanPlay() const;
    virtual uint32_t GetMusicStatus() const;
    virtual void DoSetDuckingAttenuation(uint16_t ducking);
    virtual void DoClearDucking();
    virtual void InitItem(TESForm* form);

    unsigned char unknown008[0x8];
};

class BGSMusicTrack : public BSIMusicTrack
{
};

// src: RTTI (BGSMusicTrackFormWrapper); bases and trackImpl after CommonLibF4 TESForms.h.
class BGSMusicTrackFormWrapper : public TESForm, public BSIMusicTrack
{
public:
    void InitItemImpl();

    BGSMusicTrack* trackImpl;
};

void BGSMusicTrackFormWrapper::InitItemImpl()
{
    if (!TestFlag(3) && trackImpl)
    {
        trackImpl->InitItem(this);
        SetInitialized(true);
    }
}
}   // namespace ns_BGSMusicTrackFormWrapper_InitItemImpl

// @f4 0x1404baa10  shared/tesforms/gameplay/BGSMusicTrackFormWrapper.cpp:40
namespace ns_BGSMusicTrackFormWrapper_ClearData {
void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t key, uint32_t seed);

class Listener;

class BGSMusicTrack
{
public:
    virtual ~BGSMusicTrack();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish();
    virtual void GetDurationImpl();
    virtual uint32_t GetID();
};

class Listener
{
public:
    virtual ~Listener();
    virtual void Create();
    virtual void OnRelease(BGSMusicTrack* subject);
};

struct ListenerEntry
{
    uint32_t key;
    Listener* value;
    ListenerEntry* next;
};

struct ListenerIterator
{
    ListenerEntry* entry;

    ListenerIterator(ListenerEntry* e) : entry(e) {}
};

struct ListenerMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ListenerEntry* sentinel;
    ListenerEntry storage[8];
    ListenerEntry* entries;

    ListenerIterator Find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(hash, key, 0);
        ListenerEntry* found = 0;
        if (entries) {
            ListenerEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return ListenerIterator(found);
    }
};

struct ListenerManager
{
    uint64_t unk00;
    ListenerMap listeners;
};

ListenerManager* BSTSingletonImplicit_QInstance_BSIMusicTrack();

struct BGSMusicTrackFormWrapper
{
    uint8_t unk00[0x30];
    BGSMusicTrack* subject;

    void BGSMusicTrackFormWrapper_ClearData();
};

// Tells the listener registered for the held subject's id that it is released, then forgets the subject.
void BGSMusicTrackFormWrapper::BGSMusicTrackFormWrapper_ClearData()
{
    if (subject) {
        uint32_t id = subject->GetID();
        BGSMusicTrack* released = subject;
        ListenerManager* manager = BSTSingletonImplicit_QInstance_BSIMusicTrack();
        ListenerIterator it = manager->listeners.Find(id);
        if (it.entry && it.entry->value)
            it.entry->value->OnRelease(released);
        subject = 0;
    }
}
}   // namespace ns_BGSMusicTrackFormWrapper_ClearData

// @f4 0x1404baae0  shared/tesforms/gameplay/BGSMusicTrackFormWrapper.cpp:117
namespace ns_BGSMusicTrackFormWrapper_DoUpdate {
// BGSMusicTrackFormWrapper_DoUpdate: calls virtual function 1 of the object held at +0x10.
// src: reasoned (name unknown)
class BSIMusicTrack {
public:
    virtual void Unk00();
    virtual void DoUpdate();  // 08
};

struct BGSMusicTrackFormWrapper {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    BSIMusicTrack* inner;  // 10

    void BGSMusicTrackFormWrapper_DoUpdate();
};

void BGSMusicTrackFormWrapper::BGSMusicTrackFormWrapper_DoUpdate()
{
    inner->DoUpdate();
}
}   // namespace ns_BGSMusicTrackFormWrapper_DoUpdate

// @f4 0x1404bab00  shared/tesforms/gameplay/BGSMusicTrackFormWrapper.cpp:123
namespace ns_BGSMusicTrackFormWrapper_DoPlay {
// BGSMusicTrackFormWrapper_DoPlay: calls virtual function 2 of the object held at +0x10.
// src: reasoned (name unknown)
class BSIMusicTrack {
public:
    virtual void Unk00();
    virtual void DoUpdate();
    virtual void DoPlay();  // 10
};

struct BGSMusicTrackFormWrapper {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    BSIMusicTrack* inner;  // 10

    void BGSMusicTrackFormWrapper_DoPlay();
};

void BGSMusicTrackFormWrapper::BGSMusicTrackFormWrapper_DoPlay()
{
    inner->DoPlay();
}
}   // namespace ns_BGSMusicTrackFormWrapper_DoPlay

// @f4 0x1404bab20  shared/tesforms/gameplay/BGSMusicTrackFormWrapper.cpp:129
namespace ns_BGSMusicTrackFormWrapper_DoPause {
// BGSMusicTrackFormWrapper_DoPause: calls virtual function 3 of the object held at +0x10.
// src: reasoned (name unknown)
class BSIMusicTrack {
public:
    virtual void Unk00();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();  // 18
};

struct BGSMusicTrackFormWrapper {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    BSIMusicTrack* inner;  // 10

    void BGSMusicTrackFormWrapper_DoPause();
};

void BGSMusicTrackFormWrapper::BGSMusicTrackFormWrapper_DoPause()
{
    inner->DoPause();
}
}   // namespace ns_BGSMusicTrackFormWrapper_DoPause

// @f4 0x1404bab40  shared/tesforms/gameplay/BGSMusicTrackFormWrapper.cpp:135
namespace ns_BGSMusicTrackFormWrapper_DoFinish {
// BGSMusicTrackFormWrapper_DoFinish: calls virtual function 4 of the object held at +0x10.
// src: reasoned (name unknown)
class BSIMusicTrack {
public:
    virtual void Unk00();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish();  // 20
};

struct BGSMusicTrackFormWrapper {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    BSIMusicTrack* inner;  // 10

    void BGSMusicTrackFormWrapper_DoFinish();
};

void BGSMusicTrackFormWrapper::BGSMusicTrackFormWrapper_DoFinish()
{
    inner->DoFinish();
}
}   // namespace ns_BGSMusicTrackFormWrapper_DoFinish

// @f4 0x1404bab60  shared/tesforms/gameplay/BGSMusicTrackFormWrapper.cpp:141
namespace ns_BGSMusicTrackFormWrapper_GetDurationImpl {
// BGSMusicTrackFormWrapper_GetDurationImpl: calls virtual function 5 of the object held at +0x10.
// src: reasoned (name unknown)
class BSIMusicTrack {
public:
    virtual void Unk00();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish();
    virtual void GetDurationImpl();  // 28
};

struct BGSMusicTrackFormWrapper {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    BSIMusicTrack* inner;  // 10

    void BGSMusicTrackFormWrapper_GetDurationImpl();
};

void BGSMusicTrackFormWrapper::BGSMusicTrackFormWrapper_GetDurationImpl()
{
    inner->GetDurationImpl();
}
}   // namespace ns_BGSMusicTrackFormWrapper_GetDurationImpl

// @f4 0x1404bab80  shared/tesforms/gameplay/BGSMusicTrackFormWrapper.cpp:147
namespace ns_BGSMusicTrackFormWrapper_GetType {
// BGSMusicTrackFormWrapper_GetType: calls virtual function 6 of the object held at +0x10.
// src: reasoned (name unknown)
class BSIMusicTrack {
public:
    virtual void Unk00();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish();
    virtual void GetDurationImpl();
    virtual void GetType();  // 30
};

struct BGSMusicTrackFormWrapper {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    BSIMusicTrack* inner;  // 10

    void BGSMusicTrackFormWrapper_GetType();
};

void BGSMusicTrackFormWrapper::BGSMusicTrackFormWrapper_GetType()
{
    inner->GetType();
}
}   // namespace ns_BGSMusicTrackFormWrapper_GetType

// @f4 0x1404baba0  shared/tesforms/gameplay/BGSMusicTrackFormWrapper.cpp:153
namespace ns_BGSMusicTrackFormWrapper_TestCanPlay {
// BGSMusicTrackFormWrapper_TestCanPlay: calls virtual function 7 of the object held at +0x10.
// src: reasoned (name unknown)
class BSIMusicTrack {
public:
    virtual void Unk00();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish();
    virtual void GetDurationImpl();
    virtual void GetType();
    virtual void TestCanPlay();  // 38
};

struct BGSMusicTrackFormWrapper {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    BSIMusicTrack* inner;  // 10

    void BGSMusicTrackFormWrapper_TestCanPlay();
};

void BGSMusicTrackFormWrapper::BGSMusicTrackFormWrapper_TestCanPlay()
{
    inner->TestCanPlay();
}
}   // namespace ns_BGSMusicTrackFormWrapper_TestCanPlay

// @f4 0x1404babc0  shared/tesforms/gameplay/BGSMusicTrackFormWrapper.cpp:159
namespace ns_BGSMusicTrackFormWrapper_GetMusicStatus {
// BGSMusicTrackFormWrapper_GetMusicStatus: calls virtual function 8 of the object held at +0x10.
// src: reasoned (name unknown)
class BSIMusicTrack {
public:
    virtual void Unk00();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish();
    virtual void GetDurationImpl();
    virtual void GetType();
    virtual void TestCanPlay();
    virtual void GetMusicStatus();  // 40
};

struct BGSMusicTrackFormWrapper {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    BSIMusicTrack* inner;  // 10

    void BGSMusicTrackFormWrapper_GetMusicStatus();
};

void BGSMusicTrackFormWrapper::BGSMusicTrackFormWrapper_GetMusicStatus()
{
    inner->GetMusicStatus();
}
}   // namespace ns_BGSMusicTrackFormWrapper_GetMusicStatus

// @f4 0x1404babe0  shared/tesforms/gameplay/BGSMusicTrackFormWrapper.cpp:165
namespace ns_BGSMusicTrackFormWrapper_DoSetDuckingAttenuation {
// BGSMusicTrackFormWrapper_DoSetDuckingAttenuation: calls virtual function 9 of the object held at +0x10.
// src: reasoned (name unknown)
class BSIMusicTrack {
public:
    virtual void Unk00();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish();
    virtual void GetDurationImpl();
    virtual void GetType();
    virtual void TestCanPlay();
    virtual void GetMusicStatus();
    virtual void DoSetDuckingAttenuation();  // 48
};

struct BGSMusicTrackFormWrapper {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    BSIMusicTrack* inner;  // 10

    void BGSMusicTrackFormWrapper_DoSetDuckingAttenuation();
};

void BGSMusicTrackFormWrapper::BGSMusicTrackFormWrapper_DoSetDuckingAttenuation()
{
    inner->DoSetDuckingAttenuation();
}
}   // namespace ns_BGSMusicTrackFormWrapper_DoSetDuckingAttenuation

// @f4 0x1404bac00  shared/tesforms/gameplay/BGSMusicTrackFormWrapper.cpp:171
namespace ns_BGSMusicTrackFormWrapper_DoClearDucking {
// BGSMusicTrackFormWrapper_DoClearDucking: calls virtual function 10 of the object held at +0x10.
// src: reasoned (name unknown)
class BSIMusicTrack {
public:
    virtual void Unk00();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish();
    virtual void GetDurationImpl();
    virtual void GetType();
    virtual void TestCanPlay();
    virtual void GetMusicStatus();
    virtual void DoSetDuckingAttenuation();
    virtual void DoClearDucking();  // 50
};

struct BGSMusicTrackFormWrapper {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    BSIMusicTrack* inner;  // 10

    void BGSMusicTrackFormWrapper_DoClearDucking();
};

void BGSMusicTrackFormWrapper::BGSMusicTrackFormWrapper_DoClearDucking()
{
    inner->DoClearDucking();
}
}   // namespace ns_BGSMusicTrackFormWrapper_DoClearDucking

// @f4 0x1404bac10  bscore/BSTScatterTable.h:342
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicTrackFormWrapper(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}

// @f4 0x1404bac80  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSMusicTrackFormWrapper_120_ctor {
class BGSMusicTrackFormWrapper;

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
ConcreteFormFactory<BGSMusicTrackFormWrapper, 120>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(120, this);
}
}   // namespace ns_ConcreteFormFactory_BGSMusicTrackFormWrapper_120_ctor

// @f4 0x1404bacf0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSMusicTrackFormWrapper_120_dtor {
class BGSMusicTrackFormWrapper;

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
ConcreteFormFactory<BGSMusicTrackFormWrapper, 120>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(120);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSMusicTrackFormWrapper_120_dtor

// @f4 0x1404bad60
namespace ns_ConcreteFormFactory_BGSMusicTrackFormWrapper_120_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSMusicTrackFormWrapper (form type 0x78).
struct BGSMusicTrackFormWrapperFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_BGSMusicTrackFormWrapper_120_vftable; // ConcreteFormFactory<BGSMusicTrackFormWrapper, 120> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSMusicTrackFormWrapperFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSMusicTrackFormWrapper,120> (scalar deleting destructor)
BGSMusicTrackFormWrapperFormFactory* BGSMusicTrackFormWrapperFormFactory_DeletingDestructor(BGSMusicTrackFormWrapperFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_BGSMusicTrackFormWrapper_120_vftable;
    IFormFactory_UnregisterFormFactory(0x78);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_BGSMusicTrackFormWrapper_120_scalar_deleting_dtor

// @f4 0x1404badd0
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSMusicTrackFormWrapper {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void IFormFactory_dtor(void* factory);
void IFormFactory_UnregisterFormFactory(uint8_t formType);

class BGSMusicTrackFormWrapper;

template<class Form, uint32_t FormType>
struct ConcreteFormFactory
{
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }

    virtual Form* Create();
};

struct MusicTrackFactory : ConcreteFormFactory<BGSMusicTrackFormWrapper, 0x78>
{
    MusicTrackFactory* ConcreteObjectFormFactory_scalar_deleting_dtor_BGSMusicTrackFormWrapper(uint32_t flags);
};

MusicTrackFactory* MusicTrackFactory::ConcreteObjectFormFactory_scalar_deleting_dtor_BGSMusicTrackFormWrapper(uint32_t flags)
{
    this->ConcreteFormFactory::~ConcreteFormFactory();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSMusicTrackFormWrapper

// @f4 0x1404bae40
namespace ns_BGSMusicTrackFormWrapper_scalar_deleting_dtor {
extern "C" void* BGSMusicTrackFormWrapper_vftable_TESForm;
extern "C" void* BGSMusicTrackFormWrapper_vftable_BSIMusicTrack;
extern "C" void* BSIMusicTrack_vftable;
extern "C" void BGSMusicTrackFormWrapper_ClearData(void* self);
extern "C" void TESForm_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct BGSMusicTrackFormWrapper {
    void* vtable;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    void* vtable20;
};

extern "C" void* BGSMusicTrackFormWrapper_scalar_deleting_dtor(BGSMusicTrackFormWrapper* self, int flags)
{
    self->vtable = &BGSMusicTrackFormWrapper_vftable_TESForm;
    self->vtable20 = &BGSMusicTrackFormWrapper_vftable_BSIMusicTrack;
    BGSMusicTrackFormWrapper_ClearData(self);
    self->vtable20 = &BSIMusicTrack_vftable;
    TESForm_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BGSMusicTrackFormWrapper_scalar_deleting_dtor

// @f4 0x1404baef0  bssystem/bstcreatefactory.h:79
class BSFixedString;
class FactoryManager;

FactoryManager* BSTSingletonImplicit_QInstance_BSIMusicTrack();
FactoryCreator* BSTFactoryManager_GetFactory_BSIMusicTrack(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_BSIMusicTrack(BSTSingletonImplicit_QInstance_BSIMusicTrack(), name);
    if (creator)
        result = creator->Create();
    return result;
}

// @f4 0x1404bafb0  bssystem/bstcreatefactory.h:92
namespace ns_BSTCreateFactoryManager_unsigned_int_BSIMusicTrack_8_Destroy {
extern "C" void* BSTSingletonImplicit_QInstance_BSIMusicTrack();
extern "C" void* BSTFactoryManager_GetFactory_BSIMusicTrack(void* self, void* key);

extern "C" void BSTCreateFactoryManager_unsigned_int_BSIMusicTrack_8_Destroy(void* arIdentifier, void* apCreatedObject)
{
    void* ctx = BSTSingletonImplicit_QInstance_BSIMusicTrack();
    void* obj = BSTFactoryManager_GetFactory_BSIMusicTrack(ctx, arIdentifier);
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, void*);
        Func func = reinterpret_cast<Func>(vtable[2]);
        func(obj, apCreatedObject);
    }
}
}   // namespace ns_BSTCreateFactoryManager_unsigned_int_BSIMusicTrack_8_Destroy

// @f4 0x1404bb000  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicTrackFormWrapper_2 {
// A node stored in one of the table's hash buckets.
struct HashNode
{
    uint32_t key;      // +0x00
    uint32_t field04;  // +0x04
    uint64_t field08;  // +0x08
    HashNode* next;    // +0x10
};

// The header of the chained hash table.
struct HashTable
{
    uint32_t field00;  // +0x00
    uint32_t count;    // +0x04
    uint64_t m_next;  // +0x08
    HashNode* end;     // +0x10

    HashNode* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicTrackFormWrapper_2(HashNode* buckets, uint32_t hash, uint32_t* key);
};

// Looks up a node by key in the bucket selected by the hash, stopping at the
// table's end sentinel.  Returns the matching node, or null.
HashNode* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicTrackFormWrapper_2(HashNode* apTable, uint32_t aHashValue, uint32_t* aKey)
{
    HashNode* found = nullptr;
    if (!apTable)
        goto done;

    HashNode* node = &apTable[(this->count - 1) & aHashValue];
    if (!node)
        goto done;
    if (!node->next)
        goto done;

    uint32_t wanted = *aKey;
    do
    {
        if (node->key == wanted)
        {
            found = node;
            break;
        }
        node = node->next;
        if (!node)
            goto done;
    } while (node != this->end);

done:
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicTrackFormWrapper_2

// @f4 0x1404bb060  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSIMusicTrack {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    HashEntry* sentinel;
    uint64_t unk18;
    uint64_t m_hashPart;
    uint64_t m_arrayPart;
    uint64_t unk30;
    uint64_t m_freeNode;
    uint64_t m_lastNode;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    HashEntry* entries;

    bool BSTScatterTableBase_GetAtImpl_BSIMusicTrack(const uint32_t& key, void*& value) const;
};

bool HashTable::BSTScatterTableBase_GetAtImpl_BSIMusicTrack(const uint32_t& aKey, void*& aValue) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);
    HashEntry* found = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool ok = found != 0;
    if (ok)
        aValue = found->value;
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSIMusicTrack

// @f4 0x1404bb110  bssystem/bstfactory.h:124
namespace ns_BSTFactoryManager_GetFactory_BSIMusicTrack {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0xc0];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint32_t& arName)
{
    void* value = 0;
    Entry* e = table->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_BSIMusicTrack

// @f4 0x1404bb1a0  shared/formcomponents/TESForm.h:219
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMusicTrackFormWrapper factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMusicTrackFormWrapperFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x78);
}

// @f4 0x1404bb1b0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSMusicTrackFormWrapper_120_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSMusicTrackFormWrapper_120_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSMusicTrackFormWrapper_120_GetFormName

// @f4 0x1404bb1c0  shared/formcomponents/TESForm.h:235
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMusicTrackFormWrapper factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMusicTrackFormWrapperFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}

// @f4 0x1404bb1d0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_GetObjectName_BGSMusicTrackFormWrapper {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName_BGSMusicTrackFormWrapper(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_GetObjectName_BGSMusicTrackFormWrapper

// @f4 0x1404bb1e0  shared/formcomponents/TESForm.h:234
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSMusicTrackFormWrapper factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSMusicTrackFormWrapperFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x4d);
}

// @f4 0x1404bb1f0  bsmusic/BSIMusicTrack.h:59
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
};


void BSIMusicTrack_GetTrackType(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s6();
    return;
}

// @f4 0x1404bb200  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSIMusicTrack(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x1429d0630  shared/tesforms/gameplay/BGSMusicTrackFormWrapper.cpp:19
// Form-factory registration for BGSMusicTrackFormWrapper (form id 0x78).
// src: RTTI (ConcreteObjectFormFactory<BGSMusicTrackFormWrapper,...> vtable in the image).

extern "C" {
    extern void* sMusicTrackFactory;   // registration slot (holds a factory vtable pointer)
    extern unsigned char ConcreteObjectFormFactory_BGSMusicTrackFormWrapper_120_77_8_vftable;   // ConcreteObjectFormFactory<BGSMusicTrackFormWrapper,...> vtable
    void IFormFactory_RegisterFormFactory(unsigned char, void*);
    void atexit_sMusicTrackFactory();
    void atexit_atonexit(void*);
}

void init_sMusicTrackFactory()
{
    IFormFactory_RegisterFormFactory(0x78, &sMusicTrackFactory);
    sMusicTrackFactory = (void*)&ConcreteObjectFormFactory_BGSMusicTrackFormWrapper_120_77_8_vftable;
    return atexit_atonexit((void*)&atexit_sMusicTrackFactory);
}

// @f4 0x142b6be20
namespace ns_atexit_sMusicTrackFactory {
// Registers the BGSMusicTrackFormWrapper form factory with the form factory registry.
void atexit_sMusicTrackFactory();

extern void* sMusicTrackFactory;   // current form factory being registered
extern char  ConcreteFormFactory_BGSMusicTrackFormWrapper_120_vftable;   // ConcreteFormFactory<BGSMusicTrackFormWrapper> vtable
extern void IFormFactory_UnregisterFormFactory(unsigned char a);
extern void IFormFactory_dtor(void* a);

void atexit_sMusicTrackFactory()
{
    sMusicTrackFactory = &ConcreteFormFactory_BGSMusicTrackFormWrapper_120_vftable;
    IFormFactory_UnregisterFormFactory(0x78u);
    IFormFactory_dtor(&sMusicTrackFactory);
}
}   // namespace ns_atexit_sMusicTrackFactory
