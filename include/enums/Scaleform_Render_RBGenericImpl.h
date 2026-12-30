// Scaleform::Render::RBGenericImpl
// src: PC_PDB_2019
#pragma once

namespace Scaleform
{
namespace Render
{
namespace RBGenericImpl
{
    enum DSSizeMode
    {
        DSSM_None,
        DSSM_Exact,
        DSSM_EqualOrBigger,
    };

    enum RBCacheListType
    {
        RBCL_Uncached,
        RBCL_InUse,
        RBCL_ThisFrame,
        RBCL_PrevFrame,
        RBCL_LRU,
        RBCL_Reuse_ThisFrame,
        RBCL_Reuse_LRU,
        RBCL_ItemCount,
    };
}
}
}
