// src/f4staging/f4blk_140560000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BaseFormComponent.h"
#include <string.h>

// @f4 0x140566000
namespace f4m_140566000 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140566000(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140566000

// @f4 0x140566050
namespace f4m_140566050 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140566050(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140566050

// @f4 0x140566190
namespace f4m_140566190 {
// The BGSHeadPart vtables and the BaseFormComponent vtable.  src: RTTI
extern "C" uint8_t DAT_142cb4858[];
extern "C" uint8_t DAT_142cb4ab8[];
extern "C" uint8_t DAT_142cb4b08[];
extern "C" uint8_t DAT_142c4bf38[];

extern "C" void FUN_140566300(void* self);
extern "C" void FUN_141b41e60(void* string);
extern "C" void FUN_14072aa20(void* object);
extern "C" void FUN_14015fd60(void* model);
extern "C" void FUN_141b10fc0(void* size);
extern "C" void FUN_141b11250(void* allocator);
extern "C" void FUN_140052c90(void* swap);
extern "C" void FUN_141b427e0(void* fullName);
extern "C" void FUN_140152030(void* self);

// One TESModel subobject.  src: reasoned name
struct TESModel
{
    uint8_t m_auBytes[0x30];
};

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
    void* m_pField168;                     // 0x168
    uint8_t m_kName[8];                    // 0x170
};

// src: reasoned name — destroys a head part and its model subobjects.
void FUN_140566190(BGSHeadPart* self)
{
    self->m_pVtable = DAT_142cb4858;
    self->m_pFullNameVtable = DAT_142cb4ab8;
    self->m_pSwapVtable = DAT_142cb4b08;

    FUN_140566300(self);
    FUN_141b41e60(&self->m_kName);
    FUN_14072aa20(&self->m_pField168);

    TESModel* model = &self->m_akModels[3];
    for (int i = 2; i >= 0; --i)
    {
        --model;
        FUN_14015fd60(model);
    }
    FUN_14015fd60(&self->m_kModel);

    uint32_t* count = &self->m_uSize;
    if (self->m_kAllocator.data)
    {
        self->m_kAllocator.Deallocate();
        *count = 0;
    }
    FUN_141b10fc0(count);
    FUN_141b11250(&self->m_kAllocator);

    FUN_140052c90(&self->m_pSwapVtable);
    FUN_141b427e0((uint8_t*)self + 0x28);

    self->m_pFullNameVtable = DAT_142c4bf38;
    return FUN_140152030(self);
}
}   // namespace f4m_140566190

// @f4 0x140566280
namespace f4m_140566280 {
struct Cls_140566280 {
    uint8_t unk00[0x70];
    uint8_t unk70;
    uint32_t unk74;
    uint8_t unk78[0x18];
    void* unk90;
    uint8_t unk98[0xc0];
    void* unk158;
    void* unk160;
};

extern "C" void FUN_140566280(Cls_140566280* self)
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
}   // namespace f4m_140566280

// @f4 0x140566300
namespace f4m_140566300 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
};
class TESForm : public BaseFormComponent {
public:
    unsigned char formState[24];
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent*,TESForm*);
    virtual void CopyComponent(BaseFormComponent*);
    virtual void InitializeData();
    virtual void ClearData();
};
namespace BSResource { struct ID; }
class TESModel : public BaseFormComponent {
public:
    BSFixedString cModel;
    BSResource::ID* pTexturesA;
    BSResource::ID* pMaterialsA;
    unsigned int* pAddonsA;
    unsigned char uiNumTextures,uiNumTexturesSRGB,uiNumAddons,NumMaterials,cFlags;
    virtual void ClearDataComponent();
};
class TESModelTri : public TESModel {};
class TESCondition { public: void* head; void ClearAllConditionItems(); };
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
}   // namespace f4m_140566300

// @f4 0x1405668c0
namespace f4m_1405668c0 {
class TESFile;

// TESForm (flag-only header): the members used here, names from the shared map and the PDB layout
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

    void* pSourceFiles;         // 0x08 (TESFileContainer)
    uint32_t iFormFlags;        // 0x10
    uint32_t iFormID;           // 0x14
    uint8_t pad18[0x20 - 0x18];
};

class TESFullName : public BaseFormComponent
{
public:
    BSFixedString strFullName;   // 0x08
};

class TESModel : public BaseFormComponent
{
public:
    virtual const char* GetModel();                 // slot 7 (+0x38), src: reasoned name (unnamed in the map)
    virtual void SetModel(const char* apModel);     // slot 8 (+0x40)

    BSFixedString cModel;   // 0x08
    uint8_t pad10[0x30 - 0x10];
};

class BGSModelMaterialSwap : public TESModel
{
public:
    uint8_t pad30[0x40 - 0x30];
};

class TESModelTri : public TESModel
{
};

class BGSTextureSet : public TESForm
{
};

class BGSColorForm : public TESForm
{
};

class BGSListForm : public TESForm
{
};

class TESCondition
{
public:
    void InitItem(TESForm* apForm);   // 0x14072aae0

    void* pHead;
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
}   // namespace f4m_1405668c0

// @f4 0x140566bc0
namespace f4m_140566bc0 {
struct Record_140566bc0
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
    unsigned char unk1a;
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
    unsigned char unk58;
    unsigned char unk59;
    unsigned char unk5a;
    unsigned char unk5b;
    unsigned char unk5c;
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
};
bool FUN_140566bc0(const Record_140566bc0* record)
{
    return record->flag;
}
}   // namespace f4m_140566bc0

// @f4 0x140566bd0
namespace f4m_140566bd0 {
// Reasoned: sets or clears flag 1 of the byte at 0x70.
struct FUN_140566bd0_Object
{
    void FUN_140566bd0(bool on);

    uint8_t unk00[0x70];
    uint8_t flags; // 0x70
};

void FUN_140566bd0_Object::FUN_140566bd0(bool on)
{
    if (on)
        flags |= 1;
    else
        flags &= ~1;
}
}   // namespace f4m_140566bd0

// @f4 0x140566bf0
namespace f4m_140566bf0 {
struct FUN_140566bf0_Part;
int32_t FUN_1404b07c0(FUN_140566bf0_Part* part);

// Reasoned: whether the part (0x160) reports a non-negative result; true without one.
struct FUN_140566bf0_Object
{
    bool FUN_140566bf0() const;

    uint8_t             unk00[0x160];
    FUN_140566bf0_Part* part; // 0x160
};

bool FUN_140566bf0_Object::FUN_140566bf0() const
{
    if (part)
        return FUN_1404b07c0(part) >= 0;
    return true;
}
}   // namespace f4m_140566bf0

// @f4 0x140566c20
namespace f4m_140566c20 {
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
}   // namespace f4m_140566c20

// @f4 0x140566c50
namespace f4m_140566c50 {
// BGSHeadPart::GetUniqueHeadPartTypeAtIndex  // src: PDB 1.10.155
// Maps a compact index to the nth head-part type that is its own unique type.
unsigned int FUN_140566c50(unsigned int auiIndex)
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
}   // namespace f4m_140566c50

// @f4 0x140566ca0
namespace f4m_140566ca0 {
extern void* DAT_143713970[];

void* FUN_140566ca0(int32_t index)
{
    return DAT_143713970[index];
}
}   // namespace f4m_140566ca0

// @f4 0x140566cc0
namespace f4m_140566cc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_140566f40(void*);

void FUN_140566cc0(Object* apArg1)
{
    FUN_140566f40(&apArg1->m78);
}
}   // namespace f4m_140566cc0

// @f4 0x140566cd0
namespace f4m_140566cd0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140566cd0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140566cd0

// @f4 0x140566ce0
namespace f4m_140566ce0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140566ce0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140566ce0

// @f4 0x140566d60
namespace f4m_140566d60 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140566d60(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140566d60

// @f4 0x140566df0
namespace f4m_140566df0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140566df0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140566df0

// @f4 0x140566e10
namespace f4m_140566e10 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140566e10(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140566e10

// @f4 0x140566e60
namespace f4m_140566e60 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140566e60(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140566e60

// @f4 0x140566eb0
namespace f4m_140566eb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140566eb0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140566eb0

// @f4 0x140566f40
namespace f4m_140566f40 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140566f40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown140566f40Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown140566f40Iterator {
public:
    explicit Unknown140566f40Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140566f40Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140566f40Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown140566f40Item;

// A BSTArray of pointers on the heap allocator.
class Unknown140566f40Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown140566f40Item* T;

    Unknown140566f40Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown140566f40Iterator<const T>(first);
    }
    Unknown140566f40Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown140566f40Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown140566f40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown140566f40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        return FUN_141b10f40(this, functor, capacity, count, sizeof(T));
    }

    void FUN_140567900(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool FUN_140566f40(const Unknown140566f40Array* source, Unknown140566f40Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->FUN_140567900(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_140566f40
