// src/f4staging/f4blk_1428e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include "MemoryManager.h"
#include <stdlib.h>

// @f4 0x1428e01c0
namespace f4m_1428e01c0 {
// Returns argument 1 unchanged.
int FUN_1428e01c0(int value) { return value; }
}   // namespace f4m_1428e01c0

// @f4 0x1428e01d0
namespace f4m_1428e01d0 {
// Keeps only the 4-bit field at bit 13 when it is 9 or 10; other values pass unchanged.
uint32_t FUN_1428e01d0(uint32_t flags)
{
    uint32_t field = (flags >> 13) & 0xF;
    if (field - 9 <= 1) {
        return field << 13;
    }
    return flags;
}
}   // namespace f4m_1428e01d0

// @f4 0x1428e01f0
namespace f4m_1428e01f0 {
int FUN_1428e01f0(void* self) { return 26; }
}   // namespace f4m_1428e01f0

// @f4 0x1428e0200
namespace f4m_1428e0200 {
void* FUN_1428e0200(void** self) { *self = NULL; return self; }
}   // namespace f4m_1428e0200

// @f4 0x1428e0220
namespace f4m_1428e0220 {
// FUN_1428e0220: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_1428e0220 {
public:
    virtual ~Inner_1428e0220();
};

struct Object_1428e0220 {
    Inner_1428e0220* object;  // 00

    void FUN_1428e0220();
};

void Object_1428e0220::FUN_1428e0220()
{
    delete object;
    object = 0;
}
}   // namespace f4m_1428e0220

// @f4 0x1428e0250
namespace f4m_1428e0250 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void* FUN_1428e0370(void* self, void* a, void* b);
extern "C" void FUN_141b15a30(void* self, uint32_t a, const char* name);
extern "C" void FUN_141b15ba0(void* self, uint32_t a);
extern "C" void FUN_141b15bc0(void* self, const char* name);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long count, long* prev);

extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_1428e0250 {
    uint8_t unk00[0x50];
    void* semaphore;
    uint8_t unk58[0x19];
    uint8_t unk71;
};

extern "C" bool FUN_1428e0250(void** self, void* a, void* b)
{
    void* rbx = *self;
    if (rbx == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x78, 0, 0);
        if (mem != nullptr) {
            rbx = FUN_1428e0370(mem, a, b);
        } else {
            rbx = nullptr;
        }
        FUN_141b15a30(rbx, 0x4000, "Directory Monitor");
        FUN_141b15ba0(rbx, 0xFFFFFFFFU);
        FUN_141b15bc0(rbx, "Directory Monitor");
        *self = rbx;
    }
    Cls_1428e0250* obj = static_cast<Cls_1428e0250*>(rbx);
    if (obj->unk71 != 0) {
        ReleaseSemaphore(obj->semaphore, 1, nullptr);
    }
    return false;
}
}   // namespace f4m_1428e0250

// @f4 0x1428e0330
namespace f4m_1428e0330 {
struct Object_1428e0520 {
    char pad00[0x50];
    HANDLE done;     // 50
    HANDLE start;    // 58
    char pad60[0x11];
    bool running;    // 71
};

// Signals the held worker to start and waits until it is done.
void FUN_1428e0330(Object_1428e0520** holder)
{
    Object_1428e0520* object = *holder;
    if (object) {
        object->running = true;
        ReleaseSemaphore(object->start, 1, 0);
        WaitForSingleObject(object->done, INFINITE);
        object->running = false;
    }
}
}   // namespace f4m_1428e0330

// @f4 0x1428e0370
namespace f4m_1428e0370 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    uint8_t m70;
    uint8_t m70_hi; // +0x70
};

extern unsigned char DAT_1430a0668[];
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(int, int, int, int);
void FUN_141b15980(void*, void*, void*);

void* FUN_1428e0370(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b15980(apArg1, apArg2, apArg3);
    apArg1->m0 = DAT_1430a0668;
    apArg1->m50 = CreateSemaphoreA(0, 0, 0 + 1, 0);
    (&apArg1->m58)[0] = CreateSemaphoreA(0, 0, 0 + 1, 0);
    apArg1->m60 = apArg3;
    apArg1->m68 = apArg2;
    apArg1->m70 = 0x0; apArg1->m70_hi = 0x1;
    return apArg1;
}
}   // namespace f4m_1428e0370

// @f4 0x1428e03f0
namespace f4m_1428e03f0 {
extern "C" void* DAT_1430a0668;
extern "C" void* DAT_142c17508;
extern "C" void FUN_141b159c0(void* self);

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

struct BSDirectoryMonitorThread_1428e03f0 {
    void* vtable;
    uint8_t unk08[0x48];
    void* handle50;
    void* handle58;
    uint64_t unk60;
    uint8_t unk68[0x8];
    uint8_t flag70;
};

extern "C" void FUN_1428e03f0(BSDirectoryMonitorThread_1428e03f0* self)
{
    self->flag70 = 1;
    self->vtable = &DAT_1430a0668;
    self->unk60 = 0;
    CloseHandle(self->handle58);
    CloseHandle(self->handle50);
    FUN_141b159c0(self);
}
}   // namespace f4m_1428e03f0

// @f4 0x1428e0430
namespace f4m_1428e0430 {
// BSDirectoryMonitorThread vftable  // src: RTTI
extern const unsigned char DAT_1430a0668[];
extern unsigned char DAT_1438cc980[];   // MemoryManager::cbuffer
extern unsigned int DAT_1438cce00;      // MemoryManager::uiinitFence

// BSThread::~BSThread  // src: PDB 1.10.155
extern void FUN_141b159c0(void* pThread);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f450(void* cbuffer, unsigned int* pInitFence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern void FUN_141b0f2e0(void* cbuffer, void* pMemory, bool bZero);

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

// A counting semaphore is its kernel handle.  // src: PDB 1.10.155
struct BSSemaphore {
    void* hSemaphore;
};

// src: PDB 1.10.155
struct BSDirectoryMonitorThread {
    const unsigned char* __vftable;  // 0x00
    unsigned char base[0x48];        // 0x08 BSThread state
    BSSemaphore SuspendSema;         // 0x50
    BSSemaphore SuspendedSema;       // 0x58
    void* pReceiver;                 // 0x60
    const char* pDirectoryPath;      // 0x68
    bool bExit;                      // 0x70
    bool bSuspended;                 // 0x71
};

// BSDirectoryMonitorThread::`scalar deleting destructor'  // src: PDB 1.10.155
void* FUN_1428e0430(BSDirectoryMonitorThread* self, int shouldDelete)
{
    self->bExit = true;
    self->pReceiver = nullptr;
    self->__vftable = DAT_1430a0668;
    CloseHandle(self->SuspendedSema.hSemaphore);
    CloseHandle(self->SuspendSema.hSemaphore);
    FUN_141b159c0(self);
    if ((shouldDelete & 1) != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1428e0430

// @f4 0x1428e04c0
namespace f4m_1428e04c0 {
void FUN_141b15a30(void* thread, uint32_t stackSize, const char* name);
void FUN_141b15ba0(void* thread, int32_t processor);
void FUN_141b15bc0(void* thread, const char* name);

// Creates the "Directory Monitor" thread (16 KB stack) and starts it.
bool FUN_1428e04c0(void* thread)
{
    FUN_141b15a30(thread, 0x4000, "Directory Monitor");
    FUN_141b15ba0(thread, -1);
    FUN_141b15bc0(thread, "Directory Monitor");
    return true;
}
}   // namespace f4m_1428e04c0

// @f4 0x1428e0520
namespace f4m_1428e0520 {
struct Object_1428e0520 {
    char pad00[0x50];
    HANDLE done;     // 50
    HANDLE start;    // 58
    char pad60[0x11];
    bool running;    // 71
};

// Signals the worker to start and waits until it is done.
void FUN_1428e0520(Object_1428e0520* object)
{
    object->running = true;
    ReleaseSemaphore(object->start, 1, 0);
    WaitForSingleObject(object->done, INFINITE);
    object->running = false;
}
}   // namespace f4m_1428e0520

// @f4 0x1428e0560
namespace f4m_1428e0560 {
// src: PC_PDB_2019 (BSDirectoryMonitor::NotificationReceiver; the virtual's name is reasoned: slot 1, called with the
// changed file's path)
class BSDirectoryMonitor
{
public:
    class NotificationReceiver
    {
    public:
        virtual ~NotificationReceiver();
        virtual void OnFileModified(const char* apPath);
    };
};

// src: PC_PDB_2019 (BSSemaphore, 8 bytes)
class BSSemaphore
{
public:
    void* hSemaphore;
};

// src: PC_PDB_2019 (BSThread, 0x50 bytes; only ThreadProc's slot is used here, the rest of the layout is unknown)
class BSThread
{
public:
    virtual ~BSThread();
    virtual unsigned int ThreadProc() = 0;

    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
};

// src: PC_PDB_2019 (BSDirectoryMonitorThread layout)
class BSDirectoryMonitorThread : public BSThread
{
public:
    virtual unsigned int ThreadProc();

    BSSemaphore SuspendSema;
    BSSemaphore SuspendedSema;
    BSDirectoryMonitor::NotificationReceiver* pReceiver;
    const char* pDirectoryPath;
    bool bExit;
    bool bSuspended;
};

// The spin-then-sleep wait (as in the verified 0x1427af460 and 0x1424ac560).
// Q14: the counter in this object, not a plain local: with a plain local this, the counter, the buffer and the entry
// pointer rotate through rbp/rbx/rdi/rsi.
struct SpinWait
{
    unsigned int uiSleepCount;

    SpinWait() : uiSleepCount(0) {}

    void Wait()
    {
        if (uiSleepCount < 10000)
        {
            ++uiSleepCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

// src: PC_PDB_2019 0x1428e0560
unsigned int BSDirectoryMonitorThread::ThreadProc()
{
    if (!pReceiver)
        return 0;
    SpinWait spinWait;
    HANDLE hDirectory = CreateFileA(pDirectoryPath, FILE_LIST_DIRECTORY, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL);
    if (hDirectory == INVALID_HANDLE_VALUE)
        return 0;
    FILE_NOTIFY_INFORMATION* pBuffer =
        static_cast<FILE_NOTIFY_INFORMATION*>(MemoryManager::Instance().Allocate(0x4000, 0, false));
    DWORD dwbytesReturned = 0;
    while (!bExit)
    {
        if (ReadDirectoryChangesW(hDirectory, pBuffer, 0x4000, TRUE, FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE, &dwbytesReturned, NULL, NULL))
        {
            FILE_NOTIFY_INFORMATION* pInfo;
            do
            {
                pInfo = pBuffer;
                if (pInfo->Action == FILE_ACTION_ADDED || pInfo->Action == FILE_ACTION_MODIFIED || pInfo->Action == FILE_ACTION_RENAMED_NEW_NAME)
                {
                    char mbPath[1024];
                    pInfo->FileName[pInfo->FileNameLength / sizeof(wchar_t)] = 0;
                    wcstombs(mbPath, pInfo->FileName, sizeof(mbPath));
                    pReceiver->OnFileModified(mbPath);
                }
                pBuffer = reinterpret_cast<FILE_NOTIFY_INFORMATION*>(reinterpret_cast<char*>(pBuffer) + pBuffer->NextEntryOffset);
            } while (pInfo->NextEntryOffset > 0);
        }
        spinWait.Wait();
    }
    MemoryManager::Instance().Deallocate(pBuffer, false);
    CloseHandle(hDirectory);
    return 0;
}
}   // namespace f4m_1428e0560

// @f4 0x1428e0740
namespace f4m_1428e0740 {
extern uint8_t DAT_1461e0900;
void* FUN_141d0ba30(void*);

void* FUN_1428e0740(void) {
    return FUN_141d0ba30(&DAT_1461e0900);
}
}   // namespace f4m_1428e0740

// @f4 0x1428e0760
namespace f4m_1428e0760 {
void FUN_141d26960(unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

void FUN_1428e0760(void*, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6)
{
	FUN_141d26960((unsigned int)auiArg1, auiArg6, auiArg2, auiArg3, auiArg4, 0, 0, 0, 0, auiArg5, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_1428e0760

// @f4 0x1428e07d0
namespace f4m_1428e07d0 {
class BSShaderResourceManager;

void* FUN_141d26960(uint32_t a, void* b, uint32_t c, void* p4, void* p5, void* p6, void* p7, void* p8, void* p9, void* p10, void* p11, void* p12, void* p13, void* p14, void* p15, bool p16);  // the renderer's creation call behind this slot

// src: RTTI (slot 1 of BSShaderResourceManager's vtable); the function's name is not known. It forwards all its
// arguments to FUN_141d26960 unchanged.
void* FUN_1428e07d0(BSShaderResourceManager* manager, uint32_t a, void* b, uint32_t c, void* p4, void* p5, void* p6, void* p7, void* p8, void* p9, void* p10, void* p11, void* p12, void* p13, void* p14, void* p15, bool p16)
{
    return FUN_141d26960(a, b, c, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}
}   // namespace f4m_1428e07d0

// @f4 0x1428e08a0
namespace f4m_1428e08a0 {
extern uint8_t DAT_1461e0900;
void* FUN_141d0be10(void*);

void* FUN_1428e08a0(void) {
    return FUN_141d0be10(&DAT_1461e0900);
}
}   // namespace f4m_1428e08a0

// @f4 0x1428e08c0
namespace f4m_1428e08c0 {
void FUN_141d27060(int a, int b, void* c, int d, void* e, void* f, void* g, void* h, void* i, void* j, void* k,
                   void* l, void* m, void* n, void* o, void* p);

// src: reasoned name (forwards every argument but the first to the worker)
void FUN_1428e08c0(void* owner, int a, int b, void* c, int d, void* e, void* f, void* g, void* h, void* i, void* j,
                   void* k, void* l, void* m, void* n, void* o, void* p)
{
    FUN_141d27060(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p);
}
}   // namespace f4m_1428e08c0

// @f4 0x1428e0990
namespace f4m_1428e0990 {
extern uint8_t DAT_1461e0900;
void* FUN_141d0c5c0(void*);

void* FUN_1428e0990(void) {
    return FUN_141d0c5c0(&DAT_1461e0900);
}
}   // namespace f4m_1428e0990

// @f4 0x1428e09b0
namespace f4m_1428e09b0 {
extern uint8_t DAT_1461e0900;
void* FUN_141d0c5d0(void*);

void* FUN_1428e09b0(void) {
    return FUN_141d0c5d0(&DAT_1461e0900);
}
}   // namespace f4m_1428e09b0

// @f4 0x1428e09d0
namespace f4m_1428e09d0 {
class BSShaderResourceManager;

void* FUN_141d26d40(uint32_t a, uint32_t b, void* c, void* d, void* e, void* f, void* g, void* h, void* i, void* j, void* k,
                    void* l, void* m, void* n, void* o, void* p);  // the renderer's creation call behind this slot

// src: RTTI (slot 9 of BSShaderResourceManager's vtable); the function's name is not known. It forwards its
// arguments to FUN_141d26d40 in that call's order, with the parameters this slot does not take left at 0.
void* FUN_1428e09d0(BSShaderResourceManager* manager, uint32_t a, uint32_t b, void* d, void* e, void* f, void* k, void* c)
{
    return FUN_141d26d40(a, b, c, d, e, f, 0, 0, 0, 0, k, 0, 0, 0, 0, 0);
}
}   // namespace f4m_1428e09d0

// @f4 0x1428e0a60
namespace f4m_1428e0a60 {
// The worker that performs the operation with the forwarded arguments.
void FUN_141d26d40(uint32_t a1, uint32_t a2, void* a3, uint32_t a4,
                   uint64_t a5, uint64_t a6, uint64_t a7, uint64_t a8,
                   uint64_t a9, uint64_t a10, uint64_t a11, uint64_t a12,
                   uint64_t a13, uint64_t a14, uint64_t a15, uint64_t a16);

// Forwards the operation's arguments to the worker.
void FUN_1428e0a60(uint32_t a1, uint32_t a2, uint32_t a3, void* a4,
                   uint32_t a5,
                   uint64_t a6, uint64_t a7, uint64_t a8, uint64_t a9,
                   uint64_t a10, uint64_t a11, uint64_t a12, uint64_t a13,
                   uint64_t a14, uint64_t a15, uint64_t a16, uint64_t a17)
{
    FUN_141d26d40(a2, a3, a4, a5,
                  a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17);
}
}   // namespace f4m_1428e0a60

// @f4 0x1428e0b30
namespace f4m_1428e0b30 {
extern uint8_t DAT_1461e0900;
void* FUN_141d0ce60(void*);

void* FUN_1428e0b30(void) {
    return FUN_141d0ce60(&DAT_1461e0900);
}
}   // namespace f4m_1428e0b30

// @f4 0x1428e0b50
namespace f4m_1428e0b50 {
extern uint8_t DAT_1461e0900;
void* FUN_141d0ce70(void*);

void* FUN_1428e0b50(void) {
    return FUN_141d0ce70(&DAT_1461e0900);
}
}   // namespace f4m_1428e0b50

// @f4 0x1428e0b70
namespace f4m_1428e0b70 {
struct Node_1428e0b70;
struct Leaf_1428e0b70;

class Object_1428e0b70 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_1428e0b70* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual Leaf_1428e0b70* unk50();
};

struct Node_1428e0b70 {
    uint8_t unk00[0x128];
    Object_1428e0b70** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

struct Leaf_1428e0b70 {
    uint8_t unk00[0x140];
    void* unk140;                   
};

class Visitor_1428e0b70 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(Node_1428e0b70* node, void* arg);
};

void* FUN_141d28150(Leaf_1428e0b70* leaf, void* arg);

void FUN_1428e0b70(Visitor_1428e0b70* visitor, Node_1428e0b70* node, void* arg)
{
    for (uint32_t i = 0; i < node->count; ++i) {
        Object_1428e0b70* child = node->children[i];
        if (!child)
            continue;

        Node_1428e0b70* childNode = child->unk20();
        Leaf_1428e0b70* childLeaf = child->unk50();

        if (childNode) {
            visitor->unk60(childNode, arg);
        } else if (childLeaf && childLeaf->unk140 != 0) {
            void** vtable = *(void***)node;
            void* result = FUN_141d28150(childLeaf, arg);
            ((void (*)(Node_1428e0b70*, uint32_t, void*))vtable[0x208 / 8])(node, i, result);
        }
    }
}
}   // namespace f4m_1428e0b70

// @f4 0x1428e0c40
namespace f4m_1428e0c40 {
// src: PC_PDB_2019 void BSShaderResourceManager::ApplyMaterials(NiAVObject*) (bsshaderresourcemanager.cpp:134, vtable slot 13)
struct BSShaderData {
    static void ApplyMaterials(void* object);
};

struct BSShaderResourceManager {
    void ApplyMaterials(void* object);
};

void BSShaderResourceManager::ApplyMaterials(void* object)
{
    BSShaderData::ApplyMaterials(object);
}
}   // namespace f4m_1428e0c40

// @f4 0x1428e0c50
namespace f4m_1428e0c50 {
extern uint8_t DAT_1461e0900;
void* FUN_141d0bf80(void*);

void* FUN_1428e0c50(void) {
    return FUN_141d0bf80(&DAT_1461e0900);
}
}   // namespace f4m_1428e0c50

// @f4 0x1428e0c70
namespace f4m_1428e0c70 {
class BSShaderResourceManager;

int FUN_1428e0c70(const BSShaderResourceManager*)
{
    return 0;
}
}   // namespace f4m_1428e0c70

// @f4 0x1428e0c80
namespace f4m_1428e0c80 {
class BSShaderResourceManager;

void FUN_1428e0c80(BSShaderResourceManager*)
{
}
}   // namespace f4m_1428e0c80

// @f4 0x1428e0c90
namespace f4m_1428e0c90 {
class BSShaderResourceManager;

void FUN_1428e0c90(BSShaderResourceManager*)
{
}
}   // namespace f4m_1428e0c90

// @f4 0x1428e0ca0
namespace f4m_1428e0ca0 {
class BSShaderResourceManager;

void* FUN_141d27340(uint32_t a, void* b, uint32_t c, void* p4, void* p5, void* p6, void* p7, void* p8, void* p9, void* p10, void* p11, void* p12, void* p13, void* p14, void* p15);  // the renderer's creation call behind this slot

// src: RTTI (slot 18 of BSShaderResourceManager's vtable); the function's name is not known. It forwards all its
// arguments to FUN_141d27340 unchanged.
void* FUN_1428e0ca0(BSShaderResourceManager* manager, uint32_t a, void* b, uint32_t c, void* p4, void* p5, void* p6, void* p7, void* p8, void* p9, void* p10, void* p11, void* p12, void* p13, void* p14, void* p15)
{
    return FUN_141d27340(a, b, c, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15);
}
}   // namespace f4m_1428e0ca0

// @f4 0x1428e0d70
namespace f4m_1428e0d70 {
// The worker that performs the operation with the forwarded arguments.
void FUN_141d27610(uint32_t a1, uint32_t a2, void* a3, uint32_t a4,
                   uint64_t a5, uint64_t a6, uint64_t a7, uint64_t a8,
                   uint64_t a9, uint64_t a10, uint64_t a11, uint64_t a12,
                   uint64_t a13, uint64_t a14, uint64_t a15, uint64_t a16);

// Forwards the operation's arguments to the worker.
void FUN_1428e0d70(uint32_t a1, uint32_t a2, uint32_t a3, void* a4,
                   uint32_t a5,
                   uint64_t a6, uint64_t a7, uint64_t a8, uint64_t a9,
                   uint64_t a10, uint64_t a11, uint64_t a12, uint64_t a13,
                   uint64_t a14, uint64_t a15, uint64_t a16, uint64_t a17)
{
    FUN_141d27610(a2, a3, a4, a5,
                  a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17);
}
}   // namespace f4m_1428e0d70

// @f4 0x1428e0e40
namespace f4m_1428e0e40 {
extern uint8_t DAT_1461e0900;
void* FUN_141d0d170(void*);

void* FUN_1428e0e40(void) {
    return FUN_141d0d170(&DAT_1461e0900);
}
}   // namespace f4m_1428e0e40

// @f4 0x1428e0e60
namespace f4m_1428e0e60 {
class BSShaderResourceManager;

void* FUN_141d27610(uint32_t a, uint32_t b, void* c, void* d, void* e, void* f, void* g, void* h, void* i, void* j, void* k,
                    void* l, void* m, void* n, void* o, void* p);  // the renderer's creation call behind this slot

// src: RTTI (slot 19 of BSShaderResourceManager's vtable); the function's name is not known. It forwards its
// arguments to FUN_141d27610 in that call's order, with the parameters this slot does not take left at 0.
void* FUN_1428e0e60(BSShaderResourceManager* manager, uint32_t a, uint32_t b, void* d, void* e, void* f, void* k, void* c)
{
    return FUN_141d27610(a, b, c, d, e, f, 0, 0, 0, 0, k, 0, 0, 0, 0, 0);
}
}   // namespace f4m_1428e0e60

// @f4 0x1428e0ef0
namespace f4m_1428e0ef0 {
extern uint8_t DAT_1461e0900;
void* FUN_141d0d0f0(void*);

void* FUN_1428e0ef0(void) {
    return FUN_141d0d0f0(&DAT_1461e0900);
}
}   // namespace f4m_1428e0ef0

// @f4 0x1428e0f10
namespace f4m_1428e0f10 {
extern uint8_t DAT_1461e0900;
void* FUN_141d0d100(void*);

void* FUN_1428e0f10(void) {
    return FUN_141d0d100(&DAT_1461e0900);
}
}   // namespace f4m_1428e0f10

// @f4 0x1428e0f30
namespace f4m_1428e0f30 {
extern uint8_t DAT_1461e0900;
void* FUN_141d0d4b0(void*);

void* FUN_1428e0f30(void) {
    return FUN_141d0d4b0(&DAT_1461e0900);
}
}   // namespace f4m_1428e0f30

// @f4 0x1428e0f50
namespace f4m_1428e0f50 {
extern uint8_t DAT_1461e0900;
void* FUN_141d0d4c0(void*);

void* FUN_1428e0f50(void) {
    return FUN_141d0d4c0(&DAT_1461e0900);
}
}   // namespace f4m_1428e0f50

// @f4 0x1428e0f70
namespace f4m_1428e0f70 {
struct Resource_1428e0f70
{
    char pad00[0x3d];
    uint8_t value;              // 0x3d
};

struct Request_1428e0f70
{
    char pad00[0x18];
    uint32_t flags;             // 0x18
    char pad1c[0x30 - 0x1c];
    char name[8];               // 0x30
    Resource_1428e0f70* resource; // 0x38
    uint8_t priority;           // 0x40
    uint8_t pad41;
    uint8_t options;            // 0x42

    bool IsPinned() const { return (flags >> 6) & 1; }
};

struct Temp_FUN_141b93a00;
Temp_FUN_141b93a00* FUN_141b93840(Temp_FUN_141b93a00* self, void* name, bool flag, void* extra) throw();

// A temporary object; its destructor is FUN_141b93a00.
struct Temp_FUN_141b93a00
{
    ~Temp_FUN_141b93a00() throw();

    char data[0x30];
};

extern char DAT_1461e0900;
void FUN_141d35ac0(void* manager, uint8_t value) throw();
Resource_1428e0f70* FUN_141d0ec70(void* manager, Temp_FUN_141b93a00* temp, bool a, bool b, bool c) throw();
bool FUN_141d363a0(void* manager, Resource_1428e0f70* resource) throw();

class BSShaderResourceManager
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void FUN_1428e0f70(Request_1428e0f70* request);     // slot 26
};

void BSShaderResourceManager::FUN_1428e0f70(Request_1428e0f70* request)
{
    Temp_FUN_141b93a00 temp;
    FUN_141b93840(&temp, request->name, true, 0);
    FUN_141d35ac0(&DAT_1461e0900, request->priority);
    bool pinned = request->IsPinned();
    Resource_1428e0f70* resource = FUN_141d0ec70(&DAT_1461e0900, &temp, request->options & 1, (request->options >> 1) & 1, pinned);
    request->resource = resource;
    if (resource)
    {
        if (request->IsPinned() && FUN_141d363a0(&DAT_1461e0900, resource))
            request->flags |= 0x40;
        else
            request->flags &= ~0x40;
        request->priority = resource->value;
        FUN_141d35ac0(&DAT_1461e0900, 0);
    }
}
}   // namespace f4m_1428e0f70
