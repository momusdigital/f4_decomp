// Functions of shared/events/BGSStoryEvent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include "shared/ActorHandle.h"
#include "shared/EntryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "TESForm.h"
#include "Actor.h"
#include "BSTSingletonImplicit.h"
#include "shared/HandleManager.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocation.h"
#include "types/BGSStoryEvent.h"

// @f4 0x1407ec4e0  shared/events/BGSStoryEvent.cpp:29
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
};


Object* BGSStoryEvent_ctor(Object* apThis)
{
	apThis->u0 = 0xffffffffffffffff;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}

// @f4 0x1407ec510  shared/events/BGSStoryEvent.cpp:42
namespace ns_BGSStoryEvent_ctor_2 {
struct Base {
  uint32_t first;
  uint32_t second;
};

struct BGSStoryEvent : Base {
  uint8_t data[0x30];
};

BGSStoryEvent *BGSStoryEvent_ctor_2(BGSStoryEvent *output, const BGSStoryEvent& arEvent) {
  output->first = arEvent.first;
  output->second =
      arEvent.second;
  output->first = arEvent.first;
  output->second = arEvent.second;
  memcpy_s(output->data, sizeof(output->data), arEvent.data,
           sizeof(arEvent.data));
  return output;
}
}   // namespace ns_BGSStoryEvent_ctor_2

// @f4 0x1407ec690  shared/events/BGSStoryEvent.cpp:135
uint64_t BGSStoryEvent_operator_assign(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = value3;
    static_cast<uint32_t>(memcpy_s(reinterpret_cast<void*>((arg1 + 8)), static_cast<size_t>(0x30), reinterpret_cast<const void*>(arg2 + 0x8), static_cast<size_t>(0x30)));
    return arg1;
}

// @f4 0x1407ec6d0  shared/events/BGSStoryEvent.cpp:163
uint64_t BGSStoryEvent_QRef(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg3)) * 8) + 0x8);
    *reinterpret_cast<uint32_t*>(arg2) = value1;
    return arg2;
}

// @f4 0x1407ec6f0  shared/events/BGSStoryEvent.cpp:172
namespace ns_BGSStoryEvent_QForm {
// src: unknown; returns the entry at an index of a pointer table stored after an 8-byte header.
struct BGSStoryEvent
{
    uint64_t header;     // +0x00
    void*    entries[1]; // +0x08
    void* QForm(uint32_t index);
};

void* BGSStoryEvent::QForm(uint32_t auiMemberIndex)
{
    return entries[auiMemberIndex];
}
}   // namespace ns_BGSStoryEvent_QForm

// @f4 0x1407ec700  shared/events/BGSStoryEvent.cpp:181
namespace ns_BGSStoryEvent_QLocation {
// src: unknown; returns the entry at an index of a pointer table stored after an 8-byte header.
struct BGSStoryEvent
{
    uint64_t header;     // +0x00
    void*    entries[1]; // +0x08
    void* QLocation(uint32_t index);
};

void* BGSStoryEvent::QLocation(uint32_t auiMemberIndex)
{
    return entries[auiMemberIndex];
}
}   // namespace ns_BGSStoryEvent_QLocation

// @f4 0x1407ec710  shared/events/BGSStoryEvent.cpp:190
namespace ns_BGSStoryEvent_QValue {
struct BGSStoryEvent
{
    unsigned int uiID;
    unsigned int uiIndex;
    unsigned int QValue(unsigned int index) const;
};
unsigned int BGSStoryEvent::QValue(unsigned int auiMemberIndex) const
{
    return this[static_cast<unsigned __int64>(auiMemberIndex) + 1].uiID;
}
}   // namespace ns_BGSStoryEvent_QValue

// @f4 0x1407ec720  shared/events/BGSStoryEvent.cpp:199
namespace ns_BGSStoryEvent_QKeyword {
// src: unknown; returns the entry at an index of a pointer table stored after an 8-byte header.
struct BGSStoryEvent
{
    uint64_t header;     // +0x00
    void*    entries[1]; // +0x08
    void* QKeyword(uint32_t index);
};

void* BGSStoryEvent::QKeyword(uint32_t auiMemberIndex)
{
    return entries[auiMemberIndex];
}
}   // namespace ns_BGSStoryEvent_QKeyword

// @f4 0x1407ec730  shared/events/BGSStoryEvent.cpp:208
namespace ns_BGSStoryEvent_QBaseForm {
// src: unknown; returns the entry at an index of a pointer table stored after an 8-byte header.
struct BGSStoryEvent
{
    uint64_t header;     // +0x00
    void*    entries[1]; // +0x08
    void* QBaseForm(uint32_t index);
};

void* BGSStoryEvent::QBaseForm(uint32_t auiMemberIndex)
{
    return entries[auiMemberIndex];
}
}   // namespace ns_BGSStoryEvent_QBaseForm

// @f4 0x1407ec740  shared/events/BGSStoryEvent.cpp:152
extern volatile long BGSStoryEvent_uiNextID; // the last id handed out

// Reasoned: an id assigned on first use.
struct BGSStoryEvent_AssignNextID_Id
{
    int32_t BGSStoryEvent_AssignNextID();
    int32_t value;
};

int32_t BGSStoryEvent_AssignNextID_Id::BGSStoryEvent_AssignNextID()
{
    if (value == -1)
        value = _InterlockedIncrement(&BGSStoryEvent_uiNextID);
    return value;
}

// @f4 0x1407ec760  shared/events/BGSStoryEvent.cpp:233
namespace ns_BGSStoryEvent_SaveGame {

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};


// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 (BGSRegisteredStoryEvent); only the fields used here
class BGSRegisteredStoryEvent
{
public:
    // src: reasoned name (kind of value held by one event member: 0 reference handle, 1/2/4 form, 3 value)
    enum MEMBER_TYPE
    {
    };

    // src: reasoned name (one member slot description of the event)
    struct Member
    {
        MEMBER_TYPE eType;      // 00
        uint8_t pad04[0x18 - 0x04];
    };

    uint32_t uiUniqueID;                // 00
    BSTArray<Member>* pMembers;         // 08
};

class BGSStoryEventManager;


// src: PC_PDB_2019 (BGSStoryEventManager)
class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager>
{
public:
    const BGSRegisteredStoryEvent* GetEventData(uint32_t index) const;
};

// src: PC_PDB_2019 (BGSStoryEvent)
class BGSStoryEvent
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiID;              // 00
    uint32_t uiIndex;           // 04
    uint64_t MemberArray[6];    // 08
};

// src: PC_PDB_2019 0x1407ec760
void BGSStoryEvent::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    const BGSRegisteredStoryEvent* event = BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventData(uiIndex);
    apSaveGameBuffer->Write(uiID);
    uint32_t uiuniqueID = event->uiUniqueID;
    apSaveGameBuffer->Write(uiuniqueID);
    uint32_t uimemberCount = event->pMembers->size;
    apSaveGameBuffer->Write(uimemberCount);
    const uint32_t& count = uimemberCount;
    for (uint32_t i = 0; i < count; ++i) {
        BGSRegisteredStoryEvent::MEMBER_TYPE etype = (*event->pMembers)[i].eType;
        apSaveGameBuffer->SaveDataEndian(&etype, 4, 4, 0);
        switch (etype) {
        case 0: {
            ObjectRefHandle handle;
            handle.m_handle = (uint32_t)MemberArray[i];
            RefPointer ref = LookupRef(handle);
            apSaveGameBuffer->SaveFormID(ref.m_pointer, 0);
            if (ref.m_pointer)
                ref.m_pointer->DecRefHandle();
            break;
        }
        case 1:
            apSaveGameBuffer->SaveFormID((const TESForm*)MemberArray[i], 0);
            break;
        case 2:
            apSaveGameBuffer->SaveFormID((const TESForm*)MemberArray[i], 0);
            break;
        case 3: {
            uint32_t uivalue = (uint32_t)MemberArray[i];
            apSaveGameBuffer->Write(uivalue);
            break;
        }
        case 4:
            apSaveGameBuffer->SaveFormID((const TESForm*)MemberArray[i], 0);
            break;
        }
    }
}
}   // namespace ns_BGSStoryEvent_SaveGame

// @f4 0x1407ec940  shared/events/BGSStoryEvent.cpp:264
namespace ns_BGSStoryEvent_LoadGame {

class TESFileArray;
class TESForm
{
public:
	virtual ~TESForm();
	static TESForm* GetFormByNumericID(uint32_t formID);

	TESFileArray* sourceFiles;
	uint32_t formFlags;
	uint32_t formID;
	uint16_t inGameFormFlags;
	uint8_t formType;
};



class NiRefObject
{
public:
	virtual ~NiRefObject();

	uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
	uint32_t QRefCount() const { return refCount & 0x3FF; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() { handle.handle = BSUntypedPointerHandle_21_5_hNull; }

	Handle handle;
};


template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface
{
public:
	static BSPointerHandle<T> CreateHandle(T* ptr);
	static BSPointerHandle<T> GetHandle(T* ptr)
	{
		if (ptr && ptr->QRefCount() == 0)
		{
			return BSPointerHandle<T>();
		}
		return CreateHandle(ptr);
	}
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

enum STORY_EVENT_MEMBER_TYPE
{
	SEM_REF = 0,
	SEM_FORM = 1,
	SEM_LOCATION = 2,
	SEM_VALUE = 3,
	SEM_KEYWORD = 4,
	SEM_NONE = 5
};

struct BGSStoryEventMember
{
	STORY_EVENT_MEMBER_TYPE type;
	uint32_t pad04;
	uint64_t data08;
	uint64_t data10;
};

class BGSRegisteredStoryEvent
{
public:
	uint32_t eventType;
	BSTArray<BGSStoryEventMember>* members;
};


class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager>
{
public:
	uint32_t GetEventIndex(uint32_t eventType) const;
	const BGSRegisteredStoryEvent* GetEventData(uint32_t index) const;
};

class BGSStoryEvent
{
public:
	void LoadGame(BGSLoadGameBuffer* buffer);

	uint32_t eventID;
	uint32_t eventIndex;
	uint64_t memberData[8];
};

// src: PC_PDB_2019 0x1407ec940
void BGSStoryEvent::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
	apLoadGameBuffer->LoadDataEndian(&eventID, 4, 4);
	uint32_t uiuniqueID = 0;
	apLoadGameBuffer->LoadDataEndian(&uiuniqueID, 4, 4);
	uint32_t index = BGSStoryEventManager::QInstance().GetEventIndex(uiuniqueID);
	eventIndex = index;
	const BGSRegisteredStoryEvent* registered = BGSStoryEventManager::QInstance().GetEventData(index);
	uint32_t uimemberCount = 0;
	apLoadGameBuffer->LoadDataEndian(&uimemberCount, 4, 4);
	for (uint32_t i = 0; i < uimemberCount; ++i)
	{
		STORY_EVENT_MEMBER_TYPE etype = SEM_NONE;
		apLoadGameBuffer->LoadDataEndian(&etype, 4, 4);
		switch (etype)
		{
		case 0:
			{
				uint32_t formID = 0;
				apLoadGameBuffer->LoadFormID(formID);
				TESObjectREFR* ref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(formID));
				BSPointerHandle<TESObjectREFR> handle = BSPointerHandleManagerInterface<TESObjectREFR>::GetHandle(ref);
				memberData[i] = handle.handle.handle;
			}
			break;
		case 1:
			{
				uint32_t formID = 0;
				apLoadGameBuffer->LoadFormID(formID);
				memberData[i] = reinterpret_cast<uint64_t>(TESForm::GetFormByNumericID(formID));
			}
			break;
		case 2:
			{
				uint32_t formID = 0;
				apLoadGameBuffer->LoadFormID(formID);
				memberData[i] = reinterpret_cast<uint64_t>(dynamic_cast<BGSLocation*>(TESForm::GetFormByNumericID(formID)));
			}
			break;
		case 3:
			{
				uint32_t value = 0;
				apLoadGameBuffer->LoadDataEndian(&value, 4, 4);
				memberData[i] = value;
			}
			break;
		case 4:
			{
				uint32_t formID = 0;
				apLoadGameBuffer->LoadFormID(formID);
				memberData[i] = reinterpret_cast<uint64_t>(dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(formID)));
			}
			break;
		}
		if (i >= registered->members->size || etype != (*registered->members)[i].type)
		{
			memberData[i] = 0;
		}
	}
}
}   // namespace ns_BGSStoryEvent_LoadGame

// @f4 0x1407ecb70  shared/events/BGSStoryEvent.cpp:221
namespace ns_BGSStoryEvent_CheckMemberType {
extern "C" void* BSTSingletonImplicit_BGSStoryEventManager_QInstance(void* self);
extern "C" void* BGSStoryEventManager_GetEventMemberArray(void* self, uint32_t index);


struct Entry {
    uint32_t unk00;
    uint8_t unk04[0x14];
};

struct Table {
    Entry* data;
    uint8_t unk08[8];
    uint32_t count;
    uint32_t unk14;
};

extern "C" bool BGSStoryEvent_CheckMemberType(BGSStoryEvent* self, uint32_t auiMemberIndex, int aiMemberType)
{
    void* rax = BSTSingletonImplicit_BGSStoryEventManager_QInstance(self);
    Table* table = static_cast<Table*>(BGSStoryEventManager_GetEventMemberArray(rax, self->uiIndex));
    if (table == nullptr || table->count < auiMemberIndex) {
        return false;
    }
    return table->data[auiMemberIndex].unk00 == aiMemberType;
}
}   // namespace ns_BGSStoryEvent_CheckMemberType

// @f4 0x1407ecc10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSStoryEvent_lambda_28310e12_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSStoryEvent_lambda_28310e12_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSStoryEvent_lambda_28310e12_operator_call

// @f4 0x1407ecc90  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSStoryEvent_lambda_6b3a5d69_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x1407ecd20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryEvent_lambda_1f1a354c_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSStoryEvent_lambda_1f1a354c_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSStoryEvent_lambda_1f1a354c_operator_call

// @f4 0x1407ecd70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryEvent_lambda_1f1a354c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSStoryEvent_lambda_1f1a354c_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSStoryEvent_lambda_1f1a354c_helper_func_cdecl

// @f4 0x1407ecdf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryEvent_lambda_b7632754_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSStoryEvent_lambda_b7632754_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSStoryEvent_lambda_b7632754_operator_call

// @f4 0x1407ece10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryEvent_lambda_b7632754_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSStoryEvent_lambda_b7632754_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSStoryEvent_lambda_b7632754_helper_func_cdecl

// @f4 0x142a6af20  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSStoryEvent[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSStoryEvent()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSStoryEvent, 0);
}

// @f4 0x142bc1e40
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStoryEvent()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
