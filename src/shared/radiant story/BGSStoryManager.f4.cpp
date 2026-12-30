// Functions of shared/radiant story/BGSStoryManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "types/BGSStoryManagerBranchNode.h"
#include "types/BSLog.h"
#include "types/BGSStoryEventManager.h"
#include "types/BGSStoryManagerNodeBase.h"
#include "types/BGSStoryManagerTreeForm.h"
#include "types/MemoryManager.h"

// @f4 0x1407ee5b0  shared/radiant story/BGSStoryManager.cpp:50
namespace ns_BGSStoryManager_ctor {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }
    // src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 (bound name)
    void Deallocate(void* block, bool aligned);
protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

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
// The end mark of the manager's map (0xDEADBEEF).  src: reasoned
extern uint32_t BSTScatterTableKernel_deadbeef_BGSRegisteredStoryEvent;

class BGSStoryManager;
// The one instance.  src: reasoned
extern BGSStoryManager* BSTSingletonSDMBase_pinstanceS_BGSStoryManager;
// Sets the one instance when it is built.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSingletonSDM {
public:
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_BGSStoryManager = static_cast<T*>(this); }
    // src: reasoned
    bool bUnk00;
};

// Finds the quests a story event starts.  src: PC_PDB_2019 (class name)
class BGSStoryManagerQuestFinder {
public:
    // src: PC_PDB_2019 (bound name)
    BGSStoryManagerQuestFinder();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    char unk00[0xc0];
};


// Runs the story manager's events.  src: PC_PDB_2019 (class name, field names)
class BGSStoryManager : public BSTSingletonSDM<BGSStoryManager> {
public:
    // src: PC_PDB_2019 (bound name)
    BGSStoryManager();
    virtual ~BGSStoryManager();
    BGSStoryManagerBranchNode* pRoot;
    BSTHashMap<&BSTScatterTableKernel_deadbeef_BGSRegisteredStoryEvent> EventBranchMap;
    BGSStoryManagerQuestFinder* pVisitor;
    unsigned int iNextQueryID;
    BSLog* pLog;
};

BGSStoryManager::BGSStoryManager() : pRoot(0), pVisitor(0), iNextQueryID(1), pLog(0)
{
    MemoryContextScope context(0x6c);
    pVisitor = new BGSStoryManagerQuestFinder();
}
}   // namespace ns_BGSStoryManager_ctor

// @f4 0x1407eebe0  shared/radiant story/BGSStoryManager.cpp:181
namespace ns_BGSStoryManager_AddLogEntry {
class BGSStoryEvent { public: unsigned eventID, eventIndex; };
class BGSRegisteredStoryEvent;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern bool bEnableStoryManagerLogging_uValue_str;
extern int iStoryManagerLoggingEvent_uValue_str;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
class BSLog {
  char logStorage[0x58];
public:
  static void *operator new(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
  }
  BSLog(const char *, const char *, bool, unsigned, unsigned);
  bool WriteEntry(const char *, bool);
};
extern BGSStoryEventManager &BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern const BGSRegisteredStoryEvent *BGSStoryEventManager_GetEventData(const BGSStoryEventManager *, unsigned);
extern void BGSStoryEventManager_BuildDisplayStringForEvent(BGSStoryEventManager *, char *, unsigned, const BGSStoryEvent &);
extern const char *BGSRegisteredStoryEvent_QName(const BGSRegisteredStoryEvent *);
extern int FormatTextBuffer(char *, size_t, const char *, ...);

class BGSStoryManager {
  char managerState[0x58];
  BSLog *pLog;
public:
  enum LOG_ENTRY_TYPE {
    StartEvent, TimedOutEvent, FinishedEvent, NodePassed, NodeFailed,
    MaxQuests, AlreadyRunning, WaitingForReset, RunOnce, AlreadyRunUnderNode,
    ResetNode, QuestPassed, QuestFailed, UnfilledAliases, TimedOutAliases
  };
  void AddLogEntry(LOG_ENTRY_TYPE aeType, const BGSStoryEvent *apEvent, BGSStoryManagerTreeForm *apForm,
                   BGSStoryManagerNodeBase *apParentForm, bool abConsumedEvent, float afTimePassed, float afTimeUntilReset);
};

// src: PC_PDB_2019 0x1407eebe0
void BGSStoryManager::AddLogEntry(LOG_ENTRY_TYPE aeType, const BGSStoryEvent *apEvent, BGSStoryManagerTreeForm *apForm,
                                  BGSStoryManagerNodeBase *apParentForm, bool abConsumedEvent, float afTimePassed, float afTimeUntilReset) {
  if (!bEnableStoryManagerLogging_uValue_str || !apEvent || (iStoryManagerLoggingEvent_uValue_str != -1 && static_cast<unsigned>(iStoryManagerLoggingEvent_uValue_str) != apEvent->eventIndex))
    return;
  char cbuf[1024];
  cbuf[0] = 0;
  char cparentDashes[260];
  unsigned depth = 0;
  for (BGSStoryManagerNodeBase *parent = apParentForm; parent; parent = parent->pParent)
    ++depth;
  for (unsigned i = 0; i < depth; ++i)
    cparentDashes[i] = '-';
  cparentDashes[depth] = 0;
  switch (aeType) {
  case StartEvent: {
    char peventbuf[1024];
    unsigned eventIndex = apEvent->eventIndex;
    const BGSRegisteredStoryEvent *eventData = BGSStoryEventManager_GetEventData(&BSTSingletonImplicit_BGSStoryEventManager_QInstance(), eventIndex);
    BGSStoryEventManager_BuildDisplayStringForEvent(&BSTSingletonImplicit_BGSStoryEventManager_QInstance(), peventbuf, sizeof(peventbuf), *apEvent);
    unsigned eventID = apEvent->eventID;
    FormatTextBuffer(cbuf, sizeof(cbuf), "Started processing event %08X: %s - %s\r\n", eventID, BGSRegisteredStoryEvent_QName(eventData), peventbuf);
    break;
  }
  case TimedOutEvent: {
    char peventbuf[1024];
    BGSStoryEventManager_BuildDisplayStringForEvent(&BSTSingletonImplicit_BGSStoryEventManager_QInstance(), peventbuf, sizeof(peventbuf), *apEvent);
    FormatTextBuffer(cbuf, sizeof(cbuf), "Timed out processing event\r\n");
    break;
  }
  case FinishedEvent: {
    char peventbuf[1024];
    BGSStoryEventManager_BuildDisplayStringForEvent(&BSTSingletonImplicit_BGSStoryEventManager_QInstance(), peventbuf, sizeof(peventbuf), *apEvent);
    FormatTextBuffer(cbuf, sizeof(cbuf), "Finished process event.\r\n");
    break;
  }
  case NodePassed: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sNode '%s' passed\r\n", cparentDashes, apForm->GetFormEditorID());
    break;
  }
  case NodeFailed: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sNode '%s' failed conditions\r\n", cparentDashes, apForm->GetFormEditorID());
    break;
  }
  case AlreadyRunning: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sQuest '%s' under Node '%s' is already running\r\n", cparentDashes, apForm->GetFormEditorID(), apParentForm->GetFormEditorID());
    break;
  }
  case WaitingForReset: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sQuest '%s' under Node '%s' waiting for reset (%4.2f/%4.2f hours)\r\n", cparentDashes, apForm->GetFormEditorID(), apParentForm->GetFormEditorID(), afTimePassed * 24.0f, afTimeUntilReset * 24.0f);
    break;
  }
  case RunOnce: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sQuest '%s' under Node '%s' has already been run and cannot be run again.\r\n", cparentDashes, apForm->GetFormEditorID(), apParentForm->GetFormEditorID());
    break;
  }
  case AlreadyRunUnderNode: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sQuest '%s' under Node '%s' has already been run and cannot be run again because it is under a do all before repeating node.\r\n", cparentDashes, apForm->GetFormEditorID(), apParentForm->GetFormEditorID());
    break;
  }
  case ResetNode: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sNode '%s' is flagged as do all before repeating and is resetting after failing to pick a quest.\r\n", cparentDashes, apForm->GetFormEditorID());
    break;
  }
  case MaxQuests: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sNode '%s' has reached its maximum number of running quests\r\n", cparentDashes, apForm->GetFormEditorID());
    break;
  }
  case QuestPassed: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sQuest '%s' passed %s\r\n", cparentDashes, apForm->GetFormEditorID(), abConsumedEvent ? "(ate event)" : "(shared event)");
    break;
  }
  case QuestFailed: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sQuest '%s' failed conditions\r\n", cparentDashes, apForm->GetFormEditorID());
    break;
  }
  case UnfilledAliases: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sQuest '%s' failed to fill aliases\r\n", cparentDashes, apForm->GetFormEditorID());
    break;
  }
  case TimedOutAliases: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sQuest '%s' timed out filling aliases\r\n", cparentDashes, apForm->GetFormEditorID());
    break;
  }
  }
  if (strlen(cbuf)) {
    if (!pLog)
      pLog = new BSLog("StoryManager", "Logs/StoryManager", true, 4, 2048);
    pLog->WriteEntry(cbuf, false);
  }
}
}   // namespace ns_BGSStoryManager_AddLogEntry

// @f4 0x142a6b050  shared/radiant story/BGSStoryManager.cpp:28
namespace ns_init_bEnableStoryManagerLogging {
// src: PC_PDB_2019 0x142a6b050: bEnableStoryManagerLogging. One definition, two functions: its dynamic initializer 0x142a6b050 and its atexit
// destructor 0x142bc1fd0.
SettingT<INIPrefSettingCollection> bEnableStoryManagerLogging("bEnableStoryManagerLogging:General", false);
}   // namespace ns_init_bEnableStoryManagerLogging

// @f4 0x142a6b130  shared/radiant story/BGSStoryManager.cpp:29
namespace ns_init_iStoryManagerLoggingEvent {
// src: PC_PDB_2019 0x142a6b130: iStoryManagerLoggingEvent. One definition, two functions: its dynamic initializer 0x142a6b130 and its atexit
// destructor 0x142bc2010.
SettingT<INIPrefSettingCollection> iStoryManagerLoggingEvent("iStoryManagerLoggingEvent:General", -1);
}   // namespace ns_init_iStoryManagerLoggingEvent

// @f4 0x142bc1fd0
namespace ns_atexit_bEnableStoryManagerLogging {
// src: PC_PDB_2019 0x142a6b050: bEnableStoryManagerLogging. One definition, two functions: its dynamic initializer 0x142a6b050 and its atexit
// destructor 0x142bc1fd0.
SettingT<INIPrefSettingCollection> bEnableStoryManagerLogging("bEnableStoryManagerLogging:General", false);
}   // namespace ns_atexit_bEnableStoryManagerLogging

// @f4 0x142bc2010
// src: PC_PDB_2019 0x142a6b130: iStoryManagerLoggingEvent. One definition, two functions: its dynamic initializer 0x142a6b130 and its atexit
// destructor 0x142bc2010.
SettingT<INIPrefSettingCollection> iStoryManagerLoggingEvent("iStoryManagerLoggingEvent:General", -1);
