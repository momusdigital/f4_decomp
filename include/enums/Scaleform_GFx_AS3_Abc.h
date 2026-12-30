// Scaleform::GFx::AS3::Abc
// src: PC_PDB_2019
#pragma once

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Abc
{
    enum MultinameKind
    {
        MN_QName,
        MN_QNameA = 8,
        MN_RTQName = 1,
        MN_RTQNameA = 9,
        MN_RTQNameL = 5,
        MN_RTQNameLA = 0xd,
        MN_Multiname = 2,
        MN_MultinameA = 0xa,
        MN_MultinameL = 6,
        MN_MultinameLA = 0xe,
        MN_Typename = 0x10,
        MN_Invalid = 0x20,
    };

    enum NamespaceKind
    {
        NS_Undefined = -1,
        NS_Public,
        NS_Protected,
        NS_StaticProtected,
        NS_Private,
        NS_Explicit,
        NS_PackageInternal,
    };
}
}
}
}
