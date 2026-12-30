// Functions of shared/misc/LipSynchAnim in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <cstdint>
#include <xmmintrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "shared/BSFixedString_dtor_.h"
#include "shared/BSTAtomicValue.h"
#include "shared/Ctrl.h"
#include "shared/EntryNode.h"
#include "shared/PolymorphicObject.h"
#include "shared/RbNode.h"
#include "shared/RbTree.h"
#include "shared/SlotBlock.h"
#include "shared/TreeNode.h"
#include "shared/VolInt.h"
#include "shared/ResourceId.h"
#include "SEX.h"
#include "shared/FixedString.h"
#include "Setting.h"
#include "types/BSIOStreamTraits.h"
#include "types/LipSynchAnim.h"
#include "enums/BSResource.h"

// @f4 0x1401d5180  shared/misc/LipSynchAnim.cpp:294
namespace ns_LipSynchUtility_UpdateOldPhoneme {
extern float pOldPhonemeTranslationTable[];
extern const float real_3f800000;

// src: REASONED copies and clamps one row in a grouped sample table.
void UpdateClampedSampleRow(uint32_t auiPhoneme, const float* apData, int aeSex) {
    const int rowsPerGroup = 43;
    const int samplesPerRow = 54;
    if (auiPhoneme >= rowsPerGroup || !apData) {
        return;
    }
    const ptrdiff_t index = static_cast<ptrdiff_t>(aeSex) * rowsPerGroup + auiPhoneme;
    auto destination = pOldPhonemeTranslationTable + index * samplesPerRow;
    const auto end = destination + samplesPerRow;
    for (; destination != end; ++destination, ++apData) {
        float sample = *apData;
        if (!(sample >= real_3f800000)) {
            if (!(sample >= 0.0f)) {
                sample = 0.0f;
            }
        } else {
            sample = real_3f800000;
        }
        *destination = sample;
    }
}
}   // namespace ns_LipSynchUtility_UpdateOldPhoneme

// @f4 0x1401d5480  shared/misc/LipSynchAnim.cpp:736
namespace ns_LipSynchAnim_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];      // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;         // MemoryManager initFence

extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);          // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, bool release);  // MemoryManager::Deallocate  // src: PDB 1.10.155

// LipSynchAnim  // src: PDB 1.10.155
struct LipSynchAnim
{
    unsigned int iNumFrames;            // 0x00
    int iStartingFrame;                 // 0x04
    unsigned int uiNumPhonemeTargets;   // 0x08
    float **ppPhonemes;                 // 0x10
    float **ppModifiers;                // 0x18
    float *pPhonemes;                   // 0x20
    bool bHasGestures;                  // 0x28
    unsigned int uiVersionNumber;       // 0x2c
    // BSExternalAudioIO::ExternalLoad VoiceData;  // 0x30
    struct
    {
        unsigned int uiRefCount;        // 0x30
        unsigned int uiBufferSize;      // 0x34
        unsigned int uiSourceSize;      // 0x38
        unsigned int uiStreamOffset;    // 0x3c
        void *pBuffer;                  // 0x40
    } VoiceData;
};

// LipSynchAnim::~LipSynchAnim  // src: PDB 1.10.155
void LipSynchAnim_dtor(LipSynchAnim *self)
{
    float *data = self->ppPhonemes ? *self->ppPhonemes : nullptr;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, data, false);

    float *phonemes = self->pPhonemes;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, phonemes, false);

    float **pp = self->ppPhonemes;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pp, false);

    float **ppMods = self->ppModifiers;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ppMods, false);

    void *pBuffer = self->VoiceData.pBuffer;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pBuffer, false);
}
}   // namespace ns_LipSynchAnim_dtor

// @f4 0x1401d55b0  shared/misc/LipSynchAnim.cpp:945
namespace ns_LipSynchAnim_LoadFromFile {
struct BSIStream {
    char pad00[0x10];
    uint8_t bValid;
    char pad11[0x0f];
};

void* BSIStream_ctor_char(BSIStream* it, void* key, void* a, void* b);
void* LipSynchAnim_LoadFromStream(BSIStream* it);
void BSIStream_dtor(BSIStream* it);

void* LipSynchAnim_LoadFromFile(void* apFilename)
{
    BSIStream stream;
    BSIStream_ctor_char(&stream, apFilename, 0, 0);
    void* result = 0;
    if (stream.bValid)
        result = LipSynchAnim_LoadFromStream(&stream);
    BSIStream_dtor(&stream);
    return result;
}
}   // namespace ns_LipSynchAnim_LoadFromFile

// @f4 0x1401d5ab0  shared/misc/LipSynchAnim.cpp:1341
namespace ns_LipSynchAnim_SaveToFile_char {
// Resource locator; slot 8 prepares a path for reading.
class Location
{
public:
    virtual void Unk00();
    virtual void DoMount();
    virtual void DoUnmount();
    virtual void DoCreateStream();
    virtual void DoCreateAsyncStream();
    virtual void DoTraversePrefix();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Prepare(const char* path);
};

// A file path built in place: the text buffer and the resulting path.
struct PathBuffer
{
    char text[0x108];
    const char* path;  // 0x108
};

// Readable resource stream; good is set when the file opened.
struct ResourceStream
{
    uint64_t unknown00[2];
    bool good;  // 0x10
    uint8_t unknown11[0x17];
};

const char* BSResource_PrepareName(char* buffer, uint32_t size, const char* name, const char* folder);
void BSResource_GetLocationRoot(Location** locator, uint32_t flags);
void BSOStream_ctor(ResourceStream* stream, const char* path, Location* locator) throw();
void BSOStream_dtor(ResourceStream* stream) throw();

// Owns a ResourceStream for the lifetime of a scope.
struct ScopedResourceStream : ResourceStream
{
    ScopedResourceStream(const char* path, Location* locator) { BSOStream_ctor(this, path, locator); }
    ~ScopedResourceStream() { BSOStream_dtor(this); }
};

struct LipSynchAnim
{
    bool LipSynchAnim_SaveToFile_char(const char* name, uint32_t options, bool streaming, bool looping);
};

bool LipSynchAnim_SaveToFile_BSOStream(LipSynchAnim* loader, ResourceStream& stream, bool streaming, uint32_t options, bool looping) throw();

// Opens the named file under the sound folder and loads it; returns false when it cannot be read.
bool LipSynchAnim::LipSynchAnim_SaveToFile_char(const char* apFilename, uint32_t auiNumTargets, bool abCompress, bool abFacegenDefault)
{
    bool loaded = false;
    PathBuffer ctx;
    ctx.path = BSResource_PrepareName(ctx.text, 0x104, apFilename, "sound\\");
    Location* ploc;
    BSResource_GetLocationRoot(&ploc, 0);
    ploc->Prepare(ctx.path);
    ScopedResourceStream stream(ctx.path, ploc);
    if (stream.good)
        loaded = LipSynchAnim_SaveToFile_BSOStream(this, stream, abCompress, auiNumTargets, abFacegenDefault);
    return loaded;
}
}   // namespace ns_LipSynchAnim_SaveToFile_char

// @f4 0x1401d5b80  shared/misc/LipSynchAnim.cpp:1580
bool LipSynchAnim_IsOldVersion(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x2c) != 0x334d4f54u;
}

// @f4 0x1401d6480  shared/misc/LipSynchAnim.cpp:1170
namespace ns_LipSynchAnim_Scatter {
struct LipSynchAnim {
  unsigned frameCount, startingFrame, channelCount;
  float **phonemes;
  float **modifiers;
  float *sampleStorage;
  bool hasModifierFrames;
  void *animationState[3];
  ~LipSynchAnim();
  static void operator delete(void *storage);
};
struct FrameHeap;
extern FrameHeap MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern float fDialogueLookingExaggeration_uValue_str, fDialogueHeadPitchExaggeration_uValue_str, fDialogueHeadRollExaggeration_uValue_str, fDialogueHeadYawExaggeration_uValue_str;
extern void *operator_new(size_t);
extern LipSynchAnim *LipSynchAnim_ctor(void *, unsigned, unsigned, unsigned, bool);
extern void LipSynchAnim_dtor(LipSynchAnim *);
extern void MemoryManager_UpdateInitState(FrameHeap *, unsigned *);
extern void MemoryManager_Deallocate(FrameHeap *, void *, unsigned);

inline LipSynchAnim::~LipSynchAnim() { LipSynchAnim_dtor(this); }
inline void LipSynchAnim::operator delete(void *storage) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, 0);
}
// src: FNV LipSynchAnim frame reader and dialogue exaggeration settings.
LipSynchAnim *LipSynchAnim_Scatter(const unsigned char *pBuffer, unsigned nBufferSize,
                            bool abHasGestures, bool abVariableTargets) {
  if (!pBuffer || !nBufferSize)
    return 0;
  unsigned offset = 0;
  LipSynchAnim *frames = 0;
  unsigned count;
  if (offset + sizeof(count) > nBufferSize) {
    return 0;
  }
  memcpy(&count, pBuffer + offset, sizeof(count));
  offset += sizeof(count);
  if (count == 0 || count > 1000000)
    return 0;
  unsigned startingFrame;
  if (offset + sizeof(startingFrame) > nBufferSize) {
    return 0;
  }
  memcpy(&startingFrame, pBuffer + offset, sizeof(startingFrame));
  offset += sizeof(startingFrame);
  unsigned channels = 43;
  if (abVariableTargets) {
    if (offset + sizeof(channels) > nBufferSize) {
      return 0;
    }
    memcpy(&channels, pBuffer + offset, sizeof(channels));
    offset += sizeof(channels);
  }
  void *storage = operator_new(sizeof(LipSynchAnim));
  frames = storage ? LipSynchAnim_ctor(storage, count, startingFrame, channels,
                                   abHasGestures)
                   : 0;
  for (int frame = 0; static_cast<unsigned>(frame) < count; ++frame) {
    for (unsigned channel = 0; channel < channels; ++channel) {
      if (offset + sizeof(float) > nBufferSize) {
        delete frames;
        return 0;
      }
      memcpy(&frames->phonemes[frame][channel], pBuffer + offset, sizeof(float));
      offset += sizeof(float);
    }
    if (abHasGestures) {
      for (unsigned channel = 0; channel < 17; ++channel) {
        if (offset + sizeof(float) > nBufferSize) {
          delete frames;
          return 0;
        }
        memcpy(&frames->modifiers[frame][channel], pBuffer + offset,
               sizeof(float));
        offset += sizeof(float);
      }
      float *weights = frames->modifiers[frame];
      weights[11] *= fDialogueLookingExaggeration_uValue_str;
      weights[8] *= fDialogueLookingExaggeration_uValue_str;
      weights[9] *= fDialogueLookingExaggeration_uValue_str;
      weights[10] *= fDialogueLookingExaggeration_uValue_str;
      weights[14] *= fDialogueHeadPitchExaggeration_uValue_str;
      weights[15] *= fDialogueHeadRollExaggeration_uValue_str;
      weights[16] *= fDialogueHeadYawExaggeration_uValue_str;
    }
  }
  return frames;
}
}   // namespace ns_LipSynchAnim_Scatter

// @f4 0x1401d66f0  shared/misc/LipSynchAnim.cpp:1440
// A table of float rows written to a save buffer as a header followed by every row.
struct FloatTable
{
    uint32_t rowCount;
    uint32_t version;
    uint32_t columnCount;
    uint32_t unk0c;
    float** rows;
    void* unk18;
    void* unk20;
    bool extendedRows;

    bool LipSynchAnim_Gather(uint8_t* buffer, uint32_t bufferSize, bool tagged);
};

// Writes the table into the buffer, optionally preceded by a one-byte tag; fails when the buffer is too small.
bool FloatTable::LipSynchAnim_Gather(uint8_t* buffer, uint32_t bufferSize, bool tagged)
{
    int rowLength = columnCount;
    uint8_t* end = buffer + bufferSize;
    if (extendedRows)
        rowLength += 0x11;

    if (buffer + (tagged ? 1 : 0) + 3 * sizeof(uint32_t) + rowCount * rowLength * sizeof(float) <= end)
    {
        if (tagged)
        {
            *buffer = 2;
            ++buffer;
        }
        memcpy_s(buffer, end - buffer, &rowCount, sizeof(uint32_t));
        buffer += sizeof(uint32_t);
        memcpy_s(buffer, end - buffer, &version, sizeof(uint32_t));
        buffer += sizeof(uint32_t);
        memcpy_s(buffer, end - buffer, &columnCount, sizeof(uint32_t));
        buffer += sizeof(uint32_t);

        for (uint32_t row = 0; row < rowCount; ++row)
        {
            memcpy_s(buffer, end - buffer, rows[row], rowLength * 4);
            buffer += rowLength * 4;
        }
        return true;
    }
    return false;
}

// @f4 0x1401d6810  shared/misc/LipSynchAnim.cpp:1269
namespace ns_LipSynchAnim_Decompress {

class BSIStream {
public:
    void* vftable;
    BSIOStreamTraits m_traits;
};

class LipSynchAnim {
private:
    static bool Decompress(BSIStream& arStream, char* apDest, unsigned int aiBufferSize, unsigned int aiDecompSize);
};

// src: PC_PDB_2019 0x1401d6810
bool LipSynchAnim::Decompress(BSIStream& arStream, char* apDest, unsigned int aiBufferSize, unsigned int aiDecompSize) {
    (void)aiDecompSize;
    bool bRet = true;
    while (aiBufferSize != 0) {
        char c = 0;
        if (!arStream.m_traits.Read(&c, 1)) {
            bRet = false;
            break;
        }
        if (c != 0) {
            *apDest++ = c;
            --aiBufferSize;
        } else {
            unsigned short scount = 0;
            arStream.m_traits.Read(&scount, 2);
            memset(apDest, 0, scount);
            apDest += scount;
            aiBufferSize -= 3;
        }
    }
    return bRet;
}
}   // namespace ns_LipSynchAnim_Decompress

// @f4 0x1401d68e0  shared/misc/LipSynchAnim.cpp:1489

// src: PC_PDB_2019 0x1401d68e0
bool LipSynchAnim::Compress(char* pBuffer, unsigned int& nBufferSize) const
{
    if (!pBuffer || !nBufferSize)
        return false;

    MemoryManager::AutoScrapBuffer scrap(nBufferSize * 2, 8);
    char* output = static_cast<char*>(scrap.pPtr);
    const char* end = pBuffer + nBufferSize;
    char* const input = pBuffer;
    const char* zeroStart = nullptr;
    memset(output, 0, nBufferSize);

    unsigned int written = 0;
    for (++pBuffer; pBuffer < end; ++pBuffer)
    {
        if (*pBuffer == 0)
        {
            if (!zeroStart)
                zeroStart = pBuffer;
        }
        else
        {
            if (zeroStart)
            {
                output[written++] = 0;
                const unsigned short length = static_cast<unsigned short>(pBuffer - zeroStart);
                char* lengthSlot = output + written;
                written += sizeof(length); // Q14: Advance the count before writing the run length.
                zeroStart = nullptr; // Q14: Clear the run pointer before writing its saved length.
                memcpy(lengthSlot, &length, sizeof(length));
            }
            output[written++] = *pBuffer;
        }
    }

    if (zeroStart)
    {
        output[written++] = 0;
        const unsigned short length = static_cast<unsigned short>(pBuffer - zeroStart);
        char* const& lengthSlot = output + written; // Q14: Preserve the separate address calculation for the final run.
        memcpy(lengthSlot, &length, sizeof(length));
        written += sizeof(length);
    }

    const bool compressed = written < nBufferSize;
    if (compressed)
    {
        memcpy(input, output, written);
        nBufferSize = written;
    }
    return compressed;
}

// @f4 0x1401d6a10  shared/misc/LipSynchAnim.cpp:1861
namespace ns_LipSynchAnimDB_DBTraits_Create {
struct Localm28;
struct Arg3;

struct Localm28
{
	char pad00[0x20];
};

struct Arg3
{
	unsigned __int64 u0;
};

void BSIStream_ctor_BSTSmartPointer(void*, unsigned __int64, unsigned char);
unsigned __int64 LipSynchAnim_LoadFromStream(void*);
void BSIStream_dtor(void*);

void LipSynchAnimDB_DBTraits_Create(unsigned __int64 arspStream, void*, void*, Arg3* arpResult)
{
	Localm28 istream;
	BSIStream_ctor_BSTSmartPointer(&istream, arspStream, 1);
	unsigned __int64 loadFromStream = LipSynchAnim_LoadFromStream(&istream);
	arpResult->u0 = loadFromStream;
	BSIStream_dtor(&istream);
}
}   // namespace ns_LipSynchAnimDB_DBTraits_Create

// @f4 0x1401d6a50  shared/misc/LipSynchAnim.cpp:1901
namespace ns_LipSynchAnimDB_DBTraits_Destroy {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void LipSynchAnim_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void LipSynchAnimDB_DBTraits_Destroy(void* arpLipSynchAnim)
{
    void* obj = *(void**)arpLipSynchAnim;
    if (obj != nullptr)
    {
        LipSynchAnim_dtor(obj);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        *(void**)arpLipSynchAnim = nullptr;
    }
    else
    {
        *(void**)arpLipSynchAnim = nullptr;
    }
}
}   // namespace ns_LipSynchAnimDB_DBTraits_Destroy

// @f4 0x1401d6ad0  shared/misc/LipSynchAnim.cpp:1912
namespace ns_LipSynchAnimDB_DBTraits_IsReleasable {
struct LipSynchAnim
{
    uint8_t unknown000[0x30];
    uint32_t VoiceData_uiRefCount;
};

struct ID
{
    bool LipSynchAnimDB_DBTraits_IsReleasable(LipSynchAnim* const& object);
};

bool ID::LipSynchAnimDB_DBTraits_IsReleasable(LipSynchAnim* const& arpToTest)
{
    LipSynchAnim* entry = arpToTest;
    if (entry != NULL && entry->VoiceData_uiRefCount != 0)
        return false;
    return true;
}
}   // namespace ns_LipSynchAnimDB_DBTraits_IsReleasable

// @f4 0x1401d6ba0  shared/misc/LipSynchAnim.cpp:1928
namespace ns_LipSynchAnimDB_KillSDM {
struct TaskQueue;

struct QueueOwner
{
    TaskQueue* GetQueue() { return reinterpret_cast<TaskQueue*>(reinterpret_cast<uint8_t*>(this) + 0x2600); }
};

struct TaskManager
{
    virtual ~TaskManager();
    virtual void Flush();
};

struct ProcessContext
{
    void* owner;
};

struct HandleResult
{
    void* unk00;
};

extern TaskManager* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
extern uint32_t LipSynchAnimDB_LipID_at_4;
extern uint32_t LipSynchAnimDB_LipVoiceID_uiExt;

void BSResource_EntryBucketQueue_Process_lambda_3e6bbc5c(TaskQueue* queue, ProcessContext* context);
void BSResource_UnregisterDBExtension(uint32_t id, HandleResult* result);

void LipSynchAnimDB_KillSDM()
{
    BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB->Flush();
    QueueOwner* owner = reinterpret_cast<QueueOwner*>(reinterpret_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB) + 0x100);
    ProcessContext context = { owner };
    TaskQueue* queue = owner->GetQueue();
    for (int i = 0; i < 2; ++i)
        BSResource_EntryBucketQueue_Process_lambda_3e6bbc5c(queue, &context);
    HandleResult pDB;
    BSResource_UnregisterDBExtension(LipSynchAnimDB_LipID_at_4, &pDB);
    BSResource_UnregisterDBExtension(LipSynchAnimDB_LipVoiceID_uiExt, &pDB);
    if (BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB)
    {
        BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB->~TaskManager();
        BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB = 0;
    }
}
}   // namespace ns_LipSynchAnimDB_KillSDM

// @f4 0x1401d6c40  shared/misc/LipSynchAnim.cpp:1945
namespace ns_LipSynchAnimDB_Request_ID {
class LipSynchAnim;
namespace LipSynchAnimDB {
struct DBTraits {};
}
namespace BSResource {
enum ErrorCode { OK, NotFound, Pending = 6 };
struct FileID {
    unsigned file, ext;
    FileID(unsigned, unsigned) throw();
};
struct ID : FileID {
    unsigned dir;
    ID(unsigned file, unsigned ext, unsigned directory) : FileID(file, ext), dir(directory) {}
};
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits {
    struct CArgs {
        char userArgs;
        BSFixedString name;
    };
};
template <class Storage, class Args> class Entry {
  public:
    ID NameID;
    volatile unsigned Ctrl;
};
template <class T, class DB> class RHandleType {
  public:
    T *pEntry;
    RHandleType &operator=(T *) throw();
};
typedef EntryDB<LipSynchAnimDB::DBTraits> LipDB;
typedef EntryDBTraits<LipSynchAnimDB::DBTraits, LipDB>::CArgs Args;
typedef Entry<LipSynchAnim *, Args> LipEntry;
typedef RHandleType<LipEntry, LipDB> LipHandle;
namespace SDirectory2 {
class Cursor;
struct ReaderHandlePolicy;
struct HandlePolicy {
    static void ReleaseReader(Cursor *) throw();
};
bool Exists(Cursor &, const ID &) throw();
}
}
template <class T, class P> class BSTSmartPointer {
  public:
    T *pPtr;
    ~BSTSmartPointer() { BSResource::SDirectory2::HandlePolicy::ReleaseReader(pPtr); }
};
namespace BSResource {
namespace SDirectory2 {
typedef BSTSmartPointer<Cursor, ReaderHandlePolicy> Reader;
Reader GetReader() throw();
}
struct CursorInitializer {
    SDirectory2::Reader &reader;
};
struct LipCache {
    char storage[0x80];
};
struct LipStreamer {};
struct LipEntryDatabase {
    char baseData[0x80];
    LipCache cache;
    LipStreamer streamer;
};
struct LipDBRoot {
    char databaseData[0x100];
    LipEntryDatabase base;
};
}
using namespace BSResource;
extern LipDBRoot *BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
extern unsigned LipSynchAnimDB_LipID_at_4, LipSynchAnimDB_LipVoiceID_uiExt;
extern bool bEnableLipLookup_uValue_str;
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();
extern LipEntry *BSResource_REntryCache_AcquireIfExist_LipSynchAnim(LipCache *, const ID &) throw();
extern LipEntry *BSResource_REntryCache_Acquire_lambda_a586cead(LipCache *, const ID &, const CursorInitializer &) throw();
extern ErrorCode BSResource_EntryDBBaseUtil_RequestEntryAction(const LipEntryDatabase *, LipEntry *, unsigned &, unsigned) throw();
extern bool BSResource_Streamer_Request_LipSynchAnim(LipStreamer *, LipEntry *, unsigned, const Args &) throw();
extern bool BSResource_EntryDBBase_PopIfSameOrBetter_LipSynchAnimDB(LipEntryDatabase *, unsigned, bool) throw();
extern bool BSResource_EntryDBBase_LoadEntryFromQueue_LipSynchAnimDB(LipEntryDatabase *, LipEntry *, const Args &, bool) throw();
extern bool LipSynchAnimDB_WavEquivExists(const ID &) throw();
extern BSFixedString *BSFixedString_ctor_char(BSFixedString *, const char *) throw();
extern void BSFixedString_ctor_2(BSFixedString *, const BSFixedString &) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();

namespace LipSynchAnimDB {
static __forceinline ErrorCode RequestEntry(LipEntryDatabase &db, LipEntry *entry, LipHandle &arResult) {
    unsigned action = 0;
    ErrorCode result = BSResource_EntryDBBaseUtil_RequestEntryAction(&db, entry, action, 1);
    arResult = entry;
    if (action == 1) {
        Args args;
        BSFixedString empty;
        BSFixedString_ctor_2(&args.name, *BSFixedString_ctor_char(&empty, 0));
        BSFixedString_dtor(&empty);
        result = Pending;
        while (!BSResource_Streamer_Request_LipSynchAnim(&db.streamer, entry, 1, args)) {
            if (!BSResource_EntryDBBase_PopIfSameOrBetter_LipSynchAnimDB(&db, 0, true)) {
                BSResource_EntryDBBase_LoadEntryFromQueue_LipSynchAnimDB(&db, entry, args, false);
                result = (entry->Ctrl & 0x70000000) == 0x30000000 ? OK : NotFound;
                break;
            }
        }
        BSFixedString_dtor(&args.name);
    }
    return result;
}
static __forceinline ErrorCode RequestID(const ID &id, LipHandle &arResult) {
    ErrorCode result = NotFound;
    LipEntryDatabase &db = BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB->base;
    LipEntry *entry = BSResource_REntryCache_AcquireIfExist_LipSynchAnim(&db.cache, id);
    if (!entry) {
        SDirectory2::Reader reader = SDirectory2::GetReader();
        if (SDirectory2::Exists(*reader.pPtr, id)) {
            CursorInitializer init = {reader};
            entry = BSResource_REntryCache_Acquire_lambda_a586cead(&db.cache, id, init);
        }
    }
    if (entry) {
        if (arResult.pEntry == entry)
            arResult = 0;
        result = RequestEntry(db, entry, arResult);
        if (result == Pending)
            BSResource_IEntryDB_QRequestQueuedCB_instance();
    }
    return result;
}

// src: PC_PDB_2019 0x1401d6c40
ErrorCode Request(const ID &arNameID, LipHandle &arResult) {
    ErrorCode result = NotFound;
    if (bEnableLipLookup_uValue_str) {
        ID lipID(arNameID.file, LipSynchAnimDB_LipID_at_4, arNameID.dir);
        result = RequestID(lipID, arResult);
    }
    bool tryLv = false;
    if (result == NotFound)
        tryLv = !LipSynchAnimDB_WavEquivExists(arNameID);
    if (tryLv) {
        ID lvID(arNameID.file, LipSynchAnimDB_LipVoiceID_uiExt, arNameID.dir);
        return RequestID(lvID, arResult);
    }
    return result;
}
}
}   // namespace ns_LipSynchAnimDB_Request_ID

// @f4 0x1401d6fb0  shared/misc/LipSynchAnim.cpp:1984
namespace ns_LipSynchAnimDB_Request_char {
struct SoundResource;


struct RelativeSoundPath
{
    char buffer[260];
    const char* path;
};

const char* BSResource_PrepareName(char* buffer, uint32_t capacity, const char* path, const char* prefix);
ResourceId* BSResource_ID_ctor_char_BSResourceID(ResourceId* id, const char* path);
uint32_t LipSynchAnimDB_Request_ID(const ResourceId* id, SoundResource* resource);

uint32_t LipSynchAnimDB_Request_char(const char* apNameText, SoundResource* arResult)
{
    RelativeSoundPath ctx;
    ctx.path = BSResource_PrepareName(ctx.buffer, sizeof(ctx.buffer), apNameText, "sound\\");
    ResourceId srcID;
    BSResource_ID_ctor_char_BSResourceID(&srcID, ctx.path);
    return LipSynchAnimDB_Request_ID(&srcID, arResult);
}
}   // namespace ns_LipSynchAnimDB_Request_char

// @f4 0x1401d7210  shared/misc/LipSynchAnim.cpp:2037
namespace ns_LipSynchAnimDB_Demand_char {
struct SoundResource;


struct RelativeSoundPath
{
    char buffer[260];
    const char* path;
};

const char* BSResource_PrepareName(char* buffer, uint32_t capacity, const char* path, const char* prefix);
ResourceId* BSResource_ID_ctor_char_BSResourceID(ResourceId* id, const char* path);
uint32_t LipSynchAnimDB_Demand_ID(const ResourceId* id, SoundResource* resource);

uint32_t LipSynchAnimDB_Demand_char(const char* apNameText, SoundResource* arResult)
{
    RelativeSoundPath ctx;
    ctx.path = BSResource_PrepareName(ctx.buffer, sizeof(ctx.buffer), apNameText, "sound\\");
    ResourceId srcID;
    BSResource_ID_ctor_char_BSResourceID(&srcID, ctx.path);
    return LipSynchAnimDB_Demand_ID(&srcID, arResult);
}
}   // namespace ns_LipSynchAnimDB_Demand_char

// @f4 0x1401d7330  shared/misc/LipSynchAnim.cpp:2067
// src: reasoned name

extern unsigned char LipSynchAnimDB_AudioInterface[];

void* LipSynchAnimDB_QLipAudioInterface()
{
    return LipSynchAnimDB_AudioInterface;
}

// @f4 0x1401d7340  shared/misc/LipSynchAnim.cpp:148
extern const char* const LIP_SYNC_pFXPhonemeNames[2][43];

// src: rows contain IY through FLAP and FemaleIY through FemaleFLAP.
const char* GetLipSyncPhonemeName(int voiceSet, int phoneme)
{
    const char* name = 0;
    if (phoneme >= 0 && phoneme <= 42)
        name = LIP_SYNC_pFXPhonemeNames[voiceSet][phoneme];
    return name;
}

// @f4 0x1401d7370  shared/misc/LipSynchAnim.cpp:306
namespace ns_LipSynchUtility_TranslateFrameFromOldLipToNewMorphs {
// src: PC_PDB_2019 0x1401d7370
// Shared/Misc/LipSynchAnim.cpp


extern float pOldPhonemeTranslationTable[2][43][54];

namespace LipSynchUtility {
    void TranslateFrameFromOldLipToNewMorphs(
        float const* apSourcePhonemes, float* apDestMorphs, unsigned int auiTargetCount, SEX aeSex);
}

void LipSynchUtility::TranslateFrameFromOldLipToNewMorphs(
    float const* apSourcePhonemes, float* apDestMorphs, unsigned int auiTargetCount, SEX aeSex)
{
    memset(apDestMorphs, 0, auiTargetCount * sizeof(float));

    for (unsigned int phoneme = 0; phoneme < 43; ++phoneme) {
        float weight = apSourcePhonemes[phoneme];
        if (weight > 0.0f) {
            const float* apMorphs = pOldPhonemeTranslationTable[aeSex][phoneme];
            for (unsigned int morph = 0; morph < auiTargetCount; ++morph)
                apDestMorphs[morph] += weight * apMorphs[morph];
        }
    }
}
}   // namespace ns_LipSynchUtility_TranslateFrameFromOldLipToNewMorphs

// @f4 0x1401d74d0  shared/misc/LipSynchAnim.cpp:343
namespace ns_LipSynchUtility_TranslateFrameFromOldLipModifierToNewMorphs {

extern const float pOldModifierTranslationTable[2][17][54];

struct LipSynchUtility
{
	static void TranslateFrameFromOldLipModifierToNewMorphs(
		float const* apSourceModifiers,
		float* apDestMorphs,
		unsigned int auiTargetCount,
		SEX aeSex);
};

// src: PC_PDB_2019 0x1401d74d0
void LipSynchUtility::TranslateFrameFromOldLipModifierToNewMorphs(
	float const* apSourceModifiers,
	float* apDestMorphs,
	unsigned int auiTargetCount,
	SEX aeSex)
{
	for (unsigned int i = 0; i < 8; ++i)
	{
		float modifier = apSourceModifiers[i];
		if (modifier > 0.0f)
		{
			float const* weights = pOldModifierTranslationTable[aeSex][i];
			for (unsigned int j = 0; j < auiTargetCount; ++j)
			{
				apDestMorphs[j] += modifier * weights[j];
			}
		}
	}
}
}   // namespace ns_LipSynchUtility_TranslateFrameFromOldLipModifierToNewMorphs

// @f4 0x1401d7620  shared/misc/LipSynchAnim.cpp:390
namespace ns_LipSynchAnimDB_WavEquivExists {
extern unsigned LipSynchAnimDB_WavID_at_4;

// Resource name used to build the WAV stream ID.
struct WavNameID {
    unsigned int uiFile;  // 0x00
    unsigned int uiExt;   // 0x04
    unsigned int uiDir;   // 0x08
};

struct Stream;

// Slot 0 of the stream's vtable is its ref-count release.
struct StreamVTable {
    void (__fastcall *release)(Stream* self, __int64 flags);
};

struct Stream {
    StreamVTable* vtable;   // 0x00
    char pad0008[4];        // 0x08
    unsigned int uiFlags;   // 0x0C
};

struct StreamHandle {
    Stream* pPtr;  // 0x00
};

void BSResource_FileID_ctor_uint(WavNameID* out, unsigned int file, unsigned int ext);
unsigned int BSResource_GetStream(const WavNameID* id, StreamHandle* out);

// Returns whether the equivalent WAV stream opened successfully.
// src: PDB 1.10.155 - LipSynchAnimDB::`anonymous namespace'::WavEquivExists
bool LipSynchAnimDB_WavEquivExists(const WavNameID* arNameID)
{
    unsigned int uiDir = arNameID->uiDir;
    WavNameID wavID;
    BSResource_FileID_ctor_uint(&wavID, arNameID->uiFile, LipSynchAnimDB_WavID_at_4);
    wavID.uiDir = uiDir;

    StreamHandle spstream;
    spstream.pPtr = nullptr;
    unsigned int status = BSResource_GetStream(&wavID, &spstream);
    Stream* pPtr = spstream.pPtr;
    bool clean = (status == 0);

    if (pPtr != nullptr) {
        unsigned int flags = pPtr->uiFlags;
        unsigned int expected;
        unsigned int desired;
        do {
            expected = flags;
            desired = flags - 0x1000u;
            flags = (unsigned int)_InterlockedCompareExchange(
                (long*)&pPtr->uiFlags, (long)desired, (long)expected);
        } while (flags != expected);

        if ((desired & 0xFFFFF000u) == 0)
            pPtr->vtable->release(pPtr, 1);
    }

    return clean;
}
}   // namespace ns_LipSynchAnimDB_WavEquivExists

// @f4 0x1401d76f0  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_LipSynchAnim_LipSynchAnimDB {
namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct LocalID : public FileID {
    uint32_t uiDir;
};

struct Entry {
    LocalID id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt {
    volatile long v;
    explicit VolInt(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t BSResource_REntryCache_deadbeef_LipSynchAnim;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

extern BSResource::Entry* BSResource_REntryCache_Create_LipSynchAnim(void* self, const BSResource::LocalID& arID);
extern void BSResource_REntryCache_RemoveTombstones_LipSynchAnim(void* self);
extern BSResource::Entry** BSResource_REntryCache_Search_LipSynchAnim(void* self, const BSResource::LocalID& arID, void* sentinel);
extern void* MemoryManager_Allocate(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void MemoryManager_UpdateInitState(void* memMgr, uint32_t* fence);
extern void BSResource_EntryBase_ctor_BSResourceEntryDB(void* entry, const BSResource::LocalID& arID);
extern void* BSResource_DAP_Allocate(uint32_t size);
extern void BSResource_DAP_Deallocate(void* ptr);

namespace BSResource {

struct REntryCache {
    volatile long lock;
    uint32_t pad04;
    Entry** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt expected(cur);
        VolInt desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt exp2(cur);
            VolInt des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt desired((long)0x80000000);
        VolInt expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry** table, uint32_t cap, Entry* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry* Acquire(const LocalID& arID, void (&arFunctor)(const Entry&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x1401d76f0
Entry* REntryCache::Acquire(const LocalID& arID, void (&arFunctor)(const Entry&)) {
    Entry* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry** ppSlot = BSResource_REntryCache_Search_LipSynchAnim(this, arID, &BSResource_REntryCache_deadbeef_LipSynchAnim);
        if (ppSlot) {
            Entry* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry*)&BSResource_REntryCache_deadbeef_LipSynchAnim);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = BSResource_REntryCache_Create_LipSynchAnim(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        BSResource_REntryCache_RemoveTombstones_LipSynchAnim(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppSlot = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry** newTable = (Entry**)BSResource_DAP_Allocate(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry* e = pTable[i];
                if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_LipSynchAnim) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            Entry* e = (Entry*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Entry), 0, false);
            if (e) {
                BSResource_EntryBase_ctor_BSResourceEntryDB(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->uiFlags28 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            BSResource_DAP_Deallocate(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_LipSynchAnim_LipSynchAnimDB

// @f4 0x1401d7a80  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_lambda_a586cead {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor_BSResourceEntryDB(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor_BSResourceEntryDB(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
class LipSynchAnim;
namespace LipSynchAnimDB {
struct DBTraits;
} // namespace LipSynchAnimDB
namespace BSResource {
typedef EntryCacheTraits<
    LipSynchAnim *,
    EntryDBTraits<LipSynchAnimDB::DBTraits,
                  EntryDB<LipSynchAnimDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
template <class E> struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  void operator()(E &entry) const {
    SDirectory2::Retrieve(*cursor, entry.pStream);
  }
};
extern ResourceEntry BSResource_REntryCache_deadbeef_LipSynchAnim;
ResourceEntry **BSResource_REntryCache_Search_LipSynchAnim(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create_LipSynchAnim(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones_LipSynchAnim(Cache *);

// src: PC_PDB_2019 0x1401d7a80
template <>
template <>
ResourceEntry *Cache::Acquire<CursorInitializer<ResourceEntry>>(
    const ID &arID, const CursorInitializer<ResourceEntry> &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search_LipSynchAnim(this, arID, &BSResource_REntryCache_deadbeef_LipSynchAnim);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &BSResource_REntryCache_deadbeef_LipSynchAnim;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create_LipSynchAnim(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones_LipSynchAnim(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &BSResource_REntryCache_deadbeef_LipSynchAnim)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_lambda_a586cead

// @f4 0x1401d7e40  bscore/bstintrusiverbtree.h:45
namespace ns_BSTIntrusiveRBTree_Iterate_LipSynchAnim {

// In-order successor of a node in a tree whose parent pointer carries a tag bit.
TreeNode* BSTIntrusiveRBTree_Iterate_LipSynchAnim(TreeNode* apNode)
{
    TreeNode* result = 0;
    if (apNode) {
        if (apNode->right) {
            TreeNode* right = apNode->right;
            TreeNode* next = right->left;
            if (next) {
                do {
                    apNode = next;
                    next = next->left;
                } while (next);
                return apNode;
            }
            return right;
        }
        TreeNode* parent = (TreeNode*)(apNode->parentAndColor & ~(uintptr_t)1);
        while (parent && !result) {
            if (parent->left == apNode) {
                result = parent;
            } else {
                apNode = parent;
                parent = (TreeNode*)(parent->parentAndColor & ~(uintptr_t)1);
            }
        }
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Iterate_LipSynchAnim

// @f4 0x1401d7eb0  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_3e6bbc5c {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct WorkItem
{
    void* handler;
    void* payload;
    uintptr_t state;
    WorkItem* next;
};

struct BSNonReentrantSpinLock
{
    volatile long state;

    void Acquire()
    {
        unsigned int attempts = 0;
        while (_InterlockedCompareExchange(&state, 1, 0) != 0)
        {
            if (attempts < 10000)
            {
                ++attempts;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Release()
    {
        _mm_mfence();
        _InterlockedExchange(&state, 0);
    }
};

struct WorkQueue
{
    BSNonReentrantSpinLock lock;
    WorkItem* head;
    WorkItem** tailLink;

    bool TryPop(WorkItem*& item)
    {
        lock.Acquire();
        WorkItem* headItem = head;
        bool found;
        if (headItem)
        {
            item = headItem;
            head = headItem->next;
            headItem->next = 0;

            found = true;
            if (!head)
                tailLink = &head;
        }
        else
        {
            found = false;
        }
        lock.Release();
        return found;
    }
};

struct DoubleBufferedQueue
{
    WorkQueue buffers[2];
    volatile long active;
};

struct WorkConsumer;

void BSResource_EntryDBBase_ReleaseEntry_LipSynchAnimDB(WorkConsumer* consumer, WorkItem* item, uint32_t bufferIndex);

void BSResource_EntryBucketQueue_Process_lambda_3e6bbc5c(DoubleBufferedQueue* queue, WorkConsumer** aFunctor)
{

    uint32_t current;
    do
    {
        current = queue->active;
    } while (_InterlockedCompareExchange(&queue->active, (current - 1) & 1, current) != static_cast<long>(current));

    WorkQueue& previous = queue->buffers[current];
    WorkItem* item = 0;
    while (previous.TryPop(item))
        BSResource_EntryDBBase_ReleaseEntry_LipSynchAnimDB(*aFunctor, item, current);
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_3e6bbc5c

// @f4 0x1401d7fc0  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_LipSynchAnim_LipSynchAnimDB_64_LeftRight {
extern void BSTIntrusiveRBTree_Rotate_LipSynchAnim_LipSynchAnimDB_64_RightLeft(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_LipSynchAnim_LipSynchAnimDB_64_LeftRight(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_LipSynchAnim_LipSynchAnimDB_64_LeftRight(TreeNode** arpTreeRoot, TreeNode** arpChild, TreeNode** arpParent)
{
    bool done = false;
    TreeNode* sibling = (*arpParent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*arpParent)->SetRed();
        RotateLeft(arpTreeRoot, *arpParent);
        sibling = (*arpParent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *arpChild = *arpParent;
        *arpParent = (*arpParent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_LipSynchAnim_LipSynchAnimDB_64_RightLeft(arpTreeRoot, sibling);
            sibling = (*arpParent)->right;
        }
        sibling->SetColor((*arpParent)->IsBlack());
        (*arpParent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_LipSynchAnim_LipSynchAnimDB_64_LeftRight(arpTreeRoot, *arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_LipSynchAnim_LipSynchAnimDB_64_LeftRight

// @f4 0x1401d8100  bscore/bstintrusiverbtree.h:547
extern void BSTIntrusiveRBTree_Rotate_LipSynchAnim_LipSynchAnimDB_64_LeftRight(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_LipSynchAnim_LipSynchAnimDB_64_RightLeft(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_LipSynchAnim_LipSynchAnimDB_64_RightLeft(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_LipSynchAnim_LipSynchAnimDB_64_LeftRight(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_LipSynchAnim_LipSynchAnimDB_64_RightLeft(root, *parent);
        done = true;
    }
    return done;
}

// @f4 0x1401d8240  bscore/bstintrusiverbtree.h:491
bool BSTIntrusiveRBTree_ResolveInsertUpwards_LipSynchAnim_LipSynchAnimDB_64_LeftRight(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}

// @f4 0x1401d8390  bscore/bstintrusiverbtree.h:491
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_LipSynchAnim_LipSynchAnimDB_64_RightLeft {
struct TreeNode
{
    uintptr_t key;
    void* value;
    TreeNode* left;
    TreeNode* right;
    uintptr_t ordering;
    uintptr_t parentAndColor;

    TreeNode* Parent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~uintptr_t(1)); }
    void SetParent(TreeNode* parent)
    {
        parentAndColor = (parentAndColor & 1) | reinterpret_cast<uintptr_t>(parent);
    }

    uint8_t Color() const { return static_cast<uint8_t>(parentAndColor & 1); }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~uintptr_t(1); }
};

struct OrderedTree
{
    TreeNode* root;
};

uint8_t BSTIntrusiveRBTree_ResolveInsertUpwards_LipSynchAnim_LipSynchAnimDB_64_RightLeft(OrderedTree* arpTreeRoot, TreeNode*& apNode, TreeNode*& apParent, TreeNode* apGrandparent)
{
    TreeNode* uncle = apGrandparent->left;
    if (uncle && uncle->IsRed())
    {
        apParent->SetBlack();
        uncle->SetBlack();
        apParent = apGrandparent->Parent();
        if (apParent)
        {
            apNode = apGrandparent;
            apGrandparent->SetRed();
            return apParent->Color();
        }
        return true;
    }

    if (apNode == apParent->left)
    {
        // Rotate the parent right when the inserted node is on the inside.
        TreeNode* previousRoot = apParent;
        TreeNode* child = previousRoot->left;
        TreeNode* subtree = child->right;
        TreeNode* ancestor = previousRoot->Parent();
        child->right = previousRoot;
        previousRoot->SetParent(child);
        previousRoot->left = subtree;
        if (subtree)
            subtree->SetParent(previousRoot);
        if (!ancestor)
            arpTreeRoot->root = child;
        else if (ancestor->right == previousRoot)
            ancestor->right = child;
        else
            ancestor->left = child;
        child->SetParent(ancestor);
        TreeNode* previousParent = apParent;
        apParent = apNode;
        apNode = previousParent;
    }

    apParent->SetBlack();
    // Recolor the grandparent before rotating it left.
    uintptr_t tag = apGrandparent->parentAndColor;
    TreeNode* child = apGrandparent->right;
    tag &= ~uintptr_t(1);
    apGrandparent->parentAndColor = tag;
    TreeNode* subtree = child->left;
    TreeNode* ancestor = reinterpret_cast<TreeNode*>(tag & ~uintptr_t(1));
    child->left = apGrandparent;
    apGrandparent->SetParent(child);
    apGrandparent->right = subtree;
    if (subtree)
        subtree->SetParent(apGrandparent);
    if (!ancestor)
        arpTreeRoot->root = child;
    else if (ancestor->left == apGrandparent)
        ancestor->left = child;
    else
        ancestor->right = child;
    child->SetParent(ancestor);
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_LipSynchAnim_LipSynchAnimDB_64_RightLeft

// @f4 0x1401d84e0  bscore/bstintrusiverbtree.h:436
struct TaggedTreeNode {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode* left;
    TaggedTreeNode* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft(TaggedTreeNode*& root, TaggedTreeNode* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode* pivot = node->right;
    TaggedTreeNode* parent = reinterpret_cast<TaggedTreeNode*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode* middle = pivot->left;

    pivot->left = node;
    node->parentAndColor &= colorMask;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    node->right = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pivot;
    } else if (parent->left == node) {
        parent->left = pivot;
    } else {
        parent->right = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}

// @f4 0x1401d8550  bscore/bstintrusiverbtree.h:436
namespace ns_BSTIntrusiveRBTree_Rotate_LipSynchAnim_LipSynchAnimDB_64_RightLeft {

struct Tree
{
	TreeNode* root;

	void BSTIntrusiveRBTree_Rotate_LipSynchAnim_LipSynchAnimDB_64_RightLeft(TreeNode* a_node);
};

void Tree::BSTIntrusiveRBTree_Rotate_LipSynchAnim_LipSynchAnimDB_64_RightLeft(TreeNode* apNode)
{
	TreeNode* pivot = apNode->left;
	TreeNode* parent = apNode->GetParent();
	TreeNode* inner = pivot->right;
	pivot->right = apNode;
	apNode->SetParent(pivot);
	apNode->left = inner;
	if (inner)
		inner->SetParent(apNode);
	if (!parent)
		root = pivot;
	else if (parent->right == apNode)
		parent->right = pivot;
	else
		parent->left = pivot;
	pivot->SetParent(parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_LipSynchAnim_LipSynchAnimDB_64_RightLeft

// @f4 0x1401d85c0  bsresource/bsresourcestreamer.h:24
namespace ns_BSResource_StreamRequestGetStreamKey_LipSynchAnim {
struct StreamBase
{
    virtual void unknown000();
    virtual void DoOpen();
    virtual void DoClose();
    virtual void* DoGetKey();
};

struct Object
{
    uint8_t unknown000[0x10];
    StreamBase* subObject;
};

void* BSResource_StreamRequestGetStreamKey_LipSynchAnim(Object* aEntry)
{
    StreamBase* subObject = aEntry->subObject;
    if (subObject != nullptr)
        return subObject->DoGetKey();
    return nullptr;
}
}   // namespace ns_BSResource_StreamRequestGetStreamKey_LipSynchAnim

// @f4 0x1401d85e0  VC/type_traits:1790
// Returns the object itself.
void* std_move_LipSynchAnim(void* self) { return self; }

// @f4 0x1401d85f0  bscore/bscoremath.h:143
struct S { volatile unsigned int value; };

S* BSTAtomicValue_unsigned_int_ctor_LipSynchAnim(S* self, S value, unsigned int a3, unsigned int a4, unsigned int a5)
{
    self->value = value.value;
    return self;
}

// @f4 0x1401d8600  bscore/bscoremath.h:143
// A record whose first field is a 32-bit value.
struct IntRecord {
    int unk00;
};

// Stores value in the record's first field and returns the record.
IntRecord* BSTAtomicValue_unsigned_int_ctor_LipSynchAnim_2(IntRecord* record, int value)
{
    record->unk00 = value;
    return record;
}

// @f4 0x1401d8610  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_LipSynchAnim {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_LipSynchAnim(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_LipSynchAnim

// @f4 0x1401d86c0  bsresource/bsresourceentry.h:140
namespace ns_BSResource_Entry_ctor_LipSynchAnim {
void BSResource_EntryBase_ctor_BSResourceEntryDB(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor_LipSynchAnim(void* apArg1)
{
    BSResource_EntryBase_ctor_BSResourceEntryDB(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace ns_BSResource_Entry_ctor_LipSynchAnim

// @f4 0x1401d8720  bsresource/BSResourceEntryDB.h:1385
namespace ns_BSResource_EntryDB_LipSynchAnimDB_DBTraits_ctor {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor_LipSynchAnimDB(void* p);
extern "C" uint8_t BSResource_EntryDB_LipSynchAnimDB_DBTraits_vftable[];

struct Derived;
extern "C" Derived* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;

struct Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    Base0() { BSResource_IEntryDB_ctor(this); }
};

struct Base1 {
    uint8_t pad[0x2680];
    Base1() { BSResource_EntryDBBase_ctor_LipSynchAnimDB(this); }
};

struct Base2 {
    uint64_t val;
};

struct Derived : public Base0, public Base1, public Base2 {
    // src: reasoned name
    Derived();
};

Derived::Derived() {
    Base2* b = (Base2*)((char*)this + 0x2780);
    BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB = b ? (Derived*)((char*)b - 0x2780) : 0;
    vtbl = BSResource_EntryDB_LipSynchAnimDB_DBTraits_vftable;
}
}   // namespace ns_BSResource_EntryDB_LipSynchAnimDB_DBTraits_ctor

// @f4 0x1401d8790  bsresource/BSResourceEntryDB.h:486
namespace ns_BSResource_EntryDBBase_ctor_LipSynchAnimDB {
// addr: 0x1401d8790
// src: public symbol name, PC_PDB_2019 0x1401d8790

void* BSResource_DAP_Allocate(uint32_t size);

// BSTAtomicValue
struct AtomicValue
{
    AtomicValue(uint32_t v) : value(v) {}
    uint32_t operator=(const AtomicValue& rhs) { value = rhs.value; return value; }

    volatile uint32_t value;
};

// BSResource::REntryCache
struct EntryCache
{
    void Init()
    {
        lock = AtomicValue(0);
        void* mem = BSResource_DAP_Allocate(0x200);
        capacity = 0x40;
        tombstones = 0;
        count = 0;
        buckets = mem;
        growAt = 0x10;
        reserved = 0;
        memset(mem, 0, 0x200);
    }

    AtomicValue lock;     // 0x00
    void* buckets;                  // 0x08
    uint32_t capacity;              // 0x10
    uint32_t tombstones;            // 0x14
    uint32_t count;                 // 0x18
    uint32_t growAt;                // 0x1c
    uint32_t reserved;              // 0x20
};

// BSResource::Streamer
struct LocalStreamer
{
    LocalStreamer* BSResource_Streamer_ctor_LipSynchAnim();
    uint8_t pad[0x2500];
};

// BSResource::EntryQueue
struct LocalEntryQueue
{
    void Init() { uiLock = 0; ppTail = &pHead; pHead = 0; }

    uint32_t uiLock;
    void* pHead;
    void** ppTail;
};

// BSResource::EntryDBBase
struct LocalEntryDBBase
{
    LocalEntryDBBase* BSResource_EntryDBBase_ctor_LipSynchAnimDB();

    void* pHead;                        // 0x00
    uint32_t uiSize;                    // 0x08
    bool bFlag;                         // 0x0c
    uint8_t pad0d[0x80 - 0x0d];
    EntryCache cache;         // 0x80
    uint8_t pada8[0x100 - 0xa8];
    LocalStreamer streamer;        // 0x100
    LocalEntryQueue queues[2];     // 0x2600
    uint32_t uiQueueIndex;              // 0x2630
};

LocalEntryDBBase* LocalEntryDBBase::BSResource_EntryDBBase_ctor_LipSynchAnimDB()
{
    uiSize = 8;
    pHead = 0;
    bFlag = false;
    cache.Init();
    streamer.BSResource_Streamer_ctor_LipSynchAnim();
    for (int i = 1, j = 0; i >= 0; --i, ++j)
        queues[j].Init();
    uiQueueIndex = 0;
    return this;
}
}   // namespace ns_BSResource_EntryDBBase_ctor_LipSynchAnimDB

// @f4 0x1401d8870
void BSTLocklessQueue_ObjQueueBase_ctor_LipSynchAnim(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_LipSynchAnim(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_LipSynchAnim(apThis);
	return apThis;
}

// @f4 0x1401d8890  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_LipSynchAnim {
typedef __declspec(align(64)) uint32_t AlignedQueueCounter;

// Queue entry for BSResource::EntryDB<LipSynchAnimDB::DBTraits>.
// src: RTTI (??_7?$EntryDB@UDBTraits@LipSynchAnimDB@@@BSResource@@6B@)
struct LipSynchAnimQueueEntry {
    int64_t nameHash;
    int64_t pathHash;
    uint64_t data0;
    uint64_t data1;
    uint64_t data2;
    uint64_t data3;
    uint64_t data4;
    uint64_t data5;

    LipSynchAnimQueueEntry()
        : nameHash(-1),
          pathHash(-1),
          data0(0),
          data1(0),
          data2(0),
          data3(0),
          data4(0),
          data5(0) {}
};

template <class T, uint32_t SIZE>
struct LipSynchAnimPtrMultiProdCons {
    T* data[SIZE];
    volatile AlignedQueueCounter start;
    uint8_t padStart[64];
    volatile AlignedQueueCounter fetched;
    uint8_t padFetched[64];
    volatile AlignedQueueCounter end;
    uint8_t padEnd[64];
    volatile AlignedQueueCounter allocated;
    uint8_t padAllocated[64];

    LipSynchAnimPtrMultiProdCons() {
        memset(data, 0, sizeof(data));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_LipSynchAnim(LipSynchAnimPtrMultiProdCons<LipSynchAnimQueueEntry, 128>* queue,
                              LipSynchAnimQueueEntry* item);

// Lockless object queue base used by BSResource::EntryDB<LipSynchAnimDB::DBTraits>.
// src: RTTI (??_7?$EntryDB@UDBTraits@LipSynchAnimDB@@@BSResource@@6B@)
struct LipSynchAnimObjQueueBase {
    LipSynchAnimQueueEntry entries[64];
    LipSynchAnimPtrMultiProdCons<LipSynchAnimQueueEntry, 128> queued;
    LipSynchAnimPtrMultiProdCons<LipSynchAnimQueueEntry, 128> freeList;

    LipSynchAnimObjQueueBase();
};

LipSynchAnimObjQueueBase::LipSynchAnimObjQueueBase() {
    for (uint32_t i = 0; i < 64; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add_LipSynchAnim(&freeList, &entries[i]);
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_LipSynchAnim

// @f4 0x1401d8aa0  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_LipSynchAnim {
struct Object
{
    uint8_t unknown000[0x400];
    uint32_t unknown400;
    uint8_t unknown404[0x7C];
    uint32_t unknown480;
    uint8_t unknown484[0x7C];
    uint32_t unknown500;
    uint8_t unknown504[0x7C];
    uint32_t unknown580;
};

extern "C" void* memset(void* destination, int value, uint64_t count);

Object* BSTLocklessQueue_PtrMultiProdCons_ctor_LipSynchAnim(Object* object)
{
    memset(object, 0, 0x400);
    object->unknown400 = 0;
    object->unknown500 = 0;
    object->unknown480 = 0;
    object->unknown580 = 0;
    return object;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_LipSynchAnim

// @f4 0x1401d8ae0  bsresource/bsresourceentrycache.h:341
namespace ns_BSResource_REntryCache_ctor_LipSynchAnim {
// addr: 0x1401d8ae0
// src: reasoned constructor for BSResource::REntryCache

extern "C" void* BSResource_DAP_Allocate(uint32_t size);

struct Ctrl
{
    volatile uint32_t value;
};

struct Cache
{
    Ctrl ctrl;
    uint32_t pad04;
    void** table;
    uint32_t capacity;
    uint32_t tombstones;
    uint32_t count;
    uint32_t growThreshold;
    uint32_t totalCount;
};

Cache* BSResource_REntryCache_ctor_LipSynchAnim(Cache* self)
{
    Ctrl init = { 0 };
    self->ctrl.value = init.value;
    self->ctrl.value;
    void* buf = BSResource_DAP_Allocate(0x200);
    self->capacity = 0x40;
    self->tombstones = 0;
    self->count = 0;
    self->table = (void**)buf;
    self->growThreshold = 0x10;
    self->totalCount = 0;
    memset(buf, 0, 0x200);
    return self;
}
}   // namespace ns_BSResource_REntryCache_ctor_LipSynchAnim

// @f4 0x1401d8b50  bsresource/bsresourcestreamer.h:441
namespace ns_BSResource_Streamer_ctor_LipSynchAnim {
class BSFixedString {
public:
    const char* data;
    BSFixedString();
};

namespace LipSynchAnimDB {
struct DBTraits {
    struct ArgsType {
        uint64_t unk00;
    };
};
}

class LipSynchAnimObjQueueBase {
public:
    uint8_t unk00[0x1c00];
    LipSynchAnimObjQueueBase();
};

extern "C" uint8_t BSResource_Streamer_deadbeef_LipSynchAnim[];

struct BSNonReentrantSpinLock {
    uint32_t uiLock;
    __forceinline BSNonReentrantSpinLock() : uiLock(0) {}
};

namespace BSResource {
template <class T, class ArgsT> class Entry {};
template <class TraitsT> class EntryDB {};
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {
        typename TraitsT::ArgsType UserArgs;
        BSFixedString NameText;
    };
};
template <class EntryT, class DBT> class RHandleType {};
typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<LipSynchAnimDB::DBTraits> > TargetHandle;
typedef EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs TargetArgs;

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
        __forceinline StreamRequest()
            : pLeft(0), pRight(0), ppRoot(0), ParentAndBlack(0), ppTableSlot(0), pEntry(0)
        {
            KeyHigh = 0xffffffffffffffffULL;
            KeyLow = 0xffffffffffffffffULL;
        }
    };
};

template <class HandleT, uint32_t N>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, N>::StreamRequest ReqT;
    ReqT* pTableA[N * 2];
    LipSynchAnimObjQueueBase Queue;
    TargetArgs CArgsA[N];
    BSNonReentrantSpinLock SchedProtect;
    uint8_t unk2404[0x3c];
    ReqT RescheduleSearchRequest;
    volatile uint32_t IDGen;
    uint32_t unk2484;
    ReqT* pRoot;
    ReqT* pLowest;
    ReqT* pTombstone;
    uint32_t TableActive;

    Streamer();
};
}

// src: PC_PDB_2019 0x1401d8b50
template <>
BSResource::Streamer<BSResource::TargetHandle, 64>::Streamer()
    : IDGen(0)
    , pRoot(0)
    , pLowest(0)
    , pTombstone(reinterpret_cast<ReqT*>(BSResource_Streamer_deadbeef_LipSynchAnim))
    , TableActive(0)
{
    RescheduleSearchRequest.KeyHigh = 0;
    RescheduleSearchRequest.KeyLow = 0;
    memset(pTableA, 0, sizeof(pTableA));
}
}   // namespace ns_BSResource_Streamer_ctor_LipSynchAnim

// @f4 0x1401d8c50  bsresource/BSResourceEntryDB.h:436
void BSFixedString_ctor_2(void*);

void* BSResource_EntryDBTraits_CArgs_ctor_LipSynchAnimDB_ArgsType(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSFixedString_ctor_2(ptr);
    return apArg1;
}

// @f4 0x1401d8c70  bsresource/BSResourceEntryDB.h:440
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_LipSynchAnimDB_LipSynchAnim {
void BSFixedString_ctor_2(void*, void*);

void* BSResource_EntryDBTraits_CArgs_ctor_LipSynchAnimDB_LipSynchAnim(void* apArg1, void* arRhs)
{
    void* ptr1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    void* ptr2 = reinterpret_cast<uint8_t*>(arRhs) + 8;
    BSFixedString_ctor_2(ptr1, ptr2);
    return apArg1;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_LipSynchAnimDB_LipSynchAnim

// @f4 0x1401d8c90  bsresource/BSResourceEntryDB.h:432
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_LipSynchAnimDB_LipSynchAnim_2 {
void BSFixedString_ctor(void*);

void* BSResource_EntryDBTraits_CArgs_ctor_LipSynchAnimDB_LipSynchAnim_2(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSFixedString_ctor(ptr);
    return apArg1;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_LipSynchAnimDB_LipSynchAnim_2

// @f4 0x1401d8d40  shared/misc/LipSynchAnim.cpp:374
namespace ns_LipSynchAnimDB_NameContext_ctor {
void* BSResource_PrepareName(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* LipSynchAnimDB_NameContext_ctor(char* apThis, const char* apNameText)
{
	*reinterpret_cast<void**>(apThis + 0x108) = BSResource_PrepareName(apThis, 0x104, apNameText, "sound\\");
	return apThis;
}
}   // namespace ns_LipSynchAnimDB_NameContext_ctor

// @f4 0x1401d8db0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_LipSynchAnim {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);
void BSTObjectArenaScrapAllocBase_dtor(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void BSTObjectArena_dtor_LipSynchAnim(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace ns_BSTObjectArena_dtor_LipSynchAnim

// @f4 0x1401d8f10  bsresource/BSResourceEntryDB.h:1388
namespace ns_BSResource_EntryDB_LipSynchAnimDB_DBTraits_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    uint8_t pad8[0xf8];
    unsigned char m100;
};

struct Object2
{
    uint8_t pad0[0x2600];
    unsigned char m2600;
};

struct Object3
{
    uint8_t pad0[0x80];
    unsigned char m80;
    uint8_t pad81[0x7];
    void* m88;
    uint8_t pad90[0x2478];
    unsigned char m2508;
};

struct Object4
{
    void* m0;
    void* m8;
};

extern __int64 BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
extern unsigned char BSResource_EntryDB_LipSynchAnimDB_DBTraits_vftable[];
void BSResource_EntryBucketQueue_Process_lambda_3e6bbc5c(void*, void*);
void BSResource_REntryCache_Clear_LipSynchAnim(void*);
void BSResource_EntryDBBase_EmptyLoadQueue_LipSynchAnimDB(void*);
void BSFixedString_dtor(void*);
void BSResource_IEntryDB_dtor(Object*);
void BSResource_DAP_Deallocate(void*);

void BSResource_EntryDB_LipSynchAnimDB_DBTraits_dtor(Object* apArg1)
{
    apArg1->m0 = BSResource_EntryDB_LipSynchAnimDB_DBTraits_vftable;
    BSResource_EntryDBBase_EmptyLoadQueue_LipSynchAnimDB(&apArg1->m100);
    Object3* sub2 = (Object3*)&apArg1->m100;
    __int64 cur;
    {
        void* tmp;
        tmp = sub2;
        cur = 2;
        do
        {
            Object2* sub = (Object2*)sub2;
            BSResource_EntryBucketQueue_Process_lambda_3e6bbc5c(&sub->m2600, &tmp);
            cur = cur - 1;
        } while ((cur) != 0);
    }
    BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB = cur;
    int cur3 = (int)cur + 0x3f;
    Object4* cur2 = (Object4*)&sub2->m2508;
    do
    {
        --cur2;
        BSFixedString_dtor(cur2);
        cur3 = cur3 - 1;
    } while ((cur3) >= 0);
    BSResource_REntryCache_Clear_LipSynchAnim(&sub2->m80);
    BSResource_DAP_Deallocate(sub2->m88);
    BSResource_IEntryDB_dtor(apArg1);
}
}   // namespace ns_BSResource_EntryDB_LipSynchAnimDB_DBTraits_dtor

// @f4 0x1401d8fd0  bsresource/BSResourceEntryDB.h:488
namespace ns_BSResource_EntryDBBase_dtor_LipSynchAnimDB {
struct Entry
{
    BSFixedString_dtor_ name;
    void* value;
};

class Member_BSResource_REntryCache_Clear_LipSynchAnim
{
public:
    ~Member_BSResource_REntryCache_Clear_LipSynchAnim() throw();
    char data[8];
};

void BSResource_DAP_Deallocate(void* memory) throw();

class Owner
{
public:
    void BSResource_EntryDBBase_dtor_LipSynchAnimDB();

    char pad00[0x80];
    Member_BSResource_REntryCache_Clear_LipSynchAnim member;        // 0x80
    void* buffer;                       // 0x88
    char pad90[0x2108 - 0x90];
    Entry entries[64];        // 0x2108
};

void Owner::BSResource_EntryDBBase_dtor_LipSynchAnimDB()
{
    int i = 63;
    Entry* p = entries + 64;
    for (; i >= 0; --i)
    {
        --p;
        p->name.~BSFixedString_dtor_();
    }
    member.~Member_BSResource_REntryCache_Clear_LipSynchAnim();
    BSResource_DAP_Deallocate(buffer);
}
}   // namespace ns_BSResource_EntryDBBase_dtor_LipSynchAnimDB

// @f4 0x1401d9060  bsresource/bsresourceentrycache.h:346
namespace ns_BSResource_REntryCache_dtor_LipSynchAnim {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear_LipSynchAnim(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor_LipSynchAnim(NiAVObject* object)
{
    BSResource_REntryCache_Clear_LipSynchAnim(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace ns_BSResource_REntryCache_dtor_LipSynchAnim

// @f4 0x1401d9080  bsresource/bsresourcestreamer.h:449
namespace ns_BSResource_Streamer_dtor_LipSynchAnim {
// The BSFixedString destructor.  src: traced callee
extern "C" void BSFixedString_dtor(void* pObject);

// The object that owns the string array.  src: reasoned name
struct StringArrayOwner {
    uint8_t m_pad000[0x2008];
    uint8_t m_strings[64 * 16];   // +0x2008
};

// Destroys the string array from the last entry back.  src: reasoned name
void BSResource_Streamer_dtor_LipSynchAnim(StringArrayOwner* self)
{
    int i = 63;
    uint8_t* p = self->m_strings + 64 * 16;

    for (; i >= 0; --i) {
        p -= 0x10;
        BSFixedString_dtor(p);
    }
}
}   // namespace ns_BSResource_Streamer_dtor_LipSynchAnim

// @f4 0x1401d9120  bsresource/BSResourceEntryDB.h:353
namespace ns_BSResource_RHandleType_operator_assign_LipSynchAnim {
// src: PC_PDB_2019 0x1401d9120

class LipSynchAnim;
namespace LipSynchAnimDB { struct DBTraits {}; }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<LipSynchAnim*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[608];
    EntryBucketQueue<EntryType, 2> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<LipSynchAnimDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;

namespace BSResource {

template <>
RHandleType<
    Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,
    EntryDB<LipSynchAnimDB::DBTraits>
>& RHandleType<
    Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,
    EntryDB<LipSynchAnimDB::DBTraits>
>::operator=(Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<LipSynchAnimDB::DBTraits>* db = BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace ns_BSResource_RHandleType_operator_assign_LipSynchAnim

// @f4 0x1401d91a0  bsresource/BSResourceEntryDB.h:444
void BSFixedString_operator_assign(void*, void*);

void* BSResource_EntryDBTraits_CArgs_operator_assign_LipSynchAnimDB(void* apArg1, void* apArg2)
{
    void* ptr1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    void* ptr2 = reinterpret_cast<uint8_t*>(apArg2) + 8;
    BSFixedString_operator_assign(ptr1, ptr2);
    return apArg1;
}

// @f4 0x1401d9360
namespace ns_BSResource_EntryDB_LipSynchAnimDB_DBTraits_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSResource_EntryDB_LipSynchAnimDB_DBTraits_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSResource_EntryDB_LipSynchAnimDB_DBTraits_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSResource_EntryDB_LipSynchAnimDB_DBTraits_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSResource_EntryDB_LipSynchAnimDB_DBTraits_scalar_deleting_dtor

// @f4 0x1401d93c0
namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_LipSynchAnimDB {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_LipSynchAnimDB(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_LipSynchAnimDB

// @f4 0x1401d9420
namespace ns_BSExternalAudioIO_ExternalIOInterface_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSExternalAudioIO_ExternalIOInterface_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSExternalAudioIO_ExternalIOInterface_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSExternalAudioIO_ExternalIOInterface_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSExternalAudioIO_ExternalIOInterface_scalar_deleting_dtor

// @f4 0x1401d9470
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSExternalAudioIO_ExternalIOInterface_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* LipSynchAnimDB_LipAudioInterface_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSExternalAudioIO_ExternalIOInterface_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

// @f4 0x1401d94c0
namespace ns_LipSynchAnim_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void LipSynchAnim_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* LipSynchAnim_scalar_deleting_dtor(void* object, uint32_t flags)
{
    LipSynchAnim_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_LipSynchAnim_scalar_deleting_dtor

// @f4 0x1401d9530  bsresource/bsresourcestreamer.h:365
namespace ns_BSResource_Streamer_AcquireEntry_LipSynchAnim {
struct Node
{
    uint8_t unknown000[0x38];
    void* target;
};

struct Entry
{
    uint8_t unknown000[0x10];
};

struct Storage
{
    uint8_t unknown000[0x2008];
    Entry entries[1];
};

struct Heap
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

extern "C" void* BSFixedString_operator_assign(void* destination, void* source, Heap* heap);

void* BSResource_Streamer_AcquireEntry_LipSynchAnim(uint8_t* begin, uint8_t* apReq, Heap* arArgs)
{
    void* target = ((Node*)apReq)->target;
    BSFixedString_operator_assign(&arArgs->unknown008, &((Storage*)begin)->entries[(uint32_t)((apReq - begin - 0x400) >> 6)], arArgs);
    ((Node*)apReq)->target = nullptr;
    return target;
}
}   // namespace ns_BSResource_Streamer_AcquireEntry_LipSynchAnim

// @f4 0x1401d9580  bsresource/bsresourceentrycache.h:562
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl_LipSynchAnim(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: PC_PDB_2019 0x1401d9580
    void WithReadLock(void* arg);
};

void Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl_LipSynchAnim(this, arg);
    _InterlockedDecrement(&lock.v);
}

// @f4 0x1401d9630  bsresource/bsresourceentrycache.h:296
namespace ns_BSResource_REntryCache_AcquireIfExistImpl_LipSynchAnim {
struct ID
{
    uint32_t uiFile;    // 00
    uint32_t uiExt;    // 04
    uint32_t uiDir; // 08

    uint64_t Wide() const { return ((uint64_t)uiExt << 32) | uiFile; }
    bool operator==(const ID& a_rhs) const { return (Wide() == a_rhs.Wide()) & (uiDir == a_rhs.uiDir); }
};

struct Entry
{
    ID key;                // 00
    volatile long refCount; // 0C
};

extern Entry BSResource_REntryCache_deadbeef_LipSynchAnim;

Entry** BSResource_REntryCache_Search_LipSynchAnim(void* a_map, const ID* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl_LipSynchAnim(void* a_map, const ID* arID)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search_LipSynchAnim(a_map, arID, &BSResource_REntryCache_deadbeef_LipSynchAnim);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &BSResource_REntryCache_deadbeef_LipSynchAnim && entry->key == *arID) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExistImpl_LipSynchAnim

// @f4 0x1401d96b0  bsresource/bsresourceentrycache.h:92
namespace ns_BSResource_REntryCache_AcquireReadCtrl_LipSynchAnim {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

static inline long CompareExchange(volatile long* addr, volatile long& exchange, volatile long& comparand)
{
    return _InterlockedCompareExchange(addr, exchange, comparand);
}

void BSResource_REntryCache_AcquireReadCtrl_LipSynchAnim(volatile long* lock, uint32_t* arSleeper)
{
    long cur = *lock;
    cur &= 0x7fffffff;
    for (;;)
    {
        long comparand = cur;
        long exchange = cur + 1;
        long prev = CompareExchange(lock, exchange, comparand);
        if (prev == cur)
        {
            break;
        }
        if (prev < 0)
        {
            uint32_t n = *arSleeper;
            if (n < 10000)
            {
                *arSleeper = n + 1;
                Sleep(0);
                cur = *lock;
            }
            else
            {
                Sleep(1);
                cur = *lock;
            }
        }
        else
        {
            cur = prev;
        }
        cur &= 0x7fffffff;
    }
}
}   // namespace ns_BSResource_REntryCache_AcquireReadCtrl_LipSynchAnim

// @f4 0x1401d9740  bsresource/bsresourceentrycache.h:167
namespace ns_BSResource_REntryCache_AcquireWriteCtrl_LipSynchAnim {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl_LipSynchAnim(Ctrl* apCtrl, BSSafeSleep& arSleeper)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleeper.Wait();
	_mm_mfence();
}
}   // namespace ns_BSResource_REntryCache_AcquireWriteCtrl_LipSynchAnim

// @f4 0x1401d97c0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_LipSynchAnim {
struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct SourceObject
{
    void* unknown000;
};

struct DestinationObject
{
    void* unknown000;
};

DestinationObject* BSTObjectArena_Reserve_LipSynchAnim(TargetObject* object, SourceObject* source);

uint32_t BSTObjectArena_Add_LipSynchAnim(TargetObject* object, SourceObject* arElem)
{
    DestinationObject* result = BSTObjectArena_Reserve_LipSynchAnim(object, arElem);
    if (result != NULL)
        result->unknown000 = arElem->unknown000;
    return object->unknown038 - 1;
}
}   // namespace ns_BSTObjectArena_Add_LipSynchAnim

// @f4 0x1401d97f0  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_LipSynchAnim {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 128 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[128];
    char pad400[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer(LockFreePointerRing* ring, void* apElement)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0x7f) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0x7f] = apElement;
    long published = ring->publishIndex;
    while (ring->slots[published & 0x7f]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_LipSynchAnim

// @f4 0x1401d9900  bscore/BSTObjectArena.h:554
struct EventSlot
{
    uint64_t value;
};

struct EventPage
{
    EventSlot slots[128];
    EventPage* next;
};

class EventIterator
{
public:
    EventIterator(EventSlot* position, EventPage* page) : position(position), page(page) {}

private:
    EventSlot* position;
    EventPage* page;
};

struct EventQueue
{
    EventPage* firstPage;
    EventPage* lastPage;
    EventPage* freePage;
    EventPage* readPage;
    uint64_t unknown20;
    EventSlot* readPosition;
    EventSlot* writePosition;

    EventSlot* EmptyPosition() const
    {
        EventSlot* position = readPosition;
        if (readPage && position >= readPage->slots + 128)
        {
            EventPage* next = readPage->next;
            if (next)
            {
                position = next->slots;
            }
        }
        return position;
    }

    EventIterator BSTObjectArena_Begin_LipSynchAnim() const;
};

EventIterator EventQueue::BSTObjectArena_Begin_LipSynchAnim() const
{
    return writePosition == readPosition
        ? EventIterator(EmptyPosition(), 0)
        : EventIterator(lastPage ? writePosition : 0, lastPage);
}

// @f4 0x1401d9970  bsresource/BSResourceEntryDB.h:615
namespace ns_BSResource_EntryDBBase_CallFactoryCreate_LipSynchAnimDB {
struct Source;

struct Reader
{
    void  BSIStream_ctor_BSTSmartPointer(Source* source, bool flag); // constructor
    void* LipSynchAnim_LoadFromStream();
    void  BSIStream_dtor();                                     // destructor

    uint8_t unk00[0x20];
};

struct Result
{
    uint8_t unk00[0x20];
    void*   value; // 0x20
};

// Reads a value from the source and stores it in the result.
void BSResource_EntryDBBase_CallFactoryCreate_LipSynchAnimDB(void* unk1, Source* arspCurr, void* apNameText, void* arUserArgs, Result* apEntry)
{
    Reader reader;
    reader.BSIStream_ctor_BSTSmartPointer(arspCurr, true);
    apEntry->value = reader.LipSynchAnim_LoadFromStream();
    reader.BSIStream_dtor();
}
}   // namespace ns_BSResource_EntryDBBase_CallFactoryCreate_LipSynchAnimDB

// @f4 0x1401d99c0  bsresource/BSResourceEntryDB.h:1227
extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_LipSynchAnim(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_LipSynchAnim(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + 1U;
        Buckets[s & 1U].Push(apEntry);
    }
};

struct EntryDBBase {
    uint64_t aHeader[1216];
    BucketQueue Queue;

    void CancelEntry(EntryNode* apEntry);
};

// src: PC_PDB_2019 0x1401d99c0
void EntryDBBase::CancelEntry(EntryNode* apEntry) {
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == 1) {
        Queue.Push(apEntry);
    }
}

// @f4 0x1401d9a10  bsresource/BSResourceEntryDB.h:1688
namespace ns_BSResource_EntryDB_LipSynchAnimDB_DBTraits_CancelLoads {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue_LipSynchAnimDB(void*);

void BSResource_EntryDB_LipSynchAnimDB_DBTraits_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue_LipSynchAnimDB(&apArg1->m100);
}
}   // namespace ns_BSResource_EntryDB_LipSynchAnimDB_DBTraits_CancelLoads

// @f4 0x1401d9a20  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_LipSynchAnim {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_LipSynchAnim(ObjectArena* arena, bool abFreeMemory)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, abFreeMemory);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, abFreeMemory);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (abFreeMemory) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_Clear_LipSynchAnim

// @f4 0x1401d9b70  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_LipSynchAnim {
struct Object
{
    uint8_t unknown000[0x400];
    uint32_t unknown400;
    uint8_t unknown404[0x7c];
    uint32_t unknown480;
    uint8_t unknown484[0x7c];
    uint32_t unknown500;
    uint8_t unknown504[0x7c];
    uint32_t unknown580;
};

void BSTLocklessQueue_PtrMultiProdCons_Clear_LipSynchAnim(Object* object)
{
    memset(object, 0, 0x400);
    object->unknown400 = 0;
    object->unknown500 = 0;
    object->unknown480 = 0;
    object->unknown580 = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_LipSynchAnim

// @f4 0x1401d9bb0  bsresource/bsresourceentrycache.h:756
namespace ns_BSResource_REntryCache_Clear_LipSynchAnim {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear_LipSynchAnim(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace ns_BSResource_REntryCache_Clear_LipSynchAnim

// @f4 0x1401d9c70  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_LipSynchAnim {
// BSTObjectArena_ClearFront_LipSynchAnim: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotPool
{
    void BSTObjectArena_ClearFront_LipSynchAnim(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront_LipSynchAnim(bool abFreeMemory)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_LipSynchAnim

// @f4 0x1401d9e90  bsresource/bsresourceentrycache.h:770
namespace ns_BSResource_REntryCache_Create_LipSynchAnim {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* heap, int* state);
void* MemoryManager_Allocate(char* heap, size_t size, uint32_t alignment, bool flag);
void BSResource_EntryBase_ctor_BSResourceEntryDB(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* BSResource_REntryCache_Create_LipSynchAnim(void* owner, void* arID)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeapObject* object = static_cast<HeapObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(HeapObject), 0, false));
    if (object) {
        BSResource_EntryBase_ctor_BSResourceEntryDB(object, arID);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_Create_LipSynchAnim

// @f4 0x1401d9f20  bsresource/BSResourceEntryDB.h:1604
namespace ns_BSResource_EntryDB_LipSynchAnimDB_DBTraits_Demand {
void BSResource_EntryDBBase_Demand_LipSynchAnimDB_char_ID_LipSynchAnim(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void BSResource_EntryDB_LipSynchAnimDB_DBTraits_Demand(unsigned __int64 auiArg0, unsigned __int64 arNameID, unsigned __int64 arResult, unsigned char abCreateIfNotExist, unsigned __int64 aArgs)
{
	BSResource_EntryDBBase_Demand_LipSynchAnimDB_char_ID_LipSynchAnim(auiArg0 + 0x100, 0, arNameID, arResult, (unsigned char)abCreateIfNotExist, aArgs);
}
}   // namespace ns_BSResource_EntryDB_LipSynchAnimDB_DBTraits_Demand

// @f4 0x1401d9f50  bsresource/BSResourceEntryDB.h:914
namespace ns_BSResource_EntryDBBase_Demand_LipSynchAnimDB_char_ID_LipSynchAnim {
struct BSResource_EntryDBBase_Demand_LipSynchAnimDB_char_ID_LipSynchAnim_Owner
{
    char  pad00[0x80];
    void* table;
};

void* BSResource_REntryCache_Acquire_LipSynchAnim_LipSynchAnimDB(void* table, void* key, void* create);
void* BSResource_REntryCache_AcquireIfExist_LipSynchAnim(void* table, void* key);
void* BSResource_REntryCache_Acquire_lambda_a586cead(void* table, void* key, void* args);
void  BSResource_REntryCache_NoOpFunctor_LipSynchAnim();
void  BSResource_SDirectory2_GetReader(void** name);
bool  BSResource_SDirectory2_Exists(void* name, void* key);
void  BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* name);
void  BSResource_RHandleType_operator_assign_LipSynchAnim(void** slot, void* value);
int   BSResource_EntryDBBase_DemandEntry_LipSynchAnimDB(BSResource_EntryDBBase_Demand_LipSynchAnimDB_char_ID_LipSynchAnim_Owner* owner, void* context, void* entry, void** slot, void* extra, bool create);

// Finds (or creates) the entry for key, clears the slot if it already holds it,
// then hands the entry on to the next step.
int BSResource_EntryDBBase_Demand_LipSynchAnimDB_char_ID_LipSynchAnim(BSResource_EntryDBBase_Demand_LipSynchAnimDB_char_ID_LipSynchAnim_Owner* owner, void* apNameText, void* arNameID, void** arResult, bool abCreateIfNotExist, void* arUserArgs)
{
    void* entry;
    if (abCreateIfNotExist)
    {
        entry = BSResource_REntryCache_Acquire_LipSynchAnim_LipSynchAnimDB(&owner->table, arNameID, (void*)&BSResource_REntryCache_NoOpFunctor_LipSynchAnim);
    }
    else
    {
        entry = BSResource_REntryCache_AcquireIfExist_LipSynchAnim(&owner->table, arNameID);
        if (entry)
            goto found;
        void* name;
        BSResource_SDirectory2_GetReader(&name);
        if (BSResource_SDirectory2_Exists(name, arNameID))
        {
            void* args = &name;
            entry = BSResource_REntryCache_Acquire_lambda_a586cead(&owner->table, arNameID, &args);
        }
        BSResource_SDirectory2_HandlePolicy_ReleaseReader(name);
    }
    if (!entry)
        return BSResource::EC_NOT_EXIST;
found:
    if (*arResult == entry)
        BSResource_RHandleType_operator_assign_LipSynchAnim(arResult, 0);
    return BSResource_EntryDBBase_DemandEntry_LipSynchAnimDB(owner, apNameText, entry, arResult, arUserArgs, abCreateIfNotExist);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_LipSynchAnimDB_char_ID_LipSynchAnim

// @f4 0x1401da060  bsresource/BSResourceEntryDB.h:1078
void BSResource_EntryDBBase_Demand_LipSynchAnimDB_char_ID_LipSynchAnim(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void BSResource_EntryDBBase_Demand_LipSynchAnimDB_ID_LipSynchAnim_ArgsType(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4)
{
	BSResource_EntryDBBase_Demand_LipSynchAnimDB_char_ID_LipSynchAnim(auiArg0, 0, auiArg1, auiArg2, (unsigned char)auiArg3, auiArg4);
}

// @f4 0x1401da090  bsresource/BSResourceEntryDB.h:723
namespace ns_BSResource_EntryDBBase_DemandEntry_LipSynchAnimDB {
namespace bs_de {

struct BSFixedString {
    const char* data;
    BSFixedString();
    ~BSFixedString();
    const char* c_str() const;
};

struct StreamVtbl {
    void (*dtor)(void* self, uint32_t flags);
    uint64_t f08[14];
    bool (*GetName)(void* self, BSFixedString* out);
};

struct Stream {
    StreamVtbl* vtbl;
    uint32_t f08;
    volatile long refCount;
};

struct Entry {
    uint64_t f00[4];
    uint64_t f20;
};

struct StreamReader {
    uint64_t f00[5];
    StreamReader(Stream** s, bool flag);
    ~StreamReader();
    uint64_t Read();
};

} // namespace bs_de

extern "C" void BSFixedString_ctor(bs_de::BSFixedString* s);
extern "C" void BSFixedString_dtor(bs_de::BSFixedString* s);
extern "C" const char* BSFixedString_QString(const bs_de::BSFixedString* s);
extern "C" uint32_t BSResource_EntryDBBaseUtil_DemandEntryAction(void* self, const char* name, bs_de::Entry* entry, bs_de::Stream** outStream, uint32_t* outState, bool flag);
extern "C" void BSResource_RHandleType_operator_assign_LipSynchAnim(void* outHandle, bs_de::Entry* entry);
extern "C" void BSIStream_ctor_BSTSmartPointer(bs_de::StreamReader* r, bs_de::Stream** s, bool flag);
extern "C" uint64_t LipSynchAnim_LoadFromStream(bs_de::StreamReader* r);
extern "C" void BSIStream_dtor(bs_de::StreamReader* r);
extern "C" void BSResource_EntryDBBaseUtil_PostDemandEntryAction(bs_de::Entry* entry);

namespace bs_de {

inline BSFixedString::BSFixedString() { BSFixedString_ctor(this); }
inline BSFixedString::~BSFixedString() { BSFixedString_dtor(this); }
inline const char* BSFixedString::c_str() const { return BSFixedString_QString(this); }
inline StreamReader::StreamReader(Stream** s, bool flag) { BSIStream_ctor_BSTSmartPointer(this, s, flag); }
inline StreamReader::~StreamReader() { BSIStream_dtor(this); }
inline uint64_t StreamReader::Read() { return LipSynchAnim_LoadFromStream(this); }

inline void ReleaseStream(Stream* s) {
    if (s) {
        long cur = s->refCount;
        long prev;
        long next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = _InterlockedCompareExchange(&s->refCount, next, cur);
        } while (cur != prev);
        if ((next & 0xFFFFF000u) == 0) {
            s->vtbl->dtor(s, 1);
        }
    }
}

} // namespace bs_de

extern "C" uint32_t BSResource_EntryDBBase_DemandEntry_LipSynchAnimDB(void* self, const char* apNameText, bs_de::Entry* apEntry, void* arResult, void*, bool abSearchIfNoStream) {
    using namespace bs_de;
    Stream* pcurr = 0;
    uint32_t eaction = 0;
    uint32_t err = BSResource_EntryDBBaseUtil_DemandEntryAction(self, apNameText, apEntry, &pcurr, &eaction, abSearchIfNoStream);
    BSResource_RHandleType_operator_assign_LipSynchAnim(arResult, apEntry);
    if (eaction == 1) {
        BSFixedString streamName;
        if (!apNameText || !apNameText[0]) {
            if (pcurr->vtbl->GetName(pcurr, &streamName)) {
                apNameText = streamName.c_str();
            }
        }
        {
            StreamReader rdr(&pcurr, true);
            apEntry->f20 = rdr.Read();
        }
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(apEntry);
    }
    ReleaseStream(pcurr);
    return err;
}
}   // namespace ns_BSResource_EntryDBBase_DemandEntry_LipSynchAnimDB

// @f4 0x1401da1c0  bsresource/BSResourceEntryDB.h:1371
namespace ns_BSResource_EntryDB_LipSynchAnimDB_DBTraits_DoLoadIfSameOrBetter {
struct Object
{
    uint8_t unknown000[0x100];
    uint8_t unknown100;
};

void BSResource_EntryDBBase_PopIfSameOrBetter_LipSynchAnimDB(uint8_t* object, void* context, bool flag);

void BSResource_EntryDB_LipSynchAnimDB_DBTraits_DoLoadIfSameOrBetter(Object* object, void* aPriority)
{
    BSResource_EntryDBBase_PopIfSameOrBetter_LipSynchAnimDB(&object->unknown100, aPriority, true);
}
}   // namespace ns_BSResource_EntryDB_LipSynchAnimDB_DBTraits_DoLoadIfSameOrBetter

// @f4 0x1401da1d0  bsresource/BSResourceEntryDB.h:1369
namespace ns_BSResource_EntryDB_LipSynchAnimDB_DBTraits_DoMergeLoadsFromTo {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule_LipSynchAnim(void*);

void BSResource_EntryDB_LipSynchAnimDB_DBTraits_DoMergeLoadsFromTo(Object* apArg1)
{
    BSResource_Streamer_Reschedule_LipSynchAnim(&apArg1->m200);
}
}   // namespace ns_BSResource_EntryDB_LipSynchAnimDB_DBTraits_DoMergeLoadsFromTo

// @f4 0x1401da2d0  bsresource/BSResourceEntryDB.h:966
namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_LipSynchAnimDB {
void BSResource_EntryBucketQueue_Process_lambda_3e6bbc5c(void* owner, void* value);

void BSResource_EntryDBBase_FlushReleaseQueue_LipSynchAnimDB(void* owner)
{
    void* saved = owner;
    BSResource_EntryBucketQueue_Process_lambda_3e6bbc5c((char*)owner + 0x2600, &saved);
}
}   // namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_LipSynchAnimDB

// @f4 0x1401da2f0  bsresource/BSResourceEntryDB.h:1700
namespace ns_BSResource_EntryDB_LipSynchAnimDB_DBTraits_FlushReleases_bool {
extern "C" void BSResource_EntryBucketQueue_Process_lambda_3e6bbc5c(void* target, void** pptr);

struct Inner {
    uint8_t arr[0x2600];
    uint64_t target;
};

struct Obj {
    uint8_t pad00[0x100];
    Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange(Obj* self, bool abFullQueue) {
    if (abFullQueue) {
        Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x2; ++i) {
            BSResource_EntryBucketQueue_Process_lambda_3e6bbc5c(&p->target, &ptr);
        }
    } else {
        Inner* p = &self->inner;
        void* ptr = p->arr;
        BSResource_EntryBucketQueue_Process_lambda_3e6bbc5c(&p->target, &ptr);
    }
}
}   // namespace ns_BSResource_EntryDB_LipSynchAnimDB_DBTraits_FlushReleases_bool

// @f4 0x1401da370  bsresource/BSResourceEntryDB.h:1691
namespace ns_BSResource_EntryDB_LipSynchAnimDB_DBTraits_FlushReleases {
void BSResource_EntryBucketQueue_Process_lambda_3e6bbc5c(void* arg0, void* arg1);

void BSResource_EntryDB_LipSynchAnimDB_DBTraits_FlushReleases(void* base)
{
    char* p = (char*)base + 0x100;
    void* local = p;
    BSResource_EntryBucketQueue_Process_lambda_3e6bbc5c(p + 0x2600, &local);
}
}   // namespace ns_BSResource_EntryDB_LipSynchAnimDB_DBTraits_FlushReleases

// @f4 0x1401da3b0  bsresource/BSResourceEntryDB.h:795
namespace ns_BSResource_EntryDBBase_GetEntry_LipSynchAnimDB {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire_LipSynchAnim_LipSynchAnimDB(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor_LipSynchAnim();
extern void* BSResource_REntryCache_AcquireIfExist_LipSynchAnim(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(Handle* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire_lambda_a586cead(char* table, void* key, Handle** handle);
extern void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry_LipSynchAnimDB(Owner* owner, void* arNameID, void** output, bool abCreateIfNotExist)
{
    void* entry;
    if (abCreateIfNotExist) {
        entry = BSResource_REntryCache_Acquire_LipSynchAnim_LipSynchAnimDB(&owner->table, arNameID, BSResource_REntryCache_NoOpFunctor_LipSynchAnim);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist_LipSynchAnim(&owner->table, arNameID);
        if (!entry) {
            Handle handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.value, arNameID)) {
                Handle* createStream = &handle;
                entry = BSResource_REntryCache_Acquire_lambda_a586cead(&owner->table, arNameID, &createStream);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace ns_BSResource_EntryDBBase_GetEntry_LipSynchAnimDB

// @f4 0x1401da4b0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_LipSynchAnimDB {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_LipSynchAnimDB;
Singleton* BSResource_EntryDB_LipSynchAnimDB_DBTraits_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_LipSynchAnimDB()
{
    if (!BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB)
        BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB = BSResource_EntryDB_LipSynchAnimDB_DBTraits_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_LipSynchAnimDB);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_LipSynchAnimDB

// @f4 0x1401da4e0  bscore/bstsingleton.h:101
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_LipSynchAnimDB;
Singleton* BSResource_EntryDB_LipSynchAnimDB_DBTraits_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_LipSynchAnimDB()
{
    if (!BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB)
        BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB = BSResource_EntryDB_LipSynchAnimDB_DBTraits_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_LipSynchAnimDB);
}

// @f4 0x1401da510  bscore/bstintrusiverbtree.h:94
namespace ns_BSTIntrusiveRBTree_Insert_LipSynchAnim {
class LipSynchAnim;
namespace LipSynchAnimDB { struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};
}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            LipSynchAnim*,
            BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<LipSynchAnimDB::DBTraits> >,
    64> TraitsTarget;

extern "C" const TraitsTarget::StreamRequest BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim;

template <>
inline TraitsTarget::StreamRequestKey TraitsTarget::RBTNodeAccess::GetKey(const TraitsTarget::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree : public Access {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};


// src: PC_PDB_2019 0x1401da510
template <>
void BSTIntrusiveRBTree<
    TraitsTarget::StreamRequest,
    TraitsTarget::StreamRequestKey,
    TraitsTarget::RBTNodeAccess>::Insert(
    TraitsTarget::StreamRequest*& arpTreeRoot,
    TraitsTarget::StreamRequest* apInsertNode,
    TraitsTarget::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    TraitsTarget::StreamRequest* pparent;
    TraitsTarget::StreamRequest* pcurrent = arpTreeRoot;
    const TraitsTarget::StreamRequestKey& insertKey = TraitsTarget::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const TraitsTarget::StreamRequestKey& curKey = TraitsTarget::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        TraitsTarget::StreamRequest* cur = apInsertNode;
        TraitsTarget::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < TraitsTarget::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (TraitsTarget::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                TraitsTarget::StreamRequest* grandParent = TraitsTarget::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_LipSynchAnim

// @f4 0x1401da720  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_LipSynchAnimDB {
// BSResource::EntryDB<LipSynchAnimDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBLipSynchAnimDB_DBTraits {
public:
    virtual ~BSResource_EntryDBLipSynchAnimDB_DBTraits();
};

extern BSResource_EntryDBLipSynchAnimDB_DBTraits* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<LipSynchAnimDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBLipSynchAnimDB_DBTraitsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBLipSynchAnimDB_DBTraitsSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB_global) {
        BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB_global->~BSResource_EntryDBLipSynchAnimDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_LipSynchAnimDB

// @f4 0x1401da750  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_LipSynchAnimDB {
// BSResource::EntryDB<LipSynchAnimDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBLipSynchAnimDB_DBTraits {
public:
    virtual ~BSResource_EntryDBLipSynchAnimDB_DBTraits();
};

extern BSResource_EntryDBLipSynchAnimDB_DBTraits* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<LipSynchAnimDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<LipSynchAnimDB::DBTraits>>>>
struct BSResource_EntryDBLipSynchAnimDB_DBTraitsSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBLipSynchAnimDB_DBTraitsSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB_global) {
        BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB_global->~BSResource_EntryDBLipSynchAnimDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_LipSynchAnimDB

// @f4 0x1401da920  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_LipSynchAnim {
// Lock-free ring of 128 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing {
    void* slots[128];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer(LockFreePointerRing* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0x7f];
    ring->slots[reserved & 0x7f] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0x7f]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_LipSynchAnim

// @f4 0x1401da9d0  bsresource/bsresourceentrycache.h:69
namespace ns_BSResource_REntryCache_NoOpFunctor_LipSynchAnim {
// Does nothing (an empty override or callback).
void BSResource_REntryCache_NoOpFunctor_LipSynchAnim()
{
}
}   // namespace ns_BSResource_REntryCache_NoOpFunctor_LipSynchAnim

// @f4 0x1401da9e0  bscore/BSTObjectArena.h:66
void* BSTObjectArena_PageEnd_LipSynchAnim(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}

// @f4 0x1401da9f0  bscore/BSTObjectArena.h:68
// Object with an embedded member at 0x400.
struct LargeObject
{
    uint8_t headerData[0x400];
    uint8_t member[0x10];  // 0x400
};

// Address of the member at 0x400.
void* BSTObjectArena_PageEndT_LipSynchAnim(LargeObject* object)
{
    return object->member;
}

// @f4 0x1401daa00  bsresource/bsresourceentryqueue.h:71
namespace ns_BSResource_EntryQueue_Pop_LipSynchAnim {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool BSResource_EntryQueue_Pop_LipSynchAnim(LockedQueue* queue, QueueNode** arpEntry)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *arpEntry = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace ns_BSResource_EntryQueue_Pop_LipSynchAnim

// @f4 0x1401dac50  bsresource/BSResourceEntryDB.h:947
namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_LipSynchAnimDB {

struct Job;
struct JobQueue;
struct JobRunner
{
    JobQueue& Queue()
    {
        return *reinterpret_cast<JobQueue*>(reinterpret_cast<uint8_t*>(this) + 0x100);
    }
};

struct JobInfo
{
    uintptr_t token;
    FixedString name;
};

void BSFixedString_ctor(FixedString* name);
void BSFixedString_dtor(FixedString* name);
Job* BSResource_Streamer_PopRequestIfSameOrBetter_LipSynchAnim(JobQueue* queue, uint32_t priorityLimit, JobInfo* info);
bool BSResource_EntryDBBase_LoadEntryFromQueue_LipSynchAnimDB(JobRunner* runner, Job* job, JobInfo* info, bool waitForCompletion);

bool BSResource_EntryDBBase_PopIfSameOrBetter_LipSynchAnimDB(JobRunner* runner, uint32_t aPriority, bool abSkipIfBusy)
{
    JobInfo cargs;
    BSFixedString_ctor(&cargs.name);
    Job* job = BSResource_Streamer_PopRequestIfSameOrBetter_LipSynchAnim(&runner->Queue(), aPriority, &cargs);
    const bool found = job != 0;
    if (found && !BSResource_EntryDBBase_LoadEntryFromQueue_LipSynchAnimDB(runner, job, &cargs, abSkipIfBusy))
    {
        job = BSResource_Streamer_PopRequestIfSameOrBetter_LipSynchAnim(&runner->Queue(), aPriority, &cargs);
        if (job)
        {
            do
            {
                if (BSResource_EntryDBBase_LoadEntryFromQueue_LipSynchAnimDB(runner, job, &cargs, abSkipIfBusy))
                    break;
                job = BSResource_Streamer_PopRequestIfSameOrBetter_LipSynchAnim(&runner->Queue(), aPriority, &cargs);
            } while (job);
        }
    }
    BSFixedString_dtor(&cargs.name);
    return found;
}
}   // namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_LipSynchAnimDB

// @f4 0x1401daf10  bsresource/bsresourcestreamer.h:273
namespace ns_BSResource_Streamer_PruneHeadProcessed_LipSynchAnim {
// src: PC_PDB_2019 0x1401daf10

struct LipSynchEntry {
    uint8_t unk00[0x0c];
    uint32_t flags; // +0x0c
};

struct StreamRequest {
    uint8_t unk00[0x10];
    StreamRequest* left;   // +0x10
    StreamRequest* right;  // +0x18
    uint8_t unk20[0x08];
    uintptr_t parent;      // +0x28
    void** unk30;          // +0x30
    LipSynchEntry* pEntry; // +0x38
};

extern "C" void BSTIntrusiveRBTree_Remove_LipSynchAnim(StreamRequest* pReq);

struct LipSynchStreamer {
    uint8_t unk00[0x2490];
    StreamRequest* root;  // +0x2490
    void* unk2498;        // +0x2498
    uint32_t count;       // +0x24a0

    StreamRequest* PruneHeadProcessed(StreamRequest** ppOut);
};

StreamRequest* LipSynchStreamer::PruneHeadProcessed(StreamRequest** appDeadHead) {
    StreamRequest* cur = root;
    while (cur != nullptr) {
        if (cur->pEntry != nullptr) {
            uint32_t st = cur->pEntry->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u)
                break;
        }
        StreamRequest* c = cur;
        StreamRequest* next = nullptr;
        if (cur->right != nullptr) {
            next = cur->right;
            while (next->left != nullptr) {
                next = next->left;
            }
        } else {
            uintptr_t p = cur->parent & ~uintptr_t(1);
            while (p != 0 && next == nullptr) {
                StreamRequest* pNode = reinterpret_cast<StreamRequest*>(p);
                if (pNode->left == c) {
                    next = pNode;
                } else {
                    c = pNode;
                    p = pNode->parent & ~uintptr_t(1);
                }
            }
        }
        if (cur == root) {
            root = next;
        }
        BSTIntrusiveRBTree_Remove_LipSynchAnim(cur);
        *cur->unk30 = unk2498;
        cur->unk30 = nullptr;
        --count;
        cur->right = *appDeadHead;
        *appDeadHead = cur;
        cur = next;
    }
    return cur;
}
}   // namespace ns_BSResource_Streamer_PruneHeadProcessed_LipSynchAnim

// @f4 0x1401db4d0  bscore/bstintrusiverbtree.h:204
namespace ns_BSTIntrusiveRBTree_Remove_LipSynchAnim {
struct Node;
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_LipSynchAnim_LipSynchAnimDB_64_LeftRight(Node** root, Node** fixNode, Node** fixParent);
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_LipSynchAnim_LipSynchAnimDB_64_RightLeft(Node** root, Node** fixNode, Node** fixParent);

struct Node {
    uint8_t pad_0[0x10];
    Node* left;
    Node* right;
    Node** root;
    uintptr_t parentColor;
};

// Unlinks and rebalances a red-black tree node.
// src: reasoned name
void UnlinkRBNode(Node* z) {
    bool isBlack = (z->parentColor & 1) != 0;
    Node** rootPtr = z->root;
    Node* leftNode = z->left;
    Node* y = z;
    Node* fixNode;
    Node* pparent;
    Node* fn;
    Node* fp;
    Node* nRight;

    if (!leftNode) {
        fn = z->right;
        fixNode = fn;
    } else {
        nRight = z->right;
        if (!nRight) {
            fn = leftNode;
            fixNode = fn;
        } else {
            y = nRight;
            while (y->left) {
                y = y->left;
            }
            fn = y->right;
            fixNode = fn;
        }
    }

    if (y == z) {
        fp = (Node*)(z->parentColor & ~(uintptr_t)1);
        pparent = fp;
        if (fn) {
            fn->parentColor &= 1;
            fn->parentColor |= (uintptr_t)fp;
        }
        if (fp) {
            if (z == fp->left) {
                fp->left = fn;
            } else {
                fp->right = fn;
            }
        } else {
            *rootPtr = fn;
        }
    } else {
        leftNode->parentColor &= 1;
        leftNode->parentColor |= (uintptr_t)y;
        y->left = leftNode;
        if (nRight == y) {
            fp = y;
            pparent = fp;
        } else {
            fp = (Node*)(y->parentColor & ~(uintptr_t)1);
            pparent = fp;
            if (fn) {
                fn->parentColor &= 1;
                fn->parentColor |= (uintptr_t)fp;
            }
            fp->left = fn;
            y->right = nRight;
            nRight->parentColor &= 1;
            nRight->parentColor |= (uintptr_t)y;
        }
        Node* zParent = (Node*)(z->parentColor & ~(uintptr_t)1);
        if (zParent) {
            if (z == zParent->left) {
                zParent->left = y;
            } else {
                zParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->parentColor &= 1;
        y->parentColor |= (uintptr_t)zParent;
        bool yBlack = (y->parentColor & 1) != 0;
        if (isBlack) y->parentColor |= 1;
        else y->parentColor &= ~(uintptr_t)1;
        isBlack = yBlack;
    }

    if (isBlack) {
        bool stop = false;
        while (!stop) {
            if (fn == *rootPtr) break;
            if (fn && (fn->parentColor & 1) == 0) break;
            if ((fn == fp->left)
                ? BSTIntrusiveRBTree_RebalanceAfterRemove_LipSynchAnim_LipSynchAnimDB_64_LeftRight(rootPtr, &fixNode, &pparent)
                : BSTIntrusiveRBTree_RebalanceAfterRemove_LipSynchAnim_LipSynchAnimDB_64_RightLeft(rootPtr, &fixNode, &pparent)) {
                fn = fixNode;
                break;
            }
            fn = fixNode;
            fp = pparent;
        }
        if (fn) {
            fn->parentColor |= 1;
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Remove_LipSynchAnim

// @f4 0x1401db670  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_LipSynchAnim {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage_LipSynchAnim(List* list, bool abFreeMemory)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_LipSynchAnim

// @f4 0x1401db6f0  bsresource/bsresourceentrycache.h:881
namespace ns_BSResource_REntryCache_RemoveTombstones_LipSynchAnim {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor_LipSynchAnim(void* q);
extern "C" uint8_t BSResource_REntryCache_deadbeef_LipSynchAnim;

struct Entry {
    uint32_t hash;
};

struct BSTScatterTable {
    uint64_t f00;
    Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct Page {
    Entry* items[128];
    Page* next;
};

struct Iter {
    Entry** cur;
    Page* page;

    Iter(Entry** c, Page* p) : cur(c), page(p) {}
    bool operator!=(const Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct Alloc {
    uint64_t m_addr;
    Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct ChunkQueue {
    Alloc alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Entry** tailEnd;
    Entry** headPtr;
    uint32_t count;

    ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~ChunkQueue() {
        BSTObjectArena_dtor_LipSynchAnim(this);
    }

    Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    Entry** EndPtr() const {
        Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    Iter Begin() const {
        return (headPtr == tailEnd)
            ? Iter(EndPtr(), NULL)
            : Iter(head ? headPtr : NULL, head);
    }

    Iter End() const {
        return Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable::RehashClearTombstones() {
    if (count != 0) {
        ChunkQueue arena;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            Entry* const* slot = &buckets[i];
            Entry* e = *slot;
            if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_LipSynchAnim) {
                Entry** dst = arena.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        Iter it = arena.Begin();
        Iter end = arena.End();
        while (it != end) {
            Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace ns_BSResource_REntryCache_RemoveTombstones_LipSynchAnim

// @f4 0x1401db970  bsresource/BSResourceEntryDB.h:1429
namespace ns_BSResource_EntryDB_LipSynchAnimDB_DBTraits_Request {
struct Object
{
    uint8_t unknown000[0x100];
    uint8_t unknown100;
};

extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

uint32_t BSResource_EntryDBBase_Request_LipSynchAnimDB_char_ID_LipSynchAnim(uint8_t* object, int mode, uint64_t source, uint64_t context, uint8_t flags, uint32_t count, uint64_t value);

uint32_t BSResource_EntryDB_LipSynchAnimDB_DBTraits_Request(Object* object, uint64_t arNameID, uint64_t arResult, uint8_t abCreateIfNotExist, uint32_t aPriority, uint64_t aArgs)
{
    uint32_t result = BSResource_EntryDBBase_Request_LipSynchAnimDB_char_ID_LipSynchAnim(&object->unknown100, 0, arNameID, arResult, abCreateIfNotExist, aPriority, aArgs);
    if (result == 6)
    {
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    }
    return result;
}
}   // namespace ns_BSResource_EntryDB_LipSynchAnimDB_DBTraits_Request

// @f4 0x1401db9c0  bsresource/BSResourceEntryDB.h:877
namespace ns_BSResource_EntryDBBase_Request_LipSynchAnimDB_char_ID_LipSynchAnim {
// Finds (or makes) the node for a key in the table at +0x80, then hands it to BSResource_EntryDBBase_RequestEntry_LipSynchAnimDB.
struct Node;

struct Finder
{
	void BSResource_SDirectory2_GetReader();
	void* p;
};

struct FinderRef
{
	Finder* finder;
};

bool BSResource_SDirectory2_Exists(void* p, void* key);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* p);
void BSResource_REntryCache_NoOpFunctor_LipSynchAnim();

struct NodeSlot
{
	Node* node;
	void BSResource_RHandleType_operator_assign_LipSynchAnim(int arg);
};

struct Table
{
	Node* BSResource_REntryCache_Acquire_LipSynchAnim_LipSynchAnimDB(void* key, void (*fn)());
	Node* BSResource_REntryCache_AcquireIfExist_LipSynchAnim(void* key);
	Node* BSResource_REntryCache_Acquire_lambda_a586cead(void* key, FinderRef* ref);
};

struct Owner
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	Table table;

	int BSResource_EntryDBBase_RequestEntry_LipSynchAnimDB(void* a2, Node* node, NodeSlot* slot, int a6, void* a7);
	int BSResource_EntryDBBase_Request_LipSynchAnimDB_char_ID_LipSynchAnim(void* a2, void* key, NodeSlot* slot, bool create, int a6, void* a7);
};

int Owner::BSResource_EntryDBBase_Request_LipSynchAnimDB_char_ID_LipSynchAnim(void* apNameText, void* arNameID, NodeSlot* arResult, bool abCreateIfNotExist, int aPriority, void* arUserArgs)
{
	Node* node;
	if (abCreateIfNotExist)
	{
		node = table.BSResource_REntryCache_Acquire_LipSynchAnim_LipSynchAnimDB(arNameID, BSResource_REntryCache_NoOpFunctor_LipSynchAnim);
	}
	else
	{
		node = table.BSResource_REntryCache_AcquireIfExist_LipSynchAnim(arNameID);
		if (!node)
		{
			Finder finder;
			finder.BSResource_SDirectory2_GetReader();
			if (BSResource_SDirectory2_Exists(finder.p, arNameID))
			{
				FinderRef ref;
				ref.finder = &finder;
				node = table.BSResource_REntryCache_Acquire_lambda_a586cead(arNameID, &ref);
			}
			BSResource_SDirectory2_HandlePolicy_ReleaseReader(finder.p);
		}
	}
	if (!node)
		return BSResource::EC_NOT_EXIST;
	if (arResult->node == node)
		arResult->BSResource_RHandleType_operator_assign_LipSynchAnim(0);
	return BSResource_EntryDBBase_RequestEntry_LipSynchAnimDB(apNameText, node, arResult, aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_LipSynchAnimDB_char_ID_LipSynchAnim

// @f4 0x1401dbac0  bsresource/BSResourceEntryDB.h:1001
namespace ns_BSResource_EntryDBBase_Request_LipSynchAnimDB_ID_LipSynchAnim_ArgsType {
void BSResource_EntryDBBase_Request_LipSynchAnimDB_char_ID_LipSynchAnim(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned int, unsigned __int64);

void BSResource_EntryDBBase_Request_LipSynchAnimDB_ID_LipSynchAnim_ArgsType(unsigned __int64 auiArg0, unsigned __int64 arNameID, unsigned __int64 arResult, unsigned char abCreateIfNotExist, unsigned int aPriority, unsigned __int64 arUserArgs)
{
	BSResource_EntryDBBase_Request_LipSynchAnimDB_char_ID_LipSynchAnim(auiArg0, 0, arNameID, arResult, (unsigned char)abCreateIfNotExist, (unsigned int)aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_LipSynchAnimDB_ID_LipSynchAnim_ArgsType

// @f4 0x1401dbaf0  bsresource/bsresourcestreamer.h:460
namespace ns_BSResource_Streamer_Request_LipSynchAnim {
// Provider with a virtual query in slot 3.
struct StreamBase {
    virtual void slot_0();
    virtual void DoOpen();
    virtual void DoClose();
    virtual uint64_t Query();
};

// Holder of an optional provider at +0x10.
struct Binding {
    uint64_t m_memberPath_m_stringAndFlag;
    uint64_t m_memberClass;
    StreamBase* provider;
};

struct NameSource {
    uint64_t field_00;
    BSFixedString name;
};

struct Element {
    uint64_t field_00;
    BSFixedString name;
};

struct Entry {
    uint64_t key;
    uint64_t value;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    Binding* binding;
};

struct Table {
    uint64_t field_00;
};

struct Registry {
    uint8_t pad_0000[0x400];
    Entry entries[0x40];
    Table table;
    uint8_t pad_1408[0x1a00 - 0x1408];
    void* pool;
    uint8_t pad_1a08[0x2000 - 0x1a08];
    Element elements[0x48];
    uint32_t counter;
};

Entry* BSTLocklessQueue_PtrMultiProdCons_Next_LipSynchAnim(void* pool);
void BSTLocklessQueue_PtrMultiProdCons_Add_LipSynchAnim(Table* table, Entry* entry);
void BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString* source);

bool BSResource_Streamer_Request_LipSynchAnim(Registry* registry, Binding* apEntry, uint32_t aPriority, NameSource* arArgs)
{
    Entry* entry = BSTLocklessQueue_PtrMultiProdCons_Next_LipSynchAnim(&registry->pool);
    if (entry == nullptr) {
        return false;
    }
    Element* element = &registry->elements[static_cast<uint32_t>(entry - registry->entries)];
    if (element != nullptr) {
        BSFixedString_ctor_2(&element->name, &arArgs->name);
    }
    uint32_t serial = static_cast<uint32_t>(_InterlockedExchangeAdd(reinterpret_cast<long*>(&registry->counter), 1)) + 1;
    uint64_t result = apEntry->provider != nullptr ? apEntry->provider->Query() : 0;
    uint64_t key = (static_cast<uint64_t>(aPriority) << 32) | (result >> 32);
    uint64_t value = ((result & 0xffffffff) << 32) | serial;
    entry->binding = apEntry;
    entry->field_30 = 0;
    entry->key = key;
    entry->value = value;
    BSTLocklessQueue_PtrMultiProdCons_Add_LipSynchAnim(&registry->table, entry);
    return true;
}
}   // namespace ns_BSResource_Streamer_Request_LipSynchAnim

// @f4 0x1401dbbe0  bsresource/BSResourceEntryDB.h:696
uint32_t BSResource_EntryDBBaseUtil_RequestEntryAction(void* first, void* third, uint32_t* status, uint32_t flags);
void BSResource_RHandleType_operator_assign_LipSynchAnim(void* fourth, void* third);
uint32_t BSResource_EntryDBBase_QueueToStreamer_LipSynchAnimDB(void* first, void* second, void* third, uint32_t flags, void* extra);

// Evaluates the request; when the status reports 1 it forwards everything to the full handler, otherwise returns the first result.
uint32_t BSResource_EntryDBBase_RequestEntry_LipSynchAnimDB(void* first, void* second, void* third, void* fourth, uint32_t flags, void* extra)
{
    uint32_t status = 0;
    uint32_t result = BSResource_EntryDBBaseUtil_RequestEntryAction(first, third, &status, flags);
    BSResource_RHandleType_operator_assign_LipSynchAnim(fourth, third);
    if (status == 1) {
        return BSResource_EntryDBBase_QueueToStreamer_LipSynchAnimDB(first, second, third, flags, extra);
    }
    return result;
}

// @f4 0x1401dbc70  bsresource/bsresourcestreamer.h:478
namespace ns_BSResource_Streamer_Reschedule_LipSynchAnim {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace LipSynchStreaming {

enum { RequestCapacity = 64, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};
struct Streamer;
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim;
extern StreamRequest* BSTIntrusiveRBTree_Search_LipSynchAnim(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove_LipSynchAnim(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert_LipSynchAnim(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_LipSynchAnim(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList_LipSynchAnim(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][16];
    BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert_LipSynchAnim(&root, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = removed;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->slot = 0;
        --count;
        discard.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!slots[probe] || slots[probe] == removed) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &slots[slot];
        *item->slot = item;
        ++count;
    }
};

// src: RTTI and modding community. The LipSynchAnimDB entry database forwards its load-priority
// merge to this streamer.
void BSResource_Streamer_Reschedule_LipSynchAnim(Streamer* queue, unsigned aOld, unsigned aNew) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(aNew + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search_LipSynchAnim(queue->root, &queue->searchRequest);
        while (item && item->priority() <= aOld) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            BSTIntrusiveRBTree_Remove_LipSynchAnim(item);
            if (item->active()) {
                item->setPriority(aNew);
                item->right = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next_LipSynchAnim(&queue->incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > aNew && priority <= aOld) {
                    entry->setPriority(aNew);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList_LipSynchAnim(queue, &discard.head);
}

} // namespace LipSynchStreaming
}   // namespace ns_BSResource_Streamer_Reschedule_LipSynchAnim

// @f4 0x1401dc060  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_LipSynchAnim {
struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotQueue* queue, unsigned long long size);

void** BSTObjectArena_Reserve_LipSynchAnim(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_LipSynchAnim

// @f4 0x1401dc0f0  bsresource/bsresourcestreamer.h:325
namespace ns_BSResource_Streamer_ScheduleRequest_LipSynchAnim {
struct TreeKey
{
	uint64_t high;
	uint64_t low;
};

struct TreeNode
{
	TreeKey key;
	TreeNode* left;
	TreeNode* right;
	TreeNode* parent;
	uint64_t color;
};

// Shared sentinel node that stands in for null children.
extern TreeNode BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim;

void BSTIntrusiveRBTree_Insert_LipSynchAnim(TreeNode** root, TreeNode* node, TreeNode** inserted);

struct NodePtr
{
	TreeNode* node;

	NodePtr(TreeNode* n) : node(n) {}
};

inline bool KeyLess(const NodePtr& lhs, const NodePtr& rhs)
{
	bool sameHigh = lhs.node->key.high == rhs.node->key.high;
	bool lowLess = lhs.node->key.low < rhs.node->key.low;
	bool highLess = lhs.node->key.high < rhs.node->key.high;
	return (lowLess & sameHigh) | highLess;
}

inline NodePtr NilIfNull(TreeNode* n)
{
	return n ? NodePtr(n) : NodePtr(&BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim);
}

// Inserts a node into the owner's tree and keeps the cached smallest node current.
void BSResource_Streamer_ScheduleRequest_LipSynchAnim(char* owner, TreeNode* apReq)
{
	TreeNode** first = reinterpret_cast<TreeNode**>(owner + 0x2490);
	if (KeyLess(NilIfNull(apReq), NilIfNull(*first)))
		*first = apReq;
	TreeNode* inserted;
	BSTIntrusiveRBTree_Insert_LipSynchAnim(reinterpret_cast<TreeNode**>(owner + 0x2488), apReq, &inserted);
}
}   // namespace ns_BSResource_Streamer_ScheduleRequest_LipSynchAnim

// @f4 0x1401dc180  bsresource/bsresourcestreamer.h:311
namespace ns_BSResource_Streamer_ScheduleRequestList_LipSynchAnim {
struct TreeNode {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode* next;
};

struct NodePtr {
    TreeNode* p;
    NodePtr(TreeNode* x) : p(x) {}
    NodePtr(const NodePtr& o) : p(o.p) {}
};

extern TreeNode BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim;
extern "C" void BSTIntrusiveRBTree_Insert_LipSynchAnim(void* tree, TreeNode* node, TreeNode** outInserted);

struct Owner {
    uint8_t headerBlock[0x2488];
    void* treeRoot;
    TreeNode* minNode;
};

static inline bool KeyLess(const TreeNode* a, const TreeNode* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x2488)
void SpliceListToTree(Owner* owner, TreeNode** apHead) {
    TreeNode* node = *apHead;
    while (node != 0) {
        TreeNode* next = node->next;
        NodePtr curMin = owner->minNode ? NodePtr(owner->minNode) : NodePtr(&BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim);
        if (KeyLess(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode* inserted;
        BSTIntrusiveRBTree_Insert_LipSynchAnim(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ScheduleRequestList_LipSynchAnim

// @f4 0x1401dc240  bscore/bstintrusiverbtree.h:349
namespace ns_BSTIntrusiveRBTree_Search_LipSynchAnim {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search_LipSynchAnim(TreeNode* apTreeRoot, const TreeKey* const& arKey)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim);
    while (apTreeRoot) {
        const TreeKey& key = *arKey;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = apTreeRoot ? KeyRef(&apTreeRoot->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = apTreeRoot;
            best = ref;
        }
        if (key < *ref.key)
            apTreeRoot = apTreeRoot->left;
        else if (key > *ref.key)
            apTreeRoot = apTreeRoot->right;
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Search_LipSynchAnim

// @f4 0x1401dc370  bsresource/bsresourceentrycache.h:814
namespace ns_BSResource_REntryCache_Search_LipSynchAnim {
struct HashKey
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* m_flags;            // 00
    HashKey** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey** BSResource_REntryCache_Search_LipSynchAnim(HashTable* table, const HashKey* arID, HashKey* apTombstone)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey** result = 0;
    unsigned int index = arID->low & mask;
    do {
        HashKey** slot = &table->entries[index];
        HashKey* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == apTombstone) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(arID);
            bool sameExtra = entry->extra == arID->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace ns_BSResource_REntryCache_Search_LipSynchAnim

// @f4 0x1401dc5e0  bsresource/bsresourceentrycache.h:156
namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_LipSynchAnim {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct AtomicValue
{
    volatile uint32_t value;

    AtomicValue(uint32_t v) : value(v) {}
};

struct UpgradeLock
{
    uint32_t value;

    uint32_t CompareExchange(uint32_t newValue, uint32_t expected)
    {
        AtomicValue exchange(newValue);
        AtomicValue comparand(expected);
        return _InterlockedCompareExchange(reinterpret_cast<long*>(&value), exchange.value, comparand.value);
    }

    bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl_LipSynchAnim(uint32_t& spinCount);
};

bool UpgradeLock::BSResource_REntryCache_TryAcquireWriteOrResetCtrl_LipSynchAnim(uint32_t& arSleeper)
{
    bool acquired = CompareExchange(0x80000000, 1) == 1;
    if (!acquired)
    {
        _InterlockedDecrement(reinterpret_cast<long*>(&value));
        if (arSleeper < 10000)
        {
            ++arSleeper;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    else
        _mm_mfence();
    return acquired;
}
}   // namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_LipSynchAnim

// @f4 0x1401dc6a0  bsresource/bsresourcestreamer.h:352
namespace ns_BSResource_Streamer_UnscheduleRequest_LipSynchAnim {
class CachedObject;

class Container
{
public:
    void BSResource_Streamer_UnscheduleRequest_LipSynchAnim(CachedObject* object);

    uint8_t unknown000[0x2490];
    CachedObject* unknown2490;
};

CachedObject* BSTIntrusiveRBTree_Iterate_LipSynchAnim(CachedObject* object);
void BSTIntrusiveRBTree_Remove_LipSynchAnim(CachedObject* object);

void Container::BSResource_Streamer_UnscheduleRequest_LipSynchAnim(CachedObject* apReq)
{
    if (apReq == unknown2490)
        unknown2490 = BSTIntrusiveRBTree_Iterate_LipSynchAnim(apReq);
    BSTIntrusiveRBTree_Remove_LipSynchAnim(apReq);
}
}   // namespace ns_BSResource_Streamer_UnscheduleRequest_LipSynchAnim

// @f4 0x1401dc710  bsresource/BSResourceEntryDB.h:1377
class LipSynchAnimEntryDB
{
public:
    int BSResource_EntryDB_LipSynchAnimDB_DBTraits_UserFlush() const;
};

int LipSynchAnimEntryDB::BSResource_EntryDB_LipSynchAnimDB_DBTraits_UserFlush() const
{
    return 0;
}

// @f4 0x1429b27d0  shared/misc/LipSynchAnim.cpp:2066
namespace ns_init_LipSynchAnimDB_AudioInterface {
void atexit_LipSynchAnimDB_AudioInterface();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object LipSynchAnimDB_AudioInterface is statically initialised with the LipSynchAnimDB::LipAudioInterface vtable)
// Registers the exit-time destructor of that LipSynchAnimDB::LipAudioInterface object.
int RegisterExitDestructor_LipSynchAnimDB_LipAudioInterface()
{
    return atexit_atonexit(atexit_LipSynchAnimDB_AudioInterface);
}
}   // namespace ns_init_LipSynchAnimDB_AudioInterface

// @f4 0x1429b27e0  shared/misc/LipSynchAnim.cpp:383
namespace ns_init_LipSynchAnimDB_LipID {
extern unsigned char LipSynchAnimDB_LipID[];
extern void* LipFileExt;
void BSResource_ID_ctor_char_BSResourceID(void*, void*);

void init_LipSynchAnimDB_LipID()
{
    BSResource_ID_ctor_char_BSResourceID(LipSynchAnimDB_LipID, LipFileExt);
}
}   // namespace ns_init_LipSynchAnimDB_LipID

// @f4 0x1429b2800  shared/misc/LipSynchAnim.cpp:398
namespace ns_init_LipSynchAnimDB_LipVoiceID {
extern unsigned char LipSynchAnimDB_LipVoiceID[];
extern void* LipVoiceFileExt;
void BSResource_ID_ctor_char_BSResourceID(void*, void*);

void init_LipSynchAnimDB_LipVoiceID()
{
    BSResource_ID_ctor_char_BSResourceID(LipSynchAnimDB_LipVoiceID, LipVoiceFileExt);
}
}   // namespace ns_init_LipSynchAnimDB_LipVoiceID

// @f4 0x1429b2820  shared/misc/LipSynchAnim.cpp:384
extern unsigned char LipSynchAnimDB_WavID[];
extern void* WavFileExt;
void BSResource_ID_ctor_char_BSResourceID(void*, void*);

void init_LipSynchAnimDB_WavID()
{
    BSResource_ID_ctor_char_BSResourceID(LipSynchAnimDB_WavID, WavFileExt);
}

// @f4 0x1429b2840  shared/misc/LipSynchAnim.cpp:232
namespace ns_init_bEnableLipLookup {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bEnableLipLookup;   // INISetting "bEnableLipLookup"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bEnableLipLookup();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bEnableLipLookup": registers it with the INISettingCollection.
// src: STRING "bEnableLipLookup" (the key of the setting at bEnableLipLookup)
void InitINISetting_bEnableLipLookup()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bEnableLipLookup);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bEnableLipLookup);
}
}   // namespace ns_init_bEnableLipLookup

// @f4 0x1429b28a0  shared/misc/LipSynchAnim.cpp:220
namespace ns_init_fDialogueHeadPitchExaggeration {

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

extern Setting fDialogueHeadPitchExaggeration;
void DestroyINISetting_fDialogueHeadPitchExaggeration_Audio();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fDialogueHeadPitchExaggeration:Audio"
void InitINISetting_fDialogueHeadPitchExaggeration_Audio()
{
    INISettingCollection::Register(&fDialogueHeadPitchExaggeration, 2.0f);
    atexit_atonexit(DestroyINISetting_fDialogueHeadPitchExaggeration_Audio);
}
}   // namespace ns_init_fDialogueHeadPitchExaggeration

// @f4 0x1429b2980  shared/misc/LipSynchAnim.cpp:222
namespace ns_init_fDialogueHeadYawExaggeration {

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

extern Setting fDialogueHeadYawExaggeration;
void DestroyINISetting_fDialogueHeadYawExaggeration_Audio();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fDialogueHeadYawExaggeration:Audio"
void InitINISetting_fDialogueHeadYawExaggeration_Audio()
{
    INISettingCollection::Register(&fDialogueHeadYawExaggeration, 2.0f);
    atexit_atonexit(DestroyINISetting_fDialogueHeadYawExaggeration_Audio);
}
}   // namespace ns_init_fDialogueHeadYawExaggeration

// @f4 0x1429b29f0  shared/misc/LipSynchAnim.cpp:219
namespace ns_init_fDialogueLookingExaggeration {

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

extern Setting fDialogueLookingExaggeration;
void DestroyINISetting_fDialogueLookingExaggeration_Audio();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fDialogueLookingExaggeration:Audio"
void InitINISetting_fDialogueLookingExaggeration_Audio()
{
    INISettingCollection::Register(&fDialogueLookingExaggeration, 0.0f);
    atexit_atonexit(DestroyINISetting_fDialogueLookingExaggeration_Audio);
}
}   // namespace ns_init_fDialogueLookingExaggeration

// @f4 0x142b5acb0
namespace ns_atexit_LipSynchAnimDB_AudioInterface {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSExternalAudioIO_ExternalIOInterface_vftable;
extern void* LipSynchAnimDB_AudioInterface;

void atexit_LipSynchAnimDB_AudioInterface()
{
    LipSynchAnimDB_AudioInterface = &BSExternalAudioIO_ExternalIOInterface_vftable;
}
}   // namespace ns_atexit_LipSynchAnimDB_AudioInterface

// @f4 0x142b5acc0
namespace ns_atexit_bEnableLipLookup {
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

// The INI setting "bEnableLipLookup".
extern SettingT<INISettingCollection> bEnableLipLookup;

// Exit-time destructor of the INI setting "bEnableLipLookup".  src: STRING "bEnableLipLookup" (the setting's key)
void DestroyINISetting_bEnableLipLookup()
{
    bEnableLipLookup.~SettingT();
}
}   // namespace ns_atexit_bEnableLipLookup

// @f4 0x142b5ad00
namespace ns_atexit_fDialogueHeadPitchExaggeration {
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

// The INI setting "fDialogueHeadPitchExaggeration:Audio".
extern SettingT<INISettingCollection> fDialogueHeadPitchExaggeration;

// Exit-time destructor of the INI setting "fDialogueHeadPitchExaggeration:Audio".  src: STRING "fDialogueHeadPitchExaggeration:Audio" (the setting's key)
void DestroyINISetting_fDialogueHeadPitchExaggeration_Audio()
{
    fDialogueHeadPitchExaggeration.~SettingT();
}
}   // namespace ns_atexit_fDialogueHeadPitchExaggeration

// @f4 0x142b5ad40
namespace ns_atexit_fDialogueHeadRollExaggeration {

// One setting (value and name).
class Setting
{
public:
    virtual bool IsPrefSetting();

    void* value;       // 0x08
    const char* name;  // 0x10
};

void Setting_dtor(Setting* setting);
void SettingT_INISettingCollection_InitCollection();

// The collection a setting registers with.
class SettingCollection
{
public:
    virtual ~SettingCollection();
    virtual void AddSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

// The INI setting collection singleton.
extern SettingCollection* SettingT_INISettingCollection_pCollection;

// A setting that unregisters itself from its collection when destroyed (SettingT<Collection>).
template <class Collection>
class SettingT : public Setting
{
public:
    virtual ~SettingT();
};

// INI settings unregister from the INI collection.
template <>
inline SettingT<INISettingCollection>::~SettingT()
{
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->RemoveSetting(this);
    Setting_dtor(this);
}

extern SettingT<INISettingCollection> fDialogueHeadRollExaggeration;

// At-exit destructor of an INI setting.
void atexit_fDialogueHeadRollExaggeration()
{
    fDialogueHeadRollExaggeration.SettingT<INISettingCollection>::~SettingT();
}
}   // namespace ns_atexit_fDialogueHeadRollExaggeration

// @f4 0x142b5ad80
namespace ns_atexit_fDialogueHeadYawExaggeration {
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

// The INI setting "fDialogueHeadYawExaggeration:Audio".
extern SettingT<INISettingCollection> fDialogueHeadYawExaggeration;

// Exit-time destructor of the INI setting "fDialogueHeadYawExaggeration:Audio".  src: STRING "fDialogueHeadYawExaggeration:Audio" (the setting's key)
void DestroyINISetting_fDialogueHeadYawExaggeration_Audio()
{
    fDialogueHeadYawExaggeration.~SettingT();
}
}   // namespace ns_atexit_fDialogueHeadYawExaggeration

// @f4 0x142b5adc0
namespace ns_atexit_fDialogueLookingExaggeration {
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

// The INI setting "fDialogueLookingExaggeration:Audio".
extern SettingT<INISettingCollection> fDialogueLookingExaggeration;

// Exit-time destructor of the INI setting "fDialogueLookingExaggeration:Audio".  src: STRING "fDialogueLookingExaggeration:Audio" (the setting's key)
void DestroyINISetting_fDialogueLookingExaggeration_Audio()
{
    fDialogueLookingExaggeration.~SettingT();
}
}   // namespace ns_atexit_fDialogueLookingExaggeration
