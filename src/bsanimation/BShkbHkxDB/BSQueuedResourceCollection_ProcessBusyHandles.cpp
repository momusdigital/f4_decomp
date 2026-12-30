#include "f4_common.h"

#include "BSTArray.h"
#include "shared/BSAnimationDBData.h"

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();

private:
    const char* data; // src: reasoned from the interned string representation
};


namespace BShkbHkxDB {
struct DBTraits;
}

class HkxQueuedResourceCollection;

namespace BSResource {
template <class Traits>
class EntryDB;

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {
        uint64_t data;
        BSFixedString name;
        BSFixedString extension;

        explicit CArgs(const BSFixedString& resourceName)
            : data(0), name(resourceName), extension()
        {
        }
    };
};

// src: reasoned from the resource state checks
template <class Data, class Args>
class Entry {
public:
    uint64_t unknown00;
    uint32_t uiTimestamp;
    volatile uint32_t flags;

    bool IsBusy() const
    {
        uint32_t state = flags & 0x70000000u;
        state += 0xF0000000u;
        return (state & ~0x10000000u) == 0;
    }
};

template <class EntryType, class DB>
class RHandleType;

template <class Handle, uint32_t Capacity>
class Streamer;

typedef EntryDB<BShkbHkxDB::DBTraits> HkxDB;
typedef EntryDBTraits<BShkbHkxDB::DBTraits, HkxDB> HkxTraits;
typedef Entry<BSAnimationDBData*, HkxTraits::CArgs> ResourceEntry;

template <>
class Streamer<RHandleType<ResourceEntry, HkxDB>, 1024> {
public:
    // src: PC_PDB_2019 0x140004fe0
    ResourceEntry* PopMatchingEntry(const ResourceEntry* entry, HkxTraits::CArgs& args) throw();
};

// src: PC_PDB_2019 0x140004ab0
template <class Traits>
struct EntryDBBase;

template <>
struct EntryDBBase<HkxTraits> {
private:
    friend class ::HkxQueuedResourceCollection;
    bool LoadEntryFromQueue(ResourceEntry* entry, const HkxTraits::CArgs& args, bool allowDelayedLoad) throw();

    // src: reasoned from the queued entry load sequence
    void LoadQueuedEntry(ResourceEntry* entry, HkxTraits::CArgs& args)
    {
        if (streamer.PopMatchingEntry(entry, args)) {
            LoadEntryFromQueue(entry, args, false);
        }
    }

    uint64_t unknown00;
    uint64_t uiTimestamp;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t spParent_m_pObject;
    uint64_t pChildren;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t pNext;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknowna0;
    uint64_t unknowna8;
    uint64_t unknownb0;
    uint64_t unknownb8;
    uint64_t unknownc0;
    uint64_t unknownc8;
    uint64_t unknownd0;
    uint64_t unknownd8;
    uint64_t unknowne0;
    uint64_t unknowne8;
    uint64_t unknownf0;
    uint64_t unknownf8;
    Streamer<RHandleType<ResourceEntry, HkxDB>, 1024> streamer;
};

// src: reasoned from the entry database and queue layout
template <>
class EntryDB<BShkbHkxDB::DBTraits> {
    friend class ::HkxQueuedResourceCollection;

    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0a0;
    uint64_t unknown0a8;
    uint64_t unknown0b0;
    uint64_t unknown0b8;
    uint64_t unknown0c0;
    uint64_t unknown0c8;
    uint64_t unknown0d0;
    uint64_t unknown0d8;
    uint64_t unknown0e0;
    uint64_t unknown0e8;
    uint64_t unknown0f0;
    uint64_t unknown0f8;
    EntryDBBase<HkxTraits> loader;
};

}

using BSResource::ResourceEntry;
extern BSResource::HkxDB* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
extern BSFixedString hkxDBDataName;

// src: PC_PDB_2019 0x1414a88d0
struct HandleEntry {
    ResourceEntry* entry;
    uint64_t uiTimestamp;
    uint32_t nextBusy;
    uint32_t unknown14;
};

// src: PC_PDB_2019 0x1414a88d0
struct HandleArray {
    uint32_t capacity;
    union {
        HandleEntry* heap;
        HandleEntry inlineEntries[2];
    } storage;
    BSTArrayBase count;

    HandleEntry& operator[](uint32_t index)
    {
        HandleEntry* entries = (capacity & 0x80000000u) ? storage.inlineEntries : storage.heap;
        return entries[index];
    }
};

// src: PC_PDB_2019 0x1414a88d0
struct BSQueuedResourceCollectionBase {
    uint64_t unknown00;
    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t spParent_m_pObject;
    uint64_t pChildren;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t pNext;

    uint32_t busyCount;
    uint32_t ePreviousPriority;
    uint64_t unknown80;
};

struct BusyHandleFunctor;

// src: PC_PDB_2019 0x1414a88d0
class HkxQueuedResourceCollection : public BSQueuedResourceCollectionBase {
public:
    uint32_t BSQueuedResourceCollection_ProcessBusyHandles_lambda_3c21e231(const BusyHandleFunctor& functor);

private:
    HandleArray HandlesA;
    uint32_t BusyList;
};

// src: PC_PDB_2019 0x1414a88d0
uint32_t HkxQueuedResourceCollection::BSQueuedResourceCollection_ProcessBusyHandles_lambda_3c21e231(const BusyHandleFunctor&)
{
    const uint32_t endOfList = UINT32_MAX;
    uint32_t index = BusyList;
    if (index != endOfList) {
        do {
            ResourceEntry* entry = HandlesA[index].entry;
            if (entry && entry->IsBusy()) {
                entry = HandlesA[index].entry;
                BSResource::HkxDB* database = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
                if (entry->IsBusy()) {
                    {
                        BSResource::HkxTraits::CArgs args(hkxDBDataName);
                        database->loader.LoadQueuedEntry(entry, args);
                    }
                    (void)entry->flags;
                }
            }

            const uint32_t next = HandlesA[index].nextBusy;
            (&BusyList)[0] = next;
            --busyCount;
            index = next;
        } while (index != endOfList);
    }
    return busyCount;
}
