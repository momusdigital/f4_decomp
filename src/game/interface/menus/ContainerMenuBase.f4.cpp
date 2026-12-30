// Functions of game/interface/menus/ContainerMenuBase in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSReadWriteLock.h"
#include <float.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <memory>
#include <new>
#include "BSScrapArray.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include "Setting.h"
#include "shared/DisableHeavyItemsFunc.h"
#include "shared/InvInterfaceStateChangeEvent.h"
#include "shared/UsesBSGFXFunctionHandler.h"
#include "shared/BSTArrayConstIterator.h"
#include "BSTEventSource.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "shared/InputEvent.h"
#include "shared/BSInputEventUser.h"
#include "TESObjectREFR.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "types/TESObject.h"
#include "types/InventoryUserUIInterfaceEntry.h"
#include "types/ControlMap.h"
#include "types/HUDModeType.h"
#include "types/BGSInventoryItem.h"
#include "types/TBO_InstanceData.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/TESContainer.h"
#include "types/ExtraDataList.h"
#include "types/HUDModeInitParams.h"
#include "types/HUDComponentBase.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ApplyColorUpdateEvent.h"
#include "enums/BSContainer.h"

// @f4 0x140b09790  game/interface/menus/ContainerMenuBase.cpp:94
namespace ns_DisableHeavyItemsFunc_FindEncumbrance {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};




// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (TESObjectREFR: its form type at 0x1a, its BSHandleRefObject at 0x20; slot 192 tells whether it is dead)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual void unresolved_vfunc_140();
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual void unresolved_vfunc_147();
    virtual void unresolved_vfunc_148();
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171();
    virtual void unresolved_vfunc_172();
    virtual void unresolved_vfunc_173();
    virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176();
    virtual void unresolved_vfunc_177();
    virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179();
    virtual void unresolved_vfunc_180();
    virtual void unresolved_vfunc_181();
    virtual void unresolved_vfunc_182();
    virtual void unresolved_vfunc_183();
    virtual void unresolved_vfunc_184();
    virtual void unresolved_vfunc_185();
    virtual void unresolved_vfunc_186();
    virtual void unresolved_vfunc_187();
    virtual void unresolved_vfunc_188();
    virtual void unresolved_vfunc_189();
    virtual void unresolved_vfunc_190();
    virtual void unresolved_vfunc_191();
    virtual bool IsDead(bool abNotEssential) const;   // slot 192 (+0x600)

    float GetWeightInContainer() throw();
    float GetCarryWeight() throw();   // the map's name for Actor::GetMaxCarryWeight
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x1a - 8];
    unsigned char cFormType;              // 0x1a
    char cFormData2[0x20 - 0x1b];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// The reference as an actor, or null.
inline TESObjectREFR* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? apRef : 0;
}

// src: PC_PDB_2019 (DisableHeavyItemsFunc, 16 bytes)
class DisableHeavyItemsFunc
{
private:
    void FindEncumbrance(BSPointerHandle<TESObjectREFR> arContainerRef);

public:
    float fPlayerCurrEncumbrance;       // 0x00
    float fPlayerMaxEncumbrance;        // 0x04
    float fContainerCurrEncumbrance;    // 0x08
    float fContainerMaxEncumbrance;     // 0x0c
};

// Reads how much the container actor carries and can carry (nothing and no limit for a dead or missing actor),
// and resets the player's limits.
// src: PC_PDB_2019 0x140b09790
void DisableHeavyItemsFunc::FindEncumbrance(BSPointerHandle<TESObjectREFR> arContainerRef)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arContainerRef, spRef);
    TESObjectREFR* pActor = spRef ? AsActor(spRef) : 0;
    if (pActor && !pActor->IsDead(false))
    {
        fContainerCurrEncumbrance = pActor->GetWeightInContainer();
        fContainerMaxEncumbrance = pActor->GetCarryWeight();
    }
    else
    {
        fContainerCurrEncumbrance = 0.0f;
        fContainerMaxEncumbrance = FLT_MAX;
    }
    fPlayerCurrEncumbrance = 0.0f;
    fPlayerMaxEncumbrance = FLT_MAX;
}
}   // namespace ns_DisableHeavyItemsFunc_FindEncumbrance

// @f4 0x140b09860  game/interface/menus/ContainerMenuBase.cpp:535
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_ContainerMenuBase_ctor {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

class NiNode;
class NiRTTI;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    NiObject* Clone();
};

template <class TPtrObject>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TPtrObject* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    TPtrObject* operator->() const { return m_pObject; }
    operator TPtrObject*() const { return m_pObject; }

private:
    TPtrObject* m_pObject;
};

class NiCamera;
class NiUpdateData {
public:
    NiUpdateData(float aTime, unsigned int aFlags) : fTime(aTime), pCamera(0), uiFlags(aFlags), uiUpdateMask(0), uiRenderObjects(0) {}

    float fTime;
    NiCamera* pCamera;
    uint32_t uiFlags;
    uint32_t uiUpdateMask;
    uint32_t uiRenderObjects;
    uint32_t unknown001c;
    void* unknown0020;
};

class NiAVObject : public NiObject {
public:
    void Update(NiUpdateData& aData);
    char unknown0010[0x60 - 0x10];
    NiPoint3 kLocalTranslate;
    char unknown006c[0xa0 - 0x6c];
    NiPoint3 kWorldTranslate;
};

class NiNode : public NiAVObject {
};

namespace BSResource {
enum ErrorCode {
    EC_NONE
};
}

enum ENUM_LOD_MULT {
    LOD_MULT_NONE,
    LOD_MULT_OBJECTS,
    LOD_MULT_ITEMS,
    LOD_MULT_ACTORS,
    LOD_MULT_TREES,
    LOD_MULT_LANDSCAPE,
    LOD_MULT_DISTANTLOD,
    LOD_MULT_ACTOR_BODY_PART,
    LOD_MULT_RENDEREDMENU,
    LOD_MULT_INVISIBLE,
    LOD_MULT_SKY_CELL,
    LOD_MULT_TOTAL
};

namespace BSModelDB {
struct DBTraits {
    struct ArgsType {
        ArgsType() : eLODFadeMult(LOD_MULT_NONE), uiLoadLevel(0), bPrepareAfterLoad(true), bFaceGenModel(false), bUseErrorMarker(true),
            bPerformProcess(true), bCreateFadeNode(false), bLoadTextures(true)
        {
        }
        ArgsType(ENUM_LOD_MULT aeLODFadeMult, bool abPrepareAfterLoad, bool abFaceGenModel, unsigned int auiTextureLoadLevel,
            bool abUseErrorMarker, bool abPerformProcess, bool abCreateFadeNode, bool abLoadTextures) : eLODFadeMult(aeLODFadeMult),
            uiLoadLevel(auiTextureLoadLevel), bPrepareAfterLoad(abPrepareAfterLoad), bFaceGenModel(abFaceGenModel),
            bUseErrorMarker(abUseErrorMarker), bPerformProcess(abPerformProcess), bCreateFadeNode(abCreateFadeNode),
            bLoadTextures(abLoadTextures)
        {
        }

        ENUM_LOD_MULT eLODFadeMult;
        unsigned int uiLoadLevel;
        bool bPrepareAfterLoad : 1;
        bool bFaceGenModel : 1;
        bool bUseErrorMarker : 1;
        bool bPerformProcess : 1;
        bool bCreateFadeNode : 1;
        bool bLoadTextures : 1;
    };
};

BSResource::ErrorCode Demand(const char* apPath, NiPointer<NiNode>& aspNode, const DBTraits::ArgsType& aArgs);
}

namespace Scaleform {
// src: PDB 1.10.155 (class and virtual slots 0 to 12)
class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t auiSize, void* apArena) = 0;
    virtual void DestroyArena(uint64_t auiSize) = 0;
    virtual bool ArenaIsEmpty(uint64_t auiSize) = 0;
    virtual MemoryHeap* CreateHeap(const char* apName, const void* apDesc) = 0;
    virtual void SetLimitHandler(void* apHandler) = 0;
    virtual void SetLimit(uint64_t auiLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t auiSize, uint64_t auiAlignment, const void* apInfo) = 0;
    virtual void* Alloc(uint64_t auiSize, const void* apInfo) = 0;
    virtual void* Realloc(void* apMem, uint64_t auiSize) = 0;
    virtual void Free(void* apMem) = 0;
};

// src: PDB 1.10.155 (class, member pGlobalHeap and member Free)
class Memory {
public:
    static void Free(void* p) { pGlobalHeap->Free(p); }

    static MemoryHeap* pGlobalHeap;
};

template <class TPtrObject>
class Ptr {
public:
    TPtrObject& operator*() const { return *pObject; }

    TPtrObject* pObject;
};

namespace GFx {
namespace FunctionHandler {
class Params;
}
class Movie {
public:
    enum ScaleModeType {
        SM_NoScale,
        SM_ShowAll,
        SM_ExactFit,
        SM_NoBorder
    };
};
}
}

namespace UserEvents {
enum INPUT_CONTEXT_ID {
    ICI_MAIN_GAMEPLAY,
    ICI_CONSOLE,
    ICI_ITEM_MENU,
    ICI_MENU_MODE
};
}

enum HUDColorTypes {
    HUDCT_NONE,
    HUDCT_NORMAL,
    HUDCT_PLAYER_SET
};

enum BackgroundColorTypes {
    BCT_NONE,
    BCT_NORMAL
};

enum UI_DEPTH_PRIORITY {
    UIDP_INVENTORY = 7
};

enum UI_MESSAGE_TYPE {
    UIMT_UPDATE,
    UIMT_SHOW,
    UIMT_RESHOW,
    UIMT_HIDE,
    UIMT_FORCE_HIDE,
    UIMT_SCALEFORM_EVENT,
    UIMT_USER_EVENT,
    UIMT_INVENTORY_UPDATE,
    UIMT_USER_PROFILE_CHANGE,
    UIMT_MU_STATUS_CHANGE,
    UIMT_RESUME_CACHING,
    UIMT_UPDATE_CONTROLLER,
    UIMT_CHATTER_EVENT,
    UIMT_COUNT
};


class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& aParams);
    virtual void MapCodeObjectFunctions();

    static void operator delete(void* apPtr) { Scaleform::Memory::Free(apPtr); }

    uint32_t uiRefCount;
};


class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    virtual void PostDisplay();

    char unknown0020[0x40 - 0x20];
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;
    BSFixedString CustomRendererName;
    BSFixedString MenuName;
    uint32_t uiMenuFlags;
    uint32_t uiAdvanceWithoutRenderCount;
    bool bPassesTopMenuTest;
    bool bMenuCanBeVisible;
    bool bHasQuadsForCustomRenderer;
    bool bHasDoneFirstAdvanceMovie;
    uint8_t ucDepthPriority;
    UserEvents::INPUT_CONTEXT_ID eInputContext;
};

class BSGFxObject {
public:
    template <class TUniqueObject, class TParentObject, class TPathObject>
    static void make_unique_ptr(std::unique_ptr<TUniqueObject>& aspObject, TParentObject& aParent, TPathObject& aPath);
};

class BSGFxShaderFXTarget : public BSGFxObject {
public:
    virtual ~BSGFxShaderFXTarget();

    void CreateAndSetFiltersToHUD(HUDColorTypes aeColor, float afBrightness);
    void EnableShadedBackground(BackgroundColorTypes aeColor, float afBrightness);
};

class TESBoundObject;

template <class TArrayElement, class TArrayAllocator>
class BSTArray : public TArrayAllocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        Clear(true);
    }

    void Clear(bool abFreeMemory)
    {
        if (QBuffer()) {
            DestructItems(0, this->size);
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }

private:
    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        TArrayElement* pItem = &static_cast<TArrayElement*>(QBuffer())[aiStartIndex];
        for (uint32_t i = 0; i < aiCount; ++i) {
            pItem->~TArrayElement();
            ++pItem;
        }
    }

public:

    uint32_t Add(TArrayElement&& aItem)
    {
        uint32_t uiCapacity = this->capacity;
        BSTArrayAllocatorFunctor<TArrayAllocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, uiCapacity, sizeof(TArrayElement));
        TArrayElement* pItem = &static_cast<TArrayElement*>(this->data)[uiIndex];
        new (pItem) TArrayElement(std::move(aItem));
        return uiIndex;
    }

    uint32_t Push(const TArrayElement& aItem)
    {
        uint32_t uiCapacity = this->capacity;
        BSTArrayAllocatorFunctor<TArrayAllocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, uiCapacity, sizeof(TArrayElement));
        if (uiIndex != 0xffffffff) {
            TArrayElement* pItem = &static_cast<TArrayElement*>(this->data)[uiIndex];
            new (pItem) TArrayElement(aItem);
        }
        return uiIndex;
    }
};

class GameMenuBase : public IMenu {
protected:
    GameMenuBase();
    virtual ~GameMenuBase();

    void SetUpButtonBar(BSGFxShaderFXTarget& aParent, const char* apPath, HUDColorTypes aeColor);

public:
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjects;
    std::unique_ptr<BSGFxShaderFXTarget> spFilterHolder;
    char unknown0090[0xe0 - 0x90];
};

class BSScaleformManager {
public:
    bool LoadMovie(IMenu& aMenu, Scaleform::Ptr<Scaleform::GFx::Movie>& aMovie, const char* apMovieName, const char* apMovieRoot,
        Scaleform::GFx::Movie::ScaleModeType aeScaleMode, float afBackgroundAlpha);
};


class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& aMenu, UI_MESSAGE_TYPE aeType);
};

namespace InterfaceStrings {
const BSFixedString& QVignetteMenu();
}


namespace HUDMode {
const HUDModeType& QContainerMode();
}

void SendHUDMessage_PushHudMode(const HUDModeType& aMode); // SendHUDMessage::PushHudMode

namespace SendHUDMessage {
void PopHudMode(const HUDModeType& arHUDMode);
}

namespace Interface3D {
enum BackgroundMode {
    BM_LIVE,
    BM_STATIC
};

enum OffscreenMenuSize {
    OMS_FULLSCREEN,
    OMS_HALF
};

enum ScreenMode {
    SM_NONE,
    SM_WORLD,
    SM_SCREEN
};

enum PostEffect {
    PE_NONE,
    PE_PIPBOY = 5
};

class Renderer {
public:
    static Renderer* GetByName(const BSFixedString& aName);
    static Renderer* Create(const BSFixedString& aName, UI_DEPTH_PRIORITY aeDepth, float afFov, bool abAlwaysRender);

    void MainScreen_SetBackgroundMode(BackgroundMode aeMode);
    void MainScreen_SetScreenAttached3D(NiAVObject* apObject);
    void MainScreen_RegisterGeometryRequiringFullViewport(NiAVObject* apObject);
    void Offscreen_SetRenderTargetSize(OffscreenMenuSize aeSize);
    void Offscreen_SetDisplayMode(ScreenMode aeMode, const char* apScreenName, const char* apMaterialName);
    void MainScreen_EnableScreenAttached3DMasking(const char* apMaskName, const char* apMaterialName);
    void Offscreen_SetPostEffect(PostEffect aeEffect);
    void Enable(bool abEnable);
    void Release();
};
}

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle();
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <>
class BSUntypedPointerHandle<21, 5> {
public:
    BSUntypedPointerHandle() : uiHandle(hNull.uiHandle) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    static const BSUntypedPointerHandle<21, 5> hNull;
    uint32_t uiHandle;
};

class TESObjectREFR;

template <class THandleObject, class THandleType = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public THandleType {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) : THandleType(aRhs) {}
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

struct InvInterfaceStateChangeEvent;
class MenuOpenCloseEvent;

enum BSEventNotifyControl {
    BSEVENT_CONTINUE,
    BSEVENT_STOP
};

template <class TSourceEvent>
class BSTEventSource;


template <class TSourceEvent>
class BSTEventSource {
public:
    ~BSTEventSource();

    void RegisterSink(BSTEventSink<TSourceEvent>* apSink);
    void UnregisterSink(BSTEventSink<TSourceEvent>* apSink);
};

namespace InventoryInterface {
// src: PDB 1.10.155 (class, member uiID and the destructor)
class Handle {
public:
    ~Handle();

    unsigned int uiID;
};
}

// src: PDB 1.10.155 (the allocator core: its flag word, the buffer union and QBuffer)
class BSTSmallArrayHeapAllocatorCore {
public:
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char unknown0000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (base)
template <class TArrayElement, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<TArrayElement, BSTSmallArrayHeapAllocator<sizeof(TArrayElement) * ItemCount> > {
};

// src: PDB 1.10.155 (class and members)
class InventoryUserUIInterfaceEntry {
public:
    InventoryInterface::Handle hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};

class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent> {
public:
    InventoryUserUIInterface();

    void SetInventoryRef(BSPointerHandle<TESObjectREFR> ahRef);
    void ClearEntries();

    char unknown0000[0x58];
    BSPointerHandle<TESObjectREFR> hInventoryRef;
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;
    bool bEntriesInvalid;
};

class Inventory3DManager : public BSInputEventUser {
public:
    Inventory3DManager();
    virtual ~Inventory3DManager();

    void Begin3D();
    void End3D();
    void SetModelScreenPosition(const NiPoint3& aPosition, bool abScreenCoords);

    bool bUseBoundForScale : 1;
    bool bStartedZoomThisFrame : 1;
    bool bUseStoredModelPosition : 1;
    bool bRotating : 1;
    bool bModelPositionInScreenCoords : 1;
    bool bCenterOnBoundCenter : 1;
    char unknown0011[0xc0 - 0x11];
    BSFixedString str3DRendererName;
    char unknown00c8[0xe8 - 0xc8];
    uint8_t DisableInputUserCount;
    char unknown00e9[0x140 - 0xe9];
};

class UI {
public:
    char unknown0000[0x18];
    BSTEventSource<MenuOpenCloseEvent> MenuOpenCloseEventSource;
};

namespace Rumble {
class AutoRumblePause {
public:
    AutoRumblePause();
    ~AutoRumblePause();

    char cPad;
};
}

enum ContainerMenuMode {
    CMM_LOOT,
    CMM_STEAL,
    CMM_PICKPOCKET
};

class DisableHeavyItemsFunc {
public:
    DisableHeavyItemsFunc() : uiCount(0), fMaxWeight(FLT_MAX), fPlayerWeight(0), fContainerMaxWeight(FLT_MAX) {}

    uint32_t uiCount;
    float fMaxWeight;
    float fPlayerWeight;
    float fContainerMaxWeight;
};

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern BSFixedString strContainer3D;
extern float nsContainerMenuBase_StoredGlassLoc;
extern float nsContainerMenuBase_StoredGlassLoc_y;
extern float nsContainerMenuBase_StoredGlassLoc_z;
class PlayerCharacter : public TESObjectREFR {
};

extern NiPointer<PlayerCharacter> pPlayer;
extern const char* sFlatModelMaterial_uValue_str;
extern const uint32_t nsContainerMenuUtils_ContainerFilterTabCount_G;
extern const float fContainer3DItemScreenPosX_uValue_str;
extern const float fContainer3DItemScreenPosY_uValue_str;
extern const char* sHUDGlassNif_uValue_str;
extern const char* sHUDGlassMesh_Shadow_uValue_str;
extern const float fUIHUDGlass_TranslateX_uValue_str;
extern const float fUIHUDGlass_TranslateY_uValue_str;
extern const float fUIHUDGlass_TranslateZ_uValue_str;
extern const char str_Menu_mc_PlayerInventory_mc_PlayerBracket[54];
extern const char str_Menu_mc_ContainerInventory_mc_ContainerB[60];

class ContainerMenuBase : public GameMenuBase, public BSTEventSink<InvInterfaceStateChangeEvent>, public BSTEventSink<MenuOpenCloseEvent> {
public:
    ContainerMenuBase(const char* apMovieName);
    ~ContainerMenuBase();

    virtual BSEventNotifyControl ProcessEvent(const InvInterfaceStateChangeEvent& aEvent, BSTEventSource<InvInterfaceStateChangeEvent>* apSource);
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent& aEvent, BSTEventSource<MenuOpenCloseEvent>* apSource);

    class ItemSorter {
    public:
        ItemSorter() : uiCount(0)
        {
            for (uint32_t i = 0; i < nsContainerMenuUtils_ContainerFilterTabCount_G; ++i)
                uiSortOrder[i] = 0;
        }

        uint32_t uiSortOrder[14];
        uint32_t uiCount;
    };

    class FXQuantityMenu : public BSGFxShaderFXTarget {
    };

    ItemSorter ContainerItemSorter;
    ItemSorter PlayerItemSorter;
    std::unique_ptr<BSGFxShaderFXTarget> pPlayerBracketBackground_mc;
    std::unique_ptr<BSGFxShaderFXTarget> pContainerBracketBackground_mc;
    std::unique_ptr<BSGFxShaderFXTarget> pContainerList_mc;
    std::unique_ptr<BSGFxShaderFXTarget> pPlayerInventory_mc;
    std::unique_ptr<BSGFxShaderFXTarget> pContainerInventory_mc;
    std::unique_ptr<BSGFxShaderFXTarget> pItemCard_mc;
    std::unique_ptr<FXQuantityMenu> pQuantityMenu_mc;
    InventoryUserUIInterface PlayerInv;
    InventoryUserUIInterface ContainerInv;
    Inventory3DManager _3DModelManager;
    BSTArray<const TESBoundObject*, BSTArrayHeapAllocator> PartialPlayerUpdateList;
    BSTArray<const TESBoundObject*, BSTArrayHeapAllocator> PartialContainerUpdateList;
    ContainerMenuMode eMode;
    Rumble::AutoRumblePause AutoRumblePause;
    DisableHeavyItemsFunc DisableHeavyFunc;
    BSPointerHandle<TESObjectREFR> hContainerRef;
    bool Suppressed;
    bool bMenuOpening;
};

// src: PC_PDB_2019 0x140b09860
ContainerMenuBase::ContainerMenuBase(const char* apMovieName) : eMode(CMM_LOOT), Suppressed(false), bMenuOpening(true)
{
    uiMenuFlags |= 0x801a509;
    BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*this, pUIMovie, apMovieName, "root1.FilterHolder_mc.Menu_mc", Scaleform::GFx::Movie::SM_NoBorder, 0.0f);
    BSTSingletonSDMBase_pinstanceS_ControlMap->PushInputContext(UserEvents::ICI_MENU_MODE);
    ucDepthPriority = 6;

    BSGFxObject::make_unique_ptr(spFilterHolder, *pUIMovie, "root1.FilterHolder_mc");
    BSGFxShaderFXTarget& filterHolder = *spFilterHolder; // the filter holder object, a reference used by every target created below (the PDB lists no such local)
    ShaderFXObjects.Add(&filterHolder);
    SetUpButtonBar(filterHolder, "Menu_mc.ButtonHintBar_mc", HUDCT_PLAYER_SET);

    BSGFxObject::make_unique_ptr(pPlayerInventory_mc, filterHolder, "Menu_mc.PlayerInventory_mc");
    BSGFxObject::make_unique_ptr(pContainerInventory_mc, filterHolder, "Menu_mc.ContainerInventory_mc");
    BSGFxObject::make_unique_ptr(pItemCard_mc, filterHolder, "Menu_mc.ItemCard_mc");
    BSGFxObject::make_unique_ptr(pPlayerBracketBackground_mc, filterHolder, str_Menu_mc_PlayerInventory_mc_PlayerBracket);
    BSGFxObject::make_unique_ptr(pContainerBracketBackground_mc, filterHolder, str_Menu_mc_ContainerInventory_mc_ContainerB);
    BSGFxObject::make_unique_ptr(pContainerList_mc, filterHolder, "Menu_mc.ContainerList_mc");

    pContainerList_mc->CreateAndSetFiltersToHUD(HUDCT_PLAYER_SET, 1.0f);
    pPlayerBracketBackground_mc->EnableShadedBackground(BCT_NORMAL, 1.0f);
    pContainerBracketBackground_mc->EnableShadedBackground(BCT_NORMAL, 1.0f);
    pPlayerInventory_mc->CreateAndSetFiltersToHUD(HUDCT_PLAYER_SET, 1.0f);
    pContainerInventory_mc->CreateAndSetFiltersToHUD(HUDCT_PLAYER_SET, 1.0f);
    pItemCard_mc->CreateAndSetFiltersToHUD(HUDCT_PLAYER_SET, 1.0f);

    ShaderFXObjects.Add(pPlayerInventory_mc.get());
    ShaderFXObjects.Add(pContainerInventory_mc.get());
    ShaderFXObjects.Add(pItemCard_mc.get());
    ShaderFXObjects.Add(pPlayerBracketBackground_mc.get());
    ShaderFXObjects.Add(pContainerBracketBackground_mc.get());
    ShaderFXObjects.Add(pContainerList_mc.get());

    BSGFxObject::make_unique_ptr(pQuantityMenu_mc, filterHolder, "Menu_mc.QuantityMenu_mc");
    pQuantityMenu_mc->CreateAndSetFiltersToHUD(HUDCT_PLAYER_SET, 1.0f);
    ShaderFXObjects.Push(pQuantityMenu_mc.get());

    SendHUDMessage_PushHudMode(HUDMode::QContainerMode());

    if (!Interface3D::Renderer::GetByName(strContainer3D)) {
        NiPointer<NiNode> spdbGlass;
        BSModelDB::DBTraits::ArgsType dbArgs(LOD_MULT_NONE, true, false, 0, true, true, true, true);
        BSModelDB::Demand(sHUDGlassNif_uValue_str, spdbGlass, dbArgs);
        NiNode* spglass = spdbGlass->Clone()->IsNode(); // the cloned glass node, used by the renderer calls and the node update below (the PDB lists no such local)
        if (spglass)
            spglass->IncRefCount();

        Interface3D::Renderer* prenderer = Interface3D::Renderer::Create(strContainer3D, UIDP_INVENTORY, 0.0f, false); // the created renderer, configured by the calls below (the PDB lists no such local)
        prenderer->MainScreen_SetBackgroundMode(Interface3D::BM_LIVE);
        prenderer->MainScreen_SetScreenAttached3D(spglass);
        prenderer->MainScreen_RegisterGeometryRequiringFullViewport(spglass);
        prenderer->Offscreen_SetRenderTargetSize(Interface3D::OMS_HALF);
        prenderer->Offscreen_SetDisplayMode(Interface3D::SM_SCREEN, 0, sFlatModelMaterial_uValue_str);
        prenderer->MainScreen_EnableScreenAttached3DMasking(sHUDGlassMesh_Shadow_uValue_str, 0);
        prenderer->Offscreen_SetPostEffect(Interface3D::PE_PIPBOY);
        prenderer->Enable(true);

        NiPoint3 kglassPos(fUIHUDGlass_TranslateX_uValue_str, fUIHUDGlass_TranslateY_uValue_str, fUIHUDGlass_TranslateZ_uValue_str); // Q14: the glass position, kept for the bytes (the PDB lists no such local); 2083 B with it, still 2083 B but 38 bytes differ with the point built inline (the three globals are read in another order)
        nsContainerMenuBase_StoredGlassLoc = spglass->kWorldTranslate.x;
        nsContainerMenuBase_StoredGlassLoc_y = spglass->kWorldTranslate.y;
        nsContainerMenuBase_StoredGlassLoc_z = spglass->kWorldTranslate.z;
        spglass->kLocalTranslate = kglassPos;
        NiUpdateData updateData(0.0f, 0);
        spglass->Update(updateData);
        spglass->DecRefCount();
    }

    NiPoint3 itemLoc(fContainer3DItemScreenPosX_uValue_str, fContainer3DItemScreenPosY_uValue_str, 1.0f);
    Inventory3DManager& manager = _3DModelManager; // Q14: the model manager, kept for the bytes (the PDB lists no such local); 2083 B with it, 2053 B with the member spelled at every use
    manager.Begin3D();
    manager.SetModelScreenPosition(itemLoc, true);
    _3DModelManager.str3DRendererName = strContainer3D;
    manager.bCenterOnBoundCenter = true;
    ++manager.DisableInputUserCount;

    UIMessageQueue* pmessageQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue; // Q14: the message queue, kept for the bytes (the PDB lists no such local); 2083 B with it, 2080 B with the global used directly
    pmessageQueue->AddMessage(InterfaceStrings::QVignetteMenu(), UIMT_SHOW);
    BSPointerHandle<TESObjectREFR> hplayerRef = pPlayer->GetHandle();
    PlayerInv.SetInventoryRef(hplayerRef);
    PlayerInv.RegisterSink(this);
    BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->MenuOpenCloseEventSource.RegisterSink(this);
}

ContainerMenuBase::~ContainerMenuBase()
{
    BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(UserEvents::ICI_MENU_MODE);
    PlayerInv.UnregisterSink(this);
    ContainerInv.UnregisterSink(this);
    BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->MenuOpenCloseEventSource.UnregisterSink(this);
    PlayerInv.ClearEntries();
    ContainerInv.ClearEntries();
    SendHUDMessage::PopHudMode(HUDMode::QContainerMode());
    _3DModelManager.End3D();
    static BSFixedString kEmptyString("");
    _3DModelManager.str3DRendererName = kEmptyString;
    if (Interface3D::Renderer* pRenderer = Interface3D::Renderer::GetByName(strContainer3D))
        pRenderer->Release();
    hContainerRef = BSPointerHandle<TESObjectREFR>();
    UIMessageQueue* pMessageQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue; // Q14: the message queue, kept for the bytes (the PDB lists no such local); the destructor is 772 B with it, 769 B with the global used directly
    pMessageQueue->AddMessage(InterfaceStrings::QVignetteMenu(), UIMT_HIDE);
}
}   // namespace ns_ContainerMenuBase_ctor
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140b0a3a0  game/interface/menus/ContainerMenuBase.cpp:708
namespace ns_ContainerMenuBase_Call {

namespace Scaleform {
namespace GFx {

class Movie;

// A value passed between the game and ActionScript.
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10
    };
    enum { VTC_ConvertBit = 0x80, VTC_ManagedBit = 0x40, VTC_TypeMask = VTC_ConvertBit | 0x0f };

    class ObjectInterface {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, uint64_t nargs, bool isdobj);
    };

    Value(bool v) : pObjectInterface(nullptr), Type(VT_Boolean) { mValue.BValue = v; }
    Value(const char* ps) : pObjectInterface(nullptr), Type(VT_String) { mValue.pString = ps; }
    ~Value() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    int GetInt() const { return mValue.IValue; }
    unsigned GetUInt() const { return mValue.UIValue; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    __forceinline void SetUInt(unsigned v) {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_UInt;
        mValue.UIValue = v;
    }
    __forceinline void SetBoolean(bool v) {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    bool SetMember(const char* name, const Value& val) {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* presult, const Value* pargs, uint64_t nargs) {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* presult = nullptr) { return Invoke(name, presult, nullptr, 0); }

    void ReleaseManagedValue() {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = nullptr;
    }

    union ValueUnion {
        int IValue;
        unsigned UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned ArgCount;
        void* pUserData;
    };

    virtual ~FunctionHandler();
    virtual void Call(const Params& params) = 0;

    volatile int RefCount;
};

}  // namespace GFx
}  // namespace Scaleform

namespace UIUtils {
void PlayMenuSound(const char* apSoundID);
}

namespace UserEvents {
const BSFixedString& QCancel();
const BSFixedString& QXButton();
const BSFixedString& QYButton();
}

template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : hHandle(arHandle.hHandle) {}

    Handle hHandle;
};

class ContainerMenuBase;

// Greys out the items the player cannot carry.
class DisableHeavyItemsFunc {
    friend class ContainerMenuBase;

private:
    void FindEncumbrance(BSPointerHandle<TESObjectREFR> ahContainer);

    uint8_t ucData[0x10];
};

// The labels of the sort buttons, by sort type.
extern const char* nsContainerMenuUtils_ppSortButtonLabelsA[];

class ContainerMenuBase : public Scaleform::GFx::FunctionHandler {
public:
    // Sorts one of the two item lists.
    class ItemSorter {
    public:
        void IncrementSort();
        const char* GetSortLabel() const { return nsContainerMenuUtils_ppSortButtonLabelsA[aSorts[uiCurrentSort]]; }

        int32_t aSorts[14];
        uint32_t uiCurrentSort;
    };

    virtual void Call(const Params& params);
    virtual void MenuSlot02();
    virtual void MenuSlot03();
    virtual void MenuSlot04();
    virtual void MenuSlot05();
    virtual void MenuSlot06();
    virtual void MenuSlot07();
    virtual void MenuSlot08();
    virtual void MenuSlot09();
    virtual void MenuSlot10();
    virtual void MenuSlot11();
    virtual void MenuSlot12();
    virtual void MenuSlot13();
    virtual void MenuSlot14();
    virtual void OnUserEvent(const BSFixedString& arEvent);
    virtual void MenuSlot16();
    virtual void MenuSlot17();
    virtual void MenuSlot18();
    virtual void MenuSlot19();
    virtual void OnAccept();
    virtual void TransferItem(uint32_t auiIndex, uint32_t auiCount, bool abFromContainer);
    virtual void MenuSlot22();
    virtual bool CanTransfer(int aiIndex, bool abFromContainer);
    virtual bool IsItemEquipped(int aiIndex, bool abFromContainer);
    virtual void SelectItem(int aiIndex, bool abFromContainer);
    virtual uint32_t GetItemValue(int aiIndex, bool abFromContainer);
    virtual void MenuSlot27();
    virtual void MenuSlot28();
    virtual void MenuSlot29();
    virtual void MenuSlot30();
    virtual void SetItemCount(int aiIndex, bool abFromContainer, uint32_t auiCount);
    virtual void UpdateList(bool abContainer);

protected:
    void UpdatePlayerHasJunk();
    void ShowCurrent3D(int aiIndex, bool abFromContainer);
    void InspectItem();

public:
    uint8_t ucMenuData10[0x10];
    Scaleform::GFx::Value menuObj;
    uint8_t ucMenuData40[0xb0];
    ItemSorter ContainerItemSorter;
    ItemSorter PlayerItemSorter;
    uint8_t ucData168[0x2b0];
    DisableHeavyItemsFunc DisableHeavyFunc;
    BSPointerHandle<TESObjectREFR> hContainerRef;
    bool Suppressed;
    bool bMenuOpening;
};

// Handles the calls the menu's ActionScript makes into the game.
// src: PC_PDB_2019 0x140b0a3a0
void ContainerMenuBase::Call(const Params& params) {
    switch (static_cast<int>(reinterpret_cast<uint64_t>(params.pUserData))) {
    case 0:
        if (params.ArgCount == 1 && params.pArgs[0].GetType() == Scaleform::GFx::Value::VT_String) {
            UIUtils::PlayMenuSound(params.pArgs[0].GetString());
        }
        break;
    case 1:
        menuObj.SetMember("playFocusSounds", false);
        if (params.pArgs[1].IsInt()) {
            TransferItem(params.pArgs[0].GetUInt(), params.pArgs[1].GetInt(), params.pArgs[2].GetBool());
        } else if (params.pArgs[1].IsUInt()) {
            TransferItem(params.pArgs[0].GetUInt(), params.pArgs[1].GetUInt(), params.pArgs[2].GetBool());
        }
        DisableHeavyFunc.FindEncumbrance(hContainerRef);
        menuObj.SetMember("playFocusSounds", true);
        UpdatePlayerHasJunk();
        break;
    case 2:
        bMenuOpening = false;
        break;
    case 3:
        ShowCurrent3D(params.pArgs[0].GetInt(), params.pArgs[1].GetBool());
        break;
    case 4:
        OnUserEvent(UserEvents::QCancel());
        break;
    case 5:
    case 12:
        OnUserEvent(UserEvents::QXButton());
        break;
    case 13:
        OnUserEvent(UserEvents::QYButton());
        break;
    case 6:
        params.pRetVal->SetUInt(GetItemValue(params.pArgs[0].GetInt(), params.pArgs[1].GetBool()));
        break;
    case 7:
        SetItemCount(params.pArgs[0].GetInt(), params.pArgs[1].GetBool(), params.pArgs[2].GetUInt());
        break;
    case 8:
        params.pRetVal->SetBoolean(CanTransfer(params.pArgs[0].GetInt(), params.pArgs[1].GetBool()));
        break;
    case 9:
        params.pRetVal->SetBoolean(IsItemEquipped(params.pArgs[0].GetInt(), params.pArgs[1].GetBool()));
        break;
    case 10:
        SelectItem(params.pArgs[0].GetInt(), params.pArgs[1].GetBool());
        break;
    case 11:
        OnAccept();
        break;
    case 16: {
        const bool bContainer = params.pArgs[0].GetBool();
        const uint32_t uiSort = params.pArgs[1].GetUInt();
        const bool bIncrement = params.pArgs[2].GetBool();
        ItemSorter& rSorter = bContainer ? ContainerItemSorter : PlayerItemSorter;
        rSorter.uiCurrentSort = uiSort;
        if (bIncrement) {
            rSorter.IncrementSort();
        }
        UpdateList(bContainer);
        menuObj.Invoke("InvalidateLists");
        break;
    }
    case 17:
        InspectItem();
        break;
    case 15: {
        const bool bContainer = params.pArgs[0].GetBool();
        const uint32_t uiSort = params.pArgs[1].GetUInt();
        ItemSorter& rSorter = bContainer ? ContainerItemSorter : PlayerItemSorter;
        rSorter.uiCurrentSort = uiSort;
        menuObj.SetMember("sortButtonLabel", rSorter.GetSortLabel());
        break;
    }
    default:
        break;
    }
}
}   // namespace ns_ContainerMenuBase_Call

// @f4 0x140b0ab50  game/interface/menus/ContainerMenuBase.cpp:926
namespace ns_ContainerMenuBase_ProcessEvent_InvInterfaceStateChangeEvent {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        int IValue;
        unsigned int UIValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectAddRef(Value* value, void* data);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480 (the shared symbol map does not bind its
    // decorated name)
    void CreateObject(Value* value, const char* className, const Value* args, unsigned int argCount);
};
}  // namespace GFx
}  // namespace Scaleform

// The handle of a pointer, split into an index and an age.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
    unsigned int handle;
};
// A handle to an object of one type.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

// A placed object.  src: PC_PDB_2019 (class name)
class TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    BSPointerHandle<TESObjectREFR> GetHandle();
};
// The player.  src: reasoned
extern TESObjectREFR* pPlayer_2;

// What happened to a list of inventory entries.  src: PC_PDB_2019 (class name); layout src: reasoned
struct InvInterfaceStateChangeEvent {
    // The kinds of changes.  src: reasoned
    enum Type {
        kAdded = 0,
        kRemoved = 1,
    };
    Type eType;                // +00  src: PC_PDB_2019 (field names)
    unsigned int uiItemIndex;  // +04
};

// Whether a sink wants more events.  src: PC_PDB_2019 (enum name)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,   // src: reasoned
};

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// The entry used for an index out of range.  src: reasoned
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;

// The entries of one inventory as a menu lists them.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// entries at +60)
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent> {
public:
    // The entry at an index, or the empty one.  src: reasoned
    const InventoryUserUIInterfaceEntry& GetEntry(int index) const
    {
        return index >= 0 && unsigned int(index) < entryCount ? entries[unsigned int(index)] : InventoryUserUIInterface_INVALID_ENTRY;
    }

    uint8_t pad58[8];
    InventoryUserUIInterfaceEntry* entries;   // +60
    uint32_t entryCapacity;
    uint32_t pad6C;
    uint32_t entryCount;                      // +70
    uint8_t pad74[0xc];
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();

    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;            // +20
    Scaleform::GFx::Movie* uiMovie;           // +40
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
public:
    uint8_t pad48[0x98];
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and virtual order)
class ContainerMenuBase : public GameMenuBase, public BSTEventSink<InvInterfaceStateChangeEvent> {
public:
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    // src: PC_PDB_2019 (vtable entry name)
    virtual void PopulateMenuObj(BSPointerHandle<TESObjectREFR> owner, const InventoryUserUIInterfaceEntry& entry,
        Scaleform::GFx::Value& menuObject);

    // src: PC_PDB_2019 (bound name)
    virtual BSEventNotifyControl ProcessEvent(const InvInterfaceStateChangeEvent& arEvent,
        BSTEventSource<InvInterfaceStateChangeEvent>* apSource);

    uint8_t padE8[0xb8];
    InventoryUserUIInterface PlayerInv;            // +1A0  src: PC_PDB_2019 (field names)
    InventoryUserUIInterface ContainerInv;         // +220
    uint8_t pad2A0[0x188];
    BSPointerHandle<TESObjectREFR> hContainerRef;  // +428
};

// Keeps the menu's lists in step with the inventories: adds a new entry's object to the player's or the container's
// list, or removes the entry at an index.
// src: PC_PDB_2019 0x140b0ab50
BSEventNotifyControl ContainerMenuBase::ProcessEvent(const InvInterfaceStateChangeEvent& arEvent,
    BSTEventSource<InvInterfaceStateChangeEvent>* apSource)
{
    bool isPlayer = apSource == &PlayerInv;
    InventoryUserUIInterface* inventory = isPlayer ? &PlayerInv : &ContainerInv;
    BSPointerHandle<TESObjectREFR> owner = isPlayer ? pPlayer_2->GetHandle() : hContainerRef;
    Scaleform::GFx::Value listArray;
    if (menuObj.GetMember(isPlayer ? "playerListArray" : "containerListArray", &listArray) && listArray.IsArray()) {
        switch (arEvent.eType) {
        case InvInterfaceStateChangeEvent::kAdded: {
            const InventoryUserUIInterfaceEntry& entry = inventory->GetEntry(static_cast<int>(arEvent.uiItemIndex));
            Scaleform::GFx::Value newItemObj;
            uiMovie->CreateObject(&newItemObj, 0, 0, 0);
            PopulateMenuObj(owner, entry, newItemObj);
            Scaleform::GFx::Value spliceParams[3] = { Scaleform::GFx::Value(static_cast<int>(arEvent.uiItemIndex)),
                Scaleform::GFx::Value(0u), newItemObj };
            listArray.Invoke("splice", 0, spliceParams, 3);
            break;
        }
        case InvInterfaceStateChangeEvent::kRemoved: {
            Scaleform::GFx::Value spliceParams[2] = { Scaleform::GFx::Value(static_cast<int>(arEvent.uiItemIndex)),
                Scaleform::GFx::Value(1u) };
            listArray.Invoke("splice", 0, spliceParams, 2);
            break;
        }
        }
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_ContainerMenuBase_ProcessEvent_InvInterfaceStateChangeEvent

// @f4 0x140b0ae40  game/interface/menus/ContainerMenuBase.cpp:1109
namespace ns_ContainerMenuBase_SetMessageBoxMode {
class GFxValue;

class ObjectInterface {
public:
    void ObjectRelease(GFxValue* value, void* data);
};

class GFxValue {
public:
    __forceinline explicit GFxValue(bool value) : objectInterface(0), type(2) {
        data.boolean = value;
    }
    __forceinline bool IsManaged() const {
        return ((type >> 6) & 1) != 0;
    }
    __forceinline ~GFxValue() {
        if (IsManaged()) {
            objectInterface->ObjectRelease(this, data.pointer);
        }
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    uint32_t pad0c;
    union {
        bool boolean;
        void* pointer;
    } data;
};

class MovieView {
public:
    bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* path, const char* name, const GFxValue& value, bool immediate);
};

struct ContainerMenuBase {
    void ContainerMenuBase_SetMessageBoxMode(bool active);

    uint8_t unk00[0x20];
    MovieView* movie;
    uint32_t flags;
    uint32_t pad2c;
    void* root;
};

// Publishes whether the message box is active to the movie.
void ContainerMenuBase::ContainerMenuBase_SetMessageBoxMode(bool aMessageBoxMode) {
    GFxValue value(aMessageBoxMode);
    movie->Scaleform_GFx_Value_ObjectInterface_SetMember(root, "messageBoxIsActive", value, (flags & 0x8f) == 0xa);
}
}   // namespace ns_ContainerMenuBase_SetMessageBoxMode

// @f4 0x140b0b840  game/interface/menus/ContainerMenuBase.cpp:1042
namespace ns_ContainerMenuBase_InspectItem {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        bool BValue;
        unsigned int UIValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool GetBool() const { return mValue.BValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The handle of a pointer, split into an index and an age.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
    unsigned int handle;
};
// A handle to an object of one type.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

// A placed object.  src: PC_PDB_2019 (class name)
class TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    BSPointerHandle<TESObjectREFR> GetHandle();
};
// The player.  src: reasoned
extern TESObjectREFR* pPlayer_2;

// The game's inventory lists.  src: PC_PDB_2019 (namespace name)
namespace InventoryInterface {
    // An item in the inventory lists.  src: PC_PDB_2019 (class name); layout src: reasoned (4 bytes)
    class Handle {
    public:
        unsigned int id;
    };
}


// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // The entry's first stack.  src: reasoned
    unsigned int GetFirstStack() const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[0];
    }

    InventoryInterface::Handle hInvHandle;   // +00  src: PC_PDB_2019 (field names)
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t pad0C;
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10  (usStackIndexA: a BSTSmallArray<unsigned short,4> at +08)
    uint32_t stackCount;                     // +18
    uint32_t pad1C;
};

// The inventories of all objects.  src: PC_PDB_2019 (class name)
class BGSInventoryInterface {
public:
    // src: PC_PDB_2019 (bound name)
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};
// The inventory interface singleton.  src: PC_PDB_2019 (BGSInventoryInterface* pinstanceS)
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu {
public:
    // src: PC_PDB_2019 (bound name)
    static void ShowInspectMenu(BSPointerHandle<TESObjectREFR> inventorySource, const InventoryInterface::Handle& item,
        unsigned int stack, bool inspectMode, bool featuredItem, bool showFeaturedMessage);
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();

    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;            // +20
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and virtual order)
class ContainerMenuBase : public IMenu {
protected:
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    // The entry at an index of the container's or the player's list.  src: reasoned
    virtual const InventoryUserUIInterfaceEntry* GetEntry(bool container, unsigned int index);
    virtual void VirtualSlot28();
    // src: PC_PDB_2019 (vtable entry name)
    virtual void SetMenuSuppressed(bool suppressed);

    // src: PC_PDB_2019 (bound names)
    static bool GetPlayerOwnsItem(const BGSInventoryItem& item);
    void InspectItem();

    uint8_t pad40[0x3e8];
    BSPointerHandle<TESObjectREFR> hContainerRef;   // +428
};

// Opens the inspect view of the selected entry: hides this menu and shows the item, from the player's inventory or
// from the container's.
// src: PC_PDB_2019 0x140b0b840
void ContainerMenuBase::InspectItem()
{
    Scaleform::GFx::Value inContainer;
    Scaleform::GFx::Value selectedIndex;
    menuObj.GetMember("containerIsSelected", &inContainer);
    menuObj.GetMember("selectedIndex", &selectedIndex);
    const InventoryUserUIInterfaceEntry* entry = GetEntry(inContainer.GetBool(), selectedIndex.GetUInt());
    if (entry) {
        const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(entry->hInvHandle.id);
        if (item) {
            SetMenuSuppressed(true);
            ExamineMenu::ShowInspectMenu(GetPlayerOwnsItem(*item) ? pPlayer_2->GetHandle() : hContainerRef,
                entry->hInvHandle, entry->GetFirstStack(), true, false, true);
        }
    }
}
}   // namespace ns_ContainerMenuBase_InspectItem

// @f4 0x140b0bca0  game/interface/menus/ContainerMenuBase.cpp:856
namespace ns_ContainerMenuBase_PopulateMenuObj {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        bool BValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The handle of a pointer, split into an index and an age.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
    bool operator!=(const BSUntypedPointerHandle& other) const { return handle != other.handle; }
    unsigned int handle;
};
// A handle to an object of one type.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

// The player's handle.  src: reasoned
extern BSPointerHandle<TESObjectREFR> hPlayer_2;

// The weight of a form.  src: PC_PDB_2019 (class name)
class TESWeightForm {
public:
    // src: PC_PDB_2019 (bound name)
    static float GetFormWeight(const TESForm* form, const TBO_InstanceData* instance);
};

// An item in an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem {
public:
    // src: PC_PDB_2019 (bound name)
    TBO_InstanceData* GetInstanceData(unsigned int stack) const;

    TESForm* object;
};

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // The entry's first stack.  src: reasoned
    unsigned int GetFirstStack() const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[0];
    }

    unsigned int hInvHandle;                 // +00  src: PC_PDB_2019 (field names)
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t pad0C;
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10  (usStackIndexA: a BSTSmallArray<unsigned short,4> at +08)
    uint32_t stackCount;                     // +18
    uint32_t pad1C;
};

// The inventories of all objects.  src: PC_PDB_2019 (class name)
class BGSInventoryInterface {
public:
    // src: PC_PDB_2019 (bound name)
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};
// The inventory interface singleton.  src: PC_PDB_2019 (BGSInventoryInterface* pinstanceS)
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

// The menus' inventory helpers.  src: PC_PDB_2019 (namespace name)
namespace InventoryUserUIUtils {
    // src: PC_PDB_2019 (bound names)
    void PopulateMenuObj(BSPointerHandle<TESObjectREFR> owner, const InventoryUserUIInterfaceEntry& entry,
        Scaleform::GFx::Value& menuObject);
    void PopulateItemCardInfo(const InventoryUserUIInterfaceEntry& entry, Scaleform::GFx::Value& menuObject);
}

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();

    uint8_t pad08[0x408];
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and virtual order)
class ContainerMenuBase : public IMenu {
public:
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    // src: PC_PDB_2019 (vtable entry name)
    virtual void PopulateMenuObj(BSPointerHandle<TESObjectREFR> owner, const InventoryUserUIInterfaceEntry& entry,
        Scaleform::GFx::Value& menuObject);

    uint8_t pad410[8];
    DisableHeavyItemsFunc DisableHeavyFunc;  // +418  src: PC_PDB_2019 (field name)
};

// Fills the movie's object of one entry: the shared fields and item card, whether the item fits in the other side's
// carrying capacity, and whether it is in the container.
// src: PC_PDB_2019 0x140b0bca0
void ContainerMenuBase::PopulateMenuObj(BSPointerHandle<TESObjectREFR> ahInventoryRef,
    const InventoryUserUIInterfaceEntry& arEntry, Scaleform::GFx::Value& arMenuObj)
{
    const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(arEntry.hInvHandle);
    if (item) {
        InventoryUserUIUtils::PopulateMenuObj(ahInventoryRef, arEntry, arMenuObj);
        InventoryUserUIUtils::PopulateItemCardInfo(arEntry, arMenuObj);
        bool inContainer = ahInventoryRef != hPlayer_2;
        unsigned int stack = arEntry.GetFirstStack();
        float weight = inContainer ? DisableHeavyFunc.containerWeight : DisableHeavyFunc.playerWeight;
        float capacity = inContainer ? DisableHeavyFunc.containerCapacity : DisableHeavyFunc.playerCapacity;
        TESForm* object = item->object;
        float itemWeight = TESWeightForm::GetFormWeight(object, item->GetInstanceData(stack));
        bool tooHeavy = itemWeight > 0.0f && itemWeight + weight > capacity;
        arMenuObj.SetMember("enabled", Scaleform::GFx::Value(!tooHeavy));
        arMenuObj.SetMember("inContainer", Scaleform::GFx::Value(ahInventoryRef != hPlayer_2));
    }
}
}   // namespace ns_ContainerMenuBase_PopulateMenuObj

// @f4 0x140b0be70  game/interface/menus/ContainerMenuBase.cpp:1072
namespace ns_ContainerMenuBase_SetMenuSuppressed {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };
    union ValueUnion {
        bool BValue;
        unsigned int UIValue;
        void* pData;
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform



// The 3D model of the item a menu shows.  src: PC_PDB_2019 (class name)
class Inventory3DManager {
public:
    // src: PC_PDB_2019 (bound names)
    void DisableRendering(const BSFixedString& arName);
    void EnableRendering(const BSFixedString& arName);
    uint8_t pad00[0x140];
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;                    // +20
    uint8_t pad40[0x10];
    BSFixedString menuName;                           // +50
    uint8_t pad58[0x110];
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and field names)
class ContainerMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    virtual void SetMenuSuppressed(bool aSuppressed);

public:
    std::unique_ptr<BSGFxShaderFXTarget> pPlayerBracketBackground_mc;     // +168
    std::unique_ptr<BSGFxShaderFXTarget> pContainerBracketBackground_mc;  // +170
    uint8_t pad178[0x128];
    Inventory3DManager _3DModelManager;               // +2A0
    uint8_t pad3E0[0x4c];
    bool Suppressed;                                  // +42C
};

// Hides or shows the menu: its movie, the item model and the list backgrounds; tells the movie when the inspect
// view ends.  src: PC_PDB_2019 0x140b0be70
void ContainerMenuBase::SetMenuSuppressed(bool aSuppressed)
{
    bool visible = !aSuppressed;
    menuObj.SetMember("visible", Scaleform::GFx::Value(visible));
    if (aSuppressed) {
        _3DModelManager.DisableRendering(menuName);
    } else {
        _3DModelManager.EnableRendering(menuName);
    }
    pPlayerBracketBackground_mc->SetBackgroundEnabled(visible);
    pContainerBracketBackground_mc->SetBackgroundEnabled(visible);
    Suppressed = aSuppressed;
    if (!aSuppressed) {
        menuObj.Invoke("onEndInspect");
    }
}
}   // namespace ns_ContainerMenuBase_SetMenuSuppressed

// @f4 0x140b0bf90  game/interface/menus/ContainerMenuBase.cpp:877
namespace ns_ContainerMenuBase_UpdateEncumbranceAndCaps {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        bool BValue;
        int IValue;
        unsigned int UIValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value& operator=(bool v)
    {
        SetBoolean(v);
        return *this;
    }
    Value& operator=(int v)
    {
        SetInt(v);
        return *this;
    }
    Value& operator=(unsigned int v)
    {
        SetUInt(v);
        return *this;
    }
    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    void SetInt(int v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Int;
        mValue.IValue = v;
    }
    void SetUInt(unsigned int v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_UInt;
        mValue.UIValue = v;
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The handle of a pointer, split into an index and an age.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};
// A handle to an object of one type.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};


// A placed object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: BSHandleRefObject at
// +20)
class TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    unsigned int GetGoldAmount() const;

    virtual ~TESObjectREFR();
    uint8_t pad08[0x18];
    BSHandleRefObject handleRef;   // +20
};
// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter : public TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    void GetInventoryEncumbrance(float& current, float& max);
};
// The player.  src: reasoned
extern PlayerCharacter* pPlayer_2;

// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    NiPointer(NiPointer&& other) : ptr(other.ptr) { other.ptr = 0; }
    NiPointer& operator=(NiPointer&& other)
    {
        if (this != &other) {
            if (ptr) {
                ptr->handleRef.DecRefCount();
            }
            ptr = other.ptr;
            other.ptr = 0;
        }
        return *this;
    }
    ~NiPointer()
    {
        if (ptr) {
            ptr->handleRef.DecRefCount();
        }
    }
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }
    T* ptr;
};

// Finds objects by handle.  src: PC_PDB_2019 (class name)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // src: PC_PDB_2019 (bound name)
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& object);
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;            // +20
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and layout)
class ContainerMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    virtual void UpdateEncumbranceAndCaps(bool abInContainer, int aCapsDifferential);

    uint8_t pad40[0x3e8];
    BSPointerHandle<TESObjectREFR> hContainerRef;   // +428
};

// Shows the weight and caps of the player, or the caps of the container, with the change to come.
// src: PC_PDB_2019 0x140b0bf90
void ContainerMenuBase::UpdateEncumbranceAndCaps(bool abInContainer, int aCapsDifferential)
{
    float fcurrenc = 0.0f;
    float fmaxenc = 0.0f;
    unsigned int caps = 0;
    if (!abInContainer) {
        pPlayer_2->GetInventoryEncumbrance(fcurrenc, fmaxenc);
        caps = pPlayer_2->GetGoldAmount();
    } else {
        NiPointer<TESObjectREFR> spcontainer;
        {
            NiPointer<TESObjectREFR> found;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hContainerRef, found);
            spcontainer = static_cast<NiPointer<TESObjectREFR>&&>(found);
        }
        if (spcontainer) {
            caps = spcontainer->GetGoldAmount();
        }
    }
    Scaleform::GFx::Value params[5];
    params[0] = abInContainer;
    params[1] = unsigned int(fcurrenc);
    params[2] = unsigned int(fmaxenc);
    params[3] = caps;
    params[4] = aCapsDifferential;
    menuObj.Invoke("UpdateEncumbranceAndCaps", 0, params, 5);
}
}   // namespace ns_ContainerMenuBase_UpdateEncumbranceAndCaps

// @f4 0x140b0c110  game/interface/menus/ContainerMenuBase.cpp:1087
namespace ns_ContainerMenuBase_UpdatePlayerHasJunk {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}


// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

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
};


// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    template <class T>
    T* As()
    {
        if (cFormType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }

    char cTESForm[0x1a];
    unsigned char cFormType;
};

class TESBoundObject : public TESForm
{
};

class TESObjectMISC;

enum
{
    FORM_TYPE_MISC = 35,   // 'MISC'
};

// src: PC_PDB_2019 (TESObjectMISC: its component list at 0x158)
class TESObjectMISC : public TESBoundObject
{
public:
    enum { kFormType = FORM_TYPE_MISC };

    struct ComponentList
    {
        void* pData;
        unsigned int uiCapacity;
        unsigned int uiPad0C;
        unsigned int uiSize;
    };

    char cOBJ_MISC[0x158 - sizeof(TESBoundObject)];
    ComponentList* pComponents;
};


// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, its extra data list at 0x18)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
    };

    static BGSInventoryItem& GetScratchItem();

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

// src: PC_PDB_2019 (TESObjectREFR: pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    char cTESObjectREFR[0xf8];
    BGSInventoryList* pInventoryList;
};

class PlayerCharacter : public TESObjectREFR
{
};

extern PlayerCharacter* pPlayer_2;   // the player
extern const char str_playerHasJunk[];

TESContainer* TESObjectREFR_HasContainer(const TESObjectREFR* apRef);   // TESObjectREFR::HasContainer

namespace Scaleform
{
    namespace GFx
    {
        // src: Scaleform GFx 4 SDK (GFx::Value, 0x18 bytes)
        class Value
        {
        public:
            enum ValueType
            {
                VT_Boolean = 0x02,
                VT_DisplayObject = 0x0a,
                VTC_ManagedBit = 0x40,
                VTC_ConvertBit = 0x80,
                VTC_TypeMask = VTC_ConvertBit | 0x0f,
            };

            class ObjectInterface
            {
            public:
                bool SetMember(void* pData, const char* pName, const Value& value, bool isDObj);
                void ObjectRelease(Value* pVal, void* pObj);
            };

            Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
            }

            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
            bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
            void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }

            bool SetMember(const char* name, const Value& val) { return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject()); }

            union ValueUnion
            {
                bool BValue;
                void* pData;
            };

            ObjectInterface* pObjectInterface;
            ValueType Type;
            ValueUnion mValue;
        };
    }
}

// src: PC_PDB_2019 (ContainerMenuBase: its IMenu's menuObj at 0x20)
class ContainerMenuBase
{
public:
    void UpdatePlayerHasJunk();

    void* pVTable;
    char cIMenu[0x18];
    Scaleform::GFx::Value menuObj;
};

// The inner lambda: checks one stack of the item.
class StackHasJunkFunctor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (!arStack.spExtra->HasQuestObjectAlias())
        {
            TESBoundObject* pObject = rItem.pObject;
            TESObjectMISC* pMisc = (pObject && pObject->cFormType == TESObjectMISC::kFormType) ? pObject->As<TESObjectMISC>() : 0;
            if (pMisc && pMisc->pComponents && pMisc->pComponents->uiSize != 0)
                rbHasJunk = true;
        }
        return rbHasJunk ? BSContainer::Stop : BSContainer::Continue;
    }

    const BGSInventoryItem& rItem;
    bool& rbHasJunk;
};

// The lambda in ContainerMenuBase.cpp: an item that is not a quest item and is a misc object made of components is junk.
class PlayerHasJunkFunctor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        const StackHasJunkFunctor kStackFunctor = { arItem, rbHasJunk };
        arItem.ForEachStack(kStackFunctor);
        return rbHasJunk ? BSContainer::Stop : BSContainer::Continue;
    }

    bool& rbHasJunk;
};

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    const PlayerHasJunkFunctor& rFunctor;
};

void TESContainer_ForEachContainerObject_lambda_3e64961e(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// Tells the menu whether the player carries junk (misc items made of components).
// src: PC_PDB_2019 0x140b0c110
void ContainerMenuBase::UpdatePlayerHasJunk()
{
    bool hasJunk = false;
    const PlayerHasJunkFunctor func = { hasJunk };
    PlayerCharacter* pPlayer = pPlayer_2;
    BGSInventoryList* pList = pPlayer->pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if (func(*it) != BSContainer::Continue)
                break;
        }
    }
    else
    {
        TESContainer* pContainer = TESObjectREFR_HasContainer(pPlayer);
        if (pContainer)
        {
            ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), func };
            TESContainer_ForEachContainerObject_lambda_3e64961e(pContainer, kVisitor);
        }
    }
    menuObj.SetMember(str_playerHasJunk, Scaleform::GFx::Value(hasJunk));
}
}   // namespace ns_ContainerMenuBase_UpdatePlayerHasJunk

// @f4 0x140b0c430  game/interface/menus/ContainerMenuBase.cpp:523
#pragma push_macro("SF_INLINE")
namespace ns_ContainerMenuBase_FXQuantityMenu_ctor {
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    SF_INLINE void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }
    SF_INLINE void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    SF_INLINE void SetString(const char* v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = v;
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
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


// A movie object the game holds.  src: PC_PDB_2019 (class name, bases and size)
class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    // src: PC_PDB_2019 (bound names)
    BSGFxObject(const Scaleform::GFx::Value& value);
    Scaleform::GFx::Value GetMember(const char* name) const;
};
// A display object of a movie.  src: PC_PDB_2019 (class name, bases and field names)
class BSGFxDisplayObject : public BSGFxObject {
public:
    virtual ~BSGFxDisplayObject();
    BSGFxDisplayObject* pParentDisplayObject;   // +40
    uint8_t InitialState[8];                    // +48
};
// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name, bases and field names)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    virtual ~BSGFxShaderFXTarget();
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableVerticalGradient();
    // src: PC_PDB_2019 (bound names)
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& parent, const char* name);

    uint8_t ShaderFX[0x38];                                  // +58
    PointerArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;     // +90
    HUDColorTypes eHUDColorType;                             // +A8
    BackgroundColorTypes eBackgroundColorType;               // +AC
};

// The HUD modes a part shows in.  src: PC_PDB_2019 (struct name)


// The alpha of the shaded objects.  src: reasoned
extern float real_3f800000;

// The base of the container menus.  src: PC_PDB_2019 (class name)
class ContainerMenuBase {
public:
    class FXQuantityMenu;
};
// The quantity box of a container menu.  src: PC_PDB_2019 (class name, base and field names)
class ContainerMenuBase::FXQuantityMenu : public BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    FXQuantityMenu(const BSGFxDisplayObject& arFlashObject, const char* pMemberName);
    virtual ~FXQuantityMenu();

    BSGFxShaderFXTarget Label_tf;                   // +B0
    BSGFxShaderFXTarget Value_tf;                   // +160
    BSGFxShaderFXTarget QuantityBracketHolder_mc;   // +210
};

// Builds a container menu's quantity box: the label, the value and the shaded bracket.
// src: PC_PDB_2019 0x140b0c430
ContainerMenuBase::FXQuantityMenu::FXQuantityMenu(const BSGFxDisplayObject& arFlashObject, const char* pMemberName)
    : BSGFxShaderFXTarget(arFlashObject, pMemberName),
      Label_tf(GetMember("Label_tf")),
      Value_tf(GetMember("Value_tf")),
      QuantityBracketHolder_mc(GetMember("QuantityBracketHolder_mc"))
{
    QuantityBracketHolder_mc.EnableShadedBackground(kBackgroundColor_HUD, real_3f800000);
    ShaderFXObjectsA.push_back(&Label_tf);
    ShaderFXObjectsA.push_back(&Value_tf);
    ShaderFXObjectsA.push_back(&QuantityBracketHolder_mc);
}
}   // namespace ns_ContainerMenuBase_FXQuantityMenu_ctor
#pragma pop_macro("SF_INLINE")

// @f4 0x140b0ca50  game/interface/menus/ContainerMenuBase.cpp:264
namespace ns_ContainerMenuBase_lambda_45b371ad_operator_call {
// src: PC_PDB_2019 0x140b0ca50

struct TESForm0600;
struct BGSInventoryItemStack0600;

struct TBO_InstanceData {
    virtual void Release(uint32_t flags) = 0;
    uint32_t uiRefCount;
};

struct BGSInventoryItem0600 {
    TESForm0600* form;
};

extern "C" float TESWeightForm_GetFormWeight(const void* form, const void* data);
extern "C" TBO_InstanceData* BGSInventoryItem_GetInstanceData(const void* self, uint32_t index);
extern "C" const void* BGSInventoryItem_GetStackAt(const void* self, uint32_t index);
extern "C" void BGSObjectInstance_ctor_TESForm(void* obj, const void* form, const void* data);

struct BGSObjectInstance0600 {
    BGSObjectInstance0600(const TESForm0600* form, const TBO_InstanceData* data) {
        BGSObjectInstance_ctor_TESForm(this, form, data);
    }
    ~BGSObjectInstance0600() {
        TBO_InstanceData* released = data;
        if (released && _InterlockedDecrement(reinterpret_cast<long*>(&released->uiRefCount)) == 0)
            released->Release(1);
    }
    TESForm0600* form;
    TBO_InstanceData* data;
};

struct Actor {
    virtual void unk00() = 0;       virtual void GetFormComponentType() = 0;
    virtual void InitializeDataComponent() = 0;       virtual void ClearDataComponent() = 0;
    virtual void InitComponent() = 0;       virtual void unk28() = 0;
    virtual void unk30() = 0;       virtual void InitializeData() = 0;
    virtual void ClearData() = 0;       virtual void Load() = 0;
    virtual void LoadPartial() = 0;       virtual void LoadEdit() = 0;
    virtual void CreateDuplicateForm() = 0;       virtual void AddChange() = 0;
    virtual void RemoveChange() = 0;       virtual void FindInFileFast() = 0;
    virtual void CheckSaveGame() = 0;       virtual void SaveGame() = 0;
    virtual void LoadGame() = 0;       virtual void InitLoadGame() = 0;
    virtual void FinishLoadGame() = 0;       virtual void Revert() = 0;
    virtual void InitItemImpl() = 0;       virtual void GetRevertFile() = 0;
    virtual void GetDescriptionOwnerFile() = 0;       virtual void GetSavedFormType() = 0;
    virtual void GetFormDetailedString() = 0;       virtual void GetKnown() = 0;
    virtual void GetRandomAnim() = 0;       virtual void GetPlayable() = 0;
    virtual void IsHeadingMarker() = 0;       virtual void IsHeadtrackMarker() = 0;
    virtual void GetDangerous() = 0;      virtual void QHasCurrents() = 0;
    virtual void GetObstacle() = 0;      virtual void QIsLODLandObject() = 0;
    virtual void GetOnLocalMap() = 0;      virtual void GetMustUpdate() = 0;
    virtual void SetOnLocalMap() = 0;      virtual void GetIgnoredBySandbox() = 0;
    virtual void SetDelete() = 0;      virtual void SetAltered() = 0;
    virtual void SaveObjectBound() = 0;      virtual void LoadObjectBound() = 0;
    virtual void SavePreviewTransform() = 0;      virtual void LoadPreviewTransform() = 0;
    virtual void IsBoundObject() = 0;      virtual void IsObject() = 0;
    virtual void IsMagicItem() = 0;      virtual void IsWater() = 0;
    virtual void unk190() = 0;      virtual void unk198() = 0;
    virtual void GetRefCount() = 0;      virtual void GetTextForParsedSubTag() = 0;
    virtual void Copy() = 0;      virtual void BelongsInGroup() = 0;
    virtual void CreateGroupData() = 0;      virtual void GetFormEditorIDLength() = 0;
    virtual void GetFormEditorID() = 0;      virtual void SetFormEditorID() = 0;
    virtual void IsParentForm() = 0;      virtual void IsParentFormTree() = 0;
    virtual void IsFormTypeChild() = 0;      virtual void LoopingActivate() = 0;
    virtual void Activate() = 0;      virtual void SetFormID() = 0;
    virtual void GetObjectTypeName() = 0;      virtual void QAvailableInGame() = 0;
    virtual void GetObjectTemplate() = 0;      virtual void GetPreviewTransform() = 0;
    virtual void GetSoundTagComponent() = 0;      virtual void GetFilledSlots() = 0;
    virtual void GetFilledSlotsImpl() = 0;      virtual void GetDesirability() = 0;
    virtual void Predestroy() = 0;      virtual void PreModelLoaderQueueing() = 0;
    virtual void unk260() = 0;      virtual void unk268() = 0;
    virtual void IsTalking() = 0;      virtual void ForceEditorLocation() = 0;
    virtual void Update3DPosition() = 0;      virtual void UpdateSoundCallBack() = 0;
    virtual void SetDialoguewithPlayer() = 0;      virtual void AddDynamicIdleCRC() = 0;
    virtual void GetPreviousDynamicIdleCRCS() = 0;      virtual void GetFullLODRef() = 0;
    virtual void SetFullLODRef() = 0;      virtual void GetSequencer() = 0;
    virtual void QCanUpdateSync() = 0;      virtual void GetAllowPromoteToPersistent() = 0;
    virtual void DoesFloat() = 0;      virtual void CheckForCurrentAliasPackage() = 0;
    virtual void GetCurrentScene() = 0;      virtual void SetCurrentScene() = 0;
    virtual void UpdateInDialogue() = 0;      virtual void GetExclusiveBranch() = 0;
    virtual void SetExclusiveBranch() = 0;      virtual void StopCurrentDialogue() = 0;
    virtual void FadeCurrentDialogue() = 0;      virtual void PauseCurrentDialogue() = 0;
    virtual void ResumeCurrentDialogue() = 0;      virtual void SetActorCause() = 0;
    virtual void GetActorCause() = 0;      virtual void GetActorWidthOrRefDiameter() = 0;
    virtual void GetActorHeightOrRefBound() = 0;      virtual void GetStartingAngle() = 0;
    virtual void GetStartingLocation() = 0;      virtual void SetStartingPosition() = 0;
    virtual void UpdateRefLight() = 0;      virtual void RemoveItem() = 0;
    virtual void AddWornOutfitImpl() = 0;      virtual void AddWornItem() = 0;
    virtual void unk380() = 0;      virtual void unk388() = 0;
    virtual void SetEquipStateLocked() = 0;      virtual void SendContainerChangedEvent() = 0;
    virtual void UnequipArmorFromSlot() = 0;      virtual void RemoveAllObjectsWorn() = 0;
    virtual void PostRemoveWornObject() = 0;      virtual void Set3DUpdateFlag() = 0;
    virtual void ClearAll3DUpdateFlags() = 0;
    virtual float AdjustItemWeight(const TESForm0600* form, const BGSInventoryItemStack0600* stack,
                         float weight, void* extra) = 0;
};

extern Actor* pPlayer_2;

int32_t ContainerMenuBase_lambda_45b371ad_operator_call(void* context, BGSInventoryItem0600* apItem1, uint32_t auiStackID1,
                      BGSInventoryItem0600* apItem2, uint32_t auiStackID2)
{
    int32_t result = 0;
    {
        TESForm0600* form = apItem1->form;
        TBO_InstanceData* data1 = BGSInventoryItem_GetInstanceData(apItem1, auiStackID1);
        BGSObjectInstance0600 itemInstance1(form, data1);

        form = apItem2->form;
        TBO_InstanceData* data2 = BGSInventoryItem_GetInstanceData(apItem2, auiStackID2);
        BGSObjectInstance0600 itemInstance2(form, data2);

        float weight1 = TESWeightForm_GetFormWeight(apItem1->form, itemInstance1.data);
        weight1 = (0.0f < weight1) ? weight1 : 0.0f;

        float weight2 = TESWeightForm_GetFormWeight(apItem2->form, itemInstance2.data);
        weight2 = (0.0f < weight2) ? weight2 : 0.0f;

        if (apItem1->form && BGSInventoryItem_GetStackAt(apItem1, auiStackID1))
            {
                Actor* h = pPlayer_2;
                TESForm0600* f1 = apItem1->form;
                weight1 = h->AdjustItemWeight(f1, static_cast<const BGSInventoryItemStack0600*>(BGSInventoryItem_GetStackAt(apItem1, auiStackID1)), weight1, 0);
            }

        if (apItem1->form && BGSInventoryItem_GetStackAt(apItem1, auiStackID2))
            {
                Actor* h = pPlayer_2;
                TESForm0600* f2 = apItem2->form;
                weight2 = h->AdjustItemWeight(f2, static_cast<const BGSInventoryItemStack0600*>(BGSInventoryItem_GetStackAt(apItem2, auiStackID2)), weight2, 0);
            }

        if (weight2 > weight1) result = 1; else result = (weight1 > weight2) ? -1 : 0;
    }
    return result;
}
}   // namespace ns_ContainerMenuBase_lambda_45b371ad_operator_call

// @f4 0x140b0d8d0  game/interface/InventoryUserUIInterface.h:305
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ContainerMenuBase_lambda_3dafc956_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESBoundObject;

template <int A, int B>
class BSUntypedPointerHandle {};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    unsigned int uiHandle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace InventoryInterface {
class Handle {
public:
    Handle(ObjectRefHandle ahItemOwner, TESBoundObject* apObject);
    Handle(const Handle& arOther) { InventoryInterface_Handle_ctor_BGSInventoryInterface(arOther); }
    ~Handle() { InventoryInterface_Handle_dtor(); }
    void InventoryInterface_Handle_ctor_BGSInventoryInterface(const Handle& arOther);
    void InventoryInterface_Handle_dtor();
    unsigned int uiID;
};
}

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
};

class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }
    unsigned short* QInternalBuffer() { return Buffer.internal; }
    unsigned short* QHeapBuffer() { return uiUsingInternalBuffer ? 0 : Buffer.heap; }
    unsigned short* QBuffer() { return uiUsingInternalBuffer ? QInternalBuffer() : QHeapBuffer(); }
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union {
        unsigned short internal[4];
        unsigned short* heap;
    } Buffer;
};

class StackIndexArray : public BSTSmallArrayHeapAllocator, public BSTArrayBase {
public:
    StackIndexArray() {}
    StackIndexArray(const StackIndexArray& arOther) { arOther.BSTArray_CopyTo_ushort_8(*this); }
    ~StackIndexArray()
    {
        if (QBuffer()) {
            Deallocate();
            size = 0;
        }
    }
    bool BSTArray_CopyTo_ushort_8(StackIndexArray& arDest) const;
    unsigned short& operator[](unsigned int auiIndex) { return QBuffer()[auiIndex]; }
    unsigned short operator[](unsigned int auiIndex) const
    {
        return const_cast<StackIndexArray*>(this)->QBuffer()[auiIndex];
    }
};

class InventoryUserUIInterfaceEntry {
public:
    InventoryUserUIInterfaceEntry(ObjectRefHandle ahItemOwner, TESBoundObject* apObject, unsigned int auiStackID)
        : hInvHandle(ahItemOwner, apObject)
    {
        AddStackID(auiStackID);
    }
    void AddStackID(unsigned int auiStackID);

    InventoryInterface::Handle hInvHandle;
    StackIndexArray usStackIndexA;
    unsigned int QHandleID() const { return hInvHandle.uiID; }
};

class ContainerMenuBase {
public:
    class ItemSorter {
    public:
        enum SORT_ON_FIELD { SOF_ALPHABETICAL = 0 };

        int operator()(const InventoryUserUIInterfaceEntry& arEntry1, const InventoryUserUIInterfaceEntry& arEntry2) const
        {
            unsigned int uiEntry2StackID = arEntry2.usStackIndexA[0];
            unsigned int uiEntry1StackID = arEntry1.usStackIndexA[0];
            SORT_ON_FIELD eSortField = eSortFieldA[uiCurrentSort];
            return Sort(arEntry1.QHandleID(), arEntry2.QHandleID(), uiEntry1StackID, uiEntry2StackID, eSortField);
        }

        SORT_ON_FIELD eSortFieldA[14];
        unsigned int uiCurrentSort;

    private:
        static int Sort(unsigned int aEntry1HandleID, unsigned int aEntry2HandleID, unsigned int auiEntry1StackID,
                        unsigned int auiEntry2StackID, SORT_ON_FIELD aSortField);
    };
};

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* spStackData;
};

class InvInterfaceStateChangeEventSource {
public:
    void BSTEventSource_InvInterfaceStateChangeEvent_Notify(const InvInterfaceStateChangeEvent& arEvent);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->data) {
            DestructItems(static_cast<T*>(this->data), size);
            this->Deallocate();
            size = 0;
        }
    }
    static void DestructItems(T* apItems, unsigned int auiCount)
    {
        for (unsigned int i = 0; i < auiCount; ++i)
            apItems[i].~T();
    }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    T* begin()
    {
        T* pitem = static_cast<T*>(this->data);
        if (!size)
            pitem = 0;
        return pitem;
    }
    T* end()
    {
        T* pitem;
        if (!size)
            pitem = 0;
        else
            pitem = static_cast<T*>(this->data) + size;
        return pitem;
    }
    void Insert(unsigned int auiIndex, const T& arValue)
    {
        if (InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->data, this->capacity, auiIndex, sizeof(T)))
            new (&static_cast<T*>(this->data)[auiIndex]) T(arValue);
    }
};

class InventoryUserUIInterface : public InvInterfaceStateChangeEventSource {
public:
    unsigned char eventSourceState[0x58];
    ObjectRefHandle hInventoryRef;
    BSTArray<InventoryUserUIInterfaceEntry> stackedEntries;
};

struct ProcessedStack {
    const void* pStack;
    StackIndexArray usStackIDs;
};

// Closure of the lambda run by BGSInventoryItem::ForEachStack.
struct lambda_ForEachStack {
    BSTArray<ProcessedStack, BSScrapArrayAllocator>* pprocessedStacksA;
    unsigned short* puistackID;
    void* pvalidationFunctor;
    const BGSInventoryItem* pitem;
};

void BGSInventoryItem_ForEachStack_lambda_24ffc356(const BGSInventoryItem* apItem, const lambda_ForEachStack& arFunctor);

// Closure of this lambda.
struct lambda_3dafc9562918b247d90c56c317a96471 {
    void* pvalidationFunctor;
    InventoryUserUIInterface* pinterface;
    const ContainerMenuBase::ItemSorter* psorter;
};

template <class T, class Compare>
__forceinline unsigned int SortedInsert(BSTArray<T>& arArray, const T& arValue, const Compare& arCompare)
{
    unsigned int index = ~0u;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            int iresult = arCompare(arValue, arArray[static_cast<unsigned int>(middle)]);
            if (iresult > 0)
                low = middle + 1;
            else if (iresult < 0)
                high = middle - 1;
            else
                index = middle;
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.Insert(index, arValue);
    return index;
}

// src: PC_PDB_2019 0x140b0d8d0
int ContainerMenuBase_lambda_3dafc956_operator_call(const lambda_3dafc9562918b247d90c56c317a96471* apThis, const BGSInventoryItem& arItem)
{
    BSTArray<ProcessedStack, BSScrapArrayAllocator> processedStacksA;
    unsigned short uistackID = 0;
    {
        lambda_ForEachStack functor = {
            &processedStacksA, &uistackID, apThis->pvalidationFunctor, &arItem
        };
        BGSInventoryItem_ForEachStack_lambda_24ffc356(&arItem, functor);
    }

    for (ProcessedStack* pstack = processedStacksA.begin(), *pend = processedStacksA.end(); pstack != pend; ++pstack) {
        InventoryUserUIInterfaceEntry newEntry(apThis->pinterface->hInventoryRef, arItem.pObject, pstack->usStackIDs[0]);
        for (unsigned int i = 1; i < pstack->usStackIDs.size; ++i)
            newEntry.AddStackID(pstack->usStackIDs[i]);

        InvInterfaceStateChangeEvent newAddEvent(
            0, SortedInsert(apThis->pinterface->stackedEntries, newEntry, *apThis->psorter));
        apThis->pinterface->BSTEventSource_InvInterfaceStateChangeEvent_Notify(newAddEvent);
    }
    return BSContainer::Continue;
}
}   // namespace ns_ContainerMenuBase_lambda_3dafc956_operator_call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b0dc60  game/interface/InventoryUserUIInterface.h:305
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ContainerMenuBase_lambda_dfe16f1f_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESBoundObject;

template <int A, int B>
class BSUntypedPointerHandle {};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    unsigned int uiHandle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace InventoryInterface {
class Handle {
public:
    Handle(ObjectRefHandle ahItemOwner, TESBoundObject* apObject);
    Handle(const Handle& arOther) { InventoryInterface_Handle_ctor_BGSInventoryInterface(arOther); }
    ~Handle() { InventoryInterface_Handle_dtor(); }
    void InventoryInterface_Handle_ctor_BGSInventoryInterface(const Handle& arOther);
    void InventoryInterface_Handle_dtor();
    unsigned int uiID;
};
}

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
};

class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }
    unsigned short* QInternalBuffer() { return Buffer.internal; }
    unsigned short* QHeapBuffer() { return uiUsingInternalBuffer ? 0 : Buffer.heap; }
    unsigned short* QBuffer() { return uiUsingInternalBuffer ? QInternalBuffer() : QHeapBuffer(); }
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union {
        unsigned short internal[4];
        unsigned short* heap;
    } Buffer;
};

class StackIndexArray : public BSTSmallArrayHeapAllocator, public BSTArrayBase {
public:
    StackIndexArray() {}
    StackIndexArray(const StackIndexArray& arOther) { arOther.BSTArray_CopyTo_ushort_8(*this); }
    ~StackIndexArray()
    {
        if (QBuffer()) {
            Deallocate();
            size = 0;
        }
    }
    bool BSTArray_CopyTo_ushort_8(StackIndexArray& arDest) const;
    unsigned short& operator[](unsigned int auiIndex) { return QBuffer()[auiIndex]; }
    unsigned short operator[](unsigned int auiIndex) const
    {
        return const_cast<StackIndexArray*>(this)->QBuffer()[auiIndex];
    }
};

class InventoryUserUIInterfaceEntry {
public:
    InventoryUserUIInterfaceEntry(ObjectRefHandle ahItemOwner, TESBoundObject* apObject, unsigned int auiStackID)
        : hInvHandle(ahItemOwner, apObject)
    {
        AddStackID(auiStackID);
    }
    void AddStackID(unsigned int auiStackID);

    InventoryInterface::Handle hInvHandle;
    StackIndexArray usStackIndexA;
    unsigned int QHandleID() const { return hInvHandle.uiID; }
};

class ContainerMenuBase {
public:
    class ItemSorter {
    public:
        enum SORT_ON_FIELD { SOF_ALPHABETICAL = 0 };

        int operator()(const InventoryUserUIInterfaceEntry& arEntry1, const InventoryUserUIInterfaceEntry& arEntry2) const
        {
            unsigned int uiEntry2StackID = arEntry2.usStackIndexA[0];
            unsigned int uiEntry1StackID = arEntry1.usStackIndexA[0];
            SORT_ON_FIELD eSortField = eSortFieldA[uiCurrentSort];
            return Sort(arEntry1.QHandleID(), arEntry2.QHandleID(), uiEntry1StackID, uiEntry2StackID, eSortField);
        }

        SORT_ON_FIELD eSortFieldA[14];
        unsigned int uiCurrentSort;

    private:
        static int Sort(unsigned int aEntry1HandleID, unsigned int aEntry2HandleID, unsigned int auiEntry1StackID,
                        unsigned int auiEntry2StackID, SORT_ON_FIELD aSortField);
    };
};

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* spStackData;
};

class InvInterfaceStateChangeEventSource {
public:
    void BSTEventSource_InvInterfaceStateChangeEvent_Notify(const InvInterfaceStateChangeEvent& arEvent);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->data) {
            DestructItems(static_cast<T*>(this->data), size);
            this->Deallocate();
            size = 0;
        }
    }
    static void DestructItems(T* apItems, unsigned int auiCount)
    {
        for (unsigned int i = 0; i < auiCount; ++i)
            apItems[i].~T();
    }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    T* begin()
    {
        T* pitem = static_cast<T*>(this->data);
        if (!size)
            pitem = 0;
        return pitem;
    }
    T* end()
    {
        T* pitem;
        if (!size)
            pitem = 0;
        else
            pitem = static_cast<T*>(this->data) + size;
        return pitem;
    }
    void Insert(unsigned int auiIndex, const T& arValue)
    {
        if (InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->data, this->capacity, auiIndex, sizeof(T)))
            new (&static_cast<T*>(this->data)[auiIndex]) T(arValue);
    }
};

class InventoryUserUIInterface : public InvInterfaceStateChangeEventSource {
public:
    unsigned char eventSourceState[0x58];
    ObjectRefHandle hInventoryRef;
    BSTArray<InventoryUserUIInterfaceEntry> stackedEntries;
};

struct ProcessedStack {
    const void* pStack;
    StackIndexArray usStackIDs;
};

// Closure of the lambda run by BGSInventoryItem::ForEachStack.
struct lambda_ForEachStack {
    BSTArray<ProcessedStack, BSScrapArrayAllocator>* pprocessedStacksA;
    unsigned short* puistackID;
    void* pvalidationFunctor;
    const BGSInventoryItem* pitem;
};

void BGSInventoryItem_ForEachStack_lambda_626af7a8(const BGSInventoryItem* apItem, const lambda_ForEachStack& arFunctor);

// Closure of this lambda.
struct lambda_dfe16f1f34cd310db60cc908a919e8a2 {
    void* pvalidationFunctor;
    InventoryUserUIInterface* pinterface;
    const ContainerMenuBase::ItemSorter* psorter;
};

template <class T, class Compare>
__forceinline unsigned int SortedInsert(BSTArray<T>& arArray, const T& arValue, const Compare& arCompare)
{
    unsigned int index = ~0u;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            int iresult = arCompare(arValue, arArray[static_cast<unsigned int>(middle)]);
            if (iresult > 0)
                low = middle + 1;
            else if (iresult < 0)
                high = middle - 1;
            else
                index = middle;
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.Insert(index, arValue);
    return index;
}

// src: PC_PDB_2019 0x140b0dc60
int ContainerMenuBase_lambda_dfe16f1f_operator_call(const lambda_dfe16f1f34cd310db60cc908a919e8a2* apThis, const BGSInventoryItem& arItem)
{
    BSTArray<ProcessedStack, BSScrapArrayAllocator> processedStacksA;
    unsigned short uistackID = 0;
    {
        lambda_ForEachStack functor = {
            &processedStacksA, &uistackID, apThis->pvalidationFunctor, &arItem
        };
        BGSInventoryItem_ForEachStack_lambda_626af7a8(&arItem, functor);
    }

    for (ProcessedStack* pstack = processedStacksA.begin(), *pend = processedStacksA.end(); pstack != pend; ++pstack) {
        InventoryUserUIInterfaceEntry newEntry(apThis->pinterface->hInventoryRef, arItem.pObject, pstack->usStackIDs[0]);
        for (unsigned int i = 1; i < pstack->usStackIDs.size; ++i)
            newEntry.AddStackID(pstack->usStackIDs[i]);

        InvInterfaceStateChangeEvent newAddEvent(
            0, SortedInsert(apThis->pinterface->stackedEntries, newEntry, *apThis->psorter));
        apThis->pinterface->BSTEventSource_InvInterfaceStateChangeEvent_Notify(newAddEvent);
    }
    return BSContainer::Continue;
}

}   // namespace ns_ContainerMenuBase_lambda_dfe16f1f_operator_call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b0e5e0  game/interface/InventoryUserUIInterface.h:300
namespace ns_InventoryUserUIInterface_AddEntries_lambda_7fe1c1d2 {
class TESBoundObject;

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(const BSTArrayIterator& aRhs) : pEntry(aRhs.pEntry) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(Visitor& visit) const
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (current != last) {
            result = visit(*current);
            if (result != BSContainer::kContinue)
                break;
            ++current;
        }
        return result;
    }
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};



class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};



class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class BGSInventoryItem
{
public:
    class Stack;
    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};



class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    BSTArray<BGSInventoryItem> Items;  // name is a guess
    float fCachedWeight;               // name is a guess
    BSPointerHandle<TESObjectREFR> hOwner;  // name is a guess
    BSReadWriteLock Lock;              // name is a guess
};

class ContainerMenuBase
{
public:
    class ItemSorter;
};
class InvInterfaceStateChangeEvent;
// Stands for the anonymous <lambda_7fe1c1d2ea0b83bb8783bb95b160ac89> validation lambda.
class lambda_7fe1c1d2ea0b83bb8783bb95b160ac89;
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
public:
    template <class Validator, class Sorter>
    void AddEntries(const Validator& arValidationFunc, const Sorter& arSortingFunc);

    BSPointerHandle<TESObjectREFR> hInventoryRef;
};

// Name is ours: the original is the anonymous <lambda_3dafc9562918b247d90c56c317a96471>;
// ContainerMenuBase_lambda_3dafc956_operator_call is its operator().
struct EntryVisitor;
BSContainer::ForEachResult ContainerMenuBase_lambda_3dafc956_operator_call(const EntryVisitor&, BGSInventoryItem&);

struct EntryVisitor
{
    const lambda_7fe1c1d2ea0b83bb8783bb95b160ac89& validation;
    InventoryUserUIInterface* owner;
    const ContainerMenuBase::ItemSorter& sorting;

    BSContainer::ForEachResult operator()(BGSInventoryItem& item) const
    {
        return ContainerMenuBase_lambda_3dafc956_operator_call(*this, item);
    }
};

// src: PC_PDB_2019 0x140b0e5e0
template <>
void InventoryUserUIInterface::AddEntries(
    const lambda_7fe1c1d2ea0b83bb8783bb95b160ac89& arValidationFunc,
    const ContainerMenuBase::ItemSorter& arSortingFunc)
{
    NiPointer<TESObjectREFR> spcontainerRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hInventoryRef, spcontainerRef);
    if (spcontainerRef) {
        BGSInventoryList* list = spcontainerRef->pInventoryList;
        if (list) {
            EntryVisitor visitor = { arValidationFunc, this, arSortingFunc };
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(list->Lock);
            list->Items.ForEach(visitor);
        }
    }
}
}   // namespace ns_InventoryUserUIInterface_AddEntries_lambda_7fe1c1d2

// @f4 0x140b0e6d0  game/interface/InventoryUserUIInterface.h:300
namespace ns_InventoryUserUIInterface_AddEntries_IValidFunc {
class TESBoundObject;

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(const BSTArrayIterator& aRhs) : pEntry(aRhs.pEntry) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(Visitor& visit) const
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (current != last) {
            result = visit(*current);
            if (result != BSContainer::kContinue)
                break;
            ++current;
        }
        return result;
    }
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};



class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};



class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class BGSInventoryItem
{
public:
    class Stack;
    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};



class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    BSTArray<BGSInventoryItem> Items;  // name is a guess
    float fCachedWeight;               // name is a guess
    BSPointerHandle<TESObjectREFR> hOwner;  // name is a guess
    BSReadWriteLock Lock;              // name is a guess
};

class ContainerMenuBase
{
public:
    class ItemSorter;
    class IValidFunc;
};
class InvInterfaceStateChangeEvent;
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
protected:
    template <class Validator, class Sorter>
    void AddEntries(const Validator& arValidationFunc, const Sorter& arSortingFunc);

public:
    BSPointerHandle<TESObjectREFR> hInventoryRef;
};

// Name is ours: the original is the anonymous <lambda_dfe16f1f34cd310db60cc908a919e8a2>;
// ContainerMenuBase_lambda_dfe16f1f_operator_call is its operator().
struct ContainerMenuEntryVisitor;
BSContainer::ForEachResult ContainerMenuBase_lambda_dfe16f1f_operator_call(const ContainerMenuEntryVisitor&, BGSInventoryItem&);

struct ContainerMenuEntryVisitor
{
    const ContainerMenuBase::IValidFunc& validation;
    InventoryUserUIInterface* owner;
    const ContainerMenuBase::ItemSorter& sorting;

    BSContainer::ForEachResult operator()(BGSInventoryItem& item) const
    {
        return ContainerMenuBase_lambda_dfe16f1f_operator_call(*this, item);
    }
};

// src: PC_PDB_2019 0x140b0e6d0
template <>
void InventoryUserUIInterface::AddEntries(
    const ContainerMenuBase::IValidFunc& arValidationFunc,
    const ContainerMenuBase::ItemSorter& arSortingFunc)
{
    NiPointer<TESObjectREFR> spcontainerRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hInventoryRef, spcontainerRef);
    if (spcontainerRef) {
        BGSInventoryList* list = spcontainerRef->pInventoryList;
        if (list) {
            ContainerMenuEntryVisitor visitor = { arValidationFunc, this, arSortingFunc };
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(list->Lock);
            list->Items.ForEach(visitor);
        }
    }
}
}   // namespace ns_InventoryUserUIInterface_AddEntries_IValidFunc

// @f4 0x140b0e9c0  bscore/BSTArray.h:614
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_ConditionalRemove_lambda_ae555a86 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T* operator->() const { return pItem; }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);

private:
    // Adds one element's room at the end; returns its index (-1 when the array could not grow).
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        return BSTArrayBase::AddUninitialized(kAllocator, Allocator::capacity, sizeof(T));
    }

public:
    // Appends a copy of the item; returns its index (-1 when the array could not grow).
    uint32_t Add(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (Allocator::data + uiIndex) T(arItem);
        return uiIndex;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    __forceinline void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }

    __forceinline BSTArrayIterator<T> RemoveFastAt(BSTArrayIterator<T> aIter)
    {
        const uint32_t uiIndex = (uint32_t)(aIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    // Removes the element and returns an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aIter)
    {
        const uint32_t uiIndex = (uint32_t)(aIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
};


// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return bLocal ? cLocal : pHeap; }

    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
    ~BSTSmallArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }
};

namespace InventoryInterface
{
    // src: PC_PDB_2019 (InventoryInterface::Handle: the id of an inventory entry)
    struct Handle
    {
        ~Handle() throw();

        unsigned int uiID;
    };
}

// src: PC_PDB_2019 (InventoryUserUIInterfaceEntry, 32 bytes: the entry's handle and its stack indices)
class InventoryUserUIInterfaceEntry
{
public:
    InventoryInterface::Handle invHandle;
    BSTSmallArray<unsigned int, 2> stackIndex;   // 0x08
};

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryInterface; windows.h renames GetObject to GetObjectA)
class BGSInventoryInterface
{
public:
    TESBoundObject* GetObjectA(const unsigned int& auiHandleID) const;
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;   // the inventory interface singleton

// src: PC_PDB_2019 (InvInterfaceStateChangeEvent)
struct InvInterfaceStateChangeEvent
{
    unsigned int uiType;    // 1: an entry was removed
    unsigned int uiIndex;   // its index
};

// src: PC_PDB_2019 (BSTEventSource<T>)
template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);
};

// The lambda that drops the entries whose object no longer exists, reporting each removed entry's index to the event
// source (the index counts the entries kept so far).
class lambda_ae555a8627ab86319699225258c7636f
{
public:
    BSContainer::ForEachResult operator()(const InventoryUserUIInterfaceEntry& arEntry, bool& rbRemove) const
    {
        rbRemove = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->GetObjectA(arEntry.invHandle.uiID) == 0;
        if (rbRemove)
        {
            const unsigned int uiIndex = *puiIndex;
            const InvInterfaceStateChangeEvent kEvent = { 1, uiIndex };
            pEventSource->Notify(kEvent);
        }
        else
            ++*puiIndex;
        return BSContainer::Continue;
    }

    void* pOwner;
    unsigned int* puiIndex;
    BSTEventSource<InvInterfaceStateChangeEvent>* pEventSource;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x140b0e9c0
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    BSTArrayIterator<T> it = begin();
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<InventoryUserUIInterfaceEntry>::ConditionalRemove<lambda_ae555a8627ab86319699225258c7636f>(const lambda_ae555a8627ab86319699225258c7636f& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_ae555a86
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b0f180  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_3a6dacf1 {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3a6dacf1(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_3e64961e(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3a6dacf1(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_3e64961e(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_3a6dacf1

// @f4 0x140b0f210  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_3dafc956 {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3dafc956(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_d8c9897b(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3dafc956(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_d8c9897b(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_3dafc956

// @f4 0x140b0f2a0  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_dfe16f1f {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dfe16f1f(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_26f6d9d0(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dfe16f1f(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_26f6d9d0(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_dfe16f1f

// @f4 0x140b0f620  shared/misc/BGSInventoryItem.h:265
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSInventoryItem_ForEachStack_lambda_626af7a8 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}


class TESBoundObject : public TESObject
{
};


struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

template <uint32_t T_LOCAL_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiCapacity = 0;
        bLocal = 1;
    }

    void* QBuffer()
    {
        return bLocal ? aLocal : pHeap;
    }

    uint32_t QAllocSize() const
    {
        return uiCapacity;
    }

    bool HasAllocated() const
    {
        return bLocal != 0 || pHeap != 0;
    }

    union
    {
        uint8_t aLocal[T_LOCAL_SIZE];
        void* pHeap;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    BSTArray(const BSTArray& arOther);
    ~BSTArray()
    {
        if (this->HasAllocated())
        {
            Allocator::Deallocate();
            this->size = 0;
        }
    }

    T* begin()
    {
        T* p = 0;
        if (this->size)
        {
            p = static_cast<T*>(this->QBuffer());
        }
        return p;
    }

    T* end()
    {
        if (!this->size)
        {
            return 0;
        }
        return static_cast<T*>(this->QBuffer()) + this->size;
    }

    uint32_t push_back(const T& arValue)
    {
        uint32_t uiIndex = this->AddUninitialized(
            BSTArrayAllocatorFunctor<Allocator>(this),
            this->QAllocSize(),
            sizeof(T));
        if (uiIndex != 0xFFFFFFFFu)
        {
            T* pSlot = static_cast<T*>(this->QBuffer()) + uiIndex;
            if (pSlot)
            {
                ::new (pSlot) T(arValue);
            }
        }
        return uiIndex;
    }
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint8_t aStackHeader[0x10];
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;
        ExtraDataList* pExtra;
    };

    template <class Functor>
    BSContainer::ForEachResult ForEachStack(const Functor& arFunctor) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};

namespace InventoryUserUIUtils
{
    bool IsValidItem(const BGSInventoryItem& arItem, uint32_t auiStackIndex);
}


struct QuickContainerGroupedStack
{
    const BGSInventoryItem::Stack* pStack;
    BSTArray<uint16_t, BSTSmallArrayHeapAllocator<8> > aStackIDs;
};

// The item filter the grouping lambda consults: one virtual test per stack.
class IValidFunc
{
public:
    virtual bool operator()(const BGSInventoryItem& arItem, uint16_t auiStackIndex) const;
};

// The stack-grouping lambda that tests each ungrouped stack against a filter.
struct lambda_626af7a893d60168d168f63050b8f707
{
    BSTArray<QuickContainerGroupedStack, BSScrapArrayAllocator>& rGroupedStacks;
    uint16_t& rStackIndex;
    const IValidFunc& rFilter;
    const BGSInventoryItem& rItem;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        bool bFound = false;
        for (QuickContainerGroupedStack& rEntry : rGroupedStacks)
        {
            const ExtraDataList* pOther = rEntry.pStack->pExtra;
            if (!arStack.pExtra->CompareListForUI(*pOther))
            {
                rEntry.aStackIDs.push_back(rStackIndex);
                bFound = true;
            }
        }

        if (!bFound)
        {
            if (rFilter(rItem, rStackIndex))
            {
                QuickContainerGroupedStack kEntry;
                kEntry.pStack = &arStack;
                kEntry.aStackIDs.push_back(rStackIndex);
                rGroupedStacks.push_back(kEntry);
            }
        }

        ++rStackIndex;
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140b0f620
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<lambda_626af7a893d60168d168f63050b8f707>(
    const lambda_626af7a893d60168d168f63050b8f707& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const Stack* pStack = spStackData.pObject;
    while (eResult == BSContainer::kContinue)
    {
        if (!pStack)
        {
            break;
        }
        eResult = arFunctor(*pStack);
        pStack = pStack->spNextStack.pObject;
    }
    return eResult;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_626af7a8
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b0f870  game/interface/InventoryUserUIInterface.h:210
namespace ns_InventoryUserUIInterface_RemoveEntries_lambda_1726fa33 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes the element (the order is kept) and returns an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
};

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryInterface)
class BGSInventoryInterface
{
public:
    TESBoundObject* GetObjectA(const unsigned int& auiHandleID) const;
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;   // BGSInventoryInterface singleton

namespace InventoryUserUIUtils
{
    bool ShouldPerformPartialUpdate(const TESBoundObject* apObject, const BSTArray<const TESBoundObject*>& arObjects, bool abFlagA, bool abFlagB);
}

// src: PC_PDB_2019 (InvInterfaceStateChangeEvent: the change and the entry index)
struct InvInterfaceStateChangeEvent
{
    int eChange;
    unsigned int uiIndex;
};

// src: PC_PDB_2019 (BSTEventSource)
template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

// src: PC_PDB_2019 (InventoryUserUIInterfaceEntry, 32 bytes: the inventory handle first, then the stack indices)
class InventoryUserUIInterfaceEntry
{
public:
    unsigned int uiHandleID;
    char cData04[0x1c];
};

// The removal test of a partial update: whether an entry's object is among the changed objects.
class lambda_1726fa33ba5fe02f2861e3f0136c0e87
{
public:
    bool operator()(const InventoryUserUIInterfaceEntry& arEntry) const
    {
        return InventoryUserUIUtils::ShouldPerformPartialUpdate(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->GetObjectA(arEntry.uiHandleID), rObjects, rbFlagA, rbFlagB);
    }

    const BSTArray<const TESBoundObject*>& rObjects;   // the captures, by reference
    const bool& rbFlagA;
    const bool& rbFlagB;
};

// src: PC_PDB_2019 (InventoryUserUIInterface, 128 bytes: its event source first, the stacked entries at 0x60)
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
public:
    template <class F>
    void RemoveEntries(const F& arRemovalFunc);

    char cEventSource[0x58];
    unsigned int hInventoryRef;                                  // 0x58
    unsigned int uiPad5C;
    BSTArray<InventoryUserUIInterfaceEntry> StackedEntriesA;     // 0x60
    bool bEntriesInvalid;                                        // 0x78
};

// Removes the entries the function picks, telling the listeners the index of each one removed.
// src: PC_PDB_2019 0x140b0f870
template <class F>
void InventoryUserUIInterface::RemoveEntries(const F& arRemovalFunc)
{
    unsigned int uiIndex = 0;
    BSTArrayIterator<InventoryUserUIInterfaceEntry> it = StackedEntriesA.begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != StackedEntriesA.end() && eResult == BSContainer::Continue)
    {
        if (arRemovalFunc(*it))
        {
            InvInterfaceStateChangeEvent kEvent = { 1, uiIndex };
            Notify(kEvent);
            it = StackedEntriesA.RemoveAt(it);
        }
        else
        {
            ++uiIndex;
            ++it;
        }
    }
}

template void InventoryUserUIInterface::RemoveEntries<lambda_1726fa33ba5fe02f2861e3f0136c0e87>(const lambda_1726fa33ba5fe02f2861e3f0136c0e87& arRemovalFunc);
}   // namespace ns_InventoryUserUIInterface_RemoveEntries_lambda_1726fa33

// @f4 0x140b0fab0  game/interface/InventoryUserUIInterface.h:235
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_InventoryUserUIInterface_UpdateInventory_Partial_ContainerMenuBase {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140b0fab0 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; untouched ranges are gaps named by their offset)


class TESBoundObject : public TESObject
{
public:
    unsigned char unknown020[0x48];
};


template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(QBuffer())); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(QBuffer()) + size); }
};



struct BSPointerHandleStandIn
{
    unsigned int iBits;
};

namespace ContainerMenuBase
{
    class IValidFunc
    {
    public:
        virtual bool operator()(const TESBoundObject* apObject) const = 0;
    };
    class ItemSorter;
}

namespace InventoryUserUIUtils
{
    bool ShouldPerformPartialUpdate(const TESBoundObject* apObject, const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arUpdateItemsA, bool abUpdateWeaponData, bool abUpdateArmorData);
}

class InventoryUserUIInterface;

// The first lambda of UpdateInventory_Partial (no captures) as a closure at namespace scope; its call operator is declared only.
// Its RemoveEntries instance has no shared-map name, so it is reached through the non-template overload RemoveEntries.
struct RemoveMissingObjects
{
    bool operator()(const InventoryUserUIInterfaceEntry& arEntry) const;
};

// The second and third lambdas as closures named as the shared map names the game's lambda types, with the captures the game builds on its stack;
// their call operators are declared only (they run inside the called RemoveEntries / AddEntries instances).
class lambda_1726fa33ba5fe02f2861e3f0136c0e87
{
public:
    bool operator()(const InventoryUserUIInterfaceEntry& arEntry) const;
    const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arUpdateItemsA;
    bool& weapon;
    bool& armor;
    lambda_1726fa33ba5fe02f2861e3f0136c0e87(const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& aItems, bool& abWeapon, bool& abArmor) : arUpdateItemsA(aItems), weapon(abWeapon), armor(abArmor) {}
};

class lambda_7fe1c1d2ea0b83bb8783bb95b160ac89
{
public:
    bool operator()(const TESBoundObject* apObject) const;
    const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arUpdateItemsA;
    bool& weapon;
    bool& armor;
    const ContainerMenuBase::IValidFunc& arValidationFunc;
    lambda_7fe1c1d2ea0b83bb8783bb95b160ac89(const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& aItems, bool& abWeapon, bool& abArmor, const ContainerMenuBase::IValidFunc& aValid) : arUpdateItemsA(aItems), weapon(abWeapon), armor(abArmor), arValidationFunc(aValid) {}
};

class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
public:
    template <class TValidFunc, class TSortFunc>
    void UpdateInventory_Partial(const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arUpdateItemsA, const TValidFunc& arValidationFunc, const TSortFunc& arSortingFunc);

    template <class TPredicate>
    void RemoveEntries(const TPredicate& arPredicate);

    void RemoveEntries(const RemoveMissingObjects& arPredicate);

    template <class TPredicate, class TSortFunc>
    void AddEntries(const TPredicate& arPredicate, const TSortFunc& arSortingFunc);

    BSPointerHandleStandIn hInventoryRef;  // 58
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;  // 60
    bool bEntriesInvalid;  // 78
};

template <>
void InventoryUserUIInterface::UpdateInventory_Partial<ContainerMenuBase::IValidFunc, ContainerMenuBase::ItemSorter>(const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arUpdateItemsA, const ContainerMenuBase::IValidFunc& arValidationFunc, const ContainerMenuBase::ItemSorter& arSortingFunc)
{
    bool shouldUpdateWeaponData = false;
    bool shouldUpdateArmorData = false;
    for (BSTArrayConstIterator<const TESBoundObject*> iter = arUpdateItemsA.begin(), iterEnd = arUpdateItemsA.end(); iter != iterEnd; ++iter)
    {
        if (*iter)
        {
            shouldUpdateWeaponData = shouldUpdateWeaponData || (*iter)->cFormType == 0x2b || (*iter)->cFormType == 0x1d;
            shouldUpdateArmorData = shouldUpdateArmorData || (*iter)->cFormType == 0x1d;
        }
    }

    RemoveEntries(RemoveMissingObjects());
    RemoveEntries(lambda_1726fa33ba5fe02f2861e3f0136c0e87(arUpdateItemsA, shouldUpdateWeaponData, shouldUpdateArmorData));
    AddEntries(lambda_7fe1c1d2ea0b83bb8783bb95b160ac89(arUpdateItemsA, shouldUpdateWeaponData, shouldUpdateArmorData, arValidationFunc), arSortingFunc);
    bEntriesInvalid = false;
}
}   // namespace ns_InventoryUserUIInterface_UpdateInventory_Partial_ContainerMenuBase
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x142a83130  game/interface/menus/ContainerMenuBase.cpp:56
namespace ns_init_fUIHUDGlass_TranslateY {
// src: PC_PDB_2019 0x142a83130: fUIHUDGlass_TranslateY. One definition, two functions: its dynamic initializer 0x142a83130 and its atexit
// destructor 0x142bcbd50.
SettingT<INISettingCollection> fUIHUDGlass_TranslateY("fUIHUDGlass_TranslateY:Interface", 350.0f);
}   // namespace ns_init_fUIHUDGlass_TranslateY

// @f4 0x142a83210  game/interface/menus/ContainerMenuBase.cpp:54
// src: PC_PDB_2019 0x142a83210: sHUDGlassMesh_Shadow. One definition, two functions: its dynamic initializer 0x142a83210 and its atexit
// destructor 0x142bcbdd0.
SettingT<INISettingCollection> sHUDGlassMesh_Shadow("sHUDGlassMesh_Shadow:Interface", "HUDShadow");

// @f4 0x142a83270  game/interface/menus/ContainerMenuBase.cpp:53
namespace ns_init_sHUDGlassNif {
// src: PC_PDB_2019 0x142a83270: sHUDGlassNif. One definition, two functions: its dynamic initializer 0x142a83270 and its atexit
// destructor 0x142bcbe10.
SettingT<INISettingCollection> sHUDGlassNif("sHUDGlassNif:Interface", "Interface/Objects/HUDGlassFlat.nif");
}   // namespace ns_init_sHUDGlassNif

// @f4 0x142bcbb90
// src: PC_PDB_2019 0x142a82da0: fContainer3DItemScreenPosX. One definition, two functions: its dynamic initializer 0x142a82da0 and its atexit
// destructor 0x142bcbb90.
SettingT<INISettingCollection> fContainer3DItemScreenPosX("fContainer3DItemScreenPosX:Interface", 0.5f);

// @f4 0x142bcbbd0
// src: PC_PDB_2019 0x142a82e10: fContainer3DItemScreenPosY. One definition, two functions: its dynamic initializer 0x142a82e10 and its atexit
// destructor 0x142bcbbd0.
SettingT<INISettingCollection> fContainer3DItemScreenPosY("fContainer3DItemScreenPosY:Interface", 0.35f);

// @f4 0x142bcbc10
// src: PC_PDB_2019 0x142a82e80: fContainerMenu_MaxZoomDistance. One definition, two functions: its dynamic initializer 0x142a82e80 and its atexit
// destructor 0x142bcbc10.
SettingT<INISettingCollection> fContainerMenu_MaxZoomDistance("fContainerMenu_MaxZoomDistance:Interface", 40.0f);

// @f4 0x142bcbc50
// src: PC_PDB_2019 0x142a82ef0: fContainerMenu_MinZoomDistance. One definition, two functions: its dynamic initializer 0x142a82ef0 and its atexit
// destructor 0x142bcbc50.
SettingT<INISettingCollection> fContainerMenu_MinZoomDistance("fContainerMenu_MinZoomDistance:Interface", -40.0f);

// @f4 0x142bcbc90
// src: PC_PDB_2019 0x142a82f60: fContainerMenu_ThumbstickAxisMin. One definition, two functions: its dynamic initializer 0x142a82f60 and its atexit
// destructor 0x142bcbc90.
SettingT<INISettingCollection> fContainerMenu_ThumbstickAxisMin("fContainerMenu_ThumbstickMin:Interface", 0.35f);

// @f4 0x142bcbcd0
// src: PC_PDB_2019 0x142a82fd0: fContainerMenu_ThumbstickToZoomSpeed. One definition, two functions: its dynamic initializer 0x142a82fd0 and its atexit
// destructor 0x142bcbcd0.
SettingT<INISettingCollection> fContainerMenu_ThumbstickToZoomSpeed("fContainerMenu_ThumbstickToZoomSpeed:Interface", 35.0f);

// @f4 0x142bcbd10
// src: PC_PDB_2019 0x142a830c0: fUIHUDGlass_TranslateX. One definition, two functions: its dynamic initializer 0x142a830c0 and its atexit
// destructor 0x142bcbd10.
SettingT<INISettingCollection> fUIHUDGlass_TranslateX("fUIHUDGlass_TranslateX:Interface", 0.0f);

// @f4 0x142bcbd50
namespace ns_atexit_fUIHUDGlass_TranslateY {
// src: PC_PDB_2019 0x142a83130: fUIHUDGlass_TranslateY. One definition, two functions: its dynamic initializer 0x142a83130 and its atexit
// destructor 0x142bcbd50.
SettingT<INISettingCollection> fUIHUDGlass_TranslateY("fUIHUDGlass_TranslateY:Interface", 350.0f);
}   // namespace ns_atexit_fUIHUDGlass_TranslateY

// @f4 0x142bcbd90
// src: PC_PDB_2019 0x142a831a0: fUIHUDGlass_TranslateZ. One definition, two functions: its dynamic initializer 0x142a831a0 and its atexit
// destructor 0x142bcbd90.
SettingT<INISettingCollection> fUIHUDGlass_TranslateZ("fUIHUDGlass_TranslateZ:Interface", 0.0f);

// @f4 0x142bcbdd0
namespace ns_atexit_sHUDGlassMesh_Shadow {
// src: PC_PDB_2019 0x142a83210: sHUDGlassMesh_Shadow. One definition, two functions: its dynamic initializer 0x142a83210 and its atexit
// destructor 0x142bcbdd0.
SettingT<INISettingCollection> sHUDGlassMesh_Shadow("sHUDGlassMesh_Shadow:Interface", "HUDShadow");
}   // namespace ns_atexit_sHUDGlassMesh_Shadow

// @f4 0x142bcbe10
// src: PC_PDB_2019 0x142a83270: sHUDGlassNif. One definition, two functions: its dynamic initializer 0x142a83270 and its atexit
// destructor 0x142bcbe10.
SettingT<INISettingCollection> sHUDGlassNif("sHUDGlassNif:Interface", "Interface/Objects/HUDGlassFlat.nif");
