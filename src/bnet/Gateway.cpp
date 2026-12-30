// Functions of bnet/Gateway in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x1425ad110
namespace ns_bnet_Gateway_ctor_char {
extern "C" int bnet_impl_StringUtil_Compare_char(void* a, void* b);
extern "C" void* bnet_NAMES;

extern "C" uint8_t* bnet_Gateway_ctor_char(uint8_t* self, void* arg)
{
    uint8_t idx = 0;
    void** table = &bnet_NAMES;
    while (idx < 8) {
        if (bnet_impl_StringUtil_Compare_char(table[idx], arg) != 0) {
            *self = idx;
            return self;
        }
        ++idx;
    }
    *self = 8;
    return self;
}
}   // namespace ns_bnet_Gateway_ctor_char

// @f4 0x1425ad180
// Stand-in for a byte-valued flag object; include/ does not define it yet.
struct OwnedFlagBlock {
    uint8_t value;
};

OwnedFlagBlock* bnet_Gateway_ctor_Environment(OwnedFlagBlock* self, uint8_t value)
{
    self->value = value;
    return self;
}

// @f4 0x1425ad190
extern uint64_t bnet_NAMES[];

uint64_t bnet_Gateway_GetName(uint8_t value)
{
    uint8_t fallback = 8;
    uint8_t* selected = value > 8 ? &fallback : &value;
    return bnet_NAMES[*selected];
}

// @f4 0x1425ad1c0
namespace ns_bnet_Gateway_Name {
extern const char* bnet_NAMES[];

// src: PDB 1.10.155 0x1425ad1c0
namespace bnet {
class Gateway {
public:
    const char* Name() const;
private:
    unsigned char status;
};
}

const char* bnet::Gateway::Name() const {
    unsigned char value = status;
    unsigned char fallback = 8;
    const unsigned char* chosen = (value > 8) ? &fallback : &value;
    return bnet_NAMES[*chosen];
}
}   // namespace ns_bnet_Gateway_Name

// @f4 0x1425ad250
extern uint64_t bnet_NOTIFICATION_URLs[];

uint64_t bnet_Gateway_NotificationUrl(uint8_t* value)
{
    uint8_t fallback = 8;
    uint8_t* selected = *value <= 8 ? value : &fallback;
    return bnet_NOTIFICATION_URLs[*selected];
}

// @f4 0x1425ad270
extern uint64_t bnet_URLs[];

uint64_t bnet_Gateway_Url(uint8_t* value)
{
    uint8_t fallback = 8;
    uint8_t* selected = *value <= 8 ? value : &fallback;
    return bnet_URLs[*selected];
}
