// Functions of bnet/UniquePtr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <assert.h>
#include <intrin.h>
#include <type_traits>
#include <atomic>
#include <memory>
#include <chrono>
#include <vector>
#include <string.h>
#include <stdarg.h>
#include <xutility>
#include <cstdarg>
#include <utility>
#include <cstdint>
#include <winsock2.h>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <algorithm>
#include <cstring>
#include <xmmintrin.h>
#include <stdexcept>
#include <xmemory>
#include <bitset>
#include <Windows.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <xmemory0>
#include "shared/CallbackSlot.h"

// @f4 0x1425af180
namespace ns_bnet_UniquePtr_StaticCast_EmptyTerminationCB {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace {

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace

UniquePtr<void> bnet_UniquePtr_StaticCast_EmptyTerminationCB(UniquePtr<void>&& ptr, void (*newDeleter)(void*)) {
    return UniquePtr<void>(UniquePtr<void>(ptr.Release(), newDeleter));
}
}   // namespace ns_bnet_UniquePtr_StaticCast_EmptyTerminationCB

// @f4 0x1425af8f0
void bnet_UniquePtr_bnet_EmptyTerminationCB_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425af930
void bnet_UniquePtr_bnet_Job_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425afd70
namespace ns_bnet_UniquePtr_operator_assign_BNetErrorResult {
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
}   // namespace ns_bnet_UniquePtr_operator_assign_BNetErrorResult

// @f4 0x1425afde0
namespace ns_bnet_UniquePtr_operator_assign_BNetError {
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
}   // namespace ns_bnet_UniquePtr_operator_assign_BNetError

// @f4 0x1425b0ec0
void bnet_UniquePtr_bnet_EmptyTerminationCB_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425b0f00
void bnet_UniquePtr_bnet_Job_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425de9e0
namespace ns_bnet_UniquePtr_StaticCast_lambda_bcae189c {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace {

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace

UniquePtr<void> bnet_UniquePtr_StaticCast_lambda_bcae189c(UniquePtr<void>&& ptr, void (*newDeleter)(void*)) {
    return UniquePtr<void>(UniquePtr<void>(ptr.Release(), newDeleter));
}
}   // namespace ns_bnet_UniquePtr_StaticCast_lambda_bcae189c

// @f4 0x1425dea40
namespace ns_bnet_UniquePtr_StaticCast_lambda_c211967a {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace {

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace

UniquePtr<void> bnet_UniquePtr_StaticCast_lambda_c211967a(UniquePtr<void>&& ptr, void (*newDeleter)(void*)) {
    return UniquePtr<void>(UniquePtr<void>(ptr.Release(), newDeleter));
}
}   // namespace ns_bnet_UniquePtr_StaticCast_lambda_c211967a

// @f4 0x1425df3c0
namespace ns_bnet_UniquePtr_dtor_lambda_bcae189c {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_lambda_bcae189c(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_lambda_bcae189c

// @f4 0x1425df400
namespace ns_bnet_UniquePtr_dtor_lambda_c211967a {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_lambda_c211967a(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_lambda_c211967a

// @f4 0x1425df440
namespace ns_bnet_UniquePtr_bnet_LogoutFlow_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_LogoutFlow_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_LogoutFlow_dtor

// @f4 0x1425e02c0
namespace ns_bnet_UniquePtr_reset_lambda_bcae189c {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_lambda_bcae189c(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_lambda_bcae189c

// @f4 0x1425e0300
namespace ns_bnet_UniquePtr_reset_lambda_c211967a {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_lambda_c211967a(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_lambda_c211967a

// @f4 0x1425e0340
namespace ns_bnet_UniquePtr_bnet_LogoutFlow_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_LogoutFlow_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_LogoutFlow_reset

// @f4 0x1425e29b0
namespace ns_bnet_UniquePtr_bnet_BaseHttpRequest_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_BaseHttpRequest_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_BaseHttpRequest_dtor

// @f4 0x1425e5d50
namespace ns_bnet_UniquePtr_bnet_BaseHttpRequest_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_BaseHttpRequest_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_BaseHttpRequest_reset

// @f4 0x1425ec500
namespace ns_bnet_UniquePtr_bnet_Job_operator_assign {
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
}   // namespace ns_bnet_UniquePtr_bnet_Job_operator_assign

// @f4 0x1425eecf0
namespace ns_bnet_UniquePtr_StaticCast_lambda_9399aef1 {
// src: inferred from the pointer and deleter layout, the rollback helper,
// and the PC_PDB_2019 UniquePtr::StaticCast family. Payload type unknown.

namespace OwnerTransfer {
struct Payload;
typedef void (*Deleter)(Payload*);

class Owner {
    Payload* m_ptr;
    Deleter m_deleter;
    Owner(const Owner&);
    Owner& operator=(const Owner&);
public:
    Owner() : m_ptr(nullptr), m_deleter(nullptr) {}
    Owner(Payload* p, Deleter d) : m_ptr(p), m_deleter(d) {}
    Owner(Owner&& other) : m_ptr(other.Release()), m_deleter(other.m_deleter) {
        other.m_deleter = nullptr;
    }
    ~Owner() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }
    Payload* Release() {
        Payload* p = m_ptr;
        m_ptr = nullptr;
        return p;
    }
    void Reset(Payload* p, Deleter d) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
};
static_assert(sizeof(Owner) == 16, "ownership pair");
}
using namespace OwnerTransfer;

Owner bnet_UniquePtr_StaticCast_lambda_9399aef1(Owner&& source, Deleter newDeleter) {
    return Owner(Owner(source.Release(), newDeleter));
}
}   // namespace ns_bnet_UniquePtr_StaticCast_lambda_9399aef1

// @f4 0x1425eed50
namespace ns_bnet_UniquePtr_StaticCast_lambda_d7c73fab {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace {

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace

UniquePtr<void> bnet_UniquePtr_StaticCast_lambda_d7c73fab(UniquePtr<void>&& ptr, void (*newDeleter)(void*)) {
    return UniquePtr<void>(UniquePtr<void>(ptr.Release(), newDeleter));
}
}   // namespace ns_bnet_UniquePtr_StaticCast_lambda_d7c73fab

// @f4 0x1425eedb0
namespace ns_bnet_UniquePtr_bnet_HttpTransport_StaticCast_bnet_Job_bnet_HttpTransport {
// src: inferred from the pointer and deleter layout, the rollback helper,
// and the PC_PDB_2019 UniquePtr::StaticCast family. Payload type unknown.

namespace OwnerTransfer {
struct Payload;
typedef void (*Deleter)(Payload*);

class Owner {
    Payload* m_ptr;
    Deleter m_deleter;
    Owner(const Owner&);
    Owner& operator=(const Owner&);
public:
    Owner() : m_ptr(nullptr), m_deleter(nullptr) {}
    Owner(Payload* p, Deleter d) : m_ptr(p), m_deleter(d) {}
    Owner(Owner&& other) : m_ptr(other.Release()), m_deleter(other.m_deleter) {
        other.m_deleter = nullptr;
    }
    ~Owner() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }
    Payload* Release() {
        Payload* p = m_ptr;
        m_ptr = nullptr;
        return p;
    }
    void Reset(Payload* p, Deleter d) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
};
static_assert(sizeof(Owner) == 16, "ownership pair");
}
using namespace OwnerTransfer;

Owner bnet_UniquePtr_bnet_HttpTransport_StaticCast_bnet_Job_bnet_HttpTransport(Owner&& source, Deleter newDeleter) {
    return Owner(Owner(source.Release(), newDeleter));
}
}   // namespace ns_bnet_UniquePtr_bnet_HttpTransport_StaticCast_bnet_Job_bnet_HttpTransport

// @f4 0x1425f2020
namespace ns_bnet_UniquePtr_dtor_lambda_9399aef1 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_lambda_9399aef1(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_lambda_9399aef1

// @f4 0x1425f2060
namespace ns_bnet_UniquePtr_dtor_lambda_d7c73fab {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_lambda_d7c73fab(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_lambda_d7c73fab

// @f4 0x1425f20a0
namespace ns_bnet_UniquePtr_bnet_HttpTransport_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_HttpTransport_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_HttpTransport_dtor

// @f4 0x1425f2780
namespace ns_bnet_UniquePtr_bnet_BaseCallback_operator_assign {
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
}   // namespace ns_bnet_UniquePtr_bnet_BaseCallback_operator_assign

// @f4 0x1425f8770
namespace ns_bnet_UniquePtr_reset_lambda_9399aef1 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_lambda_9399aef1(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_lambda_9399aef1

// @f4 0x1425f87b0
namespace ns_bnet_UniquePtr_reset_lambda_d7c73fab {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_lambda_d7c73fab(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_lambda_d7c73fab

// @f4 0x1425f87f0
namespace ns_bnet_UniquePtr_bnet_HttpTransport_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_HttpTransport_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_HttpTransport_reset

// @f4 0x1425f9040
namespace ns_bnet_UniquePtr_StaticCast_lambda_ede56f28 {
// src: inferred from the pointer and deleter layout, the rollback helper,
// and the PC_PDB_2019 UniquePtr::StaticCast family. Payload type unknown.

namespace OwnerTransfer {
struct Payload;
typedef void (*Deleter)(Payload*);

class Owner {
    Payload* m_ptr;
    Deleter m_deleter;
    Owner(const Owner&);
    Owner& operator=(const Owner&);
public:
    Owner() : m_ptr(nullptr), m_deleter(nullptr) {}
    Owner(Payload* p, Deleter d) : m_ptr(p), m_deleter(d) {}
    Owner(Owner&& other) : m_ptr(other.Release()), m_deleter(other.m_deleter) {
        other.m_deleter = nullptr;
    }
    ~Owner() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }
    Payload* Release() {
        Payload* p = m_ptr;
        m_ptr = nullptr;
        return p;
    }
    void Reset(Payload* p, Deleter d) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
};
static_assert(sizeof(Owner) == 16, "ownership pair");
}
using namespace OwnerTransfer;

Owner bnet_UniquePtr_StaticCast_lambda_ede56f28(Owner&& source, Deleter newDeleter) {
    return Owner(Owner(source.Release(), newDeleter));
}
}   // namespace ns_bnet_UniquePtr_StaticCast_lambda_ede56f28

// @f4 0x1425f9d00
namespace ns_bnet_UniquePtr_dtor_lambda_ede56f28 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_lambda_ede56f28(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_lambda_ede56f28

// @f4 0x1425f9d40
namespace ns_bnet_UniquePtr_bnet_UserProcessor_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_UserProcessor_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_UserProcessor_dtor

// @f4 0x1425fb800
namespace ns_bnet_UniquePtr_reset_lambda_ede56f28 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_lambda_ede56f28(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_lambda_ede56f28

// @f4 0x1425fb840
namespace ns_bnet_UniquePtr_bnet_UserProcessor_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_UserProcessor_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_UserProcessor_reset

// @f4 0x1425fbb70
namespace ns_bnet_UniquePtr_StaticCast_bnet_std_void_t {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace bnet {

class BaseCallback;

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace bnet

bnet::UniquePtr<bnet::BaseCallback> bnet_UniquePtr_StaticCast_bnet_std_void_t(
    bnet::UniquePtr<bnet::BaseCallback>&& ptr,
    void (*newDeleter)(bnet::BaseCallback*))
{
    return bnet::UniquePtr<bnet::BaseCallback>(bnet::UniquePtr<bnet::BaseCallback>(ptr.Release(), newDeleter));
}
}   // namespace ns_bnet_UniquePtr_StaticCast_bnet_std_void_t

// @f4 0x1425fdd10
namespace ns_bnet_UniquePtr_StaticCast_lambda_4a6a5efa {
// src: inferred from the pointer and deleter layout, the rollback helper,
// and the PC_PDB_2019 UniquePtr::StaticCast family. Payload type unknown.

namespace OwnerTransfer {
struct Payload;
typedef void (*Deleter)(Payload*);

class Owner {
    Payload* m_ptr;
    Deleter m_deleter;
    Owner(const Owner&);
    Owner& operator=(const Owner&);
public:
    Owner() : m_ptr(nullptr), m_deleter(nullptr) {}
    Owner(Payload* p, Deleter d) : m_ptr(p), m_deleter(d) {}
    Owner(Owner&& other) : m_ptr(other.Release()), m_deleter(other.m_deleter) {
        other.m_deleter = nullptr;
    }
    ~Owner() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }
    Payload* Release() {
        Payload* p = m_ptr;
        m_ptr = nullptr;
        return p;
    }
    void Reset(Payload* p, Deleter d) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
};
static_assert(sizeof(Owner) == 16, "ownership pair");
}
using namespace OwnerTransfer;

Owner bnet_UniquePtr_StaticCast_lambda_4a6a5efa(Owner&& source, Deleter newDeleter) {
    return Owner(Owner(source.Release(), newDeleter));
}
}   // namespace ns_bnet_UniquePtr_StaticCast_lambda_4a6a5efa

// @f4 0x1425fdd70
namespace ns_bnet_UniquePtr_StaticCast_lambda_934f5db8 {
// src: inferred from the pointer and deleter layout, the rollback helper,
// and the PC_PDB_2019 UniquePtr::StaticCast family. Payload type unknown.

namespace OwnerTransfer {
struct Payload;
typedef void (*Deleter)(Payload*);

class Owner {
    Payload* m_ptr;
    Deleter m_deleter;
    Owner(const Owner&);
    Owner& operator=(const Owner&);
public:
    Owner() : m_ptr(nullptr), m_deleter(nullptr) {}
    Owner(Payload* p, Deleter d) : m_ptr(p), m_deleter(d) {}
    Owner(Owner&& other) : m_ptr(other.Release()), m_deleter(other.m_deleter) {
        other.m_deleter = nullptr;
    }
    ~Owner() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }
    Payload* Release() {
        Payload* p = m_ptr;
        m_ptr = nullptr;
        return p;
    }
    void Reset(Payload* p, Deleter d) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
};
static_assert(sizeof(Owner) == 16, "ownership pair");
}
using namespace OwnerTransfer;

Owner bnet_UniquePtr_StaticCast_lambda_934f5db8(Owner&& source, Deleter newDeleter) {
    return Owner(Owner(source.Release(), newDeleter));
}
}   // namespace ns_bnet_UniquePtr_StaticCast_lambda_934f5db8

// @f4 0x1425fddd0
namespace ns_bnet_UniquePtr_StaticCast_lambda_2a3d0974 {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace bnet {

class TargetObject;

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace bnet

bnet::UniquePtr<bnet::TargetObject> bnet_UniquePtr_StaticCast_lambda_2a3d0974(
    bnet::UniquePtr<bnet::TargetObject>&& ptr,
    void (*newDeleter)(bnet::TargetObject*))
{
    return bnet::UniquePtr<bnet::TargetObject>(bnet::UniquePtr<bnet::TargetObject>(ptr.Release(), newDeleter));
}
}   // namespace ns_bnet_UniquePtr_StaticCast_lambda_2a3d0974

// @f4 0x1425fee70
namespace ns_bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo

// @f4 0x1425feeb0
namespace ns_bnet_UniquePtr_dtor_lambda_4a6a5efa {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_lambda_4a6a5efa(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_lambda_4a6a5efa

// @f4 0x1425feef0
namespace ns_bnet_UniquePtr_dtor_lambda_934f5db8 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_lambda_934f5db8(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_lambda_934f5db8

// @f4 0x1425fef30
namespace ns_bnet_UniquePtr_dtor_lambda_2a3d0974 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_lambda_2a3d0974(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_lambda_2a3d0974

// @f4 0x1426006a0
namespace ns_bnet_UniquePtr_reset_SessionAuthResult_HttpResponseInfo {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_SessionAuthResult_HttpResponseInfo(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_SessionAuthResult_HttpResponseInfo

// @f4 0x1426006e0
namespace ns_bnet_UniquePtr_reset_lambda_4a6a5efa {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_lambda_4a6a5efa(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_lambda_4a6a5efa

// @f4 0x142600720
namespace ns_bnet_UniquePtr_reset_lambda_934f5db8 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_lambda_934f5db8(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_lambda_934f5db8

// @f4 0x142600760
namespace ns_bnet_UniquePtr_reset_lambda_2a3d0974 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_lambda_2a3d0974(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_lambda_2a3d0974

// @f4 0x142603600
namespace ns_bnet_UniquePtr_bnet_AnonymousAuthenticationFlow_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_AnonymousAuthenticationFlow_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_AnonymousAuthenticationFlow_dtor

// @f4 0x142603640
namespace ns_bnet_UniquePtr_bnet_ExternalServiceRetrieveAccountRequest_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_ExternalServiceRetrieveAccountRequest_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_ExternalServiceRetrieveAccountRequest_dtor

// @f4 0x142603680
namespace ns_bnet_UniquePtr_bnet_GameAccountExternalLinkConflictResolveFlow_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_GameAccountExternalLinkConflictResolveFlow_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_GameAccountExternalLinkConflictResolveFlow_dtor

// @f4 0x1426036c0
namespace ns_bnet_UniquePtr_bnet_GameAccountExternalLinkFlow_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_GameAccountExternalLinkFlow_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_GameAccountExternalLinkFlow_dtor

// @f4 0x142603700
namespace ns_bnet_UniquePtr_bnet_GameAccountGameCodeAuthenticationFlow_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_GameAccountGameCodeAuthenticationFlow_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_GameAccountGameCodeAuthenticationFlow_dtor

// @f4 0x142603740
namespace ns_bnet_UniquePtr_bnet_GameAccountLinkConflictResolveFlow_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_GameAccountLinkConflictResolveFlow_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_GameAccountLinkConflictResolveFlow_dtor

// @f4 0x142603780
namespace ns_bnet_UniquePtr_bnet_GameAccountLinkFlow_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_GameAccountLinkFlow_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_GameAccountLinkFlow_dtor

// @f4 0x1426037c0
namespace ns_bnet_UniquePtr_bnet_GameCodeAuthenticationFlow_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_GameCodeAuthenticationFlow_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_GameCodeAuthenticationFlow_dtor

// @f4 0x142603800
namespace ns_bnet_UniquePtr_bnet_RetrieveExternalAccountJob_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_RetrieveExternalAccountJob_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_RetrieveExternalAccountJob_dtor

// @f4 0x142603840
namespace ns_bnet_UniquePtr_bnet_SessionValidateRequest_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_SessionValidateRequest_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_SessionValidateRequest_dtor

// @f4 0x142605d30
namespace ns_bnet_UniquePtr_bnet_AnonymousAuthenticationFlow_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_AnonymousAuthenticationFlow_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_AnonymousAuthenticationFlow_reset

// @f4 0x142605d70
namespace ns_bnet_UniquePtr_bnet_ExternalServiceRetrieveAccountRequest_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_ExternalServiceRetrieveAccountRequest_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_ExternalServiceRetrieveAccountRequest_reset

// @f4 0x142605db0
namespace ns_bnet_UniquePtr_bnet_GameAccountExternalLinkConflictResolveFlow_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_GameAccountExternalLinkConflictResolveFlow_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_GameAccountExternalLinkConflictResolveFlow_reset

// @f4 0x142605df0
namespace ns_bnet_UniquePtr_bnet_GameAccountExternalLinkFlow_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_GameAccountExternalLinkFlow_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_GameAccountExternalLinkFlow_reset

// @f4 0x142605e30
namespace ns_bnet_UniquePtr_bnet_GameAccountGameCodeAuthenticationFlow_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_GameAccountGameCodeAuthenticationFlow_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_GameAccountGameCodeAuthenticationFlow_reset

// @f4 0x142605e70
namespace ns_bnet_UniquePtr_bnet_GameAccountLinkConflictResolveFlow_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_GameAccountLinkConflictResolveFlow_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_GameAccountLinkConflictResolveFlow_reset

// @f4 0x142605eb0
namespace ns_bnet_UniquePtr_bnet_GameAccountLinkFlow_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_GameAccountLinkFlow_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_GameAccountLinkFlow_reset

// @f4 0x142605ef0
namespace ns_bnet_UniquePtr_bnet_GameCodeAuthenticationFlow_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_GameCodeAuthenticationFlow_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_GameCodeAuthenticationFlow_reset

// @f4 0x142605f30
namespace ns_bnet_UniquePtr_bnet_RetrieveExternalAccountJob_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_RetrieveExternalAccountJob_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_RetrieveExternalAccountJob_reset

// @f4 0x142605f70
namespace ns_bnet_UniquePtr_bnet_SessionValidateRequest_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_SessionValidateRequest_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_SessionValidateRequest_reset

// @f4 0x142609230
namespace ns_bnet_UniquePtr_StaticCast_lambda_761a9567 {
// src: inferred from the pointer and deleter layout, the rollback helper,
// and the PC_PDB_2019 UniquePtr::StaticCast family. Payload type unknown.

namespace OwnerTransfer {
struct Payload;
typedef void (*Deleter)(Payload*);

class Owner {
    Payload* m_ptr;
    Deleter m_deleter;
    Owner(const Owner&);
    Owner& operator=(const Owner&);
public:
    Owner() : m_ptr(nullptr), m_deleter(nullptr) {}
    Owner(Payload* p, Deleter d) : m_ptr(p), m_deleter(d) {}
    Owner(Owner&& other) : m_ptr(other.Release()), m_deleter(other.m_deleter) {
        other.m_deleter = nullptr;
    }
    ~Owner() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }
    Payload* Release() {
        Payload* p = m_ptr;
        m_ptr = nullptr;
        return p;
    }
    void Reset(Payload* p, Deleter d) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
};
static_assert(sizeof(Owner) == 16, "ownership pair");
}
using namespace OwnerTransfer;

Owner bnet_UniquePtr_StaticCast_lambda_761a9567(Owner&& source, Deleter newDeleter) {
    return Owner(Owner(source.Release(), newDeleter));
}
}   // namespace ns_bnet_UniquePtr_StaticCast_lambda_761a9567

// @f4 0x142609290
namespace ns_bnet_UniquePtr_StaticCast_lambda_b03e91aa {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace bnet {

class TargetObject;

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace bnet

bnet::UniquePtr<bnet::TargetObject> bnet_UniquePtr_StaticCast_lambda_b03e91aa(
    bnet::UniquePtr<bnet::TargetObject>&& ptr,
    void (*newDeleter)(bnet::TargetObject*))
{
    return bnet::UniquePtr<bnet::TargetObject>(bnet::UniquePtr<bnet::TargetObject>(ptr.Release(), newDeleter));
}
}   // namespace ns_bnet_UniquePtr_StaticCast_lambda_b03e91aa

// @f4 0x1426092f0
namespace ns_bnet_UniquePtr_StaticCast_lambda_cb01a838 {
// src: inferred from the pointer and deleter layout, the rollback helper,
// and the PC_PDB_2019 UniquePtr::StaticCast family. Payload type unknown.

namespace OwnerTransfer {
struct Payload;
typedef void (*Deleter)(Payload*);

class Owner {
    Payload* m_ptr;
    Deleter m_deleter;
    Owner(const Owner&);
    Owner& operator=(const Owner&);
public:
    Owner() : m_ptr(nullptr), m_deleter(nullptr) {}
    Owner(Payload* p, Deleter d) : m_ptr(p), m_deleter(d) {}
    Owner(Owner&& other) : m_ptr(other.Release()), m_deleter(other.m_deleter) {
        other.m_deleter = nullptr;
    }
    ~Owner() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }
    Payload* Release() {
        Payload* p = m_ptr;
        m_ptr = nullptr;
        return p;
    }
    void Reset(Payload* p, Deleter d) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
};
static_assert(sizeof(Owner) == 16, "ownership pair");
}
using namespace OwnerTransfer;

Owner bnet_UniquePtr_StaticCast_lambda_cb01a838(Owner&& source, Deleter newDeleter) {
    return Owner(Owner(source.Release(), newDeleter));
}
}   // namespace ns_bnet_UniquePtr_StaticCast_lambda_cb01a838

// @f4 0x14260bed0
namespace ns_bnet_UniquePtr_dtor_lambda_761a9567 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_lambda_761a9567(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_lambda_761a9567

// @f4 0x14260bf10
namespace ns_bnet_UniquePtr_dtor_lambda_b03e91aa {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_lambda_b03e91aa(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_lambda_b03e91aa

// @f4 0x14260bf50
namespace ns_bnet_UniquePtr_dtor_lambda_cb01a838 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_lambda_cb01a838(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_lambda_cb01a838

// @f4 0x142610880
namespace ns_bnet_UniquePtr_reset_lambda_761a9567 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_lambda_761a9567(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_lambda_761a9567

// @f4 0x1426108c0
namespace ns_bnet_UniquePtr_reset_lambda_b03e91aa {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_lambda_b03e91aa(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_lambda_b03e91aa

// @f4 0x142610900
namespace ns_bnet_UniquePtr_reset_lambda_cb01a838 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_lambda_cb01a838(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_lambda_cb01a838

// @f4 0x142611230
namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_BalanceRequest_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_VCCS_Wallet_BalanceRequest_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_BalanceRequest_dtor

// @f4 0x142611270
namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseRequest_dtor {
struct OwnedResource
{
    void* resource;
    void (*release)(void* resource);

    void bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseRequest_dtor();
};

void OwnedResource::bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseRequest_dtor()
{
    if (release)
    {
        release(resource);
    }
    resource = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseRequest_dtor

// @f4 0x1426117c0
namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_BalanceRequest_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_VCCS_Wallet_BalanceRequest_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_BalanceRequest_reset

// @f4 0x142611800
namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseRequest_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseRequest_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseRequest_reset

// @f4 0x1426120e0
namespace ns_bnet_UniquePtr_dtor_Fulfillment {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_Fulfillment(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_Fulfillment

// @f4 0x142612b90
namespace ns_bnet_UniquePtr_reset_Fulfillment {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_Fulfillment(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_Fulfillment

// @f4 0x142613340
namespace ns_bnet_UniquePtr_bnet_VCCS_Catalog_GetItemRequest_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_VCCS_Catalog_GetItemRequest_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_VCCS_Catalog_GetItemRequest_dtor

// @f4 0x142613380
namespace ns_bnet_UniquePtr_bnet_VCCS_Catalog_ListItemsRequest_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_VCCS_Catalog_ListItemsRequest_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_VCCS_Catalog_ListItemsRequest_dtor

// @f4 0x142613d50
namespace ns_bnet_UniquePtr_bnet_VCCS_Catalog_GetItemRequest_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_VCCS_Catalog_GetItemRequest_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_VCCS_Catalog_GetItemRequest_reset

// @f4 0x142613d90
namespace ns_bnet_UniquePtr_bnet_VCCS_Catalog_ListItemsRequest_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_VCCS_Catalog_ListItemsRequest_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_VCCS_Catalog_ListItemsRequest_reset

// @f4 0x142614160
namespace ns_bnet_UniquePtr_bnet_Status_GetExtServerStatusRequest_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_Status_GetExtServerStatusRequest_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_Status_GetExtServerStatusRequest_dtor

// @f4 0x1426143a0
namespace ns_bnet_UniquePtr_bnet_Status_GetExtServerStatusRequest_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_Status_GetExtServerStatusRequest_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_Status_GetExtServerStatusRequest_reset

// @f4 0x142614810
namespace ns_bnet_UniquePtr_StaticCast_lambda_52f20290 {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_lambda_52f20290(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_lambda_52f20290

// @f4 0x142614bf0
namespace ns_bnet_UniquePtr_dtor_lambda_52f20290 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_lambda_52f20290(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_lambda_52f20290

// @f4 0x1426152c0
namespace ns_bnet_UniquePtr_reset_lambda_52f20290 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_lambda_52f20290(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_lambda_52f20290

// @f4 0x142615f80
namespace ns_bnet_UniquePtr_StaticCast_bnet_std_ChunkedUploadFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_bnet_std_ChunkedUploadFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_bnet_std_ChunkedUploadFlow

// @f4 0x142615fe0
namespace ns_bnet_UniquePtr_StaticCast_uint64_ChunkedUploadFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_uint64_ChunkedUploadFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_uint64_ChunkedUploadFlow

// @f4 0x142616040
namespace ns_bnet_UniquePtr_StaticCast_UgcChunkUploadResult_BaseCallback {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_UgcChunkUploadResult_BaseCallback(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_UgcChunkUploadResult_BaseCallback

// @f4 0x142616bb0
namespace ns_bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor

// @f4 0x142616bf0
namespace ns_bnet_UniquePtr_dtor_bnet_std_ChunkedUploadFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_bnet_std_ChunkedUploadFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_bnet_std_ChunkedUploadFlow

// @f4 0x142616c30
namespace ns_bnet_UniquePtr_dtor_uint64_ChunkedUploadFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_uint64_ChunkedUploadFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_uint64_ChunkedUploadFlow

// @f4 0x142616e90
namespace ns_bnet_UniquePtr_bnet_HttpTransport_operator_assign {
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
}   // namespace ns_bnet_UniquePtr_bnet_HttpTransport_operator_assign

// @f4 0x142618b50
namespace ns_bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_reset

// @f4 0x142618b90
namespace ns_bnet_UniquePtr_reset_bnet_std_ChunkedUploadFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_bnet_std_ChunkedUploadFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_bnet_std_ChunkedUploadFlow

// @f4 0x142618bd0
namespace ns_bnet_UniquePtr_reset_uint64_ChunkedUploadFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_uint64_ChunkedUploadFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_uint64_ChunkedUploadFlow

// @f4 0x142619e30
namespace ns_bnet_UniquePtr_StaticCast_bnet_std_DownloadFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_bnet_std_DownloadFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_bnet_std_DownloadFlow

// @f4 0x142619e90
namespace ns_bnet_UniquePtr_StaticCast_CdpFileInfoResult_DownloadFlow {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace bnet {

class TargetObject;

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace bnet

bnet::UniquePtr<bnet::TargetObject> bnet_UniquePtr_StaticCast_CdpFileInfoResult_DownloadFlow(
    bnet::UniquePtr<bnet::TargetObject>&& ptr,
    void (*newDeleter)(bnet::TargetObject*))
{
    return bnet::UniquePtr<bnet::TargetObject>(bnet::UniquePtr<bnet::TargetObject>(ptr.Release(), newDeleter));
}
}   // namespace ns_bnet_UniquePtr_StaticCast_CdpFileInfoResult_DownloadFlow

// @f4 0x142619ef0
namespace ns_bnet_UniquePtr_StaticCast_CdpKeyResult_DownloadFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_CdpKeyResult_DownloadFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_CdpKeyResult_DownloadFlow

// @f4 0x142619f50
namespace ns_bnet_UniquePtr_StaticCast_FileChunk_DownloadFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_FileChunk_DownloadFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_FileChunk_DownloadFlow

// @f4 0x142619fb0
namespace ns_bnet_UniquePtr_StaticCast_FileChunk_BaseCallback {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_FileChunk_BaseCallback(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_FileChunk_BaseCallback

// @f4 0x14261b7b0
namespace ns_bnet_UniquePtr_dtor_CdpFileInfoResult_HttpResponseInfo {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_CdpFileInfoResult_HttpResponseInfo(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_CdpFileInfoResult_HttpResponseInfo

// @f4 0x14261b7f0
namespace ns_bnet_UniquePtr_dtor_CdpKeyResult_HttpResponseInfo {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_CdpKeyResult_HttpResponseInfo(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_CdpKeyResult_HttpResponseInfo

// @f4 0x14261b830
namespace ns_bnet_UniquePtr_dtor_bnet_std_DownloadFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_bnet_std_DownloadFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_bnet_std_DownloadFlow

// @f4 0x14261b870
namespace ns_bnet_UniquePtr_dtor_CdpFileInfoResult_DownloadFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_CdpFileInfoResult_DownloadFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_CdpFileInfoResult_DownloadFlow

// @f4 0x14261b8b0
namespace ns_bnet_UniquePtr_dtor_CdpKeyResult_DownloadFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_CdpKeyResult_DownloadFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_CdpKeyResult_DownloadFlow

// @f4 0x14261b8f0
namespace ns_bnet_UniquePtr_dtor_FileChunk_DownloadFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_FileChunk_DownloadFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_FileChunk_DownloadFlow

// @f4 0x14261b930
namespace ns_bnet_UniquePtr_bnet_CdpFileInfoResult_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_CdpFileInfoResult_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_CdpFileInfoResult_dtor

// @f4 0x14261b970
namespace ns_bnet_UniquePtr_bnet_CdpKeyResult_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_CdpKeyResult_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_CdpKeyResult_dtor

// @f4 0x14261bcc0
namespace ns_bnet_UniquePtr_bnet_CdpFileInfoResult_operator_assign {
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
}   // namespace ns_bnet_UniquePtr_bnet_CdpFileInfoResult_operator_assign

// @f4 0x14261bd30
namespace ns_bnet_UniquePtr_bnet_CdpKeyResult_operator_assign {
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
}   // namespace ns_bnet_UniquePtr_bnet_CdpKeyResult_operator_assign

// @f4 0x14261ec00
namespace ns_bnet_UniquePtr_reset_CdpFileInfoResult_HttpResponseInfo {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_CdpFileInfoResult_HttpResponseInfo(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_CdpFileInfoResult_HttpResponseInfo

// @f4 0x14261ec40
namespace ns_bnet_UniquePtr_reset_CdpKeyResult_HttpResponseInfo {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_CdpKeyResult_HttpResponseInfo(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_CdpKeyResult_HttpResponseInfo

// @f4 0x14261ec80
namespace ns_bnet_UniquePtr_reset_bnet_std_DownloadFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_bnet_std_DownloadFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_bnet_std_DownloadFlow

// @f4 0x14261ecc0
namespace ns_bnet_UniquePtr_reset_CdpFileInfoResult_DownloadFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_CdpFileInfoResult_DownloadFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_CdpFileInfoResult_DownloadFlow

// @f4 0x14261ed00
namespace ns_bnet_UniquePtr_reset_CdpKeyResult_DownloadFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_CdpKeyResult_DownloadFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_CdpKeyResult_DownloadFlow

// @f4 0x14261ed40
namespace ns_bnet_UniquePtr_reset_FileChunk_DownloadFlow {
struct ReleasableHandle {
    void* object;
    void (*release)(void* object);
};

// src: reasoned name (calls the stored release callback on the object, then clears it)
void ReleasableHandle_Release(ReleasableHandle* handle)
{
    if (handle->release)
        handle->release(handle->object);
    handle->object = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_FileChunk_DownloadFlow

// @f4 0x14261ed80
namespace ns_bnet_UniquePtr_bnet_CdpFileInfoResult_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_CdpFileInfoResult_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_CdpFileInfoResult_reset

// @f4 0x14261edc0
namespace ns_bnet_UniquePtr_bnet_CdpKeyResult_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_CdpKeyResult_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_CdpKeyResult_reset

// @f4 0x142621000
namespace ns_bnet_UniquePtr_StaticCast_UgcPagedContentListResult_BaseCallback {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_UgcPagedContentListResult_BaseCallback(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_UgcPagedContentListResult_BaseCallback

// @f4 0x1426250a0
namespace ns_bnet_UniquePtr_StaticCast_Count {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_Count(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_Count

// @f4 0x142625c80
namespace ns_bnet_UniquePtr_dtor_Callback_FixedVector_Count {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_Callback_FixedVector_Count(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_Callback_FixedVector_Count

// @f4 0x142625cc0
namespace ns_bnet_UniquePtr_dtor_FixedVector_Count {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_FixedVector_Count(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_FixedVector_Count

// @f4 0x142625da0
namespace ns_bnet_UniquePtr_operator_assign_Count {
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
}   // namespace ns_bnet_UniquePtr_operator_assign_Count

// @f4 0x142627740
namespace ns_bnet_UniquePtr_reset_Callback_FixedVector_Count {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_Callback_FixedVector_Count(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_Callback_FixedVector_Count

// @f4 0x142627780
namespace ns_bnet_UniquePtr_reset_FixedVector_Count {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_FixedVector_Count(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_FixedVector_Count

// @f4 0x142627b00
namespace ns_bnet_UniquePtr_StaticCast_UgcType {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_UgcType(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_UgcType

// @f4 0x142628020
namespace ns_bnet_UniquePtr_dtor_UgcType {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_UgcType(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_UgcType

// @f4 0x142628bd0
__int64 bnet_UniquePtr_get_UgcType(const __int64* value)
{
    return *value;
}

// @f4 0x142628bf0
namespace ns_bnet_UniquePtr_reset_UgcType {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_UgcType(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_UgcType

// @f4 0x1426292b0
namespace ns_bnet_UniquePtr_StaticCast_UgcContent_BaseCallback {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_UgcContent_BaseCallback(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_UgcContent_BaseCallback

// @f4 0x14262a2d0
__int64 bnet_UniquePtr_get_Callback_UgcContent(const __int64* value)
{
    return *value;
}

// @f4 0x14262a420
namespace ns_bnet_UniquePtr_StaticCast_UgcUploadDetails {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_UgcUploadDetails(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_UgcUploadDetails

// @f4 0x14262a7d0
namespace ns_bnet_UniquePtr_dtor_UgcUploadDetails {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_UgcUploadDetails(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_UgcUploadDetails

// @f4 0x14262a810
namespace ns_bnet_UniquePtr_bnet_UgcUploadDetails_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_UgcUploadDetails_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_UgcUploadDetails_dtor

// @f4 0x14262a950
namespace ns_bnet_UniquePtr_bnet_UgcUploadDetails_operator_assign {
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
}   // namespace ns_bnet_UniquePtr_bnet_UgcUploadDetails_operator_assign

// @f4 0x14262b2d0
namespace ns_bnet_UniquePtr_reset_UgcUploadDetails {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_UgcUploadDetails(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_UgcUploadDetails

// @f4 0x14262b310
namespace ns_bnet_UniquePtr_bnet_UgcUploadDetails_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_UgcUploadDetails_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_UgcUploadDetails_reset

// @f4 0x14262b980
namespace ns_bnet_UniquePtr_StaticCast_UgcCreationResult_BaseCallback {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_UgcCreationResult_BaseCallback(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_UgcCreationResult_BaseCallback

// @f4 0x14262e410
namespace ns_bnet_UniquePtr_StaticCast_FixedVector_UgcContent_25 {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_FixedVector_UgcContent_25(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_FixedVector_UgcContent_25

// @f4 0x14262ed40
__int64 bnet_UniquePtr_get_UgcContent_25(const __int64* value)
{
    return *value;
}

// @f4 0x14262f170
namespace ns_bnet_UniquePtr_StaticCast_UgcListCategoriesResult_BaseCallback {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_UgcListCategoriesResult_BaseCallback(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_UgcListCategoriesResult_BaseCallback

// @f4 0x1426313d0
namespace ns_bnet_UniquePtr_StaticCast_32_16 {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_32_16(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_32_16

// @f4 0x142631c20
namespace ns_bnet_UniquePtr_dtor_Callback_FixedVector_FixedString_32 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_Callback_FixedVector_FixedString_32(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_Callback_FixedVector_FixedString_32

// @f4 0x142631c60
namespace ns_bnet_UniquePtr_dtor_FixedVector_FixedString_32 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_FixedVector_FixedString_32(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_FixedVector_FixedString_32

// @f4 0x142631de0
struct ManagedCallbackValue {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
ManagedCallbackValue* TransferManagedCallbackValue(ManagedCallbackValue* destination, ManagedCallbackValue* source)
{
    const ManagedCallbackValue::Release sourceRelease = source->release;
    const ManagedCallbackValue::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const ManagedCallbackValue::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}

// @f4 0x142632f20
namespace ns_bnet_UniquePtr_reset_Callback_FixedVector_FixedString_32 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_Callback_FixedVector_FixedString_32(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_Callback_FixedVector_FixedString_32

// @f4 0x142632f60
namespace ns_bnet_UniquePtr_reset_FixedVector_FixedString_32 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_FixedVector_FixedString_32(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_FixedVector_FixedString_32

// @f4 0x1426336b0
namespace ns_bnet_UniquePtr_StaticCast_Platform {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_Platform(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_Platform

// @f4 0x142633b90
namespace ns_bnet_UniquePtr_dtor_Callback_FixedVector_Platform {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_Callback_FixedVector_Platform(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_Callback_FixedVector_Platform

// @f4 0x142633bd0
namespace ns_bnet_UniquePtr_dtor_FixedVector_Platform {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_FixedVector_Platform(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_FixedVector_Platform

// @f4 0x142633c70
namespace ns_bnet_UniquePtr_operator_assign_Platform {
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
}   // namespace ns_bnet_UniquePtr_operator_assign_Platform

// @f4 0x142634870
namespace ns_bnet_UniquePtr_get_Platform {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get_Platform(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_UniquePtr_get_Platform

// @f4 0x142634960
namespace ns_bnet_UniquePtr_reset_Callback_FixedVector_Platform {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_Callback_FixedVector_Platform(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_Callback_FixedVector_Platform

// @f4 0x1426349a0
namespace ns_bnet_UniquePtr_reset_FixedVector_Platform {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_FixedVector_Platform(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_FixedVector_Platform

// @f4 0x142634f30
namespace ns_bnet_UniquePtr_StaticCast_128_8 {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_128_8(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_128_8

// @f4 0x1426359b0
namespace ns_bnet_UniquePtr_dtor_Callback_FixedVector_FixedString_128 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_Callback_FixedVector_FixedString_128(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_Callback_FixedVector_FixedString_128

// @f4 0x1426359f0
namespace ns_bnet_UniquePtr_dtor_FixedVector_FixedString_128 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_FixedVector_FixedString_128(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_FixedVector_FixedString_128

// @f4 0x142635b70
namespace ns_bnet_UniquePtr_operator_assign_128_8 {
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
}   // namespace ns_bnet_UniquePtr_operator_assign_128_8

// @f4 0x142636be0
namespace ns_bnet_UniquePtr_reset_Callback_FixedVector_FixedString_128 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_Callback_FixedVector_FixedString_128(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_Callback_FixedVector_FixedString_128

// @f4 0x142636c20
namespace ns_bnet_UniquePtr_reset_FixedVector_FixedString_128 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_FixedVector_FixedString_128(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_FixedVector_FixedString_128

// @f4 0x142637110
namespace ns_bnet_UniquePtr_StaticCast_UgcAuthor {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_UgcAuthor(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_UgcAuthor

// @f4 0x1426375d0
namespace ns_bnet_UniquePtr_dtor_Callback_FixedVector_UgcAuthor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_Callback_FixedVector_UgcAuthor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_Callback_FixedVector_UgcAuthor

// @f4 0x142637610
namespace ns_bnet_UniquePtr_dtor_FixedVector_UgcAuthor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_FixedVector_UgcAuthor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_FixedVector_UgcAuthor

// @f4 0x1426376f0
namespace ns_bnet_UniquePtr_operator_assign_UgcAuthor {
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
}   // namespace ns_bnet_UniquePtr_operator_assign_UgcAuthor

// @f4 0x142638170
namespace ns_bnet_UniquePtr_reset_Callback_FixedVector_UgcAuthor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_Callback_FixedVector_UgcAuthor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_Callback_FixedVector_UgcAuthor

// @f4 0x1426381b0
namespace ns_bnet_UniquePtr_reset_FixedVector_UgcAuthor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_FixedVector_UgcAuthor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_FixedVector_UgcAuthor

// @f4 0x142638370
namespace ns_bnet_UniquePtr_StaticCast_UgcNotification {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_UgcNotification(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_UgcNotification

// @f4 0x142638920
namespace ns_bnet_UniquePtr_dtor_Callback_FixedVector_UgcNotification {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_Callback_FixedVector_UgcNotification(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_Callback_FixedVector_UgcNotification

// @f4 0x142638960
namespace ns_bnet_UniquePtr_dtor_FixedVector_UgcNotification {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_FixedVector_UgcNotification(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_FixedVector_UgcNotification

// @f4 0x142638b90
namespace ns_bnet_UniquePtr_operator_assign_UgcNotification {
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
}   // namespace ns_bnet_UniquePtr_operator_assign_UgcNotification

// @f4 0x142639690
namespace ns_bnet_UniquePtr_reset_Callback_FixedVector_UgcNotification {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_Callback_FixedVector_UgcNotification(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_Callback_FixedVector_UgcNotification

// @f4 0x1426396d0
namespace ns_bnet_UniquePtr_reset_FixedVector_UgcNotification {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_FixedVector_UgcNotification(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_FixedVector_UgcNotification

// @f4 0x1426399d0
namespace ns_bnet_UniquePtr_StaticCast_Callback {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_Callback(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_Callback

// @f4 0x14263b4d0
namespace ns_bnet_UniquePtr_dtor_FixedVector {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_FixedVector(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_FixedVector

// @f4 0x14263c6c0
namespace ns_bnet_UniquePtr_reset_FixedVector {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_FixedVector(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_FixedVector

// @f4 0x14263e300
namespace ns_bnet_UniquePtr_StaticCast_UgcReleaseNote {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_UgcReleaseNote(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_UgcReleaseNote

// @f4 0x14263e600
namespace ns_bnet_UniquePtr_dtor_UgcReleaseNote {
// A resource pointer with the function that releases it.
struct OwnedResource
{
    void* resource;
    void (*release)(void* resource);  // 0x08

    void bnet_UniquePtr_dtor_UgcReleaseNote();
};

// Releases the resource, if a release function is set, and clears the pointer.
void OwnedResource::bnet_UniquePtr_dtor_UgcReleaseNote()
{
    if (release)
        release(resource);
    resource = 0;
}
}   // namespace ns_bnet_UniquePtr_dtor_UgcReleaseNote

// @f4 0x14263f510
__int64 bnet_UniquePtr_get_UgcReleaseNote(const __int64* value)
{
    return *value;
}

// @f4 0x14263f530
namespace ns_bnet_UniquePtr_reset_UgcReleaseNote {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_UgcReleaseNote(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_UgcReleaseNote

// @f4 0x142647d40
namespace ns_bnet_UniquePtr_bnet_WinHttpTransport_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_WinHttpTransport_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_WinHttpTransport_dtor

// @f4 0x142647f10
namespace ns_bnet_UniquePtr_bnet_WinHttpTransport_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_WinHttpTransport_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_WinHttpTransport_reset

// @f4 0x142649eb0
namespace ns_bnet_UniquePtr_StaticCast_lambda_588386b9 {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_lambda_588386b9(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_lambda_588386b9

// @f4 0x14264a2b0
namespace ns_bnet_UniquePtr_dtor_lambda_588386b9 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_lambda_588386b9(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_lambda_588386b9

// @f4 0x14264ac40
namespace ns_bnet_UniquePtr_reset_lambda_588386b9 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_lambda_588386b9(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_lambda_588386b9

// @f4 0x14264c6f0
namespace ns_bnet_UniquePtr_StaticCast_bool_BaseCallback {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_bool_BaseCallback(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_bool_BaseCallback

// @f4 0x14264cfe0
namespace ns_bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo_get {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo_get(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo_get

// @f4 0x14264d9e0
namespace ns_bnet_UniquePtr_StaticCast_bnet_std_ListLegalDocumentsFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_bnet_std_ListLegalDocumentsFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_bnet_std_ListLegalDocumentsFlow

// @f4 0x14264da40
namespace ns_bnet_UniquePtr_StaticCast_LegalDocument_ListLegalDocumentsFlow {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace bnet {

class TargetObject;

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace bnet

bnet::UniquePtr<bnet::TargetObject> bnet_UniquePtr_StaticCast_LegalDocument_ListLegalDocumentsFlow(
    bnet::UniquePtr<bnet::TargetObject>&& ptr,
    void (*newDeleter)(bnet::TargetObject*))
{
    return bnet::UniquePtr<bnet::TargetObject>(bnet::UniquePtr<bnet::TargetObject>(ptr.Release(), newDeleter));
}
}   // namespace ns_bnet_UniquePtr_StaticCast_LegalDocument_ListLegalDocumentsFlow

// @f4 0x14264daa0
namespace ns_bnet_UniquePtr_StaticCast_LegalDocument_5 {
// src: PDB 1.10.155
namespace bnet {
class LegalDocument;
class HttpResponseInfo;
class BaseCallback {};

namespace _impl {
template <class T> class StdAllocator;
template <class T, int Capacity, int Growth, class Allocator> class FixedVector;
}

template <class T, class Info> class Callback : public BaseCallback {};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr(T* ptr, Deleter deleter) : ptr(ptr), deleter(deleter) {}
    UniquePtr(UniquePtr&& src) : ptr(src.Release()), deleter(src.deleter) {}

    ~UniquePtr() {
        if (ptr)
            deleter(ptr);
    }

    T* Release() {
        T* result = ptr;
        ptr = 0;
        return result;
    }

private:
    T* ptr;
    Deleter deleter;
};

typedef _impl::FixedVector<LegalDocument, 5, 1, _impl::StdAllocator<LegalDocument> > Documents;
typedef Callback<UniquePtr<Documents>, HttpResponseInfo> DocumentCallback;

}

// src: PDB 1.10.155
// bnet::UniquePtr<DocumentCallback>::StaticCast<BaseCallback, DocumentCallback>
bnet::UniquePtr<bnet::BaseCallback> bnet_UniquePtr_StaticCast_LegalDocument_5(
    bnet::UniquePtr<bnet::DocumentCallback>&& src, void (*deleter)(bnet::BaseCallback*)) {
    bnet::UniquePtr<bnet::DocumentCallback> owner(static_cast<bnet::UniquePtr<bnet::DocumentCallback>&&>(src));
    return bnet::UniquePtr<bnet::BaseCallback>(owner.Release(), deleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_LegalDocument_5

// @f4 0x14264db00
namespace ns_bnet_UniquePtr_StaticCast_FileDownloader {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_FileDownloader(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_FileDownloader

// @f4 0x14264ed40
namespace ns_bnet_UniquePtr_dtor_bnet_std_ListLegalDocumentsFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_bnet_std_ListLegalDocumentsFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_bnet_std_ListLegalDocumentsFlow

// @f4 0x14264ed80
namespace ns_bnet_UniquePtr_dtor_LegalDocument_ListLegalDocumentsFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_LegalDocument_ListLegalDocumentsFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_LegalDocument_ListLegalDocumentsFlow

// @f4 0x14264edc0
namespace ns_bnet_UniquePtr_bnet_FileDownloader_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_FileDownloader_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_FileDownloader_dtor

// @f4 0x14264f970
namespace ns_bnet_UniquePtr_reset_bnet_std_ListLegalDocumentsFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_bnet_std_ListLegalDocumentsFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_bnet_std_ListLegalDocumentsFlow

// @f4 0x14264f9b0
namespace ns_bnet_UniquePtr_reset_LegalDocument_ListLegalDocumentsFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_LegalDocument_ListLegalDocumentsFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_LegalDocument_ListLegalDocumentsFlow

// @f4 0x14264f9f0
namespace ns_bnet_UniquePtr_bnet_FileDownloader_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_FileDownloader_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_FileDownloader_reset

// @f4 0x14264fd40
namespace ns_bnet_UniquePtr_StaticCast_AccountLinkingResult_BaseCallback {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_AccountLinkingResult_BaseCallback(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_AccountLinkingResult_BaseCallback

// @f4 0x142651be0
namespace ns_bnet_UniquePtr_StaticCast_LegalDocument_AccountQuickCreateFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_LegalDocument_AccountQuickCreateFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_LegalDocument_AccountQuickCreateFlow

// @f4 0x142651c40
namespace ns_bnet_UniquePtr_StaticCast_BeamUserData_AccountQuickCreateFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_BeamUserData_AccountQuickCreateFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_BeamUserData_AccountQuickCreateFlow

// @f4 0x142652910
namespace ns_bnet_UniquePtr_dtor_BeamUserData_HttpResponseInfo {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_BeamUserData_HttpResponseInfo(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_BeamUserData_HttpResponseInfo

// @f4 0x142652950
namespace ns_bnet_UniquePtr_dtor_LegalDocument_AccountQuickCreateFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_LegalDocument_AccountQuickCreateFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_LegalDocument_AccountQuickCreateFlow

// @f4 0x142652990
namespace ns_bnet_UniquePtr_dtor_BeamUserData_AccountQuickCreateFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_BeamUserData_AccountQuickCreateFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_BeamUserData_AccountQuickCreateFlow

// @f4 0x1426529d0
namespace ns_bnet_UniquePtr_bnet_BeamAuthResult_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_BeamAuthResult_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_BeamAuthResult_dtor

// @f4 0x142652a10
namespace ns_bnet_UniquePtr_bnet_BeamUserData_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_BeamUserData_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_BeamUserData_dtor

// @f4 0x142652a50
namespace ns_bnet_UniquePtr_bnet_LegalDocumentContent_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_LegalDocumentContent_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_LegalDocumentContent_dtor

// @f4 0x142652ca0
namespace ns_bnet_UniquePtr_bnet_BeamUserData_operator_assign {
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
}   // namespace ns_bnet_UniquePtr_bnet_BeamUserData_operator_assign

// @f4 0x142653a70
namespace ns_bnet_UniquePtr_reset_BeamUserData_HttpResponseInfo {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_BeamUserData_HttpResponseInfo(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_BeamUserData_HttpResponseInfo

// @f4 0x142653ab0
namespace ns_bnet_UniquePtr_reset_LegalDocument_AccountQuickCreateFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_LegalDocument_AccountQuickCreateFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_LegalDocument_AccountQuickCreateFlow

// @f4 0x142653af0
namespace ns_bnet_UniquePtr_reset_BeamUserData_AccountQuickCreateFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_BeamUserData_AccountQuickCreateFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_BeamUserData_AccountQuickCreateFlow

// @f4 0x142653b30
namespace ns_bnet_UniquePtr_bnet_BeamAuthResult_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_BeamAuthResult_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_BeamAuthResult_reset

// @f4 0x142653b70
struct ManagedResource
{
    void* resource;
    void (*release)(void*);
};

void bnet_UniquePtr_bnet_BeamUserData_reset(ManagedResource* owner)
{
    if (owner->release)
        owner->release(owner->resource);
    owner->resource = 0;
}

// @f4 0x142653bb0
namespace ns_bnet_UniquePtr_bnet_LegalDocumentContent_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_LegalDocumentContent_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_LegalDocumentContent_reset

// @f4 0x142653fe0
namespace ns_bnet_UniquePtr_StaticCast_AnonymousAuthenticationFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_AnonymousAuthenticationFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_AnonymousAuthenticationFlow

// @f4 0x1426544a0
namespace ns_bnet_UniquePtr_dtor_AnonymousAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_AnonymousAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_AnonymousAuthenticationFlow

// @f4 0x1426546b0
namespace ns_bnet_UniquePtr_reset_AnonymousAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_AnonymousAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_AnonymousAuthenticationFlow

// @f4 0x1426549e0
namespace ns_bnet_UniquePtr_StaticCast_SessionAnonymousCreateFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_SessionAnonymousCreateFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_SessionAnonymousCreateFlow

// @f4 0x142654e90
namespace ns_bnet_UniquePtr_dtor_SessionAnonymousCreateFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_SessionAnonymousCreateFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_SessionAnonymousCreateFlow

// @f4 0x1426550a0
namespace ns_bnet_UniquePtr_reset_SessionAnonymousCreateFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_SessionAnonymousCreateFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_SessionAnonymousCreateFlow

// @f4 0x1426553f0
namespace ns_bnet_UniquePtr_StaticCast_SessionQuickCreateFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_SessionQuickCreateFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_SessionQuickCreateFlow

// @f4 0x142655900
namespace ns_bnet_UniquePtr_dtor_SessionQuickCreateFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_SessionQuickCreateFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_SessionQuickCreateFlow

// @f4 0x142655b20
namespace ns_bnet_UniquePtr_reset_SessionQuickCreateFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_SessionQuickCreateFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_SessionQuickCreateFlow

// @f4 0x1426564b0
namespace ns_bnet_UniquePtr_bnet_BaseCallback_ctor_BeamAuthResult {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

Object* bnet_UniquePtr_bnet_BaseCallback_ctor_BeamAuthResult(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	unsigned __int64 v0 = apArg1->u8;
	apThis->u8 = v0;
	apArg1->u0 = 0;
	apArg1->u8 = 0;
	return apThis;
}
}   // namespace ns_bnet_UniquePtr_bnet_BaseCallback_ctor_BeamAuthResult

// @f4 0x142656c90
namespace ns_bnet_UniquePtr_StaticCast_BeamAuthResult_UserCredentialsAuthenticationFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_BeamAuthResult_UserCredentialsAuthenticationFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_BeamAuthResult_UserCredentialsAuthenticationFlow

// @f4 0x142656cf0
namespace ns_bnet_UniquePtr_StaticCast_SessionAuthResult_UserCredentialsAuthenticationFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_SessionAuthResult_UserCredentialsAuthenticationFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_SessionAuthResult_UserCredentialsAuthenticationFlow

// @f4 0x1426576f0
namespace ns_bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo

// @f4 0x142657730
namespace ns_bnet_UniquePtr_dtor_BeamAuthResult_UserCredentialsAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_BeamAuthResult_UserCredentialsAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_BeamAuthResult_UserCredentialsAuthenticationFlow

// @f4 0x142657770
namespace ns_bnet_UniquePtr_dtor_SessionAuthResult_UserCredentialsAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_SessionAuthResult_UserCredentialsAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_SessionAuthResult_UserCredentialsAuthenticationFlow

// @f4 0x1426577c0
namespace ns_bnet_UniquePtr_bnet_BeamAuthResult_operator_assign {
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
}   // namespace ns_bnet_UniquePtr_bnet_BeamAuthResult_operator_assign

// @f4 0x142657d30
namespace ns_bnet_UniquePtr_reset_BeamAuthResult_HttpResponseInfo {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_BeamAuthResult_HttpResponseInfo(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_BeamAuthResult_HttpResponseInfo

// @f4 0x142657d70
namespace ns_bnet_UniquePtr_reset_BeamAuthResult_UserCredentialsAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_BeamAuthResult_UserCredentialsAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_BeamAuthResult_UserCredentialsAuthenticationFlow

// @f4 0x142657db0
namespace ns_bnet_UniquePtr_reset_SessionAuthResult_UserCredentialsAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_SessionAuthResult_UserCredentialsAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_SessionAuthResult_UserCredentialsAuthenticationFlow

// @f4 0x142658930
namespace ns_bnet_UniquePtr_StaticCast_bnet_std_ExternalAuthenticationFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_bnet_std_ExternalAuthenticationFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_bnet_std_ExternalAuthenticationFlow

// @f4 0x142658990
namespace ns_bnet_UniquePtr_StaticCast_BeamAuthResult_ExternalAuthenticationFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_BeamAuthResult_ExternalAuthenticationFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_BeamAuthResult_ExternalAuthenticationFlow

// @f4 0x1426589f0
namespace ns_bnet_UniquePtr_StaticCast_SessionAuthResult_ExternalAuthenticationFlow {
// src: PDB 1.10.155
namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class ExternalAuthenticationFlow;
template <class Result, class Info> class Callback {};
template <class Base, class Flow> class CallbackBind : public Base {};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr(UniquePtr&& other) : ptr(other.Release()), deleter(other.deleter) {}

    ~UniquePtr() {
        if (ptr)
            deleter(ptr);
    }

    T* Release() {
        T* value = ptr;
        ptr = nullptr;
        return value;
    }

private:
    T* ptr;
    Deleter deleter;
};

typedef Callback<SessionAuthResult, HttpResponseInfo> AuthCallback;
typedef CallbackBind<AuthCallback, ExternalAuthenticationFlow> AuthBinding;

// src: reasoned name for UniquePtr<AuthCallback> with its out-of-line destructor
class AuthCallbackPtr_dtor_bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo {
public:
    typedef void (*Deleter)(AuthCallback*);

    AuthCallbackPtr_dtor_bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo(AuthCallback* value, Deleter destroy)
        : ptr(value), deleter(destroy) {}
    ~AuthCallbackPtr_dtor_bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo();

private:
    AuthCallback* ptr;
    Deleter deleter;
};

typedef AuthCallbackPtr_dtor_bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo AuthCallbackPtr;

}

using namespace bnet;

// src: PDB 1.10.155
// UniquePtr<AuthBinding>::StaticCast<AuthCallback, AuthBinding>
AuthCallbackPtr bnet_UniquePtr_StaticCast_SessionAuthResult_ExternalAuthenticationFlow(UniquePtr<AuthBinding>&& src, void (*destroy)(AuthCallback*)) {
    UniquePtr<AuthBinding> binding(static_cast<UniquePtr<AuthBinding>&&>(src));
    return AuthCallbackPtr(binding.Release(), destroy);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_SessionAuthResult_ExternalAuthenticationFlow

// @f4 0x1426597e0
namespace ns_bnet_UniquePtr_dtor_bnet_std_ExternalAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_bnet_std_ExternalAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_bnet_std_ExternalAuthenticationFlow

// @f4 0x142659820
namespace ns_bnet_UniquePtr_dtor_BeamAuthResult_ExternalAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_BeamAuthResult_ExternalAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_BeamAuthResult_ExternalAuthenticationFlow

// @f4 0x142659860
namespace ns_bnet_UniquePtr_dtor_SessionAuthResult_ExternalAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_SessionAuthResult_ExternalAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_SessionAuthResult_ExternalAuthenticationFlow

// @f4 0x14265a0b0
namespace ns_bnet_UniquePtr_reset_bnet_std_ExternalAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_bnet_std_ExternalAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_bnet_std_ExternalAuthenticationFlow

// @f4 0x14265a0f0
namespace ns_bnet_UniquePtr_reset_BeamAuthResult_ExternalAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_BeamAuthResult_ExternalAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_BeamAuthResult_ExternalAuthenticationFlow

// @f4 0x14265a130
namespace ns_bnet_UniquePtr_reset_SessionAuthResult_ExternalAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_SessionAuthResult_ExternalAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_SessionAuthResult_ExternalAuthenticationFlow

// @f4 0x14265a530
namespace ns_bnet_UniquePtr_StaticCast_GameCodeAuthenticationFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_GameCodeAuthenticationFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_GameCodeAuthenticationFlow

// @f4 0x14265a9c0
namespace ns_bnet_UniquePtr_dtor_GameCodeAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_GameCodeAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_GameCodeAuthenticationFlow

// @f4 0x14265abd0
namespace ns_bnet_UniquePtr_reset_GameCodeAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_GameCodeAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_GameCodeAuthenticationFlow

// @f4 0x14265b3a0
namespace ns_bnet_UniquePtr_StaticCast_bnet_std_UnlinkAccountFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_bnet_std_UnlinkAccountFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_bnet_std_UnlinkAccountFlow

// @f4 0x14265b400
namespace ns_bnet_UniquePtr_StaticCast_UpgradeTokenResult_UnlinkAccountFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_UpgradeTokenResult_UnlinkAccountFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_UpgradeTokenResult_UnlinkAccountFlow

// @f4 0x14265bf60
namespace ns_bnet_UniquePtr_dtor_UpgradeTokenResult_HttpResponseInfo {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_UpgradeTokenResult_HttpResponseInfo(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_UpgradeTokenResult_HttpResponseInfo

// @f4 0x14265bfa0
namespace ns_bnet_UniquePtr_dtor_bnet_std_UnlinkAccountFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_bnet_std_UnlinkAccountFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_bnet_std_UnlinkAccountFlow

// @f4 0x14265bfe0
namespace ns_bnet_UniquePtr_dtor_UpgradeTokenResult_UnlinkAccountFlow {
struct Resource;

struct ResourceHolder
{
    Resource* resource;
    void (*release)(Resource*);
};

void bnet_UniquePtr_dtor_UpgradeTokenResult_UnlinkAccountFlow(ResourceHolder* holder)
{
    if (holder->release)
        holder->release(holder->resource);
    holder->resource = 0;
}
}   // namespace ns_bnet_UniquePtr_dtor_UpgradeTokenResult_UnlinkAccountFlow

// @f4 0x14265c020
namespace ns_bnet_UniquePtr_bnet_UpgradeTokenResult_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_UpgradeTokenResult_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_UpgradeTokenResult_dtor

// @f4 0x14265c150
namespace ns_bnet_UniquePtr_bnet_UpgradeTokenResult_operator_assign {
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
}   // namespace ns_bnet_UniquePtr_bnet_UpgradeTokenResult_operator_assign

// @f4 0x14265ca50
namespace ns_bnet_UniquePtr_reset_UpgradeTokenResult_HttpResponseInfo {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_UpgradeTokenResult_HttpResponseInfo(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_UpgradeTokenResult_HttpResponseInfo

// @f4 0x14265ca90
namespace ns_bnet_UniquePtr_reset_bnet_std_UnlinkAccountFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_bnet_std_UnlinkAccountFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_bnet_std_UnlinkAccountFlow

// @f4 0x14265cad0
namespace ns_bnet_UniquePtr_reset_UpgradeTokenResult_UnlinkAccountFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_UpgradeTokenResult_UnlinkAccountFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_UpgradeTokenResult_UnlinkAccountFlow

// @f4 0x14265cb10
namespace ns_bnet_UniquePtr_bnet_UpgradeTokenResult_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_UpgradeTokenResult_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_UpgradeTokenResult_reset

// @f4 0x14265d780
namespace ns_bnet_UniquePtr_bnet_BaseCallback_ctor_TwitchAccountInfoResult {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

Object* bnet_UniquePtr_bnet_BaseCallback_ctor_TwitchAccountInfoResult(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	unsigned __int64 v0 = apArg1->u8;
	apThis->u8 = v0;
	apArg1->u0 = 0;
	apArg1->u8 = 0;
	return apThis;
}
}   // namespace ns_bnet_UniquePtr_bnet_BaseCallback_ctor_TwitchAccountInfoResult

// @f4 0x14265d920
namespace ns_bnet_UniquePtr_StaticCast_TwitchAccountInfoResult {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_TwitchAccountInfoResult(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_TwitchAccountInfoResult

// @f4 0x14265dcf0
namespace ns_bnet_UniquePtr_dtor_TwitchAccountInfoResult {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_TwitchAccountInfoResult(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_TwitchAccountInfoResult

// @f4 0x14265dd30
namespace ns_bnet_UniquePtr_bnet_TwitchAccountInfoResult_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_TwitchAccountInfoResult_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_TwitchAccountInfoResult_dtor

// @f4 0x14265de50
namespace ns_bnet_UniquePtr_bnet_TwitchAccountInfoResult_operator_assign {
struct Resource;
typedef void (*ResourceRelease)(Resource* resource);

struct ResourceOwner
{
    Resource* resource;
    ResourceRelease release;

    ResourceOwner& bnet_UniquePtr_bnet_TwitchAccountInfoResult_operator_assign(ResourceOwner&& source);
};

ResourceOwner& ResourceOwner::bnet_UniquePtr_bnet_TwitchAccountInfoResult_operator_assign(ResourceOwner&& source)
{
    ResourceRelease oldRelease = release;
    release = source.release;
    Resource* incoming = source.resource;
    source.release = oldRelease;

    Resource* previous = resource;
    resource = incoming;
    ResourceRelease cleanup = source.release;
    source.resource = previous;
    if (cleanup)
        cleanup(previous);
    source.resource = 0;
    return *this;
}
}   // namespace ns_bnet_UniquePtr_bnet_TwitchAccountInfoResult_operator_assign

// @f4 0x14265e650
namespace ns_bnet_UniquePtr_get_TwitchAccountInfoResult {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get_TwitchAccountInfoResult(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_UniquePtr_get_TwitchAccountInfoResult

// @f4 0x14265e660
namespace ns_bnet_UniquePtr_reset_TwitchAccountInfoResult {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_TwitchAccountInfoResult(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_TwitchAccountInfoResult

// @f4 0x14265e6a0
namespace ns_bnet_UniquePtr_bnet_TwitchAccountInfoResult_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_TwitchAccountInfoResult_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_TwitchAccountInfoResult_reset

// @f4 0x14265f380
namespace ns_bnet_UniquePtr_StaticCast_SessionValidateResult {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_SessionValidateResult(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_SessionValidateResult

// @f4 0x14265f7a0
namespace ns_bnet_UniquePtr_dtor_SessionValidateResult {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_SessionValidateResult(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_SessionValidateResult

// @f4 0x14265f7e0
namespace ns_bnet_UniquePtr_bnet_SessionValidateResult_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_SessionValidateResult_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_SessionValidateResult_dtor

// @f4 0x14265f930
namespace ns_bnet_UniquePtr_bnet_SessionValidateResult_operator_assign {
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
}   // namespace ns_bnet_UniquePtr_bnet_SessionValidateResult_operator_assign

// @f4 0x1426600c0
namespace ns_bnet_UniquePtr_get_SessionValidateResult {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get_SessionValidateResult(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_UniquePtr_get_SessionValidateResult

// @f4 0x1426600d0
namespace ns_bnet_UniquePtr_reset_SessionValidateResult {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_SessionValidateResult(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_SessionValidateResult

// @f4 0x142660110
namespace ns_bnet_UniquePtr_bnet_SessionValidateResult_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_SessionValidateResult_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_SessionValidateResult_reset

// @f4 0x142660340
namespace ns_bnet_UniquePtr_StaticCast_AccountInfoResult {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_AccountInfoResult(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_AccountInfoResult

// @f4 0x142660630
namespace ns_bnet_UniquePtr_dtor_AccountInfoResult {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_AccountInfoResult(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_AccountInfoResult

// @f4 0x142660670
namespace ns_bnet_UniquePtr_bnet_AccountInfoResult_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_AccountInfoResult_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_AccountInfoResult_dtor

// @f4 0x142660790
namespace ns_bnet_UniquePtr_bnet_AccountInfoResult_operator_assign {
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
}   // namespace ns_bnet_UniquePtr_bnet_AccountInfoResult_operator_assign

// @f4 0x142660f00
namespace ns_bnet_UniquePtr_get_AccountInfoResult {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get_AccountInfoResult(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_UniquePtr_get_AccountInfoResult

// @f4 0x142660f10
namespace ns_bnet_UniquePtr_reset_AccountInfoResult {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_AccountInfoResult(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_AccountInfoResult

// @f4 0x142660f50
namespace ns_bnet_UniquePtr_bnet_AccountInfoResult_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_AccountInfoResult_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_AccountInfoResult_reset

// @f4 0x142661530
namespace ns_bnet_UniquePtr_StaticCast_RetrieveExternalAccountJob {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_RetrieveExternalAccountJob(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_RetrieveExternalAccountJob

// @f4 0x142661d30
namespace ns_bnet_UniquePtr_dtor_ExternalAccountInfo_HttpResponseInfo {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_ExternalAccountInfo_HttpResponseInfo(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_ExternalAccountInfo_HttpResponseInfo

// @f4 0x142661d70
namespace ns_bnet_UniquePtr_dtor_RetrieveExternalAccountJob {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_RetrieveExternalAccountJob(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_RetrieveExternalAccountJob

// @f4 0x142661db0
namespace ns_bnet_UniquePtr_bnet_ExternalAccountInfo_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_ExternalAccountInfo_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_ExternalAccountInfo_dtor

// @f4 0x142661df0
namespace ns_bnet_UniquePtr_bnet_RetrieveExternalAccountRequest_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_RetrieveExternalAccountRequest_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_RetrieveExternalAccountRequest_dtor

// @f4 0x142661e90
namespace ns_bnet_UniquePtr_bnet_ExternalAccountInfo_operator_assign {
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
}   // namespace ns_bnet_UniquePtr_bnet_ExternalAccountInfo_operator_assign

// @f4 0x142662840
namespace ns_bnet_UniquePtr_reset_ExternalAccountInfo_HttpResponseInfo {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_ExternalAccountInfo_HttpResponseInfo(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_ExternalAccountInfo_HttpResponseInfo

// @f4 0x142662880
namespace ns_bnet_UniquePtr_reset_RetrieveExternalAccountJob {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_RetrieveExternalAccountJob(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_RetrieveExternalAccountJob

// @f4 0x1426628c0
namespace ns_bnet_UniquePtr_bnet_ExternalAccountInfo_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_ExternalAccountInfo_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_ExternalAccountInfo_reset

// @f4 0x142662900
namespace ns_bnet_UniquePtr_bnet_RetrieveExternalAccountRequest_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_RetrieveExternalAccountRequest_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_RetrieveExternalAccountRequest_reset

// @f4 0x142662fb0
namespace ns_bnet_UniquePtr_StaticCast_ExternalIdAccountInfo {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_ExternalIdAccountInfo(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_ExternalIdAccountInfo

// @f4 0x142665500
namespace ns_bnet_UniquePtr_dtor_Callback_FixedVector_ExternalIdAccountInfo {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_Callback_FixedVector_ExternalIdAccountInfo(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_Callback_FixedVector_ExternalIdAccountInfo

// @f4 0x142665540
namespace ns_bnet_UniquePtr_dtor_FixedVector_ExternalIdAccountInfo {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_FixedVector_ExternalIdAccountInfo(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_FixedVector_ExternalIdAccountInfo

// @f4 0x142665710
namespace ns_bnet_UniquePtr_operator_assign_ExternalIdAccountInfo {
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
}   // namespace ns_bnet_UniquePtr_operator_assign_ExternalIdAccountInfo

// @f4 0x1426671a0
namespace ns_bnet_UniquePtr_reset_Callback_FixedVector_ExternalIdAccountInfo {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_Callback_FixedVector_ExternalIdAccountInfo(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_Callback_FixedVector_ExternalIdAccountInfo

// @f4 0x1426671e0
namespace ns_bnet_UniquePtr_reset_FixedVector_ExternalIdAccountInfo {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_FixedVector_ExternalIdAccountInfo(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_FixedVector_ExternalIdAccountInfo

// @f4 0x142667530
namespace ns_bnet_UniquePtr_swap {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void bnet_UniquePtr_swap(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u8;
	apThis->u8 = apArg1->u8;
	unsigned __int64 v1 = apArg1->u0;
	apArg1->u8 = v0;
	unsigned __int64 v2 = apThis->u0;
	apThis->u0 = v1;
	apArg1->u0 = v2;
}
}   // namespace ns_bnet_UniquePtr_swap

// @f4 0x142667700
namespace ns_bnet_UniquePtr_StaticCast_FixedString_2000 {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_FixedString_2000(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_FixedString_2000

// @f4 0x142667e30
namespace ns_bnet_UniquePtr_dtor_FixedString_2000 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_FixedString_2000(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_FixedString_2000

// @f4 0x142668640
namespace ns_bnet_UniquePtr_reset_FixedString_2000 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_FixedString_2000(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_FixedString_2000

// @f4 0x142668a50
namespace ns_bnet_UniquePtr_StaticCast_GameAccountLinkFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_GameAccountLinkFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_GameAccountLinkFlow

// @f4 0x142668ef0
namespace ns_bnet_UniquePtr_dtor_GameAccountLinkFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_GameAccountLinkFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_GameAccountLinkFlow

// @f4 0x142669100
namespace ns_bnet_UniquePtr_reset_GameAccountLinkFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_GameAccountLinkFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_GameAccountLinkFlow

// @f4 0x142669500
namespace ns_bnet_UniquePtr_StaticCast_GameAccountLinkConflictResolveFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_GameAccountLinkConflictResolveFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_GameAccountLinkConflictResolveFlow

// @f4 0x142669960
namespace ns_bnet_UniquePtr_dtor_GameAccountLinkConflictResolveFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_GameAccountLinkConflictResolveFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_GameAccountLinkConflictResolveFlow

// @f4 0x142669b70
namespace ns_bnet_UniquePtr_reset_GameAccountLinkConflictResolveFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_GameAccountLinkConflictResolveFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_GameAccountLinkConflictResolveFlow

// @f4 0x142669f70
namespace ns_bnet_UniquePtr_StaticCast_GameAccountExternalLinkConflictResolveFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_GameAccountExternalLinkConflictResolveFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_GameAccountExternalLinkConflictResolveFlow

// @f4 0x14266a3d0
namespace ns_bnet_UniquePtr_dtor_GameAccountExternalLinkConflictResolveFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_GameAccountExternalLinkConflictResolveFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_GameAccountExternalLinkConflictResolveFlow

// @f4 0x14266a5e0
namespace ns_bnet_UniquePtr_reset_GameAccountExternalLinkConflictResolveFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_GameAccountExternalLinkConflictResolveFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_GameAccountExternalLinkConflictResolveFlow

// @f4 0x14266ad00
namespace ns_bnet_UniquePtr_StaticCast_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow

// @f4 0x14266ad60
namespace ns_bnet_UniquePtr_StaticCast_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow

// @f4 0x14266b570
namespace ns_bnet_UniquePtr_dtor_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow

// @f4 0x14266b5b0
namespace ns_bnet_UniquePtr_dtor_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow

// @f4 0x14266b980
namespace ns_bnet_UniquePtr_reset_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow

// @f4 0x14266b9c0
namespace ns_bnet_UniquePtr_reset_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow

// @f4 0x14266c1e0
namespace ns_bnet_UniquePtr_StaticCast_bnet_std_GameAccountExternalAuthenticationFlow {
// src: PDB 1.10.155
namespace bnet_std {
    struct void_t;
}

namespace bnet {
    class HttpResponseInfo;
    class GameAccountExternalAuthenticationFlow;
    template <class Result, class Arg> class Callback {};
    template <class Base, class Owner> class CallbackBind : public Base {};

    typedef Callback<bnet_std::void_t, HttpResponseInfo> ResponseCallback;
    typedef CallbackBind<ResponseCallback, GameAccountExternalAuthenticationFlow> BoundCallback;

    // src: reasoned from the returned UniquePtr<ResponseCallback>.
    // Its only out-of-line member is the destructor, which supplies the placeholder name.
    class ResponseCallbackPtr_bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor {
    public:
        typedef void (*Deleter)(ResponseCallback*);

        ResponseCallbackPtr_bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor(ResponseCallback* callback, Deleter destroy)
            : ptr(callback), deleter(destroy) {}

        ResponseCallbackPtr_bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor(ResponseCallbackPtr_bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor&& other)
            : ptr(other.ptr), deleter(other.deleter) {
            other.ptr = nullptr;
        }

        ~ResponseCallbackPtr_bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    private:
        ResponseCallback* ptr;
        Deleter deleter;
    };

    typedef ResponseCallbackPtr_bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor ResponseCallbackPtr;

    template <class T>
    class UniquePtr {
    public:
        UniquePtr(UniquePtr&& other) : ptr(other.Release()), deleter(other.deleter) {}

        ~UniquePtr() {
            if (ptr)
                deleter(ptr);
        }

        T* Release() {
            T* result = ptr;
            ptr = nullptr;
            return result;
        }

    protected:
        static ResponseCallbackPtr StaticCast(UniquePtr&& source, ResponseCallbackPtr::Deleter deleter);

    private:
        T* ptr;
        void (*deleter)(T*);
    };

    // src: PDB 1.10.155
    template <>
    ResponseCallbackPtr UniquePtr<BoundCallback>::StaticCast(UniquePtr&& source,
                                                            ResponseCallbackPtr::Deleter deleter) {
        UniquePtr owner(static_cast<UniquePtr&&>(source));
        return ResponseCallbackPtr(owner.Release(), deleter);
    }
}
}   // namespace ns_bnet_UniquePtr_StaticCast_bnet_std_GameAccountExternalAuthenticationFlow

// @f4 0x14266c240
namespace ns_bnet_UniquePtr_StaticCast_SessionAuthResult_GameAccountExternalAuthenticationFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_SessionAuthResult_GameAccountExternalAuthenticationFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_SessionAuthResult_GameAccountExternalAuthenticationFlow

// @f4 0x14266c8e0
namespace ns_bnet_UniquePtr_dtor_bnet_std_GameAccountExternalAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_bnet_std_GameAccountExternalAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_bnet_std_GameAccountExternalAuthenticationFlow

// @f4 0x14266c920
namespace ns_bnet_UniquePtr_dtor_SessionAuthResult_GameAccountExternalAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_SessionAuthResult_GameAccountExternalAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_SessionAuthResult_GameAccountExternalAuthenticationFlow

// @f4 0x14266cf10
namespace ns_bnet_UniquePtr_reset_bnet_std_GameAccountExternalAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_bnet_std_GameAccountExternalAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_bnet_std_GameAccountExternalAuthenticationFlow

// @f4 0x14266cf50
namespace ns_bnet_UniquePtr_reset_SessionAuthResult_GameAccountExternalAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_SessionAuthResult_GameAccountExternalAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_SessionAuthResult_GameAccountExternalAuthenticationFlow

// @f4 0x14266d380
namespace ns_bnet_UniquePtr_StaticCast_GameAccountExternalLinkFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_GameAccountExternalLinkFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_GameAccountExternalLinkFlow

// @f4 0x14266d830
namespace ns_bnet_UniquePtr_dtor_GameAccountExternalLinkFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_GameAccountExternalLinkFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_GameAccountExternalLinkFlow

// @f4 0x14266da40
namespace ns_bnet_UniquePtr_reset_GameAccountExternalLinkFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_GameAccountExternalLinkFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_GameAccountExternalLinkFlow

// @f4 0x14266de40
namespace ns_bnet_UniquePtr_StaticCast_GameAccountGameCodeAuthenticationFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_GameAccountGameCodeAuthenticationFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_GameAccountGameCodeAuthenticationFlow

// @f4 0x14266e2d0
namespace ns_bnet_UniquePtr_dtor_GameAccountGameCodeAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_GameAccountGameCodeAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_GameAccountGameCodeAuthenticationFlow

// @f4 0x14266e4e0
namespace ns_bnet_UniquePtr_reset_GameAccountGameCodeAuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_GameAccountGameCodeAuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_GameAccountGameCodeAuthenticationFlow

// @f4 0x14266e8c0
namespace ns_bnet_UniquePtr_StaticCast_SessionResumeFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_SessionResumeFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_SessionResumeFlow

// @f4 0x14266ed50
namespace ns_bnet_UniquePtr_dtor_SessionResumeFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_SessionResumeFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_SessionResumeFlow

// @f4 0x14266ef60
namespace ns_bnet_UniquePtr_reset_SessionResumeFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_SessionResumeFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_SessionResumeFlow

// @f4 0x14266f3c0
namespace ns_bnet_UniquePtr_StaticCast_NewGameSessionFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_NewGameSessionFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_NewGameSessionFlow

// @f4 0x14266f970
namespace ns_bnet_UniquePtr_dtor_NewGameSessionFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_NewGameSessionFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_NewGameSessionFlow

// @f4 0x14266fda0
namespace ns_bnet_UniquePtr_reset_NewGameSessionFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_NewGameSessionFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_NewGameSessionFlow

// @f4 0x14266ffc0
namespace ns_bnet_UniquePtr_StaticCast_Vector_Entitlements_Item_BaseCallback {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_Vector_Entitlements_Item_BaseCallback(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_Vector_Entitlements_Item_BaseCallback

// @f4 0x142672570
namespace ns_bnet_UniquePtr_StaticCast_ConsumeResponse {
namespace bnet {

class BaseTarget_142672570 {};
class DerivedSource_142672570 : public BaseTarget_142672570 {};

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
bnet::UniquePtr<bnet::BaseTarget_142672570> bnet_UniquePtr_StaticCast_ConsumeResponse(
    bnet::UniquePtr<bnet::DerivedSource_142672570>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142672570*))
{
    bnet::UniquePtr<bnet::DerivedSource_142672570> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142672570>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142672570>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_ConsumeResponse

// @f4 0x142672d30
namespace ns_bnet_UniquePtr_dtor_ConsumeResponse {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_ConsumeResponse(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_ConsumeResponse

// @f4 0x1426744a0
namespace ns_bnet_UniquePtr_get_Entitlements {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get_Entitlements(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_UniquePtr_get_Entitlements

// @f4 0x1426744c0
namespace ns_bnet_UniquePtr_reset_ConsumeResponse {
// A resource handle paired with the function that releases it.
struct ReleasableHandle {
    void* handle;
    void (*release)(void* handle);
};

// Releases the handle through its callback, if any, and clears it.
void bnet_UniquePtr_reset_ConsumeResponse(ReleasableHandle* resource)
{
    if (resource->release)
        resource->release(resource->handle);
    resource->handle = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_ConsumeResponse

// @f4 0x142684d40
namespace ns_bnet_UniquePtr_StaticCast_VCCS_Wallet_Balance_BaseCallback {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_VCCS_Wallet_Balance_BaseCallback(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_VCCS_Wallet_Balance_BaseCallback

// @f4 0x1426859f0
namespace ns_bnet_UniquePtr_get_Balance {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get_Balance(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_UniquePtr_get_Balance

// @f4 0x142685d30
namespace ns_bnet_UniquePtr_StaticCast_VCCS_Wallet_PurchaseResult_BaseCallback {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_VCCS_Wallet_PurchaseResult_BaseCallback(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_VCCS_Wallet_PurchaseResult_BaseCallback

// @f4 0x1426861b0
namespace ns_bnet_UniquePtr_dtor_Mapping {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_Mapping(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_Mapping

// @f4 0x142686a10
namespace ns_bnet_UniquePtr_get_PurchaseResult {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get_PurchaseResult(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_UniquePtr_get_PurchaseResult

// @f4 0x142686a20
namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseResult_get {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseResult_get(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseResult_get

// @f4 0x142686a30
namespace ns_bnet_UniquePtr_reset_Mapping {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_Mapping(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_Mapping

// @f4 0x142687240
namespace ns_bnet_UniquePtr_StaticCast_bnet_std_UgcMtxPurchaseFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_bnet_std_UgcMtxPurchaseFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_bnet_std_UgcMtxPurchaseFlow

// @f4 0x1426872a0
namespace ns_bnet_UniquePtr_StaticCast_PurchaseResult_UgcMtxPurchaseFlow {
// src: PDB 1.10.155
namespace bnet {
namespace VCCS {
namespace Wallet {
class PurchaseResult;
}
}
class HttpResponseInfo;
class UgcMtxPurchaseFlow;
template <class Result, class Info> class Callback {};
template <class Base, class Owner> class CallbackBind : public Base {};
template <class T> class UniquePtr;

typedef Callback<UniquePtr<VCCS::Wallet::PurchaseResult>, HttpResponseInfo> PurchaseCallback;
typedef CallbackBind<PurchaseCallback, UgcMtxPurchaseFlow> BoundCallback;

// src: reasoned specialization of UniquePtr<PurchaseCallback>.
// The out-of-line destructor is identified by its function placeholder.
class PurchaseCallbackPtr_dtor_bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo {
public:
    PurchaseCallbackPtr_dtor_bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo(PurchaseCallback* object, void (*destroy)(PurchaseCallback*)) : ptr(object), deleter(destroy) {}
    PurchaseCallback* ptr;
    void (*deleter)(PurchaseCallback*);

    ~PurchaseCallbackPtr_dtor_bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo();
};
typedef PurchaseCallbackPtr_dtor_bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo PurchaseCallbackPtr;

template <>
class UniquePtr<BoundCallback> {
public:
    __forceinline explicit UniquePtr(UniquePtr&& other) : ptr(other.ptr), deleter(other.deleter) { other.ptr = 0; }
    BoundCallback* Release()
    {
        BoundCallback* object = ptr;
        ptr = 0;
        return object;
    }
    BoundCallback* ptr;
    void (*deleter)(BoundCallback*);

    ~UniquePtr() {
        if (ptr)
            deleter(ptr);
    }

    static PurchaseCallbackPtr StaticCast(UniquePtr&& src, void (*deleter)(PurchaseCallback*));
};

// src: PDB 1.10.155
PurchaseCallbackPtr UniquePtr<BoundCallback>::StaticCast(UniquePtr&& src,
                                                        void (*deleter)(PurchaseCallback*)) {
    UniquePtr owner(static_cast<UniquePtr&&>(src));
    return PurchaseCallbackPtr(owner.Release(), deleter);
}
}
}   // namespace ns_bnet_UniquePtr_StaticCast_PurchaseResult_UgcMtxPurchaseFlow

// @f4 0x142688d00
namespace ns_bnet_UniquePtr_dtor_bnet_std_UgcMtxPurchaseFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_bnet_std_UgcMtxPurchaseFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_bnet_std_UgcMtxPurchaseFlow

// @f4 0x142688d40
namespace ns_bnet_UniquePtr_dtor_PurchaseResult_UgcMtxPurchaseFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_PurchaseResult_UgcMtxPurchaseFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_PurchaseResult_UgcMtxPurchaseFlow

// @f4 0x14268a600
namespace ns_bnet_UniquePtr_reset_bnet_std_UgcMtxPurchaseFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_bnet_std_UgcMtxPurchaseFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_bnet_std_UgcMtxPurchaseFlow

// @f4 0x14268a640
namespace ns_bnet_UniquePtr_reset_PurchaseResult_UgcMtxPurchaseFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_PurchaseResult_UgcMtxPurchaseFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_PurchaseResult_UgcMtxPurchaseFlow

// @f4 0x14268af00
namespace ns_bnet_UniquePtr_StaticCast_VCCS_Catalog_Item_BaseCallback {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_VCCS_Catalog_Item_BaseCallback(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_VCCS_Catalog_Item_BaseCallback

// @f4 0x14268d8e0
namespace ns_bnet_UniquePtr_StaticCast_ListItemsResult {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_ListItemsResult(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_ListItemsResult

// @f4 0x14268f760
namespace ns_bnet_UniquePtr_dtor_ListItemsResult {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_ListItemsResult(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_ListItemsResult

// @f4 0x14268f7a0
struct CallbackForRelease {
    void* context;
    void (*release)(void*);
};

// src: REASONED; Releases and clears the callback context.
void bnet_UniquePtr_bnet_impl_Vector_bnet_VCCS_Catalog_Item_dtor(CallbackForRelease* callback) {
    if (callback->release) {
        callback->release(callback->context);
    }
    callback->context = nullptr;
}

// @f4 0x14268ffe0
namespace ns_bnet_UniquePtr_bnet_impl_Vector_bnet_VCCS_Catalog_Item_operator_assign {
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
}   // namespace ns_bnet_UniquePtr_bnet_impl_Vector_bnet_VCCS_Catalog_Item_operator_assign

// @f4 0x142692660
namespace ns_bnet_UniquePtr_reset_ListItemsResult {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_ListItemsResult(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_ListItemsResult

// @f4 0x1426926a0
namespace ns_bnet_UniquePtr_bnet_impl_Vector_bnet_VCCS_Catalog_Item_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_impl_Vector_bnet_VCCS_Catalog_Item_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_impl_Vector_bnet_VCCS_Catalog_Item_reset

// @f4 0x142692d30
namespace ns_bnet_UniquePtr_StaticCast_CMS_Message_5 {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_CMS_Message_5(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_CMS_Message_5

// @f4 0x1426951d0
namespace ns_bnet_UniquePtr_StaticCast_Status_ExtServerStatusResult_BaseCallback {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_Status_ExtServerStatusResult_BaseCallback(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_Status_ExtServerStatusResult_BaseCallback

// @f4 0x1426979b0
namespace ns_bnet_UniquePtr_StaticCast_uint64_BaseCallback {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_uint64_BaseCallback(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_uint64_BaseCallback

// @f4 0x1426982b0
namespace ns_bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_get {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_get(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_get

// @f4 0x142699b90
namespace ns_bnet_UniquePtr_StaticCast_CdpFileInfoResult_BaseCallback {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_CdpFileInfoResult_BaseCallback(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_CdpFileInfoResult_BaseCallback

// @f4 0x14269ce50
namespace ns_bnet_UniquePtr_StaticCast_CdpKeyResult_BaseCallback {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_CdpKeyResult_BaseCallback(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_CdpKeyResult_BaseCallback

// @f4 0x14269e140
namespace ns_bnet_UniquePtr_get_CdpKeyResult {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get_CdpKeyResult(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_UniquePtr_get_CdpKeyResult

// @f4 0x1426b9a20
namespace ns_bnet_UniquePtr_StaticCast_SessionAuthResult_BaseCallback {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace bnet {

class BaseCallback;

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace bnet

bnet::UniquePtr<bnet::BaseCallback> bnet_UniquePtr_StaticCast_SessionAuthResult_BaseCallback(
    bnet::UniquePtr<bnet::BaseCallback>&& ptr,
    void (*newDeleter)(bnet::BaseCallback*))
{
    return bnet::UniquePtr<bnet::BaseCallback>(bnet::UniquePtr<bnet::BaseCallback>(ptr.Release(), newDeleter));
}
}   // namespace ns_bnet_UniquePtr_StaticCast_SessionAuthResult_BaseCallback

// @f4 0x1426b9eb0
struct Object_1426b9eb0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get_SessionAuthResult(const Object_1426b9eb0* object)
{
    return object->value;
}

// @f4 0x1426ba9c0
namespace ns_bnet_UniquePtr_StaticCast_FileChunk_LegalDocument {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_FileChunk_LegalDocument(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_FileChunk_LegalDocument

// @f4 0x1426bac70
namespace ns_bnet_UniquePtr_dtor_FileChunk_LegalDocument {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_FileChunk_LegalDocument(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_FileChunk_LegalDocument

// @f4 0x1426bacd0
namespace ns_bnet_UniquePtr_operator_assign_bnet_std {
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
}   // namespace ns_bnet_UniquePtr_operator_assign_bnet_std

// @f4 0x1426bad40
namespace ns_bnet_UniquePtr_bnet_LegalDocumentContent_operator_assign {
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
}   // namespace ns_bnet_UniquePtr_bnet_LegalDocumentContent_operator_assign

// @f4 0x1426bb430
namespace ns_bnet_UniquePtr_reset_FileChunk_LegalDocument {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_FileChunk_LegalDocument(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_FileChunk_LegalDocument

// @f4 0x1426bdb70
namespace ns_bnet_UniquePtr_StaticCast_lambda_bfa368bf {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_lambda_bfa368bf(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_lambda_bfa368bf

// @f4 0x1426bdbd0
namespace ns_bnet_UniquePtr_StaticCast_40_AuthenticationFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_40_AuthenticationFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_40_AuthenticationFlow

// @f4 0x1426bdc30
namespace ns_bnet_UniquePtr_StaticCast_LegalDocument_AuthenticationFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_LegalDocument_AuthenticationFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_LegalDocument_AuthenticationFlow

// @f4 0x1426bdc90
namespace ns_bnet_UniquePtr_StaticCast_CdpAuthenticationResult_AuthenticationFlow {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_CdpAuthenticationResult_AuthenticationFlow(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_CdpAuthenticationResult_AuthenticationFlow

// @f4 0x1426bdcf0
namespace ns_bnet_UniquePtr_StaticCast_AccountResult_AccountAuthenticationStatus_BaseCallback {
// src: PDB 1.10.155
namespace bnet {
class BaseCallback {};
class AccountResult;
class AccountAuthenticationStatus;
template <class Result, class Status>
class Callback : public BaseCallback {};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr(T* ptr, Deleter deleter) : ptr(ptr), deleter(deleter) {}
    UniquePtr(UniquePtr&& other) : ptr(other.Release()), deleter(other.deleter) {}
    ~UniquePtr()
    {
        if (ptr)
            deleter(ptr);
    }

    T* Release()
    {
        T* result = ptr;
        ptr = 0;
        return result;
    }

    template <class Base, class Derived>
    static UniquePtr<Base> StaticCast(UniquePtr<Derived>&& src, void (*deleter)(Base*));

private:
    T* ptr;
    Deleter deleter;
};

typedef Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> AccountCallback;

// src: PDB 1.10.155
template <>
template <>
UniquePtr<BaseCallback> UniquePtr<AccountCallback>::StaticCast<BaseCallback, AccountCallback>(
    UniquePtr<AccountCallback>&& src, void (*deleter)(BaseCallback*))
{
    UniquePtr<AccountCallback> owner(static_cast<UniquePtr<AccountCallback>&&>(src));
    return UniquePtr<BaseCallback>(owner.Release(), deleter);
}
}
}   // namespace ns_bnet_UniquePtr_StaticCast_AccountResult_AccountAuthenticationStatus_BaseCallback

// @f4 0x1426bed50
namespace ns_bnet_UniquePtr_dtor_FixedString_40 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_FixedString_40(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_FixedString_40

// @f4 0x1426bed90
namespace ns_bnet_UniquePtr_dtor_CdpAuthenticationResult_HttpResponseInfo {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_CdpAuthenticationResult_HttpResponseInfo(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_CdpAuthenticationResult_HttpResponseInfo

// @f4 0x1426bedd0
namespace ns_bnet_UniquePtr_dtor_40_AuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_40_AuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_40_AuthenticationFlow

// @f4 0x1426bee10
struct OwnedPointer {
    void* data;
    void (*release)(void* data);
};

// Hands the data to its release function, if there is one, and forgets it.
void bnet_UniquePtr_dtor_LegalDocument_AuthenticationFlow(OwnedPointer* pointer)
{
    if (pointer->release)
        pointer->release(pointer->data);
    pointer->data = nullptr;
}

// @f4 0x1426bee50
namespace ns_bnet_UniquePtr_dtor_CdpAuthenticationResult_AuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_CdpAuthenticationResult_AuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_CdpAuthenticationResult_AuthenticationFlow

// @f4 0x1426bee90
namespace ns_bnet_UniquePtr_dtor_lambda_bfa368bf {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_lambda_bfa368bf(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_lambda_bfa368bf

// @f4 0x1426beed0
namespace ns_bnet_UniquePtr_bnet_CdpAuthenticationResult_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_CdpAuthenticationResult_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_CdpAuthenticationResult_dtor

// @f4 0x1426bef10
namespace ns_bnet_UniquePtr_bnet_ListRequiredLegalDocumentsRequest_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_ListRequiredLegalDocumentsRequest_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_ListRequiredLegalDocumentsRequest_dtor

// @f4 0x1426bf230
namespace ns_bnet_UniquePtr_bnet_CdpAuthenticationResult_operator_assign {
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
}   // namespace ns_bnet_UniquePtr_bnet_CdpAuthenticationResult_operator_assign

// @f4 0x1426c1760
namespace ns_bnet_UniquePtr_reset_FixedString_40 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_FixedString_40(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_FixedString_40

// @f4 0x1426c17a0
namespace ns_bnet_UniquePtr_reset_CdpAuthenticationResult_HttpResponseInfo {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_CdpAuthenticationResult_HttpResponseInfo(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_CdpAuthenticationResult_HttpResponseInfo

// @f4 0x1426c17e0
namespace ns_bnet_UniquePtr_reset_40_AuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_40_AuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_40_AuthenticationFlow

// @f4 0x1426c1820
namespace ns_bnet_UniquePtr_reset_LegalDocument_AuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_LegalDocument_AuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_LegalDocument_AuthenticationFlow

// @f4 0x1426c1860
namespace ns_bnet_UniquePtr_reset_CdpAuthenticationResult_AuthenticationFlow {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_CdpAuthenticationResult_AuthenticationFlow(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_CdpAuthenticationResult_AuthenticationFlow

// @f4 0x1426c18a0
namespace ns_bnet_UniquePtr_reset_lambda_bfa368bf {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_lambda_bfa368bf(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_lambda_bfa368bf

// @f4 0x1426c18e0
namespace ns_bnet_UniquePtr_bnet_CdpAuthenticationResult_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_CdpAuthenticationResult_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_CdpAuthenticationResult_reset

// @f4 0x1426c1920
namespace ns_bnet_UniquePtr_bnet_ListRequiredLegalDocumentsRequest_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_ListRequiredLegalDocumentsRequest_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_ListRequiredLegalDocumentsRequest_reset

// @f4 0x1426c19f0
namespace ns_bnet_UniquePtr_StaticCast_BeamUserData_BaseCallback {
// src: PDB 1.10.155
namespace bnet {
class BaseCallback {};
class BeamUserData;
class HttpResponseInfo;
template <class Data, class Info>
class Callback : public BaseCallback {};

template <class T>
class UniquePtr {
public:
    T* ptr;
    void (*deleter)(T*);

    UniquePtr(T* value, void (*destroy)(T*)) : ptr(value), deleter(destroy) {}

    UniquePtr(UniquePtr&& other) : ptr(other.ptr), deleter(other.deleter) {
        other.ptr = nullptr;
    }

    ~UniquePtr();

protected:
    template <class Base, class Derived>
    static UniquePtr<Base> StaticCast(UniquePtr<Derived>&& src, void (*destroy)(Base*));
};

typedef Callback<UniquePtr<BeamUserData>, HttpResponseInfo> BeamCallback;
template <>
UniquePtr<BeamCallback>::~UniquePtr() {
    if (ptr)
        deleter(ptr);
}

// src: PDB 1.10.155
template <>
template <>
UniquePtr<BaseCallback> UniquePtr<BeamCallback>::StaticCast<BaseCallback, BeamCallback>(
    UniquePtr<BeamCallback>&& src, void (*destroy)(BaseCallback*)) {
    UniquePtr<BeamCallback> owner(static_cast<UniquePtr<BeamCallback>&&>(src));
    BaseCallback* callback = owner.ptr;
    owner.ptr = nullptr;
    return UniquePtr<BaseCallback>(callback, destroy);
}
}
}   // namespace ns_bnet_UniquePtr_StaticCast_BeamUserData_BaseCallback

// @f4 0x1426c2520
namespace ns_bnet_UniquePtr_get_BeamUserData {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get_BeamUserData(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_UniquePtr_get_BeamUserData

// @f4 0x1426c2ef0
namespace ns_bnet_UniquePtr_StaticCast_BeamAuthResult_BaseCallback {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_BeamAuthResult_BaseCallback(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_BeamAuthResult_BaseCallback

// @f4 0x1426c3400
namespace ns_bnet_UniquePtr_get_BeamAuthResult {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get_BeamAuthResult(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_UniquePtr_get_BeamAuthResult

// @f4 0x1426c3d80
namespace ns_bnet_UniquePtr_StaticCast_UpgradeTokenResult_BaseCallback {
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
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_UpgradeTokenResult_BaseCallback(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(tmp.Release(), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_UpgradeTokenResult_BaseCallback

// @f4 0x1426c4a50
namespace ns_bnet_UniquePtr_get_UpgradeTokenResult {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get_UpgradeTokenResult(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_UniquePtr_get_UpgradeTokenResult
