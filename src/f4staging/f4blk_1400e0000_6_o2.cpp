// src/f4staging/f4blk_1400e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFaceGenAnimationData.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>

// @f4 0x1400e60e0
namespace f4m_1400e60e0 {
// The engine's thread-local state word at .tls offset 0x9c0.  src: data in the executable
extern "C" { extern __declspec(thread) uint32_t DAT_146a8c9c0; }

// The queued-character update.  src: traced callee
extern "C" void FUN_1400e6130(void* self);

// The saved thread-local state.  src: reasoned name
struct TlsState {
    uint32_t m_uSaved;   // +0x00
};

// The queued character.  src: RTTI (QueuedCharacter)
struct QueuedCharacter {
    uint8_t m_pad000[0x40];
    uint32_t m_uField40;    // +0x40
    uint8_t m_pad044[0x2cc];
    void* m_pField310;      // +0x310
};

// Runs the update under the character's thread-local state.  src: reasoned name
void FUN_1400e60e0(QueuedCharacter* self)
{
    TlsState state;
    state.m_uSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = self->m_uField40;

    if (!self->m_pField310)
        FUN_1400e6130(self);

    DAT_146a8c9c0 = state.m_uSaved;
}
}   // namespace f4m_1400e60e0

// @f4 0x1400e6130
namespace f4m_1400e6130 {
typedef volatile long interlocked_long;

class NiAVObject;
class TESObjectREFR;
extern BSFixedString DAT_1458d4f70;

struct SmartPtr_14000ac90 {
    SmartPtr_14000ac90() : ptr(nullptr) {}
    TESObjectREFR* ptr;
};
bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);

struct RefCounted {
    void** vtable;
    uint32_t count;
};

struct REFRVTable {
    unsigned char pad[0x458];
    NiAVObject* (*get3d)(TESObjectREFR*, int);
    NiAVObject* (*getFaceRoot)(TESObjectREFR*);
};

class TESObjectREFR {
public:
    bool GetEditorDead() const;

    void** vtable;
    unsigned char pad1[0x12];
    unsigned char formType;
    unsigned char pad2[5];
    RefCounted refCounted;
};

class NiAVObject {
public:
    void* vtable;
    unsigned char pad[0x168];
    BSFaceGenAnimationData* faceGenData;
};

class BSFaceGenPendingHeadData {
public:
    void Attach(TESObjectREFR* refr);
};

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* parent, const BSFixedString& name, bool a, bool b);
};

class BSShaderProperty {
public:
    enum EShaderPropertyFlag { kFaceFlag = 0x1c, kDetailFlag = 0x36 };
    static bool SetFlagRecurse(NiAVObject* object, EShaderPropertyFlag flag, bool on, bool recurse, EShaderPropertyFlag other);
};

class QueuedCharacter {
public:
    void AttachHeadParts();

    unsigned char pad1[0x308];
    uint32_t handle;
    unsigned char pad2[0x1c];
    BSFaceGenPendingHeadData* spQueuedHead;
};

// src: PC_PDB_2019 0x1400e6130
void QueuedCharacter::AttachHeadParts()
{
    uint32_t handleValue = handle;
    SmartPtr_14000ac90 spref;
    ResolveHandle_14000ac90(&handleValue, spref);

    TESObjectREFR* refr = spref.ptr;
    if (!refr)
        return;

    if (spQueuedHead) {
        spQueuedHead->Attach(refr);

        if (refr->GetEditorDead()) {
            REFRVTable* vt = *reinterpret_cast<REFRVTable**>(refr);
            NiAVObject* faceRoot = vt->getFaceRoot(refr);
            NiAVObject* faceNode = BSUtilities::GetObjectByName(faceRoot, DAT_1458d4f70, true, true);
            if (faceNode) {
                BSFaceGenAnimationData* animation = faceNode->faceGenData;
                if (animation)
                    animation->SetDead(true, true);
            }
        }
    }

    TESObjectREFR* npc = (refr->formType == 0x41) ? refr : nullptr;
    if (npc && !npc->GetEditorDead()) {
        REFRVTable* vt = *reinterpret_cast<REFRVTable**>(npc);
        NiAVObject* propNode = vt->get3d(npc, 0);
        BSShaderProperty::SetFlagRecurse(propNode, BSShaderProperty::kFaceFlag, true, false, BSShaderProperty::kDetailFlag);
    }

    RefCounted* ref = &refr->refCounted;
    long previous = _InterlockedExchangeAdd(reinterpret_cast<interlocked_long*>(&ref->count), -1);
    if (((previous - 1) & 0x3ff) == 0) {
        void** vt = *reinterpret_cast<void***>(ref);
        reinterpret_cast<void (*)(RefCounted*)>(vt[1])(ref);
    }
}
}   // namespace f4m_1400e6130

// @f4 0x1400e64e0
namespace f4m_1400e64e0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = saved; }
    int32_t saved;
};

struct MemAccess;
class MemoryManager {
public:
    friend struct MemAccess;
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* mem, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
};
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
struct MemAccess {
    static void Update() { MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); }
};

struct BSTSmartPointerIntrusiveRefCount {};
class TESObjectREFR;
class BipedAnim {
public:
    BipedAnim(TESObjectREFR* apRef, bool b) throw();
    ~BipedAnim() throw();
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            MemAccess::Update();
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    static void operator delete(void* p) {
        if (DAT_1438cce00 != 2)
            MemAccess::Update();
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
    }
    volatile long refCount;
    char pad[0x1e58 - 4];
};

template<class T, class R>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* p);
    T* pPtr;
};

class TESObjectREFR {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87();
    virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91();
    virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123();
    virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127();
    virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131();
    virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143();
    virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147();
    virtual void v148(); virtual void v149(); virtual void v150(); virtual void v151();
    virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155();
    virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
    virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163();
    virtual void SetBiped(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& sp);
};

namespace {
// src: PC_PDB_2019 0x1400e64e0
void CreateBipedAnim(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBipedAnim, TESObjectREFR* apRef)
{
    MemoryContextScope scope(0x65);
    BipedAnim* p = 0;
    BipedAnim* old = aspBipedAnim.pPtr;
    if (old) {
        aspBipedAnim.pPtr = 0;
        if (!_InterlockedDecrement(&old->refCount)) {
            old->~BipedAnim();
            BipedAnim::operator delete(old);
        }
    }
    if (apRef) {
        p = new BipedAnim(apRef, false);
        aspBipedAnim = p;
        apRef->SetBiped(aspBipedAnim);
    }
    scope.Restore();
}
}
}   // namespace f4m_1400e64e0

// @f4 0x1400e6600
namespace f4m_1400e6600 {
// Base constructor.  src: reasoned name
extern "C" void FUN_1400e0f40(void* self, int* value, int arg);

extern "C" uint32_t DAT_145aa4390;
// QueuedPlayer vtables.  src: RTTI
extern "C" char DAT_142c55218[];
extern "C" char DAT_142c55300[];

// Queued player object.  src: RTTI
struct QueuedPlayer {
    void** vtable;      // +0
    char pad008[0x58];
    void* field60;      // +0x60
    char pad068[0x2c0];
    uint64_t field328;  // +0x328
    uint64_t field330;  // +0x330
};

// Constructs the queued player.  src: reasoned name
QueuedPlayer* FUN_1400e6600(QueuedPlayer* self, int arg)
{
    int value = DAT_145aa4390;
    FUN_1400e0f40(self, &value, arg);

    self->field328 = 0;
    void**& vt = self->vtable;
    void*& v2 = self->field60;
    vt = (void**)DAT_142c55218;
    v2 = DAT_142c55300;
    self->field330 = 0;
    return self;
}
}   // namespace f4m_1400e6600

// @f4 0x1400e6660
namespace f4m_1400e6660 {
struct ModelRequest;
struct ModelPointer;
struct ResourceScope
{
    bool permitLoading;
    bool permitMutation;
};

struct StringEntry;
struct FixedString
{
    StringEntry* entry;
};

struct ModelLoadOptions
{
    uint64_t mode;
    uint8_t loadGeometry : 1;
    uint8_t shareGeometry : 1;
    uint8_t loadTextures : 1;
    uint8_t loadMaterials : 1;
    uint8_t loadAnimation : 1;
    uint8_t loadCollision : 1;

    ModelLoadOptions()
        : mode(3), loadGeometry(1), shareGeometry(0), loadTextures(1),
          loadMaterials(1), loadAnimation(1), loadCollision(1)
    {}
};

struct ModelLoader
{
    int32_t AllocationContext() const
    {
        return *reinterpret_cast<const int32_t*>(reinterpret_cast<const char*>(this) + 0x40);
    }

    uint32_t RequestKind() const
    {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + 0x308);
    }

    ModelPointer& Model()
    {
        return *reinterpret_cast<ModelPointer*>(reinterpret_cast<char*>(this) + 0x330);
    }

    void FUN_1400e6660();
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern ModelRequest* DAT_145aa4388;
extern uint32_t DAT_145aa4390;

void FUN_140ec2130(ResourceScope* scope, bool permitLoading, bool permitMutation);
void FUN_140ec2180(ResourceScope* scope);
void FUN_1400e6250(ModelLoader* loader);
void FUN_141b41ca0(FixedString* name);
void FUN_141b41e60(FixedString* name);
const char* FUN_141b41fe0(const FixedString* name);
bool FUN_140ea6650(ModelRequest* request, FixedString* path);
uint32_t FUN_141c8de20(const char* path, ModelPointer* model,
                      const ModelLoadOptions* options, uint32_t priority);

struct AllocationContextScope
{
    int32_t previous;


    void Enter(int32_t next)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = next;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

void ModelLoader::FUN_1400e6660()
{
    AllocationContextScope allocation;
    allocation.Enter(AllocationContext());

    ResourceScope resources;
    FUN_140ec2130(&resources, true, false);
    FUN_1400e6250(this);

    if (RequestKind() == DAT_145aa4390)
    {
        FixedString path;
        FUN_141b41ca0(&path);
        if (FUN_140ea6650(DAT_145aa4388, &path))
        {
            ModelLoadOptions options;
            FUN_141c8de20(FUN_141b41fe0(&path), &Model(), &options, 1);
        }
        FUN_141b41e60(&path);
    }

    FUN_140ec2180(&resources);
    allocation.Leave();
}
}   // namespace f4m_1400e6660

// @f4 0x1400e6740
namespace f4m_1400e6740 {
// The thread-local value at TLS offset 0x9c0.  src: reasoned name
extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;

extern "C" void FUN_1400e5fe0(void* self);

struct Self
{
    char pad000[0x40];
    unsigned int m_u40;
};

void FUN_1400e6740(Self* self)
{
    unsigned int old = DAT_146a8c9c0;
    DAT_146a8c9c0 = self->m_u40;
    FUN_1400e5fe0(self);
    DAT_146a8c9c0 = old;
}
}   // namespace f4m_1400e6740

// @f4 0x1400e6790
namespace f4m_1400e6790 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1400e6790()
{
}
}   // namespace f4m_1400e6790

// @f4 0x1400e6820
namespace f4m_1400e6820 {
extern void* DAT_1458d0880;

void* FUN_1400f08f0();
void FUN_140679c10(void*);
void FUN_140d3b7d0();
void FUN_140d54180(void*, int);

void FUN_1400e6820()
{
    FUN_140d3b7d0();
    FUN_140d54180(FUN_1400f08f0(), 0);
    if (DAT_1458d0880 != 0) {
        FUN_140679c10(DAT_1458d0880);
    }
}
}   // namespace f4m_1400e6820

// @f4 0x1400e6860
namespace f4m_1400e6860 {
extern void* DAT_1458d0888;

void* FUN_1400f08f0();
void FUN_14018c8b0(void*);
void FUN_140d54180(void*, int);

void FUN_1400e6860()
{
    FUN_14018c8b0(DAT_1458d0888);
    FUN_140d54180(FUN_1400f08f0(), 0);
}
}   // namespace f4m_1400e6860

// @f4 0x1400e6890
namespace f4m_1400e6890 {
struct BSReadWriteLock {
    void LockForRead();   // 0x141b10930
    void UnlockRead();    // 0x141b10bf0
};

struct ModelLoaderStats {
    char pad0[0x135c];
    volatile uint32_t countA;
    char pad1[0x28];
    volatile uint32_t countB;
};

struct ModelLoader {
    char pad0[0x44];
    uint32_t added;
    uint32_t removed;
    char pad1[0x1c];
    BSReadWriteLock lock;
    char pad2[0x1297];
    ModelLoaderStats* stats;
};

extern ModelLoader* DAT_1458cee90;

struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* l) : pLock(l) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

inline unsigned int CountLoaded()
{
    ModelLoader* loader = DAT_1458cee90;
    BSAutoReadLock guard(&loader->lock);
    return loader->added - loader->removed;
}

inline unsigned int CountStats()
{
    ModelLoaderStats* s = DAT_1458cee90->stats;
    return s->countB + s->countA;
}

// src: PC_PDB_2019 0x1400e6890
unsigned int GetExternalCountCallback()
{
    return CountStats() + CountLoaded();
}
}   // namespace f4m_1400e6890

// @f4 0x1400e6910
namespace f4m_1400e6910 {
extern "C" {
extern uint8_t* DAT_1458cee90;
void FUN_141ca2240(void* worker);
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(
    void* handle, unsigned long milliseconds, int alertable);
}

// src: reasoned name
void WaitForWorkerThread()
{
    uint8_t* worker = *reinterpret_cast<uint8_t**>(DAT_1458cee90 + 0x1300);
    uint32_t threadId = *reinterpret_cast<uint32_t*>(worker + 0x40);
    if (threadId != GetCurrentThreadId()) {
        FUN_141ca2240(worker);
        WaitForSingleObjectEx(*reinterpret_cast<void**>(worker + 0x1380), 0xffffffffUL, 0);
    }
}
}   // namespace f4m_1400e6910

// @f4 0x1400e6970
namespace f4m_1400e6970 {
extern "C" {
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) int __stdcall SetEvent(void* eventHandle);
void FUN_141ca2240(void* worker);
extern uint8_t* DAT_1458cee90;
}

// src: reasoned name
void SignalWorkerFromOtherThread()
{
    uint8_t* worker = *reinterpret_cast<uint8_t**>(DAT_1458cee90 + 0x1300);
    uint32_t workerThreadId = *reinterpret_cast<uint32_t*>(worker + 0x40);
    if (workerThreadId != GetCurrentThreadId()) {
        FUN_141ca2240(worker);
        SetEvent(*reinterpret_cast<void**>(worker + 0x1380));
    }
}
}   // namespace f4m_1400e6970

// @f4 0x1400e69c0
namespace f4m_1400e69c0 {
enum SEX { SEX_MALE = 0, SEX_FEMALE = 1 };

class TESForm
{
public:
    virtual ~TESForm();
    char pad08[0x1a - 8];
    uint8_t formType;               // 0x1a
};

class TESModel
{
public:
    virtual ~TESModel();
};

class BGSModelMaterialSwap : public TESModel
{
public:
    virtual ~BGSModelMaterialSwap();
};

class TESBipedModelForm
{
public:
    virtual ~TESBipedModelForm();
    BGSModelMaterialSwap* GetWorldTESModel(SEX aeSex);
};

class TESBoundObject : public TESForm
{
public:
    char pad20[0x2d0 - 0x20];
    TESModel* firstPersonModel;     // 0x2d0
};

class TESNPC : public TESForm
{
public:
    SEX GetSex();
};

class TESObjectREFR : public TESForm
{
public:
    TESForm* GetOwner() const;
    char pad20[0xe0 - 0x20];
    TESBoundObject* pBaseObject;    // 0xe0
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual TESModel* GetModel();       // 0x480
};

// src: PC_PDB_2019 0x1400e69c0
TESModel* FUN_1400e69c0(TESBoundObject* apBoundObject, TESObjectREFR* apQueuedForRef, bool aUse1stPersonModelIfAvailable)
{
    TESModel* result = 0;
    if (apBoundObject)
    {
        if (aUse1stPersonModelIfAvailable && apBoundObject->formType == 0x2b)
            result = apBoundObject->firstPersonModel;
        else if (apQueuedForRef && apQueuedForRef->pBaseObject == apBoundObject)
            result = apQueuedForRef->GetModel();
        if (!result)
        {
            result = dynamic_cast<TESModel*>(apBoundObject);
            if (!result)
            {
                TESBipedModelForm* biped = dynamic_cast<TESBipedModelForm*>(apBoundObject);
                if (biped)
                {
                    SEX sex = SEX_MALE;
                    if (apQueuedForRef)
                    {
                        TESForm* owner = apQueuedForRef->GetOwner();
                        if (owner && owner->formType == 0x2d)
                            sex = ((TESNPC*)owner)->GetSex();
                    }
                    result = biped->GetWorldTESModel(sex);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400e69c0

// @f4 0x1400e6ad0
namespace f4m_1400e6ad0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400e6ad0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400e6ad0

// @f4 0x1400e6b50
namespace f4m_1400e6b50 {
extern void* DAT_1458d08a0;

void FUN_1400f2d90(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400e6b50(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_1400f2d90(static_cast<char*>(DAT_1458d08a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400e6b50

// @f4 0x1400e6bd0
namespace f4m_1400e6bd0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400e6bd0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400e6bd0

// @f4 0x1400e6c50
namespace f4m_1400e6c50 {
extern void* DAT_1458d08a8;

void FUN_1400f2bb0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400e6c50(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_1400f2bb0(static_cast<char*>(DAT_1458d08a8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400e6c50

// @f4 0x1400e6ce0
namespace f4m_1400e6ce0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400e6ce0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1400e6ce0

// @f4 0x1400e6d30
namespace f4m_1400e6d30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400e6d30(ManagedObject* const& object)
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
}   // namespace f4m_1400e6d30

// @f4 0x1400e6db0
namespace f4m_1400e6db0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void FUN_1400ee940(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400e6db0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee940(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1400e6db0

// @f4 0x1400e6e00
namespace f4m_1400e6e00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void FUN_1400ee940(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400e6e00(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee940(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1400e6e00

// @f4 0x1400e6ec0
namespace f4m_1400e6ec0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1400e6ec0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1400e6ec0

// @f4 0x1400e6ee0
namespace f4m_1400e6ee0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1400e6ee0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1400e6ee0

// @f4 0x1400e6f30
namespace f4m_1400e6f30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void FUN_1400ee8d0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400e6f30(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee8d0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1400e6f30

// @f4 0x1400e6f80
namespace f4m_1400e6f80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void FUN_1400ee8d0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400e6f80(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee8d0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1400e6f80
