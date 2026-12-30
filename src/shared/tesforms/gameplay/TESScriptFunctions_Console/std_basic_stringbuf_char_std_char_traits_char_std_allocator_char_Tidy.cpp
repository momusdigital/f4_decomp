#include "f4_common.h"
#include "MemoryManager.h"

namespace std {
    template<class T> struct char_traits;
    template<class C, class Traits> struct __declspec(dllimport) basic_streambuf;
}

typedef std::basic_streambuf<char, std::char_traits<char> > StreamBuffer;

void std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_Tidy(StreamBuffer* stream);

namespace std {
    template<class T> struct char_traits {};

    template<class C, class Traits> struct __declspec(dllimport) basic_streambuf {
        friend void ::std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_Tidy(::StreamBuffer* stream);
    protected:
        C* pptr() const;
        C* epptr() const;
        C* egptr() const;
        C* eback() const;
        void setg(C* first, C* next, C* last);
        void setp(C* first, C* last);
    public:
        uint8_t unk00[0x68];
        uint64_t buffer;
        uint32_t flags;
    };
}

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

void std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_Tidy(StreamBuffer* stream)
{
    if (stream->flags & 1)
    {
        char* put = stream->pptr();
        char* edge = put ? stream->epptr() : stream->egptr();
        char* old = stream->eback();
        char* block = stream->eback();

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(block, false);
    }

    stream->setg(0, 0, 0);
    stream->setp(0, 0);
    stream->flags &= ~1u;
    stream->buffer = 0;
}
