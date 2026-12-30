// Functions of game/interface/hud/HUDMessagesModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include "shared/HUDModes.h"
#include "types/UI.h"

// @f4 0x140a48bf0  game/interface/hud/HUDMessagesModel.cpp:53
namespace ns_HUDMessagesModel_UpdateHUDModel {
class BSFixedString {
public:
  const char *data;
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
};
struct Guard {
  BSSpinLock *lock;
  Guard(BSSpinLock &l) : lock(&l) { lock->Lock(); }
  ~Guard() {
    if (lock)
      lock->Unlock();
  }
};
struct StringOptional {
  __declspec(align(8)) char storage[sizeof(BSFixedString)];
  bool present;
  StringOptional(const StringOptional &rhs) : present(false) {
    if (rhs.present) {
      new (storage)
          BSFixedString(*reinterpret_cast<const BSFixedString *>(rhs.storage));
      present = true;
    }
  }
  ~StringOptional() {
    if (present)
      reinterpret_cast<BSFixedString *>(storage)->~BSFixedString();
  }
};
struct StringEvent {
  StringOptional value;
  bool received;
};
struct StringSink {
  void *events;
  StringEvent data;
  BSSpinLock lock;
  StringEvent Read() {
    Guard guard(lock);
    StringEvent result = data;
    data.received = false;
    return result;
  }
};
template <class Event> struct BoolSink {
  void *events;
  unsigned char value;
  bool present;
  bool received;
  BSSpinLock lock;
  bool IsTrue() const {
    bool result = false;
    if (present)
      result = value == 1;
    return result;
  }
};
struct ThrottleMessageData {
  BSFixedString name;
  float remaining;
  unsigned category;
  bool displayed;
};
struct ShowHUDMessageEvent {
  BSFixedString text, sound;
  unsigned __int64 details;
};
template <class T> struct Arena {
  struct Page {
    T items[8];
    Page *next;
  };
  Page *head;
  Page **tailLink;
  Page *tail, *spare;
  T *write, *read;
  unsigned count;
  struct Cursor {
    Page *page;
    T *message;
    uintptr_t end;
    unsigned count;
    explicit Cursor(Arena &arena)
        : page(arena.head), message(arena.read),
          end(reinterpret_cast<uintptr_t>(page) + sizeof(page->items)),
          count(arena.count) {}
  };
};
struct DisplaySource {
  void *state[6];
};
class HUDMessagesModel {
public:
  void *eventSinks[4];
  DisplaySource NextMessageData;
  BoolSink<struct CanDisplayNextHUDMessage> CanShowNextMessage;
  StringSink QuestVaultBoySwfName;
  BoolSink<struct HasHUDMessagesEvent> HasHUDMessages;
  BoolSink<struct ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy;
  Arena<ThrottleMessageData> ThrottleA;
  BSSpinLock ThrottleArenaLock;
  Arena<ShowHUDMessageEvent> QueuedMessagesA;
  BSSpinLock QueuedMessagesLock;
  HUDModes MessagesHUDModes;
  void UpdateHUDModel();
};
extern UI *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern const BSFixedString &InterfaceStrings_QConsole();
extern bool UI_GetMenuOpen_BSFixedString(UI *, const BSFixedString &);
extern float appTimer_fRealTimeDelta;
extern void BSTValueEventSource_HUDMessageDisplayDataEvent_SetValue(DisplaySource *, const ShowHUDMessageEvent &);
extern void BSTValueEventSource_HUDMessageDisplayDataEvent_ClearValueIfHasValue(DisplaySource *);

// src: PC_PDB_2019 0x140a48bf0
void HUDMessagesModel::UpdateHUDModel() {
  bool hasQuest = QuestVaultBoySwfName.Read().value.present;
  bool featured;
  {
    Guard guard(ShowingFeaturedItemVaultBoy.lock);
    featured = ShowingFeaturedItemVaultBoy.IsTrue();
  }
  if (hasQuest || featured || !MessagesHUDModes.bCanBeVisible)
    return;
  UI *ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
  if (UI_GetMenuOpen_BSFixedString(ui, InterfaceStrings_QConsole()))
    return;
  {
    Guard guard(ThrottleArenaLock);
    Arena<ThrottleMessageData>::Cursor c(ThrottleA);
    while (c.count--) {
      c.message->remaining -= appTimer_fRealTimeDelta;
      if (c.message->remaining < 0.0f)
        c.message->remaining = 0.0f;
      if (reinterpret_cast<uintptr_t>(++c.message) >= c.end) {
        c.page = c.page->next;
        if (c.page) {
          c.message = c.page->items;
          c.end = reinterpret_cast<uintptr_t>(c.page) + sizeof(c.page->items);
        }
      }
    }
    while (ThrottleA.count && ThrottleA.read->displayed &&
           ThrottleA.read->remaining == 0.0f) {
      Arena<ThrottleMessageData> &arena = ThrottleA;
      arena.read->~ThrottleMessageData();
      ++arena.read;
      if (arena.read >= arena.head->items + 8) {
        Arena<ThrottleMessageData>::Page *next = arena.head->next;
        if (arena.head == arena.tail) {
          arena.write = 0;
          arena.read = 0;
          arena.tailLink = &arena.head;
          arena.tail = 0;
        } else {
          arena.read = arena.head->next->items;
        }
        arena.head->next = arena.spare;
        arena.spare = arena.head;
        arena.head = next;
      }
      --arena.count;
    }
  }
  bool canShow;
  {
    Guard guard(CanShowNextMessage.lock);
    canShow = CanShowNextMessage.IsTrue();
  }
  if (canShow) {
    Guard guard(QueuedMessagesLock);
    if (QueuedMessagesA.count) {
      BSTValueEventSource_HUDMessageDisplayDataEvent_SetValue(&NextMessageData, *QueuedMessagesA.read);
      {
        Arena<ShowHUDMessageEvent> &arena = QueuedMessagesA;
        arena.read->~ShowHUDMessageEvent();
        ++arena.read;
        if (arena.read >= arena.head->items + 8) {
          Arena<ShowHUDMessageEvent>::Page *next = arena.head->next;
          if (arena.head == arena.tail) {
            arena.write = 0;
            arena.read = 0;
            arena.tailLink = &arena.head;
            arena.tail = 0;
          } else {
            arena.read = next->items;
          }
          arena.head->next = arena.spare;
          arena.spare = arena.head;
          arena.head = next;
        }
        --arena.count;
      }
    } else {
      bool hasMessages;
      {
        Guard guard(HasHUDMessages.lock);
        hasMessages = HasHUDMessages.IsTrue();
      }
      if (!hasMessages)
        BSTValueEventSource_HUDMessageDisplayDataEvent_ClearValueIfHasValue(&NextMessageData);
    }
  }
}
}   // namespace ns_HUDMessagesModel_UpdateHUDModel
