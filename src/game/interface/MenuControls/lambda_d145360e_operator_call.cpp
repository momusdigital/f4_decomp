#include "f4_common.h"

inline void* operator new(size_t size, void* address) { return address; }

struct BSFixedString {
    BSFixedString(const char* text) throw();
    void* pData;
};

struct IAnimationGraphManagerHolder {
    virtual void unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl();
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void DoFailedToLoadGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager();
    virtual void ShouldUpdateAnimation();
    virtual void GetGraphVariableCacheSize();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual bool unkA8(const BSFixedString* name, bool* found);
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    IAnimationGraphManagerHolder iface;
};

extern BSFixedString blockPipboy;
extern int32_t S20_MenuControls;
extern uint8_t atexit_lambda_d145360e_operator_blockPipboy;
extern Holder* pPlayer_2;

void atexit_atonexit(void* arg);

bool MenuControls_lambda_d145360e_operator_call(void* unused)
{
    int32_t flags = S20_MenuControls;
    bool bblockPipboy = false;
    if (!(flags & 1))
    {
        S20_MenuControls = flags | 1;
        new (&blockPipboy) BSFixedString("bBlockPipboy");
        atexit_atonexit(&atexit_lambda_d145360e_operator_blockPipboy);
    }
    return pPlayer_2->iface.unkA8(&blockPipboy, &bblockPipboy) && bblockPipboy;
}
