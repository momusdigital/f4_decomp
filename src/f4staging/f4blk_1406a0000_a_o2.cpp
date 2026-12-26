// src/f4staging/f4blk_1406a0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>
#include <stdint.h>
#include <new>

// @f4 0x1406aa040
namespace f4m_1406aa040 {
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void FUN_1406aa040();  // vtable slot 1
    virtual void FUN_1406aa050();  // vtable slot 2
    virtual bool FUN_1406aa100();  // vtable slot 4
    virtual bool FUN_1406aa110();  // vtable slot 5
    virtual void FUN_1406aa120();  // vtable slot 6
    virtual void FUN_1406aa170();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataLocationWrapper::FUN_1406aa040()
{
}
}   // namespace f4m_1406aa040

// @f4 0x1406aa050
namespace f4m_1406aa050 {
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void FUN_1406aa040();  // vtable slot 1
    virtual void FUN_1406aa050();  // vtable slot 2
    virtual bool FUN_1406aa100();  // vtable slot 4
    virtual bool FUN_1406aa110();  // vtable slot 5
    virtual void FUN_1406aa120();  // vtable slot 6
    virtual void FUN_1406aa170();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataLocationWrapper::FUN_1406aa050()
{
}
}   // namespace f4m_1406aa050

// @f4 0x1406aa060
namespace f4m_1406aa060 {
// Forward declarations for callee functions
extern "C" void* FUN_140005480();  // BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance
extern "C" void* __fastcall FUN_140004370(void* manager, void* type_name);  // BSTFactoryManager::GetFactory

// IPackageData: base interface
struct IPackageData
{
    void** vtable;
};

// IAIWorldLocation: interface for AI world locations
struct IAIWorldLocation
{
    void** vtable;
};

// IBSTCreator: factory interface
struct IBSTCreator
{
    void** vtable;
};

// BGSPackageDataLocationWrapper: wraps an IAIWorldLocation pointer
struct BGSPackageDataLocationWrapper
{
    void** vtable;
    IAIWorldLocation* pLocation;  // src: PDB 1.10.155
};

// BGSPackageDataLocationWrapper::Copy  // src: PDB 1.10.155
void __fastcall FUN_1406aa060(BGSPackageDataLocationWrapper* thisPtr, const IPackageData* apSource)
{
    void** vtblThis = thisPtr->vtable;
    void* qTypeThis = ((void*(__fastcall*)(BGSPackageDataLocationWrapper*))vtblThis[11])(thisPtr);

    void** vtblSource = apSource->vtable;
    void* qTypeSource = ((void*(__fastcall*)(const IPackageData*))vtblSource[11])(apSource);

    if (*(void**)qTypeSource == *(void**)qTypeThis)
    {
        IAIWorldLocation* pLocation = thisPtr->pLocation;

        if (pLocation != nullptr)
        {
            void** vtblLoc = pLocation->vtable;
            void* typeName = ((void*(__fastcall*)(IAIWorldLocation*))vtblLoc[23])(pLocation);
            void* manager = FUN_140005480();
            void* factory = FUN_140004370(manager, typeName);

            if (factory != nullptr)
            {
                IBSTCreator* creator = (IBSTCreator*)factory;
                ((void(__fastcall*)(IBSTCreator*, IAIWorldLocation*))creator->vtable[2])(creator, pLocation);
            }
        }

        IAIWorldLocation* sourceLocation = ((const BGSPackageDataLocationWrapper*)apSource)->pLocation;
        thisPtr->pLocation = ((IAIWorldLocation*(__fastcall*)(IAIWorldLocation*))sourceLocation->vtable[1])(sourceLocation);
    }
}
}   // namespace f4m_1406aa060

// @f4 0x1406aa100
namespace f4m_1406aa100 {
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void FUN_1406aa040();  // vtable slot 1
    virtual void FUN_1406aa050();  // vtable slot 2
    virtual bool FUN_1406aa100();  // vtable slot 4
    virtual bool FUN_1406aa110();  // vtable slot 5
    virtual void FUN_1406aa120();  // vtable slot 6
    virtual void FUN_1406aa170();  // vtable slot 9
};

// Always answers true for this class.
bool BGSPackageDataLocationWrapper::FUN_1406aa100()
{
    return true;
}
}   // namespace f4m_1406aa100

// @f4 0x1406aa110
namespace f4m_1406aa110 {
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void FUN_1406aa040();  // vtable slot 1
    virtual void FUN_1406aa050();  // vtable slot 2
    virtual bool FUN_1406aa100();  // vtable slot 4
    virtual bool FUN_1406aa110();  // vtable slot 5
    virtual void FUN_1406aa120();  // vtable slot 6
    virtual void FUN_1406aa170();  // vtable slot 9
};

// Always answers true for this class.
bool BGSPackageDataLocationWrapper::FUN_1406aa110()
{
    return true;
}
}   // namespace f4m_1406aa110

// @f4 0x1406aa120
namespace f4m_1406aa120 {
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void FUN_1406aa040();  // vtable slot 1
    virtual void FUN_1406aa050();  // vtable slot 2
    virtual bool FUN_1406aa100();  // vtable slot 4
    virtual bool FUN_1406aa110();  // vtable slot 5
    virtual void FUN_1406aa120();  // vtable slot 6
    virtual void FUN_1406aa170();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataLocationWrapper::FUN_1406aa120()
{
}
}   // namespace f4m_1406aa120

// @f4 0x1406aa130
namespace f4m_1406aa130 {
class PinnedArrayAllocator;
void FUN_1400011b0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_1406aa130();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_1406aa130()
{
    FUN_1400011b0(allocator);
}
}   // namespace f4m_1406aa130

// @f4 0x1406aa140
namespace f4m_1406aa140 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

unsigned __int64 FUN_140001250(unsigned __int64);

void FUN_1406aa140(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = FUN_140001250(auiArg1);
	unsigned __int64 v0 = r0;
	apThis->u8 = v0;
}
}   // namespace f4m_1406aa140

// @f4 0x1406aa170
namespace f4m_1406aa170 {
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void FUN_1406aa040();  // vtable slot 1
    virtual void FUN_1406aa050();  // vtable slot 2
    virtual bool FUN_1406aa100();  // vtable slot 4
    virtual bool FUN_1406aa110();  // vtable slot 5
    virtual void FUN_1406aa120();  // vtable slot 6
    virtual void FUN_1406aa170();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataLocationWrapper::FUN_1406aa170()
{
}
}   // namespace f4m_1406aa170

// @f4 0x1406aa180
namespace f4m_1406aa180 {
extern "C" int FUN_14006e490(void* bsString, const char* format, ...);
extern "C" const char* FUN_141b41fe0(void* self);
extern "C" const char DAT_142ceec70[];

struct Obj_1406aa180 {
    uint64_t unk00;
    void* inner;
};

extern "C" int FUN_1406aa180(Obj_1406aa180* self, void* bsString)
{
    void* inner = self->inner;
    void** vtbl = *reinterpret_cast<void***>(inner);
    const char* name = reinterpret_cast<const char* (*)(void*)>(vtbl[0xB8 / 8])(inner);
    const char* resolved = FUN_141b41fe0(const_cast<char*>(name));
    return FUN_14006e490(bsString, DAT_142ceec70, resolved);
}
}   // namespace f4m_1406aa180

// @f4 0x1406aa1c0
namespace f4m_1406aa1c0 {
class BSFixedString;
extern BSFixedString DAT_145a02fd8;

class BGSPackageDataLocationWrapper {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the class. The static fixed string names the package data type.
const BSFixedString& BGSPackageDataLocationWrapper::GetTypeName() const
{
    return DAT_145a02fd8;
}
}   // namespace f4m_1406aa1c0

// @f4 0x1406aa1d0
namespace f4m_1406aa1d0 {
// FUN_1406aa1d0: calls virtual function 1 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1406aa1d0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Object_1406aa1d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1406aa1d0* inner;  // 10

    void FUN_1406aa1d0();
};

void Object_1406aa1d0::FUN_1406aa1d0()
{
    inner->Unk01();
}
}   // namespace f4m_1406aa1d0

// @f4 0x1406aa1f0
namespace f4m_1406aa1f0 {
class BGSPackageDataLocationWrapper;

int FUN_1406aa1f0(const BGSPackageDataLocationWrapper*)
{
    return 0;
}
}   // namespace f4m_1406aa1f0

// @f4 0x1406aa200
namespace f4m_1406aa200 {
class FUN_1406aa200_Handler
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();    virtual bool Handle(void* value); // 0x28
};

// Reasoned: asks the handler at 0x10 (false without one; the first argument is not used).
struct FUN_1406aa200_Owner
{
    bool FUN_1406aa200(void* unused, void* value);

    uint8_t                 unk00[0x10];
    FUN_1406aa200_Handler* handler; // 0x10
};

bool FUN_1406aa200_Owner::FUN_1406aa200(void* unused, void* value)
{
    if (handler)
        return handler->Handle(value);
    return false;
}
}   // namespace f4m_1406aa200

// @f4 0x1406aa220
namespace f4m_1406aa220 {
extern void* DAT_145a02fd8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a02fd8.
void* FUN_1406aa220()
{
    return &DAT_145a02fd8;
}
}   // namespace f4m_1406aa220

// @f4 0x1406aa230
namespace f4m_1406aa230 {
void FUN_140729bc0(void* selector);

// src: RTTI (BGSPackageDataTargetSelector, virtual slot 10)
class BGSPackageDataTargetSelector
{
public:
    char pad00[0x10];
    void* selector;   // 0x10

    void FUN_1406aa230();
};

// Forwards to FUN_140729bc0 for the selector, when there is one.
void BGSPackageDataTargetSelector::FUN_1406aa230()
{
    if (selector)
        FUN_140729bc0(selector);
}
}   // namespace f4m_1406aa230

// @f4 0x1406aa250
namespace f4m_1406aa250 {
// src: RTTI .?AVBGSPackageDataTargetSelector@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataTargetSelector {
public:
    virtual void FUN_1406aa250();  // vtable slot 7
    virtual void FUN_1406aa260();  // vtable slot 8
    virtual void FUN_1406aa270();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataTargetSelector::FUN_1406aa250()
{
}
}   // namespace f4m_1406aa250

// @f4 0x1406aa260
namespace f4m_1406aa260 {
// src: RTTI .?AVBGSPackageDataTargetSelector@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataTargetSelector {
public:
    virtual void FUN_1406aa250();  // vtable slot 7
    virtual void FUN_1406aa260();  // vtable slot 8
    virtual void FUN_1406aa270();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataTargetSelector::FUN_1406aa260()
{
}
}   // namespace f4m_1406aa260

// @f4 0x1406aa270
namespace f4m_1406aa270 {
// src: RTTI .?AVBGSPackageDataTargetSelector@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataTargetSelector {
public:
    virtual void FUN_1406aa250();  // vtable slot 7
    virtual void FUN_1406aa260();  // vtable slot 8
    virtual void FUN_1406aa270();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataTargetSelector::FUN_1406aa270()
{
}
}   // namespace f4m_1406aa270

// @f4 0x1406aa280
namespace f4m_1406aa280 {
class TESFile;

struct PACK_TARG_FILE_ALT
{
    uint32_t uiField00;
    uint32_t uiField04;
    uint32_t uiField08;
};

struct PACK_TARG_FILE
{
    uint32_t uiField00;
    uint32_t uiField04;
    uint32_t uiField08;
    uint32_t uiField0C;
};

struct PackageTarget
{
    uint64_t uiField00;
    uint64_t uiField08;
    uint64_t uiField10;
};

extern "C" uint32_t FUN_1401316e0(TESFile* apFile);
extern "C" bool FUN_140131730(TESFile* apFile);
extern "C" bool FUN_1401317f0(TESFile* apFile, void* apData, uint32_t auiSize);
extern "C" PackageTarget* FUN_140729220(PackageTarget* apTarget, PACK_TARG_FILE* apData);
extern "C" PackageTarget* FUN_140729300(PackageTarget* apTarget, PACK_TARG_FILE_ALT* apData);
extern "C" void FUN_1407293e0(PackageTarget* apTarget);

class BGSPackageDataTargetSelector
{
public:
    virtual void InternalLoad(TESFile* apFile);

    void* pReserved08;
    PackageTarget* pTarget;
};

// src: PC_PDB_2019 0x1406aa280
void BGSPackageDataTargetSelector::InternalLoad(TESFile* apFile)
{
    uint32_t eChunk = FUN_1401316e0(apFile);
    if (eChunk == 0x41445450)
    {
        PACK_TARG_FILE_ALT kData;
        memset(&kData, 0, sizeof(kData));
        FUN_1401317f0(apFile, &kData, sizeof(kData));
        FUN_140131730(apFile);
        PackageTarget kTemp;
        *pTarget = *FUN_140729300(&kTemp, &kData);
        FUN_1407293e0(&kTemp);
    }
    else if (eChunk == 0x54445450)
    {
        PACK_TARG_FILE kData;
        memset(&kData, 0, sizeof(kData));
        FUN_1401317f0(apFile, &kData, sizeof(kData));
        FUN_140131730(apFile);
        PackageTarget kTemp;
        *pTarget = *FUN_140729220(&kTemp, &kData);
        FUN_1407293e0(&kTemp);
    }
}
}   // namespace f4m_1406aa280

// @f4 0x1406aa350
namespace f4m_1406aa350 {
struct ValueInterface {
  void *methods;
};
struct ReferenceBase {
  void *methods;
};
struct ReferenceValue : ReferenceBase, ValueInterface {};
struct Factory {
  virtual void destroy() = 0;
  virtual ValueInterface *getValue() = 0;
};
struct Binding {
  const char *key;
  Factory *factory;
  Binding *next;
};
extern void FUN_141b10830(unsigned *, const char *, unsigned);
struct Registry {
  void *allocator;
  unsigned state, capacity, freeCount, nextFree;
  Binding *sentinel;
  Binding localBuckets[256];
  Binding *entries;
  Binding *find(const char *const &key) {
    unsigned hash;
    FUN_141b10830(&hash, key, 0);
    if (entries) {
      Binding *entry = entries + (hash & (capacity - 1));
      if (entry && entry->next) {
        while (entry && entry->key != key) {
          entry = entry->next;
          if (!entry || entry == sentinel)
            return 0;
        }
        return entry;
      }
    }
    return 0;
  }
  bool locate(const char *const &key, Binding *&result) {
    result = find(key);
    return result != 0;
  }
  void lookup(const char *const &key, ValueInterface *&result) {
    Binding *entry = 0;
    locate(key, entry);
    if (entry && entry->factory)
      result = entry->factory->getValue();
  }
};
extern Registry *FUN_1406a90b0();
extern const char *DAT_145a02fa8, *DAT_145a02fc0, *DAT_145a02fb0,
    *DAT_145a02fb8;
struct ValueList {
  void *state[4];
  void FUN_1406a6b70();
  void FUN_1406a6b90();
  void FUN_1406a7320(void *, unsigned char);
  void FUN_1406a7660();
};
void UnitTestBGSPackageDataFactory() {
  ValueList list;
  list.FUN_1406a6b70();
  ValueInterface *value = 0;
  FUN_1406a90b0()->lookup(DAT_145a02fa8, value);
  ReferenceValue *reference = static_cast<ReferenceValue *>(value);
  list.FUN_1406a7320(static_cast<ValueInterface *>(reference), 255);
  ValueInterface *integer = 0;
  FUN_1406a90b0()->lookup(DAT_145a02fc0, integer);
  list.FUN_1406a7320(integer, 255);
  ValueInterface *number = 0;
  FUN_1406a90b0()->lookup(DAT_145a02fb0, number);
  list.FUN_1406a7320(number, 255);
  ValueInterface *boolean = 0;
  FUN_1406a90b0()->lookup(DAT_145a02fb8, boolean);
  list.FUN_1406a7320(boolean, 255);
  list.FUN_1406a7660();
  list.FUN_1406a6b90();
}
}   // namespace f4m_1406aa350

// @f4 0x1406aa600
namespace f4m_1406aa600 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406aa600(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406aa600

// @f4 0x1406aa680
namespace f4m_1406aa680 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406aa680(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406aa680

// @f4 0x1406aa730
namespace f4m_1406aa730 {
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

bool FUN_1406aa730(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406aa730

// @f4 0x1406aa780
namespace f4m_1406aa780 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406aa780(ManagedObject* const& object)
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
}   // namespace f4m_1406aa780

// @f4 0x1406aa800
namespace f4m_1406aa800 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406aa800(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406aa800

// @f4 0x1406aa820
namespace f4m_1406aa820 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406aa820(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406aa820

// @f4 0x1406aa8b0
namespace f4m_1406aa8b0 {
class TESForm;
class FormEntryArray;

struct FormEntry1406aa8b0 {
    TESForm* form;
};

struct FormTypeCollector1406aa8b0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1406aa8b0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1406aa8b0(FormTypeCollector1406aa8b0* collector, const FormEntry1406aa8b0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1406aa8b0

// @f4 0x1406aa8f0
namespace f4m_1406aa8f0 {
void FUN_1400115b0(void* object);

struct Holder_1406aa8f0
{
    void* object; // 0x00
};

struct Visitor_1406aa8f0
{
    uint32_t FUN_1406aa8f0();

    Holder_1406aa8f0* holder; // 0x00
};

// Processes the held object; always asks to continue.
uint32_t Visitor_1406aa8f0::FUN_1406aa8f0()
{
    FUN_1400115b0(holder->object);
    return 1;
}
}   // namespace f4m_1406aa8f0

// @f4 0x1406aa930
namespace f4m_1406aa930 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1406aa930(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406aa930

// @f4 0x1406aa990
namespace f4m_1406aa990 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1406aa990
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1406aa990* m_next;     // 10

	ScatterEntry_1406aa990(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1406aa990* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_1406ad240(ScatterEntry_1406aa990* a_entry, ScatterEntry_1406aa990* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1406aa990
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1406aa990* m_eolPtr;   // 10

	ScatterEntry_1406aa990* FUN_1406ada40(ScatterEntry_1406aa990* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1406aa990* Find(ScatterEntry_1406aa990* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1406aa990* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_1406aa990(ScatterEntry_1406aa990* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1406aa990::FUN_1406aa990(ScatterEntry_1406aa990* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1406aa990* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1406aa990(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1406aa990* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1406aa990* freeEntry = FUN_1406ada40(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1406aa990* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_1406ad240(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1406aa990* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1406aa990), entry, sizeof(ScatterEntry_1406aa990));
						prev->m_next = freeEntry;
						FUN_1406ad240(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1406aa990

// @f4 0x1406aab00
namespace f4m_1406aab00 {
// FUN_1406aab00: inserts a string key and its value into a scatter table that keeps its entries in a fixed block
// inside the table, growing the table until the insertion succeeds. The key is hashed by its string pointer.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const BSFixedString& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key.pData, 0);
    return hash;
}

// A BSTScatterTable with a fixed in-place allocator (field names after CommonLibF4); a private stand-in until
// include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        BSFixedString key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool FUN_1406aa990(Entry* table, uint32_t hash, const BSFixedString& key, const uint64_t& value, bool& flag);
    void FUN_1406ae060();  // grows the table
    void FUN_1406aab00(const BSFixedString& key, const uint64_t& value, bool& flag);

    unsigned char unknown000[0x1818];
    Entry* entries;
};

void ScatterTable::FUN_1406aab00(const BSFixedString& key, const uint64_t& value, bool& flag)
{
    uint32_t hash = HashKey(key);
    while (!FUN_1406aa990(entries, hash, key, value, flag))
        FUN_1406ae060();
}
}   // namespace f4m_1406aab00

// @f4 0x1406aaba0
namespace f4m_1406aaba0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataBool, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceeeb0;
// vtable of AutoRegisterCreator<BGSPackageDataBool, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceeed0;

class BSFixedString;

void* FUN_1406a90b0();
void FUN_1406ae290(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataBool, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataBool(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceeeb0;
    const void* self = creator;
    FUN_1406ae290(static_cast<char*>(FUN_1406a90b0()) + 8, key, &self);
    *creator = &DAT_142ceeed0;
    return creator;
}
}   // namespace f4m_1406aaba0

// @f4 0x1406aabf0
namespace f4m_1406aabf0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataFloat, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceedf0;
// vtable of AutoRegisterCreator<BGSPackageDataFloat, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceee10;

class BSFixedString;

void* FUN_1406a90b0();
void FUN_1406ae290(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataFloat, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataFloat(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceedf0;
    const void* self = creator;
    FUN_1406ae290(static_cast<char*>(FUN_1406a90b0()) + 8, key, &self);
    *creator = &DAT_142ceee10;
    return creator;
}
}   // namespace f4m_1406aabf0

// @f4 0x1406aac40
namespace f4m_1406aac40 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataInt, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceee50;
// vtable of AutoRegisterCreator<BGSPackageDataInt, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceee70;

class BSFixedString;

void* FUN_1406a90b0();
void FUN_1406ae290(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataInt, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataInt(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceee50;
    const void* self = creator;
    FUN_1406ae290(static_cast<char*>(FUN_1406a90b0()) + 8, key, &self);
    *creator = &DAT_142ceee70;
    return creator;
}
}   // namespace f4m_1406aac40

// @f4 0x1406aac90
namespace f4m_1406aac90 {
struct FixedString;
struct Creator
{
    const void* dispatch;
};

struct CreatorTable;
struct FactoryManager
{
    void* dispatch;
    CreatorTable* Table()
    {
        return reinterpret_cast<CreatorTable*>(this + 1);
    }
};

extern const void* DAT_142ceecd0;
extern const void* DAT_142ceecf0;
FactoryManager* FUN_1406a90b0();
void FUN_1406ae290(CreatorTable* table, const FixedString* name, Creator* const* creator);

Creator* FUN_1406aac90(Creator* creator, const FixedString* name)
{
    creator->dispatch = &DAT_142ceecd0;
    Creator* registration = creator;
    FactoryManager* manager = FUN_1406a90b0();
    FUN_1406ae290(manager->Table(), name, &registration);
    creator->dispatch = &DAT_142ceecf0;
    return creator;
}
}   // namespace f4m_1406aac90

// @f4 0x1406aace0
namespace f4m_1406aace0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceef10;
// vtable of AutoRegisterCreator<BGSPackageDataLocationWrapper, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceef30;

class BSFixedString;

void* FUN_1406a90b0();
void FUN_1406ae290(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataLocationWrapper, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataLocationWrapper(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceef10;
    const void* self = creator;
    FUN_1406ae290(static_cast<char*>(FUN_1406a90b0()) + 8, key, &self);
    *creator = &DAT_142ceef30;
    return creator;
}
}   // namespace f4m_1406aace0

// @f4 0x1406aad30
namespace f4m_1406aad30 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRefOLD, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceed90;
// vtable of AutoRegisterCreator<BGSPackageDataRefOLD, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceedb0;

class BSFixedString;

void* FUN_1406a90b0();
void FUN_1406ae290(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataRefOLD, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataRefOLD(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceed90;
    const void* self = creator;
    FUN_1406ae290(static_cast<char*>(FUN_1406a90b0()) + 8, key, &self);
    *creator = &DAT_142ceedb0;
    return creator;
}
}   // namespace f4m_1406aad30

// @f4 0x1406aad80
namespace f4m_1406aad80 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTargetSelector, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceed30;
// vtable of AutoRegisterCreator<BGSPackageDataTargetSelector, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceed50;

class BSFixedString;

void* FUN_1406a90b0();
void FUN_1406ae290(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataTargetSelector, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataTargetSelector(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceed30;
    const void* self = creator;
    FUN_1406ae290(static_cast<char*>(FUN_1406a90b0()) + 8, key, &self);
    *creator = &DAT_142ceed50;
    return creator;
}
}   // namespace f4m_1406aad80

// @f4 0x1406aadd0
namespace f4m_1406aadd0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataBool, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceeeb0;

class BSFixedString;

void* FUN_1406a90b0();
void FUN_1406ae290(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataBool, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataBool(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceeeb0;
    const void* self = creator;
    FUN_1406ae290(static_cast<char*>(FUN_1406a90b0()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406aadd0

// @f4 0x1406aae20
namespace f4m_1406aae20 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataFloat, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceedf0;

class BSFixedString;

void* FUN_1406a90b0();
void FUN_1406ae290(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataFloat, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataFloat(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceedf0;
    const void* self = creator;
    FUN_1406ae290(static_cast<char*>(FUN_1406a90b0()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406aae20

// @f4 0x1406aae70
namespace f4m_1406aae70 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataInt, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceee50;

class BSFixedString;

void* FUN_1406a90b0();
void FUN_1406ae290(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataInt, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataInt(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceee50;
    const void* self = creator;
    FUN_1406ae290(static_cast<char*>(FUN_1406a90b0()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406aae70

// @f4 0x1406aaec0
namespace f4m_1406aaec0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocation, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceecd0;

class BSFixedString;

void* FUN_1406a90b0();
void FUN_1406ae290(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocation, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataLocation(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceecd0;
    const void* self = creator;
    FUN_1406ae290(static_cast<char*>(FUN_1406a90b0()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406aaec0

// @f4 0x1406aaf10
namespace f4m_1406aaf10 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceef10;

class BSFixedString;

void* FUN_1406a90b0();
void FUN_1406ae290(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataLocationWrapper(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceef10;
    const void* self = creator;
    FUN_1406ae290(static_cast<char*>(FUN_1406a90b0()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406aaf10

// @f4 0x1406aaf60
namespace f4m_1406aaf60 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRefOLD, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceed90;

class BSFixedString;

void* FUN_1406a90b0();
void FUN_1406ae290(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRefOLD, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataRefOLD(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceed90;
    const void* self = creator;
    FUN_1406ae290(static_cast<char*>(FUN_1406a90b0()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406aaf60

// @f4 0x1406aafb0
namespace f4m_1406aafb0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTargetSelector, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceed30;

class BSFixedString;

void* FUN_1406a90b0();
void FUN_1406ae290(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTargetSelector, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataTargetSelector(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceed30;
    const void* self = creator;
    FUN_1406ae290(static_cast<char*>(FUN_1406a90b0()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406aafb0
