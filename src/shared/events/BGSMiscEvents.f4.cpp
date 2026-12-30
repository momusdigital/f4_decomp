// Functions of shared/events/BGSMiscEvents in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x1407e9880  shared/events/BGSMiscEvents.h:174
namespace ns_BGSAddToPlayerInventoryEvent_CreateMembers {
// One named member of a story manager event.  src: f4decomp_symbols.json (BGSStoryEventMember constructor)
class BGSStoryEventMember {
public:
    enum DATA_TYPE {};

    BGSStoryEventMember(DATA_TYPE type, const char* name, const char* shortName);

    const char* unk00;
    const char* Name_pString;
    uint32_t unk10;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSStoryEventMember));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BGSStoryEventMember*>(data) + index) BGSStoryEventMember(type, name, shortName);
        }
    }
};

// The members of the event.
extern Unknown_Array BGSAddToPlayerInventoryEvent_MemberArray;

// Second strings of the members.
extern const char str_R1[];
extern const char str_R2[];
extern const char str_L1[];
extern const char str_V1[];
extern const char str_V2[];
extern const char str_F1[];

// The story manager event raised by the player adding an item to the inventory.  src: PC_PDB_2019 0x1407e9880
class BGSAddToPlayerInventoryEvent {
protected:
    static void CreateMembers();
};

// Lists the members of the event.
// src: PC_PDB_2019 0x1407e9880
void BGSAddToPlayerInventoryEvent::CreateMembers()
{
    BGSAddToPlayerInventoryEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "OwnerRef", str_R1);
    BGSAddToPlayerInventoryEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "OriginalContainer", str_R2);
    BGSAddToPlayerInventoryEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(2), "Location", str_L1);
    BGSAddToPlayerInventoryEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(1), "ObjectForm", str_F1);
    BGSAddToPlayerInventoryEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "AquireType", str_V1);
    BGSAddToPlayerInventoryEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "ItemValue", str_V2);
}
}   // namespace ns_BGSAddToPlayerInventoryEvent_CreateMembers

// @f4 0x1407ea440  shared/events/BGSMiscEvents.h:522
namespace ns_BGSCrimeGoldEvent_CreateMembers {
// One named member of a story manager event.  src: f4decomp_symbols.json (BGSStoryEventMember constructor)
class BGSStoryEventMember {
public:
    enum DATA_TYPE {};

    BGSStoryEventMember(DATA_TYPE type, const char* name, const char* shortName);

    const char* unk00;
    const char* Name_pString;
    uint32_t unk10;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSStoryEventMember));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BGSStoryEventMember*>(data) + index) BGSStoryEventMember(type, name, shortName);
        }
    }
};

// The members of the event.
extern Unknown_Array BGSCrimeGoldEvent_MemberArray;

// Second strings of the members.
extern const char str_R1[];
extern const char str_R2[];
extern const char str_F1[];
extern const char str_V1[];
extern const char str_V2[];

// src: PC_PDB_2019 0x1407ea440
class BGSCrimeGoldEvent {
protected:
    static void CreateMembers();
};

// Lists the members of the event: the victim, the criminal, the crime faction, the gold value and the crime type.
// src: PC_PDB_2019 0x1407ea440
void BGSCrimeGoldEvent::CreateMembers()
{
    BGSCrimeGoldEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "Victim", str_R1);
    BGSCrimeGoldEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "Criminal", str_R2);
    BGSCrimeGoldEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(1), "CrimeFaction", str_F1);
    BGSCrimeGoldEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "GoldValue", str_V1);
    BGSCrimeGoldEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "iCrimeType", str_V2);
}

}   // namespace ns_BGSCrimeGoldEvent_CreateMembers

// @f4 0x1407ea970  shared/events/BGSMiscEvents.h:479
namespace ns_BGSEscapeJailEvent_CreateMembers {
// One named member of a story manager event.  src: f4decomp_symbols.json (BGSStoryEventMember constructor)
class BGSStoryEventMember {
public:
    enum DATA_TYPE {};

    BGSStoryEventMember(DATA_TYPE type, const char* name, const char* shortName);

    const char* unk00;
    const char* Name_pString;
    uint32_t unk10;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSStoryEventMember));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BGSStoryEventMember*>(data) + index) BGSStoryEventMember(type, name, shortName);
        }
    }
};

// The members of the jail escape event.
extern Unknown_Array BGSEscapeJailEvent_MemberArray;

// Second strings of the members.
extern const char str_L1[];
extern const char str_F1[];

// The event raised when the player escapes from jail.  src: PC_PDB_2019 0x1407ea970
class BGSEscapeJailEvent {
protected:
    static void CreateMembers();
};

// Lists the members of the event: the location and the crime faction.
// src: PC_PDB_2019 0x1407ea970
void BGSEscapeJailEvent::CreateMembers()
{
    BGSEscapeJailEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(2), "Location", str_L1);
    BGSEscapeJailEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(1), "pCrimeGroup", str_F1);
}
}   // namespace ns_BGSEscapeJailEvent_CreateMembers

// @f4 0x1407eaa70  shared/events/BGSMiscEvents.h:148
namespace ns_BGSFavorEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A 24-byte entry built from a kind, a name and a second text.
struct Unknown_Entry {
    Unknown_Entry(uint32_t kind, const char* name, const char* text);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t kind, const char* name, const char* text);

inline Unknown_Entry::Unknown_Entry(uint32_t kind, const char* name, const char* text)
{
    BGSStoryEventMember_ctor(this, kind, name, text);
}

static const uint32_t kUnknown_EntrySize = 0x18;

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t kind, const char* name, const char* text)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown_EntrySize);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown_Entry(kind, name, text);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSFavorEvent_MemberArray;
extern const char str_L1[];
extern const char str_R1[];

// Adds the location and actor entries to the global list.
void BGSFavorEvent_CreateMembers()
{
    BGSFavorEvent_MemberArray.Add(2, "Location", str_L1);
    BGSFavorEvent_MemberArray.Add(0, "Actor ", str_R1);
}
}   // namespace ns_BGSFavorEvent_CreateMembers

// @f4 0x1407eb140  shared/events/BGSMiscEvents.h:445
namespace ns_BGSJailEvent_CreateMembers {
// One named member of a story manager event.  src: f4decomp_symbols.json (BGSStoryEventMember constructor)
class BGSStoryEventMember {
public:
    enum DATA_TYPE {};

    BGSStoryEventMember(DATA_TYPE type, const char* name, const char* shortName);

    const char* unk00;
    const char* Name_pString;
    uint32_t unk10;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSStoryEventMember));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BGSStoryEventMember*>(data) + index) BGSStoryEventMember(type, name, shortName);
        }
    }
};

// The members of the jail event.
extern Unknown_Array BGSJailEvent_MemberArray;

// Second strings of the members.
extern const char str_L1[];
extern const char str_F1[];
extern const char str_V1[];
extern const char str_R1[];

// The event raised when the player is sent to jail.  src: PC_PDB_2019 0x1407eb140
class BGSJailEvent {
protected:
    static void CreateMembers();
};

// Lists the members of the event: the guard, the crime faction, the location and the bounty.
// src: PC_PDB_2019 0x1407eb140
void BGSJailEvent::CreateMembers()
{
    BGSJailEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "hGuard", str_R1);
    BGSJailEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(1), "pCrimeGroup", str_F1);
    BGSJailEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(2), "Location", str_L1);
    BGSJailEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "Crime Gold", str_V1);
}
}   // namespace ns_BGSJailEvent_CreateMembers

// @f4 0x1407eb480  shared/events/BGSMiscEvents.h:607
namespace ns_BGSOnActorAttachEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A 24-byte entry built from a kind, a name and a second text.
struct Unknown_Entry {
    Unknown_Entry(uint32_t kind, const char* name, const char* text);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t kind, const char* name, const char* text);

inline Unknown_Entry::Unknown_Entry(uint32_t kind, const char* name, const char* text)
{
    BGSStoryEventMember_ctor(this, kind, name, text);
}

static const uint32_t kUnknown_EntrySize = 0x18;

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t kind, const char* name, const char* text)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown_EntrySize);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown_Entry(kind, name, text);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSOnActorAttachEvent_MemberArray;
extern const char str_L1[];
extern const char str_R1[];

// Adds the location and actor entries to the global list.
void BGSOnActorAttachEvent_CreateMembers()
{
    BGSOnActorAttachEvent_MemberArray.Add(2, "Location", str_L1);
    BGSOnActorAttachEvent_MemberArray.Add(0, "Actor ", str_R1);
}
}   // namespace ns_BGSOnActorAttachEvent_CreateMembers

// @f4 0x1407ebbb0  shared/events/BGSMiscEvents.h:199
namespace ns_BGSRemoveFromPlayerEvent_CreateMembers {
// One named member of a story manager event.  src: f4decomp_symbols.json (BGSStoryEventMember constructor)
class BGSStoryEventMember {
public:
    enum DATA_TYPE {};

    BGSStoryEventMember(DATA_TYPE type, const char* name, const char* shortName);

    const char* unk00;
    const char* Name_pString;
    uint32_t unk10;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSStoryEventMember));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BGSStoryEventMember*>(data) + index) BGSStoryEventMember(type, name, shortName);
        }
    }
};

// The members of the event.
extern Unknown_Array BGSRemoveFromPlayerEvent_MemberArray;

// Second strings of the members.
extern const char str_R1[];
extern const char str_R2[];
extern const char str_L1[];
extern const char str_V1[];
extern const char str_V2[];
extern const char str_F1[];

// The story manager event raised by the player removing an item from the inventory.  src: PC_PDB_2019 0x1407ebbb0
class BGSRemoveFromPlayerEvent {
protected:
    static void CreateMembers();
};

// Lists the members of the event.
// src: PC_PDB_2019 0x1407ebbb0
void BGSRemoveFromPlayerEvent::CreateMembers()
{
    BGSRemoveFromPlayerEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "OwnerRef", str_R1);
    BGSRemoveFromPlayerEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "ItemRef", str_R2);
    BGSRemoveFromPlayerEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(2), "Location", str_L1);
    BGSRemoveFromPlayerEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(1), "ObjectForm", str_F1);
    BGSRemoveFromPlayerEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "RemoveType", str_V1);
    BGSRemoveFromPlayerEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "ItemValue", str_V2);
}
}   // namespace ns_BGSRemoveFromPlayerEvent_CreateMembers

// @f4 0x1407ebe20  shared/events/BGSMiscEvents.h:92
namespace ns_BGSScriptEvent_CreateMembers {
// One named member of a story manager event.  src: f4decomp_symbols.json (BGSStoryEventMember constructor)
class BGSStoryEventMember {
public:
    enum DATA_TYPE {};

    BGSStoryEventMember(DATA_TYPE type, const char* name, const char* shortName);

    const char* unk00;
    const char* Name_pString;
    uint32_t unk10;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSStoryEventMember));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BGSStoryEventMember*>(data) + index) BGSStoryEventMember(type, name, shortName);
        }
    }
};

// The members of the event.
extern Unknown_Array BGSScriptEvent_MemberArray;

// Second strings of the members.
extern const char str_R1[];
extern const char str_R2[];
extern const char str_L1[];
extern const char str_V1[];
extern const char str_V2[];
extern const char str_K1[];

// The story manager event raised by a script raising a story event.  src: PC_PDB_2019 0x1407ebe20
class BGSScriptEvent {
protected:
    static void CreateMembers();
};

// Lists the members of the event.
// src: PC_PDB_2019 0x1407ebe20
void BGSScriptEvent::CreateMembers()
{
    BGSScriptEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(4), "Keyword", str_K1);
    BGSScriptEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(2), "Location", str_L1);
    BGSScriptEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "Ref 1", str_R1);
    BGSScriptEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "Ref 2", str_R2);
    BGSScriptEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "Value 1", str_V1);
    BGSScriptEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "Value 2", str_V2);
}
}   // namespace ns_BGSScriptEvent_CreateMembers

// @f4 0x1407ec090  shared/events/BGSMiscEvents.h:464
namespace ns_BGSServedTime_CreateMembers {
// One named member of a story manager event.  src: f4decomp_symbols.json (BGSStoryEventMember constructor)
class BGSStoryEventMember {
public:
    enum DATA_TYPE {};

    BGSStoryEventMember(DATA_TYPE type, const char* name, const char* shortName);

    const char* unk00;
    const char* Name_pString;
    uint32_t unk10;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSStoryEventMember));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BGSStoryEventMember*>(data) + index) BGSStoryEventMember(type, name, shortName);
        }
    }
};

// The members of the served-time event.
extern Unknown_Array BGSServedTime_MemberArray;

// Second strings of the members.
extern const char str_L1[];
extern const char str_F1[];
extern const char str_V1[];
extern const char str_V2[];

// The event raised when the player serves jail time.  src: PC_PDB_2019 0x1407ec090
class BGSServedTime {
protected:
    static void CreateMembers();
};

// Lists the members of the event: the location, the crime faction, the bounty and the days in jail.
// src: PC_PDB_2019 0x1407ec090
void BGSServedTime::CreateMembers()
{
    BGSServedTime_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(2), "Location", str_L1);
    BGSServedTime_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(1), "pCrimeGroup", str_F1);
    BGSServedTime_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "Crime Gold", str_V1);
    BGSServedTime_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "Days Jail", str_V2);
}
}   // namespace ns_BGSServedTime_CreateMembers
