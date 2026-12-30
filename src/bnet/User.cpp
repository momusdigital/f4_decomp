// Functions of bnet/User in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "shared/TwoPointers.h"

// @f4 0x1425df270
TwoPointers* bnet_User_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}

// @f4 0x1425df630
struct RefCountBase
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long uses;
    volatile long weaks;
};

struct SharedPtr
{
    RefCountBase* m_rep;
    ~SharedPtr()
    {
        RefCountBase* rep = m_rep;
        if (rep)
        {
            if (_InterlockedDecrement(&rep->uses) == 0)
            {
                rep->Destroy();
                if (_InterlockedDecrement(&rep->weaks) == 0)
                    rep->DeleteThis();
            }
        }
    }
};

class Object_bnet_User_dtor;
void bnet_User_Logout(Object_bnet_User_dtor* self);

class ObjectState
{
public:
    ~ObjectState() {}

    void* m_field0;
    SharedPtr m_ptr;
};

class Object_bnet_User_dtor : public ObjectState
{
public:
    ~Object_bnet_User_dtor();
};

Object_bnet_User_dtor::~Object_bnet_User_dtor()
{
    bnet_User_Logout(this);
}

// @f4 0x1425df890
namespace ns_bnet_User_GetAccessToken {
struct Target
{
    uint8_t unk00[0x100];
    uint8_t member; // 0x100
};

struct Object
{
    uint8_t* bnet_User_GetAccessToken() const;

    Target* target; // 0x00
};

// The address of the target's member at 0x100.
uint8_t* Object::bnet_User_GetAccessToken() const
{
    return &target->member;
}
}   // namespace ns_bnet_User_GetAccessToken

// @f4 0x1425df8b0
namespace ns_bnet_User_GetCdpAccessToken {
struct Target
{
    uint8_t unk00[0xEA8];
    uint8_t member; // 0xEA8
};

struct Object
{
    uint8_t* bnet_User_GetCdpAccessToken() const;

    Target* target; // 0x00
};

// The address of the target's member at 0xEA8.
uint8_t* Object::bnet_User_GetCdpAccessToken() const
{
    return &target->member;
}
}   // namespace ns_bnet_User_GetCdpAccessToken

// @f4 0x1425df8e0
struct Node
{
    void* unk00;
    void* unk08;
    void* current;
    void* unk18;
    void* last;
    void* unk28;
    void* fallback;
};

struct Holder
{
    Node* view;
};

// bnet_User_GetId: 22 bytes. No name is bound to this address in the symbol map.
void* bnet_User_GetId(Holder* self){Node* view=self->view; void* cur=view->current; if((char*)view->last-(char*)cur) return cur; return &view->fallback;}

// @f4 0x1425df900
namespace ns_bnet_User_GetLoginToken {
namespace StringAccess
{
    struct StringStorage
    {
        const char* begin;
        const char* end;
        const char* limit;
        void* allocator;
        char inlineText;
    };

    class StringOwner;
    struct StringOwnerHandle
    {
        const StringOwner* owner;
    };

    const size_t TextStorageOffset = 0x15e0;
}

// src: reasoned from selection between the backing range and inline text
const char* bnet_User_GetLoginToken(const StringAccess::StringOwnerHandle& handle)
{
    using namespace StringAccess;
    const uint8_t* owner = reinterpret_cast<const uint8_t*>(handle.owner);
    const StringStorage& text = *reinterpret_cast<const StringStorage*>(owner + TextStorageOffset);
    const ptrdiff_t capacity = text.limit - text.begin;
    if (capacity != 0)
        return text.begin;
    return &text.inlineText;
}
}   // namespace ns_bnet_User_GetLoginToken

// @f4 0x1425df930
// rewrite: subeq (insights hand-0x140cc8440)

// src: PC_PDB_2019 0x1425df930 (declaration types; members are read and written at byte offsets)

uint64_t bnet_User_GetMasterAccountId(uint8_t* a0)
{
    if (*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0) + 0x68) - *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0) + 0x58) != 0) {
        return *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0) + 0x58);
    } else {
        return (*(uint64_t*)(a0) + (uint64_t)0x78);
    }
}

// @f4 0x1425df970
namespace ns_bnet_User_GetSessionExternalAccountInfo {
struct Target
{
    uint8_t unk00[0xD78];
    uint8_t member; // 0xD78
};

struct Object
{
    uint8_t* bnet_User_GetSessionExternalAccountInfo() const;

    Target* target; // 0x00
};

// The address of the target's member at 0xD78.
uint8_t* Object::bnet_User_GetSessionExternalAccountInfo() const
{
    return &target->member;
}
}   // namespace ns_bnet_User_GetSessionExternalAccountInfo

// @f4 0x1425df9b0
namespace ns_bnet_User_GetSessionId {
namespace StringAccess
{
    struct StringStorage
    {
        const char* begin;
        const char* end;
        const char* limit;
        void* allocator;
        char inlineText;
    };

    class StringOwner;
    struct StringOwnerHandle
    {
        const StringOwner* owner;
    };

    const size_t TextStorageOffset = 0x578;
}

// src: reasoned from selection between the backing range and inline text
const char* bnet_User_GetSessionId(const StringAccess::StringOwnerHandle& handle)
{
    using namespace StringAccess;
    const uint8_t* owner = reinterpret_cast<const uint8_t*>(handle.owner);
    const StringStorage& text = *reinterpret_cast<const StringStorage*>(owner + TextStorageOffset);
    const ptrdiff_t capacity = text.limit - text.begin;
    if (capacity != 0)
        return text.begin;
    return &text.inlineText;
}
}   // namespace ns_bnet_User_GetSessionId

// @f4 0x1425dfa00
namespace ns_bnet_User_GetSessionToken {
struct Target
{
    uint8_t unk00[0x578];
    uint8_t member; // 0x578
};

struct Object
{
    uint8_t* bnet_User_GetSessionToken() const;

    Target* target; // 0x00
};

// The address of the target's member at 0x578.
uint8_t* Object::bnet_User_GetSessionToken() const
{
    return &target->member;
}
}   // namespace ns_bnet_User_GetSessionToken

// @f4 0x1425dfa30
namespace ns_bnet_User_GetUsername {
namespace StringAccess
{
    struct StringStorage
    {
        const char* begin;
        const char* end;
        const char* limit;
        void* allocator;
        char inlineText;
    };

    class StringOwner;
    struct StringOwnerHandle
    {
        const StringOwner* owner;
    };

    const size_t TextStorageOffset = 0xa0;
}

// src: reasoned from selection between the backing range and inline text
const char* bnet_User_GetUsername(const StringAccess::StringOwnerHandle& handle)
{
    using namespace StringAccess;
    const uint8_t* owner = reinterpret_cast<const uint8_t*>(handle.owner);
    const StringStorage& text = *reinterpret_cast<const StringStorage*>(owner + TextStorageOffset);
    const ptrdiff_t capacity = text.limit - text.begin;
    if (capacity != 0)
        return text.begin;
    return &text.inlineText;
}
}   // namespace ns_bnet_User_GetUsername

// @f4 0x1425dfa60
namespace ns_bnet_User_HasLinkedGameAccount {
// An object with a pointer at +0x70.
struct Target
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* m_pointer;  // 70
};

// An object holding a pointer to such an object at +0.
struct TargetRef
{
	Target* m_target;  // 00

	bool bnet_User_HasLinkedGameAccount() const;
};

// True when the target's pointer at +0x70 is set.
bool TargetRef::bnet_User_HasLinkedGameAccount() const
{
	return m_target->m_pointer != 0;
}
}   // namespace ns_bnet_User_HasLinkedGameAccount

// @f4 0x1425dfa80
struct bnet_User_HasSessionAuthentication_Data
{
    uint8_t  unk000[0x590];
    uint64_t length; // 0x590
};

// Reasoned: whether the referenced data has a nonzero length.
struct bnet_User_HasSessionAuthentication_Ref
{
    bnet_User_HasSessionAuthentication_Data* data;
    bool bnet_User_HasSessionAuthentication() const;
};

bool bnet_User_HasSessionAuthentication_Ref::bnet_User_HasSessionAuthentication() const
{
    return data->length > 0;
}

// @f4 0x1425dfd60
namespace ns_bnet_User_Logout_Callback {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void bnet_InternalUser_Logout_Callback(unsigned __int64, unsigned __int64, Object*, unsigned __int64, unsigned int);

unsigned __int64 bnet_User_Logout_Callback(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	bnet_InternalUser_Logout_Callback(apThis->u0, auiArg1, apThis, auiArg2, 0);
	return auiArg1;
}
}   // namespace ns_bnet_User_Logout_Callback
