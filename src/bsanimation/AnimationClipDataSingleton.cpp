// Functions of bsanimation/AnimationClipDataSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include <float.h>
#include "MemoryManager.h"
#include <stdlib.h>
#include "BSTEventSink.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <windows.h>
#include <string.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiObject.h"
#include <utility>
#include "BSSpinLock.h"
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "BSTEventSource.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <type_traits>
#include "shared/BSAnimationDBData.h"
#include "shared/BSFixedStringIBSTCreatorIProcedureEntry.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTScatterTableScrapAllocator.h"
#include "shared/BucketNode.h"
#include "shared/ChainTarget.h"
#include "shared/FixedStr.h"
#include "shared/HandleOwner.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashMapCtl.h"
#include "shared/HashNode.h"
#include "shared/HashTable.h"
#include "shared/KeyReference.h"
#include "shared/ManagedObject.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/PointerEntry.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/RefCountedBlock.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/SortList.h"
#include "shared/FixedString.h"
#include "NiPoint3.h"
#include "shared/NiQuaternion.h"
#include "shared/SubgraphIdentifier.h"
#include "BSTSingletonSDM.h"
#include "shared/TableEntry.h"
#include "shared/ContainerAllocator.h"
#include "shared/ArrayCount.h"
#include "shared/ScatterEntry.h"
#include "fields/SubgraphAndOffsetDBData.h"
#include "types/ScrapHeap.h"
#include "types/ClipGeneratorData.h"
#include "types/BoundAnimationData.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x14160e020  bsanimation/AnimationClipDataSingleton.cpp:92
// Returns the string "Meshes\\AnimTextData\\AnimationOffsets".  src: STRING "Meshes\\AnimTextData\\AnimationOffsets"
const char* GetMeshesAnimTextDataAnimationOffsetsPath()
{
    return "Meshes\\AnimTextData\\AnimationOffsets";
}

// @f4 0x14160e030  bsanimation/AnimationClipDataSingleton.cpp:99
// src: reasoned name

extern unsigned char PersistantSubgraphInfoAndOffsetDataFilenameSC[];

void* AnimationClipDataSingletonUtils_GetPersistantSubgraphInfoAndOffsetDataFilename()
{
    return PersistantSubgraphInfoAndOffsetDataFilenameSC;
}

// @f4 0x14160e040  bsanimation/AnimationClipDataSingleton.cpp:106
namespace ns_AnimationClipDataSingletonUtils_GetSubgraphClipDataDBDataName {
extern char SubgraphClipDataDBDataNameSC;

class BGSProcedureRangeExecState
{
public:
    const void* AnimationClipDataSingletonUtils_GetSubgraphClipDataDBDataName() const;
};

const void* BGSProcedureRangeExecState::AnimationClipDataSingletonUtils_GetSubgraphClipDataDBDataName() const
{
    return &SubgraphClipDataDBDataNameSC;
}
}   // namespace ns_AnimationClipDataSingletonUtils_GetSubgraphClipDataDBDataName

// @f4 0x14160e880  bsanimation/AnimationClipDataSingleton.cpp:283
namespace ns_AnimationClipDataSingleton_ProcessEvent_AnimationDataCleanupEvent {
class AnimationClipDataSingleton;

int AnimationClipDataSingleton_ProcessEvent(const AnimationClipDataSingleton*)
{
    return Continue;
}
}   // namespace ns_AnimationClipDataSingleton_ProcessEvent_AnimationDataCleanupEvent

// @f4 0x14160e890  bsanimation/AnimationClipDataSingleton.cpp:114
namespace ns_AnimationClipDataSingleton_AnimationClipData_GetEventTime {
// src: PC_PDB_2019 0x14160e890
// AnimationClipDataSingleton::AnimationClipData::GetEventTime
// Looks one animation event up in the clip's own event list and in the bound
// animation's list, and reports the earlier of the two times.

class BSStringPool
{
public:
	class Entry;
};

// One named event of an animation clip.
struct ClipEvent
{
	BSFixedString name;   // 0x0
	float time;           // 0x8
	bool bRelative;       // 0xc
};

class ClipGeneratorData
{
public:
	char m_prefix[0x10];
	unsigned char m_numEvents;   // 0x10
	ClipEvent m_events[1];       // 0x18
};

class BoundAnimationData
{
public:
	char m_prefix[0x30];
	float m_duration;              // 0x30
	unsigned char m_numEvents;     // 0x34
	ClipEvent m_events[1];         // 0x38
};

class AnimationClipDataSingleton
{
public:
	class AnimationClipData
	{
	public:
		bool GetEventTime(const BSFixedString& arEventC, float& aTime) const;

		const ClipGeneratorData* pClipData;   // 0x0
		const BoundAnimationData* pAnimData;  // 0x8
	};
};

bool AnimationClipDataSingleton::AnimationClipData::GetEventTime(const BSFixedString& arEventC, float& aTime) const
{
	float time = FLT_MAX;
	float otherTime = FLT_MAX;
	if (pClipData == 0 || pAnimData == 0)
	{
		return false;
	}
	const float duration = pAnimData->m_duration;
	bool found = false;
	const ClipEvent* pEvent = pClipData->m_events;
	const ClipEvent* pEnd = pEvent + pClipData->m_numEvents;
	while (pEvent != pEnd)
	{
		if (found)
		{
			break;
		}
		if (pEvent->name.pData == arEventC.pData)
		{
			time = pEvent->bRelative
				? duration - pEvent->time
				: pEvent->time;
			found = true;
		}
		++pEvent;
	}
	bool foundOther = false;
	const ClipEvent* pOther = pAnimData->m_events;
	const ClipEvent* pOtherEnd = pOther + pAnimData->m_numEvents;
	while (pOther != pOtherEnd)
	{
		if (foundOther)
		{
			break;
		}
		if (pOther->name.pData == arEventC.pData)
		{
			otherTime = pOther->time;
			foundOther = true;
		}
		++pOther;
	}
	if (found || foundOther)
	{
		if (time >= otherTime)
		{
			time = otherTime;
		}
		aTime = time;
	}
	if (found || foundOther)
	{
		return true;
	}
	return false;
}
}   // namespace ns_AnimationClipDataSingleton_AnimationClipData_GetEventTime

// @f4 0x14160e970  bsanimation/AnimationClipDataSingleton.cpp:295
namespace ns_AnimationClipDataSingleton_GetClipInformation {
class AnimationClipDataSingleton;
extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* AnimationClipDataSingleton_GetClipInformation_2(void*, void*, void*, void*, void*);
void* BSFixedString_ctor_char(void*, void*, void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void AnimationClipDataSingleton_GetClipInformation(void* apArg1, void* arIdentifierC, void* arClipNameC, void* arAnimClipData)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty, arClipNameC, arAnimClipData);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    AnimationClipDataSingleton_GetClipInformation_2(apArg1, arIdentifierC, arClipNameC, BSFixedString_QEmptyString_empty, arAnimClipData);
}
}   // namespace ns_AnimationClipDataSingleton_GetClipInformation

// @f4 0x14160ee10  bsanimation/AnimationClipDataSingleton.cpp:349
namespace ns_AnimationClipDataSingleton_QueueSubgraphAndOffsetData {
class AnimationClipDataSingleton;
// src: symbol map - a 260-character string buffer that may point at an external string instead.
class FixedStringBuffer260 {
public:
    FixedStringBuffer260() : external(NULL), length(0) {}
    const char* c_str() const { return external != NULL ? external : ""; }

    char buffer[0x108];     // 000
    const char* external;   // 108
    uint32_t length;        // 110
};

// src: symbol map
int FormatFixedString260(FixedStringBuffer260* out, const char* format, ...);
// Join a directory and a file name into a path.
void FilePathUtilities_Join(const char* directory, const char* fileName, FixedStringBuffer260* path);
// Load the file at the path into the output.
void BShkbHkxDB_QueuedHandles_AddRequest(void* output, const char* path, void* reserved, void* context);
// The context passed to the loader.
extern char SubgraphClipDataDBDataNameSC[];

// src: strings "%llu.txt" and "Meshes\\AnimTextData\\AnimationOffsets" - load the animation offsets file for an id.
void AnimationClipDataSingleton_QueueSubgraphAndOffsetData(AnimationClipDataSingleton* unused, const uint64_t* arIdentifierC, void* arQueuedHandles)
{
    FixedStringBuffer260 identifierFilename;
    FixedStringBuffer260 filePath;
    FormatFixedString260(&identifierFilename, "%llu.txt", *arIdentifierC);
    FilePathUtilities_Join("Meshes\\AnimTextData\\AnimationOffsets", identifierFilename.c_str(), &filePath);
    BShkbHkxDB_QueuedHandles_AddRequest(arQueuedHandles, filePath.c_str(), NULL, SubgraphClipDataDBDataNameSC);
}
}   // namespace ns_AnimationClipDataSingleton_QueueSubgraphAndOffsetData

// @f4 0x14160eec0  bsanimation/AnimationClipDataSingleton.cpp:362
struct Out {
    uint64_t data[2];
};
void AnimationClipDataSingleton_ReadSubgraphDataHelper(void* a, void* b, void* c, Out* out, bool e, bool f, bool g);

void AnimationClipDataSingleton_ReadSubgraphAndOffsetData(void* a, void* b, void* c, bool g)
{
    Out out;
    AnimationClipDataSingleton_ReadSubgraphDataHelper(a, b, c, &out, true, false, g);
}

// @f4 0x14160fc90  bsanimation/AnimationClipDataSingleton.cpp:716
namespace ns_AnimationClipDataSingleton_AddBoundAnimationDataHelper {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct BoundAnimationData {
    uint8_t unk00[0x28];
    uint64_t key;
    uint8_t unk30[5];
    bool bBindingsAddedToSingleton;
};

struct ObjectHandle {
    BoundAnimationData* object;
};

struct ObjectEntry {
    uint64_t key;
    void* value;
    ObjectEntry* next;
};

extern void* BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;
void AnimationClipDataSingleton_AddAnimationOffsetData(void* registry, const uint64_t* key, BoundAnimationData* object);
void BSTSmartPointer_operator_assign_AnimationClipDataSingleton_2(ObjectHandle* handle, void* value);

struct AnimationClipDataSingleton {
    bool AnimationClipDataSingleton_AddBoundAnimationDataHelper(ObjectHandle* handle);

    uint8_t unk00[0x54];
    uint32_t mAnimationOffsetData_uiSize;
    uint64_t unk58;
    ObjectEntry* mAnimationOffsetData_pTerminator;
    uint64_t unk68;
    ObjectEntry* mAnimationOffsetData_pTable;
};

// Hands an already tracked object's value to the handle (false); otherwise registers the object once (true).
bool AnimationClipDataSingleton::AnimationClipDataSingleton_AddBoundAnimationDataHelper(ObjectHandle* handle) {
    BoundAnimationData* object = handle->object;
    if (!object) {
        return false;
    }
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, object->key, 0);
    ObjectEntry* found = 0;
    if (mAnimationOffsetData_pTable) {
        ObjectEntry* entry = &mAnimationOffsetData_pTable[hash & (mAnimationOffsetData_uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == object->key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != mAnimationOffsetData_pTerminator);
        }
    }
    void* value = 0;
    bool result = found != 0;
    if (result) {
        value = found->value;
    }
    if (value) {
        BSTSmartPointer_operator_assign_AnimationClipDataSingleton_2(handle, value);
        return false;
    }
    BoundAnimationData* current = handle->object;
    if (!current) {
        return false;
    }
    if (!current->bBindingsAddedToSingleton) {
        if (BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton) {
            AnimationClipDataSingleton_AddAnimationOffsetData(BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton, &current->key, current);
        }
        current->bBindingsAddedToSingleton = true;
    }
    return true;
}
}   // namespace ns_AnimationClipDataSingleton_AddBoundAnimationDataHelper

// @f4 0x14160fd70  bsanimation/AnimationClipDataSingleton.cpp:741
namespace ns_AnimationClipDataSingleton_ReadClipGeneratorDataHelper {
struct _FILETIME;
class NiBinaryStream {
public:
  virtual ~NiBinaryStream();
  virtual bool Good() const;
};
class BSResourceNiBinaryStream : public NiBinaryStream {
public:
  unsigned GetLine(char *, unsigned, int);
};
namespace BSStringUtilities {
char *Rstrip(char *);
}
extern void BSFixedString_ctor(BSFixedString *);
extern void BSFixedString_dtor(BSFixedString *);
extern void SaveLoadBinaryHelpers_LoadFixedString(NiBinaryStream &, BSFixedString &);
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
struct LoadedGraphData;
struct ClipGeneratorData;
extern char BSTScatterTableKernel_deadbeef_ClipGeneratorData;
template <class T> struct ClipMap {
  struct Entry {
    BSFixedString key;
    T value;
    Entry *next;
  };
  struct Storage {
    unsigned policy, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    Entry *Find(Entry *entries, unsigned hash, const BSFixedString &key) const {
      Entry *found = 0;
      if (entries) {
        Entry *cursor = entries + (static_cast<size_t>(capacity - 1) & hash);
        if (cursor && cursor->next)
          do {
            if (cursor->key.pData == key.pData) {
              found = cursor;
              break;
            }
            cursor = cursor->next;
          } while (cursor && cursor != sentinel);
      }
      return found;
    }
    void Set(const BSFixedString &key, const T &value);
    bool Get(const BSFixedString &key, T &result) const {
      Entry *found = Find(entries, ClipMap<T>::Hash(key), key);
      bool valid = found != 0;
      if (valid)
        result = found->value;
      return valid;
    }
    Storage()
        : capacity(0), freeCount(0), lastFree(0),
          sentinel(reinterpret_cast<Entry *>(&BSTScatterTableKernel_deadbeef_ClipGeneratorData)), entries(0) {}
  };
  void *hashPolicy;
  Storage table;
  void Set(const BSFixedString &key, const T &value) { table.Set(key, value); }
  static unsigned Hash(const BSFixedString &key) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
    return hash;
  }
  bool Get(const BSFixedString &key, T &result) const {
    return table.Get(key, result);
  }
};
struct LoadedGraphData {
  ClipMap<const ClipGeneratorData *> mClipGenerators;
  ~LoadedGraphData();
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
};
typedef ClipMap<const LoadedGraphData *> GraphMap;
extern bool BSTScatterTableKernel_SetAt_BSFixedString_LoadedGraphData_NoOpPreviousValueFunctor(GraphMap::Storage *, GraphMap::Entry *, unsigned,
                          const BSFixedString &, const LoadedGraphData *const &,
                          NoOpPreviousValueFunctor &);
extern void BSTScatterTableBase_Rehash_LoadedGraphData(GraphMap::Storage *);
extern void ReadClipGeneratorDataIntoHashBinary(unsigned, BSResourceNiBinaryStream &,
                          ClipMap<const ClipGeneratorData *> &);
extern void ReadClipGeneratorDataIntoHashPlainText(unsigned, BSResourceNiBinaryStream &,
                          ClipMap<const ClipGeneratorData *> &);
template <>
inline void GraphMap::Storage::Set(const BSFixedString &key,
                                   const LoadedGraphData *const &value) {
  unsigned hash = GraphMap::Hash(key);
  NoOpPreviousValueFunctor handler;
  while (!BSTScatterTableKernel_SetAt_BSFixedString_LoadedGraphData_NoOpPreviousValueFunctor(this, entries, hash, key, value, handler))
    BSTScatterTableBase_Rehash_LoadedGraphData(this);
}
class AnimationClipDataSingleton {
  char eventSinks[24];
  GraphMap mClipGeneratorData;
  bool ReadClipGeneratorDataHelper(BSResourceNiBinaryStream &,
                                   const _FILETIME &, bool);
};
// src: PC_PDB_2019 0x14160fd70
bool AnimationClipDataSingleton::ReadClipGeneratorDataHelper(
    BSResourceNiBinaryStream &arFileToReadFrom, const _FILETIME &arSavedTime,
    bool abShouldStoreC) {
  bool success = !abShouldStoreC;
  LoadedGraphData *ploadGraphTemp = new LoadedGraphData;
  const LoadedGraphData *value = ploadGraphTemp;
  BSFixedString rootGraphFilepath;
  BSFixedString_ctor(&rootGraphFilepath);
  bool valid = arFileToReadFrom.Good();
  if (valid) {
    char line[1024];
    arFileToReadFrom.GetLine(line, sizeof(line), '\n');
    BSStringUtilities::Rstrip(line);
    unsigned version = atoi(line + 1);
    if (version >= 4)
      SaveLoadBinaryHelpers_LoadFixedString(arFileToReadFrom, rootGraphFilepath);
    if (version >= 3)
      ReadClipGeneratorDataIntoHashBinary(version, arFileToReadFrom, ploadGraphTemp->mClipGenerators);
    else
      ReadClipGeneratorDataIntoHashPlainText(version, arFileToReadFrom, ploadGraphTemp->mClipGenerators);
  }
  if (valid && abShouldStoreC) {
    const LoadedGraphData *previous;
    if (mClipGeneratorData.Get(rootGraphFilepath, previous))
      delete previous;
    mClipGeneratorData.Set(rootGraphFilepath, value);
    success = true;
  } else
    delete ploadGraphTemp;
  BSFixedString_dtor(&rootGraphFilepath);
  return success;
}
}   // namespace ns_AnimationClipDataSingleton_ReadClipGeneratorDataHelper

// @f4 0x141610030  bsanimation/AnimationClipDataSingleton.cpp:769
namespace ns_AnimationClipDataSingleton_AddAnimationOffsetData {
// src: PC_PDB_2019 0x141610030
// BSAnimation/AnimationClipDataSingleton.cpp

class BoundAnimationData;
class LoadedGraphData;
class SubgraphClipData;
class AnimationDataSetupEvent;
class AnimationDataCleanupEvent;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}


class BSWriteLocker
{
public:
    explicit BSWriteLocker(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    void Release()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// the hash is the CRC of the key's raw value (a pointer, an integer, or the pool entry of a fixed string)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase
{
    friend class BSTScatterTableKernel<Traits>;

public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;

private:
    void Rehash();
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    struct NoOpPreviousValueFunctor
    {
    };

    using BSTScatterTableBase<Traits>::Rehash;

    template <class PreviousValueFunctor>
    bool SetAt(typename Traits::entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& arKey,
               const typename Traits::value_type& arValue, PreviousValueFunctor& arPrevious);
};

struct BSTDefaultScatterTable;

typedef BSTScatterTableTraits<BSFixedString, BoundAnimationData*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BoundAnimationData*, BSTScatterTableDefaultKVStorage> >,
                              8> OffsetDataTraits;
typedef BSTScatterTableKernel<OffsetDataTraits> OffsetDataKernel;

// the table object sits at +8, after the two empty bases
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage
{
public:
    BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                 BSTScatterTableDefaultHashPolicy<Key>,
                                                 BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                 8> > mTable;
};


class AnimationClipDataSingleton : public BSTEventSink<AnimationDataSetupEvent>, public BSTEventSink<AnimationDataCleanupEvent>,
                                    public BSTSingletonSDM<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer>
{
private:
    void AddAnimationOffsetData(const BSFixedString& arAnimationFilepathC, BoundAnimationData& arBoundData);

    BSTHashMap<BSFixedString, const LoadedGraphData*, BSTDefaultScatterTable> mClipGeneratorData;   // 0x18
    BSTHashMap<BSFixedString, BoundAnimationData*, BSTDefaultScatterTable> mAnimationOffsetData;        // 0x48
    BSTHashMap<SubgraphIdentifier, SubgraphClipData*, BSTDefaultScatterTable> mSubgraphData;          // 0x78
    BSReadWriteLock ClipDataSingletonLock;                                                           // 0xa8
};

void AnimationClipDataSingleton::AddAnimationOffsetData(const BSFixedString& arAnimationFilepathC,
                                                        BoundAnimationData& arBoundData)
{
    BSWriteLocker locker(&ClipDataSingletonLock);
    OffsetDataKernel* pTable = &mAnimationOffsetData.mTable;
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, (unsigned __int64&)arAnimationFilepathC, 0);
    const unsigned int uiHash = uiCRC;
    OffsetDataKernel::NoOpPreviousValueFunctor previous;
    while (!pTable->SetAt(pTable->pEntries, uiHash, arAnimationFilepathC, &arBoundData, previous))
        pTable->Rehash();
    locker.Release();
}
}   // namespace ns_AnimationClipDataSingleton_AddAnimationOffsetData

// @f4 0x1416103b0  bsanimation/AnimationClipDataSingleton.cpp:824
namespace ns_ClipGeneratorData_GetClipGeneratorEvent {
// An interned string; the event names are compared by pool pointer.
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString {
public:
    const char* m_pString;   // +0x00

    bool operator==(const BSFixedString& aRhs) const { return m_pString == aRhs.m_pString; }
};

// One animation event.  src: reasoned layout (16-byte stride)
struct ClipEvent {
    BSFixedString m_name;    // +0x00
    float m_fTime;           // +0x08
    bool m_bFlag;            // +0x0c
    uint8_t m_pad00d[3];
};

// src: PC_PDB_2019 0x1416103b0 (ClipGeneratorData)
class ClipGeneratorData {
public:
    bool GetClipGeneratorEvent(const BSFixedString& arEventNameC, float aDurationC,
                               float& arOutTime) const;

    BSFixedString BoundAnimationName;   // +0x00
    float Speed;                        // +0x08
    float CropStartTime;                // +0x0c
    unsigned char EventCount;           // +0x10
    bool Mirrored;                      // +0x11
    bool Dynamic;                       // +0x12
    uint8_t m_pad013[5];
    ClipEvent m_events[1];              // +0x18
};

// Looks up the first event with the given name; writes its time (or the time
// remaining before it, when the flag is set) to arOutTime.
bool ClipGeneratorData::GetClipGeneratorEvent(const BSFixedString& arEventNameC,
                                              float aDurationC, float& arOutTime) const
{
    bool found = false;

    const ClipEvent* pEvent = m_events;
    const ClipEvent* pEnd = pEvent + EventCount;

    while (pEvent != pEnd)
    {
        if (found)
            break;

        if (pEvent->m_name == arEventNameC)
        {
            arOutTime = pEvent->m_bFlag ? aDurationC - pEvent->m_fTime : pEvent->m_fTime;
            found = true;
        }

        ++pEvent;
    }

    return found;
}
}   // namespace ns_ClipGeneratorData_GetClipGeneratorEvent

// @f4 0x141610550  bsanimation/AnimationClipDataSingleton.cpp:1311
namespace ns_BoundAnimationData_dtor {
// The object being destroyed.
struct BoundAnimationData
{
    unsigned char pad08[8];
    void* Translation_InterpolatorDataA;            // 0x08
    unsigned char pad10[8];
    void* Rotation_InterpolatorDataA;            // 0x18
    unsigned char pad20[8];
    void* AnimationFilepath;            // 0x28
    unsigned char pad30[5];
    uint8_t bBindingsAddedToSingleton;          // 0x35
};

extern "C" void* BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

extern "C" void AnimationClipDataSingleton_RemoveAnimationOffsetData(void* global, void* string, void* self);
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern "C" void BSFixedString_dtor(void* string);

// Releases the object's strings and tagged allocations.
extern "C" void BoundAnimationData_dtor(BoundAnimationData* self)
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton != 0 && self->bBindingsAddedToSingleton != 0)
        AnimationClipDataSingleton_RemoveAnimationOffsetData(BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton, &self->AnimationFilepath, self);

    BSFixedString_dtor(&self->AnimationFilepath);

    void* first = (void*)((uintptr_t)self->Rotation_InterpolatorDataA & ~(uintptr_t)1);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(first, false);

    void* second = (void*)((uintptr_t)self->Translation_InterpolatorDataA & ~(uintptr_t)1);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(second, false);
}
}   // namespace ns_BoundAnimationData_dtor

// @f4 0x141610600  bsanimation/AnimationClipDataSingleton.cpp:1320
namespace ns_BoundAnimationData_GetTranslationAtTime {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
__int64 BSLinearInterpolate(__int64, __int64, __int64, __int64);

static __forceinline void Help_1(unsigned int& v1001, __int64& a0, __int64& v1002, unsigned int& v1003, unsigned int& v1004)
{
    v1001 = (unsigned int)(*(unsigned char*)((char*)((__int64)(a0)) + 8));
    v1002 = (__int64)((__int64)(a0) + (__int64)8);
    v1003 = (unsigned char)(~(unsigned char)(v1001));
    v1004 = (unsigned int)(v1003 & (unsigned int)1);
}

void BoundAnimationData_GetTranslationAtTime(__int64 self, __int64 afDelta, __int64 arOut)
{
    unsigned int v1001;
    __int64 v1002;
    unsigned int v1003;
    unsigned int v1004;
    __int64 v1005;

    {
        Help_1(v1001, self, v1002, v1003, v1004);
        if ((unsigned int)*(int*)((char*)(v1002) + 8) > v1004) {
            {
                __int64 v_lh0;
                v1005 = (__int64)((__int64)&v_lh0);
            }
            BSLinearInterpolate((__int64)(v1002), (__int64)((__int64)(afDelta)), (__int64)((__int64)(arOut)), (__int64)(v1005));
            return;
        }
    }
    *(float*)((char*)((__int64)(arOut))) = NiPoint3_ZERO;
    *(float*)((char*)((__int64)(arOut)) + 4) = NiPoint3_ZERO_y;
    *(float*)((char*)((__int64)(arOut)) + 8) = NiPoint3_ZERO_z;
}
}   // namespace ns_BoundAnimationData_GetTranslationAtTime

// @f4 0x141610650  bsanimation/AnimationClipDataSingleton.cpp:1331
namespace ns_BoundAnimationData_GetRotationAtTime {
extern unsigned char NiQuaternion_IDENTITY[];
extern unsigned char NiQuaternion_IDENTITY_m_fX[];
extern unsigned char NiQuaternion_IDENTITY_m_fY[];
extern unsigned char NiQuaternion_IDENTITY_m_fZ[];
__int64 BSLinearInterpolate_NiQuaternion_SlerpCalculationPolicy(__int64, __int64, __int64, __int64);

static __forceinline void Help_1(unsigned int& v1001, __int64& a0, __int64& v1002, unsigned int& v1003, unsigned int& v1004)
{
    v1001 = (unsigned int)(*(unsigned char*)((char*)((__int64)(a0)) + 24));
    v1002 = (__int64)((__int64)(a0) + (__int64)24);
    v1003 = (unsigned char)(~(unsigned char)(v1001));
    v1004 = (unsigned int)(v1003 & (unsigned int)1);
}

int BoundAnimationData_GetRotationAtTime(__int64 self, __int64 afDelta, __int64 arOut)
{
    unsigned int v1001;
    __int64 v1002;
    unsigned int v1003;
    unsigned int v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned int v1007;
    unsigned int v1008;
    unsigned int v1009;

    {
      __int64 t6;
      Help_1(v1001, self, v1002, v1003, v1004);
      if ((unsigned int)*(int*)((char*)(v1002) + 8) > v1004) {
          {
            __int64 v_lh0;
            v1005 = (__int64)((__int64)&v_lh0);
          }
          t6 = (__int64)BSLinearInterpolate_NiQuaternion_SlerpCalculationPolicy((__int64)(v1002), (__int64)((__int64)(afDelta)), (__int64)((__int64)(arOut)), (__int64)(v1005));
          return (int)(t6);
      }
    }
    v1006 = (unsigned int)((int)(*(int*)NiQuaternion_IDENTITY));
    *(int*)((char*)((__int64)(arOut))) = (int)(v1006);
    v1007 = (unsigned int)((int)(*(int*)NiQuaternion_IDENTITY_m_fX));
    *(int*)((char*)((__int64)(arOut)) + 4) = (int)(v1007);
    v1008 = (unsigned int)((int)(*(int*)NiQuaternion_IDENTITY_m_fY));
    *(int*)((char*)((__int64)(arOut)) + 8) = (int)(v1008);
    v1009 = (unsigned int)((int)(*(int*)NiQuaternion_IDENTITY_m_fZ));
    *(int*)((char*)((__int64)(arOut)) + 12) = (int)(v1009);
    return (int)((int)(v1009));
}
}   // namespace ns_BoundAnimationData_GetRotationAtTime

// @f4 0x1416106a0  bsanimation/AnimationClipDataSingleton.cpp:872
namespace ns_BoundAnimationData_GetBoundAnimationEvent {
// Finds the first entry whose key matches and copies its value out.
// src: PDB 1.10.155

struct Entry
{
    unsigned long long key; // +0x00
    unsigned int value;     // +0x08
    unsigned int pad0c;     // +0x0c
};

struct Object
{
    unsigned char pad00[0x34]; // +0x00..+0x33
    unsigned char count;       // +0x34
    unsigned char pad35[3];    // +0x35..+0x37
    Entry entries[1]; // +0x38
};

bool BoundAnimationData_GetBoundAnimationEvent(Object* self, const unsigned long long* arEventNameC, unsigned int* arOutTime)
{
    bool found = false;
    Entry* p = self->entries;
    Entry* end = p + self->count;

    while (p != end && !found)
    {
        if (p->key == *arEventNameC)
        {
            *arOutTime = p->value;
            found = true;
        }
        ++p;
    }

    return found;
}
}   // namespace ns_BoundAnimationData_GetBoundAnimationEvent

// @f4 0x1416106f0  bsanimation/AnimationClipDataSingleton.cpp:885
namespace ns_BoundAnimationData_AttachToSingleton {
uint64_t AnimationClipDataSingleton_AddAnimationOffsetData(uint64_t, uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;

void BoundAnimationData_AttachToSingleton(BoundAnimationData* self)
{
    const uint8_t value1 = self->bBindingsAddedToSingleton;
    if (value1 != 0) {
        return;
    }
    const uint64_t value2 = BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;
    if (value2 == 0) {
        self->bBindingsAddedToSingleton = 1;
        return;
    }
    AnimationClipDataSingleton_AddAnimationOffsetData(value2, reinterpret_cast<uint64_t>(self) + 0x28, reinterpret_cast<uint64_t>(self));
    self->bBindingsAddedToSingleton = 1;
    return;
}
}   // namespace ns_BoundAnimationData_AttachToSingleton

// @f4 0x141610730  bsanimation/AnimationClipDataSingleton.cpp:1275
namespace ns_BSTInterpolatorData_NiPoint3_GetZeroItem {
extern char NiPoint3_ZERO;

class BGSProcedureRangeExecState
{
public:
    const void* BSTInterpolatorData_NiPoint3_GetZeroItem() const;
};

const void* BGSProcedureRangeExecState::BSTInterpolatorData_NiPoint3_GetZeroItem() const
{
    return &NiPoint3_ZERO;
}
}   // namespace ns_BSTInterpolatorData_NiPoint3_GetZeroItem

// @f4 0x141610740  bsanimation/AnimationClipDataSingleton.cpp:1280
namespace ns_BSTInterpolatorData_NiQuaternion_GetZeroItem {
extern char NiQuaternion_IDENTITY;

class BGSProcedureRangeExecState
{
public:
    const void* BSTInterpolatorData_NiQuaternion_GetZeroItem() const;
};

const void* BGSProcedureRangeExecState::BSTInterpolatorData_NiQuaternion_GetZeroItem() const
{
    return &NiQuaternion_IDENTITY;
}
}   // namespace ns_BSTInterpolatorData_NiQuaternion_GetZeroItem

// @f4 0x141610750  bsanimation/AnimationClipDataSingleton.cpp:1305
namespace ns_BoundAnimationData_ctor {
uint64_t BSTInterpolatorData_NiPoint3_ctor(uint64_t, uint64_t, uint8_t);
uint64_t BSTInterpolatorData_NiQuaternion_ctor(uint64_t, uint64_t, uint8_t);
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);
uint64_t AnimationClipDataSingleton_AddAnimationOffsetData(uint64_t, uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;

uint64_t BoundAnimationData_ctor(uint64_t self, uint64_t arAnimationFilepathC, float aDurationC, uint64_t arTranslationDataAC, uint64_t arRotationDataAC, uint8_t aEventCount, bool abShouldBoundAnimationsAddToSingletonC)
{
    *reinterpret_cast<uint32_t*>(self) = 0;
    BSTInterpolatorData_NiPoint3_ctor((self + 8), arTranslationDataAC, 1);
    BSTInterpolatorData_NiQuaternion_ctor(self + 0x18, arRotationDataAC, 1);
    BSFixedString_ctor_2(self + 0x28, arAnimationFilepathC);
    *reinterpret_cast<float*>(self + 0x30) = aDurationC;
    *reinterpret_cast<uint8_t*>(self + 0x34) = static_cast<uint8_t>(static_cast<uint32_t>(aEventCount));
    *reinterpret_cast<uint8_t*>(self + 0x35) = static_cast<uint8_t>(static_cast<uint32_t>(abShouldBoundAnimationsAddToSingletonC));
    const uint64_t value8 = BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;
    if (value8 == 0) {
        return self;
    }
    if (static_cast<uint8_t>(static_cast<uint32_t>(abShouldBoundAnimationsAddToSingletonC)) == 0) {
        return self;
    }
    AnimationClipDataSingleton_AddAnimationOffsetData(value8, arAnimationFilepathC, self);
    return self;
}
}   // namespace ns_BoundAnimationData_ctor

// @f4 0x1416107f0  bsanimation/AnimationClipDataSingleton.cpp:1052
namespace ns_ReadClipGeneratorDataIntoHash {
// src: PC_PDB_2019 0x1416107f0 (BSAnimation/AnimationClipDataSingleton.cpp)

class BSFixedString;
class ClipGeneratorDataHash;

class BSResourceNiBinaryStream
{
public:
    virtual ~BSResourceNiBinaryStream();
    virtual operator bool() const;
    unsigned int GetLine(char* apBuffer, unsigned int auiMaxBytes, int aiDelimiter);
};

namespace BSStringUtilities
{
    char* Rstrip(char* apString);
}

struct ScatterTable;
bool ScatterTableContains(ScatterTable* apTable, const unsigned __int64& arKey);

struct LoadedGraphDataHash
{
    void* pUnused;
    ScatterTable* Table() const { return (ScatterTable*)&table; }
    char table[1];
};

void SaveLoadBinaryHelpers_LoadFixedString(BSResourceNiBinaryStream& arStream, BSFixedString& arString);   // SaveLoadBinaryHelpers::LoadString
void ReadClipGeneratorDataIntoHashBinary(unsigned int auiVersion, BSResourceNiBinaryStream& arStream, ClipGeneratorDataHash& arData);   // ReadClipGeneratorDataIntoHashBinary
void ReadClipGeneratorDataIntoHashPlainText(unsigned int auiVersion, BSResourceNiBinaryStream& arStream, ClipGeneratorDataHash& arData);   // ReadClipGeneratorDataIntoHashPlainText

namespace
{
bool ReadClipGeneratorDataIntoHash(BSResourceNiBinaryStream& arGeneratorDataFile, BSFixedString& arBehaviorName, ClipGeneratorDataHash& arClipGeneratorData, const LoadedGraphDataHash* apDataToCheck)
{
    bool bResult = false;
    if (arGeneratorDataFile)
    {
    char readData[1024];
    arGeneratorDataFile.GetLine(readData, 1024, '\n');
    BSStringUtilities::Rstrip(readData);
    unsigned int uiVersion = atoi(readData + 1);
    if (uiVersion >= 4)
        SaveLoadBinaryHelpers_LoadFixedString(arGeneratorDataFile, arBehaviorName);
        if (!apDataToCheck || !ScatterTableContains(apDataToCheck->Table(), (const unsigned __int64&)arBehaviorName))
        {
            if (uiVersion >= 3)
                ReadClipGeneratorDataIntoHashBinary(uiVersion, arGeneratorDataFile, arClipGeneratorData);
            else
                ReadClipGeneratorDataIntoHashPlainText(uiVersion, arGeneratorDataFile, arClipGeneratorData);
            bResult = true;
        }
    }
    return bResult;
}
}
}   // namespace ns_ReadClipGeneratorDataIntoHash

// @f4 0x1416108d0  bsanimation/AnimationClipDataSingleton.cpp:1250
namespace ns_ReadBoundAnimationDataIntoArray {
// src: PDB 1.10.155 - only the vtable slots this function calls are modelled.
class BSResourceNiBinaryStream {
public:
    virtual ~BSResourceNiBinaryStream() {}
    virtual operator bool();
};

// src: PDB 1.10.155 - `anonymous namespace'::ReadBoundAnimDataPlainText
extern "C" void ReadBoundAnimDataPlainText(unsigned int aVersion, BSResourceNiBinaryStream* arAnimDataFile, void* arBoundAnimationDataA);

// src: PDB 1.10.155 - `anonymous namespace'::ReadBoundAnimDataBinary
extern "C" void ReadBoundAnimDataBinary(unsigned int aVersion, BSResourceNiBinaryStream* arAnimDataFile, void* arBoundAnimationDataA);

// src: PDB 1.10.155 - BSTArray<AnimBoundDataTemp,BSScrapArrayAllocator>::ForEach<lambda>
extern "C" int BSTArray_AnimBoundDataTemp_BSScrapArrayAllocator_ForEach_lambda_e9eb76da(void* arBoundAnimationDataA, void* pPredicate);

// src: PDB 1.10.155 - `anonymous namespace'::ReadBoundAnimationDataIntoArray
char ReadBoundAnimationDataIntoArray(BSResourceNiBinaryStream* arAnimDataFile, unsigned int aVersion, void* arBoundAnimationDataA)
{
    if (arAnimDataFile->operator bool()) {
        if (aVersion >= 3)
            ReadBoundAnimDataBinary(aVersion, arAnimDataFile, arBoundAnimationDataA);
        else
            ReadBoundAnimDataPlainText(aVersion, arAnimDataFile, arBoundAnimationDataA);
        if (aVersion <= 3) {
            auto predicate = [](void*) {};
            BSTArray_AnimBoundDataTemp_BSScrapArrayAllocator_ForEach_lambda_e9eb76da(arBoundAnimationDataA, &predicate);
        }
        return 1;
    }
    return 0;
}
}   // namespace ns_ReadBoundAnimationDataIntoArray

// @f4 0x141610970  bsanimation/AnimationClipDataSingleton.cpp:246
namespace ns_AnimationClipDataSingleton_lambda_725dab73_operator_call {
// src: reasoned names for the stream's state and close operation
namespace BSResource
{
class Stream
{
public:
    virtual ~Stream();
    virtual unsigned int DoOpen();
    virtual void DoClose();

    unsigned int fileSize;
    long flags;
};
}

// src: PC_PDB_2019 0x141b93840
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pointer;
};

typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> ResourceStreamPtr;

// src: reasoned names for binary stream members
class NiBinaryStream;
struct BinaryStreamOperations
{
    void (*destroy)(NiBinaryStream*);
    bool (*isValid)(const NiBinaryStream*);
};

class NiBinaryStream
{
public:
    const BinaryStreamOperations* operations;

    void* readFunction;
    void* writeFunction;
};

// src: PC_PDB_2019 0x141b93840
class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
    unsigned int GetLine(char* line, unsigned int capacity, int delimiter);

    ResourceStreamPtr resource;
    void* buffer;
    uint64_t position;
    uint64_t bufferPosition;
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString
{
public:
    const char* data;
};

// src: PC_PDB_2019 0x141616dd0
struct LoadedGraphData;

// src: reasoned names for the bucket chain and table storage
struct GraphEntry
{
    const char* key;
    const LoadedGraphData* value;
    GraphEntry* next;
};

extern GraphEntry BSTScatterTableKernel_deadbeef_ClipGeneratorData;

struct GraphTableKernel
{
    unsigned int tableState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    GraphEntry* endOfChain;
    void* allocator;
    GraphEntry* entries;

    GraphTableKernel() : capacity(0), freeCount(0), freeIndex(0), endOfChain(&BSTScatterTableKernel_deadbeef_ClipGeneratorData), entries(0)
    {
    }
};

struct GraphTable
{
    uint64_t allocatorState;
    GraphTableKernel kernel;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager*, unsigned int*);

static inline MemoryManager& GetGameHeap()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct LoadedGraphData
{
    GraphTable clips;

    ~LoadedGraphData();

    static void* operator new(size_t size)
    {
        return GetGameHeap().Allocate(size, 0, false);
    }

    static void operator delete(void* graph)
    {
        GetGameHeap().Deallocate(graph, false);
    }
};

// src: reasoned names for the captured graph data and timestamp
struct LoadedGraphDataHash
{
    const char* path;
    uint64_t timestamp;
    uint64_t loadState;
    GraphTable graphs;
};

class ReadClipGeneratorData
{
public:
    int operator()(const FILETIME& arFileID, const ResourceStreamPtr& arspStream) const;

    const FILETIME& cachedFileID;
    LoadedGraphDataHash& loadedGraphs;
};

void BSResourceNiBinaryStream_ctor_BSTSmartPointer(BSResourceNiBinaryStream&, const ResourceStreamPtr&, bool, bool);
void BSResourceNiBinaryStream_dtor(BSResourceNiBinaryStream&);
void BSFixedString_ctor(BSFixedString&);
void BSFixedString_dtor(BSFixedString&);
void SaveLoadBinaryHelpers_LoadFixedString(BSResourceNiBinaryStream&, BSFixedString&);
void ReadClipGeneratorDataIntoHashBinary(unsigned int, BSResourceNiBinaryStream&, LoadedGraphData&);
void ReadClipGeneratorDataIntoHashPlainText(unsigned int, BSResourceNiBinaryStream&, LoadedGraphData&);

bool BSTScatterTableKernel_SetAt_BSFixedString_LoadedGraphData_NoOpPreviousValueFunctor(GraphTableKernel*, GraphEntry*, unsigned int, const BSFixedString&,
                   const LoadedGraphData* const&, NoOpPreviousValueFunctor&);
void BSTScatterTableBase_Rehash_LoadedGraphData(GraphTableKernel*);

// src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
void GenerateCRC(unsigned int& result, uint64_t value, unsigned int seed);
}

// src: PC_PDB_2019 0x141b13c20
namespace BSStringUtilities
{
char* Rstrip(char* text);
}

// src: PC_PDB_2019 0x141610970 (<lambda_725dab737ecdd42544bc25696dabb612>::operator(); closure type modeled as ReadClipGeneratorData)
int ReadClipGeneratorData::operator()(const FILETIME& arFileID, const ResourceStreamPtr& arspStream) const
{
    // Q14: Read the two halves of the incoming identifier before combining them.
    const unsigned long incomingLow = arFileID.dwLowDateTime;
    const unsigned long incomingHigh = arFileID.dwHighDateTime;
    const FILETIME& cached = cachedFileID;
    const unsigned long cachedHigh = cached.dwHighDateTime;
    const uint64_t fileID = (static_cast<uint64_t>(incomingHigh) << 32) | incomingLow;
    const uint64_t cachedID = (static_cast<uint64_t>(cachedHigh) << 32) | cached.dwLowDateTime;
    if (fileID != cachedID)
    {
        BSResourceNiBinaryStream stream;
        BSResourceNiBinaryStream_ctor_BSTSmartPointer(stream, arspStream, true, true);
        BSFixedString generatorDataFile;
        BSFixedString_ctor(generatorDataFile);
        LoadedGraphData* graph = new LoadedGraphData;
        if (graph)
        {
            const LoadedGraphData* ploadGraphTemp = graph;
            GraphTable* table = &loadedGraphs.graphs;
            NiBinaryStream& input = stream;
            bool inserted = false;

            if (input.operations->isValid(&input))
            {
                char line[1024];
                stream.GetLine(line, sizeof(line), '\n');
                BSStringUtilities::Rstrip(line);
                const unsigned int version = static_cast<unsigned int>(atoi(line + 1));
                if (version >= 4)
                    SaveLoadBinaryHelpers_LoadFixedString(stream, generatorDataFile);

                unsigned int insertCRC;
                GraphEntry* found = 0;
                if (table)
                {
                    unsigned int hash;
                    BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(generatorDataFile.data), 0);
                    GraphEntry* entries = table->kernel.entries;
                    if (entries)
                    {
                        GraphEntry* entry = &entries[(table->kernel.capacity - 1) & hash];
                        if (entry && entry->next)
                        {
                            do
                            {
                                if (entry->key == generatorDataFile.data)
                                {
                                    found = entry;
                                    break;
                                }
                                entry = entry->next;
                            } while (entry && entry != table->kernel.endOfChain);
                        }
                    }
                }

                if (!found)
                {
                    if (version >= 3)
                        ReadClipGeneratorDataIntoHashBinary(version, stream, *graph);
                    else
                        ReadClipGeneratorDataIntoHashPlainText(version, stream, *graph);

                    GraphTableKernel& kernel = loadedGraphs.graphs.kernel;
                    BSCRC32::GenerateCRC(insertCRC, reinterpret_cast<uint64_t>(generatorDataFile.data), 0);
                    const unsigned int hash = insertCRC;
                    NoOpPreviousValueFunctor previousValue;
                    while (!BSTScatterTableKernel_SetAt_BSFixedString_LoadedGraphData_NoOpPreviousValueFunctor(&kernel, kernel.entries, hash, generatorDataFile, ploadGraphTemp, previousValue))
                        BSTScatterTableBase_Rehash_LoadedGraphData(&kernel);
                    inserted = true;
                }
            }

            if (!inserted)
            {
                graph->~LoadedGraphData();
                GetGameHeap().Deallocate(graph, false);
            }
        }
        BSFixedString_dtor(generatorDataFile);
        BSResourceNiBinaryStream_dtor(stream);
    }

    BSResource::Stream* resource = arspStream.pointer;
    long flags;
    do
    {
        flags = resource->flags;
    } while (_InterlockedCompareExchange(&resource->flags, flags & ~0xE, flags) != flags);
    resource->DoClose();
    return 1;
}
}   // namespace ns_AnimationClipDataSingleton_lambda_725dab73_operator_call

// @f4 0x141610c70  bsanimation/AnimationClipDataSingleton.cpp:906
namespace ns_SetupInfoInHash {
// (anonymous namespace)::SetupInfoInHash (0x141610c70): builds a clip generator's data and files it under the
// generator's name, freeing any data filed there before.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    __forceinline bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
__forceinline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

template <class Key, class Value>
class BSTScrapHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                        public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                           BSTScatterTableDefaultHashPolicy<Key>,
                                                                           BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                           8> >
{
};

template <class T1, class T2>
struct BSTTuple;

// A name owned by clip generator data; released through the engine's BSFixedString destructor.
class OwnedName : public BSFixedString
{
public:
    ~OwnedName() { BSFixedString_dtor(); }

    void BSFixedString_dtor();   // BSFixedString::~BSFixedString()
};

class ClipGeneratorData
{
public:
    static ClipGeneratorData* Create(const BSFixedString& arBoundAnimationName, const BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> >& arEventsMap,
                                     float afSpeedMult, float afStartCropTime, bool abMirrored, bool abDynamic);

    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    OwnedName kBoundAnimationName;  // 00
};

// src: PC_PDB_2019 0x141610c70
void SetupInfoInHash(const BSFixedString& arGeneratorNameC, const BSFixedString& arBoundAnimationNameC,
                     const BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> >& arEventsMapC, float aSpeedMultC, float aStartCropTimeC,
                     bool aMirrored, bool aDynamic, BSTHashMap<BSFixedString, const ClipGeneratorData*>& arClipGeneratorData)
{
    const BSFixedString* const& rpName = &arGeneratorNameC;
    const ClipGeneratorData* pclipGeneratorData = ClipGeneratorData::Create(arBoundAnimationNameC, arEventsMapC, aSpeedMultC, aStartCropTimeC, aMirrored, aDynamic);
    const ClipGeneratorData* pOld;
    if (arClipGeneratorData.GetValue(*rpName, pOld) && pOld)
        delete pOld;
    arClipGeneratorData.SetAt(*rpName, pclipGeneratorData);
}
}   // namespace ns_SetupInfoInHash

// @f4 0x1416127b0  bsanimation/AnimationClipDataSingleton.cpp:1260
namespace ns_AnimationClipDataSingleton_lambda_e9eb76da_operator_call {
extern "C" {
uint32_t ArrayPartitionRecursive_BSFixedString_FirstObjectSortingFunctor(void* array, void* functor, uint32_t begin, uint32_t end);
void ArrayQuickSortRecursive_BSFixedString_FirstObjectSortingFunctor(void* array, void* functor, uint32_t begin, uint32_t end);
}

struct SortArray {
    void* vtable;
    void* data;
    uint32_t num;
    uint32_t max;
    uint32_t size;
    unsigned char reserved[0x34];
};

struct SortOwner {
    unsigned char prefix[0x50];
    SortArray array;
};

uint32_t AnimationClipDataSingleton_lambda_e9eb76da_operator_call(void* context, SortOwner* owner)
{
    (void)context;
    SortArray* array = &owner->array;
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            char functor;
            uint32_t pivot = ArrayPartitionRecursive_BSFixedString_FirstObjectSortingFunctor(array, &functor, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_BSFixedString_FirstObjectSortingFunctor(array, &functor, 0, pivot - 1);
            if (pivot < array->size - 1)
                ArrayQuickSortRecursive_BSFixedString_FirstObjectSortingFunctor(array, &functor, pivot + 1, last);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_AnimationClipDataSingleton_lambda_e9eb76da_operator_call

// @f4 0x141612880  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AnimationClipDataSingleton_lambda_aa190929_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool AnimationClipDataSingleton_lambda_aa190929_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_AnimationClipDataSingleton_lambda_aa190929_operator_call

// @f4 0x141612910  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationClipDataSingleton_lambda_0a80c5f0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AnimationClipDataSingleton_lambda_0a80c5f0_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_AnimationClipDataSingleton_lambda_0a80c5f0_operator_call

// @f4 0x141612960  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationClipDataSingleton_lambda_0a80c5f0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AnimationClipDataSingleton_lambda_0a80c5f0_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_AnimationClipDataSingleton_lambda_0a80c5f0_helper_func_cdecl

// @f4 0x1416129c0  bsanimation/bslinearinterpolator.h:59
namespace ns_BSTInterpolatorData_NiPoint3_ctor {
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* initState, unsigned int* fence);
extern "C" void* MemoryManager_Allocate(void* manager, size_t size, unsigned int flags, bool clear);
extern "C" unsigned short BSUtilities_ConvertFloatToHalf(float value);

struct NiPoint3Data {
    float x;
    float y;
    float z;
    NiPoint3Data& operator=(const NiPoint3Data& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct AnimTupleData {
    float time;
    NiPoint3Data point;
};

struct AnimArrayData {
    char reserved0[8];
    AnimTupleData* pBuffer;
    char reserved1[8];
    unsigned int iSize;
};

struct InterpolatorData {
    uintptr_t InterpolatorDataA;
    unsigned int uiSize;
};

// BSTInterpolatorData<NiPoint3> constructor  // src: PDB 1.10.155
InterpolatorData* BSTInterpolatorData_NiPoint3_ctor(InterpolatorData* thisPtr, const AnimArrayData* arDataA, bool abZeroBased)
{
    unsigned int i = 0;
    thisPtr->InterpolatorDataA = 0;
    unsigned int count = arDataA->iSize;
    thisPtr->uiSize = count;
    if (count == 0)
        return thisPtr;

    size_t allocSize = (size_t)count * 14;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    char* buffer = (char*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, allocSize, 0, false);
    thisPtr->InterpolatorDataA = (uintptr_t)buffer;

    uintptr_t base = (uintptr_t)buffer & ~(uintptr_t)1;
    NiPoint3Data* points = (NiPoint3Data*)base;
    uint16_t* halfTimes = (uint16_t*)(base + (size_t)thisPtr->uiSize * 12);

    for (; i < thisPtr->uiSize; ++i) {
        halfTimes[i] = BSUtilities_ConvertFloatToHalf(arDataA->pBuffer[i].time);
        points[i] = arDataA->pBuffer[i].point;
    }

    if (abZeroBased) {
        if ((*(unsigned char*)&thisPtr->InterpolatorDataA & 1) == 0) {
            ++thisPtr->InterpolatorDataA;
            return thisPtr;
        }
        return thisPtr;
    }
    return thisPtr;
}
}   // namespace ns_BSTInterpolatorData_NiPoint3_ctor

// @f4 0x141612ae0  bsanimation/bslinearinterpolator.h:59
namespace ns_BSTInterpolatorData_NiQuaternion_ctor {
extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    void MemoryManager_UpdateInitState(char*, unsigned int*);
    unsigned short BSUtilities_ConvertFloatToHalf(float);
}

class NiQuaternion
{
public:
    float x, y, z, w;
};

template <class T, class A>
struct BSTTuple
{
    T fTime;
    A value;
};

class BSScrapArrayAllocator
{
public:
    char pad0[8];
    void* data;      // +0x08 -> element array
    char pad1[8];
};  // 0x18

// BSTArray<T, Alloc> is deliberately left undefined in BSTArray.h; define it
// here with the PDB layout: BSScrapArrayAllocator at +0, BSTArrayBase at +0x18.
template <class T, class Alloc>
class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

template <class T>
class BSTInterpolatorData
{
public:
    char* InterpolatorDataA;   // +0x00
    unsigned int uiSize;       // +0x08
    template <class Alloc>
    BSTInterpolatorData(BSTArray<BSTTuple<float,T>, Alloc> const& arDataA, bool abZeroBased);
};

// src: PC_PDB_2019 0x141612ae0
template <class T> template <class Alloc>
BSTInterpolatorData<T>::BSTInterpolatorData(BSTArray<BSTTuple<float,T>, Alloc> const& arDataA, bool abZeroBased)
{
    unsigned int i = 0;
    InterpolatorDataA = 0;
    unsigned int n = arDataA.size;
    uiSize = n;
    if (n == 0)
        return;

    size_t bytes = (size_t)n * 18;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    unsigned __int64 raw = (unsigned __int64)((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(bytes, 0, false);

    unsigned int count = uiSize;
    unsigned __int64 base = raw & ~1ull;
    InterpolatorDataA = (char*)raw;
    unsigned __int64 times = base + (unsigned __int64)count * 16;
    if (count != 0)
    {
        for (i = 0; i < uiSize; ++i)
        {
            ((unsigned short*)times)[i] = BSUtilities_ConvertFloatToHalf(((BSTTuple<float,T> const*)arDataA.data)[i].fTime);
            ((T*)base)[i] = ((BSTTuple<float,T> const*)arDataA.data)[i].value;
        }
    }
    if (abZeroBased)
    {
        if ((*(unsigned char*)&InterpolatorDataA & 1) == 0)
            ++*(unsigned __int64*)&InterpolatorDataA;
    }
}

template BSTInterpolatorData<NiQuaternion>::BSTInterpolatorData(BSTArray<BSTTuple<float, NiQuaternion>, BSScrapArrayAllocator> const&, bool);
}   // namespace ns_BSTInterpolatorData_NiQuaternion_ctor

// @f4 0x141612c00  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BSTTuple_float_BSFixedString {
// The engine's fixed string; only its copy constructor is needed here.
// src: modding community (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& rhs) throw();

    void* m_pData;  // 0x00
};

// The element stored in the array.  src: reasoned name
struct NamedValue
{
    NamedValue(float value, const BSFixedString& name) : m_fValue(value), m_kName(name) {}

    float m_fValue;           // 0x00
    BSFixedString m_kName;    // 0x08
};

// The scrap-backed allocator embedded in the array.  src: reasoned name
struct ScrapAllocator
{
    void* m_pHeap;        // 0x00
    void* m_pData;        // 0x08
    uint32_t m_uCapacity; // 0x10
};

// The array itself: allocator followed by the element count.  src: reasoned name
struct NamedValueArray
{
    ScrapAllocator m_kAllocator;  // 0x00
    BSTArrayBase m_kBase;         // 0x18
};

// The stack functor used for one insertion.  src: reasoned name
struct ScrapFunctor
{
    void* m_pVtable;               // 0x00
    ScrapAllocator* m_pAllocator;  // 0x08
};

extern "C" char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];  // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable
extern "C" char BSTArrayBase_IAllocatorFunctor_vftable[];  // BSTArrayBase::IAllocatorFunctor vtable

// src: reasoned name — appends a named value to the array.
uint32_t BSTArray_Add_BSTTuple_float_BSFixedString(NamedValueArray* self, float aP0, const BSFixedString* aP1)
{
    uint32_t capacity = self->m_kAllocator.m_uCapacity;

    ScrapFunctor functor;
    functor.m_pAllocator = &self->m_kAllocator;
    functor.m_pVtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

    float stored = aP0;
    uint32_t index = self->m_kBase.AddUninitialized(
        *(BSTArrayBase::IAllocatorFunctor*)&functor, capacity, sizeof(NamedValue));

    functor.m_pVtable = BSTArrayBase_IAllocatorFunctor_vftable;

    if (index != 0xffffffffu)
    {
        NamedValue* element = (NamedValue*)((char*)self->m_kAllocator.m_pData + index * sizeof(NamedValue));
        if (element)
            new (element) NamedValue(stored, *aP1);
    }

    return index;
}
}   // namespace ns_BSTArray_Add_BSTTuple_float_BSFixedString

// @f4 0x141612c90  bscore/BSTArray.inl:677
namespace ns_BSTArray_Add_AnimBoundDataTemp {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

struct StackObj40
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void* BSTArray_ConstructItems_AnimBoundDataTemp(void*, int, int, void*, float, void*, void*, void*);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

int BSTArray_Add_AnimBoundDataTemp(Object* apArg1, void* aP0, float aP1, void* aP2, void* aP3, void* aP4)
{
    StackObj40 tmp;
    int value = apArg1->m10;
    tmp.m8 = apArg1;
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    int result = BSTArrayBase_AddUninitialized(&apArg1->m18, &tmp, value, 0x70);
    if (result != -1)
    {
        BSTArray_ConstructItems_AnimBoundDataTemp(apArg1, result, 1, aP0, aP1, aP2, aP3, aP4);
    }
    return result;
}
}   // namespace ns_BSTArray_Add_AnimBoundDataTemp

// @f4 0x141612d40  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_AnimBoundDataTemp_BSScrapArrayAllocator {
struct Anonymous_namespace_AnimBoundDataTemp;  // `anonymous_namespace'::AnimBoundDataTemp
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<`anonymous_namespace'::AnimBoundDataTemp, BSScrapArrayAllocator>
struct Anonymous_namespace_AnimBoundDataTempArrayScrap : BSScrapArrayAllocator, BSTArrayBase {

};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(Anonymous_namespace_AnimBoundDataTempArrayScrap& arArray, uint32_t auiNumToAdd)
{
    uint32_t needed = arArray.size + auiNumToAdd;
    if (needed > arArray.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&arArray);
        BSTArrayBase_SetAllocSize(arArray, allocator, arArray.capacity, needed, 112  /* sizeof(`anonymous_namespace'::AnimBoundDataTemp) */);
    }
}
}   // namespace ns_AllocateSufficient_AnimBoundDataTemp_BSScrapArrayAllocator

// @f4 0x141612ed0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_BSFixedString_FirstObjectSortingFunctor {
struct SortArray
{
    char pad00[0x18];
    uint32_t size;              // 0x18
};

uint32_t ArrayPartitionRecursive_BSFixedString_FirstObjectSortingFunctor(SortArray* array, void* compare, uint32_t low, uint32_t high);

// Quicksort of [low, high]: partitions with ArrayPartitionRecursive_BSFixedString_FirstObjectSortingFunctor, recurses on the left part and loops on the right.
void ArrayQuickSortRecursive_BSFixedString_FirstObjectSortingFunctor(SortArray* arArray, void* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    while (aiLowIndex < aiHighIndex)
    {
        uint32_t pivot = ArrayPartitionRecursive_BSFixedString_FirstObjectSortingFunctor(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (pivot)
            ArrayQuickSortRecursive_BSFixedString_FirstObjectSortingFunctor(arArray, arFunctor, aiLowIndex, pivot - 1);
        if (pivot >= arArray->size - 1)
            break;
        aiLowIndex = pivot + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BSFixedString_FirstObjectSortingFunctor

// @f4 0x141612f60  bsanimation/bslinearinterpolator.h:164
namespace ns_BSLinearInterpolate {
struct NiPoint3 {
    float x, y, z;
    NiPoint3 &operator=(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    void scale(float n) {
        x *= n;
        y *= n;
        z *= n;
    }
    NiPoint3 operator*(float n) const {
        NiPoint3 result = {x * n, y * n, z * n};
        return result;
    }
    void add(const NiPoint3 &p) {
        x += p.x;
        y += p.y;
        z += p.z;
    }
};
extern float BSUtilities_ConvertHalfToFloat(unsigned short value);
extern const NiPoint3 NiPoint3_ZERO;
struct PointTrack {
    uintptr_t taggedPoints;
    unsigned count;
    bool startsAtZero() const { return (taggedPoints & 1) != 0; }
    bool valid() const { return count > static_cast<unsigned>(!startsAtZero()); }
    const NiPoint3 *points() const {
        return reinterpret_cast<const NiPoint3 *>(taggedPoints & ~uintptr_t(1));
    }
    const unsigned short *times() const {
        return reinterpret_cast<const unsigned short *>(points() + count);
    }
    float lastTime() const { return count ? BSUtilities_ConvertHalfToFloat(times()[count - 1]) : 0.0f; }
    float timeAt(unsigned i) const { return count ? BSUtilities_ConvertHalfToFloat(times()[i]) : 0.0f; }
    const NiPoint3 &point(unsigned i) const { return valid() ? points()[i] : NiPoint3_ZERO; }
};
struct PointInterpolator {
    void operator()(NiPoint3 &result, const NiPoint3 &left, const NiPoint3 &right, float t) const {
        result = left;
        result.scale(1.0f - t);
        result.add(right * t);
    }
};
void BSLinearInterpolate(const PointTrack *arData, float afTime, NiPoint3 &arOutData,
                   const PointInterpolator &arFunctor) {
    if (!arData->valid())
        return;
    const unsigned short *times = arData->times();
    bool zeroStart = arData->startsAtZero();
    float low = !zeroStart ? arData->timeAt(0) : 0.0f;
    float high = arData->lastTime();
    afTime = afTime > high ? high : (afTime >= low ? afTime : low);
    bool found = false;
    unsigned index = 0;
    float end = 0;
    while (!found) {
        if (index >= arData->count)
            break;
        end = BSUtilities_ConvertHalfToFloat(times[index]);
        found = end >= afTime;
        ++index;
    }
    if (found) {
        if (--index == 0 && !zeroStart) {
            arOutData = arData->point(0);
        } else {
            float fraction = 1.0f;
            float start = index ? BSUtilities_ConvertHalfToFloat(times[index - 1]) : 0.0f;
            float interval = end - start;
            if (interval > FLT_EPSILON)
                fraction = (afTime - start) / interval;
            const NiPoint3 *points = arData->points();
            arFunctor(arOutData, index == 0 ? NiPoint3_ZERO : points[index - 1], points[index],
                        fraction);
        }
    } else {
        arOutData = arData->point(arData->count - 1);
    }
}
}   // namespace ns_BSLinearInterpolate

// @f4 0x1416131d0  bsanimation/bslinearinterpolator.h:164
namespace ns_BSLinearInterpolate_NiQuaternion_SlerpCalculationPolicy {
class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
    void Slerp(float, const NiQuaternion&, const NiQuaternion&);
};

extern NiQuaternion NiQuaternion_IDENTITY;
extern float real_3f800000;
extern float real_34000000;

extern "C" float BSUtilities_ConvertHalfToFloat(unsigned short);

template<class T>
class BSTInterpolatorData
{
public:
    uintptr_t InterpolatorDataA;
    unsigned int uiSize;
};

struct SlerpCalculationPolicy
{
};

// src: PC_PDB_2019 0x1416131d0
void BSLinearInterpolate(const BSTInterpolatorData<NiQuaternion>& arData, float afTime, NiQuaternion& arOutData, const SlerpCalculationPolicy& arFunctor)
{
    unsigned char flag = *(const unsigned char*)&arData;
    unsigned int count = arData.uiSize;
    float time = afTime;
    unsigned char invFlag = (unsigned char)~flag;
    unsigned int extra = (unsigned int)(invFlag & 1);
    if (count <= extra)
        return;

    uintptr_t base = arData.InterpolatorDataA & ~uintptr_t(1);
    uintptr_t timeBase = base + ((uint64_t)count << 4);
    float first;
    if (!(flag & 1) && count)
        first = BSUtilities_ConvertHalfToFloat(*(const unsigned short*)timeBase);
    else
        first = 0.0f;

    float last;
    if (arData.uiSize)
    {
        uintptr_t lastBase = (arData.InterpolatorDataA & ~uintptr_t(1)) + ((uint64_t)arData.uiSize << 4);
        last = BSUtilities_ConvertHalfToFloat(*(const unsigned short*)(lastBase + (uint64_t)(arData.uiSize - 1) * 2));
    }
    else
        last = 0.0f;

    if (time > last)
        time = last;
    else if (!(time >= first))
        time = first;

    bool found = false;
    unsigned int index = 0;
    float endTime = 0.0f;
search_loop:
    if (index >= arData.uiSize)
        goto search_done;
    endTime = BSUtilities_ConvertHalfToFloat(*(const unsigned short*)(timeBase + (uint64_t)index * 2));
    found = endTime >= time;
    ++index;
    if (!found)
        goto search_loop;
search_done:

    if (found)
    {
        --index;
        if (index == 0 && !(flag & 1))
        {
            const NiQuaternion* source;
            unsigned char localFlag = *(const unsigned char*)&arData;
            unsigned char invertedFlag = (unsigned char)~localFlag;
            unsigned int required = (unsigned int)(invertedFlag & 1);
            if (arData.uiSize > required)
                source = (const NiQuaternion*)(arData.InterpolatorDataA & ~uintptr_t(1));
            else
                source = &NiQuaternion_IDENTITY;
            arOutData.m_fW = source->m_fW;
            arOutData.m_fX = source->m_fX;
            arOutData.m_fY = source->m_fY;
            arOutData.m_fZ = source->m_fZ;
        }
        else
        {
            float fraction = real_3f800000;
            float startTime = 0.0f;
            if (index)
                startTime = BSUtilities_ConvertHalfToFloat(*(const unsigned short*)(timeBase + (uint64_t)(index - 1) * 2));
            float delta = endTime - startTime;
            if (delta > real_34000000)
                fraction = (time - startTime) / delta;

            uintptr_t localBase = arData.InterpolatorDataA & ~uintptr_t(1);
            const NiQuaternion* from;
            if (index == 0)
                from = &NiQuaternion_IDENTITY;
            else
                from = (const NiQuaternion*)localBase + (index - 1);
            const NiQuaternion* to = (const NiQuaternion*)localBase + index;
            arOutData.Slerp(fraction, *from, *to);
        }

    }
    else
    {
        const NiQuaternion* source;
        unsigned char localFlag = *(const unsigned char*)&arData;
        unsigned char invertedFlag = (unsigned char)~localFlag;
        unsigned int required = (unsigned int)(invertedFlag & 1);
        if (arData.uiSize > required)
        {
            unsigned int lastIndex = arData.uiSize - 1;
            source = (const NiQuaternion*)(arData.InterpolatorDataA & ~uintptr_t(1)) + lastIndex;
        }
        else
            source = &NiQuaternion_IDENTITY;
        arOutData.m_fW = source->m_fW;
        arOutData.m_fX = source->m_fX;
        arOutData.m_fY = source->m_fY;
        arOutData.m_fZ = source->m_fZ;

    }

}
}   // namespace ns_BSLinearInterpolate_NiQuaternion_SlerpCalculationPolicy

// @f4 0x1416134a0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BoundAnimationData {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (dtor name)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const BSFixedString* arKey, uint64_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    **arFunctor = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BoundAnimationData

// @f4 0x1416135f0  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_float_BSFixedString {
struct StringPoolEntry;


FixedString* BSFixedString_ctor_2(FixedString* destination, const FixedString& source);

struct NamedWeight
{
    float weight;
    FixedString name;
};

struct NamedWeightArray
{
    const void* allocator;
    NamedWeight* entries;
};

void BSTArray_ConstructItems_BSTTuple_float(NamedWeightArray* array, uint32_t aiStartIndex, uint32_t aiCount,
                   float aP0, const FixedString& aP1)
{
    NamedWeight* current = array->entries + aiStartIndex;
    if (aiCount)
    {
        size_t remaining = aiCount;
        do
        {
            if (current)
            {
                current->weight = aP0;
                BSFixedString_ctor_2(&current->name, aP1);
            }
            ++current;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_ConstructItems_float_BSFixedString

// @f4 0x141613930  bscore/BSTArray.h:700
namespace ns_BSTArray_AnimBoundDataTemp_BSScrapArrayAllocator_ForEach_lambda_e9eb76da {
struct SortedEntryCompare {};

struct SortedEntryList;

uint32_t ArrayPartitionRecursive_BSFixedString_FirstObjectSortingFunctor(SortedEntryList* list, SortedEntryCompare& compare, uint32_t lo, uint32_t hi);  // partition
void ArrayQuickSortRecursive_BSFixedString_FirstObjectSortingFunctor(SortedEntryList* list, SortedEntryCompare& compare, uint32_t lo, uint32_t hi);      // quicksort

// A list with an 8-byte header and a BSTArray of entries, kept sorted in place.
struct SortedEntryList {
    void* header;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;


    void QuickSort(SortedEntryCompare& compare, uint32_t lo, uint32_t hi)
    {
        if (lo < hi) {
            uint32_t pivot = ArrayPartitionRecursive_BSFixedString_FirstObjectSortingFunctor(this, compare, lo, hi);
            if (pivot > lo)
                ArrayQuickSortRecursive_BSFixedString_FirstObjectSortingFunctor(this, compare, lo, pivot - 1);
            if (pivot < base.size - 1)
                ArrayQuickSortRecursive_BSFixedString_FirstObjectSortingFunctor(this, compare, pivot + 1, hi);
        }
    }

    void Sort(SortedEntryCompare& compare)
    {
        if (base.size > 1)
            QuickSort(compare, 0, base.size - 1);
    }
};

struct SortedEntryGroup {
    char data[0x50];
    SortedEntryList list;
};

struct SortedEntryGroupIterator {
    SortedEntryGroupIterator(SortedEntryGroup* p) : p(p) {}
    bool operator!=(const SortedEntryGroupIterator& other) const { return p != other.p; }
    void operator++() { ++p; }
    SortedEntryGroup& operator*() const { return *p; }
    SortedEntryGroup* p;
};

struct SortedEntryGroupArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    SortedEntryGroupIterator begin() const
    {
        return SortedEntryGroupIterator(base.size == 0 ? 0 : static_cast<SortedEntryGroup*>(allocator.data));
    }
    SortedEntryGroupIterator end() const
    {
        return SortedEntryGroupIterator(base.size == 0 ? 0 : static_cast<SortedEntryGroup*>(allocator.data) + base.size);
    }
};

struct SortedEntryGroupOwner {
    void* vtable;
    SortedEntryGroupArray groups;

    int SortAll();
};

// src: reasoned name (sorts the entry list of every group; always succeeds)
int SortedEntryGroupOwner::SortAll()
{
    SortedEntryCompare compare;
    for (SortedEntryGroup& group : groups) {
        group.list.Sort(compare);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_AnimBoundDataTemp_BSScrapArrayAllocator_ForEach_lambda_e9eb76da

// @f4 0x1416139f0  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_AnimationClipDataSingleton(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}

// @f4 0x141613a60  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_AnimationClipDataSingleton_2(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}

// @f4 0x141613ad0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_AnimationClipDataSingleton_3 {
struct HashNode
{
    uint64_t key;
    uint64_t value;
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t bucketCount;
    uint8_t unknown008[8];
    HashNode* endMarker;
};

bool BSTScatterTableKernel_GetAt_AnimationClipDataSingleton_3(HashTable* table, HashNode* apTable, uint32_t auiHashValue, uint64_t* aKey, uint64_t* aValue)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint64_t slot = (uint64_t)(table->bucketCount - 1) & auiHashValue;
        HashNode* node = &apTable[slot];
        if (node != NULL && node->next != NULL)
        {
            uint64_t searchKey = *aKey;
            do
            {
                if (node->key == searchKey)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->endMarker);
        }
    }
    bool result = (found != NULL);
    if (result)
        *aValue = found->value;
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_AnimationClipDataSingleton_3

// @f4 0x141613b40  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_AnimationClipDataSingleton_4 {
struct HashNode
{
    uint64_t key;
    uint64_t value;
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t bucketCount;
    uint8_t unknown008[8];
    HashNode* endMarker;
};

bool BSTScatterTableKernel_GetAt_AnimationClipDataSingleton_4(HashTable* table, HashNode* apTable, uint32_t auiHashValue, uint64_t* aKey, uint64_t* aValue)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint64_t slot = (uint64_t)(table->bucketCount - 1) & auiHashValue;
        HashNode* node = &apTable[slot];
        if (node != NULL && node->next != NULL)
        {
            uint64_t searchKey = *aKey;
            do
            {
                if (node->key == searchKey)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->endMarker);
        }
    }
    bool result = (found != NULL);
    if (result)
        *aValue = found->value;
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_AnimationClipDataSingleton_4

// @f4 0x141613bb0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_LoadedGraphData_NoOpPreviousValueFunctor {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_LoadedGraphData_NoOpPreviousValueFunctor(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_LoadedGraphData_NoOpPreviousValueFunctor

// @f4 0x141613c20  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTTuple_float_bool_NoOpPreviousValueFunctor {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_BSTTuple_float_bool_NoOpPreviousValueFunctor(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTTuple_float_bool_NoOpPreviousValueFunctor

// @f4 0x141613c90  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_AnimationClipDataSingleton_5 {
struct FixedStringLookupValue {
    const char* data;
};

struct FixedStringLookupEntry {
    FixedStringLookupValue key;
    FixedStringLookupValue value;
    FixedStringLookupEntry* next;
};

struct FixedStringLookupTable {
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t unknown08;
    uint32_t unknown0c;
    FixedStringLookupEntry* chainEnd;
};

void BSFixedString_operator_assign(FixedStringLookupValue* destination, const FixedStringLookupValue* source);

// src: reasoned name from locating the interned string key and copying the value.
bool FindFixedStringScatterValue(const FixedStringLookupTable* table, const FixedStringLookupEntry* apTable,
                                 uint32_t auiHashValue, const FixedStringLookupValue& aKey, FixedStringLookupValue& aValue)
{
    const FixedStringLookupEntry* match = nullptr;
    if (apTable) {
        const FixedStringLookupEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            const char* searchKey = aKey.data;
            do {
                if (entry->key.data == searchKey) {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }

    const bool found = match != nullptr;
    if (found) {
        BSFixedString_operator_assign(&aValue, &match->value);
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_AnimationClipDataSingleton_5

// @f4 0x141613d00  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SubgraphIdentifier_SubgraphClipData_BSTScatterTableHeapAllocator {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_SubgraphIdentifier_SubgraphClipData_BSTScatterTableHeapAllocator(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SubgraphIdentifier_SubgraphClipData_BSTScatterTableHeapAllocator

// @f4 0x141613dc0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BoundAnimationData {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BoundAnimationData(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BoundAnimationData

// @f4 0x141613e80  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_LoadedGraphData {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_LoadedGraphData(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_LoadedGraphData

// @f4 0x141613f40  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_ClipGeneratorData {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BSFixedString_ClipGeneratorData(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_ClipGeneratorData

// @f4 0x141614000  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSTTuple_float {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable_BSTTuple_float(Table* table, Callback aFunctor, bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    aFunctor(entry, &entry->value);
                    entry->object = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTTuple_float

// @f4 0x1416140a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SubgraphIdentifier_SubgraphClipData_BSContainer {
// One 0x18-byte element of the container's entry array.
struct Entry {
    void* unk00;
    void* object;
    void* valid;
};

// The container object whose entries are released.
struct Container {
    uint32_t unk00;
    uint32_t count;
    uint32_t field08;
    uint32_t field0C;
    uint8_t pad[0x10];
    Entry* entries;
};

extern "C" {
    void BSContainer_HashMapDeleter_operator_call_SubgraphClipData(void* arg, Entry* entry, void* object);
    void MemoryManager_UpdateInitState(void* manager, void* state);
    void MemoryManager_Deallocate(void* manager, void* block, void* flags);
}

extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* MemoryManager_Instance_cbuffer;

void BSTScatterTableBase_KillTable_SubgraphIdentifier_SubgraphClipData_BSContainer(Container* self, void* aFunctor, bool abFreeMemory)
{
    Entry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->valid != nullptr)
                {
                    BSContainer_HashMapDeleter_operator_call_SubgraphClipData(aFunctor, entry, entry->object);
                    entry->valid = nullptr;
                }
                ++entry;
            } while (remaining != 0);
        }

        if (abFreeMemory)
        {
            entry = self->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, nullptr);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }

    uint32_t n = self->count;
    self->field08 = n;
    self->field0C = n;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SubgraphIdentifier_SubgraphClipData_BSContainer

// @f4 0x141614160  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_LoadedGraphData_BSContainer {
// The engine's fixed string (only its destructor is needed here).  src: reasoned name
class BSFixedString
{
public:
    ~BSFixedString();

    void* m_pData;  // 0x00
};

extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* pObject, uint32_t* puiState);

inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return (MemoryManager*)MemoryManager_Instance_cbuffer;
}

// Cleans the nested table held by an entry.  src: reasoned name
extern "C" void LoadedGraphData_dtor(void* pObject);

// One table entry.  src: reasoned name
struct Element
{
    BSFixedString m_kName;   // 0x00
    void* m_pObject;         // 0x08
    void* m_pValid;          // 0x10
};

// The table.  src: reasoned name
struct Container
{
    uint8_t m_auUnk000[0x04];
    uint32_t m_uiCount;      // 0x04
    uint32_t m_uiCount8;     // 0x08
    uint32_t m_uiCountC;     // 0x0c
    uint8_t m_auUnk010[0x10];
    Element* m_pData;        // 0x20

    void Clear(void* pUnused, bool bFree);
};

// Clears the table, optionally freeing its block.  src: reasoned name
void Container::Clear(void* aFunctor, bool abFreeMemory)
{
    Element* pElement = this->m_pData;
    if (pElement != NULL)
    {
        uint32_t i = this->m_uiCount;
        while (i--)
        {
            if (pElement->m_pValid != NULL)
            {
                void* pObject = pElement->m_pObject;
                if (pObject != NULL)
                {
                    LoadedGraphData_dtor(pObject);
                    GetMemoryManager()->Deallocate(pObject, false);
                }
                pElement->m_pValid = NULL;
                pElement->m_kName.~BSFixedString();
            }
            ++pElement;
        }
        if (abFreeMemory)
        {
            Element* pData = this->m_pData;
            GetMemoryManager()->Deallocate(pData, false);
            this->m_uiCount = 0;
            this->m_pData = NULL;
        }
    }
    else
    {
        this->m_uiCount = 0;
    }
    this->m_uiCount8 = this->m_uiCount;
    this->m_uiCountC = this->m_uiCount;
}
}   // namespace ns_BSTScatterTableBase_KillTable_LoadedGraphData_BSContainer

// @f4 0x141614260  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_ClipGeneratorData_BSContainer {
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, ClipGeneratorData const *, ...>, 8>
//     ::KillTable<BSContainer::HashMapDeleter<BSFixedString, ClipGeneratorData const *> >
// src: PDB 1.10.155

// BSFixedString holds a reference-counted string pointer. // src: PDB 1.10.155
struct BSFixedString
{
    const char *pData;
};

// ClipGeneratorData begins with its BoundAnimationName. // src: PDB 1.10.155
struct ClipGeneratorData
{
    BSFixedString BoundAnimationName;
};

// BSTScatterTableEntry<BSFixedString, ClipGeneratorData const *, BSTScatterTableDefaultKVStorage>
// src: PDB 1.10.155
struct KillTableEntry
{
    BSFixedString Key;              // +0
    const ClipGeneratorData *Value; // +8
    KillTableEntry *pNext;                 // +0x10
};

// The scatter table base for this instantiation. // src: PDB 1.10.155
struct KillTableScatterTable
{
    char pad_0;                       // +0
    unsigned int uiSize;              // +4
    unsigned int uiFree;              // +8
    unsigned int uiLastFree;          // +0xC
    void *pTerminator;                // +0x10
    char pad_18[8];                   // +0x18
    KillTableEntry *pTable;           // +0x20
};

extern unsigned char MemoryManager_Instance_cbuffer[]; // MemoryManager::Instance storage // src: PDB 1.10.155
extern unsigned MemoryManager_Instance_uiinitFence;        // MemoryManager init fence // src: PDB 1.10.155

void __fastcall BSFixedString_dtor(const BSFixedString *str); // BSFixedString::~BSFixedString // src: PDB 1.10.155
void __fastcall MemoryManager_UpdateInitState(unsigned char *buffer, unsigned *fence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void __fastcall MemoryManager_Deallocate(unsigned char *buffer, const void *ptr, bool b); // MemoryManager::Deallocate // src: PDB 1.10.155

void __fastcall BSTScatterTableBase_KillTable_ClipGeneratorData_BSContainer(KillTableScatterTable *table, void *aFunctor, bool abFreeMemory)
{
    KillTableEntry *pTable = table->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = table->uiSize;
        for (; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                const ClipGeneratorData *Value = pTable->Value;
                if (Value != nullptr)
                {
                    BSFixedString_dtor(&Value->BoundAnimationName);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, Value, false);
                }
                pTable->pNext = nullptr;
                BSFixedString_dtor(&pTable->Key);
            }
        }
        if (abFreeMemory)
        {
            KillTableEntry *block = table->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, false);
            table->uiSize = 0;
            table->pTable = nullptr;
        }
    }
    else
    {
        table->uiSize = 0;
    }
    unsigned int uiSize = table->uiSize;
    table->uiFree = uiSize;
    table->uiLastFree = uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ClipGeneratorData_BSContainer

// @f4 0x141614360  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_int {
struct NiBinaryStream
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(uint64_t value, uint64_t count);
    uint64_t m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoad_int(NiBinaryStream* is, uint64_t apValue, uint32_t auiNumEls)
{
    is->m_uiAbsoluteCurrentPos += is->DoRead(apValue, (uint64_t)auiNumEls << 2);
}
}   // namespace ns_NiBinaryStreamLoad_int

// @f4 0x141614380  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_bool {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoad_bool(NiBinaryStream* is, void* apValue, unsigned int auiNumEls)
{
	is->m_uiAbsoluteCurrentPos += is->Op(apValue, auiNumEls);
}
}   // namespace ns_NiBinaryStreamLoad_bool

// @f4 0x1416143a0  gamebryo/corelibs/nisystem/NiBinaryStream.h:151
namespace ns_NiStreamLoadBinary_int_NiBinaryStream {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiStreamLoadBinary_int_NiBinaryStream(NiBinaryStream* binstream, void* value)
{
	binstream->m_uiAbsoluteCurrentPos += binstream->Read(value, 4);
}
}   // namespace ns_NiStreamLoadBinary_int_NiBinaryStream

// @f4 0x1416143c0  gamebryo/corelibs/nisystem/NiBinaryStream.h:151
namespace ns_NiStreamLoadBinary_bool_NiBinaryStream {
struct NiBinaryStream {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual int64_t Seek(void* buf, uint32_t mode);
    int64_t m_uiAbsoluteCurrentPos;
    void NiStreamLoadBinary_bool_NiBinaryStream(void* buf);
};

void NiBinaryStream::NiStreamLoadBinary_bool_NiBinaryStream(void* value) {
    m_uiAbsoluteCurrentPos += Seek(value, 1);
}
}   // namespace ns_NiStreamLoadBinary_bool_NiBinaryStream

// @f4 0x1416143e0  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_BSFixedString_FirstObjectSortingFunctor {
uint32_t ArrayPartitionRecursive_BSFixedString_FirstObjectSortingFunctor(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_BSFixedString_FirstObjectSortingFunctor(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_BSFixedString_FirstObjectSortingFunctor(SortList* arArray, void* arFunctor)
{
    uint32_t count = arArray->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_BSFixedString_FirstObjectSortingFunctor(arArray, arFunctor, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_BSFixedString_FirstObjectSortingFunctor(arArray, arFunctor, 0, pivot - 1);
            if (pivot < arArray->count - 1)
                ArrayQuickSortRecursive_BSFixedString_FirstObjectSortingFunctor(arArray, arFunctor, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_BSFixedString_FirstObjectSortingFunctor

// @f4 0x141614460  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_SubgraphIdentifier_SubgraphClipData_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_SubgraphClipData(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_SubgraphIdentifier_SubgraphClipData_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_SubgraphIdentifier_SubgraphClipData_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_SubgraphClipData(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_SubgraphIdentifier_SubgraphClipData_NoOpPreviousValueFunctor

// @f4 0x1416145d0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BoundAnimationData_NoOpPreviousValueFunctor {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry145d0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry145d0* m_next;     // 10

	ScatterEntry145d0(const BSFixedString& a_key, void* const& a_value, ScatterEntry145d0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BoundAnimationData(ScatterEntry145d0* a_entry, ScatterEntry145d0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable145d0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry145d0* m_eolPtr;   // 10

	ScatterEntry145d0* BSTScatterTableKernel_GetNewEntry_BoundAnimationData(ScatterEntry145d0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry145d0* Find(ScatterEntry145d0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry145d0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSFixedString_BoundAnimationData_NoOpPreviousValueFunctor(ScatterEntry145d0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable145d0::BSTScatterTableKernel_SetAt_BSFixedString_BoundAnimationData_NoOpPreviousValueFunctor(ScatterEntry145d0* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry145d0* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry145d0(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry145d0* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry145d0* freeEntry = BSTScatterTableKernel_GetNewEntry_BoundAnimationData(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry145d0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BoundAnimationData(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry145d0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry145d0), entry, sizeof(ScatterEntry145d0));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BoundAnimationData(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BoundAnimationData_NoOpPreviousValueFunctor

// @f4 0x141614740  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_LoadedGraphData_NoOpPreviousValueFunctor {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry14740
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry14740* m_next;     // 10

	ScatterEntry14740(const BSFixedString& a_key, void* const& a_value, ScatterEntry14740* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_LoadedGraphData(ScatterEntry14740* a_entry, ScatterEntry14740* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable14740
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry14740* m_eolPtr;   // 10

	ScatterEntry14740* BSTScatterTableKernel_GetNewEntry_LoadedGraphData(ScatterEntry14740* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry14740* Find(ScatterEntry14740* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry14740* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSFixedString_LoadedGraphData_NoOpPreviousValueFunctor(ScatterEntry14740* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable14740::BSTScatterTableKernel_SetAt_BSFixedString_LoadedGraphData_NoOpPreviousValueFunctor(ScatterEntry14740* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry14740* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry14740(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry14740* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry14740* freeEntry = BSTScatterTableKernel_GetNewEntry_LoadedGraphData(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry14740* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_LoadedGraphData(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry14740* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry14740), entry, sizeof(ScatterEntry14740));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_LoadedGraphData(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_LoadedGraphData_NoOpPreviousValueFunctor

// @f4 0x1416148b0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_ClipGeneratorData_NoOpPreviousValueFunctor {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry148b0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry148b0* m_next;     // 10

	ScatterEntry148b0(const BSFixedString& a_key, void* const& a_value, ScatterEntry148b0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_ClipGeneratorData(ScatterEntry148b0* a_entry, ScatterEntry148b0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable148b0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry148b0* m_eolPtr;   // 10

	ScatterEntry148b0* BSTScatterTableKernel_GetNewEntry_ClipGeneratorData(ScatterEntry148b0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry148b0* Find(ScatterEntry148b0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry148b0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSFixedString_ClipGeneratorData_NoOpPreviousValueFunctor(ScatterEntry148b0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable148b0::BSTScatterTableKernel_SetAt_BSFixedString_ClipGeneratorData_NoOpPreviousValueFunctor(ScatterEntry148b0* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry148b0* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry148b0(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry148b0* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry148b0* freeEntry = BSTScatterTableKernel_GetNewEntry_ClipGeneratorData(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry148b0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_ClipGeneratorData(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry148b0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry148b0), entry, sizeof(ScatterEntry148b0));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_ClipGeneratorData(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_ClipGeneratorData_NoOpPreviousValueFunctor

// @f4 0x141614a20  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSTTuple_AnimationClipDataSingleton {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

// src: PC_PDB_2019 (BSTTuple<T1, T2>: first, second)
template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(const BSTTuple& arTuple) : first(arTuple.first), second(arTuple.second) {}
    BSTTuple& operator=(const BSTTuple& arTuple)
    {
        if (&arTuple != this)
        {
            first = arTuple.first;
            second = arTuple.second;
        }
        return *this;
    }

    T1 first;
    T2 second;
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}

    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage> >, 8>
    StringTupleMapTraits_t;
typedef BSTScatterTableKernel<StringTupleMapTraits_t> StringTupleMapKernel_t;

// src: PC_PDB_2019 0x141614a20
template bool StringTupleMapKernel_t::SetAt<StringTupleMapKernel_t::NoOpPreviousValueFunctor>(
    StringTupleMapKernel_t::Entry* apTable, unsigned int auiHashValue, const StringTupleMapKernel_t::Key& aKey, const StringTupleMapKernel_t::Value& aValue,
    StringTupleMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSTTuple_AnimationClipDataSingleton

// @f4 0x141614bb0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_AnimationClipDataSingleton {
extern "C" {
void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);
void BSFixedString_operator_assign(FixedStr* dst, const FixedStr* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTScatterTableHeapAllocator(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const FixedStr* value);

struct ScatterEntry {
    FixedStr key;
    FixedStr value;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const FixedStr& newValue) {
        BSFixedString_ctor_2(&key, &newKey);
        BSFixedString_ctor_2(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool BSTScatterTableKernel_SetAt_AnimationClipDataSingleton(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const FixedStr* value);
};

// src: PC_PDB_2019 0x141614bb0
bool ScatterTable::BSTScatterTableKernel_SetAt_AnimationClipDataSingleton(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const FixedStr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    BSFixedString_operator_assign(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_BSTScatterTableHeapAllocator(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTScatterTableHeapAllocator(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTScatterTableHeapAllocator(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_AnimationClipDataSingleton

// @f4 0x141614d20  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_SubgraphIdentifier_SubgraphClipData_BSTScatterTableKernel {
struct EntryTable;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

// The table hash of a key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// Hash map keyed by 64-bit values.
struct HashMap64
{
    uint8_t pad00[0x20];
    EntryTable* entries;  // 0x20

    void BSTScatterTableBase_SetAtImpl_SubgraphIdentifier_SubgraphClipData_BSTScatterTableKernel(const uint64_t& key, void* value, void* extra);
};

bool BSTScatterTableKernel_SetAt_SubgraphIdentifier_SubgraphClipData_NoOpPreviousValueFunctor(HashMap64* map, EntryTable* entries, uint32_t hash, const uint64_t& key, void* value, void* extra);
void BSTScatterTableBase_Rehash_SubgraphClipData(HashMap64* map);

// Inserts the entry, growing the table until the insert succeeds.
void HashMap64::BSTScatterTableBase_SetAtImpl_SubgraphIdentifier_SubgraphClipData_BSTScatterTableKernel(const uint64_t& aKey, void* aValue, void* arPreviousValue)
{
    uint32_t hash = HashKey(aKey);
    while (!BSTScatterTableKernel_SetAt_SubgraphIdentifier_SubgraphClipData_NoOpPreviousValueFunctor(this, entries, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_SubgraphClipData(this);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_SubgraphIdentifier_SubgraphClipData_BSTScatterTableKernel

// @f4 0x141614db0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BoundAnimationData_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BoundAnimationData(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_BoundAnimationData_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_BoundAnimationData_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_BoundAnimationData_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BoundAnimationData(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BoundAnimationData_BSTScatterTableKernel

// @f4 0x141614e40  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_LoadedGraphData_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_LoadedGraphData(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_LoadedGraphData_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_LoadedGraphData_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_LoadedGraphData_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_LoadedGraphData(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_LoadedGraphData_BSTScatterTableKernel

// @f4 0x141614ed0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_ClipGeneratorData_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_ClipGeneratorData(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_ClipGeneratorData_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_ClipGeneratorData_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_ClipGeneratorData_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_ClipGeneratorData(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_ClipGeneratorData_BSTScatterTableKernel

// @f4 0x141614f60  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSTTuple_AnimationClipDataSingleton {
void BSTScatterTableBase_Rehash_BSTTuple_float(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSTTuple_AnimationClipDataSingleton(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSTTuple_AnimationClipDataSingleton(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSTTuple_AnimationClipDataSingleton(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSTTuple_float(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSTTuple_AnimationClipDataSingleton

// @f4 0x141614ff0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BSFixedString_BSTScatterTableHeapAllocator(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_AnimationClipDataSingleton(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_AnimationClipDataSingleton(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSFixedString_BSTScatterTableHeapAllocator(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSTScatterTableKernel

// @f4 0x1416150c0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_SubgraphAndOffsetDBData {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class SubgraphAndOffsetDBData;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSAnimationDBData(BSFixedString& key, IBSTCreator<BSAnimationDBData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSAnimationDBData();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData >, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32 > > : public BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<BSAnimationDBData>* creator = this;
        BSTSingletonImplicit_QInstance_BSAnimationDBData()->creators.BSTScatterTableBase_SetAtImpl_BSAnimationDBData(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<SubgraphAndOffsetDBData, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData >, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<SubgraphAndOffsetDBData, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData >, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_SubgraphAndOffsetDBData

// @f4 0x141615110  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_SubgraphAndOffsetDBData {
class BSAnimationDBData;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class SubgraphAndOffsetDBData;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSAnimationDBData(BSFixedString& key, IBSTCreator<BSAnimationDBData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSAnimationDBData();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData >, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<BSAnimationDBData>* creator = this;
    BSTSingletonImplicit_QInstance_BSAnimationDBData()->creators.BSTScatterTableBase_SetAtImpl_BSAnimationDBData(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_SubgraphAndOffsetDBData

// @f4 0x141615160  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSTTuple_float_BSFixedString_ctor_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<float,BSFixedString>>: a BSTArray<BSTTuple<float,BSFixedString>, BSScrapArrayAllocator>.
class BSTTupleFloatBSFixedStringScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleFloatBSFixedStringScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleFloatBSFixedStringScrapArray* BSTTupleFloatBSFixedStringScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 16  /* sizeof(BSTTuple<float,BSFixedString>) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSTTuple_float_BSFixedString_ctor_uint

// @f4 0x1416151d0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSTTuple_float_BSFixedString_ctor_AnimationClipDataSingleton {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_BSTTuple_float_BSFixedString_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSScrapArray_BSTTuple_float_BSFixedString_ctor_AnimationClipDataSingleton

// @f4 0x141615200  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSTTuple_float_NiPoint3_ctor_uint {
void BSTArrayBase_ctor(void* array);
void BSTArrayBase_InitialReserve(void* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// Stand-in for the object laid out as: 20 bytes of allocator state, then a BSTArray.
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unk14;
    BSTArrayBase array;
};

BSScrapArrayAllocator* BSScrapArray_BSTTuple_float_NiPoint3_ctor_uint(BSScrapArrayAllocator* self, uint32_t auiReserveSize)
{
    self->pScrapHeap = nullptr;
    self->pBuffer = nullptr;
    self->uiAllocSize = 0;
    BSTArrayBase_ctor(&self->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    BSTArrayBase_InitialReserve(&self->array, functor, auiReserveSize, 0x10);
    return self;
}
}   // namespace ns_BSScrapArray_BSTTuple_float_NiPoint3_ctor_uint

// @f4 0x1416152a0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSTTuple_float_NiQuaternion_ctor_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<float,NiQuaternion>>: a BSTArray<BSTTuple<float,NiQuaternion>, BSScrapArrayAllocator>.
class BSTTupleFloatNiQuaternionScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleFloatNiQuaternionScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleFloatNiQuaternionScrapArray* BSTTupleFloatNiQuaternionScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 20  /* sizeof(BSTTuple<float,NiQuaternion>) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSTTuple_float_NiQuaternion_ctor_uint

// @f4 0x141615310  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSTTuple_float_NiQuaternion_ctor_AnimationClipDataSingleton {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_BSTTuple_float_NiQuaternion_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSScrapArray_BSTTuple_float_NiQuaternion_ctor_AnimationClipDataSingleton

// @f4 0x141615340  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_AnimBoundDataTemp_ctor {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_AnimBoundDataTemp_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSScrapArray_AnimBoundDataTemp_ctor

// @f4 0x141615370  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSTTuple_float_BSFixedString_BSScrapArrayAllocator_ctor_uint {
struct ScratchHeap;
struct ArrayEntry;

struct ScratchStorage
{
    ScratchHeap* heap;
    ArrayEntry* entries;
    uint32_t capacity;

    ScratchStorage() : heap(0), entries(0), capacity(0) {}
};


struct ScratchAllocatorBinding
{
    const void* dispatch;
    ScratchStorage* storage;
};

extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

void BSTArrayBase_ctor(ArrayCount* count);
void BSTArrayBase_InitialReserve(ArrayCount* count, ScratchAllocatorBinding* allocator,
                   uint32_t capacity, uint32_t elementSize);

struct ScratchArray
{
    ScratchStorage storage;
    ArrayCount count;

    ScratchArray(uint32_t capacity)
    {
        BSTArrayBase_ctor(&count);
        ScratchAllocatorBinding allocator = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, &storage };
        BSTArrayBase_InitialReserve(&count, &allocator, capacity, 0x10);
    }

    ScratchArray* BSTArray_BSTTuple_float_BSFixedString_BSScrapArrayAllocator_ctor(uint32_t capacity);
};

ScratchArray* ScratchArray::BSTArray_BSTTuple_float_BSFixedString_BSScrapArrayAllocator_ctor(uint32_t aiReserveSize)
{
    this->ScratchArray::ScratchArray(aiReserveSize);
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_float_BSFixedString_BSScrapArrayAllocator_ctor_uint

// @f4 0x1416153e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_float_BSFixedString_BSScrapArrayAllocator_ctor_AnimationClipDataSingleton {
class ArrayBase_BSTArrayBase_ctor
{
public:
    ArrayBase_BSTArrayBase_ctor() throw();
    uint32_t size;
};

class Obj
{
public:
    Obj() throw();
    void* a;                       // 0x00
    void* b;                       // 0x08
    uint32_t c;                    // 0x10
    uint32_t pad14;
    ArrayBase_BSTArrayBase_ctor base;  // 0x18
};

Obj::Obj() throw()
    : a(0), b(0), c(0)
{
}
}   // namespace ns_BSTArray_BSTTuple_float_BSFixedString_BSScrapArrayAllocator_ctor_AnimationClipDataSingleton

// @f4 0x141615410  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_ctor_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<float,NiPoint3>, BSScrapArrayAllocator>
class BSTTupleFloatNiPoint3ScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleFloatNiPoint3ScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleFloatNiPoint3ScrapBSTArray* BSTTupleFloatNiPoint3ScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 16  /* sizeof(BSTTuple<float,NiPoint3>) */);
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_ctor_uint

// @f4 0x141615480  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_ctor_AnimationClipDataSingleton {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_ctor_AnimationClipDataSingleton

// @f4 0x1416154b0  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSTTuple_float_NiQuaternion_BSScrapArrayAllocator_ctor_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<float,NiQuaternion>, BSScrapArrayAllocator>
class BSTTupleFloatNiQuaternionScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleFloatNiQuaternionScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleFloatNiQuaternionScrapBSTArray* BSTTupleFloatNiQuaternionScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 20  /* sizeof(BSTTuple<float,NiQuaternion>) */);
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_float_NiQuaternion_BSScrapArrayAllocator_ctor_uint

// @f4 0x141615520  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_float_NiQuaternion_BSScrapArrayAllocator_ctor_AnimationClipDataSingleton {
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

struct Obj
{
    uint64_t field00;
    uint64_t field08;
    uint32_t field10;
    uint32_t pad14;
    BSTArrayBase base;    // 0x18
};

Obj* BSTArray_BSTTuple_float_NiQuaternion_BSScrapArrayAllocator_ctor(Obj* self)
{
    self->field00 = 0;
    self->field08 = 0;
    self->field10 = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_float_NiQuaternion_BSScrapArrayAllocator_ctor_AnimationClipDataSingleton

// @f4 0x141615550  bscore/BSTArray.inl:43
namespace ns_BSTArray_AnimBoundDataTemp_BSScrapArrayAllocator_ctor {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_AnimBoundDataTemp_BSScrapArrayAllocator_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSTArray_AnimBoundDataTemp_BSScrapArrayAllocator_ctor

// @f4 0x141615580  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_BSTSmartPointer_BoundAnimationData_BSTSmartPointerIntrusiveRefCount_uint {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor_BSTSmartPointer_BoundAnimationData_BSTSmartPointerIntrusiveRefCount_uint(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_ctor_BSTSmartPointer_BoundAnimationData_BSTSmartPointerIntrusiveRefCount_uint

// @f4 0x1416155e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTSmartPointer_BoundAnimationData {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_BSTSmartPointer_BoundAnimationData(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTSmartPointer_BoundAnimationData

// @f4 0x1416156b0  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_BSFixedString_BSTTuple_float_bool_ctor {
void BSTScatterTableBase_ctor_BSTTuple_float(void* apThis);

void* BSTDefaultScrapScatterTable_BSFixedString_BSTTuple_float_bool_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_BSTTuple_float(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BSFixedString_BSTTuple_float_bool_ctor

// @f4 0x1416157e0  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_BSTTuple_float {
void BSTScatterTableBase_ctor_BSTTuple_float(void*);

void* BSTHashMapBase_ctor_BSTTuple_float(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSTTuple_float(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSTTuple_float

// @f4 0x141615900  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BSTTuple_float {
// src: PC_PDB_2019 0x141615900
// Constructs a scrap-allocated BSTScatterTableBase with power-of-two capacity >= auiSize.


extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiInitFence);
};


template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};


template <class KeyT>
struct BSTScatterTableDefaultHashPolicy {};


extern BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage> BSTScatterTableKernel_deadbeef_BSTTuple_float;

template <class EntryT>
class BSTScatterTableScrapAllocator
{
public:
    ScrapHeap* pHeap;

    BSTScatterTableScrapAllocator()
    {
        pHeap = MemoryManager::GetSingleton()->GetThreadScrapHeap();
    }

    EntryT* Allocate(uint32_t count)
    {
        return static_cast<EntryT*>(pHeap->Allocate(static_cast<size_t>(count) * sizeof(EntryT), 0x10));
    }
};

template <class KeyT, class ValT, class KVStorage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef KeyT KeyType;
    typedef ValT ValueType;
    typedef BSTScatterTableEntry<KeyT, ValT, KVStorage> EntryType;
    typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeIdx;
    typename Traits::EntryType* pSentinel;

    static uint32_t NextPowerOfTwo(uint32_t auiSize)
    {
        if (auiSize)
        {
            uint32_t cap = 1;
            uint32_t shifts = 31;
            while (cap < auiSize && shifts-- != 0)
                cap += cap;
            return cap;
        }
        return 0;
    }

    BSTScatterTableKernel(uint32_t auiSize)
    {
        uint32_t cap = NextPowerOfTwo(auiSize);
        uiSize = cap;
        uiFreeCount = cap;
        pSentinel = &BSTScatterTableKernel_deadbeef_BSTTuple_float;
        uiFreeIdx = cap;
    }
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType
{
public:
    typename Traits::EntryType* pTable;

protected:
    BSTScatterTableBase(unsigned int auiSize);
};

typedef BSTScatterTableTraits<
    BSFixedString,
    BSTTuple<float, bool>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage> >,
    8> ClipDataTableTraits;

template <>
BSTScatterTableBase<ClipDataTableTraits>::BSTScatterTableBase(unsigned int auiSize)
    : BSTScatterTableKernel<ClipDataTableTraits>(auiSize)
    , BSTScatterTableScrapAllocator<ClipDataTableTraits::EntryType>()
{
    pTable = auiSize ? this->Allocate(this->uiSize) : 0;
    if (auiSize && pTable)
    {
        uint32_t count = this->uiSize;
        ClipDataTableTraits::EntryType* cur = pTable;
        for (; count != 0; --count, ++cur)
            cur->pNext = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSTTuple_float

// @f4 0x141615a10  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BoundAnimationData_ctor {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_BSFixedString_BoundAnimationData_ctor(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BoundAnimationData_ctor

// @f4 0x141615a40  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_LoadedGraphData_ctor {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_BSFixedString_LoadedGraphData_ctor(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_LoadedGraphData_ctor

// @f4 0x141615a70  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_ClipGeneratorData_ctor {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_BSFixedString_ClipGeneratorData_ctor(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_ClipGeneratorData_ctor

// @f4 0x141615aa0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSTTuple_float_bool_ctor {
uint64_t BSFixedString_ctor_2();

uint64_t BSTScatterTableDefaultKVStorage_BSFixedString_BSTTuple_float_bool_ctor(uint64_t self, uint64_t aKey, uint64_t aValue)
{
    BSFixedString_ctor_2();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(aValue);
    *reinterpret_cast<uint32_t*>(self + 0x8) = value2;
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(aValue + 0x4);
    *reinterpret_cast<uint8_t*>(self + 0xc) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSTTuple_float_bool_ctor

// @f4 0x141615ad0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSFixedString_ctor {
void BSFixedString_ctor_2(NiObject* object1, NiObject* object2);

NiObject* BSTScatterTableDefaultKVStorage_BSFixedString_BSFixedString_ctor(NiObject* object1, NiObject* aKey, NiObject* aValue)
{
    BSFixedString_ctor_2(object1, aKey);
    BSFixedString_ctor_2(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8), aValue);
    return object1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSFixedString_ctor

// @f4 0x141615b20  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BoundAnimationData {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct BSTScatterTableEntry_ctor_BoundAnimationData
{
	BSFixedString kName;
	void* pB;
	void* pA;
	BSTScatterTableEntry_ctor_BoundAnimationData(void* apA, const BSFixedString& aName, void* const& apB);
};

BSTScatterTableEntry_ctor_BoundAnimationData::BSTScatterTableEntry_ctor_BoundAnimationData(void* apNext, const BSFixedString& aKey, void* const& aValue) :
	kName(aKey),
	pB(aValue),
	pA(apNext)
{
}
}   // namespace ns_BSTScatterTableEntry_ctor_BoundAnimationData

// @f4 0x141615b60  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_LoadedGraphData {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct BSTScatterTableEntry_ctor_LoadedGraphData
{
	BSFixedString kName;
	void* pB;
	void* pA;
	BSTScatterTableEntry_ctor_LoadedGraphData(void* apA, const BSFixedString& aName, void* const& apB);
};

BSTScatterTableEntry_ctor_LoadedGraphData::BSTScatterTableEntry_ctor_LoadedGraphData(void* apNext, const BSFixedString& aKey, void* const& aValue) :
	kName(aKey),
	pB(aValue),
	pA(apNext)
{
}
}   // namespace ns_BSTScatterTableEntry_ctor_LoadedGraphData

// @f4 0x141615ba0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_ClipGeneratorData {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct BSTScatterTableEntry_ctor_ClipGeneratorData
{
	BSFixedString kName;
	void* pB;
	void* pA;
	BSTScatterTableEntry_ctor_ClipGeneratorData(void* apA, const BSFixedString& aName, void* const& apB);
};

BSTScatterTableEntry_ctor_ClipGeneratorData::BSTScatterTableEntry_ctor_ClipGeneratorData(void* apNext, const BSFixedString& aKey, void* const& aValue) :
	kName(aKey),
	pB(aValue),
	pA(apNext)
{
}
}   // namespace ns_BSTScatterTableEntry_ctor_ClipGeneratorData

// @f4 0x141615be0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BSTTuple {
struct BSFixedString;
void BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* source) throw();

// A pooled, shared string.  src: modding community
struct BSFixedString {
    BSFixedString(const BSFixedString& other) throw() { BSFixedString_ctor_2(this, &other); }

    void* data;
};

// The settings an entry starts with.
struct EntryInfo {
    uint32_t value;
    uint8_t flag;
};

// A named entry that belongs to an owner.
struct Entry {
    Entry(void* owner, const BSFixedString& name, const EntryInfo& info) throw();

    BSFixedString name;
    uint32_t value;
    uint8_t flag;
    void* owner;
};

Entry::Entry(void* owner, const BSFixedString& name, const EntryInfo& info) throw()
    : name(name), value(info.value), flag(info.flag), owner(owner)
{
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSTTuple

// @f4 0x141615c30  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BSFixedString_BSTScatterTableDefaultKVStorage {
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t BSTScatterTableEntry_ctor_BSFixedString_BSTScatterTableDefaultKVStorage(uint64_t self, uint64_t apNext, uint64_t aKey, uint64_t aValue)
{
    BSFixedString_ctor_2(self, aKey);
    BSFixedString_ctor_2(self + 0x8, aValue);
    *reinterpret_cast<uint64_t*>(self + 0x10) = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSFixedString_BSTScatterTableDefaultKVStorage

// @f4 0x141615d90  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_BSTTuple {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BSTTuple(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BSTTuple

// @f4 0x141615dd0  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_BSFixedString_BSTTuple_float_bool_ctor {
void BSTScatterTableBase_ctor_BSTTuple_float(void*);

void* BSTScrapHashMap_BSFixedString_BSTTuple_float_bool_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSTTuple_float(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSTTuple_float_bool_ctor

// @f4 0x141615e90  bscore/bsttuple.h:30
namespace ns_BSTTuple_float_BSFixedString_ctor {
struct ChainTarget;
// The head of a record: a 32-bit value followed by an embedded container
// starting at offset 8.
struct RecordHead
{
    int value;
    int unk04;
};
void BSFixedString_ctor_2(ChainTarget*,void*);

// src: reasoned name (stores the incoming value, initialises the embedded
// container and returns the record).
RecordHead* BSTTuple_float_BSFixedString_ctor(RecordHead* self, const int* arFirst, void* arSecond)
{
    self->value = *arFirst;
    BSFixedString_ctor_2((ChainTarget*)((unsigned char*)self + 8), arSecond);
    return self;
}
}   // namespace ns_BSTTuple_float_BSFixedString_ctor

// @f4 0x141615f90  bsanimation/AnimationClipDataSingleton.cpp:45
namespace ns_AnimBoundDataTemp_ctor {
class BSFixedString { void* entry; public: BSFixedString(const char*); };
template<class T,class U> class BSTTuple;
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
template<class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    void swap(BSScrapArray& other) {
        std::swap(size, other.size);
        std::swap(heap, other.heap);
        std::swap(data, other.data);
        std::swap(capacity, other.capacity);
    }
};
typedef BSScrapArray<BSTTuple<float, NiPoint3> > Translations;
typedef BSScrapArray<BSTTuple<float, NiQuaternion> > Rotations;
typedef BSScrapArray<BSTTuple<float, BSFixedString> > Events;
class AnimBoundDataTemp {
    BSFixedString name;
    float duration;
    Translations translations;
    Rotations rotations;
    Events events;
public:
    AnimBoundDataTemp(const char*, float, Translations&, Rotations&, Events&);
};

// src: PC_PDB_2019 0x141615f90
AnimBoundDataTemp::AnimBoundDataTemp(const char* apAnimationName, float afDuration, Translations& arTranslationA, Rotations& arQuaterionA, Events& arEventA)
    : name(apAnimationName), duration(afDuration) {
    translations.swap(arTranslationA);
    rotations.swap(arQuaterionA);
    events.swap(arEventA);
}
}   // namespace ns_AnimBoundDataTemp_ctor

// @f4 0x1416160f0  bsanimation/AnimationClipDataSingleton.h:312
namespace ns_ClipGeneratorData_ctor {
class ClipGeneratorData;
void BSFixedString_ctor(void* apThis);

void* ClipGeneratorData_ctor(ClipGeneratorData* apThis)
{
	BSFixedString_ctor(apThis);
	return apThis;
}
}   // namespace ns_ClipGeneratorData_ctor

// @f4 0x141616120  bsanimation/AnimationClipDataSingleton.h:267
namespace ns_AnimationClipDataTypes_Event_ctor {
class BSFixedString
{
public:
    void* data;  // 0x00

    __declspec(nothrow) BSFixedString(const BSFixedString& aOther);
};

struct Self : BSFixedString
{
    float m_f8;            // 0x08
    unsigned char m_bc;    // 0x0c

    Self(const BSFixedString& aName, float aValue, unsigned char aFlag);
};

Self::Self(const BSFixedString& aNameC, float aTimeC, unsigned char abRelativeToEnd)
    : BSFixedString(aNameC)
{
    m_bc = abRelativeToEnd;
    m_f8 = aTimeC;
}
}   // namespace ns_AnimationClipDataTypes_Event_ctor

// @f4 0x141616190  bsanimation/AnimationClipDataSingleton.cpp:1354
namespace ns_SubgraphAndOffsetDBData_ctor {
extern void* SubgraphAndOffsetDBData_vftable[];
void SubgraphIdentifier_ctor_BSSubGraphDataTypes(void* apThis);

void** SubgraphAndOffsetDBData_ctor(void** apThis)
{
	*apThis = SubgraphAndOffsetDBData_vftable;
	SubgraphIdentifier_ctor_BSSubGraphDataTypes(apThis + 1);
	return apThis;
}
}   // namespace ns_SubgraphAndOffsetDBData_ctor

// @f4 0x1416162e0
namespace ns_BSScrapArray_BSTTuple_float_BSFixedString_dtor {
extern "C" void __fastcall BSScrapArrayAllocator_Deallocate(void* arr);
extern "C" void __fastcall BSTArrayBase_dtor(void* base);

extern "C" void __fastcall BSFixedString_dtor(void* p);

struct Elem {
    uint8_t pad0[0x8];
    void* name;
};

struct Arr {
    uint64_t pad0;
    Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void Arr::Clear() {
    Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            BSFixedString_dtor(&p[i].name);
        }
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace ns_BSScrapArray_BSTTuple_float_BSFixedString_dtor

// @f4 0x141616340
namespace ns_BSScrapArray_BSTTuple_float_NiPoint3_dtor {
void BSScrapArrayAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* base);

// src: REASONED; Releases the small array storage and base.
void BSScrapArray_BSTTuple_float_NiPoint3_dtor(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        BSScrapArrayAllocator_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x18);
}
}   // namespace ns_BSScrapArray_BSTTuple_float_NiPoint3_dtor

// @f4 0x141616370
namespace ns_BSScrapArray_BSTTuple_float_NiQuaternion_dtor {
struct BSTTupleFloatNiQuaternion;  // BSTTuple<float,NiQuaternion>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<float,NiQuaternion>, BSScrapArrayAllocator>
struct BSTTupleFloatNiQuaternionArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTTuple_float_NiQuaternion_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleFloatNiQuaternionArrayScrap::BSScrapArray_BSTTuple_float_NiQuaternion_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTTuple_float_NiQuaternion_dtor

// @f4 0x1416163a0
namespace ns_BSScrapArray_AnimBoundDataTemp_dtor {
struct Entry
{
    uint8_t unknown000[0x70];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void AnimBoundDataTemp_dtor(Entry* entry);
void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSScrapArray_AnimBoundDataTemp_dtor(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                AnimBoundDataTemp_dtor(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace ns_BSScrapArray_AnimBoundDataTemp_dtor

// @f4 0x141616400  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_float_BSFixedString_BSScrapArrayAllocator_dtor {
extern "C" void __fastcall BSScrapArrayAllocator_Deallocate(void* arr);
extern "C" void __fastcall BSTArrayBase_dtor(void* base);

extern "C" void __fastcall BSFixedString_dtor(void* p);

struct Elem {
    uint8_t pad0[0x8];
    void* name;
};

struct Arr {
    uint64_t pad0;
    Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void Arr::Clear() {
    Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            BSFixedString_dtor(&p[i].name);
        }
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace ns_BSTArray_BSTTuple_float_BSFixedString_BSScrapArrayAllocator_dtor

// @f4 0x141616460  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_dtor {
void BSScrapArrayAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* base);

// src: REASONED; Releases the small array storage and base.
void BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_dtor(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        BSScrapArrayAllocator_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x18);
}
}   // namespace ns_BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_dtor

// @f4 0x141616490  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_float_NiQuaternion_BSScrapArrayAllocator_dtor {
void BSScrapArrayAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* base);

// src: REASONED; Releases the small array storage and base.
void BSTArray_BSTTuple_float_NiQuaternion_BSScrapArrayAllocator_dtor(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        BSScrapArrayAllocator_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x18);
}
}   // namespace ns_BSTArray_BSTTuple_float_NiQuaternion_BSScrapArrayAllocator_dtor

// @f4 0x1416164c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_AnimBoundDataTemp_BSScrapArrayAllocator_dtor {
struct Entry
{
    uint8_t unknown000[0x70];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void AnimBoundDataTemp_dtor(Entry* entry);
void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_AnimBoundDataTemp_BSScrapArrayAllocator_dtor(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                AnimBoundDataTemp_dtor(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace ns_BSTArray_AnimBoundDataTemp_BSScrapArrayAllocator_dtor

// @f4 0x141616520  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BoundAnimationData {
void BSTArray_Clear_BoundAnimationData(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_BoundAnimationData(void* apArg1)
{
    BSTArray_Clear_BoundAnimationData(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_BoundAnimationData

// @f4 0x141616670  bsanimation/bslinearinterpolator.h:82
namespace ns_BSTInterpolatorData_NiPoint3_dtor {
struct Reference
{
    void* object;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);

void BSTInterpolatorData_NiPoint3_dtor(Reference* reference)
{
    void* object = (void*)((uintptr_t)reference->object & 0xfffffffffffffffeULL);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(object, false);
}
}   // namespace ns_BSTInterpolatorData_NiPoint3_dtor

// @f4 0x1416166b0  bsanimation/bslinearinterpolator.h:82
namespace ns_BSTInterpolatorData_NiQuaternion_dtor {
struct Reference
{
    void* object;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);

void BSTInterpolatorData_NiQuaternion_dtor(Reference* reference)
{
    void* object = (void*)((uintptr_t)reference->object & 0xfffffffffffffffeULL);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(object, false);
}
}   // namespace ns_BSTInterpolatorData_NiQuaternion_dtor

// @f4 0x141616730  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_SubgraphClipData {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_SubgraphClipData(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_SubgraphClipData(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_SubgraphClipData(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_SubgraphClipData

// @f4 0x1416167f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BoundAnimationData {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BoundAnimationData(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_BoundAnimationData(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BoundAnimationData(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BoundAnimationData

// @f4 0x1416168c0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_LoadedGraphData {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_LoadedGraphData(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_LoadedGraphData(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_LoadedGraphData(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_LoadedGraphData

// @f4 0x141616990  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_ClipGeneratorData {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_ClipGeneratorData(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_ClipGeneratorData(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_ClipGeneratorData(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_ClipGeneratorData

// @f4 0x141616a60  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSTTuple_float {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSTTuple_float(Entry* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void BSTScatterTableBase_dtor_BSTTuple_float(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_BSTTuple_float(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSTTuple_float

// @f4 0x141616c70  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_BoundAnimationData_BSTSmartPointerIntrusiveRefCount_dtor {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BoundAnimationData_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void*,void*);
void MemoryManager_Deallocate(void*,void*,int);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_BoundAnimationData_BSTSmartPointerIntrusiveRefCount_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BoundAnimationData_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, (void*)&MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTSmartPointer_BoundAnimationData_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x141616dd0  bsanimation/AnimationClipDataSingleton.cpp:141
namespace ns_LoadedGraphData_dtor {
struct LoadedGraphData;
struct Object2;
struct Object3;

struct LoadedGraphData
{
    uint8_t pad0[0x8];
    Object2* m8;
    uint8_t pad10[0x18];
    Object3* mClipGenerators_pTable;
};

struct Object2
{
    uint32_t m0;
    uint32_t m4;
    uint32_t m8;
    uint32_t mc;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
    void* m10;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* object);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void BSTScatterTableBase_dtor_ClipGeneratorData(Object2* object);

static inline void FreeMemory(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, 0);
}

void LoadedGraphData_dtor(LoadedGraphData* object)
{
    Object3* entries = object->mClipGenerators_pTable;
    Object2* table = (Object2*)((uint8_t*)object + 8);
    if (entries) {
        uint32_t count = table->m4;
        if (count) {
            uint32_t remaining = count;
            do {
                --remaining;
                if (entries->m10) {
                    void* str = entries->m8;
                    if (str) {
                        BSFixedString_dtor(str);
                        FreeMemory(str);
                    }
                    entries->m10 = nullptr;
                    BSFixedString_dtor(entries);
                }
                entries = (Object3*)((uint8_t*)entries + 0x18);
            } while (remaining);
        }
    } else {
        table->m4 = 0;
    }
    uint32_t value = table->m4;
    table->m8 = value;
    table->mc = value;
    BSTScatterTableBase_dtor_ClipGeneratorData(table);
}
}   // namespace ns_LoadedGraphData_dtor

// @f4 0x141616ea0  bsanimation/AnimationClipDataSingleton.cpp:1356
namespace ns_SubgraphAndOffsetDBData_dtor {
uint64_t BSAnimationDBData_dtor(uint64_t);
uint64_t AnimationClipDataSingleton_RemoveSubgraphAndOffsetData(uint64_t, uint64_t);

extern unsigned char SubgraphAndOffsetDBData_vftable[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;

uint64_t SubgraphAndOffsetDBData_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(SubgraphAndOffsetDBData_vftable);
    const uint64_t value191 = BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;
    if (!(value191 == 0)) {
        const uint64_t value311 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        if (!(value311 == 0)) {
            AnimationClipDataSingleton_RemoveSubgraphAndOffsetData(value191, self + 0x8);
        }
    }
    return BSAnimationDBData_dtor(self);
}
}   // namespace ns_SubgraphAndOffsetDBData_dtor

// @f4 0x141616ee0
namespace ns_SubgraphClipData_dtor {
struct ResourceList { void* entries; uint32_t capacity; uint32_t allocator; };
struct ListState { uint32_t size; };
struct Registration
{
    void* registry;
    void* callback;
    void* context;
    void* token;
    void* owner;
};

struct SubgraphClipData
{
    FixedString name;
    void* owner;
    Registration registration;
    ResourceList spBoundAnimHolderA;
    ListState resourceState;
};

void BSTArray_Clear_BoundAnimationData(ResourceList* resources, bool releaseStorage);
void BSTArrayBase_dtor(ListState* state);
void BSTArrayHeapAllocator_dtor(ResourceList* resources);
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTScatterTableHeapAllocator();
void BSTScatterTableBase_KillTable_BSFixedString_BSTScatterTableHeapAllocator(Registration* registration, void (*callback)(), bool remove);
void BSFixedString_dtor(FixedString* name);

void SubgraphClipData_dtor(SubgraphClipData* entry)
{
    BSTArray_Clear_BoundAnimationData(&entry->spBoundAnimHolderA, true);
    BSTArrayBase_dtor(&entry->resourceState);
    BSTArrayHeapAllocator_dtor(&entry->spBoundAnimHolderA);
    BSTScatterTableBase_KillTable_BSFixedString_BSTScatterTableHeapAllocator(&entry->registration, BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTScatterTableHeapAllocator, true);
    BSFixedString_dtor(&entry->name);
}
}   // namespace ns_SubgraphClipData_dtor

// @f4 0x141616f30  bsanimation/AnimationClipDataSingleton.h:342
namespace ns_BoundAnimationData_operator_delete {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BoundAnimationData_operator_delete(void* apMem)
{
    if (apMem != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apMem, 0);
    }
}
}   // namespace ns_BoundAnimationData_operator_delete

// @f4 0x141616f80  bsanimation/AnimationClipDataSingleton.h:291
namespace ns_ClipGeneratorData_operator_delete {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void ClipGeneratorData_operator_delete(void* apMem)
{
    if (apMem != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apMem, 0);
    }
}
}   // namespace ns_ClipGeneratorData_operator_delete

// @f4 0x141616fd0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_AnimationClipDataSingleton {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void BoundAnimationData_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_operator_assign_AnimationClipDataSingleton(Handle* handle, Handle* aRhs)
{
    Counted* incoming = aRhs->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0) {
            BoundAnimationData_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_AnimationClipDataSingleton

// @f4 0x141617050  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_AnimationClipDataSingleton_2 {
// Intrusive ref-counted smart pointer assignment (refcount at offset 0); frees the old object when its count reaches zero.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct RefCountedObject
{
    volatile long refCount;
};

void BoundAnimationData_dtor(RefCountedObject* a_object);

struct RefCountedPtr
{
    RefCountedObject* ptr;
};

RefCountedPtr* BSTSmartPointer_operator_assign_AnimationClipDataSingleton_2(RefCountedPtr* a_this, RefCountedObject* apRhs)
{
    RefCountedObject* old = a_this->ptr;
    if (apRhs != old) {
        if (apRhs) {
            _InterlockedIncrement(&apRhs->refCount);
        }
        a_this->ptr = apRhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            BoundAnimationData_dtor(old);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(old, false);
        }
    }
    return a_this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_AnimationClipDataSingleton_2

// @f4 0x1416171a0  bscore/BSTArray.inl:1595
namespace ns_BSTArrayConstIterator_BSTTuple_float_BSFixedString_operator_ne {
class NiObject {
public:
    bool BSTArrayConstIterator_BSTTuple_float_BSFixedString_operator_ne(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_BSTTuple_float_BSFixedString_operator_ne(const NiObject* aCIt)
{
    return vtable != aCIt->vtable;
}
}   // namespace ns_BSTArrayConstIterator_BSTTuple_float_BSFixedString_operator_ne

// @f4 0x1416171b0  bscore/BSTArray.inl:1595
namespace ns_BSTArrayConstIterator_AnimBoundDataTemp_operator_ne {
class NiObject {
public:
    bool BSTArrayConstIterator_AnimBoundDataTemp_operator_ne(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_AnimBoundDataTemp_operator_ne(const NiObject* aCIt)
{
    return vtable != aCIt->vtable;
}
}   // namespace ns_BSTArrayConstIterator_AnimBoundDataTemp_operator_ne

// @f4 0x1416171c0  bssystem/BSTSmartPointer.h:290
bool BSTSmartPointer_operator_ne_BoundAnimationData(const unsigned __int64* value, unsigned __int64 expected)
{
    return *value != expected;
}

// @f4 0x1416171d0  bscore/BSTScatterTable.h:825
namespace ns_BSTScatterTableBase_ConstIterator_operator_ne_bool {
class NiObject {
public:
    bool BSTScatterTableBase_ConstIterator_operator_ne_bool(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTScatterTableBase_ConstIterator_operator_ne_bool(const NiObject* aRhs)
{
    return vtable != aRhs->vtable;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_operator_ne_bool

// @f4 0x1416171e0  bscore/BSTArray.inl:462
namespace ns_BSTArray_operator_index_BSFixedString {
struct Elem { char pad[16]; };

struct Array
{
    char pad00[8];
    Elem* data;   // 0x08

    Elem* BSTArray_operator_index_BSFixedString(uint32_t index);
};

Elem* Array::BSTArray_operator_index_BSFixedString(uint32_t aiIndex)
{
    return &data[aiIndex];
}
}   // namespace ns_BSTArray_operator_index_BSFixedString

// @f4 0x1416171f0  bscore/BSTArray.inl:462
namespace ns_BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_operator_index_AnimationClipDataSingleton {
struct Item
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    Item* items;
};

Item* BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_operator_index_AnimationClipDataSingleton(Object* object, uint32_t aiIndex)
{
    return &object->items[aiIndex];
}
}   // namespace ns_BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_operator_index_AnimationClipDataSingleton

// @f4 0x141617200  bscore/BSTArray.inl:471
namespace ns_BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_operator_index_AnimationClipDataSingleton_2 {
struct Item
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    Item* items;
};

Item* BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_operator_index_AnimationClipDataSingleton_2(Object* object, uint32_t aiIndex)
{
    return &object->items[aiIndex];
}
}   // namespace ns_BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_operator_index_AnimationClipDataSingleton_2

// @f4 0x141617210  bscore/BSTArray.inl:462
namespace ns_BSTArray_operator_index_BSTTuple_float_NiQuaternion_AnimationClipDataSingleton {
struct Entry
{
    uint8_t unknown000[0x14];
};

struct Container
{
    uint8_t unknown000[0x8];
    Entry* entries;
};

Entry* BSTArray_operator_index_BSTTuple_float_NiQuaternion_AnimationClipDataSingleton(Container* object, uint32_t aiIndex)
{
    return &object->entries[aiIndex];
}
}   // namespace ns_BSTArray_operator_index_BSTTuple_float_NiQuaternion_AnimationClipDataSingleton

// @f4 0x141617220  bscore/BSTArray.inl:471
namespace ns_BSTArray_operator_index_BSTTuple_float_NiQuaternion_AnimationClipDataSingleton_2 {
struct Entry
{
    uint8_t unknown000[0x14];
};

struct Container
{
    uint8_t unknown000[0x8];
    Entry* entries;
};

Entry* BSTArray_operator_index_BSTTuple_float_NiQuaternion_AnimationClipDataSingleton_2(Container* object, uint32_t aiIndex)
{
    return &object->entries[aiIndex];
}
}   // namespace ns_BSTArray_operator_index_BSTTuple_float_NiQuaternion_AnimationClipDataSingleton_2

// @f4 0x141617230  bscore/BSTArray.inl:462
namespace ns_BSTArray_operator_index_BoundAnimationData {
// BSTArray_operator_index_BoundAnimationData: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_operator_index_BoundAnimationData(uint32_t a_index);
};

uint64_t* Object::BSTArray_operator_index_BoundAnimationData(uint32_t aiIndex)
{
    return &data[aiIndex];
}
}   // namespace ns_BSTArray_operator_index_BoundAnimationData

// @f4 0x141617240  bscore/BSTArray.inl:1614
__int64 BSTArrayConstIterator_BSTTuple_float_BSFixedString_operator_arrow(const __int64* value)
{
    return *value;
}

// @f4 0x141617250  bssystem/BSTSmartPointer.h:255
__int64 BSTSmartPointer_operator_arrow_BoundAnimationData(const __int64* value)
{
    return *value;
}

// @f4 0x141617260  bscore/BSTArray.inl:1707
__int64 BSTArrayIterator_AnimBoundDataTemp_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x141617270  bscore/BSTArray.inl:1627
namespace ns_BSTArrayConstIterator_BSTTuple_float_BSFixedString_operator_inc {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayConstIterator_BSTTuple_float_BSFixedString_operator_inc(Obj* self) { self->m_value += 0x10; return self; }
}   // namespace ns_BSTArrayConstIterator_BSTTuple_float_BSFixedString_operator_inc

// @f4 0x141617280  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_AnimBoundDataTemp_operator_inc {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayIterator_AnimBoundDataTemp_operator_inc(Obj* self) { self->m_value += 0x70; return self; }
}   // namespace ns_BSTArrayIterator_AnimBoundDataTemp_operator_inc

// @f4 0x141617290  bscore/BSTScatterTable.h:829
namespace ns_BSTScatterTableBase_ConstIterator_operator_inc_bool {
struct Entry
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Iterator
{
    uint8_t* current;
    uint8_t* end;
};

Iterator* BSTScatterTableBase_ConstIterator_operator_inc_bool(Iterator* object)
{
    uint8_t* end = object->end;
    do
    {
        object->current += 0x18;
    } while (object->current < end && ((Entry*)object->current)->unknown010 == 0);
    return object;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_operator_inc_bool

// @f4 0x1416172b0  bsanimation/bslinearinterpolator.h:148
namespace ns_DefaultPlusAndMultiplyCalculationPolicy_NiPoint3_operator_call {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    NiPoint3& operator+=(const NiPoint3& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    float x;  // 0
    float y;  // 4
    float z;  // 8
};

template <class T>
class DefaultPlusAndMultiplyCalculationPolicy {
public:
    void operator()(const T& arFirstVal, const T& arSecondVal, float afPercent, T& arOutData) const;
};

// src: PC_PDB_2019 0x1416172b0
template <>
void DefaultPlusAndMultiplyCalculationPolicy<NiPoint3>::operator()(const NiPoint3& arFirstVal, const NiPoint3& arSecondVal, float afPercent, NiPoint3& arOutData) const
{
    arOutData = arFirstVal;
    arOutData *= 1.0f - afPercent;
    arOutData += arSecondVal * afPercent;
}
}   // namespace ns_DefaultPlusAndMultiplyCalculationPolicy_NiPoint3_operator_call

// @f4 0x141617330  bscore/bsttuple.h:128
int TupleUtils_FirstObjectSortingFunctor_float_BSFixedString_operator_call(void* object, const float& left, const float& right)
{
    int result = 0;
    if (left > right)
        return 1;
    if (right > left)
        result = -1;
    return result;
}

// @f4 0x141617350  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_SubgraphClipData {
struct ResourceList { void* entries; uint32_t capacity; uint32_t allocator; };
struct ListState { uint32_t size; };
struct Registration
{
    void* registry;
    void* callback;
    void* context;
    void* token;
    void* owner;
};

struct RegisteredResources
{
    FixedString name;
    void* owner;
    Registration registration;
    ResourceList resources;
    ListState resourceState;

    void Release();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void BSTArray_Clear_BoundAnimationData(ResourceList* resources, bool releaseStorage);
void BSTArrayBase_dtor(ListState* state);
void BSTArrayHeapAllocator_dtor(ResourceList* resources);
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTScatterTableHeapAllocator();
void BSTScatterTableBase_KillTable_BSFixedString_BSTScatterTableHeapAllocator(Registration* registration, void (*callback)(), bool remove);
void BSFixedString_dtor(FixedString* name);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void RegisteredResources::Release()
{
    BSTArray_Clear_BoundAnimationData(&resources, true);
    BSTArrayBase_dtor(&resourceState);
    BSTArrayHeapAllocator_dtor(&resources);
    BSTScatterTableBase_KillTable_BSFixedString_BSTScatterTableHeapAllocator(&registration, BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTScatterTableHeapAllocator, true);
    BSFixedString_dtor(&name);
}

uint32_t BSContainer_HashMapDeleter_operator_call_SubgraphClipData(void* context, void* key, RegisteredResources* apItem)
{
    if (apItem)
    {
        apItem->Release();
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apItem, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_SubgraphClipData

// @f4 0x1416173e0  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_BSFixedString_LoadedGraphData_operator_call {
struct MemoryManager;
struct ResourceCollection;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void LoadedGraphData_dtor(ResourceCollection* collection);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

int32_t BSContainer_HashMapDeleter_BSFixedString_LoadedGraphData_operator_call(void* owner, void* key, ResourceCollection* apItem)
{
    if (apItem)
    {
        LoadedGraphData_dtor(apItem);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apItem, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_BSFixedString_LoadedGraphData_operator_call

// @f4 0x141617430  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_BSFixedString_ClipGeneratorData_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, void*, void*);

int BSContainer_HashMapDeleter_BSFixedString_ClipGeneratorData_operator_call(void* apArg1, void* apArg2, void* apItem)
{
    if (apItem != 0)
    {
        BSFixedString_dtor(apItem, apArg2, apItem);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apItem, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_BSFixedString_ClipGeneratorData_operator_call

// @f4 0x1416174b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_SubgraphAndOffsetDBData {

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
//   AutoRegisterCreator<SubgraphAndOffsetDBData, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSAnimationDBData>* AutoRegisterCreator_SubgraphAndOffsetDBData_ScalarDeletingDestructor(IBSTCreator<BSAnimationDBData>* object, uint32_t flags)
{
    object->IBSTCreator<BSAnimationDBData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_SubgraphAndOffsetDBData

// @f4 0x141617500
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_SubgraphAndOffsetDBData {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<BSAnimationDBData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_SubgraphAndOffsetDBData(unsigned int flags);
};

template <>
void* IBSTCreator<BSAnimationDBData>::AutoRegisterFactory_scalar_deleting_dtor_SubgraphAndOffsetDBData(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_SubgraphAndOffsetDBData

// @f4 0x141617550
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_SubgraphAndOffsetDBData {

// Interface for factory creators producing objects of type T.
template <class T>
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
//   BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSAnimationDBData>* BSTDerivedCreator_SubgraphAndOffsetDBData_ScalarDeletingDestructor(IBSTCreator<BSAnimationDBData>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSAnimationDBData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_SubgraphAndOffsetDBData

// @f4 0x1416175a0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SubgraphClipData {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object* BSTScatterTableEntry_scalar_deleting_dtor_SubgraphClipData(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object* Object::BSTScatterTableEntry_scalar_deleting_dtor_SubgraphClipData(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SubgraphClipData

// @f4 0x1416175f0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BoundAnimationData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BoundAnimationData(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BoundAnimationData

// @f4 0x141617650
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_LoadedGraphData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_LoadedGraphData(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_LoadedGraphData

// @f4 0x1416176b0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ClipGeneratorData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_ClipGeneratorData(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ClipGeneratorData

// @f4 0x141617710
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTTuple_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSTTuple_float(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTTuple_float

// @f4 0x141617770
namespace ns_BSTSmartPointer_scalar_deleting_dtor_BoundAnimationData {
// Releases the object held by a smart pointer and reports the release to the
// allocation tracker.  The tracker is bypassed while its state is 2.

extern "C" {
void BoundAnimationData_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* tracker, void* state);
void MemoryManager_Deallocate(void* tracker, void* ptr, void* tag);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
}

extern "C" long _InterlockedDecrement(volatile long* value);

struct BoundAnimationData {
    long uiRefCount;
};

struct ManagedPointer {
    BoundAnimationData* object;

    ManagedPointer* BSTSmartPointer_scalar_deleting_dtor_BoundAnimationData(unsigned int flags);
};

ManagedPointer* ManagedPointer::BSTSmartPointer_scalar_deleting_dtor_BoundAnimationData(unsigned int flags) {
    BoundAnimationData* object = this->object;
    if (object) {
        if (_InterlockedDecrement(&object->uiRefCount) == 0) {
            BoundAnimationData_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_BoundAnimationData

// @f4 0x141617810
namespace ns_BSTTuple_float_BSFixedString_scalar_deleting_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Interned engine string.
struct BSFixedString
{
    const char* data;

    ~BSFixedString() { BSFixedString_dtor(this); }
    static void BSFixedString_dtor(BSFixedString* string) throw();
};

// Object holding a name after its first field.
struct NamedEntry
{
    void* owner;         // 0x00
    BSFixedString name;  // 0x08

    NamedEntry* BSTTuple_float_BSFixedString_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: releases the name and frees the object when asked to.
NamedEntry* NamedEntry::BSTTuple_float_BSFixedString_scalar_deleting_dtor(uint32_t flags)
{
    this->NamedEntry::~NamedEntry();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSTTuple_float_BSFixedString_scalar_deleting_dtor

// @f4 0x141617870
namespace ns_AnimBoundDataTemp_scalar_deleting_dtor {
// Scalar deleting destructor: destroys the object and, when bit 0 of a_flags is set, returns its memory to the
// pooled heap.

struct HeapPool
{
	void MemoryManager_UpdateInitState(int32_t* a_initState);
	void MemoryManager_Deallocate(void* a_memory, int32_t a_flags);
};

extern HeapPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct AnimBoundDataTemp
{
	void AnimBoundDataTemp_dtor();
	AnimBoundDataTemp* AnimBoundDataTemp_scalar_deleting_dtor(uint32_t a_flags);

	uint64_t AnimationName;  // 00
};

AnimBoundDataTemp* AnimBoundDataTemp::AnimBoundDataTemp_scalar_deleting_dtor(uint32_t a_flags)
{
	AnimBoundDataTemp_dtor();
	if (a_flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(this, 0);
	}
	return this;
}
}   // namespace ns_AnimBoundDataTemp_scalar_deleting_dtor

// @f4 0x1416178d0
namespace ns_AnimationClipDataSingleton_scalar_deleting_dtor {
struct MemoryManager;
struct AnimationClipDataSingleton
{
    AnimationClipDataSingleton* AnimationClipDataSingleton_scalar_deleting_dtor(uint32_t deleteFlags);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void AnimationClipDataSingleton_dtor(AnimationClipDataSingleton* clipData);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline void FreeClipData(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

AnimationClipDataSingleton* AnimationClipDataSingleton::AnimationClipDataSingleton_scalar_deleting_dtor(uint32_t deleteFlags)
{
    AnimationClipDataSingleton_dtor(this);
    if (deleteFlags & 1)
        FreeClipData(this);
    return this;
}
}   // namespace ns_AnimationClipDataSingleton_scalar_deleting_dtor

// @f4 0x141617930
namespace ns_BoundAnimationData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BoundAnimationData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BoundAnimationData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BoundAnimationData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
        }
    }
    return apArg1;
}
}   // namespace ns_BoundAnimationData_scalar_deleting_dtor

// @f4 0x141617990
namespace ns_ClipGeneratorData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* ClipGeneratorData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
        }
    }
    return apArg1;
}
}   // namespace ns_ClipGeneratorData_scalar_deleting_dtor

// @f4 0x1416179f0
namespace ns_LoadedGraphData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void LoadedGraphData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* LoadedGraphData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    LoadedGraphData_dtor(apArg1, apArg2);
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
}   // namespace ns_LoadedGraphData_scalar_deleting_dtor

// @f4 0x141617a50
namespace ns_SubgraphAndOffsetDBData_scalar_deleting_dtor {
struct SubgraphAndOffsetDBData;

struct SubgraphAndOffsetDBData
{
    void* m0; // +0x0
    void* IdentifierForData; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char SubgraphAndOffsetDBData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;
void* BSAnimationDBData_dtor(void*);
void* AnimationClipDataSingleton_RemoveSubgraphAndOffsetData(void*, void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* SubgraphAndOffsetDBData_scalar_deleting_dtor(SubgraphAndOffsetDBData* apArg1, int apArg2)
{
    apArg1->m0 = SubgraphAndOffsetDBData_vftable;
    if (BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton != 0 && apArg1->IdentifierForData != 0)
    {
        AnimationClipDataSingleton_RemoveSubgraphAndOffsetData(BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton, &apArg1->IdentifierForData);
    }
    BSAnimationDBData_dtor(apArg1);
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
}   // namespace ns_SubgraphAndOffsetDBData_scalar_deleting_dtor

// @f4 0x141617ad0
namespace ns_SubgraphClipData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* manager, int* state);
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTScatterTableHeapAllocator(void* p);
void BSTScatterTableBase_KillTable_BSFixedString_BSTScatterTableHeapAllocator(void* p, void (*dtor)(void*), bool flag);
void BSTArray_Clear_BoundAnimationData(void* p, bool flag);
void BSTArrayHeapAllocator_dtor(void* p);
void BSTArrayBase_dtor(void* p);

class BSFixedString
{
public:
    ~BSFixedString();
    const char* data;
};

struct SubgraphClipData
{
    BSFixedString RootBehaviorName;        // 0x00
    char pad08[8];
    char list[0x28];           // 0x10
    char alloc[0x10];          // 0x38
    char base[0x10];           // 0x48

    void* SubgraphClipData_scalar_deleting_dtor(uint32_t flags);
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
    }
};

void* SubgraphClipData::SubgraphClipData_scalar_deleting_dtor(uint32_t flags)
{
    BSTArray_Clear_BoundAnimationData(alloc, true);
    BSTArrayBase_dtor(base);
    BSTArrayHeapAllocator_dtor(alloc);
    BSTScatterTableBase_KillTable_BSFixedString_BSTScatterTableHeapAllocator(list, BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTScatterTableHeapAllocator, true);
    RootBehaviorName.~BSFixedString();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_SubgraphClipData_scalar_deleting_dtor

// @f4 0x141617b80  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_Add {

template <class T1, class T2>
struct BSTTuple
{
    T1 First;
    T2 Second;
};

class ScrapHeap;


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(T&& amValue);
};

// src: PC_PDB_2019 0x141617b80
template <>
uint32_t BSTArray<BSTTuple<float, NiPoint3>, BSScrapArrayAllocator>::Add(BSTTuple<float, NiPoint3>&& amValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
    uint32_t uiIndex = AddUninitialized(kFunctor, capacity, sizeof(BSTTuple<float, NiPoint3>));
    new (static_cast<BSTTuple<float, NiPoint3>*>(data) + uiIndex) BSTTuple<float, NiPoint3>(std::move(amValue));
    return uiIndex;
}
}   // namespace ns_BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_Add

// @f4 0x141617bf0  bscore/BSTArray.inl:602

// One 0x14-byte element.
// src: reasoned name
struct ArrayElement
{
    int m_iField00;  // +0x00
    int m_iField04;  // +0x04
    int m_iField08;  // +0x08
    int m_iField0C;  // +0x0C
    int m_iField10;  // +0x10
};

// The array instance.
// src: reasoned name
struct ScrapArray
{
    char pad0[0x08];
    void* m_pData;              // +0x08
    unsigned int m_uiCapacity;  // +0x10
    char pad14[0x04];
    BSTArrayBase m_base;        // +0x18
};

// Appends a copy of the element and returns its index.
// src: reasoned name
uint32_t BSTArray_BSTTuple_float_NiQuaternion_BSScrapArrayAllocator_Add(ScrapArray* self, const ArrayElement* src)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
    uint32_t index = self->m_base.AddUninitialized(functor, self->m_uiCapacity, sizeof(ArrayElement));

    ArrayElement* element = (ArrayElement*)((char*)self->m_pData + index * sizeof(ArrayElement));
    if (element)
        *element = *src;
    return index;
}

// @f4 0x141617c70  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTSmartPointer_BoundAnimationData {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class BoundAnimationData : public BSIntrusiveRefCounted {
};

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount> BoundAnimationDataPtr;

// BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BoundAnimationDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BoundAnimationDataPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BoundAnimationDataPtrArray::Add(const BoundAnimationDataPtr& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BoundAnimationDataPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<BoundAnimationDataPtr*>(data)[index]) BoundAnimationDataPtr(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTSmartPointer_BoundAnimationData

// @f4 0x141617ce0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_float_BSFixedString {
struct BSTTupleFloatBSFixedString;  // BSTTuple<float,BSFixedString>
class ScrapHeap;

// BSTArray<BSTTuple<float,BSFixedString>, BSScrapArrayAllocator>
struct BSTTupleFloatBSFixedStringArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatBSFixedStringArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<float,BSFixedString>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_float_BSFixedString

// @f4 0x141617d20  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_AddUninitialized {
struct BSTTupleFloatNiPoint3;  // BSTTuple<float,NiPoint3>
class ScrapHeap;

// BSTArray<BSTTuple<float,NiPoint3>, BSScrapArrayAllocator>
struct BSTTupleFloatNiPoint3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatNiPoint3ArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<float,NiPoint3>) */);
}
}   // namespace ns_BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_AddUninitialized

// @f4 0x141617d60  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_NiQuaternion {
struct BSTTupleFloatNiQuaternion;  // BSTTuple<float,NiQuaternion>
class ScrapHeap;

// BSTArray<BSTTuple<float,NiQuaternion>, BSScrapArrayAllocator>
struct BSTTupleFloatNiQuaternionArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatNiQuaternionArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 20  /* sizeof(BSTTuple<float,NiQuaternion>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_NiQuaternion

// @f4 0x141617da0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AnimBoundDataTemp_BSScrapArrayAllocator_AddUninitialized {
struct Anonymous_namespace_AnimBoundDataTemp;  // `anonymous_namespace'::AnimBoundDataTemp
class ScrapHeap;

// BSTArray<`anonymous_namespace'::AnimBoundDataTemp, BSScrapArrayAllocator>
struct Anonymous_namespace_AnimBoundDataTempArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_AnimBoundDataTempArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 112  /* sizeof(`anonymous_namespace'::AnimBoundDataTemp) */);
}
}   // namespace ns_BSTArray_AnimBoundDataTemp_BSScrapArrayAllocator_AddUninitialized

// @f4 0x141617de0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BoundAnimationData {
struct BSTSmartPointerBoundAnimationDataBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBoundAnimationDataBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBoundAnimationDataBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BoundAnimationData

// @f4 0x141617e20  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_SubgraphClipData {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_SubgraphClipData(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_SubgraphClipData

// @f4 0x141617e70  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BoundAnimationData {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);


void* BSTScatterTableHeapAllocator_Allocate_BoundAnimationData(void*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(TableEntry) * auiCount, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BoundAnimationData

// @f4 0x141617ec0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_LoadedGraphData {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

TableEntry* BSTScatterTableHeapAllocator_Allocate_LoadedGraphData(ContainerAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<TableEntry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * sizeof(TableEntry), 0, false));
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_LoadedGraphData

// @f4 0x141617f10  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_ClipGeneratorData {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_ClipGeneratorData(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_ClipGeneratorData

// @f4 0x141617f60  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_AnimationClipDataSingleton {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_AnimationClipDataSingleton(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_AnimationClipDataSingleton

// @f4 0x141618050  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_float_BSFixedString_BSScrapArrayAllocator_Clear {
struct BSFixedString
{
    uint64_t pData;
    ~BSFixedString();
};

struct Object
{
    uint8_t pData[0x8];
    BSFixedString* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(Object* object);

void BSTArray_BSTTuple_float_BSFixedString_BSScrapArrayAllocator_Clear(Object* object, bool abFreeMemory)
{
    BSFixedString* entries = object->entries;
    if (entries != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            BSFixedString* current = entries + 1;
            uint64_t remaining = count;
            do
            {
                current->~BSFixedString();
                current += 2;
            } while (--remaining != 0);
        }
        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_float_BSFixedString_BSScrapArrayAllocator_Clear

// @f4 0x1416180c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_Clear

// @f4 0x1416180f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_float_NiQuaternion_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSTTuple_float_NiQuaternion_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSTTuple_float_NiQuaternion_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_float_NiQuaternion_BSScrapArrayAllocator_Clear

// @f4 0x141618120  bscore/BSTArray.inl:1188
namespace ns_BSTArray_AnimBoundDataTemp_BSScrapArrayAllocator_Clear {
void AnimBoundDataTemp_dtor(uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_AnimBoundDataTemp_BSScrapArrayAllocator_Clear(int64_t self,char abFreeMemory)

{

  int64_t value1;

  uint64_t value2;

  value1 = *(int64_t *)(self + 8);

  if (value1 != 0) {

    if (*(uint32_t *)(self + 0x18) != 0) {

      value2 = (uint64_t)*(uint32_t *)(self + 0x18);

      do {

        AnimBoundDataTemp_dtor((uint64_t)(value1));

        value1 = value1 + 0x70;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    if (abFreeMemory != '\0') {

      BSScrapArrayAllocator_Deallocate((uint64_t)(self));

    }

    *(uint32_t *)(self + 0x18) = 0;

  }

  return;

}
}   // namespace ns_BSTArray_AnimBoundDataTemp_BSScrapArrayAllocator_Clear

// @f4 0x141618190  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BoundAnimationData {
// An array element carries its reference count at +0 and is destroyed by a
// plain (non-virtual) routine.  src: reasoned from the call site
class RefCountedElement {
public:
    volatile long refCount;   // +0x00
};

// Array header: block at +0, capacity at +8, element count at +0x10.
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {};

void BoundAnimationData_dtor(RefCountedElement* element);
extern void MemoryManager_UpdateInitState(unsigned char* heap, int* state);
extern void MemoryManager_Deallocate(unsigned char* heap, void* block, void* flags);
extern unsigned char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTArray_Clear_BoundAnimationData(ElementArray* self, bool abFreeMemory)
{
    RefCountedElement** items = static_cast<RefCountedElement**>(self->data);
    if (items != nullptr) {
        uint32_t count = self->size;
        if (count != 0) {
            uint64_t i = count;
            do {
                RefCountedElement* element = *items;
                if (element != nullptr) {
                    if (_InterlockedDecrement(&element->refCount) == 0) {
                        BoundAnimationData_dtor(element);
                        if (MemoryManager_Instance_uiinitFence != 2) {
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, element, nullptr);
                    }
                }
                ++items;
            } while (--i != 0);
        }
        if (abFreeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BoundAnimationData

// @f4 0x141618290  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BoundAnimationData {
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_BoundAnimationData(ChainTarget* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unk08 = *aValue;
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BoundAnimationData

// @f4 0x141618330  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_ClipGeneratorData {
// The object being built: an interned string followed by two pointers.
// src: reasoned name
struct Record {
    void* name;    // +0x00 (BSFixedString)
    void* value;   // +0x08
    void* owner;   // +0x10
};

// Copies an interned string into the destination.  src: BSFixedString copy ctor
extern "C" void BSFixedString_ctor_2(void* self, const void* source);

// Builds the record when there is room for it.  src: reasoned name
void BSTScatterTableKernel_ConstructEntry_ClipGeneratorData(Record* apEntry, void* apNext, const void* aKey, void** aValue)
{
    if (apEntry == NULL)
        return;

    BSFixedString_ctor_2(apEntry, aKey);

    void* stored = *aValue;
    apEntry->owner = apNext;
    apEntry->value = stored;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_ClipGeneratorData

// @f4 0x1416183d0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTScatterTableHeapAllocator {
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

void BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTScatterTableHeapAllocator(uint64_t apEntry, uint64_t apNext, uint64_t aKey, uint64_t aValue)
{
    if (!(apEntry == 0)) {
        BSFixedString_ctor_2(apEntry, aKey);
        BSFixedString_ctor_2(apEntry + 0x8, aValue);
        *reinterpret_cast<uint64_t*>(apEntry + 0x10) = apNext;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTScatterTableHeapAllocator

// @f4 0x141618420  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_SubgraphAndOffsetDBData_BSAnimationDBData_Create {
struct Result1;

struct Member8_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	Member8_Result1 k8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* SubgraphAndOffsetDBData_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void SubgraphIdentifier_ctor_BSSubGraphDataTypes(void*);

Result1* BSTDerivedCreator_SubgraphAndOffsetDBData_BSAnimationDBData_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->pVtable = SubgraphAndOffsetDBData_vftable;
	SubgraphIdentifier_ctor_BSSubGraphDataTypes(&r1->k8);
	return r1;
	}
	return r1;
}
}   // namespace ns_BSTDerivedCreator_SubgraphAndOffsetDBData_BSAnimationDBData_Create

// @f4 0x141618490  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_SubgraphClipData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_SubgraphClipData(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_SubgraphClipData

// @f4 0x1416184d0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BoundAnimationData {
struct MemoryManager;
struct HeapAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BoundAnimationData(HeapAllocator*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BoundAnimationData

// @f4 0x141618510  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_LoadedGraphData {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_LoadedGraphData(void* allocator, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_LoadedGraphData

// @f4 0x141618550  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_ClipGeneratorData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_ClipGeneratorData(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_ClipGeneratorData

// @f4 0x1416185a0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSAnimationDBData_DESTRUCTOR_DECLARED
#define BSAnimationDBData_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_SubgraphAndOffsetDBData_BSAnimationDBData_Destroy(void*, BSAnimationDBData* product)
{
    delete product;
}
#pragma pop_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")

// @f4 0x1416185c0  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_SubgraphIdentifier {
struct Self {
    void* f0;
    void* f1;
    void* value;
};

void BSTScatterTableKernel_DestructEntry_SubgraphIdentifier(Self* apEntry)
{
    apEntry->value = nullptr;
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_SubgraphIdentifier

// @f4 0x1416185d0  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_BoundAnimationData {
void BSFixedString_dtor(void*);

class TESObjectREFR {
public:
    void BSTScatterTableKernel_DestructEntry_BoundAnimationData();
};

void TESObjectREFR::BSTScatterTableKernel_DestructEntry_BoundAnimationData()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    BSFixedString_dtor(this);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BoundAnimationData

// @f4 0x1416185e0  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_LoadedGraphData {
void BSFixedString_dtor(void*);

class TESObjectREFR {
public:
    void BSTScatterTableKernel_DestructEntry_LoadedGraphData();
};

void TESObjectREFR::BSTScatterTableKernel_DestructEntry_LoadedGraphData()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    BSFixedString_dtor(this);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_LoadedGraphData

// @f4 0x1416185f0  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_ClipGeneratorData {
void BSFixedString_dtor(void*);

class TESObjectREFR {
public:
    void BSTScatterTableKernel_DestructEntry_ClipGeneratorData();
};

void TESObjectREFR::BSTScatterTableKernel_DestructEntry_ClipGeneratorData()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    BSFixedString_dtor(this);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_ClipGeneratorData

// @f4 0x141618600  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_float {
void BSFixedString_dtor(void*);

class TESObjectREFR {
public:
    void BSTScatterTableKernel_DestructEntry_float();
};

void TESObjectREFR::BSTScatterTableKernel_DestructEntry_float()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    BSFixedString_dtor(this);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_float

// @f4 0x141618610  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_float_BSFixedString {
class ScrapHeap;

class BSFixedString;
extern void BSFixedString_dtor(BSFixedString* string);

class BSFixedString {
    const char* text;
public:
    ~BSFixedString() { BSFixedString_dtor(this); }
};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x141618610
void BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTTuple<float, BSFixedString> Item;
    Item* first = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace ns_BSTArray_DestructItems_float_BSFixedString

// @f4 0x141618670  bscore/BSTArray.inl:1452
namespace ns_BSTArray_AnimBoundDataTemp_BSScrapArrayAllocator_DestructItems {
void AnimBoundDataTemp_dtor(void* element);

struct Element112
{
    uint8_t unk00[0x70];
};

struct ElementOwner
{
    void* unk00;
    Element112* elements;
};

void BSTArray_AnimBoundDataTemp_BSScrapArrayAllocator_DestructItems(ElementOwner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Element112* element = &owner->elements[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        AnimBoundDataTemp_dtor(element);
        ++element;
    }
}
}   // namespace ns_BSTArray_AnimBoundDataTemp_BSScrapArrayAllocator_DestructItems

// @f4 0x1416186b0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BoundAnimationData {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// A reference-counted object whose class is not identified yet; the count is its first field.
struct Unknown_Object {
    long refCount;
};

void BoundAnimationData_dtor(Unknown_Object* object);

// A buffer of references to Unknown_Object.
struct Unknown_Buffer {
    Unknown_Object** entries;
};

void BSTArray_DestructItems_BoundAnimationData(Unknown_Buffer* buffer, uint32_t aiStartIndex, uint32_t aiCount)
{
    Unknown_Object** entry = buffer->entries + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i, ++entry) {
        Unknown_Object* object = *entry;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            BoundAnimationData_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(object, false);
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_BoundAnimationData

// @f4 0x141618890  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_AnimationClipDataSingleton_6 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_AnimationClipDataSingleton_5(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & aHashValue;
        HashNode* node = &apTable[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_AnimationClipDataSingleton_6

// @f4 0x1416188f0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_AnimationClipDataSingleton_7 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_AnimationClipDataSingleton_6(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & aHashValue;
        HashNode* node = &apTable[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_AnimationClipDataSingleton_7

// @f4 0x141618950  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_AnimationClipDataSingleton_8 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_AnimationClipDataSingleton_7(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & aHashValue;
        HashNode* node = &apTable[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_AnimationClipDataSingleton_8

// @f4 0x1416189b0  bscore/BSTScatterTable.h:301
struct RegistryEntry
{
    const void* key;
    void* value;
    RegistryEntry* next;
};

struct RegistryBuckets
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t probeHint;
    RegistryEntry* sentinel;
};

RegistryEntry* BSTScatterTableKernel_GetAt_AnimationClipDataSingleton_8(const RegistryBuckets* table, RegistryEntry* entries,
                             uint32_t hash, const void* const& key)
{
    RegistryEntry* match = 0;
    if (entries)
    {
        size_t mask = table->capacity - 1;
        RegistryEntry* entry = entries + (mask & static_cast<size_t>(hash));
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return match;
}

// @f4 0x141618a10  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTTuple_float_bool_BSTScatterTableScrapAllocator {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_BSTTuple_float_bool_BSTScatterTableScrapAllocator(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & aHashValue;
        HashNode* node = &apTable[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTTuple_float_bool_BSTScatterTableScrapAllocator

// @f4 0x141618a70  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_AnimationClipDataSingleton_10 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_AnimationClipDataSingleton_9(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & aHashValue;
        HashNode* node = &apTable[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_AnimationClipDataSingleton_10

// @f4 0x141618ad0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_SubgraphClipData {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_SubgraphClipData(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_SubgraphClipData

// @f4 0x141618b70  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BoundAnimationData {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_BoundAnimationData(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BoundAnimationData

// @f4 0x141618c10  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_LoadedGraphData {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_LoadedGraphData(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_LoadedGraphData

// @f4 0x141618cb0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_ClipGeneratorData {
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const void* data, int seed);

// src: PDB 1.10.155
struct BSFixedString {
    const char* pData;
};

// src: PDB 1.10.155

// src: PDB 1.10.155
struct ScatterEntry {
    BSFixedString Key;
    const ClipGeneratorData* Value;
    ScatterEntry* pNext;
};

// src: PDB 1.10.155
struct ScatterTable {
    char gap0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
    char gap18[8];
    ScatterEntry* pTable;
};

// BSTScatterTableBase<BSFixedString, ClipGeneratorData const*>::GetAtImpl  // src: PDB 1.10.155
bool BSTScatterTableBase_GetAtImpl_ClipGeneratorData(ScatterTable* table, const BSFixedString* aKey, const ClipGeneratorData** aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey->pData, 0);

    ScatterEntry* pTable = table->pTable;
    ScatterEntry* found = nullptr;
    if (pTable != nullptr)
    {
        ScatterEntry* entry = &pTable[hash & (table->uiSize - 1)];
        if (entry != nullptr && entry->pNext != nullptr)
        {
            const char* keyData = aKey->pData;
            do
            {
                if (entry->Key.pData == keyData)
                {
                    found = entry;
                    goto done;
                }
                entry = entry->pNext;
            } while (entry != nullptr && entry != table->pTerminator);
        }
    }

done:
    bool result = (found != nullptr);
    if (result)
        *aValue = found->Value;
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_ClipGeneratorData

// @f4 0x141618d50  bscore/BSTScatterTable.h:1406
namespace ns_BSTScatterTableBase_GetAtImpl_BSTTuple_ConstIterator {
// The object whose value is copied out.  src: reasoned name
struct SourceRecord {
    char pad00[0x08];
    uint32_t value;    // +0x08
    uint8_t flag;      // +0x0c
};

// The destination of the copy.  src: reasoned name
struct TargetRecord {
    uint32_t value;   // +0x00
    uint8_t flag;     // +0x04
};

void BSFixedString_operator_assign(void* a, void* b);

// Copies the source record into the target.  src: reasoned name
void BSTScatterTableBase_GetAtImpl_BSTTuple_float(void* unused, SourceRecord** aWhere, void* aKey, TargetRecord* aValue)
{
    if (*aWhere == NULL)
        return;

    BSFixedString_operator_assign(aKey, *aWhere);

    uint32_t* value = (uint32_t*)((char*)*aWhere + 8);
    if (value == (uint32_t*)aValue)
        return;

    aValue->value = value[0];
    aValue->flag = ((uint8_t*)value)[4];
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSTTuple_ConstIterator

// @f4 0x141618da0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BSTScatterTableHeapAllocator {
struct MapNode {
    uint64_t key;
    void* value;
    MapNode* next;
};

struct MapHeader {
    uint32_t unk00;
    uint32_t bucketCount;
    uint64_t unk08;
    MapNode* endSentinel;
    uint64_t unk18;
    MapNode* buckets;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
void BSFixedString_operator_assign(void* out, void* value);

bool BSTScatterTableBase_GetAtImpl_BSFixedString_BSTScatterTableHeapAllocator(MapHeader* self, uint64_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    MapNode* found = nullptr;
    MapNode* buckets = self->buckets;
    if (buckets) {
        MapNode* node = &buckets[(size_t)(self->bucketCount - 1u) & hash];
        if (node && node->next) {
            do {
                if (node->key == *aKey) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != self->endSentinel);
        }
    }

    bool result = (found != nullptr);
    if (result)
        BSFixedString_operator_assign(aValue, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BSTScatterTableHeapAllocator

// @f4 0x141618e40  bsanimation/AnimationClipDataSingleton.cpp:1365
namespace ns_SubgraphAndOffsetDBData_GetDBDataTypeImpl {
extern char SubgraphClipDataDBDataNameSC;

class BGSProcedureRangeExecState
{
public:
    const void* SubgraphAndOffsetDBData_GetDBDataTypeImpl() const;
};

const void* BGSProcedureRangeExecState::SubgraphAndOffsetDBData_GetDBDataTypeImpl() const
{
    return &SubgraphClipDataDBDataNameSC;
}
}   // namespace ns_SubgraphAndOffsetDBData_GetDBDataTypeImpl

// @f4 0x141618e50  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_SubgraphClipData {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_SubgraphClipData(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_SubgraphClipData(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_SubgraphClipData

// @f4 0x141618eb0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BoundAnimationData {
// BSTScatterTableEntry<BSFixedString, BoundAnimationData*>: one slot of the hash table.
struct BSFixedStringBoundAnimationDataEntry {
    void* key;
    void* value;
    BSFixedStringBoundAnimationDataEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BoundAnimationData*: the counts of a hash table.
struct BSFixedStringBoundAnimationDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBoundAnimationDataEntry* GetNewEntry(BSFixedStringBoundAnimationDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBoundAnimationDataEntry* BSFixedStringBoundAnimationDataEntryKernel::GetNewEntry(BSFixedStringBoundAnimationDataEntry* apTable)
{
    BSFixedStringBoundAnimationDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BoundAnimationData

// @f4 0x141618f10  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_LoadedGraphData {
// BSTScatterTableEntry<BSFixedString, LoadedGraphData*>: one slot of the hash table.
struct BSFixedStringLoadedGraphDataEntry {
    void* key;
    void* value;
    BSFixedStringLoadedGraphDataEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values LoadedGraphData*: the counts of a hash table.
struct BSFixedStringLoadedGraphDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringLoadedGraphDataEntry* GetNewEntry(BSFixedStringLoadedGraphDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringLoadedGraphDataEntry* BSFixedStringLoadedGraphDataEntryKernel::GetNewEntry(BSFixedStringLoadedGraphDataEntry* apTable)
{
    BSFixedStringLoadedGraphDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_LoadedGraphData

// @f4 0x141618f70  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ClipGeneratorData {
// BSTScatterTableEntry<BSFixedString, ClipGeneratorData*>: one slot of the hash table.
struct BSFixedStringClipGeneratorDataEntry {
    void* key;
    void* value;
    BSFixedStringClipGeneratorDataEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values ClipGeneratorData*: the counts of a hash table.
struct BSFixedStringClipGeneratorDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringClipGeneratorDataEntry* GetNewEntry(BSFixedStringClipGeneratorDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringClipGeneratorDataEntry* BSFixedStringClipGeneratorDataEntryKernel::GetNewEntry(BSFixedStringClipGeneratorDataEntry* apTable)
{
    BSFixedStringClipGeneratorDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ClipGeneratorData

// @f4 0x141618fd0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTTuple_float {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_BSTTuple_float(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_BSTTuple_float(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTTuple_float

// @f4 0x141619030  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_BSTScatterTableHeapAllocator {
// BSTScatterTableEntry<BSFixedString, BSFixedString>: one slot of the hash table.
struct BSFixedStringBSFixedStringEntry {
    void* key;
    void* value;
    BSFixedStringBSFixedStringEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSFixedString: the counts of a hash table.
struct BSFixedStringBSFixedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSFixedStringEntry* GetNewEntry(BSFixedStringBSFixedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSFixedStringEntry* BSFixedStringBSFixedStringEntryKernel::GetNewEntry(BSFixedStringBSFixedStringEntry* apTable)
{
    BSFixedStringBSFixedStringEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_BSTScatterTableHeapAllocator

// @f4 0x141619310  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_float_BSFixedString {
// BSTArray_InitialReserve_float_BSFixedString: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_InitialReserve_float_BSFixedString(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_InitialReserve_float_BSFixedString(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_InitialReserve_float_BSFixedString

// @f4 0x141619350  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_InitialReserve {
// BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_BSTTuple_float_NiPoint3_BSScrapArrayAllocator_InitialReserve

// @f4 0x141619390  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_NiQuaternion {
// BSTArray_InitialReserve_NiQuaternion: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 20-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_InitialReserve_NiQuaternion(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_InitialReserve_NiQuaternion(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 20);
}
}   // namespace ns_BSTArray_InitialReserve_NiQuaternion

// @f4 0x1416193d0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BoundAnimationData {
// BSTArray_InitialReserve_BoundAnimationData: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_InitialReserve_BoundAnimationData(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_InitialReserve_BoundAnimationData(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_InitialReserve_BoundAnimationData

// @f4 0x1416194d0  bsanimation/AnimationClipDataSingleton.cpp:1373
namespace ns_SubgraphAndOffsetDBData_LoadImpl {
class AnimationClipDataSingleton;
class BSResourceNiBinaryStream;
struct SubgraphIdentifier;
struct _FILETIME;
bool SubgraphAndOffsetDBData_LoadImpl(uint8_t *self,char *a1, uint8_t *a2);
class AnimationClipDataSingleton {
    friend bool SubgraphAndOffsetDBData_LoadImpl(uint8_t *self,char *a1, uint8_t *a2);
public:
    bool ContainsSubgraphAndOffsetData(SubgraphIdentifier const &);
private:
    bool ReadSubgraphDataHelper(BSResourceNiBinaryStream &, SubgraphIdentifier const &, _FILETIME const &, bool, bool, bool);
};

extern uint8_t * BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;
uint64_t SubgraphIdentifier_ctor_uint64(uint8_t *, uint64_t);

bool FilePathUtilities_SplitPath(char *, uint8_t *, uint8_t *);
bool FilePathUtilities_SplitExt(char *, uint8_t *, uint8_t *);
uint8_t BSResourceNiBinaryStream_ctor_BSTSmartPointer(uint8_t *, uint8_t *, bool, bool);
void BSResourceNiBinaryStream_dtor(uint8_t *);

bool SubgraphAndOffsetDBData_LoadImpl(uint8_t *self,char *apAssetName, uint8_t *arpStream)
{
    bool v1;
    uint64_t strtoui;
    char *v3;
    uint64_t identifier;
    uint64_t s3a8;
    uint8_t subgraphDataFile[56];
    struct { uint8_t f0[264]; char *f1; uint32_t f2; } identifierFilename;
    struct { uint8_t f0[264]; uint64_t f1; uint32_t f2; } unusedPath;
    struct { uint8_t f0[264]; uint64_t f1; uint32_t f2; } unusedExt;

    unusedPath.f1 = 0;
    identifierFilename.f1 = (char *)0x0;
    unusedPath.f2 = 0;
    identifierFilename.f2 = 0;
    unusedExt.f1 = 0;
    unusedExt.f2 = 0;
    FilePathUtilities_SplitPath(apAssetName,unusedPath.f0,identifierFilename.f0);
    v3 = "";
    if (identifierFilename.f1 != (char *)0x0) {
        v3 = identifierFilename.f1;
    }
    FilePathUtilities_SplitExt(v3,identifierFilename.f0,unusedExt.f0);
    v3 = "";
    if (identifierFilename.f1 != (char *)0x0) {
        v3 = identifierFilename.f1;
    }
    strtoui = _strtoui64(v3,(char **)0x0,10);
    SubgraphIdentifier_ctor_uint64((uint8_t *)&identifier,strtoui);
    v1 = ((AnimationClipDataSingleton *)(BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton))->ContainsSubgraphAndOffsetData(*(SubgraphIdentifier const *)((uint8_t *)&identifier));
    if (!v1) {
        *(uint64_t *)&((fields::SubgraphAndOffsetDBData *)self)->IdentifierForData_ulIdentifier = identifier;
        BSResourceNiBinaryStream_ctor_BSTSmartPointer(subgraphDataFile,arpStream,true,false);
        v1 = ((AnimationClipDataSingleton *)(BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton))->ReadSubgraphDataHelper(*(BSResourceNiBinaryStream *)(subgraphDataFile), *(SubgraphIdentifier const *)((uint8_t *)(self + 8)), *(_FILETIME const *)((uint8_t *)(&s3a8)), true, false, false);
        BSResourceNiBinaryStream_dtor(subgraphDataFile);
    }
    else {
        v1 = false;
    }
    return v1;
}
}   // namespace ns_SubgraphAndOffsetDBData_LoadImpl

// @f4 0x141619610  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_SubgraphClipData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_SubgraphClipData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_SubgraphClipData

// @f4 0x141619620  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BoundAnimationData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BoundAnimationData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BoundAnimationData

// @f4 0x141619630  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_LoadedGraphData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_LoadedGraphData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_LoadedGraphData

// @f4 0x141619640  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_ClipGeneratorData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ClipGeneratorData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_ClipGeneratorData

// @f4 0x141619650  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTTuple_float {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTTuple_float()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTTuple_float

// @f4 0x141619660  bscore/BSTArray.inl:367
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int BSTArray_AnimBoundDataTemp_BSScrapArrayAllocator_QAllocSize(const UnknownRecord* record)
{
    return record->unk10;
}

// @f4 0x141619670  bsanimation/AnimationClipDataSingleton.h:294
void* ClipGeneratorData_QBoundAnimation(void* value)
{
    return value;
}

// @f4 0x141619680  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_LoadedGraphData {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_LoadedGraphData(void*);

void BSTHashMapBase_QContainsKey_LoadedGraphData(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_LoadedGraphData(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_LoadedGraphData

// @f4 0x141619690  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_BSTTuple_float {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_BSTTuple_float(void*);

void BSTHashMapBase_QContainsKey_BSTTuple_float(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_BSTTuple_float(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_BSTTuple_float

// @f4 0x1416196a0  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_LoadedGraphData {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey_LoadedGraphData(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_LoadedGraphData

// @f4 0x141619710  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_BSTTuple_float {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey_float(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_BSTTuple_float

// @f4 0x141619780  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_LoadedGraphData {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);


struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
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

// src: reasoned name (hash-table membership test)
bool ScatterTableContains(ScatterTable* table, const uint64_t& aKey)
{
    return table->find(aKey) ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_LoadedGraphData

// @f4 0x141619810  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSTTuple_float {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);


struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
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

// src: reasoned name (hash-table membership test)
bool ScatterTableContains(ScatterTable* table, const uint64_t& aKey)
{
    return table->find(aKey) ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSTTuple_float

// @f4 0x141619a90  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_SubgraphClipData {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_SubgraphIdentifier_SubgraphClipData_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_SubgraphClipData(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_SubgraphIdentifier_SubgraphClipData_BSTScatterTableHeapAllocator(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_SubgraphClipData

// @f4 0x141619ba0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BoundAnimationData {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSFixedString_BoundAnimationData_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BoundAnimationData(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSFixedString_BoundAnimationData_BSTScatterTableHeapAllocator(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BoundAnimationData

// @f4 0x141619cb0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_LoadedGraphData {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSFixedString_LoadedGraphData_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_LoadedGraphData(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSFixedString_LoadedGraphData_BSTScatterTableHeapAllocator(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_LoadedGraphData

// @f4 0x141619dc0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ClipGeneratorData {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSFixedString_ClipGeneratorData_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_ClipGeneratorData(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSFixedString_ClipGeneratorData_BSTScatterTableHeapAllocator(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_ClipGeneratorData

// @f4 0x141619ed0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSTTuple_float {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_BSTTuple_float();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_uint64(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSTTuple_AnimationClipDataSingleton_2(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_BSTTuple_float()
{
    uint32_t count = f04;
    Node* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_uint64(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSTTuple_AnimationClipDataSingleton_2(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSTTuple_float

// @f4 0x141619fa0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSFixedString_BSTScatterTableHeapAllocator {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_AnimationClipDataSingleton_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSFixedString_BSTScatterTableHeapAllocator(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_AnimationClipDataSingleton_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFixedString_BSTScatterTableHeapAllocator

// @f4 0x14161a0b0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_BoundAnimationData_Release {
class MemoryManager;

struct BoundAnimationData {
    volatile long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BoundAnimationData_dtor(BoundAnimationData* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(BoundAnimationData* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->referenceCount) == 0) {
        BoundAnimationData_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BoundAnimationData_Release

// @f4 0x14161a100  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_BoundAnimationData {
// BSTHashMapBase_RemoveAt_BoundAnimationData: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BoundAnimationData(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_BoundAnimationData(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_BoundAnimationData(void* const& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BoundAnimationData(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BoundAnimationData

// @f4 0x14161a160  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_BoundAnimationData {
void BSTScatterTableKernel_ConditionalRemoveAt_BoundAnimationData(void* object, void* source, void* count, void* context, void*& value);

void BSTScatterTableKernel_RemoveAt_BoundAnimationData(void* object, void* apTable, void* auiHashValue, void* aKey, void* value)
{
    void* copy = value;
    BSTScatterTableKernel_ConditionalRemoveAt_BoundAnimationData(object, apTable, auiHashValue, aKey, copy);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BoundAnimationData

// @f4 0x14161a190  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_BoundAnimationData {
// BSTScatterTableBase_RemoveAtImpl_BoundAnimationData: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BoundAnimationData(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_BoundAnimationData(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_BoundAnimationData(void* const& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BoundAnimationData(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BoundAnimationData

// @f4 0x14161a220  bscore/BSTScatterTable.h:1030
namespace ns_BSTScatterTableBase_ReserveImpl_SubgraphIdentifier {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void BSTScatterTableBase_ReserveImpl_SubgraphIdentifier(SlotTable* table, uint32_t auiSize)
{
    if (auiSize == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < auiSize) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Slot* slots = static_cast<Slot*>(MemoryManager_Instance_cbuffer.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_SubgraphIdentifier

// @f4 0x14161a2e0  bscore/BSTScatterTable.h:1030
namespace ns_BSTScatterTableBase_ReserveImpl_LoadedGraphData {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void BSTScatterTableBase_ReserveImpl_LoadedGraphData(SlotTable* table, uint32_t auiSize)
{
    if (auiSize == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < auiSize) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Slot* slots = static_cast<Slot*>(MemoryManager_Instance_cbuffer.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_LoadedGraphData

// @f4 0x14161a3a0  bscore/BSTScatterTable.h:1030
namespace ns_BSTScatterTableBase_ReserveImpl_AnimationClipDataSingleton {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void BSTScatterTableBase_ReserveImpl_AnimationClipDataSingleton(SlotTable* table, uint32_t auiSize)
{
    if (auiSize == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < auiSize) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Slot* slots = static_cast<Slot*>(MemoryManager_Instance_cbuffer.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_AnimationClipDataSingleton

// @f4 0x14161a530  bscore/BSTArray.inl:451
namespace ns_BSTArray_AnimBoundDataTemp_BSScrapArrayAllocator_SetAllocSize {
struct Anonymous_namespace_AnimBoundDataTemp;  // `anonymous_namespace'::AnimBoundDataTemp
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<`anonymous_namespace'::AnimBoundDataTemp, BSScrapArrayAllocator>
struct Anonymous_namespace_AnimBoundDataTempArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void Anonymous_namespace_AnimBoundDataTempArrayScrap::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 112  /* sizeof(`anonymous_namespace'::AnimBoundDataTemp) */);
}
}   // namespace ns_BSTArray_AnimBoundDataTemp_BSScrapArrayAllocator_SetAllocSize

// @f4 0x14161a5d0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_SubgraphIdentifier_SubgraphClipData_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_SubgraphClipData(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_SubgraphIdentifier_SubgraphClipData_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_SubgraphClipData(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_SubgraphIdentifier_SubgraphClipData_BSTScatterTableHeapAllocator

// @f4 0x14161a720  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BoundAnimationData_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BoundAnimationData(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSFixedString_BoundAnimationData_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BoundAnimationData(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BoundAnimationData_BSTScatterTableHeapAllocator

// @f4 0x14161a870  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_LoadedGraphData_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_LoadedGraphData(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSFixedString_LoadedGraphData_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_LoadedGraphData(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_LoadedGraphData_BSTScatterTableHeapAllocator

// @f4 0x14161a9c0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_ClipGeneratorData_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_ClipGeneratorData(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSFixedString_ClipGeneratorData_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ClipGeneratorData(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_ClipGeneratorData_BSTScatterTableHeapAllocator

// @f4 0x14161ab10  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSTTuple_AnimationClipDataSingleton_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSTTuple_float(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSTTuple_AnimationClipDataSingleton_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTTuple_float(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSTTuple_AnimationClipDataSingleton_2

// @f4 0x14161ac60  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_AnimationClipDataSingleton_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_AnimationClipDataSingleton_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_BSTScatterTableHeapAllocator(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_AnimationClipDataSingleton_2

// @f4 0x14161adb0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_SubgraphIdentifier_SubgraphClipData_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_SubgraphIdentifier_SubgraphClipData_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_SubgraphClipData(HashMap* map);

void BSTScatterTableBase_SetAtImpl_SubgraphIdentifier_SubgraphClipData_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_SubgraphIdentifier_SubgraphClipData_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_SubgraphClipData(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_SubgraphIdentifier_SubgraphClipData_BSTScatterTableHeapAllocator

// @f4 0x14161ae40  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BoundAnimationData_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_BoundAnimationData_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BoundAnimationData(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BoundAnimationData_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_BoundAnimationData_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BoundAnimationData(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BoundAnimationData_BSTScatterTableHeapAllocator

// @f4 0x14161aed0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_LoadedGraphData_BSTScatterTableHeapAllocator {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);

struct PointerTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool BSTScatterTableKernel_SetAt_BSFixedString_LoadedGraphData_NoOpPreviousValueFunctor(Entry* storage, uint32_t hash, const void* const& key,
                       void* const& value, bool* inserted);
    void BSTScatterTableBase_Rehash_LoadedGraphData();
    void BSTScatterTableBase_SetAtImpl_BSFixedString_LoadedGraphData_BSTScatterTableHeapAllocator(const void* const& key, void* const& value);
};

void PointerTable::BSTScatterTableBase_SetAtImpl_BSFixedString_LoadedGraphData_BSTScatterTableHeapAllocator(const void* const& aKey, void* const& aValue)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC_uint64(&hashValue, aKey, 0);
    const uint32_t hash = hashValue;
    bool functor;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_LoadedGraphData_NoOpPreviousValueFunctor(entries, hash, aKey, aValue, &functor))
        BSTScatterTableBase_Rehash_LoadedGraphData();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_LoadedGraphData_BSTScatterTableHeapAllocator

// @f4 0x14161af60  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_ClipGeneratorData_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_ClipGeneratorData_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_ClipGeneratorData(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_ClipGeneratorData_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_ClipGeneratorData_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_ClipGeneratorData(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_ClipGeneratorData_BSTScatterTableHeapAllocator

// @f4 0x14161aff0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSTTuple_AnimationClipDataSingleton_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSTTuple_AnimationClipDataSingleton(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSTTuple_float(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSTTuple_AnimationClipDataSingleton_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSTTuple_AnimationClipDataSingleton(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSTTuple_float(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSTTuple_AnimationClipDataSingleton_2

// @f4 0x14161b080  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_AnimationClipDataSingleton(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFixedString_BSTScatterTableHeapAllocator(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_AnimationClipDataSingleton(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSFixedString_BSTScatterTableHeapAllocator(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSTScatterTableHeapAllocator

// @f4 0x14161b3b0  bscore/BSTArray.inl:1300
namespace ns_BSTArray_BSTTuple_float_BSFixedString_BSScrapArrayAllocator_Swap {
// BSTArray_BSTTuple_float_BSFixedString_BSScrapArrayAllocator_Swap: swaps two 16-byte entries of the array through a temporary buffer.

struct Entry16
{
    unsigned char data[0x10];
};

void BSTArrayInternal_SwapElements(void* a_first, void* a_second, void* a_scratch, unsigned int a_size);

struct Entry16List
{
    void BSTArray_BSTTuple_float_BSFixedString_BSScrapArrayAllocator_Swap(unsigned int a_first, unsigned int a_second);

    void* unk00;
    Entry16* entries;
};

void Entry16List::BSTArray_BSTTuple_float_BSFixedString_BSScrapArrayAllocator_Swap(unsigned int aiIndex1, unsigned int aiIndex2)
{
    Entry16 scratch;
    BSTArrayInternal_SwapElements(&entries[aiIndex1], &entries[aiIndex2], &scratch, sizeof(Entry16));
}
}   // namespace ns_BSTArray_BSTTuple_float_BSFixedString_BSScrapArrayAllocator_Swap

// @f4 0x14161b4c0  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_BSTTuple_float_BSFixedString_16_Swap {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_BSTTuple_float_BSFixedString_16_Swap(void* apItem1, void* apItem2)
{
	char tempBuffer[16];
	BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, 16);
}
}   // namespace ns_BSTArrayInternal_SwapItems_BSTTuple_float_BSFixedString_16_Swap

// @f4 0x142adff10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationClipDataSingleton {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationClipDataSingleton();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AnimationClipDataSingleton()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationClipDataSingleton);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationClipDataSingleton

// @f4 0x142adff20  bscore/bscoremath.h:47
namespace ns_init_DEG_15_AnimationClipDataSingleton {
extern float DEG_1_AnimationClipDataSingleton;
extern float DEG_15_AnimationClipDataSingleton;

// Derives one global setting from another at startup.
void init_DEG_15_AnimationClipDataSingleton()
{
    DEG_15_AnimationClipDataSingleton = DEG_1_AnimationClipDataSingleton * 15.0f;
}
}   // namespace ns_init_DEG_15_AnimationClipDataSingleton

// @f4 0x142adff40  bscore/bscoremath.h:44
namespace ns_init_DEG_1_AnimationClipDataSingleton {
extern float DEG_TO_RAD_AnimationClipDataSingleton;
extern float DEG_1_AnimationClipDataSingleton;

void init_DEG_1_AnimationClipDataSingleton()
{
    DEG_1_AnimationClipDataSingleton = DEG_TO_RAD_AnimationClipDataSingleton;
}
}   // namespace ns_init_DEG_1_AnimationClipDataSingleton

// @f4 0x142adff60  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AnimationClipDataSingleton {
extern unsigned char EmptyIdentifierSC_AnimationClipDataSingleton[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AnimationClipDataSingleton()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AnimationClipDataSingleton, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AnimationClipDataSingleton

// @f4 0x142adff70  bsanimation/AnimationClipDataSingleton.cpp:77
namespace ns_init_SingleAnimationFilenameSC {
extern unsigned char SingleAnimationFilenameSC[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_SingleAnimationFilenameSC();

void init_SingleAnimationFilenameSC()
{
    BSFixedString_ctor_char(SingleAnimationFilenameSC, "Meshes/AnimTextData/BehaviorClipInformationAndSubgraphAnimationOffsetsSingleFile.txt");
    atexit_atonexit(atexit_SingleAnimationFilenameSC);
}
}   // namespace ns_init_SingleAnimationFilenameSC

// @f4 0x142adffa0  bsanimation/AnimationClipDataSingleton.cpp:80
namespace ns_init_SubgraphClipDataDBDataNameSC {
class BSFixedString;
extern BSFixedString SubgraphClipDataDBDataNameSC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_SubgraphClipDataDBDataNameSC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "SubgraphClipDataDBDataName" string literal.
void InitializeSubgraphClipDataDBDataNameFixedString()
{
    BSFixedString_ctor_char(&SubgraphClipDataDBDataNameSC, "SubgraphClipDataDBDataName");
    atexit_atonexit(atexit_SubgraphClipDataDBDataNameSC);
}
}   // namespace ns_init_SubgraphClipDataDBDataNameSC

// @f4 0x142adffd0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationClipDataSingleton {
extern float DEG_15_AnimationClipDataSingleton;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationClipDataSingleton;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationClipDataSingleton()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationClipDataSingleton = DEG_15_AnimationClipDataSingleton;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationClipDataSingleton

// @f4 0x142adfff0  bsanimation/AnimationClipDataSingleton.cpp:1391
namespace ns_init_registerASubgraphAndOffsetDBData {
extern unsigned char atexit_registerASubgraphAndOffsetDBData[];
extern unsigned char AutoRegisterCreator_vftable_SubgraphAndOffsetDBData[];
extern unsigned char registerASubgraphAndOffsetDBData[];
extern unsigned char SubgraphClipDataDBDataNameSC[];
unsigned char BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB(__int64, __int64, int, __int64, __int64, __int64);
__int64 BSTSingletonImplicit_QInstance_BSAnimationDBData();
void BSTScatterTableBase_Rehash_BSAnimationDBData(__int64);
void BSCRC32_GenerateCRC_uint64(__int64, __int64, int);

void init_registerASubgraphAndOffsetDBData(void)
{
    {
        __int64 v1003;
        __int64 v_lh2;
        __int64 bSAnimationDBData;
        __int64 v1017;
        __int64 v1018;
        unsigned int v1019;
        __int64 v1020;
        unsigned int v1034;
        int v_lh1;
        __int64 v1035;
        __int64 v1036;
        __int64 v1037;
        unsigned int v1038;
        __int64 v1039;
        __int64 v1040;
        unsigned char bShkbHkxDB;
        __int64 v1054;
        __int64 v1068;
        __int64 v1069;
        __int64 v1070;
        __int64 v1071;
        unsigned int v1072;
        __int64 v1073;
        unsigned char bShkbHkxDB2;
        char v_lh0;
        v1003 = (__int64)((__int64)registerASubgraphAndOffsetDBData);
        v_lh2 = (__int64)(v1003);
        bSAnimationDBData = (__int64)BSTSingletonImplicit_QInstance_BSAnimationDBData();
        v1017 = (__int64)((__int64)(*(__int64*)SubgraphClipDataDBDataNameSC));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(bSAnimationDBData + (__int64)8);
        BSCRC32_GenerateCRC_uint64((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 792));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)SubgraphClipDataDBDataNameSC);
        v1038 = (unsigned int)(v1034);
        v1039 = (__int64)((__int64)&v_lh2);
        v1040 = (__int64)(v1020);
        bShkbHkxDB = (unsigned char)BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB((__int64)(v1040), (__int64)(v1035), (int)((int)(v1038)), (__int64)(v1037), (__int64)(v1039), (__int64)(v1036));
        if (bShkbHkxDB == (unsigned char)0) {
            do {
                v1054 = (__int64)(v1020);
                BSTScatterTableBase_Rehash_BSAnimationDBData((__int64)(v1054));
                v1068 = (__int64)(*(__int64*)((char*)(v1020) + 792));
                v1069 = (__int64)((__int64)&v_lh0);
                v1070 = (__int64)((__int64)&v_lh2);
                v1071 = (__int64)((__int64)SubgraphClipDataDBDataNameSC);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                bShkbHkxDB2 = (unsigned char)BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (bShkbHkxDB2 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)AutoRegisterCreator_vftable_SubgraphAndOffsetDBData);
    __int64 v1088 = (__int64)((__int64)atexit_registerASubgraphAndOffsetDBData);
    *(__int64*)registerASubgraphAndOffsetDBData = (__int64)(v1087);
    atexit((void (*)())v1088);
}
}   // namespace ns_init_registerASubgraphAndOffsetDBData

// @f4 0x142bfc0b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationClipDataSingleton {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationClipDataSingleton()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationClipDataSingleton

// @f4 0x142bfc0c0
namespace ns_atexit_SingleAnimationFilenameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SingleAnimationFilenameSC;
void BSFixedString_dtor(void *object);

void atexit_SingleAnimationFilenameSC() { BSFixedString_dtor(&SingleAnimationFilenameSC); }
}   // namespace ns_atexit_SingleAnimationFilenameSC

// @f4 0x142bfc0d0
namespace ns_atexit_SubgraphClipDataDBDataNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SubgraphClipDataDBDataNameSC;
void BSFixedString_dtor(void *object);

void atexit_SubgraphClipDataDBDataNameSC() { BSFixedString_dtor(&SubgraphClipDataDBDataNameSC); }
}   // namespace ns_atexit_SubgraphClipDataDBDataNameSC

// @f4 0x142bfc0e0
namespace ns_atexit_registerASubgraphAndOffsetDBData {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSAnimationDBData_vftable;
extern void* registerASubgraphAndOffsetDBData;

void atexit_registerASubgraphAndOffsetDBData()
{
    registerASubgraphAndOffsetDBData = &IBSTCreator_BSAnimationDBData_vftable;
}
}   // namespace ns_atexit_registerASubgraphAndOffsetDBData
