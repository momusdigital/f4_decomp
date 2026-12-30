// Functions of shared/tesforms/gameplay/BGSMusicType in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include <stdlib.h>
#include "shared/BSIMusicTrack.h"
#include "shared/IFormFactory.h"
#include "shared/InstancePool.h"
#include "shared/PoolState.h"
#include "shared/ScrapBuffer.h"
#include "shared/TESModel.h"
#include "enums/OBJECT_TYPE.h"

// @f4 0x1404bb220  shared/tesforms/gameplay/BGSMusicType.cpp:60
namespace ns_BGSMusicType_DoUpdate {
enum MusicStatus
{
    MusicIdle = 0,
    MusicStopping = 3,
    MusicStopped = 4
};

struct BSIMusicTrack
{
    virtual void ReservedSlot0();
    virtual void Update();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual MusicStatus GetStatus();
};

struct BGSMusicType
{
    void* dispatch;
    uint32_t uiFlags;
    uint32_t priority;
    float fFadeTime;
    uint32_t currentTrack;
    uint8_t trackSettings[24];
    BSIMusicTrack** tracks;
    uint32_t trackCapacity;
    uint32_t trackOrder;
    uint32_t trackCount;
    uint32_t trackPosition;
    MusicStatus status;

    void BGSMusicType_DoUpdate();
};

void BGSMusicType::BGSMusicType_DoUpdate()
{
    const uint32_t repeatFlag = 1;
    const uint32_t completedFlag = 0x10;

    if (trackCount == 0)
    {
        status = MusicStopped;
        return;
    }

    if (status != MusicStopping && status != MusicStopped &&
        tracks[currentTrack]->GetStatus() == MusicStopped)
    {
        if ((reinterpret_cast<const uint8_t&>(uiFlags) & repeatFlag) == 0)
        {
            status = MusicIdle;
        }
        else
        {
            uiFlags |= completedFlag;
            status = MusicStopped;
        }
    }
    else if (status == MusicStopping)
    {
        status = tracks[currentTrack]->GetStatus();
    }

    tracks[currentTrack]->Update();
}
}   // namespace ns_BGSMusicType_DoUpdate

// @f4 0x1404bb700  shared/tesforms/gameplay/BGSMusicType.cpp:189
namespace ns_BGSMusicType_DoPause {
// Pauses the music type: its current track pauses when the index is in range, and its status becomes paused (2).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// A BSTArray's layout over the shared headers: its heap block, then its element count.
template <class T>
class BSTArray
{
public:
    uint32_t size() const { return base.size; }
    T& operator[](uint32_t index) { return static_cast<T*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: CommonLibF4 FormComponents.h (slots 00-03)
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
};

// src: CommonLibF4 FormComponents.h (slots 00-07 and members)
class BSIMusicType
{
public:
    virtual void DoUpdate() = 0;
    virtual void DoPlay() = 0;
    virtual void DoPause() = 0;
    virtual void DoFinish(bool immediate) = 0;
    virtual void DoApplyDuckingAttenuation(uint16_t ducking);
    virtual void DoClearDucking();
    virtual void DoPrepare();
    virtual ~BSIMusicType();

    uint32_t flags;                     // 08
    int8_t priority;                    // 0C
    int8_t padding;                     // 0D
    uint16_t ducksOtherMusicBy;         // 0E
    float fadeTime;                     // 10
    uint32_t currentTrackIndex;         // 14
    BSTArray<uint32_t> trackHistory;    // 18
    BSTArray<BSIMusicTrack*> tracks;    // 30
    int32_t typeStatus;                 // 48 (MUSIC_STATUS)
};


// src: RTTI (BGSMusicType; BSIMusicType at +0x20)
class BGSMusicType : public TESForm, public BSIMusicType
{
public:
    void DoPause();   // src: CommonLibF4 FormComponents.h (BSIMusicType slot 02; vtable from the f4decomp symbol map)
};

void BGSMusicType::DoPause()
{
    if (currentTrackIndex < tracks.size())
        tracks[currentTrackIndex]->DoPause();
    typeStatus = 2;
}
}   // namespace ns_BGSMusicType_DoPause

// @f4 0x1404bb750  shared/tesforms/gameplay/BGSMusicType.cpp:198
namespace ns_BGSMusicType_DoFinish {
// addr: 0x1404bb750
// src: public symbol (BGSMusicType::DoFinish)

class BSIMusicTrack {
public:
    virtual ~BSIMusicTrack();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool abImmediate, float afFadeTime);
    virtual float GetDurationImpl();
    virtual uint32_t GetType();
    virtual bool TestCanPlay();
    virtual int32_t GetMusicStatus();

    int32_t eTrackStatus;
};

struct TrackArray : BSTArrayHeapAllocator, BSTArrayBase {
};

class BGSMusicType {
public:
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void BGSMusicType_DoFinish(bool abImmediate);
    virtual void DoApplyDuckingAttenuation(uint16_t ausDuck);
    virtual void DoClearDucking();
    virtual void DoPrepare();
    virtual ~BGSMusicType();

    uint32_t uiFlags;
    uint8_t ucPriority;
    uint8_t ucPadding;
    uint16_t usDucksOtherMusicBy;
    float fFadeTime;
    uint32_t uiCurrentTrackIndex;
    TrackArray TrackHistoryA;
    TrackArray TracksA;
    int32_t eTypeStatus;
};

void BGSMusicType::BGSMusicType_DoFinish(bool abImmediate)
{
    if (uiCurrentTrackIndex < TracksA.size) {
        BSIMusicTrack* pTrack = ((BSIMusicTrack**)TracksA.data)[uiCurrentTrackIndex];
        pTrack->DoFinish(abImmediate, fFadeTime);

        if (abImmediate) {
            eTypeStatus = 4;
            return;
        }

        BSIMusicTrack* pPlaying = ((BSIMusicTrack**)TracksA.data)[uiCurrentTrackIndex];
        eTypeStatus = pPlaying->GetMusicStatus();
    } else {
        eTypeStatus = 4;
    }
}
}   // namespace ns_BGSMusicType_DoFinish

// @f4 0x1404bb7d0  shared/tesforms/gameplay/BGSMusicType.cpp:112
class BGSMusicType_DoApplyDuckingAttenuation_Item
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Run(void* value); // 0x48
};

// Reasoned: runs the item at the cursor (0x14) when it is in range (items at 0x30, count at 0x40).
struct BGSMusicType_DoApplyDuckingAttenuation_List
{
    void BGSMusicType_DoApplyDuckingAttenuation(void* value);

    uint8_t               unk00[0x14];
    uint32_t              cursor; // 0x14
    uint8_t               unk18[0x18];
    BGSMusicType_DoApplyDuckingAttenuation_Item** items;  // 0x30
    uint64_t              unk38;
    uint32_t              count;  // 0x40
};

void BGSMusicType_DoApplyDuckingAttenuation_List::BGSMusicType_DoApplyDuckingAttenuation(void* value)
{
    if (cursor < count)
        items[cursor]->Run(value);
}

// @f4 0x1404bb800  shared/tesforms/gameplay/BGSMusicType.cpp:119
class BGSMusicType_DoClearDucking_Item
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();    virtual void Run(); // 0x50
};

// Reasoned: runs the item at the cursor (0x14) when it is in range (items at 0x30, count at 0x40).
struct BGSMusicType_DoClearDucking_List
{
    void BGSMusicType_DoClearDucking();

    uint8_t               unk00[0x14];
    uint32_t              cursor; // 0x14
    uint8_t               unk18[0x18];
    BGSMusicType_DoClearDucking_Item** items;  // 0x30
    uint64_t              unk38;
    uint32_t              count;  // 0x40
};

void BGSMusicType_DoClearDucking_List::BGSMusicType_DoClearDucking()
{
    if (cursor < count)
        items[cursor]->Run();
}

// @f4 0x1404bb830  shared/tesforms/gameplay/BGSMusicType.cpp:48
// BGSMusicType constructor.  src: RTTI (??_7BGSMusicType@@6B@ and the BSIMusicType RTTI base)
extern char BGSMusicType_vftable_TESForm[];   // BGSMusicType primary vtable
extern char BGSMusicType_vftable_BSIMusicType[];   // BGSMusicType secondary (BSIMusicType) vtable

void TESForm_ctor(void* object);
void BSIMusicType_ctor(void* object);
void BSFixedString_ctor(void* object);

struct BGSMusicType
{
    void* vftable;      // 0x00
    uint64_t SourceFiles_pArray;     // 0x08
    uint64_t unk10;     // 0x10
    uint16_t sInGameFormFlags;     // 0x18
    uint8_t formType;   // 0x1a
    uint8_t unk1B;      // 0x1b
    uint32_t unk1C;     // 0x1c
    void* musicVftable; // 0x20
    uint64_t unk28;     // 0x28
    uint64_t unk30;     // 0x30
    uint64_t TrackHistoryA_pBuffer;     // 0x38
    uint64_t unk40;     // 0x40
    uint64_t unk48;     // 0x48
    uint64_t TracksA_pBuffer;     // 0x50
    uint64_t unk58;     // 0x58
    uint64_t unk60;     // 0x60
    uint64_t unk68;     // 0x68
    void* cFormEditorID_pData;        // 0x70

    BGSMusicType();
};

BGSMusicType::BGSMusicType()
{
    TESForm_ctor(this);
    BSIMusicType_ctor(&musicVftable);
    vftable = BGSMusicType_vftable_TESForm;
    musicVftable = BGSMusicType_vftable_BSIMusicType;
    BSFixedString_ctor(&cFormEditorID_pData);
    formType = 0x71;
}

// @f4 0x1404bb890  shared/tesforms/gameplay/BGSMusicType.cpp:54
namespace ns_BGSMusicType_dtor {
struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSMusicType
{
    void* vtable;
    uint8_t unk08[0x18];
    void* vtable20;
    uint32_t uiFlags;
    uint8_t ucPriority;
    uint16_t usDucksOtherMusicBy;
    void* unk30;
    HeapArray TrackHistoryA;
    HeapArray TracksA;
    void* unk68;
    void* cFormEditorID;
};

extern void* BGSMusicType_vftable_TESForm[];
extern void* BGSMusicType_vftable_BSIMusicType[];

void BSFixedString_dtor(void* string);
void BSIMusicType_dtor(void* musicType);
void TESForm_dtor(void* form);

static inline void ClearArray(HeapArray* array)
{
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
}

void BGSMusicType_dtor(BGSMusicType* music)
{
    music->vtable = BGSMusicType_vftable_TESForm;
    music->vtable20 = BGSMusicType_vftable_BSIMusicType;

    ClearArray(&music->TracksA);
    ClearArray(&music->TrackHistoryA);

    music->unk30 = 0;
    music->uiFlags = 0;
    music->ucPriority = 0x32;
    music->usDucksOtherMusicBy = 0;

    BSFixedString_dtor(&music->cFormEditorID);
    BSIMusicType_dtor(&music->vtable20);
    TESForm_dtor(music);
}
}   // namespace ns_BGSMusicType_dtor

// @f4 0x1404bb930  shared/tesforms/gameplay/BGSMusicType.cpp:220
namespace ns_BGSMusicType_ClearData {
struct Array
{
    void Clear()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

// src: RTTI
class BGSMusicType
{
public:
    void ClearData();

    uint8_t         unk00[0x28];
    uint32_t        uiFlags;    // 0x28
    uint8_t         ucPriority;    // 0x2C
    uint8_t         ucPadding;
    uint16_t        usDucksOtherMusicBy;    // 0x2E
    uint64_t        unk30;    // 0x30
    Array first;    // 0x38
    Array second;   // 0x50
};

// Resets the music type to its defaults.
void BGSMusicType::ClearData()
{
    second.Clear();
    first.Clear();
    unk30 = 0;
    uiFlags = 0;
    usDucksOtherMusicBy = 0;
    ucPriority = 50;
}
}   // namespace ns_BGSMusicType_ClearData

// @f4 0x1404bb990  shared/tesforms/gameplay/BGSMusicType.cpp:273
namespace ns_BGSMusicType_Load {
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
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_WNAM = 0x4D414E57,
    CHUNK_TNAM = 0x4D414E54,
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
    virtual void ClearData();                                     // slot 8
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



// stand-in: BSTArray<BSIMusicTrack*> (the template is not in include/ yet)
class MusicTrackArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_SetSize(uint32_t count);         // resizes the array to count elements

    BSIMusicTrack** data_() const { return static_cast<BSIMusicTrack**>(data); }
};

// The engine-side music type.  src: modding community (BSIMusicType)
class BSIMusicType
{
public:
    virtual ~BSIMusicType();

    uint32_t m_flags;                   // 08
    uint8_t m_priority;                 // 0c
    uint8_t pad0d;
    uint16_t m_duckingDecibels;         // 0e
    float m_fadeDuration;               // 10
    uint8_t pad14[0x30 - 0x14];
    MusicTrackArray m_tracks;           // 30
};

class BGSMusicType : public TESForm, public BSIMusicType
{
public:
    bool Load(TESFile* file);
};

// src: RTTI (BGSMusicType vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSMusicType::Load(TESFile* apFile)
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
        case CHUNK_FNAM:
            apFile->GetChunkData(&m_flags, 4);
            break;
        case CHUNK_PNAM: {
            uint32_t uitmp = 0;
            apFile->GetChunkData(&uitmp, 4);
            m_priority = (uint8_t)uitmp;
            m_duckingDecibels = (uint16_t)(uitmp >> 16);
            break;
        }
        case CHUNK_WNAM:
            apFile->GetChunkData(&m_fadeDuration, 4);
            break;
        case CHUNK_TNAM: {
            const uint32_t size = apFile->m_chunkSize;
            const uint32_t count = size >> 2;
            m_tracks.BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_SetSize(count);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(size, 8);
            uint32_t* formIDs = (uint32_t*)buffer.m_data;
            apFile->GetChunkData(formIDs, size);
            for (uint32_t i = 0; i < count; ++i)
                m_tracks.data_()[i] = (BSIMusicTrack*)(uintptr_t)formIDs[i];
            buffer.MemoryManager_AutoScrapBuffer_dtor();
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
}   // namespace ns_BGSMusicType_Load

// @f4 0x1404bbc70  shared/tesforms/gameplay/BGSMusicType.cpp:232
namespace ns_BGSMusicType_InitItemImpl {
class TESFile;

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    virtual void InitItemImpl();
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& id, TESFile* file);
    static TESForm* GetFormByNumericID(uint32_t id);

    uint8_t GetFormType() const { return formType; }

protected:
    bool IsInitialized() const { return (formFlags >> 3) & 1; }

private:
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void SetDwordBitAt10Mask8(uint32_t* form, bool initialized);

class BGSMusicTrackFormWrapper : public TESForm, public BSIMusicTrack {};

enum FormType { kMusicTrackForm = 0x78 };

// The loader stores numeric form IDs in the track entries until initialization resolves them.
union MusicTrackEntry {
    BGSMusicTrackFormWrapper* unresolvedTrack;
    BSIMusicTrack* track;
};

class MusicTrackArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    MusicTrackEntry* Data() { return static_cast<MusicTrackEntry*>(data); }
    MusicTrackEntry& operator[](uint32_t index) { return static_cast<MusicTrackEntry*>(data)[index]; }

    void Remove(uint32_t index, uint32_t count) {
        if (count == size) {
            if (data)
                size = 0;
        } else {
            MoveItems(data, index, index + count, size - count - index, sizeof(MusicTrackEntry));
            size -= count;
        }
    }
};

class BSIMusicType {
public:
    virtual ~BSIMusicType();

protected:
    char playbackState[0x28];
    MusicTrackArray tracks;
};

class BGSMusicType : public TESForm, public BSIMusicType {
public:
    virtual void InitItemImpl();

private:
    BGSMusicTrackFormWrapper* ResolveTrack(uint32_t& id) {
        AddCompileIndex(id, GetFile(-1));
        return dynamic_cast<BGSMusicTrackFormWrapper*>(GetFormByNumericID(id));
    }
};

// src: PC_PDB_2019 0x1404bbc70
void BGSMusicType::InitItemImpl() {
    if (!IsInitialized()) {
        uint32_t tmpID = 0;
        uint32_t retained = 0;
        uint32_t discarded = 0;
        MusicTrackEntry* entry = nullptr;
        MusicTrackEntry* end;
        if (tracks.size)
            entry = tracks.Data();
        if (!tracks.size)
            end = nullptr;
        else
            end = tracks.Data() + tracks.size;

        for (; entry != end; ++entry) {
            BGSMusicTrackFormWrapper* track = entry->unresolvedTrack;
            tmpID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(track));
            if ((!tmpID || (track = ResolveTrack(tmpID))) &&
                track->GetFormType() == kMusicTrackForm) {
                tracks[retained].track = track;
                ++retained;
            } else {
                ++discarded;
            }
        }
        if (discarded)
            tracks.Remove(retained, discarded);
        SetDwordBitAt10Mask8(reinterpret_cast<uint32_t*>(static_cast<TESForm*>(this)), true);
    }
}
}   // namespace ns_BGSMusicType_InitItemImpl

// @f4 0x1404bbdc0  shared/tesforms/gameplay/BGSMusicType.cpp:341
extern "C" {
    void* BSFixedString_QString(void* param_rcx);
    extern void* str_empty;
}

void* BGSMusicType_GetFormEditorID(void* self)
{
    void* param_rcx_adj = (void*)((uint8_t*)self + 0x70);
    void* param_rax = BSFixedString_QString(param_rcx_adj);

    void* result = &str_empty;
    if (param_rax != nullptr)
    {
        result = param_rax;
    }

    return result;
}

// @f4 0x1404bbdf0  shared/tesforms/gameplay/BGSMusicType.cpp:350
namespace ns_BGSMusicType_SetFormEditorID {
// BGSMusicType_SetFormEditorID: 20 bytes.
// Forwarder on BGSMusicType (src: RTTI): steps the incoming pointer 0x70
// bytes forward to the subobject the callee works on. Always returns true.

struct BGSMusicType;

void BSFixedString_operator_shl(BGSMusicType* object);

bool BGSMusicType_SetFormEditorID(BGSMusicType* object)
{
    BSFixedString_operator_shl(reinterpret_cast<BGSMusicType*>(reinterpret_cast<char*>(object) + 0x70));
    return true;
}
}   // namespace ns_BGSMusicType_SetFormEditorID

// @f4 0x1404bbe30  shared/formcomponents/TESForm.h:1165
class TESFile;


class BGSMusicTrackFormWrapper : public TESForm
{
public:
    virtual ~BGSMusicTrackFormWrapper();
};

TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT_BGSMusicTrackFormWrapper(BGSMusicTrackFormWrapper** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(aFormID);
        *apSlot = dynamic_cast<BGSMusicTrackFormWrapper*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}

// @f4 0x1404bbeb0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_uint_BSScrapArrayAllocator {
struct SearchArray
{
    uint8_t unknown000[0x8];
    uint32_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t value;
};

bool IsInArray_uint_BSScrapArrayAllocator(SearchArray* arArray, SearchValue* arValue)
{
    uint32_t count = arArray->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (arArray->entries[i] == arValue->value)
            found = (int)i;
    }
    return found != -1;
}
}   // namespace ns_IsInArray_uint_BSScrapArrayAllocator

// @f4 0x1404bbf10  bscore/bstarrayalg.h:310
namespace ns_IsInArray_unsigned_int_BSScrapArrayAllocator_unsigned_int {
struct SearchArray
{
    uint8_t unknown000[0x8];
    uint32_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t value;
};

bool IsInArray_unsigned_int_BSScrapArrayAllocator_unsigned_int(SearchArray* arArray, SearchValue* arValue)
{
    uint32_t count = arArray->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (arArray->entries[i] == arValue->value)
            found = (int)i;
    }
    return found != -1;
}
}   // namespace ns_IsInArray_unsigned_int_BSScrapArrayAllocator_unsigned_int

// @f4 0x1404bbff0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSMusicType_113_ctor {
class BGSMusicType;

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
ConcreteFormFactory<BGSMusicType, 113>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(113, this);
}
}   // namespace ns_ConcreteFormFactory_BGSMusicType_113_ctor

// @f4 0x1404bc060  bsmusic/BSIMusicType.h:89
namespace ns_BSIMusicType_ctor {
// src: PC_PDB_2019 0x1404bc060
// Shared/TESForms/Gameplay/BGSMusicType.cpp

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pAllocator);
void BSTArrayBase_ctor(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
};

class BSIMusicTrack
{
public:
    enum MUSIC_STATUS
    {
        MUSIC_STATUS_INACTIVE = 0
    };
};

class BSIMusicType
{
public:
    BSIMusicType();
    virtual ~BSIMusicType();

    unsigned int uiFlags;
    unsigned char ucPriority;
    unsigned char ucPadding;
    unsigned short usDucksOtherMusicBy;
    float fFadeTime;
    unsigned int uiCurrentTrackIndex;
    BSTArray<unsigned int, BSTArrayHeapAllocator> TrackHistoryA;
    BSTArray<BSIMusicTrack*, BSTArrayHeapAllocator> TracksA;
    BSIMusicTrack::MUSIC_STATUS eTypeStatus;
};

BSIMusicType::BSIMusicType()
    : uiFlags(0), ucPriority(50), ucPadding(0), usDucksOtherMusicBy(0), fFadeTime(0.0f), uiCurrentTrackIndex(0),
      eTypeStatus(BSIMusicTrack::MUSIC_STATUS_INACTIVE)
{
}
}   // namespace ns_BSIMusicType_ctor

// @f4 0x1404bc0d0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSMusicType_113_dtor {
class BGSMusicType;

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
ConcreteFormFactory<BGSMusicType, 113>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(113);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSMusicType_113_dtor

// @f4 0x1404bc130  bsmusic/BSIMusicType.h:90
namespace ns_BSIMusicType_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T>
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Destroy() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class BSIMusicType {
public:
    virtual ~BSIMusicType();

    uint8_t unk08[0x10];
    Array<void*> tracks;
    Array<void*> conditions;
};

BSIMusicType::~BSIMusicType() {
    conditions.Destroy();
    tracks.Destroy();
}
}   // namespace ns_BSIMusicType_dtor

// @f4 0x1404bc1c0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSMusicTrackFormWrapper_operator_call {
// src: RTTI
class BGSMusicTrackFormWrapper : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSMusicTrackFormWrapper.
BGSMusicTrackFormWrapper* TESForm_DefaultFormIDResolver_BGSMusicTrackFormWrapper_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSMusicTrackFormWrapper*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSMusicTrackFormWrapper_operator_call

// @f4 0x1404bc200
namespace ns_ConcreteFormFactory_BGSMusicType_113_scalar_deleting_dtor {
// ConcreteFormFactory_BGSMusicType_113_scalar_deleting_dtor: ConcreteFormFactory<BGSMusicType, 0x71>, virtual function slot 0 (the deleting
// destructor). Unregisters the factory for form type 0x71, runs the factory base teardown, then
// returns the object to its pool when bit 0 of a_flags asks for it.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

void IFormFactory_UnregisterFormFactory(unsigned char a_formType);
void IFormFactory_dtor(void* a_factory);

class BGSMusicType;

template <class T, int FORM_TYPE>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FORM_TYPE);
        IFormFactory_dtor(this);
    }

    ConcreteFormFactory* ConcreteFormFactory_BGSMusicType_113_scalar_deleting_dtor(unsigned int a_flags);
};

template <class T, int FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>* ConcreteFormFactory<T, FORM_TYPE>::ConcreteFormFactory_BGSMusicType_113_scalar_deleting_dtor(unsigned int a_flags)
{
    this->ConcreteFormFactory::~ConcreteFormFactory();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}

template class ConcreteFormFactory<BGSMusicType, 0x71>;
}   // namespace ns_ConcreteFormFactory_BGSMusicType_113_scalar_deleting_dtor

// @f4 0x1404bc270
namespace ns_ConcreteObjectFormFactory_BGSMusicType_113_68_8_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_BGSMusicType_113_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSMusicType; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSMusicType(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_BGSMusicType_113_vftable;
    IFormFactory_UnregisterFormFactory(113);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMusicType_113_68_8_scalar_deleting_dtor

// @f4 0x1404bc2e0
namespace ns_BGSMusicType_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct BGSMusicType
{
    void BGSMusicType_dtor();
    BGSMusicType* BGSMusicType_scalar_deleting_dtor(uint32_t flags);
};

BGSMusicType* BGSMusicType::BGSMusicType_scalar_deleting_dtor(uint32_t flags)
{
    BGSMusicType_dtor();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSMusicType_scalar_deleting_dtor

// @f4 0x1404bc340
namespace ns_BSIMusicType_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSIMusicType_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSIMusicType_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSIMusicType_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSIMusicType_scalar_deleting_dtor

// @f4 0x1404bc440  bsmusic/BSIMusicType.h:69
// Does nothing (an empty override or callback).
void BSIMusicType_DoApplyDuckingAttenuation()
{
}

// @f4 0x1404bc450  bsmusic/BSIMusicType.h:70
// Does nothing (an empty override or callback).
void BSIMusicType_DoClearDucking()
{
}

// @f4 0x1404bc460  bsmusic/BSIMusicType.h:73
// Does nothing (an empty override or callback).
void BSIMusicType_DoPrepare()
{
}

// @f4 0x1404bc470  bsmusic/BSIMusicType.h:75
namespace ns_BSIMusicType_GetFlag {
struct BSIMusicType
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int uiFlags;
    bool GetFlag(unsigned int mask) const;
};
bool BSIMusicType::GetFlag(unsigned int auiFlag) const
{
    return (uiFlags & auiFlag) != 0;
}
}   // namespace ns_BSIMusicType_GetFlag

// @f4 0x1404bc480  shared/tesforms/gameplay/BGSMusicType.h:86
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

int BSFixedString_QLength(void*);

void BGSMusicType_GetFormEditorIDLength(Object* apArg1)
{
    BSFixedString_QLength(&apArg1->m70);
}

// @f4 0x1404bc490  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSMusicType_113_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMusicType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMusicTypeFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x71);
}
}   // namespace ns_ConcreteFormFactory_BGSMusicType_113_GetFormID

// @f4 0x1404bc4a0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSMusicType_113_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSMusicType_113_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSMusicType_113_GetFormName

// @f4 0x1404bc4b0  bscore/BSTArray.inl:865
typedef uint8_t Entry[4];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count4ByteEntriesFrom0To0(const Entry* const* start, const Entry* const* finish) {
    return finish[0] - start[0];
}

// @f4 0x1404bc4c0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSMusicType_113_68_8_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMusicType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMusicTypeFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMusicType_113_68_8_GetObjectCategory

// @f4 0x1404bc4d0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSMusicType_113_68_8_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSMusicType_113_68_8_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMusicType_113_68_8_GetObjectName

// @f4 0x1404bc4e0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSMusicType_113_68_8_GetObjectType {
class BGSMusicType;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSMusicType, 113, 68, 8> {
public:
    virtual unsigned GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<BGSMusicType, 113, 68, 8>::GetObjectType() const
{
    return OBJECT_MUSICTYPE;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMusicType_113_68_8_GetObjectType

// @f4 0x1404bc4f0  bsmusic/BSIMusicType.h:115
namespace ns_BSIMusicType_QCycleTracks {
struct BSIMusicType
{
    unsigned __int64 unk00;
    unsigned int uiFlags;
    unsigned char QCycleTracks() const;
};
unsigned char BSIMusicType::QCycleTracks() const
{
    unsigned char bits = static_cast<unsigned char>(uiFlags >> 2);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_BSIMusicType_QCycleTracks

// @f4 0x1404bc500  bsmusic/BSIMusicType.h:111
// src: REASONED compares an unsigned field with the requested or fixed value.
bool DwordAt48EqualsWith4(const uint32_t* fields) {
    return fields[18] == 0x4;
}

// @f4 0x1404bc510  bsmusic/BSIMusicType.h:110
// src: REASONED compares an unsigned field with the requested or fixed value.
bool DwordAt48EqualsWith3(const uint32_t* fields) {
    return fields[18] == 0x3;
}

// @f4 0x1404bc520  bsmusic/BSIMusicType.h:109
// src: REASONED compares an unsigned field with the requested or fixed value.
bool DwordAt48EqualsWith2(const uint32_t* fields) {
    return fields[18] == 0x2;
}

// @f4 0x1404bc530  bsmusic/BSIMusicType.h:113
namespace ns_BSIMusicType_QPlaysOnce {
struct BSIMusicType
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    bool flag : 1;
    bool QPlaysOnce() const;
};
bool BSIMusicType::QPlaysOnce() const
{
    return flag;
}
}   // namespace ns_BSIMusicType_QPlaysOnce

// @f4 0x1404bc540  bsmusic/BSIMusicType.h:116
struct BSIMusicType
{
    unsigned __int64 unk00;
    unsigned int uiFlags;
    unsigned char QUseTrackOrder() const;
};
unsigned char BSIMusicType::QUseTrackOrder() const
{
    unsigned char bits = static_cast<unsigned char>(uiFlags >> 3);
    return static_cast<unsigned char>(bits & 0x1ULL);
}

// @f4 0x1404bc610  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        ok = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_SetSize

// @f4 0x1429d0660  shared/tesforms/gameplay/BGSMusicType.cpp:31
extern uint8_t sMusicTypeFactory[];
extern uint8_t ConcreteObjectFormFactory_BGSMusicType_113_68_8_vftable[];

void IFormFactory_RegisterFormFactory(uint8_t formType, void* factory);
int atexit_atonexit(void* callback);
void atexit_sMusicTypeFactory();

// Dynamic initializer of the BGSMusicType form factory: registers the singleton with the form-type table, installs its
// vtable and queues its destructor.  src: reasoned name (RTTI: ConcreteObjectFormFactory<BGSMusicType, ...>)
void initializeMusicTypeFormFactory()
{
    IFormFactory_RegisterFormFactory(0x71, sMusicTypeFactory);
    *(void**)sMusicTypeFactory = ConcreteObjectFormFactory_BGSMusicType_113_68_8_vftable;
    atexit_atonexit(atexit_sMusicTypeFactory);
}
