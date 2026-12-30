// Functions of game/interface/UIUtils in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSScrapArray.h"
#include "Setting.h"
#include <cstring>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include <new>
#include <intrin.h>
#include "SEX.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "types/DoorTeleportData.h"
#include "types/ScrapHeap.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/ExtraDataList.h"
#include "types/TESRace.h"
#include "types/TESObjectCELL.h"

// @f4 0x1412be630  game/interface/UIUtils.cpp:1187
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_UIUtils_GetHUDTextForCommandOnTarget {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class Actor;

enum COMMAND_TYPE {
    COMMAND_CALL = 1,
    COMMAND_FOLLOW = 2,
    COMMAND_MOVE = 3,
    COMMAND_ATTACK = 4,
    COMMAND_INSPECT = 5,
    COMMAND_RETRIEVE = 6,
    COMMAND_STAY = 7,
    COMMAND_HEAL = 9,
    COMMAND_ASSIGN = 10,
    COMMAND_RIDE = 11,
    COMMAND_ENTER = 12
};


enum {
    FORM_DOOR = 0x20,
    FORM_TERMINAL = 0x37,
    FORM_ACTOR = 0x41
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray()
    {
        T* items = static_cast<T*>(this->QBuffer());
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace InteractionUtils {
struct MarkerData {
    uint64_t marker;
    BSScrapArray<uint32_t> entryPoints;
};
}

class TESForm {
public:
    virtual ~TESForm();

    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t formType;
    uint32_t unk1C;
};

class TESBoundObject : public TESForm {
};

class TESFurniture : public TESBoundObject {
public:
    bool CanSitOn();
    bool CanSleepOn();
};

struct REFR_LOCK {
    uint64_t unk00;
    uint64_t pKey;
    uint8_t flags;
};

struct OBJ_REFR {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    TESBoundObject* pObjectReference;
    uint64_t unk28;
};

class TESObjectREFR : public TESForm {
public:
    bool IsFurniture() const;
    DoorTeleportData* GetTeleport() const;
    REFR_LOCK* GetLock() const;
    bool IsAnOwner(const Actor* actor, bool checkFaction, bool checkCell) const;
    bool IsCrimeToActivate();

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

class ActorVirtuals : public TESObjectREFR {
public:
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk028();
    virtual void unk030();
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
    virtual void unk190();
    virtual void unk198();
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
    virtual void unk260();
    virtual void unk268();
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
    virtual void unk380();
    virtual void unk388();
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
    virtual void unk458();
    virtual void unk460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual TESRace* GetRace();
};

class Actor : public ActorVirtuals {
public:
    SEX GetAnimationSex() const;
};

class PlayerCharacter : public Actor {
public:
    Actor* GetActorDoingPlayerCommand();
};

class BGSOpenCloseForm {
public:
    enum OPEN_STATE {
        OPEN_STATE_OPEN = 1
    };

    static OPEN_STATE GetOpenState(const TESObjectREFR* ref);
};

namespace InteractionUtils {
bool GetAllAvailableEntryPoints(TESObjectREFR& user, const TESRace& race, SEX sex, bool isPlayer, bool ignoreReserved,
    TESObjectREFR& furniture, BSScrapArray<MarkerData>& markers);
}

namespace ActorUtils {
bool PlayerCanRepairKit(const TESObjectREFR& ref);
bool HasRepairKits(const TESObjectREFR& ref);
}

void* TESObjectREFR_HasContainer(TESObjectREFR* ref);   // TESObjectREFR::HasContainer

extern PlayerCharacter* pPlayer_2;
extern Actor* TESObjectREFR_pPlayerRefr;

extern SettingT<GameSettingCollection> sHUDCommandAttack;
extern SettingT<GameSettingCollection> sHUDCommandCall;
extern SettingT<GameSettingCollection> sHUDCommandFollow;
extern SettingT<GameSettingCollection> sHUDCommandInspect;
extern SettingT<GameSettingCollection> sHUDCommandMove;
extern SettingT<GameSettingCollection> sHUDCommandRetrieve;
extern SettingT<GameSettingCollection> sHUDCommandStay;
extern SettingT<GameSettingCollection> sHUDCommandHeal;
extern SettingT<GameSettingCollection> sHUDCommandAssign;
extern SettingT<GameSettingCollection> sHUDCommandRide;
extern SettingT<GameSettingCollection> sHUDCommandEnter;
extern SettingT<GameSettingCollection> sUnlock;
extern SettingT<GameSettingCollection> sUse;
extern SettingT<GameSettingCollection> sSit;
extern SettingT<GameSettingCollection> sOpen;
extern SettingT<GameSettingCollection> sClose;
extern SettingT<GameSettingCollection> sSteal;
extern SettingT<GameSettingCollection> sRepair;

namespace UIUtils {
const char* GetHUDTextForCommandOnTarget(COMMAND_TYPE aeCommandType, TESObjectREFR* apTarget);
}

// src: PC_PDB_2019 0x1412be630
const char* UIUtils::GetHUDTextForCommandOnTarget(COMMAND_TYPE aeCommandType, TESObjectREFR* apTarget)
{
    const char* text = 0;
    Actor* commandedActor = pPlayer_2->GetActorDoingPlayerCommand();

    switch (aeCommandType) {
    case COMMAND_ATTACK:
        text = sHUDCommandAttack.uValue.str;
        break;
    case COMMAND_CALL:
        text = sHUDCommandCall.uValue.str;
        break;
    case COMMAND_FOLLOW:
        text = sHUDCommandFollow.uValue.str;
        break;
    case COMMAND_INSPECT:
        if (apTarget) {
            if (apTarget->IsFurniture()) {
                TESFurniture* furniture = static_cast<TESFurniture*>(apTarget->data.pObjectReference);
                TESRace* race = commandedActor ? commandedActor->GetRace() : 0;
                if (race) {
                    BSScrapArray<InteractionUtils::MarkerData> markersA;
                    if (InteractionUtils::GetAllAvailableEntryPoints(*commandedActor, *race, commandedActor->GetAnimationSex(),
                            commandedActor == TESObjectREFR_pPlayerRefr, false, *apTarget, markersA)
                        && !furniture->CanSleepOn()) {
                        if (apTarget->data.pObjectReference->formType == FORM_TERMINAL) {
                            REFR_LOCK* lock = apTarget->GetLock();
                            if (lock && (lock->flags & 1) && !apTarget->IsAnOwner(commandedActor, true, true))
                                text = sUnlock.uValue.str;
                            else
                                text = sUse.uValue.str;
                        } else {
                            text = furniture->CanSitOn() ? sSit.uValue.str : sHUDCommandInspect.uValue.str;
                        }
                    } else {
                        text = sHUDCommandInspect.uValue.str;
                    }
                } else {
                    text = sHUDCommandInspect.uValue.str;
                }
            } else {
                Actor* targetActor = apTarget->formType == FORM_ACTOR ? static_cast<Actor*>(apTarget) : 0;
                if (!targetActor && apTarget->data.pObjectReference->formType == FORM_DOOR && !apTarget->GetTeleport()) {
                    BGSOpenCloseForm::OPEN_STATE openState = BGSOpenCloseForm::GetOpenState(apTarget);
                    REFR_LOCK* lock = apTarget->GetLock();
                    if (lock && (lock->flags & 1) && commandedActor && !apTarget->IsAnOwner(commandedActor, true, true))
                        text = sUnlock.uValue.str;
                    else
                        text = openState == BGSOpenCloseForm::OPEN_STATE_OPEN ? sClose.uValue.str : sOpen.uValue.str;
                } else {
                    text = sHUDCommandInspect.uValue.str;
                }
            }
        }
        break;
    case COMMAND_MOVE:
        text = sHUDCommandMove.uValue.str;
        break;
    case COMMAND_RETRIEVE:
        if (apTarget) {
            if (TESObjectREFR_HasContainer(apTarget))
                text = sHUDCommandInspect.uValue.str;
            else
                text = apTarget->IsCrimeToActivate() ? sSteal.uValue.str : sHUDCommandRetrieve.uValue.str;
        }
        break;
    case COMMAND_STAY:
        text = sHUDCommandStay.uValue.str;
        break;
    case COMMAND_HEAL:
        if (ActorUtils::PlayerCanRepairKit(*apTarget) && ActorUtils::HasRepairKits(*pPlayer_2))
            text = sRepair.uValue.str;
        else
            text = sHUDCommandHeal.uValue.str;
        break;
    case COMMAND_ASSIGN:
        text = sHUDCommandAssign.uValue.str;
        break;
    case COMMAND_RIDE:
        text = sHUDCommandRide.uValue.str;
        break;
    case COMMAND_ENTER:
        text = sHUDCommandEnter.uValue.str;
        break;
    }
    return text;
}
}   // namespace ns_UIUtils_GetHUDTextForCommandOnTarget
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412c1230  game/interface/UIUtils.cpp:1065
namespace ns_UIUtils_CreateManagedString {
class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();
        char* GetBuffer() const { return buffer; }

    private:
        char* buffer;
    };
};

int GetUtf8SequenceLength(unsigned int codePoint);

namespace Scaleform {
namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char** text);
void EncodeChar(char* buffer, __int64* offset, unsigned int codePoint);

inline unsigned long DecodeNextChar(const char** text)
{
    unsigned long codePoint = DecodeNextChar_Advance0(text);
    if (!codePoint)
        --*text;
    return codePoint;
}

inline unsigned long DecodeStringChar(const char*& cursor, int& firstByte)
{
    firstByte = cursor ? *cursor : 0;
    return DecodeNextChar(&cursor);
}
}

namespace GFx {
class Value;
class Movie {
public:
    void CreateString(Value* value, const char* text);
};
}
}

namespace UIUtils {
// src: PC_PDB_2019 0x1412c1230
void CreateManagedString(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value* apDestVal, const char* text)
{
    const size_t length = std::strlen(text);
    bool valid = true;
    const char* cursor = text;
    int encodedLength = 0;
    if (cursor) {
        int firstByte;
        unsigned long codePoint = Scaleform::UTF8Util::DecodeStringChar(cursor, firstByte);
        if (!codePoint && firstByte)
            goto transcode;
        while (valid && codePoint) {
            if (codePoint == 0xfffd)
                valid = false;
            codePoint = Scaleform::UTF8Util::DecodeStringChar(cursor, firstByte);
            if (!codePoint && firstByte)
                goto transcode;
        }
    }
    if (valid)
        goto copyUtf8;
transcode: {
        for (unsigned int i = 0; i < length; ++i) {
            encodedLength += GetUtf8SequenceLength(text[i] & 0xff);
        }
        MemoryManager::AutoScrapBuffer UTFString(encodedLength + 1, 8);
        __int64 ioffset = 0;
        for (unsigned int i = 0; i < length; ++i)
            Scaleform::UTF8Util::EncodeChar(UTFString.GetBuffer(), &ioffset, text[i] & 0xff);
        UTFString.GetBuffer()[encodedLength] = '\0';
        arMovie.CreateString(apDestVal, UTFString.GetBuffer());
    }
    return;

copyUtf8:
    arMovie.CreateString(apDestVal, text);
}
}
}   // namespace ns_UIUtils_CreateManagedString

// @f4 0x1412c13d0  game/interface/UIUtils.cpp:100
namespace ns_UIUtils_SetText {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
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
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetElement(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetElement(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

namespace UIUtils {
// UIUtils::SetText  // src: modding community (Buffout 4 PDB)
void SetText(Scaleform::GFx::Value& object, const char* text, bool html, bool updateSize);

// Sets the text of a text field of a movie.
void SetText(Scaleform::GFx::Value& arTextField, const char* apText, bool abHTML, bool abCapitalize)
{
    Scaleform::GFx::Value args[3] = { apText, abHTML, abCapitalize };
    arTextField.Invoke("SetText", 0, args, 3);
}
}
}   // namespace ns_UIUtils_SetText

// @f4 0x1412c1e00  game/interface/UIUtils.cpp:192
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_HasNullMods {
// src: PC_PDB_2019 0x1412c1e00
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BGSKeyword;
class BGSLocation;


template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    ~BSScrapArray()
    {
        T* pData = static_cast<T*>(this->data);
        if (pData) {
            uint32_t n = this->size;
            for (uint32_t i = 0; i < n; ++i) pData[i].~T();
            this->Deallocate();
            this->size = 0;
        }
    }
    template <class U> void push_back(const U& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t uiIndex = this->AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF) new (&static_cast<T*>(this->data)[uiIndex]) T(item);
    }
};

class BGSKeyword
{
public:
    enum KeywordType {};
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType eType, unsigned short usIndex);
};

class BGSLocation
{
public:
    BGSLocation* FindLocationWithKeyword(const BGSKeyword* apKeyword);
};

template <int N> class BGSTypedKeywordValue { public: unsigned short usIndex; };
template <int N> class BGSTypedKeywordValueArray { public: BGSTypedKeywordValue<N>* pArray; uint32_t uiSize; };
class BGSAttachParentArray : public BaseFormComponent, public BGSTypedKeywordValueArray<2> {};

class BGSInventoryItem
{
public:
    class Stack;
    TESBoundObject* pObject;
    Stack* pStackData;
};

namespace Workshop {
    TESObjectREFR* GetWorkshop(TESObjectREFR& arRef);
    void GetWorkshopContainer(TESObjectREFR& arWorkshop, NiPointer<TESObjectREFR>& arContainer);
    void AddOtherContainers(BSScrapArray<NiPointer<TESObjectREFR> >& arContainers, const BGSLocation* apLocation, bool abFlag);
}
namespace UIUtils {
    bool ShouldShowModSlot(const BGSKeyword* apKeyword, const BGSInventoryItem* apItem, const BGSInventoryItem::Stack* apStack, const BSScrapArray<NiPointer<TESObjectREFR> >& arContainers);
}

TESObjectREFR* TESObjectREFR_GetLinkedRef(TESObjectREFR* apRef, BGSKeyword* apKeyword);   // TESObjectREFR::GetLinkedRef
BGSLocation* TESObjectREFR_GetCurrentLocation(const TESObjectREFR* apRef);   // TESObjectREFR::GetCurrentLocation

extern BGSKeyword* LinkedWorkbenchContainer_DO_pForm;
extern BGSKeyword* Workshop_WorkshopLocationLinkKeyword_pForm;

struct ShowSlotFunctor
{
    ShowSlotFunctor(const BGSInventoryItem& arItem, const BSScrapArray<NiPointer<TESObjectREFR> >& arContainers, bool& arShow) : rItem(arItem), rContainers(arContainers), rShow(arShow) {}
    bool operator()(BGSKeyword* apKeyword)
    {
        rShow = UIUtils::ShouldShowModSlot(apKeyword, &rItem, rItem.pStackData, rContainers);
        return !rShow;
    }
    const BGSInventoryItem& rItem;
    const BSScrapArray<NiPointer<TESObjectREFR> >& rContainers;
    bool& rShow;
};

bool HasNullMods(TESObjectREFR* apWorkbenchRef, TESObjectREFR* apInventoryRef, const BGSInventoryItem& arItem, BGSAttachParentArray* apArray)
{
    bool shouldShowASlot = false;
    BSScrapArray<NiPointer<TESObjectREFR> > looseModContainersA;
    ShowSlotFunctor kFunctor(arItem, looseModContainersA, shouldShowASlot);
    TESObjectREFR* pWorkshop = apWorkbenchRef ? Workshop::GetWorkshop(*apWorkbenchRef) : 0;
    TESObjectREFR* pLinked = 0;
    looseModContainersA.push_back(apInventoryRef);
    if (apWorkbenchRef) {
        looseModContainersA.push_back(apWorkbenchRef);
        pLinked = LinkedWorkbenchContainer_DO_pForm ? TESObjectREFR_GetLinkedRef(apWorkbenchRef, LinkedWorkbenchContainer_DO_pForm) : 0;
        if (pLinked) looseModContainersA.push_back(pLinked);
    }
    if (!pWorkshop && pLinked) pWorkshop = Workshop::GetWorkshop(*pLinked);
    if (pWorkshop) {
        NiPointer<TESObjectREFR> spcont;
        Workshop::GetWorkshopContainer(*pWorkshop, spcont);
        if (spcont) looseModContainersA.push_back(spcont);
        const BGSLocation* pLocation = (pWorkshop && TESObjectREFR_GetCurrentLocation(pWorkshop)) ? TESObjectREFR_GetCurrentLocation(pWorkshop)->FindLocationWithKeyword(Workshop_WorkshopLocationLinkKeyword_pForm) : 0;
        Workshop::AddOtherContainers(looseModContainersA, pLocation, false);
    }
    if (apArray) {
        for (uint32_t i = 0; i < apArray->uiSize; ++i) {
            if (!kFunctor(BGSKeyword::GetTypedKeywordByIndex((BGSKeyword::KeywordType)2, apArray->pArray[i].usIndex))) break;
        }
    }
    return shouldShowASlot;
}
}   // namespace ns_HasNullMods
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412c2580  game/interface/UIUtils.cpp:403
namespace ns_UIUtils_lambda_c394edef_operator_call {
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

// src: PC_PDB_2019 (TESObjectREFR::pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    char cTESForm[0xf8];
    BGSInventoryList* pInventoryList;
};


TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* apRef);   // TESObjectREFR::HasContainer

// The inner lambda in UIUtils.cpp that checks one inventory item: what it captures, in order.
class lambda_e897b7032234fdf5e4fb1febde4e09fb
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const { return UIUtils_lambda_e897b703_operator_call(arItem); }
    BSContainer::ForEachResult UIUtils_lambda_e897b703_operator_call(const BGSInventoryItem& arItem) const;   // operator(), out of line

    const TESForm*& rpForm;
    bool& rbFound;
    unsigned int& ruiCount;
};

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    lambda_e897b7032234fdf5e4fb1febde4e09fb& rFunctor;
};

void TESContainer_ForEachContainerObject_lambda_30b8e011(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// The lambda in UIUtils.cpp that searches one container reference: what it captures, in order.
class lambda_c394edef636492ad4e134fcda96816b5
{
public:
    BSContainer::ForEachResult operator()(const NiPointer<TESObjectREFR>& arspContainerRef) const;

    const TESForm*& rpForm;
    bool& rbFound;
    unsigned int& ruiCount;
};

// src: PC_PDB_2019 0x1412c2580
BSContainer::ForEachResult lambda_c394edef636492ad4e134fcda96816b5::operator()(const NiPointer<TESObjectREFR>& arspContainerRef) const
{
    if (arspContainerRef)
    {
        TESObjectREFR* pRef = arspContainerRef;
        lambda_e897b7032234fdf5e4fb1febde4e09fb func = { rpForm, rbFound, ruiCount };
        BGSInventoryList* pList = pRef->pInventoryList;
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
            TESContainer* pContainer = TESObjectREFR_HasContainer(pRef);
            if (pContainer)
            {
                ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), func };
                TESContainer_ForEachContainerObject_lambda_30b8e011(pContainer, kVisitor);
            }
        }
    }
    return rbFound ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace ns_UIUtils_lambda_c394edef_operator_call

// @f4 0x1412c39b0  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_d5ef2ffd {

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
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d5ef2ffd(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_b99633af(Manager* manager, Pair* pair);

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
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d5ef2ffd(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_b99633af(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_d5ef2ffd

// @f4 0x1412c3a40  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_94c0b251 {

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
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_94c0b251(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_486639bd(Manager* manager, Pair* pair);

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
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_94c0b251(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_486639bd(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_94c0b251

// @f4 0x1412c4ab0  game/interface/UIUtils.cpp:366
namespace ns_RobotSelectionCallback_BuildBotList {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_HeapFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};


// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The engine's heap string.  src: PC_PDB_2019 BSStringT<char,-1,DynamicMemoryManagementPol>
class Unknown_String {
public:
    explicit Unknown_String(const char* apString) : pString(nullptr), sLen(0), sMaxLen(0) { BSStringT_char_1_DynamicMemoryManagementPol_Set(apString, 0); }

    // BSStringT<char,-1,DynamicMemoryManagementPol>::Set.  src: f4decomp_symbols.json 0x140044040
    bool BSStringT_char_1_DynamicMemoryManagementPol_Set(const char* apString, size_t auiLength);

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// The button texts: a BSScrapArray<BSStringT<char,-1,DynamicMemoryManagementPol>>.
class Unknown_StringArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSScrapArrayAllocator>::Add<const char*>.
    // src: f4decomp_symbols.json 0x140b74ec0
    uint32_t BSTArray_Add_MainMenu_ModManager(const char* apString);

    void AddText(const char* apString)
    {
        Unknown_ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(Unknown_String));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_String* slot = static_cast<Unknown_String*>(pBuffer) + index;
            if (slot) {
                new (slot) Unknown_String(apString);
            }
        }
    }
};

// The handle-counted part of a reference: the count is the low ten bits.  src: PC_PDB_2019 BSHandleRefObject
class NiRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t m_uiRefCount;
};

// The keyword interface of a reference.  src: PC_PDB_2019 IKeywordFormBase
class Unknown_KeywordForm {
public:
    virtual void Unk00();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData);
};


// src: PC_PDB_2019 TESObjectREFR, Actor (the members this function reads)
class Actor {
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
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk190();
    virtual void Unk198();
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
    virtual void Unk260();
    virtual void Unk268();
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
    virtual void Unk380();
    virtual void Unk388();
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
    virtual void Unk458();
    virtual void Unk460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Unk508();
    virtual void Unk510();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Unk598();
    virtual void Unk5a0();
    virtual void Unk5a8();
    virtual void Unk5b0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDead(bool abArg);

    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject handleObject;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
};

// The reference: the form part, then its keyword interface at 0x50.
class TESObjectREFR : public Actor, public Unknown_KeywordForm {
public:
    const char* GetDisplayFullName();

    bool HasKeywordWithInstance(const BGSKeyword* apKeyword)
    {
        const TBO_InstanceData* pData = extraList->GetInstanceData();
        return HasKeyword(apKeyword, pData);
    }

    uint64_t unk058;
    uint64_t unk060;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t pParentCell;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t data_pObjectReference;
    uint64_t unk0e8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    ExtraDataList* extraList;
};

namespace ActorUtils {
// src: f4decomp_symbols.json
bool IsRobot(const TESObjectREFR& arRef);
}

// NiPointer<Actor>.
class Unknown_ActorPtr {
public:
    Unknown_ActorPtr() : m_pObject(nullptr) {}
    Unknown_ActorPtr(const Unknown_ActorPtr& arPtr) : m_pObject(arPtr.m_pObject)
    {
        TESObjectREFR* pObject = arPtr.m_pObject;
        if (pObject) {
            pObject->handleObject.IncRefCount();
        }
        m_pObject = pObject;
    }
    ~Unknown_ActorPtr()
    {
        if (m_pObject) {
            m_pObject->handleObject.DecRefCount();
        }
    }

    Unknown_ActorPtr& operator=(const Unknown_ActorPtr& arPtr)
    {
        if (m_pObject != arPtr.m_pObject) {
            TESObjectREFR* pOld = m_pObject;
            if (arPtr.m_pObject) {
                arPtr.m_pObject->handleObject.IncRefCount();
            }
            m_pObject = arPtr.m_pObject;
            if (pOld) {
                pOld->handleObject.DecRefCount();
            }
        }
        return *this;
    }

    TESObjectREFR* operator->() const { return m_pObject; }

    TESObjectREFR* m_pObject;
};

// BSPointerHandle<Actor>.
struct Unknown_Handle {
    uint32_t iHandle;
};

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer.  src: f4decomp_symbols.json 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const Unknown_Handle& arHandle, Unknown_ActorPtr& arPtr);

// The actor a handle refers to, if any.
inline Unknown_ActorPtr Unknown_GetActor(const Unknown_Handle& arHandle)
{
    Unknown_ActorPtr spActor;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(arHandle, spActor);
    return spActor;
}

// The game's process lists; the high actors' handles lie at 0x40.  src: PC_PDB_2019 (ProcessLists)
struct Unknown_ProcessLists {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Unknown_Handle* highActorHandles;
    uint32_t highActorCapacity;
    uint32_t highActorPad;
    uint32_t highActorCount;
};

extern Unknown_ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// The keyword the bots to list must have.
extern BGSKeyword* ModdableBotKeyword_pForm;

// The base bot and cancel button texts.  src: f4decomp_symbols.json
extern SettingT<GameSettingCollection> sBaseBot;
extern SettingT<GameSettingCollection> sCancel;

// A BSTArray<NiPointer<Actor>>.
class Unknown_BotArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown_ActorPtr& arBot)
    {
        Unknown_HeapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_ActorPtr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_ActorPtr* slot = static_cast<Unknown_ActorPtr*>(data) + index;
            if (slot) {
                new (slot) Unknown_ActorPtr(arBot);
            }
        }
    }
};

namespace {
// src: PC_PDB_2019 `anonymous namespace'::RobotSelectionCallback
class RobotSelectionCallback {
public:
    virtual ~RobotSelectionCallback();

    void BuildBotList(Unknown_StringArray& ButtonA);

    uint64_t unk08;
    Unknown_BotArray Bots;
};
}

// Lists the robots among the high actors that carry the keyword, with a button for each, then the base bot and
// cancel buttons.
// src: PC_PDB_2019 0x1412c4ab0
void RobotSelectionCallback::BuildBotList(Unknown_StringArray& ButtonA)
{
    BGSKeyword* pKeyword = ModdableBotKeyword_pForm;
    Unknown_ActorPtr spActor;
    for (uint32_t i = 0; i < BSTSingletonSDMBase_pinstanceS_ProcessLists->highActorCount; ++i) {
        spActor = Unknown_GetActor(BSTSingletonSDMBase_pinstanceS_ProcessLists->highActorHandles[i]);
        if (spActor.m_pObject && !spActor->IsDead(false) && ActorUtils::IsRobot(*spActor.m_pObject) && pKeyword
            && spActor->HasKeywordWithInstance(pKeyword)) {
            Bots.Add(spActor);
            ButtonA.BSTArray_Add_MainMenu_ModManager(spActor->GetDisplayFullName());
        }
    }
    ButtonA.AddText(sBaseBot.uValue.str);
    ButtonA.AddText(sCancel.uValue.str);
}

}   // namespace ns_RobotSelectionCallback_BuildBotList
