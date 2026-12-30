// Functions of bnet/UniquePtr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <memory>
#include <new>
#include <utility>
#include <vector>
#include <xmemory>
#include <type_traits>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1426c6970
namespace ns_bnet_UniquePtr_StaticCast_ExternalAccountInfo_BaseCallback {
namespace bnet {

class BaseTarget {};
class DerivedSource : public BaseTarget {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_ExternalAccountInfo_BaseCallback(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_ExternalAccountInfo_BaseCallback

// @f4 0x1426cf4f0
struct CallbackOwnedPointer {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer* MoveCallbackOwnedPointer(CallbackOwnedPointer* destination, CallbackOwnedPointer* source)
{
    const CallbackOwnedPointer::Release sourceRelease = source->release;
    const CallbackOwnedPointer::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}

// @f4 0x1426dbf60
namespace ns_bnet_UniquePtr_StaticCast_CdpAuthenticationResult_BaseCallback {
namespace bnet {

class BaseTarget {};
class DerivedSource : public BaseTarget {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_CdpAuthenticationResult_BaseCallback(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_CdpAuthenticationResult_BaseCallback

// @f4 0x1426dd540
namespace ns_bnet_UniquePtr_StaticCast_FixedString_40 {
namespace bnet {

class BaseTarget {};
class DerivedSource : public BaseTarget {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_FixedString_40(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_FixedString_40

// @f4 0x1426dddb0
// Returns the record's leading word.
void* bnet_UniquePtr_get_FixedString(void** record)
{
    return *record;
}
