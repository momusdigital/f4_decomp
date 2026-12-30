#include "BSSpinLock.h"

struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct BSFixedStringCS {
    ~BSFixedStringCS();
    const char* data;
};

struct SmallArr {
    ~SmallArr() { LocalClear(); }
    void LocalClear();
    uint8_t unk00[0x90];
};

// The value kept by the event source: its copy constructor is the shared CopyObject one (0x140a8c870's family).
struct CopyObject {
    CopyObject(const CopyObject& a_other);
    SmallArr items;          // +0x00
    BSFixedStringCS first;              // +0x90
    BSFixedString second;               // +0x98
    BSFixedStringCS third;              // +0xa0
    uint8_t unka8[0x10];
};

inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

struct Optional {
    Optional(const Optional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&value) CopyObject(*reinterpret_cast<const CopyObject*>(&a_other.value));
            hasValue = true;
        }
    }
    ~Optional()
    {
        if (hasValue) {
            reinterpret_cast<CopyObject*>(&value)->~CopyObject();
        }
    }

    __declspec(align(8)) uint8_t value[sizeof(CopyObject)];   // +0x00
    bool hasValue;                                            // +0xb8
};

struct LocalValue {
    Optional optional;        // +0x00
    bool extra;                         // +0xc0
};

struct LocalSource {
    LocalValue GetValue()
    {
        BSAutoLock<BSSpinLock> guard(lock);
        return current;
    }

    uint64_t unk00;
    LocalValue current;            // +0x08
    BSSpinLock lock;                    // +0xd0
};

struct Owner {
    uint8_t unk000[0x2c0];
    LocalSource source;            // +0x2c0
};

struct Lambda {
    Owner* owner;

    // <lambda>::operator() in the 2019 build's symbols: copies the source's current value out under its lock and says
    // whether it had one.
    bool HUDRolloverModel_lambda_a7aca241_operator_call() const;
};

bool Lambda::HUDRolloverModel_lambda_a7aca241_operator_call() const
{
    return owner->source.GetValue().optional.hasValue;
}
