// Functions of game/interface/hud/HUDCompass in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include <memory>
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "TESObjectREFR.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/ScaleformHeap.h"
#include "BSTEventSink.h"
#include "shared/BSGFxDisplayObject.h"
#include "shared/BSTValueEventSink.h"
#include "shared/ShowingLongSubtitleEvent.h"
#include "BSTEventSource.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/HUDCompassDirectionMarker.h"
#include "types/HUDModeInitParams.h"
#include "types/ApplyColorUpdateEvent.h"

// @f4 0x140a1be10  game/interface/hud/HUDCompass.cpp:123
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_HUDCompassBase_ProcessCompassMarkerFunctor {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS


namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  typedef T value_type;
  class iterator {
  public:
    iterator(T *apItem) : pItem(apItem) {}
    ~iterator() {}
    T &operator*() const { return *pItem; }
    iterator &operator++() {
      ++pItem;
      return *this;
    }
    bool operator!=(const iterator &arOther) const { return pItem != arOther.pItem; }
    T *pItem;
  };

  explicit BSTArray(uint32_t auiReserve) {
    InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserve, sizeof(T));
  }
  ~BSTArray() {
    if (this->data) {
      this->Deallocate();
      size = 0;
    }
  }

  T *GetData() { return static_cast<T *>(this->data); }
  __forceinline iterator begin() {
return iterator(!size ? 0 : GetData());
  }
  __forceinline iterator end() {
return iterator(!size ? 0 : GetData() + size);
  }
  T &back() { return GetData()[size - 1]; }
  void pop_back() { --size; }
  uint32_t AddSlot() {
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    return AddUninitialized(functor, this->QAllocSize(), sizeof(T));
  }
  __forceinline void Add(const T &arItem) {
    uint32_t uiIndex = AddSlot();
    if (uiIndex != 0xffffffff)
      new (GetData() + uiIndex) T(arItem);
  }
  __forceinline void push_back(const T &arItem) {
    uint32_t uiIndex = AddSlot();
    new (GetData() + uiIndex) T(arItem);
  }
  __forceinline iterator erase(iterator aWhere) {
    uint32_t uiIndex = static_cast<uint32_t>(aWhere.pItem - GetData());
    uint32_t uiRemaining = size - uiIndex - 1;
    uint32_t uiMoved = uiRemaining < 1 ? uiRemaining : 1;
    MoveItems(GetData(), uiIndex, size - uiMoved, uiMoved, sizeof(T));
    --size;
    if (!size)
      return iterator(0);
    return iterator(GetData() + uiIndex);
  }
  // Name not in the PDB facts for this function: the listing shows a visit loop with a stop result compared to 1
  // and an erase when the visitor asks for removal; the conditional-temporary flag needs the end() temporary here.
  template <class Functor> __forceinline void ForEachRemovable(Functor &arFunctor) {
    iterator it = begin();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (it != end() && eResult == BSContainer::kContinue) {
      bool bRemove;
      eResult = arFunctor(*it, bRemove);
      if (bRemove)
        it = erase(it);
      else
        ++it;
    }
  }
};

class ScrapHeap;

// The arena destructor for the scrap instance has no map name; its kept copy is 0x140a1eb00.
extern void BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_dtor(void *apArena);

template <class T, class Alloc, int N> class BSTObjectArena : public Alloc {
public:
  struct Page {
    T Items[N];
    Page *pNext;
  };
  struct iterator {
    T *pItem;
    Page *pPage;
    iterator(T *apItem, Page *apPage) : pItem(apItem), pPage(apPage) {}
    T &operator*() const { return *pItem; }
    bool operator!=(const iterator &arOther) const { return pItem != arOther.pItem; }
    iterator &operator++() {
      if (++pItem >= pPage->Items + N) {
        pPage = pPage->pNext;
        if (pPage)
          pItem = pPage->Items;
      }
      return *this;
    }
  };

  BSTObjectArena() {
    pHead = 0;
    ppTail = &pHead;
    pCurr = 0;
    pAvail = 0;
    pCurrAddPos = 0;
    pCurrHeadPos = 0;
    Size = 0;
  }
  ~BSTObjectArena() { BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_dtor(this); }

  template <class DestAlloc, int DestN>
  void CopyTo(BSTObjectArena<T, DestAlloc, DestN> &arDestObjectArena) const;

  iterator end() const {
    T *pLimit = pCurrAddPos;
    if (pCurr && pLimit >= pCurr->Items + N && pCurr->pNext)
      pLimit = pCurr->pNext->Items;
    return iterator(pLimit, 0);
  }
  iterator begin() const {
    return pCurrHeadPos == pCurrAddPos ? end() : iterator(pHead ? pCurrHeadPos : 0, pHead);
  }

  Page *pHead;
  Page **ppTail;
  Page *pCurr;
  Page *pAvail;
  // PDB: char *pCurrAddPos, *pCurrHeadPos. Typed T* here: the listing compares and steps them as item pointers.
  T *pCurrAddPos;
  T *pCurrHeadPos;
  unsigned int Size;
};


class HUDMarkerData {
public:
  // Enumerator names are guesses; the listing only shows values 1 and 2 selecting the quest pool.
  enum MarkerIconTypes { kMarkerIcon_None, kMarkerIcon_Quest, kMarkerIcon_QuestDoor };
  bool IsMatchFor(const HUDMarkerData &arRHS) const;
  // Helper name is ours: the listing tests (eMarkerIconType - 1) <= 1 at three sites.
  bool IsQuestMarker() const {
    return eMarkerIconType == kMarkerIcon_Quest || eMarkerIconType == kMarkerIcon_QuestDoor;
  }

  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hMarkerTarget;
  NiPoint3 tMarkerLocation;
  NiPoint2 MovieCoords;
  float fHeading;
  float fDistanceToPlayerSqr;
  float fMarkerDisplayDistance;
  MarkerIconTypes eMarkerIconType;
  // PDB: enums RelativeMarkerHeight, MapMarkerSubCategories, MARKER_TYPE; not read here, kept as their 4-byte storage.
  unsigned int eRelativeMarkerHeight;
  unsigned int eMapMarkerSubCategories;
  unsigned int eMapMarkerType;
  bool bShowFloatingQuestMarker;
  bool bHostile;
};

namespace Scaleform {
namespace GFx {
class Value {
public:
  class ObjectInterface {
  public:
    void ObjectRelease(Value *val, void *pobj);
  };
  ObjectInterface *pObjectInterface;
  unsigned Type;
  void *mValue;
  unsigned __int64 DataAux;
  bool IsManaged() const { return ((Type >> 6) & 1) != 0; }
  ~Value() {
    if (IsManaged()) {
      pObjectInterface->ObjectRelease(this, mValue);
      pObjectInterface = 0;
    }
    Type = 0;
  }
};
} // namespace GFx
} // namespace Scaleform

class BSFixedStringCS {
public:
  ~BSFixedStringCS();
  const void *pData;
};

extern ScaleformHeap *Scaleform_Memory_pGlobalHeap;

// Member record of DisplayObjectInit (0x28 bytes: Scaleform string node reference, then a Value); names are ours,
// the layout is what the inlined destructor loop in the listing walks.
struct StringNodeRef {
  unsigned __int64 node;
  ~StringNodeRef() {
    void *object = reinterpret_cast<void *>(node & ~3ull);
    if (_InterlockedDecrement(reinterpret_cast<long *>(static_cast<char *>(object) + 8)) == 0)
      Scaleform_Memory_pGlobalHeap->Free(object);
  }
};
struct DisplayObjectMember {
  StringNodeRef name;
  Scaleform::GFx::Value value;
};

class BSGFxObject : public Scaleform::GFx::Value {
public:
  char functionHandler[24];
};

class HUDCompassMarker;

class BSGFxDisplayObject : public BSGFxObject {
public:
  // Layout from the listing (0x110 bytes; strings at +0xe0 and +0xe8, member array at +0xf8, count at +0x100).
  struct DisplayObjectInit {
    __declspec(align(16)) char InitDisplayInfo[224];
    BSFixedStringCS symbolName, instanceName;
    int depth;
    DisplayObjectMember *data;
    size_t size, capacity;
    DisplayObjectInit(const char *);
    __forceinline ~DisplayObjectInit() {
      DisplayObjectMember *member = data + size - 1;
      for (size_t i = size; i; --i, --member)
        member->~DisplayObjectMember();
      if (data)
        Scaleform_Memory_pGlobalHeap->Free(data);
    }
  };
  virtual ~BSGFxDisplayObject();
  template <class ArrayT, class InitT>
  typename ArrayT::value_type::element_type &AddChild(ArrayT &arArray, const InitT &arInit);

  BSGFxDisplayObject *pParentDisplayObject;
  unsigned __int64 InitialState;
};


// Only the child list at +0x90 is used; its member name is ours (no PDB layout for this class in the folder).
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
  char ShaderFX[56];
  BSTArray<BSGFxShaderFXTarget *> ShaderFXObjects;
  unsigned colors[2];
};

class HUDComponentBase : public BSGFxShaderFXTarget {
public:
  // Virtual slots 1 to 6 are not called here; slot 7 (vtable + 0x38) gates the whole update and returns bool.
  virtual void reserved1();
  virtual void reserved2();
  virtual void reserved3();
  virtual void reserved4();
  virtual void reserved5();
  virtual void reserved6();
  virtual bool IsVisible();
  // 72 bytes of HUDComponentBase state not touched here (PDB: HUDCompassBase members start at 248).
  char timerAndModes[56];
  float fFadePerSecond;
  char fadeState[12];
};

class HUDCompassMarkerBase : public BSGFxShaderFXTarget {
public:
  void UpdateCompassMarkerDisplay(float afCompassRadius, float afCompassDirection, float afCompassViewAngle);
  bool bShowHUDWarningColor;
};

class HUDCompassMarker : public HUDCompassMarkerBase {
public:
  void SetCompassMarkerData(const HUDMarkerData &arMarkerData);
  void SetCompassMarkerDataInvalid();
  HUDMarkerData CompassMarkerData;
};


struct CalculateCompassMarkersFunctor {
  BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48> HUDMarkerDataA;
  char CompassLocationIndices[24];
  unsigned int uiLocationUpdateIndex;
};

// Owner of the marker functor behind BSTSingletonSDMBase_pinstanceS_HUDDataModel: class name not known, only the two members used here.
struct HUDMarkerSource {
  char pad[0x1340];
  CalculateCompassMarkersFunctor CompassMarkers;
  BSSpinLock MarkerLock;
};
extern HUDMarkerSource *BSTSingletonSDMBase_pinstanceS_HUDDataModel;
// Compass view angle passed to UpdateCompassMarkerDisplay; the global has no map name.
extern float HUDCompassBase_CompassViewAngle_SC;

typedef BSTArray<HUDCompassMarker *, BSScrapArrayAllocator> MarkerPool;

// Stand-in for the visitor the game passes to the pool walk (its body is inlined in the listing): it writes the
// match and the found flag through references, which keeps both in memory as the listing has them.
struct MatchMarkerFunctor {
  MatchMarkerFunctor(const HUDMarkerData &arData, HUDCompassMarker *&arpMatch, bool &arbMatched)
      : rData(arData), rpMatch(arpMatch), rbMatched(arbMatched) {}
  BSContainer::ForEachResult operator()(HUDCompassMarker *&arpMarker, bool &arbRemove) const {
    arbRemove = false;
    if (arpMarker->CompassMarkerData.IsMatchFor(rData)) {
      rpMatch = arpMarker;
      arbRemove = true;
      rbMatched = true;
    }
    return arbRemove ? BSContainer::kStop : BSContainer::kContinue;
  }
  const HUDMarkerData &rData;
  HUDCompassMarker *&rpMatch;
  bool &rbMatched;
};

class HUDCompassBase : public HUDComponentBase {
public:
  typedef BSTArray<std::unique_ptr<HUDCompassMarker> > MarkerArray;

private:
  void ProcessCompassMarkerFunctor();
  void UpdateCompassDirection();

public:

  BSGFxShaderFXTarget CompassBar_mc;
  BSGFxShaderFXTarget CompassBGHolder_mc;
  BSGFxShaderFXTarget QuestMask_mc;
  BSGFxShaderFXTarget QuestMarkerHolder_mc;
  MarkerArray QuestMarkersA;
  BSGFxShaderFXTarget OtherMask_mc;
  BSGFxShaderFXTarget OtherMarkerHolder_mc;
  MarkerArray OtherMarkersA;
  BSTArray<std::unique_ptr<HUDCompassDirectionMarker> > DirectionMarkersA;
  float fCompassRadius;
  float fCompassDirection;
};

// src: PC_PDB_2019 0x140a1be10
void HUDCompassBase::ProcessCompassMarkerFunctor() {
  if (!IsVisible())
    return;
  BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48> markerDataA;
  {
    HUDMarkerSource *pSource = BSTSingletonSDMBase_pinstanceS_HUDDataModel;
    BSAutoLock<BSSpinLock> lock(pSource->MarkerLock);
    pSource->CompassMarkers.HUDMarkerDataA.CopyTo(markerDataA);
  }
  UpdateCompassDirection();

  unsigned int uiQuestCount = 0;
  unsigned int uiOtherCount = 0;
  for (auto it = markerDataA.begin(), itEnd = markerDataA.end(); it != itEnd; ++it) {
    if ((*it).IsQuestMarker())
      ++uiQuestCount;
    else
      ++uiOtherCount;
  }
  while (QuestMarkersA.size < uiQuestCount)
    ShaderFXObjects.Add(&QuestMarkerHolder_mc.AddChild(QuestMarkersA, DisplayObjectInit("CompassMarkerWidget")));
  while (OtherMarkersA.size < uiOtherCount)
    ShaderFXObjects.Add(&OtherMarkerHolder_mc.AddChild(OtherMarkersA, DisplayObjectInit("CompassMarkerWidget")));

  MarkerPool questMarkerPoolA(QuestMarkersA.size);
  for (std::unique_ptr<HUDCompassMarker> &rspMarker : QuestMarkersA)
    questMarkerPoolA.push_back(rspMarker.get());
  MarkerPool otherMarkerPoolA(OtherMarkersA.size);
  for (std::unique_ptr<HUDCompassMarker> &rspMarker : OtherMarkersA)
    otherMarkerPoolA.push_back(rspMarker.get());

  BSTArray<HUDMarkerData *, BSScrapArrayAllocator> unmatchedMarkerDataA(markerDataA.Size);
  for (auto it = markerDataA.begin(), itEnd = markerDataA.end(); it != itEnd; ++it) {
    HUDMarkerData &rData = *it;
    HUDCompassMarker *pMatch = 0;
    MarkerPool &rPool = rData.IsQuestMarker() ? questMarkerPoolA : otherMarkerPoolA;
    bool bMatched = false;
    MatchMarkerFunctor matchFunctor(rData, pMatch, bMatched);
    rPool.ForEachRemovable(matchFunctor);
    if (bMatched)
      pMatch->SetCompassMarkerData(rData);
    else
      unmatchedMarkerDataA.Add(&rData);
  }
  for (HUDMarkerData *pData : unmatchedMarkerDataA) {
    MarkerPool &rPool = pData->IsQuestMarker() ? questMarkerPoolA : otherMarkerPoolA;
    rPool.back()->SetCompassMarkerData(*pData);
    rPool.pop_back();
  }
  for (HUDCompassMarker *pMarker : questMarkerPoolA)
    pMarker->SetCompassMarkerDataInvalid();
  for (HUDCompassMarker *pMarker : otherMarkerPoolA)
    pMarker->SetCompassMarkerDataInvalid();
  for (std::unique_ptr<HUDCompassMarker> &rspMarker : QuestMarkersA)
    rspMarker->UpdateCompassMarkerDisplay(fCompassRadius, fCompassDirection, HUDCompassBase_CompassViewAngle_SC);
  for (std::unique_ptr<HUDCompassMarker> &rspMarker : OtherMarkersA)
    rspMarker->UpdateCompassMarkerDisplay(fCompassRadius, fCompassDirection, HUDCompassBase_CompassViewAngle_SC);
}
}   // namespace ns_HUDCompassBase_ProcessCompassMarkerFunctor
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140a1c990  game/interface/hud/HUDCompass.cpp:42
namespace ns_HUDCompass_ctor {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
};


// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name, bases and field names)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    virtual ~BSGFxShaderFXTarget();
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableVerticalGradient();

    uint8_t ShaderFX[0x38];                                  // +58
    PointerArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;     // +90
    HUDColorTypes eHUDColorType;                             // +A8
    BackgroundColorTypes eBackgroundColorType;               // +AC
};

// The HUD modes a part shows in.  src: PC_PDB_2019 (struct name)

// The base of the HUD's parts.  src: PC_PDB_2019 (class name and layout)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    uint8_t padB0[0x48];
};

// The alpha of the shaded objects.  src: reasoned
extern float real_3f800000;

// The HUD's modes.  src: PC_PDB_2019 (namespace name)
namespace nsHUDModes {
    // src: PC_PDB_2019 (bound name)
    const HUDModeInitParams& QCompassModesA();
}

// The base of the compass.  src: PC_PDB_2019 (class name); layout src: reasoned (two shaded objects at +F8 and +1A8)
class HUDCompassBase : public HUDComponentBase {
public:
    // src: PC_PDB_2019 (bound name)
    HUDCompassBase(const Scaleform::GFx::Value& parent, const char* path, const HUDModeInitParams& modes);

    BSGFxShaderFXTarget CompassBar;          // +F8
    BSGFxShaderFXTarget CompassBackground;   // +1A8
    uint8_t pad258[0x310];
};


// The compass.  src: PC_PDB_2019 (class name and field names)
class HUDCompass : public HUDCompassBase {
public:
    // src: PC_PDB_2019 (bound name)
    HUDCompass(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName);
    virtual ~HUDCompass();

    BSTValueEventSink<ShowingLongSubtitleEvent> ShowingLongSubtitle;   // +568
    bool TestWhetherSitWaitIsVisible;                                  // +580
};

// Builds the compass with its HUD modes: the bar shaded for the HUD and the background with a vertical gradient,
// both kept with the compass's shaded objects.
// src: PC_PDB_2019 0x140a1c990
HUDCompass::HUDCompass(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDCompassBase(arFlashObject, apMemberName, nsHUDModes::QCompassModesA())
{
    float alpha = real_3f800000;
    TestWhetherSitWaitIsVisible = false;
    CompassBar.CreateAndSetFiltersToHUD(kGameplayHUDColor, alpha);
    ShaderFXObjectsA.push_back(&CompassBar);
    CompassBackground.EnableShadedBackground(kBackgroundColor_HUD, real_3f800000);
    CompassBackground.EnableVerticalGradient();
    ShaderFXObjectsA.push_back(&CompassBackground);
}
}   // namespace ns_HUDCompass_ctor

// @f4 0x140a1d1e0  bsmenu/components/BSGFxDisplayObject.h:72
namespace ns_BSGFxDisplayObject_AddChild_HUDCompassMarker {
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

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

namespace Scaleform {
namespace GFx {

// A movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateString  src: PC_PDB_2019 (bound name)
    void CreateString(class Value* value, const char* string);
};

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Number = 5,
        VTC_ManagedBit = 0x40,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;

protected:
    // Leaves the value unset, for the game's GFxValue, whose constructor does not initialise it.  src: reasoned
    // (the game's code stores nothing before passing a new GFxValue to GetChildElement)
    struct NoInit {};
    Value(NoInit) {}
};

}  // namespace GFx
}  // namespace Scaleform

// The game's handle on a movie value.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    GFxValue() : Scaleform::GFx::Value(NoInit()) {}
};

// GetChildElement  // src: PC_PDB_2019 0x1420f0dc0
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

// A movie object the game holds (0x38 bytes: the value and its display data).  src: PC_PDB_2019 (class name);
// size src: reasoned (BSTSmallArrayHeapAllocator<0x118> holds five)
class BSGFxObject : public GFxValue {
public:
    // The game's heap for its movie objects.  src: reasoned (the allocation in make_unique_ptr)
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

    // Makes a T from the argument and gives it to the pointer.  src: PC_PDB_2019 (bound name)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);

    // BSGFxObject::BSGFxObject  // src: PC_PDB_2019 (bound name)
    BSGFxObject(const Scaleform::GFx::Value& value);
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
    // BSGFxObject::GetMemberFloat  // src: PC_PDB_2019 0x1420f1020
    float GetMemberFloat(const char* name) const;
    // BSGFxObject::GetParentMovie  // src: PC_PDB_2019 (bound name)
    Scaleform::GFx::Movie& GetParentMovie();
    // BSGFxObject::Invoke  src: PC_PDB_2019 (bound name)
    bool Invoke(const char* name, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, uint32_t argCount);

    uint8_t displayData[0x18];
};

// A display object of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned (the vtable store at +0, the
// movie object at +8)
class BSGFxDisplayObject : public BSGFxObject {
public:
    // How a display object is created inside its parent.  src: PC_PDB_2019 (struct name); size src: reasoned
    struct DisplayObjectInit {
        uint8_t pad00[0x110];
    };

    // BSGFxDisplayObject::BSGFxDisplayObject  src: PC_PDB_2019 (bound name)
    BSGFxDisplayObject(const Scaleform::GFx::Value& value);
    virtual ~BSGFxDisplayObject();

    // Makes a child display object from the init data and adds it to the array; returns the child.
    // src: PC_PDB_2019 (bound name)
    template <class Array, class Init>
    typename Array::value_type::element_type& AddChild(Array& children, const Init& init);
    // BSGFxDisplayObject::SetText  src: PC_PDB_2019 (bound name)
    bool SetText(const char* text);
    uint8_t pad40[0x10];
};

struct ApplyColorUpdateEvent;
enum BSEventNotifyControl {
    kContinue = 0,
};


// The HUD colours.  src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kPlayerSetColor = 3,
    kPowerArmorColorOnly = 4,
    kWarningColor = 5,
    kAltWarningColor = 6,
    kCustomColor = 7,
};

enum BackgroundColorTypes {
    kBackgroundColorDefault = 0,
    kBackgroundColorStandard = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    template <class U>
    uint32_t Add(const U& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&data[index]) T(item);
        }
        return index;
    }
    uint32_t Add(T&& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&data[index]) T(static_cast<T&&>(item));
        return index;
    }
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef T value_type;

    template <class U>
    uint32_t Add(const U& item)
    {
        uint32_t currentCapacity = Allocator::capacity;
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(Allocator::data)[index]) T(item);
        }
        return index;
    }

    T& operator[](uint32_t index) { return static_cast<T*>(Allocator::data)[index]; }
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4: shaderFXObjects at +0x90)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    // BSGFxShaderFXTarget::BSGFxShaderFXTarget  // src: PC_PDB_2019 0x1420f1770
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);
    // src: PC_PDB_2019 (bound name)
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init);
    virtual ~BSGFxShaderFXTarget();
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    // BSGFxShaderFXTarget::EnableShadedBackground  // src: PC_PDB_2019 0x1420f1c20
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    // BSGFxShaderFXTarget::CreateAndSetFiltersToHUD  src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

// One marker on the compass.  src: PC_PDB_2019 (class name); size src: reasoned (the allocation)
class HUDCompassMarker : public BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    HUDCompassMarker(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init);

    uint8_t padB0[0x68];
};

// src: PC_PDB_2019 0x140a1d1e0
template <>
HUDCompassMarker& BSGFxDisplayObject::AddChild<BSTArray<std::unique_ptr<HUDCompassMarker> >, BSGFxDisplayObject::DisplayObjectInit>(
    BSTArray<std::unique_ptr<HUDCompassMarker> >& children, const BSGFxDisplayObject::DisplayObjectInit& init)
{
    children.Add(new HUDCompassMarker(*this, init));
    return *children[children.size - 1];
}
}   // namespace ns_BSGFxDisplayObject_AddChild_HUDCompassMarker

// @f4 0x142a789f0  game/interface/hud/HUDCompass.cpp:37
namespace ns_init_bShowCompass {
// src: PC_PDB_2019 0x142a789f0: bShowCompass. One definition, two functions: its dynamic initializer 0x142a789f0 and its atexit
// destructor 0x142bc8280.
SettingT<INIPrefSettingCollection> bShowCompass("bShowCompass:Interface", true);
}   // namespace ns_init_bShowCompass

// @f4 0x142bc8280
// src: PC_PDB_2019 0x142a789f0: bShowCompass. One definition, two functions: its dynamic initializer 0x142a789f0 and its atexit
// destructor 0x142bc8280.
SettingT<INIPrefSettingCollection> bShowCompass("bShowCompass:Interface", true);
