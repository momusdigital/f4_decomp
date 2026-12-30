// Functions of bnet/UgcCreationResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>
#include <cstdarg>
#include <new>
#include <stdint.h>
#include <memory>
#include <vector>

// @f4 0x14262b450
// An entry built from an id, a moved name, and a moved value that is held in an optional slot.
// src: reasoned names (Entry, Optional); the value's move constructor is bnet_Ugc_CreationClubAuthorData_ctor (unnamed).
namespace bnet { namespace _impl { template <class T> class StdAllocator { };
namespace _detail { template <class C, int N, int A, int B, class Alloc> class FixedString {
public: FixedString(FixedString&& other); ~FixedString(); __int64 data[0x30 / 8]; }; } } }
typedef bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char> > Name;
struct Value_bnet_Ugc_CreationClubAuthorData_ctor { __int64 data[0x128 / 8]; Value_bnet_Ugc_CreationClubAuthorData_ctor(Value_bnet_Ugc_CreationClubAuthorData_ctor&& other); ~Value_bnet_Ugc_CreationClubAuthorData_ctor(); };
template <class T> inline T&& LocalMove(T& v) { return static_cast<T&&>(v); }
inline void construct(Value_bnet_Ugc_CreationClubAuthorData_ctor* where, Value_bnet_Ugc_CreationClubAuthorData_ctor&& value) { ::new (where) Value_bnet_Ugc_CreationClubAuthorData_ctor(LocalMove(value)); }
struct Optional {
  union { __int64 storage[0x128 / 8]; };
  bool set;
  Optional(Value_bnet_Ugc_CreationClubAuthorData_ctor&& value) : set(true) { construct((Value_bnet_Ugc_CreationClubAuthorData_ctor*)storage, LocalMove(value)); }
  ~Optional() { if (set) ((Value_bnet_Ugc_CreationClubAuthorData_ctor*)storage)->~Value_bnet_Ugc_CreationClubAuthorData_ctor(); }
};
struct Entry {
  int id;
  Name name;
  Optional value;
  Entry(int id, Name&& name, Value_bnet_Ugc_CreationClubAuthorData_ctor&& value);
};
Entry::Entry(int id, Name&& name, Value_bnet_Ugc_CreationClubAuthorData_ctor&& value)
  : id(id), name(LocalMove(name)), value(LocalMove(value))
{
}

// @f4 0x14262ca40
extern void(*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Worker_14262ca40;
void bnet_Ugc_CreationClubAuthorData_dtor(Worker_14262ca40*);

struct Block_14262ca40 {
    void Release() {
        if (data) {
            bnet_impl_detail_ToValue_ctor_helper(data);
            data = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* data;
    void* end;
    void* capacity;
};

struct Worker_14262ca40 {
    void Stop() {
        if (active) {
            bnet_Ugc_CreationClubAuthorData_dtor(this);
            active = false;
        }
    }

    char body[0x128];
    bool active;
};

struct Owner_14262ca40 {
    char pad0[8];
    Block_14262ca40 block;
    char pad20[0x18];
    Worker_14262ca40 worker;
};

void bnet_UgcCreationResult_dtor(Owner_14262ca40* apOwner) {
    apOwner->worker.Stop();
    apOwner->block.Release();
}
