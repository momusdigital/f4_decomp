// Functions of shared/audio/BGSAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include <new>
#include "MemoryManager.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include <math.h>
#include "shared/BSISoundCategory.h"
#include "shared/Member10_Object.h"
#include "shared/PolymorphicObject.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/SortList.h"
#include "TESForm.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/ScatterTableEntry.h"
#include "types/ScrapHeap.h"
#include "types/TESFullName.h"
#include "types/BSAudioManager.h"
#include "types/BGSKeyword.h"
#include "enums/BSContainer.h"

// @f4 0x14082f0a0  bsmain/Setting.h:704
namespace ns_BGSAudio_lambda_b4f61d57_operator_call {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int BGSAudio_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* apSetting)
{
    if (apSetting != NULL) {
        void* a = apSetting;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_BGSAudio_lambda_b4f61d57_operator_call

// @f4 0x14082f100  bsmain/Setting.h:728
class AllTestItem;

// src: reasoned name. The test asked about each item (virtual slot 4).
class AllTestTesterS4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Test(AllTestItem* item);  // 04 (reasoned name)
};

// src: reasoned name. A visitor that ANDs the tester's answer for every item into a result flag.
struct AllTestVisitorS4 {
    bool* result;           // 00
    AllTestTesterS4* tester;  // 08
};

// src: reasoned name (one instance of a visitor template). ANDs the tester's answer for a non-null item into the
// result and asks for the next item.
uint32_t BGSAudio_lambda_8070c6ed_operator_call(AllTestVisitorS4* visitor, void* unused, AllTestItem* item)
{
    if (item) {
        *visitor->result &= visitor->tester->Test(item);
    }
    return 1;
}

// @f4 0x14082f140  shared/audio/BGSAudio.cpp:392
namespace ns_BGSAudio_InitSDM {
// The thread-local allocation tag at .tls offset 0x9c0.  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS;

// The singleton registrar and the "initialised" pointer to it.  src: reasoned name
struct LooseAudioRegistrar {
    void* m_pVtable;   // +0x00
};

extern "C" LooseAudioRegistrar BSTSingletonSDMOpStaticBuffer_LooseAudioRegistrar_QBuffer_cBuffer;
extern "C" LooseAudioRegistrar* BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar;

// The registrar vtable.  src: RTTI (LooseAudioRegistrar)
extern "C" char LooseAudioRegistrar_vftable[];

// The four command names and their handlers.  src: reasoned name
extern "C" char fSidechainAttackSecs[];
extern "C" char fSidechainReleaseSecs[];
extern "C" char fSidechainThresholdMinDB[];
extern "C" char fSidechainThresholdMaxDB[];
extern "C" char HandleSidechainAttackChange[];
extern "C" char HandleSidechainReleaseChange[];
extern "C" void HandleThresholdMinChange();
extern "C" void HandleThresholdMaxChange();

// Saves the thread's allocation tag for the duration of the setup.
// src: reasoned name
struct TagScope {
    int32_t savedTag;
};

// Runs the registrar's one-time setup.  src: traced callee
extern "C" void BSResource_RegisterNameFoundEventSink(LooseAudioRegistrar* pRegistrar);
// Registers one console command.  src: traced callee
extern "C" void SettingHandlerMap_InstallSettingHandler(void* pName, void* pHandler);

// Initialises the loose-audio registrar and registers its commands.
// src: reasoned name
void BGSAudio_InitSDM()
{
    TagScope scope;
    scope.savedTag = etMemContextS;
    etMemContextS = 0x2f;

    if (BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar == NULL)
    {
        LooseAudioRegistrar* pRegistrar = &BSTSingletonSDMOpStaticBuffer_LooseAudioRegistrar_QBuffer_cBuffer;
        BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar = pRegistrar;
        pRegistrar->m_pVtable = LooseAudioRegistrar_vftable;
        BSResource_RegisterNameFoundEventSink(pRegistrar);
        BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar = pRegistrar;
    }

    SettingHandlerMap_InstallSettingHandler(fSidechainAttackSecs, HandleSidechainAttackChange);
    SettingHandlerMap_InstallSettingHandler(fSidechainReleaseSecs, HandleSidechainReleaseChange);
    SettingHandlerMap_InstallSettingHandler(fSidechainThresholdMinDB, HandleThresholdMinChange);
    SettingHandlerMap_InstallSettingHandler(fSidechainThresholdMaxDB, HandleThresholdMaxChange);

    etMemContextS = scope.savedTag;
}
}   // namespace ns_BGSAudio_InitSDM

// @f4 0x14082f210  shared/audio/BGSAudio.cpp:414
namespace ns_BGSAudio_KillSDM {
struct LooseAudioRegistrar;
struct Object2;

struct LooseAudioRegistrar
{
    virtual void* vf0(int);
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x7];
    void* m10;
};

struct Table
{
    uint8_t pad0[0x14];
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    uint8_t pad20[0x10];
    Object2* m30;
};

extern Table fDecibelsPerMillibelC_BGSAudio;
extern LooseAudioRegistrar* BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar;
void BSTScatterTableKernel_NoOpFunctor_uint_TESForm(Object2*, void*);

void BGSAudio_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar != 0)
    {
        BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar->vf0(0);
        BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar = 0;
    }
    Object2* value7 = 0;
    if (fDecibelsPerMillibelC_BGSAudio.m30 != 0)
    {
        int value2 = fDecibelsPerMillibelC_BGSAudio.m14;
        Object2* cur = fDecibelsPerMillibelC_BGSAudio.m30;
        if (fDecibelsPerMillibelC_BGSAudio.m14 != 0)
        {
            do
            {
                --value2;
                if ((&cur->m10)[0] != 0)
                {
                    BSTScatterTableKernel_NoOpFunctor_uint_TESForm(cur, &cur->m8);
                    cur->m10 = 0;
                }
                cur = (Object2*)((uint8_t*)cur + 0x18);
            } while (value2 != 0);
            value7 = cur;
            fDecibelsPerMillibelC_BGSAudio.m18 = fDecibelsPerMillibelC_BGSAudio.m14;
            fDecibelsPerMillibelC_BGSAudio.m1c = fDecibelsPerMillibelC_BGSAudio.m14;
        }
        else
        {
            fDecibelsPerMillibelC_BGSAudio.m18 = value2;
            fDecibelsPerMillibelC_BGSAudio.m1c = value2;
            value7 = cur;
        }
    }
    else
    {
        fDecibelsPerMillibelC_BGSAudio.m14 = 0;
        fDecibelsPerMillibelC_BGSAudio.m18 = 0;
        fDecibelsPerMillibelC_BGSAudio.m1c = 0;
    }
}
}   // namespace ns_BGSAudio_KillSDM

// @f4 0x14082f2d0  shared/audio/BGSAudio.cpp:431
namespace ns_BGSAudio_ResolveSoundID {
void* TESForm_GetFormByNumericID(void* object, void* source);
void* FormToSoundDescriptor_BSISoundDescriptor(void* object, void* source);

void* BGSAudio_ResolveSoundID(void* aiFormID, void* aprDescriptor)
{
    void* result = TESForm_GetFormByNumericID(aiFormID, aprDescriptor);
    return FormToSoundDescriptor_BSISoundDescriptor(result, aprDescriptor);
}
}   // namespace ns_BGSAudio_ResolveSoundID

// @f4 0x14082f300  shared/audio/BGSAudio.cpp:441
namespace ns_BGSAudio_ResolveSoundName {
void FormToSoundDescriptor_BSISoundDescriptor(void*, void*);
void* BGSAudio_FindSoundForm(void*, void*);

void BGSAudio_ResolveSoundName(void* apFormName, void* aprDescriptor)
{
    void* result = BGSAudio_FindSoundForm(apFormName, aprDescriptor);
    FormToSoundDescriptor_BSISoundDescriptor(result, aprDescriptor);
}
}   // namespace ns_BGSAudio_ResolveSoundName

// @f4 0x14082f330  shared/audio/BGSAudio.cpp:454
namespace ns_BGSAudio_KeywordListToSoundData {
// The block of a BSTArray on the scrap heap: the heap, then the data.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}

    ScrapHeap* scrapHeap;
    void* data;
    uint32_t capacity;
};

struct ScrapKeyArray;

void BSTArrayBase_ctor(BSTArrayBase* base) throw();  // BSTArrayBase constructor
void BSTArrayBase_dtor(BSTArrayBase* base) throw();  // BSTArrayBase destructor
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t itemSize) throw();  // reserve
void BSScrapArrayAllocator_Deallocate(ScrapKeyArray* array) throw();  // frees the allocator's block

// A BSTArray of pointers on the scrap heap.
struct ScrapKeyArray {
    ScrapKeyArray(uint32_t reserve)
    {
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, reserve, sizeof(void*));
    }
    ~ScrapKeyArray()
    {
        if (allocator.data) {
            BSScrapArrayAllocator_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct KeyedEntrySource {
    char pad00[0x18];
    uint32_t count;
};

struct KeyedEntryCache;
extern KeyedEntryCache SKMSearchTree;

void BSTArray_CopyTo_BGSKeyword_BSScrapArrayAllocator(KeyedEntrySource* source, ScrapKeyArray& keys) throw();  // collects the keys
void PrepareKeywordArray(ScrapKeyArray& keys) throw();                             // sorts the keys
void* KeywordStringSearchTree_GetClosestMapping(KeyedEntryCache* cache, ScrapKeyArray& keys) throw();    // finds the entry for the keys

// src: reasoned name (collects and sorts the source's keys, then looks up the matching cached entry)
bool FindCachedEntry(KeyedEntrySource* arKeywordA, void** arpMapping)
{
    ScrapKeyArray localKeywordA(arKeywordA->count);
    BSTArray_CopyTo_BGSKeyword_BSScrapArrayAllocator(arKeywordA, localKeywordA);
    PrepareKeywordArray(localKeywordA);
    *arpMapping = KeywordStringSearchTree_GetClosestMapping(&SKMSearchTree, localKeywordA);
    return *arpMapping != 0;
}
}   // namespace ns_BGSAudio_KeywordListToSoundData

// @f4 0x14082f400  shared/audio/BGSAudio.cpp:480
namespace ns_BGSAudio_GetSoundKeywordPriority {
extern char str_empty[];


int BGSAudio_GetSoundKeywordPriority(BGSKeyword* arSoundKeyword)
{
    const char* name = arSoundKeyword->GetFormEditorID();
    const char* cursor = name ? name : str_empty;

    while (!isdigit((unsigned char)*cursor) && *cursor != '\0')
        ++cursor;

    int value = atoi(cursor);
    if (value < 0)
        value = -value;
    return value;
}
}   // namespace ns_BGSAudio_GetSoundKeywordPriority

// @f4 0x14082f470  shared/audio/BGSAudio.cpp:500
namespace ns_BGSAudio_RegisterAllKeywordMappings {
struct KeywordStringSearchNode;

struct KeywordStringSearchTree
{
    BSTArrayHeapAllocator nodes;
    BSTArrayBase nodeCount;
    uint8_t pad18[0x8];
    void* field20;
    uint8_t pad28[0x18];
    void* field40;
};

struct TESForm
{
    uint8_t pad00[0x10];
    uint32_t flags10;
};

struct TESDataHandler
{
    uint8_t pad000[0xe48];
    BSTArrayHeapAllocator formsAllocator;
    BSTArrayBase formsCount;
};

extern KeywordStringSearchTree SKMSearchTree;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

extern "C" void BSTArray_ForEach_KeywordStringSearchNode(KeywordStringSearchTree* tree, void* functor);
extern "C" void KeywordStringSearchTree_Insert(KeywordStringSearchTree* tree, TESForm* form);
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* allocator);

namespace BGSAudio
{
// src: PC_PDB_2019 0x14082f470
void RegisterAllKeywordMappings()
{
    uint8_t functor[1];
    BSTArray_ForEach_KeywordStringSearchNode(&SKMSearchTree, functor);

    if (SKMSearchTree.nodes.data != nullptr) {
        BSTArrayHeapAllocator_Deallocate(&SKMSearchTree.nodes);
        SKMSearchTree.nodeCount.size = 0;
    }
    SKMSearchTree.field20 = nullptr;

    TESDataHandler* handler = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    TESForm** begin = handler->formsCount.size == 0 ? nullptr : static_cast<TESForm**>(handler->formsAllocator.data);
    TESForm** end = handler->formsCount.size == 0 ? nullptr : static_cast<TESForm**>(handler->formsAllocator.data) + handler->formsCount.size;

    for (TESForm** it = begin; it != end; ++it) {
        TESForm* form = *it;
        if (form == nullptr)
            continue;
        uint32_t flags = form->flags10;
        uint32_t bit = flags >> 5;
        if (static_cast<uint8_t>(bit) & 1U)
            continue;
        KeywordStringSearchTree_Insert(&SKMSearchTree, form);
    }
}
}
}   // namespace ns_BGSAudio_RegisterAllKeywordMappings

// @f4 0x14082f530  shared/audio/BGSAudio.cpp:564
namespace ns_BGSAudio_PlayOneShot_BGSSoundDescriptorForm {
class BGSSoundDescriptorForm;
class NiAVObject;
class NiPoint3;
void BSSoundHandle_Play(void*);
uint8_t BSSoundHandle_SetPosition(void*, void*);
void BSSoundHandle_SetObjectToFollow(void*, void*);
void* BSAudioManager_QInstance();
void* BSAudioManager_GetSoundHandle(void*, void*, void*, float, int, __int64);
float BSAudioManager_GetListenerDistance(void*, void*);

void BGSAudio_PlayOneShot_BGSSoundDescriptorForm(const BGSSoundDescriptorForm* apSound, uint32_t aiOtherFlags, void* apPosition, NiAVObject* apToFollow)
{
    if (apSound == 0) return;

    float distance;
    if (apPosition != 0)
    {
        void* mgr = BSAudioManager_QInstance();
        distance = BSAudioManager_GetListenerDistance(mgr, apPosition);
    }
    else
    {
        distance = 0.0f;
    }

    struct { uint32_t a; uint8_t b; uint8_t c; } soundHand;
    soundHand.a = 0xffffffff;
    soundHand.b = 0;
    soundHand.c = 0;

    aiOtherFlags |= 0x10;

    BSAudioManager_GetSoundHandle((BSAudioManager_QInstance()), &soundHand, (uint8_t*)apSound + 0x20, distance, aiOtherFlags, 0);

    if (apToFollow != 0)
    {
        BSSoundHandle_SetObjectToFollow(&soundHand, apToFollow);
    }
    else if (apPosition != 0)
    {
        BSSoundHandle_SetPosition(&soundHand, apPosition);
    }

    BSSoundHandle_Play(&soundHand);
}
}   // namespace ns_BGSAudio_PlayOneShot_BGSSoundDescriptorForm

// @f4 0x14082f610  shared/audio/BGSAudio.cpp:588
namespace ns_BGSAudio_PlayOneShot_char {
// BSResource::PrepareName: joins the prefix and the name into the buffer. // src: PDB 1.10.155
extern "C" const char* BSResource_PrepareName(char* apBuffer, int aBufferSize, const char* apName, const char* apPrefix);

// BSResource::ID: file, extension and directory hashes of a path. // src: PDB 1.10.155
struct ID
{
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

// BSResource::ID::ID(ID* apID, const char* apName): fills the ID, returns `apID`. // src: PDB 1.10.155
extern "C" ID* BSResource_ID_ctor_char_BSResourceID(ID* apID, const char* apName);

// BSAudioManager::QInstance: returns the audio manager singleton. // src: PDB 1.10.155
extern "C" void* BSAudioManager_QInstance();


// BSAudioManager::GetSoundHandleByFile: resolves a sound handle by resource ID. // src: PDB 1.10.155
extern "C" void BSAudioManager_GetSoundHandleByFile(void* apManager, BSSoundHandle* apSound, ID* apID, int aOtherFlags, unsigned char aUnk, const char* apFilename);

// BSSoundHandle::Play: starts playback of the handle. // src: PDB 1.10.155
extern "C" void BSSoundHandle_Play(BSSoundHandle* apSound);

extern const char str_sound[];  // "sound\\"

// BGSAudio::PlayOneShot // src: PDB 1.10.155
void BGSAudio_PlayOneShot_char(const char* apFilename, unsigned int aiOtherFlags)
{
    BSSoundHandle soundHand;
    soundHand.iSoundID = 0xFFFFFFFF;
    soundHand.bAssumeSuccess = false;
    soundHand.eState = 0;

    // Buffer and the resolved name homed together. // src: PDB 1.10.155
    struct SoundNameContext
    {
        char cBuff[260];
        const char* pName;
    };
    SoundNameContext nameCtx;
    const char* prepared = BSResource_PrepareName(nameCtx.cBuff, 260, apFilename, str_sound);
    nameCtx.pName = prepared;

    ID tmpID;
    BSResource_ID_ctor_char_BSResourceID(&tmpID, prepared);

    BSAudioManager_GetSoundHandleByFile(BSAudioManager_QInstance(), &soundHand, &tmpID, aiOtherFlags | 0x10, 0x80, apFilename);
    BSSoundHandle_Play(&soundHand);
}
}   // namespace ns_BGSAudio_PlayOneShot_char

// @f4 0x14082f6b0  shared/audio/BGSAudio.cpp:601
namespace ns_BGSAudio_GetSoundDescriptor_uint {
// src: reasoned name. A form as seen here: its flags at +0x10, its type byte at +0x1a and, for a reference, its base
// object at +0x68.
struct ResolvedForm {
    char unk00[0x10];
    uint32_t flags;    // 10
    char unk14[6];
    uint8_t formType;  // 1A
    char unk1B[0x4d];
    void* baseObject;  // 68
};

ResolvedForm* TESForm_GetFormByNumericID();                    // the form asked about
void TESForm_InitItem(ResolvedForm* reference);  // loads the reference's data

// Whether flag bit 3 (data loaded) is set.
inline bool IsLoaded(ResolvedForm* form)
{
    return (form->flags >> 3) & 1;
}

// src: reasoned name (one instance of a template). The object behind the form: a reference's base object (loading the
// reference first when needed), the form itself when it is of type 0x84, otherwise null.
void* BGSAudio_GetSoundDescriptor_uint()
{
    ResolvedForm* form = TESForm_GetFormByNumericID();
    void* result = 0;
    if (form) {
        if (form->formType == 0x12) {
            if (!IsLoaded(form)) {
                TESForm_InitItem(form);
            }
            return form->baseObject;
        }
        if (form->formType == 0x84) {
            result = form;
        }
    }
    return result;
}
}   // namespace ns_BGSAudio_GetSoundDescriptor_uint

// @f4 0x14082f700  shared/audio/BGSAudio.cpp:611
namespace ns_BGSAudio_GetSoundDescriptor_char {
// src: reasoned name. A form as seen here: its flags at +0x10, its type byte at +0x1a and, for a reference, its base
// object at +0x68.
struct ResolvedForm {
    char unk00[0x10];
    uint32_t flags;    // 10
    char unk14[6];
    uint8_t formType;  // 1A
    char unk1B[0x4d];
    void* baseObject;  // 68
};

ResolvedForm* BGSAudio_FindSoundForm();                    // the form asked about
void TESForm_InitItem(ResolvedForm* reference);  // loads the reference's data

// Whether flag bit 3 (data loaded) is set.
inline bool IsLoaded(ResolvedForm* form)
{
    return (form->flags >> 3) & 1;
}

// src: reasoned name (one instance of a template). The object behind the form: a reference's base object (loading the
// reference first when needed), the form itself when it is of type 0x84, otherwise null.
void* BGSAudio_GetSoundDescriptor_char()
{
    ResolvedForm* form = BGSAudio_FindSoundForm();
    void* result = 0;
    if (form) {
        if (form->formType == 0x12) {
            if (!IsLoaded(form)) {
                TESForm_InitItem(form);
            }
            return form->baseObject;
        }
        if (form->formType == 0x84) {
            result = form;
        }
    }
    return result;
}
}   // namespace ns_BGSAudio_GetSoundDescriptor_char

// @f4 0x14082f750  shared/audio/BGSAudio.cpp:627
namespace ns_BGSAudio_RegisterSoundForm {

namespace BSCRC32 {
enum ForceCaseMode { kNone = 0, kLower = 1 };
unsigned int GenerateCRC(unsigned int& arCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiSeed);
}

namespace BGSAudio {
void RegisterSoundForm(const char* apName, TESForm* pSound);
}


template <class Key>
struct BSTScatterTableDefaultHashPolicy {};


template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int Shift>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel {
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;

    struct NoOpPreviousValueFunctor {};

    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& aKey, const mapped_type& aValue, Functor& arFunctor);

    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    entry_type* sentinel;
    uint64_t pad18;
    entry_type* entries;
};

template <class Traits>
struct BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    static unsigned int CalcHash(const typename Traits::key_type& aKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        return uiHash;
    }

    void Insert(const typename Traits::key_type& aKey, const typename Traits::mapped_type& aValue) {
        const unsigned int uiHash = CalcHash(aKey);
        NoOpPreviousValueFunctor functor;
        while (!this->SetAt(this->entries, uiHash, aKey, aValue, functor)) {
            Rehash();
        }
    }

private:
    friend void BGSAudio::RegisterSoundForm(const char* apName, TESForm* pSound);

    void Rehash();
};

typedef BSTScatterTableTraits<unsigned int, TESForm*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm*, BSTScatterTableDefaultKVStorage> >, 8>
    SoundFormTraits;

extern BSTScatterTableBase<SoundFormTraits> SoundLookupMap_at_8; // sound forms by name CRC

namespace BGSAudio {

// src: PC_PDB_2019 0x14082f750
void RegisterSoundForm(const char* apName, TESForm* pSound) {
    if (apName) {
        unsigned int uikey = 0;
        if (pSound) {
            BSCRC32::GenerateCRC(uikey, apName, BSCRC32::kLower, 0);
            SoundLookupMap_at_8.Insert(uikey, pSound);
        }
    }
}

}
}   // namespace ns_BGSAudio_RegisterSoundForm

// @f4 0x14082f830  shared/audio/BGSAudio.cpp:640
namespace ns_BGSAudio_FindSoundForm {
namespace BSCRC32
{
    enum ForceCaseMode { FCM_NONE = 0, FCM_LOWER = 1 };
    unsigned int GenerateCRC(unsigned int& aruiCRC, const char* __restrict apString, ForceCaseMode aeCaseMode, unsigned int auiSeed);
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiValue, unsigned int auiSeed);
}


template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> entry_type;

    __forceinline const entry_type* Find(const K& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        if (!pTable) {
            return 0;
        }
        const entry_type* pFound = 0;
        {
            const entry_type* pEntry = &pTable[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAt(const K& akKey, V& arValue) const
    {
        const entry_type* pEntry = Find(akKey);
        bool bFound = pEntry != 0;
        if (bFound) {
            arValue = pEntry->value;
        }
        return bFound;
    }

    char pad00[0x0c];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    char pad20[0x08];
    entry_type* pTable;
};

extern "C" BSTHashMap<unsigned int, TESForm*> SoundLookupMap;

namespace BGSAudio
{
// src: PC_PDB_2019 0x14082f830
TESForm* FindSoundForm(const char* apName)
{
    unsigned int uikey = 0;
    TESForm* pResult = 0;
    if (apName) {
        BSCRC32::GenerateCRC(uikey, apName, BSCRC32::FCM_LOWER, 0);
        TESForm* pForm;
        if (SoundLookupMap.GetAt(uikey, pForm))
            pResult = pForm;
    }
    return pResult;
}
}
}   // namespace ns_BGSAudio_FindSoundForm

// @f4 0x14082f8e0  shared/audio/BGSAudio.cpp:684
namespace ns_BGSAudio_UpdateSidechainCompression {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

// The input range of the sidechain level.
extern float fSidechainThresholdMinAmp;   // lowest
extern float fSidechainThresholdMaxAmp;   // highest
// How fast the compression rises and falls, per millisecond.
extern float fSidechainAttackDeltaPerMS;
extern float fSidechainReleaseDeltaPerMS;
// The current compression (0 to 1) and when it was last updated.
extern float fSidechainTransitionPct;
extern unsigned __int64 uiSidechainLastUpdate;

// Applies the current compression to the audio.
void UpdateCategoryCompressionLevels();

template <class T>
inline T Min(T a, T b) { return a >= b ? b : a; }
template <class T>
inline T Max(T a, T b) { return a > b ? a : b; }

namespace BGSAudio {
void UpdateSidechainCompression(float level);
}

// src: the shared symbol map (name and signature)
void BGSAudio::UpdateSidechainCompression(float afLevel)
{
    const unsigned __int64 now = GetTickCount64();
    const unsigned __int64 elapsed = now - uiSidechainLastUpdate;
    const float target = Min(Max((afLevel - fSidechainThresholdMinAmp) / (fSidechainThresholdMaxAmp - fSidechainThresholdMinAmp), 0.0f), 1.0f);
    const float current = fSidechainTransitionPct;
    if (target > current) {
        const float value = (float)elapsed * fSidechainAttackDeltaPerMS + current;
        fSidechainTransitionPct = !(value >= target) ? value : target;
        UpdateCategoryCompressionLevels();
    } else if (!(target >= current)) {
        const float value = current - (float)elapsed * fSidechainReleaseDeltaPerMS;
        fSidechainTransitionPct = value > 0.0f ? value : 0.0f;
        UpdateCategoryCompressionLevels();
    }
    uiSidechainLastUpdate = now;
}
}   // namespace ns_BGSAudio_UpdateSidechainCompression

// @f4 0x14082fa30  shared/audio/BGSAudio.cpp:345
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* DefaultCategorySnapshot_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QDefaultCategorySnapshot()
{
    return ESMDataReady ? DefaultCategorySnapshot_pForm : 0;
}

// @f4 0x14082fa50  shared/audio/BGSAudio.cpp:347
namespace ns_BGSAudio_SetESMDataReady {
// mov byte ptr [rip -> ESMDataReady], cl. // src: reasoned name

extern "C" { extern unsigned char ESMDataReady; }

void BGSAudio_SetESMDataReady(bool abVal)
{
    ESMDataReady = abVal;
}
}   // namespace ns_BGSAudio_SetESMDataReady

// @f4 0x14082fa60  shared/audio/BGSAudio.cpp:348
extern float fSpeedOfSoundDefault_uValue_str;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float BGSAudio_QDefaultSpeedOfSound()
{
    return fSpeedOfSoundDefault_uValue_str;
}

// @f4 0x14082fa70  shared/audio/BGSAudio.cpp:349
namespace ns_BGSAudio_QRadioFuzzyRange {
extern float fRadioStationFuzzyRange_uValue_str;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float BGSAudio_QRadioFuzzyRange()
{
    return fRadioStationFuzzyRange_uValue_str;
}
}   // namespace ns_BGSAudio_QRadioFuzzyRange

// @f4 0x14082fa80  shared/audio/BGSAudio.cpp:350
extern uint16_t uiRadioStaticAttackTimeMS_uValue_str;

uint32_t BGSAudio_QRadioStaticAttackTimeMS()
{
    return uiRadioStaticAttackTimeMS_uValue_str;
}

// @f4 0x14082fa90  shared/audio/BGSAudio.cpp:351
extern float fPipboyRadioMinFrequency_uValue_str;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float BGSAudio_QPipboyRadioMinFrequency()
{
    return fPipboyRadioMinFrequency_uValue_str;
}

// @f4 0x14082faa0  shared/audio/BGSAudio.cpp:352
extern float fPipboyRadioMaxFrequency_uValue_str;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float BGSAudio_QPipboyRadioMaxFrequency()
{
    return fPipboyRadioMaxFrequency_uValue_str;
}

// @f4 0x14082fab0  shared/audio/BGSAudio.cpp:353
namespace ns_BGSAudio_QRadioStaticSound {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* RadioStaticSound_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QRadioStaticSound()
{
    return ESMDataReady ? RadioStaticSound_pForm : 0;
}
}   // namespace ns_BGSAudio_QRadioStaticSound

// @f4 0x14082fad0  shared/audio/BGSAudio.cpp:354
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* RadioOnSound_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QRadioOnSound()
{
    return ESMDataReady ? RadioOnSound_pForm : 0;
}

// @f4 0x14082faf0  shared/audio/BGSAudio.cpp:355
namespace ns_BGSAudio_QRadioOffSound {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* RadioOffSound_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QRadioOffSound()
{
    return ESMDataReady ? RadioOffSound_pForm : 0;
}
}   // namespace ns_BGSAudio_QRadioOffSound

// @f4 0x14082fb10  shared/audio/BGSAudio.cpp:356
namespace ns_BGSAudio_QDefaultTerminalLoop {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* TerminalLoop_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QDefaultTerminalLoop()
{
    return ESMDataReady ? TerminalLoop_pForm : 0;
}
}   // namespace ns_BGSAudio_QDefaultTerminalLoop

// @f4 0x14082fb30  shared/audio/BGSAudio.cpp:357
namespace ns_BGSAudio_QPipboyRadioSoundCategory {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* PipboyRadioSoundCategory_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPipboyRadioSoundCategory()
{
    return ESMDataReady ? PipboyRadioSoundCategory_pForm : 0;
}
}   // namespace ns_BGSAudio_QPipboyRadioSoundCategory

// @f4 0x14082fb50  shared/audio/BGSAudio.cpp:358
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* WorldRadioSoundCategory_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QWorldRadioSoundCategory()
{
    return ESMDataReady ? WorldRadioSoundCategory_pForm : 0;
}

// @f4 0x14082fb70  shared/audio/BGSAudio.cpp:359
namespace ns_BGSAudio_QPlayerVoiceSoundCategory {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* PlayerVoiceSoundCategory_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPlayerVoiceSoundCategory()
{
    return ESMDataReady ? PlayerVoiceSoundCategory_pForm : 0;
}
}   // namespace ns_BGSAudio_QPlayerVoiceSoundCategory

// @f4 0x14082fb90  shared/audio/BGSAudio.cpp:360
namespace ns_BGSAudio_QDialogVoiceSoundCategory {
class BGSSoundCategory;
// src: reasoned name. The object the getter reads; its pointer at +0x5d0 is returned.
struct HeldState {
    char unk000[0x5d0];
    void* value;  // 5d0
};

extern bool ESMDataReady;  // whether the state is available

HeldState* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x5d0 while the state is available, else null.
void* BGSAudio_QDialogVoiceSoundCategory()
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    }
    return 0;
}
}   // namespace ns_BGSAudio_QDialogVoiceSoundCategory

// @f4 0x14082fbc0  shared/audio/BGSAudio.cpp:361
namespace ns_BGSAudio_QNonDialogVoiceSoundCategory {
class BGSSoundCategory;
// src: reasoned name. The state object the getter reads; its pointer at +0x5d8 is returned.
struct HeldState5D8 {
    char unk000[0x5d8];
    void* value;  // 5d8
};

extern bool ESMDataReady;  // whether the state is available

HeldState5D8* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x5d8 while the state is available, else null.
void* BGSAudio_QNonDialogVoiceSoundCategory()
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    }
    return 0;
}
}   // namespace ns_BGSAudio_QNonDialogVoiceSoundCategory

// @f4 0x14082fbf0  shared/audio/BGSAudio.cpp:362
namespace ns_BGSAudio_QFadeFXDuringDialogueSoundCategory {
class BGSSoundCategory;
// src: reasoned name. The state object the getter reads; its pointer at +0x5e0 is returned.
struct HeldState5E0 {
    char unk000[0x5e0];
    void* value;  // 5e0
};

extern bool ESMDataReady;  // whether the state is available

HeldState5E0* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x5e0 while the state is available, else null.
void* BGSAudio_QFadeFXDuringDialogueSoundCategory()
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    }
    return 0;
}
}   // namespace ns_BGSAudio_QFadeFXDuringDialogueSoundCategory

// @f4 0x14082fc20  shared/audio/BGSAudio.cpp:363
namespace ns_BGSAudio_QMasterSoundCategory {
class BGSSoundCategory;
// src: reasoned name. The state object the getter reads; its pointer at +0x618 is returned.
struct HeldState618 {
    char unk000[0x618];
    void* value;  // 618
};

extern bool ESMDataReady;  // whether the state is available

HeldState618* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x618 while the state is available, else null.
void* BGSAudio_QMasterSoundCategory()
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    }
    return 0;
}
}   // namespace ns_BGSAudio_QMasterSoundCategory

// @f4 0x14082fc50  shared/audio/BGSAudio.cpp:364
namespace ns_BGSAudio_QHolotapeSoundCategory {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* HolotapeSoundCategory_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QHolotapeSoundCategory()
{
    return ESMDataReady ? HolotapeSoundCategory_pForm : 0;
}
}   // namespace ns_BGSAudio_QHolotapeSoundCategory

// @f4 0x14082fc70  shared/audio/BGSAudio.cpp:365
namespace ns_BGSAudio_QPauseDuringLoadingMenuCategory {
class BGSSoundCategory;
// src: reasoned name. The state object the getter reads; its pointer at +0x5f8 is returned.
struct HeldState5F8 {
    char unk000[0x5f8];
    void* value;  // 5f8
};

extern bool ESMDataReady;  // whether the state is available

HeldState5F8* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x5f8 while the state is available, else null.
void* BGSAudio_QPauseDuringLoadingMenuCategory()
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    }
    return 0;
}
}   // namespace ns_BGSAudio_QPauseDuringLoadingMenuCategory

// @f4 0x14082fca0  shared/audio/BGSAudio.cpp:366
namespace ns_BGSAudio_QMusicCategory {
class BGSSoundCategory;
// src: reasoned name. The state object the getter reads; its pointer at +0x600 is returned.
struct HeldState600 {
    char unk000[0x600];
    void* value;  // 600
};

extern bool ESMDataReady;  // whether the state is available

HeldState600* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x600 while the state is available, else null.
void* BGSAudio_QMusicCategory()
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    }
    return 0;
}
}   // namespace ns_BGSAudio_QMusicCategory

// @f4 0x14082fcd0  shared/audio/BGSAudio.cpp:367
namespace ns_BGSAudio_QMainMenuSoundCategory {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* MainMenuSoundCategory_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QMainMenuSoundCategory()
{
    return ESMDataReady ? MainMenuSoundCategory_pForm : 0;
}
}   // namespace ns_BGSAudio_QMainMenuSoundCategory

// @f4 0x14082fcf0  shared/audio/BGSAudio.cpp:368
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* WeatherSoundCategory_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QWeatherSoundCategory()
{
    return ESMDataReady ? WeatherSoundCategory_pForm : 0;
}

// @f4 0x14082fd10  shared/audio/BGSAudio.cpp:369
namespace ns_BGSAudio_QRadioMusicTypeOverride {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* RadioMusicTypeOverride_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QRadioMusicTypeOverride()
{
    return ESMDataReady ? RadioMusicTypeOverride_pForm : 0;
}
}   // namespace ns_BGSAudio_QRadioMusicTypeOverride

// @f4 0x14082fd30  shared/audio/BGSAudio.cpp:370
namespace ns_BGSAudio_QDungeonClearedMusic {
class BGSMusicType;
// src: reasoned name. The state object the getter reads; its pointer at +0x70 is returned.
struct HeldState70 {
    char unk000[0x70];
    void* value;  // 70
};

extern bool ESMDataReady;  // whether the state is available

HeldState70* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x70 while the state is available, else null.
void* BGSAudio_QDungeonClearedMusic()
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    }
    return 0;
}
}   // namespace ns_BGSAudio_QDungeonClearedMusic

// @f4 0x14082fd60  shared/audio/BGSAudio.cpp:371
namespace ns_BGSAudio_QBattleMusic {
class BGSMusicType;
// src: reasoned name. The state object the getter reads; its pointer at +0x60 is returned.
struct HeldState60 {
    char unk000[0x60];
    void* value;  // 60
};

extern bool ESMDataReady;  // whether the state is available

HeldState60* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x60 while the state is available, else null.
void* BGSAudio_QBattleMusic()
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    }
    return 0;
}
}   // namespace ns_BGSAudio_QBattleMusic

// @f4 0x14082fd90  shared/audio/BGSAudio.cpp:372
namespace ns_BGSAudio_QDeathMusic {
class BGSMusicType;
// src: reasoned name. The state object the getter reads; its pointer at +0x68 is returned.
struct HeldState68 {
    char unk00[0x68];
    void* value;  // 68
};

extern bool ESMDataReady;  // whether the state is available

HeldState68* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x68 while the state is available, else null.
void* BGSAudio_QDeathMusic()
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    }
    return 0;
}
}   // namespace ns_BGSAudio_QDeathMusic

// @f4 0x14082fdc0  shared/audio/BGSAudio.cpp:373
namespace ns_BGSAudio_QPlayerSoundKeyword {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* PlayerSoundKeyword_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPlayerSoundKeyword()
{
    return ESMDataReady ? PlayerSoundKeyword_pForm : 0;
}
}   // namespace ns_BGSAudio_QPlayerSoundKeyword

// @f4 0x14082fde0  shared/audio/BGSAudio.cpp:374
namespace ns_BGSAudio_QPowerArmorHelmetEffect {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* PowerArmorHelmetEffect_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPowerArmorHelmetEffect()
{
    return ESMDataReady ? PowerArmorHelmetEffect_pForm : 0;
}
}   // namespace ns_BGSAudio_QPowerArmorHelmetEffect

// @f4 0x14082fe00  shared/audio/BGSAudio.cpp:375
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* PowerArmorHelmetEffectFP_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPowerArmorHelmetEffectFP()
{
    return ESMDataReady ? PowerArmorHelmetEffectFP_pForm : 0;
}

// @f4 0x14082fe20  shared/audio/BGSAudio.cpp:376
namespace ns_BGSAudio_QWorldRadioOutputModel {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* WorldRadioOutputModel_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QWorldRadioOutputModel()
{
    return ESMDataReady ? WorldRadioOutputModel_pForm : 0;
}
}   // namespace ns_BGSAudio_QWorldRadioOutputModel

// @f4 0x14082fe40  shared/audio/BGSAudio.cpp:377
namespace ns_BGSAudio_QPipboyMusicOutputModel {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* PipboyMusicOutputModel_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPipboyMusicOutputModel()
{
    return ESMDataReady ? PipboyMusicOutputModel_pForm : 0;
}
}   // namespace ns_BGSAudio_QPipboyMusicOutputModel

// @f4 0x14082fe60  shared/audio/BGSAudio.cpp:378
namespace ns_BGSAudio_QPipboyVoiceOutputModel {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* PipboyVoiceOutputModel_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPipboyVoiceOutputModel()
{
    return ESMDataReady ? PipboyVoiceOutputModel_pForm : 0;
}
}   // namespace ns_BGSAudio_QPipboyVoiceOutputModel

// @f4 0x14082fe80  shared/audio/BGSAudio.cpp:379
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* PipboyHolotapeOutputModel_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPipboyHolotapeOutputModel()
{
    return ESMDataReady ? PipboyHolotapeOutputModel_pForm : 0;
}

// @f4 0x14082fea0  shared/audio/BGSAudio.cpp:380
namespace ns_BGSAudio_QPlayer1stVoiceOutputModel {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* Player1stVoiceOutputModel_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPlayer1stVoiceOutputModel()
{
    return ESMDataReady ? Player1stVoiceOutputModel_pForm : 0;
}
}   // namespace ns_BGSAudio_QPlayer1stVoiceOutputModel

// @f4 0x14082fec0  shared/audio/BGSAudio.cpp:381
namespace ns_BGSAudio_QPlayer1stOtherOutputModel {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* Player1stOtherOutputModel_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPlayer1stOtherOutputModel()
{
    return ESMDataReady ? Player1stOtherOutputModel_pForm : 0;
}
}   // namespace ns_BGSAudio_QPlayer1stOtherOutputModel

// @f4 0x14082fee0  shared/audio/BGSAudio.cpp:382
namespace ns_BGSAudio_QPlayer3rdVoiceOutputModel {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* Player3rdVoiceOutputModel_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPlayer3rdVoiceOutputModel()
{
    return ESMDataReady ? Player3rdVoiceOutputModel_pForm : 0;
}
}   // namespace ns_BGSAudio_QPlayer3rdVoiceOutputModel

// @f4 0x14082ff00  shared/audio/BGSAudio.cpp:383
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* Player3rdOtherOutputModel_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPlayer3rdOtherOutputModel()
{
    return ESMDataReady ? Player3rdOtherOutputModel_pForm : 0;
}

// @f4 0x14082ff20  shared/audio/BGSAudio.cpp:384
namespace ns_BGSAudio_QUIOutputModel {
class BGSSoundOutput;
// src: reasoned name. The state object the getter reads; its pointer at +0x640 is returned.
struct HeldState640 {
    char unk000[0x640];
    void* value;  // 640
};

extern bool ESMDataReady;  // whether the state is available

HeldState640* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x640 while the state is available, else null.
void* BGSAudio_QUIOutputModel()
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    }
    return 0;
}
}   // namespace ns_BGSAudio_QUIOutputModel

// @f4 0x14082ff50  shared/audio/BGSAudio.cpp:385
namespace ns_BGSAudio_QDefaultReverb {
class BGSReverbParameters;
// src: reasoned name. The state object the getter reads; its pointer at +0x648 is returned.
struct HeldState648 {
    char unk000[0x648];
    void* value;  // 648
};

extern bool ESMDataReady;  // whether the state is available

HeldState648* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x648 while the state is available, else null.
void* BGSAudio_QDefaultReverb()
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    }
    return 0;
}
}   // namespace ns_BGSAudio_QDefaultReverb

// @f4 0x14082ff80  shared/audio/BGSAudio.cpp:386
namespace ns_BGSAudio_QPlayerVoiceHelmetReverb {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* PlayerVoiceHelmetReverb_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPlayerVoiceHelmetReverb()
{
    return ESMDataReady ? PlayerVoiceHelmetReverb_pForm : 0;
}
}   // namespace ns_BGSAudio_QPlayerVoiceHelmetReverb

// @f4 0x140830340  shared/audio/BGSAudio.cpp:109
namespace ns_BGSAudio_lambda_6c017379_operator_call {
// addr: 0x140830340
// src: reasoned from PC_PDB_2019 0x140830340
// <lambda_6c0173791519c260e48c027743c47461>::operator()(apKeyword), BGSAudio.cpp

extern unsigned char str_empty;

class BGSKeyword
{
public:
    virtual void slot00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void slot05();
    virtual void slot06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame();
    virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete(); virtual void SetAltered();
    virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void slot50(); virtual void slot51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag();
    virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength();

    virtual const char* GetFullName() const;
};

// BSTTuple<unsigned int, const BGSKeyword*>
struct Tuple
{
    unsigned int first;
    const BGSKeyword* second;
};

// BSTArray<BSTTuple<unsigned int, const BGSKeyword*>, BSScrapArrayAllocator>
struct Array
{
    template <class Pred>
    unsigned int FindIf(const Pred& aPred, unsigned int auiStart = 0) const
    {
        unsigned int index = 0xffffffffu;
        for (unsigned int i = auiStart; i < uiSize; ++i)
        {
            if (index != 0xffffffffu)
                break;
            if (aPred(pData[i]))
                index = i;
        }
        return index;
    }

    void* pAllocator;
    Tuple* pData;
    unsigned int uiCapacity;
    unsigned int uiPad14;
    unsigned int uiSize;
};

// BSTArray<...>::Add<unsigned int, const BGSKeyword*>(key, value)
unsigned int BSTArray_Add_uint_BGSKeyword(Array* apArray, unsigned int aKey, const BGSKeyword* aValue);

struct KeyMatch
{
    unsigned int uiKey;

    bool operator()(const Tuple& aItem) const
    {
        return aItem.first == uiKey;
    }
};

struct Lambda
{
    Array* pArray;

    int BGSAudio_lambda_6c017379_operator_call(const BGSKeyword* apKeyword) const;
};

int Lambda::BGSAudio_lambda_6c017379_operator_call(const BGSKeyword* apKeyword) const
{
    const char* pName = apKeyword->GetFullName();
    const unsigned char* pDigit = reinterpret_cast<const unsigned char*>(
        pName ? pName : reinterpret_cast<const char*>(&str_empty));

    while (!isdigit(*pDigit) && *pDigit)
        ++pDigit;

    int iValue = atoi(reinterpret_cast<const char*>(pDigit));
    if (iValue < 0)
        iValue = -iValue;
    unsigned int id = iValue;

    KeyMatch match = { id };
    unsigned int index = pArray->FindIf(match);
    if (index != 0xffffffffu)
        pArray->pData[index].second = apKeyword;
    else
        BSTArray_Add_uint_BGSKeyword(pArray, id, apKeyword);
    return BSContainer::Continue;
}
}   // namespace ns_BGSAudio_lambda_6c017379_operator_call

// @f4 0x140830460  shared/audio/BGSAudio.cpp:133
namespace ns_BGSAudio_lambda_3bd7ec2c_operator_call {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name. The item handed to the collector; its pointer at +8 is collected.
struct CollectedItem {
    void* unk00;  // 00
    void* value;  // 08
};

// src: reasoned name. A visitor that appends each item's pointer to a scrap array.
struct ScrapCollectVisitor {
    ScrapPointerArray* array;  // 00
};

// src: reasoned name (one instance of a collect visitor template). Appends the item's pointer to the array and
// asks for the next item.
uint32_t BGSAudio_lambda_3bd7ec2c_operator_call(ScrapCollectVisitor* visitor, CollectedItem* arRankedKW)
{
    ScrapPointerArray* array = visitor->array;
    uint32_t index = array->AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(array), array->capacity,
                                             sizeof(void*));
    if (index != static_cast<uint32_t>(-1)) {
        new (&static_cast<void**>(array->data)[index]) void*(arRankedKW->value);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSAudio_lambda_3bd7ec2c_operator_call

// @f4 0x140830530  shared/audio/BGSAudio.cpp:170
namespace ns_BGSAudio_lambda_e6371a22_operator_call {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct KeywordStringSearchNode {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void KeywordStringSearchNode_ClearAllChildren(KeywordStringSearchNode* array);

// Releases the array's entries and frees it; always continues.
uint32_t BGSAudio_lambda_e6371a22_operator_call(void* unused, KeywordStringSearchNode* apNode) {
    KeywordStringSearchNode_ClearAllChildren(apNode);
    if (apNode) {
        if (apNode->allocator.data) {
            apNode->allocator.Deallocate();
            apNode->base.size = 0;
        }
        BSTArrayBase_dtor(&apNode->base);
        BSTArrayHeapAllocator_dtor(&apNode->allocator);
        GetMemoryManager().Deallocate(apNode, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSAudio_lambda_e6371a22_operator_call

// @f4 0x1408305e0  shared/audio/BGSAudio.cpp:208
namespace ns_BGSAudio_lambda_29b20eac_operator_call {
struct Node {
    void* current;
};

struct State {
    Node* node;
};

struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    const void* key;
};

struct Registry {
    Item** items;
    uint64_t unk08;
    uint32_t count;

    uint32_t FindIndex(const void* target) const
    {
        uint32_t found = 0xffffffff;
        for (uint32_t i = 0; i < count && found == 0xffffffff; ++i) {
            if (items[i]->key == target)
                found = i;
        }
        return found;
    }
};

uint32_t KeywordStringSearchNode_AddChild(Registry* registry, const void* target);

int BGSAudio_lambda_29b20eac_operator_call(State* state, const void* apKeyword)
{
    Registry* registry = static_cast<Registry*>(state->node->current);
    uint32_t found = registry->FindIndex(apKeyword);
    if (found == 0xffffffff)
        found = KeywordStringSearchNode_AddChild(registry, apKeyword);
    Node* node = state->node;
    node->current = static_cast<Registry*>(node->current)->items[found];
    return BSContainer::Continue;
}
}   // namespace ns_BGSAudio_lambda_29b20eac_operator_call

// @f4 0x140830680  shared/audio/BGSAudio.cpp:235
namespace ns_BGSAudio_lambda_d0049317_operator_call {
struct BGSKeyword;
struct BGSSoundKeywordMapping;

// One node of the keyword search tree.  src: PDB 1.10.155
struct KeywordStringSearchNode
{
    BSTArrayHeapAllocator children;
    BSTArrayBase childrenCount;
    const BGSKeyword* pKey;
    const BGSSoundKeywordMapping* pValue;
};

// The captured state of the closest-mapping search.  src: PDB 1.10.155
struct KeywordLookup
{
    const KeywordStringSearchNode** ppCurrNode;
    const BGSSoundKeywordMapping** ppBestMapping;
};

uint32_t BGSAudio_lambda_d0049317_operator_call(const KeywordLookup* self, const BGSKeyword* apKeyword)
{
    const KeywordStringSearchNode* node = *self->ppCurrNode;
    uint32_t nonEmpty = node->childrenCount.size > 0;
    if (nonEmpty == 1)
    {
        uint32_t found = (uint32_t)-1;
        for (uint32_t index = 0; index < (*self->ppCurrNode)->childrenCount.size; ++index)
        {
            if (found != (uint32_t)-1)
                break;
            if (((const KeywordStringSearchNode**)node->children.data)[index]->pKey == apKeyword)
                found = index;
        }
        if (found != (uint32_t)-1)
        {
            *self->ppCurrNode = ((const KeywordStringSearchNode**)(*self->ppCurrNode)->children.data)[found];
            const BGSSoundKeywordMapping* mapping = (*self->ppCurrNode)->pValue;
            if (mapping)
                *self->ppBestMapping = mapping;
        }
    }
    return nonEmpty;
}
}   // namespace ns_BGSAudio_lambda_d0049317_operator_call

// @f4 0x140830730  shared/audio/BGSAudio.cpp:277
namespace ns_HandleSidechainAttackChange {
extern float fSidechainAttackDeltaPerMS;   // the change of the compression level per millisecond

// src: reasoned name (the handler installed for the audio setting fSidechainAttackSecs)
void OnSidechainAttackSecsChanged(const Setting& arSetting)
{
    const float seconds = arSetting.Float();
    fSidechainAttackDeltaPerMS = 0.001f / (seconds > 10.0f ? 10.0f : (!(seconds >= 0.001f) ? 0.001f : seconds));
}
}   // namespace ns_HandleSidechainAttackChange

// @f4 0x140830780  shared/audio/BGSAudio.cpp:279
namespace ns_HandleSidechainReleaseChange {
extern float fSidechainReleaseDeltaPerMS;   // the change of the compression level per millisecond

// src: reasoned name (the handler installed for the audio setting fSidechainReleaseSecs)
void OnSidechainReleaseSecsChanged(const Setting& arSetting)
{
    const float seconds = arSetting.Float();
    fSidechainReleaseDeltaPerMS = 0.001f / (seconds > 10.0f ? 10.0f : (!(seconds >= 0.001f) ? 0.001f : seconds));
}
}   // namespace ns_HandleSidechainReleaseChange

// @f4 0x140830850  shared/audio/BGSAudio.cpp:503
uint64_t KeywordStringSearchTree_Insert(uint64_t);

extern unsigned char SKMSearchTree[];

uint32_t BGSAudio_lambda_58e8db15_operator_call(uint64_t self, uint64_t apForm)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(apForm + 0x10);
    if ((static_cast<uint8_t>((value1 >> 5)) & 1) != 0) {
        return 1;
    }
    KeywordStringSearchTree_Insert(reinterpret_cast<uintptr_t>(SKMSearchTree));
    return 1;
}

// @f4 0x140830880  shared/audio/BGSAudio.cpp:508
namespace ns_BGSAudio_lambda_58e8db15_helper_func_cdecl {
struct Registry;
struct TESForm;

extern Registry SKMSearchTree;
void KeywordStringSearchTree_Insert(Registry* registry, TESForm* entry);

class TESFileArray;
struct TESForm {
    void* unk00;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;

    bool IsSkipped() const { return (iFormFlags >> 5) & 1; }
};

// Registers the entry with the global registry unless it is marked as skipped.
int BGSAudio_lambda_58e8db15_helper_func_cdecl(TESForm* apForm)
{
    if (!apForm->IsSkipped())
        KeywordStringSearchTree_Insert(&SKMSearchTree, apForm);
    return BSContainer::Continue;
}
}   // namespace ns_BGSAudio_lambda_58e8db15_helper_func_cdecl

// @f4 0x1408308c0  shared/audio/BGSAudio.cpp:658
namespace ns_UpdateCategoryCompressionLevels {
// src: RTTI and form record layout
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
};


// src: RTTI and sound category volume accesses
class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory {
public:
    BGSSoundCategory* parentCategory;
    uint32_t categoryFlags;
    float volumeMultiplier;
    const char* menuSliderName;
    float currentVolume;
    float targetVolume;
};

// src: RTTI and shared array base layouts
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const T* element;

        const T& operator*() const { return *element; }
        const_iterator& operator++()
        {
            ++element;
            return *this;
        }
    };

    const_iterator begin() const
    {
        const_iterator first = { nullptr };
        if (size)
            first.element = static_cast<const T*>(data);
        return first;
    }

    const T* end() const
    {
        const T* last = nullptr;
        if (size)
            last = static_cast<const T*>(data) + size;
        return last;
    }
};


struct TESDataHandlerPostBuildFileListEvent;


class TESObjectList;

// src: RTTI and form-array indexing
class TESDataHandler : public BSTEventSource<TESDataHandlerPostBuildFileListEvent> {
public:
    bool singletonInitialized;
    TESObjectList* objectList;
    BSTArray<TESForm*> formArrays[0x9B];
};

// src: RTTI factory form ID for BGSSoundCategory
enum { kSoundCategoryFormType = 0x86 };


BSAudioManager* BSAudioManager_QInstance();

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler; // src: PC_PDB_2019 pinstanceS
extern float fSidechainTransitionPct;           // src: PC_PDB_2019 fSidechainTransitionPct

namespace {
// src: PC_PDB_2019 0x1408308c0
void UpdateCategoryCompressionLevels()
{
    bool changed = false;
    const auto& categories = BSTSingletonSDMBase_pinstanceS_TESDataHandler->formArrays[kSoundCategoryFormType];
    auto first = categories.begin();
    const auto last = categories.end();
    // Q14: Keep separate iterator and end pointer values.
    for (; first.element != last; ++first) {
        BGSSoundCategory* category = static_cast<BGSSoundCategory*>(*first);
        if (category && !category->IsDeleted()) {
            const float targetVolume = category->targetVolume;
            if (!(targetVolume >= 1.0f)) {
                category->currentVolume = (targetVolume - 1.0f) * fSidechainTransitionPct + 1.0f;
                changed = true;
            }
        }
    }

    if (changed)
        BSAudioManager_QInstance()->VolumeChanged();
}
}
}   // namespace ns_UpdateCategoryCompressionLevels

// @f4 0x1408309d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAudio_lambda_2e64f91b_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BGSAudio_lambda_2e64f91b_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_BGSAudio_lambda_2e64f91b_operator_call

// @f4 0x140830a60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAudio_lambda_6d46f82e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSAudio_lambda_6d46f82e_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAudio_lambda_6d46f82e_operator_call

// @f4 0x140830a80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAudio_lambda_6d46f82e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSAudio_lambda_6d46f82e_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAudio_lambda_6d46f82e_helper_func_cdecl

// @f4 0x140830ab0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_lambda_4c9e77fa {
// addr: 0x140830ab0
// src: public PC_PDB_2019 0x140830ab0 symbol name
// ArrayPartitionRecursive<BSTTuple<unsigned int,BGSKeyword const *>,<lambda>,BSScrapArrayAllocator>
// The sort functor is inlined: it compares the tuple keys as a signed difference.

namespace BSTArrayInternal
{
    void SwapElements(void* apA, void* apB, void* apTemp, unsigned int auiSize);
}

class BGSKeyword;

struct KeywordTuple
{
    unsigned int first;
    const BGSKeyword* second;
};

struct KeywordTupleArray
{
    void* pAllocator;
    KeywordTuple* pData;
    unsigned int uiCapacity;
    unsigned int uiSize;
};

struct KeywordTupleCompare
{
};

unsigned int ArrayPartitionRecursive_lambda_4c9e77fa(KeywordTupleArray& arArray, KeywordTupleCompare& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    char temp[16];
    unsigned int low = aiLowIndex;
    const KeywordTuple& pivot = arArray.pData[aiLowIndex];
    unsigned int high = aiHighIndex;
    while (low < high) {
        while (low < high && (int)(pivot.first - arArray.pData[high].first) > 0) {
            --high;
        }
        while (low < high && (int)(pivot.first - arArray.pData[low].first) <= 0) {
            ++low;
        }
        if (low < high) {
            BSTArrayInternal::SwapElements(&arArray.pData[low], &arArray.pData[high], temp, sizeof(KeywordTuple));
        }
    }
    BSTArrayInternal::SwapElements(&arArray.pData[aiLowIndex], &arArray.pData[high], temp, sizeof(KeywordTuple));
    return high;
}
}   // namespace ns_ArrayPartitionRecursive_lambda_4c9e77fa

// @f4 0x140830ba0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_lambda_4c9e77fa {
// BSTTuple<unsigned int, BGSKeyword const*>: the sort key and the keyword it names.  src: PDB 1.10.155
struct KeywordSortEntry
{
    unsigned int uiKey;
    const void* pKeyword;
};

// BSTArray<BSTTuple<unsigned int, BGSKeyword const*>, BSScrapArrayAllocator>.  src: PDB 1.10.155
struct KeywordArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// The ordering predicate the sort hands down to the partition step.  src: PDB 1.10.155
struct KeywordCompare;

unsigned int ArrayPartitionRecursive_lambda_4c9e77fa(KeywordArray* arArray, const KeywordCompare* arFunctor, unsigned int aiLowIndex,
                           unsigned int aiHighIndex);

// Sorts the keyword array in place: partition around a pivot, recurse on the left part, then walk on with the right
// part instead of recursing into it.
void ArrayQuickSortRecursive_lambda_4c9e77fa(KeywordArray* arArray, const KeywordCompare* arFunctor, unsigned int aiLowIndex,
                   unsigned int aiHighIndex)
{
    if (aiLowIndex >= aiHighIndex)
        return;

    unsigned int lowIndex = aiLowIndex;
    const KeywordCompare* pCompare = arFunctor;
    unsigned int pivotIndex;

    do
    {
        pivotIndex = ArrayPartitionRecursive_lambda_4c9e77fa(arArray, pCompare, lowIndex, aiHighIndex);
        if (pivotIndex != 0)
            ArrayQuickSortRecursive_lambda_4c9e77fa(arArray, arFunctor, lowIndex, pivotIndex - 1);
        if (pivotIndex >= arArray->size - 1)
            break;
        pCompare = arFunctor;
        lowIndex = pivotIndex + 1;
    } while (lowIndex < aiHighIndex);
}
}   // namespace ns_ArrayQuickSortRecursive_lambda_4c9e77fa

// @f4 0x140830c80  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BGSKeyword_BSScrapArrayAllocator {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

class Unknown_Array;

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void BSTArray_BGSKeyword_BSScrapArrayAllocator_SetSize(Unknown_Array* array, uint32_t count);

// A position in an array.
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

// A BSScrapArray of pointers.
class Unknown_Array {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    Unknown_Iterator<void*> begin() const
    {
        void** first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown_Iterator<void*>(first);
    }
    Unknown_Iterator<void*> end() const
    {
        void** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator<void*>(last);
    }

    void Push(void* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) void*(item);
        }
    }

    bool CopyTo(Unknown_Array& other) const;

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown_Array::CopyTo(Unknown_Array& arDestArray) const
{
    if (arDestArray.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            arDestArray.Data()[i++] = item;
        }
        BSTArray_BGSKeyword_BSScrapArrayAllocator_SetSize(&arDestArray, base.size);
        return true;
    }
    if (arDestArray.allocator.capacity < base.size) {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &arDestArray.allocator;
        if (!BSTArrayBase_SetAllocSize(&arDestArray.base, functor, arDestArray.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = arDestArray.base.size;
    for (auto& item : *this) {
        if (i < count) {
            arDestArray.Data()[i++] = item;
        } else {
            arDestArray.Push(item);
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_BGSKeyword_BSScrapArrayAllocator

// @f4 0x140830e60  shared/audio/BGSAudio.cpp:336
namespace ns_ESMCheck_BGSMusicType {
// src: reasoned name. The state object the getter reads; it holds a table of pointers at +0x20.
struct HeldStateSlots {
    char unk000[0x20];
    void* slots[1];  // 20  indexed by the caller
};

extern bool ESMDataReady;  // whether the state is available

HeldStateSlots* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name (one instance of a getter template). Returns the state's slot for the index while the state
// is available, else null.
void* ESMCheck_BGSMusicType(int aItem)
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->slots[aItem];
    }
    return 0;
}
}   // namespace ns_ESMCheck_BGSMusicType

// @f4 0x140830eb0  shared/audio/BGSAudio.cpp:336
namespace ns_ESMCheck_BGSReverbParameters {
// src: reasoned name. The state object the getter reads; it holds a table of pointers at +0x20.
struct HeldStateSlots {
    char unk000[0x20];
    void* slots[1];  // 20  indexed by the caller
};

extern bool ESMDataReady;  // whether the state is available

HeldStateSlots* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name (one instance of a getter template). Returns the state's slot for the index while the state
// is available, else null.
void* ESMCheck_BGSReverbParameters(int aItem)
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->slots[aItem];
    }
    return 0;
}
}   // namespace ns_ESMCheck_BGSReverbParameters

// @f4 0x140830f00  shared/audio/BGSAudio.cpp:336
namespace ns_ESMCheck_BGSSoundCategory {
// src: reasoned name. The state object the getter reads; it holds a table of pointers at +0x20.
struct HeldStateSlots {
    char unk000[0x20];
    void* slots[1];  // 20  indexed by the caller
};

extern bool ESMDataReady;  // whether the state is available

HeldStateSlots* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name (one instance of a getter template). Returns the state's slot for the index while the state
// is available, else null.
void* ESMCheck_BGSSoundCategory(int aItem)
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->slots[aItem];
    }
    return 0;
}
}   // namespace ns_ESMCheck_BGSSoundCategory

// @f4 0x140830f90  shared/audio/BGSAudio.cpp:336
namespace ns_ESMCheck_BGSSoundOutput {
// src: reasoned name. The state object the getter reads; it holds a table of pointers at +0x20.
struct HeldStateSlots {
    char unk000[0x20];
    void* slots[1];  // 20  indexed by the caller
};

extern bool ESMDataReady;  // whether the state is available

HeldStateSlots* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name (one instance of a getter template). Returns the state's slot for the index while the state
// is available, else null.
void* ESMCheck_BGSSoundOutput(int aItem)
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->slots[aItem];
    }
    return 0;
}
}   // namespace ns_ESMCheck_BGSSoundOutput

// @f4 0x140830fc0  bscore/bstarrayalg.h:197
namespace ns_Find_KeywordStringSearchNode {
struct Entry
{
    uint8_t unknown000[0x18];
    void* key;
};

struct Array
{
    Entry** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct KeyHolder
{
    void* key;
};

int Find_KeywordStringSearchNode(Array* arArray, KeyHolder* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int result = -1;
    for (uint64_t index = aiStartIndex; aiStartIndex < count; ++aiStartIndex, ++index)
    {
        if (result != -1)
            break;
        Entry* entry = arArray->entries[index];
        if (entry->key == arValue->key)
            result = (int)aiStartIndex;
    }
    return result;
}
}   // namespace ns_Find_KeywordStringSearchNode

// @f4 0x140831010  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_b790ada6 {
struct Entry
{
    uint32_t value;
    uint8_t unknown004[0xc];
};

struct SearchValue
{
    uint32_t value;
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

int Find_lambda_b790ada6(Object* arArray, SearchValue* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int result = -1;
    uint32_t index = aiStartIndex;
    for (; index < count; ++index)
    {
        if (result != -1)
            break;
        if (arArray->entries[index].value == arValue->value)
            result = (int)index;
    }
    return result;
}
}   // namespace ns_Find_lambda_b790ada6

// @f4 0x140831060  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_3bd7ec2c {
// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;
class BGSKeyword;


// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray<const BGSKeyword*>.
class Unknown_ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const BGSKeyword* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(const BGSKeyword*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            const BGSKeyword** slot = static_cast<const BGSKeyword**>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// A pair of a key and a keyword.  src: PC_PDB_2019 (BSTTuple<unsigned int,BGSKeyword const *>)
struct Unknown_Tuple {
    uint32_t first;
    const BGSKeyword* second;
};

// The lambda visited on every pair: copies its keyword into a scrap array.
struct Unknown_Lambda {
    Unknown_ScrapArray* pArray;

    BSContainer::ForEachResult operator()(const Unknown_Tuple& item) const
    {
        pArray->Add(item.second);
        return BSContainer::kContinue;
    }
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Tuple* item) : item(item) {}
    Unknown_Tuple*& Get() { return item; }
    Unknown_Tuple& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Tuple* item;
};

// A BSScrapArray<BSTTuple<unsigned int, const BGSKeyword*> >.
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        Unknown_Tuple* first = nullptr;
        if (size) {
            first = static_cast<Unknown_Tuple*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_Tuple* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Tuple*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    // Visits every pair with the lambda.  src: PC_PDB_2019 0x140831060
    BSContainer::ForEachResult BSTArray_ForEach_lambda_3bd7ec2c(const Unknown_Lambda& functor);
};

BSContainer::ForEachResult Unknown_Array::BSTArray_ForEach_lambda_3bd7ec2c(const Unknown_Lambda& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (Unknown_Tuple& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            result = BSContainer::kStop;
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_3bd7ec2c

// @f4 0x140831120  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_ForEach_lambda_6c017379 {
class Item;

class ItemVisitor
{
public:
    uint32_t BGSAudio_lambda_6c017379_operator_call(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_BGSKeyword_BSScrapArrayAllocator_ForEach_lambda_6c017379(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_BGSKeyword_BSScrapArrayAllocator_ForEach_lambda_6c017379(ItemVisitor* functor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = functor->BGSAudio_lambda_6c017379_operator_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_ForEach_lambda_6c017379

// @f4 0x140831190  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_ForEach_lambda_29b20eac {
struct KeywordStringSearchNode;

struct KeywordNodeArray
{
    KeywordStringSearchNode** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;

    uint32_t Find(const BGSKeyword* keyword) const;
};

struct KeywordStringSearchNode
{
    KeywordNodeArray children;
    const BGSKeyword* keyword;
};

inline uint32_t KeywordNodeArray::Find(const BGSKeyword* keyword) const
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
    {
        if (data[i]->keyword == keyword)
            index = i;
    }
    return index;
}

uint32_t KeywordStringSearchNode_AddChild(KeywordStringSearchNode* node, const BGSKeyword* keyword);

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

struct DescendKeywordTree
{
    KeywordStringSearchNode** ppNode;

    ForEachResult operator()(const BGSKeyword* keyword) const
    {
        KeywordStringSearchNode* node = *ppNode;
        uint32_t index = node->children.Find(keyword);
        if (index == 0xFFFFFFFF)
            index = KeywordStringSearchNode_AddChild(node, keyword);
        *ppNode = (*ppNode)->children.data[index];
        return kContinue;
    }
};

struct BSScrapArrayAllocator
{
    ScrapHeap* allocator;
    const BGSKeyword** data;
    uint32_t capacity;
};

struct KeywordArray : BSScrapArrayAllocator
{
    uint32_t size;

    const BGSKeyword** begin() const { return size == 0 ? 0 : data; }
    const BGSKeyword** end() const { return size == 0 ? 0 : data + size; }

    ForEachResult BSTArray_BGSKeyword_BSScrapArrayAllocator_ForEach_lambda_29b20eac(const DescendKeywordTree& functor) const;
};

ForEachResult KeywordArray::BSTArray_BGSKeyword_BSScrapArrayAllocator_ForEach_lambda_29b20eac(const DescendKeywordTree& functor) const
{
    const BGSKeyword** it = begin();
    const BGSKeyword** last = end();
    for (; it != last; ++it)
    {
        if (functor(*it) == kStop)
            return kStop;
    }
    return kContinue;
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_ForEach_lambda_29b20eac

// @f4 0x140831320  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_ForEach_lambda_d0049317 {
class Item;

class ItemVisitor
{
public:
    uint32_t BGSAudio_lambda_d0049317_operator_call(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_BGSKeyword_BSScrapArrayAllocator_ForEach_lambda_d0049317(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_BGSKeyword_BSScrapArrayAllocator_ForEach_lambda_d0049317(ItemVisitor* functor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = functor->BGSAudio_lambda_d0049317_operator_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_ForEach_lambda_d0049317

// @f4 0x140831410  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_58e8db15 {
// Hands every form in bucket `bucket` (arrays of form pointers at +0x68, 0x18 bytes apiece) that doesn't have flag
// bit 5 (+0x10) to the manager in SKMSearchTree (KeywordStringSearchTree_Insert). Real names unknown.

struct Form
{
    bool IsBit5Set() const { return (flags >> 5) & 1; }

    char unk00[0x10];
    uint32_t flags;   // 10
};

struct Manager;
extern Manager SKMSearchTree;
void KeywordStringSearchTree_Insert(Manager* manager, Form* form);

struct Bucket : BSTArrayHeapAllocator, BSTArrayBase
{
    Form** begin() { Form** p = 0; if (size) p = (Form**)data; return p; }
    Form** end() { Form** p = 0; if (size) p = (Form**)data + size; return p; }
};

struct Buckets
{
    void Flush(int bucket);

    char unk00[0x68];
    Bucket buckets[1];   // 68
};

void Buckets::Flush(int aeType)
{
    Bucket& forms = buckets[aeType];
    for (Form** it = forms.begin(), **last = forms.end(); it != last; ++it) {
        Form* form = *it;
        if (form && !form->IsBit5Set())
            KeywordStringSearchTree_Insert(&SKMSearchTree, form);
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_58e8db15

// @f4 0x140831480  shared/audio/BGSAudio.cpp:42
namespace ns_FormToSoundDescriptor_BSISoundDescriptor {
struct FormHeader {
    bool IsLoaded() const { return ((flags >> 3) & 1) != 0; }

    uint8_t unk00[0x10];
    uint32_t flags;
    uint8_t unk14[6];
    uint8_t formType;
    uint8_t unk1b[5];
};

// The interface a typed form exposes at +0x20.
struct FormInterface {
    uint64_t unk00;
};

struct InterfaceForm : FormHeader, FormInterface {
};

struct OwnerForm : FormHeader {
    uint8_t unk20[0x48];
    InterfaceForm* target;
};

void TESForm_InitItem(FormHeader* form);

// Gets the form's interface (from its target for type 0x12, from itself for type 0x84).
bool FormToSoundDescriptor_BSISoundDescriptor(FormHeader* apForm, FormInterface** arpDescriptor) {
    *arpDescriptor = 0;
    if (apForm) {
        if (apForm->formType == 0x12) {
            if (!apForm->IsLoaded()) {
                TESForm_InitItem(apForm);
            }
            *arpDescriptor = static_cast<OwnerForm*>(apForm)->target;
        } else if (apForm->formType == 0x84) {
            *arpDescriptor = static_cast<InterfaceForm*>(apForm);
        }
    }
    return *arpDescriptor != 0;
}
}   // namespace ns_FormToSoundDescriptor_BSISoundDescriptor

// @f4 0x140831500  shared/audio/BGSAudio.cpp:42
uint64_t TESForm_InitItem();

bool FormToSoundDescriptor_BGSSoundDescriptorForm(uint64_t apForm, uint64_t arpDescriptor)
{
    bool result;
    *reinterpret_cast<uint64_t*>(arpDescriptor) = static_cast<uint64_t>(0);
    if (!(apForm == 0)) {
        const uint8_t value311 = *reinterpret_cast<const uint8_t*>(apForm + 0x1a);
        if (!(static_cast<uint8_t>(static_cast<uint32_t>(value311)) != 0x12)) {
            const uint32_t value391 = *reinterpret_cast<const uint32_t*>(apForm + 0x10);
            if (!((static_cast<uint8_t>((value391 >> 3)) & 1) != 0)) {
                TESForm_InitItem();
            }
            const uint64_t value541 = *reinterpret_cast<const uint64_t*>(apForm + 0x68);
            *reinterpret_cast<uint64_t*>(arpDescriptor) = value541;
        } else {
            if (!(static_cast<uint8_t>(static_cast<uint32_t>(value311)) != 0x84)) {
                *reinterpret_cast<uint64_t*>(arpDescriptor) = apForm;
            }
        }
    }
    const uint64_t value701 = *reinterpret_cast<const uint64_t*>(arpDescriptor);
    result = value701 != static_cast<uint64_t>(0);
    return result;
}

// @f4 0x140831560  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_lambda_4c9e77fa {
uint32_t ArrayPartitionRecursive_lambda_4c9e77fa(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_lambda_4c9e77fa(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_lambda_4c9e77fa(SortList* arArray, void* arFunctor)
{
    uint32_t count = arArray->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_lambda_4c9e77fa(arArray, arFunctor, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_lambda_4c9e77fa(arArray, arFunctor, 0, pivot - 1);
            if (pivot < arArray->count - 1)
                ArrayQuickSortRecursive_lambda_4c9e77fa(arArray, arFunctor, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_lambda_4c9e77fa

// @f4 0x1408315e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_KeywordStringSearchNode_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_KeywordStringSearchNode_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_KeywordStringSearchNode_BSTArrayHeapAllocator_ctor

// @f4 0x1408316a0  shared/audio/BGSAudio.cpp:147
namespace ns_KeywordStringSearchNode_ctor {
struct KeywordStringSearchNode;

struct KeywordStringSearchNode
{
	char pad00[0x10];
	Member10_Object k10;
	unsigned __int64 u18;
	unsigned __int64 u20;
};

void BSTArrayHeapAllocator_ctor();
void BSTArrayBase_ctor(void*);

KeywordStringSearchNode* KeywordStringSearchNode_ctor(KeywordStringSearchNode* apThis, unsigned __int64 apKey)
{
	BSTArrayHeapAllocator_ctor();
	BSTArrayBase_ctor(&apThis->k10);
	apThis->u18 = apKey;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace ns_KeywordStringSearchNode_ctor

// @f4 0x1408316e0  shared/audio/BGSAudio.cpp:197
namespace ns_KeywordStringSearchTree_ctor {
// src: reasoned name. The fields this function touches.
struct KeywordStringSearchTree {
    void* Root_ChildrenA_pBuffer;  // 0
    char unk8[0x8];
    uint32_t Root_ChildrenA_iSize;  // 10
    char unk14[0x4];
    void* first;  // 18
    void* second;  // 20
};

void BSTArrayHeapAllocator_ctor(void* allocator);  // sets the allocator up
void BSTArrayBase_ctor(void* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name. Sets up the array parts, clears the two pointers and returns the record (a constructor, written out).
KeywordStringSearchTree* KeywordStringSearchTree_ctor(KeywordStringSearchTree* record)
{
    BSTArrayHeapAllocator_ctor(&record->Root_ChildrenA_pBuffer);
    BSTArrayBase_ctor(&record->Root_ChildrenA_iSize);
    record->first = 0;
    record->second = 0;
    return record;
}
}   // namespace ns_KeywordStringSearchTree_ctor

// @f4 0x140831710  shared/audio/BGSAudio.cpp:71
namespace ns_LooseAudioRegistrar_ctor {
extern "C" void* BSTEventSink_BSResource_NameFoundEvent_vftable;
extern "C" void* LooseAudioRegistrar_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar;
extern "C" void BSResource_RegisterNameFoundEventSink(void* self);

struct LooseAudioRegistrar {
    void* vtable;
};

extern "C" LooseAudioRegistrar* LooseAudioRegistrar_ctor(LooseAudioRegistrar* self)
{
    self->vtable = &BSTEventSink_BSResource_NameFoundEvent_vftable;
    void* p = reinterpret_cast<uint8_t*>(self) + 8;
    if (p != nullptr) {
        BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar = reinterpret_cast<uint8_t*>(p) - 8;
    } else {
        BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar = nullptr;
    }
    self->vtable = &LooseAudioRegistrar_vftable;
    BSResource_RegisterNameFoundEventSink(self);
    return self;
}
}   // namespace ns_LooseAudioRegistrar_ctor

// @f4 0x140831760  bscore/BSTArray.inl:155
namespace ns_BSTArray_KeywordStringSearchNode_BSTArrayHeapAllocator_dtor {
struct Anonymous_namespace_KeywordStringSearchNode;  // `anonymous_namespace'::KeywordStringSearchNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::KeywordStringSearchNode*, BSTArrayHeapAllocator>
struct Anonymous_namespace_KeywordStringSearchNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_KeywordStringSearchNode_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_KeywordStringSearchNodePtrArray::BSTArray_KeywordStringSearchNode_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_KeywordStringSearchNode_BSTArrayHeapAllocator_dtor

// @f4 0x140831800
namespace ns_KeywordStringSearchNode_dtor {
struct KeywordStringSearchNode : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(KeywordStringSearchNode* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void KeywordStringSearchNode_dtor(KeywordStringSearchNode* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_KeywordStringSearchNode_dtor

// @f4 0x140831840  shared/audio/BGSAudio.cpp:198
namespace ns_KeywordStringSearchTree_dtor {
// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~LocalBSTArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder
{
public:
    ~Holder() throw();
    void BSTArray_ForEach_KeywordStringSearchNode(void** out) throw();

    LocalBSTArray<void*> items;    // 0x00
    void* unknown18;                    // 0x18
    void* cursor;                       // 0x20
};

Holder::~Holder() throw()
{
    void* result;
    BSTArray_ForEach_KeywordStringSearchNode(&result);
    if (items.data)
    {
        items.Deallocate();
        items.size = 0;
    }
    cursor = 0;
}
}   // namespace ns_KeywordStringSearchTree_dtor

// @f4 0x1408318a0  shared/audio/BGSAudio.cpp:72
namespace ns_LooseAudioRegistrar_dtor {
struct LooseAudioRegistrar;

struct LooseAudioRegistrar
{
	void** pVtable;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar;
extern void* LooseAudioRegistrar_vftable[];
extern void* BSTEventSink_BSResource_NameFoundEvent_vftable[];
void BSResource_UnregisterNameFoundEventSink();

void LooseAudioRegistrar_dtor(LooseAudioRegistrar* apThis)
{
	apThis->pVtable = LooseAudioRegistrar_vftable;
	BSResource_UnregisterNameFoundEventSink();
	BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar = 0;
	apThis->pVtable = BSTEventSink_BSResource_NameFoundEvent_vftable;
}
}   // namespace ns_LooseAudioRegistrar_dtor

// @f4 0x140831940
namespace ns_BSTEventSink_BSResource_NameFoundEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_BSResource_NameFoundEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_BSResource_NameFoundEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_BSResource_NameFoundEvent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTEventSink_BSResource_NameFoundEvent_scalar_deleting_dtor

// @f4 0x140831990
namespace ns_KeywordStringSearchNode_scalar_deleting_dtor {
// A heap-allocated BSTArray owned through the global pool.
struct PooledArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: reasoned name (scalar deleting destructor of a pooled array)
PooledArray* DestroyPooledArray(PooledArray* array, uint32_t flags)
{
    if (array->allocator.data) {
        array->allocator.Deallocate();
        array->count.size = 0;
    }
    BSTArrayBase_dtor(&array->count);
    BSTArrayHeapAllocator_dtor(&array->allocator);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, array, 0);
    }
    return array;
}
}   // namespace ns_KeywordStringSearchNode_scalar_deleting_dtor

// @f4 0x140831a10
namespace ns_LooseAudioRegistrar_scalar_deleting_dtor {
struct LooseAudioRegistrar;

struct LooseAudioRegistrar
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTEventSink_BSResource_NameFoundEvent_vftable[];
extern unsigned char LooseAudioRegistrar_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar;
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSResource_UnregisterNameFoundEventSink(LooseAudioRegistrar*, int);

void* LooseAudioRegistrar_scalar_deleting_dtor(LooseAudioRegistrar* apArg1, int apArg2)
{
    apArg1->m0 = LooseAudioRegistrar_vftable;
    BSResource_UnregisterNameFoundEventSink(apArg1, apArg2);
    BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar = 0;
    apArg1->m0 = BSTEventSink_BSResource_NameFoundEvent_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_LooseAudioRegistrar_scalar_deleting_dtor

// @f4 0x140831a90  bscore/BSTArray.inl:584
namespace ns_BSTArray_KeywordStringSearchNode_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_KeywordStringSearchNode_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_KeywordStringSearchNode_BSTArrayHeapAllocator_Add

// @f4 0x140831bf0  bscore/BSTArray.inl:731
namespace ns_BSTArray_KeywordStringSearchNode_BSTArrayHeapAllocator_AddUninitialized {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_KeywordStringSearchNode_BSTArrayHeapAllocator_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_KeywordStringSearchNode_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140831c30  bscore/BSTArray.inl:1188
namespace ns_BSTArray_KeywordStringSearchNode_BSTArrayHeapAllocator_Clear {
struct Anonymous_namespace_KeywordStringSearchNode;  // `anonymous_namespace'::KeywordStringSearchNode

// BSTArray<`anonymous_namespace'::KeywordStringSearchNode*, BSTArrayHeapAllocator>
struct Anonymous_namespace_KeywordStringSearchNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_KeywordStringSearchNodePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_KeywordStringSearchNode_BSTArrayHeapAllocator_Clear

// @f4 0x140831c60  shared/audio/BGSAudio.cpp:168
namespace ns_KeywordStringSearchNode_ClearAllChildren {
// src: reasoned name. A heap array of items with a cursor after it.
struct KeywordStringSearchNode {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
    char unk14[0xc];
    void* cursor;                     // 20
    void ClearAllChildren();
};

// src: reasoned name. What the item destructor is told (an empty functor).
struct DestroyItemsTag {
    char unk;
};

void BSTArray_ForEach_KeywordStringSearchNode(KeywordStringSearchNode* array, DestroyItemsTag* tag);  // destroys the items

// src: reasoned name (BSTArray<T>::clear with the block freed, one instance of the template). Destroys the items and
// frees the block, emptying the array.
void KeywordStringSearchNode::ClearAllChildren()
{
    DestroyItemsTag tag;
    BSTArray_ForEach_KeywordStringSearchNode(this, &tag);
    if (allocator.data) {
        allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_KeywordStringSearchNode_ClearAllChildren

// @f4 0x140831c90  shared/audio/BGSAudio.cpp:224
namespace ns_KeywordStringSearchTree_ClearAllData {
// src: reasoned name. A heap array of items with a cursor after it.
struct KeywordStringSearchTree {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
    char unk14[0xc];
    void* cursor;                     // 20
    void ClearAllData();
};

// src: reasoned name. What the item destructor is told (an empty functor).
struct DestroyItemsTag {
    char unk;
};

void BSTArray_ForEach_KeywordStringSearchNode(KeywordStringSearchTree* array, DestroyItemsTag* tag);  // destroys the items

// src: reasoned name (one instance of a template). Destroys the items, frees the block (emptying the array) and clears
// the cursor.
void KeywordStringSearchTree::ClearAllData()
{
    DestroyItemsTag tag;
    BSTArray_ForEach_KeywordStringSearchNode(this, &tag);
    if (allocator.data) {
        allocator.Deallocate();
        base.size = 0;
    }
    cursor = 0;
}
}   // namespace ns_KeywordStringSearchTree_ClearAllData

// @f4 0x140831cd0  bscore/bstsingleton.h:217
namespace ns_BSTSingletonSDMOpStaticBuffer_LooseAudioRegistrar_Create {
// src: PC_PDB_2019 0x140831cd0 (declaration types; members are read and written at byte offsets)

extern uint64_t BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar;
extern uint8_t LooseAudioRegistrar_vftable[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_LooseAudioRegistrar_QBuffer_cBuffer[];
void BSResource_RegisterNameFoundEventSink(uint8_t*);

uint64_t BSTSingletonSDMOpStaticBuffer_LooseAudioRegistrar_Create()
{
    BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar = (uint64_t)BSTSingletonSDMOpStaticBuffer_LooseAudioRegistrar_QBuffer_cBuffer;
    *(uint64_t*)BSTSingletonSDMOpStaticBuffer_LooseAudioRegistrar_QBuffer_cBuffer = (uint64_t)LooseAudioRegistrar_vftable;
    BSResource_RegisterNameFoundEventSink(BSTSingletonSDMOpStaticBuffer_LooseAudioRegistrar_QBuffer_cBuffer);
    return (uint64_t)BSTSingletonSDMOpStaticBuffer_LooseAudioRegistrar_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_LooseAudioRegistrar_Create

// @f4 0x140831d20  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_KeywordStringSearchNode_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x140831d30  shared/audio/BGSAudio.cpp:151
namespace ns_KeywordStringSearchNode_FindChild {
class BGSKeyword;
struct Entry
{
    uint8_t unk00[0x18];
    void*   key; // 0x18
};

// A BSTArray of entry pointers.
struct KeywordStringSearchNode
{
    int32_t KeywordStringSearchNode_FindChild(const BGSKeyword* key) const;

    Entry** data;     // 0x00
    uint32_t           capacity; // 0x08
    uint32_t           pad0C;
    uint32_t           size;     // 0x10
};

int32_t KeywordStringSearchNode::KeywordStringSearchNode_FindChild(const BGSKeyword* apSearchKW) const
{
    int32_t index = -1;
    for (uint32_t i = 0; i < size; ++i)
    {
        if (index != -1)
        {
            break;
        }
        if (data[i]->key == apSearchKW)
        {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_KeywordStringSearchNode_FindChild

// @f4 0x140831d80  shared/audio/BGSAudio.cpp:231
namespace ns_KeywordStringSearchTree_GetClosestMapping {
class BGSKeyword;
class BGSSoundKeywordMapping;


// src: PC_PDB_2019 array instantiations and shared allocator and count layouts.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(this->data));
    }

    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(this->data) + size);
    }

    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }

};

// src: PC_PDB_2019 scrap array instantiations.
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

namespace {

// src: PC_PDB_2019 AddChild and ClearChildFunctor symbols. Fields named for their roles.
struct KeywordStringSearchNode {
    BSTArray<KeywordStringSearchNode*> children;
    const BGSKeyword* keyword;
    const BGSSoundKeywordMapping* mapping;
};

// src: Reasoned name for the keyword traversal that tracks the deepest mapping.
struct ClosestMappingVisitor {
    enum Result {
        kStop,
        kContinue
    };

    const KeywordStringSearchNode* node;
    const BGSSoundKeywordMapping* closest;

    Result operator()(const BGSKeyword* const& keyword)
    {
        const Result result = node->children.size != 0 ? kContinue : kStop;
        if (result == kContinue) {
            const BGSKeyword* searchKeyword = keyword;

            uint32_t match = UINT32_MAX;
            for (uint32_t index = 0; index < node->children.size && match == UINT32_MAX; ++index) {
                if (node->children[index]->keyword == searchKeyword)
                    match = index;
            }

            if (match != UINT32_MAX) {
                node = node->children[match];
                if (node->mapping)
                    closest = node->mapping;
            }
        }
        return result;
    }
};

// src: PC_PDB_2019 0x140831d80
class KeywordStringSearchTree {
public:
    const BGSSoundKeywordMapping* GetClosestMapping(const BSScrapArray<const BGSKeyword*>& arKeywordA) const;

private:
    KeywordStringSearchNode root;
};

// src: PC_PDB_2019 0x140831d80
const BGSSoundKeywordMapping* KeywordStringSearchTree::GetClosestMapping(
    const BSScrapArray<const BGSKeyword*>& arKeywordA) const
{
    ClosestMappingVisitor visitor = { &root, root.mapping };
    auto current = arKeywordA.begin();
    const auto last = arKeywordA.end();
    for (; current != last; ++current) {
        if (visitor(*current) != ClosestMappingVisitor::kContinue)
            break;
    }

    return visitor.closest;
}

}
}   // namespace ns_KeywordStringSearchTree_GetClosestMapping

// @f4 0x140831e50  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_LooseAudioRegistrar {
struct LooseAudioRegistrar
{
    const void* const* vtable;
};

extern const void* const LooseAudioRegistrar_vftable[];
extern LooseAudioRegistrar* BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar;
extern LooseAudioRegistrar BSTSingletonSDMOpStaticBuffer_LooseAudioRegistrar_QBuffer_cBuffer;

void BSResource_RegisterNameFoundEventSink(LooseAudioRegistrar* registrar);

void BSTSingletonSDM_InitSDM_LooseAudioRegistrar()
{
    if (!BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar)
    {
        LooseAudioRegistrar* registrar = &BSTSingletonSDMOpStaticBuffer_LooseAudioRegistrar_QBuffer_cBuffer;
        BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar = registrar;
        registrar->vtable = LooseAudioRegistrar_vftable;
        BSResource_RegisterNameFoundEventSink(registrar);
        BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar = registrar;
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_LooseAudioRegistrar

// @f4 0x140831ea0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_LooseAudioRegistrar {
extern "C" void* LooseAudioRegistrar_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar;
extern "C" void* BSTSingletonSDMOpStaticBuffer_LooseAudioRegistrar_QBuffer_cBuffer;
extern "C" void BSResource_RegisterNameFoundEventSink(void* self);

extern "C" void BSTSingletonSDMBase_InitSDM_LooseAudioRegistrar()
{
    if (BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar == nullptr) {
        void** obj = &BSTSingletonSDMOpStaticBuffer_LooseAudioRegistrar_QBuffer_cBuffer;
        BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar = obj;
        BSTSingletonSDMOpStaticBuffer_LooseAudioRegistrar_QBuffer_cBuffer = &LooseAudioRegistrar_vftable;
        BSResource_RegisterNameFoundEventSink(obj);
        BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar = obj;
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_LooseAudioRegistrar

// @f4 0x140831ef0  shared/audio/BGSAudio.cpp:202
namespace ns_KeywordStringSearchTree_Insert {
// addr: 0x140831ef0
// src: PC_PDB_2019 0x140831ef0
// src: public symbol name, PC_PDB_2019 0x140831ef0 (KeywordStringSearchTree::Insert)

struct BGSKeyword;
struct BGSSoundKeywordMapping;

extern "C" {
void BGSSoundKeywordMapping_GetSortedKeywordArray(const BGSSoundKeywordMapping* pMapping, void* pArray);
int  KeywordStringSearchNode_AddChild(void* pNode, const BGSKeyword* pKeyword);
void BSTArrayBase_ctor(void* pBase);
void BSTArrayBase_dtor(void* pBase);
void BSScrapArrayAllocator_Deallocate(void* pAllocator);
}

struct KeywordStringSearchTree {
    KeywordStringSearchTree** Root_ChildrenA_pBuffer;
    uint64_t childCapacity;
    uint32_t Root_ChildrenA_iSize;
    uint32_t pad14;
    const BGSKeyword* keyword;
    const BGSSoundKeywordMapping* Root_pValue;

    uint32_t GetChildIndex(const BGSKeyword* apKeyword)
    {
        uint32_t index = 0xffffffffu;
        const uint32_t count = Root_ChildrenA_iSize;
        for (uint32_t i = 0; i < count && index == 0xffffffffu; ++i) {
            if (Root_ChildrenA_pBuffer[i]->keyword == apKeyword)
                index = i;
        }
        return index;
    }

    void KeywordStringSearchTree_Insert(const BGSSoundKeywordMapping& arMapping);
};

struct SortedKeywordArray {
    uint64_t allocatorData;
    const BGSKeyword** data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
};

struct SortedKeywordIterator {
    const BGSKeyword** ptr;
    const BGSKeyword*& operator*() const { return *ptr; }
    SortedKeywordIterator& operator++() { ++ptr; return *this; }
};

void KeywordStringSearchTree::KeywordStringSearchTree_Insert(const BGSSoundKeywordMapping& arMapping)
{
    SortedKeywordArray sortedKeywords;
    sortedKeywords.allocatorData = 0;
    sortedKeywords.data = 0;
    sortedKeywords.capacity = 0;
    BSTArrayBase_ctor(&sortedKeywords.size);
    BGSSoundKeywordMapping_GetSortedKeywordArray(&arMapping, &sortedKeywords);

    SortedKeywordIterator it;
    it.ptr = sortedKeywords.data;
    const BGSKeyword** pEnd = 0;
    it.ptr = (sortedKeywords.size == 0) ? 0 : it.ptr;
    if (sortedKeywords.size)
        pEnd = sortedKeywords.data + sortedKeywords.size;
    KeywordStringSearchTree* pNode = this;
    for (; it.ptr != pEnd; ++it) {
        const BGSKeyword* pKeyword = *it;
        uint32_t index = pNode->GetChildIndex(pKeyword);
        if (index == 0xffffffffu)
            index = static_cast<uint32_t>(KeywordStringSearchNode_AddChild(pNode, pKeyword));
        pNode = pNode->Root_ChildrenA_pBuffer[index];
    }
    pNode->Root_pValue = &arMapping;
    if (sortedKeywords.data != 0) {
        BSScrapArrayAllocator_Deallocate(&sortedKeywords);
        sortedKeywords.size = 0;
    }
    BSTArrayBase_dtor(&sortedKeywords.size);
}
}   // namespace ns_KeywordStringSearchTree_Insert

// @f4 0x140832000  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_LooseAudioRegistrar {
// `anonymous_namespace'::LooseAudioRegistrar: the singleton object (destroyed through its virtual destructor).
class LooseAudioRegistrar {
public:
    virtual ~LooseAudioRegistrar();
};

extern LooseAudioRegistrar* BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::LooseAudioRegistrar,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_LooseAudioRegistrarSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_LooseAudioRegistrarSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar) {
        BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar->~LooseAudioRegistrar();
        BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_LooseAudioRegistrar

// @f4 0x140832030  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_LooseAudioRegistrar {
// `anonymous_namespace'::LooseAudioRegistrar: the singleton object (destroyed through its virtual destructor).
class LooseAudioRegistrar {
public:
    virtual ~LooseAudioRegistrar();
};

extern LooseAudioRegistrar* BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::LooseAudioRegistrar,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::LooseAudioRegistrar>>>
struct Anonymous_namespace_LooseAudioRegistrarSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_LooseAudioRegistrarSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar) {
        BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar->~LooseAudioRegistrar();
        BSTSingletonSDMBase_pinstanceS_LooseAudioRegistrar = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_LooseAudioRegistrar

// @f4 0x140832060  shared/audio/BGSAudio.cpp:78
namespace ns_LooseAudioRegistrar_ProcessEvent {
extern const char str_q[];

class BSFixedString {
public:
    BSFixedString(const char* apData) throw();
    ~BSFixedString() throw();
    const char* pData;
};

namespace BSResource {
    enum ErrorCode { E_ERROR_NONE = 0 };
    struct ID {
        ID(const char* apName) throw();
        unsigned int uiFile;
        unsigned int uiExt;
        unsigned int uiDir;
    };
    class Location;
    struct NameFoundEvent {
        const char* pNameText;
        const ID& rID;
        Location& rLocation;
    };
    const char* PrepareName(char* apOut, unsigned int auiMaxLen, const char* apName, const char* apPrefix) throw();
    ErrorCode ReplicateAt(const BSFixedString& arName, const ID& arID, bool abReplace, Location* apLocation) throw();
}

enum BSEventNotifyControl { kContinue = 0, kStop = 1 };


namespace {
    class LooseAudioRegistrar {
    public:
        virtual BSEventNotifyControl ProcessEvent(const BSResource::NameFoundEvent& arEvent, BSTEventSource<BSResource::NameFoundEvent>*);
    };
}

// src: PC_PDB_2019 0x140832060
BSEventNotifyControl LooseAudioRegistrar::ProcessEvent(
    const BSResource::NameFoundEvent& arEvent,
    BSTEventSource<BSResource::NameFoundEvent>*)
{
    struct Area { char buf[0x104]; const char* saved; char dir[0x100]; } area;
    char pext[256];

    _splitpath_s(arEvent.pNameText, 0, 0, area.dir, sizeof(area.dir), 0, 0, pext, sizeof(pext));

    if (_strnicmp(pext, ".wav", 4) == 0 ||
        _strnicmp(pext, ".xwm", 4) == 0 ||
        _strnicmp(pext, ".fuz", 4) == 0 ||
        _strnicmp(pext, str_q, 2) == 0)
    {
        BSFixedString name(arEvent.pNameText);
        if (_strnicmp(area.dir, "data\\sound\\", 11) == 0) {
            area.saved = BSResource::PrepareName(area.buf, 0x104, arEvent.pNameText, "sound\\");
        } else {
            area.saved = BSResource::PrepareName(area.buf, 0x104, arEvent.pNameText, "music\\");
        }
        BSResource::ReplicateAt(name, BSResource::ID(area.saved), true, 0);

    }

    return kContinue;
}
}   // namespace ns_LooseAudioRegistrar_ProcessEvent

// @f4 0x142a6d150  shared/audio/BGSAudio.cpp:304
namespace ns_init_DefaultCategorySnapshot {
extern unsigned char DefaultCategorySnapshot[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_DefaultCategorySnapshot();

void init_DefaultCategorySnapshot()
{
    BGSDefaultObject_ctor(DefaultCategorySnapshot, "DefaultCategorySnapshot_DO", 0x98, "The SoundCategorySnapshot to use when no others are set.");
    atexit_atonexit(atexit_DefaultCategorySnapshot);
}
}   // namespace ns_init_DefaultCategorySnapshot

// @f4 0x142a6d190  shared/audio/BGSAudio.cpp:301
namespace ns_init_HolotapeSoundCategory {
extern unsigned char HolotapeSoundCategory[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_HolotapeSoundCategory();

void init_HolotapeSoundCategory()
{
    BGSDefaultObject_ctor(HolotapeSoundCategory, "HolotapeSoundCategory_DO", 0x86, "The SoundCategory to use for holotape voice sounds.");
    atexit_atonexit(atexit_HolotapeSoundCategory);
}
}   // namespace ns_init_HolotapeSoundCategory

// @f4 0x142a6d1d0  shared/audio/BGSAudio.cpp:302
extern unsigned char MainMenuSoundCategory[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_MainMenuSoundCategory();

void init_MainMenuSoundCategory()
{
    BGSDefaultObject_ctor(MainMenuSoundCategory, "MainMenuSoundCategory_DO", 0x86, "The SoundCategory to use for UI SFX in the Main Menu. (Category on the Descriptor used elsewhere.)");
    atexit_atonexit(atexit_MainMenuSoundCategory);
}

// @f4 0x142a6d210  shared/audio/BGSAudio.cpp:312
namespace ns_init_PipboyHolotapeOutputModel {
extern unsigned char PipboyHolotapeOutputModel[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PipboyHolotapeOutputModel();

void init_PipboyHolotapeOutputModel()
{
    BGSDefaultObject_ctor(PipboyHolotapeOutputModel, "PipboyHolotapeOutputModel_DO", 0x87, "The output model to apply to sounds coming out of the Pipboy holotape player.");
    atexit_atonexit(atexit_PipboyHolotapeOutputModel);
}
}   // namespace ns_init_PipboyHolotapeOutputModel

// @f4 0x142a6d250  shared/audio/BGSAudio.cpp:310
namespace ns_init_PipboyMusicOutputModel {
extern unsigned char PipboyMusicOutputModel[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PipboyMusicOutputModel();

void init_PipboyMusicOutputModel()
{
    BGSDefaultObject_ctor(PipboyMusicOutputModel, "PipboyMusicOutputModel_DO", 0x87, "The output model to apply to music coming out of the Pipboy radio.");
    atexit_atonexit(atexit_PipboyMusicOutputModel);
}
}   // namespace ns_init_PipboyMusicOutputModel

// @f4 0x142a6d290  shared/audio/BGSAudio.cpp:298
namespace ns_init_PipboyRadioSoundCategory {
extern unsigned char PipboyRadioSoundCategory[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PipboyRadioSoundCategory();

void init_PipboyRadioSoundCategory()
{
    BGSDefaultObject_ctor(PipboyRadioSoundCategory, "PipboyRadioCategory_DO", 0x86, "The SoundCategory to use for radio sounds that come from the Pipboy radio.");
    atexit_atonexit(atexit_PipboyRadioSoundCategory);
}
}   // namespace ns_init_PipboyRadioSoundCategory

// @f4 0x142a6d2d0  shared/audio/BGSAudio.cpp:311
extern unsigned char PipboyVoiceOutputModel[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PipboyVoiceOutputModel();

void init_PipboyVoiceOutputModel()
{
    BGSDefaultObject_ctor(PipboyVoiceOutputModel, "PipboyVoiceOutputModel_DO", 0x87, "The output model to apply to voices coming out of the Pipboy radio.");
    atexit_atonexit(atexit_PipboyVoiceOutputModel);
}

// @f4 0x142a6d310  shared/audio/BGSAudio.cpp:315
namespace ns_init_Player1stOtherOutputModel {
extern unsigned char Player1stOtherOutputModel[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Player1stOtherOutputModel();

void init_Player1stOtherOutputModel()
{
    BGSDefaultObject_ctor(Player1stOtherOutputModel, "Player1stOtherOutputModel_DO", 0x87, "The output model to apply to player-emitted sound effects (footsteps, weapon sounds, etc...) when in 1st person.");
    atexit_atonexit(atexit_Player1stOtherOutputModel);
}
}   // namespace ns_init_Player1stOtherOutputModel

// @f4 0x142a6d350  shared/audio/BGSAudio.cpp:313
namespace ns_init_Player1stVoiceOutputModel {
extern unsigned char Player1stVoiceOutputModel[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Player1stVoiceOutputModel();

void init_Player1stVoiceOutputModel()
{
    BGSDefaultObject_ctor(Player1stVoiceOutputModel, "Player1stVoiceOutputModel_DO", 0x87, "The output model to apply to the player's voice lines when in 1st person.");
    atexit_atonexit(atexit_Player1stVoiceOutputModel);
}
}   // namespace ns_init_Player1stVoiceOutputModel

// @f4 0x142a6d390  shared/audio/BGSAudio.cpp:316
namespace ns_init_Player3rdOtherOutputModel {
extern unsigned char Player3rdOtherOutputModel[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Player3rdOtherOutputModel();

void init_Player3rdOtherOutputModel()
{
    BGSDefaultObject_ctor(Player3rdOtherOutputModel, "Player3rdOtherOutputModel_DO", 0x87, "The output model to apply to player-emitted sound effects (footsteps, weapon sounds, etc...) when in 3rd person.");
    atexit_atonexit(atexit_Player3rdOtherOutputModel);
}
}   // namespace ns_init_Player3rdOtherOutputModel

// @f4 0x142a6d3d0  shared/audio/BGSAudio.cpp:314
extern unsigned char Player3rdVoiceOutputModel[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Player3rdVoiceOutputModel();

void init_Player3rdVoiceOutputModel()
{
    BGSDefaultObject_ctor(Player3rdVoiceOutputModel, "Player3rdVoiceOutputModel_DO", 0x87, "The output model to apply to the player's voice lines when in 3rd person.");
    atexit_atonexit(atexit_Player3rdVoiceOutputModel);
}

// @f4 0x142a6d410  shared/audio/BGSAudio.cpp:306
namespace ns_init_PlayerSoundKeyword {
extern unsigned char PlayerSoundKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerSoundKeyword();

void init_PlayerSoundKeyword()
{
    BGSDefaultObject_ctor(PlayerSoundKeyword, "PlayerSoundKeyword_DO", 4, "The sound-type keyword associated with player-fired weapons (used for determining audio).");
    atexit_atonexit(atexit_PlayerSoundKeyword);
}
}   // namespace ns_init_PlayerSoundKeyword

// @f4 0x142a6d450  shared/audio/BGSAudio.cpp:317
namespace ns_init_PlayerVoiceHelmetReverb {
extern unsigned char PlayerVoiceHelmetReverb[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerVoiceHelmetReverb();

void init_PlayerVoiceHelmetReverb()
{
    BGSDefaultObject_ctor(PlayerVoiceHelmetReverb, "PlayerVoiceHelmetReverb_DO", 0x8a, "The reverb type to apply to the player's voice when wearing Power Armor in 1st person.");
    atexit_atonexit(atexit_PlayerVoiceHelmetReverb);
}
}   // namespace ns_init_PlayerVoiceHelmetReverb

// @f4 0x142a6d490  shared/audio/BGSAudio.cpp:300
namespace ns_init_PlayerVoiceSoundCategory {
struct DefaultObjectDefinition;

extern DefaultObjectDefinition PlayerVoiceSoundCategory;
extern const char str_The_SoundCategory_to_use_for_all_player[];
extern void atexit_PlayerVoiceSoundCategory();

void BGSDefaultObject_ctor(DefaultObjectDefinition* definition, const char* key,
                   uint8_t formType, const char* description);
int atexit_atonexit(void (*cleanup)());

int init_PlayerVoiceSoundCategory()
{
    BGSDefaultObject_ctor(&PlayerVoiceSoundCategory, "PlayerVoiceSoundCategory_DO", 0x86, str_The_SoundCategory_to_use_for_all_player);
    return atexit_atonexit(atexit_PlayerVoiceSoundCategory);
}
}   // namespace ns_init_PlayerVoiceSoundCategory

// @f4 0x142a6d4d0  shared/audio/BGSAudio.cpp:307
extern unsigned char PowerArmorHelmetEffect[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmorHelmetEffect();

void init_PowerArmorHelmetEffect()
{
    BGSDefaultObject_ctor(PowerArmorHelmetEffect, "PowerArmorHelmetEffect_DO", 0x95, "The audio effect chain to apply to voices coming out of a power armor helmet.");
    atexit_atonexit(atexit_PowerArmorHelmetEffect);
}

// @f4 0x142a6d510  shared/audio/BGSAudio.cpp:308
namespace ns_init_PowerArmorHelmetEffectFP {
extern unsigned char PowerArmorHelmetEffectFP[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmorHelmetEffectFP();

void init_PowerArmorHelmetEffectFP()
{
    BGSDefaultObject_ctor(PowerArmorHelmetEffectFP, "PowerArmorHelmetEffectFP_DO", 0x95, "The audio effect chain to apply to the player's voice when in 1st person with a PA helmet.");
    atexit_atonexit(atexit_PowerArmorHelmetEffectFP);
}
}   // namespace ns_init_PowerArmorHelmetEffectFP

// @f4 0x142a6d550  shared/audio/BGSAudio.cpp:305
namespace ns_init_RadioMusicTypeOverride {
extern unsigned char RadioMusicTypeOverride[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RadioMusicTypeOverride();

void init_RadioMusicTypeOverride()
{
    BGSDefaultObject_ctor(RadioMusicTypeOverride, "RadioMusicOverride_DO", 0x71, "The (probably silent) MusicType that is pushed to the Music Stack when the Pipboy radio is enabled.");
    atexit_atonexit(atexit_RadioMusicTypeOverride);
}
}   // namespace ns_init_RadioMusicTypeOverride

// @f4 0x142a6d590  shared/audio/BGSAudio.cpp:296
namespace ns_init_RadioOffSound {
extern unsigned char RadioOffSound[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RadioOffSound();

void init_RadioOffSound()
{
    BGSDefaultObject_ctor(RadioOffSound, "RadioOffSD_DO", 0x84, "The sound to play when turning a radio off.");
    atexit_atonexit(atexit_RadioOffSound);
}
}   // namespace ns_init_RadioOffSound

// @f4 0x142a6d5d0  shared/audio/BGSAudio.cpp:295
extern unsigned char RadioOnSound[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RadioOnSound();

void init_RadioOnSound()
{
    BGSDefaultObject_ctor(RadioOnSound, "RadioOnSD_DO", 0x84, "The sound to play when turning a radio on.");
    atexit_atonexit(atexit_RadioOnSound);
}

// @f4 0x142a6d610  shared/audio/BGSAudio.cpp:294
namespace ns_init_RadioStaticSound {
extern unsigned char RadioStaticSound[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RadioStaticSound();

void init_RadioStaticSound()
{
    BGSDefaultObject_ctor(RadioStaticSound, "RadioStaticSD_DO", 0x84, "The sound to use for radio static.");
    atexit_atonexit(atexit_RadioStaticSound);
}
}   // namespace ns_init_RadioStaticSound

// @f4 0x142a6d650  shared/audio/BGSAudio.cpp:261
namespace ns_init_SKMSearchTree {
extern unsigned char SKMSearchTree[];
extern unsigned char SKMSearchTree_Root_ChildrenA_iSize[];
extern void* SKMSearchTree_Root_pKey;
extern void* SKMSearchTree_Root_pValue;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_SKMSearchTree();

void init_SKMSearchTree()
{
    BSTArrayHeapAllocator_ctor(SKMSearchTree);
    BSTArrayBase_ctor(SKMSearchTree_Root_ChildrenA_iSize);
    SKMSearchTree_Root_pKey = 0;
    SKMSearchTree_Root_pValue = 0;
    atexit_atonexit(atexit_SKMSearchTree);
}
}   // namespace ns_init_SKMSearchTree

// @f4 0x142a6d690  shared/audio/BGSAudio.cpp:98
namespace ns_init_SoundLookupMap {


// Open-addressed hash table with chained collisions.  src: modding community (BSTScatterTable layout)
struct ScatterTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
    uint64_t unk20;
    ScatterTableEntry* entries;
};

extern ScatterTable SoundLookupMap;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
int atexit_atonexit(void (*function)());
void atexit_SoundLookupMap();

// Start-up construction of a global scatter table: rounds the initial capacity of 0x1000 up to a power of two,
// allocates the slots, clears their chain links and registers the table's destructor to run at exit.
void init_SoundLookupMap()
{
    uint32_t capacity = 1;
    uint32_t shifts = 31;
    while (capacity < 0x1000 && shifts-- != 0) {
        capacity *= 2;
    }

    SoundLookupMap.capacity = capacity;
    SoundLookupMap.free = capacity;
    SoundLookupMap.good = capacity;

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    ScatterTableEntry* entries =
        static_cast<ScatterTableEntry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ScatterTableEntry) * capacity, 0, false));
    SoundLookupMap.entries = entries;

    if (entries) {
        ScatterTableEntry* entry = entries;
        for (uint32_t remaining = SoundLookupMap.capacity; remaining != 0; --remaining) {
            entry->next = 0;
            ++entry;
        }
    }

    atexit_atonexit(atexit_SoundLookupMap);
}
}   // namespace ns_init_SoundLookupMap

// @f4 0x142a6d740  shared/audio/BGSAudio.cpp:297
namespace ns_init_TerminalLoop {
extern unsigned char TerminalLoop[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_TerminalLoop();

void init_TerminalLoop()
{
    BGSDefaultObject_ctor(TerminalLoop, "TerminalLoopSD_DO", 0x84, "The default sound to play for Terminals in the world, if not overridden by the Terminal form's Looping Sound.");
    atexit_atonexit(atexit_TerminalLoop);
}
}   // namespace ns_init_TerminalLoop

// @f4 0x142a6d780  shared/audio/BGSAudio.cpp:303
extern unsigned char WeatherSoundCategory[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WeatherSoundCategory();

void init_WeatherSoundCategory()
{
    BGSDefaultObject_ctor(WeatherSoundCategory, "WeatherSoundCategory_DO", 0x86, "The SoundCategory for weather sounds. Acoustic Spaces can attenuate this category if desired.");
    atexit_atonexit(atexit_WeatherSoundCategory);
}

// @f4 0x142a6d7c0  shared/audio/BGSAudio.cpp:309
namespace ns_init_WorldRadioOutputModel {
extern unsigned char WorldRadioOutputModel[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorldRadioOutputModel();

void init_WorldRadioOutputModel()
{
    BGSDefaultObject_ctor(WorldRadioOutputModel, "WorldRadioOutputModel_DO", 0x87, "The output model to apply to sounds coming out of world radios.");
    atexit_atonexit(atexit_WorldRadioOutputModel);
}
}   // namespace ns_init_WorldRadioOutputModel

// @f4 0x142a6d800  shared/audio/BGSAudio.cpp:299
namespace ns_init_WorldRadioSoundCategory {
extern unsigned char WorldRadioSoundCategory[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorldRadioSoundCategory();

void init_WorldRadioSoundCategory()
{
    BGSDefaultObject_ctor(WorldRadioSoundCategory, "WorldRadioCategory_DO", 0x86, "The SoundCategory to use for radio sounds that come from radios in the world.");
    atexit_atonexit(atexit_WorldRadioSoundCategory);
}
}   // namespace ns_init_WorldRadioSoundCategory

// @f4 0x142a6db50  shared/audio/BGSAudio.cpp:287
namespace ns_init_fSpeedOfSoundDefault {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fSpeedOfSoundDefault;
void DestroyGameSetting_fSpeedOfSoundDefault();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fSpeedOfSoundDefault"
void InitGameSetting_fSpeedOfSoundDefault()
{
    GameSettingCollection::Register(&fSpeedOfSoundDefault, 10000.0f);
    atexit_atonexit(DestroyGameSetting_fSpeedOfSoundDefault);
}
}   // namespace ns_init_fSpeedOfSoundDefault

// @f4 0x142a6dbc0  shared/audio/BGSAudio.cpp:289
namespace ns_init_uiRadioStaticAttackTimeMS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;   // the GameSettingCollection singleton
extern Setting uiRadioStaticAttackTimeMS;   // GameSetting "uiRadioStaticAttackTimeMS"
void SettingT_GameSettingCollection_InitCollection();   // creates the GameSettingCollection singleton on first use
void atexit_uiRadioStaticAttackTimeMS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "uiRadioStaticAttackTimeMS": registers it with the GameSettingCollection.
// src: STRING "uiRadioStaticAttackTimeMS" (the key of the setting at uiRadioStaticAttackTimeMS)
void InitGameSetting_uiRadioStaticAttackTimeMS()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(&uiRadioStaticAttackTimeMS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_uiRadioStaticAttackTimeMS);
}
}   // namespace ns_init_uiRadioStaticAttackTimeMS

// @f4 0x142bc2ec0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultCategorySnapshot;
void BGSDefaultObject_dtor(void *object);

void atexit_DefaultCategorySnapshot() { BGSDefaultObject_dtor(&DefaultCategorySnapshot); }

// @f4 0x142bc2ed0
namespace ns_atexit_HolotapeSoundCategory {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HolotapeSoundCategory;
void BGSDefaultObject_dtor(void *object);

void atexit_HolotapeSoundCategory() { BGSDefaultObject_dtor(&HolotapeSoundCategory); }
}   // namespace ns_atexit_HolotapeSoundCategory

// @f4 0x142bc2ee0
namespace ns_atexit_MainMenuSoundCategory {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MainMenuSoundCategory;
void BGSDefaultObject_dtor(void *object);

void atexit_MainMenuSoundCategory() { BGSDefaultObject_dtor(&MainMenuSoundCategory); }
}   // namespace ns_atexit_MainMenuSoundCategory

// @f4 0x142bc2ef0
namespace ns_atexit_PipboyHolotapeOutputModel {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyHolotapeOutputModel;
void BGSDefaultObject_dtor(void *object);

void atexit_PipboyHolotapeOutputModel() { BGSDefaultObject_dtor(&PipboyHolotapeOutputModel); }
}   // namespace ns_atexit_PipboyHolotapeOutputModel

// @f4 0x142bc2f00
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMusicOutputModel;
void BGSDefaultObject_dtor(void *object);

void atexit_PipboyMusicOutputModel() { BGSDefaultObject_dtor(&PipboyMusicOutputModel); }

// @f4 0x142bc2f10
namespace ns_atexit_PipboyRadioSoundCategory {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyRadioSoundCategory;
void BGSDefaultObject_dtor(void *object);

void atexit_PipboyRadioSoundCategory() { BGSDefaultObject_dtor(&PipboyRadioSoundCategory); }
}   // namespace ns_atexit_PipboyRadioSoundCategory

// @f4 0x142bc2f20
namespace ns_atexit_PipboyVoiceOutputModel {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyVoiceOutputModel;
void BGSDefaultObject_dtor(void *object);

void atexit_PipboyVoiceOutputModel() { BGSDefaultObject_dtor(&PipboyVoiceOutputModel); }
}   // namespace ns_atexit_PipboyVoiceOutputModel

// @f4 0x142bc2f30
namespace ns_atexit_Player1stOtherOutputModel {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Player1stOtherOutputModel;
void BGSDefaultObject_dtor(void *object);

void atexit_Player1stOtherOutputModel() { BGSDefaultObject_dtor(&Player1stOtherOutputModel); }
}   // namespace ns_atexit_Player1stOtherOutputModel

// @f4 0x142bc2f40
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Player1stVoiceOutputModel;
void BGSDefaultObject_dtor(void *object);

void atexit_Player1stVoiceOutputModel() { BGSDefaultObject_dtor(&Player1stVoiceOutputModel); }

// @f4 0x142bc2f50
namespace ns_atexit_Player3rdOtherOutputModel {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Player3rdOtherOutputModel;
void BGSDefaultObject_dtor(void *object);

void atexit_Player3rdOtherOutputModel() { BGSDefaultObject_dtor(&Player3rdOtherOutputModel); }
}   // namespace ns_atexit_Player3rdOtherOutputModel

// @f4 0x142bc2f60
namespace ns_atexit_Player3rdVoiceOutputModel {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Player3rdVoiceOutputModel;
void BGSDefaultObject_dtor(void *object);

void atexit_Player3rdVoiceOutputModel() { BGSDefaultObject_dtor(&Player3rdVoiceOutputModel); }
}   // namespace ns_atexit_Player3rdVoiceOutputModel

// @f4 0x142bc2f70
namespace ns_atexit_PlayerSoundKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerSoundKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerSoundKeyword() { BGSDefaultObject_dtor(&PlayerSoundKeyword); }
}   // namespace ns_atexit_PlayerSoundKeyword

// @f4 0x142bc2f80
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerVoiceHelmetReverb;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerVoiceHelmetReverb() { BGSDefaultObject_dtor(&PlayerVoiceHelmetReverb); }

// @f4 0x142bc2f90
namespace ns_atexit_PlayerVoiceSoundCategory {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerVoiceSoundCategory;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerVoiceSoundCategory() { BGSDefaultObject_dtor(&PlayerVoiceSoundCategory); }
}   // namespace ns_atexit_PlayerVoiceSoundCategory

// @f4 0x142bc2fa0
namespace ns_atexit_PowerArmorHelmetEffect {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmorHelmetEffect;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmorHelmetEffect() { BGSDefaultObject_dtor(&PowerArmorHelmetEffect); }
}   // namespace ns_atexit_PowerArmorHelmetEffect

// @f4 0x142bc2fb0
namespace ns_atexit_PowerArmorHelmetEffectFP {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmorHelmetEffectFP;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmorHelmetEffectFP() { BGSDefaultObject_dtor(&PowerArmorHelmetEffectFP); }
}   // namespace ns_atexit_PowerArmorHelmetEffectFP

// @f4 0x142bc2fc0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RadioMusicTypeOverride;
void BGSDefaultObject_dtor(void *object);

void atexit_RadioMusicTypeOverride() { BGSDefaultObject_dtor(&RadioMusicTypeOverride); }

// @f4 0x142bc2fd0
namespace ns_atexit_RadioOffSound {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RadioOffSound;
void BGSDefaultObject_dtor(void *object);

void atexit_RadioOffSound() { BGSDefaultObject_dtor(&RadioOffSound); }
}   // namespace ns_atexit_RadioOffSound

// @f4 0x142bc2fe0
namespace ns_atexit_RadioOnSound {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RadioOnSound;
void BGSDefaultObject_dtor(void *object);

void atexit_RadioOnSound() { BGSDefaultObject_dtor(&RadioOnSound); }
}   // namespace ns_atexit_RadioOnSound

// @f4 0x142bc2ff0
namespace ns_atexit_RadioStaticSound {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RadioStaticSound;
void BGSDefaultObject_dtor(void *object);

void atexit_RadioStaticSound() { BGSDefaultObject_dtor(&RadioStaticSound); }
}   // namespace ns_atexit_RadioStaticSound

// @f4 0x142bc3000
namespace ns_atexit_SKMSearchTree {
extern void* SKMSearchTree;
extern uint8_t SKMSearchTree_Root_ChildrenA_iSize[];
extern uint8_t SKMSearchTree_Root_pValue[];

struct LocalFn { bool value; };
extern "C" void BSTArray_ForEach_KeywordStringSearchNode(void* array, LocalFn* fn);
extern "C" void BSTArray_KeywordStringSearchNode_BSTArrayHeapAllocator_DestructItems(void* array, uint32_t index, uint32_t count);
extern "C" void BSTArrayHeapAllocator_Deallocate(void* allocator);
extern "C" void BSTArrayBase_dtor(void* base);
extern "C" void BSTArrayHeapAllocator_dtor(void* allocator);

// src: PC_PDB_2019 0x142bc3000
void atexit_SKMSearchTree()
{
    {
        LocalFn fn = LocalFn();
        BSTArray_ForEach_KeywordStringSearchNode(&SKMSearchTree, &fn);
    }

    uint64_t data = *(uint64_t*)&SKMSearchTree;
    uint32_t count = *(uint32_t*)SKMSearchTree_Root_ChildrenA_iSize;

    if (data != 0)
    {
        BSTArray_KeywordStringSearchNode_BSTArrayHeapAllocator_DestructItems(&SKMSearchTree, 0, count);
        BSTArrayHeapAllocator_Deallocate(&SKMSearchTree);
        data = *(uint64_t*)&SKMSearchTree;
        count = 0;
        *(uint32_t*)SKMSearchTree_Root_ChildrenA_iSize = count;
    }

    *(uint64_t*)SKMSearchTree_Root_pValue = 0;

    if (data != 0)
    {
        BSTArray_KeywordStringSearchNode_BSTArrayHeapAllocator_DestructItems(&SKMSearchTree, 0, count);
        BSTArrayHeapAllocator_Deallocate(&SKMSearchTree);
        *(uint32_t*)SKMSearchTree_Root_ChildrenA_iSize = 0;
    }

    BSTArrayBase_dtor(SKMSearchTree_Root_ChildrenA_iSize);
    BSTArrayHeapAllocator_dtor(&SKMSearchTree);
}
}   // namespace ns_atexit_SKMSearchTree

// @f4 0x142bc30b0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SoundLookupMap_at_8;
void BSTScatterTableBase_dtor_uint_TESForm(void *object);

void atexit_SoundLookupMap() { BSTScatterTableBase_dtor_uint_TESForm(&SoundLookupMap_at_8); }

// @f4 0x142bc30c0
namespace ns_atexit_TerminalLoop {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TerminalLoop;
void BGSDefaultObject_dtor(void *object);

void atexit_TerminalLoop() { BGSDefaultObject_dtor(&TerminalLoop); }
}   // namespace ns_atexit_TerminalLoop

// @f4 0x142bc30d0
namespace ns_atexit_WeatherSoundCategory {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WeatherSoundCategory;
void BGSDefaultObject_dtor(void *object);

void atexit_WeatherSoundCategory() { BGSDefaultObject_dtor(&WeatherSoundCategory); }
}   // namespace ns_atexit_WeatherSoundCategory

// @f4 0x142bc30e0
namespace ns_atexit_WorldRadioOutputModel {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorldRadioOutputModel;
void BGSDefaultObject_dtor(void *object);

void atexit_WorldRadioOutputModel() { BGSDefaultObject_dtor(&WorldRadioOutputModel); }
}   // namespace ns_atexit_WorldRadioOutputModel

// @f4 0x142bc30f0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorldRadioSoundCategory;
void BGSDefaultObject_dtor(void *object);

void atexit_WorldRadioSoundCategory() { BGSDefaultObject_dtor(&WorldRadioSoundCategory); }

// @f4 0x142bc3100
namespace ns_atexit_fPipboyRadioMaxFrequency {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fPipboyRadioMaxFrequency".
extern SettingT<GameSettingCollection> fPipboyRadioMaxFrequency;

// Exit-time destructor of the game setting "fPipboyRadioMaxFrequency".  src: STRING "fPipboyRadioMaxFrequency" (the setting's key)
void DestroyGameSetting_fPipboyRadioMaxFrequency()
{
    fPipboyRadioMaxFrequency.~SettingT();
}
}   // namespace ns_atexit_fPipboyRadioMaxFrequency

// @f4 0x142bc3140
namespace ns_atexit_fPipboyRadioMinFrequency {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fPipboyRadioMinFrequency".
extern SettingT<GameSettingCollection> fPipboyRadioMinFrequency;

// Exit-time destructor of the game setting "fPipboyRadioMinFrequency".  src: STRING "fPipboyRadioMinFrequency" (the setting's key)
void DestroyGameSetting_fPipboyRadioMinFrequency()
{
    fPipboyRadioMinFrequency.~SettingT();
}
}   // namespace ns_atexit_fPipboyRadioMinFrequency

// @f4 0x142bc3180
namespace ns_atexit_fRadioStationFuzzyRange {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRadioStationFuzzyRange".
extern SettingT<GameSettingCollection> fRadioStationFuzzyRange;

// Exit-time destructor of the game setting "fRadioStationFuzzyRange".  src: STRING "fRadioStationFuzzyRange" (the setting's key)
void DestroyGameSetting_fRadioStationFuzzyRange()
{
    fRadioStationFuzzyRange.~SettingT();
}
}   // namespace ns_atexit_fRadioStationFuzzyRange

// @f4 0x142bc31c0
namespace ns_atexit_fSidechainAttackSecs {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fSidechainAttackSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fSidechainAttackSecs;

void SettingDestructor_fSidechainAttackSecs_Audio()
{
    fSidechainAttackSecs = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fSidechainAttackSecs);

    Setting_dtor(&fSidechainAttackSecs);
}
}   // namespace ns_atexit_fSidechainAttackSecs

// @f4 0x142bc3200
namespace ns_atexit_fSidechainReleaseSecs {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fSidechainReleaseSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fSidechainReleaseSecs;

void SettingDestructor_fSidechainReleaseSecs_Audio()
{
    fSidechainReleaseSecs = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fSidechainReleaseSecs);

    Setting_dtor(&fSidechainReleaseSecs);
}
}   // namespace ns_atexit_fSidechainReleaseSecs

// @f4 0x142bc3240
namespace ns_atexit_fSidechainThresholdMaxDB {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fSidechainThresholdMaxDB:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fSidechainThresholdMaxDB;

void SettingDestructor_fSidechainThresholdMaxDB_Audio()
{
    fSidechainThresholdMaxDB = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fSidechainThresholdMaxDB);

    Setting_dtor(&fSidechainThresholdMaxDB);
}
}   // namespace ns_atexit_fSidechainThresholdMaxDB

// @f4 0x142bc3280
namespace ns_atexit_fSidechainThresholdMinDB {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fSidechainThresholdMinDB:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fSidechainThresholdMinDB;

void SettingDestructor_fSidechainThresholdMinDB_Audio()
{
    fSidechainThresholdMinDB = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fSidechainThresholdMinDB);

    Setting_dtor(&fSidechainThresholdMinDB);
}
}   // namespace ns_atexit_fSidechainThresholdMinDB

// @f4 0x142bc32c0
namespace ns_atexit_fSpeedOfSoundDefault {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fSpeedOfSoundDefault".
extern SettingT<GameSettingCollection> fSpeedOfSoundDefault;

// Exit-time destructor of the game setting "fSpeedOfSoundDefault".  src: STRING "fSpeedOfSoundDefault" (the setting's key)
void DestroyGameSetting_fSpeedOfSoundDefault()
{
    fSpeedOfSoundDefault.~SettingT();
}
}   // namespace ns_atexit_fSpeedOfSoundDefault

// @f4 0x142bc3300
namespace ns_atexit_uiRadioStaticAttackTimeMS {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "uiRadioStaticAttackTimeMS".
extern SettingT<GameSettingCollection> uiRadioStaticAttackTimeMS;

// Exit-time destructor of the game setting "uiRadioStaticAttackTimeMS".  src: STRING "uiRadioStaticAttackTimeMS" (the setting's key)
void DestroyGameSetting_uiRadioStaticAttackTimeMS()
{
    uiRadioStaticAttackTimeMS.~SettingT();
}
}   // namespace ns_atexit_uiRadioStaticAttackTimeMS
