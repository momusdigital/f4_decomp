// Functions of shared/tesforms/gameplay/BGSMusicSingleTrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <windows.h>
#include "MemoryManager.h"
#include "shared/BSIMusicTrack.h"
#include "shared/CountedList.h"
#include "shared/InstancePool.h"
#include "shared/PoolState.h"
#include "shared/SortedRange.h"
#include "shared/TESCondition.h"
#include "shared/BSISoundCategory.h"
#include "shared/Less.h"
#include "Setting.h"
#include "BSSoundHandle.h"
#include "enums/BSCRC32.h"

// @f4 0x1404b8df0  shared/tesforms/gameplay/BGSMusicSingleTrack.cpp:98
extern int uiSingleClassKey;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int BGSMusicSingleTrack_GetTrackTypeS()
{
    if (uiSingleClassKey == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&uiSingleClassKey, "BGSMusicSingleTrack", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return uiSingleClassKey;
}

// @f4 0x1404b8ef0  shared/tesforms/gameplay/BGSMusicSingleTrack.cpp:112
namespace ns_BGSMusicSingleTrack_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class FloatArray_1404b8ef0 : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~FloatArray_1404b8ef0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class BGSMusicTrack
{
public:
    virtual ~BGSMusicTrack();
    char pad08[0x18 - 8];
};

class BGSMusicSingleTrack : public BGSMusicTrack
{
public:
    struct LoopData
    {
        static void operator delete(void* p) throw()
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(p, false);
        }
        char data[16];
    };

    virtual ~BGSMusicSingleTrack();

    char pad18[0x30 - 0x18];
    FloatArray_1404b8ef0 CuePointsA;    // 0x30
    char pad48[0x58 - 0x48];
    LoopData* pLoopData;                // 0x58
    char pad60[0x70 - 0x60];
};

// src: PC_PDB_2019 0x1404b8ef0
BGSMusicSingleTrack::~BGSMusicSingleTrack()
{
    delete pLoopData;
}
}   // namespace ns_BGSMusicSingleTrack_dtor

// @f4 0x1404b8f80  shared/tesforms/gameplay/BGSMusicSingleTrack.cpp:263
namespace ns_BGSMusicSingleTrack_Load {
enum ChunkID
{
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_LNAM = 0x4D414E4C,
};

class TESFile
{
public:
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    bool TESFile_GetChunkData_uint(void* buffer, uint32_t size);              // reads the current chunk

    uint8_t pad000[0x2b8];
    uint32_t m_chunkSize;   // 2b8
};

class ScrapHeap
{
public:
    void* ScrapHeap_Allocate(size_t size, uint32_t alignment);         // Allocate
    void ScrapHeap_Deallocate(void* memory);                             // Deallocate
};

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    ScrapHeap* GetThreadScrapHeap();
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace BSResource
{
    // src: symbol map (BSResource::ID)
    struct ID
    {
        ID(const char* path);
        ID& operator=(const ID& other)
        {
            m_dir = other.m_dir;
            const uint64_t fileAndExt = ((uint64_t)other.m_ext << 32) | other.m_file;
            m_file = (uint32_t)fileAndExt;
            m_ext = (uint32_t)(fileAndExt >> 32);
            return *this;
        }

        uint32_t m_file;    // 00
        uint32_t m_ext;     // 04
        uint32_t m_dir;     // 08
    };
}

const char* BSResource_PrepareName(char* buffer, uint32_t size, const char* name, const char* folder);  // builds folder\name

// A resource path built into a fixed buffer.
struct ResourcePath
{
    ResourcePath(const char* name, const char* folder) : m_path(BSResource_PrepareName(m_buffer, sizeof(m_buffer), name, folder)) {}

    char m_buffer[0x104];
    const char* m_path;
};

// src: symbol map (FloatArray::SetSize)
class FloatArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t count);

    float* data_() const { return static_cast<float*>(data); }
    float& operator[](uint32_t index) { return data_()[index]; }
};

struct CuePointLess
{
    bool operator()(float a, float b) const { return a < b; }
};

uint32_t ArrayPartitionRecursive_float_ArrayQuickSortFunctor(FloatArray& array, const CuePointLess& less, uint32_t first, uint32_t last);  // partitions, returns the pivot
void ArrayQuickSortRecursive_float_ArrayQuickSortFunctor(FloatArray& array, const CuePointLess& less, uint32_t first, uint32_t last);      // sorts a range

// src: reasoned name (sorts the cue points in place)
inline void SortCuePoints(FloatArray& array)
{
    const uint32_t cueCount = array.size;
    CuePointLess less = {};
    if (cueCount > 1) {
        const uint32_t last = cueCount - 1;
        if (0 < last) {
            const uint32_t pivot = ArrayPartitionRecursive_float_ArrayQuickSortFunctor(array, less, 0, last);
            if (pivot > 0)
                ArrayQuickSortRecursive_float_ArrayQuickSortFunctor(array, less, 0, pivot - 1);
            if (pivot < array.size - 1)
                ArrayQuickSortRecursive_float_ArrayQuickSortFunctor(array, less, pivot + 1, last);
        }
    }
}

struct LoopData
{
    float m_begin;          // 00
    float m_end;            // 04
    uint32_t m_count;       // 08
};

class BGSMusicTrack
{
public:
    virtual ~BGSMusicTrack();

    bool BGSMusicTrack_IsConditionChunk(ChunkID chunk);                            // whether the chunk is a condition chunk
    void BGSMusicTrack_LoadConditions(TESFile* file);                            // loads the conditions

    // src: reasoned name (loads a condition chunk if this is one)
    bool LoadCondition(ChunkID chunk, TESFile* file)
    {
        if (BGSMusicTrack_IsConditionChunk(chunk)) {
            BGSMusicTrack_LoadConditions(file);
            return true;
        }
        return false;
    }

    uint8_t pad08[0x18 - 0x08];
};

// src: RTTI (BGSMusicSingleTrack)
class BGSMusicSingleTrack : public BGSMusicTrack
{
public:
    void Load(TESFile* file);

    BSResource::ID m_trackID;       // 18 ANAM
    BSResource::ID m_finaleID;      // 24 BNAM
    FloatArray m_cuePoints;         // 30 FNAM
    uint8_t pad48[0x58 - 0x48];
    LoopData* m_loopData;           // 58 LNAM
};

// src: reasoned name (vtable slot 12 of BGSMusicSingleTrack: reads the track's chunks)
void BGSMusicSingleTrack::Load(TESFile* apFile)
{
    ChunkID chunk = apFile->TESFile_GetTESChunk();
    while (chunk) {
        if (!LoadCondition(chunk, apFile)) {
            switch (chunk) {
            case CHUNK_ANAM: {
                char pmessage[0x104];
                if (apFile->TESFile_GetChunkData_uint(pmessage, sizeof(pmessage))) {
                    m_trackID = BSResource::ID(ResourcePath(pmessage, "music\\").m_path);
                }
                break;
            }
            case CHUNK_BNAM: {
                char pmessage[0x104];
                if (apFile->TESFile_GetChunkData_uint(pmessage, sizeof(pmessage))) {
                    m_finaleID = BSResource::ID(ResourcePath(pmessage, "music\\").m_path);
                }
                break;
            }
            case CHUNK_FNAM: {
                const uint32_t size = apFile->m_chunkSize;
                const uint32_t count = size >> 2;
                m_cuePoints.SetSize(count);
                float* cuePoints = (float*)GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Allocate(size, 8);
                apFile->TESFile_GetChunkData_uint(cuePoints, size);
                for (uint32_t i = 0; i < count; ++i)
                    m_cuePoints.data_()[i] = cuePoints[i];
                GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Deallocate(cuePoints);
                SortCuePoints(m_cuePoints);
                break;
            }
            case CHUNK_LNAM: {
                LoopData* loopData;
                void* memory = GetMemoryManager().Allocate(sizeof(LoopData), 0, false);
                if (memory) {
                    loopData = static_cast<LoopData*>(memory);
                    loopData->m_begin = 0;
                    loopData->m_end = 0;
                    loopData->m_count = 0;
                } else {
                    loopData = 0;
                }
                m_loopData = loopData;
                apFile->TESFile_GetChunkData_uint(loopData, sizeof(LoopData));
                break;
            }
            }
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->TESFile_GetTESChunk();
    }
}
}   // namespace ns_BGSMusicSingleTrack_Load

// @f4 0x1404b9350  shared/tesforms/gameplay/BGSMusicSingleTrack.cpp:118
namespace ns_BGSMusicSingleTrack_DoUpdate {
namespace BSResource {
    struct FileID {
        uint32_t uiFile;
        uint32_t uiExt;
    };
    struct ID : FileID {
        uint32_t uiDir;
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    // The game keeps QBuffer on BSTArrayHeapAllocator (out-of-line copy 0x140011fe0); the shared header lacks it.
    void* QBuffer() { return data; }
    T& operator[](uint32_t index) { return static_cast<T*>(QBuffer())[index]; }
};


bool BSSoundHandle_IsValid(const BSSoundHandle* handle); // BSSoundHandle::GetSoundType
void DoCrossFade(BSSoundHandle* track, BSSoundHandle* finale); // DoCrossFade
namespace BSAudioUtil { uint32_t SecondsToMilliseconds(float seconds); }

class BSIMusicTrack {
protected:
    enum Status { Playing = 1, Finishing = 3, Finished = 4 }; // inferred labels
    virtual ~BSIMusicTrack();
    virtual void DoUpdate();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void DoFinish(bool immediate, float fade);
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual Status GetStatus() const; // inferred name
    Status eStatus;
};

class BGSMusicTrack : public BSIMusicTrack {
    TESCondition* pConditions; // inferred from InitItem and LoadConditions
};

class BGSMusicSingleTrack : public BGSMusicTrack {
    virtual void DoUpdate();
    struct LoopData {
        float fStart; // inferred names
        float fEnd;
    };
    BSResource::ID TrackID;
    BSResource::ID FinaleID;
    BSTArray<float> CuePointsA;
    uint32_t uiNextCuePoint;
    uint32_t uiLoopsRemaining;
    uint32_t uiLastKnownPlaybackPosition;
    LoopData* pLoopData;
    BSSoundHandle hTrackHandle;
    BSSoundHandle hFinaleHandle;
};

// src: PC_PDB_2019 0x1404b9350
void BGSMusicSingleTrack::DoUpdate()
{
    uint32_t position = hTrackHandle.GetPlaybackPosition();
    if ((GetStatus() == Playing || GetStatus() == Finishing) &&
        !BSSoundHandle_IsValid(&hTrackHandle) && !BSSoundHandle_IsValid(&hFinaleHandle)) {
        eStatus = Finished;
        uiNextCuePoint = 0;
        uiLastKnownPlaybackPosition = 0;
        return;
    }

    if (GetStatus() == Finishing) {
        uint32_t lastCue = BSAudioUtil::SecondsToMilliseconds(CuePointsA[CuePointsA.QSize() - 1]);
        if (lastCue > uiLastKnownPlaybackPosition) {
            uint32_t nextCue = BSAudioUtil::SecondsToMilliseconds(CuePointsA[uiNextCuePoint]);
            if (position >= nextCue || nextCue - position < 50) {
                if (CuePointsA.QSize() && FinaleID.uiFile)
                    DoCrossFade(&hTrackHandle, &hFinaleHandle);
                else
                    hTrackHandle.Seek(lastCue);
                uiLastKnownPlaybackPosition = lastCue;
            } else {
                uiLastKnownPlaybackPosition = position;
            }
        }
    } else if (GetStatus() == Playing && uiLoopsRemaining && pLoopData &&
               uiLastKnownPlaybackPosition != hTrackHandle.GetPlaybackPosition()) {
        uint32_t end = BSAudioUtil::SecondsToMilliseconds(pLoopData->fEnd);
        if (position >= end || end - position < 50) {
            hTrackHandle.Seek(BSAudioUtil::SecondsToMilliseconds(pLoopData->fStart));
            --uiLoopsRemaining;
            uiLastKnownPlaybackPosition = position;
        }
    }
}
}   // namespace ns_BGSMusicSingleTrack_DoUpdate

// @f4 0x1404b94d0  shared/tesforms/gameplay/BGSMusicSingleTrack.cpp:163
namespace ns_BGSMusicSingleTrack_DoPlay {
struct AudioManager;
struct MusicRoute { void* dispatch; };


struct LoopData
{
    float fLoopBegin;
    float fLoopEnd;
    uint32_t uiLoopCount;
};

struct AudioOutput
{
    uint8_t routingState[0x30];
    MusicRoute musicRoute;
};

struct GameAudio
{
    uint8_t playbackState[0x600];
    AudioOutput* output;
};

struct BGSMusicSingleTrack
{
    void* dispatch;
    uint32_t eTrackStatus;
    uint8_t baseTrackState[0xc];
    const char* soundPath;
    const char* alternatePath;
    const char* outroPath;
    void* CuePointsA_pBuffer;
    uint32_t CuePointsA_iAllocSize;
    uint32_t cueCount;
    uint32_t CuePointsA_iSize;
    uint32_t cueFlags;
    uint32_t uiNextCuePoint;
    uint32_t uiLoopsRemaining;
    uint32_t uiLastKnownPlaybackPosition;
    LoopData* pLoopData;
    BSSoundHandle hTrackHandle;
    BSSoundHandle hFinaleHandle;
};

bool BSSoundHandle_IsValid(BSSoundHandle*);
AudioManager* BSAudioManager_QInstance();
void BSAudioManager_GetSoundHandleByFile(AudioManager*, BSSoundHandle*, const char* const*, uint32_t, uint8_t, void*);
GameAudio* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
void BSSoundHandle_SetSoundCategory(BSSoundHandle*, MusicRoute*, uint16_t);
void BSSoundHandle_Play(BSSoundHandle*);

void BGSMusicSingleTrack_DoPlay(BGSMusicSingleTrack* track)
{
    if (!BSSoundHandle_IsValid(&track->hTrackHandle))
    {
        BSAudioManager_GetSoundHandleByFile(BSAudioManager_QInstance(), &track->hTrackHandle, &track->soundPath, 0xb2, 0x40, 0);
        AudioOutput* output = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->output;
        BSSoundHandle_SetSoundCategory(&track->hTrackHandle, output ? &output->musicRoute : 0, 1000);
    }

    const LoopData* fade = track->pLoopData;
    if (fade && fade->fLoopEnd > fade->fLoopBegin && fade->fLoopEnd > 0.0f)
        track->uiLoopsRemaining = fade->uiLoopCount;

    BSSoundHandle_Play(&track->hTrackHandle);
    track->eTrackStatus = 1;
}
}   // namespace ns_BGSMusicSingleTrack_DoPlay

// @f4 0x1404b9590  shared/tesforms/gameplay/BGSMusicSingleTrack.cpp:187
namespace ns_BGSMusicSingleTrack_DoPause {
// Sets a track value's setting.
// src: reasoned name
extern "C" void BSSoundHandle_FadeOutAndRelease(void* value, uint16_t setting);

// Resets a track value.
// src: reasoned name
extern "C" void BSSoundHandle_Pause(void* value);

// A music track: vtable, a state word and two values at 0x60 and 0x68.
// src: RTTI (BGSMusicSingleTrack)
class Track {
public:
    virtual void unknown00();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish();
    virtual void GetDurationImpl();
    virtual void GetType();
    virtual void TestCanPlay();
    virtual int32_t GetKind(int32_t argument);  // 0x40

    int32_t state;        // 0x08
    uint8_t pad0c[0x54];  // 0x0c
    uint8_t value60[8];   // 0x60
    uint8_t value68[8];   // 0x68
};

// Applies the track's playback settings according to its kind.
// src: RTTI (BGSMusicSingleTrack, virtual function slot 3)
void BGSMusicSingleTrack_ApplySettings(Track* self, int32_t argument)
{
    if (self->GetKind(argument) == 3) {
        self->state = 4;
        BSSoundHandle_FadeOutAndRelease(self->value60, 0x1f4);
        BSSoundHandle_FadeOutAndRelease(self->value68, 0x1f4);
    } else {
        self->state = 2;
        BSSoundHandle_Pause(self->value60);
    }
}
}   // namespace ns_BGSMusicSingleTrack_DoPause

// @f4 0x1404b95f0  shared/tesforms/gameplay/BGSMusicSingleTrack.cpp:208
namespace ns_BGSMusicSingleTrack_DoFinish {
namespace BSResource {
struct ID {
    unsigned int file;
    unsigned int ext;
    unsigned int dir;
};
}



class BSAudioManager {
public:
    void GetSoundHandleByFile(BSSoundHandle& handle, const BSResource::ID& id, unsigned int flags, unsigned char type, const char* name);
};

class BGSDefaultObjectManager {
public:
    char pad[0x600];
    struct Entry {
        char pad[0x30];
        BSISoundCategory category;
    }* musicCategory;
};

namespace BSAudioUtil {
unsigned int SecondsToMilliseconds(float seconds);
unsigned short ClampFadeTimeSeconds(float seconds);
}

BSAudioManager* BSAudioManager_QInstance();
BGSDefaultObjectManager* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
struct FloatArray;
unsigned int FindClosestCuePoint(FloatArray* cuePoints, float position);
extern const float fSecondsPerMillisecondC_BGSMusicSingleTrack;

struct FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    float& operator[](unsigned int index) { return static_cast<float*>(data)[index]; }
};

struct BGSMusicTrack {
    virtual ~BGSMusicTrack();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool abImmediate, float afFadeTime);
    virtual void GetDurationImpl();
    virtual void GetType();
    virtual void TestCanPlay();
    virtual int GetStatus();
    unsigned int state;
    unsigned int reserved;
    unsigned int priority;
    unsigned int flags;
};

struct BGSMusicSingleTrack : BGSMusicTrack {
    void DoFinish(bool abImmediate, float afFadeTime);

    BSResource::ID TrackID;
    BSResource::ID FinaleID;
    FloatArray CuePointsA;
    unsigned int uiNextCuePoint;
    unsigned int uiLoopsRemaining;
    unsigned int uiLastKnownPlaybackPosition;
    void* pLoopData;
    BSSoundHandle hTrackHandle;
    BSSoundHandle hFinaleHandle;
};

// src: PC_PDB_2019 0x1404b95f0
void BGSMusicSingleTrack::DoFinish(bool abImmediate, float afFadeTime)
{
    if (!abImmediate && GetStatus() != 2 && CuePointsA.size != 0) {
        state = 3;
        uiLastKnownPlaybackPosition = hTrackHandle.GetPlaybackPosition();
        unsigned int count = CuePointsA.size;
        float* items = static_cast<float*>(CuePointsA.data);
        unsigned int endMs = BSAudioUtil::SecondsToMilliseconds(items[count - 1]);
        unsigned int position = uiLastKnownPlaybackPosition;
        uiNextCuePoint = FindClosestCuePoint(&CuePointsA, position * fSecondsPerMillisecondC_BGSMusicSingleTrack);
        if (CuePointsA.size != 0 && FinaleID.file != 0 && endMs > position) {
            BSAudioManager* audio = BSAudioManager_QInstance();
            audio->GetSoundHandleByFile(hFinaleHandle, FinaleID, 0xb2, 0x40, 0);
            BGSDefaultObjectManager* mgr = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
            BGSDefaultObjectManager::Entry* entry = mgr->musicCategory;
            hFinaleHandle.SetSoundCategory(entry ? &entry->category : 0, 1000);
        }
        return;
    }
    state = 4;
    unsigned int fadeMs = 500;
    hTrackHandle.FadeOutAndRelease(abImmediate ? fadeMs : BSAudioUtil::ClampFadeTimeSeconds(afFadeTime));
    if (!abImmediate)
        fadeMs = BSAudioUtil::ClampFadeTimeSeconds(afFadeTime);
    hFinaleHandle.FadeOutAndRelease(fadeMs);
}
}   // namespace ns_BGSMusicSingleTrack_DoFinish

// @f4 0x1404b9750  shared/tesforms/gameplay/BGSMusicSingleTrack.cpp:243
namespace ns_BGSMusicSingleTrack_DoSetDuckingAttenuation {
// Sets the track's ducking: its sound fades to the ducking level over the ducking time setting, clamped to milliseconds.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float fMusicDuckingSeconds_uValue_str;   // the ducking time setting, in seconds

uint16_t BSAudioUtil_ClampFadeTimeSeconds(float seconds);   // a fade time in milliseconds, clamped

// src: CommonLibF4 BSSoundHandle.h
class BSSoundHandle
{
public:
    bool BSSoundHandle_FadeTo(uint16_t volume, uint16_t milliseconds);   // fades the sound

    uint32_t soundID;
    bool assumeSuccess;
    int8_t state;
};

// src: RTTI (BSIMusicTrack); trackStatus after CommonLibF4 FormComponents.h
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();

    int32_t trackStatus;   // 08
};

// src: RTTI (BGSMusicTrack)
class BGSMusicTrack : public BSIMusicTrack
{
};

// src: RTTI (BGSMusicSingleTrack); the sound handle field is named in our own words
class BGSMusicSingleTrack : public BGSMusicTrack
{
public:
    void DoSetDuckingAttenuation(uint16_t ducking);   // DoSetDuckingAttenuation (src: CommonLibF4 FormComponents.h, BSIMusicTrack slot 09)

    unsigned char unknown010[0x50];
    BSSoundHandle soundHandle;   // 060
};

void BGSMusicSingleTrack::DoSetDuckingAttenuation(uint16_t ausDucking)
{
    soundHandle.BSSoundHandle_FadeTo(ausDucking, BSAudioUtil_ClampFadeTimeSeconds(fMusicDuckingSeconds_uValue_str));
}
}   // namespace ns_BGSMusicSingleTrack_DoSetDuckingAttenuation

// @f4 0x1404b9790  shared/tesforms/gameplay/BGSMusicSingleTrack.cpp:249
namespace ns_BGSMusicSingleTrack_DoClearDucking {
extern float fMusicUnDuckingSeconds_uValue_str;
uint16_t BSAudioUtil_ClampFadeTimeSeconds(float v);
void BSSoundHandle_FadeTo(void* self, uint32_t a, uint32_t b);

struct BGSMusicSingleTrack
{
    char pad[0x60];
    char member[8];

    void DoClearDucking();
};

void BGSMusicSingleTrack::DoClearDucking()
{
    uint16_t v = BSAudioUtil_ClampFadeTimeSeconds(fMusicUnDuckingSeconds_uValue_str);
    BSSoundHandle_FadeTo(member, 0, v);
}
}   // namespace ns_BGSMusicSingleTrack_DoClearDucking

// @f4 0x1404b97c0  shared/tesforms/gameplay/BGSMusicSingleTrack.cpp:256
namespace ns_BGSMusicSingleTrack_GetDurationImpl {
// The track's duration in seconds: its sound's duration (in milliseconds) scaled by a global factor.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float fSecondsPerMillisecondC_BGSMusicSingleTrack;   // milliseconds to seconds


// src: RTTI (BSIMusicTrack); trackStatus after CommonLibF4 FormComponents.h
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();

    int32_t trackStatus;   // 08
};

// src: RTTI (BGSMusicTrack)
class BGSMusicTrack : public BSIMusicTrack
{
};

// src: RTTI (BGSMusicSingleTrack); the sound handle field is named in our own words
class BGSMusicSingleTrack : public BGSMusicTrack
{
public:
    float GetDurationImpl() const;   // GetDurationImpl (src: CommonLibF4 FormComponents.h, BSIMusicTrack slot 05)

    unsigned char unknown010[0x50];
    BSSoundHandle soundHandle;   // 060
};

float BGSMusicSingleTrack::GetDurationImpl() const
{
    return static_cast<float>(soundHandle.GetDuration()) * fSecondsPerMillisecondC_BGSMusicSingleTrack;
}
}   // namespace ns_BGSMusicSingleTrack_GetDurationImpl

// @f4 0x1404b9800  shared/tesforms/gameplay/BGSMusicSingleTrack.cpp:58
namespace ns_FindClosestCuePoint {
struct FloatSamples
{
    float* values;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

uint32_t FindClosestCuePoint(const FloatSamples* arCuePointsA, float afCurrentTime)
{
    uint32_t result = 0;
    bool found = false;
    uint32_t index = 0;
    for (; index < arCuePointsA->count; ++index)
    {
        if (found)
        {
            break;
        }
        if (!(afCurrentTime >= arCuePointsA->values[index]))
        {
            result = index;
            found = true;
        }
    }
    return result;
}
}   // namespace ns_FindClosestCuePoint

// @f4 0x1404b98a0  shared/tesforms/gameplay/BGSMusicSingleTrack.cpp:85
extern float fMusicFinaleCrossFadeTimeIn_uValue_str;
extern float fMusicFinaleCrossFadeTimeOut_uValue_str;

void BSSoundHandle_FadeInPlay(void*, uint32_t);
void BSSoundHandle_FadeOutAndRelease(void*, uint32_t);
uint16_t BSAudioUtil_ClampFadeTimeSeconds(float);

void DoCrossFade(void* object, void* object2)
{
    BSSoundHandle_FadeOutAndRelease(object, BSAudioUtil_ClampFadeTimeSeconds(fMusicFinaleCrossFadeTimeOut_uValue_str));
    BSSoundHandle_FadeInPlay(object2, BSAudioUtil_ClampFadeTimeSeconds(fMusicFinaleCrossFadeTimeIn_uValue_str));
}

// @f4 0x1404b9a00  bscore/bstarrayalg.inl:75
unsigned int ArrayPartitionRecursive_float_ArrayQuickSortFunctor(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_float_ArrayQuickSortFunctor(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_float_ArrayQuickSortFunctor(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_float_ArrayQuickSortFunctor(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}

// @f4 0x1404b9aa0  bscore/bstarrayalg.inl:99
uint32_t ArrayPartitionRecursive_float_ArrayQuickSortFunctor(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_float_ArrayQuickSortFunctor(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_float_ArrayQuickSortFunctor_float_BSTArrayHeapAllocator(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_float_ArrayQuickSortFunctor(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_float_ArrayQuickSortFunctor(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_float_ArrayQuickSortFunctor(list, key, found + 1, last);
            }
        }
    }
}

// @f4 0x1404b9b20  bscore/bstarrayalg.inl:107
namespace ns_QuickSort_float_BSTArrayHeapAllocator {

// An array sorted in place; the element count sits at +0x10.  src: reasoned name
struct SortedArray {
    char unknown000[0x10];
    uint32_t size;

    void QuickSort_float_BSTArrayHeapAllocator();
};

uint32_t ArrayPartitionRecursive_float_ArrayQuickSortFunctor(SortedArray* array, Less* less, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_float_ArrayQuickSortFunctor(SortedArray* array, Less* less, uint32_t low, uint32_t high);

// Quick-sorts the whole array with the given ordering: partition, then sort each side.  src: reasoned name
template <class Compare>
inline void SortAll(SortedArray* array, Compare* compare)
{
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t high = count - 1;
        if (0 < high) {
            uint32_t pivot = ArrayPartitionRecursive_float_ArrayQuickSortFunctor(array, compare, 0, high);
            if (0 < pivot)
                ArrayQuickSortRecursive_float_ArrayQuickSortFunctor(array, compare, 0, pivot - 1);
            if (pivot < array->size - 1)
                ArrayQuickSortRecursive_float_ArrayQuickSortFunctor(array, compare, pivot + 1, high);
        }
    }
}

// Sorts the whole array.
void SortedArray::QuickSort_float_BSTArrayHeapAllocator()
{
    SortAll(this, &Less());
}
}   // namespace ns_QuickSort_float_BSTArrayHeapAllocator

// @f4 0x1404b9ba0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSMusicSingleTrack {
extern const void* AutoRegisterFactory_vftable_BGSMusicSingleTrack[]; // base music track factory vtable
extern const void* AutoRegisterCreator_vftable_BGSMusicSingleTrack[]; // single-track creator vtable

struct MusicTrackFactory
{
    const void** vtable;
};

struct MusicFactoryTable {};

struct MusicFactoryRegistry
{
    uint64_t lock;
    MusicFactoryTable table;
};

MusicFactoryRegistry* BSTSingletonImplicit_QInstance_BSIMusicTrack();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSMusicPaletteTrack_2(MusicFactoryTable* table, const uint32_t* type, MusicTrackFactory* const* factory);

MusicTrackFactory* AutoRegisterCreator_ctor_BGSMusicSingleTrack(MusicTrackFactory* factory, const uint32_t* arIdentifier)
{
    factory->vtable = AutoRegisterFactory_vftable_BGSMusicSingleTrack;
    MusicTrackFactory* registration = factory;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSMusicPaletteTrack_2(&BSTSingletonImplicit_QInstance_BSIMusicTrack()->table, arIdentifier, &registration);
    factory->vtable = AutoRegisterCreator_vftable_BGSMusicSingleTrack;
    return factory;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSMusicSingleTrack

// @f4 0x1404b9bf0  bssystem/bstfactory.h:205
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSMusicSingleTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
extern const void* const AutoRegisterFactory_vftable_BGSMusicSingleTrack;

void* BSTSingletonImplicit_QInstance_BSIMusicTrack();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSMusicPaletteTrack_2(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSMusicSingleTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
// (constructor): registers the creator under its key with the BSIMusicTrack factory manager.
const void** AutoRegisterFactory_BGSMusicSingleTrack(const void** creator, const unsigned int& key)
{
    *creator = &AutoRegisterFactory_vftable_BGSMusicSingleTrack;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSMusicPaletteTrack_2(static_cast<char*>(BSTSingletonImplicit_QInstance_BSIMusicTrack()) + 8, key, &self);
    return creator;
}

// @f4 0x1404b9c40  bscore/BSTArray.inl:72
namespace ns_BSTArray_float_BSTArrayHeapAllocator_ctor_BGSMusicSingleTrack {
struct UInt32HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* elements);
bool BSTArrayBase_InitialReserve(BSTArrayBase* elements, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t elementSize);

// src: reasoned name from initializing, reserving, and setting the size of a four-byte array.
UInt32HeapArray* InitializeUInt32HeapArray(UInt32HeapArray* array, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    BSTArrayHeapAllocator_ctor(&array->allocator);
    BSTArrayBase_ctor(&array->elements);

    array->elements.size = 0;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->allocator);
    const uint32_t capacity = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    if (BSTArrayBase_InitialReserve(&array->elements, allocator, capacity, sizeof(uint32_t)) && aiInitialSize) {
        array->elements.size = aiInitialSize;
    }
    return array;
}
}   // namespace ns_BSTArray_float_BSTArrayHeapAllocator_ctor_BGSMusicSingleTrack

// @f4 0x1404b9cf0  shared/audio/BGSAudio.h:90
void* BSResource_PrepareName(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* BGSAudio_MusicContext_ctor(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = BSResource_PrepareName(apThis, 0x104, apName, "music\\");
	return apThis;
}

// @f4 0x1404b9d80
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSMusicSingleTrack {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSMusicSingleTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSIMusicTrack>* AutoRegisterCreator_BGSMusicSingleTrack_BSTCreateFactoryManager_unsignedint_BSIMusicTrack_8_ScalarDeletingDestructor(IBSTCreator<BSIMusicTrack>* object, uint32_t flags)
{
    object->IBSTCreator<BSIMusicTrack>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSMusicSingleTrack

// @f4 0x1404b9dd0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSMusicSingleTrack {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSMusicSingleTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSIMusicTrack>* AutoRegisterFactory_BSTDerivedCreator_BGSMusicSingleTrack_BSIMusicTrack_ScalarDeletingDestructor(IBSTCreator<BSIMusicTrack>* object, uint32_t flags)
{
    object->IBSTCreator<BSIMusicTrack>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSMusicSingleTrack

// @f4 0x1404b9e20
namespace ns_BSTDerivedCreator_BGSMusicSingleTrack_BSIMusicTrack_scalar_deleting_dtor {
struct MemoryManager;
struct MusicTrackCreator
{
    const void* vtable;
};

extern const void* IBSTCreator_BSIMusicTrack_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

MusicTrackCreator* BSTDerivedCreator_BGSMusicSingleTrack_BSIMusicTrack_scalar_deleting_dtor(MusicTrackCreator* creator, unsigned int deleteFlags)
{
    creator->vtable = IBSTCreator_BSIMusicTrack_vftable;
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_BGSMusicSingleTrack_BSIMusicTrack_scalar_deleting_dtor

// @f4 0x1404b9e70
namespace ns_BGSMusicSingleTrack_scalar_deleting_dtor {
// BGSMusicSingleTrack_scalar_deleting_dtor: deleting destructor. Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class BGSMusicSingleTrack
{
public:
    virtual BGSMusicSingleTrack* BGSMusicSingleTrack_scalar_deleting_dtor(unsigned int a_flags);

    void BGSMusicSingleTrack_dtor();
};

BGSMusicSingleTrack* BGSMusicSingleTrack::BGSMusicSingleTrack_scalar_deleting_dtor(unsigned int a_flags)
{
    BGSMusicSingleTrack_dtor();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BGSMusicSingleTrack_scalar_deleting_dtor

// @f4 0x1404b9ed0  bssystem/bstcreatefactory.h:110
struct MemoryManager;
struct BGSMusicSingleTrack;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BGSMusicSingleTrack* BGSMusicSingleTrack_ctor(void* storage);

BGSMusicSingleTrack* BSTDerivedCreator_BGSMusicSingleTrack_BSIMusicTrack_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x70, 0, false);
    return storage ? BGSMusicSingleTrack_ctor(storage) : 0;
}

// @f4 0x1404b9f20  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSIMusicTrack_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSIMusicTrack_DESTRUCTOR_DECLARED
#define BSIMusicTrack_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSMusicSingleTrack_BSIMusicTrack_Destroy(void*, BSIMusicTrack* product)
{
    delete product;
}
#pragma pop_macro("BSIMusicTrack_DESTRUCTOR_DECLARED")

// @f4 0x1404b9f40  shared/tesforms/gameplay/BGSMusicSingleTrack.h:124
extern int uiSingleClassKey;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int BGSMusicSingleTrack_GetType()
{
    if (uiSingleClassKey == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&uiSingleClassKey, "BGSMusicSingleTrack", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return uiSingleClassKey;
}

// @f4 0x1404b9f80  bscore/BSTArray.inl:1486
namespace ns_BSTArray_float_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_float_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_float_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 4);
}
}   // namespace ns_BSTArray_float_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1404b9fc0  bscore/BSTArray.inl:1495
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveHeapArrayFor4ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    entries->size = 0;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x4) && count) {
        entries->size = count;
    }
}

// @f4 0x1429d01d0  shared/tesforms/gameplay/BGSMusicSingleTrack.cpp:47
namespace ns_init_fMusicDuckingSeconds {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fMusicDuckingSeconds;
void DestroyINISetting_fMusicDuckingSeconds_Audio();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fMusicDuckingSeconds:Audio"
void InitINISetting_fMusicDuckingSeconds_Audio()
{
    INISettingCollection::Register(&fMusicDuckingSeconds, 6.0f);
    atexit_atonexit(DestroyINISetting_fMusicDuckingSeconds_Audio);
}
}   // namespace ns_init_fMusicDuckingSeconds

// @f4 0x1429d0240  shared/tesforms/gameplay/BGSMusicSingleTrack.cpp:49
namespace ns_init_fMusicFinaleCrossFadeTimeIn {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fMusicFinaleCrossFadeTimeIn;
void DestroyINISetting_fMusicFinaleCrossFadeTimeIn_Audio();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fMusicFinaleCrossFadeTimeIn:Audio"
void InitINISetting_fMusicFinaleCrossFadeTimeIn_Audio()
{
    INISettingCollection::Register(&fMusicFinaleCrossFadeTimeIn, 3.0f);
    atexit_atonexit(DestroyINISetting_fMusicFinaleCrossFadeTimeIn_Audio);
}
}   // namespace ns_init_fMusicFinaleCrossFadeTimeIn

// @f4 0x1429d02b0  shared/tesforms/gameplay/BGSMusicSingleTrack.cpp:50
namespace ns_init_fMusicFinaleCrossFadeTimeOut {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fMusicFinaleCrossFadeTimeOut;
void DestroyINISetting_fMusicFinaleCrossFadeTimeOut_Audio();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fMusicFinaleCrossFadeTimeOut:Audio"
void InitINISetting_fMusicFinaleCrossFadeTimeOut_Audio()
{
    INISettingCollection::Register(&fMusicFinaleCrossFadeTimeOut, 6.0f);
    atexit_atonexit(DestroyINISetting_fMusicFinaleCrossFadeTimeOut_Audio);
}
}   // namespace ns_init_fMusicFinaleCrossFadeTimeOut

// @f4 0x1429d0320  shared/tesforms/gameplay/BGSMusicSingleTrack.cpp:48
namespace ns_init_fMusicUnDuckingSeconds {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fMusicUnDuckingSeconds;
void DestroyINISetting_fMusicUnDuckingSeconds_Audio();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fMusicUnDuckingSeconds:Audio"
void InitINISetting_fMusicUnDuckingSeconds_Audio()
{
    INISettingCollection::Register(&fMusicUnDuckingSeconds, 8.0f);
    atexit_atonexit(DestroyINISetting_fMusicUnDuckingSeconds_Audio);
}
}   // namespace ns_init_fMusicUnDuckingSeconds

// @f4 0x1429d0390  shared/tesforms/gameplay/BGSMusicSingleTrack.cpp:36
namespace ns_init_registerBGSMusicSingleTrackTrack {
extern uint32_t uiSingleClassKey;
extern void* registerBGSMusicSingleTrackTrack;
extern char AutoRegisterFactory_vftable_BGSMusicSingleTrack;
extern char AutoRegisterCreator_vftable_BGSMusicSingleTrack;
extern char atexit_registerBGSMusicSingleTrackTrack;

struct Registry {
    uint8_t pad_00[0xd8];
    void* table;
};

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, int flag_a, int flag_b);
void* BSTSingletonImplicit_QInstance_BSIMusicTrack();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicPaletteTrack(Registry* registry, void* table, uint32_t key, uint32_t* id, void** factory, void* result);
void BSTScatterTableBase_Rehash_BSIMusicTrack(Registry* registry);
int atexit_atonexit(void* function);

// Registers a creator with the factory manager during static initialisation.
int init_registerBGSMusicSingleTrackTrack() {
    if (uiSingleClassKey == 0) {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&uiSingleClassKey, "BGSMusicSingleTrack", BSCRC32::FORCE_CASE_NONE, 0);
    }
    {
        uint8_t result;
        uint32_t id = uiSingleClassKey;
        registerBGSMusicSingleTrackTrack = &AutoRegisterFactory_vftable_BGSMusicSingleTrack;
        void* factory = &registerBGSMusicSingleTrackTrack;
        Registry* registry = reinterpret_cast<Registry*>(static_cast<char*>(BSTSingletonImplicit_QInstance_BSIMusicTrack()) + 8);
        uint32_t key;
        BSCRC32_GenerateCRC_2(&key, id, 0);
        uint32_t hash = key;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicPaletteTrack(registry, registry->table, hash, &id, &factory, &result)) {
            BSTScatterTableBase_Rehash_BSIMusicTrack(registry);
        }
    }
    registerBGSMusicSingleTrackTrack = &AutoRegisterCreator_vftable_BGSMusicSingleTrack;
    return atexit_atonexit(&atexit_registerBGSMusicSingleTrackTrack);
}
}   // namespace ns_init_registerBGSMusicSingleTrackTrack

// @f4 0x142b6bc80
namespace ns_atexit_fMusicDuckingSeconds {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fMusicDuckingSeconds:Audio".
extern SettingT<INISettingCollection> fMusicDuckingSeconds;

// Exit-time destructor of the INI setting "fMusicDuckingSeconds:Audio".  src: STRING "fMusicDuckingSeconds:Audio" (the setting's key)
void DestroyINISetting_fMusicDuckingSeconds_Audio()
{
    fMusicDuckingSeconds.~SettingT();
}
}   // namespace ns_atexit_fMusicDuckingSeconds

// @f4 0x142b6bcc0
namespace ns_atexit_fMusicFinaleCrossFadeTimeIn {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fMusicFinaleCrossFadeTimeIn:Audio".
extern SettingT<INISettingCollection> fMusicFinaleCrossFadeTimeIn;

// Exit-time destructor of the INI setting "fMusicFinaleCrossFadeTimeIn:Audio".  src: STRING "fMusicFinaleCrossFadeTimeIn:Audio" (the setting's key)
void DestroyINISetting_fMusicFinaleCrossFadeTimeIn_Audio()
{
    fMusicFinaleCrossFadeTimeIn.~SettingT();
}
}   // namespace ns_atexit_fMusicFinaleCrossFadeTimeIn

// @f4 0x142b6bd00
namespace ns_atexit_fMusicFinaleCrossFadeTimeOut {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fMusicFinaleCrossFadeTimeOut:Audio".
extern SettingT<INISettingCollection> fMusicFinaleCrossFadeTimeOut;

// Exit-time destructor of the INI setting "fMusicFinaleCrossFadeTimeOut:Audio".  src: STRING "fMusicFinaleCrossFadeTimeOut:Audio" (the setting's key)
void DestroyINISetting_fMusicFinaleCrossFadeTimeOut_Audio()
{
    fMusicFinaleCrossFadeTimeOut.~SettingT();
}
}   // namespace ns_atexit_fMusicFinaleCrossFadeTimeOut

// @f4 0x142b6bd40
namespace ns_atexit_fMusicUnDuckingSeconds {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fMusicUnDuckingSeconds:Audio".
extern SettingT<INISettingCollection> fMusicUnDuckingSeconds;

// Exit-time destructor of the INI setting "fMusicUnDuckingSeconds:Audio".  src: STRING "fMusicUnDuckingSeconds:Audio" (the setting's key)
void DestroyINISetting_fMusicUnDuckingSeconds_Audio()
{
    fMusicUnDuckingSeconds.~SettingT();
}
}   // namespace ns_atexit_fMusicUnDuckingSeconds

// @f4 0x142b6bd80
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSIMusicTrack_vftable;
extern void* registerBGSMusicSingleTrackTrack;

void atexit_registerBGSMusicSingleTrackTrack()
{
    registerBGSMusicSingleTrackTrack = &IBSTCreator_BSIMusicTrack_vftable;
}
