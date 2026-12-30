// src/f4staging/f4blk_140c90000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include <stdint.h>
#include <string.h>
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140c97240
namespace f4m_140c97240 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_140c97240(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_140c97240

// @f4 0x140c97280
namespace f4m_140c97280 {
void FUN_140c96d90(void*);

void* FUN_140c97280(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_140c96d90(ptr);
    return apArg1;
}
}   // namespace f4m_140c97280

// @f4 0x140c973c0
namespace f4m_140c973c0 {
void FUN_141b10d00(void*);

void* FUN_140c973c0(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace f4m_140c973c0

// @f4 0x140c974e0
namespace f4m_140c974e0 {
uint64_t FUN_140c9a7a0(uint64_t);
uint64_t FUN_14001f070(uint64_t, uint64_t, float);

extern unsigned char DAT_142d34478[];
extern unsigned char DAT_142d34488[];

uint64_t FUN_140c974e0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, float arg5)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x22) - 0x22) = reinterpret_cast<uintptr_t>(DAT_142d34478);
    const uint64_t callResult1 = FUN_140c9a7a0((arg1 + 0x22));
    FUN_14001f070(arg1 + 0x8, callResult1, arg5);
    *reinterpret_cast<uint16_t*>(arg1 + 0x20) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d34488);
    return arg1;
}
}   // namespace f4m_140c974e0

// @f4 0x140c97530
namespace f4m_140c97530 {
// One INI preference setting (src: RTTI: SettingT<INIPrefSettingCollection>).
struct UnkSettingInner_140c97530
{
    void* vtable;      // 0x00
    float value;       // 0x08
    char* name;        // 0x10
};

struct UnkSetting_140c97530
{
    void* vtable;                            // 0x00
    float value;                             // 0x08
    char* name;                              // 0x10
    UnkSettingInner_140c97530 innerSetting;  // 0x18
    char firstName[0x0F];                    // 0x30
    char secondName[0x10];                   // 0x3F
};

// The collection every INI preference setting registers itself with (src: RTTI).
struct UnkSettingCollection_140c97530
{
    virtual void Unknown00();
    virtual void Register(UnkSetting_140c97530* setting);
};

extern char DAT_142c556f0;            // vtable of the setting type (src: RTTI)
extern UnkSettingCollection_140c97530* DAT_145b5be58;
extern char* DAT_143787c30;           // first name prefix
extern char* DAT_143787c38;           // second name prefix
extern char* DAT_143787c40;           // name suffix
extern uint32_t DAT_145a6b07c;        // number woven into the generated names
extern float DAT_142c48d60;           // default value of the inner setting
extern __declspec(thread) int32_t DAT_146a8c9c0;  // this thread's allocation context

int FUN_1400431d0(char* buffer, uint32_t size, const char* format, ...);
void FUN_14010a0a0();
void FUN_140105ad0(UnkSettingInner_140c97530* setting, const char* name, float value);

// Builds a pref setting and the sub-setting that shares its generated name.
UnkSetting_140c97530* FUN_140c97530(UnkSetting_140c97530* setting)
{
    char* generatedName = setting->firstName;
    FUN_1400431d0(generatedName, 0x0F, "%s%u%s", DAT_143787c30, DAT_145a6b07c, DAT_143787c40);
    setting->name = generatedName;
    setting->value = 0.0f;
    setting->vtable = &DAT_142c556f0;

    int32_t previousContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Register(setting);
    DAT_146a8c9c0 = previousContext;

    FUN_1400431d0(setting->secondName, 0x10, "%s%u%s", DAT_143787c38, DAT_145a6b07c, DAT_143787c40);
    FUN_140105ad0(&setting->innerSetting, setting->secondName, DAT_142c48d60);
    ++DAT_145a6b07c;
    return setting;
}
}   // namespace f4m_140c97530

// @f4 0x140c97740
namespace f4m_140c97740 {
extern int FUN_1400431d0(char* buffer, size_t capacity, const char* format, ...);

struct FloatIniSetting {
    void* dispatch;
    union {
        float number;
        const char* text;
    } value;
    const char* key;

    void FUN_14001f070(const char* name, float initial);
};

namespace TESAudio {
namespace DuckingMgmt {

class InstancedIni {
public:
    virtual void Apply(const FloatIniSetting& setting) = 0;

    InstancedIni(const char* prefix, const char* suffix, const char* section, float initial)
    {
        char* key = name;
        if (prefix && strlen(prefix) + strlen(suffix) + strlen(section) < sizeof(name))
            FUN_1400431d0(key, sizeof(name), "%s%s%s", prefix, suffix, section);
        setting.FUN_14001f070(key, initial);
        state = 0;
    }

private:
    FloatIniSetting setting;
    unsigned short state;
    char name[64];
};

class AttenInstancedIni : public InstancedIni {
public:
    virtual void Apply(const FloatIniSetting& setting);
    AttenInstancedIni(const char* prefix, const char* suffix, const char* section, float initial)
        : InstancedIni(prefix, suffix, section, initial) {}
};

struct AttenuationSettings {
    AttenInstancedIni background, holotape, normalVoice, highVoice;
};

}
}

using TESAudio::DuckingMgmt::AttenuationSettings;

AttenuationSettings FUN_140c97740(const char* prefix, float background, float holotape,
                                 float normalVoice, float highVoice)
{
    using TESAudio::DuckingMgmt::AttenInstancedIni;
    AttenuationSettings settings = {
        AttenInstancedIni(prefix, "BGFXAtten", ":Audio", background),
        AttenInstancedIni(prefix, "HoloAtten", ":Audio", holotape),
        AttenInstancedIni(prefix, "NHLVAtten", ":Audio", normalVoice),
        AttenInstancedIni(prefix, "HLVAtten", ":Audio", highVoice)
    };
    return settings;
}
}   // namespace f4m_140c97740

// @f4 0x140c979b0
namespace f4m_140c979b0 {
uint64_t FUN_140c9a7a0(uint64_t);
uint64_t FUN_14001f070(uint64_t, uint64_t, float);

extern unsigned char DAT_142d34478[];

uint64_t FUN_140c979b0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, float arg5)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x22) - 0x22) = reinterpret_cast<uintptr_t>(DAT_142d34478);
    const uint64_t callResult1 = FUN_140c9a7a0((arg1 + 0x22));
    FUN_14001f070(arg1 + 0x8, callResult1, arg5);
    *reinterpret_cast<uint16_t*>(arg1 + 0x20) = static_cast<uint16_t>(0);
    return arg1;
}
}   // namespace f4m_140c979b0

// @f4 0x140c97a10
namespace f4m_140c97a10 {
extern "C" {
    void FUN_141b41d70(void* this_ptr);
}

struct BSFixedString {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

BSFixedString* FUN_140c97a10(BSFixedString* self, void* arg_rdx, uint8_t arg_r8b) {
    FUN_141b41d70(self);
    self->unk_field_8 = arg_r8b;
    return self;
}
}   // namespace f4m_140c97a10

// @f4 0x140c97a80
namespace f4m_140c97a80 {
void FUN_141b10d00(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140c97a80(char* arg0, char* arg1)
{
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x18)) = 0;
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x10)) = 0;
    *reinterpret_cast<uint32_t*>(((arg0 + 0x18) - 0x8)) = 0;
    FUN_141b10d00((arg0 + 0x18));
    *reinterpret_cast<char**>((arg0 + 0x20)) = arg1;
    return arg0;
}
}   // namespace f4m_140c97a80

// @f4 0x140c97ae0
namespace f4m_140c97ae0 {
template<int, int> class BSUntypedPointerHandle;
template<class Object, class Handle> class BSPointerHandle { unsigned handle; };
class TESObjectREFR {
public:
    typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > Handle;
    Handle GetHandle();
};
class BGSScene;
class TESTopic {
public:
    char formAndFullName[48];
    unsigned char dialogueFlags, category;
    unsigned short subtype;
    static bool PlayerTopicInteresting(TESTopic* topic) {
        if (!topic || (topic->dialogueFlags & 6) == 2) return false;
        int type = topic->subtype;
        if (type >= 25 && type <= 45) return false;
        bool interesting = true;
        if (type >= 105 && (type <= 107 || unsigned(type - 110) <= 2)) interesting = false;
        return interesting;
    }
};
class BGSSoundOutput {
public:
    char formAndInterface[40];
    void *pAttenuation, *pSpeakerOutputArrays, *pEffectChain;
    unsigned uiFlags, eMode;
    bool AvoidsDucking() const { return static_cast<bool>((uiFlags >> 7) & 1); }
    bool Dialogue() const { return static_cast<bool>((uiFlags >> 6) & 1); }
};
extern TESObjectREFR* DAT_1459d6fd0;
namespace TESAudio { namespace VoiceCategoryMgmt {
bool IsInterestingScene(BGSScene*);
bool TopicIsNotInteresting(const TESTopic*);
class SpeechEntry {
    unsigned refs;
    TESObjectREFR::Handle SpeakerRef;
    BSSoundHandle VoiceSound;
    unsigned __int64 GraceEndTime;
    bool TreatAsDialogue, SceneInteresting, DoNotHighlight, AvoidsDucking, AtListener;
public:
    SpeechEntry(TESObjectREFR&, BSSoundHandle, BGSScene*, TESTopic*, const BGSSoundOutput*);
};
// src: PC_PDB_2019 0x140c97ae0
SpeechEntry::SpeechEntry(TESObjectREFR& arSpeakerRef, BSSoundHandle aVoiceSound, BGSScene* apVoiceScene, TESTopic* apTopic, const BGSSoundOutput* apOutputModel)
    : refs(0), SpeakerRef(arSpeakerRef.GetHandle()), VoiceSound(aVoiceSound), GraceEndTime(GetTickCount64() + 1000),
      TreatAsDialogue(false), SceneInteresting(false), DoNotHighlight(false), AvoidsDucking(apOutputModel && apOutputModel->AvoidsDucking()), AtListener(false) {
    if (&arSpeakerRef == DAT_1459d6fd0) DoNotHighlight = !TESTopic::PlayerTopicInteresting(apTopic);
    else if ((apOutputModel && ((apOutputModel->eMode == 1 && !(apOutputModel->uiFlags & 1)) || apOutputModel->Dialogue())) || (apTopic && (apTopic->dialogueFlags & 6) == 4)) TreatAsDialogue = true;
    else if (IsInterestingScene(apVoiceScene) || (apTopic && (apTopic->dialogueFlags & 6) == 6)) SceneInteresting = true;
    else DoNotHighlight = TopicIsNotInteresting(apTopic);
}
}}
}   // namespace f4m_140c97ae0

// @f4 0x140c97c30
namespace f4m_140c97c30 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_140c2c9e0(void* self) throw();

struct Shared_140c97c30
{
    volatile long refCount;
    long pad[3];
    char body[8];
};

struct Holder_140c97c30
{
    void* pad;
    Shared_140c97c30* shared;

    void FUN_140c97c30();
};

void Holder_140c97c30::FUN_140c97c30()
{
        Shared_140c97c30* p = shared;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
        {
            FUN_140c2c9e0(p->body);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
}
}   // namespace f4m_140c97c30

// @f4 0x140c97c90
namespace f4m_140c97c90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_141ac8a60(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c97c90(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            uint32_t value3 = *reinterpret_cast<uint32_t*>((value1 + 0x4));
            if (value3 != 0xFFFFFFFF) {
                FUN_141ac8a60((value1 + 0x4), 0x1F4);
            }
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_140c97c90

// @f4 0x140c97d00
namespace f4m_140c97d00 {
struct FUN_140c97d00_Target
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk80;
};

extern "C" void FUN_140c97d00(FUN_140c97d00_Target* self)
{
    if (self->unk80 != 0)
    {
        self->unk80 = 0;
    }
}
}   // namespace f4m_140c97d00

// @f4 0x140c97d20
namespace f4m_140c97d20 {
struct FUN_140c97d00_Target
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk80;
};

extern "C" void FUN_140c97d20(FUN_140c97d00_Target* self)
{
    if (self->unk80 != 0)
    {
        self->unk80 = 0;
    }
}
}   // namespace f4m_140c97d20

// @f4 0x140c97d40
namespace f4m_140c97d40 {
// FUN_140c97d40: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140c97d40 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140c97d40 {
    void FUN_140c97d40();

    SmallArrayAllocator_140c97d40 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_140c97d40::FUN_140c97d40()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140c97d40

// @f4 0x140c97d80
namespace f4m_140c97d80 {
struct BSISoundOutputModel;  // BSISoundOutputModel
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSISoundOutputModel*, BSTArrayHeapAllocator>
struct BSISoundOutputModelPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140c97d80();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSISoundOutputModelPtrArray::FUN_140c97d80()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140c97d80

// @f4 0x140c97dc0
namespace f4m_140c97dc0 {
struct TESAudio_Anonymous_namespace_SnapshotEntry;  // TESAudio::`anonymous_namespace'::SnapshotEntry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESAudio::`anonymous_namespace'::SnapshotEntry, BSTArrayHeapAllocator>
struct TESAudio_Anonymous_namespace_SnapshotEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140c97dc0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESAudio_Anonymous_namespace_SnapshotEntryArray::FUN_140c97dc0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140c97dc0

// @f4 0x140c97e00
namespace f4m_140c97e00 {
void FUN_140c9a990(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_140c97e00(void* apArg1)
{
    FUN_140c9a990(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_140c97e00

// @f4 0x140c97ea0
namespace f4m_140c97ea0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140c97ea0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140c97ea0

// @f4 0x140c97ee0
namespace f4m_140c97ee0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140c97ee0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140c97ee0
