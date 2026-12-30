#include "f4_common.h"

namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        volatile int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    namespace Render
    {
        enum PrimitiveFillType
        {
            PrimFill_None
        };

        enum VertexElementType
        {
            VET_None = 0,
            VET_F32 = 0x60,
            VET_CompType_Mask = 0xf0,
            VET_Pos = 0x100,
            VET_Usage_Mask = 0xf00
        };

        struct VertexElement
        {
            unsigned Offset;
            unsigned Attribute;
        };

        class SystemVertexFormat : public RefCountVImpl
        {
        };

        struct VertexFormat
        {
            unsigned Size;
            VertexElement* pElements;
            Ptr<SystemVertexFormat> pSysFormat;
        };

        namespace D3D1x
        {
            struct ShaderDesc
            {
                enum ShaderVersion
                {
                    ShaderVersion_D3D1xFL9X,
                    ShaderVersion_D3D1xFL10X,
                    ShaderVersion_D3D1xFL11X
                };
            };
            struct VertexShaderDesc;
            struct Uniform;
            class ShaderInterface;
            class Texture;
        }

        enum MapVertexFormatFlags
        {
            MVF_Align = 0x01,
            MVF_EndianSwap = 0x02,
            MVF_HasInstancing = 0x08
        };

        template <class ShaderDesc, class VShaderDesc, class Uniform, class ShaderInterface, class NativeTexture>
        class StaticShaderManager
        {
        public:
            virtual ~StaticShaderManager();
            void MapVertexFormat(PrimitiveFillType fill, const VertexFormat* sourceFormat, const VertexFormat** single, const VertexFormat** batch, const VertexFormat** instanced, unsigned flags);

            char pad08[0x38 - 0x08];
        };

        namespace D3D1x
        {
            class ShaderManager : public StaticShaderManager<ShaderDesc, VertexShaderDesc, Uniform, ShaderInterface, Texture>
            {
            public:
                typedef StaticShaderManager<ShaderDesc, VertexShaderDesc, Uniform, ShaderInterface, Texture> Base;

                void MapVertexFormat(PrimitiveFillType fill, const VertexFormat* sourceFormat, const VertexFormat** single, const VertexFormat** batch, const VertexFormat** instanced);

                char StaticShaders[225632 - 0x38];
                void* pDevice;
                ShaderDesc::ShaderVersion ShaderModel;
            };

            // src: PC_PDB_2019 0x14233c360
            void ShaderManager::MapVertexFormat(PrimitiveFillType fill, const VertexFormat* sourceFormat, const VertexFormat** single, const VertexFormat** batch, const VertexFormat** instanced)
            {
                VertexElement floatPositionElements[8];
                VertexFormat floatPositionFormat;
                floatPositionFormat.pElements = floatPositionElements;

                unsigned offset = 0;
                unsigned i;
                for (i = 0; sourceFormat->pElements[i].Attribute != VET_None; i++)
                {
                    floatPositionElements[i].Attribute = sourceFormat->pElements[i].Attribute;
                    if ((floatPositionElements[i].Attribute & VET_Usage_Mask) == VET_Pos)
                    {
                        floatPositionElements[i].Attribute &= ~VET_CompType_Mask;
                        floatPositionElements[i].Attribute |= VET_F32;
                        floatPositionElements[i].Offset = sourceFormat->pElements[i].Offset + offset;
                        if ((floatPositionElements[i].Attribute & VET_CompType_Mask) == 0x30)
                            offset += 4;
                    }
                    else
                    {
                        floatPositionElements[i].Offset = sourceFormat->pElements[i].Offset + offset;
                    }
                }
                floatPositionElements[i].Offset = 0;
                floatPositionElements[i].Attribute = VET_None;

                Base::MapVertexFormat(fill, &floatPositionFormat, single, batch, instanced,
                                      (ShaderModel >= ShaderDesc::ShaderVersion_D3D1xFL11X ? MVF_HasInstancing : 0) | MVF_Align | MVF_EndianSwap);
            }
        }
    }
}
