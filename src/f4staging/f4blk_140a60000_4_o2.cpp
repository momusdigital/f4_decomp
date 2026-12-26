// src/f4staging/f4blk_140a60000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140a64330
namespace f4m_140a64330 {
// src: reasoned name. The fields this function touches.
struct Record_140a64330 {
    uint32_t id;  // 0
    float weight;  // 4
    uint8_t first;  // 8
    uint8_t second;  // 9
};

// src: reasoned name. Stores the four values and returns the record (a constructor, written out).
Record_140a64330* FUN_140a64330(Record_140a64330* record, uint32_t id, float weight, uint8_t first, uint8_t second)
{
    record->weight = weight;
    record->id = id;
    record->second = second;
    record->first = first;
    return record;
}
}   // namespace f4m_140a64330

// @f4 0x140a64380
namespace f4m_140a64380 {
struct Object;
struct ExperienceModelData;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
};

struct ExperienceModelData
{
    uint32_t m0; // +0x0
    uint32_t m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    float FinalExperiencePoints; // +0x10
    float CurrentLevelThreshhold; // +0x14
    float NextLevelThresshold; // +0x18
    float PointsInThisLevel; // +0x1c
    float InitialLevelProgress; // +0x20
    float FinalLevelProgress; // +0x24
};

float FUN_140664b30(int) throw();
void* FUN_140a64380(ExperienceModelData* apThis, Object* arData)
{
    apThis->m0 = arData->m0;
    apThis->m4 = arData->m4;
    apThis->m8 = arData->m8;
    (&apThis->mc)[0] = arData->mc;
    apThis->FinalExperiencePoints = (*(float*)&apThis->m8) + (*(float*)&apThis->m4);
    float result;
    result = FUN_140664b30(apThis->m0);
    apThis->CurrentLevelThreshhold = result;
    float result2 = FUN_140664b30((apThis->m0 + 1));
    float value5 = apThis->CurrentLevelThreshhold;
    apThis->NextLevelThresshold = result2;
    apThis->PointsInThisLevel = result2 - value5;
    apThis->InitialLevelProgress = (((*(float*)&apThis->m4) - value5) * (1.0f / (result2 - value5)));
    apThis->FinalLevelProgress = (1.0f / (result2 - value5)) * ((apThis->FinalExperiencePoints) - value5);
    return apThis;
}
}   // namespace f4m_140a64380

// @f4 0x140a644a0
namespace f4m_140a644a0 {
// src: reasoned name. The fields this function touches.
struct Record_140a644a0 {
    char unk0[0x4];
    float offset;  // 4
    char unk8[0xc];
    float base;  // 14
    char unk18[0x4];
    float scale;  // 1c
};

// src: reasoned name. Maps the value through the record's scale and offsets.
float FUN_140a644a0(const Record_140a644a0* record, float value)
{
    return value * record->scale + record->base - record->offset;
}
}   // namespace f4m_140a644a0

// @f4 0x140a644c0
namespace f4m_140a644c0 {
struct HUDNotificationEvent;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct HUDNotificationEvent
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x7];
    Object5* pQuest;
    void* pObjective;
    void* pMarkerData;
    uint8_t pad28[0x10];
    bool m38;
    uint8_t pad39[0x3];
    bool m3c;
};

struct Object2
{
    uint8_t pad0[0x28];
    unsigned char m28;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8();
};

struct Object4
{
    unsigned char m0;
};

struct Object5
{
    uint8_t pad0[0x50];
    int m50;
};

struct StackObj20
{
    Object4* m0;
    int m8;
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1438cc980[];
void FUN_140044040(void*, void*, int);
void FUN_140575430(void*, void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41d70(void*, void*);
void FUN_141b426a0(void*);
void** FUN_141b427f0(void*, void*);

void* FUN_140a644c0(HUDNotificationEvent* apThis, void* arMessageType, Object2* arQuest)
{
    StackObj20 tmp;
    FUN_141b41d70(apThis, arMessageType);
    FUN_141b426a0(&apThis->m8);
    int bSuppress = 0;
    apThis->pQuest = (Object5*)arQuest;
    apThis->pObjective = 0;
    apThis->pMarkerData = 0;
    (&apThis->m38)[0] = 0;
    apThis->m3c = 0;
    Object3* sub = (Object3*)&arQuest->m28;
    void* result3 = sub->vf8();
    tmp.m0 = 0;
    tmp.m8 = 0;
    FUN_140044040(&tmp, result3, 0);
    if (tmp.m0 == 0 || tmp.m0->m0 == 0)
    {
        bSuppress = 1;
    }
    *(char*)&apThis->m3c = (char)bSuppress;
    if ((char)bSuppress == 0)
    {
        FUN_140575430(&tmp, apThis->pQuest, apThis->pQuest->m50);
        FUN_141b427f0(&apThis->m8, (tmp.m0 != 0 ? (void*)(tmp.m0) : (void*)(DAT_142c4bb83)));
    }
    Object4* pTemp = tmp.m0;
    if (pTemp != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, pTemp, 0);
    }
    return apThis;
}
}   // namespace f4m_140a644c0

// @f4 0x140a64710
namespace f4m_140a64710 {

// HUD notification event and the quest objective it names. The layouts are copied from the type information of the
// game's development build: HUDNotificationEvent is 64 bytes, BGSQuestObjective 40, BSFixedString 8.
struct BSStringPoolEntry;

struct BSFixedString;
struct BSFixedStringCS;
void FUN_141b41d70(BSFixedString* string, const BSFixedString* source);
void FUN_141b426a0(BSFixedStringCS* string);
struct BSFixedString {
    BSStringPoolEntry* pData;  // 0x00
    BSFixedString() {}
    BSFixedString(const BSFixedString& r) { FUN_141b41d70(this, &r); }
};

struct BSFixedStringCS {
    BSStringPoolEntry* pData;  // 0x00
    BSFixedStringCS() { FUN_141b426a0(this); }
};

// A heap string: buffer, length and capacity.
struct BSStringT {
    char* pString;             // 0x00
    unsigned short sLen;       // 0x08
    unsigned short sMaxLen;    // 0x0a
};

class BGSLocalizedString {
public:
    BSStringPoolEntry* pData;  // 0x00
};

class TESQuestTarget;

class TESQuest {
public:
    unsigned char unknown_00[0x50];  // fields this constructor does not touch
    unsigned int uiCurrentInstanceID;  // 0x50
};

class BGSQuestObjective {
public:
    BGSLocalizedString strDisplayText;  // 0x00
    TESQuest* pOwnerQuest;              // 0x08
    TESQuestTarget** pTargetsA;         // 0x10
    unsigned int uiNumTargets;          // 0x18
    unsigned short usIndex;             // 0x1c
    bool bInitialized;                  // 0x1e
    char cState;                        // 0x1f
    unsigned int uiFlags;               // 0x20
};

struct XPChangeData {
    unsigned char bytes[16];
};

template <class T>
struct BSTOptional {
    T value;                 // 0x00
    bool hasValue;           // 0x10
    unsigned char pad[3];
    BSTOptional() : hasValue(false) {}
};

struct MapMarkerData;

class HUDNotificationEvent {
public:
    HUDNotificationEvent(const BSFixedString& arMessageType, BGSQuestObjective& arObjective);

    BSFixedString MessageType;           // 0x00
    BSFixedStringCS MessageTitle;        // 0x08
    TESQuest* pQuest;                    // 0x10
    BGSQuestObjective* pObjective;        // 0x18
    const MapMarkerData* pMarkerData;     // 0x20
    BSTOptional<XPChangeData> XPChange;   // 0x28
    bool SuppressNotification;            // 0x3c
};

char* FUN_1401b2e10(const BGSLocalizedString* localized);
void FUN_140044040(BSStringT* string, const char* source, int length);
void FUN_140575430(BSStringT* string, TESQuest* quest, unsigned int instanceID);
void FUN_14006e490(BSStringT* string, const char* format, ...);
void FUN_141b427f0(BSFixedStringCS* string, const char* text);
void FUN_141b0f450(void* manager, unsigned int* initFence);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

extern const char DAT_142c4bb83[];    // an empty string
extern const char DAT_142c7cb40[];    // "%s: %s"
extern const char DAT_142c7cb48[];    // "%s %s"
extern const char* DAT_14372fe00;     // the localized word of a completed objective
extern const char* DAT_14372fe18;     // the localized word of a failed objective
extern const char* DAT_14372fe48;     // the localized word "or"
extern BSStringPoolEntry* DAT_145a60be0;  // the message type of an added objective
extern BSStringPoolEntry* DAT_145a60be8;  // the message type of a completed objective
extern unsigned char DAT_1438cc980[];     // the memory manager
extern unsigned int DAT_1438cce00;        // its init state

// src: PC_PDB_2019 0x140a64710
HUDNotificationEvent::HUDNotificationEvent(const BSFixedString& arMessageType, BGSQuestObjective& arObjective)
    : MessageType(arMessageType), pQuest(arObjective.pOwnerQuest), pObjective(&arObjective), pMarkerData(nullptr), XPChange(), SuppressNotification(false)
{

    char* titleText = FUN_1401b2e10(&arObjective.strDisplayText);

    BSStringT tempTitleString;
    tempTitleString.pString = nullptr;
    tempTitleString.sLen = 0;
    tempTitleString.sMaxLen = 0;
    FUN_140044040(&tempTitleString, titleText, 0);

    char* title = tempTitleString.pString;
    this->SuppressNotification = title == nullptr || *title == '\0';

    if (!this->SuppressNotification)
    {
        FUN_140575430(&tempTitleString, this->pQuest, this->pQuest->uiCurrentInstanceID);

        BSStringT finalString;
        finalString.pString = nullptr;
        finalString.sLen = 0;
        finalString.sMaxLen = 0;

        if (this->MessageType.pData == DAT_145a60be0)
        {
            if ((this->pObjective->uiFlags & 1) > 0)
                FUN_14006e490(&finalString, DAT_142c7cb48, DAT_14372fe48,
                              tempTitleString.pString ? tempTitleString.pString : (const char*)DAT_142c4bb83);
            else
                FUN_140044040(&finalString, tempTitleString.pString ? tempTitleString.pString : (const char*)DAT_142c4bb83, 0);
        }
        else if (this->MessageType.pData == DAT_145a60be8)
        {
            FUN_14006e490(&finalString, DAT_142c7cb40, DAT_14372fe00,
                          tempTitleString.pString ? tempTitleString.pString : (const char*)DAT_142c4bb83);
        }
        else
        {
            FUN_14006e490(&finalString, DAT_142c7cb40, DAT_14372fe18,
                          tempTitleString.pString ? tempTitleString.pString : (const char*)DAT_142c4bb83);
        }

        char* messageText = finalString.pString;
        FUN_141b427f0(&this->MessageTitle,
                      finalString.pString ? messageText : (char*)DAT_142c4bb83);
        if (messageText != nullptr)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, messageText, false);
        }
    }

    char* leftovers = tempTitleString.pString;
    if (leftovers != nullptr)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, leftovers, false);
    }
}
}   // namespace f4m_140a64710

// @f4 0x140a648d0
namespace f4m_140a648d0 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other) throw();

    const char* data;
};

class BSFixedStringCS
{
public:
    BSFixedStringCS(const char* text) throw();
    uint32_t QLength() const throw();

    const char* data;
};

extern BSFixedString DAT_145a60c40;

class MapMarkerData
{
public:
    const char* GetLocationName() const throw();

    char LocationName[0x10];
    unsigned char cFlags;
    unsigned char cOriginalFlags;
    unsigned short sType;
};

struct XPChangeData
{
    unsigned int PlayerLevel;
    float InitialExperiencePoints;
    float ExperiencePointsAdded;
    bool SyncedXP;
};

template <class T>
struct BSTOptional
{
    BSTOptional(const T& value) throw() : hasValue(false)
    {
        new (&storage) T(value);
        hasValue = true;
    }

    T storage;
    bool hasValue;
};

class TESQuest;
class BGSQuestObjective;

struct HUDNotificationEvent
{
    HUDNotificationEvent(const MapMarkerData& arMarkerData, const XPChangeData& arXPChange);

    BSFixedString MessageType;          // 0x00
    BSFixedStringCS MessageTitle;       // 0x08
    TESQuest* pQuest;                   // 0x10
    BGSQuestObjective* pObjective;      // 0x18
    const MapMarkerData* pMarkerData;   // 0x20
    BSTOptional<XPChangeData> XPChange; // 0x28
    bool SuppressNotification;          // 0x3c
};

// src: PC_PDB_2019 0x140a648d0
HUDNotificationEvent::HUDNotificationEvent(const MapMarkerData& arMarkerData, const XPChangeData& arXPChange)
    : MessageType(DAT_145a60c40)
    , MessageTitle(arMarkerData.GetLocationName())
    , pQuest(0)
    , pObjective(0)
    , pMarkerData(&arMarkerData)
    , XPChange(arXPChange)
{
    SuppressNotification = MessageTitle.QLength() == 0;
}
}   // namespace f4m_140a648d0

// @f4 0x140a64970
namespace f4m_140a64970 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor functor template). Calls the object's slot 6 virtual when there
// is an object, and asks for the next one; the functor itself is unused.
struct SlotSixVisitor {
    uint32_t FUN_140a64970(SlotSixObject* object) const;
};

uint32_t SlotSixVisitor::FUN_140a64970(SlotSixObject* object) const
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_140a64970

// @f4 0x140a649a0
namespace f4m_140a649a0 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor template). Calls the object's slot 6 virtual when there is an
// object, and asks for the next one.
uint32_t FUN_140a649a0(SlotSixObject* object)
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_140a649a0

// @f4 0x140a649e0
namespace f4m_140a649e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a649e0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a649e0

// @f4 0x140a64a60
namespace f4m_140a64a60 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a64a60(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a64a60

// @f4 0x140a64af0
namespace f4m_140a64af0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a64af0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a64af0

// @f4 0x140a64b10
namespace f4m_140a64b10 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a64b10(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a64b10

// @f4 0x140a64b80
namespace f4m_140a64b80 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a64b80 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a64b80 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a64b80* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140a64b80* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140a64b80(void* context, Entry140a64b80** item)
{
    EntryManager140a64b80* manager = DAT_1438ccfd0;
    Entry140a64b80* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a64b80

// @f4 0x140a64bd0
namespace f4m_140a64bd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a64bd0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a64bd0

// @f4 0x140a64d70
namespace f4m_140a64d70 {
class HUDExperienceUpdateEvent;
struct HUDNotificationEvent;
struct HUDModeEvent;

// src: RTTI and event registration signatures.
enum BSEventNotifyControl { kContinue, kStop };

template <class Event>
class BSTEventSource;

template <class Event>
class __declspec(novtable) BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
extern "C" void FUN_141b10d00(BSTArrayBase* array) throw();

// src: PC_PDB_2019 for the class template and its allocator and size bases.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray
{
public:
    BSTArray() throw()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }

private:
    Allocator allocator;
    BSTArrayBase array;
};

// src: RegisterSink symbols and the dynamic sink lists in the event source.
template <class Event>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<Event>* sink) throw();

private:
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegistrations;
    BSTArray<BSTEventSink<Event>*> pendingUnregistrations;
    BSSpinLock lock;
    bool notifying;
};

// src: PC_PDB_2019 for the singleton and its event sources.
class BSTGlobalEvent
{
public:
    struct KillSDMEvent;
    class KillSDMEventSource;

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent>
    {
    public:
        explicit EventSource(KillSDMEventSource* shutdownSource) throw();
        BSEventNotifyControl ProcessEvent(const KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
    private:
        void* singletonRegistration;

    public:
        BSTEventSource<Event> source;
    };

    class KillSDMEventSource : public BSTEventSource<KillSDMEvent>
    {
    };

    virtual ~BSTGlobalEvent();
    void* singletonRegistration;
    KillSDMEventSource shutdownSource;
};

extern BSTGlobalEvent* DAT_1458cec18;
extern BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>* DAT_145a64be8;
extern BSTGlobalEvent::EventSource<HUDNotificationEvent>* DAT_145a64bf0;
extern BSTGlobalEvent::EventSource<HUDModeEvent>* DAT_145a60e70;
extern BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent> DAT_145a64c50;
extern BSTGlobalEvent::EventSource<HUDNotificationEvent> DAT_145a64cc0;
extern BSTGlobalEvent::EventSource<HUDModeEvent> DAT_145a60e90;

// src: PC_PDB_2019 for the HUD mode queries and constructor.
struct HUDModeInitParams;

extern "C" const HUDModeInitParams& FUN_140a4fa40() throw();
extern "C" const HUDModeInitParams& FUN_140a4f7e0() throw();
extern "C" const HUDModeInitParams& FUN_140a4fbd0() throw();

namespace nsHUDModes
{
    const HUDModeInitParams& QMessagesModesA() throw();
}

class HUDModeType;
class HUDModes
{
public:
    explicit HUDModes(const HUDModeInitParams& params) throw();

private:
    BSTArray<HUDModeType> modes;
    const HUDModeInitParams* initParams;
};

// src: PC_PDB_2019 for the inline optional and the value event templates.
template <class T>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}

private:
    union
    {
        T value;
    };
    bool hasValue;
};

class BSTValueEventSourceBase
{
public:
    virtual ~BSTValueEventSourceBase();

private:
    void* valueEventSource;
};

template <class Event>
class BSTValueEventSource : public BSTValueEventSourceBase
{
public:
    BSTValueEventSource() throw();
    ~BSTValueEventSource() throw();

private:
    BSTOptional<typename Event::Value> latestValue;
};

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    BSTValueEventSink() throw();
    ~BSTValueEventSink() throw();
    BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source);

private:
    BSTValueEventSource<Event>* valueEventSource;
    BSTOptional<typename Event::Value> latestValue;
};

// src: Event payload types from the value setter signatures and model layout.
namespace nsHUDTypes
{
    class NotificationInfo;
    class ObjectiveData
    {
        void* objective;
        BSFixedString displayText;
    };
}

struct HUDNotificationDisplayData
{
    BSFixedString displayText;
    BSFixedString vaultBoySwfName;
};

struct ExperienceMeterDisplayData
{
    int32_t experience;
    int32_t level;
};

class HUDTutorialTextEvent { public: typedef BSFixedString Value; };
class HUDObjectiveDisplayEvent { public: typedef nsHUDTypes::ObjectiveData Value; };
class HUDQuestVaultBoySwfName { public: typedef BSFixedString Value; };
class HUDNotificationDisplayEvent { public: typedef HUDNotificationDisplayData Value; };
class ShowingExperienceEvent { public: typedef bool Value; };
class CanDisplayNextHUDObjective { public: typedef bool Value; };
class HasHUDMessagesEvent { public: typedef bool Value; };
class ShowingFeaturedItemVaultBoyEvent { public: typedef bool Value; };
class ExperienceMeterDisplayEvent { public: typedef ExperienceMeterDisplayData Value; };

// src: PC_PDB_2019 for the timer and experience pool types.
#pragma pack(push, 4)
struct ManualCountdownTimer
{
    uint64_t remainingTime;
    bool running;

    ManualCountdownTimer() : remainingTime(0), running(false) {}
};

struct XPChangeData
{
    int32_t initialExperience;
    int32_t earnedExperience;
    int32_t initialLevel;
    int32_t finalLevel;
};
#pragma pack(pop)

struct CountdownTimer
{
    uint64_t startTime;
    uint64_t endTime;
    bool running;

    CountdownTimer() : startTime(0), endTime(0), running(false) {}
};

struct ExperienceModelData;
class BSTObjectArenaHeapAlloc;

template <class T, class Allocator, unsigned int BlockSize>
class BSTObjectArena
{
    struct Block;

public:
    BSTObjectArena()
        : firstBlock(0), lastBlock(&firstBlock), currentBlock(0), freeBlocks(0),
          nextEntry(0), firstEntry(0), size(0)
    {
    }

private:
    Block* firstBlock;
    Block** lastBlock;
    Block* currentBlock;
    Block* freeBlocks;
    T* nextEntry;
    T* firstEntry;
    uint32_t size;
};

namespace nsUIDebug
{
    class UIDebugLogger_NoOp {};
}

// src: reasoned name for an initially unlocked spin lock.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// src: PC_PDB_2019 0x140a64d70
class HUDNotificationsModel :
    public BSTEventSink<HUDExperienceUpdateEvent>,
    public BSTEventSink<HUDNotificationEvent>,
    public BSTEventSink<HUDModeEvent>,
    public nsUIDebug::UIDebugLogger_NoOp
{
public:
    HUDNotificationsModel();
    virtual ~HUDNotificationsModel();

private:
    BSEventNotifyControl ProcessEvent(const HUDExperienceUpdateEvent& event, BSTEventSource<HUDExperienceUpdateEvent>* source);
    BSEventNotifyControl ProcessEvent(const HUDNotificationEvent& event, BSTEventSource<HUDNotificationEvent>* source);
    BSEventNotifyControl ProcessEvent(const HUDModeEvent& event, BSTEventSource<HUDModeEvent>* source);

    HUDModes QuestUpdateModes;
    HUDModes ExperienceMeterModes;
    HUDModes TutorialTextModes;
    HUDModes MessagesModes;
    BSTArray<nsHUDTypes::NotificationInfo> NotificationsA;
    InitializedSpinLock NotificationsArrayLock;
    BSTValueEventSource<HUDTutorialTextEvent> TutorialText;
    BSTValueEventSource<HUDObjectiveDisplayEvent> CurrentObjective;
    BSTValueEventSource<HUDQuestVaultBoySwfName> CurrentQuestVaultBoy;
    BSTValueEventSource<HUDNotificationDisplayEvent> CurrentNotification;
    BSTValueEventSource<ShowingExperienceEvent> ShowingExperience;
    BSTValueEventSink<CanDisplayNextHUDObjective> CanShowNextObjective;
    BSTValueEventSink<HasHUDMessagesEvent> HasHUDMessages;
    BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy;
    ManualCountdownTimer DisplayTimer;
    ManualCountdownTimer PostDisplayCooldownTimer;
    ManualCountdownTimer SyncedEventTimer;
    BSTObjectArena<ExperienceModelData, BSTObjectArenaHeapAlloc, 32> ExperienceUpdatesA;
    InitializedSpinLock ExperienceArenaLock;
    BSTValueEventSource<ExperienceMeterDisplayEvent> ExperienceDisplayData;
    BSTOptional<XPChangeData> CurrentSyncedXP;
    ManualCountdownTimer ExperienceDisplayTimer;
    ManualCountdownTimer ExperienceSoundDelayTimer;
    ManualCountdownTimer ExperienceDisplayCooldownTimer;
    CountdownTimer ExperienceSoundCooldownTimer;
};

// src: PC_PDB_2019 0x140a64d70
HUDNotificationsModel::HUDNotificationsModel()
    : QuestUpdateModes(FUN_140a4fa40()),
      ExperienceMeterModes(FUN_140a4f7e0()),
      TutorialTextModes(FUN_140a4fbd0()),
      MessagesModes(nsHUDModes::QMessagesModesA()),
      NotificationsArrayLock(),
      ExperienceArenaLock()
{
    BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>* experienceEvents = DAT_145a64be8;
    if (!experienceEvents)
    {
        experienceEvents = new (&DAT_145a64c50) BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>(&DAT_1458cec18->shutdownSource);
        DAT_145a64be8 = experienceEvents;
    }
    experienceEvents->source.RegisterSink(this);

    BSTGlobalEvent::EventSource<HUDNotificationEvent>* notificationEvents = DAT_145a64bf0;
    if (!notificationEvents)
    {
        notificationEvents = new (&DAT_145a64cc0) BSTGlobalEvent::EventSource<HUDNotificationEvent>(&DAT_1458cec18->shutdownSource);
        DAT_145a64bf0 = notificationEvents;
    }
    notificationEvents->source.RegisterSink(this);

    BSTGlobalEvent::EventSource<HUDModeEvent>* modeEvents = DAT_145a60e70;
    if (!modeEvents)
    {
        modeEvents = new (&DAT_145a60e90) BSTGlobalEvent::EventSource<HUDModeEvent>(&DAT_1458cec18->shutdownSource);
        DAT_145a60e70 = modeEvents;
    }
    modeEvents->source.RegisterSink(this);
}
}   // namespace f4m_140a64d70
