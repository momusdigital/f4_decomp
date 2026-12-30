// Functions of game/interface/PipboyRadioData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "shared/FixedString.h"
#include "shared/PipboyDataGroup.h"
#include "BSTEventSource.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140c4bb20  game/interface/PipboyRadioData.cpp:113
namespace ns_PipboyRadioData_ProcessEvent_PipboyFrequencyDetectionEvent {
namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint64_t auiData, uint32_t auiSeed);
}

class BSFixedStringCS {
public:
    __declspec(nothrow) BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();
    __declspec(nothrow) BSFixedStringCS& operator=(const BSFixedStringCS& arRHS);
    bool operator==(const BSFixedStringCS& arRHS) const { return data == arRHS.data; }
    bool operator!=(const BSFixedStringCS& arRHS) const { return data != arRHS.data; }
    const char* data;
};

class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual void GetType();
    __declspec(nothrow) virtual void SetDirty();

    uint32_t uiID;
    PipboyValue* pParentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    __declspec(nothrow) void SetValue(const T& aValue)
    {
        if (!(Value == aValue)) {
            Value = aValue;
            SetDirty();
        }
    }

    T Value;
};

template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    Entry* Find(const K& key) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, (uint64_t)key.data, 0);
        if (!pTable)
            return 0;
        Entry* entry = pTable + (uiHash & (uiSize - 1));
        if (!entry || !entry->pNext)
            return 0;
        Entry* result = 0;
        do {
            if (entry->key == key) {
                result = entry;
                break;
            }
            entry = entry->pNext;
            if (!entry)
                break;
        } while (entry != pSentinel);
        return result;
    }

    bool GetValue(const K& key, V& value) const
    {
        Entry* entry = Find(key);
        if (entry) {
            value = entry->value;
            return true;
        }
        return false;
    }

    const V* FindValue(const K& key) const
    {
        Entry* entry = Find(key);
        return entry ? &entry->value : 0;
    }

    uint64_t pad0;
    uint32_t pad8;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pSentinel;
    uint64_t pad20;
    Entry* pTable;
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    T* GetMember(const BSFixedStringCS& name) const
    {
        PipboyValue* value = 0;
        mMemberMap.GetValue(name, value);
        return static_cast<T*>(value);
    }

    BSTHashMap<BSFixedStringCS, PipboyValue*> mMemberMap;
};

uint32_t ReadValue28(const struct ObjectWithValue28*);

class PipboyArray : public PipboyValue {
public:
    uint32_t GetSize() const { return ReadValue28((const ObjectWithValue28*)this); }

    struct Elements : BSTArrayHeapAllocator, BSTArrayBase {
        PipboyValue*& operator[](uint32_t i) { return ((PipboyValue**)data)[i]; }
    } mElements;
};


enum BSEventNotifyControl { BSEventNotifyControl_Continue = 0, BSEventNotifyControl_Stop = 1 };


template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apSource) = 0;
};

namespace RadioManager {
    struct PipboyFrequencyDetectionEvent {
        float fFrequency;
        bool bDetected;
    };
    struct PipboyRadioTuningEvent;
    const char* GetRadioStationName(float afFrequency);
}

__declspec(nothrow) inline BSFixedStringCS* ConstructString(void* apBuffer, const char* apString) { return new (apBuffer) BSFixedStringCS(apString); }
extern BSFixedStringCS PipboyRadioData_StationNameKeySC;
extern BSFixedStringCS PipboyRadioData_StationFrequencyKeySC;
extern BSFixedStringCS PipboyRadioData_StationInRangeKeySC;

class PipboyRadioData : public PipboyDataGroup,
                        public BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>,
                        public BSTEventSink<RadioManager::PipboyRadioTuningEvent> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const RadioManager::PipboyFrequencyDetectionEvent& evt, BSTEventSource<RadioManager::PipboyFrequencyDetectionEvent>*);
private:
    void AddStation(float afFrequency);
    PipboyArray& rRadioStations;
};

class PipboyDataGroup_LockDataGroup_Group : public PipboyDataGroup {
public:
    void PipboyDataGroup_LockDataGroup();
    void PipboyDataGroup_UnlockDataGroup();
};

BSEventNotifyControl PipboyRadioData::ProcessEvent(const RadioManager::PipboyFrequencyDetectionEvent& evt, BSTEventSource<RadioManager::PipboyFrequencyDetectionEvent>*)
{
    static_cast<PipboyDataGroup_LockDataGroup_Group*>(static_cast<PipboyDataGroup*>(this))->PipboyDataGroup_LockDataGroup();
    bool bFound = false;
    for (uint32_t i = 0; !bFound && i < rRadioStations.GetSize(); ++i) {
        PipboyObject* pStation = static_cast<PipboyObject*>(rRadioStations.mElements[i]);
        if (pStation->GetMember<PipboyPrimitiveValue<float> >(PipboyRadioData_StationFrequencyKeySC)->Value == evt.fFrequency) {
            PipboyPrimitiveValue<BSFixedStringCS>* pName = pStation->GetMember<PipboyPrimitiveValue<BSFixedStringCS> >(PipboyRadioData_StationNameKeySC);
            {
                uint64_t buf;
                BSFixedStringCS* p = ConstructString(&buf, RadioManager::GetRadioStationName(evt.fFrequency));
                pName->SetValue(*p);
                p->~BSFixedStringCS();
            }
            pStation->GetMember<PipboyPrimitiveValue<bool> >(PipboyRadioData_StationInRangeKeySC)->SetValue(evt.bDetected);
            bFound = true;
        }
    }
    if (!bFound)
        AddStation(evt.fFrequency);
    static_cast<PipboyDataGroup_LockDataGroup_Group*>(static_cast<PipboyDataGroup*>(this))->PipboyDataGroup_UnlockDataGroup();
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_PipboyRadioData_ProcessEvent_PipboyFrequencyDetectionEvent

// @f4 0x140c4bd50  game/interface/PipboyRadioData.cpp:144
namespace ns_PipboyRadioData_ProcessEvent_PipboyRadioTuningEvent {
// src: PC_PDB_2019 0x140c4bd50
// PipboyRadioData::ProcessEvent(const RadioManager::PipboyRadioTuningEvent&, BSTEventSource<...>*)

struct ObjectWithValue28;
uint32_t ReadValue28(const ObjectWithValue28* array);

namespace BSCRC32
{
    void GenerateCRC(uint32_t& checksum, uint64_t value, uint32_t seed);
}

namespace RadioManager
{
    bool QPlayerRadioEnabled();
}

struct PipboyValue
{
    virtual ~PipboyValue();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void SetDirty();

    uint64_t parentAndId;
    uint64_t flags;
};

struct PipboyFloatValue : PipboyValue
{
    float value;
};

struct PipboyBoolValue : PipboyValue
{
    bool value;
};

struct PipboyMemberEntry
{
    const char* key;
    PipboyValue* value;
    PipboyMemberEntry* next;
};

struct PipboyObject : PipboyValue
{
    uint64_t memberMapHeader;
    uint32_t memberMapPadding;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    PipboyMemberEntry* sentinel;
    uint64_t allocatorState;
    PipboyMemberEntry* entries;

    PipboyMemberEntry* FindMember(const FixedString& key)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.data), 0);
        if (!entries)
            return 0;
        PipboyMemberEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next)
            return 0;
        PipboyMemberEntry* found = 0;
        do
        {
            if (entry->key == key.data)
            {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
        return found;
    }

    PipboyValue* GetMember(const FixedString& key)
    {
        PipboyValue* result = 0;
        PipboyMemberEntry* entry = FindMember(key);
        if (entry)
            result = entry->value;
        return result;
    }
};

struct PipboyArray
{
    uint8_t header[0x18];
    PipboyObject** elements;
};

extern FixedString PipboyRadioData_StationFrequencyKeySC;  // station frequency member name
extern FixedString PipboyRadioData_StationActiveKeySC;  // station active-flag member name

struct PipboyRadioTuningEvent
{
    float frequency;
    bool temporary;
};


struct FrequencyDetectionSink
{
    virtual ~FrequencyDetectionSink();
    virtual int32_t ProcessFrequencyEvent(const void* event, void* source) = 0;
};

struct RadioTuningSink
{
    virtual ~RadioTuningSink();
    virtual int32_t ProcessEvent(const PipboyRadioTuningEvent& event, void* source) = 0;
};

struct PipboyRadioData;
void PipboyDataGroup_LockDataGroup(PipboyRadioData* data);
void PipboyDataGroup_UnlockDataGroup(PipboyRadioData* data);

struct PipboyRadioData : PipboyDataGroup, FrequencyDetectionSink, RadioTuningSink
{
    PipboyArray* radioStations;

    int32_t ProcessEvent(const PipboyRadioTuningEvent& event, void* source);
};

int32_t PipboyRadioData::ProcessEvent(const PipboyRadioTuningEvent& evt, void*)
{
    PipboyDataGroup_LockDataGroup(this);
    for (uint32_t index = 0; index < ReadValue28(reinterpret_cast<const ObjectWithValue28*>(radioStations)); ++index)
    {
        PipboyObject* station = radioStations->elements[index];
        PipboyFloatValue* frequency = static_cast<PipboyFloatValue*>(station->GetMember(PipboyRadioData_StationFrequencyKeySC));
        float stationFrequency = frequency->value;
        PipboyBoolValue* active = static_cast<PipboyBoolValue*>(station->GetMember(PipboyRadioData_StationActiveKeySC));
        bool tuned = !evt.temporary && RadioManager::QPlayerRadioEnabled() && stationFrequency == evt.frequency;
        if (active->value != tuned)
        {
            active->value = tuned;
            active->SetDirty();
        }
    }
    PipboyDataGroup_UnlockDataGroup(this);
    return Continue;
}
}   // namespace ns_PipboyRadioData_ProcessEvent_PipboyRadioTuningEvent

// @f4 0x140c4bee0  game/interface/PipboyRadioData.cpp:60
extern unsigned char PipboyPrimitiveValue_bool_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
extern unsigned char PipboyRadioData_StationNameKeySC[];
extern unsigned char PipboyRadioData_StationFrequencyKeySC[];
extern unsigned char PipboyRadioData_StationActiveKeySC[];
extern unsigned char PipboyRadioData_StationInRangeKeySC[];
__int64 PipboyArray_CreateElement_PipboyObject(__int64);
void PipboyObject_CreateMember_float_PipboyInventoryData(__int64, __int64, __int64);
void PipboyObject_CreateMember_BSFixedStringCS(__int64, __int64, __int64);
void PipboyObject_AddMember(__int64, __int64, __int64);
void PipboyValue_ctor(__int64, __int64);
__int64 RadioManager_GetRadioStationName(float);
float RadioManager_QCurrentPlayerFreq();
unsigned char RadioManager_IsPlayerInOuterRange(float);
unsigned char RadioManager_QPlayerRadioEnabled();
__int64 MemoryManager_Allocate(__int64, int, int, int);
void MemoryManager_UpdateInitState(__int64, __int64);
__int64 BSFixedStringCS_ctor_char(__int64, __int64);
void BSFixedStringCS_dtor(__int64);

void PipboyRadioData_AddStation(__int64 self, float afFrequency)
{
    float v1006;
    float v1008;
    __int64 radioStationName;
    __int64 v1022;
    __int64 v1023;
    __int64 pipboyObject;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1044;
    __int64 v1053;
    __int64 v1054;
    __int64 v1055;
    __int64 v1069;
    __int64 v1083;
    __int64 v1084;
    __int64 v1085;
    unsigned char playerRadioEnabled;
    float currentPlayerFreq;
    unsigned char v1125;
    __int64 v1126;
    __int64 v1127;
    unsigned int v1141;
    __int64 v1142;
    unsigned int v1143;
    unsigned int v1144;
    __int64 allocate;
    __int64 v1158;
    __int64 v1159;
    __int64 v1160;
    __int64 v1161;
    __int64 v1175;
    __int64 v1176;
    __int64 v1177;
    float v1191;
    unsigned char playerInOuterRange;
    unsigned int v1205;
    __int64 v1206;
    __int64 v1207;
    unsigned int v1221;
    __int64 v1222;
    unsigned int v1223;
    unsigned int v1224;
    __int64 allocate2;
    __int64 v1238;
    __int64 v1239;
    __int64 v1240;
    __int64 v1254;
    __int64 v1255;
    __int64 v1256;
    __int64 v_lh2;
    afFrequency = (float)((float)(afFrequency));
    v1006 = (float)((float)(afFrequency));
    v1008 = (float)((float)(afFrequency));
    radioStationName = (__int64)RadioManager_GetRadioStationName((float)(v1006));
    v1022 = (__int64)(radioStationName);
    if (radioStationName != (__int64)0) {
        v1023 = (__int64)(*(__int64*)((char*)(self) + 168));
        pipboyObject = (__int64)PipboyArray_CreateElement_PipboyObject((__int64)(v1023));
        v1037 = (__int64)((__int64)&v_lh2);
        v1038 = (__int64)(v1022);
        v1039 = (__int64)(pipboyObject);
        v1044 = (__int64)BSFixedStringCS_ctor_char((__int64)(v1037), (__int64)(v1038));
        v1053 = (__int64)((__int64)PipboyRadioData_StationNameKeySC);
        v1054 = (__int64)(v1044);
        v1055 = (__int64)(v1039);
        PipboyObject_CreateMember_BSFixedStringCS((__int64)(v1055), (__int64)(v1053), (__int64)(v1054));
        v1069 = (__int64)((__int64)&v_lh2);
        BSFixedStringCS_dtor((__int64)(v1069));
        v1083 = (__int64)((__int64)&afFrequency);
        v1084 = (__int64)((__int64)PipboyRadioData_StationFrequencyKeySC);
        v1085 = (__int64)(v1039);
        PipboyObject_CreateMember_float_PipboyInventoryData((__int64)(v1085), (__int64)(v1084), (__int64)(v1083));
        playerRadioEnabled = (unsigned char)RadioManager_QPlayerRadioEnabled();
        if (playerRadioEnabled != (unsigned char)0) {
            currentPlayerFreq = (float)RadioManager_QCurrentPlayerFreq();
            if (!(v1008 != currentPlayerFreq)) {
                v1125 = (unsigned char)((unsigned char)1);
                goto LocalL;
            }
        }
        v1125 = (unsigned char)((unsigned char)0);
        LocalL:;
        if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
            v1126 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
            v1127 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
            MemoryManager_UpdateInitState((__int64)(v1127), (__int64)(v1126));
        }
        v1141 = (unsigned int)((unsigned int)0);
        v1142 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
        v1143 = (unsigned int)((unsigned int)0);
        v1144 = (unsigned int)(v1141 + (unsigned int)32);
        allocate = (__int64)MemoryManager_Allocate((__int64)(v1142), (int)((int)(v1144)), (int)((int)(v1143)), (int)((int)(v1141)));
        v1158 = (__int64)((__int64)PipboyPrimitiveValue_bool_vftable);
        v1159 = (__int64)(allocate);
        if (allocate != (__int64)0) {
            v1160 = (__int64)(v1039);
            v1161 = (__int64)(allocate);
            PipboyValue_ctor((__int64)(v1161), (__int64)(v1160));
            *(__int64*)((char*)(v1159)) = (__int64)(v1158);
            *(unsigned char*)((char*)(v1159) + 24) = (unsigned char)(v1125);
        } else {
            v1159 = (unsigned int)((unsigned int)0);
        }
        v1175 = (__int64)((__int64)PipboyRadioData_StationActiveKeySC);
        v1176 = (__int64)(v1159);
        v1177 = (__int64)(v1039);
        PipboyObject_AddMember((__int64)(v1177), (__int64)(v1175), (__int64)(v1176));
        v1191 = (float)(v1008);
        playerInOuterRange = (unsigned char)RadioManager_IsPlayerInOuterRange((float)(v1191));
        v1205 = (unsigned int)(playerInOuterRange);
        if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
            v1206 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
            v1207 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
            MemoryManager_UpdateInitState((__int64)(v1207), (__int64)(v1206));
        }
        v1221 = (unsigned int)((unsigned int)0);
        v1222 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
        v1223 = (unsigned int)((unsigned int)0);
        v1224 = (unsigned int)(v1221 + (unsigned int)32);
        allocate2 = (__int64)MemoryManager_Allocate((__int64)(v1222), (int)((int)(v1224)), (int)((int)(v1223)), (int)((int)(v1221)));
        v1238 = (__int64)(allocate2);
        if (allocate2 != (__int64)0) {
            v1239 = (__int64)(v1039);
            v1240 = (__int64)(allocate2);
            PipboyValue_ctor((__int64)(v1240), (__int64)(v1239));
            *(__int64*)((char*)(v1238)) = (__int64)(v1158);
            *(unsigned char*)((char*)(v1238) + 24) = (unsigned char)((unsigned char)(v1205));
        } else {
            v1238 = (unsigned int)((unsigned int)0);
        }
        v1254 = (__int64)((__int64)PipboyRadioData_StationInRangeKeySC);
        v1255 = (__int64)(v1238);
        v1256 = (__int64)(v1039);
        PipboyObject_AddMember((__int64)(v1256), (__int64)(v1254), (__int64)(v1255));
    }
    return;
}
