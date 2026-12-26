// src/f4staging/f4blk_140050000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "TESForm.h"

// @f4 0x140054060
namespace f4m_140054060 {
class BGSModelMaterialSwap;

BGSModelMaterialSwap* FUN_140054060(BGSModelMaterialSwap* self)
{
    return self;
}
}   // namespace f4m_140054060

// @f4 0x140054070
namespace f4m_140054070 {
struct Object_140054070
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t FUN_140054070(const Object_140054070* object)
{
    return object->value;
}
}   // namespace f4m_140054070

// @f4 0x140054080
namespace f4m_140054080 {
struct RuntimeBitMaskOwner;

// src: reasoned name; tests the selected bit of the runtime mask.
bool HasSelectedRuntimeMaskBit(const RuntimeBitMaskOwner* object, uint32_t index)
{
    const uint64_t* mask = reinterpret_cast<const uint64_t*>(
        reinterpret_cast<const uint8_t*>(object) + 0x30);
    return (*mask & (uint64_t(1) << index)) > 0;
}
}   // namespace f4m_140054080

// @f4 0x1400540a0
namespace f4m_1400540a0 {
const char* FUN_141b41fe0(const BSFixedString* string);

class BGSModelMaterialSwap
{
public:
    const char* FUN_1400540a0() const;

private:
    const void* vtable;
    BSFixedString model;
};

const char* BGSModelMaterialSwap::FUN_1400540a0() const
{
    return FUN_141b41fe0(&model);
}
}   // namespace f4m_1400540a0

// @f4 0x1400540b0
namespace f4m_1400540b0 {
extern __declspec(thread) uint8_t DAT_146a8c6f9;

// src: reasoned name; reads the thread-local instance flag.
uint8_t GetThreadLocalInstanceFlag()
{
    return DAT_146a8c6f9;
}
}   // namespace f4m_1400540b0

// @f4 0x1400540d0
namespace f4m_1400540d0 {
struct Record_1400540d0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char FUN_1400540d0(const Record_1400540d0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 14);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1400540d0

// @f4 0x1400540e0
namespace f4m_1400540e0 {
struct Object_1400540e0
{
    uint8_t unk00[0x58];
    uint64_t value; // 0x58
};

// Returns the 64-bit field at offset 0x58.
uint64_t FUN_1400540e0(const Object_1400540e0* object)
{
    return object->value;
}
}   // namespace f4m_1400540e0

// @f4 0x1400540f0
namespace f4m_1400540f0 {
struct Node {
    void* f0;
    Node* next;
};

class Iface {
public:
    virtual void a() {}
    virtual void b() {}
    virtual Node* getParent() { return 0; }
};

bool FUN_1400540f0(Iface* self, Iface* target)
{
    Node* p = self->getParent();
    while (p) {
        if ((Iface*)p == target)
            return true;
        p = p->next;
    }
    return false;
}
}   // namespace f4m_1400540f0

// @f4 0x140054130
namespace f4m_140054130 {
struct Node {
    void* f0;
    Node* next;
};

class Iface {
public:
    virtual void a() {}
    virtual void b() {}
    virtual Node* getParent() { return 0; }
};

bool FUN_140054130(Iface* target, Iface* self)
{
    if (!self)
        return false;
    Node* p = self->getParent();
    while (p) {
        if ((Iface*)p == target)
            return true;
        p = p->next;
    }
    return false;
}
}   // namespace f4m_140054130

// @f4 0x140054170
namespace f4m_140054170 {
class BSLightingShaderProperty;

// A shader material: a count at 0x30 that must be 0 for the material to apply.  src: modding community (F4SE BSShaderMaterial)
class BSShaderMaterial {
public:
    char unk00[0x30];
    uint32_t unk30;
};

void FUN_1427bc560(BSLightingShaderProperty* property, BSShaderMaterial* material, bool unk);

// A lighting shader property: its material at 0x58.  src: modding community (F4SE BSLightingShaderProperty)
class BSLightingShaderProperty {
public:
    bool ApplyMaterial();

    char unk00[0x58];
    BSShaderMaterial* shaderMaterial;
};

// Sets the property's own material on it again when the material is free to apply.  src: modding community (F4SE 0.6.23)
bool BSLightingShaderProperty::ApplyMaterial()
{
    BSShaderMaterial* material = shaderMaterial;
    bool apply = material->unk30 == 0;
    if (apply) {
        FUN_1427bc560(this, material, true);
    }
    return apply;
}
}   // namespace f4m_140054170

// @f4 0x1400541c0
namespace f4m_1400541c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_1400541c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_1400541c0* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_1400541c0 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_1400541c0* head;         // +0x08
    LinkNode_1400541c0** tail;        // +0x10 slot the next node is linked into
};

void FUN_1400541c0(LinkQueue_1400541c0* queue, LinkNode_1400541c0* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_1400541c0

// @f4 0x140054320
namespace f4m_140054320 {
uintptr_t FUN_140054320(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const uintptr_t*>(data + 0x138);
}
}   // namespace f4m_140054320

// @f4 0x140054330
namespace f4m_140054330 {
struct Object_140054330
{
    uint8_t unk00[0x58];
    uint64_t value; // 0x58
};

// Returns the 64-bit field at offset 0x58.
uint64_t FUN_140054330(const Object_140054330* object)
{
    return object->value;
}
}   // namespace f4m_140054330

// @f4 0x140054340
namespace f4m_140054340 {
struct PendingNode;

// One per-frame pending list (24 bytes).
struct PendingQueue
{
    uint32_t lock;
    uint32_t unk04;
    PendingNode* head;
    PendingNode** tailLink;
};

// Ring of 32 per-frame queues followed by the current frame index.
struct PendingRing
{
    PendingQueue queues[32];
    uint32_t frame;
};

void FUN_1400541c0(PendingQueue* queue, PendingNode* node);

struct PendingOwner
{
    PendingRing& GetRing() { return *reinterpret_cast<PendingRing*>(reinterpret_cast<uint8_t*>(this) + 0x100600); }

    void FUN_140054340(PendingNode* node);
};

// Queues the node on the previous frame's list.
void PendingOwner::FUN_140054340(PendingNode* node)
{
    PendingRing& ring = GetRing();
    uint32_t previous = ring.frame + 31;
    const uint32_t* index = &previous;
    FUN_1400541c0(&ring.queues[*index & 31], node);
}
}   // namespace f4m_140054340

// @f4 0x140054360
namespace f4m_140054360 {
class BSShaderData;

namespace BSResource {

struct EntryBase {
    uint8_t unk00[0x10];
};

template <class T, class Args>
class Entry : public EntryBase {
};

template <class T>
class EntryDB;

template <class DBT, class DB>
struct EntryDBTraits {
    struct CArgs {
        uint32_t uiFlags;
    };
    typedef Entry<typename DBT::ValueType, CArgs> EntryType;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);

    uint8_t unk00[0x10];
};

template <class T>
class EntryQueue {
public:
    void Push(T* apEntry);

    T* pHead;
    T* pTail;
    uint64_t uiCount;
};

template <class T, unsigned int N>
class EntryBucketQueue {
public:
    // Queues the entry in the bucket of the previous frame.
    void PushPrevious(T* apEntry)
    {
        uint32_t previous = uiCurrent + (N - 1);
        const uint32_t* index = &previous;
        Queues[*index & (N - 1)].Push(apEntry);
    }

    EntryQueue<T> Queues[N];
    uint32_t uiCurrent;
};

}

namespace BSMaterialDB {
struct DBTraits {
    typedef BSShaderData* ValueType;
};
}

namespace BSResource {

template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil {
    typedef typename Traits::EntryType EntryType;

    void Release(EntryType* apEntry);

    uint8_t unk10[0x100600 - 0x10];
    EntryBucketQueue<EntryType, 32> ReleaseQueue;      // 0x100600
};

// src: PC_PDB_2019 0x140054360
template <>
void EntryDBBase<EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> > >::Release(EntryType* apEntry)
{
    if (EntryDBBaseUtil::ReleaseEntryAction(apEntry))
        ReleaseQueue.PushPrevious(apEntry);
}

}
}   // namespace f4m_140054360

// @f4 0x1400543b0
namespace f4m_1400543b0 {
// src: PDB 1.10.155
struct BSMaterialEntry;

// One bucket of the release queue.
struct BSMaterialReleaseQueue
{
    struct Bucket
    {
        BSSpinLock Lock;          // 0x00
        unsigned int uiPad08;     // 0x08
        unsigned int uiPad0C;     // 0x0C
        BSMaterialEntry* pWrite;  // 0x10
    };

    Bucket Buckets[32];             // 0x000
    volatile unsigned int uiStep;   // 0x300
};

// src: PDB 1.10.155
struct BSMaterialDB
{
    unsigned char m_Pad0000[0x100700];
    BSMaterialReleaseQueue ReleaseQueue;  // 0x100700
};

extern BSMaterialDB* DAT_1458cf070;   // material entry database singleton
extern char FUN_141b6e100(BSMaterialEntry* apEntry);                                   // release action
extern void FUN_1400541c0(BSMaterialReleaseQueue::Bucket* apBucket, BSMaterialEntry* apEntry);

// Releases a reference to a material entry: the entry is returned to the release action and, when that hands it
// back, it is queued on the release bucket selected by the rotating step counter.
// BSResource::RHandleType<BSResource::Entry<...> >::Release  // src: PDB 1.10.155
void FUN_1400543b0(BSMaterialEntry* apEntry)
{
    if (apEntry != nullptr)
    {
        BSMaterialDB* pDB = DAT_1458cf070;
        if (FUN_141b6e100(apEntry))
        {
            unsigned int uiIndex = pDB->ReleaseQueue.uiStep + 31;
            uiIndex &= 0x1F;
            FUN_1400541c0(&pDB->ReleaseQueue.Buckets[uiIndex], apEntry);
        }
    }
}
}   // namespace f4m_1400543b0

// @f4 0x1400544c0
namespace f4m_1400544c0 {
class BGSNativeTerminalForm;
extern void (*DAT_142c4c400)(BGSNativeTerminalForm*);
class BGSNativeTerminalForm {
public:
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();

};

// src: RTTI for BGSNativeTerminalForm; initializes the component state.
BGSNativeTerminalForm::BGSNativeTerminalForm()
{
    DAT_142c4c400(this);
}
}   // namespace f4m_1400544c0

// @f4 0x1400544f0
namespace f4m_1400544f0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
};


void FUN_1400544f0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s3();
    return;
}
}   // namespace f4m_1400544f0

// @f4 0x140054500
namespace f4m_140054500 {
void FUN_140054500(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_140054500

// @f4 0x140054510
namespace f4m_140054510 {
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401549f0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436ce3b0[];
extern unsigned char DAT_1436cb140[];

void FUN_140054510(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    outputValue1 = value61;
    if (!(value61 == 0)) {
        if (!(arg2 == 0)) {
            const uint64_t callResult341 = FUN_140153690(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            FUN_1401549f0(reinterpret_cast<uintptr_t>(&outputValue1), callResult341);
            const uint32_t value521 = outputValue1;
            const uint64_t callResult561 = FUN_140152c90(value521);
            const uint64_t callResult881 = FUN_142936c62(callResult561, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436ce3b0), 0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult881;
            if (!(callResult881 != 0)) {
                *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult881;
            }
        }
    }
}
}   // namespace f4m_140054510

// @f4 0x140054590
namespace f4m_140054590 {
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436ce380[];
extern unsigned char DAT_1436cdee8[];

void FUN_140054590(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_142936c62(arg2, 0, reinterpret_cast<uintptr_t>(DAT_1436cdee8), reinterpret_cast<uintptr_t>(DAT_1436ce380), 0);
    if (callResult1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value2;
    return;
}
}   // namespace f4m_140054590

// @f4 0x1400545e0
namespace f4m_1400545e0 {
struct FormComponent {
    virtual void Initialize();
    virtual uint32_t GetComponentType() const;
};

struct NativeTerminalForm : FormComponent {
    void* terminal;
    void FUN_1400545e0(const FormComponent* source);
};

void NativeTerminalForm::FUN_1400545e0(const FormComponent* source)
{
    if (source) {
        const uint32_t sourceType = source->GetComponentType();
        if (sourceType == GetComponentType())
            terminal = static_cast<const NativeTerminalForm*>(source)->terminal;
    }
}
}   // namespace f4m_1400545e0

// @f4 0x140054650
namespace f4m_140054650 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140054650(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140054650

// @f4 0x1400546d0
namespace f4m_1400546d0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400546d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400546d0

// @f4 0x140054780
namespace f4m_140054780 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140054780(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140054780

// @f4 0x1400547d0
namespace f4m_1400547d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400547d0(ManagedObject* const& object)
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
}   // namespace f4m_1400547d0

// @f4 0x140054850
namespace f4m_140054850 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140054850(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140054850

// @f4 0x140054870
namespace f4m_140054870 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140054870(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140054870

// @f4 0x1400548c0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSTerminal_DEFINED")
namespace f4m_1400548c0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSTerminal_DEFINED
#define F4_FORM_REFERENCE_BGSTerminal_DEFINED
class BGSTerminal : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_1400548c0(FormReference<BGSTerminal>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSTerminal*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1400548c0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSTerminal_DEFINED")

// @f4 0x140054950
namespace f4m_140054950 {
class BGSTerminal : public TESForm
{
};

TESForm* FUN_140152c90(uint32_t formID);

// Looks up the form by ID and returns it when it is a terminal.
BGSTerminal* FUN_140054950(void* self, const uint32_t* formID)
{
    return dynamic_cast<BGSTerminal*>(FUN_140152c90(*formID));
}
}   // namespace f4m_140054950

// @f4 0x140054980
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_140054980 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* FUN_140054980(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140054980
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x1400549d0
namespace f4m_1400549d0 {
class BGSNativeTerminalForm;

unsigned int FUN_1400549d0(const BGSNativeTerminalForm*)
{
    return 0x52544e43u;
}
}   // namespace f4m_1400549d0

// @f4 0x1400549e0
namespace f4m_1400549e0 {
class BGSPreviewTransform;

class BGSPreviewTransform {
public:
    BGSPreviewTransform();
    virtual ~BGSPreviewTransform();
    void* transformData;
};

// src: RTTI for BGSPreviewTransform; initializes the component state.
BGSPreviewTransform::BGSPreviewTransform()
{
    transformData = 0;
}
}   // namespace f4m_1400549e0

// @f4 0x140054a00
namespace f4m_140054a00 {
void FUN_140054a00(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_140054a00

// @f4 0x140054a10
namespace f4m_140054a10 {
// Does nothing (an empty override or callback).
void FUN_140054a10()
{
}
}   // namespace f4m_140054a10

// @f4 0x140054a20
namespace f4m_140054a20 {
extern "C" void FUN_1401317f0(void* a, uint32_t* out, uint32_t n);

void FUN_140054a20(char* self, void* p)
{
    if (p) {
        uint32_t out = 0;
        FUN_1401317f0(p, &out, 4);
        *(uint64_t*)(self + 8) = out;
    }
}
}   // namespace f4m_140054a20

// @f4 0x140054a60
namespace f4m_140054a60 {
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401549f0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436ce3d8[];
extern unsigned char DAT_1436cb140[];

void FUN_140054a60(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value61 == 0)) {
        if (!(arg2 == 0)) {
            const uint32_t value241 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
            outputValue1 = value241;
            if (!(value241 == 0)) {
                const uint64_t callResult411 = FUN_140153690(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
                FUN_1401549f0(reinterpret_cast<uintptr_t>(&outputValue1), callResult411);
                const uint32_t value591 = outputValue1;
                const uint64_t callResult631 = FUN_140152c90(value591);
                const uint64_t callResult951 = FUN_142936c62(callResult631, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436ce3d8), 0);
                *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult951;
            }
        }
    }
}
}   // namespace f4m_140054a60

// @f4 0x140054ae0
namespace f4m_140054ae0 {
struct FormComponent {
    virtual void Initialize();
    virtual uint32_t GetComponentType() const;
};

struct PreviewTransform : FormComponent {
    void* transform;
    void FUN_140054ae0(const FormComponent* source);
};

void PreviewTransform::FUN_140054ae0(const FormComponent* source)
{
    if (source) {
        const uint32_t sourceType = source->GetComponentType();
        if (sourceType == GetComponentType())
            transform = static_cast<const PreviewTransform*>(source)->transform;
    }
}
}   // namespace f4m_140054ae0

// @f4 0x140054b40
namespace f4m_140054b40 {
extern "C" extern void* DAT_1458cf0b0;

struct VT { char pad[0x228]; void* (*fn)(void* self); };
struct Obj { VT* vt; };

void* FUN_140054b40(Obj* self)
{
    if (self) {
        void* r = self->vt->fn(self);
        if (r) {
            void* p = *(void**)((char*)r + 8);
            if (p)
                return p;
        }
    }
    return DAT_1458cf0b0;
}
}   // namespace f4m_140054b40

// @f4 0x140054b80
namespace f4m_140054b80 {
struct Listener;
struct Event;
struct EventSource;

typedef EventSource* (*GetEventSource)(void* owner);

struct EventOwner
{
    const GetEventSource* vtable;
};

struct EventSource
{
    void* vtable;
    Listener* listener;
};

extern Listener* DAT_1458cf0b0;

void FUN_1402e0c80(Listener* listener, Event* event);

void FUN_140054b80(EventOwner* owner, Event* event)
{
    if (owner && event)
    {
        EventSource* source = owner->vtable[69](owner);
        Listener* listener = source ? source->listener : 0;
        if (!listener)
        {
            listener = DAT_1458cf0b0;
        }
        if (listener)
        {
            FUN_1402e0c80(listener, event);
        }
    }
}
}   // namespace f4m_140054b80

// @f4 0x140054bf0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSTransform_DEFINED")
namespace f4m_140054bf0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSTransform_DEFINED
#define F4_FORM_REFERENCE_BGSTransform_DEFINED
class BGSTransform : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_140054bf0(FormReference<BGSTransform>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSTransform*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140054bf0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSTransform_DEFINED")

// @f4 0x140054c80
namespace f4m_140054c80 {
extern void* FUN_140152c90(uint32_t);
extern char DAT_1436ce3d8;
extern char DAT_1436cb140;

void* FUN_140054c80(void* a, uint32_t* p)
{
    void* obj = FUN_140152c90(*p);
    return __RTDynamicCast(obj, 0, &DAT_1436cb140, &DAT_1436ce3d8, 0);
}
}   // namespace f4m_140054c80

// @f4 0x140054cb0
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_140054cb0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* FUN_140054cb0(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140054cb0
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x140054d00
namespace f4m_140054d00 {
// Does nothing (an empty override or callback).
void FUN_140054d00()
{
}
}   // namespace f4m_140054d00

// @f4 0x140054d10
namespace f4m_140054d10 {
class BGSPreviewTransform;

unsigned int FUN_140054d10(const BGSPreviewTransform*)
{
    return 0x4e525450u;
}
}   // namespace f4m_140054d10

// @f4 0x140054d20
namespace f4m_140054d20 {
struct Object_140054d20
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t FUN_140054d20(const Object_140054d20* object)
{
    return object->value;
}
}   // namespace f4m_140054d20

// @f4 0x140054d30
namespace f4m_140054d30 {
extern char DAT_142c4bf38;
extern char DAT_142c4c508;
extern void FUN_140155450(void*);

struct S { void* vptr; char pad[8]; };

void FUN_140054d30(S* self)
{
    void* v = &DAT_142c4c508;
    self->vptr = v;
    ((void**)((char*)self + 8))[-1] = v;
    FUN_140155450((char*)self + 8);
    self->vptr = &DAT_142c4bf38;
}
}   // namespace f4m_140054d30

// @f4 0x140054d70
namespace f4m_140054d70 {
float FUN_140154fb0(void* p);

float FUN_140054d70(char* self) {
    void* p = *(void**)(self + 8);
    if (p)
        return FUN_140154fb0(p);
    return 0.0f;
}
}   // namespace f4m_140054d70

// @f4 0x140054d90
namespace f4m_140054d90 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140155140(void*);

void FUN_140054d90(Object* apArg1)
{
    FUN_140155140(&apArg1->m8);
}
}   // namespace f4m_140054d90

// @f4 0x140054da0
namespace f4m_140054da0 {
// Does nothing (an empty override or callback).
void FUN_140054da0()
{
}
}   // namespace f4m_140054da0

// @f4 0x140054db0
namespace f4m_140054db0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140155450(void*);

void FUN_140054db0(Object* apArg1)
{
    FUN_140155450(&apArg1->m8);
}
}   // namespace f4m_140054db0

// @f4 0x140054dc0
namespace f4m_140054dc0 {
struct V { char pad[8]; int (*fn)(void*); };
struct Obj { V* vt; void* f8; };

extern "C" void FUN_1401553b0(void*, void*);

void FUN_140054dc0(Obj* a, Obj* b)
{
    if (!b)
        return;
    int x = b->vt->fn(b);
    int y = a->vt->fn(a);
    if (x == y)
        FUN_1401553b0((char*)a + 8, b->f8);
}
}   // namespace f4m_140054dc0

// @f4 0x140054e20
namespace f4m_140054e20 {
struct Arg { char pad[0x2b0]; uint16_t f2b0; };
extern "C" void FUN_1401556a0(void*);
extern "C" void FUN_140155b50(void*);

void FUN_140054e20(void* self, Arg* arg)
{
    if (!self || !arg)
        return;
    char* p = (char*)self + 8;
    FUN_1401556a0(p);
    if (arg->f2b0 < 0x5e)
        FUN_140155b50(p);
}
}   // namespace f4m_140054e20

// @f4 0x140054e70
namespace f4m_140054e70 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1401558d0(void*);

void FUN_140054e70(Object* apArg1)
{
    FUN_1401558d0(&apArg1->m8);
}
}   // namespace f4m_140054e70

// @f4 0x140054e80
namespace f4m_140054e80 {
// A 32-bit value wrapper.
struct Value140054e80 {
    uint32_t value;

    Value140054e80& FUN_140054e80(const Value140054e80& other);
};

// Copies the value from another wrapper and returns this one.
Value140054e80& Value140054e80::FUN_140054e80(const Value140054e80& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_140054e80

// @f4 0x140054e90
namespace f4m_140054e90 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140054e90(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140054e90

// @f4 0x140054f20
namespace f4m_140054f20 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140054f20(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140054f20

// @f4 0x140054f40
namespace f4m_140054f40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140054f40(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140054f40

// @f4 0x140054f70
namespace f4m_140054f70 {
class BaseFormComponent { public: virtual void vf(); };
class BGSPropertySheet : public BaseFormComponent { public: virtual void vf2(); };

extern "C" void FUN_140155450(void*);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void FUN_141b0f2e0(void*, void*, int);

BGSPropertySheet* FUN_140054f70(BGSPropertySheet* self, uint32_t flags)
{
    self->BGSPropertySheet::BGSPropertySheet();
    FUN_140155450((char*)self + 8);
    self->BaseFormComponent::BaseFormComponent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140054f70

// @f4 0x140054fe0
namespace f4m_140054fe0 {
// Does nothing (an empty override or callback).
void FUN_140054fe0()
{
}
}   // namespace f4m_140054fe0

// @f4 0x140054ff0
namespace f4m_140054ff0 {
class BGSPropertySheet;

unsigned int FUN_140054ff0(const BGSPropertySheet*)
{
    return 0x53525043u;
}
}   // namespace f4m_140054ff0
