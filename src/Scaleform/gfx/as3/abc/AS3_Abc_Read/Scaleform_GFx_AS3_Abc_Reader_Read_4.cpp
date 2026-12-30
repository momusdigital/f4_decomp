#include "f4_common.h"

// src: PC_PDB_2019 0x1421b2fc0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (base)
    template <int Stat>
    class NewOverrideBase
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                // src: PDB 1.10.155 (ReadU30, Read8)
                template <class T>
                int ReadU30(const T*& ptr);

                template <class T>
                inline int Read8(const T*& cp)
                {
                    return static_cast<int>(*cp++);
                }

                inline bool Read8(const unsigned char*& ptr, unsigned char& v)
                {
                    v = static_cast<unsigned char>(Read8(ptr));
                    return true;
                }

                bool IsValidValueKind(unsigned char kind);   // Abc::IsValidValueKind (src: PDB 1.10.155)

                enum ValueKind
                {
                };

                // src: PDB 1.10.155 (members, constructor)
                class ValueDetail
                {
                public:
                    ValueDetail(long ind, ValueKind kind) : Kind(static_cast<unsigned char>(kind)), ValueIndex(ind) {}

                    unsigned char Kind;
                    long ValueIndex;
                };

                // src: PDB 1.10.155 (base, members, Type, MetaInfo, GetType, GetKind, HasMetaData)
                class TraitInfo : public NewOverrideBase<338>
                {
                public:
                    enum Type
                    {
                        tSlot = 0,
                        tMethod = 1,
                        tGetter = 2,
                        tSetter = 3,
                        tClass = 4,
                        tFunction = 5,
                        tConst = 6
                    };

                    class MetaInfo
                    {
                        uint8_t unknown000[0x18];
                    };

                    // the low four bits of the kind byte are the trait's type
                    Type GetType() const { return static_cast<Type>(kind & 0x0f); }
                    unsigned char GetKind() const { return kind; }
                    // the metadata attribute bit
                    static bool HasMetaData(unsigned char kind) { return (kind & 0x40) != 0; }

                    unsigned char kind;
                    long name_ind;
                    long SlotId;
                    long Ind;
                    ValueDetail default_value;
                    MetaInfo meta_info;
                };

                // src: PDB 1.10.155 (base, members, Read overloads, Read8)
                class Reader : public NewOverrideBase<338>
                {
                public:
                    bool Read(long& v)
                    {
                        v = ReadU30(CP);
                        return true;
                    }
                    bool Read8(unsigned char& v) { return Abc::Read8(CP, v); }

                    bool Read(TraitInfo& obj);
                    bool Read(TraitInfo::MetaInfo& obj);

                    const unsigned __int64 Size;
                    const unsigned char* CP;
                };

                bool Reader::Read(TraitInfo& obj)
                {
                    bool result = true;

                    result = result && Read(obj.name_ind) && Read8(obj.kind);

                    result = result && (obj.name_ind >= 0);
                    if (!result)
                    {
                        return result;
                    }

                    switch (obj.GetType())
                    {
                    case TraitInfo::tSlot:
                    case TraitInfo::tConst:
                        {
                            long valueIndex = 0;

                            result = result && Read(obj.SlotId) && Read(obj.Ind) && Read(valueIndex);

                            if (!result)
                            {
                                return result;
                            }

                            // a slot with a default value names it and its kind
                            if (valueIndex)
                            {
                                unsigned char kind = 0;
                                result = result && Read8(kind);

                                if (!IsValidValueKind(kind))
                                {
                                    result = false;
                                }

                                obj.default_value = ValueDetail(valueIndex, static_cast<ValueKind>(kind));
                            }
                        }
                        break;
                    case TraitInfo::tMethod:
                    case TraitInfo::tGetter:
                    case TraitInfo::tSetter:
                        result = result && Read(obj.SlotId) && Read(obj.Ind);
                        result = result && (obj.SlotId >= 0) && (obj.Ind >= 0);
                        break;
                    case TraitInfo::tClass:
                        result = result && Read(obj.SlotId) && Read(obj.Ind);
                        result = result && (obj.SlotId >= 0) && (obj.Ind >= 0);
                        break;
                    case TraitInfo::tFunction:
                        result = result && Read(obj.SlotId) && Read(obj.Ind);
                        result = result && (obj.SlotId >= 0) && (obj.Ind >= 0);
                        break;
                    default:
                        result = false;
                        break;
                    }

                    if (!result)
                    {
                        return result;
                    }

                    if (obj.HasMetaData(obj.GetKind()))
                    {
                        result = result && Read(obj.meta_info);
                    }

                    return result;
                }
            }
        }
    }
}
