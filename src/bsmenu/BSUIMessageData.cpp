// Functions of bsmenu/BSUIMessageData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <d3d11.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <memory>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <utility>
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "BSFixedString.h"

// @f4 0x14204f590  bsmenu/BSUIMessageData.cpp:19
namespace ns_BSUIMessageData_SendUIMessage {
// src: PC_PDB_2019 0x14204f590

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;   // 0x0
};

enum UI_MESSAGE_TYPE {};

class UIMessage {
protected:
    UIMessage();
public:
    virtual ~UIMessage();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    unsigned char unknown8[0x18 - 8];
};

class IUIMessageData : public UIMessage {
};


class BSUIMessageData : public IUIMessageData {
public:
    BSUIMessageData() : pString(0), fData(0.0f) {}
    virtual ~BSUIMessageData();

    static void SendUIMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, unsigned int auiData);

    BSStringT<char, -1, DynamicMemoryManagementPol>* pString;   // 0x18
    BSFixedString FixedString;                                 // 0x20
    union {
        unsigned int uiData;
        void* pData;
        float fData;
        bool bData;
    };                                                         // 0x28
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& apData);
};

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;   // the queue singleton
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void BSUIMessageData::SendUIMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, unsigned int auiData)
{
    MemoryContextScope Context(0x42);
    if (BSTSingletonSDMBase_pinstanceS_UIMessageQueue) {
        BSUIMessageData* p = new BSUIMessageData;
        p->uiData = auiData;
        std::unique_ptr<BSUIMessageData> pdata(p);
        BSTSingletonSDMBase_pinstanceS_UIMessageQueue->AddMessage(arMenuName, aeType, pdata);
    }
}
}   // namespace ns_BSUIMessageData_SendUIMessage

// @f4 0x14204f6a0  bsmenu/BSUIMessageData.cpp:35
namespace ns_BSUIMessageData_SendUIStringMessage {
// src: PC_PDB_2019 0x14204f6a0

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);

    BSStringPool::Entry* pData;   // 0x0
};

enum UI_MESSAGE_TYPE {};

class UIMessage {
protected:
    UIMessage();
public:
    virtual ~UIMessage();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    unsigned char unknown8[0x18 - 8];
};

class IUIMessageData : public UIMessage {
};


class BSUIMessageData : public IUIMessageData {
public:
    BSUIMessageData() : pString(0), fData(0.0f) {}
    virtual ~BSUIMessageData();

    static void SendUIStringMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, const BSFixedString& arFixedString);

    BSStringT<char, -1, DynamicMemoryManagementPol>* pString;   // 0x18
    BSFixedString FixedString;                                 // 0x20
    union {
        unsigned int uiData;
        void* pData;
        float fData;
        bool bData;
    };                                                         // 0x28
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& apData);
};

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;   // the queue singleton
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void BSUIMessageData::SendUIStringMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, const BSFixedString& arFixedString)
{
    MemoryContextScope Context(0x42);
    if (BSTSingletonSDMBase_pinstanceS_UIMessageQueue) {
        std::unique_ptr<BSUIMessageData> pdata(new BSUIMessageData);
        pdata->FixedString = arFixedString;
        BSTSingletonSDMBase_pinstanceS_UIMessageQueue->AddMessage(arMenuName, aeType, pdata);
    }
}
}   // namespace ns_BSUIMessageData_SendUIStringMessage

// @f4 0x14204f7c0  bsmenu/BSUIMessageData.cpp:52
namespace ns_BSUIMessageData_SendUIStringBoolMessage {
// src: PC_PDB_2019 0x14204f7c0

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);

    BSStringPool::Entry* pData;   // 0x0
};

enum UI_MESSAGE_TYPE {};

class UIMessage {
protected:
    UIMessage();
public:
    virtual ~UIMessage();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    unsigned char unknown8[0x18 - 8];
};

class IUIMessageData : public UIMessage {
};


class BSUIMessageData : public IUIMessageData {
public:
    BSUIMessageData() : pString(0), fData(0.0f) {}
    virtual ~BSUIMessageData();

    static void SendUIStringBoolMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, const BSFixedString& arFixedString, bool abBoolData);

    BSStringT<char, -1, DynamicMemoryManagementPol>* pString;   // 0x18
    BSFixedString FixedString;                                 // 0x20
    union {
        unsigned int uiData;
        void* pData;
        float fData;
        bool bData;
    };                                                         // 0x28
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& apData);
};

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;   // the queue singleton
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void BSUIMessageData::SendUIStringBoolMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, const BSFixedString& arFixedString, bool abBoolData)
{
    MemoryContextScope Context(0x42);
    if (BSTSingletonSDMBase_pinstanceS_UIMessageQueue) {
        BSUIMessageData* p = new BSUIMessageData;
        std::unique_ptr<BSUIMessageData> pdata(p);
        p->FixedString = arFixedString;
        p->bData = abBoolData;
        BSTSingletonSDMBase_pinstanceS_UIMessageQueue->AddMessage(arMenuName, aeType, pdata);
    }
}
}   // namespace ns_BSUIMessageData_SendUIStringBoolMessage

// @f4 0x14204f8f0  bsmenu/BSUIMessageData.cpp:70
namespace ns_BSUIMessageData_SendUIStringUIntMessage {
// src: PC_PDB_2019 0x14204f8f0

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);

    BSStringPool::Entry* pData;   // 0x0
};

enum UI_MESSAGE_TYPE {};

class UIMessage {
protected:
    UIMessage();
public:
    virtual ~UIMessage();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    unsigned char unknown8[0x18 - 8];
};

class IUIMessageData : public UIMessage {
};


class BSUIMessageData : public IUIMessageData {
public:
    BSUIMessageData() : pString(0), fData(0.0f) {}
    virtual ~BSUIMessageData();

    static void SendUIStringUIntMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, const BSFixedString& arFixedString, unsigned int auiData);

    BSStringT<char, -1, DynamicMemoryManagementPol>* pString;   // 0x18
    BSFixedString FixedString;                                 // 0x20
    union {
        unsigned int uiData;
        void* pData;
        float fData;
        bool bData;
    };                                                         // 0x28
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& apData);
};

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;   // the queue singleton
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void BSUIMessageData::SendUIStringUIntMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, const BSFixedString& arFixedString, unsigned int auiData)
{
    MemoryContextScope Context(0x42);
    if (BSTSingletonSDMBase_pinstanceS_UIMessageQueue) {
        BSUIMessageData* p = new BSUIMessageData;
        std::unique_ptr<BSUIMessageData> pdata(p);
        p->FixedString = arFixedString;
        p->uiData = auiData;
        BSTSingletonSDMBase_pinstanceS_UIMessageQueue->AddMessage(arMenuName, aeType, pdata);
    }
}
}   // namespace ns_BSUIMessageData_SendUIStringUIntMessage

// @f4 0x14204fa20  bsmenu/BSUIMessageData.cpp:88
namespace ns_BSUIMessageData_SendUIStringFloatMessage {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);
private:
    const char* data;
};

enum UI_MESSAGE_TYPE {};

class UIMessage {
public:
    virtual ~UIMessage();
    virtual void* GetData();
    virtual const void* GetData() const;
protected:
    UIMessage();
private:
    BSFixedString menuName;
    UI_MESSAGE_TYPE type;
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, std::unique_ptr<T>& message);
};

class MemoryManager {
public:
    static MemoryManager& GetSingleton();
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* block, bool aligned);
protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern __declspec(thread) unsigned int etMemContextS;

inline MemoryManager& MemoryManager::GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(unsigned int replacement) : previous(etMemContextS) {
        etMemContextS = replacement;
    }
    ~ScopedMemoryContext() { etMemContextS = previous; }
private:
    unsigned int previous;
};

class BSUIMessageData : public UIMessage {
public:
    BSUIMessageData() : argument(0) { value.integer = 0; }
    virtual ~BSUIMessageData();
    virtual void* GetData();
    virtual const void* GetData() const;
    void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    void operator delete(void* ptr) { MemoryManager::GetSingleton().Deallocate(ptr, false); }

    static void SendUIStringFloatMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type,
                                         const BSFixedString& text, float number);
private:
    void* argument;
    BSFixedString string;
    union {
        unsigned int integer;
        float number;
        void* pointer;
    } value;
};
static_assert(sizeof(BSUIMessageData) == 0x30, "UI message allocation layout");

// src: PC_PDB_2019 0x14204fa20
void BSUIMessageData::SendUIStringFloatMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType,
                                               const BSFixedString& arFixedString, float afData) {
    ScopedMemoryContext memoryContext(0x42);
    if (BSTSingletonSDMBase_pinstanceS_UIMessageQueue) {
        BSUIMessageData* data = new BSUIMessageData;
        std::unique_ptr<BSUIMessageData> pdata(data);
        data->string = arFixedString;
        data->value.number = afData;
        BSTSingletonSDMBase_pinstanceS_UIMessageQueue->AddMessage(arMenuName, aeType, pdata);
    }
}
}   // namespace ns_BSUIMessageData_SendUIStringFloatMessage

// @f4 0x14204fb60  bsmenu/BSUIMessageData.cpp:105
namespace ns_BSUIMessageData_SendUIBoolMessage {
// src: PC_PDB_2019 0x14204fb60

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;   // 0x0
};

enum UI_MESSAGE_TYPE {};

class UIMessage {
protected:
    UIMessage();
public:
    virtual ~UIMessage();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    unsigned char unknown8[0x18 - 8];
};

class IUIMessageData : public UIMessage {
};


class BSUIMessageData : public IUIMessageData {
public:
    BSUIMessageData() : pString(0), fData(0.0f) {}
    virtual ~BSUIMessageData();

    static void SendUIBoolMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, bool abFlag);

    BSStringT<char, -1, DynamicMemoryManagementPol>* pString;   // 0x18
    BSFixedString FixedString;                                 // 0x20
    union {
        unsigned int uiData;
        void* pData;
        float fData;
        bool bData;
    };                                                         // 0x28
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& apData);
};

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;   // the queue singleton
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void BSUIMessageData::SendUIBoolMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, bool abFlag)
{
    MemoryContextScope Context(0x42);
    if (BSTSingletonSDMBase_pinstanceS_UIMessageQueue) {
        BSUIMessageData* p = new BSUIMessageData;
        p->bData = abFlag;
        std::unique_ptr<BSUIMessageData> pdata(p);
        BSTSingletonSDMBase_pinstanceS_UIMessageQueue->AddMessage(arMenuName, aeType, pdata);
    }
}
}   // namespace ns_BSUIMessageData_SendUIBoolMessage

// @f4 0x14204fc80  bsmenu/BSUIMessageData.cpp:121
namespace ns_BSUIMessageData_SendUIPtrMessage {
// src: PC_PDB_2019 0x14204fc80

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;   // 0x0
};

enum UI_MESSAGE_TYPE {};

class UIMessage {
protected:
    UIMessage();
public:
    virtual ~UIMessage();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    unsigned char unknown8[0x18 - 8];
};

class IUIMessageData : public UIMessage {
};


class BSUIMessageData : public IUIMessageData {
public:
    BSUIMessageData() : pString(0), fData(0.0f) {}
    virtual ~BSUIMessageData();

    static void SendUIPtrMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, void* apData);

    BSStringT<char, -1, DynamicMemoryManagementPol>* pString;   // 0x18
    BSFixedString FixedString;                                 // 0x20
    union {
        unsigned int uiData;
        void* pData;
        float fData;
        bool bData;
    };                                                         // 0x28
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& apData);
};

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;   // the queue singleton
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void BSUIMessageData::SendUIPtrMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, void* apData)
{
    MemoryContextScope Context(0x42);
    if (BSTSingletonSDMBase_pinstanceS_UIMessageQueue) {
        BSUIMessageData* p = new BSUIMessageData;
        p->pData = apData;
        std::unique_ptr<BSUIMessageData> pdata(p);
        BSTSingletonSDMBase_pinstanceS_UIMessageQueue->AddMessage(arMenuName, aeType, pdata);
    }
}
}   // namespace ns_BSUIMessageData_SendUIPtrMessage

// @f4 0x14204fd90  bsmenu/BSUIMessageData.cpp:136
namespace ns_BSUIScaleformData_SendUIScaleformEvent {
namespace Scaleform {
namespace GFx {
class Event;
}
}

enum UI_MESSAGE_TYPE { kScaleformEvent = 5 };

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
extern "C" __declspec(thread) uint32_t etMemContextS;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

class MemoryContext {
public:
    explicit MemoryContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }

private:
    uint32_t previous;
};

class UIMessage {
protected:
    UIMessage();

public:
    virtual ~UIMessage();

private:
    char messageData[0x10];
};

class IUIMessageData : public UIMessage {
public:
    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    static void operator delete(void* storage);
};

class BSUIScaleformData : public IUIMessageData {
public:
    BSUIScaleformData() : event(nullptr) {}
    virtual ~BSUIScaleformData();
    static void SendUIScaleformEvent(const BSFixedString& menu, Scaleform::GFx::Event* event);

private:
    Scaleform::GFx::Event* event;
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, std::unique_ptr<T>& data);
};

extern "C" UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// src: PC_PDB_2019 0x14204fd90
void BSUIScaleformData::SendUIScaleformEvent(const BSFixedString& arMenuName, Scaleform::GFx::Event* apEvent)
{
    enum { kUIMemoryContext = 0x42 };
    MemoryContext context(kUIMemoryContext);
    if (BSTSingletonSDMBase_pinstanceS_UIMessageQueue) {
        std::unique_ptr<BSUIScaleformData> pdata(new BSUIScaleformData);
        if (pdata) {
            pdata->event = apEvent;
            BSTSingletonSDMBase_pinstanceS_UIMessageQueue->AddMessage(arMenuName, kScaleformEvent, pdata);
        }
    }
}
}   // namespace ns_BSUIScaleformData_SendUIScaleformEvent

// @f4 0x14204fee0  bsmenu/UIMessageQueue.h:69
namespace ns_UIMessageQueue_AddMessage_BSUIScaleformData {
enum UI_MESSAGE_TYPE : int {};

class UIMessage {
public:
    virtual ~UIMessage();
    void SetMenuAndType(const BSFixedString& menu, UI_MESSAGE_TYPE type);

private:
    unsigned char messageData[0x10];
};
class IUIMessageData : public UIMessage {
public:
    static void operator delete(void* storage);
};
class BSUIScaleformData : public IUIMessageData {};

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    void* GetData() { return usesLocalStorage ? local : heap; }
    uint32_t GetCapacity() const { return capacity; }

private:
    uint32_t capacity : 31;
    uint32_t usesLocalStorage : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    void PushBack(T&& value) {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const uint32_t index = AddUninitialized(allocator, this->GetCapacity(), sizeof(T));
        new (static_cast<T*>(this->GetData()) + index) T(std::move(value));
    }
};

class UIMessageQueue {
public:
    template <class T> void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, std::unique_ptr<T>& data);

private:
    void* queueState;
    BSTArray<std::unique_ptr<UIMessage>, BSTSmallArrayHeapAllocator<512>> messages;
    BSSpinLock lock;
};

// src: PC_PDB_2019 0x14204fee0
template <> void UIMessageQueue::AddMessage<BSUIScaleformData>(const BSFixedString& menu, UI_MESSAGE_TYPE type,
                                                               std::unique_ptr<BSUIScaleformData>& data) {
    BSAutoLock<BSSpinLock> guard(lock);
    data->SetMenuAndType(menu, type);
    messages.PushBack(std::unique_ptr<UIMessage>(data.release()));
}
}   // namespace ns_UIMessageQueue_AddMessage_BSUIScaleformData
