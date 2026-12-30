#include "f4_common.h"
#include <utility>

namespace bnet { namespace _impl { template<class T> class StdAllocator; } }
namespace std {
    template<class T, class Allocator> class vector {
    public:
        vector& operator=(vector&&);
        T* first;
        T* last;
        T* limit;
    };
}
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct FixedText40;
void bnet_impl_detail_FixedString_Append_40_uint64(FixedText40*, const char*, size_t);

struct FixedText40 {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t length;
    char local[40];
    ~FixedText40() {
        if (heap.first) bnet_impl_detail_ToValue_ctor_helper(heap.first);
    }
    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    void operator=(FixedText40&& src) {
        Clear();
        if ((src.heap.limit - src.heap.first) != 0) {
            heap = std::move(src.heap);
            length = src.length;
        } else {
            bnet_impl_detail_FixedString_Append_40_uint64(this, src.local, src.length);
        }
        src.Clear();
    }
};
FixedText40 bnet_Utilities_GenerateUUID();

struct InlineText {
    unsigned char prefix[8];
    size_t length;
    char local[1];
    void bnet_impl_detail_FixedString_Append_char_257_0(const char* text);
    void Assign(const char* text) {
        length = 0;
        local[0] = 0;
        bnet_impl_detail_FixedString_Append_char_257_0(text);
    }
};

struct TextState {
    unsigned char prefix[0x1a6e0];
    InlineText text;
    unsigned char remaining[0x2090 - sizeof(InlineText)];
    FixedText40 generatedGuid;
};

void bnet_InternalBNet_SetNewGameSession(TextState* state, const char* text) {
    state->generatedGuid = bnet_Utilities_GenerateUUID();
    state->text.Assign(text);
}
