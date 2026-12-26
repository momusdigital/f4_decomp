// src/f4staging/f4blk_1410c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>
#include <cstdint>

// @f4 0x1410c8050
namespace f4m_1410c8050 {
extern "C" int FUN_140d09c10(void* self);
extern "C" void FUN_1410c8200(void* self, void* arg);
extern "C" void FUN_140d09d80(void* self, uint32_t count, int value);

struct Cls_1410c8050 {
    uint8_t unk00[0x14];
    uint32_t count;
};

extern "C" void FUN_1410c8050(Cls_1410c8050* self, void* arg)
{
    int value = FUN_140d09c10(self);
    uint32_t before = self->count;
    FUN_1410c8200(arg, self);
    uint32_t delta = self->count - before;
    FUN_140d09d80(self, delta, value);
}
}   // namespace f4m_1410c8050

// @f4 0x1410c80b0
namespace f4m_1410c80b0 {
extern "C" int FUN_140d06dc0(void* self);
extern "C" void FUN_1410c83c0(void* self, void* other);

struct Cls_1410c80b0 {
    uint8_t unk00[0x24];
    uint32_t count;
};

extern "C" void FUN_1410c80b0(Cls_1410c80b0* self, void* other)
{
    int n = FUN_140d06dc0(self);
    uint32_t old = self->count;
    FUN_1410c83c0(other, self);
    uint32_t total = old + static_cast<uint32_t>(n);
    if (self->count < total) {
        self->count = total;
    }
}
}   // namespace f4m_1410c80b0

// @f4 0x1410c8190
namespace f4m_1410c8190 {
template <uint32_t BUFFER_SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetBuffer() { return local ? data.buffer : data.heap; }

    uint32_t capacity : 31;  // 00
    uint32_t local : 1;      // 00
    union {
        void* heap;
        char buffer[BUFFER_SIZE];
    } data;  // 08
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->GetBuffer())[index]; }
};

class CombatBehaviorThread
{
public:
    enum THREAD_STATE
    {
        THREAD_STATE_ACTIVE,
        THREAD_STATE_PAUSED,
        THREAD_STATE_ABORTED,
    };

protected:
    void SetAborted();

    char pad000[0x148];
    THREAD_STATE state;  // 148
    char pad14C[0x168 - 0x14C];
    BSTSmallArray<CombatBehaviorThread*, 4> childThreads;  // 168
};

// src: PC_PDB_2019 0x1410c8190
void CombatBehaviorThread::SetAborted()
{
    state = THREAD_STATE_ABORTED;
    for (uint32_t i = 0; i < childThreads.size; ++i) {
        childThreads[i]->SetAborted();
    }
}
}   // namespace f4m_1410c8190

// @f4 0x1410c8200
namespace f4m_1410c8200 {
class BGSSaveFormBuffer;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);    // slot 17

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveFormID(uint32_t formID, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


#pragma pack(push, 1)
// src: PC_PDB_2019 (BGSSaveLoadFormHeader)
struct BGSSaveLoadFormHeader
{
    uint8_t cFormID[3];         // 00
    uint32_t uiChangeFlags;     // 03
    uint8_t pad07[0x10 - 0x07];
};
#pragma pack(pop)

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    // src: reasoned name (bit of the change flags saved with the form)
    bool GetChangeFlag(uint32_t bit) const { return (Header.uiChangeFlags >> bit) & 1; }

    BGSSaveLoadFormHeader Header;   // 18
    TESForm* pForm;                 // 28
};

// src: symbol map (BSTSmallArray<T, N>); the local buffer is used while bit 31 of the capacity word is set
template <class T, uint32_t N>
class BSTSmallArray
{
public:
    T* GetData() const { return (m_capacity & 0x80000000) != 0 ? (T*)&m_local : m_heap; }
    T& operator[](uint32_t index) const { return GetData()[index]; }

    uint32_t m_capacity;        // 00
    union {
        T* m_heap;
        uint8_t m_local[N * sizeof(T)];
    };                          // 08
    uint32_t size;              // 08 + N * sizeof(T)
};

// src: symbol map (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: symbol map (CombatFlagsT<T>)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T m_flags;
};

class CombatBehaviorThread;
class CombatBehaviorController;

// src: RTTI (CombatBehaviorTreeNode)
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    // src: reasoned name (slot 6, saves the node's state for the thread)
    virtual void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer) const;

    BSFixedString Name;         // 08
};

// the TLS slot that holds the behavior thread being saved or run (real name unknown)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t Stack[0x10];                                                        // 00
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, uint32_t>, 16> StackFrameArray; // 10
    uint32_t uiStackPosition;                                                   // 120
    uint8_t ContextPtr[0x10];                                                   // 128
    const CombatBehaviorTreeNode* pCurrentNode;                                 // 138
    const CombatBehaviorTreeNode* pPreviousNode;                                // 140
    uint32_t eStatus;                                                           // 148
    uint32_t eState;                                                            // 14c
    CombatFlagsT<int> Flags;                                                    // 150
    uint32_t uiThreadID;                                                        // 154
    CombatBehaviorController* pController;                                      // 158
    CombatBehaviorThread* pParentThread;                                        // 160
    uint8_t ChildThreadArray[0x198 - 0x168];                                    // 168
};

// src: PC_PDB_2019 0x1410c8200
void CombatBehaviorThread::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(uiThreadID);
    apSaveGameBuffer->SaveDataEndian(&eStatus, 4, 4, 0);
    apSaveGameBuffer->SaveDataEndian(&eState, 4, 4, 0);
    Flags.SaveGame(apSaveGameBuffer);
    CombatBehaviorThread* savedThread = DAT_146a8c8f0;
    DAT_146a8c8f0 = this;
    const uint32_t savedPosition = uiStackPosition;
    const CombatBehaviorTreeNode* savedNode = pCurrentNode;
    apSaveGameBuffer->SaveVariableSizedValue(StackFrameArray.size);
    for (uint32_t i = 0; i < StackFrameArray.size; ++i) {
        pCurrentNode = StackFrameArray[i].first;
        apSaveGameBuffer->SaveString(pCurrentNode->Name.QString(), 0);
        uiStackPosition = StackFrameArray[i].second;
        pCurrentNode->SaveGame(this, apSaveGameBuffer);
    }
    pCurrentNode = savedNode;
    uiStackPosition = savedPosition;
    DAT_146a8c8f0 = savedThread;
    if (eState == 2)
        apSaveGameBuffer->SaveString(pCurrentNode->Name.QString(), 0);
}
}   // namespace f4m_1410c8200

// @f4 0x1410c83c0
namespace f4m_1410c83c0 {
// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    void FUN_141b41ca0();       // constructor (empty string)
    void FUN_141b41e60();       // destructor
    const char* QString() const;

    const char* m_data;
};

// src: PC_PDB_2019 (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    void FUN_140d06d40(BSFixedString& string);     // loads a pooled string

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormData)
class BGSLoadFormData
{
public:
    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// src: symbol map (SaveGameWarning)
void SaveGameWarning(const char* format, ...);

// src: symbol map (BSTSmallArrayHeapAllocator<N>); the local buffer is used while bit 31 of the capacity word is set
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t m_capacity;        // 00
    union {
        void* m_heap;
        uint8_t m_local[N];
    };                          // 08
};

// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class A, class B>
    uint32_t Add(A a, B b);
};

// src: symbol map (BSTSmallArray<T, N>)
template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: symbol map (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: symbol map (CombatFlagsT<T>)
template <class T>
class CombatFlagsT
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (bit index test)
    bool IsFlagSet(uint32_t bit) const { return (m_flags & (1 << bit)) != 0; }
    // src: reasoned name
    void ClearFlag(uint32_t bit) { m_flags &= ~(1 << bit); }

    T m_flags;
};

class CombatBehaviorThread;

// src: RTTI (CombatBehaviorTreeNode)
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    // src: reasoned name (slot 7, loads the node's state for the thread)
    virtual void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer) const;

    CombatBehaviorTreeNode* FindChild(const BSFixedString& name) const;

    BSFixedString Name;                 // 08
    CombatBehaviorTreeNode* pParent;    // 10
};

// src: symbol map (CombatBehaviorTreeManager)
class CombatBehaviorTreeManager
{
public:
    CombatBehaviorTreeNode* FindRootNode(const BSFixedString& name) const;
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: symbol map (CombatBehaviorController)
class CombatBehaviorController
{
public:
    void QueueThread(CombatBehaviorThread* thread);
    void RemoveThread(CombatBehaviorThread* thread);
};

// the TLS slot that holds the behavior thread being loaded or run (real name unknown)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: PC_PDB_2019 (CombatBehaviorStack)
class CombatBehaviorStack
{
public:
    uint8_t pad00[0x0c];
    // src: reasoned name (used size of the stack)
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    // src: symbol map (CombatBehaviorThread::Resume); inlined here as in the original
    void Resume()
    {
        if (Flags.IsFlagSet(0) || DAT_146a8c8f0 != this) {
            Flags.ClearFlag(0);
            if (!Flags.IsFlagSet(1))
                pController->QueueThread(this);
        }
    }

    CombatBehaviorStack Stack;                                                  // 00
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, uint32_t>, 16> StackFrameArray; // 10
    uint32_t uiStackPosition;                                                   // 120
    uint8_t ContextPtr[0x10];                                                   // 128
    const CombatBehaviorTreeNode* pCurrentNode;                                 // 138
    const CombatBehaviorTreeNode* pPreviousNode;                                // 140
    uint32_t eStatus;                                                           // 148
    uint32_t eState;                                                            // 14c
    CombatFlagsT<int> Flags;                                                    // 150
    uint32_t uiThreadID;                                                        // 154
    CombatBehaviorController* pController;                                      // 158
    CombatBehaviorThread* pParentThread;                                        // 160
    uint8_t ChildThreadArray[0x198 - 0x168];                                    // 168
};

// src: PC_PDB_2019 0x1410c83c0
void CombatBehaviorThread::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    apLoadGameBuffer->LoadDataEndian(&uiThreadID, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&eStatus, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&eState, 4, 4);
    Flags.LoadGame(apLoadGameBuffer);
    const uint32_t state = eState;
    const uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    CombatBehaviorThread* savedThread = DAT_146a8c8f0;
    DAT_146a8c8f0 = this;
    for (uint32_t i = 0; i < count; ++i) {
        pPreviousNode = pCurrentNode;
        BSFixedString nodeID;
        nodeID.FUN_141b41ca0();
        apLoadGameBuffer->FUN_140d06d40(nodeID);
        const CombatBehaviorTreeNode* node = 0;
        if (pPreviousNode)
            node = pPreviousNode->FindChild(nodeID);
        if (!node)
            node = BSTSingletonImplicit<CombatBehaviorTreeManager>::QInstance().FindRootNode(nodeID);
        if (!node) {
            pCurrentNode = i ? pPreviousNode : 0;
            SaveGameWarning("Could not find child node '%s' of node '%s'", nodeID.QString(),
                            pPreviousNode ? pPreviousNode->Name.QString() : "Unknown");
            nodeID.FUN_141b41e60();
            break;
        }
        uiStackPosition = Stack.uiSize;
        pCurrentNode = node;
        StackFrameArray.Add(node, uiStackPosition);
        pCurrentNode->LoadGame(this, apLoadGameBuffer);
        nodeID.FUN_141b41e60();
    }
    pPreviousNode = pCurrentNode;
    DAT_146a8c8f0 = savedThread;
    if (state == 2) {
        BSFixedString nodeID;
        nodeID.FUN_141b41ca0();
        apLoadGameBuffer->FUN_140d06d40(nodeID);
        if (StackFrameArray.size == count) {
            pPreviousNode = pCurrentNode;
            const CombatBehaviorTreeNode* node = 0;
            if (pPreviousNode)
                node = pPreviousNode->FindChild(nodeID);
            pCurrentNode = node;
            if (!node)
                pCurrentNode = BSTSingletonImplicit<CombatBehaviorTreeManager>::QInstance().FindRootNode(nodeID);
        }
        nodeID.FUN_141b41e60();
    } else if (eState == 0 || eState == 3) {
        pCurrentNode = pCurrentNode->pParent;
    }
    if (StackFrameArray.size != count) {
        if (eStatus <= 1)
            eStatus = 1;
        if (Flags.IsFlagSet(0)) {
            Flags.ClearFlag(0);
            if (!Flags.IsFlagSet(1))
                pController->QueueThread(this);
        }
        if (StackFrameArray.size == 0) {
            pController->RemoveThread(this);
            if (pParentThread)
                pParentThread->Resume();
        }
    }
}
}   // namespace f4m_1410c83c0

// @f4 0x1410c86f0
namespace f4m_1410c86f0 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);
extern "C" uint8_t DAT_145ad8960[];

extern "C" uint8_t* FUN_1410c86f0(uint32_t index)
{
    uint8_t* base = DAT_145ad8960;
    FUN_142936d38(base, 0x20, index);
    base[index] = 0;
    return base;
}
}   // namespace f4m_1410c86f0

// @f4 0x1410c8740
namespace f4m_1410c8740 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410c8740(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410c8740

// @f4 0x1410c87c0
namespace f4m_1410c87c0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410c87c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410c87c0

// @f4 0x1410c8850
namespace f4m_1410c8850 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1410c8850(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410c8850

// @f4 0x1410c8870
namespace f4m_1410c8870 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1410c8870(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410c8870

// @f4 0x1410c88c0
namespace f4m_1410c88c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410c88c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410c88c0

// @f4 0x1410c8910
namespace f4m_1410c8910 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410c8910(ManagedObject* const& object)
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
}   // namespace f4m_1410c8910

// @f4 0x1410c8970
namespace f4m_1410c8970 {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct Entry_1410c8970
{
    Entry_1410c8970(void* object, uint32_t value) throw() : object(object), value(value) {}

    void* object;
    uint32_t value;
};

struct EntryArray_1410c8970 : public BSTSmallArrayHeapAllocator<0x100>
{
    BSTArrayBase base;          // 0x108
};

// Appends an entry; returns its index, or -1 if the array could not grow.
uint32_t FUN_1410c8970(EntryArray_1410c8970* array, void* object, uint32_t value)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x100> > functor(array);
    uint32_t index = array->base.AddUninitialized(functor, array->GetCapacity(), sizeof(Entry_1410c8970));
    if (index != 0xFFFFFFFF)
    {
        Entry_1410c8970* entry = &((Entry_1410c8970*)array->GetData())[index];
        if (entry)
        {
            entry->object = object;
            entry->value = value;
        }
    }
    return index;
}
}   // namespace f4m_1410c8970

// @f4 0x1410c8a80
namespace f4m_1410c8a80 {
uint32_t FUN_1410c8a80(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 40);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_1410c8a80

// @f4 0x1410c8ae0
namespace f4m_1410c8ae0 {
struct SmallArray {
    unsigned int flags; char pad[4]; union { void** heap; void* local[4]; }; unsigned int size;
    void** Data() { return (flags & 0x80000000) ? local : heap; }
    int FUN_1410c8ae0(void* const& item);
};
int SmallArray::FUN_1410c8ae0(void* const& item) {
    int found = -1;
    for (unsigned int i = 0; i < size && found == -1; ++i) {
        void** d = (flags & 0x80000000) ? local : heap;
        if (d[i] == item) found = i;
    }
    return found;
}
}   // namespace f4m_1410c8ae0

// @f4 0x1410c8bd0
namespace f4m_1410c8bd0 {
struct KeyEntry {
    void* key;
    uint64_t value;
};

struct KeySmallArray {
    __forceinline KeyEntry* GetData() { return (flags & 0x80000000) ? reinterpret_cast<KeyEntry*>(&heapData) : heapData; }

    bool FUN_1410c8bd0(void* const* key);

    uint32_t flags;
    uint32_t unk04;
    KeyEntry* heapData;
    uint8_t unk10[0xf8];
    uint32_t count;
};

// True when key is in the array.
bool KeySmallArray::FUN_1410c8bd0(void* const* key) {
    int32_t found = -1;
    for (uint32_t i = 0; i < count; ++i) {
        if (found != -1) {
            break;
        }
        if (*key == GetData()[i].key) {
            found = i;
        }
    }
    return found != -1;
}
}   // namespace f4m_1410c8bd0

// @f4 0x1410c8c30
namespace f4m_1410c8c30 {
// BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::BSTArray  // src: PDB 1.10.155
// Initializes the small-array allocator base and the array-state base.
void FUN_141b10d00(BSTArrayBase* arrayBase);

struct CombatThreadArray {
    uint32_t capacityAndFlags;
    unsigned char reserved[0x24];
    BSTArrayBase base;
};

CombatThreadArray* FUN_1410c8c30(CombatThreadArray* self)
{
    self->capacityAndFlags = 0x80000000;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1410c8c30

// @f4 0x1410c8c60
namespace f4m_1410c8c60 {
void FUN_141b10d00(void*);

void* FUN_1410c8c60(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace f4m_1410c8c60

// @f4 0x1410c8c90
namespace f4m_1410c8c90 {
struct LockedMember
{
    uint8_t data[0x8];
};

void FUN_141b10d00(LockedMember* member);

// Object whose first field starts at the sign-bit sentinel; the member at 0x28 is set up separately.
struct SentinelObject
{
    uint32_t value;
    uint8_t pad04[0x24];
    LockedMember member;  // 0x28

    SentinelObject* FUN_1410c8c90();
};

// Initialises the value to 0x80000000 and constructs the member at 0x28.
SentinelObject* SentinelObject::FUN_1410c8c90()
{
    value = 0x80000000;
    FUN_141b10d00(&member);
    return this;
}
}   // namespace f4m_1410c8c90

// @f4 0x1410c8cc0
namespace f4m_1410c8cc0 {
void FUN_141b10d00(void*);

void* FUN_1410c8cc0(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace f4m_1410c8cc0

// @f4 0x1410c8d10
namespace f4m_1410c8d10 {
// FUN_1410c8d10: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1410c8d10 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1410c8d10 {
    void FUN_1410c8d10();

    SmallArrayAllocator_1410c8d10 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_1410c8d10::FUN_1410c8d10()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1410c8d10

// @f4 0x1410c8d50
namespace f4m_1410c8d50 {
// FUN_1410c8d50: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1410c8d50 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1410c8d50 {
    void FUN_1410c8d50();

    SmallArrayAllocator_1410c8d50 allocator;  // 00
    BSTArrayBase              base;       // 108
};

void SmallArray_1410c8d50::FUN_1410c8d50()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1410c8d50

// @f4 0x1410c8d90
namespace f4m_1410c8d90 {
struct Member_FUN_141b10fc0
{
    uint32_t count;
};

void FUN_141b11be0(void* self) throw();
void FUN_141b10fc0(Member_FUN_141b10fc0* self) throw();

struct Obj_1410c8d90
{
    uint32_t flags;
    uint32_t pad;
    void* data;                 // 0x8
    char pad10[0x18];
    Member_FUN_141b10fc0 member;    // 0x28

    void FUN_1410c8d90();
};

void Obj_1410c8d90::FUN_1410c8d90()
{
    void* p = (flags & 0x80000000) ? &data : data;
    if (p)
    {
        FUN_141b11be0(this);
        member.count = 0;
    }
    FUN_141b10fc0(&member);
}
}   // namespace f4m_1410c8d90

// @f4 0x1410c8dd0
namespace f4m_1410c8dd0 {
// FUN_1410c8dd0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1410c8dd0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1410c8dd0 {
    void FUN_1410c8dd0();

    SmallArrayAllocator_1410c8dd0 allocator;  // 00
    BSTArrayBase              base;       // 108
};

void SmallArray_1410c8dd0::FUN_1410c8dd0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1410c8dd0

// @f4 0x1410c8ea0
namespace f4m_1410c8ea0 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<32> SmallPointerStorage_1410c8ea0;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_1410c8ea0> SmallPointerAllocator_1410c8ea0;

// An array of up to 4 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_1410c8ea0 : public SmallPointerStorage_1410c8ea0
{
public:
    BSTArrayBase base;  // 0x28
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_1410c8ea0(SmallPointerArray_1410c8ea0* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_1410c8ea0 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_1410c8ea0

// @f4 0x1410c8f20
namespace f4m_1410c8f20 {
extern void* DAT_142c62ea8;

struct Functor_1410c8f20 {
    void* m_o00;
    void* m_o08;
};

struct SmallArray_1410c8f20 {
    uint32_t m_o00;
    uint32_t m_o04;
    union {
        void** m_o08_ptr;
        void* m_o08_buf[4];
    };
    uint32_t m_o28;
};

extern uint32_t FUN_141b10d80(void* a1, Functor_1410c8f20* a2, uint32_t a3, uint32_t a4);

void FUN_1410c8f20(char* a1, void* a2) {
    SmallArray_1410c8f20* arr = reinterpret_cast<SmallArray_1410c8f20*>(a1 + 0x168);
    Functor_1410c8f20 functor;
    functor.m_o00 = &DAT_142c62ea8;
    functor.m_o08 = arr;
    uint32_t idx = FUN_141b10d80(&arr->m_o28, &functor, arr->m_o00 & 0x7FFFFFFF, 8);
    if (idx != 0xFFFFFFFF) {
        void** data = (arr->m_o00 & 0x80000000) ? arr->m_o08_buf : arr->m_o08_ptr;
        void** elem = &data[idx];
        if (elem) {
            *elem = a2;
        }
    }
}
}   // namespace f4m_1410c8f20

// @f4 0x1410c8fa0
namespace f4m_1410c8fa0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x20>, public BSTArrayBase {
public:
    uint32_t FUN_1410c8fa0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_1410c8fa0()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_1410c8fa0

// @f4 0x1410c8fe0
namespace f4m_1410c8fe0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x100>, public BSTArrayBase {
public:
    uint32_t FUN_1410c8fe0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_1410c8fe0()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x100> > functor(this);
    return AddUninitialized(functor, oldCapacity, 16);
}
}   // namespace f4m_1410c8fe0
