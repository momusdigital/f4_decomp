// Functions of Scaleform/render/Render_Vertex in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14233eb00  Scaleform/render/Render_Vertex.cpp:276
// src: PC_PDB_2019 0x14233e950 (function name, parameter names)
// src: PDB 1.10.155 (type, struct, enum and member names of the stand-in types; layouts)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (enum: the packed vertex element attribute bits)
        enum VertexElementType
        {
            VET_Argument_Flag = 0x10000,
            VET_Type_Mask = 0xffff,
            VET_Components_Mask = 0xf,
            VET_CompType_Mask = 0xf0,
            VET_CompType_Shift = 4,
            VET_Usage_Mask = 0xf00,
            VET_Usage_Shift = 8,
            VET_Index_Mask = 0xf000,
            VET_U8N = 0x10,
            VET_U8 = 0x20,
            VET_S16 = 0x30,
            VET_U16 = 0x40,
            VET_U32 = 0x50,
            VET_F32 = 0x60,
            VET_I8 = 0x70,
            VET_I16 = 0x80,
            VET_None = 0,
            VET_Pos = 0x100,
            VET_Color = 0x200,
            VET_TexCoord = 0x300,
            VET_Instance = 0x400,
            VET_XY16i = VET_Pos | VET_S16 | 2,
            VET_XYZ16i = VET_Pos | VET_S16 | 3,
            VET_XY32f = VET_Pos | VET_F32 | 2,
            VET_ColorRGBA8 = VET_Color | VET_U8N | 4,
            VET_ColorARGB8 = VET_Color | VET_U32 | 1,
            VET_Instance8 = VET_Instance | VET_U8 | 1 | VET_Argument_Flag
        };

        // src: PDB 1.10.155 (the component sizes by data type; a file-static array in the library header)
        extern unsigned VertexTypeSizes_Render_Vertex[6];

        // src: PDB 1.10.155 (struct)
        struct VertexElement
        {
            unsigned Offset;
            unsigned Attribute;

            unsigned CompSize() const
            {
                return VertexTypeSizes_Render_Vertex[((Attribute & VET_CompType_Mask) >> VET_CompType_Shift) - 1];
            }

            unsigned Size() const
            {
                return (Attribute & VET_Components_Mask) * CompSize();
            }
        };

        // src: PDB 1.10.155 (class, the vertex format's shared system object; not used here)
        class SystemVertexFormat;

        // src: PDB 1.10.155 (struct)
        struct VertexFormat
        {
            unsigned Size;
            VertexElement* pElements;
            SystemVertexFormat* pSysFormat;
        };

        // src: PC_PDB_2019 (function, copies one element of each vertex)
        void CopyVertexElements(unsigned char* source, unsigned __int64 sourceFormatSize, unsigned char* dest,
                                unsigned __int64 destFormatSize, unsigned __int64 elementSize, unsigned __int64 count);

        typedef void (*ConvertVertexDataFunc)(const VertexElement* psourceElement, const VertexElement* pdestElement,
                                              unsigned char* psource, unsigned sourceSize, unsigned sourceOffset,
                                              unsigned char* pdest, unsigned destSize, unsigned destOffset,
                                              unsigned count, const void* parg);

        // src: PDB 1.10.155 (struct)
        struct ConvertTarget
        {
            VertexElementType SourceType;
            VertexElementType TargetType;
            unsigned TargetMask;
            ConvertVertexDataFunc pConvertFunc;
        };

        extern ConvertTarget* VertexConvertTable[6];

        // @f4-second-body 0x14233e950
        // src: PC_PDB_2019 0x14233e950 (kept copy; written after the Scaleform GFx 4.3 source)
        void ConvertVertices(const VertexFormat& sourceFormat, void* psource, const VertexFormat& destFormat,
                             void* pdest, unsigned count, void** pargs)
        {
            for (const VertexElement* pdestElement = destFormat.pElements; pdestElement->Attribute != VET_None; pdestElement++)
            {
                unsigned destUsage = pdestElement->Attribute & (VET_Usage_Mask | VET_Index_Mask);
                unsigned destType = pdestElement->Attribute & VET_CompType_Mask;

                if (destType == VET_I8 || destType == VET_I16)
                {
                    continue;
                }

                ConvertTarget* pconvert = VertexConvertTable[(pdestElement->Attribute & VET_Usage_Mask) >> VET_Usage_Shift];

                const VertexElement* psourceElement;
                for (psourceElement = sourceFormat.pElements; psourceElement->Attribute != VET_None; psourceElement++)
                {
                    if ((psourceElement->Attribute & (VET_Usage_Mask | VET_Index_Mask)) == destUsage)
                    {
                        break;
                    }
                }

                bool converted = false;
                while (pconvert->TargetType != VET_None)
                {
                    VertexElementType sourceAttribute = (VertexElementType)psourceElement->Attribute;
                    if (((pdestElement->Attribute & VET_Argument_Flag) || sourceAttribute == pconvert->SourceType)
                        && (pdestElement->Attribute & pconvert->TargetMask) == (unsigned)pconvert->TargetType)
                    {
                        pconvert->pConvertFunc(psourceElement, pdestElement, (unsigned char*)psource, sourceFormat.Size,
                                               psourceElement->Offset, (unsigned char*)pdest, destFormat.Size,
                                               pdestElement->Offset, count, pargs ? *pargs : 0);
                        converted = true;
                        break;
                    }
                    pconvert++;
                }

                if (!converted)
                {
                    CopyVertexElements((unsigned char*)psource + psourceElement->Offset, sourceFormat.Size,
                                       (unsigned char*)pdest + pdestElement->Offset, destFormat.Size,
                                       psourceElement->Size(), count);
                }
            }
        }

        // src: PC_PDB_2019 0x14233eb00 (function name, parameter names)
        void ConvertVertices_Buffered(const VertexFormat& sourceFormat, void* psource, const VertexFormat& destFormat,
                                      void* pdest, unsigned count, void** pargumentData)
        {
            union
            {
                unsigned char TempBuffer[1024 * 8];
                unsigned __int64 Align;
            };

            unsigned destVertexSize = destFormat.Size;
            unsigned copyVertices = sizeof(TempBuffer) / destVertexSize;
            unsigned char* ps = (unsigned char*)psource;
            unsigned char* pd = (unsigned char*)pdest;

            while (count)
            {
                if (copyVertices > count)
                {
                    copyVertices = count;
                }
                ConvertVertices(sourceFormat, ps, destFormat, TempBuffer, copyVertices, pargumentData);
                memcpy(pd, TempBuffer, copyVertices * destVertexSize);
                ps += copyVertices * sourceFormat.Size;
                pd += copyVertices * destVertexSize;
                count -= copyVertices;
            }
        }
    }
}
