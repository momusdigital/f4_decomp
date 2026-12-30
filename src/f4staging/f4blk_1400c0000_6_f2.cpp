// src/f4staging/f4blk_1400c0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"


// @f4 0x1400c6170
namespace f4m_1400c6170 {
struct Cmp2 {
    char unk00[0x18];
    float f0;
    float f1;
};

bool FUN_1400c6170(const Cmp2* a, const Cmp2* b)
{
    return a->f1 != b->f1 || a->f0 != b->f0;
}
}   // namespace f4m_1400c6170

// @f4 0x1400c6340
namespace f4m_1400c6340 {
namespace TESObjectACTIDefs {
struct RadioReceiverData
{
    void* pSound;
    float fStaticPercentage;
    float fRange;
    bool bEnabled;
    bool bAlwaysOn;

    bool operator==(const RadioReceiverData& o) const
    {
        return pSound == o.pSound && fStaticPercentage == o.fStaticPercentage && fRange == o.fRange &&
               bEnabled == o.bEnabled && bAlwaysOn == o.bAlwaysOn;
    }
};
}

class ExtraRadioReceiver : public BSExtraData
{
public:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;

    TESObjectACTIDefs::RadioReceiverData Data;     // 0x18
};

// src: PC_PDB_2019 0x1400c6340
bool ExtraRadioReceiver::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraRadioReceiver& other = static_cast<const ExtraRadioReceiver&>(arCompare);
    return !(Data == other.Data);
}
}   // namespace f4m_1400c6340

// @f4 0x1400c6570
namespace f4m_1400c6570 {
struct CmpFields {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    float flt1c;
    float flt20;
    uint8_t byte24;
};

bool FUN_1400c6570(CmpFields* p, CmpFields* q)
{
    return p->unk18 != q->unk18
        || p->flt1c != q->flt1c
        || p->flt20 != q->flt20
        || p->byte24 != q->byte24;
}
}   // namespace f4m_1400c6570
