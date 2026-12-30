// Functions of bnet/SDKInternalErrorCB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <algorithm>
#include <vector>
#include <xutility>
#include "shared/CallbackSlot.h"

// @f4 0x1425af5e0

struct CallbackOwnedPointer {
    CallbackOwnedPointer() : pointer(0), release(0) {}
    ~CallbackOwnedPointer()
    {
        if (release)
            release(pointer);
    }

    // takes the other pointer and lets go of the old one through it
    void Take(CallbackOwnedPointer&& r)
    {
        void (*f)(void*) = release;
        release = r.release;
        r.release = f;
        void* p = pointer;
        pointer = r.pointer;
        r.pointer = p;
        if (r.release)
            r.release(r.pointer);
        r.pointer = 0;
    }

    void* pointer;
    void (*release)(void*);
};

struct Owner {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual CallbackOwnedPointer take() = 0;
};

struct Holder {
    __forceinline Holder(Owner* src)
    {
        if (src) {
            owned.Take(src->take());
            static_cast<int64_t*>(owned.pointer)[1] = -2;
        }
    }

    CallbackOwnedPointer owned;
};

Holder* bnet_SDKInternalErrorCB_ctor(Holder* dst, Owner* src)
{
    dst->Holder::Holder(src);
    return dst;
}


// @f4 0x1425afc10
void bnet_SDKInternalErrorCB_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425f3820
// A pending value: a handle, a length and an inline byte buffer.
struct PendingResult {
    void* handle;
    uint64_t field_08;
    uint64_t length;
    uint8_t buffer;
};

struct ResultText {
    uint64_t field_00;
    uint64_t length;
    uint8_t terminator;
};

struct ResultTarget {
    virtual ~ResultTarget();
    virtual void Release();

    uint64_t field_08;
    uint8_t ready;
    void* handle;
    ResultText text;
    uint8_t field_38[0xF8];
    void* sourceHandle;
};

struct ResultOwner {
    ResultTarget* target;
};

void bnet_impl_detail_FixedString_Append_char_256_0_uint64(ResultText* text, uint8_t* buffer, uint64_t length);

void bnet_SDKInternalErrorCB_Call(ResultOwner* owner, PendingResult* result)
{
    if (owner->target) {
        owner->target->sourceHandle = result->handle;
        ResultTarget* target = owner->target;
        target->ready = 1;
        target->handle = result->handle;
        ResultText* text = &target->text;
        text->length = 0;
        text->terminator = 0;
        bnet_impl_detail_FixedString_Append_char_256_0_uint64(text, &result->buffer, result->length);
        result->length = 0;
        result->buffer = 0;
        owner->target->Release();
    }
}
