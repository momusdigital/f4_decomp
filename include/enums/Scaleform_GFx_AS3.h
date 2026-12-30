// Scaleform::GFx::AS3
// src: PC_PDB_2019
#pragma once

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    enum FindPropAttr
    {
        FindGet,
        FindSet,
        FindCall,
    };

    enum BuiltinTraitsType
    {
        Traits_Unknown,
        Traits_Boolean,
        Traits_SInt,
        Traits_UInt,
        Traits_Number,
        Traits_String,
        Traits_Namespace,
        Traits_Array,
        Traits_Date,
        Traits_Function,
        Traits_Dictionary,
        Traits_Vector_object,
        Traits_QName,
        Traits_XML,
        Traits_XMLList,
        Traits_Activation,
        Traits_Catch,
        Traits_DisplayObject_Begin,
        Traits_DisplayObject = 0x11,
        Traits_InteractiveObject,
        Traits_Shape,
        Traits_MorphShape,
        Traits_AVM1Movie,
        Traits_Bitmap,
        Traits_SimpleButton,
        Traits_DisplayObjectContainer,
        Traits_Sprite,
        Traits_MovieClip,
        Traits_Stage,
        Traits_Loader,
        Traits_DisplayObject_End,
    };

    enum Boolean3
    {
        undefined3,
        true3,
        false3,
    };
}
}
}
