// Functions of shared/misc/ScreenSplatter in the original source (src: PDB 1.10.155).
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <type_traits>
#include <stdint.h>
#include <stdlib.h>
#include "BSTSingletonImplicit.h"
#include "types/NiRTTI.h"
#include "types/ScreenSplatter.h"

// @f4 0x1401e4ab0  shared/misc/ScreenSplatter.cpp:47
namespace ns_BSSplatterExtraData_InitSDM {
// The engine's fixed string.  src: RTTI (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const char* pString);
    ~BSFixedString();
    void* m_pData;   // +0x00
};

// The global fixed string.  src: data in the executable
extern "C" BSFixedString BSSplatterExtraData_sTag;

// The new string contents.  src: data in the executable
extern "C" char str_SPD[];

// Swaps the two fixed strings.  src: traced callee
extern "C" void BSFixedString_operator_assign_2(BSFixedString* pFirst, BSFixedString* pSecond);

// Replaces the global fixed string with a new one.  src: reasoned name
//
// Taking the address of the temporary uses the constructor's return value
// (`mov rdx,rax`), which is what the game does.
void BSSplatterExtraData_InitSDM()
{
    BSFixedString_operator_assign_2(&BSSplatterExtraData_sTag, &BSFixedString(str_SPD));
}
}   // namespace ns_BSSplatterExtraData_InitSDM

// @f4 0x1401e4ee0  shared/misc/ScreenSplatter.cpp:302

extern int ScreenSplatter_uiCount;
extern unsigned char ScreenSplatter_bEnabled;
extern void* ScreenSplatter_spRoot;
void NiNode_DetachAllChildren(void*);

void ScreenSplatter::Clear()
{
    if (ScreenSplatter_bEnabled != 0)
    {
        NiNode_DetachAllChildren(ScreenSplatter_spRoot);
        ScreenSplatter_uiCount = 0;
    }
}


// @f4 0x1401e51c0  shared/misc/ScreenSplatter.cpp:280
namespace ns_ScreenSplatter_Shutdown {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

struct NiNode : NiRefObject {
    void DetachAllChildren();
};

class ScreenSplatterTextureManager {
public:
    void ReleaseAll();
};

extern bool ScreenSplatter_bEnabled;
extern NiNode* ScreenSplatter_spRoot;
extern NiRefObject* ScreenSplatter_spCamera;
extern NiRefObject* ScreenSplatter_spTextures[3];

struct ScreenSplatter { static void Shutdown(); };

// src: PC_PDB_2019 0x1401e51c0
void ScreenSplatter::Shutdown()
{
    BSTSingletonImplicit<ScreenSplatterTextureManager>::QInstance().ReleaseAll();
    if (ScreenSplatter_bEnabled) {
        ScreenSplatter_spRoot->DetachAllChildren();
        NiNode* node = ScreenSplatter_spRoot;
        if (node) {
            ScreenSplatter_spRoot = 0;
            if (AtomicDecrement(&node->refCount) == 0)
                node->DeleteThis();
        }
        NiRefObject* obj = ScreenSplatter_spCamera;
        if (obj) {
            ScreenSplatter_spCamera = 0;
            if (AtomicDecrement(&obj->refCount) == 0)
                obj->DeleteThis();
        }
    }
    ScreenSplatter_bEnabled = false;
    for (int i = 0; i < 3; i++) {
        NiRefObject* obj = ScreenSplatter_spTextures[i];
        if (obj) {
            ScreenSplatter_spTextures[i] = 0;
            if (AtomicDecrement(&obj->refCount) == 0)
                obj->DeleteThis();
        }
    }
}
}   // namespace ns_ScreenSplatter_Shutdown

// @f4 0x1401e6170  bscore/BSTArray.inl:72
namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_ctor_uint {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);  // BSTArrayBase constructor
bool BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_capacity, uint32_t a_itemSize);  // initial reserve

struct ShortArray
{
	ShortArray* BSTArray_unsigned_short_BSTArrayHeapAllocator_ctor_uint(uint32_t a_capacity, uint32_t a_size);

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase          base;       // 10
};

ShortArray* ShortArray::BSTArray_unsigned_short_BSTArrayHeapAllocator_ctor_uint(uint32_t aiReserveSize, uint32_t aiInitialSize)
{
	BSTArrayHeapAllocator_ctor(&allocator);
	BSTArrayBase_ctor(&base);
	base.size = 0;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
	if (BSTArrayBase_InitialReserve(&base, functor, aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize, sizeof(uint16_t)) && aiInitialSize)
		base.size = aiInitialSize;
	return this;
}
}   // namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_ctor_uint

// @f4 0x1401e6250  shared/misc/ScreenSplatter.h:56
namespace ns_BSSplatterExtraData_ctor {
struct BSSplatterExtraData;
struct BSSplatterData;

struct BSSplatterExtraData
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
};

struct BSSplatterData
{
	unsigned int fAge;
	unsigned int fDuration;
	unsigned int fAlpha;
	unsigned int uiCount;
};

extern char BSSplatterExtraData_sTag[];
extern void* BSSplatterExtraData_vftable[];
void NiExtraData_ctor_BSFixedString(BSSplatterExtraData*, void*);

BSSplatterExtraData* BSSplatterExtraData_ctor(BSSplatterExtraData* apThis, const BSSplatterData& aSplatterData)
{
	NiExtraData_ctor_BSFixedString(apThis, BSSplatterExtraData_sTag);
	apThis->pVtable = BSSplatterExtraData_vftable;
	apThis->u18 = aSplatterData.fAge;
	apThis->u1c = aSplatterData.fDuration;
	apThis->u20 = aSplatterData.fAlpha;
	apThis->u24 = aSplatterData.uiCount;
	return apThis;
}
}   // namespace ns_BSSplatterExtraData_ctor

// @f4 0x1401e62a0  shared/misc/ScreenSplatter.cpp:91
namespace ns_ScreenSplatterTextureManager_ctor {
namespace BSResource
{
struct EntryBase;

// src: PC_PDB_2019 0x141b6e100
struct EntryDBBaseUtil
{
    static bool ReleaseEntryAction(EntryBase* entry);
};
}

// src: reasoned name for a deferred release queue with three machine words of state.
struct TextureReleaseQueue
{
    std::aligned_storage<24, 8>::type queueState;
};

extern "C" void BSResource_EntryQueue_Push_NiTexture(TextureReleaseQueue* queue, BSResource::EntryBase* entry);

// src: reasoned names for the texture database state and its deferred release ring.
struct TextureEntryDB
{
    std::aligned_storage<0x22700, 8>::type cacheAndLoadState;
    TextureReleaseQueue releaseQueues[64];
    volatile unsigned int releaseQueueIndex;

    void Release(BSResource::EntryBase* entry)
    {
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(entry))
        {
            const unsigned int previousIndex = releaseQueueIndex + 63u;
            BSResource_EntryQueue_Push_NiTexture(&releaseQueues[static_cast<size_t>(previousIndex) & 63u], entry);
        }
    }
};

extern "C" TextureEntryDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

// src: the resource handle type recorded for Handles in the constructor's class layout.
class TextureHandle
{
public:
    TextureHandle() : entry(nullptr) {}

    TextureHandle& operator=(BSResource::EntryBase* replacement)
    {
        if (entry != replacement)
        {
            BSResource::EntryBase* previous = entry;
            entry = replacement;
            if (previous)
                BSTSingletonSDMBase_pinstanceS_BSTextureDB->Release(previous);
        }
        return *this;
    }

private:
    BSResource::EntryBase* entry;
};


// src: PC_PDB_2019 0x1401e62a0
class ScreenSplatterTextureManager : public BSTSingletonImplicit<ScreenSplatterTextureManager>
{
public:
    ScreenSplatterTextureManager();

private:
    TextureHandle Handles[3];
    bool bComplete[3];
};

// src: PC_PDB_2019 0x1401e62a0
ScreenSplatterTextureManager::ScreenSplatterTextureManager()
{
    for (unsigned int index = 0; index < 3; ++index)
    {
        Handles[index] = nullptr;
        bComplete[index] = false;
    }
}
}   // namespace ns_ScreenSplatterTextureManager_ctor

// @f4 0x1401e6360  bscore/BSTArray.inl:155
namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_dtor {
struct Ushort;  // ushort
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<ushort, BSTArrayHeapAllocator>
struct UshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_unsigned_short_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void UshortArray::BSTArray_unsigned_short_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_dtor

// @f4 0x1401e6490  gamebryo/corelibs/nimain/nismartpointer.h:137
namespace ns_NiPointer_NiCamera_operator_arrow {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_NiCamera_operator_arrow(Owner* p) { return p->value; }
}   // namespace ns_NiPointer_NiCamera_operator_arrow

// @f4 0x1401e64a0  gamebryo/corelibs/nimain/NiPoint2.inl:52
namespace ns_NiPoint2_operator_add {
struct Vector2
{
    float x;
    float y;
};

Vector2* NiPoint2_operator_add(const Vector2* object, Vector2* output, const Vector2* pt)
{
    float sourceY = pt->y;
    *output = *object;
    output->x += pt->x;
    output->y = sourceY + output->y;
    return output;
}
}   // namespace ns_NiPoint2_operator_add

// @f4 0x1401e64d0
namespace ns_BSSplatterExtraData_scalar_deleting_dtor {
struct NiExtraData;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void NiExtraData_dtor(NiExtraData* data);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

NiExtraData* BSSplatterExtraData_scalar_deleting_dtor(NiExtraData* data, uint32_t flags)
{
    NiExtraData_dtor(data);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
    }
    return data;
}
}   // namespace ns_BSSplatterExtraData_scalar_deleting_dtor

// @f4 0x1401e6540  shared/misc/ScreenSplatter.cpp:101
uint64_t BSTextureDB_Request_char(uint64_t, uint64_t, uint8_t, uint32_t, uint32_t, uint32_t, uint8_t, uint8_t, uint8_t);

extern uint64_t sBloodSplatterAlpha01OPTFilename_uValue_str;
extern uint64_t sBloodSplatterColor01OPTFilename_uValue_str;
extern uint64_t sBloodSplatterFlare01Filename_uValue_str;

uint64_t ScreenSplatterTextureManager_Begin(uint64_t self)
{
    const uint64_t value1 = sBloodSplatterAlpha01OPTFilename_uValue_str;
    BSTextureDB_Request_char(value1, self + 0x8, 1, 0, 0, 0, 0, 0, 1);
    const uint64_t value3 = sBloodSplatterColor01OPTFilename_uValue_str;
    BSTextureDB_Request_char(value3, self, 1, 0, 0, 0, static_cast<uint8_t>(0), static_cast<uint8_t>(0), 1);
    const uint64_t value5 = sBloodSplatterFlare01Filename_uValue_str;
    const uint64_t callResult3 = BSTextureDB_Request_char(value5, self + 0x10, 1, 0, 0, 0, static_cast<uint8_t>(0), static_cast<uint8_t>(0), 1);
    return callResult3;
}

// @f4 0x1401e65e0  bscore/BSRandom.h:56
namespace ns_BSRandom_Bool_float {
float BSRandom_Float0To1();

bool BSRandom_Bool_float(float afPercentTrue)
{
    float result = BSRandom_Float0To1();
    return afPercentTrue >= result;
}
}   // namespace ns_BSRandom_Bool_float

// @f4 0x1401e6610  bscore/BSTArray.inl:1188
namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_Clear {
struct Ushort;  // ushort

// BSTArray<ushort, BSTArrayHeapAllocator>
struct UshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UshortArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_Clear

// @f4 0x1401e66a0  shared/misc/ScreenSplatter.h:51
extern const NiRTTI BSSplatterExtraData_ms_RTTI;

class BSSplatterExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSSplatterExtraData::GetRTTI() const
{
    return &BSSplatterExtraData_ms_RTTI;
}

// @f4 0x1401e66b0  shared/misc/ScreenSplatter.h:62
namespace ns_BSSplatterExtraData_GetValue {
struct BSSplatterExtraData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint8_t unk18;
    void* GetValue();
};

void* BSSplatterExtraData::GetValue() {
    return &unk18;
}
}   // namespace ns_BSSplatterExtraData_GetValue

// @f4 0x1401e66c0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_InitialReserve {
// BSTArray_unsigned_short_BSTArrayHeapAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 2-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_unsigned_short_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_unsigned_short_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 2);
}
}   // namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1401e6700  bscore/BSTArray.inl:1495
namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_InitialSetup {
uint64_t BSTArrayBase_InitialReserve(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

void BSTArray_unsigned_short_BSTArrayHeapAllocator_InitialSetup(uint64_t self, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = self;
    *reinterpret_cast<uint32_t*>(self + 0x10) = 0;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
    const uint64_t callResult1 = BSTArrayBase_InitialReserve(self + 0x10, reinterpret_cast<uintptr_t>(&localState1), (aiReserveSize > aiInitialSize) ? aiReserveSize : aiInitialSize, 2);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        if (!(aiInitialSize == 0)) {
            *reinterpret_cast<uint32_t*>(self + 0x10) = aiInitialSize;
            return;
        }
        return;
    }
    return;
}
}   // namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_InitialSetup

// @f4 0x1401e6770  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_ScreenSplatterTextureManager_QInstance {
// The managed texture instance; only its address and constructor matter here.
// src: PDB 1.10.155 ScreenSplatterTextureManager
struct ScreenSplatterTextureManager {
    unsigned char storage[0x10];
};

extern "C" {
    // src: PDB 1.10.155 ScreenSplatterTextureManager::ScreenSplatterTextureManager
    void __fastcall ScreenSplatterTextureManager_ctor(ScreenSplatterTextureManager* instance);
    // Register a cleanup callback to run at process exit.
    int __cdecl atexit_atonexit(void (__cdecl* cleanup)());
    // src: PDB 1.10.155 `dynamic atexit destructor for 'instance'`
    void __cdecl atexit_BSTSingletonImplicit_instance_ScreenSplatterTextureManager();
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
}

// Thread-safe initialization state of the function-local static.
extern "C" volatile long BSTSingletonImplicit_ScreenSplatterTextureManager_QInstance_initBarrier;                  // init barrier: 0 idle, 1 initializing, 2 ready
extern "C" int BSTSingletonImplicit_local_static_guard_ScreenSplatterTextureManager;                            // local static guard
extern "C" ScreenSplatterTextureManager BSTSingletonImplicit_ScreenSplatterTextureManager_QInstance_instance;   // the singleton instance

// src: PDB 1.10.155 BSTSingletonImplicit<ScreenSplatterTextureManager>::QInstance
extern "C" ScreenSplatterTextureManager* BSTSingletonImplicit_ScreenSplatterTextureManager_QInstance()
{
    long state = BSTSingletonImplicit_ScreenSplatterTextureManager_QInstance_initBarrier;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_ScreenSplatterTextureManager_QInstance_initBarrier, 1, 0);
        if (state == 1)
        {
            unsigned int spin = 0;
            do
            {
                Sleep(spin < 10000 ? (++spin, 0u) : 1u);
                state = BSTSingletonImplicit_ScreenSplatterTextureManager_QInstance_initBarrier;
            } while (state == 1);
        }
    }

    int guard = BSTSingletonImplicit_local_static_guard_ScreenSplatterTextureManager;
    if ((guard & 1) == 0)
    {
        BSTSingletonImplicit_local_static_guard_ScreenSplatterTextureManager = guard | 1;
        ScreenSplatterTextureManager_ctor(&BSTSingletonImplicit_ScreenSplatterTextureManager_QInstance_instance);
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_ScreenSplatterTextureManager);
    }

    ScreenSplatterTextureManager* instance = &BSTSingletonImplicit_ScreenSplatterTextureManager_QInstance_instance;
    if (state == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_ScreenSplatterTextureManager_QInstance_initBarrier = 2;
    }
    return instance;
}
}   // namespace ns_BSTSingletonImplicit_ScreenSplatterTextureManager_QInstance

// @f4 0x1401e6820  bscore/BSRandom.h:116
namespace ns_RandomBool_float {
float BSRandom_Float0To1();

bool RandomBool(float afPercentTrue)
{
    float result = BSRandom_Float0To1();
    return afPercentTrue >= result;
}
}   // namespace ns_RandomBool_float

// @f4 0x1401e6880  shared/misc/ScreenSplatter.cpp:120
namespace ns_ScreenSplatterTextureManager_ReleaseAll {
// src: PC_PDB_2019 0x1401e6880

struct TextureEntry;
struct ReleaseBucket { void* Lock; TextureEntry* pHead; TextureEntry** ppTail; };
struct TextureReleaseQueue {
    ReleaseBucket Buckets[64];
    volatile unsigned int uiStep;
};
struct TextureEntryDB { unsigned char pad[0x22700]; TextureReleaseQueue ReleaseQueue; };
struct TextureHandle { TextureEntry* pEntry; };

class ScreenSplatterTextureManager {
public:
    TextureHandle Handles[3];
    bool bComplete[3];
    void ReleaseAll();
};

extern "C" {
    bool __fastcall BSResource_EntryDBBaseUtil_ReleaseEntryAction(TextureEntry* pEntry);
    void __fastcall BSResource_EntryQueue_Push_NiTexture(ReleaseBucket* pBucket, TextureEntry* pEntry);
}
extern "C" TextureEntryDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void ScreenSplatterTextureManager::ReleaseAll() {
    TextureHandle* pHandle = Handles;
    for (__int64 i = 3; i != 0; --i) {
        TextureEntry* pEntry = pHandle->pEntry;
        if (pEntry != nullptr) {
            pHandle->pEntry = nullptr;
            TextureEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry)) {
                uint32_t idx = pDB->ReleaseQueue.uiStep + 0x3f;
                idx &= 0x3f;
                BSResource_EntryQueue_Push_NiTexture(&pDB->ReleaseQueue.Buckets[idx], pEntry);
            }
        }
        ++pHandle;
    }
}
}   // namespace ns_ScreenSplatterTextureManager_ReleaseAll

// @f4 0x1401e6990  shared/misc/ScreenSplatter.cpp:108
namespace ns_ScreenSplatterTextureManager_Update {
extern void* ScreenSplatter_spTextures[3]; // the loaded resources

void BSTextureDB_GetTextureFromHandle(void** resource, void* const* name); // loads a resource by name

// src: reasoned
struct ScreenSplatterTextureManager
{
    void ScreenSplatterTextureManager_Update();

    void* names[3];  // 0x00
    bool  loaded[3]; // 0x18
};

// Loads each of the three resources not loaded yet, noting which succeeded.
void ScreenSplatterTextureManager::ScreenSplatterTextureManager_Update()
{
    for (uint32_t i = 0; i < 3; ++i)
    {
        if (!loaded[i])
        {
            BSTextureDB_GetTextureFromHandle(&ScreenSplatter_spTextures[i], &names[i]);
            loaded[i] = ScreenSplatter_spTextures[i] != NULL;
        }
    }
}
}   // namespace ns_ScreenSplatterTextureManager_Update

// @f4 0x1429b3880  shared/misc/ScreenSplatter.cpp:35
namespace ns_init_BSSplatterExtraData_ms_RTTI {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSSplatterExtraData_ms_RTTI;
extern uint8_t NiExtraData_ms_RTTI;
}

// src: string BSSplatterExtraData; registers this Gamebryo type.
void RegisterType_BSSplatterExtraData()
{
    NiRTTI_ctor(&BSSplatterExtraData_ms_RTTI, "BSSplatterExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSSplatterExtraData_ms_RTTI

// @f4 0x1429b38a0  shared/misc/ScreenSplatter.cpp:36
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BSSplatterExtraData_sTag();
extern uint64_t BSSplatterExtraData_sTag;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BSSplatterExtraData_sTag() {
    BSFixedString_ctor(&BSSplatterExtraData_sTag);
    atexit_atonexit(atexit_BSSplatterExtraData_sTag);
}

// @f4 0x1429b38c0  shared/misc/ScreenSplatter.cpp:59
namespace ns_init_ScreenSplatter_spCamera {
extern uint8_t atexit_ScreenSplatter_spCamera;
void* atexit_atonexit(void*);

void* init_ScreenSplatter_spCamera(void) {
    return atexit_atonexit(&atexit_ScreenSplatter_spCamera);
}
}   // namespace ns_init_ScreenSplatter_spCamera

// @f4 0x1429b38d0  shared/misc/ScreenSplatter.cpp:62
namespace ns_init_ScreenSplatter_spRoot {
extern uint8_t atexit_ScreenSplatter_spRoot;
void* atexit_atonexit(void*);

void* init_ScreenSplatter_spRoot(void) {
    return atexit_atonexit(&atexit_ScreenSplatter_spRoot);
}
}   // namespace ns_init_ScreenSplatter_spRoot

// @f4 0x1429b38e0  shared/misc/ScreenSplatter.cpp:38
namespace ns_init_ScreenSplatter_spTextures {
extern void* ScreenSplatter_spTextures;
extern void* ScreenSplatter_spTextures_1_m_pObject;
extern void* ScreenSplatter_spTextures_2_m_pObject;
void atexit_atonexit(void (*)());
void atexit_ScreenSplatter_spTextures();

void init_ScreenSplatter_spTextures()
{
    ScreenSplatter_spTextures = 0;
    ScreenSplatter_spTextures_1_m_pObject = 0;
    ScreenSplatter_spTextures_2_m_pObject = 0;
    atexit_atonexit(atexit_ScreenSplatter_spTextures);
}
}   // namespace ns_init_ScreenSplatter_spTextures

// @f4 0x142b5b2a0
namespace ns_atexit_BSSplatterExtraData_sTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSSplatterExtraData_sTag;
void BSFixedString_dtor(void *object);

void atexit_BSSplatterExtraData_sTag() { BSFixedString_dtor(&BSSplatterExtraData_sTag); }
}   // namespace ns_atexit_BSSplatterExtraData_sTag

// @f4 0x142b5b2b0
#pragma push_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
namespace ns_atexit_ScreenSplatter_spCamera {
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS

extern NiRefObject* ScreenSplatter_spCamera;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void atexit_ScreenSplatter_spCamera()
{
    if (ScreenSplatter_spCamera)
        ScreenSplatter_spCamera->DecRefCount();
}
}   // namespace ns_atexit_ScreenSplatter_spCamera
#pragma pop_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")

// @f4 0x142b5b2d0
namespace ns_atexit_ScreenSplatter_spRoot {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* ScreenSplatter_spRoot;

void atexit_ScreenSplatter_spRoot()
{
    NiRefObject* object = ScreenSplatter_spRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_ScreenSplatter_spRoot

// @f4 0x142b5b2f0
namespace ns_atexit_ScreenSplatter_spTextures {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A static array of 3 reference-counted pointers; atexit_ScreenSplatter_spTextures is its atexit destructor.
extern NiPointer<NiRefObject> ScreenSplatter_spTextures[3];

void atexit_ScreenSplatter_spTextures()
{
	NiPointer<NiRefObject>* element = ScreenSplatter_spTextures + 3;
	for (int count = 2; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace ns_atexit_ScreenSplatter_spTextures
