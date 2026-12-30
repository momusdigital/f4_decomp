// src/f4staging/f4blk_140c80000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <intrin.h>
#include <cstdint>
#include "BSTArray.h"
#include "BSSimpleList.h"

// @f4 0x140c8d100
namespace f4m_140c8d100 {
namespace BSResource {
class IEntryDB
{
public:
    bool LoadIfSameOrBetter(unsigned int priority, bool wait);
};
}
extern BSResource::IEntryDB* DAT_1458d0790;     // entry database served while the audio system waits

// Callback given to BSAudioManager::Initialize.
void FUN_140c8d100()
{
    DAT_1458d0790->LoadIfSameOrBetter(1, true);
}
}   // namespace f4m_140c8d100

// @f4 0x140c8d120
namespace f4m_140c8d120 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) : raw(aRhs.raw) {}
    bool operator==(const BSPointerHandle& aRhs) const { return raw.iHandle == aRhs.raw.iHandle; }
    bool operator!=(const BSPointerHandle& aRhs) const { return raw.iHandle != aRhs.raw.iHandle; }

    Handle raw;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
    BSPointerHandle<TESObjectREFR> GetAcousticParent() const;
};

namespace TESAudio {
    bool HandleParentedSoundMarkers(TESObjectREFR& arMarkerRef, bool aAttach);
}

extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;   // the null handle
extern BSPointerHandle<TESObjectREFR> DAT_145a6b10c;   // hCurrentSpaceRef
extern BSSpinLock DAT_145a6b110;                       // SpaceLock

void FUN_140c90be0(BSPointerHandle<TESObjectREFR> aSpaceHndl, BSPointerHandle<TESObjectREFR> aMarkerHndl);   // RegisterAcousticChildMarker
void FUN_140c90e40(BSPointerHandle<TESObjectREFR> aSpaceHndl, BSPointerHandle<TESObjectREFR> aMarkerHndl);   // UnregisterAcousticChildMarker

// src: PC_PDB_2019 0x140c8d120
bool TESAudio::HandleParentedSoundMarkers(TESObjectREFR& arMarkerRef, bool aAttach)
{
    bool bResult = false;
    BSPointerHandle<TESObjectREFR> spaceHndl = arMarkerRef.GetAcousticParent();
    if (spaceHndl != DAT_1438cce04) {
        if (aAttach) {
            FUN_140c90be0(spaceHndl, arMarkerRef.GetHandle());
            BSAutoLock<BSSpinLock> lock(DAT_145a6b110);
            bResult = spaceHndl != DAT_145a6b10c;
        } else {
            FUN_140c90e40(spaceHndl, arMarkerRef.GetHandle());
        }
    }
    return bResult;
}
}   // namespace f4m_140c8d120

// @f4 0x140c8d200
namespace f4m_140c8d200 {
void FUN_1400244d0(void* lock, const char* id);

extern unsigned char DAT_145a6b061;
extern int DAT_145a6b110;
extern long DAT_145a6b114;

void FUN_140c8d200(uint8_t value)
{
    FUN_1400244d0(&DAT_145a6b110, 0);
    DAT_145a6b061 = value;
    int count = DAT_145a6b114;
    int remaining = count - 1;
    if (remaining == 0)
    {
        DAT_145a6b110 = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145a6b114, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&DAT_145a6b114);
    }
}
}   // namespace f4m_140c8d200

// @f4 0x140c8d260
namespace f4m_140c8d260 {
extern "C" {
    void FUN_141ac8110(void* p);
    void FUN_141ac88c0(void* p, bool b);
    uint16_t FUN_141aedee0(float f);
    void FUN_141ac8a60(void* p, uint16_t v);
    void* FUN_141ac9a70();
    void FUN_141accfd0(void* a, int b, void* c, uint32_t d);
    void FUN_141aca5d0(void* a, void* b, void* c, float d, int e, uint64_t f);
    void FUN_141ac89f0(void* p, uint16_t v);
    char* FUN_14082fcf0();
    void FUN_141aee0e0(void* dst, void* src);
    void FUN_141aee2b0(void* a, int b, uint16_t c, uint16_t d);

    extern BSSpinLock DAT_145a6b110;
    extern void* DAT_145a6b0b0;
    extern uint8_t DAT_143787e58[];
    extern float DAT_143787d58;
    extern float DAT_143787de8;
    extern float DAT_143787d40;
    extern void* DAT_145a6b0c0;
    extern uint16_t DAT_145a6b0a0;
    extern uint16_t DAT_145a6b0a4;
    struct Mgr898 {
        uint64_t unk[0x3c]; // 0x1e0
        uint32_t val_1e0;
    };
    extern Mgr898* DAT_1458d0898;
}

struct Obj {
    uint64_t unk00[13]; // 0x68
    uint8_t* ptr_68;    // +0x68
    uint64_t unk70;
    uint8_t* ptr_78;    // +0x78
    uint16_t val_80;    // +0x80
};

void fn_140c8d260(Obj* self) {
    BSAutoLock<BSSpinLock> guard(DAT_145a6b110);
    if (DAT_145a6b0b0 == self) {
        return;
    }
    if (DAT_1458d0898->val_1e0 > 0) {
        FUN_141ac8110(DAT_143787e58);
        FUN_141ac88c0(DAT_143787e58, true);
    } else {
        uint16_t v = FUN_141aedee0(DAT_143787d58);
        FUN_141ac8a60(DAT_143787e58, v);
    }
    uint8_t* ptr78 = self->ptr_78;
    if (ptr78 && !DAT_145a6b0c0) {
        uint16_t v = FUN_141aedee0(DAT_143787de8);
        FUN_141accfd0(FUN_141ac9a70(), 0, ptr78 + 0x20, v);
    }
    if (self->ptr_68) {
        FUN_141aca5d0(FUN_141ac9a70(), DAT_143787e58, self->ptr_68 + 0x20, 0.0f, 0x82, 0);
        uint16_t v = FUN_141aedee0(DAT_143787d40);
        FUN_141ac89f0(DAT_143787e58, v);
    }
    char* p = FUN_14082fcf0();
    if (p) {
        uint64_t tmp;
        FUN_141aee0e0(&tmp, p + 0x30);
        uint16_t a = self->val_80;
        uint16_t b = (a == 0) ? DAT_145a6b0a4 : DAT_145a6b0a0;
        FUN_141aee2b0(&tmp, 0, a, b);
    }
    DAT_145a6b0b0 = self;
}
}   // namespace f4m_140c8d260

// @f4 0x140c8d3f0
namespace f4m_140c8d3f0 {
class BSIReverbType {};
class BSISoundCategory {};
struct BGSReverbParameters { uint8_t pad00[0x20]; BSIReverbType reverbType; };
struct UIPanel { uint8_t unk00[0x1e0]; uint32_t itemCount; };

extern void FUN_141ac8110(void*);
extern bool FUN_141ac88c0(void*, bool);
extern bool FUN_141ac8a60(void*, unsigned short);
extern unsigned short FUN_141aedee0(float);
extern void FUN_141accfd0(void*, uint32_t, const BSIReverbType*, uint32_t);
extern void FUN_141aee0e0(void*, void*);
extern void FUN_141aee2b0(void*, uint32_t, uint32_t, uint32_t);

extern BSSpinLock DAT_145a6b110;
extern bool DAT_145a6b061;
extern void* DAT_145a6b0b0;
extern unsigned short DAT_145a6b0a4;
extern uint32_t DAT_145a6b10c;
extern uint32_t DAT_1438cce04;
extern const float DAT_143787d58;
extern const float DAT_143787de8;
extern BSSoundHandle DAT_143787e58;
extern UIPanel* DAT_1458d0898;
extern BGSReverbParameters* DAT_145a6b0c0;
extern "C" void* FUN_14082ff50();
extern "C" void* FUN_141ac9a70();
extern "C" void* FUN_14082fcf0();
extern "C" void FUN_140c90ff0(uint32_t*, bool);

// src: PC_PDB_2019 0x140c8d3f0
void FUN_140c8d3f0(void* apSpace)
{
    unsigned int zero = 0;
    DAT_145a6b110.Lock();
    if (!DAT_145a6b061) {
        void* current = DAT_145a6b0b0;
        if (current && (!apSpace || apSpace == current)) {
            UIPanel* panel = DAT_1458d0898;
            if (panel && panel->itemCount > zero) {
                FUN_141ac8110(&DAT_143787e58);
                FUN_141ac88c0(&DAT_143787e58, true);
            } else {
                unsigned short fade = FUN_141aedee0(DAT_143787d58);
                FUN_141ac8a60(&DAT_143787e58, fade);
            }
            BGSReverbParameters* reverb = DAT_145a6b0c0;
            if (!reverb) reverb = (BGSReverbParameters*)FUN_14082ff50();
            if (reverb) {
                const BSIReverbType* type = reverb ? &reverb->reverbType : 0;
                unsigned short fade = FUN_141aedee0(DAT_143787de8);
                void* manager = FUN_141ac9a70();
                FUN_141accfd0(manager, 0, type, fade);
            }
            void* category = FUN_14082fcf0();
            if (category) {
                uint64_t handle;
                FUN_141aee0e0(&handle, (char*)category + 0x30);
                FUN_141aee2b0(&handle, false, 0, DAT_145a6b0a4);
            }
            uint32_t local = DAT_145a6b10c;
            DAT_145a6b0b0 = (void*)zero;
            FUN_140c90ff0(&local, false);
            DAT_145a6b10c = DAT_1438cce04;
        }
    }
    DAT_145a6b110.Unlock();
}
}   // namespace f4m_140c8d3f0

// @f4 0x140c8d570
namespace f4m_140c8d570 {
extern long DAT_145a6b110;
extern long DAT_145a6b114;
extern void* DAT_145a6b0b0;

void FUN_1400244d0(long*, int);

void* FUN_140c8d570()
{
    FUN_1400244d0(&DAT_145a6b110, 0);
    long count = DAT_145a6b114;
    void* object = DAT_145a6b0b0;
    long remaining = count - 1;
    if (remaining == 0)
    {
        DAT_145a6b110 = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145a6b114, remaining, count);
        return object;
    }
    else
    {
        _InterlockedDecrement(&DAT_145a6b114);
        return object;
    }
}
}   // namespace f4m_140c8d570

// @f4 0x140c8d5d0
namespace f4m_140c8d5d0 {
extern BSSpinLock DAT_145a6b110;
extern uint32_t DAT_145a6b114;
extern uint8_t* DAT_145a6b0b0;

void FUN_1400244d0(BSSpinLock* lock, int flags);

bool FUN_140c8d5d0()
{
    FUN_1400244d0(&DAT_145a6b110, 0);

    bool result;
    if (DAT_145a6b0b0 != nullptr && DAT_145a6b0b0[0x82] != 0)
        result = false;
    else
        result = true;

    uint32_t count = DAT_145a6b114;
    uint32_t next = count - 1;
    if (next == 0)
    {
        DAT_145a6b110.owningThread = next;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_145a6b114, next, count);
    }
    else
    {
        _InterlockedDecrement((long*)&DAT_145a6b114);
    }

    return result;
}
}   // namespace f4m_140c8d5d0

// @f4 0x140c8d640
namespace f4m_140c8d640 {
struct Struct140c8d640 {
    uint64_t m_o0;
    uint64_t m_o8;
    uint64_t m_o10;
    uint64_t m_o18;
    uint64_t m_o20;
    uint64_t m_o28;
    uint64_t m_o30;
    uint64_t m_o38;
    uint64_t m_o40;
    uint64_t m_o48;
    uint64_t m_o50;
    uint64_t m_o58;
    uint64_t m_o60;
    uint64_t m_o68;
    uint64_t m_o70;
    uint64_t m_o78;
    uint64_t m_o80;
    uint64_t m_o88;
    uint64_t m_o90;
    uint64_t m_o98;
    uint64_t m_oa0;
    uint64_t m_oa8;
    uint64_t m_ob0;
    uint64_t m_ob8;
    uint64_t m_oc0;
    uint64_t m_oc8;
    uint64_t m_od0;
    uint64_t m_od8;
    void* m_oe0;
};

extern BSSpinLock DAT_145a6b110;
extern uint32_t DAT_145a6b10c;

void FUN_140411410(void*, uint32_t*);
void FUN_140c8d260(void*);
void FUN_140c90ff0(uint32_t*, uint8_t);

void FUN_140c8d640(Struct140c8d640* arg1) {
    DAT_145a6b110.Lock(0);
    uint32_t val;
    FUN_140411410(arg1, &val);
    if (DAT_145a6b10c != val && arg1->m_oe0) {
        FUN_140c8d260(arg1->m_oe0);
        DAT_145a6b10c = val;
        uint32_t copy = val;
        FUN_140c90ff0(&copy, 1);
    }
    DAT_145a6b110.Unlock();
}
}   // namespace f4m_140c8d640

// @f4 0x140c8d6e0
namespace f4m_140c8d6e0 {
extern BSSpinLock DAT_145a6b110;
extern uint32_t DAT_145a6b10c;
extern uint32_t DAT_1438cce04;
extern uint32_t DAT_145a6b114;

void FUN_140411410(void* object, uint32_t* out);
void FUN_140c8d3f0(void* ptr);

struct Owner_140c8d6e0
{
    uint8_t unk000[0xe0];
    void* target;
};

void FUN_140c8d6e0(Owner_140c8d6e0* owner)
{
    uint32_t out;
    FUN_140411410(owner, &out);

    DAT_145a6b110.Lock();

    if (DAT_145a6b10c == out)
    {
        void* target = owner->target;
        if (target != 0)
        {
            FUN_140c8d3f0(target);
            DAT_145a6b10c = DAT_1438cce04;
        }
    }

    uint32_t count = DAT_145a6b114;
    uint32_t remaining = count - 1;
    if (remaining == 0)
    {
        DAT_145a6b110.owningThread = remaining;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_145a6b114, (long)remaining, (long)count);
    }
    else
    {
        _InterlockedDecrement((long*)&DAT_145a6b114);
    }
}
}   // namespace f4m_140c8d6e0

// @f4 0x140c8d770
namespace f4m_140c8d770 {
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t flag);
extern "C" uint16_t FUN_141aedee0(float value);
extern "C" void* FUN_141ac9a70();
extern "C" void FUN_141accfd0(void* self, uint32_t a, void* b, uint32_t c);

extern "C" BSSpinLock DAT_145a6b110;
extern "C" void* DAT_145a6b0c0;
extern "C" volatile long DAT_145a6b114;
extern "C" float DAT_143787de8;

extern "C" void FUN_140c8d770(void* self)
{
    if (self == nullptr) {
        return;
    }
    FUN_1400244d0(&DAT_145a6b110, 0);
    DAT_145a6b0c0 = self;
    uint16_t v = FUN_141aedee0(DAT_143787de8);
    void* obj = FUN_141ac9a70();
    FUN_141accfd0(obj, 0, reinterpret_cast<uint8_t*>(self) + 0x20, v);
    long old = DAT_145a6b114;
    long val = old - 1;
    if (val == 0) {
        DAT_145a6b110.owningThread = static_cast<uint32_t>(val);
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145a6b114, val, old);
    } else {
        _InterlockedDecrement(&DAT_145a6b114);
    }
}
}   // namespace f4m_140c8d770

// @f4 0x140c8d800
namespace f4m_140c8d800 {
class TESForm {
public:
    virtual ~TESForm();
    uint64_t formData08;
    uint64_t formData10;
    uint64_t formData18;
};

class BSIReverbType {
public:
    virtual ~BSIReverbType();
};

class BGSReverbParameters : public TESForm, public BSIReverbType {
};

class BGSAcousticSpace {
public:
    uint64_t formHeader00;
    uint64_t formHeader08;
    uint64_t formHeader10;
    uint64_t formHeader18;
    uint64_t formHeader20;
    uint64_t formHeader28;
    uint64_t formHeader30;
    uint64_t formHeader38;
    uint64_t formHeader40;
    uint64_t formHeader48;
    uint64_t formHeader50;
    uint64_t formHeader58;
    uint64_t formHeader60;
    uint64_t formHeader68;
    uint64_t formHeader70;
    BGSReverbParameters* reverbParameters;
};

class BSAudioManager {
public:
    void ApplyReverbType(uint8_t slot, const BSIReverbType* reverbType, uint64_t fadeTimeMs);
};

namespace BSAudioUtil {
uint16_t ClampFadeTimeSeconds(float seconds);
}

extern BSSpinLock DAT_145a6b110;
extern BGSAcousticSpace* DAT_145a6b0b0;
extern BGSReverbParameters* DAT_145a6b0c0;
extern float DAT_143787de8;

BGSReverbParameters* FUN_14082ff50();
BSAudioManager* FUN_141ac9a70();

namespace TESAudio {

// src: PC_PDB_2019 0x140c8d800
void ClearReverbOverride() {
    DAT_145a6b110.Lock();
    BGSAcousticSpace* currentSpace = DAT_145a6b0b0;
    DAT_145a6b0c0 = 0;

    BGSReverbParameters* reverb = currentSpace ? currentSpace->reverbParameters : 0;
    if (!reverb) {
        reverb = FUN_14082ff50();
    }
    if (reverb) {
        const BSIReverbType* reverbType = reverb;
        uint16_t fadeTimeMs = BSAudioUtil::ClampFadeTimeSeconds(DAT_143787de8);
        BSAudioManager* audioManager = FUN_141ac9a70();
        audioManager->ApplyReverbType(0, reverbType, fadeTimeMs);
    }

    DAT_145a6b110.Unlock();
}

}  // namespace TESAudio
}   // namespace f4m_140c8d800

// @f4 0x140c8d8b0
namespace f4m_140c8d8b0 {
struct Node {
    uint8_t unk0[0x38];
    uint32_t m_38;
};

struct Holder {
    uint8_t unk0[0x78];
    Node* m_78;
};

extern "C" {
    Node* __fastcall FUN_14082ff50();
    extern BSSpinLock DAT_145a6b110;
    extern Node* DAT_145a6b0c0;
    extern Holder* DAT_145a6b0b0;
}

uint32_t __fastcall FUN_140c8d8b0() {
    DAT_145a6b110.Lock();
    Node* p = DAT_145a6b0c0;
    if (!p) {
        Holder* h = DAT_145a6b0b0;
        if (!h || (p = h->m_78) == nullptr) {
            p = FUN_14082ff50();
        }
    }
    uint32_t ret = p ? p->m_38 : 0;
    DAT_145a6b110.Unlock();
    return ret;
}
}   // namespace f4m_140c8d8b0

// @f4 0x140c8d940
namespace f4m_140c8d940 {
struct Object_140c8d940
{
    bool FUN_140c8d940(float distance, void** model, bool* near);

    uint8_t unk00[0x80];
    void*   farModel;  // 0x80
    uint8_t unk88[8];
    void*   nearModel; // 0x90
    float   nearRange; // 0x98
};

// Picks the near model within its range, otherwise the far one; true when one was found.
bool Object_140c8d940::FUN_140c8d940(float distance, void** model, bool* near)
{
    void* m;
    bool n;
    if (nearModel && !(distance > nearRange))
    {
        m = nearModel;
        n = true;
    }
    else
    {
        m = farModel;
        n = false;
    }
    *model = m;
    *near = n;
    return *model != NULL;
}
}   // namespace f4m_140c8d940

// @f4 0x140c8d990
namespace f4m_140c8d990 {
extern "C" uint32_t FUN_140c8d8b0(void* self);
extern "C" void* FUN_1402dae30(void* self, uint32_t id);
extern "C" bool FUN_140c8d5d0();

struct Cls_140c8d990 {
    uint8_t unk00[0x88];
    void* unk88;
};

extern "C" bool FUN_140c8d990(Cls_140c8d990* self, void** out, bool* flag)
{
    bool dil = false;
    uint32_t id = FUN_140c8d8b0(self);
    void* rbx = FUN_1402dae30(self, id);
    if (rbx == nullptr) {
        if (FUN_140c8d5d0()) {
            rbx = self->unk88;
            dil = (rbx != nullptr);
        }
    }
    *out = rbx;
    *flag = dil;
    return rbx != nullptr;
}
}   // namespace f4m_140c8d990

// @f4 0x140c8dbc0
namespace f4m_140c8dbc0 {
// The smallest value accepted for the weight.  src: reasoned name
extern "C" const float DAT_143788000;

// The derived and base vtables of the allocator functor.
// src: RTTI (BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>)
extern "C" char DAT_142c4a948[];
extern "C" char DAT_142c496c8[];

// The global lock's acquire side.  src: traced callee
extern "C" void FUN_1400244d0(void* lock, uint32_t flags);

// Runs the post-append step for the new element.  src: traced callee
extern "C" void FUN_140c9c830(BSTArrayHeapAllocator* allocator, uint32_t index);

// The stack functor handed to the array.  src: reasoned name
struct StackFunctor {
    void* vtable;                     // 0x00
    BSTArrayHeapAllocator* allocator; // 0x08
};

// One stored element: the owner pointer and its weight.  src: reasoned name
struct WeightedEntry {
    void* owner;    // 0x00
    float value;    // 0x08
    uint32_t pad;   // 0x0c
};

// The lock-guarded global array of weighted entries.  src: reasoned name
struct WeightedList {
    BSSpinLock lock;                  // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08
    BSTArrayBase base;                // 0x18
};

extern "C" WeightedList DAT_145a6b3c0;

// Appends the owner with its clamped weight under the global lock.
// src: reasoned name
void WeightedList_Add(void* owner, float value)
{
    float clamped = value > DAT_143788000 ? value : DAT_143788000;

    FUN_1400244d0(&DAT_145a6b3c0.lock, 0);

    uint32_t capacity = DAT_145a6b3c0.allocator.capacity;

    WeightedEntry entry;
    entry.owner = owner;
    entry.value = clamped;

    StackFunctor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &DAT_145a6b3c0.allocator;

    uint32_t index = DAT_145a6b3c0.base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, sizeof(WeightedEntry));
    functor.vtable = DAT_142c496c8;

    if (index != 0xFFFFFFFF) {
        WeightedEntry* element = (WeightedEntry*)
            ((char*)DAT_145a6b3c0.allocator.data + (uint64_t)index * sizeof(WeightedEntry));
        if (element != NULL)
            *element = entry;

        FUN_140c9c830(&DAT_145a6b3c0.allocator, index);
    }

    DAT_145a6b3c0.lock.Unlock();
}
}   // namespace f4m_140c8dbc0

// @f4 0x140c8ddb0
namespace f4m_140c8ddb0 {
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t flags);
extern "C" BSSpinLock DAT_145a6b3c0;
extern "C" volatile long DAT_145a6b3c4;
extern "C" void* DAT_145a6b080;

extern "C" void* FUN_140c8ddb0()
{
    FUN_1400244d0(&DAT_145a6b3c0, 0);
    long count = DAT_145a6b3c4;
    void* result = DAT_145a6b080;
    long next = count - 1;
    if (next == 0) {
        DAT_145a6b3c0.owningThread = next;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145a6b3c4, next, count);
    } else {
        _InterlockedDecrement(&DAT_145a6b3c4);
    }
    return result;
}
}   // namespace f4m_140c8ddb0

// @f4 0x140c8de10
namespace f4m_140c8de10 {
// A reader/writer spin lock.  src: modding community
class BSReadWriteLock {
public:
    void UnlockWrite();

    uint32_t writerThread;
    volatile int32_t lockValue;
};

void FUN_141b109b0(BSReadWriteLock* lock);

extern BSReadWriteLock DAT_145a6b408;
extern bool DAT_145a6b060;

void FUN_140c92080(uint32_t state, bool flag);

// On state 2 sets the pending flag under the write lock; otherwise forwards the state.
void FUN_140c8de10(uint32_t state) {
    if (state == 2) {
        FUN_141b109b0(&DAT_145a6b408);
        DAT_145a6b060 = true;
        DAT_145a6b408.UnlockWrite();
    } else {
        FUN_140c92080(state, true);
    }
}
}   // namespace f4m_140c8de10

// @f4 0x140c8de50
namespace f4m_140c8de50 {
extern unsigned char DAT_145a6b060;
extern unsigned char DAT_145a6b408[];
void FUN_140c92080(int, int);
void FUN_141b109b0(void*);
void FUN_141b10c00(void*);

void FUN_140c8de50(int apArg1)
{
    if (apArg1 == 2)
    {
        FUN_141b109b0(DAT_145a6b408);
        DAT_145a6b060 = 0;
        FUN_141b10c00(DAT_145a6b408);
    }
    FUN_140c92080(apArg1, 0);
}
}   // namespace f4m_140c8de50

// @f4 0x140c8de90
namespace f4m_140c8de90 {
extern unsigned char DAT_143788130[];
extern unsigned char DAT_143788148[];
extern unsigned char DAT_145a6b420[];
extern unsigned char DAT_145a6b5c0[];
extern unsigned char DAT_145a6b760[];
extern unsigned char DAT_145a6b900[];
void FUN_140c91fe0();
void FUN_140c92000();
void FUN_140c9c530(void*);
void FUN_141c91bd0(void*, void (*)());

void FUN_140c8de90()
{
    FUN_141c91bd0(DAT_143788130, FUN_140c91fe0);
    FUN_141c91bd0(DAT_143788148, FUN_140c92000);
    FUN_140c9c530(DAT_145a6b420);
    FUN_140c9c530(DAT_145a6b5c0);
    FUN_140c9c530(DAT_145a6b900);
    FUN_140c9c530(DAT_145a6b760);
}
}   // namespace f4m_140c8de90

// @f4 0x140c8df00
namespace f4m_140c8df00 {
// src: PC_PDB_2019 0x140c8df00 — TESAudio::UpdateCategoryDucking

namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned int length, unsigned int seed);
}

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

class BGSScene {
    char m_pad[0x28];
public:
    uint32_t m_flags;
};

class PlayerCharacter {
public:
    const BGSScene* QHoloTapeScene() const;
};

namespace TESAudio {
    enum CategoryDuckingType { kDucking = 1 };
    namespace DuckingMgmt {
        void AddRemoveCategoryDucking(CategoryDuckingType type, bool add);
    }
}

extern "C" {
    __declspec(dllimport) uint64_t GetTickCount64(void);

    extern uint64_t DAT_145a6bac0;                       // uiLastUpdate
    extern BSReadWriteLock DAT_145a6b408;                // audio read/write lock
    extern BSSimpleList<uint32_t>* DAT_1437881b8;        // bucket array
    extern uint32_t DAT_14378819c;                       // bucket count
    extern BSSimpleList<uint32_t>* DAT_1437881a8;        // chain terminator
    extern PlayerCharacter* DAT_145aa4388;               // player character
}

namespace TESAudio {

void UpdateCategoryDucking() // src: PC_PDB_2019 0x140c8df00
{
    const uint64_t now = GetTickCount64();
    if (now - DAT_145a6bac0 <= 500)
        return;
    DAT_145a6bac0 = now;

    DAT_145a6b408.LockForRead();

    bool bDuckingOn;
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, 1, 0);

        BSSimpleList<uint32_t>* found = nullptr;
        BSSimpleList<uint32_t>* buckets = DAT_1437881b8;
        if (buckets) {
            BSSimpleList<uint32_t>* node = buckets + (crc & (DAT_14378819c - 1));
            if (node && node->m_pkNext) {
                BSSimpleList<uint32_t>* end = DAT_1437881a8;
                do {
                    if (node->m_item == 1) {
                        found = node;
                        break;
                    }
                    node = node->m_pkNext;
                } while (node && node != end);
            }
        }
        bDuckingOn = found != nullptr;
    }

    DAT_145a6b408.UnlockRead();

    PlayerCharacter* player = DAT_145aa4388;
    bool holo = false;
    if (player) {
        const BGSScene* scene = player->QHoloTapeScene();
        if (scene && (uint8_t)(scene->m_flags & 1) && !(uint8_t)((scene->m_flags >> 2) & 1))
            holo = true;
    }

    if (holo) {
        if (!bDuckingOn)
            DuckingMgmt::AddRemoveCategoryDucking(kDucking, true);
    } else if (bDuckingOn) {
        DuckingMgmt::AddRemoveCategoryDucking(kDucking, false);
    }
}

} // namespace TESAudio
}   // namespace f4m_140c8df00
