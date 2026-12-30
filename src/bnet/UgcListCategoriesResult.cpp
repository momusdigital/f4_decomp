// Functions of bnet/UgcListCategoriesResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <utility>
#include <new>

// @f4 0x14262fa70
void bnet_impl_FixedVector_ClearStaticBuffer_64_40(void* self);
void std_vector_clear_FixedString_64(void* self);
void std_vector_Tidy_FixedString_64(void* self);

namespace bnet {

namespace _impl {

class VectorBase {
public:
    ~VectorBase()
    {
        std_vector_Tidy_FixedString_64(this);
    }

    void* m_begin;
    void* m_end;
    void* m_capacity;
};

class FixedVector : public VectorBase {
public:
    ~FixedVector()
    {
        if (m_begin == m_end)
            bnet_impl_FixedVector_ClearStaticBuffer_64_40(this);
        else
            std_vector_clear_FixedString_64(this);
        m_pStaticBuffer = 0;
    }

    void* m_pStaticBuffer;
    char m_pad[3872 - 0x20];
};

}  // namespace _impl

class UgcListCategoriesResult {
public:
    ~UgcListCategoriesResult();

    _impl::FixedVector m_categories;
};

}  // namespace bnet

// src: PC_PDB_2019 0x14262fa70
bnet::UgcListCategoriesResult::~UgcListCategoriesResult()
{
}
