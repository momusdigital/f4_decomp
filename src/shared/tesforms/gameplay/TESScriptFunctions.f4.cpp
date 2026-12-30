// Functions of shared/tesforms/gameplay/TESScriptFunctions in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "NiMatrix3.h"
#include "BSExtraData.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <string.h>
#include "BSTArray.h"
#include <new>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "BSHandleRefObject.h"
#include "BSScrapArray.h"
#include <stdlib.h>
#include "ScriptLocals.h"
#include "SCRIPT_PARAMETER.h"
#include "NiAVObject.h"
#include "TESFileContainer.h"
#include "BaseFormComponent.h"
#include "Actor.h"
#include "shared/BGSPackageDataList.h"
#include "shared/ConditionCheckParams.h"
#include "shared/HandleManager.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BSTArrayIterator.h"
#include "NiPointer.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "NiPoint3A.h"
#include "IAnimationGraphManagerHolder.h"
#include "BSPointerHandle.h"
#include "types/MagicCaster.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSEquipSlot.h"
#include "types/ExtraDataList.h"
#include "types/MapMarkerData.h"
#include "shared/BGSLocalizedString.h"
#include "types/TESConditionItem.h"
#include "types/TESFullName.h"
#include "types/BGSMenuIcon.h"
#include "types/ScrapHeap.h"
#include "types/BGSKeyword.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/TESTopicInfo.h"
#include "types/BGSSoundOutput.h"
#include "types/BGSSoundCategory.h"
#include "types/BGSAction.h"
#include "types/BGSEncounterZone.h"
#include "types/BGSPrimitive.h"
#include "types/INSTANCE_FILTER.h"
#include "types/ModelReferenceEffect.h"
#include "types/ShaderReferenceEffect.h"
#include "types/TESEffectShader.h"
#include "types/TESObjectCELL.h"
#include "types/FORM.h"
#include "types/FORM_GROUP.h"
#include "types/BGSStoryEvent.h"
#include "types/NiTimeController.h"
#include "types/Script.h"
#include "enums/BSContainer.h"

// @f4 0x1404ef090  shared/tesforms/gameplay/TESScriptFunctions.cpp:420
namespace ns_Script_MessageFunction {
class TESObjectREFR : public TESForm {
public:
  bool HasFormFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
};
class TESCondition {
public:
  TESConditionItem* head;
  bool IsTrue(TESObjectREFR *, TESObjectREFR *) const;
};
struct MESSAGEBOX_BUTTON {
  BGSLocalizedString text;
  TESCondition conditions;
};
class BSString {
public:
  char *pString;
  unsigned short usLength, usMaxLength;
  BSString() : pString(0), usLength(0), usMaxLength(0) {}
  ~BSString() {
    char *data = pString;
    if (data)
      MemoryManager::Instance().Deallocate(data, false);
  }
  const char *c_str() const { return pString ? pString : ""; }
  unsigned length() const {
    return usLength == 0xffff ? static_cast<unsigned>(strlen(pString))
                              : usLength;
  }
};
class TESDescription : public BaseFormComponent {
public:
  unsigned uiFileOffset, uiChunkOffset, descriptionID;
  void Get(BSString *, TESForm *);
};
class TESQuest;
class BGSMessage : public TESForm, public TESFullName, public TESDescription {
public:
  BGSMenuIcon* pIcon;
  TESQuest* pOwnerQuest;
  BSSimpleList<MESSAGEBOX_BUTTON *> ButtonList;
  const char *SWFFile;
  const char *ShortName;
  unsigned Flags;
  static bool IsValidMessageText(const char *);
};
class IMessageBoxCallback {
public:
  virtual ~IMessageBoxCallback();
  unsigned refs;
  IMessageBoxCallback() : refs(0) {}
};
extern void Script_HandleMessageMenu(unsigned);
class DefaultMessageBoxCallback : public IMessageBoxCallback {
public:
  virtual ~DefaultMessageBoxCallback();
  void (*callback)(unsigned);
  explicit DefaultMessageBoxCallback(void (*fn)(unsigned)) : callback(fn) {}
};
enum WARNING_TYPES { kScriptWarning = 26 };
class MessageMenuManager {
public:
  void Create(const char *, const char *, IMessageBoxCallback *, WARNING_TYPES,
              const char *, const char *, const char *, const char *, bool);
};
extern MessageMenuManager *BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern TESObjectREFR *pPlayer_2;
extern signed char Script_m_cButtonValue;
extern unsigned Script_m_iButtonOwner;
namespace SendHUDMessage {
void ShowHUDMessage(const char *, const char *, bool, bool);
}

class Script : public TESForm {
public:
  static bool MessageFunction(const SCRIPT_PARAMETER *, const char *,
                              TESObjectREFR *, TESObjectREFR *, Script *,
                              ScriptLocals *, float &, unsigned &);
  static bool ParseParameters(const SCRIPT_PARAMETER *, const char *,
                              unsigned &, TESObjectREFR *, TESObjectREFR *,
                              Script *, ScriptLocals *, ...);
  static bool BuildMessageBoxStringFromParameters(const SCRIPT_PARAMETER *,
                                                  const char *, TESObjectREFR *,
                                                  TESObjectREFR *, Script *,
                                                  ScriptLocals *, float &,
                                                  unsigned &, const char *,
                                                  char *, unsigned __int64);
};

// src: PC_PDB_2019 0x1404ef090
bool Script::MessageFunction(const SCRIPT_PARAMETER *apParameters,
                             const char *apCompiledParams,
                             TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript,
                             ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned &auiOffset) {
  BGSMessage *pmessage = 0;
  if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                       apContainer, apScript, apScriptLocals, &pmessage))
    return false;
  if (!pmessage)
    return false;
  BSString messtext;
  pmessage->Get(&messtext, 0);
  BGSMessage::IsValidMessageText(messtext.c_str());
  unsigned length = messtext.length() * 3 / 2;
  length = length > 1024 ? length : 1024;
  MemoryManager::AutoScrapBuffer messageBoxStringBuffer(length + 1, 8);
  char *msgtext = static_cast<char *>(messageBoxStringBuffer.pPtr);
  if (!BuildMessageBoxStringFromParameters(
          apParameters, apCompiledParams, apRefObject, apContainer, apScript,
          apScriptLocals, afReturnValue, auiOffset, messtext.c_str(), msgtext,
          length))
    return false;
  Script_m_cButtonValue = -1;
  Script_m_iButtonOwner = 0;
  if (apRefObject && !apRefObject->HasFormFlag(14))
    Script_m_iButtonOwner = apRefObject->iFormID;
  else if (apScript)
    Script_m_iButtonOwner = apScript->iFormID;
  else
    return false;

  int count = 0;
  bool empty = true;
  const char *buttons[3] = {};
  for (BSSimpleList<MESSAGEBOX_BUTTON *> *entry = &pmessage->ButtonList;
       entry && entry->m_item && count < 3u; entry = entry->m_pkNext, ++count) {
    if (entry->m_item->conditions.IsTrue(pPlayer_2, 0)) {
      buttons[count] = entry->m_item->text.QString();
      empty = false;
    } else
      buttons[count] = " ";
  }
  if (empty)
    buttons[0] = "OK";
  if (pmessage->Flags & 1) {
    IMessageBoxCallback *callback =
        new DefaultMessageBoxCallback(Script_HandleMessageMenu);
    BSTSingletonSDMBase_pinstanceS_MessageMenuManager->Create("", msgtext, callback, kScriptWarning, buttons[0],
                          buttons[1], buttons[2], 0, false);
  } else if (msgtext && *msgtext)
    SendHUDMessage::ShowHUDMessage(msgtext, 0, true, true);
  return true;
}
}   // namespace ns_Script_MessageFunction

// @f4 0x1404ef7c0  shared/tesforms/gameplay/TESScriptFunctions.cpp:839
namespace ns_Script_AddItemFunction {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), pBuffer(nullptr), uiAllocSize(0) {}
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

class TESForm;
class TESBoundObject;

// A BSScrapArray of trivially destroyed items.
template <class T>
class Unknown_ScrapArray {
public:
    Unknown_ScrapArray() { BSTArrayBase_ctor(&base); }
    ~Unknown_ScrapArray()
    {
        if (allocator.pBuffer) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTTuple<BGSKeyword*, unsigned int>.
struct Unknown_KeywordChance {
    BGSKeyword* pKeyword;
    uint32_t uiChance;
};

// The owner and health of an item in a container.  src: PC_PDB_2019 ContainerItemExtra, f4decomp_symbols.json
class ContainerItemExtra {
public:
    ContainerItemExtra();
    ~ContainerItemExtra();

    TESForm* pOwnerForm;
    void* pUnion;
    float fHealthMult;
};

// Limits on the instances a leveled list makes.  src: PC_PDB_2019 INSTANCE_FILTER
struct INSTANCE_FILTER {
    INSTANCE_FILTER() : uiLevelOverride(0), cTierStartLevel(0), cAltLevelsPerTier(0), bEpic(false) {}

    uint32_t uiLevelOverride;
    uint8_t cTierStartLevel;
    uint8_t cAltLevelsPerTier;
    bool bEpic;
    Unknown_ScrapArray<Unknown_KeywordChance> KeywordChanceA;
};

// One object a leveled list picked, with its count.  src: PC_PDB_2019 CALCED_OBJECT, f4decomp_symbols.json
struct CALCED_OBJECT {
    CALCED_OBJECT() : pObject(nullptr), pOverrideName(nullptr), iCount(0) {}
    CALCED_OBJECT(const CALCED_OBJECT& arObject) { *this = arObject; }
    const CALCED_OBJECT& operator=(const CALCED_OBJECT& arObject);

    TESBoundObject* pObject;
    const char* pOverrideName;
    int32_t iCount;
    ContainerItemExtra ItemExtra;
    INSTANCE_FILTER InstanceFilter;
};

template <class T>
class BSScrapArray;

// A BSScrapArray<CALCED_OBJECT>.  src: PC_PDB_2019 BSScrapArray
template <>
class BSScrapArray<CALCED_OBJECT> {
public:
    explicit BSScrapArray(uint32_t auiReserve)
    {
        BSTArrayBase_ctor(&base);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, auiReserve, sizeof(CALCED_OBJECT));
    }
    ~BSScrapArray()
    {
        if (allocator.pBuffer) {
            CALCED_OBJECT* item = static_cast<CALCED_OBJECT*>(allocator.pBuffer);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~CALCED_OBJECT();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    CALCED_OBJECT* begin()
    {
        CALCED_OBJECT* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<CALCED_OBJECT*>(allocator.pBuffer);
        }
        return first;
    }
    CALCED_OBJECT* end()
    {
        CALCED_OBJECT* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<CALCED_OBJECT*>(allocator.pBuffer) + base.size;
        }
        return last;
    }

    void Add(const CALCED_OBJECT& arObject)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiAllocSize, sizeof(CALCED_OBJECT));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            CALCED_OBJECT* slot = static_cast<CALCED_OBJECT*>(allocator.pBuffer) + index;
            if (slot) {
                new (slot) CALCED_OBJECT(arObject);
            }
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The form types this function tests.  src: PC_PDB_2019 ENUM_FORM_ID
enum ENUM_FORM_ID {
    LVLI_ID = 0x38,
    FLST_ID = 0x5e
};

// src: PC_PDB_2019 TESForm (the members this function reads)
class TESFileArray;
class TESForm {
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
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
    virtual bool IsBoundObject() const;

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

    TESFileArray* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESBoundObject : public TESForm {
};

enum LeveledListAllBelowForce {
    LEVELED_LIST_DEFAULT = 0
};

// src: PC_PDB_2019 TESLeveledList, f4decomp_symbols.json
class TESLeveledList {
public:
    void CalculateCurrentFormList(uint16_t ausLevel, uint16_t ausCount, BSScrapArray<CALCED_OBJECT>& arCalcedObjects, LeveledListAllBelowForce aeForce, bool abUseChanceNone, INSTANCE_FILTER* apFilter, const char* apOverrideName);
};

// A leveled item; its leveled list at 0x68.  src: PC_PDB_2019 TESLevItem
class TESLevItem : public TESBoundObject {
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    TESLeveledList LeveledList;
};

// Adds every form of a form list to an array of calced objects.  src: PC_PDB_2019 `anonymous namespace'::AddToContainerFunctor
struct Unknown_AddToContainerFunctor {
    BSScrapArray<CALCED_OBJECT>* pCalcedObjects;
    int32_t iCount;
};

// A form list.  src: PC_PDB_2019 BGSListForm
class BGSListForm : public TESForm {
public:
    // BGSListForm::ForEachInList<`anonymous namespace'::AddToContainerFunctor>.  src: PC_PDB_2019 0x140514950
    void ForEachInList(Unknown_AddToContainerFunctor& arFunc);
};

// The untyped part of a pointer handle.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> Unknown_Handle;

class Actor;

// src: PC_PDB_2019 TESObjectREFR, f4decomp_symbols.json
class TESObjectREFR : public TESForm {
public:
    int16_t GetCalcLevel() const;
    void AddCalcedObjectsToInventory(const BSScrapArray<CALCED_OBJECT>& arCalcedObjects, bool abSilent, TESForm* apAddedFrom);
    Unknown_Handle GetHandle();

    Actor* AsActor();
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
public:
    // Actor::ReDressIfNeeded.  src: PC_PDB_2019 0x140db7d90
    void ReDressIfNeeded(bool abForce);
};

inline Actor* TESObjectREFR::AsActor()
{
    return cFormType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

namespace ActorUtils {
// src: f4decomp_symbols.json
bool ShouldRedressForObject(const Actor& arActor, const TESBoundObject& arObject);
}

namespace SendUIMessage {
// src: f4decomp_symbols.json
void SendInventoryUpdateMessage(const Unknown_Handle& arRef, const TESBoundObject* apObject);
}

extern TESObjectREFR* pPlayer_2;


// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool AddItemFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

enum Unknown_ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};

// src: PC_PDB_2019 0x1404ef7c0
bool Script::AddItemFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESForm* pform = nullptr;
    int32_t iCount = 1;
    int32_t iSilent = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pform, &iCount, &iSilent)) {
        return false;
    }
    if (!apRefObject) {
        apRefObject = pPlayer_2;
    }
    if (apRefObject && pform) {
        uint16_t usLevel = apRefObject->GetCalcLevel();
        BSScrapArray<CALCED_OBJECT> calcobjA(16);
        TESForm* pAddedFrom = nullptr;
        switch (pform->GetFormType()) {
        case LVLI_ID:
            pAddedFrom = pform;
            static_cast<TESLevItem*>(pform)->LeveledList.CalculateCurrentFormList(usLevel, static_cast<uint16_t>(iCount), calcobjA, LEVELED_LIST_DEFAULT, true, nullptr, nullptr);
            break;
        case FLST_ID:
            if (iCount) {
                Unknown_AddToContainerFunctor func;
                func.pCalcedObjects = &calcobjA;
                func.iCount = iCount;
                static_cast<BGSListForm*>(pform)->ForEachInList(func);
            }
            break;
        default:
            if (pform->IsBoundObject()) {
                TESBoundObject* pObject = static_cast<TESBoundObject*>(pform);
                if (pObject && iCount) {
                    CALCED_OBJECT temp;
                    temp.pObject = pObject;
                    temp.iCount = iCount;
                    calcobjA.Add(temp);
                }
            }
            break;
        }
        apRefObject->AddCalcedObjectsToInventory(calcobjA, iSilent == 1, pAddedFrom);
        if (apRefObject->AsActor() && apRefObject != pPlayer_2) {
            Actor* pActor = static_cast<Actor*>(apRefObject);
            Unknown_ForEachResult result = FOR_EACH_CONTINUE;
            for (CALCED_OBJECT* it = calcobjA.begin(), *last = calcobjA.end(); it != last; ++it) {
                result = ActorUtils::ShouldRedressForObject(*pActor, *it->pObject) ? FOR_EACH_STOP : FOR_EACH_CONTINUE;
                if (result != FOR_EACH_CONTINUE) {
                    break;
                }
            }
            if (result == FOR_EACH_STOP) {
                pActor->ReDressIfNeeded(false);
            }
        }
        SendUIMessage::SendInventoryUpdateMessage(apRefObject->GetHandle(), nullptr);
    }
    return true;
}
}   // namespace ns_Script_AddItemFunction

// @f4 0x1404f01a0  shared/tesforms/gameplay/TESScriptFunctions.cpp:1062
namespace ns_Script_RemoveMeFunction {
struct FORM;
struct BSTDefaultScatterTable;
class BaseFormComponent;
class TESFile;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BGSLocation;
class DialogueResponse;
class ActorCause;
class TESBoundObject;
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
template <class Key, class Value, class Table> class BSTHashMap;

template<class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {};


template <int IndexBits, int AgeBits> class BSUntypedPointerHandle { public: uint32_t iBits; };
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };

struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESFileArray;
class TESForm
{
public:
    // Unknown virtuals retain their offsets in the primary table.
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual void UnknownVirtual050();
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* map);
    virtual bool AddChange(int flags);
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual bool CheckSaveGame(BGSSaveFormBuffer* buf) const;
    virtual void SaveGame(BGSSaveFormBuffer* buf);
    virtual void LoadGame(BGSLoadFormBuffer* buf);
    virtual void InitLoadGame(BGSLoadFormBuffer* buf);
    virtual void FinishLoadGame(BGSLoadFormBuffer* buf);
    virtual void Revert(BGSLoadFormBuffer* buf);
    virtual void InitItemImpl();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void GetFormDetailedString(char* buffer, unsigned int size) const;
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual bool GetObstacle() const;
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual const char* GetTextForParsedSubTag(const BSFixedString& tag) const;
    virtual void Copy(TESForm* src);
    virtual bool BelongsInGroup(FORM* group, bool a, bool b);
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void SetFormID(unsigned int formID, bool updateFile);
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileArray* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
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
    struct RemoveItemData;

    virtual void Predestroy();
    virtual void UnknownVirtual258();
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool GetEditorLocation(NiPoint3& position, NiPoint3& rotation, TESForm*& location, TESForm* defaultLocation);
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void Update3DPosition(bool warp);
    virtual void UpdateSoundCallBack(bool endSound);
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual bool UpdateInDialogue(DialogueResponse* response, bool unused);
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void StopCurrentDialogue(bool force);
    virtual void FadeCurrentDialogue();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void SetActorCause(ActorCause* cause);
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual float GetActorHeightOrRefBound() const;
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void SetStartingPosition(const NiPoint3& position);
    virtual void UpdateRefLight(float delta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData& data);
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void SetEquipStateLocked(TESBoundObject* object, bool locked);

    bool WearingObject(TESBoundObject* object, unsigned int* stackIndex) const;
    BSPointerHandle<TESObjectREFR> GetHandle();

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

enum ITEM_REMOVE_REASON { kRemoveMe = 4 }; // Enumerator name inferred.
extern "C" void BSTArrayBase_dtor(BSTArrayBase*);

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
    unsigned int uiCapacity;
};

template<unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* pHeapBuffer;
        char cLocalBuffer[N]; // Inline storage for stack indices.
    };
};

template<class T, unsigned int N>
class BSTArray<T, BSTSmallArrayHeapAllocator<N> > :
    public BSTSmallArrayHeapAllocator<N>, public BSTArrayBase {
public:
    ~BSTArray() {
        if ((this->uiCapacity & 0x80000000u) || this->pHeapBuffer) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

struct TESObjectREFR::RemoveItemData {
    RemoveItemData(TESBoundObject*, int, ITEM_REMOVE_REASON, unsigned int, TESObjectREFR*,
                   const NiPoint3*, const NiPoint3*);
    // Member names inferred from constructor arguments.
    BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16> > stackIndices;
    TESBoundObject* object;
    int count;
    ITEM_REMOVE_REASON reason;
    TESObjectREFR* container;
    const NiPoint3* position;
    const NiPoint3* rotation;
};

class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {
public:
    void CheckForQuestTargetUpdate(TESObjectREFR*);
};

extern "C" PlayerCharacter* pPlayer_2;

namespace SendUIMessage {
    void SendInventoryUpdateMessage(const BSPointerHandle<TESObjectREFR>&, const TESBoundObject*);
}

struct SCRIPT_PARAMETER;
class ScriptLocals;
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER*, const char*, unsigned int&, TESObjectREFR*,
                                TESObjectREFR*, Script*, ScriptLocals*, ...);
    static bool RemoveMeFunction(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*,
                                 Script*, ScriptLocals*, float&, unsigned int&);
};

// src: PC_PDB_2019 0x1404f01a0
bool Script::RemoveMeFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                              TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                              ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    TESObjectREFR* pContainer = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
                        apScript, apScriptLocals, &pContainer))
        return false;
    if (apRefObject && apContainer) {
        Actor* actor = dynamic_cast<Actor*>(apContainer);
        unsigned int uiequippedStackIdx = 0;
        if (actor && actor->WearingObject(apRefObject->data.pObjectReference, &uiequippedStackIdx))
            apContainer->SetEquipStateLocked(apRefObject->data.pObjectReference, false);

        TESObjectREFR::RemoveItemData data(apRefObject->data.pObjectReference, 1, kRemoveMe,
                                           uiequippedStackIdx, pContainer, 0, 0);
        apContainer->RemoveItem(data);
        pPlayer_2->CheckForQuestTargetUpdate(apRefObject);
        SendUIMessage::SendInventoryUpdateMessage(apRefObject->GetHandle(), 0);
        return false;
    }
    return true;
}
}   // namespace ns_Script_RemoveMeFunction

// @f4 0x1404f0320  shared/tesforms/gameplay/TESScriptFunctions.cpp:1272
namespace ns_Script_DropMeFunction {
void BSTArrayBase_ctor(void* object);
void BSTArrayBase_dtor(void* object);

class TESBoundObject;

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacity : 31;
    uint32_t local : 1;
    void* heap;
    void* pad10;
};

struct ObjectRefHandle {
    ObjectRefHandle() : handle(0) {}
    uint32_t handle;
};

class TESObjectREFR;

struct RemoveItemData {
    RemoveItemData(TESBoundObject* obj, int cnt, int why)
    {
        stackData.capacity = 0;
        stackData.local = 1;
        BSTArrayBase_ctor((char*)this + 0x18);
        object = obj;
        count = cnt;
        reason = why;
        otherContainer = 0;
        dropLoc = 0;
        rotate = 0;
    }
    ~RemoveItemData()
    {
        if (stackData.local || stackData.heap) {
            stackData.Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor((char*)this + 0x18);
    }

    BSTSmallArrayHeapAllocatorCore stackData;
    uint32_t size;
    TESBoundObject* object;
    int count;
    int reason;
    TESObjectREFR* otherContainer;
    void* dropLoc;
    void* rotate;
};

class TESObjectREFR {
public:
    virtual void v000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void v005(); virtual void v006(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void v050(); virtual void v051(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void v076(); virtual void v077(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight();
    virtual ObjectRefHandle RemoveItem(RemoveItemData& data);

    char pad08[0xe0 - 8];
    TESBoundObject* objectReference;
};

class PlayerCharacter {
public:
    void CheckForQuestTargetUpdate(TESObjectREFR* ref);
};

extern PlayerCharacter* pPlayer_2;

class Script {
public:
    static bool DropMeFunction(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x1404f0320
bool Script::DropMeFunction(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    if (!apRefObject || !apContainer)
        return true;

    RemoveItemData data(apRefObject->objectReference, 1, 3);
    apContainer->RemoveItem(data);
    pPlayer_2->CheckForQuestTargetUpdate(apRefObject);
    return false;
}
}   // namespace ns_Script_DropMeFunction

// @f4 0x1404f09f0  shared/tesforms/gameplay/TESScriptFunctions.cpp:23793
namespace ns_Script_ToggleMapMarkersFunction {
class Script;
extern bool Script_ParseParameters(struct SCRIPT_PARAMETER const *arg0, char const *arg1,
                          unsigned int &arg2, class TESObjectREFR *arg3,
                          class TESObjectREFR *arg4, class Script *arg5,
                          class ScriptLocals *arg6, ...);
enum UI_MESSAGE_TYPE { UI_MESSAGE_UPDATE = 0 };
class UIMessageQueue;
extern UIMessageQueue *BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
class UIMessageQueue {
public:
  static UIMessageQueue *GetSingleton() { return BSTSingletonSDMBase_pinstanceS_UIMessageQueue; }
  void AddMessage(const BSFixedString &arMenu, UI_MESSAGE_TYPE aeType);
};
namespace InterfaceStrings {
const BSFixedString &QMapMenu();
}
class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...);
};
extern UIMessageQueue *BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern ConsoleLog *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;
template <class T> struct FormArray {
  T *data;
  uint32_t capacity;
  uint32_t pad;
  BSTArrayBase base;
  bool empty() const { return base.size == 0; }
  T *begin() const { return empty() ? 0 : data; }
  T *end() const { return empty() ? 0 : data + base.size; }
};
class TESDataHandler {
public:
  char pad[0x758];
  FormArray<TESForm *> mapMarkers;
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
struct ScrapStorage {
  void *heap;
  void *data;
  unsigned capacity;
  ScrapStorage() : heap(0), data(0), capacity(0) {}
  void BSScrapArrayAllocator_Deallocate();
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
template <class T> struct ScrapArray : ScrapStorage {
  BSTArrayBase array;
  ScrapArray() { BSTArrayBase_ctor(&array); }
  ~ScrapArray() {
    if (data) {
      BSScrapArrayAllocator_Deallocate();
      array.size = 0;
    }
    BSTArrayBase_dtor(&array);
  }
};
struct ModifyMapMarkerFunctor {
  ScrapArray<TESObjectREFR *> refs;
  int iShowAll;
  int iTurnOn;
  int iEnableTravel;
  ModifyMapMarkerFunctor(const int &aiTurnOn, const int &aiShowAll, const int &aiEnableTravel) {
    iTurnOn = aiTurnOn;
    iShowAll = aiShowAll;
    iEnableTravel = aiEnableTravel;
  }
  int ModifyMapMarkerFunctor_operator_call(TESForm *apForm);
};
class Script {
public:
  static bool ToggleMapMarkersFunction(const SCRIPT_PARAMETER *apParameters,
                                       const char *apCompiledParams,
                                       TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer,
                                       Script *apScript,
                                       ScriptLocals *apScriptLocals,
                                       float &afReturnValue,
                                       unsigned &auiOffset);
};
// src: PC_PDB_2019 0x1404f09f0
bool Script::ToggleMapMarkersFunction(const SCRIPT_PARAMETER *apParameters,
                                      const char *apCompiledParams,
                                      TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer,
                                      Script *apScript,
                                      ScriptLocals *apScriptLocals,
                                      float &afReturnValue, unsigned &auiOffset) {
  int iturnon = 1;
  int ienabletravel = 1;
  int ishowall = 1;
  if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                     apContainer, apScript, apScriptLocals, &iturnon,
                     &ienabletravel, &ishowall))
    return false;
  ModifyMapMarkerFunctor func(iturnon, ishowall, ienabletravel);
  for (TESForm *form : BSTSingletonSDMBase_pinstanceS_TESDataHandler->mapMarkers) {
    if (form && !func.ModifyMapMarkerFunctor_operator_call(form))
      break;
  }
  UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QMapMenu(), UI_MESSAGE_UPDATE);
  if (Script_m_bSystemOutput)
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("All map markers %s",
                             iturnon > 0 ? "shown." : "hidden.");
  return true;
}
}   // namespace ns_Script_ToggleMapMarkersFunction

// @f4 0x1404f2640  shared/tesforms/gameplay/TESScriptFunctions.cpp:2158
namespace ns_Script_KillAllActorsFunction {
class Script;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};




// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the ones used here)
class ProcessLists
{
public:
    void* pEventSinkVtbl;                                           // 00  BSTEventSink<PositionPlayerEvent>
    uint64_t uiSingletonPad;                                        // 08  BSTSingletonSDM base
    void* MovementSyncSema;                                         // 10
    float fCrimeUpdateTimer;                                        // 18
    float fRemoveExcessDeadTimer;                                   // 1c
    int iNumberHighActors;                                          // 20
    int iNumberFullyEnabledHighActors;                              // 24
    int iCrimeNumber;                                               // 28
    BSPointerHandle<Actor> hStatdetect;                             // 2c
    bool bRunDetection;                                             // 30
    bool bShowDetectionStats;                                       // 31
    bool bProcessHigh;                                              // 32
    bool bProcessLow;                                               // 33
    bool bProcessMHigh;                                             // 34
    bool bProcessMLow;                                              // 35
    bool bProcessSche;                                              // 36
    bool bShowSubtitle;                                             // 37
    bool bUpdatingLowList;                                          // 38
    float fSecondsPassedNoProcess;                                  // 3c
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;         // 40
};

// src: PC_PDB_2019 (ProcessLists::pinstanceS, the process lists singleton)
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// src: PC_PDB_2019 (Script; 0x80 bytes)
class Script : public TESForm
{
public:
    // src: PC_PDB_2019 0x1404e37d0
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                Script* apScript, ScriptLocals* apScriptLocals, ...);

    static bool KillAllActorsFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                      TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                      ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x1404f2640
// Kills every actor in the high process list, crediting the optional killer actor parameter.
bool Script::KillAllActorsFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                   ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    Actor* pKiller = 0;
    // Read the optional killer.
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                         apScriptLocals, &pKiller))
        return false;

    // Kill each actor of the high process list that is still loaded.
    for (uint32_t i = 0; i < BSTSingletonSDMBase_pinstanceS_ProcessLists->HighActorHandleArray.size; ++i) {
        // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a counted
        // pointer handed straight to GetSmartPointer zeroes it before the handle address is formed and reloads it
        // from the stack after the kill.
        BSScopedHandleRef<Actor> spactor(LookupActorByHandle(BSTSingletonSDMBase_pinstanceS_ProcessLists->HighActorHandleArray[i]));
        if (spactor)
            spactor->Kill(pKiller, 0.0f, true, false);
    }
    return true;
}
}   // namespace ns_Script_KillAllActorsFunction

// @f4 0x1404f2730  shared/tesforms/gameplay/TESScriptFunctions.cpp:2187
namespace ns_Script_KillAllHostileFunction {
class Script;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};




// src: RTTI (PlayerCharacter: its Actor base is at 0)
class PlayerCharacter : public Actor
{
};

// src: reasoned name (the player character singleton)
extern PlayerCharacter* pPlayer_2;

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the ones used here)
class ProcessLists
{
public:
    void* pEventSinkVtbl;                                           // 00  BSTEventSink<PositionPlayerEvent>
    uint64_t uiSingletonPad;                                        // 08  BSTSingletonSDM base
    void* MovementSyncSema;                                         // 10
    float fCrimeUpdateTimer;                                        // 18
    float fRemoveExcessDeadTimer;                                   // 1c
    int iNumberHighActors;                                          // 20
    int iNumberFullyEnabledHighActors;                              // 24
    int iCrimeNumber;                                               // 28
    BSPointerHandle<Actor> hStatdetect;                             // 2c
    bool bRunDetection;                                             // 30
    bool bShowDetectionStats;                                       // 31
    bool bProcessHigh;                                              // 32
    bool bProcessLow;                                               // 33
    bool bProcessMHigh;                                             // 34
    bool bProcessMLow;                                              // 35
    bool bProcessSche;                                              // 36
    bool bShowSubtitle;                                             // 37
    bool bUpdatingLowList;                                          // 38
    float fSecondsPassedNoProcess;                                  // 3c
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;         // 40
};

// src: PC_PDB_2019 (ProcessLists::pinstanceS, the process lists singleton)
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// src: PC_PDB_2019 (Script; 0x80 bytes)
class Script : public TESForm
{
public:
    // src: PC_PDB_2019 0x1404e37d0
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                Script* apScript, ScriptLocals* apScriptLocals, ...);

    static bool KillAllHostileFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                      TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                      ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x1404f2730
// Kills every actor in the high process list that is hostile to the player, crediting the optional killer.
bool Script::KillAllHostileFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                   ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    Actor* pKiller = 0;
    // Read the optional killer.
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                         apScriptLocals, &pKiller))
        return false;

    // Kill each loaded actor of the high process list that is hostile to the player.
    for (uint32_t i = 0; i < BSTSingletonSDMBase_pinstanceS_ProcessLists->HighActorHandleArray.size; ++i) {
        // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a counted
        // pointer handed straight to GetSmartPointer zeroes it before the handle address is formed and reloads it
        // from the stack after each call.
        BSScopedHandleRef<Actor> spactor(LookupActorByHandle(BSTSingletonSDMBase_pinstanceS_ProcessLists->HighActorHandleArray[i]));
        if (spactor) {
            if (spactor->GetHostileToActor(pPlayer_2))
                spactor->Kill(pKiller, 0.0f, true, false);
        }
    }
    return true;
}
}   // namespace ns_Script_KillAllHostileFunction

// @f4 0x1404f6410  shared/tesforms/gameplay/TESScriptFunctions.cpp:4523
namespace ns_Script_EnableFunction {
class TESObject;
class TESObjectREFR;
class Script;

enum SCRIPT_PARAM_TYPE { SCRIPT_PARAM_TYPE_NONE = 0 };
enum ENUM_LOD_MULT { LOD_MULT_NONE = 0 };

struct SCRIPT_PARAMETER {
    const char* pParamName;         // 0x00
    SCRIPT_PARAM_TYPE eParamType;   // 0x08
    bool bOptional;                 // 0x0C
};

class SCRIPT_EFFECT_DATA;
class ScriptLocals {
public:
    Script* m_pMasterScript;        // 0x00
    char m_cFlags;                  // 0x08
    void* m_pActionList;            // 0x10
    void* m_pLocalList;             // 0x18
    SCRIPT_EFFECT_DATA* m_pScriptEffectData;      // 0x20
};




template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    enum {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    BSUntypedPointerHandle() : m_uiHandle(0) {}

    unsigned int m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
};




// A scene graph object (NiObject, NiObjectNET and NiAVObject folded into one; layout after the reference count is
// reasoned, the names from 0x110 on are guesses).
class NiAVObject : public NiRefObject {
public:
    // Unused placeholder slots: they only place the node cast at its real vtable offset.
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual NiAVObject* AsFadeNode();   // slot 6 (0x30); name and return type are guesses

    const char* pName;              // 0x10
    NiTimeController* pControllers;             // 0x18
    NiExtraDataContainer* ppExtra;                  // 0x20
    NiAVObject* pParent;            // 0x28
    NiTransform local;              // 0x30
    NiTransform world;              // 0x70
    NiTransform previousWorld;      // 0xB0
    NiBound worldBound;             // 0xF0
    NiCollisionObject* pCollisionObject;         // 0x100
    bool GetFlag14() const { return (uiFlags >> 14) & 1; }

    unsigned long long uiFlags;     // 0x108
    float fFadeAmount;              // 0x110
    unsigned int uiUserData;        // 0x114
    unsigned int uiFadeFlags;       // 0x118
    unsigned char cLODMult;         // 0x11C (ENUM_LOD_MULT; 9 = not set yet)
};

class TESFileArray;
class TESForm {
public:
    // Unused placeholder slots: they only place the called virtuals at their real vtable offsets.
    virtual void Unk00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void Unk05(); virtual void Unk06(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void Unk32(); virtual void Unk33();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID() const;   // slot 0x3A (0x1D0)

    unsigned int GetFormID() const { return iFormID; }
    bool GetFormFlag11() const { return (iFormFlags >> 11) & 1; }

    TESFileArray* pSourceFiles;             // 0x08
    unsigned int iFormFlags;        // 0x10
    unsigned int iFormID;           // 0x14
    unsigned short usInGameFormFlags;   // 0x18
    unsigned char cFormType;        // 0x1A
};


struct OBJ_REFR {
    NiPoint3A Angle;                // 0x00
    NiPoint3A Location;             // 0x10
    TESObject* pObjectReference;    // 0x20
};

struct BSActiveGraphIfInactiveEvent;
struct BGSInventoryListEvent_Event;
struct ActorValueChangedEvent;

struct BSTSinkArray {
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10
};


class TESObjectCELL;

class TESObjectREFR : public TESForm, public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent_Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueChangedEvent> {
public:
    BSPointerHandle<TESObjectREFR> GetEnableStateParent() const;
    NiPointer<TESObjectREFR> GetEnableStateParentRef() const;

    // Unused placeholder slots after TESForm's: they only place Get3D at its real vtable offset.
    virtual void Unk3B(); virtual void Unk3C(); virtual void Unk3D(); virtual void Unk3E(); virtual void Unk3F();
    virtual void Unk40(); virtual void Unk41(); virtual void Unk42(); virtual void Unk43();
    virtual void Unk44(); virtual void Unk45(); virtual void Unk46(); virtual void Unk47();
    virtual void Unk48(); virtual void Unk49(); virtual void Unk4A(); virtual void Unk4B();
    virtual void Unk4C(); virtual void Unk4D(); virtual void Unk4E(); virtual void Unk4F();
    virtual void Unk50(); virtual void Unk51(); virtual void Unk52(); virtual void Unk53();
    virtual void Unk54(); virtual void Unk55(); virtual void Unk56(); virtual void Unk57();
    virtual void Unk58(); virtual void Unk59(); virtual void Unk5A(); virtual void Unk5B();
    virtual void Unk5C(); virtual void Unk5D(); virtual void Unk5E(); virtual void Unk5F();
    virtual void Unk60(); virtual void Unk61(); virtual void Unk62(); virtual void Unk63();
    virtual void Unk64(); virtual void Unk65(); virtual void Unk66(); virtual void Unk67();
    virtual void Unk68(); virtual void Unk69(); virtual void Unk6A(); virtual void Unk6B();
    virtual void Unk6C(); virtual void Unk6D(); virtual void Unk6E(); virtual void Unk6F();
    virtual void Unk70(); virtual void Unk71(); virtual void Unk72(); virtual void Unk73();
    virtual void Unk74(); virtual void Unk75(); virtual void Unk76(); virtual void Unk77();
    virtual void Unk78(); virtual void Unk79(); virtual void Unk7A(); virtual void Unk7B();
    virtual void Unk7C(); virtual void Unk7D(); virtual void Unk7E(); virtual void Unk7F();
    virtual void Unk80(); virtual void Unk81(); virtual void Unk82(); virtual void Unk83();
    virtual void Unk84(); virtual void Unk85(); virtual void Unk86(); virtual void Unk87();
    virtual void Unk88(); virtual void Unk89(); virtual void Unk8A(); virtual void Unk8B();
    virtual NiAVObject* Get3D() const;   // slot 0x8C (0x460)

    TESObjectCELL* pParentCell;     // 0xB8
    OBJ_REFR data;                  // 0xC0
};

// Set while a console command runs on this thread (name is a guess).
extern __declspec(thread) bool Script_m_bSystemOutput;

class ConsoleLog;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

class ConsoleLog {
public:
    static ConsoleLog* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }
    void PrintLine(const char* apFormat, ...);
};
extern const char str_Enable_is_being_called_on_reference_s_08[];   // "Enable is being called on reference '%s' (%08X) even though it has enable state parent '%s' (%08X). ..."

class TES {
public:
    static ENUM_LOD_MULT GetLODMult(TESObject* apObject);
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry {
    unsigned int iBits;             // 0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;     // 0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];   // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.m_uiHandle;
        if (iHandle) {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || ((unsigned int)aspObject->m_uiRefCount >> 11) != uiIndex)
                aspObject = 0;
        } else {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

template <class Manager>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<T>& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

class Script : public TESForm {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                Script* apScript, ScriptLocals* apScriptLocals, ...);
    static void RemoveDelayedScriptActionReference(TESObjectREFR* apRef);
    static void AddPendingEnabledReference(TESObjectREFR* apRef);
    static bool EnableFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                               TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                               ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x1404f6410
bool Script::EnableFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                            TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                            ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    unsigned int iFade = 1;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                         apScriptLocals, &iFade))
        return false;

    if (iFade == 0)
        apRefObject->iFormFlags |= 0x8000000;

    if (apRefObject) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spparentRef(
            apRefObject->GetEnableStateParent());
        if (spparentRef) {
            if (Script_m_bSystemOutput)
                ConsoleLog::GetSingleton()->PrintLine(str_Enable_is_being_called_on_reference_s_08, apRefObject->GetFormEditorID(),
                                                      apRefObject->GetFormID(), spparentRef->GetFormEditorID(),
                                                      spparentRef->GetFormID());
            return true;
        }

        RemoveDelayedScriptActionReference(apRefObject);
        if (apRefObject->GetFormFlag11())
            AddPendingEnabledReference(apRefObject);

        NiAVObject* p3D = apRefObject->Get3D();
        if (p3D && p3D->GetFlag14()) {
            NiAVObject* pFadeNode = p3D->AsFadeNode();
            if (pFadeNode && pFadeNode->cLODMult == 9)
                pFadeNode->cLODMult = (unsigned char)TES::GetLODMult(apRefObject->data.pObjectReference);
        }
    }

    apScriptLocals->m_cFlags &= ~1;
    return true;
}
}   // namespace ns_Script_EnableFunction

// @f4 0x1404f65f0  shared/tesforms/gameplay/TESScriptFunctions.cpp:4577
#pragma push_macro("VF1")
#pragma push_macro("VF10")
namespace ns_Script_DisableFunction {
class ScriptLocals {
public:
    char pad00[8];
    unsigned char ucFlags;
};
class TESObjectREFR;

class ConsoleLog;
extern ConsoleLog *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
class ConsoleLog {
public:
    static ConsoleLog *GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }
    void PrintLine(const char *apFormat, ...) throw();
};
extern __declspec(thread) bool Script_m_bSystemOutput;

#define VF1(n) virtual void vf##n();
#define VF10(n) VF1(n##0) VF1(n##1) VF1(n##2) VF1(n##3) VF1(n##4) VF1(n##5) VF1(n##6) VF1(n##7) VF1(n##8) VF1(n##9)

class BSFadeNode {
public:
    char pad00[0x11c];
    unsigned char cFadeState;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void IsNodeConst();
    virtual void IsNode();
    virtual void IsSwitchNode();
    virtual BSFadeNode *IsFadeNode();
    char pad08[0x100];
    unsigned __int64 flags;
    bool GetAppCulled() const { return (flags >> 14) & 1; }
};

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    VF10(0) VF10(1) VF10(2) VF10(3) VF10(4)
    VF1(50) VF1(51) VF1(52) VF1(53) VF1(54) VF1(55) VF1(56)
    virtual const char *GetFormEditorID() const;
    TESFileArray* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
    unsigned int GetFormID() const { return formID; }
    bool IsDeleted() const { return (formFlags >> 11) & 1; }
    bool IsIgnored() const { return (formFlags >> 14) & 1; }

};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int uiRefCount;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void vr59();
    virtual void vr60();
    virtual void vr61();
    virtual void vr62();
    virtual void vr63();
    virtual void vr64();
    virtual void vr65();
    virtual void vr66();
    virtual void vr67();
    virtual void vr68();
    virtual void vr69();
    virtual void vr70();
    virtual void vr71();
    virtual void vr72();
    virtual void vr73();
    virtual void vr74();
    virtual void vr75();
    virtual void vr76();
    virtual void vr77();
    virtual void vr78();
    virtual void vr79();
    virtual void vr80();
    virtual void vr81();
    virtual void vr82();
    virtual void vr83();
    virtual void vr84();
    virtual void vr85();
    virtual void vr86();
    virtual void vr87();
    virtual void vr88();
    virtual void vr89();
    virtual void vr90();
    virtual void vr91();
    virtual void vr92();
    virtual void vr93();
    virtual void vr94();
    virtual void vr95();
    virtual void vr96();
    virtual void vr97();
    virtual void vr98();
    virtual void vr99();
    virtual void vr100();
    virtual void vr101();
    virtual void vr102();
    virtual void vr103();
    virtual void vr104();
    virtual void vr105();
    virtual void vr106();
    virtual void vr107();
    virtual void vr108();
    virtual void vr109();
    virtual void vr110();
    virtual void vr111();
    virtual void vr112();
    virtual void vr113();
    virtual void vr114();
    virtual void vr115();
    virtual void vr116();
    virtual void vr117();
    virtual void vr118();
    virtual void vr119();
    virtual void vr120();
    virtual void vr121();
    virtual void vr122();
    virtual void vr123();
    virtual void vr124();
    virtual void vr125();
    virtual void vr126();
    virtual void vr127();
    virtual void vr128();
    virtual void vr129();
    virtual void vr130();
    virtual void vr131();
    virtual void vr132();
    virtual void vr133();
    virtual void vr134();
    virtual void vr135();
    virtual void vr136();
    virtual void vr137();
    virtual void vr138();
    virtual void vr139();
    virtual NiAVObject *Get3D() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetEnableStateParent() const;
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = rEntry.spPointer.m_pObject;
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}


class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER *, const char *, unsigned int &, TESObjectREFR *,
                                TESObjectREFR *, Script *, ScriptLocals *, ...) throw();
    static void AddPendingDisabledReference(TESObjectREFR *apRef, bool abFade) throw();
    static bool DisableFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
};

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle) {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle, *this);
    }
};

// src: PC_PDB_2019 0x1404f65f0
bool Script::DisableFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    int iFade = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                         apScriptLocals, &iFade))
        return false;
    if (apRefObject && !apRefObject->IsDeleted() && !apRefObject->IsIgnored()) {
        BSPointerHandleSmartPointer<TESObjectREFR> spparentRef(apRefObject->GetEnableStateParent());
        if (spparentRef) {
            if (Script_m_bSystemOutput)
                ConsoleLog::GetSingleton()->PrintLine("Disable is being called on reference '%s' (%08X) even though it has enable "
                                         "state parent '%s' (%08X).  This is not valid behavior and will be ignored.",
                                         apRefObject->GetFormEditorID(), apRefObject->GetFormID(),
                                         spparentRef.m_pObject->GetFormEditorID(), spparentRef.m_pObject->GetFormID());
            return true;
        }
        if (iFade > 0) {
            NiAVObject *p3D = apRefObject->Get3D();
            if (p3D && p3D->GetAppCulled()) {
                BSFadeNode *pFadeNode = p3D->IsFadeNode();
                if (pFadeNode)
                    pFadeNode->cFadeState = 9;
            }
        }
        AddPendingDisabledReference(apRefObject, iFade != 0);
    }
    apScriptLocals->ucFlags |= 1;
    return true;
}
}   // namespace ns_Script_DisableFunction
#pragma pop_macro("VF1")
#pragma pop_macro("VF10")

// @f4 0x1404fab40  shared/tesforms/gameplay/TESScriptFunctions.cpp:7742
namespace ns_Script_SayToFunction {
class Actor;
class DialogueItem;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
    BSPointerHandle& operator=(const BSPointerHandle& aRhs)
    {
        this->uiHandle = aRhs.uiHandle;
        return *this;
    }
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);

    static BSPointerHandle<T> GetHandle(T* apObject)
    {
        if (apObject && apObject->QRefCount() == 0)
            return BSPointerHandle<T>();
        return CreateHandle(apObject);
    }
};

class BSSoundHandle {
public:
    BSSoundHandle() : uiID((uint32_t)-1), bAssumeSuccess(false), eState(0) {}

    uint32_t uiID;
    bool bAssumeSuccess;
    uint8_t eState;
};

class TESTopic;

class TESObjectREFR {
public:
    virtual void VirtualSlot000();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097(bool abForce);
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void* VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    virtual bool VirtualSlot192(bool abCheck);
    uint32_t QRefCount() const { return uiRefCount & 0x3ff; }
    void TESObjectREFR_SetSayToTopic(TESTopic* apTopic);
    void SetSayToTopic(TESTopic* apTopic) { TESObjectREFR_SetSayToTopic(apTopic); }
    void TESObjectREFR_SetSayToTopicInfo(DialogueItem* apItem, TESTopicInfo* apInfo, TESTopic* apOther);
    void SetSayToTopic(DialogueItem* apItem, TESTopicInfo* apInfo, TESTopic* apOther) { TESObjectREFR_SetSayToTopicInfo(apItem, apInfo, apOther); }
    bool VoiceSoundFunction(BSSoundHandle& arSoundHandle, TESTopic* apTopic, Actor* apTarget, const BGSSoundOutput* apOutput, const BGSSoundCategory* apCategory);

    uint8_t unk008[0x1a - 0x8];
    uint8_t cFormType;
    uint8_t unk01b[0x28 - 0x1b];
    long uiRefCount;
    uint8_t unk02c[0x110 - 0x2c];
};

class AIProcess {
public:
    void ClearLipAnim(Actor* apActor);
    void ClearGreetingInfoData();
    void ClearScriptHeadTrackTarget(Actor* apActor);
    void SetActionHeadTrackTarget(Actor* apActor, TESObjectREFR* apTarget);
    bool ProcessGreet(Actor* apActor, TESTopic* apTopic, TESTopicInfo* apInfo, bool abSubtitle, bool abA, bool abB, bool abC);
};

enum PROCESS_TYPE { PROCESS_TYPE_NONE };

class Actor : public TESObjectREFR {
public:
    PROCESS_TYPE GetCurrentProcessType() const;
    int Actor_GetProcessLevel() const;
    int GetProcessLevel() const { return Actor_GetProcessLevel(); }
    bool GetEssential(bool abCheckProtected) const;

    uint8_t unk110[0x130 - 0x110];
    uint32_t uiBoolBits;
    uint8_t unk134[0x300 - 0x134];
    AIProcess* currentProcess;
    uint8_t unk308[0x37c - 0x308];
    BSPointerHandle<Actor> hDialogueTarget;
};

class PlayerCharacter : public Actor {
public:
    bool IsSleepingorResting();
};

extern PlayerCharacter* pPlayer_2;

enum TOPIC_INFO_RESULT_SCRIPT { TOPIC_INFO_RESULT_SCRIPT_BEGIN, TOPIC_INFO_RESULT_SCRIPT_END };

class DialogueItem {
public:
    DialogueItem();
    ~DialogueItem();
    bool FirstResponse();
    void RunResult(TOPIC_INFO_RESULT_SCRIPT aeType, bool abForce);

    uint8_t data[0x40];
};

class TESTopic {
public:
    DialogueItem* CreateDialogueItem(TESObjectREFR* apSpeaker, TESObjectREFR* apTarget, TESTopicInfo* apInfo, TESTopic* apParent, BSSimpleList<DialogueItem*>* apList);
    bool InitDialogueItem(DialogueItem& arItem, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget, TESTopicInfo* apInfo, TESTopic* apParent, BSSimpleList<DialogueItem*>* apList);
};

class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool SayToFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                              TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                              unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x1404fab40
bool Script::SayToFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                           TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                           unsigned int& auiOffset)
{
    afReturnValue = 0.0f;
    Actor* ptarget = 0;
    TESTopic* ptopic = 0;
    int isubtitle = 0;
    int iDoNotForceTargetHeadTrack = 0;
    bool bSubtitle = false;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                         &ptarget, &ptopic, &isubtitle, &iDoNotForceTargetHeadTrack) == false)
        return false;

    if (isubtitle > 0)
        bSubtitle = true;
    Actor* voice = 0;
    if (apRefObject && apRefObject->cFormType == 0x41)
        voice = static_cast<Actor*>(apRefObject);

    if (ptopic) {
        if (voice && ptarget) {
            voice->VirtualSlot097(false);
            if (voice->currentProcess && !voice->VirtualSlot192(true) && ptarget->currentProcess) {
                voice->currentProcess->ClearLipAnim(voice);
                voice->currentProcess->ClearGreetingInfoData();
                if (voice->GetCurrentProcessType() == 0) {
                    if (!iDoNotForceTargetHeadTrack) {
                        ptarget->currentProcess->ClearScriptHeadTrackTarget(ptarget);
                        ptarget->currentProcess->SetActionHeadTrackTarget(ptarget, voice);
                        BSPointerHandle<Actor> htarget = BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(voice);
                        ptarget->hDialogueTarget = htarget;
                    }
                    voice->currentProcess->ClearScriptHeadTrackTarget(voice);
                    voice->currentProcess->SetActionHeadTrackTarget(voice, ptarget);
                }
                if (!pPlayer_2->IsSleepingorResting() && voice->GetProcessLevel() == 0
                    && !(voice->GetEssential(true) && (voice->uiBoolBits & 0x1e0000) == 0xe0000)) {
                    voice->hDialogueTarget = BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(ptarget);
                    voice->currentProcess->ProcessGreet(voice, ptopic, 0, bSubtitle, false, true, true);
                } else {
                    DialogueItem item;
                    if (ptopic->InitDialogueItem(item, voice, ptarget, 0, 0, 0)) {
                        item.FirstResponse();
                        item.RunResult(TOPIC_INFO_RESULT_SCRIPT_BEGIN, false);
                        item.RunResult(TOPIC_INFO_RESULT_SCRIPT_END, false);
                    }
                }
            }
        } else if (apRefObject && apRefObject->VirtualSlot140()) {
            apRefObject->SetSayToTopic(ptopic);
            DialogueItem* pItem = ptopic->CreateDialogueItem(apRefObject, 0, 0, 0, 0);
            if (pItem)
                apRefObject->SetSayToTopic(pItem, 0, 0);
            BSSoundHandle aSoundHand;
            apRefObject->VoiceSoundFunction(aSoundHand, ptopic, ptarget, 0, 0);
        }
    }
    return true;
}
}   // namespace ns_Script_SayToFunction

// @f4 0x1404fb160  shared/tesforms/gameplay/TESScriptFunctions.cpp:13070
namespace ns_Script_ModPCMiscStat {
// src: PC_PDB_2019 0x1404fb160

class ConsoleLog;

class BSFixedString
{
public:
    BSFixedString(char const* apString);
    ~BSFixedString();

    bool operator==(BSFixedString const& arOther) const
    {
        return pData == arOther.pData;
    }

private:
    void* pData;                            // 0x00
};

class Script
{
public:
    static bool ParseParameters(SCRIPT_PARAMETER const* apParams, char const* apFormat,
                                unsigned int& arValue, TESObjectREFR* apRefr1,
                                TESObjectREFR* apRefr2, Script* apScript, ScriptLocals* apLocals, ...);
};

class ConsoleLog
{
public:
    void PrintLine(char const* apLine, ...);
};

namespace MiscStatManager
{
    int ModVal(BSFixedString const& arName, int aiValue, bool abFlag);
}

extern BSFixedString TESTrackedEvents_strGameDifficulty;
extern BSFixedString TESTrackedEvents_strSurvivalDenied;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

bool Script_ModPCMiscStat(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams, TESObjectREFR* apRefObject,
                   TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, void* afReturnValue,
                   unsigned int& auiOffset)
{
    unsigned int iamount = 0;
    char pstat[0x200];

    if (!Script::ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, pstat,
                                 &iamount))
        return false;

    BSFixedString valID(pstat);
    if (valID == TESTrackedEvents_strGameDifficulty || valID == TESTrackedEvents_strSurvivalDenied)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Nice try.");
    else
        MiscStatManager::ModVal(valID, (int)iamount, true);

    return true;
}
}   // namespace ns_Script_ModPCMiscStat

// @f4 0x1404fcc20  shared/tesforms/gameplay/TESScriptFunctions.cpp:8946
namespace ns_Script_PickIdleFunction {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};


class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class AIProcess;

class Actor : public TESObjectREFR
{
public:
    char unknown030[0x300 - 0x30];
    AIProcess* pCurrentProcess;   // 0x300
};


template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// One slot of the global handle table: the age and in-use bits, and the referenced object's handle base.
struct HandleEntry
{
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The reference-holding pointer filled in by the handle lookup.
struct SmartPtr : public NiPointer<TESObjectREFR>
{
    SmartPtr& operator=(TESObjectREFR* object)
    {
        NiPointer<TESObjectREFR>::operator=(object);
        return *this;
    }
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer: resolves a handle through the
// global handle table, taking a reference when the entry is live and its age matches.
inline bool ResolveHandle(const unsigned int* apHandle, SmartPtr& arPointer)
{
    uint32_t value = *apHandle;
    if (value == 0)
    {
        arPointer = 0;
        return false;
    }

    uint32_t index = value & 0x1fffff;
    HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    arPointer = entry.object ? static_cast<TESObjectREFR*>(entry.object) : 0;
    if ((entry.bits & 0x4000000) != 0 && (entry.bits & 0x3e00000) == (value & 0x3e00000) &&
        (arPointer->refCount >> 11) == index)
        return true;

    arPointer = 0;
    return false;
}

// Resolves a handle to a reference-holding pointer.
inline SmartPtr GetHandleReference(const BSPointerHandle<TESObjectREFR>& arHandle)
{
    SmartPtr spObject;
    ResolveHandle(&arHandle.handle, spObject);
    return spObject;
}

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetTarget() const;   // GetIdleTarget
};

class TESIdleForm;

class TESIdleManager
{
public:
    TESIdleForm* GetIdleToPlay(TESObjectREFR* apActor, TESObjectREFR* apTarget, const BGSAction* apAction);   // GetIdleToPlay
};

extern TESIdleManager* BSTSingletonSDMBase_pinstanceS_TESIdleManager;   // TESIdleManager::pinstance


class Script
{
public:
    static bool PickIdleFunction(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x1404fcc20
bool Script::PickIdleFunction(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (pActor && pActor->pCurrentProcess)
    {
        SmartPtr sptarget = GetHandleReference(pActor->pCurrentProcess->GetTarget());
        BSTSingletonSDMBase_pinstanceS_TESIdleManager->GetIdleToPlay(pActor, sptarget, 0);
    }
    return true;
}
}   // namespace ns_Script_PickIdleFunction

// @f4 0x1404fea80  shared/tesforms/gameplay/TESScriptFunctions.cpp:10201
namespace ns_Script_StopWaitingFunction {
class ScriptLocals;
class ExtraDataList;
class TESPackage;
class Actor;
class TESObjectREFR;

struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle,
                                                                  NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) {
    Interface::GetSmartPointer(aHandle, *this);
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned formFlags;
  unsigned formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  char pad1b[0x20 - 0x1b];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0x100 - 0x30];
  ExtraDataList *pExtraList;
};

class AIProcess {
public:
  ObjectRefHandle GetTarget() throw();
  void SetProcedureIndexRunning(int ainumb) throw();
};

class Actor : public TESObjectREFR {
public:
  char data[0x300 - 0x108];
  AIProcess *pCurrentProcess;
  TESPackage *GetPackageSetAsPcurrent() throw();
};

class PlayerCharacter : public Actor {
public:
  bool IsPlayerFollower(Actor *apActor) throw();
  int GetNumberOfFollowers() throw();
};

class ExtraDataList {
public:
  TESPackage *GetPackageExtra() const throw();
};

class TESPackage {
public:
  virtual ~TESPackage();
  char form[0x18];
  unsigned uiPackFlags;
  char cPackType;
  void SetWaiting(bool abVal) throw();
};

extern PlayerCharacter *pPlayer_2;
extern int iNumberActorsAllowedToFollowPlayer_uValue_str;

class Script {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *, const char *, unsigned int &, TESObjectREFR *,
                              TESObjectREFR *, Script *, ScriptLocals *, ...) throw();
  static bool StopWaitingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
};

// src: PC_PDB_2019 0x1404fea80
bool Script::StopWaitingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
  TESPackage *pPackage = 0;
  if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                       apScriptLocals, &pPackage))
    return false;
  Actor *pActor = dynamic_cast<Actor *>(apRefObject);
  if (pActor && pPackage) {
    if (pActor->GetPackageSetAsPcurrent() == pPackage || pActor->pExtraList->GetPackageExtra() == pPackage) {
      if (pPackage->cPackType == 2) {
        pPackage->SetWaiting(false);
        pActor->pCurrentProcess->SetProcedureIndexRunning(3);
        return true;
      }
      if (pPackage->cPackType == 7 || pPackage->cPackType == 1) {
        BSPointerHandleSmartPointer<RefManager> sptarget(pActor->pCurrentProcess->GetTarget());
        Actor *pTarget = 0;
        if (sptarget && sptarget->formType == 0x41)
          pTarget = static_cast<Actor *>(sptarget.m_pObject);
        if (pTarget == pPlayer_2 && !pPlayer_2->IsPlayerFollower(pActor)) {
          int iMaxFollowers = iNumberActorsAllowedToFollowPlayer_uValue_str;
          if (pPlayer_2->GetNumberOfFollowers() > iMaxFollowers)
            return true;
        }
        pPackage->SetWaiting(false);
      }
    }
  }
  return true;
}
}   // namespace ns_Script_StopWaitingFunction

// @f4 0x140502610  shared/tesforms/gameplay/TESScriptFunctions.cpp:12709
namespace ns_Script_PlayMagicEffect {
class BGSArtObject;

// stand-in: the visuals that override an effect's own hit shader and art
struct BGSReferenceEffect {
    uint8_t pad00[0x20];
    TESEffectShader* tData_pArtObject;       // 20
    BGSArtObject* tData_pEffectShader;       // 28
};

// stand-in: EffectSetting
class EffectSetting {
public:
    uint8_t pad00[0xa8];
    BGSArtObject* m_hitEffectArt;       // a8
    uint8_t padb0[0x108 - 0xb0];
    TESEffectShader* m_hitShader;       // 108
    uint8_t pad110[0x138 - 0x110];
    BGSReferenceEffect* m_visuals;    // 138
};

// stand-in: TESObjectREFR (virtuals up to the 3D getter)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void vf028(); virtual void vf030(); virtual void InitializeData(); virtual void ClearData();
    virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm();
    virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame();
    virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim();
    virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous();
    virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap();
    virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem();
    virtual void IsWater(); virtual void vf190(); virtual void vf198(); virtual void GetRefCount();
    virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData();
    virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm();
    virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate();
    virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl();
    virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void vf260();
    virtual void vf268(); virtual void IsTalking(); virtual void ForceEditorLocation(); virtual void Update3DPosition();
    virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene();
    virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight();
    virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void vf380();
    virtual void vf388(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag(); virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster();
    virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok();
    virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData(); virtual void Set3D();
    virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void vf458();
    virtual NiAVObject* GetCurrent3D(); // 460

    uint8_t pad08[0xb8 - 0x08];
    TESObjectCELL* m_parentCell;        // b8
};

// plays an effect shader on a reference
void ReferenceEffect_InstantiateTransientHitEffect_BGSArtObject(TESObjectREFR* ref, TESEffectShader* shader, float duration, TESObjectREFR* facingRef,
    bool faceTarget, bool attachToCamera, NiAVObject* attachNode, bool interfaceEffect);
// plays an art object on a reference
void ReferenceEffect_InstantiateTransientHitEffect_TESEffectShader(TESObjectREFR* ref, BGSArtObject* art, float duration, TESObjectREFR* facingRef,
    bool faceTarget, bool attachToCamera, NiAVObject* attachNode, bool interfaceEffect);

// stand-in: TES (the loaded world)
class TES {
public:
    bool IsCellLoaded(TESObjectCELL* cell, bool a2);       // whether the cell is loaded
};

extern TES* tes_2;              // the loaded world singleton
extern TESObjectREFR* pPlayer_2;    // the player
extern __declspec(thread) uint32_t etMemContextS;   // the form type of what plays visuals on this thread

// stand-in: sets the thread's visual effect form type for a scope
struct ScopedVisualFormType {
    ScopedVisualFormType(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    ~ScopedVisualFormType() { etMemContextS = m_saved; }

    uint32_t m_saved;
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: PlayMagicEffectVisuals)
bool Cmd_PlayMagicEffectVisuals_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    EffectSetting* peffect = 0;
    float ftime = -1.0f;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &peffect, &ftime))
        return false;
    if (!apRefObject)
        apRefObject = pPlayer_2;
    if (tes_2->IsCellLoaded(apRefObject->m_parentCell, false) && apRefObject->GetCurrent3D()) {
        ScopedVisualFormType formType(0x5c);
        if (peffect) {
            TESEffectShader* shader = peffect->m_visuals ? peffect->m_visuals->tData_pArtObject : peffect->m_hitShader;
            BGSArtObject* art = peffect->m_visuals ? peffect->m_visuals->tData_pEffectShader : peffect->m_hitEffectArt;
            if (shader)
                ReferenceEffect_InstantiateTransientHitEffect_BGSArtObject(apRefObject, shader, ftime, 0, false, false, 0, false);
            if (art)
                ReferenceEffect_InstantiateTransientHitEffect_TESEffectShader(apRefObject, art, ftime, 0, false, false, 0, false);
        }
    }
    return true;
}
}   // namespace ns_Script_PlayMagicEffect

// @f4 0x1405061e0  shared/tesforms/gameplay/TESScriptFunctions.cpp:14413
namespace ns_Script_ShowInventoryFunction {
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

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    static BGSInventoryItem& GetScratchItem();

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

class TESContainer;

// src: PC_PDB_2019 (TESObjectREFR: form type at 0x1a, pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    enum
    {
        FORM_TYPE_ACHR = 0x41,
    };

    char cTESForm[0x1a];
    unsigned char eFormType;
    char cTESObjectREFR[0xdd];
    BGSInventoryList* pInventoryList;
};

TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* apRef);   // TESObjectREFR::HasContainer


// A heap string.  src: PC_PDB_2019 (BSStringT<char, -1, DynamicMemoryManagementPol>)
class BSString
{
public:
    BSString() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSString()
    {
        char* pBuffer = pString;
        if (pBuffer)
            MemoryManager::Instance().Deallocate(pBuffer, false);
    }

    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// Prints the inventory of a reference to the console.  src: PC_PDB_2019 (DisplayInventoryFunctor)
class DisplayInventoryFunctor
{
public:
    DisplayInventoryFunctor(TESObjectREFR* apRef, unsigned int auiFlags)
        : pActor(apRef->eFormType == TESObjectREFR::FORM_TYPE_ACHR ? reinterpret_cast<Actor*>(apRef) : 0), uiFlags(auiFlags)
    {
    }
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    BSString kText;
    Actor* pActor;
    unsigned int uiFlags;
};

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    DisplayInventoryFunctor& rFunctor;
};

void TESContainer_ForEachContainerObject_lambda_f9c45120(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// src: PC_PDB_2019 (Script, 128 bytes)
class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool ShowInventoryFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                                      TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
                                      float& afReturnValue, unsigned int& auiOffset);
};

// The ShowInventory console command: lists the reference's inventory.
// src: PC_PDB_2019 0x1405061e0
bool Script::ShowInventoryFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                                   TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
                                   float& afReturnValue, unsigned int& auiOffset)
{
    unsigned int iflags = 0;
    if (apRefObject && ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iflags))
    {
        DisplayInventoryFunctor displayInventory(apRefObject, iflags);
        BGSInventoryList* pList = apRefObject->pInventoryList;
        if (pList)
        {
            BSAutoReadLock kLock(pList->rwLock);
            for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
            {
                if (displayInventory(*it) != BSContainer::Continue)
                    break;
            }
        }
        else
        {
            TESContainer* pContainer = TESObjectREFR_HasContainer(apRefObject);
            if (pContainer)
            {
                ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), displayInventory };
                TESContainer_ForEachContainerObject_lambda_f9c45120(pContainer, kVisitor);
            }
        }
    }
    return true;
}
}   // namespace ns_Script_ShowInventoryFunction

// @f4 0x140507740  shared/tesforms/gameplay/TESScriptFunctions.cpp:15647
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Script_PlaceLeveledActorAtMeFunction {
#define NIPOINT3_SPECIAL_MEMBERS

class TESBoundObject;
class TESWorldSpace;
class TESObjectREFR;

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& ahHandle, NiPointer<TESObjectREFR>& aspObject);

inline NiPointer<TESObjectREFR> GetRefSmartPointer(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spResult;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ahHandle, spResult);
    return spResult;
}

class ExtraDataList;
void ExtraDataList_dtor(ExtraDataList* apList);

class ExtraDataList
{
public:
    void SetLevCreaModifier(int aiModifier);
    BSPointerHandle<TESObjectREFR> GetContainerReferenceHandle() const;

    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && p->DecRef() == 0) {
            ExtraDataList_dtor(p);
            MemoryManager::Instance().Deallocate(p, false);
        }
    }

    T* pObject;
};


class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad008[0x1a - 0x8];
    uint8_t cFormType;
    uint8_t pad01b[0x20 - 0x1b];
};

struct OBJ_REFR
{
    NiPoint3 angle;
    uint32_t pad0c;
    NiPoint3 location;
    uint32_t pad1c;
    TESBoundObject* objectReference;
};

class TESObjectCELL
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }

    uint8_t pad000[0x40];
    uint8_t cCellFlags;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void RefrSlot001();
    virtual void RefrSlot002();
    virtual void RefrSlot003();
    virtual void RefrSlot004();
    virtual void RefrSlot005();
    virtual void RefrSlot006();
    virtual void RefrSlot007();
    virtual void RefrSlot008();
    virtual void RefrSlot009();
    virtual void RefrSlot010();
    virtual void RefrSlot011();
    virtual void RefrSlot012();
    virtual void SetFormFlag(uint32_t auiFlag);
    virtual void RefrSlot014();
    virtual void RefrSlot015();
    virtual void RefrSlot016();
    virtual void RefrSlot017();
    virtual void RefrSlot018();
    virtual void RefrSlot019();
    virtual void RefrSlot020();
    virtual void RefrSlot021();
    virtual void RefrSlot022();
    virtual void RefrSlot023();
    virtual void RefrSlot024();
    virtual void RefrSlot025();
    virtual void RefrSlot026();
    virtual void RefrSlot027();
    virtual void RefrSlot028();
    virtual void RefrSlot029();
    virtual void RefrSlot030();
    virtual void RefrSlot031();
    virtual void RefrSlot032();
    virtual void RefrSlot033();
    virtual void RefrSlot034();
    virtual void RefrSlot035();
    virtual void RefrSlot036();
    virtual void RefrSlot037();
    virtual void RefrSlot038();
    virtual void RefrSlot039();
    virtual void RefrSlot040();
    virtual void RefrSlot041();
    virtual void RefrSlot042();
    virtual void RefrSlot043();
    virtual void RefrSlot044();
    virtual void RefrSlot045();
    virtual void RefrSlot046();
    virtual void RefrSlot047();
    virtual void RefrSlot048();
    virtual void RefrSlot049();
    virtual void RefrSlot050();
    virtual void RefrSlot051();
    virtual void RefrSlot052();
    virtual void RefrSlot053();
    virtual void RefrSlot054();
    virtual void RefrSlot055();
    virtual void RefrSlot056();
    virtual void RefrSlot057();
    virtual void RefrSlot058();
    virtual void RefrSlot059();
    virtual void RefrSlot060();
    virtual void RefrSlot061();
    virtual void RefrSlot062();
    virtual void RefrSlot063();
    virtual void RefrSlot064();
    virtual void RefrSlot065();
    virtual void RefrSlot066();
    virtual void RefrSlot067();
    virtual void RefrSlot068();
    virtual void RefrSlot069();
    virtual void RefrSlot070();
    virtual void RefrSlot071();
    virtual void RefrSlot072();
    virtual void RefrSlot073();
    virtual void RefrSlot074();
    virtual void RefrSlot075();
    virtual void RefrSlot076();
    virtual void RefrSlot077();
    virtual void RefrSlot078();
    virtual void RefrSlot079();
    virtual void RefrSlot080();
    virtual void RefrSlot081();
    virtual void RefrSlot082();
    virtual void RefrSlot083();
    virtual void RefrSlot084();
    virtual void RefrSlot085();
    virtual void RefrSlot086();
    virtual void RefrSlot087();
    virtual void RefrSlot088();
    virtual void RefrSlot089();
    virtual void RefrSlot090();
    virtual void RefrSlot091();
    virtual void RefrSlot092();
    virtual void RefrSlot093();
    virtual void RefrSlot094();
    virtual void RefrSlot095();
    virtual void RefrSlot096();
    virtual void RefrSlot097();
    virtual void RefrSlot098();
    virtual void RefrSlot099();
    virtual void RefrSlot100();
    virtual void RefrSlot101();
    virtual void RefrSlot102();
    virtual void RefrSlot103();
    virtual void RefrSlot104();
    virtual void RefrSlot105();
    virtual void RefrSlot106();
    virtual void RefrSlot107();
    virtual void RefrSlot108();
    virtual void RefrSlot109();
    virtual void RefrSlot110();
    virtual void RefrSlot111();
    virtual void RefrSlot112();
    virtual void RefrSlot113();
    virtual void RefrSlot114();
    virtual void RefrSlot115();
    virtual void RefrSlot116();
    virtual void RefrSlot117();
    virtual void RefrSlot118();
    virtual void RefrSlot119();
    virtual void RefrSlot120();
    virtual void RefrSlot121();
    virtual void RefrSlot122();
    virtual void RefrSlot123();
    virtual void RefrSlot124();
    virtual void RefrSlot125();
    virtual void RefrSlot126();
    virtual void RefrSlot127();
    virtual void RefrSlot128();
    virtual void RefrSlot129();
    virtual void RefrSlot130();
    virtual void RefrSlot131();
    virtual void RefrSlot132();
    virtual void RefrSlot133();
    virtual void RefrSlot134();
    virtual void RefrSlot135();
    virtual void RefrSlot136();
    virtual void RefrSlot137();
    virtual void RefrSlot138();
    virtual void RefrSlot139();
    virtual void RefrSlot140();
    virtual void RefrSlot141();
    virtual void RefrSlot142();
    virtual void RefrSlot143();
    virtual void RefrSlot144();
    virtual void RefrSlot145();
    virtual void RefrSlot146();
    virtual void RefrSlot147();
    virtual void RefrSlot148();
    virtual void RefrSlot149();
    virtual void RefrSlot150();
    virtual void RefrSlot151();
    virtual void RefrSlot152();
    virtual void RefrSlot153();
    virtual void RefrSlot154();
    virtual void RefrSlot155();
    virtual void RefrSlot156();
    virtual void RefrSlot157();
    virtual void RefrSlot158();
    virtual void RefrSlot159();
    virtual void RefrSlot160();
    virtual void RefrSlot161();
    virtual void RefrSlot162();
    virtual void RefrSlot163();
    virtual void RefrSlot164();
    virtual void RefrSlot165();
    virtual void RefrSlot166();
    virtual void RefrSlot167();
    virtual void RefrSlot168();
    virtual void RefrSlot169();
    virtual void SetObjectReference(TESBoundObject* apObject);
    virtual void RefrSlot171();
    virtual void RefrSlot172();
    virtual void RefrSlot173();
    virtual void RefrSlot174();
    virtual void RefrSlot175();
    virtual void RefrSlot176();
    virtual void RefrSlot177();
    virtual void RefrSlot178();
    virtual void RefrSlot179();
    virtual void RefrSlot180();
    virtual void RefrSlot181();
    virtual void RefrSlot182();
    virtual void RefrSlot183();
    virtual void RefrSlot184();
    virtual void RefrSlot185();
    virtual void RefrSlot186();
    virtual void RefrSlot187();
    virtual void RefrSlot188();
    virtual void RefrSlot189();
    virtual void RefrSlot190();
    virtual void SetParentCell(TESObjectCELL* apCell);

    static void* operator new(size_t auiSize);
    void SetEncounterZone(BGSEncounterZone* apZone);
    TESWorldSpace* GetWorldspace();
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint8_t pad030[0xb8 - 0x30];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    uint8_t pad0e8[0x100 - 0xe8];
    ExtraDataList* spExtraList;
    uint8_t pad108[0x110 - 0x108];
};

class Actor : public TESObjectREFR
{
public:
    Actor(bool abNewlyCreated);

    uint8_t pad110[0x490 - 0x110];
};

class TESActorBaseData
{
public:
    bool GetUsesLeveledTemplate(unsigned int auiIndex) const;
    void CalcTemplateForRef(TESObjectREFR* apRef, bool abForce);

    uint8_t pad000[0x10];
};

class TESNPC
{
public:
    uint8_t pad000[0x68];
    TESActorBaseData actorData;
};

struct NEW_REFR_DATA
{
    NEW_REFR_DATA(const NiPoint3& arLocation, const NiPoint3& arDirection, TESBoundObject* apObject, TESObjectCELL* apInterior,
                  TESWorldSpace* apWorld, TESObjectREFR* apReference)
    {
        location.x = arLocation.x;
        location.y = arLocation.y;
        location.z = arLocation.z;
        direction.x = arDirection.x;
        direction.y = arDirection.y;
        direction.z = arDirection.z;
        pObject = apObject;
        pInterior = apInterior;
        pWorld = apWorld;
        pReference = apReference;
        pPrimitive = 0;
        pPersistentList = 0;
        spExtra.pObject = 0;
        pLinkedRef = 0;
        uiFormID = 0;
        uiExtraFlags = 0x1000000;
        bInitScript = true;
        bForcePersist = false;
    }
    virtual void PostCreate();

    NiPoint3 location;
    NiPoint3 direction;
    TESBoundObject* pObject;
    TESObjectCELL* pInterior;
    TESWorldSpace* pWorld;
    TESObjectREFR* pReference;
    BGSPrimitive* pPrimitive;
    void* pPersistentList;
    BSTSmartPointer<ExtraDataList> spExtra;
    INSTANCE_FILTER* pLinkedRef;
    uint64_t uiFormID;
    uint32_t uiExtraFlags;
    bool bInitScript;
    bool bForcePersist;
};

class TESDataHandler
{
public:
    BSPointerHandle<TESObjectREFR> CreateReferenceAtLocation(NEW_REFR_DATA& arData);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(T&& aItem);
    void Clear()
    {
        if (this->data) {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

extern BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator> ScriptUtil_LastCreatedReferenceArray;

void Script_PutNumericIDInFloat(const uint32_t* apID, float& afValue);

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool PlaceLeveledActorAtMeFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                              TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                              ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x140507740
bool Script::PlaceLeveledActorAtMeFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                           TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                           ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    afReturnValue = 0.0f;
    int ilevmod;
    TESForm* pItem;
    BGSEncounterZone* pforcezone;
    pItem = 0;
    ilevmod = 4;
    pforcezone = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                         &pItem, &ilevmod, &pforcezone))
        return false;

    ScriptUtil_LastCreatedReferenceArray.Clear();
    TESNPC* pNPC = reinterpret_cast<TESNPC*>(pItem);
    if (pItem && pItem->cFormType == 0x2d && apRefObject) {
        Actor* pActor = new Actor(true);
        if (pActor) {
            if (pforcezone)
                pActor->SetEncounterZone(pforcezone);
            pActor->spExtraList->SetLevCreaModifier(ilevmod);
            pActor->SetFormFlag(0x40000000);
            pActor->SetParentCell(apRefObject->pParentCell);
            pActor->SetObjectReference(reinterpret_cast<TESBoundObject*>(pNPC));
            if (pNPC->actorData.GetUsesLeveledTemplate(0xffffffff))
                pNPC->actorData.CalcTemplateForRef(pActor, false);

            NiPointer<TESObjectREFR> spplaceatref = GetRefSmartPointer(apRefObject->spExtraList->GetContainerReferenceHandle());
            if (!spplaceatref)
                spplaceatref = apRefObject;

            TESObjectCELL* pcell = spplaceatref->pParentCell;
            if (pcell && !pcell->IsInterior())
                pcell = 0;

            NEW_REFR_DATA refData(spplaceatref->data.location, spplaceatref->data.angle, pActor->data.objectReference, pcell,
                                  spplaceatref->GetWorldspace(), pActor);
            BSTSingletonSDMBase_pinstanceS_TESDataHandler->CreateReferenceAtLocation(refData);
            ScriptUtil_LastCreatedReferenceArray.Add(pActor->GetHandle());
            uint32_t iid = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(pActor) + 0x14);
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(pActor) + 0x10) &= 0xffdfffff;
            Script_PutNumericIDInFloat(&iid, afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_PlaceLeveledActorAtMeFunction
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140509f70  shared/tesforms/gameplay/TESScriptFunctions.cpp:17673
namespace ns_Script_SendAnimEvent {
class BSFixedString {
public:
    BSFixedString() {}
    BSFixedString(const char* apString);
    ~BSFixedString();
    const char* pString;
};

class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

class Script;

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    long refCount;
};

struct ManagerPtr {
    BSAnimationGraphManager* ptr;
    ~ManagerPtr() {
        BSAnimationGraphManager* object = ptr;
        if (object) {
            if (_InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }
    }
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraph(const BSFixedString& arEventName);
    virtual void* Other2();
    virtual void* Other3();
    virtual bool GetAnimationGraphManager(ManagerPtr& arManager) const;
};

class TESForm {
public:
    virtual ~TESForm();
    char pad[0x12];
    unsigned char formType;
    char pad2[0x2d];
};

class TESObjectREFR : public TESForm, public IAnimationGraphManagerHolder {
public:
    bool SendEvent(const BSFixedString& arEventName) { return NotifyAnimationGraph(arEventName); }
};

class RequestIdleFunctorTarget {
public:
    virtual ~RequestIdleFunctorTarget();
    long refCount;
};

struct TargetPtr {
    RequestIdleFunctorTarget* ptr;
    ~TargetPtr() {
        RequestIdleFunctorTarget* object = ptr;
        if (object) {
            if (_InterlockedExchangeAdd(&object->refCount, -1) - 1 == 0)
                delete object;
        }
    }
};

struct RequestIdleFunctor {
    BSFixedString first;
    BSFixedString second;
    TargetPtr target;
    void* extra;
};

extern bool Script_ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                          TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                          ScriptLocals* apScriptLocals, ...);
extern void BSAnimationGraphManager_VisitActiveGraph_RequestIdleFunctor(BSAnimationGraphManager const* self, RequestIdleFunctor const& arFunctorC);
extern void RequestIdleFunctor_ctor(RequestIdleFunctor* self, const BSFixedString& a, const BSFixedString& b, BSAnimationGraphManager* const* c);

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern TESObjectREFR* pPlayer_2;

class Script {
public:
    static bool SendAnimEvent(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                              TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                              ScriptLocals* apScriptLocals, double& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x140509f70
bool Script::SendAnimEvent(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                           TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                           ScriptLocals* apScriptLocals, double& afReturnValue, unsigned int& auiOffset)
{
    char animPathA[512] = "";
    char eventNameA[512];
    bool ok = Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                            apScriptLocals, eventNameA, animPathA);
    if (!apRefObject)
        apRefObject = pPlayer_2;
    if (ok && apRefObject) {
        if (!animPathA[0]) {
            if (!apRefObject->SendEvent(BSFixedString(eventNameA)))
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("The event was not processed by the graph.");
        } else if (eventNameA[0]) {
            ManagerPtr spmanager;
            spmanager.ptr = 0;
            TESObjectREFR* actor = apRefObject->formType == 0x41 ? apRefObject : 0;
            if (actor && actor->GetAnimationGraphManager(spmanager)) {
                RequestIdleFunctor request;
                RequestIdleFunctor_ctor(&request, BSFixedString(eventNameA), BSFixedString(animPathA), &spmanager.ptr);
                BSAnimationGraphManager_VisitActiveGraph_RequestIdleFunctor(spmanager.ptr, request);
            }
        }
    }
    return ok;
}
}   // namespace ns_Script_SendAnimEvent

// @f4 0x14050a2c0  shared/tesforms/gameplay/TESScriptFunctions.cpp:17843
namespace ns_Script_SetAnimGraphVariable {
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    const char* pString;
};

class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

class Script;

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    bool IsChannelRegistered(const BSFixedString& arChannelName) const;
    long refCount;
};

struct ManagerPtr {
    BSAnimationGraphManager* ptr;
    BSAnimationGraphManager* operator->() const { return ptr; }
    ~ManagerPtr() {
        BSAnimationGraphManager* object = ptr;
        if (object) {
            if (_InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }
    }
};

class GraphHolder {
public:
    struct Methods {
        void* other[4];
        bool (*get)(const GraphHolder*, ManagerPtr&);
    } * methods;
};

class TESObjectREFR {
public:
    char formAndHandle[0x48];
    GraphHolder holder;
};

namespace {
struct SetAnimationGraphVarFunctor {
    BSFixedString varName;
    char* varVal;
    char* varValOpt1;
    char* varValOpt2;
    bool success;
};
}

namespace AnimationSystemUtils {
template <class F> struct VisithkbGraphFunctor {
    F& functor;
};
}

extern bool Script_ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                          TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                          ScriptLocals* apScriptLocals, ...);
extern void BSAnimationGraphManager_ForEachAnimationGraph_SetAnimationGraphVarFunctor(BSAnimationGraphManager* self,
                          AnimationSystemUtils::VisithkbGraphFunctor<SetAnimationGraphVarFunctor>& arFunctor);

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern TESObjectREFR* pPlayer_2;

class Script {
public:
    static bool SetAnimGraphVariable(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                     TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                     ScriptLocals* apScriptLocals, double& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x14050a2c0
bool Script::SetAnimGraphVariable(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                  TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                  ScriptLocals* apScriptLocals, double& afReturnValue, unsigned int& auiOffset)
{
    char varNameA[512];
    char varValA[512];
    char varValOpt1A[64] = "0";
    char varValOpt2A[64] = "0";
    char varValOpt3A[64] = "0";
    bool ok = Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                            apScriptLocals, varNameA, varValA, varValOpt1A, varValOpt2A, varValOpt3A);
    if (!apRefObject)
        apRefObject = pPlayer_2;
    if (ok && apRefObject) {
        ManagerPtr spmgr;
        spmgr.ptr = 0;
        if (apRefObject->holder.methods->get(&apRefObject->holder, spmgr)) {
            if (spmgr->IsChannelRegistered(BSFixedString(varNameA))) {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Data channel mapped to variable %s. Value not set.", varNameA);
            } else {
                SetAnimationGraphVarFunctor setVarFunctor = {BSFixedString(varNameA), varValA, varValOpt1A,
                                                              varValOpt2A, false};
                AnimationSystemUtils::VisithkbGraphFunctor<SetAnimationGraphVarFunctor> visithkbGraphFunctor = {
                    setVarFunctor};
                BSAnimationGraphManager_ForEachAnimationGraph_SetAnimationGraphVarFunctor(spmgr.ptr, visithkbGraphFunctor);
                if (!setVarFunctor.success)
                    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Could not find variable or variable not using supported type (%s)",
                                             varNameA);
            }
        }
    }
    return ok;
}
}   // namespace ns_Script_SetAnimGraphVariable

// @f4 0x14050d5d0  shared/tesforms/gameplay/TESScriptFunctions.cpp:12757
namespace ns_Script_PlayReferenceEffect {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
  ~MemoryContextScope() { etMemContextS = previous; }
};

class BGSArtObject;
class TESObjectREFR;

class TESObjectREFR {
public:
  virtual void v0();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void v5();
  virtual void v6();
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
  virtual void v50();
  virtual void v51();
  virtual void GetRefCount();
  virtual void GetTextForParsedSubTag();
  virtual void Copy();
  virtual void BelongsInGroup();
  virtual void CreateGroupData();
  virtual void GetFormEditorIDLength();
  virtual void GetFormEditorID();
  virtual void SetFormEditorID();
  virtual void IsParentForm();
  virtual void IsParentFormTree();
  virtual void IsFormTypeChild();
  virtual void LoopingActivate();
  virtual void Activate();
  virtual void SetFormID();
  virtual void GetObjectTypeName();
  virtual void QAvailableInGame();
  virtual void GetObjectTemplate();
  virtual void GetPreviewTransform();
  virtual void GetSoundTagComponent();
  virtual void GetFilledSlots();
  virtual void GetFilledSlotsImpl();
  virtual void GetDesirability();
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual void v76();
  virtual void v77();
  virtual void IsTalking();
  virtual void ForceEditorLocation();
  virtual void Update3DPosition();
  virtual void UpdateSoundCallBack();
  virtual void SetDialoguewithPlayer();
  virtual void AddDynamicIdleCRC();
  virtual void GetPreviousDynamicIdleCRCS();
  virtual void GetFullLODRef();
  virtual void SetFullLODRef();
  virtual void GetSequencer();
  virtual void QCanUpdateSync();
  virtual void GetAllowPromoteToPersistent();
  virtual void DoesFloat();
  virtual void CheckForCurrentAliasPackage();
  virtual void GetCurrentScene();
  virtual void SetCurrentScene();
  virtual void UpdateInDialogue();
  virtual void GetExclusiveBranch();
  virtual void SetExclusiveBranch();
  virtual void StopCurrentDialogue();
  virtual void FadeCurrentDialogue();
  virtual void PauseCurrentDialogue();
  virtual void ResumeCurrentDialogue();
  virtual void SetActorCause();
  virtual void GetActorCause();
  virtual void GetActorWidthOrRefDiameter();
  virtual void GetActorHeightOrRefBound();
  virtual void GetStartingAngle();
  virtual void GetStartingLocation();
  virtual void SetStartingPosition();
  virtual void UpdateRefLight();
  virtual void RemoveItem();
  virtual void AddWornOutfitImpl();
  virtual void AddWornItem();
  virtual void v112();
  virtual void v113();
  virtual void SetEquipStateLocked();
  virtual void SendContainerChangedEvent();
  virtual void UnequipArmorFromSlot();
  virtual void RemoveAllObjectsWorn();
  virtual void PostRemoveWornObject();
  virtual void Set3DUpdateFlag();
  virtual void ClearAll3DUpdateFlags();
  virtual void AdjustItemWeight();
  virtual void AddObjecttoContainer();
  virtual void GetLookingAtLocation();
  virtual void GetMagicCaster();
  virtual void GetMagicTarget();
  virtual void IsChild();
  virtual void GetTemplateActorBase();
  virtual void SetTemplateActorBase();
  virtual void GetFaceNodeSkinned();
  virtual void GetFaceNode();
  virtual void ClampToGround();
  virtual void DetachHavok();
  virtual void InitHavok();
  virtual void Load3D();
  virtual void Release3DRelatedData();
  virtual void Set3D();
  virtual void ShouldBackgroundClone();
  virtual void IsReadyForAttach();
  virtual void v139();
  virtual NiAVObject *Get3D() const;
  char refData[0xb8 - 8];
  TESObjectCELL *parentCell;
};

class TES {
public:
  bool IsCellLoaded(TESObjectCELL *apCell, bool abIgnorebuffered);
};

class BGSReferenceEffect {
public:
  char formData[0x20];
  BGSArtObject *pArtObject;
  TESEffectShader *pEffectShader;
  unsigned uiFlags;
};

class ReferenceEffect {
public:
  template <class TArt, class TEffect>
  static TEffect *InstantiateTransientHitEffect(TESObjectREFR *apRefObject, TArt *apArt, float afTime,
                                                TESObjectREFR *apFacingTarget, bool abAttachToCamera,
                                                bool abInheritRotation, NiAVObject *ap3D, bool abInterfaceEffect);
};

extern TES *tes_2;
extern TESObjectREFR *pPlayer_2;
extern float real_bf800000;

class Script {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *params, const char *compiled, unsigned &offset,
                              TESObjectREFR *reference, TESObjectREFR *container, Script *script,
                              ScriptLocals *locals, ...);
  static bool PlayReferenceEffect(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned &auiOffset);
};

// src: PC_PDB_2019 0x14050d5d0
bool Script::PlayReferenceEffect(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned &auiOffset) {
  BGSReferenceEffect *peffect = 0;
  float ftime = real_bf800000;
  TESObjectREFR *pfacingTarget = 0;
  if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                       apScriptLocals, &peffect, &ftime, &pfacingTarget))
    return false;
  if (!apRefObject)
    apRefObject = pPlayer_2;
  if (tes_2->IsCellLoaded(apRefObject->parentCell, false) && apRefObject->Get3D() && peffect) {
    MemoryContextScope context(0x5c);
    if (pfacingTarget && !(peffect->uiFlags & 1))
      pfacingTarget = 0;
    BGSArtObject *part = peffect->pArtObject;
    TESEffectShader *pshader = peffect->pEffectShader;
    if (part)
      ReferenceEffect::InstantiateTransientHitEffect<BGSArtObject, ModelReferenceEffect>(
          apRefObject, part, ftime, pfacingTarget, (peffect->uiFlags >> 1) & 1, (peffect->uiFlags >> 2) & 1, 0, false);
    if (pshader)
      ReferenceEffect::InstantiateTransientHitEffect<TESEffectShader, ShaderReferenceEffect>(
          apRefObject, pshader, ftime, pfacingTarget, false, false, 0, false);
  }
  return true;
}
}   // namespace ns_Script_PlayReferenceEffect

// @f4 0x14050de40  shared/tesforms/gameplay/TESScriptFunctions.cpp:22811
namespace ns_Script_GetGraphVariableIntFunction {
class TESFile;
class TESFileArray;
class BSFixedString;
struct BSTDefaultScatterTable;
template<class K, class V, class Table> class BSTHashMap;

class TESQuest;
namespace BGSMod { namespace Template { class Item; } }

struct ConditionCheckParams {
    explicit ConditionCheckParams(TESObjectREFR*);
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    BGSMod::Template::Item* pObjectTemplateItem;
    const TESForm* pExtraForms[5]; // Additional forms used by the condition.
    unsigned int uiExtraFormCount;
    bool bOutDispFailure;
};

class BSStringPool { public: class Entry; };
class BSFixedString {
public:
    explicit BSFixedString(const char*);
    ~BSFixedString();
private:
    BSStringPool::Entry* pData;
};

class ConsoleLog {
public:
    void PrintLine(const char*, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;

class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER*, const char*, unsigned int&, TESObjectREFR*,
                                TESObjectREFR*, Script*, ScriptLocals*, ...);
    static bool GetGraphVariableIntConditionFunction(ConditionCheckParams&, void*, void*, float&);
    static bool GetGraphVariableIntFunction(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*,
                                           TESObjectREFR*, Script*, ScriptLocals*, float&, unsigned int&);
};

// src: PC_PDB_2019 0x14050de40
bool Script::GetGraphVariableIntFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
    float& arReturnValue, unsigned int& arOffset)
{
    char pstring[260]; // Parsed graph variable name.
    bool result = true;
    if (ParseParameters(apParameters, apCompiledParams, arOffset, apRefObject, apContainer,
                         apScript, apScriptLocals, pstring)) {

        if (apRefObject) {
            ConditionCheckParams kdata(apRefObject);
            BSFixedString param(pstring);
            result = GetGraphVariableIntConditionFunction(kdata, &param, nullptr, arReturnValue);
        }
        if (Script_m_bSystemOutput && result) {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("GetGraphVariableInt >> %0.2f", arReturnValue);
            return result;
        } else if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("GetGraphVariableInt: Variable '%s' was not found for ref %s %08X",
                pstring, apRefObject ? apRefObject->GetFormEditorID() : "None",
                apRefObject ? apRefObject->iFormID : 0);
        return result;
    }
    return false;
}
}   // namespace ns_Script_GetGraphVariableIntFunction

// @f4 0x14050dfb0  shared/tesforms/gameplay/TESScriptFunctions.cpp:22857
namespace ns_Script_GetGraphVariableFloatFunction {

class TESFileArray;
class TESObjectREFR
{
public:
    virtual void Slot00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot05();
    virtual void Slot06();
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
    virtual void Slot32();
    virtual void Slot33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID() const;

    TESFileArray* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
};


class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

private:
    const char* data;
};

class ConsoleLog
{
public:
    void PrintLine(const char* format, ...);
};

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                unsigned int& arOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool GetGraphVariableFloatConditionFunction(ConditionCheckParams& arParams, void* apParam1,
                                                       void* apParam2, float& arResult);
    static bool GetGraphVariableFloatFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                              TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                              Script* apScript, ScriptLocals* apScriptLocals, float& arReturnValue,
                                              unsigned int& arOffset);
};

ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* params, TESObjectREFR* subject);

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_GetGraphVariableFloat_Variable_s_was_not[];
extern __declspec(thread) bool Script_m_bSystemOutput;

// src: PC_PDB_2019 0x14050dfb0
bool Script::GetGraphVariableFloatFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                           TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                           Script* apScript, ScriptLocals* apScriptLocals, float& arReturnValue,
                                           unsigned int& arOffset)
{
    bool bResult = true;
    char pstring[260];
    if (ParseParameters(apParameters, apCompiledParams, arOffset, apRefObject, apContainer, apScript,
                        apScriptLocals, pstring))
    {
        if (apRefObject)
        {
            ConditionCheckParams kdata;
            ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
            BSFixedString param(pstring);
            bResult = GetGraphVariableFloatConditionFunction(kdata, &param, 0, arReturnValue);
        }

        if (Script_m_bSystemOutput && bResult)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("GetGraphVariableFloat >> %0.2f", arReturnValue);
        else if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_GetGraphVariableFloat_Variable_s_was_not, pstring, apRefObject ? apRefObject->GetFormEditorID() : "None",
                                     apRefObject ? apRefObject->formID : 0);
    }
    else
    {
        bResult = false;
    }
    return bResult;
}
}   // namespace ns_Script_GetGraphVariableFloatFunction

// @f4 0x14050e6b0  shared/tesforms/gameplay/TESScriptFunctions.cpp:23067
namespace ns_Script_InterruptCastFunction {

// Holds a read lock for the scope.  src: modding community (BSAutoReadLock)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock() {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};



struct ExtraList {
    uint64_t unk00;
    uint8_t data[0x18];
    BSReadWriteLock lock;
};

BSExtraData* BaseExtraList_GetExtraData(void* data, uint8_t type);

struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[0xe5];
    ExtraList* extra;
};

struct Actor : TESForm {
    void InterruptCast(void* unused);
};

// Interrupts the form's casting: actors directly, other references through their caster extra data.
bool Script_InterruptCastFunction(void* apParameters, void* apCompiledParams, TESForm* apRefObject) {
    if (apRefObject) {
        Actor* actor = apRefObject->formType == 0x41 ? static_cast<Actor*>(apRefObject) : 0;
        if (actor) {
            actor->InterruptCast(0);
            return true;
        }
        ExtraList* list = apRefObject->extra;
        BSExtraData* data;
        {
            BSAutoReadLock guard(&list->lock);
            data = BaseExtraList_GetExtraData(list->data, 0x31);
        }
        MagicCaster* caster = dynamic_cast<MagicCaster*>(data);
        if (caster) {
            caster->InterruptCast(0);
        }
    }
    return true;
}
}   // namespace ns_Script_InterruptCastFunction

// @f4 0x1405112d0  shared/tesforms/gameplay/TESScriptFunctions.cpp:19186
namespace ns_Script_GetAliasedRefFunction {
// the per-thread switch that echoes script results to the console
extern __declspec(thread) bool Script_m_bSystemOutput;

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;


template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    NiPointer(NiPointer&& rhs) : pObject(rhs.pObject) { rhs.pObject = 0; }
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    H kHandle;
};


template <class T, class M = HandleManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPtr);
};

template <class T>
struct RefHolder
{
    RefHolder(NiPointer<T>&& arspRef) : spRef(static_cast<NiPointer<T>&&>(arspRef)) {}
    NiPointer<T> spRef;
};

inline NiPointer<TESObjectREFR> GetSmartPointer(BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spResult;
    BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer(arHandle, spResult);
    return spResult;
}

class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(uint32_t auiAliasID) const;
};

// the quest the running script belongs to, per thread
extern __declspec(thread) TESQuest* Script_pScopeQuest;

// writes a form id into a script result
void Script_PutNumericIDInFloat(uint32_t* apFormID, float& arResult);

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParamInfo, const char* apScriptData, uint32_t& arOpcodeOffset, TESObjectREFR* apThisObj, TESObjectREFR* apContainingObj, Script* apScriptObj, ScriptLocals* apLocals, ...);
    static bool GetAliasedRefFunction(const SCRIPT_PARAMETER* apParamInfo, const char* apScriptData, TESObjectREFR* apThisObj, TESObjectREFR* apContainingObj, Script* apScriptObj, ScriptLocals* apLocals, float& arResult, uint32_t& arOpcodeOffset);
};

// src: PC_PDB_2019 0x1405112d0
bool Script::GetAliasedRefFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& arResult, uint32_t& auiOffset)
{
    bool bResult = true;
    *(uint32_t*)&arResult = 0;
    uint32_t uialiasID = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &uialiasID))
        bResult = false;
    uint32_t uiFormID = 0;
    if (bResult)
    {
        TESQuest* pQuest = Script_pScopeQuest;
        if (pQuest)
        {
            BSPointerHandle<TESObjectREFR> haliasref = pQuest->GetAliasedRef(uialiasID);
            RefHolder<TESObjectREFR> kRef(GetSmartPointer(haliasref));
            if (kRef.spRef)
            {
                uiFormID = kRef.spRef->iFormID;
                Script_PutNumericIDInFloat(&uiFormID, arResult);
            }
        }
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("GetAliasedRef >> (%08x)", uiFormID);
    }
    return bResult;
}
}   // namespace ns_Script_GetAliasedRefFunction

// @f4 0x140514700  shared/misc/BGSInventoryEquipSlots.h:80
namespace ns_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_37e87303 {
namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

struct FORM;
class TESFile;
template <class Key, class Value, class Table> class BSTHashMap;
struct BSTDefaultScatterTable;

class TESBoundObject : public TESForm {};

class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        Stack* spNextStack;
        ExtraDataList* spExtra;
    };

    TESBoundObject* pObject;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = spInstanceData;
        if (data && _InterlockedDecrement(&data->uiRefCount) == 0)
            delete data;
    }

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

class BGSEquipType {
public:
    static const BGSEquipSlot* GetEquipSlot(const BGSObjectInstance&, unsigned int);
};

struct lambda_37e8730314e8c53474384e35292a2573 {
    // Capture names inferred from their uses.
    const BGSInventoryItem& item;
    const BGSInventoryItem::Stack& stack;
    char (&description)[260];

    BSContainer::ForEachResult operator()(unsigned int index) const
    {
        ExtraDataList* extra = stack.spExtra;
        TESForm* form = item.pObject;
        const BGSEquipSlot* slot = BGSEquipType::GetEquipSlot(
            BGSObjectInstance(form, extra->GetInstanceData()), index);
        if (slot) {
            strcat_s(description, " - Worn: ");
            strcat_s(description, slot->GetFormEditorID());
        } else {
            strcat_s(description, " - Worn");
        }
        return BSContainer::kContinue;
    }
};

class BGSInventoryEquipSlots {
public:
    unsigned int uiSlots;

    template <class Functor>
    BSContainer::ForEachResult ForEachEquipSlotIndex(const Functor& arFunctor) const;
};

// src: PC_PDB_2019 0x140514700
template <>
BSContainer::ForEachResult BGSInventoryEquipSlots::ForEachEquipSlotIndex(
    const lambda_37e8730314e8c53474384e35292a2573& arFunctor) const
{
    for (unsigned int index = 0; index < 3; ++index) {
        if ((uiSlots & (1u << index)) && arFunctor(index) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_37e87303

// @f4 0x1405147f0  shared/misc/BGSInventoryItem.h:274
namespace ns_BGSInventoryItem_ForEachExtraList_DisplayInventoryFunctor {
class BSFixedString;

extern unsigned int BSFixedString_QEmptyString_local_static_guard;      // guard of sEmpty
extern BSFixedString BSFixedString_QEmptyString_empty;     // sEmpty
extern void atexit_BSFixedString_QEmptyString_empty();            // destructor of sEmpty

// Interned string handle; its constructor and its accessors are the game's.
class BSFixedString
{
public:
    BSFixedString(const char* a_cstr);
    const char* QString() const;

    // The empty interned string, made once.
    static const BSFixedString& QEmptyString()
    {
        // Q14: initialisation of the function-local static sEmpty, written out.
        unsigned int flags = BSFixedString_QEmptyString_local_static_guard;
        if ((flags & 1) == 0)
        {
            flags |= 1;
            BSFixedString_QEmptyString_local_static_guard = flags;
            new (&BSFixedString_QEmptyString_empty) BSFixedString("");
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        return BSFixedString_QEmptyString_empty;
    }

    const void* pData;              // 0x00
};

// A string that keeps its own buffer.

template <class Char, int Size, class Policy>
class BSStringT
{
public:
    bool Set(const Char* a_text, size_t a_length);
    int SPrintF(const Char* a_format, ...);
};

// The outfit an item belongs to, as extra data: its form ID.
class ExtraOutfitItem
{
public:
    virtual void Slot000();

    BSExtraData* pNext;                    // 0x08
    void* unk10;                    // 0x10
    unsigned int formID;            // 0x18
};

class ExtraDataList
{
public:
    // src: PC_PDB_2019 0x14008b230
    ExtraOutfitItem* GetOutfitItem() const;
};

// src: PC_PDB_2019 0x140152c90 (TESForm::GetFormByNumericID)
extern TESForm* TESForm_GetFormByNumericID(unsigned int a_formId);

// Reference-count policy of BSTSmartPointer: the object carries the count itself.
class BSTSmartPointerIntrusiveRefCount {};

// A smart pointer whose pointee holds the reference count.
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pData;                       // 0x00
};

// What ForEachExtraList applies to every stack of the item.
class DisplayInventoryFunctor
{
public:
    BSStringT<char, -1, DynamicMemoryManagementPol> OutfitString;   // 0x00
    Actor* pActor;                                                  // 0x10
    int iFlags;                                                     // 0x18
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// An item in a container or an inventory.
class BGSInventoryItem
{
public:
    // One stack of the item.
    class Stack
    {
    public:
        void* unk00;                // 0x00
        void* unk08;                // 0x08
        Stack* pNext;               // 0x10
        ExtraDataList* pExtraList;  // 0x18
    };

    TESBoundObject* pObject;        // 0x00
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;   // 0x08

    template <class Functor>
    BSContainer::ForEachResult ForEachExtraList(Functor& arFunctor) const;
};

// src: PC_PDB_2019 0x1405147f0
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<DisplayInventoryFunctor>(DisplayInventoryFunctor& arFunctor) const
{
    const Stack* pStack = spStackData.pData;
    // Q14: a loop-carried end flag keeps the loop head-tested, as in the game's code.
    bool bDone = false;
    while (!bDone)
    {
        if (!pStack)
        {
            bDone = true;
            break;
        }
        ExtraOutfitItem* pOutfit = pStack->pExtraList->GetOutfitItem();
        arFunctor.OutfitString.Set(BSFixedString::QEmptyString().QString(), 0);
        if (pOutfit)
        {
            TESForm* pForm = TESForm_GetFormByNumericID(pOutfit->formID);
            if (pForm)
            {
                unsigned int formID = pForm->iFormID;
                arFunctor.OutfitString.SPrintF(" - Outfit '%s (%08X)'", pForm->GetFormEditorID(), formID);
            }
            else
            {
                arFunctor.OutfitString.SPrintF(" - Outfit 'MISSING (%08X)'", pOutfit->formID);
            }
        }
        pStack = pStack->pNext;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_DisplayInventoryFunctor

// @f4 0x140514b90  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_DisplayInventoryFunctor {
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
void BSTArray_ForEach_DisplayInventoryFunctor(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_f9c45120(Manager* manager, Pair* pair);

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
        BSTArray_ForEach_DisplayInventoryFunctor(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_f9c45120(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_DisplayInventoryFunctor

// @f4 0x140514c20  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_GatherDataFunctor {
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
void BSTArray_ForEach_GatherDataFunctor(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_79ff84d7(Manager* manager, Pair* pair);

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
        BSTArray_ForEach_GatherDataFunctor(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_79ff84d7(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_GatherDataFunctor

// @f4 0x140515f60  shared/tesforms/gameplay/TESScriptFunctions.cpp:14334
namespace ns_DisplayInventoryFunctor_operator_call_BGSInventoryItem {
// src: modding community types for inventory stacks, forms and armor add-ons.
struct TESForm;
struct FormMethods {
  void *formOperations[57];
  unsigned (*editorIDLength)(const TESForm *);
  const char *(*editorID)(const TESForm *);
};
enum FormType { ArmorForm = 0x1d, WeaponForm = 0x2b };
class TESFileArray;
struct TESForm {
  FormMethods *methods;
  TESFileArray* sourceFiles;
  unsigned formFlags;
  unsigned id;
  unsigned short inGameFormFlags;
  unsigned char type;
  FormType getType() const { return static_cast<FormType>(type); }
};
struct ArmorAddon {
  unsigned short index;
  TESForm *addon;
};
struct ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
  const ArmorAddon &operator[](unsigned i) const {
    return static_cast<const ArmorAddon *>(data)[i];
  }
};
struct TESObjectARMO : TESForm {
  char armorComponents[0x2a8 - sizeof(TESForm)];
  ArmorAddonArray modelArray;
};
struct TBO_InstanceData {
  virtual ~TBO_InstanceData();
  long references;
};
struct StackMethods;
struct Stack {
  StackMethods *methods;
  unsigned uiRefCount;
  Stack *spNextStack;
  ExtraDataList *spExtra;
};
extern TBO_InstanceData *ExtraDataList_GetInstanceData(ExtraDataList *);
struct BGSObjectInstance {
  TESForm *base;
  TBO_InstanceData *data;
  void BGSObjectInstance_ctor_TESForm(TESForm *, TBO_InstanceData *);
  BGSObjectInstance(TESForm *object, ExtraDataList *extra) {
    BGSObjectInstance_ctor_TESForm(object, ExtraDataList_GetInstanceData(extra));
  }
  ~BGSObjectInstance() {
    TBO_InstanceData *held = data;
    if (held && !_InterlockedDecrement(&held->references))
      delete held;
  }
};
extern bool Actor_CanUseWeapon(Actor *, const BGSObjectInstance &, bool) throw();
struct BGSInventoryItem;
struct WornLabels {
  BGSInventoryItem *entry;
  char *buffer;
};
struct InventoryReport {
  const char *outfit;
  unsigned short outfitLength, outfitCapacity;
  Actor *actor;
  int detail;
};
struct Console {
  void ConsoleLog_PrintLine(const char *, ...);
};
extern Console *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char *TESFullName_GetFullName_TESForm(TESForm *);
struct BGSInventoryItem {
  TESForm *object;
  Stack *stack;
  void ForEachExtraList(InventoryReport *);
  void ForEachStack(WornLabels &);
  bool IsAnyStackFlagged(unsigned);
  unsigned SumStackCounts();
  const char *name() const throw() {
    return object->methods->editorIDLength(object)
               ? object->methods->editorID(object)
               : TESFullName_GetFullName_TESForm(object);
  }
};

struct InventoryLine {
  const char *equipment;
  const char *name;
  Console *console;
  const char *outfit;
  unsigned id;
  const char *lock;
  InventoryLine(InventoryReport *report, BGSInventoryItem *entry,
                const char *displayName, const char *equip) throw() {
    equipment = equip;
    name = displayName;
    console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
    outfit = report->outfit ? report->outfit : "";
    id = entry->object->id;
    lock = entry->IsAnyStackFlagged(3) ? " - LOCKED" : "";
  }
  void print(BGSInventoryItem *entry, const char *prefix, const char *label,
             const char *worn) const {
    console->ConsoleLog_PrintLine("%u - %s (%08X) %s%s%s%s%s", entry->SumStackCounts(),
                           name, id, prefix, label, worn, outfit, lock);
  }
  void printWeapon(BGSInventoryItem *entry, const char *prefix,
                   const char *label, const char *worn) const throw() {
    console->ConsoleLog_PrintLine("%u - %s (%08X) %s%s%s%s%s%s",
                           entry->SumStackCounts(), name, id, prefix, label,
                           worn, equipment, outfit, lock);
  }
};
int DisplayInventoryFunctor_operator_call(InventoryReport *report, BGSInventoryItem *entry) {
  if (entry->object) {
    entry->ForEachExtraList(report);
    char pequipped[260] = {};
    char pplayable[16] = {};
    char prefix[8] = {};
    WornLabels labels = {entry, pequipped};
    entry->ForEachStack(labels);
    TESForm *base = entry->object;
    switch (base->getType()) {
    case ArmorForm: {
      InventoryLine(report, entry, entry->name(), 0)
          .print(entry, prefix, pplayable, pequipped);
      TESObjectARMO *armor = static_cast<TESObjectARMO *>(entry->object);
      if (armor && report->detail > 0) {
        for (unsigned i = 0; i < armor->modelArray.size; ++i) {
          TESForm *part = armor->modelArray[i].addon;
          if (part) {
            const char *id = part->methods->editorIDLength(part)
                                 ? part->methods->editorID(part)
                                 : "BAD EDITOR ID";
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("  ---> %s (%08X)", id, part->id);
          }
        }
      }
      break;
    }
    case WeaponForm: {
      // Keep the instance data alive until the line has been printed.
      InventoryLine(
          report, entry, entry->name(),
          report->actor &&
                  !Actor_CanUseWeapon(report->actor,
                                 BGSObjectInstance(base, entry->stack->spExtra),
                                 true)
              ? " [CANNOT EQUIP]"
              : "")
          .printWeapon(entry, prefix, pplayable, pequipped);
      break;
    }
    default: {
      InventoryLine(report, entry, entry->name(), 0)
          .print(entry, prefix, pplayable, pequipped);
      break;
    }
    }
  }
  return BSContainer::Continue;
}
}   // namespace ns_DisplayInventoryFunctor_operator_call_BGSInventoryItem

// @f4 0x140516490  shared/tesforms/gameplay/TESScriptFunctions.cpp:23751
namespace ns_ModifyMapMarkerFunctor_operator_call {
// src: PC_PDB_2019 0x140516490
// `anonymous namespace'::ModifyMapMarkerFunctor::operator()(TESForm*) (TESScriptFunctions.cpp)
// Built without /EHsc (the game function has no exception frame).

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}


// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};


// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator first, then the element count)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(!this->size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!this->size ? 0 : (T*)this->data + this->size); }

    void Free()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};



class TESWorldSpace : public TESForm
{
public:
    void BuildMapMarkerList(BSScrapArray<BSPointerHandle<TESObjectREFR> >& arMarkers, bool abOnlyVisible);
};


namespace TravelMarkerStateChange
{
    void NotifyOfChange(const BSPointerHandle<TESObjectREFR>& arRef, const MapMarkerData* apData, unsigned int auiFlags,
        bool abVisible);
}


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // noalias: the game keeps spref in a register after the call (no reload).
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

struct ModifyMapMarkerFunctor
{
    BSContainer::ForEachResult ModifyMapMarkerFunctor_operator_call(TESForm* apForm);

    BSScrapArray<ObjectRefHandle> kMarkers;
    int iOnlyIfNotHidden;
    int iVisible;
    int iCanTravel;
};

BSContainer::ForEachResult ModifyMapMarkerFunctor::ModifyMapMarkerFunctor_operator_call(TESForm* apForm)
{
    TESWorldSpace* pWorld = static_cast<TESWorldSpace*>(apForm);
    kMarkers.Free();
    pWorld->BuildMapMarkerList(kMarkers, false);
    BSScrapArray<ObjectRefHandle>::iterator itBegin = kMarkers.begin();
    BSScrapArray<ObjectRefHandle>::iterator& rIt = itBegin;
    for (BSScrapArray<ObjectRefHandle>::iterator itEnd = kMarkers.end(); rIt != itEnd; ++rIt)
    {
        ObjectRefHandle it = *rIt;
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(it, spref);
        if (spref)
        {
            MapMarkerData* pData = spref->GetMapMarkerData();
            if (pData && (!iOnlyIfNotHidden || !pData->GetHidden()))
            {
                if (!iVisible)
                {
                    pData->SetVisible(false);
                    pData->SetTravelLoc(false);
                }
                else
                {
                    pData->SetVisible(true);
                    if (!pData->GetTravelLoc())
                    {
                        pData->SetTravelLoc(iCanTravel != 0);
                    }
                }
                spref->AddChange(0x80000000);
                TravelMarkerStateChange::NotifyOfChange(it, pData, 0, iVisible != 0);
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_ModifyMapMarkerFunctor_operator_call

// @f4 0x1405165f0  shared/tesforms/gameplay/TESScriptFunctions.cpp:17800
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_SetAnimationGraphVarFunctor_operator_call {
// src: PC_PDB_2019 0x1405165f0
// `anonymous namespace'::SetAnimationGraphVarFunctor::operator()(BShkbAnimationGraph&) (TESScriptFunctions.cpp)
// Built without /EHsc (the game function has no exception frame). GraphVarTypeQuery is file-local (anonymous namespace).
#define NIPOINT3_SPECIAL_MEMBERS

namespace BSStringPool
{
    class Entry;
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class hkbCharacter;
class hkbNode;

namespace BSAnimGraphVisit
{
    enum BSVisitControl
    {
        kContinue = 0
    };

    class BShkbVisitor
    {
    public:
        BShkbVisitor() : pCharacter(0), uiDepth(0) {}
        virtual ~BShkbVisitor();
        virtual BSVisitControl TraverseAnimationGraphNodes(hkbNode* apNode);

        hkbCharacter* pCharacter;
        unsigned int uiDepth;
    };
}

namespace hkbVariableInfo
{
    enum VariableType
    {
        VARIABLE_TYPE_INVALID = -1,
        VARIABLE_TYPE_BOOL = 0,
        VARIABLE_TYPE_INT8,
        VARIABLE_TYPE_INT16,
        VARIABLE_TYPE_INT32,
        VARIABLE_TYPE_REAL,
        VARIABLE_TYPE_POINTER,
        VARIABLE_TYPE_VECTOR3,
        VARIABLE_TYPE_VECTOR4,
        VARIABLE_TYPE_QUATERNION
    };
}

class BShkbAnimationGraph
{
public:
    void VisitGraph(BSAnimGraphVisit::BShkbVisitor& arVisitor) const;

    // SetVariableImpl(const BSFixedString&, bool) 0x141626a00 and (.., int) 0x141626a20 are not in the symbol map.
    bool SetVariableImpl(const BSFixedString& arName, bool abValue);
    bool SetVariableImpl(const BSFixedString& arName, int aiValue);

    __forceinline bool SetVariableBool(const BSFixedString& arName, bool abValue) { return SetVariableImpl(arName, abValue); }
    __forceinline bool SetVariableInt(const BSFixedString& arName, int aiValue) { return SetVariableImpl(arName, aiValue); }
    __forceinline bool SetVariableFloat(const BSFixedString& arName, float afValue) { return SetVariableImpl(arName, afValue); }
    __forceinline bool SetVariableVector(const BSFixedString& arName, const NiPoint3& arValue) { return SetVariableImpl(arName, arValue); }

private:
    bool SetVariableImpl(const BSFixedString& arName, float afValue);
    bool SetVariableImpl(const BSFixedString& arName, const NiPoint3& arValue);

};

// Private stand-in for the file-local visitor `anonymous namespace'::GraphVarTypeQuery (vftable 0x142c9b558).
extern "C" void* GraphVarTypeQuery_vftable[];

namespace
{
struct GraphVarTypeQuery : public BSAnimGraphVisit::BShkbVisitor
{
    GraphVarTypeQuery(const char* apName) : eType(hkbVariableInfo::VARIABLE_TYPE_INVALID), pName(apName) {}
    virtual BSAnimGraphVisit::BSVisitControl TraverseAnimationGraphNodes(hkbNode* apNode);


    hkbVariableInfo::VariableType eType;
    const char* pName;
};
}

struct SetAnimationGraphVarFunctor
{
    BSContainer::ForEachResult SetAnimationGraphVarFunctor_operator_call(BShkbAnimationGraph& arhkbGraph);

    BSFixedString sVariable;
    const char* pValueA[3];
    bool bSuccess;
};

BSContainer::ForEachResult SetAnimationGraphVarFunctor::SetAnimationGraphVarFunctor_operator_call(BShkbAnimationGraph& arhkbGraph)
{
    GraphVarTypeQuery varType(sVariable.QString());
    arhkbGraph.VisitGraph(varType);

    bool bResult;
    switch (varType.eType)
    {
    case hkbVariableInfo::VARIABLE_TYPE_BOOL:
        bResult = arhkbGraph.SetVariableBool(sVariable, atoi(pValueA[0]) != 0);
        break;
    case hkbVariableInfo::VARIABLE_TYPE_INT8:
    case hkbVariableInfo::VARIABLE_TYPE_INT16:
    case hkbVariableInfo::VARIABLE_TYPE_INT32:
        bResult = arhkbGraph.SetVariableInt(sVariable, atoi(pValueA[0]));
        break;
    case hkbVariableInfo::VARIABLE_TYPE_REAL:
        bResult = arhkbGraph.SetVariableFloat(sVariable, (float)atof(pValueA[0]));
        break;
    case hkbVariableInfo::VARIABLE_TYPE_VECTOR3:
    case hkbVariableInfo::VARIABLE_TYPE_VECTOR4:
    case hkbVariableInfo::VARIABLE_TYPE_QUATERNION:
        {
            NiPoint3 vector((float)atof(pValueA[0]), (float)atof(pValueA[1]), (float)atof(pValueA[2]));
            bResult = arhkbGraph.SetVariableVector(sVariable, vector);
        }
        break;
    default:
        return BSContainer::kContinue;
    }
    bSuccess = bResult || bSuccess;
    return BSContainer::kContinue;
}
}   // namespace ns_SetAnimationGraphVarFunctor_operator_call
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
