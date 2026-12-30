#include "f4_common.h"
#include <new>
#include <type_traits>
#include <utility>

// bnet's authentication flows. The stand-ins below carry the parts of the layout this
// constructor writes: the two vftable slots of the Sequence base, the Observable
// subobject, the owning pointer pair and the callback object it keeps.
namespace bnet
{
class Session;
struct Credentials;
class User;
class BaseCallback;
class Callback;
class AuthenticationFlow;

namespace ta
{
    struct NonThreadSafe;
}

struct ErrorPropagation;

// vftables the constructor stores: the Sequence base (Job at +0, IJobCollection at +0x18)
// and the flow itself (Job, IJobCollection, and the Observable subobject at +0x120).
extern const void* const bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable_Job[];
extern const void* const bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable_IJobCollection[];
extern const void* const bnet_AuthenticationFlow_vftable_Job[];
extern const void* const bnet_AuthenticationFlow_vftable_IJobCollection[];
extern const void* const bnet_AuthenticationFlow_vftable[];

enum BNetError;

// The library's allocator: a pair of function pointers.
class Allocator
{
public:
    void* (*allocate)(unsigned int);
    void (*deallocate)(void*);
};

namespace _impl
{
class AsyncOperation;
class SharedMutex;

template <class Operation, class Result>
class Observable
{
public:
    Observable();
    ~Observable();

    const void* vtable;                // the vftable slot
    unsigned long long id;             // AsyncOperation's id, taken from the library's counter
    void* unk10;
    SharedMutex* mutex;
    void* unk20;                       // left alone by the constructor
};

// The library's heap: one allocator for every allocation.
class Memory
{
private:
    static Allocator s_allocator;

    friend class ::bnet::AuthenticationFlow;
};
}

// An owning pointer: the object and the function that destroys it.
template <class T>
class UniquePtr
{
public:
    UniquePtr() : m_ptr(nullptr), m_deleter(nullptr) {}
    UniquePtr(T* aPtr, void (*aDeleter)(T*)) : m_ptr(aPtr), m_deleter(aDeleter) {}

    ~UniquePtr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = nullptr;
    }

    void Reset()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = nullptr;
    }

    void Swap(UniquePtr& aOther)
    {
        std::swap(m_deleter, aOther.m_deleter);
        std::swap(m_ptr, aOther.m_ptr);
    }

    UniquePtr& operator=(UniquePtr&& aOther)
    {
        Swap(aOther);
        aOther.Reset();
        return *this;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

// What an authentication flow hands to its callback: the user it signed in and a second
// owning member this constructor leaves empty (a session, by the class's role).
struct SessionAuthResult
{
    UniquePtr<User> m_user;
    UniquePtr<Session> m_session;
};

void bnet_impl_Memory_Deleter_bnet_AccountResult(SessionAuthResult* result);

// The result wrapped in an owning pointer, destroyed through bnet_impl_Memory_Deleter_bnet_AccountResult.
UniquePtr<SessionAuthResult> bnet_impl_UniquePtrFactory_Create_bnet_AccountResult(SessionAuthResult* result)
{
    return UniquePtr<SessionAuthResult>(result, &bnet_impl_Memory_Deleter_bnet_AccountResult);
}

// The callback object the flow reports through. Slots of the game's table that are
// known: 0 the deleting destructor, 2 Clone(), 4 BaseClone() (the copy comes back as a
// BaseCallback owning pointer).
class BaseCallback
{
public:
    virtual ~BaseCallback();
    virtual void Call() = 0;
    virtual UniquePtr<Callback> Clone() const;
    virtual const void* GetState() const;
    virtual UniquePtr<BaseCallback> BaseClone() const = 0;
};

// The callback of an authentication flow: the operation it belongs to, whether a
// result was handed in, and that result.
class Callback : public BaseCallback
{
public:
    unsigned long long operationId;
    bool hasResult;
    UniquePtr<SessionAuthResult> result;
};

// Base of the flows: a Job and an IJobCollection.
template <class ThreadPolicy, class ErrorPolicy>
class Sequence
{
public:
    Sequence()
    {
        bnet_Composite_bnet_ta_NonThreadSafe_ctor(this);
        vtableJob = bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable_Job;
        vtableIJobCollection = bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable_IJobCollection;
    }

    ~Sequence();

    // Constructs what lies below the two vftable slots.
    friend void bnet_Composite_bnet_ta_NonThreadSafe_ctor(Sequence* self);

    const void* vtableJob;               // +0x00
    void* unk08;
    void* unk10;
    const void* vtableIJobCollection;    // +0x18
    std::aligned_storage<0x100, 8>::type collectionState;   // +0x20
};

UniquePtr<User> bnet_UserFactory_Create();          // UserFactory::Create
float ProgressPerTask(Session* session, Credentials* credentials);

class AuthenticationFlow : public Sequence<ta::NonThreadSafe, ErrorPropagation>
{
    typedef _impl::Observable<_impl::AsyncOperation, BNetError> Observable;

    // Q14: the flow's three vftable slots are written once the Observable subobject is
    // constructed and before the callback is cloned, where the game writes them.
    const Callback& InstallVTables(const Callback& callback)
    {
        vtableJob = bnet_AuthenticationFlow_vftable_Job;
        vtableIJobCollection = bnet_AuthenticationFlow_vftable_IJobCollection;
        completion.vtable = bnet_AuthenticationFlow_vftable;
        return callback;
    }

public:
    AuthenticationFlow(Session* session, Credentials* credentials, unsigned int options,
                       void* jobContext, void* const& context, const Callback& callback);

private:
    Observable completion;                  // +0x120
    UniquePtr<BaseCallback> onComplete;     // +0x148: the callback, cloned
    Credentials* credentials;               // +0x158
    void* context;                          // +0x160
    unsigned int unk168;                    // not written by the constructor
    unsigned int options;                   // +0x16c
    bool unk170;
    unsigned int unk174;
    float timeout;                          // +0x178
};

// src: RTTI bnet::AuthenticationFlow: its three vftables (0x143070058, 0x1430700a8, 0x1430700b8)
AuthenticationFlow::AuthenticationFlow(Session* session, Credentials* credentials, unsigned int options,
                                       void* jobContext, void* const& context, const Callback& callback)
    : onComplete(InstallVTables(callback).BaseClone()),
      credentials(credentials),
      context(context),
      options(options),
      unk170(false),
      unk174(0),
      timeout(ProgressPerTask(session, credentials))
{
    // Q14: the id is read through a temporary; assigned straight from the subobject the
    // two loads change places.
    unsigned long long id = completion.id;
    static_cast<Callback*>(onComplete.m_ptr)->operationId = id;

    void* storage = _impl::Memory::s_allocator.allocate(sizeof(SessionAuthResult));
    SessionAuthResult* result = storage ? new (storage) SessionAuthResult() : nullptr;
    UniquePtr<SessionAuthResult> authResult = bnet_impl_UniquePtrFactory_Create_bnet_AccountResult(result);
    authResult.m_ptr->m_user = bnet_UserFactory_Create();

    Callback* handler = static_cast<Callback*>(onComplete.m_ptr);
    handler->hasResult = true;
    handler->result = std::move(authResult);
}
}
