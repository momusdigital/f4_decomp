// Functions of game/interface/InventoryUserUIInterface in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>
#include <float.h>
#include "shared/DynamicMemoryManagementPol.h"
#include "Actor.h"
#include "types/BSFixedStringCS.h"

// @f4 0x140aed830  game/interface/InventoryUserUIInterface.cpp:701
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_InventoryUserUIUtils_PopulateItemCardInfo_Helper {
// Q14: opts in to the shared header's inline DecRef (kit 2026-12-15.2), which gives the lock dec forms of the listing
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS


namespace Scaleform {
class RefCountVImpl {
public:
    void AddRef();
};
template<class T> class Ptr {
public:
    explicit Ptr(T* object) { if (object) object->AddRef(); value = object; }
    ~Ptr() { if (value) value->Release(); }
    T* operator->() const { return value; }
    T* value;
};

namespace GFx {
class Value;
class Movie : public RefCountVImpl {
public:
    void CreateArray(Value* value);
    void Release();
};
class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void* object, const char* name, Value* result, bool displayObject) const;
        bool SetMember(void* object, const char* name, const Value& value, bool displayObject);
        bool HasMember(void* object, const char* name, bool displayObject) const;
        bool RemoveElements(void* object, unsigned index, int count);
        void ObjectAddRef(Value* value, void* object);
        void ObjectRelease(Value* value, void* object);

        void* vtable;
        Movie* movie;
    };
    ObjectInterface* objectInterface;
    enum Kind { Undefined, Boolean = 2, Int = 3, String = 6, UInt = 4, Number = 5, Display = 10, Managed = 0x40, Mask = 0x8f } type;
    union { void* object; bool boolean; const char* text; double number; uint32_t integer; } data;
    uint64_t auxiliary;
    Value() : objectInterface(0), type(Undefined) {}
    explicit Value(double number) : objectInterface(0), type(Number) { data.number = number; }
    explicit Value(uint32_t number) : objectInterface(0), type(UInt) { data.integer = number; }
    explicit Value(bool value) : objectInterface(0), type(Boolean) { data.boolean = value; }
    explicit Value(int value) : objectInterface(0), type(Int) { data.integer = value; }
    explicit Value(const char* value) : objectInterface(0), type(String) { data.text = value; }
    Value(const Value& other)
        : objectInterface(0), type(other.type), data(other.data), auxiliary(other.auxiliary) {
        if (IsManaged()) {
            objectInterface = other.objectInterface;
            objectInterface->ObjectAddRef(this, data.object);
        }
    }
    ~Value() { Release(); }
    bool IsManaged() const { return (type & Managed) != 0; }
    bool IsDisplay() const { return (type & Mask) == Display; }
    void Release();
    void Set(const char* text, const Value& input);
    bool Read(const char* name, Value& output);
    void ClearElements();
};
} }

typedef BSFixedString FixedString;
typedef Scaleform::GFx::Value MovieValue;
using Scaleform::GFx::Movie;

static_assert(sizeof(MovieValue) == 32, "GFx value layout");
extern const char str_ItemCardInfoList[]; // ItemCardInfoList
extern const char str_showAsDescription[]; // showAsDescription
extern const char str_u_u[]; // %u/%u
extern const char str_components[]; // components
extern const char str_precision[]; // precision
extern const char str_empty_19[]; // -
extern const char str_u[]; // %u
extern const char str_empty[]; // empty string

inline void Scaleform::GFx::Value::Release() {
    if (IsManaged()) {
        objectInterface->ObjectRelease(this, data.object);
        objectInterface = 0;
    }
    type = Undefined;
}
inline void Scaleform::GFx::Value::Set(const char* text, const MovieValue& input) {
    objectInterface->SetMember(data.object, text, input, IsDisplay());
}
inline bool Scaleform::GFx::Value::Read(const char* name, MovieValue& output) {
    return objectInterface->GetMember(data.object, name, &output, IsDisplay());
}
inline void Scaleform::GFx::Value::ClearElements() { objectInterface->RemoveElements(data.object, 0, -1); }

#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// Q14: offset access for fields the shared headers do not declare yet (keyword lists, effect lists, weapon flags); to be replaced by header fields
template<class T, class O>
inline T& Field(O* object, size_t offset) {
    return *reinterpret_cast<T*>(reinterpret_cast<char*>(object)+offset);
}


class TESEnchantableForm { public: virtual ~TESEnchantableForm(); void* enchantment; };
// Q14: stand-in instance data; slots +0x08..+0x30 are placeholders up to the enchantment list getter at +0x38
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
    virtual void GetKeywordData();
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual void GetBlockBashData();
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual void* GetEnchantmentsStandIn();   // +0x38
};
typedef TBO_InstanceData InstanceData;

struct Instance {
    TESForm* form;
    InstanceData* data;
};
inline void Drop(Instance& instance) {
    TBO_InstanceData* data = instance.data;
    if (data && data->DecRef() == 0)
        delete data;
}

class BGSObjectInstance : public Instance {
public:
    BGSObjectInstance(TESForm* form, TBO_InstanceData* data);
    ~BGSObjectInstance() { Drop(*this); }
};

class BGSInventoryItem {
public:
    TESForm* form;
    class Stack {
    public:
        void* vtable;
        uint64_t state;
        Stack* next;
        void* extra;
    };
    Stack* stack;

    TBO_InstanceData* GetInstanceData(unsigned stackID) const;
    const Stack* GetStackAt(unsigned stackID) const;
    int GetInventoryValue(unsigned stackID, bool inspectOwnership) const;
};
typedef BGSInventoryItem::Stack Stack;
static_assert(sizeof(BGSInventoryItem) == 16, "Inventory item layout");

template<class T, class U>
struct BSTTuple {
    T item;
    U index;
};

typedef BSTTuple<const BGSInventoryItem*, unsigned> ComparedItem;
typedef BSTTuple<unsigned, float> Stat;
struct Component { TESForm* form; unsigned count; };
struct Effect { float magnitude; uint32_t area,duration; void* setting; };
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
    // Q14: reverse bounds of the stand-in array (last element, one before the first)
    T* rbegin() const { return !this->size ? 0 : static_cast<T*>(this->data) + (this->size - 1); }
    T* rend() const { return !this->size ? 0 : static_cast<T*>(this->data) - 1; }
    // Q14: stand-in iterator (a plain aggregate around the element pointer) for range-for loops
    struct iterator {
        iterator(T* p) : ptr(p) {}
        T* ptr;
        bool operator==(const iterator& rhs) const { return ptr == rhs.ptr; }
        bool operator!=(const iterator& rhs) const { return !(*this == rhs); }
        T& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
    };
    iterator begin() const { return iterator(!this->size ? 0 : static_cast<T*>(this->data)); }
    iterator end() const { return iterator(!this->size ? 0 : static_cast<T*>(this->data) + this->size); }
    T* QBegin() const { return !this->size ? 0 : static_cast<T*>(this->data); } // Q14: element pointer for the in-place walks
    T* QEnd() const { return !this->size ? 0 : static_cast<T*>(this->data) + this->size; }
};

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

// src: PC_PDB_2019 (BSStringT layout: pString, sLen, sMaxLen)
template<class Char, int Length, class Policy> class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() {
        Char* text = pString; // Q14: buffer read once for its release
        if (text)
            MemoryManager::Instance().Deallocate(text, false);
    }
    Char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
template<> BSTArray<BSString, BSScrapArrayAllocator>::~BSTArray();

static_assert(sizeof(BSScrapArray<ComparedItem>) == 32, "Comparison array layout");
static_assert(sizeof(Stat) == 8, "Damage and resistance entry layout");

// Q14: stand-in for the player actor; slots after TESForm's are placeholders up to the weight adjustment at +0x3c8
struct Actor : public TESForm {
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vfunc_260();
    virtual void vfunc_268();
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
    virtual void vfunc_380();
    virtual void vfunc_388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESForm* apObject, const Stack* apStack, float afWeight, void* apUnused);   // +0x3c8
};
// Q14: stand-in for the bound object's own virtual slots after TESForm's (+0x258 magic item, +0x2b8 default instance data)
class TESBoundObject : public TESForm {
public:
    virtual void IsBoundAnimObject();
    virtual void* GetMagicItemStandIn();   // +0x258
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void vfunc_270();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void vfunc_290();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual TBO_InstanceData* GetDefaultInstanceDataStandIn();   // +0x2b8
};
struct CompareLambda { const BGSInventoryItem*& target; unsigned& index; CompareLambda(const BGSInventoryItem*& t, unsigned& i) : target(t), index(i) {} };
struct CachedInstance { Instance value; bool ready; CompareLambda func; CachedInstance(const CompareLambda& f) : ready(false), func(f) {} };
struct EffectContext { bool* skill; Movie** movie; MovieValue* row; TESForm** source; MovieValue* array; };
struct ComponentContext { Movie** movie; MovieValue* array; };
struct RowContext { MovieValue* value; MovieValue* array; MovieValue* row; };

float TESWeightForm_GetFormWeight(TESForm*,InstanceData*);
void IUUIIUtils_AddItemCardInfoEntry(MovieValue*,MovieValue*,FixedString*,MovieValue*,float,float,float);
int InventoryUserUIInterface_lambda_594ce6ab_operator_call(EffectContext*,Effect*);
int InventoryUserUIInterface_lambda_ca715b8d_operator_call(ComponentContext*,TESForm*,unsigned);
int InventoryUserUIInterface_lambda_8372f29c_operator_call(RowContext*,TESForm*,unsigned);
int InventoryUserUIInterface_lambda_f530f1fc_operator_call(RowContext*,Effect*);
void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_e5574e48(void*,RowContext*);
const char* ActorValueInfo_QAbbreviation(void*);
float EffectItem_GetMagnitude(Effect*);
const char* BSFixedString_QString(FixedString*);
FixedString* BSFixedStringCS_ctor_char(FixedString*, const char*);
void BSFixedStringCS_dtor(FixedString*);
TESForm* PowerArmor_GetBatteryKeyword();
TESForm* PowerArmor_GetArmorKeyword();
FixedString* BSFixedStringCS_QEmptyString();
float ExtraDataList_GetHealthPerc(void*);
int FormatTextBuffer(char*,size_t,const char*,...);
extern float PowerArmor_fNewBatteryCapacity_uValue_str;
extern unsigned uAmmoWeightPrecision_uValue_str;
extern Actor* pPlayer_2;
extern TESForm* ObjectTypeSyringerAmmo_DO_pForm;
extern FixedString PipboyInventoryData_DamageTypeKeySC,PipboyInventoryData_ItemCardWeightKeySC,PipboyInventoryData_ItemCardValueKeySC,PipboyInventoryData_ItemCardAccuracyKeySC,PipboyInventoryData_ItemCardRangeKeySC,PipboyInventoryData_ItemCardAttackSpeedKeySC,PipboyInventoryData_ItemCardRoFKeySC,PipboyInventoryData_ItemCardDamageKeySC,PipboyInventoryData_ItemCardHealthKeySC,PipboyInventoryData_ItemCardDefenseRatingKeySC,PipboyInventoryData_ItemCardChargeKeySC;
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
void* ExtraDataList_GetLegendaryMod(void*);
void TESDescription_GetDescription(void*,BSString*,unsigned);
void* ExtraDataList_GetInstanceData(void*);
void* ExtraDataList_GetEnchantment(void*);
float ExtraDataList_GetHealth(void*,TESForm*);
unsigned TESHealthForm_GetFormHealth(TESForm*,void*);
bool PowerArmor_QActorInPowerArmor(Actor*);
void* InterfaceStrings_QPowerArmorModMenu();
bool UI_GetMenuOpen_BSFixedString(void*,void*);
inline bool IsPowerArmorModMenuOpen() { void* ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer; return UI_GetMenuOpen_BSFixedString(ui, InterfaceStrings_QPowerArmorModMenu()); }
void PipboyInventoryUtils_FillResistTypeInfo(const BGSInventoryItem*, const Stack*, BSScrapArray<Stat>*, float);
extern const float real_3f800000; // 1.0
extern const float real_7f7fffff; // maximum finite float
extern const float real_3f000000; // 0.5
void PipboyInventoryUtils_FillDamageTypeInfo(const BGSInventoryItem*, const Stack*, BSScrapArray<Stat>*);
bool PipboyInventoryUtils_DoSlotsOverlap(TESForm*,TESForm*);
bool TESAmmo_GetReloadsWithAmmoRef(void*);
unsigned TESObjectREFR_GetInventoryObjectCount(Actor*,void*);
Instance* BSTCachedCalculation_lambda_6e506556_operator_call(CachedInstance*);
int TESObjectWEAP_GetMeleeAttackSpeed(TESForm*);
const char* TESObjectWEAP_GetMeleeAttackSpeedLabel(int);
float CombatFormulas_GetWeaponDisplayRateOfFire(TESForm*,InstanceData*);
float CombatFormulas_GetWeaponDisplayRange(Instance*);
float CombatFormulas_GetWeaponDisplayAccuracy(Instance*,unsigned);
namespace detail {template<class C, bool CaseSensitive> class BSFixedString { public: const char* text; };}
const char* GetTextAfterLocalizationId(const detail::BSFixedString<char,true>&);

struct MagicItem {
    virtual ~MagicItem();
    virtual bool Has(TESForm*,void*);
};
inline InstanceData* DefaultData(TESForm* form) {
    return static_cast<TESBoundObject*>(form)->GetDefaultInstanceDataStandIn();
}
inline void Number(MovieValue& value,double number) {
    value.Release(); value.type=MovieValue::Number; value.data.number=number;
}
inline void Text(MovieValue& value,const char* text) {
    value.Release(); value.type=MovieValue::String; value.data.text=text;
}
// Q14: type-erased iterator holder used by the engine's C++03 FOREACH loops
struct auto_any_base { operator bool() const { return false; } };
template <typename T> struct auto_any : auto_any_base {
    auto_any(const T& t) : item(t) {}
    mutable T item;
};
template <typename T> inline auto_any<T> contain(const T& t) { return t; }
template <typename T> inline T& auto_any_cast(const auto_any_base& a) {
    return static_cast<const auto_any<T>&>(a).item;
}

namespace InventoryUserUIUtils {
// src: PC_PDB_2019 0x140aed830
void PopulateItemCardInfo_Helper(Scaleform::GFx::Value& arMenuObj, const BGSInventoryItem& arItem,
                                 unsigned aItemStackID, BSScrapArray<ComparedItem>& aComparisonItems,
                                 bool aForceArmorCompare) {
    Scaleform::Ptr<Movie> pmovie(arMenuObj.objectInterface->movie);
    MovieValue itemCardArray(arMenuObj);
    bool hasComparison=aComparisonItems.size!=0;
    TESForm* form=arItem.form;
    MovieValue newEntryParam;
    MovieValue entryVal;
    BGSObjectInstance itemInstance(form, arItem.GetInstanceData(aItemStackID));
    if ((itemCardArray.type & MovieValue::Mask)!=9) arMenuObj.Read(str_ItemCardInfoList,itemCardArray);
    if ((itemCardArray.type & MovieValue::Mask)==9) itemCardArray.ClearElements();
    else pmovie->CreateArray(&itemCardArray);
    if (form) {
        const float notCompared = real_7f7fffff;
        const float unitScale = real_3f800000;
        switch (form->cFormType) {
        case 0x1d: {
            BSScrapArray<Stat> itemResistInfo;
            const Stack* stack=arItem.GetStackAt(aItemStackID);
            PipboyInventoryUtils_FillResistTypeInfo(&arItem, stack, &itemResistInfo, unitScale);
            bool powered=Field<MagicItem>(form,0x210).Has(PowerArmor_GetArmorKeyword(),0);
            bool wearing=PowerArmor_QActorInPowerArmor(pPlayer_2) || IsPowerArmorModMenuOpen();
            bool ignoreComparison=powered!=wearing;
            BSScrapArray<Stat> previous;
            if (const auto_any_base& cur = contain(aComparisonItems.begin())) {} else
            if (const auto_any_base& end = contain(aComparisonItems.end())) {} else
            for (; auto_any_cast<BSScrapArray<ComparedItem>::iterator>(cur) != auto_any_cast<BSScrapArray<ComparedItem>::iterator>(end); ++auto_any_cast<BSScrapArray<ComparedItem>::iterator>(cur))
                if (bool once = false) {} else
                for (const ComparedItem& selection = *auto_any_cast<BSScrapArray<ComparedItem>::iterator>(cur); !once; once = true) {
                const BGSInventoryItem* current=selection.item;
                unsigned selected=selection.index;
                if (PipboyInventoryUtils_DoSlotsOverlap(form,current->form))
                    PipboyInventoryUtils_FillResistTypeInfo(current, current->GetStackAt(selected), &previous, unitScale);
            }
            if (const auto_any_base& cur = contain(itemResistInfo.begin())) {} else
            if (const auto_any_base& end = contain(itemResistInfo.end())) {} else
            for (; auto_any_cast<BSScrapArray<Stat>::iterator>(cur) != auto_any_cast<BSScrapArray<Stat>::iterator>(end); ++auto_any_cast<BSScrapArray<Stat>::iterator>(cur))
                if (bool once = false) {} else
                for (const Stat& entry = *auto_any_cast<BSScrapArray<Stat>::iterator>(cur); !once; once = true) {
                float delta=entry.index;
                unsigned kind=entry.item;
                if (const auto_any_base& cur = contain(previous.begin())) {} else
                if (const auto_any_base& end = contain(previous.end())) {} else
                for (; auto_any_cast<BSScrapArray<Stat>::iterator>(cur) != auto_any_cast<BSScrapArray<Stat>::iterator>(end); ++auto_any_cast<BSScrapArray<Stat>::iterator>(cur))
                    if (bool once = false) {} else
                    for (const Stat& old = *auto_any_cast<BSScrapArray<Stat>::iterator>(cur); !once; once = true)
                    if (old.item==kind) delta-=old.index;
                if (ignoreComparison) delta=0;
                Number(entryVal,entry.index);
                IUUIIUtils_AddItemCardInfoEntry(&itemCardArray,&newEntryParam,&PipboyInventoryData_ItemCardDefenseRatingKeySC,&entryVal,delta,notCompared,notCompared);
                newEntryParam.Set(BSFixedString_QString(&PipboyInventoryData_DamageTypeKeySC), MovieValue(kind));
            }
            const Stack* selected=arItem.GetStackAt(aItemStackID);
            if (Field<MagicItem>(form,0x210).Has(PowerArmor_GetArmorKeyword(),0) && selected) {
                float health=ExtraDataList_GetHealth(selected->extra,form);
                if (health>=0) {
                    unsigned maximum=TESHealthForm_GetFormHealth(form,ExtraDataList_GetInstanceData(selected->extra));
                    char text[260]="\0";
                    FormatTextBuffer(text,sizeof(text),str_u_u,static_cast<unsigned>(health),maximum);
                    Text(entryVal,text);
                    IUUIIUtils_AddItemCardInfoEntry(&itemCardArray,&newEntryParam,&PipboyInventoryData_ItemCardHealthKeySC,&entryVal,0,notCompared,notCompared);
                }
            }
            void* data=selected ? ExtraDataList_GetInstanceData(selected->extra) : 0;
            if (!data) data=DefaultData(form);
            if (data) {
                RowContext effectItemLambda={&entryVal,&itemCardArray,&newEntryParam};
                BSTArray<Component>* modifiers=Field<BSTArray<Component>*>(data,0x38);
                if (modifiers)
                    for (auto it=modifiers->QBegin(),end=modifiers->QEnd();it!=end;it++)
                        if (!InventoryUserUIInterface_lambda_8372f29c_operator_call(&effectItemLambda,it->form,it->count)) break;
            }
            void* extra=selected ? selected->extra : 0;
            RowContext enchantVisit={&entryVal,&itemCardArray,&newEntryParam};
            void* current=itemInstance.data; // Q14: read before the cast
            TESEnchantableForm* ench=dynamic_cast<TESEnchantableForm*>(itemInstance.form);
            if (ench) {
                if (!current && extra) current=ExtraDataList_GetInstanceData(extra);
                if (current) {
                    void* set=static_cast<TBO_InstanceData*>(current)->GetEnchantmentsStandIn();
                    if (set) BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_e5574e48(set,&enchantVisit);
                }
                void* enchantment=ench->enchantment;
                if (!enchantment && extra) enchantment=ExtraDataList_GetEnchantment(extra);
                if (enchantment) {
                    RowContext effectItemLambda={&entryVal,&itemCardArray,&newEntryParam};
                    BSTArray<Effect*>& effects=Field<BSTArray<Effect*> >(enchantment,0x98);
                    for (auto it=effects.QBegin(),end=effects.QEnd();it!=end;it++)
                        if (InventoryUserUIInterface_lambda_f530f1fc_operator_call(&effectItemLambda,*it)!=1) break;
                }
            }
            {
                void* palchItem=ExtraDataList_GetLegendaryMod(stack->extra);
                if (palchItem) {
                    BSString legendaryDesc;
                    TESDescription_GetDescription(&Field<char>(palchItem,0x30),&legendaryDesc,0);
                    FixedString pabbrev;
                    IUUIIUtils_AddItemCardInfoEntry(&itemCardArray,&newEntryParam,BSFixedStringCS_ctor_char(&pabbrev,legendaryDesc.pString ? legendaryDesc.pString : str_empty),&entryVal,0,notCompared,notCompared);
                    BSFixedStringCS_dtor(&pabbrev);
                    newEntryParam.Set(str_showAsDescription, MovieValue(true));
                }
            }
            break;
        }
        case 0x23: {
            MovieValue componentArray;
            if (arMenuObj.Read(str_components,componentArray)) componentArray.ClearElements();
            else pmovie->CreateArray(&componentArray);
            BSTArray<Component>* list=Field<BSTArray<Component>*>(form,0x158);
            ComponentContext effectItemLambda={&pmovie.value,&componentArray};
            if (list)
                for (auto it=list->QBegin(),end=list->QEnd();it!=end;it++)
                    if (!InventoryUserUIInterface_lambda_ca715b8d_operator_call(&effectItemLambda,it->form,it->count)) break;
            if (arMenuObj.objectInterface->HasMember(arMenuObj.data.object,str_components,arMenuObj.IsDisplay()))
                arMenuObj.Set(str_components,componentArray);
            else {
                IUUIIUtils_AddItemCardInfoEntry(&itemCardArray,&newEntryParam,BSFixedStringCS_QEmptyString(),&entryVal,0,notCompared,notCompared);
                newEntryParam.Set(str_components,componentArray);
            }
            break;
        }
        case 0x2b: {
            BGSObjectInstance weapInstance(itemInstance.form, itemInstance.data);
            InstanceData* weaponData=weapInstance.data ? weapInstance.data : (weapInstance.form ? DefaultData(weapInstance.form) : 0);
            void* ammo=weaponData ? Field<void*>(weaponData,0x68) : Field<void*>(form,0x200);
            const BGSInventoryItem* other=0;
            unsigned otherIndex=0;
            bool thrown=static_cast<uint8_t>(Field<uint8_t>(form,0x2cf)-10)<=1;
            if (const auto_any_base& cur = contain(aComparisonItems.begin())) {} else
            if (const auto_any_base& end = contain(aComparisonItems.end())) {} else
            for (; auto_any_cast<BSScrapArray<ComparedItem>::iterator>(cur) != auto_any_cast<BSScrapArray<ComparedItem>::iterator>(end); ++auto_any_cast<BSScrapArray<ComparedItem>::iterator>(cur))
                if (bool once = false) {} else
                for (const ComparedItem& selection = *auto_any_cast<BSScrapArray<ComparedItem>::iterator>(cur); !once; once = true) {
                TESForm* candidate=selection.item->form;
                if (candidate) {
                    if ((thrown && static_cast<uint8_t>(Field<uint8_t>(candidate,0x2cf)-10)<=1) ||
                        (!thrown && !(static_cast<uint8_t>(Field<uint8_t>(candidate,0x2cf)-10)<=1))) {
                    other=selection.item;
                    otherIndex=selection.index;
                    }
                }
            }
            TESForm* otherForm=other ? other->form : 0;
            CachedInstance compareWeapInstance(CompareLambda(other, otherIndex));
            InstanceData* oldData;
            if (other) {
                Instance* old=BSTCachedCalculation_lambda_6e506556_operator_call(&compareWeapInstance);
                oldData=old->data ? old->data : (old->form ? DefaultData(old->form) : 0);
            } else {
                oldData=0;
            }
            if (ammo) {
                char text[260]="\0";
                if (TESAmmo_GetReloadsWithAmmoRef(ammo) && Field<void*>(pPlayer_2,0xd80)) {
                    FormatTextBuffer(text,sizeof(text),str_empty_19);
                } else {
                    FormatTextBuffer(text,sizeof(text),str_u,TESObjectREFR_GetInventoryObjectCount(pPlayer_2,ammo));
                }
                Text(entryVal,text);
                FixedString name;
                const char* ammoName=GetTextAfterLocalizationId(Field<detail::BSFixedString<char,true> >(ammo,0x178));
                IUUIIUtils_AddItemCardInfoEntry(&itemCardArray,&newEntryParam,BSFixedStringCS_ctor_char(&name,ammoName),&entryVal,0,notCompared,notCompared);
                BSFixedStringCS_dtor(&name);
                newEntryParam.Set(BSFixedString_QString(&PipboyInventoryData_DamageTypeKeySC), MovieValue(10u));
            }
            if (static_cast<unsigned>(Field<int8_t>(form,0x2cf)+1)<=7) {
                int speed=TESObjectWEAP_GetMeleeAttackSpeed(form);
                float delta=otherForm ? static_cast<float>(speed-TESObjectWEAP_GetMeleeAttackSpeed(otherForm)) : 0;
                Text(entryVal,TESObjectWEAP_GetMeleeAttackSpeedLabel(speed));
                IUUIIUtils_AddItemCardInfoEntry(&itemCardArray,&newEntryParam,&PipboyInventoryData_ItemCardAttackSpeedKeySC,&entryVal,delta,notCompared,notCompared);
            } else {
                float rate=CombatFormulas_GetWeaponDisplayRateOfFire(form,weaponData);
                float delta=otherForm && oldData ? rate-CombatFormulas_GetWeaponDisplayRateOfFire(otherForm,oldData) : 0;
                Number(entryVal,rate);
                IUUIIUtils_AddItemCardInfoEntry(&itemCardArray,&newEntryParam,&PipboyInventoryData_ItemCardRoFKeySC,&entryVal,delta,notCompared,notCompared);
                float range=CombatFormulas_GetWeaponDisplayRange(&weapInstance);
                delta=otherForm ? range-CombatFormulas_GetWeaponDisplayRange(BSTCachedCalculation_lambda_6e506556_operator_call(&compareWeapInstance)) : 0;
                Number(entryVal,range);
                IUUIIUtils_AddItemCardInfoEntry(&itemCardArray,&newEntryParam,&PipboyInventoryData_ItemCardRangeKeySC,&entryVal,delta,notCompared,notCompared);
                float accuracy=CombatFormulas_GetWeaponDisplayAccuracy(&weapInstance,0);
                delta=otherForm ? accuracy-CombatFormulas_GetWeaponDisplayAccuracy(BSTCachedCalculation_lambda_6e506556_operator_call(&compareWeapInstance),0) : 0;
                Number(entryVal,accuracy);
                IUUIIUtils_AddItemCardInfoEntry(&itemCardArray,&newEntryParam,&PipboyInventoryData_ItemCardAccuracyKeySC,&entryVal,delta,notCompared,notCompared);
            }
            {
                BSScrapArray<Stat> itemDamageInfo;
                const Stack* stack=arItem.GetStackAt(aItemStackID);
                PipboyInventoryUtils_FillDamageTypeInfo(&arItem,stack,&itemDamageInfo);
                BSScrapArray<Stat> previous;
                if (other) PipboyInventoryUtils_FillDamageTypeInfo(other,other->GetStackAt(otherIndex),&previous);
                float total=0,oldTotal=0;
                if (const auto_any_base& cur = contain(itemDamageInfo.begin())) {} else
                if (const auto_any_base& end = contain(itemDamageInfo.end())) {} else
                for (; auto_any_cast<BSScrapArray<Stat>::iterator>(cur) != auto_any_cast<BSScrapArray<Stat>::iterator>(end); ++auto_any_cast<BSScrapArray<Stat>::iterator>(cur))
                    if (bool once = false) {} else
                    for (const Stat& entry = *auto_any_cast<BSScrapArray<Stat>::iterator>(cur); !once; once = true) total+=entry.index;
                if (const auto_any_base& cur = contain(previous.begin())) {} else
                if (const auto_any_base& end = contain(previous.end())) {} else
                for (; auto_any_cast<BSScrapArray<Stat>::iterator>(cur) != auto_any_cast<BSScrapArray<Stat>::iterator>(end); ++auto_any_cast<BSScrapArray<Stat>::iterator>(cur))
                    if (bool once = false) {} else
                    for (const Stat& entry = *auto_any_cast<BSScrapArray<Stat>::iterator>(cur); !once; once = true) oldTotal+=entry.index;
                if (const auto_any_base& cur = contain(itemDamageInfo.begin())) {} else
                if (const auto_any_base& end = contain(itemDamageInfo.end())) {} else
                for (; auto_any_cast<BSScrapArray<Stat>::iterator>(cur) != auto_any_cast<BSScrapArray<Stat>::iterator>(end); ++auto_any_cast<BSScrapArray<Stat>::iterator>(cur))
                    if (bool once = false) {} else
                    for (const Stat& entry = *auto_any_cast<BSScrapArray<Stat>::iterator>(cur); !once; once = true) {
                    unsigned kind=entry.item;
                    Number(entryVal,entry.index);
                    IUUIIUtils_AddItemCardInfoEntry(&itemCardArray,&newEntryParam,&PipboyInventoryData_ItemCardDamageKeySC,&entryVal,total-oldTotal,total,oldTotal);
                    newEntryParam.Set(BSFixedString_QString(&PipboyInventoryData_DamageTypeKeySC), MovieValue(kind));
                }
                {
                    void* palchItem=ExtraDataList_GetLegendaryMod(stack->extra);
                    if (palchItem) {
                        BSString legendaryDesc;
                        TESDescription_GetDescription(&Field<char>(palchItem,0x30),&legendaryDesc,0);
                        FixedString pabbrev;
                        IUUIIUtils_AddItemCardInfoEntry(&itemCardArray,&newEntryParam,BSFixedStringCS_ctor_char(&pabbrev,legendaryDesc.pString ? legendaryDesc.pString : str_empty),&entryVal,0,notCompared,notCompared);
                        BSFixedStringCS_dtor(&pabbrev);
                        newEntryParam.Set(str_showAsDescription, MovieValue(true));
                    }
                }
            }
            if (compareWeapInstance.ready) {Drop(compareWeapInstance.value);compareWeapInstance.ready=false;}
            break;
        }
        case 0x2c:
            if (Field<MagicItem>(form,0x138).Has(PowerArmor_GetBatteryKeyword(),0)) {
                char text[260]="\0";
                const Stack* stack=arItem.GetStackAt(aItemStackID);
                float charge;
                if (stack) {
                    charge=ExtraDataList_GetHealthPerc(stack->extra);
                    if (!(charge>=0)) charge=unitScale;
                } else {
                    charge=0;
                }
                FormatTextBuffer(text,sizeof(text),str_u_u,static_cast<unsigned>(charge*PowerArmor_fNewBatteryCapacity_uValue_str),static_cast<unsigned>(PowerArmor_fNewBatteryCapacity_uValue_str));
                Text(entryVal,text);
                IUUIIUtils_AddItemCardInfoEntry(&itemCardArray,&newEntryParam,&PipboyInventoryData_ItemCardChargeKeySC,&entryVal,0,notCompared,notCompared);
                newEntryParam.Set(BSFixedString_QString(&PipboyInventoryData_DamageTypeKeySC), MovieValue(10u));
            }
            break;
        case 0x30: {
            BSScrapArray<BSString> keywordElementsA;
            TESForm* palchItem=form;
            bool isSyringerAmmo=Field<MagicItem>(palchItem,0x80).Has(ObjectTypeSyringerAmmo_DO_pForm,0);
            EffectContext effectItemLambda={&isSyringerAmmo,&pmovie.value,&newEntryParam,&palchItem,&itemCardArray};
            BSTArray<Effect*>& list=Field<BSTArray<Effect*> >(palchItem,0x98);
            for (auto it=list.QBegin(),end=list.QEnd();it!=end;it++)
                if (InventoryUserUIInterface_lambda_594ce6ab_operator_call(&effectItemLambda,*it)!=1) break;
            break;
        }
        }
        if (form->IsWater()) { // Q14: the listing calls slot +0x188 here (the magic-item test); the shared header names that slot IsWater
            void* magic=static_cast<TESBoundObject*>(form)->GetMagicItemStandIn();
            TESForm* effects=Field<TESForm*>(magic,0x1c0);
            BSTArray<Effect*> copy;
            BSTArray<Effect*>& list=Field<BSTArray<Effect*> >(effects,0x98);
            for (auto it=list.QBegin(),end=list.QEnd();it!=end;it++) {
                Effect* entry=*it;
                unsigned pos=copy.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&copy),copy.capacity,sizeof(entry));
                if (pos!=~0u) new(static_cast<Effect**>(copy.data)+pos) Effect*(entry);
            }
            if (const auto_any_base& rcur = contain(copy.rbegin())) {} else
            for (Effect**& iter = auto_any_cast<Effect**>(rcur); iter!=copy.rend(); --iter) {
                float power=EffectItem_GetMagnitude(*iter);
                if (power<unitScale) {
                    power=unitScale;
                } else {
                    int base=static_cast<int>(power);
                    power=static_cast<float>(base+(power-static_cast<float>(base)>=0.5f));
                }
                Number(entryVal,power);
                char pabbrev[260]="\0";
                void* actorValue=Field<void*>((*iter)->setting,0xd8);
                if (actorValue) {
                    const char* name=ActorValueInfo_QAbbreviation(actorValue);
                    if (name && *name) strcpy_s(pabbrev,sizeof(pabbrev),ActorValueInfo_QAbbreviation(actorValue));
                }
                FixedString name;
                IUUIIUtils_AddItemCardInfoEntry(&itemCardArray,&newEntryParam,BSFixedStringCS_ctor_char(&name,pabbrev),&entryVal,0,notCompared,notCompared);
                BSFixedStringCS_dtor(&name);
            }
        } else {
            const BGSInventoryItem* pcompareItem=0;
            unsigned compareStackID=0;
            if (hasComparison && (form->cFormType!=0x1d || aForceArmorCompare)) {
                pcompareItem=static_cast<ComparedItem*>(aComparisonItems.data)[0].item;
                compareStackID=static_cast<ComparedItem*>(aComparisonItems.data)[0].index;
            }
            const Stack* stack=arItem.GetStackAt(aItemStackID);
            float weight=TESWeightForm_GetFormWeight(form,itemInstance.data);
            if (!(weight>0)) weight=0;
            if (stack)
                weight=pPlayer_2->AdjustItemWeight(form,stack,weight,0);
            float old=weight;
            if (pcompareItem && pcompareItem->form) {
                const Stack* comparisonStack=pcompareItem->GetStackAt(compareStackID);
                TESForm* compareForm=pcompareItem->form; // Q14: read between the two calls
                old=TESWeightForm_GetFormWeight(compareForm,pcompareItem->GetInstanceData(compareStackID));
                if (!(old>0)) old=0;
                if (comparisonStack)
                    old=pPlayer_2->AdjustItemWeight(pcompareItem->form,comparisonStack,old,0);
            }
            float weightDiff=old-weight; // Q14: difference computed before the value is set
            Number(entryVal,weight);
            IUUIIUtils_AddItemCardInfoEntry(&itemCardArray,&newEntryParam,&PipboyInventoryData_ItemCardWeightKeySC,&entryVal,weightDiff,old,weight);
            newEntryParam.Set(str_precision, MovieValue(form->cFormType == 0x2c ? uAmmoWeightPrecision_uValue_str : 1u));
            int price=arItem.GetInventoryValue(aItemStackID, false);
            float difference=pcompareItem ? static_cast<float>(price-pcompareItem->GetInventoryValue(compareStackID, false)) : 0;
            entryVal.Release(); entryVal.type=MovieValue::Int; entryVal.data.integer=price;
            IUUIIUtils_AddItemCardInfoEntry(&itemCardArray,&newEntryParam,&PipboyInventoryData_ItemCardValueKeySC,&entryVal,difference,notCompared,notCompared);
        }
    }
    if ((arMenuObj.type & MovieValue::Mask)!=9) arMenuObj.Set(str_ItemCardInfoList,itemCardArray);
}
}
}   // namespace ns_InventoryUserUIUtils_PopulateItemCardInfo_Helper
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140af1350  game/interface/InventoryUserUIInterface.cpp:1493
namespace ns_InventoryUserUIUtils_TheBestFunctor_StoreBest {
class TESForm;
class TBO_InstanceData;
class BGSInventoryInterface;
class BGSInventoryItem;
class BGSObjectInstance;

extern const BGSInventoryItem *BGSInventoryInterface_RequestInventoryItem(const BGSInventoryInterface *self, const unsigned int &arHandleID);
extern float nsInventoryUserUIInterface_GetInventoryDisplayDamageHelper(const BGSInventoryItem &arItem, unsigned int aStackID);
extern int BGSInventoryItem_GetInventoryValue_uint(const BGSInventoryItem *self, unsigned int auiStackID, bool abScale);
extern bool BGSInventoryItem_IsEquipped_uint(const BGSInventoryItem *self, unsigned int auiStackID);
extern float Actor_CalcArmorRating_BGSInventoryItem(const Actor *self, const BGSInventoryItem &arItem, unsigned int auiStackID);
extern void BGSObjectInstance_ctor_TESForm(BGSObjectInstance *, TESForm *, TBO_InstanceData *);

extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern Actor *pPlayer_2;

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};

class TESForm {
public:
  virtual void v0();
  char pad8[0x1a - 8];
  unsigned char cFormType;
};

class TESBoundObject : public TESForm {
public:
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
  virtual unsigned GetFilledSlots();
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *obj, TBO_InstanceData *data) { BGSObjectInstance_ctor_TESForm(this, obj, data); }
  ~BGSObjectInstance() {
    TBO_InstanceData *previous = spInstanceData;
    if (previous && _InterlockedDecrement(&previous->refCount) == 0)
      delete previous;
  }
};

class BGSInventoryItem {
public:
  TESBoundObject *object;
};

class InventoryUserUIInterfaceEntry {
public:
  unsigned int handleID;
  unsigned int pad4;
  unsigned int capacity;
  unsigned int size;
  unsigned short *data;
  unsigned int GetStackID() const { return *((capacity & 0x80000000u) ? (const unsigned short *)&data : data); }
};

namespace InventoryUserUIUtils {
class TheBestFunctor {
public:
  void StoreBest(const InventoryUserUIInterfaceEntry *&arStoredInfo, const InventoryUserUIInterfaceEntry &arNewEntry);
};
}

// src: PC_PDB_2019 0x140af1350
void InventoryUserUIUtils::TheBestFunctor::StoreBest(const InventoryUserUIInterfaceEntry *&arStoredInfo, const InventoryUserUIInterfaceEntry &arNewEntry) {
  float storedDamage = FLT_MIN;
  float newDamage = FLT_MIN;
  int storedValue = 0;
  int newValue = 0;
  if (arStoredInfo) {
    const BGSInventoryItem *item = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, arStoredInfo->handleID);
    if (item) {
      unsigned int stackID = arStoredInfo->GetStackID();
      TESBoundObject *object = item->object;
      switch ((int)object->cFormType) {
      case 0x1d: {
        BGSObjectInstance instance(object, 0);
        object->GetFilledSlots();
        BGSInventoryItem_IsEquipped_uint(item, stackID);
        float rating = Actor_CalcArmorRating_BGSInventoryItem(pPlayer_2, *item, 0xFFFFFFFF);
        int whole = (int)rating;
        storedDamage = (float)(whole + (rating - (float)whole >= 0.5f));
        storedValue = BGSInventoryItem_GetInventoryValue_uint(item, stackID, false);
        break;
      }
      case 0x2b:
        storedDamage = nsInventoryUserUIInterface_GetInventoryDisplayDamageHelper(*item, stackID);
        storedValue = BGSInventoryItem_GetInventoryValue_uint(item, stackID, false);
        break;
      case 0x2c:
        storedDamage = nsInventoryUserUIInterface_GetInventoryDisplayDamageHelper(*item, stackID);
        storedValue = BGSInventoryItem_GetInventoryValue_uint(item, stackID, false);
        break;
      }
    }
  }
  {
    const BGSInventoryItem *item = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, arNewEntry.handleID);
    if (item) {
      unsigned int stackID = arNewEntry.GetStackID();
      TESBoundObject *object = item->object;
      switch ((int)object->cFormType) {
      case 0x1d: {
        BGSObjectInstance instance(object, 0);
        object->GetFilledSlots();
        BGSInventoryItem_IsEquipped_uint(item, stackID);
        float rating = Actor_CalcArmorRating_BGSInventoryItem(pPlayer_2, *item, 0xFFFFFFFF);
        int whole = (int)rating;
        newDamage = (float)(whole + (rating - (float)whole >= 0.5f));
        newValue = BGSInventoryItem_GetInventoryValue_uint(item, stackID, false);
        break;
      }
      case 0x2b:
        newDamage = nsInventoryUserUIInterface_GetInventoryDisplayDamageHelper(*item, stackID);
        newValue = BGSInventoryItem_GetInventoryValue_uint(item, stackID, false);
        break;
      case 0x2c:
        newDamage = nsInventoryUserUIInterface_GetInventoryDisplayDamageHelper(*item, stackID);
        newValue = BGSInventoryItem_GetInventoryValue_uint(item, stackID, false);
        break;
      }
    }
  }
  if (!arStoredInfo || storedDamage < newDamage || (storedDamage == newDamage && storedValue < newValue))
    arStoredInfo = &arNewEntry;
}
}   // namespace ns_InventoryUserUIUtils_TheBestFunctor_StoreBest

// @f4 0x140af17c0  game/interface/InventoryUserUIInterface.cpp:141
namespace ns_IUUIIUtils_AddItemCardInfoEntry {
// src: PC_PDB_2019 0x140af17c0 (function name and parameters)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types)


namespace Scaleform
{
    namespace GFx
    {
        class Value;

        // src: PDB 1.10.155 (class Movie)
        class Movie
        {
        };

        // src: PDB 1.10.155 (class MovieImpl: the movie the script values belong to)
        class MovieImpl : public Movie
        {
        };

        // src: PDB 1.10.155 (class Value: the script value; the destructor releases an object value)
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                virtual ~ObjectInterface();

                bool SetMember(void*, const char*, const Value&, bool);
                bool PushBack(void*, const Value&);
                void ObjectRelease(Value*, void*);

                MovieImpl* GetMovieImpl() const { return pMovieRoot; }

            protected:
                MovieImpl* pMovieRoot;
            };

            enum ValueTypeControl
            {
                VTC_ConvertBit = 0x80,
                VTC_ManagedBit = 0x40,
                VTC_OrphanedBit = 0x20,
                VTC_TypeMask = 0x8f
            };

            enum ValueType
            {
                VT_Undefined = 0,
                VT_Int = 3,
                VT_UInt = 4,
                VT_Number = 5,
                VT_String = 6,
                VT_DisplayObject = 10
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(long aiValue) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = aiValue; }
            Value(double adValue) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = adValue; }
            Value(const char* apString) : pObjectInterface(0), Type(VT_String) { mValue.pString = apString; }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            bool IsInt() const { return GetType() == VT_Int; }
            bool IsUInt() const { return GetType() == VT_UInt; }
            bool IsNumber() const { return GetType() == VT_Number; }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            long GetInt() const { return mValue.IValue; }
            unsigned long GetUInt() const { return mValue.UIValue; }
            double GetNumber() const { return mValue.NValue; }

            Movie* GetMovie() const { return pObjectInterface->GetMovieImpl(); }

            bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

            bool PushBack(const Value& arValue)
            {
                return pObjectInterface->PushBack(mValue.pData, arValue);
            }

        protected:
            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }

        public:
            ObjectInterface* pObjectInterface;
            ValueType Type;
            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                const char* pString;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

// Scaleform::GFx::Movie::CreateObject (src: PDB 1.10.155): the shared map has no name at this address.
void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* apMovie, Scaleform::GFx::Value* apValue, const char* apClassName, const Scaleform::GFx::Value* apArgs, unsigned int auiArgCount);

// src: PC_PDB_2019 0x140c0b750 (GetComparisonDiff); src: PDB 1.10.155 (the enumerators of COMPARISON_DIFF)
namespace PipboyInventoryUtils
{
    enum COMPARISON_DIFF
    {
        CD_WORSE_3 = -3,
        CD_WORSE_2 = -2,
        CD_WORSE_1 = -1,
        CD_EQUAL = 0,
        CD_BETTER_1 = 1,
        CD_BETTER_2 = 2,
        CD_BETTER_3 = 3
    };

    COMPARISON_DIFF GetComparisonDiff(float, float);
}

namespace IUUIIUtils
{
    void AddItemCardInfoEntry(Scaleform::GFx::Value& arArray, Scaleform::GFx::Value& aNewEntry, const BSFixedStringCS& aTextID, Scaleform::GFx::Value& aValue, float aDifference, float aTotalDamage, float aCompareDamage);
}

// src: PC_PDB_2019 0x140af17c0
void IUUIIUtils::AddItemCardInfoEntry(Scaleform::GFx::Value& arArray, Scaleform::GFx::Value& aNewEntry, const BSFixedStringCS& aTextID, Scaleform::GFx::Value& aValue, float aDifference, float aTotalDamage, float aCompareDamage)
{
    Scaleform_GFx_Movie_CreateObject(arArray.GetMovie(), &aNewEntry, 0, 0, 0);
    aNewEntry.SetMember("text", aTextID.QString());
    aNewEntry.SetMember("value", aValue);
    aNewEntry.SetMember("difference", aDifference);

    if (aValue.IsNumber())
        aNewEntry.SetMember("diffRating", static_cast<long>(PipboyInventoryUtils::GetComparisonDiff(aTotalDamage != FLT_MAX ? aTotalDamage : static_cast<float>(aValue.GetNumber()),
                                                                                                  aTotalDamage != FLT_MAX ? aCompareDamage : static_cast<float>(aValue.GetNumber() - aDifference))));
    else if (aValue.IsInt())
        aNewEntry.SetMember("diffRating", static_cast<long>(PipboyInventoryUtils::GetComparisonDiff(aTotalDamage != FLT_MAX ? aTotalDamage : static_cast<float>(aValue.GetInt()),
                                                                                                  aTotalDamage != FLT_MAX ? aCompareDamage : aValue.GetInt() - aDifference)));
    else if (aValue.IsUInt())
        aNewEntry.SetMember("diffRating", static_cast<long>(PipboyInventoryUtils::GetComparisonDiff(aTotalDamage != FLT_MAX ? aTotalDamage : static_cast<float>(aValue.GetUInt()),
                                                                                                  aTotalDamage != FLT_MAX ? aCompareDamage : aValue.GetUInt() - aDifference)));
    else
        aNewEntry.SetMember("diffRating", static_cast<long>(PipboyInventoryUtils::CD_EQUAL));

    arArray.PushBack(aNewEntry);
}
}   // namespace ns_IUUIIUtils_AddItemCardInfoEntry
