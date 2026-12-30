#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <string.h>
#include "shared/HandleManager.h"

template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned v = 0) { value = v; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class BSHandleRefObject : public NiRefObject {
public:
  virtual void DeleteThis() throw();
  void Release() {
    unsigned n = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(n & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  void DecRefCount() { Release(); }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  void Assign(T *p) {
    T *old = ptr;
    if (old != p) {
      if (p)
        p->IncRefCount();
      ptr = p;
      if (old)
        old->DecRefCount();
    }
  }
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Assign(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        handle.value = 0;
        out.Assign(0);
      }
    } else
      out.Assign(0);
    return out.ptr != 0;
  }
};

class ConsoleLog {
public:
  char logData[0x18];
  bool bUseConsoleOverlay;
  void PrintLine(const char *, ...) throw();
};
extern ConsoleLog *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
class Main {
public:
  static void DoBeforeNewOrLoad() throw();
};
namespace InterfaceStrings {
const BSFixedString &QConsole() throw();
}
class UI {
public:
  bool GetMenuOpen(const BSFixedString &) throw();
};
extern UI *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern RefHandle Console_hPickRef;
class ScriptCompiler;
extern ScriptCompiler *Console_pCompiler;
extern bool Main_bGameDataLoaded;
enum COMPILER_NAME { ScriptCompilerName, ConsoleCompilerName };
class ScriptLocals {
public:
  ~ScriptLocals() throw();
  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
};
class Script : public TESForm {
public:
  char scriptHeader[0x18];
  char *pText;
  char scriptData[0x40];
  virtual ~Script() throw();
  bool CompileAndRun(ScriptCompiler *, COMPILER_NAME, TESObjectREFR *) throw();
  bool CompilePartialScript(ScriptCompiler *, COMPILER_NAME,
                            TESObjectREFR *) throw();
  ScriptLocals *CloneLocals() throw();
};
struct QueuedCommand {
  Script command, condition;
};
template <class T>
class CommandArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  T *begin() const {
    T *first = static_cast<T *>(data);
    if (!size)
      first = 0;
    return first;
  }
  T *end() const { return empty() ? 0 : static_cast<T *>(data) + size; }
  void Clear() {
    T *item = static_cast<T *>(data);
    if (item) {
      unsigned count = size;
      for (unsigned i = 0; i < count; ++i, ++item)
        item->~T();
      size = 0;
    }
  }
};
extern CommandArray<QueuedCommand> Console_QueuedCommandArray;
class TESObjectCELL : public TESForm {
public:
  char cellData[0x24];
  unsigned char cCellState;
};
struct GridCell {
  TESObjectCELL *pCell;
};
class GridCellArray {
public:
  char gridData[0x10];
  unsigned iDimension;
  GridCell *Get(unsigned, unsigned) const throw();
};
struct CommandVisitor {
  CommandVisitor(Script &s, ScriptLocals *&v, char (&p)[1024])
      : command(s), variables(v), text(p) {}
  Script &command;
  ScriptLocals *&variables;
  char (&text)[1024];
};
extern int TESObjectCELL_ForEachReference_lambda_059ee313(TESObjectCELL *, const CommandVisitor &) throw();
class TES {
public:
  char worldData[0x18];
  GridCellArray *pGridCells;
  char gridState[0x58 - 0x20];
  TESObjectCELL *pInteriorCell;
  TESObjectCELL *GetSkyCell() const throw();
  __forceinline void ForEachCell(const CommandVisitor &visitor,
                                 TESObjectCELL *interior) {
    if (interior) {
      TESObjectCELL_ForEachReference_lambda_059ee313(interior, visitor);
    } else {
      GridCellArray *grid = pGridCells;
      int result = 1;
      for (unsigned x = 0; x < grid->iDimension && result == 1; ++x) {
        for (unsigned y = 0; y < grid->iDimension && result == 1; ++y) {
          TESObjectCELL *cell = grid->Get(x, y)->pCell;
          if (cell && cell->cCellState == 8)
            result = TESObjectCELL_ForEachReference_lambda_059ee313(cell, visitor);
        }
      }
      if (result == 1) {
        TESObjectCELL *sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
          TESObjectCELL_ForEachReference_lambda_059ee313(sky, visitor);
      }
    }
  }
};
extern TES *tes_2;
class Console {
public:
  static void ExecuteQueuedCommand() throw();
};
// src: PC_PDB_2019 0x14125b780
void Console::ExecuteQueuedCommand() throw() {
  if (!Console_pCompiler || !Console_QueuedCommandArray.size)
    return;
  if (!Main_bGameDataLoaded)
    Main::DoBeforeNewOrLoad();
  UI *ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
  ConsoleLog *log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
  log->bUseConsoleOverlay = !ui->GetMenuOpen(InterfaceStrings::QConsole());
  for (QueuedCommand &queued : Console_QueuedCommandArray) {
    if (!queued.condition.pText) {
      NiPointer<TESObjectREFR> sppickRef;
      BSPointerHandleManagerInterface<
          TESObjectREFR, HandleManager>::GetSmartPointer(Console_hPickRef,
                                                         sppickRef);
      queued.command.CompileAndRun(Console_pCompiler, ConsoleCompilerName,
                                   sppickRef.ptr);
    } else {
      char pcommand[1024];
      strcpy_s(pcommand, sizeof(pcommand), queued.command.pText);
      for (unsigned i = 0; i < strlen(pcommand); ++i)
        pcommand[i] = pcommand[i] == '\n' ? ';' : pcommand[i];
      if (queued.condition.pText &&
          static_cast<unsigned>(strlen(queued.condition.pText)) &&
          !queued.condition.CompilePartialScript(Console_pCompiler,
                                                 ScriptCompilerName, 0)) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Invalid ForEach command");
        continue;
      }
      ScriptLocals *pscriptVariables = queued.condition.CloneLocals();
      TES *world = tes_2;
      TESObjectCELL *interior = world->pInteriorCell;
      world->ForEachCell(
          CommandVisitor(queued.command, pscriptVariables, pcommand), interior);
      delete pscriptVariables;
    }
  }
  BSTSingletonSDMBase_pinstanceS_ConsoleLog->bUseConsoleOverlay = false;
  Console_QueuedCommandArray.Clear();
}
