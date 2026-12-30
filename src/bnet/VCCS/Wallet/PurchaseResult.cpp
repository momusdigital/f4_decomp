// Functions of bnet/VCCS/Wallet/PurchaseResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <memory>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x142686250
// src: reasoned name -- releases two owned resources of a compound holder:
// a three-pointer array block freed through the registered cleanup callback,
// and a callback/context pair invoked directly.
typedef void (*CleanupFn)(void*);
extern CleanupFn bnet_impl_detail_ToValue_ctor_helper_address;

class CompoundHolder {
public:
    void* object;          // 0x00
    CleanupFn callback;    // 0x08
    void* arrayObject;     // 0x10
    void* arrayEnd;        // 0x18
    void* arrayCapacity;   // 0x20

    void bnet_VCCS_Wallet_PurchaseResult_dtor();
};

void CompoundHolder::bnet_VCCS_Wallet_PurchaseResult_dtor()
{
    if (this->arrayObject) {
        bnet_impl_detail_ToValue_ctor_helper_address(this->arrayObject);
        this->arrayObject = nullptr;
        this->arrayEnd = nullptr;
        this->arrayCapacity = nullptr;
    }
    if (this->callback) {
        this->callback(this->object);
    }
    this->object = nullptr;
}
