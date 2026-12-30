// Functions of Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Events in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "types/hknpCharacterProxyListener.h"

// @f4 0x141a8bde0  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Events.cpp:16
namespace ns_hknpCharacterProxy_addListener {
// src: reasoned 0x141a8bde0
class hkMemoryAllocator;
class hkContainerHeapAllocator_x;
struct hkArrayUtil { static void _reserveMore(hkMemoryAllocator& a, void* arr, int elemSize); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    long m_refDword;
    void addReference() {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur + 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
        }
    }
};
class hknpCharacterProxy;
class hknpCharacterProxyListener : public hkReferencedObject {
public:
    virtual void v1(); virtual void getClassType(); virtual void deleteThisReferencedObject(); virtual void processConstraintsCallback();
    virtual void contactAddedCallback(); virtual void contactRemovedCallback(); virtual void characterInteractionCallback(); virtual void objectInteractionCallback();
    virtual void onAdded(hknpCharacterProxy* proxy);
};
struct hkArrayL {
    hknpCharacterProxyListener** data;
    int size;
    int capAndFlags;
};
class hknpCharacterProxy {
public:
    char pad[0x100];
    hkArrayL m_listeners;
public:
    void addListener(hknpCharacterProxyListener* listener);
};
void hknpCharacterProxy::addListener(hknpCharacterProxyListener* listener)
{
    hkArrayL* a = &m_listeners;
    if (a->size == (a->capAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, a, 8);
    a->data[a->size++] = listener;
    listener->addReference();
    listener->onAdded(this);
}
}   // namespace ns_hknpCharacterProxy_addListener

// @f4 0x141a8be80  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Events.cpp:26
namespace ns_hknpCharacterProxy_removeListener {

template <class T> __forceinline void hkMemUtil_memCpyOneAligned(void* dst, const void* src)
{
    for (int i = 0; i < (int)(sizeof(T) / 8); i++)
        ((unsigned __int64*)dst)[i] = ((const unsigned __int64*)src)[i];
}



class hknpCharacterProxy : public hkReferencedObject
{
public:
    void removeListener(hknpCharacterProxyListener* listener);
    char pad10[0x100 - 0x10];
    hkArray<hknpCharacterProxyListener*> m_listeners; // +0x100
};

void hknpCharacterProxy::removeListener(hknpCharacterProxyListener* listener)
{
    int i = m_listeners.indexOf(listener);
    m_listeners.removeAt(i);
    listener->removeReference();
}
}   // namespace ns_hknpCharacterProxy_removeListener

// @f4 0x141a8bf20  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Events.cpp:34
namespace ns_hknpCharacterProxy_onPostSolveSignal {
class hknpCharacterProxyListener;

struct hknpCharacterProxy
{
    uint8_t unk00[0x100];
    hknpCharacterProxyListener** m_listeners_m_data;
    uint32_t m_listeners_m_size;
    void onPostSolveSignal();
};

class hknpCharacterProxyListener
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void processConstraintsCallback();
    virtual void contactAddedCallback();
    virtual void contactRemovedCallback();
    virtual void characterInteractionCallback();
    virtual void objectInteractionCallback();
    virtual void shapeChangedCallback();
    virtual void characterCallback(hknpCharacterProxy* parent);
};

void hknpCharacterProxy::onPostSolveSignal()
{
    uint32_t count = m_listeners_m_size;
    if (count == 0)
        return;

    int index = (int)(count - 1);
    for (; index >= 0; --index)
    {
        hknpCharacterProxyListener* child = m_listeners_m_data[index];
        child->characterCallback(this);
    }
}
}   // namespace ns_hknpCharacterProxy_onPostSolveSignal

// @f4 0x141a8bf70  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Events.cpp:58
namespace ns_hknpCharacterProxyInternals_fireContactAdded {
class hknpCharacterProxyListener
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void processConstraintsCallback();
    virtual void contactAddedCallback(void* owner, void* arg);
};

struct hknpCharacterProxyInternals
{
    uint8_t unk000[0x100];
    hknpCharacterProxyListener** m_listeners_m_data;
    uint32_t m_listeners_m_size;
    void fireContactAdded(void* arg);
};

void hknpCharacterProxyInternals::fireContactAdded(void* contact)
{
    uint32_t count = m_listeners_m_size;
    if (count == 0)
        return;

    for (int i = (int)(count - 1); i >= 0; --i)
    {
        hknpCharacterProxyListener* listener = m_listeners_m_data[i];
        listener->contactAddedCallback(this, contact);
    }
}
}   // namespace ns_hknpCharacterProxyInternals_fireContactAdded

// @f4 0x141a8bfe0  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Events.cpp:69
namespace ns_hknpCharacterProxyInternals_fireContactRemoved {
struct hknpCharacterProxyListener {
    void* vtable;
};

struct hknpCharacterProxy {
    struct Contact {
        char pad_0[64];
    };
    char pad_0[0x100];
    hknpCharacterProxyListener** m_listeners;
    int m_listener_count;
};

struct hknpCharacterProxyInternals : hknpCharacterProxy {
    void fireContactRemoved(const hknpCharacterProxy::Contact& contact) const; // src: PC_PDB_2019 0x141a8bfe0
};

void hknpCharacterProxyInternals::fireContactRemoved(const hknpCharacterProxy::Contact& contact) const {
    int size = this->m_listener_count;
    if (size != 0) {
        for (__int64 i = size - 1; i >= 0; --i) {
            hknpCharacterProxyListener* listener = this->m_listeners[i];
            void** vtbl = (void**)listener->vtable;
            ((void(*)(hknpCharacterProxyListener*, const hknpCharacterProxyInternals*, const hknpCharacterProxy::Contact*))vtbl[0x30 / 8])(listener, this, &contact);
        }
    }
}
}   // namespace ns_hknpCharacterProxyInternals_fireContactRemoved

// @f4 0x141a8c050  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Events.cpp:102
namespace ns_hknpCharacterProxyInternals_fireConstraintsProcessed {
struct hknpCharacterProxyListener
{
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void processConstraintsCallback(void* owner, void* arg1, void* arg2);
};

struct hknpCharacterProxyInternals
{
    char unk000[0x100];
    hknpCharacterProxyListener** m_listeners_m_data;
    uint32_t m_listeners_m_size;
    void fireConstraintsProcessed(void* manifold, void* input);
};

void hknpCharacterProxyInternals::fireConstraintsProcessed(void* manifold, void* input)
{
    uint32_t count = m_listeners_m_size;
    if (count == 0)
        return;

    int index = (int)(count - 1);
    for (; index >= 0; --index)
    {
        hknpCharacterProxyListener* listener = m_listeners_m_data[index];
        listener->processConstraintsCallback(this, manifold, input);
    }
}
}   // namespace ns_hknpCharacterProxyInternals_fireConstraintsProcessed

// @f4 0x141a8c0c0  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Events.cpp:80
namespace ns_hknpCharacterProxyInternals_fireCharacterInteraction {
class hknpCharacterProxy;
struct hknpCharacterProxyListener
{
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void processConstraintsCallback();
    virtual void contactAddedCallback();
    virtual void contactRemovedCallback();
    virtual void characterInteractionCallback(void* owner, void* arg1, void* arg2);
};

struct hknpCharacterProxyInternals
{
    char unk000[0x100];
    hknpCharacterProxyListener** m_listeners_m_data;
    uint32_t m_listeners_m_size;
    void fireCharacterInteraction(hknpCharacterProxy* otherProxy, void* contact);
};

void hknpCharacterProxyInternals::fireCharacterInteraction(hknpCharacterProxy* otherProxy, void* contact)
{
    uint32_t count = m_listeners_m_size;
    if (count == 0)
        return;

    int index = (int)(count - 1);
    for (; index >= 0; --index)
    {
        hknpCharacterProxyListener* listener = m_listeners_m_data[index];
        listener->characterInteractionCallback(this, otherProxy, contact);
    }
}
}   // namespace ns_hknpCharacterProxyInternals_fireCharacterInteraction

// @f4 0x141a8c130  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Events.cpp:91
namespace ns_hknpCharacterProxyInternals_fireObjectInteraction {
struct hknpCharacterProxyListener {
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void processConstraintsCallback();
    virtual void contactAddedCallback();
    virtual void contactRemovedCallback();
    virtual void characterInteractionCallback();
    virtual void objectInteractionCallback(void* owner, void* arg1, void* arg2);
};

struct hknpCharacterProxyInternals {
    char unk00[0x100];
    hknpCharacterProxyListener** m_listeners_m_data;
    uint32_t m_listeners_m_size;
    void fireObjectInteraction(void* input, void* output);
};

void hknpCharacterProxyInternals::fireObjectInteraction(void* input, void* output)
{
    uint32_t count = m_listeners_m_size;
    if (count == 0)
        return;

    int index = (int)(count - 1);
    for (; index >= 0; --index) {
        hknpCharacterProxyListener* listener = m_listeners_m_data[index];
        listener->objectInteractionCallback(this, input, output);
    }
}
}   // namespace ns_hknpCharacterProxyInternals_fireObjectInteraction

// @f4 0x141a8c1a0  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Events.cpp:113
namespace ns_hknpCharacterProxyInternals_fireShapeChanged {
class hknpCharacterProxyListener;

struct hknpCharacterProxyInternals
{
    uint8_t field00[0x100];
    hknpCharacterProxyListener** m_listeners_m_data;
    uint32_t m_listeners_m_size;
    void fireShapeChanged();
};

class hknpCharacterProxyListener
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void processConstraintsCallback();
    virtual void contactAddedCallback();
    virtual void contactRemovedCallback();
    virtual void characterInteractionCallback();
    virtual void objectInteractionCallback();
    virtual void shapeChangedCallback(hknpCharacterProxyInternals* parent);
};

void hknpCharacterProxyInternals::fireShapeChanged()
{
    uint32_t count = m_listeners_m_size;
    if (count == 0)
        return;

    int index = (int)(count - 1);
    if (index < 0)
        return;

    do
    {
        hknpCharacterProxyListener* child = m_listeners_m_data[index];
        child->shapeChangedCallback(this);
        --index;
    } while (index >= 0);
}
}   // namespace ns_hknpCharacterProxyInternals_fireShapeChanged

// @f4 0x141a8c1f0  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Events.cpp:125
namespace ns_hknpCharacterProxyInternals_fireTriggerVolumeInteraction {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


namespace hknpTriggerEvent
{
    enum Status
    {
    };
}

struct hknpCharacterProxyListener;

struct hknpCharacterProxyInternals
{
    uint8_t unknown000[0x100];
    hknpCharacterProxyListener** entries;
    int triggerCount;
    void fireTriggerVolumeInteraction(hknpBodyId bodyId, uint32_t index, hknpTriggerEvent::Status status) const;
};

struct hknpCharacterProxyListener
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void processConstraintsCallback();
    virtual void contactAddedCallback();
    virtual void contactRemovedCallback();
    virtual void characterInteractionCallback();
    virtual void objectInteractionCallback();
    virtual void shapeChangedCallback();
    virtual void characterCallback();
    virtual void triggerVolumeInteractionCallback(const hknpCharacterProxyInternals* object, hknpBodyId bodyId, uint32_t index, hknpTriggerEvent::Status status);
};

void hknpCharacterProxyInternals::fireTriggerVolumeInteraction(hknpBodyId triggerBodyId, uint32_t triggerShapeKey, hknpTriggerEvent::Status status) const
{
    int count = triggerCount;
    if (count != 0)
    {
        for (int i = count - 1; i >= 0; --i)
        {
            entries[i]->triggerVolumeInteractionCallback(this, triggerBodyId, triggerShapeKey, status);
        }
    }
}
}   // namespace ns_hknpCharacterProxyInternals_fireTriggerVolumeInteraction

// @f4 0x141a8c2a0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpCharacterProxyListener_pushBack {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hknpCharacterProxyListener;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141a8c2a0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hknpCharacterProxyListener*>::_pushBack(hkMemoryAllocator& alloc, hknpCharacterProxyListener* const& t);
}   // namespace ns_hkArrayBase_hknpCharacterProxyListener_pushBack

// @f4 0x141a8c340  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hknpCharacterProxyListener_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hknpCharacterProxyListener_hkContainerHeapAllocator_pushBack
