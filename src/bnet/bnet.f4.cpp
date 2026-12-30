// Functions of bnet/bnet in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14262cbe0
void bnet_Ugc_CreationClubAuthorData_dtor(void* pData);
void FreeDefaultAlignedAllocation(void* pPtr);

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {

namespace _impl {

class FixedString10 {
public:
    ~FixedString10()
    {
        if (m_pData) {
            bnet_impl_detail_ToValue_ctor_helper(m_pData);
            m_pData = 0;
            m_uiSize = 0;
            m_uiCapacity = 0;
        }
    }

    void* m_pData;
    uint64_t m_uiSize;
    uint64_t m_uiCapacity;
    char m_cStaticBuf[0x18];
};

}  // namespace _impl

class OptionalAuthorData {
public:
    ~OptionalAuthorData()
    {
        if (m_bHasValue) {
            bnet_Ugc_CreationClubAuthorData_dtor(m_cStorage);
            m_bHasValue = false;
        }
    }

    char m_cStorage[0x128];
    bool m_bHasValue;
    char m_pad[7];
};

class UgcCreationResult {
public:
    ~UgcCreationResult() {}

    void* ScalarDeletingDestructor(unsigned int uiFlags);

    int m_entitlementId;
    int m_pad04;
    _impl::FixedString10 m_documentId;
    OptionalAuthorData m_cc_authorData;
};

}  // namespace bnet

// src: PC_PDB_2019 0x14262cbe0
void* bnet::UgcCreationResult::ScalarDeletingDestructor(unsigned int uiFlags)
{
    this->~UgcCreationResult();
    if (uiFlags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}
