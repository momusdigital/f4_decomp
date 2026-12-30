// Functions of game/misc/TextureManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <emmintrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <windows.h>
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <stdlib.h>
#include <xmmintrin.h>
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/ProcessObjects.h"
#include "NiAVObject.h"
#include "BSTArray_inst.h"
#include "BSTSingletonImplicit.h"
#include "Setting.h"
#include "types/Main.h"
#include "types/TextureUpdateStage.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/BSResource.h"
#include "enums/BSVisit.h"
#include "types/CellAttachDetachEvent.h"

// @f4 0x140d69770  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TextureManager_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool TextureManager_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TextureManager_lambda_3917b636_operator_call

// @f4 0x140d697c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TextureManager_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TextureManager_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TextureManager_lambda_4b841932_operator_call

// @f4 0x140d69810  game/misc/TextureManager.cpp:1555
namespace ns_ProcessObjectsCheck_ctor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, bool a, bool b);
extern "C" void BSTextureStreamer_TextureModifyBatch_ctor(void* self);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void* ProcessObjectsLocal_vftable_TextureUpdateStage[];
extern "C" void* ProcessObjectsLocal_vftable_BSShaderProperty[];

class NiAVObject;
struct ProcessObjectsLocal {
    void* vtable0;
    void* vtable1;
    uint8_t unk10[0x20];
    void* pRoot;
    uint8_t unk38[0x18];
    uint16_t unk50;
};

struct ProcessObjectsCheck {
    ProcessObjectsLocal* pProcess;
    uint8_t bRunning;
};

extern "C" ProcessObjectsCheck* ProcessObjectsCheck_ctor(ProcessObjectsCheck* self)
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    ProcessObjectsLocal* obj = static_cast<ProcessObjectsLocal*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, false, false));
    void* zero = nullptr;
    if (obj != nullptr) {
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x10) = zero;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x18) = zero;
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x20) = 0;
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(obj) + 0x24) = 0x1000000ULL;
        obj->vtable0 = ProcessObjectsLocal_vftable_TextureUpdateStage;
        obj->vtable1 = ProcessObjectsLocal_vftable_BSShaderProperty;
        BSTextureStreamer_TextureModifyBatch_ctor(reinterpret_cast<uint8_t*>(obj) + 0x38);
        obj->unk50 = 0;
        obj->pRoot = zero;
    } else {
        obj = static_cast<ProcessObjectsLocal*>(zero);
    }
    self->pProcess = obj;
    self->bRunning = 0;
    return self;
}
}   // namespace ns_ProcessObjectsCheck_ctor

// @f4 0x140d698c0  game/misc/TextureManager.cpp:1557
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ProcessObjectsCheck_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((value1 + 0x8));
        (*reinterpret_cast<void (***)(char*, uint32_t)>((value1 + 0x8)))[0]((value1 + 0x8), 1);
    }
}

// @f4 0x140d698e0  game/misc/TextureManager.cpp:1582
namespace ns_ProcessObjectsCheck_CheckFinished {
class NiTexture;
namespace BSVisit { enum BSVisitControl; }

class BSShaderProperty {
public:
    class ForEachVisitor {
    public:
        virtual ~ForEachVisitor();
        virtual int operator()(NiTexture*) = 0;
    };
};
class ProcessObjects : public TextureUpdateStage, public BSShaderProperty::ForEachVisitor {
    NiAVObject* player3D[2];
    uint32_t degradeLevel;
    bool forceDegrade;
    bool visitingPlayer;
    bool allowDegrade;
    bool useDistance;
    uint32_t extraDegradeLevels;
};
class ProcessObjectsLocal : public ProcessObjects {
public:
    NiAVObject* object;
};

extern "C" volatile uint32_t LocalTag;  // Completed local texture updates.
extern "C" uint32_t LocalTagValue;  // Queued local texture updates.

class ProcessObjectsCheck {
public:
    void Set(NiAVObject* object) {
        if (process)
            process->object = object;
        pending = false;
    }
    bool CheckFinished();

    ProcessObjectsLocal* process;
    bool pending;
};

// src: PC_PDB_2019 0x140d698e0
bool ProcessObjectsCheck::CheckFinished() {
    bool finished = !pending;
    if (!finished && process && LocalTag == LocalTagValue) {
        Set(0);
        finished = true;
    }
    return finished;
}
}   // namespace ns_ProcessObjectsCheck_CheckFinished

// @f4 0x140d69920  game/misc/TextureManager.cpp:1565
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ProcessObjectsCheck_Run(char* self)
{
    *((self + 0x8)) = 0x1;
    char* value1 = *reinterpret_cast<char**>(self);
    char* value2 = *reinterpret_cast<char**>(value1);
    (*reinterpret_cast<void (***)(char*)>(value1))[1](value1);
}

// @f4 0x140d69940  game/misc/TextureManager.cpp:1571
// The node a wrapper forwards a value to.  src: reasoned name
struct InnerNode {
    unsigned char unknown00[0x30];
    void* value;  // +0x30
};

// A wrapper holding a node and an "active" flag.  src: reasoned name
struct NodeWrapper {
    InnerNode* node;  // +0x00
    bool active;      // +0x08
};

// Publishes a value to the node (when there is one) and clears the flag.
// src: reasoned name
void NodeWrapper_SetValue(NodeWrapper* self, void* value)
{
    if (self->node)
        self->node->value = value;
    self->active = false;
}

// @f4 0x140d69960  game/misc/TextureManager.cpp:1561
struct ProcessObjectsCheck_QReady_Data
{
    uint8_t unk00[0x30];
    void*   object; // 0x30
};

// Reasoned: whether not disabled (0x08) and the data (0x00) holds an object.
struct ProcessObjectsCheck_QReady_Ref
{
    bool ProcessObjectsCheck_QReady() const;

    ProcessObjectsCheck_QReady_Data* data;     // 0x00
    bool                disabled; // 0x08
};

bool ProcessObjectsCheck_QReady_Ref::ProcessObjectsCheck_QReady() const
{
    if (!disabled && data && data->object)
        return true;
    return false;
}

// @f4 0x140d69990  game/misc/TextureManager.cpp:1326
namespace ns_Main_EnableTextureUpdate {
extern unsigned char TextureUpdateStage_bRestrictedS;
extern unsigned char TextureUpdateStage_bEnabledS;

void Main_EnableTextureUpdate()
{
    TextureUpdateStage_bEnabledS = 1;
    TextureUpdateStage_bRestrictedS = 0;
}
}   // namespace ns_Main_EnableTextureUpdate

// @f4 0x140d699b0  game/misc/TextureManager.cpp:1335
namespace ns_Main_InitTextureUpdate {
// src: PC_PDB_2019 0x140d699b0
class Main {
public:
    static void InitTextureUpdate();
};

// src: PDB 1.10.155
extern unsigned char ArchiveCacheEvent_vftable[];   // vftable of the archive-cache event sink
extern int iTextureDegradeDistance0_uValue_str;               // iTextureDegradeDistance0
extern int iTextureDegradeDistance1_uValue_str;               // iTextureDegradeDistance1
extern int iTextureUpgradeDistance0_uValue_str;               // iTextureUpgradeDistance0
extern int iTextureUpgradeDistance1_uValue_str;               // iTextureUpgradeDistance1
extern float fLevelDistancesDegrade;             // fLevelDistancesDegrade[0]
extern float fLevelDistancesDegrade_1;             // fLevelDistancesDegrade[1]
extern float fLevelDistancesUpgrade;             // fLevelDistancesUpgrade[0]
extern float fLevelDistancesUpgrade_1;             // fLevelDistancesUpgrade[1]
extern unsigned char TextureUpdateStage_pTextureBatchForce[];   // pTextureBatchForce
extern unsigned char* TextureUpdateStage_pCurTextureBatch;    // pCurTextureBatch
extern unsigned char TextureUpdateStage_TextureBatch[];   // the streamer's texture batch

// src: PDB 1.10.155  (anonymous namespace)
struct ArchiveCacheEvent {
    void* __vftable;
};

extern ArchiveCacheEvent* BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent;  // pinstanceS
extern ArchiveCacheEvent BSTSingletonSDMOpStaticBuffer_ArchiveCacheEvent_QBuffer_cBuffer;   // the static instance buffer
extern unsigned char CellWatcher[];     // CellWatcher

// src: PC_PDB_2019 0x141caed50
void BSTextureStreamer_CreateTextureModifyBatchNoLimit(unsigned char* pBatch);
// src: PC_PDB_2019 0x141b886a0
void* BSResource_QCacheEventSource();
// src: PC_PDB_2019 0x140d6c290  (BSTEventSource<BSResource::CacheEvent>::RegisterSink)
void BSTEventSource_BSResource_CacheEvent_RegisterSink(void* source, ArchiveCacheEvent* sink);
// src: PC_PDB_2019 0x140100da0  (CellAttachDetachEventSource::RegisterSink)
void CellAttachDetachEventSource_RegisterSink(unsigned char* sink);

void Main::InitTextureUpdate()
{
    BSTextureStreamer_CreateTextureModifyBatchNoLimit(TextureUpdateStage_pTextureBatchForce);
    TextureUpdateStage_pCurTextureBatch = TextureUpdateStage_TextureBatch;
    fLevelDistancesDegrade = (float)iTextureDegradeDistance0_uValue_str;
    fLevelDistancesDegrade_1 = (float)iTextureDegradeDistance1_uValue_str;
    fLevelDistancesUpgrade = (float)iTextureUpgradeDistance0_uValue_str;
    fLevelDistancesUpgrade_1 = (float)iTextureUpgradeDistance1_uValue_str;
    if (BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent == nullptr) {
        BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent = &BSTSingletonSDMOpStaticBuffer_ArchiveCacheEvent_QBuffer_cBuffer;
        BSTSingletonSDMOpStaticBuffer_ArchiveCacheEvent_QBuffer_cBuffer.__vftable = ArchiveCacheEvent_vftable;
        BSTEventSource_BSResource_CacheEvent_RegisterSink(BSResource_QCacheEventSource(), &BSTSingletonSDMOpStaticBuffer_ArchiveCacheEvent_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent = &BSTSingletonSDMOpStaticBuffer_ArchiveCacheEvent_QBuffer_cBuffer;
    }
    CellAttachDetachEventSource_RegisterSink(CellWatcher);
}
}   // namespace ns_Main_InitTextureUpdate

// @f4 0x140d69a80  game/misc/TextureManager.cpp:1350
namespace ns_Main_ShutdownTextureUpdate {
// Objects whose first virtual slot releases them with a flags argument.
struct TextureBatchSink
{
    virtual void release(int flags) = 0;
};

extern "C" unsigned char TextureUpdateStage_bBatchSubmitted;
extern "C" volatile unsigned TextureUpdateStage_uiTextureBatchTag;
extern "C" unsigned __int64 TextureUpdateStage_pCurTextureBatch;
extern "C" unsigned TextureUpdateStage_uiTextureBatchTagValue;
extern "C" unsigned TextureUpdateStage_uiUpdateStageS;
extern "C" TextureBatchSink* BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent;
extern "C" unsigned char CellWatcher[];
extern "C" TextureBatchSink* TextureUpdateStage_pTextureBatchForce;

void BSTextureStreamer_ReleaseBatch(unsigned __int64 batch);
void TextureUpdateStage_StartOver();
void ResetAllToggles();
void CellAttachDetachEventSource_UnregisterSink(const void* sink);

// src: PC_PDB_2019 0x140d69a80
void Main_ShutdownTextureUpdate()
{
    if (TextureUpdateStage_bBatchSubmitted == 0 || TextureUpdateStage_uiTextureBatchTag >= TextureUpdateStage_uiTextureBatchTagValue)
    {
        BSTextureStreamer_ReleaseBatch(TextureUpdateStage_pCurTextureBatch);
        TextureUpdateStage_uiTextureBatchTag = 0;
        TextureUpdateStage_uiTextureBatchTagValue = TextureUpdateStage_uiTextureBatchTag;
        TextureUpdateStage_bBatchSubmitted = 0;
    }
    TextureUpdateStage_StartOver();
    ResetAllToggles();
    TextureBatchSink* pending = BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent;
    TextureUpdateStage_uiUpdateStageS = 0;
    if (pending != nullptr)
    {
        pending->release(0);
        BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent = nullptr;
    }
    CellAttachDetachEventSource_UnregisterSink(CellWatcher);
    TextureBatchSink* forced = TextureUpdateStage_pTextureBatchForce;
    if (forced != nullptr)
    {
        forced->release(1);
    }
    TextureUpdateStage_pTextureBatchForce = nullptr;
}
}   // namespace ns_Main_ShutdownTextureUpdate

// @f4 0x140d69b30  game/misc/TextureManager.cpp:1362
namespace ns_Main_ResetTextureUpdate {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Timer;

// The periodic task's state.  src: reasoned name
extern bool TextureUpdateStage_bBatchSubmitted;
extern volatile uint32_t TextureUpdateStage_uiTextureBatchTag;
extern Timer* TextureUpdateStage_pCurTextureBatch;
extern uint32_t TextureUpdateStage_uiTextureBatchTagValue;
extern uint32_t TextureUpdateStage_uiUpdateStageS;

void BSTextureStreamer_ReleaseBatch(Timer* timer);
void TextureUpdateStage_StartOver();
void ResetAllToggles();

// Restarts the periodic task when it is idle or has run out, then runs the update steps.
class Main
{
public:
    static void ResetTextureUpdate();
};

// src: PC_PDB_2019 0x140d69b30
void Main::ResetTextureUpdate()
{
    if (!TextureUpdateStage_bBatchSubmitted || TextureUpdateStage_uiTextureBatchTag >= TextureUpdateStage_uiTextureBatchTagValue) {
        BSTextureStreamer_ReleaseBatch(TextureUpdateStage_pCurTextureBatch);
        TextureUpdateStage_uiTextureBatchTag = 0;
        TextureUpdateStage_uiTextureBatchTagValue = TextureUpdateStage_uiTextureBatchTag;
        TextureUpdateStage_bBatchSubmitted = false;
    }
    TextureUpdateStage_StartOver();
    ResetAllToggles();
    TextureUpdateStage_uiUpdateStageS = 0;
}
}   // namespace ns_Main_ResetTextureUpdate

// @f4 0x140d69ba0  game/misc/TextureManager.cpp:1260
namespace ns_Main_UpdateTextures {
extern uint32_t TextureUpdateInProgress;
extern volatile long TextureUpdateInProgress_uiLockCount;
extern float fUpdateTextureTime_uValue_str;

extern "C" uint32_t (*imp_GetCurrentThreadId)();

void TextureUpdateStage_Update(float afTime);

class Main {
public:
    static void UpdateTextures(float afTime);
};

// src: PC_PDB_2019 0x140d69ba0
void Main::UpdateTextures(float afTime)
{
    uint32_t threadId = imp_GetCurrentThreadId();
    if (TextureUpdateInProgress == threadId) {
        _InterlockedIncrement(&TextureUpdateInProgress_uiLockCount);
    } else {
        long oldCount = 0;
        bool acquired = _InterlockedCompareExchange(&TextureUpdateInProgress_uiLockCount, 1, oldCount) == oldCount;
        if (!acquired)
            return;
        TextureUpdateInProgress = threadId;
        _mm_mfence();
    }

    if (0.0f < afTime) {
    } else {
        afTime = fUpdateTextureTime_uValue_str;
    }
    TextureUpdateStage_Update(afTime);

    long count = TextureUpdateInProgress_uiLockCount;
    long newCount = count - 1;
    if (newCount == 0) {
        TextureUpdateInProgress = newCount;
        _mm_mfence();
        _InterlockedCompareExchange(&TextureUpdateInProgress_uiLockCount, newCount, count);
    } else {
        _InterlockedDecrement(&TextureUpdateInProgress_uiLockCount);
    }
}
}   // namespace ns_Main_UpdateTextures

// @f4 0x140d69c40  game/misc/TextureManager.cpp:1371


namespace BSTextureStreamer
{
struct TextureModifyBatch;
void ReleaseBatch(TextureModifyBatch& aBatch);
bool SubmitBatch(TextureModifyBatch& aBatch);
}

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern unsigned int TextureUpdateInProgress;
extern volatile long TextureUpdateInProgress_uiLockCount;
extern bool bForcedUpdate;
extern bool TextureUpdateStage_bNoUpgradeS;
extern bool bCommitTexturesOnMenuLoad_uValue_str;
extern bool TextureUpdateStage_bBatchSubmitted;
extern volatile unsigned int TextureUpdateStage_uiTextureBatchTag;
extern unsigned int TextureUpdateStage_uiTextureBatchTagValue;
extern BSTextureStreamer::TextureModifyBatch* TextureUpdateStage_pCurTextureBatch;
extern BSTextureStreamer::TextureModifyBatch* TextureUpdateStage_pTextureBatchForce;
extern const float real_47c35000;

void ResetAllToggles();

// src: PC_PDB_2019 0x140d69c40
void Main::ForceUpdateTextures()
{
    unsigned int threadId = GetCurrentThreadId();
    if (TextureUpdateInProgress == threadId)
    {
        _InterlockedIncrement(&TextureUpdateInProgress_uiLockCount);
    }
    else
    {
        bool acquired = _InterlockedCompareExchange(&TextureUpdateInProgress_uiLockCount, 1, 0) == 0;
        if (!acquired)
            return;
        TextureUpdateInProgress = threadId;
        _mm_mfence();
    }
    bForcedUpdate = true;
    TextureUpdateStage::Reset();

    bool wasEnabled = TextureUpdateStage_bNoUpgradeS;
    if (bCommitTexturesOnMenuLoad_uValue_str == false)
        wasEnabled = false;
    TextureUpdateStage_bNoUpgradeS = wasEnabled;

    if (TextureUpdateStage_bBatchSubmitted == false || TextureUpdateStage_uiTextureBatchTag >= TextureUpdateStage_uiTextureBatchTagValue)
    {
        BSTextureStreamer::ReleaseBatch(*TextureUpdateStage_pCurTextureBatch);
        TextureUpdateStage_uiTextureBatchTag = 0;
        unsigned int cleared = TextureUpdateStage_uiTextureBatchTag;
        TextureUpdateStage_uiTextureBatchTagValue = cleared;
        TextureUpdateStage_bBatchSubmitted = false;
    }
    BSTextureStreamer::TextureModifyBatch* saved = TextureUpdateStage_pCurTextureBatch;
    TextureUpdateStage_pCurTextureBatch = TextureUpdateStage_pTextureBatchForce;
    ResetAllToggles();
    Main::UpdateTextures(real_47c35000);
    bool submitted = BSTextureStreamer::SubmitBatch(*TextureUpdateStage_pCurTextureBatch);
    TextureUpdateStage_bBatchSubmitted = TextureUpdateStage_bBatchSubmitted | submitted;
    TextureUpdateStage::WaitBatch();

    long count = TextureUpdateInProgress_uiLockCount;
    long after = count - 1;
    TextureUpdateStage_pCurTextureBatch = saved;
    bForcedUpdate = false;
    if (after == 0)
    {
        TextureUpdateInProgress = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&TextureUpdateInProgress_uiLockCount, 0, count);
    }
    else
        _InterlockedDecrement(&TextureUpdateInProgress_uiLockCount);
}

// @f4 0x140d69d80  game/misc/TextureManager.cpp:1416
namespace ns_Main_ForceDegradeAllTextures {
// src: PC_PDB_2019 0x140d69d80
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

namespace BSGraphics {
class Texture {
public:
    char pad[0x3d];
    unsigned char degradeLevel;
};
class Renderer {
public:
    unsigned int GetTextureMaxDegradeLevel(const Texture* t) const;
    Texture* TextureDegrade(Texture* t, unsigned int level, bool b);
};
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSSpinLock TextureUpdateInProgress;

struct TexNode {
    char pad0[0x18];
    unsigned int flags;
    char pad1c[0x1c];
    BSGraphics::Texture* tex;
    unsigned char level;
};
struct TexNode2 : TexNode {};
struct TexLink {
    char pad0[0x28];
    TexLink* next;
};
extern TexNode* NiTexture_ms_pkHead;

class Main {
public:
    static void ForceDegradeAllTextures();
};

void Main::ForceDegradeAllTextures()
{
    unsigned long tid = GetCurrentThreadId();
    BSSpinLock& lk = TextureUpdateInProgress;
    if (lk.owningThread == tid) {
        _InterlockedIncrement((long*)&lk.lockCount);
    } else {
        bool got = _InterlockedCompareExchange((long*)&lk.lockCount, 1, 0) == 0;
        if (!got) return;
        lk.owningThread = tid;
        _mm_mfence();
    }
    for (TexNode* p = NiTexture_ms_pkHead; p; p = *(TexNode**)((char*)p + 0x28)) {
        unsigned int f = p->flags;
        if (((unsigned char)(f >> 6) & 1) && !((unsigned char)(f >> 4) & 1) && !((unsigned char)(f >> 10) & 1)) {
            BSGraphics::Texture* t = p->tex;
            if (t) {
                unsigned int lvl = BSGraphics_gRenderer.GetTextureMaxDegradeLevel(t);
                if (lvl > 3) lvl = 3;
                if (p->tex->degradeLevel < lvl) {
                    p->level = (unsigned char)lvl;
                    BSGraphics_gRenderer.TextureDegrade(t, lvl, true);
                }
            }
        }
    }
    lk.Unlock();
}
}   // namespace ns_Main_ForceDegradeAllTextures

// @f4 0x140d69ea0  game/misc/TextureManager.cpp:1608
namespace ns_Main_ForceUpgradeTextures {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

class NiAVObject;

namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1, kSkip = 2 };
}

namespace BSTextureStreamer {
class TextureModifyBatch {
public:
    TextureModifyBatch() throw();
    virtual ~TextureModifyBatch() throw();
private:
    uint8_t unk008[0x10];
};
}

class TextureUpdateStage {
public:
    virtual void Update() throw() {}
};

namespace BSShaderProperty {
class ForEachVisitor {
public:
    virtual void Update() throw() {}
};
}

struct QwordPair { __m128i v; QwordPair() : v(_mm_setzero_si128()) {} };

class ProcessObjectsLocal : public TextureUpdateStage, public BSShaderProperty::ForEachVisitor {
public:
    ProcessObjectsLocal() throw()
        : unk030(), uiCount(0), uiFlags(0x01000000), uiPad(0)
    {
    }
    virtual BSVisit::BSVisitControl Run() throw();

    QwordPair unk030;
    uint32_t uiCount;
    uint32_t uiFlags;
    uint32_t uiPad;
    NiAVObject* pRoot;
    BSTextureStreamer::TextureModifyBatch kBatch;
    bool bUndo;
    bool bWait;
};

struct ThreadLock {
    uint32_t owningThread;
    volatile long lockCount;

    void Lock() throw()
    {
        const uint32_t uiThread = GetCurrentThreadId();
        if (owningThread == uiThread) {
            _InterlockedIncrement(&lockCount);
        } else {
            uint32_t uiSpins = 0;
            while (_InterlockedCompareExchange(&lockCount, 1, 0) != 0) {
                if (uiSpins < 10000) {
                    ++uiSpins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
            }
            owningThread = uiThread;
            _mm_mfence();
        }
    }
    void Unlock() throw()
    {
        const long count = lockCount;
        const long remaining = count - 1;
        if (remaining == 0) {
            owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&lockCount, remaining, count);
        } else {
            _InterlockedDecrement(&lockCount);
        }
    }
};

extern ThreadLock TextureUpdateInProgress;

struct Main {
    static void ForceUpgradeTextures(NiAVObject* apRoot, bool aUndo, bool aWait) throw();
};

// src: PC_PDB_2019 0x140d69ea0
void Main::ForceUpgradeTextures(NiAVObject* apRoot, bool aUndo, bool aWait) throw()
{
    TextureUpdateInProgress.Lock();
    ProcessObjectsLocal pol;
    pol.bUndo = aUndo;
    pol.bWait = aWait;
    pol.pRoot = apRoot;
    pol.Run();
    TextureUpdateInProgress.Unlock();
}
}   // namespace ns_Main_ForceUpgradeTextures

// @f4 0x140d6a010  game/misc/TextureManager.cpp:1597
namespace ns_Main_UpgradeTexturesAndCheck {
// addr: 0x140d6a010
// src: reasoned from PC_PDB_2019 0x140d6a010 (Main::UpgradeTexturesAndCheck)

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct SpinLock {
    uint32_t owningThread;
    volatile long lockCount;
};

struct Backoff {
    uint32_t n;
    Backoff() : n(0) {}
    void Wait()
    {
        if (n < 10000) {
            ++n;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class NiAVObject;
struct ProcessObjectsLocal {
    virtual void Slot0();
    virtual void Run();
    uint8_t pad[0x28];
    NiAVObject* pRoot;
};

struct ProcessObjectsCheck {
    static bool Main_UpgradeTexturesAndCheck(ProcessObjectsCheck& arProcess);

    ProcessObjectsLocal* pTarget;
    bool bDone;
};

extern SpinLock TextureUpdateInProgress;

bool ProcessObjectsCheck::Main_UpgradeTexturesAndCheck(ProcessObjectsCheck& arProcess)
{
    if (!arProcess.bDone && arProcess.pTarget && arProcess.pTarget->pRoot) {
        SpinLock& kLock = TextureUpdateInProgress;
        uint32_t tid = GetCurrentThreadId();
        if (kLock.owningThread == tid) {
            _InterlockedIncrement(&kLock.lockCount);
        } else {
            Backoff kBackoff;
            while (_InterlockedCompareExchange(&kLock.lockCount, 1, 0) != 0) {
                kBackoff.Wait();
            }
            kLock.owningThread = tid;
            _mm_mfence();
        }
        arProcess.bDone = true;
        arProcess.pTarget->Run();
        long count = kLock.lockCount;
        long remaining = count - 1;
        if (remaining == 0) {
            kLock.owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&kLock.lockCount, 0, count);
        } else {
            _InterlockedDecrement(&kLock.lockCount);
        }
    }
    return arProcess.bDone;
}
}   // namespace ns_Main_UpgradeTexturesAndCheck

// @f4 0x140d6a1e0  game/misc/TextureManager.cpp:105
namespace ns_TextureManager_lambda_16a078ab_operator_call {
void ResetToggle(void*, void*);

int TextureManager_lambda_16a078ab_operator_call(void* apArg1, void* apChild)
{
    ResetToggle(apChild, apChild);
    return BSContainer::Continue;
}
}   // namespace ns_TextureManager_lambda_16a078ab_operator_call

// @f4 0x140d6a200  game/misc/TextureManager.cpp:108
namespace ns_TextureManager_lambda_16a078ab_helper_func_cdecl {
void ResetToggle();

int TextureManager_lambda_16a078ab_helper_func_cdecl()
{
    ResetToggle();
    return BSContainer::Continue;
}
}   // namespace ns_TextureManager_lambda_16a078ab_helper_func_cdecl

// @f4 0x140d6a230  game/misc/TextureManager.cpp:1243
namespace ns_TextureUpdateStage_Reset {
struct Timer;

// The periodic task's state.  src: reasoned name
extern bool TextureUpdateStage_bBatchSubmitted;
extern volatile uint32_t TextureUpdateStage_uiTextureBatchTag;
extern Timer* TextureUpdateStage_pCurTextureBatch;
extern uint32_t TextureUpdateStage_uiTextureBatchTagValue;
extern uint32_t TextureUpdateStage_uiUpdateStageS;

void BSTextureStreamer_ReleaseBatch(Timer* timer);
void TextureUpdateStage_StartOver();
void ResetAllToggles();

// Restarts the periodic task when it is idle or has run out, then runs the update steps.
void TextureUpdateStage_Reset()
{
    if (!TextureUpdateStage_bBatchSubmitted || TextureUpdateStage_uiTextureBatchTag >= TextureUpdateStage_uiTextureBatchTagValue) {
        BSTextureStreamer_ReleaseBatch(TextureUpdateStage_pCurTextureBatch);
        TextureUpdateStage_uiTextureBatchTag = 0;
        TextureUpdateStage_uiTextureBatchTagValue = TextureUpdateStage_uiTextureBatchTag;
        TextureUpdateStage_bBatchSubmitted = false;
    }
    TextureUpdateStage_StartOver();
    ResetAllToggles();
    TextureUpdateStage_uiUpdateStageS = 0;
}
}   // namespace ns_TextureUpdateStage_Reset

// @f4 0x140d6a400  game/misc/TextureManager.cpp:1226
namespace ns_TextureUpdateStage_WaitBatch {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

namespace BSTextureStreamer {
struct TextureModifyBatch;
void ReleaseBatch(TextureModifyBatch& batch);
}

extern uint8_t TextureUpdateStage_bBatchSubmitted;
extern volatile uint32_t TextureUpdateStage_uiTextureBatchTag;
extern uint32_t TextureUpdateStage_uiTextureBatchTagValue;
extern BSTextureStreamer::TextureModifyBatch* TextureUpdateStage_pCurTextureBatch;

void TextureUpdateStage_WaitBatch()
{
    uint32_t spins = 0;
    bool done = false;
    while (!done) {
        if (!TextureUpdateStage_bBatchSubmitted || TextureUpdateStage_uiTextureBatchTag >= TextureUpdateStage_uiTextureBatchTagValue) {
            done = true;
            continue;
        }
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    BSTextureStreamer::ReleaseBatch(*TextureUpdateStage_pCurTextureBatch);
    TextureUpdateStage_uiTextureBatchTagValue = TextureUpdateStage_uiTextureBatchTag = 0;
    TextureUpdateStage_bBatchSubmitted = 0;
}
}   // namespace ns_TextureUpdateStage_WaitBatch

// @f4 0x140d6a4b0  game/misc/TextureManager.cpp:368
namespace ns_ResetAllToggles {
extern "C" void ResetToggle(void* obj);
extern "C" int BSPortalGraph_GetAlwaysRenderArrayCount(void* obj);
extern "C" void* BSPortalGraph_GetAlwaysRenderAt(void* obj, uint32_t index);

extern "C" void* Main_pObjectLOD;
extern "C" void* Main_pLandLOD;
extern "C" void* BSShaderManager_St;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSGrassManager;
extern "C" uint8_t TextureUpdateStage_bRoundToggleS;

struct Cls {
    uint8_t unk00[0x128];
    void** unk128;
    uint8_t unk130[2];
    uint16_t unk132;
    uint8_t unk134[0x104];
    void* unk238;
};

struct Cls_b {
    uint8_t unk00[0x60];
    Cls* unk60;
};

extern "C" void ResetAllToggles()
{
    ResetToggle(Main_pObjectLOD);
    ResetToggle(Main_pLandLOD);

    Cls* rdi = static_cast<Cls*>(BSShaderManager_St);
    uint32_t ebx = 0;
    if (rdi != nullptr) {
        if (rdi->unk132 > 8) {
            ResetToggle(rdi->unk128[8]);
        }
        if (rdi->unk132 > 9) {
            ResetToggle(rdi->unk128[9]);
        }
        void* rsi = rdi->unk238;
        if (rsi != nullptr) {
            uint32_t edi = ebx;
            if (BSPortalGraph_GetAlwaysRenderArrayCount(rsi) != 0) {
                do {
                    void* item = BSPortalGraph_GetAlwaysRenderAt(rsi, edi);
                    ResetToggle(item);
                    ++edi;
                } while (edi < static_cast<uint32_t>(BSPortalGraph_GetAlwaysRenderArrayCount(rsi)));
            }
        }
    }

    Cls_b* rax = static_cast<Cls_b*>(BSTSingletonSDMBase_pinstanceS_BGSGrassManager);
    Cls* rdi2 = rax->unk60;
    if (static_cast<uint16_t>(ebx) < rdi2->unk132) {
        uint32_t count;
        do {
            ResetToggle(rdi2->unk128[ebx]);
            count = rdi2->unk132;
            ++ebx;
        } while (ebx < count);
    }

    TextureUpdateStage_bRoundToggleS = 1;
}
}   // namespace ns_ResetAllToggles

// @f4 0x140d6a630  game/misc/TextureManager.cpp:705
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TextureManager_lambda_5c1e66f3_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140d6a650  game/misc/TextureManager.cpp:705
namespace ns_TextureManager_lambda_5c1e66f3_operator_call {
int ProcessObjects_UpdateRec(void* object);

struct Context
{
    uint32_t* unknown000;
    void* unknown008;
};

bool TextureManager_lambda_5c1e66f3_operator_call(Context* context)
{
    int result = ProcessObjects_UpdateRec(context->unknown008);
    *context->unknown000 = result;
    return *context->unknown000 == 0;
}
}   // namespace ns_TextureManager_lambda_5c1e66f3_operator_call

// @f4 0x140d6a6a0  game/misc/TextureManager.cpp:720
namespace ns_TextureManager_lambda_2968b4ad_operator_call {
int ProcessObjects_UpdateRec(void* object);

struct Context
{
    uint32_t* unknown000;
    void* unknown008;
};

bool TextureManager_lambda_2968b4ad_operator_call(Context* context)
{
    int result = ProcessObjects_UpdateRec(context->unknown008);
    *context->unknown000 = result;
    return *context->unknown000 == 0;
}
}   // namespace ns_TextureManager_lambda_2968b4ad_operator_call

// @f4 0x140d6a6f0  game/misc/TextureManager.cpp:1062
namespace ns_ProcessObjectsDecals_Run_DoDecal_operator_call {
// addr: 0x140d6a6f0
// src: reasoned from the shipped code, names from PC_PDB_2019
// src: PC_PDB_2019 0x140d6a6f0
// `ProcessObjectsDecals::Run'::`2'::DoDecal::operator() (Game/Misc/TextureManager.cpp): sets the degrade level for
// the decal's position, then hands each of its (up to 10) textures to the texture processor until it says stop.

class NiPoint3;
class BSTempEffect;

// src: PC_PDB_2019 (NiRefObject, only what this function uses)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: Gamebryo NiPointer
template <class T>
class LocalNiPointer
{
public:
    LocalNiPointer() : m_pObject(0) {}
    ~LocalNiPointer() throw()
    {
        T* pObject = m_pObject;
        if (pObject) {
            long newCount = _InterlockedDecrement(&pObject->m_uiRefCount);
            if (newCount == 0)
                pObject->DeleteThis();
        }
    }

    T* get() const { return m_pObject; }

    T* m_pObject;
};

namespace BSResource
{
    // src: PC_PDB_2019 (RHandleType<Entry<NiPointer<NiTexture>, ...>, EntryDB<BSTextureDB::DBTraits>>, opaque here)
    struct TextureHandle
    {
        void* pEntry;
    };
}

// BSTextureDB::GetTextureFromHandle(NiPointer<NiTexture>&, RHandleType<...>&)
void BSTextureDB_GetTextureFromHandle(LocalNiPointer<NiRefObject>& arTexture, BSResource::TextureHandle& arHandle) throw();

namespace BSDeferredDecal
{
    // src: PC_PDB_2019 (BSDFDecal, only what this function uses)
    class LocalBSDFDecal
    {
    public:
        char pad000[0x10];
        BSResource::TextureHandle hTextures[10];  // 010
        char pad060[0x40];
        NiPoint3* pPositionDummy;                  // never used; position starts at 0xa0
    };
}

// src: PC_PDB_2019
class LocalBGSDecalManager
{
public:
    BSDeferredDecal::LocalBSDFDecal* BGSDecalManager_GetDecal(BSTempEffect* apEffect) const throw();  // GetDecal
};

extern LocalBGSDecalManager* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;  // BGSDecalManager::pinstanceS

// src: PC_PDB_2019
unsigned int GetDesiredDegradeLevel(const NiPoint3& arPosition, float afDistance) throw();

// The texture processor the decal textures are handed to (vtable slot 1 takes one texture).
class ProcessObjects
{
public:
    virtual ~ProcessObjects();
    virtual int Process(NiRefObject* apTexture) throw();
};

// src: PC_PDB_2019 (ProcessObjectsDecals, only what this function uses)
struct LocalProcessObjectsDecals
{
    char pad00[0x8];
    ProcessObjects kProcessor;   // 08
    char pad10[0x10];
    unsigned int uiDegradeLevel;   // 20
};

// src: PC_PDB_2019 (`ProcessObjectsDecals::Run'::`2'::DoDecal, the local functor)
struct LocalDoDecal
{
    int ProcessObjectsDecals_Run_DoDecal_operator_call(BSTempEffect* apDecal) throw();

    LocalProcessObjectsDecals* pProcess;  // 00
    int iResult;                     // 08
};

int LocalDoDecal::ProcessObjectsDecals_Run_DoDecal_operator_call(BSTempEffect* apDecal) throw()
{
    BSDeferredDecal::LocalBSDFDecal* pDecal = BSTSingletonSDMBase_pinstanceS_BGSDecalManager->BGSDecalManager_GetDecal(apDecal);
    pProcess->uiDegradeLevel = GetDesiredDegradeLevel(*(const NiPoint3*)((char*)pDecal + 0xa0), 0.0f);
    for (unsigned int i = 0; i < 10; ++i) {
        if (iResult != 1)
            break;
        LocalNiPointer<NiRefObject> sptex;
        BSTextureDB_GetTextureFromHandle(sptex, pDecal->hTextures[i]);
        iResult = pProcess->kProcessor.Process(sptex.get());
    }
    return iResult;
}
}   // namespace ns_ProcessObjectsDecals_Run_DoDecal_operator_call

// @f4 0x140d6a7a0  game/misc/TextureManager.cpp:1509
namespace ns_TextureManager_lambda_a5847fce_operator_call {
struct Target;
void ProcessObjectsLocal_UpdateRec(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TextureManager_lambda_a5847fce_operator_call(Target** slot)
{
    ProcessObjectsLocal_UpdateRec(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TextureManager_lambda_a5847fce_operator_call

// @f4 0x140d6a7d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TextureManager_lambda_3a5b564d_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool TextureManager_lambda_3a5b564d_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TextureManager_lambda_3a5b564d_operator_call

// @f4 0x140d6a850  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TextureManager_lambda_68269666_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool TextureManager_lambda_68269666_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TextureManager_lambda_68269666_operator_call

// @f4 0x140d6a8e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TextureManager_lambda_a0ba410c_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TextureManager_lambda_a0ba410c_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TextureManager_lambda_a0ba410c_operator_call

// @f4 0x140d6a900  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TextureManager_lambda_a0ba410c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool TextureManager_lambda_a0ba410c_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_TextureManager_lambda_a0ba410c_helper_func_cdecl

// @f4 0x140d6a950  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TextureManager_lambda_ee346209_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool TextureManager_lambda_ee346209_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_TextureManager_lambda_ee346209_operator_call

// @f4 0x140d6a9a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TextureManager_lambda_ee346209_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TextureManager_lambda_ee346209_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TextureManager_lambda_ee346209_helper_func_cdecl

// @f4 0x140d6aa70  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSResource_CacheEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x140d6aac0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSResource_CacheEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSResource_CacheEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSResource_CacheEvent

// @f4 0x140d6ab10  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_ProcessObjectsDecals {
struct Item;
struct Context;

uint32_t ProcessObjectsDecals_Run_DoDecal_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_ProcessObjectsDecals(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = ProcessObjectsDecals_Run_DoDecal_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_ProcessObjectsDecals

// @f4 0x140d6ab80  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_2968b4ad {
extern "C" int32_t ProcessObjects_UpdateRec(void* self, void* param);

struct NiNode {
    uint8_t unk00[0x128];
    void** m_kChildren_m_pBase;
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;
};

extern "C" uint32_t NiNode_ForEachChild_lambda_2968b4ad(NiNode* self, void** aFunctor)
{
    uint32_t result = 1;
    uint32_t i = 0;
    while (i < self->m_kChildren_m_usSize) {
        void* ptr = self->m_kChildren_m_pBase[i];
        if (ptr != nullptr) {
            int32_t val = ProcessObjects_UpdateRec(aFunctor[1], ptr);
            *(int32_t*)aFunctor[0] = val;
            result = (*(int32_t*)aFunctor[0] == 0) ? 1 : 0;
        }
        ++i;
        if (result == 1) {
            continue;
        }
        break;
    }
    return result;
}
}   // namespace ns_NiNode_ForEachChild_lambda_2968b4ad

// @f4 0x140d6ac00  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_16a078ab {
struct Item;

struct NiNode
{
    char pad00[0x128];
    Item** m_kChildren_m_pBase;     // 0x128
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;             // 0x132

    int NiNode_ForEachChild_lambda_16a078ab();
};

void ResetToggle(Item* item);

int NiNode::NiNode_ForEachChild_lambda_16a078ab()
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= m_kChildren_m_usSize)
            done = true;
        else
        {
            if (m_kChildren_m_pBase[i])
                ResetToggle(m_kChildren_m_pBase[i]);
            ++i;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_NiNode_ForEachChild_lambda_16a078ab

// @f4 0x140d6ac50  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_5c1e66f3 {
extern "C" int32_t ProcessObjects_UpdateRec(void* self, void* param);

struct NiNode {
    uint8_t unk00[0x128];
    void** m_kChildren_m_pBase;
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;
};

extern "C" uint32_t NiNode_ForEachChild_lambda_5c1e66f3(NiNode* self, void** aFunctor)
{
    uint32_t result = 1;
    uint32_t i = 0;
    while (i < self->m_kChildren_m_usSize) {
        void* ptr = self->m_kChildren_m_pBase[i];
        if (ptr != nullptr) {
            int32_t val = ProcessObjects_UpdateRec(aFunctor[1], ptr);
            *(int32_t*)aFunctor[0] = val;
            result = (*(int32_t*)aFunctor[0] == 0) ? 1 : 0;
        }
        ++i;
        if (result == 1) {
            continue;
        }
        break;
    }
    return result;
}
}   // namespace ns_NiNode_ForEachChild_lambda_5c1e66f3

// @f4 0x140d6acd0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_a5847fce {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// An object in the scene graph.  src: RTTI

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// An array of scene-graph pointers.  src: modding community (Buffout 4 PDB, name); layout src: modding community
// (CommonLibF4 NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;
    uint16_t growBy;
};

// A scene-graph node with children.  src: RTTI; layout src: reasoned (children at +0x120)
class NiNode {
public:
    // NiNode::ForEachChild<_lambda_a5847fce980cbd43a2fe2943bdd945a1_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult NiNode_ForEachChild_lambda_a5847fce(F& functor);

    uint8_t pad00[0x120];
    NiTObjectArray<NiPointer<NiAVObject> > children;
};

// src: modding community (Buffout 4 PDB, name)
class ProcessObjectsLocal {
public:
    // ProcessObjectsLocal::UpdateRec  // src: modding community (Buffout 4 PDB)
    void ProcessObjectsLocal_UpdateRec(NiAVObject* object);
};

// _lambda_a5847fce980cbd43a2fe2943bdd945a1_: updates each child (its type has no name in C++).
struct UpdateChildA5847fce {
    BSContainer::ForEachResult operator()(NiAVObject* child)
    {
        self->ProcessObjectsLocal_UpdateRec(child);
        return BSContainer::kContinue;
    }

    ProcessObjectsLocal* self;
};

// Calls the lambda on each child until it says to stop.
template <>
BSContainer::ForEachResult NiNode::NiNode_ForEachChild_lambda_a5847fce<UpdateChildA5847fce>(UpdateChildA5847fce& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; result == BSContainer::kContinue && i < children.freeIndex; ++i) {
        NiAVObject* child = children.data[i].get();
        if (child) {
            result = functor(child);
        }
    }
    return result;
}
}   // namespace ns_NiNode_ForEachChild_lambda_a5847fce

// @f4 0x140d6ad50  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSResource_CacheEvent_ArrayEqualFunctor {
struct BSTEventSinkBSResource_CacheEvent;  // BSTEventSink<BSResource::CacheEvent>

// BSTArray<BSTEventSink<BSResource::CacheEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_CacheEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSResource::CacheEvent>*, BSTEventSink<BSResource::CacheEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSResource_CacheEventEqualFunctor {
    bool operator()(const BSTEventSinkBSResource_CacheEvent* a, const BSTEventSinkBSResource_CacheEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSResource_CacheEventPtrArray& arArray, BSTEventSinkBSResource_CacheEvent*& arValue, BSTEventSinkBSResource_CacheEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSResource_CacheEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSResource_CacheEvent_ArrayEqualFunctor

// @f4 0x140d6adb0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSResource_CacheEvent {
struct BSTEventSinkBSResource_CacheEvent;  // BSTEventSink<BSResource::CacheEvent>

// BSTArray<BSTEventSink<BSResource::CacheEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_CacheEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSResource_CacheEventPtrArray& arArray, BSTEventSinkBSResource_CacheEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSResource_CacheEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSResource_CacheEvent

// @f4 0x140d6ae90  game/misc/TextureManager.cpp:1280
namespace ns_ArchiveCacheEvent_ctor {
extern "C" void* BSTEventSink_BSResource_CacheEvent_vftable;
extern "C" void* ArchiveCacheEvent_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent;
extern "C" void* BSResource_QCacheEventSource();
extern "C" void BSTEventSource_BSResource_CacheEvent_RegisterSink(void* a, void* b);

struct ArchiveCacheEvent {
    void* vtable;
    uint64_t unk08;
};

extern "C" ArchiveCacheEvent* ArchiveCacheEvent_ctor(ArchiveCacheEvent* self)
{
    self->vtable = &BSTEventSink_BSResource_CacheEvent_vftable;
    void* p = reinterpret_cast<uint8_t*>(self) + 8;
    if (p != nullptr) {
        BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent = reinterpret_cast<uint8_t*>(p) - 8;
    } else {
        BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent = nullptr;
    }
    self->vtable = &ArchiveCacheEvent_vftable;
    void* r = BSResource_QCacheEventSource();
    BSTEventSource_BSResource_CacheEvent_RegisterSink(r, self);
    return self;
}
}   // namespace ns_ArchiveCacheEvent_ctor

// @f4 0x140d6b0d0  game/misc/TextureManager.cpp:1451
namespace ns_ProcessObjectsLocal_ctor {
void BSTextureStreamer_TextureModifyBatch_ctor(char*);
extern char ProcessObjectsLocal_vftable_TextureUpdateStage[];
extern char ProcessObjectsLocal_vftable_BSShaderProperty[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* ProcessObjectsLocal_ctor(char* self, char* apRoot, bool aUndo, bool aWait)
{
    *reinterpret_cast<char**>((self + 0x24)) = reinterpret_cast<char*>(0x1000000);
    *reinterpret_cast<char**>((self + 0x10)) = 0;
    *reinterpret_cast<char**>((self + 0x18)) = 0;
    *reinterpret_cast<uint32_t*>((self + 0x20)) = 0;
    *reinterpret_cast<char**>(((self + 0x38) - 0x38)) = ProcessObjectsLocal_vftable_TextureUpdateStage;
    *reinterpret_cast<char**>(((self + 0x38) - 0x30)) = ProcessObjectsLocal_vftable_BSShaderProperty;
    BSTextureStreamer_TextureModifyBatch_ctor((self + 0x38));
    *((self + 0x50)) = aUndo;
    *((self + 0x51)) = aWait;
    *reinterpret_cast<char**>((self + 0x30)) = apRoot;
    return self;
}
}   // namespace ns_ProcessObjectsLocal_ctor

// @f4 0x140d6b1c0  game/misc/TextureManager.cpp:1281
namespace ns_ArchiveCacheEvent_dtor {
struct ArchiveCacheEvent;

struct ArchiveCacheEvent
{
	void** pVtable;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent;
extern void* ArchiveCacheEvent_vftable[];
extern void* BSTEventSink_BSResource_CacheEvent_vftable[];
unsigned __int64 BSResource_QCacheEventSource();
void BSTEventSource_BSResource_CacheEvent_UnregisterSink(unsigned __int64, ArchiveCacheEvent*);

void ArchiveCacheEvent_dtor(ArchiveCacheEvent* apThis)
{
	apThis->pVtable = ArchiveCacheEvent_vftable;
	unsigned __int64 cacheEventSource = BSResource_QCacheEventSource();
	BSTEventSource_BSResource_CacheEvent_UnregisterSink(cacheEventSource, apThis);
	BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent = 0;
	apThis->pVtable = BSTEventSink_BSResource_CacheEvent_vftable;
}
}   // namespace ns_ArchiveCacheEvent_dtor

// @f4 0x140d6b340
namespace ns_ProcessObjectsLocal_dtor {
void BSTextureStreamer_TextureModifyBatch_dtor(char*);
extern char BSShaderProperty_ForEachVisitor_vftable[];
extern char ProcessObjects_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ProcessObjectsLocal_dtor(char* self)
{
    BSTextureStreamer_TextureModifyBatch_dtor((self + 0x38));
    *reinterpret_cast<char**>(self) = ProcessObjects_vftable;
    *reinterpret_cast<char**>((self + 0x8)) = BSShaderProperty_ForEachVisitor_vftable;
}
}   // namespace ns_ProcessObjectsLocal_dtor

// @f4 0x140d6b3a0  game/misc/TextureManager.cpp:526
namespace ns_ProcessObjects_operator_call {
class NiTexture;

namespace BSGraphics
{
    // src: PC_PDB_2019 renderer declarations. The current degrade level is inferred from its use.
    class Texture
    {
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned int : 32;
        unsigned char : 8;

    public:
        unsigned char degradeLevel;
    };

    class Renderer
    {
    public:
        void GetTextureDimensions(Texture* texture, unsigned int& width, unsigned int& height);
        unsigned int GetTextureMaxDegradeLevel(const Texture* texture) const;
    };

    extern Renderer gRenderer;
}

namespace BSResource
{
    class Stream;
}

template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class RefCount> class BSTSmartPointer;

template<>
class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
{
    BSResource::Stream* pObject;
};

// src: RTTI and PC_PDB_2019 NiTexture layout
class NiTexture : public NiObject
{
public:
    BSFixedString m_kName;
    unsigned int uiFlags;
    NiTexture* m_pkPrev;
    NiTexture* m_pkNext;
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    BSGraphics::Texture* pRendererTexture;
    unsigned char DesiredDegradeLevel;
    unsigned char SavedDegradeLevel;
    bool m_bIsDDX : 1;
    bool m_bIsSRGB : 1;
};


class BSShaderProperty
{
public:
    class ForEachVisitor
    {
    public:
        virtual ~ForEachVisitor();
        virtual int operator()(NiTexture* apTexture);
    };
};

class ProcessObjects : public TextureUpdateStage, public BSShaderProperty::ForEachVisitor
{
public:
    virtual int operator()(NiTexture* apTexture);

    NiAVObject* pPlayer3d;
    NiAVObject* pPlayer3d1stPerson;
    unsigned int uiWantState;
    bool bDegradeAll;
    bool bForceUpgrade;
    bool bNoUpgrade;
    bool bCalculateWantState;
    unsigned int AdditionalDegrade;
};

namespace BSTextureStreamer
{
    // src: PC_PDB_2019 batch function declarations
    struct TextureModifyBatch;
    bool TryAddToBatch(TextureModifyBatch& batch, NiTexture* texture, volatile unsigned int* limit,
                       unsigned int& count, unsigned int degradeLevel);
    bool SubmitBatch(TextureModifyBatch& batch);
}

extern bool bForcedUpdate; // src: PC_PDB_2019 bForcedUpdate
extern bool bForceUpdateDiffuseOnly_uValue_str;
extern bool TextureUpdateStage_bBatchSubmitted;
extern bool TextureUpdateStage_bRoundToggleS;
extern volatile unsigned int TextureUpdateStage_uiTextureBatchTag;
extern BSTextureStreamer::TextureModifyBatch* TextureUpdateStage_pCurTextureBatch;
extern unsigned int TextureUpdateStage_uiTextureBatchTagValue;

// src: reasoned names from the texture flags' use
enum TextureFlags
{
    kInModifyBatch = 1 << 4,
    kUpdatePass = 1 << 5,
    kAllowAdditionalDegrade = 1 << 6,
    kForcedUpgrade = 1 << 7
};

// src: PC_PDB_2019 0x140d6b3a0
int ProcessObjects::operator()(NiTexture* apTexture)
{
    int result = 1;
    if (!apTexture)
        return result;

    if (BSGraphics::Texture* rendererTexture = apTexture->pRendererTexture)
    {
        const bool allowAdditionalDegrade = (apTexture->uiFlags & kAllowAdditionalDegrade) != 0;
        if (allowAdditionalDegrade || rendererTexture->degradeLevel > 0)
        {
            const unsigned int currentDegradeLevel = rendererTexture->degradeLevel;
            unsigned int wantedDegradeLevel = uiWantState;
            if (allowAdditionalDegrade)
            {
                const unsigned int additionalDegrade = AdditionalDegrade;
                if (additionalDegrade < 100)
                {
                    unsigned int h, w;
                    BSGraphics::gRenderer.GetTextureDimensions(rendererTexture, w, h);
                    wantedDegradeLevel += additionalDegrade;
                }
            }

            bool useMaxDegradeLevel = false;
            if (bForcedUpdate && bForceUpdateDiffuseOnly_uValue_str)
            {
                const unsigned int nameLength = apTexture->m_kName.QLength();
                if (nameLength > 6)
                {
                    const char* name = apTexture->m_kName.QString();
                    const char suffixSeparator = name[static_cast<size_t>(nameLength) - 6];
                    // Q14: Express the single permitted separator as a character range.
                    if (suffixSeparator >= '_' && static_cast<unsigned char>(suffixSeparator) == '_')
                    {
                        const char suffix = name[static_cast<size_t>(nameLength) - 5];
                        useMaxDegradeLevel = suffix == 'N' || suffix == 'S' || suffix == 'n' || suffix == 's';
                    }
                }
            }

            unsigned int degradeLevel;
            if (useMaxDegradeLevel)
            {
                degradeLevel = BSGraphics::gRenderer.GetTextureMaxDegradeLevel(rendererTexture);
            }
            else
            {
                degradeLevel = BSGraphics::gRenderer.GetTextureMaxDegradeLevel(rendererTexture);
                if (wantedDegradeLevel < degradeLevel)
                    degradeLevel = wantedDegradeLevel;
            }

            const unsigned int flags = apTexture->uiFlags;
            const bool updatePass = (flags >> 5) & 1;
            if (updatePass == TextureUpdateStage_bRoundToggleS)
            {
                const unsigned int previousDegradeLevel = apTexture->DesiredDegradeLevel;
                if (previousDegradeLevel < degradeLevel)
                    degradeLevel = previousDegradeLevel;
            }

            const bool inModifyBatch = (flags >> 4) & 1;
            if (!inModifyBatch &&
                ((!bNoUpgrade && currentDegradeLevel > degradeLevel) || rendererTexture->degradeLevel < degradeLevel))
            {
                if (BSTextureStreamer::TryAddToBatch(*TextureUpdateStage_pCurTextureBatch, apTexture, &TextureUpdateStage_uiTextureBatchTag, TextureUpdateStage_uiTextureBatchTagValue, degradeLevel))
                {
                    apTexture->uiFlags |= kInModifyBatch;
                    apTexture->DesiredDegradeLevel = static_cast<unsigned char>(degradeLevel);
                    if (bForceUpgrade)
                        apTexture->uiFlags |= kForcedUpgrade;
                }
                else
                {
                    TextureUpdateStage_bBatchSubmitted |= BSTextureStreamer::SubmitBatch(*TextureUpdateStage_pCurTextureBatch);
                    result = 0;
                }
            }
            else
            {
                // Q14: Evaluate the batch flag again on the path where no texture was added.
                const bool alreadyQueued = (flags >> 4) & 1;
                if (alreadyQueued && apTexture->DesiredDegradeLevel > degradeLevel)
                    apTexture->DesiredDegradeLevel = static_cast<unsigned char>(degradeLevel);
            }

            if (TextureUpdateStage_bRoundToggleS)
                apTexture->uiFlags |= kUpdatePass;
            else
                apTexture->uiFlags &= ~kUpdatePass;
        }
    }
    return result;
}
}   // namespace ns_ProcessObjects_operator_call

// @f4 0x140d6b590  game/misc/TextureManager.cpp:1456
namespace ns_ProcessObjectsLocal_operator_call {
// addr: 0x140d6b590
// src: PC_PDB_2019 0x140d6b590
// ProcessObjectsLocal call operator, texture manager


class LocalNiObject { public: virtual ~LocalNiObject(); unsigned long long refCount; };
namespace BSGraphics { struct Texture { char pad[0x3d]; unsigned char ready; }; }

// src: reasoned, layout from public symbols
class NiTexture : public LocalNiObject {
public:
    bool GetFlag(int n) const { return ((uiFlags >> n) & 1) != 0; }
    void SetFlag(int n, bool b) { if (b) uiFlags |= (1u << n); else uiFlags &= ~(1u << n); }
    void* m_kName;
    unsigned int uiFlags;
    NiTexture* m_pkPrev;
    NiTexture* m_pkNext;
    void* spStream;
    BSGraphics::Texture* pRendererTexture;
    unsigned char DesiredDegradeLevel;
    unsigned char SavedDegradeLevel;
};

struct TextureModifyBatch { char pad[24]; };
bool BSTextureStreamer_TryAddToBatch(TextureModifyBatch& b, NiTexture* t, unsigned int* a, unsigned int& c, unsigned int d);
bool BSTextureStreamer_SubmitBatch(TextureModifyBatch& b);
void BSTextureStreamer_BeginBatch(TextureModifyBatch& b);

extern unsigned int LocalTag;
extern unsigned int LocalTagValue;

class ProcessObjects { public: virtual ~ProcessObjects(); virtual int operator()(NiTexture* t); char pad[32]; };

// src: PC_PDB_2019 0x140d6b590
class ProcessObjectsLocal : public ProcessObjects {
public:
    NiAVObject* pRoot;
    TextureModifyBatch Batch;
    bool Undo;
    bool Wait;
    virtual int ProcessObjectsLocal_operator_call(NiTexture* apTexture);
};

int ProcessObjectsLocal::ProcessObjectsLocal_operator_call(NiTexture* apTexture) {
    if (apTexture) {
        if (Undo) {
            apTexture->SetFlag(6, apTexture->GetFlag(11));
        }
        if (apTexture->GetFlag(6) || apTexture->pRendererTexture->ready > 0) {
            unsigned int level = Undo ? apTexture->SavedDegradeLevel : 0;
            if (!apTexture->GetFlag(4)) {
                if (BSTextureStreamer_TryAddToBatch(Batch, apTexture, &LocalTag, LocalTagValue, level)) {
                    if (!Undo) {
                        apTexture->SavedDegradeLevel = apTexture->DesiredDegradeLevel;
                        apTexture->SetFlag(11, apTexture->GetFlag(6));
                        apTexture->SetFlag(6, false);
                    }
                    apTexture->SetFlag(4, true);
                    apTexture->DesiredDegradeLevel = (unsigned char)level;
                } else {
                    BSTextureStreamer_SubmitBatch(Batch);
                    BSTextureStreamer_BeginBatch(Batch);
                }
            }
        }
    }
    return 1;
}
}   // namespace ns_ProcessObjectsLocal_operator_call

// @f4 0x140d6b710
namespace ns_BSTEventSink_BSResource_CacheEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSResource {
    class CacheEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VCacheEvent@BSResource@@@@)
template <>
class BSTEventSink<BSResource::CacheEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSResource::CacheEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSResource::CacheEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BSResource::CacheEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_BSResource_CacheEvent_scalar_deleting_dtor

// @f4 0x140d6b760
namespace ns_ArchiveCacheEvent_scalar_deleting_dtor {
struct ArchiveCacheEvent;

struct ArchiveCacheEvent
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTEventSink_BSResource_CacheEvent_vftable[];
extern unsigned char ArchiveCacheEvent_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent;
void* BSTEventSource_BSResource_CacheEvent_UnregisterSink(void*, void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSResource_QCacheEventSource(ArchiveCacheEvent*, int);

void* ArchiveCacheEvent_scalar_deleting_dtor(ArchiveCacheEvent* apArg1, int apArg2)
{
    apArg1->m0 = ArchiveCacheEvent_vftable;
    void* result = BSResource_QCacheEventSource(apArg1, apArg2);
    BSTEventSource_BSResource_CacheEvent_UnregisterSink(result, apArg1);
    BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent = 0;
    apArg1->m0 = BSTEventSink_BSResource_CacheEvent_vftable;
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
}   // namespace ns_ArchiveCacheEvent_scalar_deleting_dtor

// @f4 0x140d6b7e0
namespace ns_CellDetachWatcher_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct CellAttachDetachEvent;

// src: RTTI (BSTEventSink<CellAttachDetachEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* CellDetachWatcher_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<CellAttachDetachEvent>::CellDetachWatcher_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_CellDetachWatcher_scalar_deleting_dtor

// @f4 0x140d6b830
namespace ns_BSShaderProperty_ForEachVisitor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVForEachVisitor@BSShaderProperty@@)
class BSShaderProperty {
public:
    class ForEachVisitor {
    public:
        virtual ~ForEachVisitor() {}
    };
};

// src: RTTI (slot 0 of BSShaderProperty::ForEachVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSShaderProperty::ForEachVisitor* object, unsigned int flags)
{
    object->BSShaderProperty::ForEachVisitor::~ForEachVisitor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSShaderProperty_ForEachVisitor_scalar_deleting_dtor

// @f4 0x140d6b880
namespace ns_ProcessObjects1_scalar_deleting_dtor {
// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const ProcessObjects_vftable[];
extern const void* const BSShaderProperty_ForEachVisitor_vftable[];

// MemoryManager pool, its init state, lazy init and Deallocate
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor(ProcessObjects* object, uint32_t flags)
{
    object->vtable = ProcessObjects_vftable;
    object->visitorVtable = BSShaderProperty_ForEachVisitor_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ProcessObjects1_scalar_deleting_dtor

// @f4 0x140d6b8e0
namespace ns_ProcessObjects2_scalar_deleting_dtor {
// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const ProcessObjects_vftable[];
extern const void* const BSShaderProperty_ForEachVisitor_vftable[];

// MemoryManager pool, its init state, lazy init and Deallocate
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor(ProcessObjects* object, uint32_t flags)
{
    object->vtable = ProcessObjects_vftable;
    object->visitorVtable = BSShaderProperty_ForEachVisitor_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ProcessObjects2_scalar_deleting_dtor

// @f4 0x140d6b940
namespace ns_ProcessObjects3_scalar_deleting_dtor {
// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const ProcessObjects_vftable[];
extern const void* const BSShaderProperty_ForEachVisitor_vftable[];

// MemoryManager pool, its init state, lazy init and Deallocate
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor(ProcessObjects* object, uint32_t flags)
{
    object->vtable = ProcessObjects_vftable;
    object->visitorVtable = BSShaderProperty_ForEachVisitor_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ProcessObjects3_scalar_deleting_dtor

// @f4 0x140d6b9a0
namespace ns_ProcessObjects4_scalar_deleting_dtor {
// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const ProcessObjects_vftable[];
extern const void* const BSShaderProperty_ForEachVisitor_vftable[];

// MemoryManager pool, its init state, lazy init and Deallocate
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor(ProcessObjects* object, uint32_t flags)
{
    object->vtable = ProcessObjects_vftable;
    object->visitorVtable = BSShaderProperty_ForEachVisitor_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ProcessObjects4_scalar_deleting_dtor

// @f4 0x140d6ba00
namespace ns_ProcessObjects_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

extern char BSShaderProperty_ForEachVisitor_vftable[];
extern char ProcessObjects_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* ProcessObjects_scalar_deleting_dtor(char* arg0, uint8_t arg1)
{
    *reinterpret_cast<char**>(arg0) = ProcessObjects_vftable;
    *reinterpret_cast<char**>((arg0 + 0x8)) = BSShaderProperty_ForEachVisitor_vftable;
    if ((arg1 & 1) != 0) {
        int value1 = MemoryManager_Instance_uiinitFence;
        if (value1 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(arg0, false);
    }
    return arg0;
}
}   // namespace ns_ProcessObjects_scalar_deleting_dtor

// @f4 0x140d6ba60
namespace ns_ProcessObjectsDecals_scalar_deleting_dtor {
// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const ProcessObjects_vftable[];
extern const void* const BSShaderProperty_ForEachVisitor_vftable[];

// MemoryManager pool, its init state, lazy init and Deallocate
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor(ProcessObjects* object, uint32_t flags)
{
    object->vtable = ProcessObjects_vftable;
    object->visitorVtable = BSShaderProperty_ForEachVisitor_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ProcessObjectsDecals_scalar_deleting_dtor

// @f4 0x140d6bac0
namespace ns_ProcessObjectsDetached_scalar_deleting_dtor {
// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const ProcessObjects_vftable[];
extern const void* const BSShaderProperty_ForEachVisitor_vftable[];

// MemoryManager pool, its init state, lazy init and Deallocate
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor(ProcessObjects* object, uint32_t flags)
{
    object->vtable = ProcessObjects_vftable;
    object->visitorVtable = BSShaderProperty_ForEachVisitor_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ProcessObjectsDetached_scalar_deleting_dtor

// @f4 0x140d6bb20
namespace ns_ProcessObjectsGrass_scalar_deleting_dtor {
// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const ProcessObjects_vftable[];
extern const void* const BSShaderProperty_ForEachVisitor_vftable[];

// MemoryManager pool, its init state, lazy init and Deallocate
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor(ProcessObjects* object, uint32_t flags)
{
    object->vtable = ProcessObjects_vftable;
    object->visitorVtable = BSShaderProperty_ForEachVisitor_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ProcessObjectsGrass_scalar_deleting_dtor

// @f4 0x140d6bb80
namespace ns_ProcessObjectsLOD_scalar_deleting_dtor {
// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const ProcessObjects_vftable[];
extern const void* const BSShaderProperty_ForEachVisitor_vftable[];

// MemoryManager pool, its init state, lazy init and Deallocate
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor(ProcessObjects* object, uint32_t flags)
{
    object->vtable = ProcessObjects_vftable;
    object->visitorVtable = BSShaderProperty_ForEachVisitor_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ProcessObjectsLOD_scalar_deleting_dtor

// @f4 0x140d6bbe0
namespace ns_ProcessObjectsLocal_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// ProcessObjects (src: RTTI)
struct ProcessObjects {
    const void* const* vtable;
    const void* const* vtable08;
    char unknown10[0x28];
    char member38[8];
};

// src: RTTI vtable ??_7ProcessObjects@@6B@
extern const void* const ProcessObjects_vftable[];
// src: RTTI vtable ??_7ForEachVisitor@BSShaderProperty@@6B@
extern const void* const BSShaderProperty_ForEachVisitor_vftable[];
void BSTextureStreamer_TextureModifyBatch_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the ProcessObjects vtable)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor(ProcessObjects* object, uint32_t flags)
{
    BSTextureStreamer_TextureModifyBatch_dtor(object->member38);
    object->vtable = ProcessObjects_vftable;
    object->vtable08 = BSShaderProperty_ForEachVisitor_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ProcessObjectsLocal_scalar_deleting_dtor

// @f4 0x140d6bc50  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_BSResource_CacheEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_BSResource_CacheEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_BSResource_CacheEvent_BSTArrayHeapAllocator_Add

// @f4 0x140d6bcc0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CacheEvent {
struct BSTEventSinkBSResource_CacheEvent;  // BSTEventSink<BSResource::CacheEvent>

// BSTArray<BSTEventSink<BSResource::CacheEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_CacheEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSResource_CacheEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSResource_CacheEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_CacheEvent

// @f4 0x140d6bd50  game/misc/TextureManager.cpp:309
extern int64_t TextureUpdateStage_Timer;
extern int64_t TextureUpdateStage_Timer_iTargetTime;
extern uint32_t TextureUpdateStage_Timer_uiUpdateCount;
extern bool TextureUpdateStage_Timer_bStopped;

int64_t BSPrecisionTimer_GetTimer();

bool TextureUpdateStage_CheckStop(uint32_t checkInterval)
{
    bool expired = TextureUpdateStage_Timer_bStopped;
    if (!expired && ++TextureUpdateStage_Timer_uiUpdateCount >= checkInterval)
    {
        TextureUpdateStage_Timer_uiUpdateCount = 0;
        const int64_t elapsed = BSPrecisionTimer_GetTimer() - TextureUpdateStage_Timer;
        expired = elapsed > TextureUpdateStage_Timer_iTargetTime;
        TextureUpdateStage_Timer_bStopped = expired;
    }
    return expired;
}

// @f4 0x140d6bdb0  bscore/bstsingleton.h:217
namespace ns_BSTSingletonSDMOpStaticBuffer_ArchiveCacheEvent_Create {
extern void* ArchiveCacheEvent_vftable[]; // ??_7ArchiveCacheEvent@?A0x7dc506ac@@6B@

// src: RTTI (ArchiveCacheEvent sink in an anonymous namespace): a static event sink object.
struct ArchiveCacheEvent
{
    void** vtable;
};

extern ArchiveCacheEvent  BSTSingletonSDMOpStaticBuffer_ArchiveCacheEvent_QBuffer_cBuffer; // the sink
extern ArchiveCacheEvent* BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent; // pointer to it

void* BSResource_QCacheEventSource(); // event source
void  BSTEventSource_BSResource_CacheEvent_RegisterSink(void* source, ArchiveCacheEvent* sink); // register

// Builds the static sink and registers it with the event source.
ArchiveCacheEvent* BSTSingletonSDMOpStaticBuffer_ArchiveCacheEvent_Create()
{
    BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent = &BSTSingletonSDMOpStaticBuffer_ArchiveCacheEvent_QBuffer_cBuffer;
    BSTSingletonSDMOpStaticBuffer_ArchiveCacheEvent_QBuffer_cBuffer.vtable = ArchiveCacheEvent_vftable;
    BSTEventSource_BSResource_CacheEvent_RegisterSink(BSResource_QCacheEventSource(), &BSTSingletonSDMOpStaticBuffer_ArchiveCacheEvent_QBuffer_cBuffer);
    return &BSTSingletonSDMOpStaticBuffer_ArchiveCacheEvent_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_ArchiveCacheEvent_Create

// @f4 0x140d6be10  game/misc/TextureManager.cpp:239
namespace ns_TextureUpdateStage_DestroyTextureModifyBatchForce {
// Destroys the singleton at TextureUpdateStage_pTextureBatchForce (virtual deleting destructor) and clears the pointer.

class TextureModifyBatch
{
public:
	virtual void* DeleteThis(uint32_t a_flags);
};

extern TextureModifyBatch* TextureUpdateStage_pTextureBatchForce;

void TextureUpdateStage_DestroyTextureModifyBatchForce()
{
	if (TextureUpdateStage_pTextureBatchForce)
		TextureUpdateStage_pTextureBatchForce->DeleteThis(1);
	TextureUpdateStage_pTextureBatchForce = 0;
}
}   // namespace ns_TextureUpdateStage_DestroyTextureModifyBatchForce

// @f4 0x140d6be50  game/misc/TextureManager.cpp:357
namespace ns_TextureUpdateStage_DetermineDegradeParameters {
struct Object;
struct IMovementState;

struct Object
{
    uint32_t pad0[296];
    uint8_t m128;
    char pad129[0x95f];
    int8_t me00;
};

struct IMovementState
{
    virtual void vf0();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual float DoGetCurrentSpeed();
};

extern Object* pPlayer_2;
extern float fTextureUpgradeDisabledMinSpeed_uValue_str;
extern bool TextureUpdateStage_bNoUpgradeS;

static __forceinline void Help_1(float result)
{
    TextureUpdateStage_bNoUpgradeS = 0;
    if (result >= fTextureUpgradeDisabledMinSpeed_uValue_str)
    {
        TextureUpdateStage_bNoUpgradeS = 1;
    }
}

void TextureUpdateStage_DetermineDegradeParameters()
{
    union { Object* textureManager; unsigned char pad_1[8]; }; textureManager = pPlayer_2;
    if (((&textureManager->me00)[0] & 0x10) == 0)
    {
        auto t1 = (uint8_t*)textureManager;
        float result = ((IMovementState*)(t1 + 0x128))->DoGetCurrentSpeed();
        Help_1(result);
    }
    else
    {
        TextureUpdateStage_bNoUpgradeS = 1;
    }
}
}   // namespace ns_TextureUpdateStage_DetermineDegradeParameters

// @f4 0x140d6be90  game/misc/TextureManager.cpp:214
namespace ns_TextureUpdateStage_EndBatch {
extern uint8_t TextureUpdateStage_bBatchSubmitted;
extern void* TextureUpdateStage_pCurTextureBatch;

uint8_t BSTextureStreamer_SubmitBatch(void*);

void TextureUpdateStage_EndBatch()
{
    TextureUpdateStage_bBatchSubmitted |= BSTextureStreamer_SubmitBatch(TextureUpdateStage_pCurTextureBatch);
}
}   // namespace ns_TextureUpdateStage_EndBatch

// @f4 0x140d6bf10  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_ArchiveCacheEvent_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern const unsigned char ArchiveCacheEvent_vftable[];
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent;
extern unsigned __int64 BSTSingletonSDMOpStaticBuffer_ArchiveCacheEvent_QBuffer_cBuffer;

void* BSResource_QCacheEventSource();
void BSTEventSource_BSResource_CacheEvent_RegisterSink(void* source, void* sink);

// BSTSingletonSDM<ArchiveCacheEvent, BSTSingletonSDMOpStaticBuffer>::InitSDM  // src: PDB 1.10.155
void BSTSingletonSDM_ArchiveCacheEvent_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent = (unsigned __int64)&BSTSingletonSDMOpStaticBuffer_ArchiveCacheEvent_QBuffer_cBuffer;
        BSTSingletonSDMOpStaticBuffer_ArchiveCacheEvent_QBuffer_cBuffer = (unsigned __int64)ArchiveCacheEvent_vftable;
        void* eventSource = BSResource_QCacheEventSource();
        BSTEventSource_BSResource_CacheEvent_RegisterSink(eventSource, &BSTSingletonSDMOpStaticBuffer_ArchiveCacheEvent_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent = (unsigned __int64)&BSTSingletonSDMOpStaticBuffer_ArchiveCacheEvent_QBuffer_cBuffer;
    }
}
}   // namespace ns_BSTSingletonSDM_ArchiveCacheEvent_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d6bf60  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_ArchiveCacheEvent {
extern "C" void* ArchiveCacheEvent_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent;
extern "C" void* BSTSingletonSDMOpStaticBuffer_ArchiveCacheEvent_QBuffer_cBuffer;
extern "C" void* BSResource_QCacheEventSource();
extern "C" void BSTEventSource_BSResource_CacheEvent_RegisterSink(void* a, void* b);

extern "C" void BSTSingletonSDMBase_InitSDM_ArchiveCacheEvent()
{
    if (BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent != nullptr) {
        return;
    }
    void* rbx = &BSTSingletonSDMOpStaticBuffer_ArchiveCacheEvent_QBuffer_cBuffer;
    BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent = rbx;
    BSTSingletonSDMOpStaticBuffer_ArchiveCacheEvent_QBuffer_cBuffer = &ArchiveCacheEvent_vftable;
    void* rax = BSResource_QCacheEventSource();
    BSTEventSource_BSResource_CacheEvent_RegisterSink(rax, rbx);
    BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent = rbx;
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_ArchiveCacheEvent

// @f4 0x140d6bfd0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_ArchiveCacheEvent_BSTSingletonSDMOpStaticBuffer_KillSDM {
// `anonymous_namespace'::ArchiveCacheEvent: the singleton object (destroyed through its virtual destructor).
class ArchiveCacheEvent {
public:
    virtual ~ArchiveCacheEvent();
};

extern ArchiveCacheEvent* BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::ArchiveCacheEvent,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_ArchiveCacheEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_ArchiveCacheEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent_global) {
        BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent_global->~ArchiveCacheEvent();
        BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_ArchiveCacheEvent_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d6c000  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_ArchiveCacheEvent {
// `anonymous_namespace'::ArchiveCacheEvent: the singleton object (destroyed through its virtual destructor).
class ArchiveCacheEvent {
public:
    virtual ~ArchiveCacheEvent();
};

extern ArchiveCacheEvent* BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::ArchiveCacheEvent,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::ArchiveCacheEvent>>>
struct Anonymous_namespace_ArchiveCacheEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_ArchiveCacheEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent) {
        BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent->~ArchiveCacheEvent();
        BSTSingletonSDMBase_pinstanceS_ArchiveCacheEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_ArchiveCacheEvent

// @f4 0x140d6c030  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_CacheEvent {
struct BSTEventSinkBSResource_CacheEvent;  // BSTEventSink<BSResource::CacheEvent>

// BSTArray<BSTEventSink<BSResource::CacheEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_CacheEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSResource_CacheEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSResource_CacheEvent*));
}
}   // namespace ns_BSTArray_MoveItems_CacheEvent

// @f4 0x140d6c070  game/misc/TextureManager.cpp:1288
namespace ns_ArchiveCacheEvent_ProcessEvent {
enum BSEventNotifyControl
{
	kContinue = 0,
	kStop = 1
};

namespace BSResource
{
	struct CacheEvent
	{
		unsigned int eType;
		unsigned int unk04;
		BSFixedString* pName;
		float fProgress;
	};
}

template <class T> class BSTEventSource;

extern unsigned char TextureUpdateStage_bRestrictedS;
extern unsigned char TextureUpdateStage_bEnabledS;
extern unsigned int anonymous_namespace_ArchiveCacheEvent_ProcessEvent_local_static_guard;
extern BSFixedString anonymous_namespace_ArchiveCacheEvent_ProcessEvent_textures;
void atexit_anonymous_namespace_ArchiveCacheEvent_ProcessEvent_textures();
void BSFixedString_ctor_char(BSFixedString* apString, const char* apText);
int atexit(void (*)());

class ArchiveCacheEvent
{
public:
	virtual BSEventNotifyControl ProcessEvent(const BSResource::CacheEvent& arEvt, BSTEventSource<BSResource::CacheEvent>* apSource);
};

// src: PC_PDB_2019 0x140d6c070
BSEventNotifyControl ArchiveCacheEvent::ProcessEvent(const BSResource::CacheEvent& arEvt, BSTEventSource<BSResource::CacheEvent>* apSource)
{
	BSEventNotifyControl result = kContinue;
	switch (arEvt.eType) {
	case ::BSResource::COPIED:
		if (100.0f > arEvt.fProgress)
			return result;
		if (!(anonymous_namespace_ArchiveCacheEvent_ProcessEvent_local_static_guard & 1)) {
			anonymous_namespace_ArchiveCacheEvent_ProcessEvent_local_static_guard |= 1;
			BSFixedString_ctor_char(&anonymous_namespace_ArchiveCacheEvent_ProcessEvent_textures, "DATA\\SKYRIM - TEXTURES.BSA");
			atexit(atexit_anonymous_namespace_ArchiveCacheEvent_ProcessEvent_textures);
		}
		{
			unsigned char found = TextureUpdateStage_bEnabledS;
			if (arEvt.pName->pData == anonymous_namespace_ArchiveCacheEvent_ProcessEvent_textures.pData)
				found = 1;
			TextureUpdateStage_bEnabledS = found;
		}
		return result;
	case ::BSResource::ALLDONE:
		TextureUpdateStage_bRestrictedS = (unsigned char)result;
		return result;
	default:
		return result;
	}
}
}   // namespace ns_ArchiveCacheEvent_ProcessEvent

// @f4 0x140d6c100  game/misc/TextureManager.cpp:83
namespace ns_CellDetachWatcher_ProcessEvent {
// src: RTTI (CellDetachWatcher, anonymous namespace). Virtual slot 1, the event handler: for event kind 3 about a
// reference that still has a parent cell (TESObjectCELL_Get3D), queues the reference's form id in one of two lists
// (DetachedCellIDA, 0x18 bytes each) chosen by bit 43 of the cell's flags (+0x108). Always continues (returns 0).

struct TESObjectCELL
{
    bool IsBit43Set() const { return (cellFlags >> 43) & 1; }

    char unk000[0x108];
    uint64_t cellFlags;   // 108
};

struct TESObjectREFR
{
    TESObjectCELL* TESObjectCELL_Get3D();   // parent cell

    char unk00[0x14];
    uint32_t formID;   // 14
};

struct FormIDList
{
    void AddUnique_unsigned_int_BSTArrayHeapAllocator(const uint32_t& formID);

    char data[0x18];
};

extern FormIDList DetachedCellIDA[2];

struct CellAttachDetachEvent
{
    TESObjectREFR* rCell;   // 00
    uint32_t eType;                       // 08
};

class CellDetachWatcher
{
public:
    virtual ~CellDetachWatcher();
    virtual int ProcessEvent(const CellAttachDetachEvent& event, void* source);   // slot 1
};

int CellDetachWatcher::ProcessEvent(const CellAttachDetachEvent& event, void* source)
{
    if (event.eType == ::CellAttachDetachEvent::POST_CELL_DETACH && event.rCell->TESObjectCELL_Get3D()) {
        uint32_t formID = event.rCell->formID;
        DetachedCellIDA[!event.rCell->TESObjectCELL_Get3D()->IsBit43Set()].AddUnique_unsigned_int_BSTArrayHeapAllocator(formID);
    }
    return Continue;
}
}   // namespace ns_CellDetachWatcher_ProcessEvent

// @f4 0x140d6c290  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSResource_CacheEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_BSResource_CacheEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSResource_CacheEvent_RegisterSink

// @f4 0x140d6c440  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_CacheEvent {
void BSTArray_RemoveFast_CacheEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_CacheEvent

// @f4 0x140d6c4a0  game/misc/TextureManager.cpp:268
namespace ns_TextureUpdateStage_ResetBatch {
extern "C" void* TextureUpdateStage_pCurTextureBatch;
extern "C" void BSTextureStreamer_ReleaseBatch(void* p);
extern "C" volatile uint32_t TextureUpdateStage_uiTextureBatchTag;
extern "C" uint32_t TextureUpdateStage_uiTextureBatchTagValue;
extern "C" volatile uint8_t TextureUpdateStage_bBatchSubmitted;

void TextureUpdateStage_ResetBatch()
{
    BSTextureStreamer_ReleaseBatch(TextureUpdateStage_pCurTextureBatch);
    TextureUpdateStage_uiTextureBatchTag = 0;
    TextureUpdateStage_uiTextureBatchTagValue = TextureUpdateStage_uiTextureBatchTag;
    TextureUpdateStage_bBatchSubmitted = 0;
}
}   // namespace ns_TextureUpdateStage_ResetBatch

// @f4 0x140d6c4e0  game/misc/TextureManager.cpp:750
namespace ns_ProcessObjects_ResetFrame {
class PlayerCharacter {
public:
    virtual void Slot000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot005();
    virtual void Slot006();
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
    virtual void Slot032();
    virtual void Slot033();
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
    virtual void Slot04C();
    virtual void Slot04D();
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
    virtual void Slot070();
    virtual void Slot071();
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
    virtual void* GetHand(bool left);
};

class NiAVObject;
struct ProcessObjects {
    char unknown0[0x10];
    void* pPlayer3d;
    void* pPlayer3d1stPerson;
    uint32_t uiWantState;

    void ProcessObjects_ResetFrame();
};

extern PlayerCharacter* pPlayer_2;

// Resets the state and caches both hand objects from the player.
void ProcessObjects::ProcessObjects_ResetFrame()
{
    uiWantState = 0;
    pPlayer3d = pPlayer_2->GetHand(false);
    pPlayer3d1stPerson = pPlayer_2->GetHand(true);
}
}   // namespace ns_ProcessObjects_ResetFrame

// @f4 0x140d6c540  game/misc/TextureManager.cpp:866
namespace ns_ProcessObjects1_Run {
class ProcessObjects1;
extern void* Main_pObjectLOD;
void ProcessObjects_UpdateRec(void*, void*);

void ProcessObjects1_Run(ProcessObjects1* apArg1)
{
    ProcessObjects_UpdateRec(apArg1, Main_pObjectLOD);
}
}   // namespace ns_ProcessObjects1_Run

// @f4 0x140d6c550  game/misc/TextureManager.cpp:887
namespace ns_ProcessObjects2_Run {
uint64_t ProcessObjects_UpdateRec(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t BSShaderManager_St;

uint64_t ProcessObjects2_Run(uint64_t self, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = BSShaderManager_St;
    if (!(value1 == 0)) {
        const uint16_t value2 = *reinterpret_cast<const uint16_t*>(value1 + 0x132);
        if (!(value2 <= 8)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x128);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x40);
            return ProcessObjects_UpdateRec(self, value4, arg3, arg4);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_ProcessObjects2_Run

// @f4 0x140d6c580  game/misc/TextureManager.cpp:916
namespace ns_ProcessObjects3_Run {
uint64_t ProcessObjects_UpdateRec(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t BSShaderManager_St;

uint64_t ProcessObjects3_Run(uint64_t self, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = BSShaderManager_St;
    if (!(value1 == 0)) {
        const uint16_t value2 = *reinterpret_cast<const uint16_t*>(value1 + 0x132);
        if (!(value2 <= 9)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x128);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x48);
            return ProcessObjects_UpdateRec(self, value4, arg3, arg4);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_ProcessObjects3_Run

// @f4 0x140d6cc50  game/misc/TextureManager.cpp:796
namespace ns_ProcessObjectsDetached_Run {
namespace BSVisit {
enum BSVisitControl { Continue, Stop };
}
using BSVisit::BSVisitControl;

class MemoryLevelManager {
public:
    char header[0x10];
    bool bLowMemory;
};

namespace BSGraphics {
class Texture {
public:
    char data[0x3d];
    unsigned char ucDegradeLevel;
};
}

class NiTexture {
public:
    virtual ~NiTexture() throw();
    unsigned int uiRefCount;
    const char *name;
    unsigned int uiFlags;
    NiTexture *prev;
    NiTexture *next;
    void *stream;
    BSGraphics::Texture *rendererTexture;
    signed char desiredDegradeLevel;

    enum { kQueued = 4, kVisited = 5, kWantDegrade = 6, kLocked = 10 };
    bool TestFlag(unsigned int auiBit) const throw() { return ((uiFlags >> auiBit) & 1) != 0; }
    void SetFlag(unsigned int auiBit) throw() { uiFlags |= 1u << auiBit; }
};

namespace BSTextureStreamer {
struct TextureModifyBatch;
bool TryAddToBatch(TextureModifyBatch &arBatch, NiTexture *apTexture, volatile unsigned int *apTag,
                   unsigned int &aruiTagValue, unsigned int aPriorityOffset) throw();
bool SubmitBatch(TextureModifyBatch &arBatch) throw();
}

extern bool TextureUpdateStage_bNoUpgradeS, TextureManagerDoDetachedDegrades, bDegradeDetachedTextures_uValue_str, bForcedUpdate, TextureUpdateStage_bRoundToggleS, TextureUpdateStage_bBatchSubmitted;
extern NiTexture *NiTexture_ms_pkHead;
extern BSTextureStreamer::TextureModifyBatch *TextureUpdateStage_pCurTextureBatch;
extern volatile unsigned int TextureUpdateStage_uiTextureBatchTag;
extern unsigned int TextureUpdateStage_uiTextureBatchTagValue;

class TextureUpdateStage {
public:
    virtual ~TextureUpdateStage();
    virtual BSVisitControl Run() = 0;
};
class ProcessObjectsDetached : public ProcessObjects {
private:
    virtual BSVisitControl Run();
};

// src: PC_PDB_2019 0x140d6cc50
BSVisitControl ProcessObjectsDetached::Run() {
    BSVisitControl eResult = BSVisit::Continue;
    bool bLowMemory = TextureUpdateStage_bNoUpgradeS || BSTSingletonImplicit<MemoryLevelManager>::QInstance().bLowMemory;
    if (TextureManagerDoDetachedDegrades && bDegradeDetachedTextures_uValue_str && (bLowMemory || bForcedUpdate)) {
        for (NiTexture *ptexture = NiTexture_ms_pkHead; ptexture; ptexture = ptexture->next) {
            BSGraphics::Texture *prenderer = ptexture->rendererTexture;
            if (prenderer && ptexture->TestFlag(NiTexture::kVisited) != TextureUpdateStage_bRoundToggleS &&
                ptexture->TestFlag(NiTexture::kWantDegrade) && !ptexture->TestFlag(NiTexture::kQueued) &&
                !ptexture->TestFlag(NiTexture::kLocked) && prenderer->ucDegradeLevel < 3) {
                if (!BSTextureStreamer::TryAddToBatch(*TextureUpdateStage_pCurTextureBatch, ptexture, &TextureUpdateStage_uiTextureBatchTag, TextureUpdateStage_uiTextureBatchTagValue, 3)) {
                    TextureUpdateStage_bBatchSubmitted |= BSTextureStreamer::SubmitBatch(*TextureUpdateStage_pCurTextureBatch);
                    eResult = BSVisit::Stop;
                    break;
                }
                if (bLowMemory)
                    ptexture->desiredDegradeLevel = 3;
                ptexture->SetFlag(NiTexture::kQueued);
            } else if (prenderer && ptexture->TestFlag(NiTexture::kVisited) != TextureUpdateStage_bRoundToggleS &&
                       !ptexture->TestFlag(NiTexture::kWantDegrade) && !ptexture->TestFlag(NiTexture::kQueued) &&
                       !ptexture->TestFlag(NiTexture::kLocked) && prenderer->ucDegradeLevel > 0) {
                if (!BSTextureStreamer::TryAddToBatch(*TextureUpdateStage_pCurTextureBatch, ptexture, &TextureUpdateStage_uiTextureBatchTag, TextureUpdateStage_uiTextureBatchTagValue, 0)) {
                    TextureUpdateStage_bBatchSubmitted |= BSTextureStreamer::SubmitBatch(*TextureUpdateStage_pCurTextureBatch);
                    eResult = BSVisit::Stop;
                    break;
                }
                ptexture->desiredDegradeLevel = 0;
                ptexture->SetFlag(NiTexture::kQueued);
            }
        }
    }
    return eResult;
}
}   // namespace ns_ProcessObjectsDetached_Run

// @f4 0x140d6cdf0  game/misc/TextureManager.cpp:1027
namespace ns_ProcessObjectsGrass_Run {
class NiAVObject;

// src: modding community (NiNode: the child array storage at +0x128 and its size at +0x132)
struct GrassRootNode {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    NiAVObject** children;  // 128
    uint16_t unk130;
    uint16_t childCount;    // 132
};

// src: reasoned layout. The scene holder whose +0x60 is the grass root node.
struct GrassSceneHolder {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    GrassRootNode* root;    // 60
};

// src: reasoned layout. The settings object whose +0x58 switches the grass pass mode.
struct GrassSettings {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* override;         // 58
};

extern GrassSettings* tes_2;
extern GrassSceneHolder* BSTSingletonSDMBase_pinstanceS_BGSGrassManager;

// src: RTTI (.?AVProcessObjectsGrass@@); fields from this function
class ProcessObjectsGrass {
public:
    virtual ~ProcessObjectsGrass();

    void* unk08;
    NiAVObject* pPlayer3d;
    NiAVObject* pPlayer3d1stPerson;
    uint32_t mode;  // 20
};

void ProcessObjects_UpdateRec(ProcessObjectsGrass* process, NiAVObject* object);  // processes one object

// src: RTTI (slot 1 of ProcessObjectsGrass's vtable) and a reasoned name. Picks the pass mode, then processes every
// child of the grass root node.
uint32_t Run(ProcessObjectsGrass* process)
{
    process->mode = tes_2->override ? 3 : 0;
    GrassRootNode* root = BSTSingletonSDMBase_pinstanceS_BGSGrassManager->root;
    for (uint32_t i = 0; i < root->childCount; ++i) {
        NiAVObject* child = root->children[i];
        if (child) {
            ProcessObjects_UpdateRec(process, child);
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_ProcessObjectsGrass_Run

// @f4 0x140d6ce70  game/misc/TextureManager.cpp:982
namespace ns_ProcessObjectsLOD_Run {

namespace BSVisit {
    enum BSVisitControl {
        kContinue = 0,
        kStop = 1
    };
}

class ProcessObjects {
protected:
    BSVisit::BSVisitControl UpdateRec(NiAVObject* obj);
public:
    __forceinline BSVisit::BSVisitControl CallUpdateRec(NiAVObject* obj) {
        return UpdateRec(obj);
    }

    uint8_t pad00[0x20];
    int32_t mode;
};

extern "C" {
extern uint8_t BGSTerrainManager_bUpgradeLODTextures;
extern uint8_t BGSTerrainManager_bDegradeLODTextures;
extern NiAVObject* Main_pLandLOD;
}

extern "C" BSVisit::BSVisitControl ProcessObjectsLOD_Run(ProcessObjects* self) {
    self->mode = -1;
    BSVisit::BSVisitControl res = BSVisit::kContinue;
    if (BGSTerrainManager_bDegradeLODTextures) {
        self->mode = 2;
    }
    if (BGSTerrainManager_bUpgradeLODTextures) {
        self->mode = 0;
    }
    if (self->mode != -1) {
        res = self->CallUpdateRec(Main_pLandLOD);
        if (res == BSVisit::kContinue) {
            BGSTerrainManager_bUpgradeLODTextures = 0;
            BGSTerrainManager_bDegradeLODTextures = 0;
        }
    }
    return res;
}
}   // namespace ns_ProcessObjectsLOD_Run

// @f4 0x140d6ced0  game/misc/TextureManager.cpp:1520
namespace ns_ProcessObjectsLocal_Run {
class NiAVObject;

extern volatile unsigned int LocalTag;
extern unsigned int LocalTagValue;

namespace BSVisit {
enum BSVisitControl {
	kContinue = 0,
	kStop = 1
};
}

namespace BSTextureStreamer {
struct TextureModifyBatch {
	void* pData;
	uint64_t unk08;
	uint64_t unk10;
};
void BeginBatch(TextureModifyBatch& arBatch);
bool SubmitBatch(TextureModifyBatch& arBatch);
}

struct SpinWait {
	SpinWait() : uiCount(0) {}
	void Wait()
	{
		if (uiCount < 10000) {
			++uiCount;
			Sleep(0);
		} else
			Sleep(1);
	}
	unsigned int uiCount;
};

class ProcessObjectsLocal {
public:
	virtual BSVisit::BSVisitControl Run();
	BSVisit::BSVisitControl UpdateRec(NiAVObject* apObject);

	char unk08[0x18];
	unsigned int uiProcessed;
	unsigned int unk24;
	uint64_t unk28;
	NiAVObject* pRoot;
	BSTextureStreamer::TextureModifyBatch Batch;
	bool Undo;
	bool Wait;
};

// src: PC_PDB_2019 0x140d6ced0
BSVisit::BSVisitControl ProcessObjectsLocal::Run()
{
	if (pRoot) {
		uiProcessed = 0;
		LocalTag = 0;
		LocalTagValue = 0;
		BSTextureStreamer::BeginBatch(Batch);
		UpdateRec(pRoot);
		BSTextureStreamer::SubmitBatch(Batch);
		SpinWait kWait;
		while (Wait && LocalTag != LocalTagValue)
			kWait.Wait();
	}
	return BSVisit::kContinue;
}
}   // namespace ns_ProcessObjectsLocal_Run

// @f4 0x140d6d020  game/misc/TextureManager.cpp:317
namespace ns_TextureUpdateStage_StartOver {
// Sub-object at 0x128 of the player object; slot 7 returns the current speed.
class IMovementState
{
public:
    virtual void vf0();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual float GetValue();
};

// The player object the stage follows; only the members this function reads.
struct PlayerObject
{
    char pad_0000[0xd0];        // 0x0
    NiPoint3 Location;          // 0xd0: the reference's world location
    char pad_00dc[0x4c];        // 0xdc
    IMovementState Source; // 0x128
    char pad_0130[0xcd0];       // 0x130
    unsigned char LoadingFlags; // 0xe00
};

extern PlayerObject* pPlayer_2;      // the player object
extern unsigned char TextureUpdateStage_bRoundToggleS;      // bRoundToggleS
extern unsigned int TextureUpdateStage_uiFrameS;       // uiFrameS
extern unsigned char TextureUpdateStage_bNoUpgradeS;      // bNoUpgradeS
extern float TextureUpdateStage_WorldCenter;              // WorldCenter.x
extern float TextureUpdateStage_WorldCenter_y;              // WorldCenter.y
extern float TextureUpdateStage_WorldCenter_z;              // WorldCenter.z
extern const float fTextureUpgradeDisabledMinSpeed_uValue_str;        // fTextureUpgradeDisabledMinSpeed
extern unsigned char NiPoint3_ZERO[];    // NiPoint3::ZERO

// The player pointer, handed out through a holder whose address the helper fills in.
struct PlayerSlot
{
    PlayerObject* Object;
};

inline void GetPlayerSlot(PlayerSlot* apSlot)
{
    apSlot->Object = pPlayer_2;
}

// The stage object: 8 bytes with a vtable; StartOver is its protected static entry point.
class TextureUpdateStage
{
public:
    virtual ~TextureUpdateStage();

protected:
    static void StartOver();
};

// src: PC_PDB_2019 0x140d6d020
void TextureUpdateStage::StartOver()
{
    TextureUpdateStage_bRoundToggleS = !TextureUpdateStage_bRoundToggleS;
    TextureUpdateStage_uiFrameS = 0;

    // Q14: shaped for the bytes: the pointer comes in through the holder (its address is passed to the
    // helper), which keeps it in rax across the branches; a plain pointer local would be register-allocated
    // into rcx and the this-adjustment would become an add.
    PlayerSlot slot;
    GetPlayerSlot(&slot);
    NiPoint3* location = slot.Object ? &slot.Object->Location : (NiPoint3*)NiPoint3_ZERO;
    TextureUpdateStage_WorldCenter = location->x;
    TextureUpdateStage_WorldCenter_y = location->y;
    TextureUpdateStage_WorldCenter_z = location->z;

    TextureUpdateStage_bNoUpgradeS = (slot.Object->LoadingFlags & 0x10) != 0 || slot.Object->Source.GetValue() >= fTextureUpgradeDisabledMinSpeed_uValue_str;
}
}   // namespace ns_TextureUpdateStage_StartOver

// @f4 0x140d6d0b0  game/misc/TextureManager.cpp:219
namespace BSTextureStreamer {
struct TextureModifyBatch;
void ReleaseBatch(TextureModifyBatch& batch);
}

extern "C" bool TextureUpdateStage_bBatchSubmitted;  // Batch submitted.
extern "C" volatile uint32_t TextureUpdateStage_uiTextureBatchTag;  // Completed texture updates.
extern "C" BSTextureStreamer::TextureModifyBatch* TextureUpdateStage_pCurTextureBatch;
extern "C" uint32_t TextureUpdateStage_uiTextureBatchTagValue;  // Queued texture updates.


// src: PC_PDB_2019 0x140d6d0b0
bool TextureUpdateStage::TestBatch() {
    bool finished = !TextureUpdateStage_bBatchSubmitted || TextureUpdateStage_uiTextureBatchTag >= TextureUpdateStage_uiTextureBatchTagValue;
    if (finished) {
        BSTextureStreamer::ReleaseBatch(*TextureUpdateStage_pCurTextureBatch);
        TextureUpdateStage_uiTextureBatchTagValue = TextureUpdateStage_uiTextureBatchTag = 0;
        TextureUpdateStage_bBatchSubmitted = false;
    }
    return finished;
}

// @f4 0x140d6d110  game/misc/TextureManager.cpp:265
namespace ns_TextureUpdateStage_TryAddToBatch {
class NiTexture;
extern unsigned char TextureUpdateStage_uiTextureBatchTag[];
extern void* TextureUpdateStage_pCurTextureBatch;
extern unsigned char TextureUpdateStage_uiTextureBatchTagValue[];

void BSTextureStreamer_TryAddToBatch(void*, void*, void*, void*, uint32_t);

void TextureUpdateStage_TryAddToBatch(NiTexture* apTexture, uint32_t aDegradeLevel)
{
    BSTextureStreamer_TryAddToBatch(TextureUpdateStage_pCurTextureBatch, apTexture, TextureUpdateStage_uiTextureBatchTag, TextureUpdateStage_uiTextureBatchTagValue, aDegradeLevel);
}
}   // namespace ns_TextureUpdateStage_TryAddToBatch

// @f4 0x140d6d140  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSResource_CacheEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_CacheEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_CacheEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSResource_CacheEvent_UnregisterSink

// @f4 0x140d6d2e0  game/misc/TextureManager.cpp:490
namespace ns_ProcessObjects_Update {
class PlayerCharacter {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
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
    virtual void Unk32();
    virtual void Unk33();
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
    virtual void Unk4C();
    virtual void Unk4D();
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
    virtual void Unk70();
    virtual void Unk71();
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
    virtual void* GetTarget(bool secondary);
};

extern PlayerCharacter* pPlayer_2;
extern uint32_t TextureUpdateStage_uiUpdateStageS;
extern uint32_t TextureUpdateStage_uiFuncCountS;

class NiAVObject;
class ProcessObjects {
public:
    virtual void Unk00();
    virtual int32_t GetState();

    uint64_t unk08;
    void* pPlayer3d;
    void* pPlayer3d1stPerson;
    uint32_t uiWantState;
};

// Captures the player's two targets; outside state 1, advances the shared counter, wrapping it at the limit.
bool ProcessObjects_Update(ProcessObjects* tracker) {
    tracker->uiWantState = 0;
    tracker->pPlayer3d = pPlayer_2->GetTarget(false);
    tracker->pPlayer3d1stPerson = pPlayer_2->GetTarget(true);
    bool active = tracker->GetState() == 1;
    if (!active) {
        uint32_t counter = ++TextureUpdateStage_uiUpdateStageS;
        if (TextureUpdateStage_uiFuncCountS && counter >= TextureUpdateStage_uiFuncCountS) {
            TextureUpdateStage_uiUpdateStageS = counter % TextureUpdateStage_uiFuncCountS;
        }
    }
    return active;
}
}   // namespace ns_ProcessObjects_Update

// @f4 0x140d6d370  game/misc/TextureManager.cpp:1135
namespace ns_TextureUpdateDone_Update {
extern "C" void* TextureUpdateStage_pCurTextureBatch;
extern "C" uint8_t TextureUpdateStage_bBatchSubmitted;
extern "C" uint32_t TextureUpdateStage_uiUpdateStageS;
extern "C" uint32_t TextureUpdateStage_uiFuncCountS;
extern "C" bool BSTextureStreamer_SubmitBatch(void* self);
extern "C" void TextureUpdateStage_StartOver();

extern "C" bool TextureUpdateDone_Update()
{
    TextureUpdateStage_bBatchSubmitted |= static_cast<uint8_t>(BSTextureStreamer_SubmitBatch(TextureUpdateStage_pCurTextureBatch));
    if (TextureUpdateStage_bBatchSubmitted) {
        TextureUpdateStage_StartOver();
        uint32_t count = TextureUpdateStage_uiUpdateStageS + 1;
        uint32_t limit = TextureUpdateStage_uiFuncCountS;
        TextureUpdateStage_uiUpdateStageS = count;
        if (limit != 0 && count >= limit) {
            TextureUpdateStage_uiUpdateStageS = count % limit;
        }
    }
    return true;
}
}   // namespace ns_TextureUpdateDone_Update

// @f4 0x140d6d3c0  game/misc/TextureManager.cpp:1105
namespace ns_TextureUpdateStart_Update {
// src: PC_PDB_2019 0x140d6d3c0

// Private stand-ins until include/ has the types.

namespace BSTextureStreamer
{
// src: PDB 1.10.155 (the type, ReleaseBatch and BeginBatch with their parameters)
struct TextureModifyBatch;
void ReleaseBatch(TextureModifyBatch& arBatch);
void BeginBatch(TextureModifyBatch& arBatch);
}

// src: PDB 1.10.155 (the class and Update)
class TextureUpdateStart
{
public:
    bool Update();
};

// globals the shared map does not name, read through their placeholders
extern bool TextureUpdateStage_bBatchSubmitted;
// src: PDB 1.10.155 (this static member is declared volatile there)
extern volatile unsigned int TextureUpdateStage_uiTextureBatchTag;
extern BSTextureStreamer::TextureModifyBatch* TextureUpdateStage_pCurTextureBatch;
extern unsigned int TextureUpdateStage_uiTextureBatchTagValue;
extern unsigned int TextureUpdateStage_uiUpdateStageS;
extern unsigned int TextureUpdateStage_uiFuncCountS;

bool TextureUpdateStart::Update()
{
    bool bResult = true;
    if (!(TextureUpdateStage_bBatchSubmitted && TextureUpdateStage_uiTextureBatchTag < TextureUpdateStage_uiTextureBatchTagValue))
    {
        BSTextureStreamer::ReleaseBatch(*TextureUpdateStage_pCurTextureBatch);
        TextureUpdateStage_uiTextureBatchTag = 0;
        TextureUpdateStage_uiTextureBatchTagValue = TextureUpdateStage_uiTextureBatchTag;
        TextureUpdateStage_bBatchSubmitted = false;
        BSTextureStreamer::BeginBatch(*TextureUpdateStage_pCurTextureBatch);
        unsigned int uiNext = TextureUpdateStage_uiUpdateStageS + 1;
        TextureUpdateStage_uiUpdateStageS = uiNext;
        if (TextureUpdateStage_uiFuncCountS && uiNext >= TextureUpdateStage_uiFuncCountS)
            TextureUpdateStage_uiUpdateStageS = uiNext % TextureUpdateStage_uiFuncCountS;
        bResult = false;
    }
    return bResult;
}
}   // namespace ns_TextureUpdateStart_Update

// @f4 0x142aa4520  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TextureManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TextureManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TextureManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TextureManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TextureManager

// @f4 0x142aa4550  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TextureManager()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aa4560  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TextureManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TextureManager();
int atexit_atonexit(void (*cleanup)());

int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TextureManager()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TextureManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TextureManager

// @f4 0x142aa4570  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TextureManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TextureManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TextureManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TextureManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TextureManager

// @f4 0x142aa4580  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TextureManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TextureManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TextureManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TextureManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TextureManager

// @f4 0x142aa4590  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TextureManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TextureManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TextureManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TextureManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TextureManager

// @f4 0x142aa45a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TextureManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TextureManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TextureManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TextureManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TextureManager

// @f4 0x142aa45b0  game/misc/TextureManager.cpp:441
namespace ns_init_TextureUpdateStage_TextureBatch {
extern unsigned char TextureUpdateStage_TextureBatch[];
void BSTextureStreamer_TextureModifyBatch_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_TextureUpdateStage_TextureBatch();

void init_TextureUpdateStage_TextureBatch()
{
    BSTextureStreamer_TextureModifyBatch_ctor(TextureUpdateStage_TextureBatch);
    atexit_atonexit(atexit_TextureUpdateStage_TextureBatch);
}
}   // namespace ns_init_TextureUpdateStage_TextureBatch

// @f4 0x142aa45d0  game/misc/TextureManager.cpp:424
namespace ns_init_TextureUpdateStage_WorldCenter {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float TextureUpdateStage_WorldCenter;
extern float TextureUpdateStage_WorldCenter_y;
extern float TextureUpdateStage_WorldCenter_z;

void init_TextureUpdateStage_WorldCenter()
{
    TextureUpdateStage_WorldCenter = NiPoint3_ZERO;
    TextureUpdateStage_WorldCenter_y = NiPoint3_ZERO_y;
    TextureUpdateStage_WorldCenter_z = NiPoint3_ZERO_z;
}
}   // namespace ns_init_TextureUpdateStage_WorldCenter

// @f4 0x142aa4610  game/misc/TextureManager.cpp:439
namespace ns_init_TextureUpdateStage_bUseTextureUpgrade {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TextureUpdateStage_bUseTextureUpgrade;   // INISetting "bUseTextureUpgrade:LOD"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TextureUpdateStage_bUseTextureUpgrade();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseTextureUpgrade:LOD": registers it with the INISettingCollection.
// src: STRING "bUseTextureUpgrade:LOD" (the key of the setting at TextureUpdateStage_bUseTextureUpgrade)
void InitINISetting_bUseTextureUpgrade_LOD()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TextureUpdateStage_bUseTextureUpgrade);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TextureUpdateStage_bUseTextureUpgrade);
}
}   // namespace ns_init_TextureUpdateStage_bUseTextureUpgrade

// @f4 0x142aa4670  game/misc/TextureManager.cpp:95
namespace ns_init_CellWatcher {
void atexit_CellWatcher();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object CellWatcher is statically initialised with the `anonymous namespace'::CellDetachWatcher vtable)
// Registers the exit-time destructor of that `anonymous namespace'::CellDetachWatcher object.
int RegisterExitDestructor_CellDetachWatcher()
{
    return atexit_atonexit(atexit_CellWatcher);
}
}   // namespace ns_init_CellWatcher

// @f4 0x142aa4680  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TextureManager {
extern float DEG_1_TextureManager;
extern float real_41700000;
extern float DEG_15_TextureManager;

void init_DEG_15_TextureManager()
{
	DEG_15_TextureManager = real_41700000 * DEG_1_TextureManager;
}
}   // namespace ns_init_DEG_15_TextureManager

// @f4 0x142aa46a0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TextureManager {
extern float DEG_TO_RAD_TextureManager;
extern float DEG_1_TextureManager;

void init_DEG_1_TextureManager()
{
    DEG_1_TextureManager = DEG_TO_RAD_TextureManager;
}
}   // namespace ns_init_DEG_1_TextureManager

// @f4 0x142aa46c0  game/misc/TextureManager.cpp:79
namespace ns_init_DetachedCellIDA {
// One element of the global array: an allocator block followed by the element
// count (the BSTArray layout).  src: reasoned name
struct GlobalArray
{
    uint8_t m_auAllocator[0x10];  // 0x00
    uint8_t m_auBase[8];          // 0x10
};

// The global array being constructed.  src: reasoned name
extern "C" uint8_t DetachedCellIDA[];

// BSTArray constructors.  src: reasoned name
extern "C" void BSTArrayHeapAllocator_ctor(void* allocator);
extern "C" void BSTArrayBase_ctor(void* base);

// The array's atexit destructor and the registration routine.  src: reasoned name
extern "C" void atexit_DetachedCellIDA(void);
extern "C" void atexit_atonexit(void (*function)(void));

// src: reasoned name — constructs the two global arrays and registers their
// destructor.
void init_DetachedCellIDA()
{
    GlobalArray* array = (GlobalArray*)DetachedCellIDA;
    int i = 1;
    do
    {
        BSTArrayHeapAllocator_ctor(array->m_auAllocator);
        BSTArrayBase_ctor(array->m_auBase);
        ++array;
    } while (--i >= 0);

    atexit_atonexit(atexit_DetachedCellIDA);
}
}   // namespace ns_init_DetachedCellIDA

// @f4 0x142aa4710  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TextureManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TextureManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TextureManager, 0);
}

// @f4 0x142aa4720  game/misc/TextureManager.cpp:120
namespace ns_init_TextureUpdateInProgress {
extern int TextureUpdateInProgress_uiLockCount;

void init_TextureUpdateInProgress()
{
    TextureUpdateInProgress_uiLockCount = 0;
}
}   // namespace ns_init_TextureUpdateInProgress

// @f4 0x142aa4730  game/misc/TextureManager.cpp:1154
namespace ns_init_UDObjects0 {
void atexit_UDObjects0();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object UDObjects0 is statically initialised with the ProcessObjectsDetached vtable)
// Registers the exit-time destructor of that ProcessObjectsDetached object.
int RegisterExitDestructor_ProcessObjectsDetached()
{
    return atexit_atonexit(atexit_UDObjects0);
}
}   // namespace ns_init_UDObjects0

// @f4 0x142aa4740  game/misc/TextureManager.cpp:1155
namespace ns_init_UDObjects1 {
void atexit_UDObjects1();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object UDObjects1 is statically initialised with the ProcessObjects1 vtable)
// Registers the exit-time destructor of that ProcessObjects1 object.
int RegisterExitDestructor_ProcessObjects1()
{
    return atexit_atonexit(atexit_UDObjects1);
}
}   // namespace ns_init_UDObjects1

// @f4 0x142aa4750  game/misc/TextureManager.cpp:1156
namespace ns_init_UDObjects2 {
void atexit_UDObjects2();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object UDObjects2 is statically initialised with the ProcessObjects2 vtable)
// Registers the exit-time destructor of that ProcessObjects2 object.
int RegisterExitDestructor_ProcessObjects2()
{
    return atexit_atonexit(atexit_UDObjects2);
}
}   // namespace ns_init_UDObjects2

// @f4 0x142aa4760  game/misc/TextureManager.cpp:1157
namespace ns_init_UDObjects3 {
void atexit_UDObjects3();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object UDObjects3 is statically initialised with the ProcessObjects3 vtable)
// Registers the exit-time destructor of that ProcessObjects3 object.
int RegisterExitDestructor_ProcessObjects3()
{
    return atexit_atonexit(atexit_UDObjects3);
}
}   // namespace ns_init_UDObjects3

// @f4 0x142aa4770  game/misc/TextureManager.cpp:1158
namespace ns_init_UDObjects4 {
void atexit_UDObjects4();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object UDObjects4 is statically initialised with the ProcessObjects4 vtable)
// Registers the exit-time destructor of that ProcessObjects4 object.
int RegisterExitDestructor_ProcessObjects4()
{
    return atexit_atonexit(atexit_UDObjects4);
}
}   // namespace ns_init_UDObjects4

// @f4 0x142aa4780  game/misc/TextureManager.cpp:1161
namespace ns_init_UDObjectsDecals {
void atexit_UDObjectsDecals();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object UDObjectsDecals is statically initialised with the ProcessObjectsDecals vtable)
// Registers the exit-time destructor of that ProcessObjectsDecals object.
int RegisterExitDestructor_ProcessObjectsDecals()
{
    return atexit_atonexit(atexit_UDObjectsDecals);
}
}   // namespace ns_init_UDObjectsDecals

// @f4 0x142aa4790  game/misc/TextureManager.cpp:1160
namespace ns_init_UDObjectsGrass {
void atexit_UDObjectsGrass();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object UDObjectsGrass is statically initialised with the ProcessObjectsGrass vtable)
// Registers the exit-time destructor of that ProcessObjectsGrass object.
int RegisterExitDestructor_ProcessObjectsGrass()
{
    return atexit_atonexit(atexit_UDObjectsGrass);
}
}   // namespace ns_init_UDObjectsGrass

// @f4 0x142aa47a0  game/misc/TextureManager.cpp:1159
namespace ns_init_UDObjectsLOD {
void atexit_UDObjectsLOD();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object UDObjectsLOD is statically initialised with the ProcessObjectsLOD vtable)
// Registers the exit-time destructor of that ProcessObjectsLOD object.
int RegisterExitDestructor_ProcessObjectsLOD()
{
    return atexit_atonexit(atexit_UDObjectsLOD);
}
}   // namespace ns_init_UDObjectsLOD

// @f4 0x142aa47b0  game/misc/TextureManager.cpp:71
namespace ns_init_bDegradeDetachedTextures {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bDegradeDetachedTextures;   // INISetting "bDegradeDetachedTextures:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bDegradeDetachedTextures();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDegradeDetachedTextures:General": registers it with the INISettingCollection.
// src: STRING "bDegradeDetachedTextures:General" (the key of the setting at bDegradeDetachedTextures)
void InitINISetting_bDegradeDetachedTextures_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDegradeDetachedTextures);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bDegradeDetachedTextures);
}
}   // namespace ns_init_bDegradeDetachedTextures

// @f4 0x142aa4810  game/misc/TextureManager.cpp:61
namespace ns_init_bForceUpdateDiffuseOnly {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bForceUpdateDiffuseOnly;   // INISetting "bForceUpdateDiffuseOnly:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bForceUpdateDiffuseOnly();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceUpdateDiffuseOnly:General": registers it with the INISettingCollection.
// src: STRING "bForceUpdateDiffuseOnly:General" (the key of the setting at bForceUpdateDiffuseOnly)
void InitINISetting_bForceUpdateDiffuseOnly_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bForceUpdateDiffuseOnly);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bForceUpdateDiffuseOnly);
}
}   // namespace ns_init_bForceUpdateDiffuseOnly

// @f4 0x142aa4870  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TextureManager {
extern float fHk2BSScaleSC_TextureManager;
extern float fBS2HkScaleSC_TextureManager;

float init_bhkConvert_fBS2HkScaleSC_TextureManager()
{
    fBS2HkScaleSC_TextureManager = 1.0f / fHk2BSScaleSC_TextureManager;
    return 1.0f / fHk2BSScaleSC_TextureManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TextureManager

// @f4 0x142aa4890  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TextureManager {
extern float DEG_15_TextureManager;
extern float fMaxAngleToConsiderForwardC_TextureManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TextureManager()
{
    fMaxAngleToConsiderForwardC_TextureManager = DEG_15_TextureManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TextureManager

// @f4 0x142aa48b0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TextureManager {
extern float DEG_1_TextureManager;
extern float fSmallAngleS_TextureManager;

void init_Movement_Constants_fSmallAngleS_TextureManager()
{
    fSmallAngleS_TextureManager = DEG_1_TextureManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TextureManager

// @f4 0x142aa48d0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TextureManager {
extern float DEG_1_TextureManager;
extern float fSmallAngleSpeedS_TextureManager;

void init_Movement_Constants_fSmallAngleSpeedS_TextureManager()
{
    fSmallAngleSpeedS_TextureManager = DEG_1_TextureManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TextureManager

// @f4 0x142aa49d0  game/misc/TextureManager.cpp:62
namespace ns_init_iTextureDegradeDistance0 {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iTextureDegradeDistance0;   // INISetting "iTextureDegradeDistance0:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iTextureDegradeDistance0();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iTextureDegradeDistance0:General": registers it with the INISettingCollection.
// src: STRING "iTextureDegradeDistance0:General" (the key of the setting at iTextureDegradeDistance0)
void InitINISetting_iTextureDegradeDistance0_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iTextureDegradeDistance0);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_iTextureDegradeDistance0);
}
}   // namespace ns_init_iTextureDegradeDistance0

// @f4 0x142aa4a30  game/misc/TextureManager.cpp:63
namespace ns_init_iTextureDegradeDistance1 {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iTextureDegradeDistance1;   // INISetting "iTextureDegradeDistance1:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iTextureDegradeDistance1();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iTextureDegradeDistance1:General": registers it with the INISettingCollection.
// src: STRING "iTextureDegradeDistance1:General" (the key of the setting at iTextureDegradeDistance1)
void InitINISetting_iTextureDegradeDistance1_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iTextureDegradeDistance1);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_iTextureDegradeDistance1);
}
}   // namespace ns_init_iTextureDegradeDistance1

// @f4 0x142aa4a90  game/misc/TextureManager.cpp:64
namespace ns_init_iTextureUpgradeDistance0 {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iTextureUpgradeDistance0;   // INISetting "iTextureUpgradeDistance0:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iTextureUpgradeDistance0();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iTextureUpgradeDistance0:General": registers it with the INISettingCollection.
// src: STRING "iTextureUpgradeDistance0:General" (the key of the setting at iTextureUpgradeDistance0)
void InitINISetting_iTextureUpgradeDistance0_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iTextureUpgradeDistance0);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_iTextureUpgradeDistance0);
}
}   // namespace ns_init_iTextureUpgradeDistance0

// @f4 0x142aa4af0  game/misc/TextureManager.cpp:65
namespace ns_init_iTextureUpgradeDistance1 {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iTextureUpgradeDistance1;   // INISetting "iTextureUpgradeDistance1:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iTextureUpgradeDistance1();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iTextureUpgradeDistance1:General": registers it with the INISettingCollection.
// src: STRING "iTextureUpgradeDistance1:General" (the key of the setting at iTextureUpgradeDistance1)
void InitINISetting_iTextureUpgradeDistance1_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iTextureUpgradeDistance1);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_iTextureUpgradeDistance1);
}
}   // namespace ns_init_iTextureUpgradeDistance1

// @f4 0x142aa4b50  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TextureManager {
extern float fBS2HkScaleSC_TextureManager;
extern float vBS2HkScaleSC_TextureManager;
extern float vBS2HkScaleSC_m128_f32_1_TextureManager;
extern float vBS2HkScaleSC_m128_f32_2_TextureManager;

void init_bhkConvert_vBS2HkScaleSC_TextureManager()
{
	vBS2HkScaleSC_TextureManager = fBS2HkScaleSC_TextureManager;
	vBS2HkScaleSC_m128_f32_1_TextureManager = fBS2HkScaleSC_TextureManager;
	vBS2HkScaleSC_m128_f32_2_TextureManager = fBS2HkScaleSC_TextureManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TextureManager

// @f4 0x142aa4b80  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TextureManager {
extern float fHk2BSScaleSC_TextureManager;
extern float vHk2BSScaleSC_TextureManager;
extern float vHk2BSScaleSC_m128_f32_1_TextureManager;
extern float vHk2BSScaleSC_m128_f32_2_TextureManager;

void init_bhkConvert_vHk2BSScaleSC_TextureManager()
{
	vHk2BSScaleSC_TextureManager = fHk2BSScaleSC_TextureManager;
	vHk2BSScaleSC_m128_f32_1_TextureManager = fHk2BSScaleSC_TextureManager;
	vHk2BSScaleSC_m128_f32_2_TextureManager = fHk2BSScaleSC_TextureManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TextureManager

// @f4 0x142bdcb20
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bdcb80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TextureManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TextureManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TextureManager

// @f4 0x142bdcb90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TextureManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TextureManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TextureManager

// @f4 0x142bdcba0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TextureManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TextureManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TextureManager

// @f4 0x142bdcbb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TextureManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TextureManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TextureManager

// @f4 0x142bdcbc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TextureManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TextureManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TextureManager

// @f4 0x142bdcbd0
namespace ns_atexit_TextureUpdateStage_TextureBatch {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TextureUpdateStage_TextureBatch;
void BSTextureStreamer_TextureModifyBatch_dtor(void *object);

void atexit_TextureUpdateStage_TextureBatch() { BSTextureStreamer_TextureModifyBatch_dtor(&TextureUpdateStage_TextureBatch); }
}   // namespace ns_atexit_TextureUpdateStage_TextureBatch

// @f4 0x142bdcbe0
namespace ns_atexit_TextureUpdateStage_bUseTextureUpgrade {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseTextureUpgrade:LOD".
extern SettingT<INISettingCollection> TextureUpdateStage_bUseTextureUpgrade;

// Exit-time destructor of the INI setting "bUseTextureUpgrade:LOD".  src: STRING "bUseTextureUpgrade:LOD" (the setting's key)
void DestroyINISetting_bUseTextureUpgrade_LOD()
{
    TextureUpdateStage_bUseTextureUpgrade.~SettingT();
}
}   // namespace ns_atexit_TextureUpdateStage_bUseTextureUpgrade

// @f4 0x142bdcc20
namespace ns_atexit_CellWatcher {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_CellAttachDetachEvent_vftable;
extern void* CellWatcher;

void atexit_CellWatcher()
{
    CellWatcher = &BSTEventSink_CellAttachDetachEvent_vftable;
}
}   // namespace ns_atexit_CellWatcher

// @f4 0x142bdcc30
namespace ns_atexit_DetachedCellIDA {
// src: PC_PDB_2019 0x142bdcc30
// `anonymous namespace'::`dynamic atexit destructor for 'DetachedCellIDA''
// Game/Misc/TextureManager.cpp: releases the static list of detached cell ids.

extern "C" char TextureUpdateInProgress[];
extern "C" void BSTArrayBase_dtor(void* self);   // BSTArrayBase::~BSTArrayBase
extern "C" void BSTArrayHeapAllocator_dtor(void* self);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

// A BSTArray of the engine: the heap allocator block first (data, capacity),
// then the element count of BSTArrayBase at +0x10.
template <class T, class A>
class BSTArray : public A {
public:
    BSTArrayBase base;
private:
    void DestructItems(uint32_t first, uint32_t count);
    friend void atexit_DetachedCellIDA();
};

typedef BSTArray<unsigned int, BSTArrayHeapAllocator> DetachedCellIDA;

void atexit_DetachedCellIDA()
{
    DetachedCellIDA* p = reinterpret_cast<DetachedCellIDA*>(TextureUpdateInProgress);
    int i = 1;
    do {
        --p;
        DetachedCellIDA& ids = *p;
        if (ids.data) {
            ids.DestructItems(0, ids.base.size);
            ids.Deallocate();
            ids.base.size = 0;
        }
        BSTArrayBase_dtor(&ids.base);
        BSTArrayHeapAllocator_dtor(&ids);
    } while (--i >= 0);
}
}   // namespace ns_atexit_DetachedCellIDA

// @f4 0x142bdcca0
namespace ns_atexit_UDObjects0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char BSShaderProperty_ForEachVisitor_vftable[];
extern unsigned char ProcessObjects_vftable[];
extern void* UDObjects0;
extern void* UDObjects0_at_8;

void* atexit_UDObjects0()
{
    UDObjects0 = ProcessObjects_vftable;
    UDObjects0_at_8 = BSShaderProperty_ForEachVisitor_vftable;
    return BSShaderProperty_ForEachVisitor_vftable;
}
}   // namespace ns_atexit_UDObjects0

// @f4 0x142bdccc0
namespace ns_atexit_UDObjects1 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char BSShaderProperty_ForEachVisitor_vftable[];
extern unsigned char ProcessObjects_vftable[];
extern void* UDObjects1;
extern void* UDObjects1_at_8;

void* atexit_UDObjects1()
{
    UDObjects1 = ProcessObjects_vftable;
    UDObjects1_at_8 = BSShaderProperty_ForEachVisitor_vftable;
    return BSShaderProperty_ForEachVisitor_vftable;
}
}   // namespace ns_atexit_UDObjects1

// @f4 0x142bdcce0
namespace ns_atexit_UDObjects2 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char BSShaderProperty_ForEachVisitor_vftable[];
extern unsigned char ProcessObjects_vftable[];
extern void* UDObjects2;
extern void* UDObjects2_at_8;

void* atexit_UDObjects2()
{
    UDObjects2 = ProcessObjects_vftable;
    UDObjects2_at_8 = BSShaderProperty_ForEachVisitor_vftable;
    return BSShaderProperty_ForEachVisitor_vftable;
}
}   // namespace ns_atexit_UDObjects2

// @f4 0x142bdcd00
namespace ns_atexit_UDObjects3 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char BSShaderProperty_ForEachVisitor_vftable[];
extern unsigned char ProcessObjects_vftable[];
extern void* UDObjects3;
extern void* UDObjects3_at_8;

void* atexit_UDObjects3()
{
    UDObjects3 = ProcessObjects_vftable;
    UDObjects3_at_8 = BSShaderProperty_ForEachVisitor_vftable;
    return BSShaderProperty_ForEachVisitor_vftable;
}
}   // namespace ns_atexit_UDObjects3

// @f4 0x142bdcd20
namespace ns_atexit_UDObjects4 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char BSShaderProperty_ForEachVisitor_vftable[];
extern unsigned char ProcessObjects_vftable[];
extern void* UDObjects4;
extern void* UDObjects4_at_8;

void* atexit_UDObjects4()
{
    UDObjects4 = ProcessObjects_vftable;
    UDObjects4_at_8 = BSShaderProperty_ForEachVisitor_vftable;
    return BSShaderProperty_ForEachVisitor_vftable;
}
}   // namespace ns_atexit_UDObjects4

// @f4 0x142bdcd40
namespace ns_atexit_UDObjectsDecals {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char BSShaderProperty_ForEachVisitor_vftable[];
extern unsigned char ProcessObjects_vftable[];
extern void* UDObjectsDecals;
extern void* UDObjectsDecals_at_8;

void* atexit_UDObjectsDecals()
{
    UDObjectsDecals = ProcessObjects_vftable;
    UDObjectsDecals_at_8 = BSShaderProperty_ForEachVisitor_vftable;
    return BSShaderProperty_ForEachVisitor_vftable;
}
}   // namespace ns_atexit_UDObjectsDecals

// @f4 0x142bdcd60
namespace ns_atexit_UDObjectsGrass {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char BSShaderProperty_ForEachVisitor_vftable[];
extern unsigned char ProcessObjects_vftable[];
extern void* UDObjectsGrass;
extern void* UDObjectsGrass_at_8;

void* atexit_UDObjectsGrass()
{
    UDObjectsGrass = ProcessObjects_vftable;
    UDObjectsGrass_at_8 = BSShaderProperty_ForEachVisitor_vftable;
    return BSShaderProperty_ForEachVisitor_vftable;
}
}   // namespace ns_atexit_UDObjectsGrass

// @f4 0x142bdcd80
namespace ns_atexit_UDObjectsLOD {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char BSShaderProperty_ForEachVisitor_vftable[];
extern unsigned char ProcessObjects_vftable[];
extern void* UDObjectsLOD;
extern void* UDObjectsLOD_at_8;

void* atexit_UDObjectsLOD()
{
    UDObjectsLOD = ProcessObjects_vftable;
    UDObjectsLOD_at_8 = BSShaderProperty_ForEachVisitor_vftable;
    return BSShaderProperty_ForEachVisitor_vftable;
}
}   // namespace ns_atexit_UDObjectsLOD

// @f4 0x142bdcda0
namespace ns_atexit_bDegradeDetachedTextures {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDegradeDetachedTextures:General".
extern SettingT<INISettingCollection> bDegradeDetachedTextures;

// Exit-time destructor of the INI setting "bDegradeDetachedTextures:General".  src: STRING "bDegradeDetachedTextures:General" (the setting's key)
void DestroyINISetting_bDegradeDetachedTextures_General()
{
    bDegradeDetachedTextures.~SettingT();
}
}   // namespace ns_atexit_bDegradeDetachedTextures

// @f4 0x142bdcde0
namespace ns_atexit_bForceUpdateDiffuseOnly {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bForceUpdateDiffuseOnly:General".
extern SettingT<INISettingCollection> bForceUpdateDiffuseOnly;

// Exit-time destructor of the INI setting "bForceUpdateDiffuseOnly:General".  src: STRING "bForceUpdateDiffuseOnly:General" (the setting's key)
void DestroyINISetting_bForceUpdateDiffuseOnly_General()
{
    bForceUpdateDiffuseOnly.~SettingT();
}
}   // namespace ns_atexit_bForceUpdateDiffuseOnly

// @f4 0x142bdce20
namespace ns_atexit_fTextureUpgradeDisabledMinSpeed {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fTextureUpgradeDisabledMinSpeed:General".
extern SettingT<INISettingCollection> fTextureUpgradeDisabledMinSpeed;

// Exit-time destructor of the INI setting "fTextureUpgradeDisabledMinSpeed:General".  src: STRING "fTextureUpgradeDisabledMinSpeed:General" (the setting's key)
void DestroyINISetting_fTextureUpgradeDisabledMinSpeed_General()
{
    fTextureUpgradeDisabledMinSpeed.~SettingT();
}
}   // namespace ns_atexit_fTextureUpgradeDisabledMinSpeed

// @f4 0x142bdce60
namespace ns_atexit_fUpdateTextureTime {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fUpdateTextureTime:General".
extern SettingT<INISettingCollection> fUpdateTextureTime;

// Exit-time destructor of the INI setting "fUpdateTextureTime:General".  src: STRING "fUpdateTextureTime:General" (the setting's key)
void DestroyINISetting_fUpdateTextureTime_General()
{
    fUpdateTextureTime.~SettingT();
}
}   // namespace ns_atexit_fUpdateTextureTime

// @f4 0x142bdcea0
namespace ns_atexit_iTextureDegradeDistance0 {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iTextureDegradeDistance0:General".
extern SettingT<INISettingCollection> iTextureDegradeDistance0;

// Exit-time destructor of the INI setting "iTextureDegradeDistance0:General".  src: STRING "iTextureDegradeDistance0:General" (the setting's key)
void DestroyINISetting_iTextureDegradeDistance0_General()
{
    iTextureDegradeDistance0.~SettingT();
}
}   // namespace ns_atexit_iTextureDegradeDistance0

// @f4 0x142bdcee0
namespace ns_atexit_iTextureDegradeDistance1 {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iTextureDegradeDistance1:General".
extern SettingT<INISettingCollection> iTextureDegradeDistance1;

// Exit-time destructor of the INI setting "iTextureDegradeDistance1:General".  src: STRING "iTextureDegradeDistance1:General" (the setting's key)
void DestroyINISetting_iTextureDegradeDistance1_General()
{
    iTextureDegradeDistance1.~SettingT();
}
}   // namespace ns_atexit_iTextureDegradeDistance1

// @f4 0x142bdcf20
namespace ns_atexit_iTextureUpgradeDistance0 {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iTextureUpgradeDistance0:General".
extern SettingT<INISettingCollection> iTextureUpgradeDistance0;

// Exit-time destructor of the INI setting "iTextureUpgradeDistance0:General".  src: STRING "iTextureUpgradeDistance0:General" (the setting's key)
void DestroyINISetting_iTextureUpgradeDistance0_General()
{
    iTextureUpgradeDistance0.~SettingT();
}
}   // namespace ns_atexit_iTextureUpgradeDistance0

// @f4 0x142bdcf60
namespace ns_atexit_iTextureUpgradeDistance1 {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iTextureUpgradeDistance1:General".
extern SettingT<INISettingCollection> iTextureUpgradeDistance1;

// Exit-time destructor of the INI setting "iTextureUpgradeDistance1:General".  src: STRING "iTextureUpgradeDistance1:General" (the setting's key)
void DestroyINISetting_iTextureUpgradeDistance1_General()
{
    iTextureUpgradeDistance1.~SettingT();
}
}   // namespace ns_atexit_iTextureUpgradeDistance1

// @f4 0x142bdcfa0
namespace ns_atexit_anonymous_namespace_ArchiveCacheEvent_ProcessEvent_textures {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char anonymous_namespace_ArchiveCacheEvent_ProcessEvent_textures;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_ArchiveCacheEvent_ProcessEvent_textures() { BSFixedString_dtor(&anonymous_namespace_ArchiveCacheEvent_ProcessEvent_textures); }
}   // namespace ns_atexit_anonymous_namespace_ArchiveCacheEvent_ProcessEvent_textures
