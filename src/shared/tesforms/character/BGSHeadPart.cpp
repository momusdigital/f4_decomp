// Functions of shared/tesforms/character/BGSHeadPart in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BaseFormComponent.h"
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/VtableObject.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "shared/IFormFactory.h"
#include "types/TESModel.h"
#include "types/TESConditionItem.h"
#include "types/TESModelTri.h"
#include "shared/TESCondition.h"
#include "types/TESFullName.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSColorForm.h"
#include "types/BGSListForm.h"
#include "types/BGSHeadPart.h"

// @f4 0x140566000  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSHeadPart_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSHeadPart_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSHeadPart_lambda_3917b636_operator_call

// @f4 0x140566050  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSHeadPart_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSHeadPart_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSHeadPart_lambda_4b841932_operator_call

// @f4 0x140566190  shared/tesforms/character/BGSHeadPart.cpp:49
namespace ns_BGSHeadPart_dtor {
// The BGSHeadPart vtables and the BaseFormComponent vtable.  src: RTTI
extern "C" uint8_t BGSHeadPart_vftable_TESForm[];
extern "C" uint8_t BGSHeadPart_vftable_TESFullName[];
extern "C" uint8_t BGSHeadPart_vftable_BGSModelMaterialSwap[];
extern "C" uint8_t BaseFormComponent_vftable[];

extern "C" void BGSHeadPart_ClearData(void* self);
extern "C" void BSFixedString_dtor(void* string);
extern "C" void TESCondition_dtor(void* object);
extern "C" void TESModel_dtor(void* model);
extern "C" void BSTArrayBase_dtor(void* size);
extern "C" void BSTArrayHeapAllocator_dtor(void* allocator);
extern "C" void BGSModelMaterialSwap_dtor(void* swap);
extern "C" void BSFixedStringCS_dtor(void* fullName);
extern "C" void TESForm_dtor(void* self);


// A BGSHeadPart object.  src: RTTI (??_7BGSHeadPart@@6B@)
struct BGSHeadPart
{
    void* m_pVtable;                       // 0x000
    uint8_t m_auGap008[0x18];              // 0x008
    void* m_pFullNameVtable;               // 0x020
    uint8_t m_auGap028[8];                 // 0x028
    void* m_pSwapVtable;                   // 0x030
    uint8_t m_auGap038[0x40];              // 0x038
    BSTArrayHeapAllocator m_kAllocator;    // 0x078
    uint32_t m_uSize;                      // 0x088
    uint8_t m_auGap08c[4];                 // 0x08c
    uint64_t m_uField90;                   // 0x090
    TESModel m_kModel;                     // 0x098
    TESModel m_akModels[3];                // 0x0c8
    uint8_t m_auGap158[0x10];              // 0x158
    TESConditionItem* m_pField168;                     // 0x168
    uint8_t m_kName[8];                    // 0x170
};

// src: reasoned name — destroys a head part and its model subobjects.
void BGSHeadPart_dtor(BGSHeadPart* self)
{
    self->m_pVtable = BGSHeadPart_vftable_TESForm;
    self->m_pFullNameVtable = BGSHeadPart_vftable_TESFullName;
    self->m_pSwapVtable = BGSHeadPart_vftable_BGSModelMaterialSwap;

    BGSHeadPart_ClearData(self);
    BSFixedString_dtor(&self->m_kName);
    TESCondition_dtor(&self->m_pField168);

    TESModel* model = &self->m_akModels[3];
    for (int i = 2; i >= 0; --i)
    {
        --model;
        TESModel_dtor(model);
    }
    TESModel_dtor(&self->m_kModel);

    uint32_t* count = &self->m_uSize;
    if (self->m_kAllocator.data)
    {
        self->m_kAllocator.Deallocate();
        *count = 0;
    }
    BSTArrayBase_dtor(count);
    BSTArrayHeapAllocator_dtor(&self->m_kAllocator);

    BGSModelMaterialSwap_dtor(&self->m_pSwapVtable);
    BSFixedStringCS_dtor((uint8_t*)self + 0x28);

    self->m_pFullNameVtable = BaseFormComponent_vftable;
    return TESForm_dtor(self);
}
}   // namespace ns_BGSHeadPart_dtor

// @f4 0x140566280  shared/tesforms/character/BGSHeadPart.cpp:56
struct Cls {
    uint8_t unk00[0x70];
    uint8_t unk70;
    uint32_t unk74;
    uint8_t unk78[0x18];
    void* unk90;
    uint8_t unk98[0xc0];
    void* unk158;
    void* unk160;
};

extern "C" void BGSHeadPart_InitializeData(Cls* self)
{
    self->unk70 = 0;
    self->unk74 = 0;
    self->unk90 = nullptr;
    self->unk158 = nullptr;
    self->unk160 = nullptr;
    void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 0x98);
    reinterpret_cast<void(*)(void*)>(vtbl[2])(reinterpret_cast<uint8_t*>(self) + 0x98);
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0xc8;
    uint8_t* rdi = rbx;
    uint64_t count = 3;
    do {
        void** v = *reinterpret_cast<void***>(rbx);
        reinterpret_cast<void(*)(void*)>(v[2])(rdi);
        rdi += 0x30;
        rbx += 0x30;
    } while (--count);
}

// @f4 0x140566300  shared/tesforms/character/BGSHeadPart.cpp:70
namespace ns_BGSHeadPart_ClearData {
namespace BSResource { struct ID; }
template<class T,class A=BSTArrayHeapAllocator> class BSTArray : public A,public BSTArrayBase {
public:
    void Clear() { if(this->data) { this->Deallocate(); this->size=0; } }
};
class BGSHeadPart : public TESForm {
public:
    unsigned char fullNameAndBaseModel[80];
    char cFlags;
    int eType;
    BSTArray<BGSHeadPart*> ExtraParts;
    class BGSTextureSet* pTextureSet;
    TESModel ChargenModel;
    TESModelTri MorphsA[3];
    class BGSColorForm* pColorForm;
    class BGSListForm* pValidRaces;
    TESCondition ChargenConditions;
    BSFixedString cFormEditorID;
    virtual void ClearData();
};
// src: PC_PDB_2019 0x140566300
void BGSHeadPart::ClearData() {
    ExtraParts.Clear();
    ChargenModel.ClearDataComponent();
    for(unsigned int index=0;index<3;++index) MorphsA[index].ClearDataComponent();
    pTextureSet=0;
    ChargenConditions.ClearAllConditionItems();
}
}   // namespace ns_BGSHeadPart_ClearData

// @f4 0x1405668c0  shared/tesforms/character/BGSHeadPart.cpp:179
namespace ns_BGSHeadPart_InitItemImpl {
class TESFile;

// TESForm (flag-only header): the members used here, names from the shared map and the PDB layout
class TESFileArray;
class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);             // 0x140152c90
    TESFile* GetFile(int32_t aiIndex);                                   // 0x140153690
    static void AddCompileIndex(uint32_t& auiFormID, TESFile* apFile);   // 0x1401549f0
    void SetInitialized(bool abInitialized);                             // 0x140153d70

    // src: reasoned name (form flag 0x8)
    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }

    TESFileArray* pSourceFiles;         // 0x08 (TESFileContainer)
    uint32_t iFormFlags;        // 0x10
    uint32_t iFormID;           // 0x14
    uint8_t pad18[0x20 - 0x18];
};





class BGSTextureSet : public TESForm
{
};



class TESCondition
{
public:
    void InitItem(TESForm* apForm);   // 0x14072aae0

    TESConditionItem* pHead;
};

class TESNPC
{
public:
    static void GetChargenModelName(char* apBuffer, uint32_t auiSize, const char* apModel, bool abFemale);   // 0x1405b31a0
};

// src: symbol map (BSTArrayIterator<T>, the iterator BSTArray<T>::RemoveAt takes and returns)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // the map's Clear(bool) and its private DestructItems (no-ops for a pointer array)
    void Clear(bool abFreeMemory = true)
    {
        if (data) {
            DestructItems(0, size);
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }
    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(data));
        if (size == 1)
            Clear(false);
        else {
            MoveItems(data, uiIndex, uiIndex + 1, size - uiIndex - 1, sizeof(T));
            --size;
        }
        return iterator(*this, uiIndex);
    }

private:
    void DestructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItems = static_cast<T*>(data) + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }
};

class BGSHeadPart : public TESForm, public TESFullName, public BGSModelMaterialSwap
{
public:
    enum HeadPartType
    {
    };

    virtual void InitItemImpl();

    // src: reasoned name (flag 0x2 marks a male-only part, 0x4 a female-only one)
    bool CanBeFemale() const { return !(cFlags & 2); }
    // src: reasoned name
    bool CanBeMale() const { return !(cFlags & 4); }
    bool IsExtraPart() const { return (cFlags & 8) != 0; }
    // src: reasoned name (an extra part must suit the sexes this part allows)
    bool IsValidExtraPart(const BGSHeadPart* part) const
    {
        if (!CanBeMale()) {
            if (part->CanBeFemale())
                return true;
        } else if (CanBeFemale() || part->CanBeMale()) {
            return true;
        }
        return false;
    }

    char cFlags;                            // 70
    HeadPartType eType;                     // 74
    BSTArray<BGSHeadPart*> ExtraParts;      // 78
    BGSTextureSet* pTextureSet;             // 90
    TESModel ChargenModel;                  // 98
    TESModelTri MorphsA[3];                 // c8
    BGSColorForm* pColorForm;               // 158
    BGSListForm* pValidRaces;               // 160
    TESCondition ChargenConditions;         // 168
    BSFixedString cFormEditorID;            // 170
};

// src: PC_PDB_2019 0x1405668c0
void BGSHeadPart::InitItemImpl()
{
    if (IsInitialized())
        return;
    uint32_t uitempInt = 0;
    BSTArray<BGSHeadPart*>::iterator it = ExtraParts.begin();
    while (it != ExtraParts.end()) {
        uitempInt = (uint32_t)(uintptr_t)*it;
        AddCompileIndex(uitempInt, GetFile(-1));
        BGSHeadPart* part = dynamic_cast<BGSHeadPart*>(GetFormByNumericID(uitempInt));
        if (!part) {
            it = ExtraParts.RemoveAt(it);
        } else if (part->IsExtraPart() && IsValidExtraPart(part)) {
            *it = part;
            ++it;
        } else {
            it = ExtraParts.RemoveAt(it);
        }
    }
    if (cModel.QLength()) {
        char cchargenModelBuf[0x104];
        memset(cchargenModelBuf, 0, sizeof(cchargenModelBuf));
        TESNPC::GetChargenModelName(cchargenModelBuf, sizeof(cchargenModelBuf), GetModel(), false);
        ChargenModel.SetModel(cchargenModelBuf);
    }
    uitempInt = (uint32_t)(uintptr_t)pTextureSet;
    if (uitempInt) {
        AddCompileIndex(uitempInt, GetFile(-1));
        pTextureSet = dynamic_cast<BGSTextureSet*>(GetFormByNumericID(uitempInt));
    }
    uitempInt = (uint32_t)(uintptr_t)pColorForm;
    if (uitempInt) {
        AddCompileIndex(uitempInt, GetFile(-1));
        pColorForm = dynamic_cast<BGSColorForm*>(GetFormByNumericID(uitempInt));
    }
    uitempInt = (uint32_t)(uintptr_t)pValidRaces;
    if (uitempInt) {
        AddCompileIndex(uitempInt, GetFile(-1));
        pValidRaces = dynamic_cast<BGSListForm*>(GetFormByNumericID(uitempInt));
    }
    ChargenConditions.InitItem(this);
    SetInitialized(true);
}
}   // namespace ns_BGSHeadPart_InitItemImpl

// @f4 0x140566bc0  shared/tesforms/character/BGSHeadPart.cpp:277
namespace ns_BGSHeadPart_IsPlayable {
struct BGSHeadPart
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char cFormType;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2a;
    unsigned char unk2b;
    unsigned char unk2c;
    unsigned char unk2d;
    unsigned char unk2e;
    unsigned char unk2f;
    unsigned char unk30;
    unsigned char unk31;
    unsigned char unk32;
    unsigned char unk33;
    unsigned char unk34;
    unsigned char unk35;
    unsigned char unk36;
    unsigned char unk37;
    unsigned char unk38;
    unsigned char unk39;
    unsigned char unk3a;
    unsigned char unk3b;
    unsigned char unk3c;
    unsigned char unk3d;
    unsigned char unk3e;
    unsigned char unk3f;
    unsigned char unk40;
    unsigned char unk41;
    unsigned char unk42;
    unsigned char unk43;
    unsigned char unk44;
    unsigned char unk45;
    unsigned char unk46;
    unsigned char unk47;
    unsigned char unk48;
    unsigned char unk49;
    unsigned char unk4a;
    unsigned char unk4b;
    unsigned char unk4c;
    unsigned char unk4d;
    unsigned char unk4e;
    unsigned char unk4f;
    unsigned char unk50;
    unsigned char unk51;
    unsigned char unk52;
    unsigned char unk53;
    unsigned char unk54;
    unsigned char unk55;
    unsigned char unk56;
    unsigned char unk57;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
    unsigned char unk5d;
    unsigned char unk5e;
    unsigned char unk5f;
    unsigned char unk60;
    unsigned char unk61;
    unsigned char unk62;
    unsigned char unk63;
    unsigned char unk64;
    unsigned char unk65;
    unsigned char unk66;
    unsigned char unk67;
    unsigned char unk68;
    unsigned char unk69;
    unsigned char unk6a;
    unsigned char unk6b;
    unsigned char unk6c;
    unsigned char unk6d;
    unsigned char unk6e;
    unsigned char unk6f;
    bool flag : 1;
    bool IsPlayable() const;
};
bool BGSHeadPart::IsPlayable() const
{
    return flag;
}
}   // namespace ns_BGSHeadPart_IsPlayable

// @f4 0x140566bd0  shared/tesforms/character/BGSHeadPart.cpp:284
// Reasoned: sets or clears flag 1 of the byte at 0x70.
struct BGSHeadPart_SetPlayable_Object
{
    void BGSHeadPart_SetPlayable(bool on);

    uint8_t unk00[0x70];
    uint8_t flags; // 0x70
};

void BGSHeadPart_SetPlayable_Object::BGSHeadPart_SetPlayable(bool on)
{
    if (on)
        flags |= 1;
    else
        flags &= ~1;
}

// @f4 0x140566bf0  shared/tesforms/character/BGSHeadPart.cpp:294
struct BGSHeadPart_GetIsValidForRace_Part;
int32_t BGSListForm_GetItemIndex(BGSHeadPart_GetIsValidForRace_Part* part);

// Reasoned: whether the part (0x160) reports a non-negative result; true without one.
struct BGSHeadPart_GetIsValidForRace_Object
{
    bool BGSHeadPart_GetIsValidForRace() const;

    uint8_t             unk00[0x160];
    BGSHeadPart_GetIsValidForRace_Part* part; // 0x160
};

bool BGSHeadPart_GetIsValidForRace_Object::BGSHeadPart_GetIsValidForRace() const
{
    if (part)
        return BGSListForm_GetItemIndex(part) >= 0;
    return true;
}

// @f4 0x140566c20  shared/tesforms/character/BGSHeadPart.cpp:300
// True for the values 1-4, 6, 8 and 9.  src: reasoned name
// What the values stand for is not known yet.
bool IsSelectedValue(int value)
{
    bool result = false;
    if (value > 0) {
        if (value <= 4 || value == 6 || (unsigned int)(value - 8) <= 1) {
            result = true;
        }
    }
    return result;
}

// @f4 0x140566c50  shared/tesforms/character/BGSHeadPart.cpp:322
// BGSHeadPart::GetUniqueHeadPartTypeAtIndex  // src: PDB 1.10.155
// Maps a compact index to the nth head-part type that is its own unique type.
unsigned int BGSHeadPart_GetUniqueHeadPartTypeAtIndex(unsigned int auiIndex)
{
    int uniqueSeen = 0;
    unsigned int result = 10;
    int type = 0;

    do
    {
        if ((unsigned int)type >= 0xA)
            break;
        if (type > 0 && (type <= 4 || type == 6 || (unsigned int)(type - 8) <= 1))
        {
            if (uniqueSeen == (int)auiIndex)
                result = (unsigned int)type;
            else
                ++uniqueSeen;
        }
        ++type;
    } while (result == 10);

    return result;
}

// @f4 0x140566ca0  shared/tesforms/character/BGSHeadPart.cpp:340
extern void* ppHeadPartTypeNamesA[];

void* BGSHeadPart_QHeadPartTypeName(int32_t index)
{
    return ppHeadPartTypeNamesA[index];
}

// @f4 0x140566cc0  shared/tesforms/character/BGSHeadPart.cpp:262
namespace ns_BGSHeadPart_CopyExtraPartsTo {
struct BGSHeadPart;

struct BGSHeadPart
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
    void CopyExtraPartsTo();
};

void BSTArray_CopyTo_BGSHeadPart(void*);

void BGSHeadPart::CopyExtraPartsTo()
{
    BSTArray_CopyTo_BGSHeadPart(&m78);
}
}   // namespace ns_BGSHeadPart_CopyExtraPartsTo

// @f4 0x140566cd0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSHeadPart_lambda_a6354578_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140566ce0  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSHeadPart_lambda_a6354578_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x140566d60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSHeadPart_lambda_c28c0bbe_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSHeadPart_lambda_c28c0bbe_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSHeadPart_lambda_c28c0bbe_operator_call

// @f4 0x140566df0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSHeadPart_lambda_db72b0e8_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x140566e10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSHeadPart_lambda_db72b0e8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSHeadPart_lambda_db72b0e8_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSHeadPart_lambda_db72b0e8_helper_func_cdecl

// @f4 0x140566e60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSHeadPart_lambda_98e2906a_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSHeadPart_lambda_98e2906a_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSHeadPart_lambda_98e2906a_operator_call

// @f4 0x140566eb0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSHeadPart_lambda_98e2906a_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140566f40  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BGSHeadPart {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown_Item;

// A BSTArray of pointers on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown_Item* T;

    Unknown_Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown_Iterator<const T>(first);
    }
    Unknown_Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown_Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        return BSTArrayBase_SetAllocSize(this, functor, capacity, count, sizeof(T));
    }

    void BSTArray_BGSHeadPart_BSTArrayHeapAllocator_SetSize(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool BSTArray_CopyTo_BGSHeadPart(const Unknown_Array* source, Unknown_Array* arDestArray)
{
    bool result = true;
    if (arDestArray->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            arDestArray->Data()[i++] = item;
        }
        arDestArray->BSTArray_BGSHeadPart_BSTArrayHeapAllocator_SetSize(source->size);
    } else if (arDestArray->capacity >= source->size || arDestArray->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = arDestArray->size;
        for (auto& item : *source) {
            if (i < count) {
                arDestArray->Data()[i] = item;
                ++i;
            } else {
                arDestArray->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace ns_BSTArray_CopyTo_BGSHeadPart

// @f4 0x140567100  bscore/BSTArray.inl:43
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSHeadPart_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}

// @f4 0x140567140  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSHeadPart_15_ctor {
class BGSHeadPart;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSHeadPart, 15>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(15, this);
}
}   // namespace ns_ConcreteFormFactory_BGSHeadPart_15_ctor

// @f4 0x140567170  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSHeadPart_15_52_5_ctor {
// Registers a form factory in the game's factory table.  src: IFormFactory_RegisterFormFactory in the executable
void IFormFactory_RegisterFormFactory(unsigned char index, void* factory);


// src: RTTI (vftable of ConcreteFormFactory<BGSHeadPart, 15>)
template <class T, int FormType>
class ConcreteFormFactory {
public:
    virtual T* DoCreate();
    ConcreteFormFactory(const char* name);

    const char* name;
};

template <class T, int FormType>
ConcreteFormFactory<T, FormType>::ConcreteFormFactory(const char* aName) : name(aName) {
    IFormFactory_RegisterFormFactory(FormType, this);
}

// src: RTTI (vftable of ConcreteObjectFormFactory<BGSHeadPart, 15, 52, 5>)
template <class T, int FormType, int ObjectType, int ObjectCategory>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FormType> {
public:
    ConcreteObjectFormFactory(const char* name);
};

template <class T, int FormType, int ObjectType, int ObjectCategory>
ConcreteObjectFormFactory<T, FormType, ObjectType, ObjectCategory>::ConcreteObjectFormFactory(const char* aName)
    : ConcreteFormFactory<T, FormType>(aName) {}

template class ConcreteObjectFormFactory<BGSHeadPart, 15, 52, 5>;
}   // namespace ns_ConcreteObjectFormFactory_BGSHeadPart_15_52_5_ctor

// @f4 0x1405671b0
extern char TESModelTri_vftable;

void TESModel_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* TESModelTri_ctor(VtableObject* object)
{
    TESModel_ctor(object);
    object->vtable = &TESModelTri_vftable;
    return object;
}

// @f4 0x1405671e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_dtor {
struct BGSHeadPart;  // BGSHeadPart
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>
struct BGSHeadPartPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSHeadPart_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSHeadPartPtrArray::BSTArray_BGSHeadPart_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_dtor

// @f4 0x140567220  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSHeadPart_15_dtor {
class BGSHeadPart;


// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSHeadPart, 15>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(15);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSHeadPart_15_dtor

// @f4 0x140567350
namespace ns_ConcreteObjectFormFactory_BGSHeadPart_15_52_5_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSHeadPart (form type 0xf).
struct BGSHeadPartFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_BGSHeadPart_15_vftable; // ConcreteFormFactory<BGSHeadPart, 15> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSHeadPartFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<BGSHeadPart, 15, 52, 5> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
BGSHeadPartFormFactory* ConcreteObjectFormFactory_BGSHeadPart_ScalarDeletingDestructor(BGSHeadPartFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_BGSHeadPart_15_vftable;
    IFormFactory_UnregisterFormFactory(0xf);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSHeadPart_15_52_5_scalar_deleting_dtor

// @f4 0x1405673c0
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSHeadPart_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSHeadPart_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSHeadPart_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x140567420
namespace ns_TESModelTri_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESModel_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESModelTri_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESModel_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESModelTri_scalar_deleting_dtor

// @f4 0x140567480  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSHeadPart_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_Add

// @f4 0x1405674e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_AddUninitialized {
struct BGSHeadPart;  // BGSHeadPart

// BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>
struct BGSHeadPartPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSHeadPartPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSHeadPart*));
}
}   // namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140567520  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_Clear {
struct BGSHeadPart;  // BGSHeadPart

// BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>
struct BGSHeadPartPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSHeadPartPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_Clear

// @f4 0x140567560  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSHeadPart_15_Create {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}


// BGSHeadPart: a form class (0x178 bytes).
class BGSHeadPart {
public:
    // BGSHeadPart::BGSHeadPart  // src: modding community (Buffout 4 PDB)
    TESForm* BGSHeadPart_ctor();
};

// ConcreteFormFactory<BGSHeadPart, 15>: makes the forms of type 15.
class BGSHeadPartFormFactory {
public:
    // ConcreteFormFactory::Create  // src: modding community (Buffout 4 PDB)
    TESForm* Create();
};

// Allocates and constructs a new BGSHeadPart.
TESForm* BGSHeadPartFormFactory::Create()
{
    void* memory = GetMemoryManager().Allocate(0x178, 0, false);  // sizeof(BGSHeadPart)
    if (memory) {
        return static_cast<BGSHeadPart*>(memory)->BGSHeadPart_ctor();
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSHeadPart_15_Create

// @f4 0x1405675c0  shared/tesforms/character/BGSHeadPart.h:184
extern const char *BSFixedString_QString(const void *string);
extern const char str_empty[];
// src: RTTI for BGSHeadPart, reasoned optional fixed-string name with an empty
// default.
const char *GetHeadPartName(const void *part) {
  const void *name = static_cast<const uint8_t *>(part) + 0x170;
  if (BSFixedString_QString(name))
    return BSFixedString_QString(name);
  return str_empty;
}

// @f4 0x140567600  shared/tesforms/character/BGSHeadPart.h:182
namespace ns_BGSHeadPart_GetFormEditorIDLength {
struct BGSHeadPart;

struct BGSHeadPart
{
    uint8_t pad0[0x170];
    unsigned char m8; // +0x8
};

void BSFixedString_QLength(void*);

void BGSHeadPart_GetFormEditorIDLength(BGSHeadPart* apArg1)
{
    BSFixedString_QLength(&apArg1->m8);
}
}   // namespace ns_BGSHeadPart_GetFormEditorIDLength

// @f4 0x140567610  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSHeadPart_15_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSHeadPart;

const ENUM_FORM_ID kHDPT = static_cast<ENUM_FORM_ID>(0x0F);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSHeadPart, kHDPT>*)
{
    return kHDPT;
}
}   // namespace ns_ConcreteFormFactory_BGSHeadPart_15_GetFormID

// @f4 0x140567620  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSHeadPart_15_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSHeadPart_15_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSHeadPart_15_GetFormName

// @f4 0x140567630  bscore/BSTArray.inl:865
int64_t BSTArray_BGSHeadPart_BSTArrayHeapAllocator_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}

// @f4 0x140567640  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSHeadPart_15_52_5_GetObjectCategory {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSHeadPart;

const OBJECT_CATEGORY_TYPE kBGSHeadPartObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    BGSHeadPart, static_cast<ENUM_FORM_ID>(0x0F),
    static_cast<OBJECT_TYPE>(52), kBGSHeadPartObjectCategory> BGSHeadPartObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const BGSHeadPartObjectFactory*)
{
    return kBGSHeadPartObjectCategory;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSHeadPart_15_52_5_GetObjectCategory

// @f4 0x140567650  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSHeadPart_15_52_5_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSHeadPart_15_52_5_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSHeadPart_15_52_5_GetObjectName

// @f4 0x140567660  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSHeadPart_15_52_5_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSHeadPart;

const OBJECT_TYPE kBGSHeadPartObjectType = static_cast<OBJECT_TYPE>(52);
typedef ConcreteObjectFormFactory<
    BGSHeadPart, static_cast<ENUM_FORM_ID>(0x0F),
    kBGSHeadPartObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> BGSHeadPartObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSHeadPartObjectFactory*)
{
    return kBGSHeadPartObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSHeadPart_15_52_5_GetObjectType

// @f4 0x140567670  bscore/BSTArray.inl:763
namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_Insert {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_BGSHeadPart_BSTArrayHeapAllocator_Insert(ItemArray* array, uint32_t aiIndex, void* const* amValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, aiIndex, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + aiIndex;
        if (element != nullptr) {
            *element = *amValue;
        }
    }
    return grown;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_Insert

// @f4 0x1405676e0  bscore/BSTArray.inl:1024
namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_InsertUninitialized {
uint64_t BSTArrayBase_InsertUninitialized(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

uint64_t BSTArray_BGSHeadPart_BSTArrayHeapAllocator_InsertUninitialized(uint64_t self, uint64_t aiIndex)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    localState1.value2 = self;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
    const uint64_t callResult1 = BSTArrayBase_InsertUninitialized((self + 16), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(aiIndex), 8);
    return callResult1;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x140567720  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_MoveItems {
struct BGSHeadPart;  // BGSHeadPart

// BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>
struct BGSHeadPartPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSHeadPartPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BGSHeadPart*));
}
}   // namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_MoveItems

// @f4 0x140567790  bscore/BSTArray.inl:1040
void BSTArray_BGSHeadPart_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x1405677f0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_BGSHeadPart_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_BGSHeadPart_BSTArrayHeapAllocator_RemoveAt(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_RemoveAt

// @f4 0x140567890  bscore/BSTArray.inl:451
namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_SetAllocSize {
struct BGSHeadPart;  // BGSHeadPart
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>
struct BGSHeadPartPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BGSHeadPartPtrArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, sizeof(BGSHeadPart*));
}
}   // namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1405678e0  shared/tesforms/character/BGSHeadPart.h:186
namespace ns_BGSHeadPart_SetFormEditorID {
// Sets a head part's editor ID: the string takes the text from the string pool.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; fields after CommonLibF4 BGSHeadPart.h and BSFixedString.h.
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);   // src: the shared symbol map

    const char* _data;
};

// src: RTTI (BGSHeadPart)
class BGSHeadPart
{
public:
    virtual ~BGSHeadPart();
    bool SetFormEditorID(const char* editorID);   // SetFormEditorID (src: CommonLibF4 TESForms.h, slot 0x3B)

    unsigned char unknown008[0x168];
    BSFixedString formEditorID;
};

bool BGSHeadPart::SetFormEditorID(const char* apEditorID)
{
    formEditorID = apEditorID;
    return true;
}
}   // namespace ns_BGSHeadPart_SetFormEditorID

// @f4 0x140567900  bscore/BSTArray.inl:380
namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_BGSHeadPart_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        ok = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_SetSize

// @f4 0x1429d3b10  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSHeadPart {
extern float DEG_1_BGSHeadPart;
extern float real_41700000;
extern float DEG_15_BGSHeadPart;

void init_DEG_15_BGSHeadPart()
{
	DEG_15_BGSHeadPart = real_41700000 * DEG_1_BGSHeadPart;
}
}   // namespace ns_init_DEG_15_BGSHeadPart

// @f4 0x1429d3b30  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BGSHeadPart;
extern float DEG_1_BGSHeadPart;

void init_DEG_1_BGSHeadPart()
{
    DEG_1_BGSHeadPart = DEG_TO_RAD_BGSHeadPart;
}

// @f4 0x1429d3b50  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSHeadPart[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSHeadPart()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSHeadPart, 0);
}

// @f4 0x1429d3b60  bspathfinding/MovementDefines.h:247
extern float DEG_15_BGSHeadPart;
extern float fMaxAngleToConsiderForwardC_BGSHeadPart;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSHeadPart()
{
    fMaxAngleToConsiderForwardC_BGSHeadPart = DEG_15_BGSHeadPart;
}

// @f4 0x1429d3b80  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSHeadPart {
extern float DEG_1_BGSHeadPart;
extern float fSmallAngleS_BGSHeadPart;

void init_Movement_Constants_fSmallAngleS_BGSHeadPart()
{
    fSmallAngleS_BGSHeadPart = DEG_1_BGSHeadPart;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSHeadPart

// @f4 0x1429d3ba0  bspathfinding/MovementDefines.h:208
extern float DEG_1_BGSHeadPart;
extern float fSmallAngleSpeedS_BGSHeadPart;

void init_Movement_Constants_fSmallAngleSpeedS_BGSHeadPart()
{
    fSmallAngleSpeedS_BGSHeadPart = DEG_1_BGSHeadPart;
}

// @f4 0x1429d3bc0  shared/tesforms/character/BGSHeadPart.cpp:32
namespace ns_init_sHeadPartFactory {
extern void* sHeadPartFactory;
extern void* ConcreteObjectFormFactory_BGSHeadPart_15_52_5_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sHeadPartFactory();
int atexit_atonexit(void (*apFunc)());

void init_sHeadPartFactory()
{
	IFormFactory_RegisterFormFactory(0xf, &sHeadPartFactory);
	sHeadPartFactory = ConcreteObjectFormFactory_BGSHeadPart_15_52_5_vftable;
	atexit_atonexit(atexit_sHeadPartFactory);
}
}   // namespace ns_init_sHeadPartFactory
