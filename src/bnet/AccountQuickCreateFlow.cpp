// Functions of bnet/AccountQuickCreateFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>
#include <intrin.h>
#include <cstdint>
#include <memory>
#include <new>

// @f4 0x142652b00
extern void bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(void*);
extern void FUN_1426befa0(void*);
struct JobStorage { virtual ~JobStorage(); __int64 field08; unsigned __int64 field10; };
struct JobCollectionStorage { virtual ~JobCollectionStorage(); unsigned __int64 field020[32]; };
struct OperationStorage { virtual ~OperationStorage(); unsigned __int64 field08, field10, field18, field20; };
struct AuthenticationStorage_bnet_AuthenticationFlow_dtor : JobStorage, JobCollectionStorage, OperationStorage { unsigned __int64 field148[9]; virtual ~AuthenticationStorage_bnet_AuthenticationFlow_dtor(); };
struct CallbackHandle { void* pointer; void(*destroy)(void*); ~CallbackHandle(){if(destroy)destroy(pointer);pointer=0;} };
class bnet_AccountQuickCreateFlow_dtor : public AuthenticationStorage_bnet_AuthenticationFlow_dtor { public: CallbackHandle callback; virtual ~bnet_AccountQuickCreateFlow_dtor(); };
// src: RTTI AccountQuickCreateFlow destructor and AuthenticationFlow base cleanup, 0x142652b00
bnet_AccountQuickCreateFlow_dtor::~bnet_AccountQuickCreateFlow_dtor()
{
    field20 = static_cast<unsigned __int64>(_InterlockedOr64(&static_cast<JobStorage*>(this)->field08, 0));
    bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(static_cast<OperationStorage*>(this));
}

// @f4 0x142653260
extern float real_3f800000;
extern float real_3f28f5c3;
extern float real_3ea8f5c3;
float bnet_AuthenticationFlow_GetProgress(void *self);

float bnet_AccountQuickCreateFlow_GetProgress(void *self)
{
    char *base = static_cast<char *>(self);
    void *sub = base - 0x120;
    void **vtbl = *static_cast<void ***>(sub);
    typedef bool (*Slot5)(void *);
    if (reinterpret_cast<Slot5>(vtbl[5])(sub))
        return real_3f800000;
    float f = *reinterpret_cast<float *>(base + 0x64);
    if (f >= real_3f28f5c3)
        f = bnet_AuthenticationFlow_GetProgress(self) * real_3ea8f5c3 + *reinterpret_cast<float *>(base + 0x64);
    return f;
}

// @f4 0x142653450
struct _bnet_impl_UniquePtrFactory_Create_bnet_BeamAuthResult {
    void* ptr;
    void (*deleter)(void*);

    _bnet_impl_UniquePtrFactory_Create_bnet_BeamAuthResult(void* p);
    ~_bnet_impl_UniquePtrFactory_Create_bnet_BeamAuthResult() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

extern "C" void* bnet_impl_Memory_New_BeamAuthResult_BeamUserData(void* a, void* b);
void bnet_AuthenticationFlow_OnBeamAuthenticated(void* self, void* arg2, _bnet_impl_UniquePtrFactory_Create_bnet_BeamAuthResult* pair, uint64_t arg4, void* arg5);

struct AuthFlowState {
    uint8_t pad0[0x128];
    void* field_128;
    uint8_t pad130[0x54];
    float fWeight;
    uint8_t pad188[8];
    uint8_t field_190[0x10];
    uint8_t field_1a0[8];

    void StartAuthStep(void* unused, void* arg3, uint64_t arg4);
};

// src: reasoned name 0x142653450
void AuthFlowState::StartAuthStep(void* unused, void* arg3, uint64_t arg4) {
    (void)unused;
    _bnet_impl_UniquePtrFactory_Create_bnet_BeamAuthResult pair(bnet_impl_Memory_New_BeamAuthResult_BeamUserData(field_190, arg3));
    if (!arg4) {
        fWeight = 0.67f;
        bnet_AuthenticationFlow_OnBeamAuthenticated(this, field_128, &pair, 0x4000000000001ULL, field_1a0);
    } else {
        fWeight = 1.0f;
        bnet_AuthenticationFlow_OnBeamAuthenticated(this, field_128, &pair, arg4, field_1a0);
    }
}
