// Functions of shared/formcomponents/TESReactionForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"

// @f4 0x140165600  shared/formcomponents/TESReactionForm.cpp:82
namespace ns_TESReactionForm_FreeReactionList {
// addr: 0x140165600
// src: PC_PDB_2019 0x140165600 (TESReactionForm::FreeReactionList)
struct GROUP_REACTION { static void operator delete(void* p); };
extern __declspec(thread) int32_t etMemContextS; // src: reasoned (memory context id)
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(char* mgr, uint32_t* state);
void MemoryManager_Deallocate(char* mgr, void* p, bool b);
struct ReactionList : BSSimpleList<GROUP_REACTION*> {
  void BSSimpleList_GROUP_REACTION_RemoveAll(void* a, void* b);
  ~ReactionList() { BSSimpleList_GROUP_REACTION_RemoveAll(0, 0); }
  static void operator delete(void* p);
  void PopHead()
  {
    if (m_pkNext) {
      ReactionList* node = static_cast<ReactionList*>(m_pkNext);
      m_pkNext = node->m_pkNext;
      m_item = node->m_item;
      node->m_pkNext = 0;
      delete node;
    } else {
      m_item = 0;
    }
  }
};
struct MemCtxScope { int32_t saved; MemCtxScope(int32_t v) { saved = etMemContextS; etMemContextS = v; } ~MemCtxScope() { etMemContextS = saved; } }; // src: reasoned
static inline void MemFree(void* p) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false); }
inline void GROUP_REACTION::operator delete(void* p) { MemFree(p); }
inline void ReactionList::operator delete(void* p) { MemFree(p); }
class TESReactionForm {
public:
  void* vt0; ReactionList m_reactionList; uint8_t m_cGroupFormType;
  void TESReactionForm_FreeReactionList();
};
void TESReactionForm::TESReactionForm_FreeReactionList()
{
  MemCtxScope scope(0x62);
  while (m_reactionList.m_item) {
    delete m_reactionList.m_item;
    m_reactionList.PopHead();
  }
}
}   // namespace ns_TESReactionForm_FreeReactionList

// @f4 0x140165850  shared/formcomponents/TESReactionForm.cpp:1209
namespace ns_TESReactionForm_SetReaction {
extern __declspec(thread) unsigned int etMemContextS;
extern void operator_delete_BGSAIWorldLocation(void *apPtr);
extern void BSSimpleList_GROUP_REACTION_Remove(void *self, struct GROUP_REACTION *const &item, void *apDeallocateFn, void *apArg);

struct MemoryContext {
  unsigned int previous;
  explicit MemoryContext(unsigned int id) : previous(etMemContextS) { etMemContextS = id; }
  ~MemoryContext() { etMemContextS = previous; }
};

class TESForm;
struct GROUP_REACTION {
  TESForm *pForm;
  int iReaction;
  int iFightReaction;
  static void *operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
  static void operator delete(void *p) { operator_delete_BGSAIWorldLocation(p); }
};
typedef BSSimpleList<GROUP_REACTION *> ReactionList;
struct ReactionNode : ReactionList {
  static void *operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
  explicit ReactionNode(GROUP_REACTION *item) {
    m_item = item;
    m_pkNext = 0;
  }
};

class TESReactionForm {
public:
  virtual ~TESReactionForm();
  ReactionList m_reactionList;
  unsigned char m_cGroupFormType;
  void SetReaction(TESForm *apForm, int aiReaction);
};

// src: PC_PDB_2019 0x140165850
void TESReactionForm::SetReaction(TESForm *apForm, int aiReaction) {
  MemoryContext scope(0x62);
  if (!apForm)
    return;
  for (ReactionList *iter = &m_reactionList; iter && iter->m_item; iter = iter->m_pkNext) {
    GROUP_REACTION *fr = iter->m_item;
    if (fr->pForm == apForm) {
      GROUP_REACTION *old = fr;
      if (aiReaction == 0 && fr->iFightReaction == 0) {
        BSSimpleList_GROUP_REACTION_Remove(&m_reactionList, fr, 0, 0);
        delete old;
      } else {
        fr->iReaction = aiReaction;
      }
      return;
    }
  }
  if (aiReaction) {
    GROUP_REACTION *fr = new GROUP_REACTION;
    fr->pForm = apForm;
    fr->iReaction = aiReaction;
    ReactionList *tail = &m_reactionList;
    while (tail->m_pkNext)
      tail = tail->m_pkNext;
    if (tail->m_item)
      tail->m_pkNext = new ReactionNode(fr);
    else
      tail->m_item = fr;
  }
}
}   // namespace ns_TESReactionForm_SetReaction
