// Functions of bsmenu/components/BSGFxShaderFXTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "shared/UIShaderColors.h"
#include "shared/UsesBSGFXFunctionHandler.h"
#include "BSTEventSink.h"

// @f4 0x1420f1770  bsmenu/components/BSGFxShaderFXTarget.cpp:44
namespace ns_BSGFxShaderFXTarget_ctor_Scaleform_Value {
namespace Scaleform {
namespace GFx {
class Movie;
class Value {
public:
    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    ~Value();

private:
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    union ValueUnion {
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};
}
}

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase base;
};

class BSGFxFunctionBase;

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    bool HasMember(const char* name) const;
    bool GetMemberBool(const char* name) const;
};

class BSGFxDisplayObject {
public:
    struct DisplayObjectInit;
    BSGFxDisplayObject();
    BSGFxDisplayObject(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxDisplayObject(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxDisplayObject(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    virtual ~BSGFxDisplayObject();

protected:
    BSGFxObject FlashObject;

private:
    BSGFxDisplayObject* parent;
    float width;
    float height;
};

enum BSEventNotifyControl { kContinue, kStop };

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

class BSTGlobalEvent {
public:
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent> {
    public:
        explicit EventSource(KillSDMEventSource* shutdownSource);
        BSEventNotifyControl ProcessEvent(const KillSDMEvent&, BSTEventSource<KillSDMEvent>*) override;

    private:
        void* singletonRegistration;

    public:
        BSTEventSource<Event> source;

    private:
        unsigned char eventSourceStorage[0x57];
    };

    void* singletonState[2];
    KillSDMEventSource shutdownSource;
};

struct ApplyColorUpdateEvent;
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>* BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_ApplyColorUpdateEvent[];

enum HUDColorTypes { kNoHUDColor };
enum BackgroundColorTypes { kNoBackgroundColor, kShadedBackground };

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    explicit BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject);
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxShaderFXTarget(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    ~BSGFxShaderFXTarget() override;
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent&, BSTEventSource<ApplyColorUpdateEvent>*) override;
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);

private:
    UIShaderColors ShaderFX;
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;
    HUDColorTypes eHUDColorType;
    BackgroundColorTypes eBackgroundColorType;
};

// src: PC_PDB_2019 0x1420f1770
BSGFxShaderFXTarget::BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject)
    : BSGFxDisplayObject(), eHUDColorType(kNoHUDColor), eBackgroundColorType(kNoBackgroundColor) {
    if (FlashObject.IsDisplayObject() && FlashObject.HasMember("bUseShadedBackground") &&
        FlashObject.GetMemberBool("bUseShadedBackground")) {
        EnableShadedBackground(kShadedBackground, 1.0f);
    }

    typedef BSTGlobalEvent::EventSource<ApplyColorUpdateEvent> ColorUpdateSource;
    if (!BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_ApplyColorUpdateEvent) ColorUpdateSource(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->shutdownSource);
    }
    BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent->source.RegisterSink(this);
}
}   // namespace ns_BSGFxShaderFXTarget_ctor_Scaleform_Value

// @f4 0x1420f1890  bsmenu/components/BSGFxShaderFXTarget.cpp:56
namespace ns_BSGFxShaderFXTarget_ctor_Value_char {
namespace Scaleform {
namespace GFx {
class Movie;
class Value {
public:
    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    ~Value();

private:
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    union ValueUnion {
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};
}
}

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase base;
};

class BSGFxFunctionBase;

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    bool HasMember(const char* name) const;
    bool GetMemberBool(const char* name) const;
};

class BSGFxDisplayObject {
public:
    struct DisplayObjectInit;
    BSGFxDisplayObject();
    BSGFxDisplayObject(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxDisplayObject(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxDisplayObject(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    virtual ~BSGFxDisplayObject();

protected:
    BSGFxObject FlashObject;

private:
    BSGFxDisplayObject* parent;
    float width;
    float height;
};

enum BSEventNotifyControl { kContinue, kStop };

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

class BSTGlobalEvent {
public:
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent> {
    public:
        explicit EventSource(KillSDMEventSource* shutdownSource);
        BSEventNotifyControl ProcessEvent(const KillSDMEvent&, BSTEventSource<KillSDMEvent>*) override;

    private:
        void* singletonRegistration;

    public:
        BSTEventSource<Event> source;

    private:
        unsigned char eventSourceStorage[0x57];
    };

    void* singletonState[2];
    KillSDMEventSource shutdownSource;
};

struct ApplyColorUpdateEvent;
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>* BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_ApplyColorUpdateEvent[];

enum HUDColorTypes { kNoHUDColor };
enum BackgroundColorTypes { kNoBackgroundColor, kShadedBackground };

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    explicit BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject);
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxShaderFXTarget(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    ~BSGFxShaderFXTarget() override;
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent&, BSTEventSource<ApplyColorUpdateEvent>*) override;
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);

private:
    UIShaderColors ShaderFX;
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;
    HUDColorTypes eHUDColorType;
    BackgroundColorTypes eBackgroundColorType;
};

// src: PC_PDB_2019 0x1420f1890
BSGFxShaderFXTarget::BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject, const char* pMemberName)
    : BSGFxDisplayObject(arFlashObject, pMemberName), eHUDColorType(kNoHUDColor), eBackgroundColorType(kNoBackgroundColor) {
    if (FlashObject.IsDisplayObject() && FlashObject.HasMember("bUseShadedBackground") &&
        FlashObject.GetMemberBool("bUseShadedBackground")) {
        EnableShadedBackground(kShadedBackground, 1.0f);
    }

    typedef BSTGlobalEvent::EventSource<ApplyColorUpdateEvent> ColorUpdateSource;
    if (!BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_ApplyColorUpdateEvent) ColorUpdateSource(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->shutdownSource);
    }
    BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent->source.RegisterSink(this);
}
}   // namespace ns_BSGFxShaderFXTarget_ctor_Value_char

// @f4 0x1420f19b0  bsmenu/components/BSGFxShaderFXTarget.cpp:67
namespace ns_BSGFxShaderFXTarget_ctor_Movie {
namespace Scaleform {
namespace GFx {
class Movie;
class Value {
public:
    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    ~Value();

private:
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    union ValueUnion {
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};
}
}

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase base;
};

class BSGFxFunctionBase;

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    bool HasMember(const char* name) const;
    bool GetMemberBool(const char* name) const;
};

class BSGFxDisplayObject {
public:
    struct DisplayObjectInit;
    BSGFxDisplayObject();
    BSGFxDisplayObject(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxDisplayObject(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxDisplayObject(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    virtual ~BSGFxDisplayObject();

protected:
    BSGFxObject FlashObject;

private:
    BSGFxDisplayObject* parent;
    float width;
    float height;
};

enum BSEventNotifyControl { kContinue, kStop };

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

class BSTGlobalEvent {
public:
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent> {
    public:
        explicit EventSource(KillSDMEventSource* shutdownSource);
        BSEventNotifyControl ProcessEvent(const KillSDMEvent&, BSTEventSource<KillSDMEvent>*) override;

    private:
        void* singletonRegistration;

    public:
        BSTEventSource<Event> source;

    private:
        unsigned char eventSourceStorage[0x57];
    };

    void* singletonState[2];
    KillSDMEventSource shutdownSource;
};

struct ApplyColorUpdateEvent;
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>* BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_ApplyColorUpdateEvent[];

enum HUDColorTypes { kNoHUDColor };
enum BackgroundColorTypes { kNoBackgroundColor, kShadedBackground };

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    explicit BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject);
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxShaderFXTarget(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    ~BSGFxShaderFXTarget() override;
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent&, BSTEventSource<ApplyColorUpdateEvent>*) override;
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);

private:
    UIShaderColors ShaderFX;
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;
    HUDColorTypes eHUDColorType;
    BackgroundColorTypes eBackgroundColorType;
};

// src: PC_PDB_2019 0x1420f19b0
BSGFxShaderFXTarget::BSGFxShaderFXTarget(const Scaleform::GFx::Movie& arParentMovie, const char* apPathToObject)
    : BSGFxDisplayObject(arParentMovie, apPathToObject), eHUDColorType(kNoHUDColor), eBackgroundColorType(kNoBackgroundColor) {
    if (FlashObject.IsDisplayObject() && FlashObject.HasMember("bUseShadedBackground") &&
        FlashObject.GetMemberBool("bUseShadedBackground")) {
        EnableShadedBackground(kShadedBackground, 1.0f);
    }

    typedef BSTGlobalEvent::EventSource<ApplyColorUpdateEvent> ColorUpdateSource;
    if (!BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_ApplyColorUpdateEvent) ColorUpdateSource(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->shutdownSource);
    }
    BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent->source.RegisterSink(this);
}
}   // namespace ns_BSGFxShaderFXTarget_ctor_Movie

// @f4 0x1420f1ad0  bsmenu/components/BSGFxShaderFXTarget.cpp:78
namespace ns_BSGFxShaderFXTarget_ctor_BSGFxDisplayObject {
namespace Scaleform {
namespace GFx {
class Movie;
class Value {
public:
    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    ~Value();

private:
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    union ValueUnion {
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};
}
}

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase base;
};

class BSGFxFunctionBase;

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    bool HasMember(const char* name) const;
    bool GetMemberBool(const char* name) const;
};

class BSGFxDisplayObject {
public:
    struct DisplayObjectInit;
    BSGFxDisplayObject();
    BSGFxDisplayObject(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxDisplayObject(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxDisplayObject(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    virtual ~BSGFxDisplayObject();

protected:
    BSGFxObject FlashObject;

private:
    BSGFxDisplayObject* parent;
    float width;
    float height;
};

enum BSEventNotifyControl { kContinue, kStop };

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

class BSTGlobalEvent {
public:
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent> {
    public:
        explicit EventSource(KillSDMEventSource* shutdownSource);
        BSEventNotifyControl ProcessEvent(const KillSDMEvent&, BSTEventSource<KillSDMEvent>*) override;

    private:
        void* singletonRegistration;

    public:
        BSTEventSource<Event> source;

    private:
        unsigned char eventSourceStorage[0x57];
    };

    void* singletonState[2];
    KillSDMEventSource shutdownSource;
};

struct ApplyColorUpdateEvent;
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>* BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_ApplyColorUpdateEvent[];

enum HUDColorTypes { kNoHUDColor };
enum BackgroundColorTypes { kNoBackgroundColor, kShadedBackground };

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    explicit BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject);
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxShaderFXTarget(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    ~BSGFxShaderFXTarget() override;
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent&, BSTEventSource<ApplyColorUpdateEvent>*) override;
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);

private:
    UIShaderColors ShaderFX;
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;
    HUDColorTypes eHUDColorType;
    BackgroundColorTypes eBackgroundColorType;
};

// src: PC_PDB_2019 0x1420f1ad0
BSGFxShaderFXTarget::BSGFxShaderFXTarget(BSGFxDisplayObject& arParentObject, const DisplayObjectInit& arObjectInit)
    : BSGFxDisplayObject(arParentObject, arObjectInit), eHUDColorType(kNoHUDColor), eBackgroundColorType(kNoBackgroundColor) {
    if (FlashObject.IsDisplayObject() && FlashObject.HasMember("bUseShadedBackground") &&
        FlashObject.GetMemberBool("bUseShadedBackground")) {
        EnableShadedBackground(kShadedBackground, 1.0f);
    }

    typedef BSTGlobalEvent::EventSource<ApplyColorUpdateEvent> ColorUpdateSource;
    if (!BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_ApplyColorUpdateEvent) ColorUpdateSource(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->shutdownSource);
    }
    BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent->source.RegisterSink(this);
}
}   // namespace ns_BSGFxShaderFXTarget_ctor_BSGFxDisplayObject

// @f4 0x1420f33c0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ApplyColorUpdateEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct ApplyColorUpdateEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>* BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<ApplyColorUpdateEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ApplyColorUpdateEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent = static_cast<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ApplyColorUpdateEvent_ctor
