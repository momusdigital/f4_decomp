#include "f4_common.h"
#include "havok_base.h"
#include "types/hkStringPtr.h"

// src: Havok 2014.1.0 SDK, Common/SceneData/Mesh/hkxVertexDescription.h and hkxVertexDescription.inl,
// Common/Base/Container/Array/hkArray.h and hkArray.inl, Common/Base/Container/String/hkStringPtr.h,
// Common/Base/Container/hkContainerAllocators.h, Common/Base/Types/hkBaseTypes.h

typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }

    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

template <typename ENUM, typename STORAGE>
class hkEnum
{
public:
    hkBool operator==(ENUM e) const { return m_storage == static_cast<STORAGE>(e); }

private:
    STORAGE m_storage;
};



template <typename T>
class hkArrayBase
{
public:
    T& operator[](int i);
    int getSize() const;

protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
inline T& hkArrayBase<T>::operator[](int i)
{
    return m_data[i];
}

template <typename T>
inline int hkArrayBase<T>::getSize() const
{
    return m_size;
}

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T>
{
};

class hkxVertexDescription
{
public:
    enum DataType
    {
    };

    enum DataUsage
    {
    };

    struct ElementDecl
    {
        hkUint32 m_byteOffset;
        hkEnum<DataType, hkUint16> m_type;
        hkEnum<DataUsage, hkUint16> m_usage;
        hkUint32 m_byteStride;
        hkUint8 m_numElements;
        hkStringPtr m_channelID;
    };

    // src: PC_PDB_2019 0x141a9b3a0
    const ElementDecl* getElementDecl(DataUsage usage, int index) const;
    ElementDecl* getElementDecl(DataUsage usage, int index);

    hkArray<struct ElementDecl> m_decls;
};

inline hkxVertexDescription::ElementDecl* hkxVertexDescription::getElementDecl(DataUsage usage, int index)
{
    int numDecl = 0;
    for (int di = 0; di < m_decls.getSize(); ++di)
    {
        if (m_decls[di].m_usage == usage)
        {
            if (numDecl == index)
            {
                return &m_decls[di];
            }
            else
            {
                ++numDecl;
            }
        }
    }
    return 0;
}

// src: PC_PDB_2019 0x141a9b3a0 (function name)
// src: PDB 1.10.155 (parameter names)
const hkxVertexDescription::ElementDecl* hkxVertexDescription::getElementDecl(DataUsage usage, int index) const
{
    return const_cast<hkxVertexDescription*>(this)->getElementDecl(usage, index);
}
