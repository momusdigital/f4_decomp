// Functions of bnet/SessionAuthResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <type_traits>
#include <utility>

// @f4 0x1426d9d30
struct Block;
struct Record;
struct LocalFixedString;
void bnet_Session_Token_dtor(Block*);
void bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_dtor(LocalFixedString*);
void bnet_Session_Token_ctor(Block*, const Block*);
void bnet_SessionExternalAccountInfo_ctor(Record*, const Record*);
void bnet_SessionExternalAccountInfo_dtor(Record*);

struct Block {
    unsigned __int64 storage[0x100];
    Block(const Block& other) { bnet_Session_Token_ctor(this, &other); }
    ~Block() { bnet_Session_Token_dtor(this); }
};
struct Record {
    unsigned __int64 storage[0x26];
    Record(const Record& other) { bnet_SessionExternalAccountInfo_ctor(this, &other); }
    ~Record() { bnet_SessionExternalAccountInfo_dtor(this); }
};

struct OptionalUInt {
    unsigned int value;
    bool present;
    OptionalUInt(const OptionalUInt& other) : present(other.present) {
        if (other.present) value = other.value;
    }
    ~OptionalUInt() { if (present) present = false; }
};

struct LocalFixedString {
    unsigned __int64 storage[9];
    LocalFixedString(LocalFixedString&&);
    ~LocalFixedString() { bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_dtor(this); }
};
namespace bnet { namespace _impl {
    template<class T> class StdAllocator;
    namespace _detail {
        template<class T, int N, int A, int B, class Alloc>
        class FixedString {
        public:
            FixedString(FixedString&&);
            ~FixedString();
        private:
            T* begin;
            T* end;
            T* capacityEnd;
            size_t length;
            T inlineData[N];
        };
    }
}}
typedef bnet::_impl::_detail::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char> > LastString;

struct CompositeRecord {
    CompositeRecord(const Block& src, OptionalUInt opt, Record rec,
        LocalFixedString&& a, LocalFixedString&& b, LastString&& c);
    Block block;
    Record record;
    OptionalUInt option;
    LocalFixedString first, second;
    LastString last;
};

CompositeRecord::CompositeRecord(const Block& src, OptionalUInt opt, Record rec,
    LocalFixedString&& a, LocalFixedString&& b, LastString&& c)
    : block(src), record(rec), option(opt), first(std::move(a)),
      second(std::move(b)), last(std::move(c))
{}
