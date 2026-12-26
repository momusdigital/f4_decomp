// src/f4staging/f4blk_140c20000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"

// @f4 0x140c27740
namespace f4m_140c27740 {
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

extern BSFixedString DAT_145a696d8; // X
extern BSFixedString DAT_145a696e0; // Y
extern BSFixedString DAT_145a696e8; // Relative elevation
extern const float DAT_142c48d68; // No reference elevation
extern const float DAT_143730478; // Elevation tolerance

class PipboyMapData {
    static void UpdateMarkerPosition(PipboyObject& marker, const NiPoint3& position, float referenceHeight);
};

// src: PC_PDB_2019 0x140c27740
void PipboyMapData::UpdateMarkerPosition(PipboyObject& marker, const NiPoint3& position, float referenceHeight) {
    marker.GetPrimitiveMember<float>(DAT_145a696d8)->SetValue(position.x);
    marker.GetPrimitiveMember<float>(DAT_145a696e0)->SetValue(position.y);

    if (referenceHeight != DAT_142c48d68) {
        enum Elevation { Level = 1, Above = 2, Below = 3 };
        const float difference = position.z - referenceHeight;
        const float tolerance = DAT_143730478;
        uint8_t elevation;
        if (difference > tolerance) {
            elevation = Above;
        } else {
            elevation = difference < -tolerance ? Below : Level;
        }
        marker.GetPrimitiveMember<uint8_t>(DAT_145a696e8)->SetValue(elevation);
    }
}
}   // namespace f4m_140c27740

// @f4 0x140c27de0
namespace f4m_140c27de0 {
struct CRITICAL_SECTION {
    void* debugInfo;
    long lockCount, recursionCount;
    void* owningThread;
    void* semaphore;
    unsigned __int64 spinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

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
extern void FUN_141b10830(unsigned* hash, const char* key, unsigned seed);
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
        FUN_141b10830(&hash, key, 0);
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
    CRITICAL_SECTION lock;
};
struct BSCriticalSectionGuard {
    CRITICAL_SECTION* section;
    explicit BSCriticalSectionGuard(CRITICAL_SECTION& s) : section(&s) { EnterCriticalSection(section); }
    ~BSCriticalSectionGuard() { if (section) LeaveCriticalSection(section); }
};
struct MapPoint {
    float x, y;
};
extern const char *DAT_145a69760, *DAT_145a69768, *DAT_145a69770,
                  *DAT_145a69778, *DAT_145a69780, *DAT_145a69788;

// src: reasoned from the NWX, NWY, NEX, NEY, SWX and SWY property names
void UpdatePipboyMapCorners(PipboyDataGroup* group, PipboyMembers* members,
                   const MapPoint& northwest, const MapPoint& northeast,
                   const MapPoint& southwest) {
    BSCriticalSectionGuard scope(group->lock);
    members->update(DAT_145a69760, northwest.x);
    members->update(DAT_145a69768, northwest.y);
    members->update(DAT_145a69770, northeast.x);
    members->update(DAT_145a69778, northeast.y);
    members->update(DAT_145a69780, southwest.x);
    members->update(DAT_145a69788, southwest.y);
}
}   // namespace f4m_140c27de0
