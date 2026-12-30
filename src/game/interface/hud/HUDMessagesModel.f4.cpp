// Functions of game/interface/hud/HUDMessagesModel in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <type_traits>
#include "Setting.h"
#include <stdint.h>
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "shared/BSTValueRequestEvent.h"
#include "shared/BSTOptional.h"
#include "shared/BSTValueEvent.h"
#include "types/HUDInventoryChangeMessageEvent.h"
#include "types/ShowHUDMessageEvent.h"
#include "types/ThrottleMessageData.h"
#include "types/BSFixedStringCS.h"
#include "types/HUDMessageDisplayDataEvent.h"

// @f4 0x140a48970  game/interface/hud/HUDMessagesModel.cpp:45
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_HUDMessagesModel_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

struct ClearHUDMessagesEvent;
struct HUDModeEvent;

template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
  virtual int ProcessEvent(const E &, BSTEventSource<E> *) = 0;
};
template <class E> class BSTEventSource {
public:
  void UnregisterSink(BSTEventSink<E> *pSink);
};

namespace BSTGlobalEvent {
template <class E> class EventSource {
public:
  char singletonState[16];
  BSTEventSource<E> source;
};
} // namespace BSTGlobalEvent

extern void BSFixedString_dtor(BSFixedString *);
class CanDisplayNextHUDMessage {
public:
  typedef bool value_type;
};
class HasHUDMessagesEvent {
public:
  typedef bool value_type;
};
class ShowingFeaturedItemVaultBoyEvent {
public:
  typedef bool value_type;
};
class HUDQuestVaultBoySwfName {
public:
  typedef BSFixedString value_type;
};

template <class E> class BSTValueEventSource {
public:
  virtual ~BSTValueEventSource();
  char sourceData[0x28];
};
template <class T> class BSTOptional {
public:
  T value;
  bool hasValue;
  ~BSTOptional() {
    if (hasValue)
      hasValue = false;
  }
};
template <> inline BSTOptional<BSFixedString>::~BSTOptional() {
  if (hasValue) {
    BSFixedString_dtor(&value);
    hasValue = false;
  }
}
template <class E> BSTGlobalEvent::EventSource<E> *GetEventSource();
template <class E> class BSTValueEventSink : public BSTEventSink<E> {
public:
  BSTOptional<typename E::value_type> value;
  bool changed;
  BSSpinLock lock;
  virtual int ProcessEvent(const E &, BSTEventSource<E> *);
  ~BSTValueEventSink() {
    if (BSTGlobalEvent::EventSource<E> *source = GetEventSource<E>())
      source->source.UnregisterSink(this);
  }
};
extern BSTGlobalEvent::EventSource<HUDModeEvent> *BSTSingletonSDMBase_pinstanceS_HUDModeEvent;
template <> inline BSTGlobalEvent::EventSource<HUDModeEvent> *GetEventSource() {
  return BSTSingletonSDMBase_pinstanceS_HUDModeEvent;
}
extern BSTGlobalEvent::EventSource<ClearHUDMessagesEvent> *BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent;
template <>
inline BSTGlobalEvent::EventSource<ClearHUDMessagesEvent> *GetEventSource() {
  return BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent;
}
extern BSTGlobalEvent::EventSource<ShowHUDMessageEvent> *BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent;
template <>
inline BSTGlobalEvent::EventSource<ShowHUDMessageEvent> *GetEventSource() {
  return BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent;
}
extern BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>
    *BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent;
template <>
inline BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent> *
GetEventSource() {
  return BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent;
}
extern BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>
    *BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent;
template <>
inline BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent> *
GetEventSource() {
  return BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent;
}
extern BSTGlobalEvent::EventSource<HasHUDMessagesEvent> *BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent;
template <>
inline BSTGlobalEvent::EventSource<HasHUDMessagesEvent> *GetEventSource() {
  return BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent;
}
extern BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName> *BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName;
template <>
inline BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName> *GetEventSource() {
  return BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName;
}
extern BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage> *BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage;
template <>
inline BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage> *GetEventSource() {
  return BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage;
}

template <class T, class A, unsigned N> class BSTObjectArena : public A {
  struct Block;

public:
  Block *head;
  Block **tailLink;
  Block *tail;
  Block *freeBlocks;
  T *write;
  T *read;
  unsigned count;
  ~BSTObjectArena();
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  ~BSTArray() {
    if (T *first = static_cast<T *>(data)) {
      unsigned length = size;
      if (length) {
        size_t count = length;
        do {
          BSFixedString_dtor(first++);
        } while (--count);
      }
      Deallocate();
      size = 0;
    }
  }
};
class HUDModes {
public:
  BSTArray<BSFixedString> modes;
  BSSpinLock lock;
};
class HUDMessagesModel : public BSTEventSink<HUDInventoryChangeMessageEvent>,
                         public BSTEventSink<ShowHUDMessageEvent>,
                         public BSTEventSink<ClearHUDMessagesEvent>,
                         public BSTEventSink<HUDModeEvent> {
public:
  virtual ~HUDMessagesModel();
  virtual int ProcessEvent(const HUDInventoryChangeMessageEvent &,
                           BSTEventSource<HUDInventoryChangeMessageEvent> *);
  virtual int ProcessEvent(const ShowHUDMessageEvent &,
                           BSTEventSource<ShowHUDMessageEvent> *);
  virtual int ProcessEvent(const ClearHUDMessagesEvent &,
                           BSTEventSource<ClearHUDMessagesEvent> *);
  virtual int ProcessEvent(const HUDModeEvent &,
                           BSTEventSource<HUDModeEvent> *);

  BSTValueEventSource<HUDMessageDisplayDataEvent> NextMessageData;
  BSTValueEventSink<CanDisplayNextHUDMessage> CanShowNextMessage;
  BSTValueEventSink<HUDQuestVaultBoySwfName> QuestVaultBoySwfName;
  BSTValueEventSink<HasHUDMessagesEvent> HasHUDMessages;
  BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>
      ShowingFeaturedItemVaultBoy;
  BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8> ThrottleA;
  BSSpinLock ThrottleArenaLock;
  BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8>
      QueuedMessagesA;
  BSSpinLock QueuedMessagesLock;
  HUDModes MessagesHUDModes;
};

// src: PC_PDB_2019 0x140a48970
HUDMessagesModel::~HUDMessagesModel() {
  if (BSTGlobalEvent::EventSource<HUDModeEvent> *source =
          GetEventSource<HUDModeEvent>())
    source->source.UnregisterSink(this);
  if (BSTGlobalEvent::EventSource<ClearHUDMessagesEvent> *source =
          GetEventSource<ClearHUDMessagesEvent>())
    source->source.UnregisterSink(this);
  if (BSTGlobalEvent::EventSource<ShowHUDMessageEvent> *source =
          GetEventSource<ShowHUDMessageEvent>())
    source->source.UnregisterSink(this);
  if (BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent> *source =
          GetEventSource<HUDInventoryChangeMessageEvent>())
    source->source.UnregisterSink(this);
}
}   // namespace ns_HUDMessagesModel_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140a49090  game/interface/hud/HUDMessagesModel.cpp:189
namespace ns_HUDMessagesModel_ProcessEvent_ShowHUDMessageEvent {
// src: PC_PDB_2019 0x140a49090

enum BSEventNotifyControl {
    kBSEventNotifyContinue = 0,
    kBSEventNotifyStop = 1
};

class BSFixedString {
public:
    unsigned int QLength() const;
    ~BSFixedString();

    const char* data;
};


struct ShowHUDMessageEvent {
    BSFixedString MessageText;
    BSFixedString SoundName;
    bool CanBeThrottled;
    bool IsWarningMessage;
    bool IsRadioMessage;
};

struct ThrottleMessageData {
    ThrottleMessageData(BSFixedString const& text);

    BSFixedString text;
    unsigned char rest[24];
};

template <class T, class Alloc, unsigned int Capacity>
struct BSTObjectArena {
    unsigned int Add(T&& item);
    unsigned int Add(T const& item);

    unsigned char storage[56];
};

class HUDMessagesModel;

struct HUDModelView {
    unsigned char padding[0xb8];
    BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8> ThrottleA;
    BSSpinLock ThrottleArenaLock;
    BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8> QueuedMessagesA;
    BSSpinLock QueuedMessagesLock;
};

class HUDMessagesModel {
    friend BSEventNotifyControl HUDMessagesModel_ProcessEvent_ShowHUDMessageEvent(HUDModelView* pThis, ShowHUDMessageEvent const& arEvent, BSTEventSource<ShowHUDMessageEvent>* apSource);

    bool IsThrottled(BSFixedString const& text) const;
};

extern bool bShowHUDMessages_uValue_str;

BSEventNotifyControl HUDMessagesModel_ProcessEvent_ShowHUDMessageEvent(HUDModelView* pThis, ShowHUDMessageEvent const& arEvent, BSTEventSource<ShowHUDMessageEvent>* apSource)
{
    BSEventNotifyControl result = kBSEventNotifyContinue;
    if (bShowHUDMessages_uValue_str && arEvent.MessageText.QLength() != 0) {
        if (!(arEvent.CanBeThrottled && reinterpret_cast<HUDMessagesModel*>(reinterpret_cast<char*>(pThis) - 8)->IsThrottled(arEvent.MessageText))) {
            if (arEvent.CanBeThrottled) {
                BSAutoLock<BSSpinLock> lock(pThis->ThrottleArenaLock);
                pThis->ThrottleA.Add(ThrottleMessageData(arEvent.MessageText));
            }

            BSAutoLock<BSSpinLock> queueLock(pThis->QueuedMessagesLock);
            pThis->QueuedMessagesA.Add(arEvent);
        }
    }
    return result;
}
}   // namespace ns_HUDMessagesModel_ProcessEvent_ShowHUDMessageEvent

// @f4 0x140a49420  game/interface/hud/HUDMessagesModel.cpp:166
namespace ns_HUDMessagesModel_IsThrottled {
namespace BSStringPool { struct Entry; }
class BSFixedString
{
public:
    BSStringPool::Entry* pData;
    bool operator==(const BSFixedString& rhs) const { return pData == rhs.pData; }
};

struct HUDInventoryChangeMessageEvent;
struct ClearHUDMessagesEvent;
struct HUDModeEvent;
struct ShowHUDMessageEvent
{
    BSFixedString messageText; // inferred from IsThrottled
    BSFixedString uiUnknown08; // meaning unknown
    bool uiUnknown10; // meaning unknown
    bool uiUnknown11; // meaning unknown
    bool uiUnknown12; // meaning unknown
};

template<class T> struct BSTOptional { T value; bool hasValue; };
class HUDMessageDisplayDataEvent { public: typedef ShowHUDMessageEvent Value; };
class CanDisplayNextHUDMessage { public: typedef bool Value; };
class HUDQuestVaultBoySwfName { public: typedef BSFixedString Value; };
class HasHUDMessagesEvent { public: typedef bool Value; };
class ShowingFeaturedItemVaultBoyEvent { public: typedef bool Value; };

template<class E> struct BSTValueEventSource : BSTEventSink<BSTValueRequestEvent<E> >
{
    BSTOptional<typename E::Value> data;
    mutable BSSpinLock lock;
    bool HasValue() const
    {
        BSAutoLock<BSSpinLock> guard(lock);
        return data.hasValue;
    }
};

template<class E> struct BSTValueEventSink : BSTEventSink<E>
{
    BSTOptional<typename E::Value> data;
    bool changed;
    mutable BSSpinLock lock;
};

struct ThrottleMessageData
{
    BSFixedString messageText; // inferred from IsThrottled
    float uiUnknown08; // meaning unknown
    float uiUnknown0C; // meaning unknown
    bool uiUnknown10; // meaning unknown
};

namespace BSContainer { enum ForEachResult { Stop, Continue }; }
template<class T, class Alloc, unsigned N> struct BSTObjectArena : Alloc
{
    struct Page
    {
        T entries[N]; // arena page holds N objects before its next-page link
        Page* next;
    };
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;

    template<class F> BSContainer::ForEachResult ForEach(const F& visit) const
    {
        Page* page = pHead;
        const T* entry = reinterpret_cast<const T*>(pCurrHeadPos);
        const T* end = page->entries + N;
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (unsigned remaining = Size; remaining-- && result == BSContainer::Continue; )
        {
            result = visit(*entry++);
            if (entry >= end && (page = page->next))
            {
                entry = page->entries;
                end = entry + N;
            }
        }
        return result;
    }
};

class HUDMessagesModel : public BSTEventSink<HUDInventoryChangeMessageEvent>,
    public BSTEventSink<ShowHUDMessageEvent>, public BSTEventSink<ClearHUDMessagesEvent>,
    public BSTEventSink<HUDModeEvent>
{
    BSTValueEventSource<HUDMessageDisplayDataEvent> NextMessageData;
    BSTValueEventSink<CanDisplayNextHUDMessage> CanShowNextMessage;
    BSTValueEventSink<HUDQuestVaultBoySwfName> QuestVaultBoySwfName;
    BSTValueEventSink<HasHUDMessagesEvent> HasHUDMessages;
    BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy;
    BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8> ThrottleA;
    mutable BSSpinLock ThrottleArenaLock;
    bool IsThrottled(const BSFixedString& arMessageText) const;
};

// src: PC_PDB_2019 0x140a49420
bool HUDMessagesModel::IsThrottled(const BSFixedString& arMessageText) const
{
    bool isThrottled = false;
    {
        BSAutoLock<BSSpinLock> guard(NextMessageData.lock);
        if (NextMessageData.HasValue())
            isThrottled = NextMessageData.data.value.messageText == arMessageText;
    }
    if (!isThrottled)
    {
        BSAutoLock<BSSpinLock> guard(ThrottleArenaLock);
        ThrottleA.ForEach([&](const ThrottleMessageData& item) {
            isThrottled = item.messageText == arMessageText;
            return isThrottled ? BSContainer::Stop : BSContainer::Continue;
        });
    }
    return isThrottled;
}
}   // namespace ns_HUDMessagesModel_IsThrottled

// @f4 0x140a4ab30  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_ShowHUDMessageEvent_BSTObjectArenaHeapAlloc_8_dtor {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem {
    BSFixedString first;
    BSFixedString second;
    uint64_t payload[1];
};

struct QueuePage {
    QueueElem items[8];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy dual-BSFixedString paged queue entries and release all pages)
void DestroyPagedQueue(PagedQueue* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 8) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace ns_BSTObjectArena_ShowHUDMessageEvent_BSTObjectArenaHeapAlloc_8_dtor

// @f4 0x140a4ae70  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_HUDMessageDisplayDataEvent_dtor {
// BSFixedString: a pooled engine string, one pointer wide (the game's own destructor is called).
class BSFixedString
{
public:
	~BSFixedString();

	const char* m_data;
};

// The value a HUD message source holds: two strings and a third field (layout from this destructor).
class HUDMessageDisplayDataEvent
{
public:
	BSFixedString m_text;
	BSFixedString m_title;
	void* m_unk10;
};


template <class Event>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}
	virtual int ProcessEvent(const Event* a_event, void* a_source);
};


// The global source of value requests; value event sources register with its sink list at +0x10.
struct ValueRequestEventSourceLayout
{
	void* m_unk00;
	void* m_unk08;
	void* m_sinks;
};

extern ValueRequestEventSourceLayout* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent;

void BSTEventSource_UnregisterSink_HUDMessageDisplayDataEvent(void* a_sinks, void* a_sink);
void BSTValueEventSource_HUDMessageDisplayDataEvent_ClearValue(void* a_source);

// A value event source: answers value requests for T with the value it holds (the lock at +0x28).
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
	virtual ~BSTValueEventSource();

	BSTOptional<T> m_value;
	void* m_lock;
};

// src: RTTI (the vtable ??_7?$BSTValueEventSource@VHUDMessageDisplayDataEvent@@@@6B@ this destructor installs)
// Unregisters from the global source of value requests, clears the held value through BSTValueEventSource_HUDMessageDisplayDataEvent_ClearValue, then the
// members and the base are destroyed.
template <>
BSTValueEventSource<HUDMessageDisplayDataEvent>::~BSTValueEventSource()
{
	if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent)
		BSTEventSource_UnregisterSink_HUDMessageDisplayDataEvent(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent->m_sinks, this);
	BSTValueEventSource_HUDMessageDisplayDataEvent_ClearValue(this);
}
}   // namespace ns_BSTValueEventSource_HUDMessageDisplayDataEvent_dtor

// @f4 0x140a4b670  bscore/BSTObjectArena.h:185
namespace ns_BSTObjectArena_ThrottleMessageData_BSTObjectArenaHeapAlloc_8_Add {
// src: PC_PDB_2019 0x140a4b670
// BSTObjectArena<ThrottleMessageData>::Add (by rvalue): reserves a slot, constructs the element into it from the
// given one and returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);

    const char* pData;
};

struct ThrottleMessageData
{
    BSFixedString message;
    unsigned int data[3];
};


template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(T&& amValue);

private:
    void* Reserve();

    uint8_t unk00[0x30];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8>::Add(ThrottleMessageData&& amValue)
{
    void* pSlot = Reserve();
    new (pSlot) ThrottleMessageData(static_cast<ThrottleMessageData&&>(amValue));
    return uiSize - 1;
}
}   // namespace ns_BSTObjectArena_ThrottleMessageData_BSTObjectArenaHeapAlloc_8_Add

// @f4 0x140a4b750  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_HUDMessageDisplayDataEvent_BroadcastEvent {
// src: symbol map (BSFixedString copy constructor and destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

// Message built from two strings and three flag bytes; the strings are live only when it was filled in.
struct HUDMessageDisplayDataEvent {
    HUDMessageDisplayDataEvent() : valid(false) {}
    ~HUDMessageDisplayDataEvent()
    {
        if (valid) {
            reinterpret_cast<BSFixedString*>(&second)->~BSFixedString();
            reinterpret_cast<BSFixedString*>(&OptionalValue_AlignedBuffer__Val)->~BSFixedString();
        }
    }

    const char* OptionalValue_AlignedBuffer__Val;
    const char* second;
    uint8_t flag0;
    uint8_t flag1;
    uint8_t flag2;
    uint32_t unk14;
    bool valid;
};

struct Object {
    uint8_t unk00[0x10];
    uint8_t sink[8];
};

// The object this function runs on.
struct Owner {
    uint32_t unk00;
    uint32_t unk04;
    BSFixedString first;
    BSFixedString second;
    uint8_t flag0;
    uint8_t flag1;
    uint8_t flag2;
    uint8_t unk1b;
    uint32_t unk1c;
    bool enabled;
    uint8_t unk21[7];
    BSSpinLock lock;
};

void BSTEventSource_HUDMessageDisplayDataEvent_Notify(void* sink, HUDMessageDisplayDataEvent* message);
Object* BSTGlobalEvent_EventSource_HUDMessageDisplayDataEvent_ctor(void* storage, void* context);

extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDMessageDisplayDataEvent;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Object* BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent;

void BSTValueEventSource_HUDMessageDisplayDataEvent_BroadcastEvent(Owner* self)
{
    BSSpinLock* held = &self->lock;
    held->Lock(0);

    if (self->enabled) {
        HUDMessageDisplayDataEvent message;
        new (&message.OptionalValue_AlignedBuffer__Val) BSFixedString(self->first);
        new (&message.second) BSFixedString(self->second);
        message.flag0 = self->flag0;
        message.valid = true;
        message.flag1 = self->flag1;
        message.flag2 = self->flag2;
        Object* source = BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent;
        if (source == 0) {
            source = BSTGlobalEvent_EventSource_HUDMessageDisplayDataEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDMessageDisplayDataEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
            BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent = source;
        }
        BSTEventSource_HUDMessageDisplayDataEvent_Notify(source->sink, &message);
    } else {
        HUDMessageDisplayDataEvent message;
        Object* source = BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent;
        if (source == 0) {
            source = BSTGlobalEvent_EventSource_HUDMessageDisplayDataEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDMessageDisplayDataEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
            BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent = source;
        }
        BSTEventSource_HUDMessageDisplayDataEvent_Notify(source->sink, &message);
    }

    if (held != 0)
        held->Unlock();
}
}   // namespace ns_BSTValueEventSource_HUDMessageDisplayDataEvent_BroadcastEvent

// @f4 0x140a4b8f0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_ShowHUDMessageEvent_BSTObjectArenaHeapAlloc_8_Clear {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem {
    BSFixedString first;
    BSFixedString second;
    uint64_t payload[1];
};

struct QueuePage {
    QueueElem items[8];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear dual-BSFixedString paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool abFreeMemory) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 8) {
            q->ReleaseHeadPage(abFreeMemory);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(abFreeMemory);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (abFreeMemory) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_ShowHUDMessageEvent_BSTObjectArenaHeapAlloc_8_Clear

// @f4 0x140a4bc30  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_HUDMessageDisplayDataEvent_ClearValue {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *storage; }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return BSFixedString_operator_assign(other); }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& BSFixedString_operator_assign(const BSFixedString& other);

    void* data;
};

// The value of HUDMessageDisplayDataEvent: two strings and 8 bytes of plain data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (two BSFixedString destroyed, 24 bytes before the flag)
struct ShowHUDMessageEvent {
    BSFixedString first;
    BSFixedString second;
    uint32_t pad10;
    uint32_t pad14;
};
template <>
struct BSTValueEventValue<HUDMessageDisplayDataEvent> {
    typedef ShowHUDMessageEvent Type;
};


// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};




// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void ClearValue();
    // BSTValueEventSource<HUDMessageDisplayDataEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BSTValueEventSource_HUDMessageDisplayDataEvent_BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Drops the held value and announces that there is none.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<HUDMessageDisplayDataEvent>::ClearValue()
{
    BSAutoLock locker(dataLock);
    optionalValue.Reset();
    BSTValueEventSource_HUDMessageDisplayDataEvent_BroadcastEvent();
}
}   // namespace ns_BSTValueEventSource_HUDMessageDisplayDataEvent_ClearValue

// @f4 0x140a4ca30  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_HUDMessageDisplayDataEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};


// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// A HUD message to show.  src: PC_PDB_2019 ShowHUDMessageEvent
struct ShowHUDMessageEvent {
    BSFixedString MessageText;
    BSFixedString SoundName;
    bool CanBeThrottled;
    bool IsWarningMessage;
    bool IsRadioMessage;
};

// An optional value in aligned storage.  src: PC_PDB_2019 BSTOptional<ShowHUDMessageEvent> (layout);
// f4decomp_symbols.json (BSTOptional::Create, BSTOptional::DestructValue)
template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const T& aValue) : hasValue(false) { Create(aValue); }
    ~BSTOptional() { DestructValue(); }

    T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }

private:
    void Create(const T& aValue)
    {
        new (&AlignedBuffer) T(aValue);
        hasValue = true;
    }
    void DestructValue()
    {
        if (hasValue) {
            Value().~T();
        }
    }

public:
    std::_Align_type<double, sizeof(T)> AlignedBuffer;
    bool hasValue;
};

// An event that carries an optional value.  src: PC_PDB_2019 BSTValueEvent<ShowHUDMessageEvent>
template <class T>
class BSTValueEvent {
public:
    BSTValueEvent() {}
    BSTValueEvent(const T& aValue) : OptionalValue(aValue) {}

    BSTOptional<T> OptionalValue;
};

// Sent to show a HUD message.  src: PC_PDB_2019 HUDMessageDisplayDataEvent
class HUDMessageDisplayDataEvent : public BSTValueEvent<ShowHUDMessageEvent> {
public:
    HUDMessageDisplayDataEvent() {}
    HUDMessageDisplayDataEvent(const ShowHUDMessageEvent& aValue) : BSTValueEvent<ShowHUDMessageEvent>(aValue) {}
};

// Asks a value event source to send its current value to one sink.  src: PC_PDB_2019 BSTValueRequestEvent
template <class T>
class BSTValueRequestEvent {
public:
    BSTEventSink<T>& rValueEventSink;
};

// The source of the current HUD message.  src: PC_PDB_2019 (BSTValueEventSource<HUDMessageDisplayDataEvent>)
class Unknown_ValueEventSource : public BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent> > {
public:
    // ProcessEvent.  src: PC_PDB_2019 0x140a4ca30
    BSEventNotifyControl BSTValueEventSource_HUDMessageDisplayDataEvent_ProcessEvent(const BSTValueRequestEvent<HUDMessageDisplayDataEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >*);

    BSTOptional<ShowHUDMessageEvent> OptionalValue;
    BSSpinLock DataLock;
};

// Sends the current value, or none, to the sink that asked for it.
// src: PC_PDB_2019 0x140a4ca30
BSEventNotifyControl Unknown_ValueEventSource::BSTValueEventSource_HUDMessageDisplayDataEvent_ProcessEvent(const BSTValueRequestEvent<HUDMessageDisplayDataEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >*)
{
    BSAutoLock<BSSpinLock> guard(DataLock);
    BSTEventSink<HUDMessageDisplayDataEvent>& rSink = arEvent.rValueEventSink;
    if (OptionalValue.hasValue) {
        rSink.ProcessEvent(HUDMessageDisplayDataEvent(OptionalValue.Value()), nullptr);
    } else {
        rSink.ProcessEvent(HUDMessageDisplayDataEvent(), nullptr);
    }
    return BSEventNotify_Continue;
}
}   // namespace ns_BSTValueEventSource_HUDMessageDisplayDataEvent_ProcessEvent

// @f4 0x142a7acb0  game/interface/hud/HUDMessagesModel.cpp:31
namespace ns_init_bShowHUDMessages {
// src: PC_PDB_2019 0x142a7acb0: bShowHUDMessages. One definition, two functions: its dynamic initializer 0x142a7acb0 and its atexit
// destructor 0x142bc96a0.
SettingT<INISettingCollection> bShowHUDMessages("bShowHUDMessages:Interface", true);
}   // namespace ns_init_bShowHUDMessages

// @f4 0x142bc96a0
// src: PC_PDB_2019 0x142a7acb0: bShowHUDMessages. One definition, two functions: its dynamic initializer 0x142a7acb0 and its atexit
// destructor 0x142bc96a0.
SettingT<INISettingCollection> bShowHUDMessages("bShowHUDMessages:Interface", true);
