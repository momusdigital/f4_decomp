// Functions of game/interface/PipboyMapData in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>
#include <functional>
#include "shared/IPipboyThrottledValue.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/TESObjectCELL.h"
#include "TESForm.h"
#include "shared/HandleManager.h"
#include "shared/BSTScatterTableBase.h"
#include "types/PipboyThrottleManager.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/BSCriticalSection.h"
#include "shared/BSPrecisionTimer.h"

// @f4 0x140c25940  game/interface/PipboyMapData.cpp:401
namespace ns_PipboyMapData_UpdatePlayerMarkerRotation {
// src: PC_PDB_2019 0x140c25940

extern "C" {
void __declspec(dllimport) EnterCriticalSection(void* lock);
void __declspec(dllimport) LeaveCriticalSection(void* lock);
float fmodf(float value, float base);
}

template <class T>
class PipboyPrimitiveValue {
public:
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void slot04() {}
    virtual void slot05() {}
    virtual void OnChanged() {}
    char reserved[0x10];
    T value;
};

class PipboyObject {
public:
    template <class T>
    T* GetMember(const BSFixedString& key);
};


struct PlayerCamera {
    char reserved[0x194];
    float yaw;
};

struct MapDataSingleton {
    char reserved[0xb8];
    TESObjectCELL* cell;
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern const float RAD_TO_DEG_PipboyMapData;
extern const float real_43b40000;
extern BSFixedString PipboyMapData_MarkerRotationKeySC;
extern MapDataSingleton* pPlayer_2;

class PipboyMapData {
    char reserved0[0x60];
    char criticalSection[0x28];
    char reserved1[0x170];
    PipboyObject* pLocalPlayerMarker;
    PipboyObject* pWorldPlayerMarker;

    void UpdatePlayerMarkerRotation();
};

void PipboyMapData::UpdatePlayerMarkerRotation()
{
    TESObjectCELL* cell = pPlayer_2->cell;
    if (!cell)
        return;

    float rotation = BSTSingletonSDMBase_pinstanceS_PlayerCamera->yaw;
    rotation += cell->GetNorthRotation();
    rotation *= RAD_TO_DEG_PipboyMapData;

    const float fullCircle = real_43b40000;
    if (rotation > fullCircle)
        rotation = fmodf(rotation, fullCircle);
    else if (!(rotation >= 0.0f))
        rotation = fmodf(rotation, fullCircle) + fullCircle;

    void* lock = &criticalSection;
    EnterCriticalSection(lock);

    PipboyPrimitiveValue<float>* localMarker =
        pLocalPlayerMarker->GetMember<PipboyPrimitiveValue<float> >(PipboyMapData_MarkerRotationKeySC);
    if (rotation != localMarker->value) {
        localMarker->value = rotation;
        localMarker->OnChanged();
    }

    PipboyPrimitiveValue<float>* worldMarker =
        pWorldPlayerMarker->GetMember<PipboyPrimitiveValue<float> >(PipboyMapData_MarkerRotationKeySC);
    if (rotation != worldMarker->value) {
        worldMarker->value = rotation;
        worldMarker->OnChanged();
    }

    if (lock)
        LeaveCriticalSection(lock);
}
}   // namespace ns_PipboyMapData_UpdatePlayerMarkerRotation

// @f4 0x140c26200  game/interface/PipboyMapData.cpp:511
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PipboyMapData_UpdateDoorVisibility {
#define NIPOINT3_SPECIAL_MEMBERS

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : m_handle(arOther.m_handle) {}

    uint32_t m_handle;          // 00
};




// src: symbol map (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk30[20];         // not identified yet
    NiPoint3 kLocation;         // d0
};

// src: symbol map (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    T* operator->() const { return m_pObject; }

    T* m_pObject;               // 00
};


// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
     __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arSmartPointer);
};

// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    uint64_t pData;             // 00
};

namespace BSCRC32
{
    // src: symbol map (BSCRC32::GenerateCRC)
    void GenerateCRC(uint32_t& aruiCRC, uint64_t auiData, uint32_t auiSeed);
}

// src: PC_PDB_2019 0x140c26200 (PipboyValue)
class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual void GetType();
    // src: reasoned name (slot 5, marks the value as changed)
    virtual void MarkDirty();

    uint64_t unk08[2];          // not identified yet
};

// src: symbol map (PipboyPrimitiveValue<T>)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    // src: reasoned name (stores a new value and reports the change)
    void SetValue(const T& arValue)
    {
        if (Value != arValue)
        {
            Value = arValue;
            MarkDirty();
        }
    }

    T Value;                    // 18
};

// src: PC_PDB_2019 0x140c26200 (BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable>)
template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key first;              // 00
        Value second;           // 08
        Entry* pNext;           // 10
    };

    Entry* Search(Entry* pEntry, Key aKey) const
    {
        do
        {
            if (pEntry->first == aKey)
                return pEntry;
            pEntry = pEntry->pNext;
            if (!pEntry)
                return nullptr;
        } while (pEntry != pSentinel);
        return nullptr;
    }

    Entry* Find(const Key& arKey) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey.pData, 0);
        if (!pTable)
            return nullptr;
        Entry* pEntry = &pTable[uiHash & (uiCapacity - 1)];
        if (!pEntry || !pEntry->pNext)
            return nullptr;
        return Search(pEntry, arKey);
    }

    uint64_t unk00;             // not identified yet
    uint32_t unk08;             // not identified yet
    uint32_t uiCapacity;        // 0c
    uint64_t unk10;             // not identified yet
    Entry* pSentinel;           // 18
    uint64_t unk20;             // not identified yet
    Entry* pTable;              // 28
};

// src: PC_PDB_2019 0x140c26200 (PipboyObject)
class PipboyObject : public PipboyValue
{
public:
    // src: reasoned name (returns the member stored under the name, or null)
    template <class T>
    T* GetMember(const BSFixedString& arName) const
    {
        PipboyValue* pValue = nullptr;
        BSTHashMap<BSFixedString, PipboyValue*>::Entry* pEntry = MemberMap.Find(arName);
        if (pEntry)
            pValue = pEntry->second;
        return static_cast<T*>(pValue);

    }

    BSTHashMap<BSFixedString, PipboyValue*> MemberMap;  // 18
};

template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage, class Policy, class Allocator, int N>
struct BSTScatterTableTraits;

// src: symbol map (BSTScatterTableBase<...>)

template <class Key, class Value, class Storage, class Policy, class Allocator, int N>
class BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Storage, Policy, Allocator, N> >
{
protected:
    bool QContainsKeyImpl(const Key& arKey) const;

    uint64_t unk00[6];          // not identified yet
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 0x140c26200 (the map type of PipboyMapData::LocalQuestMarkers)
class QuestMarkerMap
    : public BSTScatterTableBase<BSTScatterTableTraits<
          ObjectRefHandle, PipboyObject*, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<ObjectRefHandle>,
          BSTScatterTableHeapAllocator<
              BSTScatterTableEntry<ObjectRefHandle, PipboyObject*, BSTScatterTableDefaultKVStorage> >,
          8> >
{
public:
    // src: reasoned name (true when the key is in the map)
    bool contains(const ObjectRefHandle& arKey) const { return QContainsKeyImpl(arKey); }
};

// src: symbol map (TESObjectCELL)
class TESObjectCELL
{
public:
    static int GetSeenValue(const NiPoint3& arLocation);
};

extern TESObjectREFR* pPlayer_2;
extern BSFixedString PipboyMapData_MarkerPositionYKeySC;
extern BSFixedString PipboyMapData_MarkerPositionXKeySC;
extern BSFixedString PipboyMapData_MarkerVisibleKeySC;
extern float fDoorMarkerHeightDiffLimit_uValue_str;

// src: PC_PDB_2019 0x140c26200 (PipboyMapData)
class PipboyMapData
{
public:
    uint64_t unk000[48];        // not identified yet
    uint64_t unk180;            // not identified yet
    QuestMarkerMap LocalQuestMarkers;   // 188

private:
    void UpdateDoorVisibility(PipboyObject& arDoorMarker, ObjectRefHandle aDoorRefrHandle);
};

// Shows a door marker on the local map only when its cell spot has been seen, it is not
// already a quest marker and the door is close to the player's height.
// src: PC_PDB_2019 0x140c26200
void PipboyMapData::UpdateDoorVisibility(PipboyObject& arDoorMarker, ObjectRefHandle aDoorRefrHandle)
{
    NiPointer<TESObjectREFR> spDoorObjectRefr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aDoorRefrHandle,
                                                                                   spDoorObjectRefr);
    float fY = arDoorMarker.GetMember<PipboyPrimitiveValue<float> >(PipboyMapData_MarkerPositionYKeySC)->Value;
    float fX = arDoorMarker.GetMember<PipboyPrimitiveValue<float> >(PipboyMapData_MarkerPositionXKeySC)->Value;
    TESObjectREFR* pDoor = spDoorObjectRefr.m_pObject;
    NiPoint3 doorPosition(fX, fY, pDoor->kLocation.z);


    bool bIsQuestMarker = LocalQuestMarkers.contains(aDoorRefrHandle);
    bool bSeen = TESObjectCELL::GetSeenValue(doorPosition) > 0;
    bool bVisible = !bIsQuestMarker && bSeen &&
                    fabsf(doorPosition.z - pPlayer_2->kLocation.z) <= fDoorMarkerHeightDiffLimit_uValue_str;
    arDoorMarker.GetMember<PipboyPrimitiveValue<bool> >(PipboyMapData_MarkerVisibleKeySC)->SetValue(bVisible);
    pDoor->DecRefCount();
}
}   // namespace ns_PipboyMapData_UpdateDoorVisibility
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140c27740  game/interface/PipboyMapData.cpp:774
namespace ns_PipboyMapData_UpdateMarkerPosition {
namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

class BSBinarySerializer;
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void ClearDirty();
    virtual void Serialize(BSBinarySerializer& serializer) = 0;
    virtual void SerializeChanges(BSBinarySerializer& serializer, bool full);
    virtual uint8_t GetType() const = 0;
    virtual void OnValueChanged();

private:
    uint32_t id;
    bool dirty;
    bool newValue;
    PipboyValue* parent;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    void SetValue(const T& newValue) {
        if (value != newValue) {
            value = newValue;
            OnValueChanged();
        }
    }

private:
    T value;
};

class BSTHashMap {
    struct Entry {
        BSFixedString key;
        PipboyValue* value;
        Entry* next;
    };

    __forceinline Entry* Find(const BSFixedString& key) const {
        Entry* found = nullptr;
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pData), 0);
        Entry* bucket = entries ? &entries[(capacity - 1) & hash] : nullptr;
        if (bucket && bucket->next) {
            do {
                if (bucket->key.pData == key.pData) {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket && bucket != end);
        }
        return found;
    }

public:
    template <class T>
    bool GetAt(const BSFixedString& key, T*& value) const {
        Entry* entry = Find(key);
        if (!entry) {
            return false;
        }
        value = static_cast<T*>(entry->value);
        return true;
    }

private:
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* end;
    uint64_t allocatorStorage;
    Entry* entries;
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& key) {
        PipboyPrimitiveValue<T>* value = nullptr;
        members.GetAt(key, value);
        return value;
    }

private:
    uint64_t memberState;
    BSTHashMap members;
};

template <>
PipboyPrimitiveValue<uint8_t>* PipboyObject::GetPrimitiveMember<uint8_t>(const BSFixedString& key);

extern BSFixedString PipboyMapData_MarkerPositionXKeySC; // X
extern BSFixedString PipboyMapData_MarkerPositionYKeySC; // Y
extern BSFixedString PipboyMapData_MarkerHeightStateKeySC; // Relative elevation
extern const float real_7f7fffff; // No reference elevation
extern const float fQuestMarkerZDiffThreshold_uValue_str; // Elevation tolerance

class PipboyMapData {
    static void UpdateMarkerPosition(PipboyObject& marker, const NiPoint3& position, float referenceHeight);
};

// src: PC_PDB_2019 0x140c27740
void PipboyMapData::UpdateMarkerPosition(PipboyObject& rMarker, const NiPoint3& rPosition, float afHeightReference) {
    rMarker.GetPrimitiveMember<float>(PipboyMapData_MarkerPositionXKeySC)->SetValue(rPosition.x);
    rMarker.GetPrimitiveMember<float>(PipboyMapData_MarkerPositionYKeySC)->SetValue(rPosition.y);

    if (afHeightReference != real_7f7fffff) {
        enum Elevation { Level = 1, Above = 2, Below = 3 };
        const float difference = rPosition.z - afHeightReference;
        const float tolerance = fQuestMarkerZDiffThreshold_uValue_str;
        uint8_t elevation;
        if (difference > tolerance) {
            elevation = Above;
        } else {
            elevation = difference < -tolerance ? Below : Level;
        }
        rMarker.GetPrimitiveMember<uint8_t>(PipboyMapData_MarkerHeightStateKeySC)->SetValue(elevation);
    }
}
}   // namespace ns_PipboyMapData_UpdateMarkerPosition

// @f4 0x140c27de0  game/interface/PipboyMapData.cpp:823
namespace ns_PipboyMapData_UpdateMapExtents {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(BSCriticalSection*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(BSCriticalSection*);

struct PipboyFloat {
    virtual ~PipboyFloat();
    virtual void CleanDirtyToGame();
    virtual void Serialize(void*);
    virtual void SerializeChanges(void*, bool);
    virtual unsigned char GetType();
    virtual void ValueChanged();
    unsigned id;
    bool dirtyGame, dirtyCompanion;
    void* parent;
    float value;

    void set(const float& next) {
        if (next != value) {
            value = next;
            ValueChanged();
        }
    }
};
struct PropertyEntry {
    const char* key;
    PipboyFloat* value;
    PropertyEntry* next;
};
extern void BSCRC32_GenerateCRC_uint64(unsigned* hash, const char* key, unsigned seed);
struct PipboyMembers {
    void* methods;
    unsigned id;
    bool dirtyGame, dirtyCompanion;
    void* parent;
    void* mapState;
    unsigned mapFlags, capacity, freeCount, lastFree;
    PropertyEntry* sentinel;
    void* allocator;
    PropertyEntry* entries;

    PropertyEntry* find(const char* const& key) const {
        unsigned hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        if (entries) {
            PropertyEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) break;
                    entry = entry->next;
                    if (entry && entry == sentinel) return 0;
                } while (entry);
                return entry;
            }
        }
        return 0;
    }
    void update(const char* const& key, const float& value) const throw() {
        PipboyFloat* field = 0;
        PropertyEntry* entry = find(key);
        if (entry) field = entry->value;
        field->set(value);
    }
};
struct PipboyDataGroup {
    void* groupState[12];
    BSCriticalSection lock;
};
struct BSCriticalSectionGuard {
    BSCriticalSection* section;
    explicit BSCriticalSectionGuard(BSCriticalSection& s) : section(&s) { EnterCriticalSection(section); }
    ~BSCriticalSectionGuard() { if (section) LeaveCriticalSection(section); }
};
struct MapPoint {
    float x, y;
};
extern const char *PipboyMapData_MapExtentsNorthWestXKeySC, *PipboyMapData_MapExtentsNorthWestYKeySC, *PipboyMapData_MapExtentsNorthEastXKeySC,
                  *PipboyMapData_MapExtentsNorthEastYKeySC, *PipboyMapData_MapExtentsSouthWestXKeySC, *PipboyMapData_MapExtentsSouthWestYKeySC;

// src: reasoned from the NWX, NWY, NEX, NEY, SWX and SWY property names
void UpdatePipboyMapCorners(PipboyDataGroup* group, PipboyMembers* arExtents,
                   const MapPoint& arNorthWest, const MapPoint& arNorthEast,
                   const MapPoint& arSouthWest) {
    BSCriticalSectionGuard scope(group->lock);
    arExtents->update(PipboyMapData_MapExtentsNorthWestXKeySC, arNorthWest.x);
    arExtents->update(PipboyMapData_MapExtentsNorthWestYKeySC, arNorthWest.y);
    arExtents->update(PipboyMapData_MapExtentsNorthEastXKeySC, arNorthEast.x);
    arExtents->update(PipboyMapData_MapExtentsNorthEastYKeySC, arNorthEast.y);
    arExtents->update(PipboyMapData_MapExtentsSouthWestXKeySC, arSouthWest.x);
    arExtents->update(PipboyMapData_MapExtentsSouthWestYKeySC, arSouthWest.y);
}
}   // namespace ns_PipboyMapData_UpdateMapExtents

// @f4 0x140c2bfe0  game/interface/pipboyprimitivethrottledvalue.h:89
namespace ns_PipboyPrimitiveThrottledValue_unsigned_char_ctor {
// src: PC_PDB_2019 0x140c2bfe0
// Game/Interface/PipboyMapData.cpp

class PipboyThrottleManager
{
public:
	void Register(IPipboyThrottledValue* apValue, unsigned int auiId);
};

class BSPrecisionTimer
{
public:
	BSPrecisionTimer() : iStartTime(0), iDuration(0) {}

	static __int64 GetTimer();

	__int64 iStartTime;
	__int64 iDuration;
};

extern float real_bf800000;
extern float BSPrecisionTimer_fFrequencyMS;

class PipboyValue
{
public:
	PipboyValue(PipboyValue* apParent);
	virtual ~PipboyValue();

	unsigned int GetId() const;

	unsigned int uiId;
	bool IsDirtyToGame;
	bool IsDirtyToCompanion;
	PipboyValue* pParentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
	PipboyPrimitiveValue(T aValue, PipboyValue* apParent) : PipboyValue(apParent), Value(aValue) {}
	virtual void Serialize(void** apData);

protected:
	virtual void OnValueChanged();

	T Value;
};

template <class T>
struct PipboyThrottleSettings
{
	PipboyThrottleSettings();

	float DelayMs;
	std::function<bool (T, T)> Predicate;
};

template <class T>
class PipboyPrimitiveThrottledValue : public PipboyPrimitiveValue<T>, public IPipboyThrottledValue
{
public:
	PipboyPrimitiveThrottledValue(PipboyThrottleManager& arManager, T aValue, PipboyValue* apParent, const PipboyThrottleSettings<T>& arSettings) throw();
	virtual void Update();

	PipboyThrottleManager& rManager;
	T LastCleanValue;
	BSPrecisionTimer LastUpdateTimer;
	float DelayMs;
	std::function<bool (T, T)> Predicate;
};

template <>
PipboyPrimitiveThrottledValue<unsigned char>::PipboyPrimitiveThrottledValue(PipboyThrottleManager& arManager, unsigned char aValue, PipboyValue* apParent, const PipboyThrottleSettings<unsigned char>& arSettings) throw() :
	PipboyPrimitiveValue<unsigned char>(aValue, apParent),
	rManager(arManager),
	LastCleanValue(aValue),
	DelayMs(arSettings.DelayMs),
	Predicate(arSettings.Predicate)
{
	rManager.Register(this, GetId());
	const float fDelayMs = DelayMs;
	if (fDelayMs != real_bf800000)
	{
		LastUpdateTimer.iStartTime = BSPrecisionTimer::GetTimer();
		LastUpdateTimer.iDuration = (__int64)(fDelayMs * BSPrecisionTimer_fFrequencyMS);
	}
}
}   // namespace ns_PipboyPrimitiveThrottledValue_unsigned_char_ctor

// @f4 0x140c2c0d0  game/interface/pipboyprimitivethrottledvalue.h:89
namespace ns_PipboyPrimitiveThrottledValue_float_ctor {
// src: PC_PDB_2019 0x140c2c0d0
// Game/Interface/PipboyMapData.cpp


class BSPrecisionTimer
{
public:
	BSPrecisionTimer() : iStartTime(0), iDuration(0) {}

	static __int64 GetTimer();

	__int64 iStartTime;
	__int64 iDuration;
};

extern float real_bf800000;
extern float BSPrecisionTimer_fFrequencyMS;

class PipboyValue
{
public:
	PipboyValue(PipboyValue* apParent);
	virtual ~PipboyValue();

	unsigned int GetId() const;

	unsigned int uiId;
	bool IsDirtyToGame;
	bool IsDirtyToCompanion;
	PipboyValue* pParentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
	PipboyPrimitiveValue(T aValue, PipboyValue* apParent) : PipboyValue(apParent), Value(aValue) {}
	virtual void Serialize(void** apData);

protected:
	virtual void OnValueChanged();

	T Value;
};

template <class T>
struct PipboyThrottleSettings
{
	PipboyThrottleSettings();

	float DelayMs;
	std::function<bool (T, T)> Predicate;
};

template <class T>
class PipboyPrimitiveThrottledValue : public PipboyPrimitiveValue<T>, public IPipboyThrottledValue
{
public:
	PipboyPrimitiveThrottledValue(PipboyThrottleManager& arManager, T aValue, PipboyValue* apParent, const PipboyThrottleSettings<T>& arSettings) throw();
	virtual void Update();

	PipboyThrottleManager& rManager;
	T LastCleanValue;
	BSPrecisionTimer LastUpdateTimer;
	float DelayMs;
	std::function<bool (T, T)> Predicate;
};

template <>
PipboyPrimitiveThrottledValue<float>::PipboyPrimitiveThrottledValue(PipboyThrottleManager& arManager, float aValue, PipboyValue* apParent, const PipboyThrottleSettings<float>& arSettings) throw() :
	PipboyPrimitiveValue<float>(aValue, apParent),
	rManager(arManager),
	LastCleanValue(aValue),
	DelayMs(arSettings.DelayMs),
	Predicate(arSettings.Predicate)
{
	rManager.Register(this, GetId());
	const float fDelayMs = DelayMs;
	if (fDelayMs != real_bf800000)
	{
		LastUpdateTimer.iStartTime = BSPrecisionTimer::GetTimer();
		LastUpdateTimer.iDuration = (__int64)(fDelayMs * BSPrecisionTimer_fFrequencyMS);
	}
}
}   // namespace ns_PipboyPrimitiveThrottledValue_float_ctor

// @f4 0x140c2c1b0  game/interface/pipboyprimitivethrottledvalue.h:89
namespace ns_PipboyPrimitiveThrottledValue_bool_ctor {
// src: PC_PDB_2019 0x140c2c1b0
// Game/Interface/PipboyMapData.cpp

class PipboyThrottleManager
{
public:
	void Register(IPipboyThrottledValue* apValue, unsigned int auiId);
};

class BSPrecisionTimer
{
public:
	BSPrecisionTimer() : iStartTime(0), iDuration(0) {}

	static __int64 GetTimer();

	__int64 iStartTime;
	__int64 iDuration;
};

extern float real_bf800000;
extern float BSPrecisionTimer_fFrequencyMS;

class PipboyValue
{
public:
	PipboyValue(PipboyValue* apParent);
	virtual ~PipboyValue();

	unsigned int GetId() const;

	unsigned int uiId;
	bool IsDirtyToGame;
	bool IsDirtyToCompanion;
	PipboyValue* pParentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
	PipboyPrimitiveValue(T aValue, PipboyValue* apParent) : PipboyValue(apParent), Value(aValue) {}
	virtual void Serialize(void** apData);

protected:
	virtual void OnValueChanged();

	T Value;
};

template <class T>
struct PipboyThrottleSettings
{
	PipboyThrottleSettings();

	float DelayMs;
	std::function<bool (T, T)> Predicate;
};

template <class T>
class PipboyPrimitiveThrottledValue : public PipboyPrimitiveValue<T>, public IPipboyThrottledValue
{
public:
	PipboyPrimitiveThrottledValue(PipboyThrottleManager& arManager, T aValue, PipboyValue* apParent, const PipboyThrottleSettings<T>& arSettings) throw();
	virtual void Update();

	PipboyThrottleManager& rManager;
	T LastCleanValue;
	BSPrecisionTimer LastUpdateTimer;
	float DelayMs;
	std::function<bool (T, T)> Predicate;
};

template <>
PipboyPrimitiveThrottledValue<bool>::PipboyPrimitiveThrottledValue(PipboyThrottleManager& arManager, bool aValue, PipboyValue* apParent, const PipboyThrottleSettings<bool>& arSettings) throw() :
	PipboyPrimitiveValue<bool>(aValue, apParent),
	rManager(arManager),
	LastCleanValue(aValue),
	DelayMs(arSettings.DelayMs),
	Predicate(arSettings.Predicate)
{
	rManager.Register(this, GetId());
	const float fDelayMs = DelayMs;
	if (fDelayMs != real_bf800000)
	{
		LastUpdateTimer.iStartTime = BSPrecisionTimer::GetTimer();
		LastUpdateTimer.iDuration = (__int64)(fDelayMs * BSPrecisionTimer_fFrequencyMS);
	}
}
}   // namespace ns_PipboyPrimitiveThrottledValue_bool_ctor

// @f4 0x140c30340  game/interface/pipboyprimitivethrottledvalue.h:108
namespace ns_PipboyPrimitiveThrottledValue_unsigned_char_Update {
// addr: 0x140c304d0
// src: public symbol PC_PDB_2019 0x140c304d0
// PipboyPrimitiveThrottledValue<bool>::Update()

extern float real_bf800000;
extern float BSPrecisionTimer_fFrequencyMS;

// BSPrecisionTimer::GetTimer
extern __int64 BSPrecisionTimer_GetTimer();



class PipboyValue
{
public:
    virtual ~PipboyValue();

    void* pParent;
    unsigned int uiID;
    bool bDirty;
};

void PipboyValue_SetDirtyToCompanion(PipboyValue* pValue);

class PipboyPrimitiveValueBool : public PipboyValue
{
public:
    bool Value;
};

class IPipboyThrottledValue
{
public:
    virtual void PipboyPrimitiveThrottledValue_unsigned_char_Update() = 0;
};

class BoolPredicateImpl
{
public:
    virtual void Copy();
    virtual void Move();
    virtual bool Call(bool& a, bool& b);
};

class BoolPredicate
{
public:
    bool operator()(bool a, bool b) const
    {
        if (!pImpl)
            std::_Xbad_function_call();
        return pImpl->Call(a, b);
    }
    bool IsSet() const { return pImpl != 0; }

    void* aSpace[3];
    BoolPredicateImpl* pImpl;
};

class PipboyPrimitiveThrottledValueBool : public PipboyPrimitiveValueBool, public IPipboyThrottledValue
{
public:
    virtual void PipboyPrimitiveThrottledValue_unsigned_char_Update();

    PipboyThrottleManager* rManager;
    bool LastCleanValue;
    BSPrecisionTimer LastUpdateTimer;
    float DelayMs;
    BoolPredicate Predicate;
};

class TimerHelper
{
public:
    static void Start(BSPrecisionTimer& t, float fDelay)
    {
        t.iStartTime = BSPrecisionTimer_GetTimer();
        t.iTargetTime = (__int64)(BSPrecisionTimer_fFrequencyMS * fDelay);
    }
};

void PipboyPrimitiveThrottledValueBool::PipboyPrimitiveThrottledValue_unsigned_char_Update()
{
    bool bValue;
    if (DelayMs != real_bf800000
        && BSPrecisionTimer_GetTimer() - LastUpdateTimer.iStartTime > LastUpdateTimer.iTargetTime
        && LastCleanValue != Value) {
        LastCleanValue = Value;
        TimerHelper::Start(LastUpdateTimer, DelayMs);
        PipboyValue_SetDirtyToCompanion(this);
    } else if (Predicate.IsSet() && Predicate(LastCleanValue, Value)) {
        bValue = Value;
        float fDelay = DelayMs;
        if (fDelay != real_bf800000) {
            LastCleanValue = bValue;
            TimerHelper::Start(LastUpdateTimer, fDelay);
        } else {
            LastCleanValue = bValue;
        }
        PipboyValue_SetDirtyToCompanion(this);
    }
}
}   // namespace ns_PipboyPrimitiveThrottledValue_unsigned_char_Update

// @f4 0x140c30400  game/interface/pipboyprimitivethrottledvalue.h:108
namespace ns_PipboyPrimitiveThrottledValue_float_Update {
extern const float real_bf800000;
extern float BSPrecisionTimer_fFrequencyMS;

uint64_t BSPrecisionTimer_GetTimer();
void PipboyValue_SetDirtyToCompanion(void* owner);

struct Inner {
    uint8_t gap0[0x10];
    union {
        float currentValue;
        uint32_t currentBits;
    };
    uint64_t position;
    uint64_t duration;
    float rate;
    uint8_t gap1[4];
    std::function<bool(float, float)> predicate;
};

// PipboyPrimitiveThrottledValue<float>::Update  // src: PC_PDB_2019 0x140c30400
void PipboyPrimitiveThrottledValue_float_Update(Inner* self)
{
    float delay;

    if (self->rate != real_bf800000 &&
        (int64_t)(BSPrecisionTimer_GetTimer() - self->position) > (int64_t)self->duration)
    {
        float target = *(float*)((char*)self - 8);
        if (target != self->currentValue)
        {
            delay = self->rate;
            self->currentValue = target;
            goto updateTimer;
        }
    }

    if (self->predicate)
    {
        if (self->predicate(self->currentValue, *(float*)((char*)self - 8)))
        {
            uint32_t bits = *(uint32_t*)((char*)self - 8);
            delay = self->rate;
            if (delay == real_bf800000)
            {
                self->currentBits = bits;
                goto markDirty;
            }
            self->currentBits = bits;
            goto updateTimer;
        }
    }
    goto done;

updateTimer:
    self->position = BSPrecisionTimer_GetTimer();
    self->duration = (int64_t)(float)(BSPrecisionTimer_fFrequencyMS * delay);

markDirty:
    PipboyValue_SetDirtyToCompanion((char*)self - 0x20);

done:
    ;
}
}   // namespace ns_PipboyPrimitiveThrottledValue_float_Update

// @f4 0x140c304d0  game/interface/pipboyprimitivethrottledvalue.h:108
namespace ns_PipboyPrimitiveThrottledValue_bool_Update {
// addr: 0x140c304d0
// src: public symbol PC_PDB_2019 0x140c304d0
// PipboyPrimitiveThrottledValue<bool>::Update()

extern float real_bf800000;
extern float BSPrecisionTimer_fFrequencyMS;

// BSPrecisionTimer::GetTimer
extern __int64 BSPrecisionTimer_GetTimer();



class PipboyValue
{
public:
    virtual ~PipboyValue();

    void* pParent;
    unsigned int uiID;
    bool bDirty;
};

void PipboyValue_SetDirtyToCompanion(PipboyValue* pValue);

class PipboyPrimitiveValueBool : public PipboyValue
{
public:
    bool Value;
};

class IPipboyThrottledValue
{
public:
    virtual void PipboyPrimitiveThrottledValue_bool_Update() = 0;
};

class BoolPredicateImpl
{
public:
    virtual void Copy();
    virtual void Move();
    virtual bool Call(bool& a, bool& b);
};

class BoolPredicate
{
public:
    bool operator()(bool a, bool b) const
    {
        if (!pImpl)
            std::_Xbad_function_call();
        return pImpl->Call(a, b);
    }
    bool IsSet() const { return pImpl != 0; }

    void* aSpace[3];
    BoolPredicateImpl* pImpl;
};

class PipboyPrimitiveThrottledValueBool : public PipboyPrimitiveValueBool, public IPipboyThrottledValue
{
public:
    virtual void PipboyPrimitiveThrottledValue_bool_Update();

    PipboyThrottleManager* rManager;
    bool LastCleanValue;
    BSPrecisionTimer LastUpdateTimer;
    float DelayMs;
    BoolPredicate Predicate;
};

class TimerHelper
{
public:
    static void Start(BSPrecisionTimer& t, float fDelay)
    {
        t.iStartTime = BSPrecisionTimer_GetTimer();
        t.iTargetTime = (__int64)(BSPrecisionTimer_fFrequencyMS * fDelay);
    }
};

void PipboyPrimitiveThrottledValueBool::PipboyPrimitiveThrottledValue_bool_Update()
{
    bool bValue;
    if (DelayMs != real_bf800000
        && BSPrecisionTimer_GetTimer() - LastUpdateTimer.iStartTime > LastUpdateTimer.iTargetTime
        && LastCleanValue != Value) {
        LastCleanValue = Value;
        TimerHelper::Start(LastUpdateTimer, DelayMs);
        PipboyValue_SetDirtyToCompanion(this);
    } else if (Predicate.IsSet() && Predicate(LastCleanValue, Value)) {
        bValue = Value;
        float fDelay = DelayMs;
        if (fDelay != real_bf800000) {
            LastCleanValue = bValue;
            TimerHelper::Start(LastUpdateTimer, fDelay);
        } else {
            LastCleanValue = bValue;
        }
        PipboyValue_SetDirtyToCompanion(this);
    }
}
}   // namespace ns_PipboyPrimitiveThrottledValue_bool_Update

// @f4 0x140c30970  VC/functional:239
extern float real_40a00000;

bool std_Func_impl_Do_call_lambda_b1f3e94a(void* object, const float& firstValue, const float& secondValue)
{
    return fabsf(secondValue - firstValue) > real_40a00000;
}

// @f4 0x140c30990  VC/functional:239
// std_Func_impl_Do_call_lambda_c0f98d04: std::function call operator of a captured-threshold lambda: true when the two
// values differ by more than the threshold.

struct ThresholdLambda
{
    bool std_Func_impl_Do_call_lambda_c0f98d04(const float& a_first, const float& a_second) const;

    void* vtable;
    float threshold;
};

bool ThresholdLambda::std_Func_impl_Do_call_lambda_c0f98d04(const float& a_first, const float& a_second) const
{
    return fabsf(a_second - a_first) > threshold;
}

// @f4 0x140c309b0  VC/functional:239
extern float real_41700000;

bool std_Func_impl_Do_call_lambda_d254e71f(void* object, const float& firstValue, const float& secondValue)
{
    return fabsf(secondValue - firstValue) > real_41700000;
}

// @f4 0x140c309d0  VC/functional:239
extern float real_43160000;

bool std_Func_impl_Do_call_lambda_ed11d247(void* object, const float& firstValue, const float& secondValue)
{
    return fabsf(secondValue - firstValue) > real_43160000;
}
