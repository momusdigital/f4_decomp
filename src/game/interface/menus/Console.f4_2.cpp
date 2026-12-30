// Functions of game/interface/menus/Console in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include <string.h>
#include "NiPoint3.h"
#include <intrin.h>
#include "shared/ConsoleLog.h"
#include "TESForm.h"
#include "types/NiCamera.h"
#include "types/UI.h"
#include "types/BSPortalGraph.h"
#include "types/NiPick.h"

// @f4 0x14125bfc0  game/interface/menus/Console.cpp:1254
namespace ns_Console_CalculateConsolePickRefs {
class BSFixedString;

extern const char *BSFixedString_QString(const BSFixedString *);
class BSFixedString {
public:
  BSFixedString(const char *);
  ~BSFixedString();
  const char *data;
  const char *DisplayName() const {
    const char *p = BSFixedString_QString(this);
    return p && *p ? BSFixedString_QString(this) : "UNNAMED";
  }
};
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  long refCount;
  BSFixedString name;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&refCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};
struct ScenePointer {
  NiAVObject *ptr;
  void operator=(NiAVObject *p) {
    NiAVObject *old = ptr;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      ptr = p;
      if (old)
        old->DecRefCount();
    }
  }
};
class NiPick {
public:
  NiPick(unsigned, unsigned);
  ~NiPick();
  int m_ePickType, m_eSortType, m_eIntersectType, m_eCoordinateType;
  bool m_bFrontOnly;
  bool m_bObserveAppCullFlag;
  ScenePointer m_spRoot;
  struct Record {
    NiAVObject *object;
  };
  struct Results {
    void *allocator;
    Record **data;
    unsigned storageState[2];
    unsigned m_uiValidResults;
  } m_pickResults;
  Record *m_pLastAddedRecord;
  bool m_bReturnTexture, m_bReturnNormal, m_bReturnSmoothNormal, m_bReturnColor;
};
class BSSceneGraph {
public:
  char state[0x140];
  NiCamera *camera;
};
class SceneRoot {
public:
  char state[0x20];
  NiAVObject *root;
};
class TESObjectREFR;
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle() : H() {}
  BSPointerHandle(const BSPointerHandle &rhs) { value = rhs.value; }
  operator unsigned() const { return value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  RefHandle GetHandle();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
};
struct Cursor {
  char state[0x24];
  long x, y;
};
struct CameraSettings {
  char viewState[0x168];
  float fov;
};
struct World {
  char worldState[0x128];
  NiAVObject **children;
  unsigned short capacity, limit;
  char graphState[0x238 - 0x134];
  BSPortalGraph *graph;
};
extern World *BSShaderManager_St;
extern Cursor *BSTSingletonSDMBase_pinstanceS_MenuCursor;
extern UI *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern SceneRoot *tes_2;
extern CameraSettings *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern BSSceneGraph *Main_spWorldRoot;
extern unsigned BSGraphics_gState_uiBackBufferWidth, BSGraphics_gState_uiBackBufferHeight, Console_iCurrentPickIndex;
extern ConsoleLog *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern ScenePointer Console_spNonRefPick3D;
extern const BSFixedString &InterfaceStrings_QConsole();
extern bool UI_GetMenuOpen_BSFixedString(UI *, const BSFixedString &);
extern void BSShaderUtil_SetCameraFOV_BSSceneGraph(BSSceneGraph *, float, bool, NiCamera *, bool);
extern bool NiCamera_WindowPointToRay(const NiCamera *, long, long, NiPoint3 &, NiPoint3 &,
                          float, float);
extern bool NiPick_PickObjects(NiPick *, const NiPoint3 &, const NiPoint3 &, bool);
extern unsigned BSPortalGraph_GetAlwaysRenderArrayCount(const BSPortalGraph *);
extern NiAVObject *BSPortalGraph_GetAlwaysRenderAt(const BSPortalGraph *, unsigned);
extern TESObjectREFR *TESObjectREFR_FindReferenceFor3D(NiAVObject *);
extern NiAVObject *BSFadeNode_FindParentFadeNode(NiAVObject *);

extern void ConsoleLog_PrintLine(ConsoleLog *, const char *, ...);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);
extern bool BSTArrayBase_InsertUninitialized(BSTArrayBase *, void *, void *, unsigned, unsigned,
                          unsigned);
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
struct HandleAllocatorFunctor {
  const void **vtable;
  BSTArrayHeapAllocator *allocator;
  HandleAllocatorFunctor(BSTArrayHeapAllocator *p)
      : vtable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(p) {}
  ~HandleAllocatorFunctor() throw() { vtable = BSTArrayBase_IAllocatorFunctor_vftable; }
};

class HandleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  HandleArray() {
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(this);
  }
  ~HandleArray() {
    Clear();
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
  void Clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  void Append(const RefHandle &handle) {
    unsigned index;
    {
      HandleAllocatorFunctor f(this);
      index = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(f),
                               capacity, sizeof(handle));
    }
    if (index != -1)
      new (static_cast<RefHandle *>(data) + index) RefHandle(handle);
  }
  bool Find(const RefHandle &key, int &index) const {
    index = -1;
    bool found = false;
    if (!size)
      index = 0;
    else {
      int lo = 0, hi = size - 1;
      while (lo <= hi && index == -1) {
        unsigned middle = lo + ((hi - lo) >> 1);
        const RefHandle &value = static_cast<RefHandle *>(data)[middle];
        if (key <= value) {
          if (value > key)
            hi = middle - 1;
          else {
            index = middle;
            found = true;
          }
        } else
          lo = middle + 1;
      }
      if (index == -1)
        index = lo;
    }
    return found;
  }
  int FindIndex(const RefHandle &key) const {
    int index;
    return Find(key, index) ? index : -1;
  }
  void InsertSorted(const RefHandle &key) {
    int index;
    Find(key, index);
    if (index != -1) {
      bool ok;
      {
        HandleAllocatorFunctor f(this);
        ok = BSTArrayBase_InsertUninitialized(this, &f, data, capacity, index, 4);
      }
      if (ok)
        new (static_cast<RefHandle *>(data) + (unsigned)index) RefHandle(key);
    }
  }
};
extern HandleArray Console_ConsolePickRefs;
class Console {
public:
  static void CalculateConsolePickRefs();
};
// src: PC_PDB_2019 0x14125bfc0
void Console::CalculateConsolePickRefs() {

  if (!tes_2)
    return;
  NiPick activatePick(0, 8);
  activatePick.m_bObserveAppCullFlag = true;
  activatePick.m_spRoot = tes_2->root;
  activatePick.m_eSortType = ::NiPick::SORT;
  UI *ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
  bool open = UI_GetMenuOpen_BSFixedString(ui, InterfaceStrings_QConsole());
  BSShaderUtil_SetCameraFOV_BSSceneGraph(Main_spWorldRoot, BSTSingletonSDMBase_pinstanceS_PlayerCamera->fov, false, 0, false);
  unsigned height = BSGraphics_gState_uiBackBufferHeight, width = BSGraphics_gState_uiBackBufferWidth;
  NiPoint3 origin, dir;
  long x, y;
  if (open) {
    x = BSTSingletonSDMBase_pinstanceS_MenuCursor->x;
    y = BSTSingletonSDMBase_pinstanceS_MenuCursor->y;
  } else {
    x = width / 2;
    y = height / 2;
  }
  NiCamera_WindowPointToRay(Main_spWorldRoot->camera, x, y, origin, dir, (float)width,
                (float)height);
  Console_ConsolePickRefs.Clear();
  Console_iCurrentPickIndex = 0;
  Console_spNonRefPick3D = 0;
  HandleArray addedPicks;
  NiPick_PickObjects(&activatePick, origin, dir, false);
  if (BSShaderManager_St->graph) {
    NiAVObject *old = activatePick.m_spRoot.ptr;
    unsigned count = BSPortalGraph_GetAlwaysRenderArrayCount(BSShaderManager_St->graph);
    World *world = BSShaderManager_St;
    for (unsigned i = 0; i < count; ++i) {
      activatePick.m_spRoot = BSPortalGraph_GetAlwaysRenderAt(world->graph, i);
      NiPick_PickObjects(&activatePick, origin, dir, true);
    }
    for (unsigned i = 0; i < world->limit; ++i) {
      NiAVObject *object = world->children[i];
      if (object &&
          (object->name.data == BSFixedString("MultiBoundNode Node").data ||
           object->name.data == BSFixedString("Portal-shared Node").data)) {
        activatePick.m_spRoot = object;
        NiPick_PickObjects(&activatePick, origin, dir, true);
      }
    }
    activatePick.m_spRoot = old;
  }
  if (activatePick.m_pickResults.m_uiValidResults) {
    for (unsigned i = 0; i < activatePick.m_pickResults.m_uiValidResults; ++i) {
      NiAVObject *object = activatePick.m_pickResults.data[i]->object;
      if (!object)
        continue;
      if (TESObjectREFR *found = TESObjectREFR_FindReferenceFor3D(object)) {
        NiPointer<TESObjectREFR> ref(found);

        RefHandle hrefr = ref->GetHandle();
        if (hrefr && addedPicks.FindIndex(hrefr) == -1) {
          Console_ConsolePickRefs.Append(hrefr);
          addedPicks.InsertSorted(hrefr);
        }

      } else if (!i) {
        NiAVObject *fade = BSFadeNode_FindParentFadeNode(object);
        if (fade) {
          ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog,
                        "Picked Non Ref AV Object: '%s' under fade node '%s'",
                        object->name.DisplayName(), fade->name.DisplayName());
        } else {
          const char *name = BSFixedString_QString(&object->name);
          ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Picked Non Ref AV Object: '%s'",
                        name && *name ? "UNNAMED"
                                      : BSFixedString_QString(&object->name));
        }
        Console_spNonRefPick3D = fade ? fade : object;
      }
    }
  }
}
}   // namespace ns_Console_CalculateConsolePickRefs
