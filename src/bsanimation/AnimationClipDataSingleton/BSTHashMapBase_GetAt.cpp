#include "f4_common.h"
#pragma pack(push,1)


struct Obj;
struct Sub
{
    int m_i0;
    unsigned char m_u4;
};

struct Obj
{
    char pad000[8];
    Sub m_sub;
};

extern "C" void BSFixedString_operator_assign(void* a1, void* a2);

void BSTHashMapBase_GetAt_BSTTuple_bool(void* self, Obj** aWhere, void* aKey, Sub* aValue)
{
    if (*aWhere == NULL)
        return;
    BSFixedString_operator_assign(aKey, *aWhere);
    if (&(*aWhere)->m_sub == aValue)
        return;
    *aValue = (*aWhere)->m_sub;
}
