// Functions of shared/tesforms/world/BGSLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSReadWriteLock.h"
#include <atomic>
#include <new>
#include <cstdint>
#include "BSScrapArray.h"
#include "shared/BSFixedStringIBSTCreatorIProcedureEntry.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/ColorValue.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/HashMap.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/OwnedObject.h"
#include "shared/ReadWriteLock.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTableCounts.h"
#include "shared/Scratch.h"
#include "shared/SetEntry.h"
#include "shared/SetTable.h"
#include "shared/ScatterEntry.h"
#include "shared/NoOpFunctor.h"
#include "shared/HashEntry.h"
#include "shared/HashTable.h"
#include "shared/Form.h"
#include "shared/BGSLocalizedString.h"
#include "TESObjectREFR.h"
#include "shared/TESRegionList.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/ScatterTable.h"
#include "BSPointerHandle.h"
#include "shared/Visitor.h"
#include "ENUM_FORM_ID.h"
#include "BSTArray_inst.h"
#include "fields/TESObjectREFR.h"
#include "types/TESFaction.h"
#include "types/ScrapHeap.h"
#include "types/BGSSaveGameBuffer.h"
#include "types/SpecialRefMetaData.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSListForm.h"
#include "types/Calendar.h"
#include "types/BGSLocation.h"
#include "types/TESObjectCELL.h"
#include "BSExtraData.h"
#include "types/BGSEncounterZone.h"
#include "types/ExtraDataList.h"
#include "types/BGSMusicType.h"
#include "enums/BSContainer.h"

// @f4 0x14037d400  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSLocation_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSLocation_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSLocation_lambda_3917b636_operator_call

// @f4 0x14037d450  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSLocation_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSLocation_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSLocation_lambda_4b841932_operator_call

// @f4 0x14037d4a0  shared/tesforms/world/BGSLocation.cpp:95
namespace ns_LocationCleared_RegisterSink {
struct Object;
struct Owner;
Owner* LocationCleared_QEventSource(Object* object);
void BSTEventSource_LocationCleared_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocationCleared_RegisterSink(Object* apSink)
{
    BSTEventSource_LocationCleared_Event_RegisterSink(LocationCleared_QEventSource(apSink), apSink);
}
}   // namespace ns_LocationCleared_RegisterSink

// @f4 0x14037d4d0  shared/tesforms/world/BGSLocation.cpp:100
namespace ns_LocationCleared_UnregisterSink {
struct Object;
struct Owner;
Owner* LocationCleared_QEventSource(Object* object);
void BSTEventSource_LocationCleared_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocationCleared_UnregisterSink(Object* apSink)
{
    BSTEventSource_LocationCleared_Event_UnregisterSink(LocationCleared_QEventSource(apSink), apSink);
}
}   // namespace ns_LocationCleared_UnregisterSink

// @f4 0x14037d500  shared/tesforms/world/BGSLocation.cpp:129
namespace ns_LocationLinked_RegisterSink {
struct Object;
struct Owner;
Owner* LocationLinked_QEventSource(Object* object);
void BSTEventSource_LocationLinked_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocationLinked_RegisterSink(Object* apSink)
{
    BSTEventSource_LocationLinked_Event_RegisterSink(LocationLinked_QEventSource(apSink), apSink);
}
}   // namespace ns_LocationLinked_RegisterSink

// @f4 0x14037d530  shared/tesforms/world/BGSLocation.cpp:138
namespace ns_LocationLinked_UnregisterSink {
struct Object;
struct Owner;
Owner* LocationLinked_QEventSource(Object* object);
void BSTEventSource_LocationLinked_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocationLinked_UnregisterSink(Object* apSink)
{
    BSTEventSource_LocationLinked_Event_UnregisterSink(LocationLinked_QEventSource(apSink), apSink);
}
}   // namespace ns_LocationLinked_UnregisterSink

// @f4 0x14037d750  shared/tesforms/world/BGSLocation.cpp:157
namespace ns_BGSLocation_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase *self) throw();
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *self) throw();


class TESForm : public BaseFormComponent {
public:
    TESForm() throw();
    virtual ~TESForm() throw();
    char formData[0x12];
    unsigned char formType;
    char formTail[5];
};


class TESFullName : public BaseFormComponent {
public:
    BGSLocalizedString fullName;
};


class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    BGSKeywordForm() throw();
    virtual ~BGSKeywordForm() throw();
    void *keywords;
    unsigned numKeywords;
};

struct BSReadWriteLock {
    unsigned uiWriterThread;
    volatile unsigned uiLock;
    BSReadWriteLock() throw();
};

struct BSSpinLockMember : BSSpinLock {
    BSSpinLockMember() throw() {
        owningThread = 0;
        lockCount = 0;
    }
};

template <int Bits, int Age> class BSUntypedPointerHandle {
public:
    unsigned uiHandle;
    BSUntypedPointerHandle() throw() : uiHandle(0) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    Handle hHandle;
    BSPointerHandle() throw() {}
    BSPointerHandle &operator=(const BSPointerHandle &h) throw() {
        hHandle.uiHandle = h.hHandle.uiHandle;
        return *this;
    }
};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

template <class T> class BSTArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArray() throw() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

template <class T> class NiPointer {
public:
    T *pObject;
    NiPointer() throw() : pObject(0) {}
};

class TESFaction;
class QueuedPromoteLocationReferencesTask;

class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm {
public:
    struct SpecialRefData;
    struct UniqueNPCData;
    struct OverrideData;
    struct KEYWORD_DATA;

    BGSLocation() throw();
    virtual ~BGSLocation() throw();

    BGSLocation *pParentLoc;
    TESFaction *pUnreportedCrimeFaction;
    BGSMusicType *pMusicType;
    BGSEncounterZone *pZone;
    ObjectRefHandle hWorldLocMarker;
    float fWorldLocRadius;
    float fActorFadeMult;
    ObjectRefHandle hHorseLocMarker;
    BSTArray<SpecialRefData> SpecialRefsA;
    BSTArray<UniqueNPCData> UniqueNPCsA;
    OverrideData *pOverrideData;
    BSTArray<unsigned int> NewUnloadedRefsA;
    BSTArray<void *> NewSpecialRefsA;
    NiPointer<QueuedPromoteLocationReferencesTask> spPromoteRefsTask;
    BSTArray<ObjectRefHandle> PromotedRefsArray;
    volatile int iLoadedCount;
    unsigned int uiFileOffset;
    BSTArray<KEYWORD_DATA> KeywordDataA;
    BSSpinLockMember LocLoadedLock;
    unsigned int uiLastChecked;
    bool bCleared;
    bool bEverCleared;
    BSReadWriteLock kLocker;
};

// src: PC_PDB_2019 0x14037d750
BGSLocation::BGSLocation() throw() : iLoadedCount(0), LocLoadedLock(), kLocker() {
    uiFileOffset = 0;
    pOverrideData = 0;
    pParentLoc = 0;
    pMusicType = 0;
    pZone = 0;
    pUnreportedCrimeFaction = 0;
    formType = 0x6b;
    hWorldLocMarker = BSUntypedPointerHandle_21_5_hNull;
    hHorseLocMarker = BSUntypedPointerHandle_21_5_hNull;
    fWorldLocRadius = 0.0f;
    bCleared = false;
    bEverCleared = false;
    uiLastChecked = 0;
    fActorFadeMult = 1.0f;
}
}   // namespace ns_BGSLocation_ctor

// @f4 0x14037db70  shared/tesforms/world/BGSLocation.cpp:188
namespace ns_BGSLocation_InitializeData {
// Gives the form its default data: no parent, crime faction, music type or zone; both location markers set to
// the null handle; zero radius; actor fade 1.0; not cleared; last checked 0.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


class TESFaction;
class BGSMusicType;
class BGSEncounterZone;

// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h and BSPointerHandle.h.

class BSUntypedPointerHandle
{
public:
    uint32_t _handle;
};

template <class T>
class BSPointerHandle
{
public:
    BSPointerHandle& operator=(BSPointerHandle other)
    {
        _handle = other._handle;
        return *this;
    }

    BSUntypedPointerHandle _handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;   // the null handle

// src: RTTI (BGSLocation)
class BGSLocation
{
public:
    virtual ~BGSLocation();
    void InitializeData();   // InitializeData (src: CommonLibF4 TESForms.h, slot 0x07)

    unsigned char unknown008[0x48];
    BGSLocation* parentLoc;
    TESFaction* unreportedCrimeFaction;
    BGSMusicType* musicType;
    BGSEncounterZone* zone;
    ObjectRefHandle worldLocMarker;
    float worldLocRadius;
    float actorFadeMult;
    ObjectRefHandle horseLocMarker;
    unsigned char unknown080[0xB0];
    uint32_t lastChecked;
    bool cleared;
    bool everCleared;
};

void BGSLocation::InitializeData()
{
    parentLoc = 0;
    musicType = 0;
    zone = 0;
    unreportedCrimeFaction = 0;
    worldLocMarker = BSUntypedPointerHandle_21_5_hNull;
    horseLocMarker = BSUntypedPointerHandle_21_5_hNull;
    worldLocRadius = 0.0f;
    actorFadeMult = 1.0f;
    cleared = false;
    everCleared = false;
    lastChecked = 0;
}
}   // namespace ns_BGSLocation_InitializeData

// @f4 0x14037eb00  shared/tesforms/world/BGSLocation.cpp:235
class DispatchInterface_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BGSLocation_LoadPartial(uint64_t self)
{
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_13*>(self)->Invoke();
    *reinterpret_cast<uint32_t*>(self + 0x10) = value2;
    return callResult1;
}

// @f4 0x14037eff0  shared/tesforms/world/BGSLocation.cpp:212
namespace ns_BGSLocation_FindInFileFast {
// Forward declarations
struct TESFile;

enum ENUM_FORM_ID : __int32
{
    LCTN_ID = 0x6B
};

// Minimal TESFile - only what this function needs
struct TESFile
{
    char _pad[0x2A8];
    unsigned int m_currentform_iFormID; // FORM::iFormID at offset 0x2A8
};


// Callee declarations // src: PDB 1.10.155
bool __fastcall TESFile_GetMaster(TESFile *apFile);           // TESFile::GetMaster
void __fastcall TESFile_SetOffset(TESFile *apFile, unsigned int uiOffset); // TESFile::SetOffset
ENUM_FORM_ID __fastcall TESFile_GetTESForm(TESFile *apFile);  // TESFile::GetTESForm

// BGSLocation::FindInFileFast // src: PDB 1.10.155
unsigned __int8 __fastcall BGSLocation_FindInFileFast(BGSLocation *thisPtr, TESFile *apFile)
{
    unsigned __int8 result = 0;
    if (apFile != nullptr
        && TESFile_GetMaster(apFile)
        && (thisPtr->uiFileOffset != 0)
        && (TESFile_SetOffset(apFile, thisPtr->uiFileOffset), TESFile_GetTESForm(apFile) == LCTN_ID)
        && (apFile->m_currentform_iFormID == thisPtr->iFormID))
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_BGSLocation_FindInFileFast

// @f4 0x14037f080  shared/tesforms/world/BGSLocation.cpp:896
// name: solver name (callers: location conditions, LocationAllowsReset)

struct LazyChildNode {
    uint64_t pad_00[10];
    LazyChildNode* child;
    uint64_t pad_58[2];
    LazyChildNode* created;

    LazyChildNode* GetChild(bool create);
};

// src: reasoned name (returns the cached child, creating it from the source node when asked)
LazyChildNode* LazyChildNode::GetChild(bool create)
{
    LazyChildNode* result = created;
    if (create && !result && child) {
        result = child->GetChild(true);
    }
    return result;
}

// @f4 0x14037f0b0  shared/tesforms/world/BGSLocation.cpp:911
struct MatchKey;

// Embedded matcher: slot 1 tests a key.
class Matcher
{
public:
    virtual ~Matcher();
    virtual bool Matches(MatchKey* key, void* context);
};

// Node of a singly linked chain of matchers.
struct MatcherNode
{
    uint8_t unk00[0x38];
    Matcher matcher;     // 0x38
    uint8_t unk40[0x10];
    MatcherNode* next;   // 0x50
};

// Returns the first node from node onwards whose matcher accepts key (the start node when there is no key).
MatcherNode* BGSLocation_FindLocationWithKeyword(MatcherNode* node, MatchKey* key)
{
    if (key)
    {
        bool found = false;
        while (node && !found)
        {
            if (!node->matcher.Matches(key, 0))
                node = node->next;
            else
                found = true;
        }
    }
    return node;
}

// @f4 0x14037f130  shared/tesforms/world/BGSLocation.cpp:1560
namespace ns_BGSLocation_SetLocationCleared {
// BGSLocation::SetLocationCleared  // src: PDB 1.10.155

struct BGSLocation {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void AddChange(uint32_t changeMask); // 0x68

    char pad08[0x12c];
    bool bCleared;     // 0x134
    bool bEverCleared; // 0x135

    void SetLocationCleared(bool val);
};

struct BGSClearLocationEvent {
    BGSLocation* pLocation;
};

extern unsigned int BGSClearLocationEvent_uiIndex;

BGSClearLocationEvent* BGSClearLocationEvent_ctor(BGSClearLocationEvent* event, BGSLocation* location);
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
void BGSStoryEventManager_AddEvent(void* manager, unsigned int eventIndex, BGSClearLocationEvent* event);
void TESObjectREFR_Events_SendLocationClearedChange(BGSLocation* location);

void BGSLocation::SetLocationCleared(bool abVal) {
    bCleared = abVal;
    bEverCleared = bEverCleared || abVal;
    if (abVal) {
        BGSClearLocationEvent clearLocationEvent;
        BGSClearLocationEvent_ctor(&clearLocationEvent, this);
        void* manager = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
        BGSStoryEventManager_AddEvent(manager, BGSClearLocationEvent_uiIndex, &clearLocationEvent);
        AddChange(0x80000000);
    }
    TESObjectREFR_Events_SendLocationClearedChange(this);
}
}   // namespace ns_BGSLocation_SetLocationCleared

// @f4 0x14037f1b0  shared/tesforms/world/BGSLocation.cpp:1576
namespace ns_BGSLocation_Reset {
class BGSLocation;
struct TESDataHandlerPostBuildFileListEvent;
class TESObjectList;


// src: reasoned names for the typed interface over the shared array bases.
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin()
    {
        T* first = nullptr;
        if (size)
            first = static_cast<T*>(data);
        return first;
    }

    T* end()
    {
        if (!size)
            return nullptr;
        return static_cast<T*>(data) + size;
    }
};


// src: modding community (NetImmerse primitive array layout).
template <class T>
class NiTPrimitiveArray
{
public:
    virtual ~NiTPrimitiveArray();

    T* data;
    uint16_t capacity;
    uint16_t size;
    uint16_t filledSize;
    uint16_t growBy;
};

// src: modding community (encounter-zone data).
class BGSEncounterZone : public TESForm
{
public:
    void SetDetachTime(unsigned int time);

    TESForm* zoneOwner;
    BGSLocation* location;
};

// src: PC_PDB_2019 (callee names).
class TESObjectCELL : public TESForm
{
public:
    BGSLocation* GetLocation();
    void SetDetachTime(unsigned int time, bool resetAll);
};

// src: modding community (form arrays and interior cell array).
class TESDataHandler
{
public:
    bool singletonInitialized;
    BSTEventSource<TESDataHandlerPostBuildFileListEvent> postBuildFileListEventSource;
    TESObjectList* objectList;
    BSTArray<TESForm*> formArrays[159];
    TESRegionList* regionList;
    NiTPrimitiveArray<TESObjectCELL*> interiorCells;
};

// src: PC_PDB_2019 (singleton pointer).
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// src: PC_PDB_2019 (class name and primary base).
class BGSLocation : public TESForm
{
public:
    void Reset();
};

// src: PC_PDB_2019 0x14037f1b0
void BGSLocation::Reset()
{
    // src: modding community (ECZN form type).
    const unsigned int encounterZoneFormType = 0x6a;
    const unsigned int resetDetachTime = UINT32_MAX;

    for (TESForm* form : BSTSingletonSDMBase_pinstanceS_TESDataHandler->formArrays[encounterZoneFormType]) {
        BGSEncounterZone* zone = static_cast<BGSEncounterZone*>(form);
        if (zone && zone->location == this)
            zone->SetDetachTime(resetDetachTime);
    }

    TESDataHandler* handler = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    const unsigned int cellCount = handler->interiorCells.size;
    for (unsigned int cellIndex = 0; cellIndex < cellCount; ++cellIndex) {
        TESObjectCELL* cell = handler->interiorCells.data[cellIndex];
        if (cell && cell->GetLocation() == this)
            cell->SetDetachTime(resetDetachTime, false);
    }
}
}   // namespace ns_BGSLocation_Reset

// @f4 0x14037f2a0  shared/tesforms/world/BGSLocation.cpp:1308
namespace ns_BGSLocation_IsBoss {
// addr: 0x14037f2a0
// src: public symbol name, PC_PDB_2019 0x14037f2a0
// BGSLocation::IsBoss: true when the reference carries any boss location ref type

class BGSLocationRefType;

class TESObjectREFR
{
public:
    // HasLocationRefType
    bool TESObjectREFR_HasLocationRefType(BGSLocationRefType* apRefType) const;
};

class LocalTESForm
{
public:
    char pad00[0x1a];
    unsigned char ucFormType;                                   // 0x1a
};

enum ForEachResult
{
    kContinue = 0,
    kStop = 1
};

struct BossRefTypeChecker
{
    const TESObjectREFR* pRef;
    bool& bFound;

    ForEachResult operator()(LocalTESForm* apForm)
    {
        bFound = apForm && apForm->ucFormType == 5 && pRef->TESObjectREFR_HasLocationRefType((BGSLocationRefType*)apForm);
        return bFound ? kStop : kContinue;
    }
};

struct FormArray
{
    LocalTESForm** data;                                             // 0x00
    uint32_t capacity;                                          // 0x08
    uint32_t pad0c;
    uint32_t size;                                              // 0x10

    struct iterator
    {
        LocalTESForm** p;
        LocalTESForm*& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(LocalTESForm** o) const { return p != o; }
    };
    iterator begin() { iterator r; r.p = size == 0 ? 0 : data; return r; }
    LocalTESForm** end() { return size == 0 ? 0 : data + size; }

    __forceinline ForEachResult ForEach(BossRefTypeChecker& arFunctor)
    {
        iterator it = begin();
        LocalTESForm** itEnd = end();
        for (; it != itEnd; ++it)
        {
            if (arFunctor(*it) == kStop)
                return kStop;
        }
        return kContinue;
    }
};

class BGSListForm
{
public:
    char pad00[0x20];
    FormArray forms;                                            // 0x20
};

extern BGSListForm* BossLocRefTypeList_pForm;

class LocalBGSLocation
{
public:
    // IsBoss
    static bool BGSLocation_IsBoss(const TESObjectREFR& arRef);
};

bool LocalBGSLocation::BGSLocation_IsBoss(const TESObjectREFR& arRef)
{
    bool bFound = false;
    if (BossLocRefTypeList_pForm && arRef.TESObjectREFR_HasLocationRefType(0))
    {
        BossRefTypeChecker checker = { &arRef, bFound };
        BossLocRefTypeList_pForm->forms.ForEach(checker);
    }
    return bFound;
}
}   // namespace ns_BGSLocation_IsBoss

// @f4 0x14037f360  shared/tesforms/world/BGSLocation.cpp:1328
namespace ns_BGSLocation_GetBossCount {
class BGSLocation;
// Asks the manager in BossLocRefTypeList_pForm, when there is one, to fill in a 32-bit result for the given key through a visitor
// (BGSListForm_ForEachInList_lambda_6733fb5b walks the manager with a two-word context: the key and where to write the result).
struct ResultRequest
{
	void* m_key;
	unsigned int* m_result;
};

void BGSListForm_ForEachInList_lambda_6733fb5b(void* a_manager, ResultRequest* a_request);

extern void* BossLocRefTypeList_pForm;

unsigned int BGSLocation_GetBossCount(void* a_key)
{
	unsigned int uibosscount = 0;
	if (BossLocRefTypeList_pForm)
	{
		ResultRequest request;
		request.m_key = a_key;
		request.m_result = &uibosscount;
		BGSListForm_ForEachInList_lambda_6733fb5b(BossLocRefTypeList_pForm, &request);
		return uibosscount;
	}
	return 0;
}
}   // namespace ns_BGSLocation_GetBossCount

// @f4 0x14037f3b0  shared/tesforms/world/BGSLocation.cpp:932
// src: reasoned — resolves the first available data pointer in an object's
// parent chain.
void *FindInheritedObjectData(const void *object) {
  const uint8_t *data = static_cast<const uint8_t *>(object);
  void *value = *reinterpret_cast<void *const *>(data + 0x60);
  if (value)
    return value;
  const void *parent = *reinterpret_cast<void *const *>(data + 0x50);
  return parent ? FindInheritedObjectData(parent) : 0;
}

// @f4 0x14037f750  shared/tesforms/world/BGSLocation.cpp:1084
namespace ns_BGSLocation_LoadLocation {
extern unsigned tls_index;                // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;  // thread-local load marker

// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

// BGSLocation::HandleLocationLoad  // src: PDB 1.10.155
extern void BGSLocation_HandleLocationLoad(void* apLocation);

// src: PDB 1.10.155
struct BGSLocation
{
    char pad0[0x50];
    BGSLocation* pParentLoc;   // 0x50
    char pad58[0xB0];
    volatile int iLoadedCount; // 0x108
    char pad10C[0x1C];
    BSSpinLock LocLoadedLock;  // 0x128
    void LoadLocation();
};

// Holds the location's spin lock.
struct LockHolder
{
    BSSpinLock* lock;
    LockHolder(BGSLocation* apLocation) : lock(&apLocation->LocLoadedLock) {}
};

// Saves the thread-local load marker on entry; the caller restores it when done.
struct GuardHolder
{
    int saved;
    GuardHolder() : saved(etMemContextS) { etMemContextS = 104; }
};

// BGSLocation::LoadLocation  // src: PDB 1.10.155
void BGSLocation::LoadLocation()
{
    GuardHolder guard;
    LockHolder holder(this);

    BSSpinLock_Lock(holder.lock, nullptr);

    if (++iLoadedCount == 1)
        BGSLocation_HandleLocationLoad(this);

    BGSLocation* pParentLoc = this->pParentLoc;
    if (pParentLoc != nullptr)
        pParentLoc->LoadLocation();

    if (holder.lock != nullptr)
    {
        holder.lock->Unlock();
    }

    etMemContextS = guard.saved;
}
}   // namespace ns_BGSLocation_LoadLocation

// @f4 0x14037fc00  shared/tesforms/world/BGSLocation.cpp:1208
namespace ns_BGSLocation_FillUnloadedRefDataForRef {
// BGSLocation_FillUnloadedRefDataForRef: fills a location record for a reference: its form ID, its worldspace (or its
// interior cell) and the packed coordinates of its exterior cell, 0x7fff7fff when there are none.

class TESObjectCELL;

class TESWorldSpace
{
public:
    unsigned char pad00[0x14];
    unsigned int formID;
};

class TESObjectCELL
{
public:
    void GetDataXandY(short* a_x, short* a_y);

    bool IsInterior() const { return (cellFlags & 1) != 0; }

    unsigned char pad00[0x14];
    unsigned int formID;
    unsigned char pad18[0x28];
    unsigned char cellFlags;
};

class TESObjectREFR
{
public:
    unsigned char pad00[0x14];
    unsigned int formID;
    unsigned char pad18[0xa0];
    TESObjectCELL* parentCell;
};

TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR* a_ref);

struct UnloadedRefData
{
    unsigned int iRefID;
    unsigned int iParentSpaceID;
    unsigned int uiCellKey;
};

void BGSLocation_FillUnloadedRefDataForRef(TESObjectREFR* a_ref, UnloadedRefData& aOutData)
{
    if (!a_ref) {
        return;
    }
    aOutData.iRefID = a_ref->formID;
    TESWorldSpace* worldSpace = TESObjectREFR_GetWorldSpace(a_ref);
    TESObjectCELL* cell = a_ref->parentCell;
    if (worldSpace) {
        aOutData.iParentSpaceID = worldSpace->formID;
        if (cell && !cell->IsInterior()) {
            short x;
            short iy;
            cell->GetDataXandY(&x, &iy);
            aOutData.uiCellKey = (x << 16) | static_cast<unsigned short>(iy);
            return;
        }
    } else if (cell && cell->IsInterior()) {
        aOutData.iParentSpaceID = cell->formID;
        aOutData.uiCellKey = 0x7fff7fff;
        return;
    } else {
        aOutData.iParentSpaceID = 0;
    }
    aOutData.uiCellKey = 0x7fff7fff;
}
}   // namespace ns_BGSLocation_FillUnloadedRefDataForRef

// @f4 0x14037fcb0  shared/tesforms/world/BGSLocation.cpp:1250
namespace ns_BGSLocation_HasRefType {
struct Local20;
struct Arg2;
struct Localm28;

struct Local20
{
	unsigned char u0;
};

struct Arg2
{
	unsigned int u0;
};

struct Localm28
{
	void* p0;
	void* p8;
	void* p10;
};

void BGSLocation_ForEachSpecialRef_lambda_5dbb4ee0(unsigned __int64, void*);

unsigned int BGSLocation_HasRefType(unsigned __int64 auiArg0, unsigned __int64 apType, Arg2* apOutCount)
{
	Localm28 kLocalm28;
	Local20 bfound;
	bfound.u0 = 0;
	if (apOutCount)
	{
	apOutCount->u0 = 0;
	}
	kLocalm28.p0 = &apType;
	kLocalm28.p8 = &bfound;
	kLocalm28.p10 = &apOutCount;
	BGSLocation_ForEachSpecialRef_lambda_5dbb4ee0(auiArg0, &kLocalm28);
	return bfound.u0;
}
}   // namespace ns_BGSLocation_HasRefType

// @f4 0x14037fd10  shared/tesforms/world/BGSLocation.cpp:1280
namespace ns_BGSLocation_IsRefAtLocation {
extern "C" void* TESObjectREFR_GetCurrentLocation(void* self);

struct Cls {
    uint8_t unk00[0x50];
    Cls* next;
};

extern "C" bool BGSLocation_IsRefAtLocation(Cls* self, Cls* apRef, bool abEditorLoc)
{
    bool found = false;
    if (apRef != nullptr) {
        Cls* node;
        if (abEditorLoc) {
            void** vtable = *reinterpret_cast<void***>(apRef);
            typedef void* (__fastcall *Fn)(Cls*);
            node = static_cast<Cls*>(reinterpret_cast<Fn>(vtable[0x260 / 8])(apRef));
        } else {
            node = static_cast<Cls*>(TESObjectREFR_GetCurrentLocation(apRef));
        }
        while (node != nullptr && !found) {
            if (node == self) {
                found = true;
            } else {
                node = node->next;
            }
        }
    }
    return found;
}
}   // namespace ns_BGSLocation_IsRefAtLocation

// @f4 0x14037fd70  shared/tesforms/world/BGSLocation.cpp:1684
namespace ns_BGSLocation_GetKeywordData {
class BGSKeyword;
void BSReadWriteLock_LockForRead( void* lock ) throw();
void BSReadWriteLock_UnlockRead( void* lock ) throw();

struct LookupEntry  // src: reasoned
{
	void* key;
	float value;
};

struct LookupArray  // src: reasoned
{
	LookupEntry* data;
	uint64_t capacity;
	uint32_t count;

	LookupEntry* find( void* key )
	{
		LookupEntry* stop = nullptr;
		LookupEntry* it = nullptr;
		if ( count != 0 )
		{
			it = data;
			stop = it + count;
		}
		LookupEntry* found = nullptr;
		for ( ; it != stop; ++it )
		{
			if ( it->key == key )
			{
				found = it;
				break;
			}
		}
		return found;
	}
};

struct ScopedLock  // src: reasoned
{
	void* lock;
	ScopedLock( void* l ) : lock( l ) { BSReadWriteLock_LockForRead( lock ); }
	~ScopedLock()
	{
		if ( lock )
		{
			BSReadWriteLock_UnlockRead( lock );
		}
	}
};

struct BGSLocation  // src: reasoned
{
	uint64_t header[0x22];
	LookupArray entries;
	uint64_t extra[2];
	uint64_t lockStorage;

	float BGSLocation_GetKeywordData( BGSKeyword* key );  // src: reasoned
};

float BGSLocation::BGSLocation_GetKeywordData( BGSKeyword* apKeyword )
{
	ScopedLock guard( &lockStorage );
	float result = 0.0f;
	if ( apKeyword )
	{
		LookupEntry* found = entries.find( apKeyword );
		if ( found )
		{
			result = found->value;
		}
	}
	return result;
}
}   // namespace ns_BGSLocation_GetKeywordData

// @f4 0x14037ff60  shared/tesforms/world/BGSLocation.cpp:1471
namespace ns_BGSLocation_GetRefTypeFlagValueCount {
class BGSLocation;
class BGSLocationRefType;
struct Query {
    __forceinline Query(void* owner, void* target, uint32_t flags, bool first, bool second) : owner(owner), result(0), target(target), flags(flags), first(first), second(second), results(0) {}

    void* owner;
    void* result;
    void* target;
    uint32_t flags;
    bool first;
    bool second;
    uint8_t pad1e[2];
    union {
        uint64_t results;
        struct {
            uint32_t value;
            uint32_t extra;
        };
    };
};

void BGSLocation_ForEachSpecialRef_RefTypeFlagCheckCounter(void* owner, Query* query);

// Runs a query and returns its value.
uint32_t BGSLocation_GetRefTypeFlagValueCount(BGSLocation* owner, BGSLocationRefType* apType, uint32_t aeFlag, bool abVal, uint32_t* apOutTypeCount, bool abIgnoreDisabled) {
    Query counter(owner, apType, aeFlag, abVal, abIgnoreDisabled);
    BGSLocation_ForEachSpecialRef_RefTypeFlagCheckCounter(owner, &counter);
    if (apOutTypeCount) {
        *apOutTypeCount = counter.extra;
    }
    return counter.value;
}
}   // namespace ns_BGSLocation_GetRefTypeFlagValueCount

// @f4 0x14037ffc0  shared/tesforms/world/BGSLocation.cpp:1484
namespace ns_BGSLocation_CheckLocationCleared {
// src: PC_PDB_2019 0x14037ffc0 — BGSLocation::CheckLocationCleared

extern "C" void* BossLocRefTypeList_pForm;
extern "C" char str_empty[];

extern "C" void BGSLocation_ForEachSpecialRef_RefTypeFlagCheckCounter(void* location, void* counter);
extern "C" void BGSLocation_SetLocationCleared(void* location, bool cleared);
extern "C" void* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
extern "C" void* BGSAudio_QDungeonClearedMusic();
extern "C" void BSMusicEvent_ProcessEvent(const void* event);
extern "C" void* LocationCleared_QEventSource();
extern "C" void BSTEventSource_LocationCleared_Event_Notify(void* source, const void* event);

// The keyword-form subobject at offset 0x38: virtual slot 1 tests a keyword.
class BGSKeywordForm {
public:
    virtual bool FirstSlot(void* keyword, unsigned int flags);
    virtual bool HasKeyword(void* keyword, unsigned int flags);
};

struct DefaultObjectManager {
    char pad[0x818];
    void* clearedKeyword;
};

struct RefTypeFlagCheckCounter {
    void* location;
    void* flagTable;
    uint64_t pSearchType;
    uint32_t eSearchFlag;
    uint8_t flag1c;
    uint8_t flag1d;
    uint32_t matched20;
    uint32_t count;
};

struct BSMusicEvent {
    void* source;
    uint32_t type;
    const char* name;
};

struct LocationClearedEvent {
    uint32_t cleared;
};

class BGSLocation {
public:
    char pad00[0x38];
    BGSKeywordForm keywordChecker;
    char pad40[0xF0];
    uint32_t uiLastChecked;
    bool bCleared;
    char pad138[0x8];

    bool CheckLocationCleared(unsigned int auiCurrentTime, bool abForceCheck);
};

bool BGSLocation::CheckLocationCleared(unsigned int auiCurrentTime, bool abForceCheck)
{
    if (!abForceCheck && auiCurrentTime - uiLastChecked == 0)
        return bCleared;

    uiLastChecked = auiCurrentTime;
    const bool wasCleared = bCleared;

    {
        RefTypeFlagCheckCounter counter;
        counter.flagTable = BossLocRefTypeList_pForm;
        counter.location = this;
        counter.pSearchType = 0;
        counter.eSearchFlag = 0;
        counter.flag1c = 1;
        counter.flag1d = 1;
        counter.matched20 = 0;
        counter.count = 0;

        BGSLocation_ForEachSpecialRef_RefTypeFlagCheckCounter(this, &counter);

        if (counter.count != 0)
            BGSLocation_SetLocationCleared(this, counter.matched20 >= counter.count);
    }

    LocationClearedEvent clearedEvent;
    if (wasCleared != bCleared && bCleared) {
        DefaultObjectManager* manager = static_cast<DefaultObjectManager*>(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance());
        if (keywordChecker.HasKeyword(manager->clearedKeyword, 0)) {
            void* music = BGSAudio_QDungeonClearedMusic();
            if (music) {
                BSMusicEvent event = { static_cast<char*>(music) + 0x20, 0, str_empty };
                BSMusicEvent_ProcessEvent(&event);
            }
            BSTEventSource_LocationCleared_Event_Notify(LocationCleared_QEventSource(), &clearedEvent);
        }
    }

    return bCleared;
}
}   // namespace ns_BGSLocation_CheckLocationCleared

// @f4 0x1403800d0  shared/tesforms/world/BGSLocation.cpp:1522
namespace ns_BGSLocation_OutputSpecialRefData {
// Formats the object into the supplied result record.
void BGSLocation_ForEachSpecialRef_lambda_b6e3d904(void* object, void* result);

// A single boolean result slot, zero-initialized before the formatter runs.
struct ResultRecord {
    bool ready;
};

class BGSLocation {
public:
    void BGSLocation_OutputSpecialRefData();
};

void BGSLocation::BGSLocation_OutputSpecialRefData() {
    ResultRecord result = {};
    BGSLocation_ForEachSpecialRef_lambda_b6e3d904(this, &result);
}
}   // namespace ns_BGSLocation_OutputSpecialRefData

// @f4 0x140380320  shared/tesforms/world/BGSLocation.cpp:2165
namespace ns_BGSLocation_AddNewUnloadedRef {
template <class T>
struct BSTArray
{
    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

struct TESObjectREFR;
struct BGSLocation;
struct Object5;

struct VTable13
{
    void* pad0[0x0d];
    void* vf13;
};

struct TESObjectREFR
{
    VTable13* vtable;
    uint8_t pad8[0xc];
    int iFormID;
    uint8_t pad18[0xe8];
    ExtraDataList* spExtraList_pPtr;
};

struct BGSLocation
{
    VTable13* vtable;
    uint8_t pad8[0xb0];
    BSTArray<uint32_t> NewUnloadedRefsA;
    uint8_t padd0[0x38];
    volatile int iLoadedCount;
    void AddNewUnloadedRef(TESObjectREFR* apRef);
};

struct Object5
{
    uint8_t pad0[0xb8];
    BSTArray<uint32_t> NewUnloadedRefsA;
    uint8_t padd0[0x38];
    volatile int iLoadedCount;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern void* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
BGSLocation* ExtraDataList_GetLocation(void*);
void ExtraDataList_SetLocation(void*, BGSLocation*);
unsigned char TESForm_IsCreated(void*, void*);
void* BGSDynamicPersistenceManager_PromoteReference(void*, void*, void*);
void* BGSDynamicPersistenceManager_DemoteReference(void*, void*, void*, bool);
void* RemoveFirstEqual_unsigned_int_BSTArrayHeapAllocator_unsigned_int(void*, void*);
uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

void BGSLocation::AddNewUnloadedRef(TESObjectREFR* apRef)
{
    StackObj20 tmp;
    uint32_t tmp2;
    if (apRef)
    {
        if (TESForm_IsCreated(apRef, apRef) != 0)
        {
            Object5* result = (Object5*)ExtraDataList_GetLocation(*(void* *)&(apRef)->spExtraList_pPtr);
            uint32_t value = (apRef)->iFormID;
            BSTArray<uint32_t>* arr = &NewUnloadedRefsA;
            tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            tmp.m8 = arr;
            auto t2 = arr->capacity;
            uint32_t index = BSTArrayBase_AddUninitialized((uint8_t*)arr + 0x10, &tmp, t2, 4);
            uint32_t* dst = arr->data + index;
            if (dst != 0)
                *dst = value;
            ExtraDataList_SetLocation(*(void* *)&(apRef)->spExtraList_pPtr, this);
            ((void (__fastcall *)(TESObjectREFR*, int))apRef->vtable->vf13)(apRef, 0x40000000);
            auto t1 = vtable->vf13;
            ((void (__fastcall *)(BGSLocation*, int))t1)(this, 0x20000000);
            if ((iLoadedCount) != 0)
                BGSDynamicPersistenceManager_PromoteReference(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager, apRef, this);
            if (result != 0)
            {
                tmp2 = (apRef)->iFormID;
                RemoveFirstEqual_unsigned_int_BSTArrayHeapAllocator_unsigned_int(&result->NewUnloadedRefsA, &tmp2);
                if (result->iLoadedCount != 0)
                    BGSDynamicPersistenceManager_DemoteReference(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager, apRef, result, false);
            }
        }
    }
}
}   // namespace ns_BGSLocation_AddNewUnloadedRef

// @f4 0x140380450  shared/tesforms/world/BGSLocation.cpp:2197
namespace ns_BGSLocation_AddNewSpecialRef {
// src: PC_PDB_2019 0x140380450
// BGSLocation::AddNewSpecialRef

class BGSLocation;
class ExtraDataList;
class TESObjectREFR;

template <class First, class Second>
struct BSTTuple
{
    First first;
    Second second;
};

struct Ctx
{
    TESObjectREFR* ref;
    bool* removed;
};

class Array
{
public:
    void ForEachRemovable(Ctx& ctx, bool remove);
};

template <class T, class Allocator>
class BSTArray : public Array
{
public:
    Allocator allocator;
    BSTArrayBase base;
    T* data;
};

class TESForm
{
public:
    virtual void vf0() = 0;
    virtual void GetFormComponentType() = 0;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void InitializeData() = 0;
    virtual void ClearData() = 0;
    virtual void Load() = 0;
    virtual void LoadPartial() = 0;
    virtual void LoadEdit() = 0;
    virtual void CreateDuplicateForm() = 0;
    virtual void SetModified(uint32_t flags) = 0;

    bool IsCreated() const;

    unsigned char pad0[0x0c];
    uint32_t uiFileOffset;
    unsigned char pad1[0x08];
};

class TESObjectREFR : public TESForm
{
public:
    BGSLocationRefType* GetFirstLocationRefType() const;

    unsigned char pad2[0xe0];
    ExtraDataList* spExtraList;
};

class ExtraDataList
{
public:
    BGSLocation* GetLocation() const;
    void SetLocation(BGSLocation* location);
    void AddLocationRefType(BGSLocationRefType* type);
};

typedef BSTTuple<BGSLocationRefType*, uint32_t> SpecialRefData;

template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& array, const T& value);

class BGSLocation : public TESForm
{
public:
    void AddNewSpecialRef(TESObjectREFR* apRef, BGSLocationRefType* apLRT);

    unsigned char pad3[0xb0];
    BSTArray<SpecialRefData, BSTArrayHeapAllocator> NewSpecialRefsA;
};

// src: PC_PDB_2019 0x140380450
void BGSLocation::AddNewSpecialRef(TESObjectREFR* apRef, BGSLocationRefType* apLRT)
{
    if (!apRef)
        return;
    if (!apRef->IsCreated())
        return;

    BGSLocation* loc = apRef->spExtraList->GetLocation();
    if (loc && apRef->GetFirstLocationRefType())
    {
        bool bremoved = false;
        Ctx ctx = {apRef, &bremoved};
        loc->NewSpecialRefsA.ForEachRemovable(ctx, true);
        if (bremoved && (loc != this || !apLRT))
            loc->SetModified(0x10000000);
    }

    if (apLRT)
    {
        SpecialRefData newdata = {apLRT, apRef->uiFileOffset};
        AddUnique<SpecialRefData>(NewSpecialRefsA, newdata);
        SetModified(0x10000000);
        apRef->spExtraList->AddLocationRefType(apLRT);
        apRef->spExtraList->SetLocation(this);
        apRef->SetModified(0x40000000);
    }
}
}   // namespace ns_BGSLocation_AddNewSpecialRef

// @f4 0x140380570  shared/tesforms/world/BGSLocation.cpp:2240
namespace ns_BGSLocation_RemoveNewRefFromInvalidLocations {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};


class BGSLocation;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BGSLocation* GetLocation() const;
};

// src: PC_PDB_2019 (TESObjectREFR: its extra data list at 0x100)
class TESObjectREFR : public TESForm
{
public:
    char cTESObjectREFR[0x100 - sizeof(TESForm)];
    ExtraDataList* pExtraList;   // 0x100
};

enum
{
    FORM_TYPE_LOCATION = 107,   // 'LCTN'
};

// src: PC_PDB_2019 (TESDataHandler: the form arrays by type at 0x68)
class TESDataHandler
{
public:
    // Calls the functor for each set form of a type until it stops.
    template <class F>
    __forceinline void ForEachFormOfType(int aeType, F& arFunc)
    {
        const BSTArray<TESForm*>& kForms = pFormArrayA[aeType];
        for (BSTArray<TESForm*>::const_iterator it = kForms.begin(), itEnd = kForms.end(); it != itEnd; ++it)
        {
            if (*it && arFunc(*it) == BSContainer::Stop)
                break;
        }
    }

    char cTESDataHandler[0x68];
    BSTArray<TESForm*> pFormArrayA[159];
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;    // TESDataHandler::pinstanceS

// The lambda in BGSLocation.cpp that drops a new reference from the locations it does not belong to.
class LocalLambda
{
public:
    LocalLambda(BGSLocation*& arpLocation, TESObjectREFR& arRef) : rpLocation(arpLocation), rRef(arRef) {}
    BSContainer::ForEachResult BGSLocation_lambda_15106a3c_operator_call(TESForm* apForm) const;
    __forceinline BSContainer::ForEachResult operator()(TESForm* apForm) const { return BGSLocation_lambda_15106a3c_operator_call(apForm); }

    BGSLocation*& rpLocation;
    TESObjectREFR& rRef;
};

// src: PC_PDB_2019 (BGSLocation)
class BGSLocation : public TESForm
{
public:
    static void RemoveNewRefFromInvalidLocations(TESObjectREFR& arRef);
};

// src: PC_PDB_2019 0x140380570
void BGSLocation::RemoveNewRefFromInvalidLocations(TESObjectREFR& arRef)
{
    if (arRef.IsCreated())
    {
        BGSLocation* pvalidloc = arRef.pExtraList->GetLocation();
        LocalLambda* pkRemove = &LocalLambda(pvalidloc, arRef);
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->ForEachFormOfType(FORM_TYPE_LOCATION, *pkRemove);
    }
}
}   // namespace ns_BGSLocation_RemoveNewRefFromInvalidLocations

// @f4 0x140380820  shared/tesforms/world/BGSLocation.cpp:1774
namespace ns_BGSLocation_IsRefDead {
extern uint8_t MetaMapLock;

struct HashEntry {
    uint32_t key;
    uint32_t first;
    uint32_t second;
    uint32_t unk0C;
    HashEntry* next;
    uint64_t unk18;
};

extern HashEntry* BGSLocation_MetaDataMap_pTable;
extern uint32_t BGSLocation_MetaDataMap_uiSize;
extern HashEntry* BGSLocation_MetaDataMap_pTerminator;


void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool IsRefMetaDataDead(uint32_t key, SpecialRefMetaData* value);

bool BGSLocation_IsRefDead(uint32_t key)
{
    uint32_t keyCopy = key;
    SpecialRefMetaData metadata;
    metadata.uiFlags = 0;
    metadata.uiLastSeenTime = 0;
    BSReadWriteLock_LockForRead(&MetaMapLock);
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, keyCopy, 0);
    HashEntry* found = 0;
    HashEntry* entry = 0;
    if (BGSLocation_MetaDataMap_pTable)
        entry = (HashEntry*)((uint8_t*)BGSLocation_MetaDataMap_pTable + (size_t)((BGSLocation_MetaDataMap_uiSize - 1) & hash) * 0x18);
    if (entry && entry->next) {
        do {
            if (entry->key == keyCopy) {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != BGSLocation_MetaDataMap_pTerminator);
    }
    bool ok = found != 0;
    if (ok) {
        metadata.uiFlags = found->first;
        metadata.uiLastSeenTime = found->second;
    }
    BSReadWriteLock_UnlockRead(&MetaMapLock);
    if (ok)
        return IsRefMetaDataDead(keyCopy, &metadata);
    return false;
}
}   // namespace ns_BGSLocation_IsRefDead

// @f4 0x140380900  shared/tesforms/world/BGSLocation.cpp:1790
namespace ns_BGSLocation_IsRefDestroyed {
extern unsigned char BGSLocation_MetaDataMap_uiSize[];
extern unsigned char BGSLocation_MetaDataMap_pTerminator[];
extern unsigned char BGSLocation_MetaDataMap_pTable[];
extern unsigned char MetaMapLock[];
void BSCRC32_GenerateCRC_2(__int64, int, int);
void BSReadWriteLock_LockForRead(__int64);
unsigned char BSReadWriteLock_UnlockRead(__int64, __int64, __int64);

bool BGSLocation_IsRefDestroyed(unsigned int auiRefID)
{
    unsigned int v1003;
    __int64 v1004;
    __int64 v1005;
    unsigned int v1020;
    __int64 v1019;

    unsigned int v1021;
    __int64 v1035;
    __int64 v1038;
    __int64 v1036;
    unsigned int v1037;

    int v_lh0;
    __int64 v1039;
    __int64 v1040;

    __int64 v1042;
    __int64 v1043;
    unsigned char v1044;
    __int64 v1045;
    unsigned char unlockRead;
    unsigned int v1059;
    unsigned char v1060;
    unsigned int v1061;
    unsigned char v1064;
    __int64 t6;
    __int64 t7;
    v1003 = (unsigned int)((unsigned int)(auiRefID));
    v1004 = (__int64)((__int64)MetaMapLock);
    v1005 = (unsigned int)((unsigned int)0);
    BSReadWriteLock_LockForRead((__int64)(v1004));
    v1019 = (__int64)((__int64)&v_lh0);
    v1020 = (unsigned int)((unsigned int)0);
    v1021 = (unsigned int)(v1003);
    BSCRC32_GenerateCRC_2((__int64)(v1019), (int)((int)(v1021)), (int)((int)(v1020)));
    v1035 = (__int64)((__int64)(*(__int64*)BGSLocation_MetaDataMap_pTable));
    v1036 = (unsigned int)((unsigned int)(v1005));
    if (v1035 != (__int64)0) {
        __int64 v1041;
        v1037 = (unsigned int)((int)(*(int*)BGSLocation_MetaDataMap_uiSize));
        v1038 = (unsigned int)(v_lh0);
        v1039 = (unsigned int)(v1037 - (unsigned int)1);
        v1040 = (__int64)(v1039 & v1038);
        t6 = (__int64)(v1040 << (int)1);
        v1041 = (__int64)(v1040 + t6);
        t7 = (__int64)(v1041 << (int)3);
        v1042 = (__int64)(v1035 + t7);
        if (v1042 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1042) + 16) != v1005) {
                v1043 = (__int64)((__int64)(*(__int64*)BGSLocation_MetaDataMap_pTerminator));
                LocalL:;
                if ((int)*(int*)((char*)(v1042)) != (int)(v1003)) {
                    v1042 = (__int64)(*(__int64*)((char*)(v1042) + 16));
                    if (v1042 == (__int64)0) goto LCopy;
                    if (v1042 != v1043) goto LocalL;
                    goto LCopy;
                }
                v1036 = (__int64)(v1042);
            }
        }
    }
    LCopy:;
    v1044 = (unsigned char)(v1036 != (__int64)0);
    if (v1044 != (unsigned char)0) {
        v1005 = (unsigned int)(*(int*)((char*)(v1036) + 4));
    }
    v1045 = (__int64)((__int64)MetaMapLock);
    unlockRead = (unsigned char)BSReadWriteLock_UnlockRead((__int64)(v1045), (__int64)(v1036), (__int64)(v1035));
    if (v1044 != (unsigned char)0) {
        v1059 = (unsigned int)((unsigned int)(v1005) >> (unsigned char)2);
        v1060 = (unsigned char)((unsigned char)(v1059) & (unsigned char)1);
        v1061 = (unsigned int)(v1060);
        return (bool)(((__int64)((int)(v1061))) != 0);
    }
    v1064 = (unsigned char)((unsigned char)0);
    return ((__int64)(v1064)) != 0;
}
}   // namespace ns_BGSLocation_IsRefDestroyed

// @f4 0x1403809c0  shared/tesforms/world/BGSLocation.cpp:1807
namespace ns_BGSLocation_GetRefMetaData {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

class LookupTable;
class LookupValue;
extern LookupTable BGSLocation_MetaDataMap_at_8;
extern BSSpinLock MetaMapLock;
bool BSTScatterTableBase_GetAtImpl_SpecialRefMetaData(LookupTable* table, const uint32_t& key, LookupValue* value);

// src: locked hash lookup by a 32-bit key; the callee copies the mapped value on a hit.
bool FindLockedMapValue(uint32_t auiRefID, LookupValue* arOutData)
{
    BSReadWriteLock_LockForRead(&MetaMapLock);
    bool found = BSTScatterTableBase_GetAtImpl_SpecialRefMetaData(&BGSLocation_MetaDataMap_at_8, auiRefID, arOutData);
    BSReadWriteLock_UnlockRead(&MetaMapLock);
    return found;
}
}   // namespace ns_BGSLocation_GetRefMetaData

// @f4 0x140380cd0  shared/tesforms/world/BGSLocation.cpp:1850
namespace ns_BGSLocation_SetRefMetaDataFlag {
// src: PC_PDB_2019 0x140380cd0
// BGSLocation::SetRefMetaDataFlag

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiKey, unsigned int uiSeed);
}


struct SpecialRefMetaData
{
    enum FLAG
    {
        kFlag_0 = 0,
        kFlag_1 = 1
    };

    unsigned int uiFlags;       // 0x00
    unsigned int uiUnknown04;   // 0x04
};

struct SpecialRefMetaDataEntry
{
    unsigned int             uiRefID;      // 0x00
    SpecialRefMetaData       value;        // 0x04
    unsigned int             uiUnknown0C;  // 0x0C
    SpecialRefMetaDataEntry* pNext;        // 0x10
};

class SpecialRefMetaDataMap
{
public:
    unsigned int             uiUnknown00;   // 0x00
    unsigned int             uiCapacity;    // 0x04
    unsigned int             uiUnknown08;   // 0x08
    unsigned int             uiUnknown0C;   // 0x0C
    SpecialRefMetaDataEntry* pChainEnd;     // 0x10
    unsigned int             uiUnknown18;   // 0x18
    unsigned int             uiUnknown1C;   // 0x1C
    SpecialRefMetaDataEntry* pTable;        // 0x20
};

extern SpecialRefMetaDataMap BGSLocation_MetaDataMap_at_8;
extern BSReadWriteLock MetaMapLock;

class BGSLocation
{
public:
    static bool IsRefDisabled(unsigned int auiRefID);
    static void SetRefMetaData(unsigned int auiRefID, const SpecialRefMetaData& arMetaData);
    static void SetRefMetaDataFlag(unsigned int auiRefID, SpecialRefMetaData::FLAG aeFlag, bool abVal);
};

void BGSLocation::SetRefMetaDataFlag(unsigned int auiRefID, SpecialRefMetaData::FLAG aeFlag, bool abVal)
{
    unsigned int uiFlags = 0;
    SpecialRefMetaData metadata;

    metadata.uiUnknown04 = 0;

    MetaMapLock.LockForRead();

    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, auiRefID, 0);

    SpecialRefMetaDataEntry* pEntry = 0;
    SpecialRefMetaDataEntry* pBucket = BGSLocation_MetaDataMap_at_8.pTable;
    if (pBucket)
    {
        pBucket += uiCRC & (BGSLocation_MetaDataMap_at_8.uiCapacity - 1);
        if (pBucket && pBucket->pNext)
        {
            do
            {
                if (pBucket->uiRefID == auiRefID)
                {
                    pEntry = pBucket;
                    break;
                }
                pBucket = pBucket->pNext;
            }
            while (pBucket && pBucket != BGSLocation_MetaDataMap_at_8.pChainEnd);
        }
    }

    bool bFound = pEntry != 0;
    if (bFound)
    {
        uiFlags = pEntry->value.uiFlags;
        metadata.uiUnknown04 = pEntry->value.uiUnknown04;
    }

    MetaMapLock.UnlockRead();

    if (abVal)
        uiFlags |= 1 << aeFlag;
    else
        uiFlags &= ~(1 << aeFlag);

    metadata.uiFlags = uiFlags;

    if (!bFound && aeFlag != ::SpecialRefMetaData::DISABLED)
    {
        if (BGSLocation::IsRefDisabled(auiRefID))
            uiFlags |= 2;
        else
            uiFlags &= ~2u;

        metadata.uiFlags = uiFlags;
    }

    BGSLocation::SetRefMetaData(auiRefID, metadata);
}
}   // namespace ns_BGSLocation_SetRefMetaDataFlag

// @f4 0x140380de0  shared/tesforms/world/BGSLocation.cpp:1867

extern unsigned char BGSLocation_MetaDataMap_uiSize_global[];
extern unsigned char BGSLocation_MetaDataMap_pTerminator_global[];
extern unsigned char BGSLocation_MetaDataMap_pTable_global[];
extern unsigned char MetaMapLock_global[];
unsigned char BGSLocation_IsRefDisabled(int);
void BGSLocation_SetRefMetaData(int, __int64);
void BSCRC32_GenerateCRC_2(__int64, int, int);
void BSReadWriteLock_LockForRead(__int64);
void BSReadWriteLock_UnlockRead(__int64, __int64, __int64);

void BGSLocation::SetRefMetaDataSeenTime(unsigned int auiRefID, unsigned int auiVal)
{
    unsigned int v1006;
    __int64 v1007;
    __int64 v1008;
    unsigned int v1009;
    struct { int f0; int f4; } v_lh2;
    unsigned int v1010;
    __int64 v1024;
    unsigned int v1025;
    unsigned int v1026;
    __int64 v1040;
    __int64 v1041;
    unsigned int v1042;
    __int64 v1043;
    int v_lh0;
    __int64 v1044;
    __int64 v1045;
    __int64 v1046;
    __int64 v1047;
    __int64 v1048;
    unsigned char v1049;
    __int64 v1050;
    unsigned int v1064;
    unsigned char refDisabled;
    unsigned int v1078;
    __int64 v1079;
    unsigned int v1080;
    __int64 t6;
    __int64 t7;
    v1006 = (unsigned int)((unsigned int)(auiRefID));
    v1007 = (unsigned int)((unsigned int)0);
    v1008 = (__int64)((__int64)MetaMapLock_global);
    v1009 = (unsigned int)((unsigned int)(auiVal));
    v_lh2.f0 = (int)((unsigned int)(v1007));
    v1010 = (unsigned int)((unsigned int)(v1007));
    BSReadWriteLock_LockForRead((__int64)(v1008));
    v1024 = (__int64)((__int64)&v_lh0);
    v1025 = (unsigned int)((unsigned int)0);
    v1026 = (unsigned int)(v1006);
    BSCRC32_GenerateCRC_2((__int64)(v1024), (int)((int)(v1026)), (int)((int)(v1025)));
    v1040 = (__int64)((__int64)(*(__int64*)BGSLocation_MetaDataMap_pTable_global));
    v1041 = (unsigned int)((unsigned int)(v1007));
    if (v1040 != (__int64)0) {
        v1042 = (unsigned int)((int)(*(int*)BGSLocation_MetaDataMap_uiSize_global));
        v1043 = (unsigned int)(v_lh0);
        v1044 = (unsigned int)(v1042 - (unsigned int)1);
        v1045 = (__int64)(v1044 & v1043);
        t6 = (__int64)(v1045 << (int)1);
        v1046 = (__int64)(v1045 + t6);
        t7 = (__int64)(v1046 << (int)3);
        v1047 = (__int64)(v1040 + t7);
        if (v1047 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1047) + 16) != v1007) {
                v1048 = (__int64)((__int64)(*(__int64*)BGSLocation_MetaDataMap_pTerminator_global));
                LocalL:;
                if ((int)*(int*)((char*)(v1047)) != (int)(v1006)) {
                    v1047 = (__int64)(*(__int64*)((char*)(v1047) + 16));
                    if (v1047 == (__int64)0) goto LCopy;
                    if (v1047 != v1048) goto LocalL;
                    goto LCopy;
                }
                v1041 = (__int64)(v1047);
            }
        }
    }
    LCopy:;
    v1049 = (unsigned char)(v1041 != (__int64)0);
    if (v1049 != (unsigned char)0) {
        v1007 = (unsigned int)(*(int*)((char*)(v1041) + 4));
        v1010 = (unsigned int)(*(int*)((char*)(v1041) + 8));
        v_lh2.f0 = (int)((unsigned int)(v1007));
    }
    v1050 = (__int64)((__int64)MetaMapLock_global);
    BSReadWriteLock_UnlockRead((__int64)(v1050), (__int64)(v1040), (__int64)(v1041));
    if (v1010 != v1009) {
        v_lh2.f4 = (int)(v1009);
        if (v1049 == (unsigned char)0) {
            v1064 = (unsigned int)(v1006);
            refDisabled = (unsigned char)BGSLocation_IsRefDisabled((int)((int)(v1064)));
            if (refDisabled != (unsigned char)0) {
                v1078 = (unsigned int)((unsigned int)(v1007) | (unsigned int)2);
            } else {
                v1078 = (unsigned int)((unsigned int)(v1007) & (unsigned int)(-3));
            }
            v_lh2.f0 = (int)(v1078);
        }
        v1079 = (__int64)((__int64)&v_lh2);
        v1080 = (unsigned int)(v1006);
        BGSLocation_SetRefMetaData((int)((int)(v1080)), (__int64)(v1079));
    }
    return;
}


// @f4 0x140380ee0  shared/tesforms/world/BGSLocation.cpp:1887
namespace ns_BGSLocation_GetUnreportedCrimeFactionForRef {
struct ChainNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    ChainNode* next;
    void* value;
};

ChainNode* TESObjectREFR_GetCurrentLocation(void* owner);

void* BGSLocation_GetUnreportedCrimeFactionForRef(TESObjectREFR* apRef)
{
    void* result = nullptr;
    if (apRef != nullptr)
    {
        ChainNode* node = TESObjectREFR_GetCurrentLocation(apRef);
        while (node != nullptr && result == nullptr)
        {
            result = node->value;
            node = node->next;
        }
    }
    return result;
}
}   // namespace ns_BGSLocation_GetUnreportedCrimeFactionForRef

// @f4 0x140380f20  shared/tesforms/world/BGSLocation.cpp:1907
#pragma push_macro("LocalBGSLocation")
#pragma push_macro("LocalBSPointerHandle")
#pragma push_macro("LocalBSUntypedPointerHandle")
namespace ns_BGSLocation_SetPluginLocData {
// addr: 0x140380f20
// src: reasoned from PC_PDB_2019 0x140380f20
// BGSLocation::SetPluginLocData: keeps the plugin-supplied location data of one reference.
// A non-zero location id stores reference to location in the plugin location table,
// id 0 removes the reference from it.

#define LocalBGSLocation BGSLocation
#define LocalBSUntypedPointerHandle BSUntypedPointerHandle
#define LocalBSPointerHandle BSPointerHandle

// The memory context of the current thread; the table work below runs in context 0x68.
extern __declspec(thread) unsigned int etMemContextS;


// A raw pointer handle: the index into the engine's reference table plus a tag.
template <int A, int B>
class LocalBSUntypedPointerHandle
{
public:
    unsigned int m_uiHandle;   // +0x00
};

// A typed wrapper around one of those handles, passed by address.
template <class T, class H>
class LocalBSPointerHandle : public H
{
public:
    LocalBSPointerHandle(const LocalBSPointerHandle& arOther);
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiValue, unsigned int auiSeed) throw();
}


extern ScatterTable BGSLocation_PluginLocData_at_8;   // the table itself
extern void* BGSLocation_PluginLocData_pTable;                     // the free-entry sentinel of the table


typedef LocalBSPointerHandle<TESObjectREFR, LocalBSUntypedPointerHandle<21, 5> > Handle;

extern "C" bool BSTScatterTableKernel_SetAt_BGSLocation(ScatterTable& arTable, void* apEntry, unsigned int auiHash,
                              const Handle& akKey, const unsigned int& auiValue,
                              NoOpPreviousValueFunctor& arFunctor) throw();
extern "C" void BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(ScatterTable& arTable) throw();
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation(ScatterTable& arTable, void* apEntry, unsigned int auiHash,
                              const Handle& akKey, unsigned int& arValue) throw();

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    unsigned int uiPrevious;
};

// Store one reference in the table, rehashing while it is full.
static inline void InsertLocData(ScatterTable& arTable, unsigned int auiHash,
                                           const Handle& akKey, const unsigned int& auiValue)
{
    NoOpPreviousValueFunctor kFunctor;
    while (!BSTScatterTableKernel_SetAt_BGSLocation(arTable, BGSLocation_PluginLocData_pTable, auiHash, akKey, auiValue, kFunctor))
        BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(arTable);
}

// Drop the reference from the table; the value slot is handed over for the removed entry.
static inline void RemoveLocData(ScatterTable& arTable, unsigned int auiHash,
                                           const Handle& akKey, unsigned int& arValue)
{
    BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation(arTable, BGSLocation_PluginLocData_pTable, auiHash, akKey, arValue);
}

class LocalBGSLocation
{
public:
    static void SetPluginLocData(Handle ahRef, unsigned int auiLocID);
};

void LocalBGSLocation::SetPluginLocData(Handle ahRef, unsigned int auiLocID)
{
    ScopedMemoryContext kContext(0x68);

    if (auiLocID)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, ahRef.m_uiHandle, 0);
        InsertLocData(BGSLocation_PluginLocData_at_8, uiHash, ahRef, auiLocID);
    }
    else
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, ahRef.m_uiHandle, 0);
        RemoveLocData(BGSLocation_PluginLocData_at_8, uiHash, ahRef, auiLocID);
    }
}
}   // namespace ns_BGSLocation_SetPluginLocData
#pragma pop_macro("LocalBGSLocation")
#pragma pop_macro("LocalBSPointerHandle")
#pragma pop_macro("LocalBSUntypedPointerHandle")

// @f4 0x140381030  shared/tesforms/world/BGSLocation.cpp:1920
namespace ns_BGSLocation_GetPluginLocData {
// src: PC_PDB_2019 0x140381030
// Shared/TESForms/World/BGSLocation.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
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
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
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

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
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

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, typename Traits::hash_policy()(kKey));
        if (pEntry)
        {
            rValue = pEntry->kValue;
            return true;
        }
        return false;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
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

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& kOther) : uiHandle(kOther.uiHandle) {}

    bool operator==(const BSUntypedPointerHandle& kOther) const { return uiHandle == kOther.uiHandle; }

    unsigned int uiHandle;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <>
struct BSTScatterTableDefaultHashPolicy<ObjectRefHandle>
{
    unsigned int operator()(const ObjectRefHandle& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey.uiHandle, 0);
        return uiHash;
    }
};

class BGSLocation
{
public:
    static unsigned int GetPluginLocData(ObjectRefHandle ahRef);
};

// plugin location data, by reference handle
extern BSTHashMap<ObjectRefHandle, unsigned int, BSTDefaultScatterTable> BGSLocation_PluginLocData;

unsigned int BGSLocation::GetPluginLocData(ObjectRefHandle ahRef)
{
    unsigned int uiData = 0;
    BGSLocation_PluginLocData.GetValue(ahRef, uiData);
    return uiData;
}
}   // namespace ns_BGSLocation_GetPluginLocData

// @f4 0x140381330  shared/tesforms/world/BGSLocation.cpp:1982
namespace ns_BGSLocation_RemoveLocationLink {
extern void BSCRC32_GenerateCRC_2(unsigned &aiCRC, unsigned auiData,
                          unsigned aInitialValue);

template <class T1, class T2> struct BSTTuple {
  T1 first;
  T2 second;
};

template <class T> class BSTArray {
public:
  BSTArrayHeapAllocator alloc;
  BSTArrayBase base;
  unsigned size() const { return base.size; }
  T &operator[](unsigned i) { return static_cast<T *>(alloc.data)[i]; }
};
typedef BSTArray<BSTTuple<unsigned, unsigned> > LinkArray;
extern void BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_Remove(LinkArray *self, unsigned aiIndex,
                          unsigned aiHowMany);
extern void *BSTArray_scalar_deleting_dtor_BSTTuple(LinkArray *self, unsigned arg0);

template <class Key, class Value> struct BSTHashMap {
  struct Entry {
    Key key;
    Value value;
    Entry *next;
  };
  void *allocatorState;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};
extern BSTHashMap<unsigned, LinkArray *> BGSLocation_LocLinkMap;

class BGSKeyword : public TESForm {};
class BGSLocation : public TESForm {
public:
  static void RemoveLocationLink(const BGSLocation &arLoc1,
                                 const BGSLocation &arLoc2,
                                 const BGSKeyword &arKey);
};

namespace LocationLinked {
struct Event {
  const BGSLocation *pLoc1;
  const BGSLocation *pLoc2;
  const BGSKeyword *pKey;
  bool bAdded;
};
}
struct LocationLinkedSource;
extern LocationLinkedSource *LocationLinked_QEventSource();
extern void BSTEventSource_LocationLinked_Event_Notify(LocationLinkedSource *self,
                          const LocationLinked::Event &arEvent);

// src: PC_PDB_2019 0x140381330
void BGSLocation::RemoveLocationLink(const BGSLocation &arLoc1,
                                     const BGSLocation &arLoc2,
                                     const BGSKeyword &arKey) {
  typedef BSTHashMap<unsigned, LinkArray *>::Entry Entry;
  unsigned uiFirst, uiSecond;
  if (arLoc1.iFormID > arLoc2.iFormID) {
    uiFirst = arLoc1.iFormID;
    uiSecond = arLoc2.iFormID;
  } else {
    uiFirst = arLoc2.iFormID;
    uiSecond = arLoc1.iFormID;
  }
  unsigned uiKey = arKey.iFormID;
  unsigned hash;
  BSCRC32_GenerateCRC_2(hash, uiKey, 0);
  Entry *found = 0;
  if (BGSLocation_LocLinkMap.entries) {
    Entry *cursor =
        BGSLocation_LocLinkMap.entries + ((BGSLocation_LocLinkMap.capacity - 1) & size_t(hash));
    if (cursor && cursor->next) {
      do {
        if (cursor->key == uiKey) {
          found = cursor;
          break;
        }
        cursor = cursor->next;
      } while (cursor && cursor != BGSLocation_LocLinkMap.sentinel);
    }
  }
  bool hit = found != 0;
  LinkArray *pArray;
  if (hit)
    pArray = found->value;
  if (hit && pArray) {
    unsigned uiIndex = (unsigned)-1;
    for (unsigned i = 0; i < pArray->size() && uiIndex == (unsigned)-1; ++i) {
      if ((*pArray)[i].first == uiFirst && (*pArray)[i].second == uiSecond)
        uiIndex = i;
    }
    if (uiIndex != (unsigned)-1) {
      BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_Remove(pArray, uiIndex, 1);
      if (pArray->size() == 0) {
        unsigned uiEraseKey = arKey.iFormID;
        unsigned eraseHash;
        BSCRC32_GenerateCRC_2(eraseHash, uiEraseKey, 0);
        if (BGSLocation_LocLinkMap.entries) {
          Entry *entry = BGSLocation_LocLinkMap.entries +
                         ((BGSLocation_LocLinkMap.capacity - 1) & size_t(eraseHash));
          if (entry->next) {
            Entry *previous = 0;
            do {
              if (entry->key == uiEraseKey) {
                Entry *next = entry->next;
                if (next == BGSLocation_LocLinkMap.sentinel) {
                  if (previous)
                    previous->next = BGSLocation_LocLinkMap.sentinel;
                  entry->next = 0;
                } else {
                  entry->next = 0;
                  memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                  next->next = 0;
                }
                ++BGSLocation_LocLinkMap.freeCount;
                break;
              }
              previous = entry;
              entry = entry->next;
            } while (entry != BGSLocation_LocLinkMap.sentinel);
          }
        }
        BSTArray_scalar_deleting_dtor_BSTTuple(pArray, 1);
      }
      LocationLinked::Event kEvent = {&arLoc1, &arLoc2, &arKey, false};
      BSTEventSource_LocationLinked_Event_Notify(LocationLinked_QEventSource(), kEvent);
    }
  }
}
}   // namespace ns_BGSLocation_RemoveLocationLink

// @f4 0x140381530  shared/tesforms/world/BGSLocation.cpp:2011
namespace ns_BGSLocation_AreLocationsLinked {


// BSTTuple<unsigned int, unsigned int>  // src: PDB 1.10.155
struct LocPair {
    uint32_t first;                 // +0x00
    uint32_t second;                // +0x04
};

// BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct LocationLinkArray {
    BSTArrayHeapAllocator allocator;   // +0x00
    BSTArrayBase base;                 // +0x10
};

// BSTScatterTableEntry<unsigned int, LocationLinkArray *>  // src: PDB 1.10.155
struct LocLinkEntry {
    uint32_t Key;                   // +0x00
    uint32_t pad04;                 // +0x04
    LocationLinkArray* Value;       // +0x08
    LocLinkEntry* pNext;            // +0x10
};

extern unsigned BGSLocation_LocLinkMap_uiSize;          // LocLinkMap.uiSize
extern LocLinkEntry* BGSLocation_LocLinkMap_pTerminator;     // LocLinkMap.pTerminator
extern LocLinkEntry* BGSLocation_LocLinkMap_pTable;     // LocLinkMap.pTable

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void BSCRC32_GenerateCRC_2(uint32_t* outCRC, uint32_t value, uint32_t initialCRC);

// The location link map is a scatter table keyed by keyword form id.  // src: PDB 1.10.155
struct Table {
    static bool Find(uint32_t hash, uint32_t key, LocLinkEntry*& outEntry)
    {
        LocLinkEntry* result = 0;
        LocLinkEntry* entries = BGSLocation_LocLinkMap_pTable;
        if (entries) {
            LocLinkEntry* entry = &entries[hash & (BGSLocation_LocLinkMap_uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != BGSLocation_LocLinkMap_pTerminator);
            }
        }
        outEntry = result;
        return result != 0;
    }
};

// BGSLocation::AreLocationsLinked  // src: PDB 1.10.155
bool BGSLocation_AreLocationsLinked(const BGSLocation* arLoc1, const BGSLocation* arLoc2, const BGSKeyword* arKey)
{
    uint32_t id1 = arLoc1->iFormID;
    uint32_t id2 = arLoc2->iFormID;
    uint32_t high_id;
    uint32_t low_id;
    if (id1 > id2) {
        high_id = id1;
        low_id = id2;
    } else {
        high_id = id2;
        low_id = id1;
    }
    uint32_t key_id = arKey->iFormID;
    uint32_t key_crc;
    BSCRC32_GenerateCRC_2(&key_crc, key_id, 0);
    LocLinkEntry* entry = 0;
    bool has_entry = Table::Find(key_crc, key_id, entry);
    bool result = false;
    LocationLinkArray* Value;
    if ((has_entry & has_entry) != 0 && (Value = entry->Value) != 0) {
        uint32_t iSize = Value->base.size;
        int found = -1;
        uint32_t i = 0;
        if (iSize != 0) {
            uint64_t offset = 0;
            do {
                if (found != -1)
                    break;
                const LocPair* pair = reinterpret_cast<const LocPair*>(reinterpret_cast<const char*>(Value->allocator.data) + offset);
                if (pair->first == high_id && pair->second == low_id)
                    found = i;
                ++i;
                offset += 8;
            } while (i < iSize);
        }
        result = found != -1;
    }
    return result;
}
}   // namespace ns_BGSLocation_AreLocationsLinked

// @f4 0x1403818a0  shared/tesforms/world/BGSLocation.cpp:2073
namespace ns_BGSLocation_GetLinkedLocations {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& aruiCRC, uint32_t auiValue, uint32_t auiSeed);
}

class BGSKeyword
{
public:
    void* pVTable;
    uint64_t uiSourceFiles;
    uint32_t uiFlags;
    uint32_t uiFormID;
};

// BSTArray<BSTTuple<unsigned int, unsigned int>>: pairs of location form ids.
class LinkedLocationArray
{
public:
    void Clear()
    {
        if (kAllocator.data)
        {
            kAllocator.Deallocate();
            kBase.size = 0;
        }
    }

    bool BSTArray_CopyTo_BSTTuple_uint(LinkedLocationArray& arDestination) const;

    BSTArrayHeapAllocator kAllocator;
    BSTArrayBase kBase;
};

// One slot of the keyword -> linked locations scatter table.
struct LinkedLocationEntry
{
    uint32_t uiKeywordID;
    LinkedLocationArray* pLocations;
    LinkedLocationEntry* pNext;
};

class LinkedLocationMap
{
public:
    bool GetAt(uint32_t auiKeywordID, LinkedLocationArray*& arpLocations) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKeywordID, 0);
        const LinkedLocationEntry* pFound = 0;
        if (pEntries)
        {
            const LinkedLocationEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->uiKeywordID == auiKeywordID)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = (pFound != 0);
        if (bFound)
            arpLocations = pFound->pLocations;
        return bFound;
    }

    uint64_t uiPad00;
    uint32_t uiPad08;
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t uiFreeIndex;
    const LinkedLocationEntry* pSentinel;
    uint64_t uiAllocatorPad;
    LinkedLocationEntry* pEntries;
};

extern LinkedLocationMap BGSLocation_LocLinkMap;

class BGSLocation
{
public:
    static void GetLinkedLocations(const BGSKeyword& arKey, LinkedLocationArray& arOutArray);
};

// src: PC_PDB_2019 0x1403818a0
// Copies the location pairs linked by the keyword into the output array.
void BGSLocation::GetLinkedLocations(const BGSKeyword& arKey, LinkedLocationArray& arOutArray)
{
    arOutArray.Clear();
    LinkedLocationArray* pLocations;
    if (BGSLocation_LocLinkMap.GetAt(arKey.uiFormID, pLocations) && pLocations)
        pLocations->BSTArray_CopyTo_BSTTuple_uint(arOutArray);
}
}   // namespace ns_BGSLocation_GetLinkedLocations

// @f4 0x140381960  shared/tesforms/world/BGSLocation.cpp:2083
namespace ns_BGSLocation_SaveGameStaticData {
extern BSReadWriteLock MetaMapLock;
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *);


template <class T> struct Slot {
  unsigned key;
  T value;
  Slot *next;
};
template <class T> struct Table {
  unsigned allocatorState, capacity, freeCount, freeOffset;
  Slot<T> *sentinel;
  void *allocator;
  Slot<T> *entries;
  unsigned size() const { return capacity - freeCount; }
  struct iterator {
    Slot<T> *cur;
    Slot<T> *end;
    iterator &operator++() {
      do {
        ++cur;
      } while (cur < end && !cur->next);
      return *this;
    }
    bool operator!=(const iterator &other) const { return cur != other.cur; }
  };
  iterator begin() const {
    iterator it;
    it.cur = 0;
    it.end = 0;
    if (entries) {
      it.cur = entries;
      it.end = entries + capacity;
      bool bDone = false;
      do {
        if (it.cur >= it.end)
          bDone = true;
        else if (it.cur->next)
          bDone = true;
        else
          ++it.cur;
      } while (!bDone);
    }
    return it;
  }
  Slot<T> *endSlot() const { return entries ? entries + capacity : 0; }
};

struct RefFlags {
  unsigned flags, referenceState;
};
struct FormPair {
  unsigned first, second;
};
struct PairArray {
  FormPair *data;
  unsigned capacity;
  unsigned pad;
  unsigned size;
};
struct SaveRefFlags {
  BGSSaveGameBuffer *&rBuffer;
};

extern Table<RefFlags> BGSLocation_MetaDataMap_at_8;
extern Table<PairArray *> BGSLocation_LocLinkMap_at_8;
extern void BSTScatterTableBase_ForEachImpl_SpecialRefMetaData(Table<RefFlags> *, SaveRefFlags *);

class BGSLocation {
public:
  static void SaveGameStaticData(BGSSaveGameBuffer *apSaveGameBuffer);
};

// src: PC_PDB_2019 0x140381960
void BGSLocation::SaveGameStaticData(BGSSaveGameBuffer *apSaveGameBuffer) {
  BSReadWriteLock_LockForRead(&MetaMapLock);
  apSaveGameBuffer->SaveVariableSizedValue(BGSLocation_MetaDataMap_at_8.size());
  SaveRefFlags functor = {apSaveGameBuffer};
  BSTScatterTableBase_ForEachImpl_SpecialRefMetaData(&BGSLocation_MetaDataMap_at_8, &functor);
  BSReadWriteLock_UnlockRead(&MetaMapLock);
  apSaveGameBuffer->SaveVariableSizedValue(BGSLocation_LocLinkMap_at_8.size());
  for (Table<PairArray *>::iterator it = BGSLocation_LocLinkMap_at_8.begin(); it.cur != BGSLocation_LocLinkMap_at_8.endSlot(); ++it) {
    Slot<PairArray *> *pSlot = it.cur;
    if (pSlot) {
      PairArray *pArray = pSlot->value;
      if (pArray && pArray->size) {
        apSaveGameBuffer->SaveFormID(pSlot->key, 0);
        unsigned uiCount = pArray->size;
        apSaveGameBuffer->SaveVariableSizedValue(uiCount);
        for (unsigned i = 0; i < uiCount; ++i) {
          const FormPair &rPair = pArray->data[i];
          apSaveGameBuffer->SaveFormID(rPair.first, 0);
          apSaveGameBuffer->SaveFormID(rPair.second, 0);
        }
      }
    }
  }
}
}   // namespace ns_BGSLocation_SaveGameStaticData

// @f4 0x140381ef0  shared/tesforms/world/BGSLocation.cpp:2145
void BGSLocation_KillSDM();

void BGSLocation_RevertStaticData(void)
{
    BGSLocation_KillSDM();
    return;
}

// @f4 0x140381f00  shared/tesforms/world/BGSLocation.cpp:2151
namespace ns_BGSLocation_KillSDM {
class BGSLocation {
public:
    static void KillSDM();
};


extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;


void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void BSTScatterTableKernel_NoOpFunctor_SpecialRefMetaData(uint32_t& formID, SpecialRefMetaData& metadata);

class LocationLinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Delete() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
        MemoryManager::Instance().Deallocate(this, false);
    }
};

template <class Value>
struct LocationMap {
    struct Entry {
        uint32_t formID;
        Value value;
        Entry* next;
    };

    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
    uint8_t unknown18[8];
    Entry* entries;
};

extern LocationMap<SpecialRefMetaData> BGSLocation_MetaDataMap_at_8;
extern LocationMap<LocationLinkArray*> BGSLocation_LocLinkMap_at_8;
extern BSReadWriteLock MetaMapLock;
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextChange {
public:
    explicit MemoryContextChange(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    void Restore() const { etMemContextS = previous; }

private:
    uint32_t previous;
};

// src: PC_PDB_2019 0x140381f00
void BGSLocation::KillSDM() {
    const MemoryContextChange context(0x68);
    MetaMapLock.LockForWrite();
    LocationMap<SpecialRefMetaData>::Entry* metadata = BGSLocation_MetaDataMap_at_8.entries;
    if (metadata) {
        for (uint32_t remaining = BGSLocation_MetaDataMap_at_8.capacity; remaining; ++metadata) {
            --remaining;
            if (metadata->next) {
                BSTScatterTableKernel_NoOpFunctor_SpecialRefMetaData(metadata->formID, metadata->value);
                metadata->next = nullptr;
            }
        }
    } else {
        BGSLocation_MetaDataMap_at_8.capacity = 0;
    }
    BGSLocation_MetaDataMap_at_8.freeCount = BGSLocation_MetaDataMap_at_8.capacity;
    BGSLocation_MetaDataMap_at_8.lastFree = BGSLocation_MetaDataMap_at_8.capacity;
    MetaMapLock.UnlockWrite();

    LocationMap<LocationLinkArray*>::Entry* links = BGSLocation_LocLinkMap_at_8.entries;
    if (links) {
        for (uint32_t remaining = BGSLocation_LocLinkMap_at_8.capacity; remaining; ++links) {
            --remaining;
            if (links->next) {
                if (links->value) {
                    links->value->Delete();
                }
                links->next = nullptr;
            }
        }
    } else {
        BGSLocation_LocLinkMap_at_8.capacity = 0;
    }
    BGSLocation_LocLinkMap_at_8.freeCount = BGSLocation_LocLinkMap_at_8.capacity;
    BGSLocation_LocLinkMap_at_8.lastFree = BGSLocation_LocLinkMap_at_8.capacity;
    context.Restore();
}
}   // namespace ns_BGSLocation_KillSDM

// @f4 0x140382070  shared/tesforms/world/BGSLocation.cpp:2279
namespace ns_BGSLocation_SaveGame {
class TESForm;
class BGSKeyword;
class BGSLocationRefType;

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveVariableSizedValue(unsigned aiVariableValue);
  void SaveFormID(const TESForm *apForm, unsigned aiUnusuedMetaDataArg);
  void SaveFormID(unsigned aiFormID, unsigned aiUnusuedMetaDataArg);
  template <class T> void Write(T aValue) {
    unsigned end = uiBufferPosition + sizeof(T);
    if (end > uiBufferSize)
      ExpandBuffer(end);
    *reinterpret_cast<T *>(pBuffer + uiBufferPosition) = aValue;
    uiBufferPosition = end;
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiBufferPosition;
};

#pragma pack(push, 1)
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
  unsigned char formID[3];
  unsigned changeFlags;
  bool GetFlag(unsigned bit) const { return (changeFlags >> bit) & 1; }
};
#pragma pack(pop)

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  T *entries() const { return static_cast<T *>(data); }
};

template <class K, class V> struct BSTTuple {
  K first;
  V second;
};

class TESForm {
public:
  virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
  char formData[0x18];
};

class BGSLocation : public TESForm {
public:
  struct KEYWORD_DATA {
    BGSKeyword *pKeyword;
    float fValue;
  };
  virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
  char baseData[0x98];
  BSTArray<unsigned int, BSTArrayHeapAllocator> NewUnloadedRefsA;
  BSTArray<BSTTuple<BGSLocationRefType *, unsigned int>, BSTArrayHeapAllocator>
      NewSpecialRefsA;
  char promoteData[0x28];
  BSTArray<KEYWORD_DATA, BSTArrayHeapAllocator> KeywordDataA;
  char lockData[0x8];
  unsigned uiLastChecked;
  bool bCleared;
  bool bEverCleared;
};

// src: PC_PDB_2019 0x140382070
void BGSLocation::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
  TESForm::SaveGame(apSaveGameBuffer);
  if (apSaveGameBuffer->changeFlags & 0x80000000) {
    apSaveGameBuffer->Write(bCleared);
    apSaveGameBuffer->Write(bEverCleared);
  }
  if (apSaveGameBuffer->GetFlag(30)) {
    const BSTArray<KEYWORD_DATA, BSTArrayHeapAllocator> &rArray = KeywordDataA;
    const BSTArray<KEYWORD_DATA, BSTArrayHeapAllocator> *pArray = &rArray;
    unsigned uiCount = pArray ? KeywordDataA.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    for (unsigned i = 0; i < uiCount; ++i) {
      const KEYWORD_DATA &rData = pArray->entries()[i];
      apSaveGameBuffer->SaveFormID(
          reinterpret_cast<const TESForm *>(rData.pKeyword), 0);
      apSaveGameBuffer->Write(rData.fValue);
    }
  }
  if (apSaveGameBuffer->GetFlag(29)) {
    const BSTArray<unsigned int, BSTArrayHeapAllocator> &rArray =
        NewUnloadedRefsA;
    const BSTArray<unsigned int, BSTArrayHeapAllocator> *pArray = &rArray;
    unsigned uiCount = pArray ? NewUnloadedRefsA.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    for (unsigned i = 0; i < uiCount; ++i)
      apSaveGameBuffer->SaveFormID(pArray->entries()[i], 0);
  }
  if (apSaveGameBuffer->GetFlag(28)) {
    const BSTArray<BSTTuple<BGSLocationRefType *, unsigned int>,
                   BSTArrayHeapAllocator> &rArray = NewSpecialRefsA;
    const BSTArray<BSTTuple<BGSLocationRefType *, unsigned int>,
                   BSTArrayHeapAllocator> *pArray = &rArray;
    unsigned uiCount = pArray ? NewSpecialRefsA.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    for (unsigned i = 0; i < uiCount; ++i) {
      const BSTTuple<BGSLocationRefType *, unsigned int> &rData =
          pArray->entries()[i];
      apSaveGameBuffer->SaveFormID(
          reinterpret_cast<const TESForm *>(rData.first), 0);
      apSaveGameBuffer->SaveFormID(rData.second, 0);
    }
  }
}
}   // namespace ns_BGSLocation_SaveGame

// @f4 0x140382260  shared/tesforms/world/BGSLocation.cpp:2315
namespace ns_BGSLocation_LoadGame {
extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

// src: reasoned name (sets the thread's memory context form type, restored by hand)
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

// src: symbol map (BSTArrayHeapAllocator::Allocate)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: symbol map (BSTArrayHeapAllocator::Reallocate)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>::SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t count)
    {
        if (count == 0) {
            if (data)
                size = 0;
        } else if (count != size && count > capacity) {
            bool allocated;
            if (capacity == 0)
                allocated = BSTArrayHeapAllocator_Allocate(this, count, sizeof(T));
            else
                allocated = BSTArrayHeapAllocator_Reallocate(this, count, size, 0, 0, sizeof(T));
            if (!allocated)
                return false;
        }
        size = count;
        return true;
    }

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: symbol map (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// out of line in the game (symbol map)
template <>
bool BSTArray<uint32_t, BSTArrayHeapAllocator>::SetSize(uint32_t count);


// src: PC_PDB_2019 (BGSLoadFormData)
class BGSLoadFormData
{
public:
    // src: reasoned name (bit of the change flags saved with the form)
    bool GetChangeFlag(uint32_t bit) const { return (uiChangeFlags >> bit) & 1; }

    uint8_t pad00[0x18];
    uint32_t uiChangeFlags;     // 18
    uint8_t pad1c[0x28 - 0x1c];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf05();
    virtual void vf06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);    // slot 18

    // src: symbol map (TESForm::GetFormByNumericID)
    static TESForm* TESForm_GetFormByNumericID(uint32_t formID);

    uint8_t pad08[0x20 - 0x08];
};


class BGSLocation : public TESForm
{
public:
    // src: PC_PDB_2019 (BGSLocation::KEYWORD_DATA)
    struct KEYWORD_DATA
    {
        BGSKeyword* pKeyword;   // 00
        float fData;            // 08
    };

    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t pad20[0xb8 - 0x20];
    BSTArray<uint32_t, BSTArrayHeapAllocator> NewUnloadedRefsA;                                  // b8
    BSTArray<BSTTuple<BGSLocationRefType*, uint32_t>, BSTArrayHeapAllocator> NewSpecialRefsA;   // d0
    uint8_t padE8[0x110 - 0xe8];
    BSTArray<KEYWORD_DATA, BSTArrayHeapAllocator> KeywordDataA;                                  // 110
    uint8_t pad128[0x134 - 0x128];
    bool bCleared;              // 134
    bool bEverCleared;          // 135
    uint8_t pad136[0x140 - 0x136];
};

// out of line in the game (symbol map)
template <>
bool BSTArray<BGSLocation::KEYWORD_DATA, BSTArrayHeapAllocator>::SetSize(uint32_t count);

// src: PC_PDB_2019 0x140382260
void BGSLocation::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    FormTypeScope scope(0x68);
    TESForm::LoadGame(apLoadGameBuffer);
    if ((apLoadGameBuffer->uiChangeFlags & 0x80000000) != 0) {
        apLoadGameBuffer->LoadDataEndian(&bCleared, 1, 1);
        apLoadGameBuffer->LoadDataEndian(&bEverCleared, 1, 1);
    }
    if (apLoadGameBuffer->GetChangeFlag(30)) {
        const uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
        KeywordDataA.SetSize(count);
        for (uint32_t i = 0; i < count; ++i) {
            KEYWORD_DATA& data = KeywordDataA[i];
            uint32_t formID = 0;
            apLoadGameBuffer->LoadFormID(formID);
            data.pKeyword = dynamic_cast<BGSKeyword*>(TESForm_GetFormByNumericID(formID));
            apLoadGameBuffer->LoadDataEndian(&data.fData, 4, 4);
        }
    }
    if (apLoadGameBuffer->GetChangeFlag(29)) {
        const uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
        NewUnloadedRefsA.SetSize(count);
        for (uint32_t i = 0; i < count; ++i)
            apLoadGameBuffer->LoadFormID(NewUnloadedRefsA[i]);
    }
    if (apLoadGameBuffer->GetChangeFlag(28)) {
        const uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
        NewSpecialRefsA.SetSize(count);
        for (uint32_t i = 0; i < count; ++i) {
            BSTTuple<BGSLocationRefType*, uint32_t>& data = NewSpecialRefsA[i];
            uint32_t formID = 0;
            apLoadGameBuffer->LoadFormID(formID);
            data.first = dynamic_cast<BGSLocationRefType*>(TESForm_GetFormByNumericID(formID));
            apLoadGameBuffer->LoadFormID(data.second);
        }
    }
    scope.Restore();
}
}   // namespace ns_BGSLocation_LoadGame

// @f4 0x1403825c0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSLocation_lambda_78a43bf7_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x1403825f0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSLocation_lambda_78a43bf7_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140382620  shared/tesforms/world/BGSLocation.cpp:88
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_LocationCleared_QEventSource {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState evtSource_BGSLocation;
extern uint32_t S2_BGSLocation;
extern void atexit_LocationCleared_anonymous_namespace_QEventSource_evtSource();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* LocationCleared_QEventSource()
{
    const uint32_t initialized = 1;
    if ((S2_BGSLocation & initialized) == 0) {
        S2_BGSLocation |= initialized;
        evtSource_BGSLocation.Initialize();
        atexit_atonexit(&atexit_LocationCleared_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_BGSLocation;
}
}   // namespace ns_LocationCleared_QEventSource
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1403826c0  shared/tesforms/world/BGSLocation.cpp:105
namespace ns_LocationCleared_Notify {
struct Manager;

Manager* LocationCleared_QEventSource();
void BSTEventSource_LocationCleared_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void LocationCleared_Notify()
{
    Scratch scratch;
    BSTEventSource_LocationCleared_Event_Notify(LocationCleared_QEventSource(), &scratch);
}
}   // namespace ns_LocationCleared_Notify

// @f4 0x1403826f0  shared/tesforms/world/BGSLocation.cpp:118
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_LocationLinked_QEventSource {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState evtSource_BGSLocation_2;
extern uint32_t S3_BGSLocation;
extern void atexit_LocationLinked_anonymous_namespace_QEventSource_evtSource();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* LocationLinked_QEventSource()
{
    const uint32_t initialized = 1;
    if ((S3_BGSLocation & initialized) == 0) {
        S3_BGSLocation |= initialized;
        evtSource_BGSLocation_2.Initialize();
        atexit_atonexit(&atexit_LocationLinked_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_BGSLocation_2;
}
}   // namespace ns_LocationLinked_QEventSource
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140382790  shared/tesforms/world/BGSLocation.cpp:150
namespace ns_LocationLinked_Notify {
class BGSKeyword;
class BGSLocation;
// Returns the shared dispatch table.  src: reasoned name
void* LocationLinked_QEventSource();

// Dispatches a call with the packed argument block.  src: reasoned name
void BSTEventSource_LocationLinked_Event_Notify(void* table, void* arguments);

// Argument block passed to the dispatcher.  src: reasoned name
struct CallArguments {
    void* first;    // +0
    void* second;   // +8
    void* third;    // +0x10
    uint8_t flag;   // +0x18
};

// Packs the arguments and dispatches the call.  src: reasoned name
void LocationLinked_Notify(void* apLocationA, void* apLocationB, void* apKeyword, bool aLinked)
{
    CallArguments arguments;
    arguments.first = apLocationA;
    arguments.second = apLocationB;
    arguments.third = apKeyword;
    arguments.flag = aLinked;
    BSTEventSource_LocationLinked_Event_Notify(LocationLinked_QEventSource(), &arguments);
}
}   // namespace ns_LocationLinked_Notify

// @f4 0x1403827f0  shared/tesforms/world/BGSLocation.cpp:868
namespace ns_BGSLocation_lambda_05377137_operator_call {
class TESFile;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
};

struct Lambda
{
    TESForm** form;
    bool* changed;
    uint32_t* original;
    bool BGSLocation_lambda_05377137_operator_call(uint64_t id);
};
bool Lambda::BGSLocation_lambda_05377137_operator_call(uint64_t apType)
{
    uint32_t id = (uint32_t)apType;
    TESForm::AddCompileIndex(id, (*form)->GetFile(-1));
    *changed = id != *original;
    return *changed != 0;
}
}   // namespace ns_BGSLocation_lambda_05377137_operator_call

// @f4 0x140382860  shared/tesforms/world/BGSLocation.cpp:1045
namespace ns_BGSLocation_lambda_6abf1cb5_operator_call {
typedef uint64_t (*StoredCallback1)(uint64_t);
extern uint64_t BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
extern uint64_t pSaveLoadGame;
uint64_t TESForm_GetFormByNumericID(uint64_t);
void BGSSaveLoadGame_LoadCreatedReference(uint64_t, uint64_t);
void BGSDynamicPersistenceManager_PromoteReference(uint64_t, uint64_t, uint64_t);

uint64_t BGSLocation_lambda_6abf1cb5_operator_call(int64_t *self,uint32_t auiRefID)

{
  int64_t *formByNumericID;
  int64_t value2;

  formByNumericID = (int64_t *)TESForm_GetFormByNumericID((uint64_t)(auiRefID));
  if (formByNumericID == (int64_t *)0x0) {
    BGSSaveLoadGame_LoadCreatedReference((uint64_t)(pSaveLoadGame),(uint64_t)(auiRefID));
    formByNumericID = (int64_t *)TESForm_GetFormByNumericID((uint64_t)(auiRefID));
    if (formByNumericID == (int64_t *)0x0) {
      return BSContainer::Continue;
    }
  }
  value2 = (*reinterpret_cast<const StoredCallback1*>((*formByNumericID + 0x198)))((uint64_t)(formByNumericID));
  if (value2 != 0) {
    BGSDynamicPersistenceManager_PromoteReference((uint64_t)(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager),(uint64_t)(formByNumericID),(uint64_t)(*(uint64_t *)(*self + 0x78)));
  }
  return BSContainer::Continue;
}
}   // namespace ns_BGSLocation_lambda_6abf1cb5_operator_call

// @f4 0x140382900  shared/tesforms/world/BGSLocation.cpp:1111
namespace ns_BGSLocation_lambda_765fab1f_operator_call {
// Applies the change to the object.  src: reasoned name
extern "C" void TESQuest_SetWantDormant(void* aObject, bool aFlag);

// The owner.  src: reasoned name
struct Self
{
    void* m_p0;  // 0x00
};

// The object being changed.  src: reasoned name
struct Object
{
    char pad000[0xd8];
    void* m_pD8;  // 0xD8
};

// Applies the default change when the object belongs to the owner.
// src: reasoned name
int BGSLocation_lambda_765fab1f_operator_call(Self* self, Object* apForm)
{
    if (apForm != NULL && apForm->m_pD8 == self->m_p0)
        TESQuest_SetWantDormant(apForm, false);

    return BSContainer::Continue;
}
}   // namespace ns_BGSLocation_lambda_765fab1f_operator_call

// @f4 0x140382950  shared/tesforms/world/BGSLocation.cpp:1153
namespace ns_BGSLocation_lambda_9034dfe2_operator_call {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" void BGSDynamicPersistenceManager_DemoteReference(void* a, void* b, void* c, void* d);
extern "C" void* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;

extern "C" uint32_t BGSLocation_lambda_9034dfe2_operator_call(void** self, uint32_t auiRefID)
{
    void* obj = TESForm_GetFormByNumericID(auiRefID);
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void* (*Fn)(void*);
        void* result = reinterpret_cast<Fn>(vtable[0x198 / 8])(obj);
        if (result != nullptr) {
            void* a = *self;
            void* b = BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
            BGSDynamicPersistenceManager_DemoteReference(b, obj, a, nullptr);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSLocation_lambda_9034dfe2_operator_call

// @f4 0x1403829c0  shared/tesforms/world/BGSLocation.cpp:1163
namespace ns_BGSLocation_lambda_9923557d_operator_call {
// Applies the change to the object.  src: reasoned name
extern "C" void TESQuest_SetWantDormant(void* aObject, bool aFlag);

// The owner.  src: reasoned name
struct Self
{
    void* m_p0;  // 0x00
};

// The object being changed.  src: reasoned name
struct Object
{
    char pad000[0xd8];
    void* m_pD8;  // 0xD8
};

// Applies the flagged change when the object belongs to the owner.
// src: reasoned name
int BGSLocation_lambda_9923557d_operator_call(Self* self, Object* apForm)
{
    if (apForm != NULL && apForm->m_pD8 == self->m_p0)
        TESQuest_SetWantDormant(apForm, true);

    return BSContainer::Continue;
}
}   // namespace ns_BGSLocation_lambda_9923557d_operator_call

// @f4 0x140382a20  shared/tesforms/world/BGSLocation.cpp:1256
namespace ns_BGSLocation_lambda_5dbb4ee0_operator_call {
bool TESQuest_IsFormReserved(uint32_t id);
bool BGSLocation_IsRefDisabled(uint32_t id);
bool BGSLocation_IsRefDead(uint32_t id);

struct KeyedEntry
{
    uint64_t key;
    uint32_t id;
};

struct MatchVisitor
{
    const uint64_t* key;
    bool* found;
    int** counter;

    int BGSLocation_lambda_5dbb4ee0_operator_call(const KeyedEntry& entry);
};

int MatchVisitor::BGSLocation_lambda_5dbb4ee0_operator_call(const KeyedEntry& arData)
{
    if (arData.key == *key)
    {
        uint32_t id = arData.id;
        if (!TESQuest_IsFormReserved(id) && !BGSLocation_IsRefDisabled(id) && !BGSLocation_IsRefDead(id))
            *found = true;
        if (*counter)
            ++**counter;
    }
    if (*found && !*counter)
        return BSContainer::Stop;
    return BSContainer::Continue;
}
}   // namespace ns_BGSLocation_lambda_5dbb4ee0_operator_call

// @f4 0x140382ad0  shared/tesforms/world/BGSLocation.cpp:1314
namespace ns_BGSLocation_lambda_e4c28a65_operator_call {

struct Container {
    bool TESObjectREFR_HasLocationRefType(Form* form);
};

// Looks through forms for one of type 5 that the container accepts.
struct FindAcceptedForm {
    uint32_t BGSLocation_lambda_e4c28a65_operator_call(Form* form);

    bool* found;
    Container* container;
};

// Checks one form and records whether it is the one looked for. Returns 1 to go on while it is not.
uint32_t FindAcceptedForm::BGSLocation_lambda_e4c28a65_operator_call(Form* apForm)
{
    *found = apForm && apForm->formType == 5 && container->TESObjectREFR_HasLocationRefType(apForm);
    return *found == false;
}
}   // namespace ns_BGSLocation_lambda_e4c28a65_operator_call

// @f4 0x140382b40  shared/tesforms/world/BGSLocation.cpp:1334
namespace ns_BGSLocation_lambda_6733fb5b_operator_call {
uint64_t BGSLocation_ForEachSpecialRef_lambda_5dbb4ee0(uint64_t, uint64_t);

uint32_t BGSLocation_lambda_6733fb5b_operator_call(uint64_t self, uint64_t apForm)
{
    uint64_t localRecord1;
    struct LocalRecord2 {
        uint64_t value0;
        uint64_t value8;
        uint64_t value10;
    };
    LocalRecord2 localRecord2;
    uint8_t localRecord3;
    uint32_t uicount;
    uint64_t localRecord5;
    if (!(apForm == 0)) {
        const uint8_t value161 = *reinterpret_cast<const uint8_t*>(apForm + 0x1a);
        if (!(value161 != 5)) {
            const uint64_t value221 = *reinterpret_cast<const uint64_t*>(self);
            localRecord5 = apForm;
            localRecord1 = reinterpret_cast<uintptr_t>(&uicount);
            localRecord2.value0 = reinterpret_cast<uintptr_t>(&localRecord5);
            localRecord3 = 0;
            localRecord2.value8 = reinterpret_cast<uintptr_t>(&localRecord3);
            uicount = 0;
            localRecord2.value10 = reinterpret_cast<uintptr_t>(&localRecord1);
            BGSLocation_ForEachSpecialRef_lambda_5dbb4ee0(value221, reinterpret_cast<uintptr_t>(&localRecord2));
            const uint64_t value831 = *reinterpret_cast<const uint64_t*>(self + 0x8);
            const uint32_t value871 = uicount;
            *reinterpret_cast<uint32_t*>(value831) = (*reinterpret_cast<const uint32_t*>(value831) + value871);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSLocation_lambda_6733fb5b_operator_call

// @f4 0x140382ce0  shared/tesforms/world/BGSLocation.cpp:1525
namespace ns_BGSLocation_lambda_b6e3d904_operator_call {
// src: PC_PDB_2019 0x140382ce0

class ConsoleLog
{
public:
    void PrintLine(const char* format, ...);
};

extern "C" const char str_empty[];
extern "C" const char str_empty_11[];

extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern BGSListForm* BossLocRefTypeList_pForm;
extern BSReadWriteLock MetaMapLock;

void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* status, const char* text, unsigned int length);
void* BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(void* status, const char* text);
unsigned char BGSLocation_IsRefDisabled(unsigned int refID);
unsigned char TESObjectCELL_CheckShouldReset(unsigned int hoursPassed, unsigned int lastSeenTime, bool reset);
int BGSListForm_GetItemIndex(BGSListForm* listForm, TESForm* form);
unsigned int Calendar_GetHoursPassed(Calendar* calendar);
void BSCRC32_GenerateCRC_2(unsigned int& crc, unsigned int value, unsigned int initialCRC);

struct SpecialRefMetaData
{
    enum FLAG
    {
        DEAD = 0,
        DISABLED = 1,
        DESTROYED = 2,
    };

    SpecialRefMetaData() : uiFlags(0), uiLastSeenTime(0) {}
    const SpecialRefMetaData& operator=(const SpecialRefMetaData& other)
    {
        uiFlags = other.uiFlags;
        uiLastSeenTime = other.uiLastSeenTime;
        return *this;
    }
    bool GetFlag(FLAG flag) const { return (uiFlags >> flag) & 1; }

    unsigned int uiFlags;
    unsigned int uiLastSeenTime;
};

struct StatusString
{
    char* pString;
    unsigned int sLen;
    unsigned int sMaxLen;
};

struct SpecialRefData
{
    TESForm* form;
    unsigned int refID;
};

template <class T0, class T1>
struct BSTDefaultScatterTable
{
};

template <class TKey, class TValue, template <class, class> class TTable>
class BSTHashMap
{
public:
    struct Entry
    {
        TKey Key;
        TValue Value;
        unsigned char unknown00c[4];
        Entry* pNext;
    };

    bool GetAt(const TKey& key, TValue& value) const
    {
        unsigned int hash;
        BSCRC32_GenerateCRC_2(hash, key, 0);
        const Entry* result = 0;
        const Entry* entry = pTable ? &pTable[(uiSize - 1) & hash] : 0;
        if (entry && entry->pNext)
        {
            const Entry* terminator = pTerminator;
            do
            {
                if (entry->Key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != terminator);
        }
        bool bFound = result != 0;
        if (bFound)
            value = result->Value;
        return bFound;
    }

    unsigned char unknown000[0xC];
    unsigned int uiSize;
    unsigned char unknown010[4];
    Entry* pTerminator;
    unsigned char unknown020[8];
    Entry* pTable;
};

extern BSTHashMap<unsigned int, SpecialRefMetaData, BSTDefaultScatterTable> BGSLocation_MetaDataMap;

int BGSLocation_lambda_b6e3d904_operator_call(void* capture, SpecialRefData* arData)
{
    (void)capture;
    unsigned int uiFlags = 0;
    StatusString status;
    status.pString = 0;
    status.sLen = 0;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&status, str_empty_11, 0);
    if (BGSLocation_IsRefDisabled(arData->refID) != 0)
        BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&status, "Disabled  ");

    unsigned int refID = arData->refID;
    SpecialRefMetaData metadata;
    unsigned int uiLastSeenTime = 0;
    MetaMapLock.LockForRead();
    bool found = BGSLocation_MetaDataMap.GetAt(refID, metadata);
    if (found)
    {
        uiFlags = metadata.uiFlags;
        uiLastSeenTime = metadata.uiLastSeenTime;
        metadata.uiFlags = uiFlags;
    }
    MetaMapLock.UnlockRead();

    if (found)
    {
        if (metadata.GetFlag(SpecialRefMetaData::DEAD))
        {
            BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&status, "Dead");
            if (uiLastSeenTime == 0xFFFFFFFFu)
            {
                BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&status, "[NR]  ");
            }
            else
            {
                unsigned int hoursPassed = Calendar_GetHoursPassed(BSTSingletonSDMBase_pinstanceS_Calendar);
                if (TESObjectCELL_CheckShouldReset(hoursPassed, uiLastSeenTime, true) != 0)
                    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&status, "[R]  ");
                else
                    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&status, "  ");
            }
        }
        if (metadata.GetFlag(SpecialRefMetaData::DESTROYED))
            BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&status, "Destroyed  ");
    }

    const char* statusText = str_empty;
    const char* bossMarker = str_empty;
    if (BossLocRefTypeList_pForm != 0)
    {
        int itemIndex = BGSListForm_GetItemIndex(BossLocRefTypeList_pForm, arData->form);
        bossMarker = itemIndex < 0 ? statusText : "[B]";
    }

    TESForm* form = arData->form;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    char* pString = status.pString;
    ConsoleLog* consoleLog = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    if (pString != 0)
        statusText = pString;
    consoleLog->PrintLine("%s%s:  (%08X) %s", form->GetFormEditorID(), bossMarker, arData->refID, statusText);

    if (pString != 0)
        MemoryManager::Instance().Deallocate(pString, false);

    return BSContainer::Continue;
}
}   // namespace ns_BGSLocation_lambda_b6e3d904_operator_call

// @f4 0x140382f30  shared/tesforms/world/BGSLocation.cpp:1578
struct BGSLocation_lambda_870b8723_operator_call_Ref
{
    uint8_t unk00[0x28];
    void*   owner; // 0x28
};

void BGSEncounterZone_SetDetachTime(BGSLocation_lambda_870b8723_operator_call_Ref* ref, int32_t value);

// Reasoned: functor; resets references owned by the owner; continues.
struct BGSLocation_lambda_870b8723_operator_call_Functor
{
    int32_t BGSLocation_lambda_870b8723_operator_call(BGSLocation_lambda_870b8723_operator_call_Ref* ref);
    void* owner; // 0x00
};

int32_t BGSLocation_lambda_870b8723_operator_call_Functor::BGSLocation_lambda_870b8723_operator_call(BGSLocation_lambda_870b8723_operator_call_Ref* ref)
{
    if (ref->owner == owner)
        BGSEncounterZone_SetDetachTime(ref, -1);
    return 1;
}

// @f4 0x140382f70  shared/tesforms/world/BGSLocation.cpp:1587
namespace ns_BGSLocation_lambda_cc98261c_operator_call {
struct Target
{
    void* current;      // 0x00

    int BGSLocation_lambda_cc98261c_operator_call(void* object);
};

void* TESObjectCELL_GetLocation(void* object);
void TESObjectCELL_SetDetachTime_uint(void* object, int a, int b);

int Target::BGSLocation_lambda_cc98261c_operator_call(void* apCell)
{
    if (TESObjectCELL_GetLocation(apCell) == current)
        TESObjectCELL_SetDetachTime_uint(apCell, -1, 0);
    return BSContainer::Continue;
}
}   // namespace ns_BGSLocation_lambda_cc98261c_operator_call

// @f4 0x140383060  shared/tesforms/world/BGSLocation.cpp:2045
namespace ns_BGSLocation_lambda_91538c64_operator_call {
extern "C" bool BSTSetBase_GetIsElement_uint(void* self, void* ptr);
extern "C" void BSTScatterTableBase_SetAtIfNotPresentImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(void* self, void* a, void* b);

struct Cls {
    void* field0;
};

extern "C" int BGSLocation_lambda_91538c64_operator_call(Cls* self, uint8_t* arPair)
{
    void* obj = self->field0;
    bool first = BSTSetBase_GetIsElement_uint(obj, arPair);
    if (first) {
        BSTScatterTableBase_SetAtIfNotPresentImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(static_cast<uint8_t*>(self->field0) + 8, arPair + 4, arPair + 4);
    } else {
        bool second = BSTSetBase_GetIsElement_uint(self->field0, arPair + 4);
        if (second) {
            BSTScatterTableBase_SetAtIfNotPresentImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(static_cast<uint8_t*>(self->field0) + 8, arPair, arPair);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSLocation_lambda_91538c64_operator_call

// @f4 0x1403830e0  shared/tesforms/world/BGSLocation.cpp:2056
namespace ns_BGSLocation_lambda_af5c56db_operator_call {
struct Form
{
    const void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t revision;
    uint8_t type;
};

Form* TESForm_GetFormByNumericID(uint32_t formId);

struct ScrapArray;

struct ScrapAllocatorFunctor
{
    const void* dispatch;
    ScrapArray* allocator;
};

extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, ScrapAllocatorFunctor* allocator,
                       uint32_t capacity, uint32_t elementSize);

struct ScrapArray
{
    void* heap;
    Form** entries;
    uint32_t capacity;
    uint32_t storageFlags;
    uint32_t count;

};

struct FormCollector
{
    const Form* source;
    ScrapArray* results;

    uint32_t BGSLocation_lambda_af5c56db_operator_call(uint32_t formId);
};

uint32_t FormCollector::BGSLocation_lambda_af5c56db_operator_call(uint32_t auiFormID)
{
    if (auiFormID != source->id)
    {
        Form* form = TESForm_GetFormByNumericID(auiFormID);
        if (form && form->type == 0x6b)
        {
            ScrapArray* array = results;
            const uint32_t available = array->capacity;
            ScrapAllocatorFunctor allocator = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, array};
            const uint32_t index = BSTArrayBase_AddUninitialized(&array->count, &allocator, available, sizeof(Form*));
            Form** slot = array->entries + index;
            if (!slot)
                return BSContainer::Continue;
            *slot = form;
            return BSContainer::Continue;
        }
        return BSContainer::Continue;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSLocation_lambda_af5c56db_operator_call

// @f4 0x140383190  shared/tesforms/world/BGSLocation.cpp:2090
// The referenced object: its first word is the target of the two calls.  src: reasoned name
struct ObjectRef {
    void* m_pObject;            // 0x00
};

// Prepares the object for the data that follows.  src: traced callee
extern "C" void BGSSaveGameBuffer_SaveFormID(void* object, int32_t value, uint32_t extra);

// Appends the data block to the object.  src: traced callee
extern "C" void BGSSaveGameBuffer_SaveDataEndian(void* object, void* data, uint32_t size,
                              uint32_t flag, uint32_t reserved);

// Prepares the referenced object and then appends an eight-byte data block.
// src: reasoned name
int32_t BGSLocation_lambda_b76d3fb3_operator_call(ObjectRef** self, const int32_t* value, void* data)
{
    BGSSaveGameBuffer_SaveFormID((*self)->m_pObject, *value, 0);
    BGSSaveGameBuffer_SaveDataEndian((*self)->m_pObject, data, 8, 1, 0);
    return 1;
}

// @f4 0x140383440  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSLocation_lambda_04fb77c5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSLocation_lambda_04fb77c5_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSLocation_lambda_04fb77c5_operator_call

// @f4 0x1403834c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSLocation_lambda_1f0fef14_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSLocation_lambda_1f0fef14_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSLocation_lambda_1f0fef14_operator_call

// @f4 0x140383550  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSLocation_lambda_30beadaa_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSLocation_lambda_30beadaa_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSLocation_lambda_30beadaa_operator_call

// @f4 0x1403835a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSLocation_lambda_30beadaa_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSLocation_lambda_30beadaa_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSLocation_lambda_30beadaa_helper_func_cdecl

// @f4 0x140383620  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSLocation_lambda_927fc9ce_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x140383640  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSLocation_lambda_927fc9ce_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSLocation_lambda_927fc9ce_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSLocation_lambda_927fc9ce_helper_func_cdecl

// @f4 0x1403836f0  shared/tesforms/world/BGSLocation.h:408
namespace ns_BGSLocation_lambda_8bef89a6_operator_call {
extern "C" uint32_t BGSLocation_lambda_5dbb4ee0_operator_call(void* self, void* param);

struct BGSLocation_lambda_8bef89a6_operator_call_Struct {
    void* unk00;
    uint32_t* unk08;
    void* unk10;
};

extern "C" uint32_t BGSLocation_lambda_8bef89a6_operator_call(BGSLocation_lambda_8bef89a6_operator_call_Struct* self, void* arNewData)
{
    uint64_t value = *reinterpret_cast<uint64_t*>(arNewData);
    uint8_t* dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint64_t*>(dst) = value;
    dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint32_t*>(dst + 8) = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arNewData) + 8);
    uint32_t result = BGSLocation_lambda_5dbb4ee0_operator_call(self->unk10, self->unk00);
    *self->unk08 = result;
    return *self->unk08;
}
}   // namespace ns_BGSLocation_lambda_8bef89a6_operator_call

// @f4 0x140383750  shared/tesforms/world/BGSLocation.h:376
namespace ns_BGSLocation_lambda_66e72416_operator_call {
extern "C" uint32_t RefTypeFlagCheckCounter_operator_call(void* self, void* param);

struct BGSLocation_lambda_8bef89a6_operator_call_Struct {
    void* unk00;
    uint32_t* unk08;
    void* unk10;
};

extern "C" uint32_t BGSLocation_lambda_66e72416_operator_call(BGSLocation_lambda_8bef89a6_operator_call_Struct* self, void* arNewData)
{
    uint64_t value = *reinterpret_cast<uint64_t*>(arNewData);
    uint8_t* dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint64_t*>(dst) = value;
    dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint32_t*>(dst + 8) = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arNewData) + 8);
    uint32_t result = RefTypeFlagCheckCounter_operator_call(self->unk10, self->unk00);
    *self->unk08 = result;
    return *self->unk08;
}
}   // namespace ns_BGSLocation_lambda_66e72416_operator_call

// @f4 0x1403837b0  shared/tesforms/world/BGSLocation.h:408
namespace ns_BGSLocation_lambda_04c0e35e_operator_call {
// The cached payload copied into the work item.  src: reasoned name from the access pattern.
struct CachedValue
{
    uint64_t m_first;    // +0x00
    uint32_t m_second;   // +0x08
};

struct ResultSlot
{
    uint32_t m_value;    // +0x00
};

struct Processor;

// Recomputes a result from the work item.  src: call target BGSLocation_lambda_b6e3d904_operator_call.
extern "C" uint32_t BGSLocation_lambda_b6e3d904_operator_call(Processor* processor, CachedValue* value);

// Owner holding the work item, the result slot and the processor.  src: reasoned name from field layout.
struct Context
{
    CachedValue* m_value;      // +0x00
    ResultSlot* m_result;      // +0x08
    Processor* m_processor;    // +0x10
};

// BGSLocation_lambda_04c0e35e_operator_call: copy the incoming payload, recompute the result and return it.
uint32_t BGSLocation_lambda_04c0e35e_operator_call(Context* self, const CachedValue* arNewData)
{
    self->m_value->m_first = arNewData->m_first;
    self->m_value->m_second = arNewData->m_second;
    self->m_result->m_value = BGSLocation_lambda_b6e3d904_operator_call(self->m_processor, self->m_value);
    return self->m_result->m_value;
}
}   // namespace ns_BGSLocation_lambda_04c0e35e_operator_call

// @f4 0x140383830  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BSTTuple_BGSLocationRefType_unsigned_int_BSTArrayHeapAllocator {
// src: PC_PDB_2019 0x140383830


template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T, class U>
bool operator==(BSTTuple<T, U> const& lhs, BSTTuple<T, U> const& rhs)
{
    return lhs.first == rhs.first && lhs.second == rhs.second;
}

template <class T, class Allocator>
class BSTArray
{
public:
    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x10
};

typedef BSTTuple<BGSLocationRefType*, unsigned int> LocationRefTypeIndexPair;
typedef BSTArray<LocationRefTypeIndexPair, BSTArrayHeapAllocator> LocationRefTypeIndexArray;

template <class T, class Allocator>
uint32_t FindIndex(BSTArray<T, Allocator> const& arArray, T const& arValue)
{
    uint32_t index = uint32_t(-1);
    for (uint32_t i = 0; i < arArray.base.size && index == uint32_t(-1); ++i)
    {
        if (static_cast<T*>(arArray.allocator.data)[i] == arValue)
            index = i;
    }
    return index;
}

template <class T, class Allocator>
uint32_t AppendValue(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    BSTArrayAllocatorFunctor<Allocator> allocator(&arArray.allocator);
    uint32_t index = arArray.base.AddUninitialized(allocator, arArray.allocator.capacity, sizeof(T));
    if (index != uint32_t(-1))
    {
        T* pEntry = static_cast<T*>(arArray.allocator.data) + index;
        if (pEntry)
        {
            pEntry->first = arValue.first;
            pEntry->second = arValue.second;
        }
    }
    return index;
}

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    uint32_t index = FindIndex(arArray, arValue);
    if (index == uint32_t(-1))
        index = AppendValue(arArray, arValue);
    return index;
}

template unsigned int AddUnique<LocationRefTypeIndexPair, BSTArrayHeapAllocator>(
    LocationRefTypeIndexArray& arArray, LocationRefTypeIndexPair const& arValue);
}   // namespace ns_AddUnique_BSTTuple_BGSLocationRefType_unsigned_int_BSTArrayHeapAllocator

// @f4 0x1403838f0  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_SpecialRefData_BSTArrayHeapAllocator {
struct BSTArrayBase {
    struct IAllocatorFunctor {
        const void* dispatch;
    };

    uint32_t size;
    bool BSTArrayBase_SetAllocSize(IAllocatorFunctor& allocator, uint32_t capacity,
                       uint32_t requested, uint32_t elementSize);
};


struct HeapArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

struct HeapArrayAllocatorFunctor {
    BSTArrayBase::IAllocatorFunctor dispatch;
    BSTArrayHeapAllocator* allocator;
};

extern "C" const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

extern "C" void AllocateSufficient_SpecialRefData_BSTArrayHeapAllocator(HeapArrayStorage& arArray, uint32_t auiNumToAdd)
{
    const uint32_t requested = arArray.elements.size + auiNumToAdd;
    if (requested > arArray.allocator.capacity) {
        HeapArrayAllocatorFunctor allocator = { { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable }, &arArray.allocator };
        arArray.elements.BSTArrayBase_SetAllocSize(allocator.dispatch, arArray.allocator.capacity, requested, 24);
    }
}
}   // namespace ns_AllocateSufficient_SpecialRefData_BSTArrayHeapAllocator

// @f4 0x140383930  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_UniqueNPCData_BSTArrayHeapAllocator {
// A heap-allocated array of 0x18-byte entries: the block and its capacity, then
// the element count of BSTArrayBase.
struct UnkEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t newCount, uint32_t itemSize);

// Grows the array when the requested number of extra entries does not fit.
void AllocateSufficient_UniqueNPCData_BSTArrayHeapAllocator(UnkEntryArray* arArray, uint32_t auiNumToAdd)
{
    if (arArray->size + auiNumToAdd > arArray->capacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor(arArray);
        BSTArrayBase_SetAllocSize(arArray, allocatorFunctor, arArray->capacity, arArray->size + auiNumToAdd, 0x18);
    }
}
}   // namespace ns_AllocateSufficient_UniqueNPCData_BSTArrayHeapAllocator

// @f4 0x140383970  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_UnloadedRefData_BSTArrayHeapAllocator {
struct TwelveByteArrayStorage {
    void* data;
    uint32_t capacity;
};
struct TwelveByteArray : TwelveByteArrayStorage {
    uint32_t size;
};
struct HeapAllocatorView {
    const void* dispatch;
    TwelveByteArray* array;
};
extern "C" const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern "C" bool BSTArrayBase_SetAllocSize(uint32_t* size, HeapAllocatorView* allocator,
                              uint32_t capacity, uint32_t requested, uint32_t elementSize);

extern "C" void AllocateSufficient_UnloadedRefData_BSTArrayHeapAllocator(TwelveByteArray* arArray, uint32_t auiNumToAdd)
{
    const uint32_t elementSize = 12;
    const uint32_t requested = arArray->size + auiNumToAdd;
    if (requested > arArray->capacity) {
        HeapAllocatorView allocator = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, arArray };
        BSTArrayBase_SetAllocSize(&arArray->size, &allocator, arArray->capacity, requested, elementSize);
    }
}
}   // namespace ns_AllocateSufficient_UnloadedRefData_BSTArrayHeapAllocator

// @f4 0x140383e10  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_SpecialRefData {
// One special reference of a location: the reference type, the reference and its position.
// src: PC_PDB_2019 0x140383e10
struct SpecialRefData {
    BGSLocationRefType* pType;
    uint32_t iRefID;
    uint32_t iCellID;
    int16_t sX;
    int16_t sY;
};

struct MatchesSpecialRef;

// src: PC_PDB_2019 0x140383e10
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: reasoned from pointer traversal and index recovery.
    class iterator {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        iterator(BSTArray& arArray, uint32_t auiIndex) : pEntry(arArray.size == 0 ? 0 : arArray.GetData() + auiIndex) {}
        ~iterator() {}

        T& operator*() const { return *pEntry; }
        iterator& operator++()
        {
            ++pEntry;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }

        T* pEntry;
    };

    T* GetData() { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(*this, 0); }
    iterator end() { return iterator(*this, size); }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t moveCount = auiCount;
        if (size - auiIndex - auiCount < moveCount)
            moveCount = size - auiIndex - auiCount;
        MoveItems(GetData(), auiIndex, size - moveCount, moveCount, sizeof(T));
        size -= auiCount;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount) {
            if (GetData())
                size = 0;
        } else {
            MoveItems(GetData(), auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // ConditionalRemove for the special-reference matcher.
    void ConditionalRemove(const MatchesSpecialRef& aFunctor, bool abRemoveFast);
};

// src: reasoned from the form ID comparison.
struct MatchesSpecialRef {
    const TESForm*& pRef;

    bool operator()(const SpecialRefData& arData) const { return arData.iRefID == pRef->iFormID; }

private:
    MatchesSpecialRef& operator=(const MatchesSpecialRef&);
};

// src: PC_PDB_2019 0x140383e10
template <class T, class Allocator>
void BSTArray<T, Allocator>::ConditionalRemove(const MatchesSpecialRef& aFunctor, bool abRemoveFast)
{
    iterator it(0);
    if (size != 0)
        it.pEntry = GetData();
    while (true && it != iterator(*this, size)) {
        if (aFunctor(*it)) {
            if (abRemoveFast) {
                const uint32_t index = static_cast<uint32_t>(it.pEntry - GetData());
                RemoveFast(index, 1);
                it = iterator(*this, index);
            } else {
                const uint32_t index = static_cast<uint32_t>(it.pEntry - GetData());
                Remove(index, 1);
                it = iterator(*this, index);
            }
        } else {
            ++it;
        }
    }
}

template void BSTArray<SpecialRefData, BSTArrayHeapAllocator>::ConditionalRemove(const MatchesSpecialRef& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_SpecialRefData

// @f4 0x140383fb0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_BSTTuple {
struct ScatterTableEntry
{
    uint32_t key;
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

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_BSTTuple

// @f4 0x140384080  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_SpecialRefMetaData {
struct ScatterTableEntry
{
    uint32_t key;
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

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_SpecialRefMetaData

// @f4 0x140384150  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation {
struct ScatterTableEntry
{
    uint32_t key;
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

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation

// @f4 0x140384380  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSTTuple_uint {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown_Array;

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void BSTArray_SetSize_BSTTuple(Unknown_Array* array, uint32_t count);

// A pair of 32-bit values.
struct Unknown_Item {
    Unknown_Item(const Unknown_Item& other) : first(other.first), second(other.second) {}
    Unknown_Item& operator=(const Unknown_Item& other)
    {
        if (&other != this) {
            first = other.first;
            second = other.second;
        }
        return *this;
    }

    uint32_t first;
    uint32_t second;
};

// A position in an array.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pairs on the heap allocator.
class Unknown_Array {
public:
    typedef Unknown_Item Item;

    Item* Data() const { return static_cast<Item*>(allocator.data); }

    Unknown_Iterator<Item> begin() const
    {
        Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown_Iterator<Item>(first);
    }
    Unknown_Iterator<Item> end() const
    {
        Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator<Item>(last);
    }

    void Push(const Item& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) Item(item);
        }
    }

    bool CopyTo(Unknown_Array& other) const;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown_Array::CopyTo(Unknown_Array& arDestArray) const
{
    if (arDestArray.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            arDestArray.Data()[i++] = item;
        }
        BSTArray_SetSize_BSTTuple(&arDestArray, base.size);
        return true;
    }
    if (arDestArray.allocator.capacity < base.size) {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &arDestArray.allocator;
        if (!BSTArrayBase_SetAllocSize(&arDestArray.base, functor, arDestArray.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = arDestArray.base.size;
    for (auto& item : *this) {
        if (i < count) {
            arDestArray.Data()[i++] = item;
        } else {
            arDestArray.Push(item);
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_BSTTuple_uint

// @f4 0x140384520  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BGSLocation {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// An item of the array: one 32-bit value.
struct Unknown_Item {
    Unknown_Item(const Unknown_Item& other) : value(other.value) {}
    Unknown_Item& operator=(const Unknown_Item& other)
    {
        value = other.value;
        return *this;
    }

    uint32_t value;
};

// A BSTArray of 32-bit values on the heap allocator.
class Unknown {
public:
    Unknown_Iterator<const Unknown_Item> begin() const
    {
        const Unknown_Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown_Iterator<const Unknown_Item>(first);
    }
    Unknown_Iterator<const Unknown_Item> end() const
    {
        const Unknown_Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator<const Unknown_Item>(last);
    }

    Unknown_Item* Data() const { return static_cast<Unknown_Item*>(allocator.data); }
    Unknown_Item& operator[](uint32_t index) const { return Data()[index]; }

    void BSTArray_SetSize_BGSProcedureStayAway(uint32_t count);

    void Push(const Unknown_Item& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 4);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (Data() + index) Unknown_Item(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies source into dest, reusing dest's items and growing its block first when it is too small; false when the
// block could not grow.
bool BSTArray_CopyTo_BGSLocation(const Unknown& source, Unknown& arDestArray)
{
    if (arDestArray.base.size >= source.base.size) {
        uint32_t i = 0;
        for (auto& item : source) {
            arDestArray[i++] = item;
        }
        arDestArray.BSTArray_SetSize_BGSProcedureStayAway(source.base.size);
        return true;
    }
    if (arDestArray.allocator.capacity < source.base.size) {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &arDestArray.allocator;
        bool grown = BSTArrayBase_SetAllocSize(&arDestArray.base, functor, arDestArray.allocator.capacity, source.base.size, 4);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (!grown) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = arDestArray.base.size;
    for (auto& item : source) {
        if (i < count) {
            arDestArray[i++] = item;
        } else {
            arDestArray.Push(item);
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_BGSLocation

// @f4 0x1403846b0  bscore/bstarrayalg.h:197
namespace ns_Find_LocationCleared_Event_ArrayEqualFunctor {
struct BSTEventSinkLocationCleared_Event;  // BSTEventSink<LocationCleared::Event>

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationCleared_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LocationCleared::Event>*, BSTEventSink<LocationCleared::Event>*>: tells whether two items are the same.
struct BSTEventSinkLocationCleared_EventEqualFunctor {
    bool operator()(const BSTEventSinkLocationCleared_Event* a, const BSTEventSinkLocationCleared_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_LocationCleared_Event_ArrayEqualFunctor(BSTEventSinkLocationCleared_EventPtrArray& arArray, BSTEventSinkLocationCleared_Event*& arValue, uint32_t aiStartIndex, BSTEventSinkLocationCleared_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkLocationCleared_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_LocationCleared_Event_ArrayEqualFunctor

// @f4 0x140384700  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_LocationCleared_Event {
struct BSTEventSinkLocationCleared_Event;  // BSTEventSink<LocationCleared::Event>

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationCleared_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_LocationCleared_Event(BSTEventSinkLocationCleared_EventPtrArray& arArray, BSTEventSinkLocationCleared_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocationCleared_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_LocationCleared_Event

// @f4 0x140384750  bscore/bstarrayalg.h:197
namespace ns_Find_LocationLinked_Event_ArrayEqualFunctor {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LocationLinked::Event>*, BSTEventSink<LocationLinked::Event>*>: tells whether two items are the same.
struct BSTEventSinkLocationLinked_EventEqualFunctor {
    bool operator()(const BSTEventSinkLocationLinked_Event* a, const BSTEventSinkLocationLinked_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_LocationLinked_Event_ArrayEqualFunctor(BSTEventSinkLocationLinked_EventPtrArray& arArray, BSTEventSinkLocationLinked_Event*& arValue, uint32_t aiStartIndex, BSTEventSinkLocationLinked_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkLocationLinked_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_LocationLinked_Event_ArrayEqualFunctor

// @f4 0x1403847a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_LocationLinked_Event {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_LocationLinked_Event(BSTEventSinkLocationLinked_EventPtrArray& arArray, BSTEventSinkLocationLinked_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocationLinked_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_LocationLinked_Event

// @f4 0x1403847f0  bscore/bstarrayalg.h:197
namespace ns_Find_TupleUtils {
struct Entry
{
    uint32_t first;
    uint32_t second;
};

struct SearchArray
{
    Entry* entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t first;
    uint32_t second;
};

int Find_TupleUtils(SearchArray* arArray, SearchValue* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int found = -1;
    for (uint64_t index = aiStartIndex; aiStartIndex < count; ++aiStartIndex, ++index)
    {
        if (found != -1)
            break;
        Entry* entry = &arArray->entries[index];
        if (entry->first == arValue->first && entry->second == arValue->second)
            found = (int)aiStartIndex;
    }
    return found;
}
}   // namespace ns_Find_TupleUtils

// @f4 0x140384850  bscore/bstarrayalg.h:197
namespace ns_Find_BSTTuple_BGSLocationRefType_ArrayEqualFunctor {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad0c;
};

struct Container {
    Entry* data;
    uint64_t unk08;
    uint32_t size;
};

extern "C" uint32_t Find_BSTTuple_BGSLocationRefType_ArrayEqualFunctor(Container* arArray, const Entry* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->size;
    uint32_t idx = 0xFFFFFFFFU;
    uint32_t i = aiStartIndex;
    if (aiStartIndex < count) {
        uint64_t offset = static_cast<uint64_t>(aiStartIndex) << 4;
        do {
            if (idx != 0xFFFFFFFFU) {
                break;
            }
            Entry* data = arArray->data;
            if (data[i].key == arValue->key && data[i].value == arValue->value) {
                idx = i;
            }
            ++i;
            offset += 0x10;
        } while (i < count);
    }
    return idx;
}
}   // namespace ns_Find_BSTTuple_BGSLocationRefType_ArrayEqualFunctor

// @f4 0x1403848a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTTuple_BGSLocationRefType_uint {
// A 16-byte key.
struct Key
{
    uint64_t first;  // 0x00
    uint32_t second; // 0x08
    uint32_t unk0C;
};

struct List
{
    uint32_t Find_BSTTuple_BGSLocationRefType_uint(const Key& key) const;

    Key* keys;  // 0x00
    uint64_t       unk08;
    uint32_t       count; // 0x10
};

// The index of the key, or 0xFFFFFFFF.
uint32_t List::Find_BSTTuple_BGSLocationRefType_uint(const Key& arValue) const
{
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i)
    {
        if (keys[i].first == arValue.first && keys[i].second == arValue.second)
        {
            found = i;
        }
    }
    return found;
}
}   // namespace ns_Find_BSTTuple_BGSLocationRefType_uint

// @f4 0x1403848f0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_04c0e35e {
struct Entry {
    void* node;
    uint32_t count;
};

struct SpecialRefData {
    void* pType;
    uint32_t RefData_iRefID;
};


int BGSLocation_lambda_b6e3d904_operator_call(Visitor* visitor, SpecialRefData* cursor);

struct VisitClosure {
    SpecialRefData* cursor;
    int* result;
    Visitor* visitor;

    int operator()(Entry& entry) const
    {
        cursor->pType = entry.node;
        cursor->RefData_iRefID = entry.count;
        *result = BGSLocation_lambda_b6e3d904_operator_call(visitor, cursor);
        return *result;
    }
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    Entry* begin() { Entry* first = 0; if (size) first = static_cast<Entry*>(data); return first; }
    Entry* end() { Entry* last = 0; if (size) last = static_cast<Entry*>(data) + size; return last; }

    int BSTArray_ForEach_lambda_04c0e35e(VisitClosure& closure);
};

// Visits every entry through the closure until the visitor stops.
int EntryArray::BSTArray_ForEach_lambda_04c0e35e(VisitClosure& functor)
{
    int result = 1;
    for (Entry& entry : *this) {
        result = functor(entry);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_04c0e35e

// @f4 0x140384980  bscore/BSTArray.h:700
#pragma push_macro("LocalTESFile")
#pragma push_macro("LocalTESForm")
namespace ns_BSTArray_ForEach_lambda_05377137 {
// addr: 0x140384980
// src: public symbol name, PC_PDB_2019 0x140384980
// BSTArray<BGSLocationRefType*,BSTArrayHeapAllocator>::ForEach with the form-ID check lambda

#define LocalTESForm TESForm
#define LocalTESFile TESFile

class LocalTESFile;


class LocalBGSLocationRefType;

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

struct LocationRefLambda
{
    TESObjectREFR** ppForm;                                 // 0x00
    bool* pbContinue;                                           // 0x08
    uint32_t* puiFormID;                                        // 0x10

    ForEachResult operator()(LocalBGSLocationRefType* apRefType) const
    {
        uint32_t uiFormID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(apRefType));
        TESObjectREFR::AddCompileIndex(uiFormID, (*ppForm)->GetFile(-1));
        *pbContinue = (uiFormID != *puiFormID);
        return *pbContinue ? kContinue : kStop;
    }
};

struct RefTypeArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    struct iterator
    {
        LocalBGSLocationRefType** p;
        LocalBGSLocationRefType*& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(LocalBGSLocationRefType** o) const { return p != o; }
    };
    iterator begin()
    {
        iterator r;
        r.p = size == 0 ? 0 : static_cast<LocalBGSLocationRefType**>(data);
        return r;
    }
    LocalBGSLocationRefType** end()
    {
        return size == 0 ? 0 : static_cast<LocalBGSLocationRefType**>(data) + size;
    }

    ForEachResult BSTArray_ForEach_lambda_05377137(const LocationRefLambda& arFunctor);
};

ForEachResult RefTypeArray::BSTArray_ForEach_lambda_05377137(const LocationRefLambda& functor)
{
    iterator it = begin();
    LocalBGSLocationRefType** itEnd = end();
    ForEachResult eResult = kContinue;
    for (; it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_lambda_05377137
#pragma pop_macro("LocalTESFile")
#pragma pop_macro("LocalTESForm")

// @f4 0x140384a40  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_66e72416 {
struct SpecialRefData {
    uint64_t pType;
    uint32_t RefData_iRefID;
};

struct EntryArray {
    SpecialRefData* entries;
    uint32_t pad8;
    uint32_t padc;
    uint32_t count;
};

struct Out {
    SpecialRefData* cur;
    int* result;
    void* target;
};

extern "C" int RefTypeFlagCheckCounter_operator_call(void* target, SpecialRefData* e);

int BSTArray_ForEach_lambda_66e72416(EntryArray* arr, Out* functor)
{
    SpecialRefData* end = nullptr;
    SpecialRefData* it = nullptr;
    if (arr->count != 0) {
        it = arr->entries;
        end = it + arr->count;
    }
    int r = 1;
    while (it != end) {
        functor->cur->pType = it->pType;
        functor->cur->RefData_iRefID = it->RefData_iRefID;
        *functor->result = RefTypeFlagCheckCounter_operator_call(functor->target, functor->cur);
        r = *functor->result;
        if (r != 1)
            break;
        ++it;
    }
    return r;
}
}   // namespace ns_BSTArray_ForEach_lambda_66e72416

// @f4 0x140384ad0  bscore/BSTArray.h:712
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_6abf1cb5 {
struct IdArray
{
    uint32_t* data;
    uint64_t unk08;
    uint32_t count;

    uint32_t* begin() const
    {
        if (!count)
            return 0;
        return data;
    }
    uint32_t* end() const
    {
        if (!count)
            return 0;
        return data + count;
    }
};

struct TESForm
{
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void unk30();
    virtual void InitializeData();
    virtual void ClearData();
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
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unk190();
    virtual void* unk198();
};

struct Holder
{
    uint8_t unk00[0x78];
    void* item;
};

extern void* pSaveLoadGame;
extern void* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;

TESForm* TESForm_GetFormByNumericID(uint32_t id);
void BGSSaveLoadGame_LoadCreatedReference(void* global, uint32_t id);
void BGSDynamicPersistenceManager_PromoteReference(void* global, TESForm* object, void* item);

int BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_6abf1cb5(IdArray* array, Holder** functor)
{
    uint32_t* it = array->begin();
    uint32_t* last = array->end();
    for (; it != last; ++it)
    {
        uint32_t id = *it;
        TESForm* object = TESForm_GetFormByNumericID(id);
        if (object == 0)
        {
            BGSSaveLoadGame_LoadCreatedReference(pSaveLoadGame, id);
            object = TESForm_GetFormByNumericID(id);
            if (object == 0)
                continue;
        }
        if (object->unk198() == 0)
            continue;
        BGSDynamicPersistenceManager_PromoteReference(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager, object, (*functor)->item);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_6abf1cb5

// @f4 0x140384b90  bscore/BSTArray.h:712
#pragma push_macro("LocalBGSLocation")
#pragma push_macro("LocalTESQuest")
#pragma push_macro("begin")
#pragma push_macro("end")
namespace ns_BSTArray_ForEach_lambda_8bef89a6 {
// addr: 0x140384b90
// src: public symbol name, PC_PDB_2019 0x140384b90
// BSTArray<BSTTuple<BGSLocationRefType*,unsigned int>,BSTArrayHeapAllocator>::ForEach
// with the lambda that checks a location ref type against reserved, disabled and dead refs

#define LocalTESQuest TESQuest
#define LocalBGSLocation BGSLocation

class LocalTESQuest
{
public:
    static bool IsFormReserved(uint32_t auiFormID);
};

class LocalBGSLocation
{
public:
    static bool IsRefDisabled(uint32_t auiFormID);
    static bool IsRefDead(uint32_t auiFormID);
};

class LocalBGSLocationRefType;

struct LocalBSTTuple
{
    LocalBGSLocationRefType* pType;                         // 0x00
    uint32_t uiFormID;                                           // 0x08
    uint32_t pad;                                                // 0x0c
};

struct Captures
{
    LocalBGSLocationRefType** ppType;                       // 0x00
    bool* pbFound;                                               // 0x08
    int** ppCount;                                               // 0x10
};

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

#define begin(p) ((p)->size == 0 ? 0 : static_cast<LocalBSTTuple*>((p)->data))
#define end(p) ((p)->size == 0 ? 0 : static_cast<LocalBSTTuple*>((p)->data) + (p)->size)

struct RefTypeLambda
{
    LocalBSTTuple* pCur;                                    // 0x00
    ForEachResult* pResult;                            // 0x08
    Captures* pCaptures;                               // 0x10
};

struct RefTypeArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    struct iterator
    {
        LocalBSTTuple* p;
        LocalBSTTuple& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(LocalBSTTuple* o) const { return p != o; }
    };

};

ForEachResult BSTArray_ForEach_lambda_8bef89a6(const RefTypeArray* apArray, const RefTypeLambda* functor)
{
    RefTypeArray::iterator it;
    it.p = begin(apArray);
    LocalBSTTuple* itEnd = end(apArray);
    ForEachResult eResult = kContinue;
    for (; it != itEnd; ++it)
    {
        functor->pCur->pType = (*it).pType;
        functor->pCur->uiFormID = (*it).uiFormID;
        Captures* pCap = functor->pCaptures;
        if (functor->pCur->pType == *pCap->ppType)
        {
            uint32_t uiFormID = functor->pCur->uiFormID;
            if (!TESQuest::IsFormReserved(uiFormID) &&
                !BGSLocation::IsRefDisabled(uiFormID) &&
                !BGSLocation::IsRefDead(uiFormID))
                *pCap->pbFound = true;
            if (*pCap->ppCount)
                ++**pCap->ppCount;
        }
        *functor->pResult = (*pCap->pbFound && !*pCap->ppCount) ? kStop : kContinue;
        eResult = *functor->pResult;
        if (eResult != kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_lambda_8bef89a6
#pragma pop_macro("LocalBGSLocation")
#pragma pop_macro("LocalTESQuest")
#pragma pop_macro("begin")
#pragma pop_macro("end")

// @f4 0x140384cb0  bscore/BSTArray.h:700
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_9034dfe2 {
// BSTArray<unsigned int, BSTArrayHeapAllocator>::ForEach, the form of it that
// demotes every reference still loaded: the array holds form IDs, each ID is
// resolved to its form and a reference that reports one is demoted.

class BGSDynamicPersistenceManager;

// The first seven vtable slots of a form, inherited from its base component.
// src: CommonLibF4 BaseFormComponent
class FormBase {
public:
    virtual void Dtor();
    virtual void DeletingDtor();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void UnknownSlot04();
    virtual void UnknownSlot05();
    virtual void CopyComponent();
};

// The form vtable up to slot 0x198, the constant IsReference() the loop tests.
// src: CommonLibF4 TESForm
class TESForm : public FormBase {
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load();
    virtual bool LoadPartial();
    virtual bool LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual bool FindInFileFast();
    virtual bool CheckSaveGame();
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
    virtual bool GetKnown();
    virtual bool GetRandomAnim();
    virtual bool GetPlayable();
    virtual bool IsHeadingMarker();
    virtual bool IsHeadtrackMarker();
    virtual bool GetDangerous();
    virtual bool QHasCurrents();
    virtual bool GetObstacle();
    virtual bool QIsLODLandObject();
    virtual bool GetOnLocalMap();
    virtual bool GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual bool GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual bool IsBoundObject();
    virtual bool IsObject();
    virtual bool IsMagicItem();
    virtual bool IsWater();
    virtual void* IsReference();
    virtual const void* IsReference() const;
};

// The closure the loop runs with; it captured one pointer.  src: PDB 1.10.155
struct DemoteFunctor {
    void* owner;  // 0
};

// A dynamic array of form IDs: the heap block at 0, the count at 0x10.
// src: PDB 1.10.155 BSTArray<unsigned int, BSTArrayHeapAllocator>
struct FormIDArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t* begin() {
        if (size == 0)
            return nullptr;
        return static_cast<uint32_t*>(data);
    }

    uint32_t* end() {
        uint32_t* p = nullptr;
        if (size != 0)
            p = static_cast<uint32_t*>(data) + size;
        return p;
    }
};

// The persistence manager, reached through its only instance.  src: PDB 1.10.155
extern BGSDynamicPersistenceManager* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;

extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);                                             // src: PDB 1.10.155 TESForm::GetFormByNumericID
extern void BGSDynamicPersistenceManager_DemoteReference(BGSDynamicPersistenceManager* manager, TESForm* form, void* owner, bool force);  // src: PDB 1.10.155 BGSDynamicPersistenceManager::DemoteReference

// src: PC_PDB_2019 0x140384cb0
int32_t BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_9034dfe2(FormIDArray* array, const DemoteFunctor* functor) {
    for (uint32_t* it = array->begin(), *itEnd = array->end(); it != itEnd; ++it) {
        TESForm* form = TESForm_GetFormByNumericID(*it);
        if (form != nullptr && form->IsReference() != nullptr) {
            BGSDynamicPersistenceManager_DemoteReference(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager, form, functor->owner, false);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_9034dfe2

// @f4 0x140384d40  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_91538c64 {
// addr: 0x140384d40
// src: public symbol name, PC_PDB_2019 0x140384d40

namespace BSCRC32
{
    void GenerateCRC(uint32_t& auiCRC, uint32_t auiValue, uint32_t auiSeed) throw();
}

extern "C" bool BSTScatterTableBase_SetAtIfNotPresentImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(void* apTable, const uint32_t& akKey, const uint32_t& akValue) throw();

struct TableEntry
{
    uint32_t key;
    uint32_t value;
    TableEntry* next;
};

struct TableBase
{
    char reserved0[4];
    uint32_t bucketCount;
    char reserved1[8];
    TableEntry* endEntry;
    char reserved2[8];
    TableEntry* buckets;
};

struct Table
{
    void* allocator;
    TableBase base;
};

struct Functor
{
    Table* table;
};

struct Tuple
{
    uint32_t first;
    uint32_t second;
};

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

int BSTArray_ForEach_lambda_91538c64(const Array* apArray, const Functor& functor)
{
    Tuple* it = apArray->size == 0 ? 0 : static_cast<Tuple*>(apArray->data);
    Tuple* itEnd = apArray->size == 0 ? 0 : static_cast<Tuple*>(apArray->data) + apArray->size;
    for (; it != itEnd; ++it)
    {
        {
            Table* pTable = functor.table;
            uint32_t uiCRC;
            BSCRC32::GenerateCRC(uiCRC, it->first, 0);
            TableEntry* pBuckets = pTable->base.buckets;
            if (pBuckets)
            {
                uint32_t uiIndex = (pTable->base.bucketCount - 1) & uiCRC;
                TableEntry* pEntry = &pBuckets[uiIndex];
                if (pEntry && pEntry->next)
                {
                    uint32_t uiKey = it->first;
                    do
                    {
                        if (pEntry->key == uiKey)
                        {
                            BSTScatterTableBase_SetAtIfNotPresentImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(&functor.table->base, it->second, it->second);
                            goto advance;
                        }
                        pEntry = pEntry->next;
                    } while (pEntry && pEntry != pTable->base.endEntry);
                }
            }
        }
        {
            Table* pTable = functor.table;
            uint32_t uiCRC;
            BSCRC32::GenerateCRC(uiCRC, it->second, 0);
            TableEntry* pBuckets = pTable->base.buckets;
            if (pBuckets)
            {
                uint32_t uiIndex = (pTable->base.bucketCount - 1) & uiCRC;
                TableEntry* pEntry = &pBuckets[uiIndex];
                if (pEntry && pEntry->next)
                {
                    uint32_t uiKey = it->second;
                    do
                    {
                        if (pEntry->key == uiKey)
                        {
                            BSTScatterTableBase_SetAtIfNotPresentImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(&functor.table->base, it->first, it->first);
                            break;
                        }
                        pEntry = pEntry->next;
                    } while (pEntry && pEntry != pTable->base.endEntry);
                }
            }
        }
    advance: ;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_91538c64

// @f4 0x140384e50  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_af5c56db {
void BSTScatterTableBase_ForEachImpl_lambda_af5c56db(void* self, void** value);

void BSTSetBase_ForEach_lambda_af5c56db(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_af5c56db((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_af5c56db

// @f4 0x140384ee0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_765fab1f {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
 class TESQuest:public TESForm {public:BGSLocation* NonDormantLocation()const{return *reinterpret_cast<BGSLocation*const*>(reinterpret_cast<const char*>(this)+216);}void SetWantDormant(bool);};
class WakeLocationQuests {public:BGSLocation* location;};template<class T>class BSTArrayConstIterator {const T* item;public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T*p):item(p){}const T& operator*()const{return *item;}bool operator!=(const T*end)const{return item!=end;}BSTArrayConstIterator& operator++(){++item;return *this;}};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}const T*end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}};
class TESDataHandler {public:
 const BSTArray<TESForm*>& Forms(ENUM_FORM_ID type)const{return reinterpret_cast<const BSTArray<TESForm*>*>(this+104)[type];}
 template<class F>void ForEachFormOfType(ENUM_FORM_ID,const F&);
};
// src: PC_PDB_2019 0x140384ee0
// lambda_765fab1f215d6c99b4bdf070f7c880b2 capture equivalent WakeLocationQuests.
template<>void TESDataHandler::ForEachFormOfType<WakeLocationQuests>(ENUM_FORM_ID type,const WakeLocationQuests&functor){
 auto callback=[&functor](TESForm*form)->BSContainer::ForEachResult {
  TESQuest*quest=static_cast<TESQuest*>(form);
  if(quest&&quest->NonDormantLocation()==functor.location)quest->SetWantDormant(false);
  return BSContainer::Continue;
 };
 const BSTArray<TESForm*>& forms=Forms(type);BSTArrayConstIterator<TESForm*> current=forms.begin();TESForm*const*finish=forms.end();
 for(;current!=finish;++current){if(callback(*current)==BSContainer::Stop)break;}
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_765fab1f

// @f4 0x140384f60  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_870b8723 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};


// A location.  src: RTTI

// An encounter zone.  src: RTTI; layout src: modding community (CommonLibF4 ENCOUNTER_ZONE_DATA, location at +0x28)
class BGSEncounterZone : public TESForm {
public:
    // BGSEncounterZone::SetDetachTime  // src: modding community (Buffout 4 PDB)
    void SetDetachTime(uint32_t time);

    TESForm* zoneOwner;
    BGSLocation* location;
};

// _lambda_870b872366caba6ac3437610975fd924_: resets the detach time of the encounter zones of one location (its type
// has no name in C++).
struct ResetZones870b8723 {
    BSContainer::ForEachResult operator()(TESForm* form)
    {
        BGSEncounterZone* zone = static_cast<BGSEncounterZone*>(form);
        if (zone->location == location) {
            zone->SetDetachTime(0xFFFFFFFF);
        }
        return BSContainer::kContinue;
    }

    BGSLocation* location;
};

// The game's form tables.  src: RTTI; layout src: reasoned (one array of forms per form type at +0x68)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfType<_lambda_870b872366caba6ac3437610975fd924_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void TESDataHandler_ForEachFormOfType_lambda_870b8723(ENUM_FORM_ID type, F& functor);

    uint8_t pad00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> formArrays[0x9f];
};

// Calls the functor on each form of one type until it says to stop.
template <>
void TESDataHandler::TESDataHandler_ForEachFormOfType_lambda_870b8723<ResetZones870b8723>(ENUM_FORM_ID type, ResetZones870b8723& functor)
{
    for (TESForm*& form : formArrays[type]) {
        if (form && functor(form) == BSContainer::kStop) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_870b8723

// @f4 0x140384fe0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_9923557d {

struct TESQuest
{
    uint8_t unk00[0xd8];
    BGSLocation* pNonDormantLocation;
};

struct Lambda
{
    void* value;
};

struct FormArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TESDataHandler
{
    uint8_t unk00[0x68];
    FormArray formArrays[1];
    void ForEachFormOfType(ENUM_FORM_ID aeType, Lambda const& arFunc);
};

void TESQuest_SetWantDormant(TESQuest* quest, bool value);

// src: PC_PDB_2019 0x140384fe0
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, Lambda const& arFunc)
{
    FormArray& array = formArrays[static_cast<int32_t>(aeType)];
    TESQuest** current = array.base.size == 0 ? nullptr : static_cast<TESQuest**>(array.allocator.data);
    TESQuest** end = array.base.size == 0 ? nullptr : static_cast<TESQuest**>(array.allocator.data) + array.base.size;
    for (; current != end; ++current) {
        TESQuest* form = *current;
        if (form && form->pNonDormantLocation == arFunc.value)
            TESQuest_SetWantDormant(form, true);
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_9923557d

// @f4 0x140385060  shared/fileio/TESDataHandler.h:442
namespace ns_TESDataHandler_ForEachFormOfTypeT_BGSLocation_lambda_15106a3c {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};


// Form types.  src: modding community (CommonLibF4 ENUM_FORM_ID values)
enum ENUM_FORM_ID {
    kRACE = 0x11,
    kLCTN = 0x6b
};


// _lambda_15106a3c1d8b865cc749c66cef9b00d1_: the work done on each location (its type has no name in C++).
struct LocationWork15106a3c {
    // _lambda_15106a3c1d8b865cc749c66cef9b00d1_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult BGSLocation_lambda_15106a3c_operator_call(BGSLocation* location);

    BSContainer::ForEachResult operator()(BGSLocation* location) { return BGSLocation_lambda_15106a3c_operator_call(location); }
};

// The game's form tables.  src: RTTI; layout src: reasoned (one array of forms per form type at +0x68)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfTypeT<BGSLocation,_lambda_15106a3c1d8b865cc749c66cef9b00d1_>  // src: modding community (Buffout 4 PDB)
    template <class T, class F>
    void TESDataHandler_ForEachFormOfTypeT_BGSLocation_lambda_15106a3c(F& functor);

    uint8_t pad00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> formArrays[0x9f];
};

// Calls the lambda on each location until it says to stop.
template <>
void TESDataHandler::TESDataHandler_ForEachFormOfTypeT_BGSLocation_lambda_15106a3c<BGSLocation, LocationWork15106a3c>(LocationWork15106a3c& functor)
{
    for (TESForm*& form : formArrays[kLCTN]) {
        if (form && functor(static_cast<BGSLocation*>(form)) == BSContainer::kStop) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfTypeT_BGSLocation_lambda_15106a3c

// @f4 0x1403850d0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_SpecialRefMetaData {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A hash table: form ids to special reference data.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SpecialRefTable {
public:
    struct Entry {
        uint32_t key;
        SpecialRefMetaData value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_b76d3fb3e5be4f827fe5a29525598bbe_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_SpecialRefMetaData(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_b76d3fb3e5be4f827fe5a29525598bbe_: saves each form id with its data (its type has no name in C++).
struct SaveSpecialRefs {
    BSContainer::ForEachResult operator()(uint32_t& formID, SpecialRefMetaData& data)
    {
        buffer->SaveFormID(formID, 0);
        buffer->SaveDataEndian(&data, 8, 1, 0);
        return BSContainer::kContinue;
    }

    BGSSaveGameBuffer*& buffer;
};

// Calls the functor on each used entry until it says to stop.
template <>
void SpecialRefTable::BSTScatterTableBase_ForEachImpl_SpecialRefMetaData<SaveSpecialRefs>(SaveSpecialRefs& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_SpecialRefMetaData

// @f4 0x1403851a0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_af5c56db {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// The base of every form.  src: PC_PDB_2019 (BaseFormComponent, TESForm layouts), f4decomp_symbols.json
class TESFileArray;

// The scrap-heap block of a BSTArray.  src: PC_PDB_2019 (BSScrapArrayAllocator layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

class Unknown_Array;

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Array* allocator;
};

// A BSTArray<BGSLocation*, BSScrapArrayAllocator>.
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(TESForm* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiBufferSize, sizeof(TESForm*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (static_cast<TESForm**>(pBuffer) + index) TESForm*(item);
    }
};

// The lambda of a location: collects every other location of a set of form IDs.
struct Unknown_Lambda {
    void operator()(const uint32_t& id) const
    {
        if (id != location->iFormID) {
            TESForm* form = TESForm::GetFormByNumericID(id);
            if (form && form->cFormType == 0x6b) {
                locations->Add(form);
            }
        }
    }

    TESForm* location;
    Unknown_Array* locations;
};

// BSTSetBase<...>::SetForEachConstShimFunctor<lambda>: hands each key to the lambda.
struct Unknown_Shim {
    bool operator()(const uint32_t& key) const
    {
        functor(key);
        return true;
    }

    const Unknown_Lambda& functor;
};

// One entry of a BSTSet<unsigned int>; a free entry has no next pointer.  src: PC_PDB_2019 (BSTScatterTableEntry)
struct Unknown_Entry {
    uint32_t key;
    Unknown_Entry* pNext;
};

// Whether entry is a free entry before last.
inline bool Unknown_SkipEntry(const Unknown_Entry* entry, const Unknown_Entry* last)
{
    return entry < last && !entry->pNext;
}

// src: PC_PDB_2019 (empty bases of BSTScatterTableKernel and BSTScatterTableBase)
struct Unknown_Traits {
};
struct Unknown_HashPolicy {
};
struct Unknown_HeapAllocator {
};

// src: PC_PDB_2019 (BSTScatterTableKernel layout)
class Unknown_Kernel : public Unknown_Traits, public Unknown_HashPolicy {
public:
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Unknown_Entry* pTerminator;
};

// A BSTScatterTableBase of a BSTSet<unsigned int>.  src: PC_PDB_2019 0x1403851a0
class Unknown_Table : public Unknown_Kernel, public Unknown_HeapAllocator {
protected:
    // Calls aFunctor on every key of the table.
    void BSTScatterTableBase_ForEachImpl_lambda_af5c56db(const Unknown_Shim& aFunctor) const;

public:
    Unknown_Entry* pTable;
};

void Unknown_Table::BSTScatterTableBase_ForEachImpl_lambda_af5c56db(const Unknown_Shim& aFunctor) const
{
    Unknown_Entry* entry = nullptr;
    Unknown_Entry* last = nullptr;
    if (pTable) {
        entry = pTable;
        last = pTable + uiSize;
        while (Unknown_SkipEntry(entry, last)) {
            ++entry;
        }
    }
    Unknown_Entry* end;
    if (pTable) {
        end = pTable + uiSize;
    } else {
        end = nullptr;
    }
    while (entry != end) {
        aFunctor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_af5c56db

// @f4 0x1403852c0  shared/tesforms/gameplay/BGSListForm.h:75
namespace ns_BGSListForm_ForEachInList_lambda_6733fb5b {
// src: PC_PDB_2019 (FormType, reduced)
enum FormType
{
    kLCRT = 5   // BGSLocationRefType
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    virtual ~TESForm();

    char pad08[0x1a - 0x08];
    unsigned char formType;   // 1a
};


// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced to iteration)
template <class T>
class BSTHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() const { return !size ? 0 : (T*)data; }

    T* end() const { return !size ? 0 : (T*)data + size; }
};

// src: PC_PDB_2019 (BGSListForm, reduced)
class BGSListForm : public TESForm
{
public:
    template <class Func>
    void ForEachInList(const Func& arFunc)
    {
        TESForm** it = ArrayOfForms.begin();
        TESForm** last = ArrayOfForms.end();
        for (; it != last; ++it)
            arFunc(*it);
    }


    BSTHeapArray<TESForm*> ArrayOfForms;   // 20
};

// The counting lambda handed down to the special-reference walk (captures the count by reference).
struct CountRefFunc
{
    unsigned int& ruiCount;

private:
    CountRefFunc& operator=(const CountRefFunc&);
};

// The per-reference lambda of BGSLocation::ForEachSpecialRef (captures by reference).
struct MatchRefTypeFunc
{
    TESForm*& rpRefType;
    bool& rbFound;
    CountRefFunc& rCounter;

private:
    MatchRefTypeFunc& operator=(const MatchRefTypeFunc&);
};

// BGSLocation::ForEachSpecialRef<lambda>
void BGSLocation_ForEachSpecialRef_lambda_5dbb4ee0(BGSLocation* apLocation, const MatchRefTypeFunc& arFunc);

// The lambda of the original: counts the location's special references of each ref type in the list.
struct CountSpecialRefsFunc
{
    void operator()(TESForm* apForm) const
    {
        if (apForm && apForm->formType == kLCRT)
        {
            bool bFound = false;
            unsigned int uiCount = 0;
            CountRefFunc counter = { uiCount };
            TESForm* pRefType = apForm;
            MatchRefTypeFunc func = { pRefType, bFound, counter };
            BGSLocation_ForEachSpecialRef_lambda_5dbb4ee0(pLocation, func);
            ruiTotal += uiCount;
        }
    }

    BGSLocation* pLocation;
    unsigned int& ruiTotal;

private:
    CountSpecialRefsFunc& operator=(const CountSpecialRefsFunc&);
};

// src: PC_PDB_2019 0x1403852c0
template void BGSListForm::ForEachInList<CountSpecialRefsFunc>(const CountSpecialRefsFunc& arFunc);
}   // namespace ns_BGSListForm_ForEachInList_lambda_6733fb5b

// @f4 0x140385370  shared/tesforms/gameplay/BGSListForm.h:75
namespace ns_BGSListForm_ForEachInList_lambda_e4c28a65 {
struct TESForm
{
    uint8_t pad00[0x1a];
    uint8_t formType;  // 0x1a
};

struct FormTarget;

bool TESObjectREFR_HasLocationRefType(FormTarget* target, TESForm* form);

// Search state: where to write the answer and what to look for.
struct FormSearch
{
    bool* found;         // 0x00
    FormTarget* target;  // 0x08
};

struct BGSListForm
{
    uint8_t pad00[0x20];
    TESForm** ArrayOfForms_pBuffer;     // 0x20
    uint8_t pad28[8];
    uint32_t ArrayOfForms_iSize;      // 0x30

    TESForm** begin() { return ArrayOfForms_iSize == 0 ? 0 : ArrayOfForms_pBuffer; }
    TESForm** end() { return ArrayOfForms_iSize == 0 ? 0 : ArrayOfForms_pBuffer + ArrayOfForms_iSize; }

    void BGSListForm_ForEachInList_lambda_e4c28a65(FormSearch* search);
};

// Stops at the first type-5 form the target accepts, recording whether one was found.
void BGSListForm::BGSListForm_ForEachInList_lambda_e4c28a65(FormSearch* arFunc)
{
    TESForm** it = begin();
    TESForm** last = end();
    for (; it != last; ++it)
    {
        TESForm* form = *it;
        *arFunc->found = form && form->formType == 5 && TESObjectREFR_HasLocationRefType(arFunc->target, form);
        if (*arFunc->found)
            break;
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_e4c28a65

// @f4 0x140385400  shared/fileio/TESDataHandler.h:719
namespace ns_TESDataHandler_ForEachInteriorCell_lambda_cc98261c {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}


struct ResetDetachTime {
    BGSLocation* location;

    BSContainer::ForEachResult operator()(TESObjectCELL* cell) const {
        if (cell->GetLocation() == location)
            cell->SetDetachTime(~0u, false);
        return BSContainer::kContinue;
    }
};

template<class T> struct NiTPrimitiveArray {
    virtual ~NiTPrimitiveArray();
    T* data;
    uint16_t capacity, size, effectiveSize, growBy;
};

class TESDataHandler {
public:
    uint8_t precedingFields[3928];
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;

    template<class F> BSContainer::ForEachResult ForEachInteriorCell(const F& arFunc, TESObjectCELL* apStartInt);
};

// src: PC_PDB_2019 0x140385400
template<class F> BSContainer::ForEachResult TESDataHandler::ForEachInteriorCell(const F& arFunc, TESObjectCELL* apStartInt)
{
    unsigned int count = arrayInteriorCells.size;
    unsigned int i = 0;
    if (apStartInt) {
        for (; i < count; ++i)
            if (apStartInt == arrayInteriorCells.data[i])
                break;
    }
    for (; i < count; ++i) {
        TESObjectCELL* cell = arrayInteriorCells.data[i];
        if (cell && arFunc(cell) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}

template BSContainer::ForEachResult TESDataHandler::ForEachInteriorCell(const ResetDetachTime&, TESObjectCELL*);
}   // namespace ns_TESDataHandler_ForEachInteriorCell_lambda_cc98261c

// @f4 0x140385510  shared/extradata/ExtraDataList.h:1149
namespace ns_ExtraDataList_ForEachLocRefType_lambda_05377137 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);

struct ReadScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock* source)
    {
        lock = source;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct ExtraDataList
{
    void* first;
    BSExtraData* last;
    const uint8_t* presence;
};

struct EntryArray
{
    void* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

BSExtraData* BaseExtraList_GetExtraData(const ExtraDataList* extraData, uint8_t type);
void BSTArray_ForEach_lambda_05377137(EntryArray* entries, Visitor* visitor);

struct ArrayExtra
{
    BSExtraData header;
    EntryArray entries;
};

struct LockedExtraDataList
{
    void* owner;
    ExtraDataList extraData;
    ReadWriteLock lock;

    void ExtraDataList_ForEachLocRefType_lambda_05377137(Visitor* visitor);
};

void LockedExtraDataList::ExtraDataList_ForEachLocRefType_lambda_05377137(Visitor* arFunc)
{
    ReadScope scope;
    scope.Enter(&lock);
    ArrayExtra* extra = reinterpret_cast<ArrayExtra*>(BaseExtraList_GetExtraData(&extraData, 0x8b));
    scope.Leave();

    if (extra)
        BSTArray_ForEach_lambda_05377137(&extra->entries, arFunc);
}
}   // namespace ns_ExtraDataList_ForEachLocRefType_lambda_05377137

// @f4 0x140385660  shared/tesforms/world/BGSLocation.h:394
namespace ns_BGSLocation_ForEachSpecialRef_lambda_5dbb4ee0 {
struct RefCounted {
    int32_t refCount;
};

struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
    uint64_t field_10;
};

struct Query {
    uint64_t* key;
    uint8_t* found;
    RefCounted** target;
};

struct Range {
    uint64_t first;
    uint64_t second;
    uint32_t bounds;
};

struct Collector {
    Range* range;
    uint32_t* result;
    Query* query;
};

struct BGSLocation {
    char field_00[0x80];
    Entry* SpecialRefsA_pBuffer;
    char field_88[8];
    uint32_t SpecialRefsA_iSize;
    char field_94[0x3c];
    char table[1];
};

bool TESQuest_IsFormReserved(uint32_t value);
bool BGSLocation_IsRefDisabled(uint32_t value);
bool BGSLocation_IsRefDead(uint32_t value);
void BSTArray_ForEach_lambda_8bef89a6(void* table, Collector* collector);

uint32_t BGSLocation_ForEachSpecialRef_lambda_5dbb4ee0(BGSLocation* registry, Query* aVisitor)
{
    uint32_t result = 1;
    uint32_t count = registry->SpecialRefsA_iSize;
    for (uint32_t i = 0; i < count && result == 1; ++i) {
        Entry* entry = &registry->SpecialRefsA_pBuffer[i];
        if (entry->key == *aVisitor->key) {
            uint32_t value = entry->value;
            if (!TESQuest_IsFormReserved(value) && !BGSLocation_IsRefDisabled(value) && !BGSLocation_IsRefDead(value)) {
                *aVisitor->found = 1;
            }
            RefCounted* target = *aVisitor->target;
            if (target) {
                ++target->refCount;
            }
        }
        result = (!*aVisitor->found || *aVisitor->target != 0) ? 1 : 0;
    }
    if (result == 1) {
        Range tempdata = { 0, 0, 0x7fff7fff };
        Collector collector = { &tempdata, &result, aVisitor };
        BSTArray_ForEach_lambda_8bef89a6(registry->table, &collector);
    }
    return result;
}
}   // namespace ns_BGSLocation_ForEachSpecialRef_lambda_5dbb4ee0

// @f4 0x140385790  shared/tesforms/world/BGSLocation.h:394
namespace ns_BGSLocation_ForEachSpecialRef_lambda_b6e3d904 {
struct Item
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
};

struct Pair
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
};

struct ItemList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Item& operator[](uint32_t index) const { return static_cast<Item*>(allocator.data)[index]; }
};

struct PairList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Pair* begin() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data); }
    Pair* end() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data) + base.size; }
};

struct BGSLocation
{
    uint8_t gap0[0x80];
    ItemList SpecialRefsA;
    uint8_t gap1[0x38];
    PairList NewSpecialRefsA;
};

extern int BGSLocation_lambda_b6e3d904_operator_call(void* context, const void* item);

// Passes every element of two lists to a callee, stopping at the first result that is not 1.
int BGSLocation_ForEachSpecialRef_lambda_b6e3d904(BGSLocation* container, void* aVisitor)
{
    int result = 1;
    uint32_t count = container->SpecialRefsA.base.size;
    for (uint32_t index = 0; index < count && result == 1; ++index) {
        Item* entries = static_cast<Item*>(container->SpecialRefsA.allocator.data);
        result = BGSLocation_lambda_b6e3d904_operator_call(aVisitor, entries + index);
    }
    if (result == 1) {
        Item tempdata = { 0, 0, 0, 0x7fff7fff };
        for (Pair* pair = container->NewSpecialRefsA.begin(), *end = container->NewSpecialRefsA.end(); pair != end; ++pair) {
            tempdata.first = pair->first;
            tempdata.second = pair->second;
            result = BGSLocation_lambda_b6e3d904_operator_call(aVisitor, &tempdata);
            if (result != 1)
                break;
        }
    }
    return result;
}
}   // namespace ns_BGSLocation_ForEachSpecialRef_lambda_b6e3d904

// @f4 0x140385880  shared/tesforms/world/BGSLocation.h:362
namespace ns_BGSLocation_ForEachSpecialRef_RefTypeFlagCheckCounter {
struct Item
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
};

struct Pair
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
};

struct ItemList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Item& operator[](uint32_t index) const { return static_cast<Item*>(allocator.data)[index]; }
};

struct PairList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Pair* begin() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data); }
    Pair* end() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data) + base.size; }
};

struct BGSLocation
{
    uint8_t gap0[0x80];
    ItemList SpecialRefsA;
    uint8_t gap1[0x38];
    PairList NewSpecialRefsA;
};

extern int RefTypeFlagCheckCounter_operator_call(void* context, const void* item);

// Passes every element of two lists to a callee, stopping at the first result that is not 1.
int BGSLocation_ForEachSpecialRef_RefTypeFlagCheckCounter(BGSLocation* container, void* aVisitor)
{
    int result = 1;
    uint32_t count = container->SpecialRefsA.base.size;
    for (uint32_t index = 0; index < count && result == 1; ++index) {
        Item* entries = static_cast<Item*>(container->SpecialRefsA.allocator.data);
        result = RefTypeFlagCheckCounter_operator_call(aVisitor, entries + index);
    }
    if (result == 1) {
        Item tempdata = { 0, 0, 0, 0x7fff7fff };
        for (Pair* pair = container->NewSpecialRefsA.begin(), *end = container->NewSpecialRefsA.end(); pair != end; ++pair) {
            tempdata.first = pair->first;
            tempdata.second = pair->second;
            result = RefTypeFlagCheckCounter_operator_call(aVisitor, &tempdata);
            if (result != 1)
                break;
        }
    }
    return result;
}
}   // namespace ns_BGSLocation_ForEachSpecialRef_RefTypeFlagCheckCounter

// @f4 0x1403859d0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_BSTTuple_BGSLocation {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_BSTTuple_BGSLocation(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_BSTTuple_BGSLocation

// @f4 0x140385a40  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSLocation {
struct HashEntry {
    uint32_t key;
    uint32_t value;
    uint8_t flag;
    uint8_t pad[7];
    HashEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t unk08;
    uint32_t unk0c;
    HashEntry* end;
};

struct EnableParentData {
    uint32_t hParent;
    uint8_t bInverse;
};

bool BSTScatterTableKernel_GetAt_BGSLocation(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, uint32_t* aKey, EnableParentData* aValue)
{
    HashEntry* found = 0;
    if (apTable != 0) {
        HashEntry* entry = &apTable[(table->bucketCount - 1) & auiHashValue];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *aKey;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok) {
        aValue->hParent = found->value;
        aValue->bInverse = found->flag;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSLocation

// @f4 0x140385ab0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSLocation_2 {
struct HashEntry {
    uint32_t key;
    uint32_t value0;
    uint32_t value1;
    uint32_t unk0c;
    HashEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t unk08;
    uint32_t unk0c;
    HashEntry* end;
};

bool BSTScatterTableKernel_GetAt_BGSLocation_2(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, uint32_t* aValue)
{
    HashEntry* found = 0;
    if (apTable != 0) {
        HashEntry* entry = &apTable[(table->bucketCount - 1) & auiHashValue];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *aKey;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok) {
        aValue[0] = found->value0;
        aValue[1] = found->value1;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSLocation_2

// @f4 0x140385ba0  shared/fileio/TESFile.h:665
struct PluginFile;

struct ScratchBuffer
{
    uint8_t* data;
    uint32_t size;
};

struct SubrecordHeader
{
    uint16_t recordTag;
    uint32_t compressionFlags;
    uint32_t size;
};

struct SubrecordReader
{
    const uint8_t* cursor;
    uint16_t recordTag;

    void ReadByte(uint8_t& destination)
    {
        uint8_t byte = *cursor;
        ++cursor;
        destination = byte;
    }

    void ReadWord(void* destination)
    {
        uint8_t* bytes = static_cast<uint8_t*>(destination);
        ReadByte(bytes[0]);
        ReadByte(bytes[1]);
        ReadByte(bytes[2]);
        ReadByte(bytes[3]);
    }
};

struct LoadedEntry
{
    uint64_t identifier;
    uint8_t payload[12];
};

struct BufferedSubrecord
{
    ScratchBuffer storage;
    SubrecordReader reader;
};

void BSStreamer_ScrapAllocator_Allocate(BufferedSubrecord* buffer);
void BSStreamer_ScrapAllocator_Free(BufferedSubrecord* buffer);
bool TESFile_GetChunkData_uint(PluginFile* file, void* buffer, uint32_t size);

bool TESFile_GetChunkDataStructArrayStream_SpecialRefData(PluginFile* file, LoadedEntry* entries, uint32_t count)
{
    const SubrecordHeader& subrecord = *reinterpret_cast<const SubrecordHeader*>(
        reinterpret_cast<const uint8_t*>(file) + 0x2b0);
    BufferedSubrecord buffer;
    buffer.storage.size = subrecord.size;
    BSStreamer_ScrapAllocator_Allocate(&buffer);

    buffer.reader.cursor = buffer.storage.data;
    buffer.reader.recordTag = subrecord.recordTag;
    bool loaded = TESFile_GetChunkData_uint(file, buffer.storage.data, subrecord.size);
    if (loaded)
    {
        for (uint32_t index = 0; index < count; ++index)
        {
            uint32_t identifier = 0;
            buffer.reader.ReadWord(&identifier);
            buffer.reader.ReadWord(entries[index].payload);
            buffer.reader.ReadWord(entries[index].payload + 4);
            buffer.reader.ReadWord(entries[index].payload + 8);
            entries[index].identifier = identifier;
        }
    }

    BSStreamer_ScrapAllocator_Free(&buffer);
    return loaded;
}

// @f4 0x140385d30  shared/fileio/TESFile.h:665
namespace ns_TESFile_GetChunkDataStructArrayStream_UniqueNPCData {
struct TESFile;
struct UniqueNPCData;
bool TESFile_GetChunkDataStructArrayStream_UniqueNPCData(TESFile* self, UniqueNPCData* apData, unsigned int auiCount);

struct BSStreamer {
    struct ScrapAllocator {
        void* pData;
        uint32_t uiSize;
        uint32_t pad;
    protected:
        friend bool TESFile_GetChunkDataStructArrayStream_UniqueNPCData(TESFile* self, UniqueNPCData* apData, unsigned int auiCount);
        void Allocate();
        void Free();
    };
};

struct TESFile {
    uint8_t unk00[0x2b0];
    uint16_t usChunkFlags;
    uint8_t unk2b2[6];
    uint32_t uiActualChunkSize;
    bool GetChunkData(void* apBuffer, unsigned int auiSize);
};

struct UniqueNPCData {
    uint64_t first;
    uint32_t mid;
    uint32_t pad;
    uint64_t third;
};

struct ChunkStream : BSStreamer::ScrapAllocator {
    const uint8_t* pCursor;
    uint16_t usFlags;
    __forceinline void Read(uint32_t& value)
    {
        uint8_t* dst = (uint8_t*)&value;
        dst[0] = *pCursor++;
        dst[1] = *pCursor++;
        dst[2] = *pCursor++;
        dst[3] = *pCursor++;
    }
};

union StreamWord {
    uint32_t value;
    uint8_t bytes[4];
};

// src: PC_PDB_2019 0x140385d30
bool TESFile_GetChunkDataStructArrayStream_UniqueNPCData(TESFile* self, UniqueNPCData* apData, unsigned int auiCount)
{
    ChunkStream streamer;
    streamer.uiSize = self->uiActualChunkSize;
    streamer.Allocate();
    streamer.pCursor = (const uint8_t*)streamer.pData;
    streamer.usFlags = self->usChunkFlags;
    bool ok = self->GetChunkData(streamer.pData, self->uiActualChunkSize);
    if (ok) {
        for (unsigned int i = 0; i < auiCount; i++) {
            uint32_t a = 0;
            streamer.Read(a);
            streamer.Read(apData[i].mid);
            uint32_t c = 0;
            streamer.Read(c);
            apData[i].first = a;
            apData[i].third = c;
        }
    }
    streamer.Free();
    return ok;
}
}   // namespace ns_TESFile_GetChunkDataStructArrayStream_UniqueNPCData

// @f4 0x140385f40  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESFaction_DEFINED")
namespace ns_TESForm_InitItemTT_TESFaction_TESForm_DefaultFormIDResolver_TESFaction {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESFaction_DEFINED
#define F4_FORM_REFERENCE_TESFaction_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESFaction_TESForm_DefaultFormIDResolver_TESFaction(FormReference<TESFaction>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<TESFaction*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_TESFaction_TESForm_DefaultFormIDResolver_TESFaction
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESFaction_DEFINED")

// @f4 0x140385fc0  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESNPC_DEFINED")
namespace ns_TESForm_InitItemTT_TESNPC_TESForm_DefaultFormIDResolver_TESNPC {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESNPC_DEFINED
#define F4_FORM_REFERENCE_TESNPC_DEFINED
class TESNPC : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESNPC_TESForm_DefaultFormIDResolver_TESNPC(FormReference<TESNPC>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<TESNPC*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_TESNPC_TESForm_DefaultFormIDResolver_TESNPC
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESNPC_DEFINED")

// @f4 0x140386040  bscore/bstarrayalg.h:305
namespace ns_IsInArray_LocationCleared_Event_ArrayEqualFunctor {
struct BSTEventSinkLocationCleared_Event;  // BSTEventSink<LocationCleared::Event>

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationCleared_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LocationCleared::Event>*, BSTEventSink<LocationCleared::Event>*>: tells whether two items are the same.
struct BSTEventSinkLocationCleared_EventEqualFunctor {
    bool operator()(const BSTEventSinkLocationCleared_Event* a, const BSTEventSinkLocationCleared_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_LocationCleared_Event_ArrayEqualFunctor(BSTEventSinkLocationCleared_EventPtrArray& arArray, BSTEventSinkLocationCleared_Event*& arValue, BSTEventSinkLocationCleared_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkLocationCleared_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_LocationCleared_Event_ArrayEqualFunctor

// @f4 0x1403860a0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_LocationCleared_Event {
struct BSTEventSinkLocationCleared_Event;  // BSTEventSink<LocationCleared::Event>

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationCleared_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_LocationCleared_Event(BSTEventSinkLocationCleared_EventPtrArray& arArray, BSTEventSinkLocationCleared_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocationCleared_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_LocationCleared_Event

// @f4 0x140386100  bscore/bstarrayalg.h:305
namespace ns_IsInArray_LocationLinked_Event_ArrayEqualFunctor {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LocationLinked::Event>*, BSTEventSink<LocationLinked::Event>*>: tells whether two items are the same.
struct BSTEventSinkLocationLinked_EventEqualFunctor {
    bool operator()(const BSTEventSinkLocationLinked_Event* a, const BSTEventSinkLocationLinked_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_LocationLinked_Event_ArrayEqualFunctor(BSTEventSinkLocationLinked_EventPtrArray& arArray, BSTEventSinkLocationLinked_Event*& arValue, BSTEventSinkLocationLinked_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkLocationLinked_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_LocationLinked_Event_ArrayEqualFunctor

// @f4 0x140386160  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_LocationLinked_Event {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_LocationLinked_Event(BSTEventSinkLocationLinked_EventPtrArray& arArray, BSTEventSinkLocationLinked_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocationLinked_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_LocationLinked_Event

// @f4 0x1403861c0  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_uint_BSTArray_BSTTuple {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_uint_BSTArray_BSTTuple(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                aFunctor(entry, entry + 8);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BSTArray_BSTTuple
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140386280  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_EnableParentData {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_EnableParentData(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                aFunctor(entry, entry + 4);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_EnableParentData
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140386340  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_SpecialRefMetaData {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_SpecialRefMetaData(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                aFunctor(entry, entry + 4);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SpecialRefMetaData
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140386400  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint {

// One chained hash-table slot.
struct HashEntry
{
    uint32_t key;               // 0x00
    uint32_t value;             // 0x04
    HashEntry* next;  // 0x08
};

// The table: bucket array at 0x20.
struct HashTable
{
    int unk00;
    uint32_t count;      // 0x04
    uint32_t limit;      // 0x08
    uint32_t unk0C;      // 0x0C
    void* end;           // 0x10
    int m_version;
    HashEntry* buckets;   // 0x20
};

typedef void (*ReleaseEntryFn)(uint32_t* key, uint32_t* value);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

// Releases every node of the table with the given callback and optionally frees its bucket array.
void BSTScatterTableBase_KillTable_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(HashTable* table, ReleaseEntryFn aFunctor, bool abFreeMemory)
{
    HashEntry* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                uint32_t key = entry->key;
                aFunctor(&key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            HashEntry* block = table->buckets;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)block, 0);
            table->count = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->limit = table->count;
    table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint

// @f4 0x1403864c0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSTArray_BSTTuple_BSContainer {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ArrayHolder {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TableEntry {
    uint64_t field_00;
    ArrayHolder* holder;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    TableEntry* entries;
};

// Releases the arrays owned by the table's entries and optionally the entry storage.
void BSTScatterTableBase_KillTable_BSTArray_BSTTuple_BSContainer(Table* table, int aFunctor, bool abFreeMemory) {
    TableEntry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            TableEntry* entry = entries;
            do {
                --remaining;
                if (entry->field_10) {
                    ArrayHolder* holder = entry->holder;
                    if (holder) {
                        if (holder->allocator.data) {
                            holder->allocator.Deallocate();
                            holder->base.size = 0;
                        }
                        BSTArrayBase_dtor(&holder->base);
                        BSTArrayHeapAllocator_dtor(&holder->allocator);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, false);
                    }
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTArray_BSTTuple_BSContainer

// @f4 0x1403865e0  bscore/bstarrayalg.h:409
// RemoveFirstEqual_uint_ArrayEqualFunctor: removes the given value from an array of 32-bit values and says whether it was there: the first
// equal element is found, and the elements after it move down one place (an array of one element is just emptied).
// The array uses include/ BSTArray.h; the owning struct is a private stand-in in own words.

struct ValueArray
{
    bool RemoveFirstEqual_uint_ArrayEqualFunctor(const uint32_t& value);

    uint32_t Find(const uint32_t& value) const
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<uint32_t*>(allocator.data)[i] == value)
                index = i;
        }
        return index;
    }

    void Clear()
    {
        if (allocator.data)
            base.size = 0;
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1)
            Clear();
        else
        {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(uint32_t));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool ValueArray::RemoveFirstEqual_uint_ArrayEqualFunctor(const uint32_t& value)
{
    uint32_t index = Find(value);
    if (index != 0xFFFFFFFF)
        RemoveAt(index);
    return index != 0xFFFFFFFF;
}

// @f4 0x140386680  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_unsigned_int_BSTArrayHeapAllocator_unsigned_int {
void BSTArrayBase_MoveItems(uint32_t* count, uint32_t* entries, uint32_t destination,
                   uint32_t source, uint32_t amount, uint32_t elementSize);

struct IdArray
{
    uint32_t* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t Find(const uint32_t& value) const
    {
        uint32_t found = uint32_t(-1);
        const uint32_t size = count;
        uint32_t index = 0;
        if (size)
        {
            size_t byteOffset = 0;
            do
            {
                if (found != uint32_t(-1))
                    break;
                const uint32_t* entry = reinterpret_cast<const uint32_t*>(
                    reinterpret_cast<const uint8_t*>(entries) + byteOffset);
                if (*entry == value)
                    found = index;
                ++index;
                byteOffset += sizeof(*entry);
            }
            while (index < size);
        }
        return found;
    }

    void Erase(uint32_t index)
    {
        if (count == 1)
        {
            if (entries)
                count = 0;
        }
        else
        {
            BSTArrayBase_MoveItems(&count, entries, index, index + 1, count - index - 1, sizeof(*entries));
            --count;
        }
    }
};

bool RemoveFirstEqual_unsigned_int_BSTArrayHeapAllocator_unsigned_int(IdArray* arArray, const uint32_t& arValue)
{
    const uint32_t index = arArray->Find(arValue);
    if (index != uint32_t(-1))
        arArray->Erase(index);
    return index != uint32_t(-1);
}
}   // namespace ns_RemoveFirstEqual_unsigned_int_BSTArrayHeapAllocator_unsigned_int

// @f4 0x140386720  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTArray_BSTTuple_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSTArray_BSTTuple(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSTArray_BSTTuple_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTArray_BSTTuple(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTArray_BSTTuple_NoOpPreviousValueFunctor

// @f4 0x140386a20  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_SpecialRefMetaData_NoOpPreviousValueFunctor {
struct Val8 { uint32_t lo; uint32_t hi; };

struct ScatterEntry {
    uint32_t key;
    Val8 value;
    ScatterEntry* next;

    void Set(const uint32_t& newKey, const Val8& newValue, ScatterEntry* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_SpecialRefMetaData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const Val8* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const Val8* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value.lo = aValue->lo;
                    cur->value.hi = aValue->hi;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_SpecialRefMetaData(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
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
}   // namespace ns_BSTScatterTableKernel_SetAt_SpecialRefMetaData_NoOpPreviousValueFunctor

// @f4 0x140386ba0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSLocation {
struct HandleKey {
    uint32_t raw;
    HandleKey() : raw(0) {}
    HandleKey(const HandleKey& o) : raw(o.raw) {}
};


struct ScatterEntry {
    HandleKey key;
    uint32_t value;
    ScatterEntry* next;

    ScatterEntry(const HandleKey& newKey, const uint32_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const HandleKey* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x140386ba0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const HandleKey* aKey, const uint32_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.raw == aKey->raw) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key.raw, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSLocation

// @f4 0x140386d10  bscore/BSTScatterTable.h:527
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct ScatterEntry {
    uint32_t key;
    ScatterEntry* next;
    ScatterEntry(const uint32_t& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_BSTSetKeyValuePolicy(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    int SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const uint32_t* key);
};

// src: PC_PDB_2019 0x140386d10
int ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey) {
    int result = 0;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_BSTSetKeyValuePolicy(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x140386e60  bscore/BSTScatterTable.h:1098
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableKernel {
// src: PDB 1.10.155 (BSTScatterTableBase for unsigned key/value pairs)
struct LocationScatterTable
{
    char reserved[0x20];
    void* pTable; // src: PDB 1.10.155, +0x20
};

unsigned int BSCRC32_GenerateCRC_2(unsigned int* out, unsigned int value, unsigned int seed); // src: PDB 1.10.155 (BSCRC32::GenerateCRC)
int BSTScatterTableKernel_SetAtIfNotPresent_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(LocationScatterTable* self, void* table, unsigned int crc, unsigned int* key,
                  const unsigned int* value, NoOpPreviousValueFunctor* functor); // src: PDB 1.10.155 (SetAtIfNotPresent)
void BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy(LocationScatterTable* self); // src: PDB 1.10.155 (Rehash)

// BSTScatterTableBase<...>::SetAtIfNotPresentImpl  // src: PDB 1.10.155
bool BSTScatterTableBase_SetAtIfNotPresentImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableKernel(LocationScatterTable* self, unsigned int* aKey, const unsigned int* aValue,
                   NoOpPreviousValueFunctor* arPreviousValue)
{
    unsigned int aiCRC;
    BSCRC32_GenerateCRC_2(&aiCRC, *aKey, 0);
    unsigned int v6 = aiCRC;
    int i = BSTScatterTableKernel_SetAtIfNotPresent_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(self, self->pTable, v6, aKey, aValue, arPreviousValue);
    while ( i == 0 )
    {
        BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy(self);
        i = BSTScatterTableKernel_SetAtIfNotPresent_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(self, self->pTable, v6, aKey, aValue, arPreviousValue);
    }
    return i == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x140386f00  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTArray_BSTTuple_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTArray_BSTTuple_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSTArray_BSTTuple(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BSTArray_BSTTuple_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTArray_BSTTuple_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSTArray_BSTTuple(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTArray_BSTTuple_BSTScatterTableKernel

// @f4 0x140386f90  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSLocation_EnableParentData_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSLocation_EnableParentData_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_EnableParentData(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BGSLocation_EnableParentData_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSLocation_EnableParentData_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_EnableParentData(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSLocation_EnableParentData_BSTScatterTableKernel

// @f4 0x140387020  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_SpecialRefMetaData_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_SpecialRefMetaData_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_SpecialRefMetaData(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_SpecialRefMetaData_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_SpecialRefMetaData_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_SpecialRefMetaData(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_SpecialRefMetaData_BSTScatterTableKernel

// @f4 0x1403870b0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSLocation {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSLocation(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BGSLocation(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSLocation(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSLocation

// @f4 0x140387160  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_LocationCleared_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_LocationCleared_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_LocationCleared_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140387180  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_LocationLinked_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_LocationLinked_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_LocationLinked_Event_BSTArrayHeapAllocator_ctor

// @f4 0x1403871a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_ctor_BGSLocation {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_ctor_BGSLocation(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_ctor_BGSLocation

// @f4 0x1403871c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BGSLocationRefType {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSLocationRefType(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSLocationRefType

// @f4 0x1403871e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSLocation_KEYWORD_DATA_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSLocation_KEYWORD_DATA_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSLocation_KEYWORD_DATA_BSTArrayHeapAllocator_ctor

// @f4 0x140387200  bscore/BSTArray.inl:43
namespace ns_BSTArray_SpecialRefData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_SpecialRefData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_SpecialRefData_BSTArrayHeapAllocator_ctor

// @f4 0x140387220  bscore/BSTArray.inl:43
namespace ns_BSTArray_UniqueNPCData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_UniqueNPCData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_UniqueNPCData_BSTArrayHeapAllocator_ctor

// @f4 0x1403873c0  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_LocationCleared_Event_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_LocationCleared_Event_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_LocationCleared_Event_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140387430  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_LocationLinked_Event_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_LocationLinked_Event_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_LocationLinked_Event_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140387930  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSLocation_107_ctor {
class BGSLocation;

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
ConcreteFormFactory<BGSLocation, 107>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(107, this);
}
}   // namespace ns_ConcreteFormFactory_BGSLocation_107_ctor

// @f4 0x140387aa0
namespace ns_OverrideData_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The end mark of the index.  src: reasoned (.data)
extern uint32_t BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

// The overrides of one form, and an index of them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class OverrideData {
public:
    OverrideData();

    BSTArray overrides;
    BSTHashMap<&BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy> index;
};

// src: modding community (Buffout 4 PDB)
OverrideData::OverrideData()
{
}
}   // namespace ns_OverrideData_ctor

// @f4 0x140387bb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_LocationCleared_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkLocationCleared_Event;  // BSTEventSink<LocationCleared::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationCleared_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_LocationCleared_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLocationCleared_EventPtrArray::BSTArray_BSTEventSink_LocationCleared_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_LocationCleared_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140387bf0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_LocationLinked_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_LocationLinked_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLocationLinked_EventPtrArray::BSTArray_BSTEventSink_LocationLinked_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_LocationLinked_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140387c30  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_dtor {
struct BSTTupleUintUint;  // BSTTuple<uint,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<uint,uint>, BSTArrayHeapAllocator>
struct BSTTupleUintUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleUintUintArray::BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_dtor

// @f4 0x140387c70  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSLocationRefType {
struct BSTTupleBGSLocationRefTypeUint;  // BSTTuple<BGSLocationRefType*,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BGSLocationRefType*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSLocationRefTypeUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSLocationRefType();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBGSLocationRefTypeUintArray::BSTArray_dtor_BGSLocationRefType()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSLocationRefType

// @f4 0x140387cb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSLocation_KEYWORD_DATA_BSTArrayHeapAllocator_dtor {
struct BGSLocation_KEYWORD_DATA;  // BGSLocation::KEYWORD_DATA
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSLocation::KEYWORD_DATA, BSTArrayHeapAllocator>
struct BGSLocation_KEYWORD_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSLocation_KEYWORD_DATA_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSLocation_KEYWORD_DATAArray::BSTArray_BGSLocation_KEYWORD_DATA_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSLocation_KEYWORD_DATA_BSTArrayHeapAllocator_dtor

// @f4 0x140387cf0  bscore/BSTArray.inl:155
namespace ns_BSTArray_SpecialRefData_BSTArrayHeapAllocator_dtor {
struct SpecialRefData;  // SpecialRefData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<SpecialRefData, BSTArrayHeapAllocator>
struct SpecialRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_SpecialRefData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void SpecialRefDataArray::BSTArray_SpecialRefData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_SpecialRefData_BSTArrayHeapAllocator_dtor

// @f4 0x140387d30  bscore/BSTArray.inl:155
namespace ns_BSTArray_UniqueNPCData_BSTArrayHeapAllocator_dtor {
struct UniqueNPCData;  // UniqueNPCData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<UniqueNPCData, BSTArrayHeapAllocator>
struct UniqueNPCDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_UniqueNPCData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void UniqueNPCDataArray::BSTArray_UniqueNPCData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_UniqueNPCData_BSTArrayHeapAllocator_dtor

// @f4 0x140387e50
namespace ns_BSTEventSource_LocationCleared_Event_dtor {
struct LocationCleared_EventSink;  // BSTEventSink<LocationCleared::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct LocationCleared_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<LocationCleared::Event>
struct LocationCleared_EventSource {
    BSSpinLock lock;
    LocationCleared_EventSinkPtrArray sinks;
    LocationCleared_EventSinkPtrArray pendingRegisters;
    LocationCleared_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_LocationCleared_Event_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void LocationCleared_EventSource::BSTEventSource_LocationCleared_Event_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_LocationCleared_Event_dtor

// @f4 0x140387ef0
namespace ns_BSTEventSource_LocationLinked_Event_dtor {
struct LocationLinked_EventSink;  // BSTEventSink<LocationLinked::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct LocationLinked_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<LocationLinked::Event>
struct LocationLinked_EventSource {
    BSSpinLock lock;
    LocationLinked_EventSinkPtrArray sinks;
    LocationLinked_EventSinkPtrArray pendingRegisters;
    LocationLinked_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_LocationLinked_Event_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void LocationLinked_EventSource::BSTEventSource_LocationLinked_Event_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_LocationLinked_Event_dtor

// @f4 0x140388050  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSTArray_BSTTuple {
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

void BSTScatterTableKernel_NoOpFunctor_BSTArray_BSTTuple(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSTArray_BSTTuple(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BSTArray_BSTTuple(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BSTArray_BSTTuple

// @f4 0x140388110  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_EnableParentData {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_EnableParentData(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_EnableParentData(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 16)) {
                BSTScatterTableKernel_NoOpFunctor_EnableParentData(entries, entries + 4);
                *reinterpret_cast<void**>(entries + 16) = nullptr;
            }
            entries += 24;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_EnableParentData

// @f4 0x1403881d0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_SpecialRefMetaData {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_SpecialRefMetaData(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_SpecialRefMetaData(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 16)) {
                BSTScatterTableKernel_NoOpFunctor_SpecialRefMetaData(entries, entries + 4);
                *reinterpret_cast<void**>(entries + 16) = nullptr;
            }
            entries += 24;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_SpecialRefMetaData

// @f4 0x140388290  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint {
// One chained hash-table slot.
struct HashEntry
{
    uint32_t key;               // 0x00
    uint32_t value;             // 0x04
    HashEntry* next;  // 0x08
};

// The table: bucket array at 0x20.
struct HashTable
{
    int unk00;
    uint32_t count;      // 0x04
    uint32_t limit;      // 0x08
    uint32_t unk0C;      // 0x0C
    void* end;           // 0x10
    int m_version;
    HashEntry* buckets;   // 0x20
};


extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(uint32_t* key, uint32_t* value);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

// Releases every node of the table and frees its bucket array.
void BSTScatterTableBase_dtor_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(HashTable* table)
{
    HashEntry* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                uint32_t key = entry->key;
                BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(&key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        entry = table->buckets;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)entry, 0);
        table->count = 0;
        table->limit = 0;
        table->buckets = 0;
        table->unk0C = 0;
    }
    else
    {
        table->count = 0;
        table->limit = 0;
        table->unk0C = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint

// @f4 0x140388430  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSLocation_107_dtor {
class BGSLocation;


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
ConcreteFormFactory<BGSLocation, 107>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(107);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSLocation_107_dtor

// @f4 0x1403884e0
namespace ns_OverrideData_dtor {
uint64_t BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(uint64_t);
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_Deallocate(uint64_t);

uint64_t OverrideData_dtor(uint64_t self)
{
    BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy((self + 0x20));
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(self);
    if (!(value181 == 0)) {
        BSTArrayHeapAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(self + 0x10) = 0;
    }
    BSTArrayBase_dtor(self + 0x10);
    return BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_OverrideData_dtor

// @f4 0x140388570  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_QueuedPromoteLocationReferencesTask_operator_assign {
struct IOTask
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

IOTask** NiPointer_QueuedPromoteLocationReferencesTask_operator_assign(IOTask** apThis, IOTask* apObject)
{
	IOTask* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_NiPointer_QueuedPromoteLocationReferencesTask_operator_assign

// @f4 0x140388900  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_TESFaction_operator_call {

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESFaction.
TESFaction* TESForm_DefaultFormIDResolver_TESFaction_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<TESFaction*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESFaction_operator_call

// @f4 0x140388930  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_TESNPC_operator_call {
// src: RTTI
class TESNPC : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESNPC.
TESNPC* TESForm_DefaultFormIDResolver_TESNPC_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<TESNPC*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESNPC_operator_call

// @f4 0x140388960  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_BSTTuple {
struct MemoryManager;

// A heap-allocated resource that owns a buffer and a state block.
struct OwnedResource
{
    void* buffer;
    uint64_t reserved;
    int32_t stateCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void BSTArrayHeapAllocator_Deallocate(OwnedResource* resource);
void BSTArrayBase_dtor(int32_t* state);
void BSTArrayHeapAllocator_dtor(OwnedResource* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t alignment);

// Releases a resource and returns its memory to the memory manager; always returns 1.
int32_t BSContainer_HashMapDeleter_operator_call_BSTTuple(void* context, void* unused, OwnedResource* apItem)
{
    if (apItem)
    {
        if (apItem->buffer)
        {
            BSTArrayHeapAllocator_Deallocate(apItem);
            apItem->stateCount = 0;
        }
        BSTArrayBase_dtor(&apItem->stateCount);
        BSTArrayHeapAllocator_dtor(apItem);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apItem, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_BSTTuple

// @f4 0x140388be0
namespace ns_BSTArray_scalar_deleting_dtor_BSTTuple {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_dtor_BSTTuple(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_scalar_deleting_dtor_BSTTuple

// @f4 0x140388c60
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_BSTTuple {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, BSTArray<BSTTuple<uint,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_BSTTuple(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry::BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_BSTTuple(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_BSTTuple

// @f4 0x140388cb0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_EnableParentData {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_EnableParentData(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_EnableParentData

// @f4 0x140388d00
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_SpecialRefMetaData(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140388d50
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSLocation {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, uint>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintEntry {
    uint32_t key;
    uint32_t value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSLocation(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSLocation(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSLocation

// @f4 0x140388da0
namespace ns_ConcreteFormFactory_BGSLocation_107_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSLocation (form type 0x6b).
struct BGSLocationFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_BGSLocation_107_vftable; // ConcreteFormFactory<BGSLocation, 107> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSLocationFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSLocation,107> (scalar deleting destructor)
BGSLocationFormFactory* BGSLocationFormFactory_DeletingDestructor(BGSLocationFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_BGSLocation_107_vftable;
    IFormFactory_UnregisterFormFactory(0x6b);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_BGSLocation_107_scalar_deleting_dtor

// @f4 0x140388e10
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSLocation_107_71_7_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSLocation;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSLocation, 107>* ConcreteObjectFormFactory_BGSLocation_107_71_7_scalar_deleting_dtor(ConcreteFormFactory<BGSLocation, 107>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSLocation, 107>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSLocation_107_71_7_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140388e80
namespace ns_BGSLocation_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSLocation_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSLocation_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSLocation_scalar_deleting_dtor

// @f4 0x140388ee0
namespace ns_OverrideData_scalar_deleting_dtor {
struct OverrideData;

struct OverrideData
{
    void* AddedDataA_pBuffer; // +0x0
    uint8_t pad8[0x8];
    int AddedDataA_iSize; // +0x10
    uint8_t pad14[0xc];
    unsigned char m20; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void* OverrideData_scalar_deleting_dtor(OverrideData* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(&apArg1->m20, apArg2);
    if (apArg1->AddedDataA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(apArg1);
        apArg1->AddedDataA_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->AddedDataA_iSize);
    BSTArrayHeapAllocator_dtor(apArg1);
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
}   // namespace ns_OverrideData_scalar_deleting_dtor

// @f4 0x140388f60
namespace ns_QueuedPromoteLocationReferencesTask_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void QueuedPromoteReferencesTask_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* QueuedPromoteLocationReferencesTask_scalar_deleting_dtor(void* object, uint32_t flags)
{
    QueuedPromoteReferencesTask_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_QueuedPromoteLocationReferencesTask_scalar_deleting_dtor

// @f4 0x140388fd0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_LocationCleared_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_LocationCleared_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_LocationCleared_Event_BSTArrayHeapAllocator_Add

// @f4 0x140389030  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_LocationLinked_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_LocationLinked_Event_BSTArrayHeapAllocator_Add(BSTEventSinkLocationLinked_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkLocationLinked_EventPtrArray::BSTArray_BSTEventSink_LocationLinked_Event_BSTArrayHeapAllocator_Add(BSTEventSinkLocationLinked_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkLocationLinked_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkLocationLinked_Event**>(data)[index]) BSTEventSinkLocationLinked_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_LocationLinked_Event_BSTArrayHeapAllocator_Add

// @f4 0x140389090  bscore/BSTArray.inl:602
namespace ns_BSTArray_BGSLocation_BSScrapArrayAllocator_Add {
// Element type of the array; only its pointer is ever stored.
struct ArrayItem;

// Allocator that keeps its items in the scrap heap's block.
class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;
    ArrayItem** buffer;
    uint32_t capacity;
};

// A BSTArray of ArrayItem pointers on the scrap allocator.
struct PointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends the pointer, growing the block when needed; returns its index.
uint32_t BSTArray_BGSLocation_BSScrapArrayAllocator_Add(PointerArray* array, ArrayItem* const& amValue)
{
    uint32_t available = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(amValue));
    new (array->allocator.buffer + index) ArrayItem*(amValue);
    return index;
}
}   // namespace ns_BSTArray_BGSLocation_BSScrapArrayAllocator_Add

// @f4 0x1403890f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_Add_BGSLocation {
// BSTTuple<uint,uint>
struct BSTTupleUintUint {
    BSTTupleUintUint(const BSTTupleUintUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<uint,uint>, BSTArrayHeapAllocator>
struct BSTTupleUintUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleUintUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleUintUintArray::Add(const BSTTupleUintUint& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleUintUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleUintUint*>(data)[index]) BSTTupleUintUint(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_Add_BGSLocation

// @f4 0x140389160  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BGSLocationRefType {
// BSTTuple<BGSLocationRefType*,uint>
struct BSTTupleBGSLocationRefTypeUint {
    BSTTupleBGSLocationRefTypeUint(const BSTTupleBGSLocationRefTypeUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<BGSLocationRefType*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSLocationRefTypeUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleBGSLocationRefTypeUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSLocationRefTypeUintArray::Add(const BSTTupleBGSLocationRefTypeUint& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSLocationRefTypeUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSLocationRefTypeUint*>(data)[index]) BSTTupleBGSLocationRefTypeUint(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BGSLocationRefType

// @f4 0x1403891c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSLocation_KEYWORD_DATA_BSTArrayHeapAllocator_Add {
// One element of the array: two words.  src: reasoned name
struct KEYWORD_DATA
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_BGSLocation_KEYWORD_DATA_BSTArrayHeapAllocator_Add(PairEntryArray* array, const KEYWORD_DATA& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(aValue));
    if (index != uint32_t(-1))
        ::new (static_cast<KEYWORD_DATA*>(array->data) + index) KEYWORD_DATA(aValue);
    return index;
}
}   // namespace ns_BSTArray_BGSLocation_KEYWORD_DATA_BSTArrayHeapAllocator_Add

// @f4 0x140389230  bscore/BSTArray.inl:584
namespace ns_BSTArray_SpecialRefData_BSTArrayHeapAllocator_Add {
// SpecialRefData
struct SpecialRefData {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};

// BSTArray<SpecialRefData, BSTArrayHeapAllocator>
struct SpecialRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const SpecialRefData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t SpecialRefDataArray::Add(const SpecialRefData& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(SpecialRefData));
    if (index != (uint32_t)-1) {
        new (&static_cast<SpecialRefData*>(data)[index]) SpecialRefData(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_SpecialRefData_BSTArrayHeapAllocator_Add

// @f4 0x1403892b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_UniqueNPCData_BSTArrayHeapAllocator_Add {
// UniqueNPCData
struct UniqueNPCData {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};

// BSTArray<UniqueNPCData, BSTArrayHeapAllocator>
struct UniqueNPCDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const UniqueNPCData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t UniqueNPCDataArray::Add(const UniqueNPCData& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(UniqueNPCData));
    if (index != (uint32_t)-1) {
        new (&static_cast<UniqueNPCData*>(data)[index]) UniqueNPCData(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_UniqueNPCData_BSTArrayHeapAllocator_Add

// @f4 0x140389340  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_LocationCleared {
struct BSTEventSinkLocationCleared_Event;  // BSTEventSink<LocationCleared::Event>

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationCleared_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLocationCleared_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLocationCleared_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_LocationCleared

// @f4 0x140389380  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_LocationLinked {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLocationLinked_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLocationLinked_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_LocationLinked

// @f4 0x1403893c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSLocation_BSScrapArrayAllocator_AddUninitialized {
struct BGSLocation;  // BGSLocation
class ScrapHeap;

// BSTArray<BGSLocation*, BSScrapArrayAllocator>
struct BGSLocationPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSLocationPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSLocation*));
}
}   // namespace ns_BSTArray_BGSLocation_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140389400  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSLocation {
struct BSTTupleUintUint;  // BSTTuple<uint,uint>

// BSTArray<BSTTuple<uint,uint>, BSTArrayHeapAllocator>
struct BSTTupleUintUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<uint,uint>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSLocation

// @f4 0x140389440  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSLocationRefType {
struct BSTTupleBGSLocationRefTypeUint;  // BSTTuple<BGSLocationRefType*,uint>

// BSTArray<BSTTuple<BGSLocationRefType*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSLocationRefTypeUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBGSLocationRefTypeUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BGSLocationRefType*,uint>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSLocationRefType

// @f4 0x140389480  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSLocation_KEYWORD_DATA_BSTArrayHeapAllocator_AddUninitialized {
struct BGSLocation_KEYWORD_DATA;  // BGSLocation::KEYWORD_DATA

// BSTArray<BGSLocation::KEYWORD_DATA, BSTArrayHeapAllocator>
struct BGSLocation_KEYWORD_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSLocation_KEYWORD_DATAArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSLocation::KEYWORD_DATA) */);
}
}   // namespace ns_BSTArray_BGSLocation_KEYWORD_DATA_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1403894c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_SpecialRefData_BSTArrayHeapAllocator_AddUninitialized {
struct SpecialRefData;  // SpecialRefData

// BSTArray<SpecialRefData, BSTArrayHeapAllocator>
struct SpecialRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SpecialRefDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(SpecialRefData) */);
}
}   // namespace ns_BSTArray_SpecialRefData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140389500  bscore/BSTArray.inl:731
namespace ns_BSTArray_UniqueNPCData_BSTArrayHeapAllocator_AddUninitialized {
struct UniqueNPCData;  // UniqueNPCData

// BSTArray<UniqueNPCData, BSTArrayHeapAllocator>
struct UniqueNPCDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UniqueNPCDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(UniqueNPCData) */);
}
}   // namespace ns_BSTArray_UniqueNPCData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140389540  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTArray_BSTTuple {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, BSTArray<BSTTuple<uint,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BSTArray<BSTTuple<uint,uint>,BSTArrayHeapAllocator>*>>
struct UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BSTArray_BSTTuple(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BSTArray_BSTTuple(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTArray_BSTTuple

// @f4 0x140389590  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_EnableParentData {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 24-byte element stride.
void* Allocate24ByteEntries(void*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, static_cast<size_t>(auiCount) * 24, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_EnableParentData

// @f4 0x1403895e0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_SpecialRefMetaData {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 24-byte element stride.
void* Allocate24ByteEntries(void*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, static_cast<size_t>(auiCount) * 24, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_SpecialRefMetaData

// @f4 0x140389630  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSLocation {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSLocation(void*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(auiCount) * 16, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSLocation

// @f4 0x140389740  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_LocationCleared_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkLocationCleared_Event;  // BSTEventSink<LocationCleared::Event>

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationCleared_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLocationCleared_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_LocationCleared_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140389770  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_LocationLinked_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLocationLinked_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_LocationLinked_Event_BSTArrayHeapAllocator_Clear

// @f4 0x1403897a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_Clear {
struct BSTTupleUintUint;  // BSTTuple<uint,uint>

// BSTArray<BSTTuple<uint,uint>, BSTArrayHeapAllocator>
struct BSTTupleUintUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleUintUintArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_Clear

// @f4 0x1403897d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BGSLocationRefType {
struct BSTTupleBGSLocationRefTypeUint;  // BSTTuple<BGSLocationRefType*,uint>

// BSTArray<BSTTuple<BGSLocationRefType*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSLocationRefTypeUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBGSLocationRefTypeUintArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSLocationRefType

// @f4 0x140389800  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSLocation_KEYWORD_DATA_BSTArrayHeapAllocator_Clear {
struct BGSLocation_KEYWORD_DATA;  // BGSLocation::KEYWORD_DATA

// BSTArray<BGSLocation::KEYWORD_DATA, BSTArrayHeapAllocator>
struct BGSLocation_KEYWORD_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSLocation_KEYWORD_DATAArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSLocation_KEYWORD_DATA_BSTArrayHeapAllocator_Clear

// @f4 0x140389830  bscore/BSTArray.inl:1188
namespace ns_BSTArray_SpecialRefData_BSTArrayHeapAllocator_Clear {
struct SpecialRefData;  // SpecialRefData

// BSTArray<SpecialRefData, BSTArrayHeapAllocator>
struct SpecialRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void SpecialRefDataArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_SpecialRefData_BSTArrayHeapAllocator_Clear

// @f4 0x140389860  bscore/BSTArray.inl:1188
namespace ns_BSTArray_UniqueNPCData_BSTArrayHeapAllocator_Clear {
struct UniqueNPCData;  // UniqueNPCData

// BSTArray<UniqueNPCData, BSTArrayHeapAllocator>
struct UniqueNPCDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UniqueNPCDataArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_UniqueNPCData_BSTArrayHeapAllocator_Clear

// @f4 0x140389910  bscore/BSTArray.inl:1313
namespace ns_BSTArray_UnloadedRefData_BSTArrayHeapAllocator_ConstructDefaultItems {
struct BSTArray_UnloadedRefData_BSTArrayHeapAllocator_ConstructDefaultItems_Struct {
    uint64_t unk00;
};

struct BSTArray_UnloadedRefData_BSTArrayHeapAllocator_ConstructDefaultItems_Element {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" void BSTArray_UnloadedRefData_BSTArrayHeapAllocator_ConstructDefaultItems(BSTArray_UnloadedRefData_BSTArrayHeapAllocator_ConstructDefaultItems_Struct* self, uint32_t aiStartIndex, uint32_t aiCount)
{
    BSTArray_UnloadedRefData_BSTArrayHeapAllocator_ConstructDefaultItems_Element* elem = reinterpret_cast<BSTArray_UnloadedRefData_BSTArrayHeapAllocator_ConstructDefaultItems_Element*>(
        self->unk00 + static_cast<uint64_t>(aiStartIndex) * 0xC);
    if (aiCount != 0) {
        uint64_t n = aiCount;
        uint64_t zero = 0;
        do {
            if (elem != nullptr) {
                elem->unk00 = zero;
                elem->unk08 = 0x7FFF7FFF;
            }
            elem = reinterpret_cast<BSTArray_UnloadedRefData_BSTArrayHeapAllocator_ConstructDefaultItems_Element*>(reinterpret_cast<uint8_t*>(elem) + 0xC);
        } while (--n);
    }
}
}   // namespace ns_BSTArray_UnloadedRefData_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x140389950  bscore/BSTScatterTable.h:209
void BSTScatterTableKernel_ConstructEntry_BSTArray_BSTTuple(void *destination, void *value, const uint32_t *first,
                   const void *const *second) {
  if (destination) {
    char *bytes = static_cast<char *>(destination);
    *reinterpret_cast<uint32_t *>(destination) = *first;
    const void *secondValue = *second;
    *reinterpret_cast<void **>(bytes + 0x10) = value;
    *reinterpret_cast<const void **>(bytes + 8) = secondValue;
  }
}

// @f4 0x140389970  bscore/BSTScatterTable.h:209
// The second part of the record: a word and a flag.
struct BSTScatterTableKernel_ConstructEntry_EnableParentData_Info
{
    BSTScatterTableKernel_ConstructEntry_EnableParentData_Info(const BSTScatterTableKernel_ConstructEntry_EnableParentData_Info& o) : value(o.value), flag(o.flag) {}
    uint32_t value;
    bool     flag;
};

// Reasoned: a record built in place (the storage may be NULL).
struct BSTScatterTableKernel_ConstructEntry_EnableParentData_Record
{
    BSTScatterTableKernel_ConstructEntry_EnableParentData_Record(void* owner, const uint32_t& id, const BSTScatterTableKernel_ConstructEntry_EnableParentData_Info& info) throw()
        : id(id), info(info), owner(owner)
    {
    }

    uint32_t           id;     // 0x00
    BSTScatterTableKernel_ConstructEntry_EnableParentData_Info info;   // 0x04
    void*              owner;  // 0x10
};

// Constructs the record in place (the allocator's construct: the storage may be NULL).
void BSTScatterTableKernel_ConstructEntry_EnableParentData(BSTScatterTableKernel_ConstructEntry_EnableParentData_Record* record, void* owner, const uint32_t& id, const BSTScatterTableKernel_ConstructEntry_EnableParentData_Info& info)
{
    new (record) BSTScatterTableKernel_ConstructEntry_EnableParentData_Record(owner, id, info);
}

// @f4 0x140389990  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_SpecialRefMetaData {

struct Target
{
    uint32_t unknown000;
    SpecialRefMetaData unknown004;
    uint8_t unknown00c[0x4];
    uint64_t unknown010;
};

void BSTScatterTableKernel_ConstructEntry_SpecialRefMetaData(Target* apEntry, uint64_t apNext, const uint32_t* aKey, const SpecialRefMetaData* aValue)
{
    if (apEntry == nullptr)
        return;
    apEntry->unknown000 = *aKey;
    SpecialRefMetaData copy = *aValue;
    apEntry->unknown010 = apNext;
    apEntry->unknown004 = copy;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_SpecialRefMetaData

// @f4 0x1403899b0  bscore/BSTScatterTable.h:209
struct PairEntry
{
    uint32_t first;
    uint32_t second;
    uint64_t data;
};

void BSTScatterTableKernel_ConstructEntry_BSPointerHandle_TESObjectREFR(PairEntry* dest, uint64_t data, uint32_t* srcFirst, uint32_t* srcSecond)
{
    if (dest == 0)
        return;
    dest->first = *srcFirst;
    dest->second = *srcSecond;
    dest->data = data;
}

// @f4 0x1403899d0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSLocation_107_Create {
class BGSLocation;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BGSLocation* BGSLocation_ctor(void* storage);

BGSLocation* ConcreteFormFactory_BGSLocation_107_Create()
{
    const size_t locationSize = 0x140;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, locationSize, 0, false);
    return storage ? BGSLocation_ctor(storage) : 0;
}
}   // namespace ns_ConcreteFormFactory_BGSLocation_107_Create

// @f4 0x140389a20  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTArray_BSTTuple {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSTArray_BSTTuple(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTArray_BSTTuple

// @f4 0x140389a60  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_EnableParentData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_EnableParentData(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_EnableParentData

// @f4 0x140389aa0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_SpecialRefMetaData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_SpecialRefMetaData(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_SpecialRefMetaData

// @f4 0x140389ae0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint

// @f4 0x140389b60  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_LocationCleared {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_LocationCleared()
{
}
}   // namespace ns_BSTArray_DestructItems_LocationCleared

// @f4 0x140389b70  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_LocationLinked {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_LocationLinked()
{
}
}   // namespace ns_BSTArray_DestructItems_LocationLinked

// @f4 0x140389b80  bscore/BSTArray.inl:1452
void BSTArray_DestructItems_BGSLocation()
{
}

// @f4 0x140389b90  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BGSLocationRefType()
{
}

// @f4 0x140389ba0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BGSLocation_KEYWORD_DATA_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x140389bb0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_SpecialRefData_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x140389bc0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_UniqueNPCData_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x140389bd0  bscore/bsthashmap.h:361
void** BSTHashMapBase_End_BSTArray(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}

// @f4 0x140389c00  bscore/BSTScatterTable.h:1354
namespace ns_BSTScatterTableBase_EndImpl_BSTArray {
// A 24-byte table entry.  src: reasoned name
struct Entry {
    char unknown000[0x18];
};

// A table with a current index at +0x04 and its entries at +0x20.  src: reasoned name
struct Table {
    uint32_t unknown000;
    uint32_t index;
    char unknown008[0x18];
    Entry* entries;
};

// A pair of entry pointers.  src: reasoned name
struct Range {
    Entry* first;
    Entry* last;
};

// The current entry as a range, or an empty range when there are no entries.
Range* BSTScatterTableBase_EndImpl_BSTArray(const Table* table, Range* out)
{
    if (table->entries) {
        Entry* entry = &table->entries[table->index];
        out->first = entry;
        out->last = entry;
    } else {
        out->first = 0;
        out->last = 0;
    }
    return out;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_BSTArray

// @f4 0x140389c30  bscore/BSTScatterTable.h:1340
namespace ns_BSTScatterTableBase_EndImpl_SpecialRefMetaData {
// A 24-byte table entry.  src: reasoned name
struct Entry {
    char unknown000[0x18];
};

// A table with a current index at +0x04 and its entries at +0x20.  src: reasoned name
struct Table {
    uint32_t unknown000;
    uint32_t index;
    char unknown008[0x18];
    Entry* entries;
};

// A pair of entry pointers.  src: reasoned name
struct Range {
    Entry* first;
    Entry* last;
};

// The current entry as a range, or an empty range when there are no entries.
Range* BSTScatterTableBase_EndImpl_SpecialRefMetaData(const Table* table, Range* out)
{
    if (table->entries) {
        Entry* entry = &table->entries[table->index];
        out->first = entry;
        out->last = entry;
    } else {
        out->first = 0;
        out->last = 0;
    }
    return out;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_SpecialRefMetaData

// @f4 0x140389c60  shared/tesforms/world/BGSLocation.cpp:1070
namespace ns_QueuedPromoteLocationReferencesTask_Finish {
struct QueuedPromoteLocationReferencesTask;

struct QueuedPromoteLocationReferencesTask
{
	char pad00[0x78];
	unsigned __int64 pLocation;
};

void QueuedPromoteReferencesTask_Finish();
void BGSLocation_FinishLoadingLocation(unsigned __int64);

void QueuedPromoteLocationReferencesTask_Finish(QueuedPromoteLocationReferencesTask* apThis)
{
	QueuedPromoteReferencesTask_Finish();
	BGSLocation_FinishLoadingLocation(apThis->pLocation);
}
}   // namespace ns_QueuedPromoteLocationReferencesTask_Finish

// @f4 0x140389cf0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_BSTTuple_BGSLocation_2 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_BSTTuple_BGSLocation_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_BSTTuple_BGSLocation_2(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_BSTTuple_BGSLocation_2

// @f4 0x140389d50  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSLocation_3 {
struct TableEntry
{
    uint32_t key;
    void* value;
    TableEntry* next;
};

struct LookupTable
{
    uint32_t size;
    uint32_t capacity;
    uintptr_t unknown08;
    TableEntry* chainEnd;

    TableEntry* BSTScatterTableKernel_GetAt_BGSLocation_3(TableEntry* buckets, uint32_t hash, const uint32_t& key);
};

TableEntry* LookupTable::BSTScatterTableKernel_GetAt_BGSLocation_3(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    TableEntry* result = 0;
    if (apTable)
    {
        TableEntry* entry = apTable + (size_t(capacity - 1) & size_t(aHashValue));
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSLocation_3

// @f4 0x140389db0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSLocation_4 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSLocation_4(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSLocation_4(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSLocation_4

// @f4 0x140389e80  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSTArray_BSTTuple {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t m_next;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_BSTArray_BSTTuple(HashTable* table, const uint32_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *aKey)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *aValue = found->value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSTArray_BSTTuple

// @f4 0x140389f10  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_EnableParentData {
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation::EnableParentData, ...>, 8>::GetAtImpl  // src: PDB 1.10.155

struct ParentHandle {
  uint32_t iBits;
};

struct EnableParentData {
  ParentHandle hParent;
  bool bInverse;
};

struct ScatterEntry {
  uint32_t Key;              // 0x00
  EnableParentData Value;    // 0x04
  ScatterEntry* pNext;       // 0x10
};

struct ScatterTable {
  char gap0;                 // 0x00
  uint32_t uiSize;           // 0x04
  uint32_t uiFree;           // 0x08
  uint32_t uiLastFree;       // 0x0c
  ScatterEntry* pTerminator; // 0x10
  char gap18;                // 0x18
  ScatterEntry* pTable;      // 0x20
};

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_EnableParentData(ScatterTable* table, const uint32_t* aKey, EnableParentData* aValue)
{
  uint32_t hash;
  BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

  ScatterEntry* pTable = table->pTable;
  const ScatterEntry* found = nullptr;
  if (pTable != nullptr)
  {
    const ScatterEntry* entry = &pTable[hash & (table->uiSize - 1)];
    if (entry != nullptr && entry->pNext != nullptr)
    {
    checkEntry:
      if (entry->Key == *aKey)
        goto foundEntry;
      entry = entry->pNext;
      if (entry == nullptr)
        goto done;
      if (entry != table->pTerminator)
        goto checkEntry;
      goto done;
    foundEntry:
      found = entry;
    }
  }
done:
  const bool result = found != nullptr;
  if (result)
  {
    aValue->hParent.iBits = found->Value.hParent.iBits;
    aValue->bInverse = found->Value.bInverse;
  }
  return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_EnableParentData

// @f4 0x140389fb0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_SpecialRefMetaData {
extern void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t value, uint32_t seed);

struct LookupNode {
    uint32_t id;
    uint32_t value1;
    uint32_t value2;
    uint32_t pad0c;
    LookupNode* next;
};

struct LookupKey {
    uint32_t id;
};


struct LookupTable {
    uint32_t unk00;
    uint32_t count;
    uint64_t unk08;
    LookupNode* end;
    uint64_t unk18;
    LookupNode* nodes;
};

bool BSTScatterTableBase_GetAtImpl_SpecialRefMetaData(LookupTable* table, const LookupKey* aKey, SpecialRefMetaData* aValue) {
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey->id, 0);

    LookupNode* found = nullptr;
    LookupNode* nodes = table->nodes;
    if (nodes != nullptr) {
        uint32_t index = (table->count - 1) & hash;
        LookupNode* node = &nodes[index];
        if (node != nullptr && node->next != nullptr) {
            for (;;) {
                if (node->id == aKey->id) {
                    found = node;
                    break;
                }
                node = node->next;
                if (node == nullptr) {
                    break;
                }
                if (node != table->end) {
                    continue;
                }
                break;
            }
        }
    }

    bool bFound = (found != nullptr);
    if (bFound) {
        aValue->uiFlags = found->value1;
        aValue->uiLastSeenTime = found->value2;
    }
    return bFound;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_SpecialRefMetaData

// @f4 0x14038a050  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint_bool {
struct HashEntry {
    int key;
    uint8_t value;
    uint8_t unk_05[3];
    HashEntry* next;
};

struct HashTable {
    uint8_t unk_00[4];
    uint32_t bucketCount;
    uint8_t unk_08[8];
    HashEntry* end;
    uint8_t unk_18[8];
    HashEntry* buckets;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, int key, int seed);

// BSTScatterTableBase_GetAtImpl_uint_bool: finds the entry for a key in the bucket table and copies its byte value out.
bool BSTScatterTableBase_GetAtImpl_uint_bool(HashTable* table, const int* aKey, uint8_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* match = 0;
    if (table->buckets) {
        HashEntry* node = table->buckets + ((table->bucketCount - 1) & hash);
        if (node && node->next) {
            int key = *aKey;
            do {
                if (node->key == key) {
                    match = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool found = match != 0;
    if (found) {
        *aValue = match->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_bool

// @f4 0x14038a0e0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSPointerHandle {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_BSPointerHandle(const void* table, const uint32_t* aKey, uint32_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *aKey) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *aValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSPointerHandle

// @f4 0x14038a180  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSLocation_107_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSLocation factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSLocationFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x6b);
}
}   // namespace ns_ConcreteFormFactory_BGSLocation_107_GetFormID

// @f4 0x14038a190  shared/formcomponents/TESForm.h:215
class BGSLocationFactory
{
public:
    virtual ~BGSLocationFactory();
    virtual const char* ConcreteFormFactory_BGSLocation_107_GetFormName() const;

private:
    const char* formName;
};

const char* BGSLocationFactory::ConcreteFormFactory_BGSLocation_107_GetFormName() const
{
    return formName;
}

// @f4 0x14038a1a0  bscore/BSTArray.inl:865
namespace ns_BSTArray_GetIndex_BSTTuple {
typedef uint8_t Entry[16];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count10ByteEntriesFrom0To0(const Entry* const* start, const Entry* const* aWhere) {
    return aWhere[0] - start[0];
}
}   // namespace ns_BSTArray_GetIndex_BSTTuple

// @f4 0x14038a1b0  bscore/BSTArray.inl:865
namespace ns_BSTArray_SpecialRefData_BSTArrayHeapAllocator_GetIndex {
typedef uint8_t Entry[24];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count18ByteEntriesFrom0To0(const Entry* const* start, const Entry* const* aWhere) {
    return aWhere[0] - start[0];
}
}   // namespace ns_BSTArray_SpecialRefData_BSTArrayHeapAllocator_GetIndex

// @f4 0x14038a1e0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTArray_BSTTuple {
// BSTScatterTableEntry<uint, BSTArray<BSTTuple<uint,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTArray<BSTTuple<uint,uint>,BSTArrayHeapAllocator>*: the counts of a hash table.
struct UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* BSTScatterTableKernel_GetNewEntry_BSTArray_BSTTuple(UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntryKernel::BSTScatterTableKernel_GetNewEntry_BSTArray_BSTTuple(UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* apTable)
{
    UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTArray_BSTTuple

// @f4 0x14038a240  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_EnableParentData {


HashEntry* BSTScatterTableKernel_GetNewEntry_EnableParentData(HashTable* table, HashEntry* apTable)
{
    HashEntry* freeEntry = nullptr;
    const uint32_t freeCount = table->freeCount;
    if (freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &apTable[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        }
        while (freeEntry == nullptr);
        table->freeCount = freeCount - 1;
    }
    return freeEntry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_EnableParentData

// @f4 0x14038a2a0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_SpecialRefMetaData {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_SpecialRefMetaData(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_SpecialRefMetaData(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_SpecialRefMetaData

// @f4 0x14038a300  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint

// @f4 0x14038a350  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSLocation_107_71_7_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSLocation factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSLocationFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSLocation_107_71_7_GetObjectCategory

// @f4 0x14038a360  shared/formcomponents/TESForm.h:233
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSLocation_107_71_7_GetObjectName(UnkObject* self) {
    return self->unk08;
}

// @f4 0x14038a370  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSLocation_107_71_7_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSLocation factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_BGSLocation_107_71_7_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(71);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSLocation_107_71_7_GetObjectType

// @f4 0x14038a380  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BSTArray_BSTTuple {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_BSTArray_BSTTuple(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSTArray_BSTTuple

// @f4 0x14038a3a0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_SpecialRefMetaData {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_SpecialRefMetaData(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_SpecialRefMetaData

// @f4 0x14038a3c0  shared/misc/BGSDynamicPersistenceManager.h:48
struct QueuedPromoteReferencesTask {
    uint64_t unk00;
    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t RefDataArray_pBuffer;
    uint64_t unk48;
    uint64_t unk50;
    uint8_t unk58;
    void* GetPromotedRefsArray();
};

void* QueuedPromoteReferencesTask::GetPromotedRefsArray() {
    return &unk58;
}

// @f4 0x14038a3d0  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSTArray_BSTTuple_BGSLocation(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x14038a3f0  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSTArray_BSTTuple_BGSLocation_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x14038a410  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSLocation(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x14038a430  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSLocation_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x14038a450  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSLocation_3(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x14038a470  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSLocation_4(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x14038a490  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSLocation_5(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}

// @f4 0x14038a4b0  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSLocation_6(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}

// @f4 0x14038a4d0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSTArray(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x14038a4e0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_EnableParentData(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x14038a4f0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_SpecialRefMetaData(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x14038a500  bscore/BSTScatterTable.h:213
class DecrementAndMask {
public:
    uint32_t BSTScatterTableKernel_HashToIndex_BGSLocation(uint32_t mask) const;

    uint32_t value;
    uint32_t count;
};

uint32_t DecrementAndMask::BSTScatterTableKernel_HashToIndex_BGSLocation(uint32_t mask) const
{
    return (count - 1) & mask;
}

// @f4 0x14038a510  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_BSTArray_BSTTuple {
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_BSTArray_BSTTuple(ArrayObject* obj, void** apTable)
{
    if (!apTable)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)apTable + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BSTArray_BSTTuple

// @f4 0x14038a530  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_EnableParentData {
// BSTScatterTableKernel_InitializeTable_EnableParentData: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_EnableParentData(Entry* a_entries);
};

void Table::BSTScatterTableKernel_InitializeTable_EnableParentData(Entry* apTable)
{
    if (apTable) {
        for (uint32_t n = count; n; --n, ++apTable) {
            apTable->value = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_EnableParentData

// @f4 0x14038a550  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_SpecialRefMetaData {
// BSTScatterTableKernel_InitializeTable_SpecialRefMetaData: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_SpecialRefMetaData(Entry* a_entries);
};

void Table::BSTScatterTableKernel_InitializeTable_SpecialRefMetaData(Entry* apTable)
{
    if (apTable) {
        for (uint32_t n = count; n; --n, ++apTable) {
            apTable->value = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_SpecialRefMetaData

// @f4 0x14038a570  bscore/BSTScatterTable.h:701
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}

// @f4 0x14038a590  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_LocationCleared {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems_LocationCleared(CharPtrArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(char*));
}
}   // namespace ns_BSTArray_MoveItems_LocationCleared

// @f4 0x14038a5c0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_LocationLinked {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkLocationLinked_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkLocationLinked_Event*));
}
}   // namespace ns_BSTArray_MoveItems_LocationLinked

// @f4 0x14038a5f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BGSLocation {
struct BSTTupleUintUint;  // BSTTuple<uint,uint>

// BSTArray<BSTTuple<uint,uint>, BSTArrayHeapAllocator>
struct BSTTupleUintUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleUintUintArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(BSTTuple<uint,uint>) */);
}
}   // namespace ns_BSTArray_MoveItems_BGSLocation

// @f4 0x14038a620  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BGSLocationRefType {
struct BSTTupleBGSLocationRefTypeUint;  // BSTTuple<BGSLocationRefType*,uint>

// BSTArray<BSTTuple<BGSLocationRefType*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSLocationRefTypeUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleBGSLocationRefTypeUintArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(BSTTuple<BGSLocationRefType*,uint>) */);
}
}   // namespace ns_BSTArray_MoveItems_BGSLocationRefType

// @f4 0x14038a650  bscore/BSTArray.inl:1478
namespace ns_BSTArray_SpecialRefData_BSTArrayHeapAllocator_MoveItems {
struct SpecialRefData;  // SpecialRefData

// BSTArray<SpecialRefData, BSTArrayHeapAllocator>
struct SpecialRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void SpecialRefDataArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 24  /* sizeof(SpecialRefData) */);
}
}   // namespace ns_BSTArray_SpecialRefData_BSTArrayHeapAllocator_MoveItems

// @f4 0x14038a680  bscore/BSTArray.inl:1478
namespace ns_BSTArray_UniqueNPCData_BSTArrayHeapAllocator_MoveItems {
struct UniqueNPCData;  // UniqueNPCData

// BSTArray<UniqueNPCData, BSTArrayHeapAllocator>
struct UniqueNPCDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void UniqueNPCDataArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 24  /* sizeof(UniqueNPCData) */);
}
}   // namespace ns_BSTArray_UniqueNPCData_BSTArrayHeapAllocator_MoveItems

// @f4 0x14038a6b0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTArray_BSTTuple {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTArray_BSTTuple()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTArray_BSTTuple

// @f4 0x14038a6c0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_EnableParentData()
{
}

// @f4 0x14038a6d0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_SpecialRefMetaData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_SpecialRefMetaData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_SpecialRefMetaData

// @f4 0x14038a6e0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint

// @f4 0x14038a6f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_LocationCleared_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_LocationCleared_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_LocationCleared_Event_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_LocationCleared_Event_Notify

// @f4 0x14038a9f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_LocationLinked_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_LocationLinked_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_LocationLinked_Event_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_LocationLinked_Event_Notify

// @f4 0x14038ad70  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_BGSStoryEventManager_QInstance {
struct LS { volatile long v; };
extern LS BSTSingletonImplicit_BGSStoryEventManager_QInstance_initBarrier;
extern "C" {
    extern int BSTSingletonImplicit_BGSStoryEventManager_QInstance_local_static_guard;
    extern char BSTSingletonImplicit_BGSStoryEventManager_QInstance_instance;
    extern char atexit_BSTSingletonImplicit_instance_BGSStoryEventManager;
    void BGSStoryEventManager_ctor(void*);
    void atexit_atonexit(void*);
    __declspec(dllimport) void __stdcall Sleep(uint32_t);
}

class Factory {
public:
    void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
};

void* Factory::BSTSingletonImplicit_BGSStoryEventManager_QInstance()
{
    long state = BSTSingletonImplicit_BGSStoryEventManager_QInstance_initBarrier.v;
    if (state != 2) {
        long old = _InterlockedCompareExchange(&BSTSingletonImplicit_BGSStoryEventManager_QInstance_initBarrier.v, 1, 0);
        state = old;
        if (old == 1) {
            for (uint32_t i = 0; ; ) {
                if (i < 10000) { ++i; Sleep(0); }
                else Sleep(1);
                state = BSTSingletonImplicit_BGSStoryEventManager_QInstance_initBarrier.v;
                if (state != 1) break;
            }
        }
    }
    int flags = BSTSingletonImplicit_BGSStoryEventManager_QInstance_local_static_guard;
    void* obj = &BSTSingletonImplicit_BGSStoryEventManager_QInstance_instance;
    if (!(flags & 1)) {
        flags |= 1;
        BSTSingletonImplicit_BGSStoryEventManager_QInstance_local_static_guard = flags;
        BGSStoryEventManager_ctor(obj);
        atexit_atonexit(&atexit_BSTSingletonImplicit_instance_BGSStoryEventManager);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_BGSStoryEventManager_QInstance_initBarrier.v = 2;
    }
    return obj;
}
}   // namespace ns_BSTSingletonImplicit_BGSStoryEventManager_QInstance

// @f4 0x14038afd0  bscore/bstevent.h:131
namespace ns_BSTEventSource_LocationCleared_Event_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_LocationCleared_Event_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_LocationCleared_Event_RegisterSink

// @f4 0x14038b180  bscore/bstevent.h:131
namespace ns_BSTEventSource_LocationLinked_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_LocationLinked_Event_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_LocationLinked_Event_RegisterSink

// @f4 0x14038b330  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BSTArray_BSTTuple {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSTArray_BSTTuple_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BSTArray_BSTTuple(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSTArray_BSTTuple_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSTArray_BSTTuple
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14038b440  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_EnableParentData {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSLocation_EnableParentData_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_EnableParentData(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BGSLocation_EnableParentData_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_EnableParentData
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14038b550  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_SpecialRefMetaData {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_SpecialRefMetaData_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_SpecialRefMetaData(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_SpecialRefMetaData_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_SpecialRefMetaData
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14038b660  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSLocation_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BGSLocation_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14038b790  bscore/BSTArray.inl:1040
namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_Remove {
void BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_Remove(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (aiHowMany == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, aiIndex, aiIndex + aiHowMany,
                                  array->elements.size - aiIndex - aiHowMany, 8);
        array->elements.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_Remove

// @f4 0x14038b7f0  bscore/BSTArray.inl:1040
void BSTArray_Remove_BGSLocationRefType(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}

// @f4 0x14038b850  bscore/BSTArray.inl:1040
void BSTArray_SpecialRefData_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 24);
        array->elements.size -= count;
    }
}

// @f4 0x14038b8b0  bscore/BSTArray.inl:1040
void BSTArray_UniqueNPCData_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 24);
        array->elements.size -= count;
    }
}

// @f4 0x14038b910  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BSTArray_BSTTuple {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_BSTTuple(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_BSTArray_BSTTuple(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_BSTTuple(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSTArray_BSTTuple

// @f4 0x14038b960  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_SpecialRefMetaData {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_SpecialRefMetaData(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_SpecialRefMetaData(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_SpecialRefMetaData(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_SpecialRefMetaData

// @f4 0x14038b9b0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BSPointerHandle {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_BSPointerHandle(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSPointerHandle

// @f4 0x14038ba00  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSTArray_BSTTuple {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_BSTTuple(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSTArray_BSTTuple(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_BSTTuple(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSTArray_BSTTuple

// @f4 0x14038ba20  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_SpecialRefMetaData {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_SpecialRefMetaData(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_SpecialRefMetaData(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_SpecialRefMetaData(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_SpecialRefMetaData

// @f4 0x14038ba40  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSPointerHandle_BGSLocation {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSPointerHandle_BGSLocation(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSPointerHandle_BGSLocation

// @f4 0x14038ba60  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_BGSLocationRefType {
class BGSLocationRefType;

// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x14038ba60
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTTuple<BGSLocationRefType*, uint32_t> > BSTArray<BSTTuple<BGSLocationRefType*, uint32_t>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTTuple<BGSLocationRefType*, uint32_t> >);
}   // namespace ns_BSTArray_RemoveAt_BGSLocationRefType

// @f4 0x14038bb00  bscore/BSTArray.inl:1076
namespace ns_BSTArray_SpecialRefData_BSTArrayHeapAllocator_RemoveAt {
struct VoltIter {
    __int64 volatile ptr; // +0x0
};

struct Iter {
    ColorValue* ptr; // +0x0
    Iter(ColorValue* p) : ptr(p) {}
};

class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Iter BSTArray_SpecialRefData_BSTArrayHeapAllocator_RemoveAt(const VoltIter& it);
};

Iter NodeArray::BSTArray_SpecialRefData_BSTArrayHeapAllocator_RemoveAt(const VoltIter& aWhere)
{
    uint32_t index = (uint32_t)(((__int64)aWhere.ptr - (__int64)data) / (__int64)sizeof(ColorValue));
    if (size == 1) {
        if (data) size = 0;
    } else {
        MoveItems(data, index, index + 1, size - index - 1, sizeof(ColorValue));
        --size;
    }
    return Iter(size == 0 ? 0 : (ColorValue*)data + index);
}
}   // namespace ns_BSTArray_SpecialRefData_BSTArrayHeapAllocator_RemoveAt

// @f4 0x14038bbc0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_LocationCleared {
struct BSTEventSinkLocationCleared_Event;  // BSTEventSink<LocationCleared::Event>

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationCleared_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_LocationCleared(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkLocationCleared_EventPtrArray::BSTArray_RemoveFast_LocationCleared(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkLocationCleared_Event*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_LocationCleared

// @f4 0x14038bc20  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_LocationLinked {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_LocationLinked(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkLocationLinked_EventPtrArray::BSTArray_RemoveFast_LocationLinked(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkLocationLinked_Event*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_LocationLinked

// @f4 0x14038bc80  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BSTTuple_BGSLocationRefType_BSTArrayIterator {
class BGSLocationRefType;
template<class A, class B> struct BSTTuple { A first; B second; };
typedef BSTTuple<BGSLocationRefType*, unsigned> LocationEntry;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<LocationEntry, BSTArrayHeapAllocator> LocationEntryArray;
typedef BSTArrayIterator<LocationEntry> LocationEntryIterator;

template<>
// src: PC_PDB_2019 0x14038bc80
LocationEntryIterator LocationEntryArray::RemoveFast(LocationEntryIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(LocationEntry));
    --size;
    return LocationEntryIterator(*this, index);
}
}   // namespace ns_BSTArray_RemoveFast_BSTTuple_BGSLocationRefType_BSTArrayIterator

// @f4 0x14038bd10  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTTuple_BGSLocationRefType_uint {
struct BSTTupleBGSLocationRefTypeUint;  // BSTTuple<BGSLocationRefType*,uint>

// BSTArray<BSTTuple<BGSLocationRefType*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSLocationRefTypeUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_BGSLocationRefType(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTTupleBGSLocationRefTypeUintArray::BSTArray_RemoveFast_BGSLocationRefType(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, 16  /* sizeof(BSTTuple<BGSLocationRefType*,uint>) */);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTTuple_BGSLocationRefType_uint

// @f4 0x14038bd70  bscore/BSTArray.inl:1121
namespace ns_BSTArray_SpecialRefData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
// A 0x18-byte element.
struct Item
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// An iterator over the array: a pointer to the current item, NULL at the end.
struct Iterator
{
    Iterator(Item* item) : item(item) {}

    Item* item;
};

struct Array : BSTArrayHeapAllocator, BSTArrayBase
{
    Iterator BSTArray_SpecialRefData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(const Iterator& position);
};

// Removes the item by moving the last item into its place; returns an iterator to that place, or the end when the array is now empty.
Iterator Array::BSTArray_SpecialRefData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(const Iterator& aWhere)
{
    Item* items = static_cast<Item*>(data);
    uint32_t index = static_cast<uint32_t>(aWhere.item - items);
    uint32_t after = size - index - 1;
    uint32_t count = after < 1 ? after : 1;
    MoveItems(items, index, size - count, count, sizeof(Item));
    if (--size == 0)
    {
        return Iterator(NULL);
    }
    return Iterator(static_cast<Item*>(data) + index);
}
}   // namespace ns_BSTArray_SpecialRefData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x14038be20  bscore/BSTArray.inl:1146
namespace ns_BSTArray_SpecialRefData_BSTArrayHeapAllocator_RemoveFast_uint {
struct SpecialRefData;  // SpecialRefData

// BSTArray<SpecialRefData, BSTArrayHeapAllocator>
struct SpecialRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_SpecialRefData_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void SpecialRefDataArray::BSTArray_SpecialRefData_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, 24  /* sizeof(SpecialRefData) */);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_SpecialRefData_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x14038be80  bscore/BSTArray.inl:1146
namespace ns_BSTArray_UniqueNPCData_BSTArrayHeapAllocator_RemoveFast {
struct UniqueNPCData;  // UniqueNPCData

// BSTArray<UniqueNPCData, BSTArrayHeapAllocator>
struct UniqueNPCDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_UniqueNPCData_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void UniqueNPCDataArray::BSTArray_UniqueNPCData_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, 24  /* sizeof(UniqueNPCData) */);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_UniqueNPCData_BSTArrayHeapAllocator_RemoveFast

// @f4 0x14038bee0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BSTArray_BSTTuple {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_BSTTuple(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_BSTArray_BSTTuple(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_BSTTuple(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSTArray_BSTTuple

// @f4 0x14038bf30  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_SpecialRefMetaData {
struct ScatterTable
{
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    ScatterEntry* endOfChain;
    void* allocator;
    ScatterEntry* entries;

    bool BSTScatterTableBase_RemoveImpl_SpecialRefMetaData(const uint32_t& formId);
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t formId, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_SpecialRefMetaData(ScatterTable* table, ScatterEntry* entries,
                   uint32_t hash, const uint32_t& formId, bool* removed);

bool ScatterTable::BSTScatterTableBase_RemoveImpl_SpecialRefMetaData(const uint32_t& aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);
    bool removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_SpecialRefMetaData(this, entries, hash, aKey, &removed);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_SpecialRefMetaData

// @f4 0x14038bf80  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_BSPointerHandle(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint

// @f4 0x14038bfd0  shared/tesforms/world/BGSLocation.cpp:1033
namespace ns_QueuedPromoteLocationReferencesTask_Run {
struct QueuedPromoteLocationReferencesTask;
struct Local8;
struct BGSLocation;

struct Member40_Object
{
	char data[0x38];
};

struct QueuedPromoteLocationReferencesTask
{
	char pad00[0x40];
	Member40_Object RefDataArray;
	BGSLocation* pLocation;
};

struct Local8
{
	QueuedPromoteLocationReferencesTask* p0;
};

struct Memberb8_Type2_78
{
	char data[0x8];
};

struct BGSLocation
{
	char pad00[0xb8];
	Memberb8_Type2_78 NewUnloadedRefsA;
};

extern __declspec(thread) unsigned int etMemContextS;
void BGSLocation_LoadPersistentRefChunk(BGSLocation*, void*);
void QueuedPromoteReferencesTask_Run(QueuedPromoteLocationReferencesTask*);
void BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_6abf1cb5(void*, void*);

void QueuedPromoteLocationReferencesTask_Run(QueuedPromoteLocationReferencesTask* apThis)
{
	Local8 kLocal8;
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x64;
	BGSLocation_LoadPersistentRefChunk(apThis->pLocation, &apThis->RefDataArray);
	QueuedPromoteReferencesTask_Run(apThis);
	kLocal8.p0 = apThis;
	BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_6abf1cb5(&apThis->pLocation->NewUnloadedRefsA, &kLocal8);
	etMemContextS = v0;
}
}   // namespace ns_QueuedPromoteLocationReferencesTask_Run

// @f4 0x14038c060  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BGSLocation {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BGSLocation(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BGSLocation(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_BGSLocation

// @f4 0x14038c0a0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SpecialRefData_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SpecialRefData_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SpecialRefData_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 24);
}
}   // namespace ns_BSTArray_SpecialRefData_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14038c0e0  bscore/BSTArray.inl:451
namespace ns_BSTArray_UniqueNPCData_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_UniqueNPCData_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_UniqueNPCData_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 24);
}
}   // namespace ns_BSTArray_UniqueNPCData_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14038c120  bscore/BSTArray.inl:451
namespace ns_BSTArray_UnloadedRefData_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_UnloadedRefData_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_UnloadedRefData_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 12);
}
}   // namespace ns_BSTArray_UnloadedRefData_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14038c1a0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTArray_BSTTuple_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSTArray_BSTTuple(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTArray_BSTTuple_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTArray_BSTTuple(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTArray_BSTTuple_BSTScatterTableHeapAllocator

// @f4 0x14038c2f0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSLocation_EnableParentData_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_EnableParentData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSLocation_EnableParentData_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_EnableParentData(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSLocation_EnableParentData_BSTScatterTableHeapAllocator

// @f4 0x14038c440  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_SpecialRefMetaData_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_SpecialRefMetaData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_SpecialRefMetaData_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_SpecialRefMetaData(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_SpecialRefMetaData_BSTScatterTableHeapAllocator

// @f4 0x14038c590  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSLocation_2 {
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BGSLocation_2(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSLocation_2

// @f4 0x14038c720  bscore/BSTScatterTable.h:1120
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
// src: PC_PDB_2019 0x14038c720

extern "C" void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t key, uint32_t seed);
extern "C" int BSTScatterTableKernel_SetAtIfNotPresent_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(void* self, void* table, uint32_t crc, const uint32_t& key, const uint32_t& value, void* functor);
extern "C" void BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy(void* self);

struct Table { uint8_t pad[0x20]; void* entries; };

bool SetAtIfNotPresent(Table* self, const uint32_t& aKey, const uint32_t& aValue)
{
    uint32_t crcRaw;
    BSCRC32_GenerateCRC_2(crcRaw, aKey, 0);
    uint32_t crc = crcRaw;
    NoOpFunctor functor;
    int result = BSTScatterTableKernel_SetAtIfNotPresent_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(self, self->entries, crc, aKey, aValue, &functor);
    while (result == 0) {
        BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy(self);
        result = BSTScatterTableKernel_SetAtIfNotPresent_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(self, self->entries, crc, aKey, aValue, &functor);
    }
    return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x14038c7c0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTArray_BSTTuple_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTArray_BSTTuple_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSTArray_BSTTuple(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BSTArray_BSTTuple_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTArray_BSTTuple_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BSTArray_BSTTuple(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTArray_BSTTuple_BSTScatterTableHeapAllocator

// @f4 0x14038c850  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSLocation_EnableParentData_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSLocation_EnableParentData_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_EnableParentData(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BGSLocation_EnableParentData_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSLocation_EnableParentData_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_EnableParentData(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSLocation_EnableParentData_BSTScatterTableHeapAllocator

// @f4 0x14038c8e0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_SpecialRefMetaData_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_SpecialRefMetaData_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_SpecialRefMetaData(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_SpecialRefMetaData_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_SpecialRefMetaData_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_SpecialRefMetaData(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_SpecialRefMetaData_BSTScatterTableHeapAllocator

// @f4 0x14038c970  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSLocation_2 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSLocation(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BGSLocation_2(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSLocation(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSLocation_2

// @f4 0x14038ca20  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BSTTuple {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize_BSTTuple(PointerArray* array, uint32_t aiNewSize)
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
}   // namespace ns_BSTArray_SetSize_BSTTuple

// @f4 0x14038cab0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BGSLocationRefType {
struct BSTTupleBGSLocationRefTypeUint;  // BSTTuple<BGSLocationRefType*,uint>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BGSLocationRefType*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSLocationRefTypeUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleBGSLocationRefTypeUintArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 16  /* sizeof(BSTTuple<BGSLocationRefType*,uint>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 16  /* sizeof(BSTTuple<BGSLocationRefType*,uint>) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_SetSize_BGSLocationRefType

// @f4 0x14038cb40  bscore/BSTArray.inl:380
namespace ns_BSTArray_BGSLocation_KEYWORD_DATA_BSTArrayHeapAllocator_SetSize {
class BGSKeyword;

class BGSLocation {
public:
	// One keyword attached to a location and its value: 16 bytes, a keyword pointer then a float
	// (layout inferred from the element size and the default constructor this function inlines;
	// field names and the float type are not PDB facts).
	struct KEYWORD_DATA {
		KEYWORD_DATA() : pKeyword(NULL), fData(0.0f) {}

		BGSKeyword* pKeyword;
		float fData;
	};
};

// The heap allocator's grow functions (BSTArrayHeapAllocator::Allocate and ::Reallocate); the shared
// header does not declare them yet, so they are called as free functions taking the allocator.
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
	uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x14038cb40
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	bool SetSize(uint32_t aiNewSize);

private:
	// Default-constructs aiCount elements in place, starting at aiStartIndex.
	void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
	{
		T* pItem = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++pItem) {
			new (pItem) T();
		}
	}

	// Runs the destructor of aiCount elements, starting at aiStartIndex.
	void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
	{
		T* pItem = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++pItem) {
			pItem->~T();
		}
	}
};

typedef BSTArray<BGSLocation::KEYWORD_DATA, BSTArrayHeapAllocator> KeywordDataArray;

// Resizes the array to aiNewSize elements: growing allocates or reallocates the block and
// default-constructs the new elements, shrinking destroys the extra ones. Returns false
// only when the block could not grow.
// src: PC_PDB_2019 0x14038cb40
template <>
bool KeywordDataArray::SetSize(uint32_t aiNewSize)
{
	bool bResult = true;
	if (aiNewSize == 0) {
		if (data) {
			DestructItems(0, size);
			size = 0;
		}
	} else if (aiNewSize == size) {
		bResult = true;
	} else if (aiNewSize > capacity) {
		if (capacity == 0) {
			bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BGSLocation::KEYWORD_DATA));
		} else {
			bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BGSLocation::KEYWORD_DATA));
		}
		if (bResult) {
			ConstructDefaultItems(size, aiNewSize - size);
		}
	} else if (aiNewSize < size) {
		DestructItems(aiNewSize, size - aiNewSize);
	} else {
		ConstructDefaultItems(size, aiNewSize - size);
	}
	if (bResult) {
		size = aiNewSize;
	}
	return bResult;
}
}   // namespace ns_BSTArray_BGSLocation_KEYWORD_DATA_BSTArrayHeapAllocator_SetSize

// @f4 0x14038cc30  bscore/BSTArray.inl:380
namespace ns_BSTArray_UnloadedRefData_BSTArrayHeapAllocator_SetSize {
struct UnloadedRefData;  // UnloadedRefData
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<UnloadedRefData, BSTArrayHeapAllocator>
struct UnloadedRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_UnloadedRefData_BSTArrayHeapAllocator_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool UnloadedRefDataArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 12  /* sizeof(UnloadedRefData) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 12  /* sizeof(UnloadedRefData) */);
        }
        if (result) {
            BSTArray_UnloadedRefData_BSTArrayHeapAllocator_ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        BSTArray_UnloadedRefData_BSTArrayHeapAllocator_ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_UnloadedRefData_BSTArrayHeapAllocator_SetSize

// @f4 0x14038cd90  bscore/bstevent.h:166
namespace ns_BSTEventSource_LocationCleared_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_LocationCleared(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_LocationCleared_Event_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_LocationCleared(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_LocationCleared_Event_UnregisterSink

// @f4 0x14038cf30  bscore/bstevent.h:166
namespace ns_BSTEventSource_LocationLinked_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_LocationLinked(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_LocationLinked_Event_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_LocationLinked(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_LocationLinked_Event_UnregisterSink

// @f4 0x1429cad60  shared/tesforms/world/BGSLocation.cpp:62
namespace ns_init_BGSLocation_EnableParentMap {
void atexit_BGSLocation_EnableParentMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BGSLocation_EnableParentMap()
{
    atexit_atonexit(atexit_BGSLocation_EnableParentMap);
}
}   // namespace ns_init_BGSLocation_EnableParentMap

// @f4 0x1429cad70  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLocation();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLocation() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLocation);
}

// @f4 0x1429cada0  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSLocation {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSLocation()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSLocation

// @f4 0x1429cadb0  shared/tesforms/world/BGSLocation.cpp:65
namespace ns_init_BGSLocation_InitDisableMap {
void atexit_BGSLocation_InitDisableMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BGSLocation_InitDisableMap()
{
    atexit_atonexit(atexit_BGSLocation_InitDisableMap);
}
}   // namespace ns_init_BGSLocation_InitDisableMap

// @f4 0x1429cadc0  shared/tesforms/world/BGSLocation.cpp:67
namespace ns_init_BGSLocation_LocLinkMap {
void atexit_BGSLocation_LocLinkMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BGSLocation_LocLinkMap()
{
    atexit_atonexit(atexit_BGSLocation_LocLinkMap);
}
}   // namespace ns_init_BGSLocation_LocLinkMap

// @f4 0x1429cadd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLocation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLocation();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLocation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLocation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLocation

// @f4 0x1429cade0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLocation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLocation();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLocation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLocation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLocation

// @f4 0x1429cadf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLocation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLocation();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLocation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLocation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLocation

// @f4 0x1429cae00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLocation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLocation();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLocation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLocation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLocation

// @f4 0x1429cae10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLocation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLocation();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLocation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLocation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLocation

// @f4 0x1429cae20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLocation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLocation();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLocation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLocation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLocation

// @f4 0x1429cae30  shared/tesforms/world/BGSLocation.cpp:66
namespace ns_init_BGSLocation_MetaDataMap {
void atexit_BGSLocation_MetaDataMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BGSLocation_MetaDataMap()
{
    atexit_atonexit(atexit_BGSLocation_MetaDataMap);
}
}   // namespace ns_init_BGSLocation_MetaDataMap

// @f4 0x1429cae40  shared/tesforms/world/BGSLocation.cpp:68
namespace ns_init_BGSLocation_PluginLocData {
void atexit_BGSLocation_PluginLocData();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BGSLocation_PluginLocData()
{
    atexit_atonexit(atexit_BGSLocation_PluginLocData);
}
}   // namespace ns_init_BGSLocation_PluginLocData

// @f4 0x1429cae50  shared/tesforms/world/BGSLocation.cpp:79
namespace ns_init_BossLocRefTypeList {
extern unsigned char BossLocRefTypeList[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_BossLocRefTypeList();

void init_BossLocRefTypeList()
{
    BGSDefaultObject_ctor(BossLocRefTypeList, "BossLocRefTypeList_DO", 0x5e, "LocRefTypes that indicate actor is a boss.");
    atexit_atonexit(atexit_BossLocRefTypeList);
}
}   // namespace ns_init_BossLocRefTypeList

// @f4 0x1429cae90  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSLocation {
extern float DEG_1_BGSLocation;
extern float real_41700000;
extern float DEG_15_BGSLocation;

void init_DEG_15_BGSLocation()
{
	DEG_15_BGSLocation = real_41700000 * DEG_1_BGSLocation;
}
}   // namespace ns_init_DEG_15_BGSLocation

// @f4 0x1429caeb0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSLocation {
extern float DEG_TO_RAD_BGSLocation;
extern float DEG_1_BGSLocation;

void init_DEG_1_BGSLocation()
{
    DEG_1_BGSLocation = DEG_TO_RAD_BGSLocation;
}
}   // namespace ns_init_DEG_1_BGSLocation

// @f4 0x1429caed0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSLocation[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSLocation()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSLocation, 0);
}

// @f4 0x1429caee0  shared/tesforms/world/BGSLocation.cpp:81
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char MetaMapLock[];
void BSReadWriteLock_ctor(void*);

void init_MetaMapLock()
{
    BSReadWriteLock_ctor(MetaMapLock);
}

// @f4 0x1429caef0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSLocation {
extern float fHk2BSScaleSC_BGSLocation;
extern float fBS2HkScaleSC_BGSLocation;

void init_bhkConvert_fBS2HkScaleSC_BGSLocation()
{
    fBS2HkScaleSC_BGSLocation = 1.0f / fHk2BSScaleSC_BGSLocation;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSLocation

// @f4 0x1429caf10  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSLocation {
extern float DEG_15_BGSLocation;
extern float fMaxAngleToConsiderForwardC_BGSLocation;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSLocation()
{
    fMaxAngleToConsiderForwardC_BGSLocation = DEG_15_BGSLocation;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSLocation

// @f4 0x1429caf30  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSLocation {
extern float DEG_1_BGSLocation;
extern float fSmallAngleS_BGSLocation;

void init_Movement_Constants_fSmallAngleS_BGSLocation()
{
    fSmallAngleS_BGSLocation = DEG_1_BGSLocation;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSLocation

// @f4 0x1429caf50  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSLocation {
extern float DEG_1_BGSLocation;
extern float fSmallAngleSpeedS_BGSLocation;

void init_Movement_Constants_fSmallAngleSpeedS_BGSLocation()
{
    fSmallAngleSpeedS_BGSLocation = DEG_1_BGSLocation;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSLocation

// @f4 0x1429caf70  shared/tesforms/world/BGSLocation.cpp:77
namespace ns_init_sLocationFactory {
class TESForm_ctor_;
class BGSLocation;

void IFormFactory_RegisterFormFactory(uint8_t formType, void* factory) throw();
void atexit_sLocationFactory();
int atexit_atonexit(void (*function)());

class __declspec(novtable) FormFactoryBase_IFormFactory_RegisterFormFactory
{
public:
    virtual TESForm_ctor_* Create() = 0;
    FormFactoryBase_IFormFactory_RegisterFormFactory(uint8_t formType) throw()
    {
        IFormFactory_RegisterFormFactory(formType, this);
    }
};

template <class T, int TypeID, int ClassID, int Flags>
class ConcreteObjectFormFactory : public FormFactoryBase_IFormFactory_RegisterFormFactory
{
public:
    ConcreteObjectFormFactory() throw() : FormFactoryBase_IFormFactory_RegisterFormFactory(TypeID) {}
    virtual TESForm_ctor_* Create();
};

extern ConcreteObjectFormFactory<BGSLocation, 107, 71, 7> sLocationFactory;

void init_sLocationFactory()
{
    new (&sLocationFactory) ConcreteObjectFormFactory<BGSLocation, 107, 71, 7>();
    atexit_atonexit(atexit_sLocationFactory);
}
}   // namespace ns_init_sLocationFactory

// @f4 0x1429cafa0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSLocation {
extern "C" float fBS2HkScaleSC_BGSLocation;
extern "C" float vBS2HkScaleSC_BGSLocation;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSLocation;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSLocation;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSLocation()
{
    float v = fBS2HkScaleSC_BGSLocation;
    vBS2HkScaleSC_BGSLocation = v;
    vBS2HkScaleSC_m128_f32_1_BGSLocation = v;
    vBS2HkScaleSC_m128_f32_2_BGSLocation = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSLocation

// @f4 0x1429cafd0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSLocation {
extern "C" float fHk2BSScaleSC_BGSLocation;
extern "C" float vHk2BSScaleSC_BGSLocation;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSLocation;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSLocation;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSLocation()
{
    float v = fHk2BSScaleSC_BGSLocation;
    vHk2BSScaleSC_BGSLocation = v;
    vHk2BSScaleSC_m128_f32_1_BGSLocation = v;
    vHk2BSScaleSC_m128_f32_2_BGSLocation = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSLocation

// @f4 0x142b68240
namespace ns_atexit_BGSLocation_EnableParentMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSLocation_EnableParentMap_at_8;
void BSTScatterTableBase_dtor_EnableParentData(void *object);

void atexit_BGSLocation_EnableParentMap() { BSTScatterTableBase_dtor_EnableParentData(&BGSLocation_EnableParentMap_at_8); }
}   // namespace ns_atexit_BGSLocation_EnableParentMap

// @f4 0x142b68250
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142b682b0
namespace ns_atexit_BGSLocation_InitDisableMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSLocation_InitDisableMap_at_8;
void BSTScatterTableBase_dtor_uint_bool(void *object);

void atexit_BGSLocation_InitDisableMap() { BSTScatterTableBase_dtor_uint_bool(&BGSLocation_InitDisableMap_at_8); }
}   // namespace ns_atexit_BGSLocation_InitDisableMap

// @f4 0x142b682c0
namespace ns_atexit_BGSLocation_LocLinkMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSLocation_LocLinkMap_at_8;
void BSTScatterTableBase_dtor_BSTArray_BSTTuple(void *object);

void atexit_BGSLocation_LocLinkMap() { BSTScatterTableBase_dtor_BSTArray_BSTTuple(&BGSLocation_LocLinkMap_at_8); }
}   // namespace ns_atexit_BGSLocation_LocLinkMap

// @f4 0x142b682d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLocation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLocation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLocation

// @f4 0x142b682e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLocation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLocation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLocation

// @f4 0x142b682f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLocation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLocation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLocation

// @f4 0x142b68300
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLocation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLocation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLocation

// @f4 0x142b68310
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLocation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLocation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLocation

// @f4 0x142b68320
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLocation()
{
}

// @f4 0x142b68330
namespace ns_atexit_BGSLocation_MetaDataMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSLocation_MetaDataMap_at_8;
void BSTScatterTableBase_dtor_SpecialRefMetaData(void *object);

void atexit_BGSLocation_MetaDataMap() { BSTScatterTableBase_dtor_SpecialRefMetaData(&BGSLocation_MetaDataMap_at_8); }
}   // namespace ns_atexit_BGSLocation_MetaDataMap

// @f4 0x142b68340
namespace ns_atexit_BGSLocation_PluginLocData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSLocation_PluginLocData_at_8;
void BSTScatterTableBase_dtor_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(void *object);

void atexit_BGSLocation_PluginLocData() { BSTScatterTableBase_dtor_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(&BGSLocation_PluginLocData_at_8); }
}   // namespace ns_atexit_BGSLocation_PluginLocData

// @f4 0x142b68350
namespace ns_atexit_BossLocRefTypeList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BossLocRefTypeList;
void BGSDefaultObject_dtor(void *object);

void atexit_BossLocRefTypeList() { BGSDefaultObject_dtor(&BossLocRefTypeList); }
}   // namespace ns_atexit_BossLocRefTypeList

// @f4 0x142b68360
namespace ns_atexit_LocationCleared_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_LocationCleared(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_BGSLocation;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_BGSLocation;
extern ElementArray evtSource_pSinksA_pBuffer_BGSLocation;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_LocationCleared(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_LocationCleared_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_BGSLocation);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_BGSLocation);
    DestroyArray(&evtSource_pSinksA_pBuffer_BGSLocation);
}
}   // namespace ns_atexit_LocationCleared_anonymous_namespace_QEventSource_evtSource

// @f4 0x142b68450
namespace ns_atexit_LocationLinked_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_LocationLinked(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_BGSLocation_2;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_BGSLocation_2;
extern ElementArray evtSource_pSinksA_pBuffer_BGSLocation_2;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_LocationLinked(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_LocationLinked_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_BGSLocation_2);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_BGSLocation_2);
    DestroyArray(&evtSource_pSinksA_pBuffer_BGSLocation_2);
}
}   // namespace ns_atexit_LocationLinked_anonymous_namespace_QEventSource_evtSource

// @f4 0x142b68540
namespace ns_atexit_BSTSingletonImplicit_instance_BGSStoryEventManager {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSTSingletonImplicit_BGSStoryEventManager_QInstance_instance;
void BGSStoryEventManager_dtor(void *object);

void atexit_BSTSingletonImplicit_instance_BGSStoryEventManager() { BGSStoryEventManager_dtor(&BSTSingletonImplicit_BGSStoryEventManager_QInstance_instance); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BGSStoryEventManager
