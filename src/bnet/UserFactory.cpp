// Functions of bnet/UserFactory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <memory>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1426dd310
struct BNetOwnedObject {};

// bnet::UniquePtr<bnet::User>, named after its destructor.
class bnet_UniquePtr_bnet_User_dtor
{
public:
    ~bnet_UniquePtr_bnet_User_dtor();
    BNetOwnedObject* get() const { return m_ptr; }

    BNetOwnedObject* m_ptr;
    void (*m_deleter)(BNetOwnedObject*);
};
typedef bnet_UniquePtr_bnet_User_dtor BNetUniquePtr;

BNetUniquePtr bnet_impl_UniquePtrFactory_Create_bnet_User(BNetOwnedObject* a_object);

extern void* (*bnet_impl_Memory_s_allocator)(size_t);

// bnet::User, named after its constructor's address
struct bnet_User_ctor : public BNetOwnedObject
{
    bnet_User_ctor();

    char data[0x10];
};

struct UserHandle;

std::shared_ptr<UserHandle> std_allocate_shared_bnet_InternalUser_bnet_impl_StdAllocator_void(void*& a_memory);
void std_shared_ptr_bnet_InternalUser_operator_assign(BNetOwnedObject* a_user, const std::shared_ptr<UserHandle>& a_handle) throw();  // Q14: no unwind state around this call

struct UserRegistry;
extern UserRegistry* bnet_g_bnet;
void bnet_InternalBNet_AddUser(UserRegistry* a_registry, BNetOwnedObject* a_user);

namespace bnet
{
    struct UserFactory
    {
        static BNetUniquePtr Create();
    };
}

// src: PDB 1.10.155 0x1426dd310
BNetUniquePtr bnet::UserFactory::Create()
{
    void* memory = bnet_impl_Memory_s_allocator(sizeof(bnet_User_ctor));  // Q14: raw block kept as its own local
    bnet_User_ctor* object = new (memory) bnet_User_ctor;
    BNetUniquePtr user = bnet_impl_UniquePtrFactory_Create_bnet_User(object);
    std_shared_ptr_bnet_InternalUser_operator_assign(user.get(), std_allocate_shared_bnet_InternalUser_bnet_impl_StdAllocator_void(memory));
    bnet_InternalBNet_AddUser(bnet_g_bnet, user.get());
    return user;
}
