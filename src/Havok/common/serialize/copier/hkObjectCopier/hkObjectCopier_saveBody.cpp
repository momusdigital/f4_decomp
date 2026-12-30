// src: PC_PDB_2019 0x1419c93d0
// src: Havok 2013.2 hkObjectCopier.cpp:306 (hkObjectCopier::saveBody), hkObjectCopier.h, hkOArchive.h, hkClass.h,
//      hkClassEnum.h, hkRelArray.h/.inl, hkError.h (HK_WARN_ALWAYS, HK_ERROR)
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkRelocationInfo.h"
#include "types/hkClass.h"

template <typename T> class hkLocalArray;


// src: Havok 2013.2 hkClassEnum.h (the methods this function calls)
class hkClassEnum
{
public:
    hkResult getNameOfValue(int val, const char** name) const;
    hkResult getValueOfName(const char* name, int* val) const;
    hkResult decomposeFlags(int flagValue, hkArray<const char*>& bitsOut, int& bitsOver) const;
};

// src: Havok 2013.2 hkRelArray.h, hkRelArray.inl
template <typename T>
class hkRelArray
{
public:
    __forceinline hkUint16 getSize() const
    {
        return m_size;
    }
    __forceinline const T* begin() const
    {
        return (reinterpret_cast<const char*>(this) + m_offset);
    }

protected:
    hkUint16 m_size;
    hkUint16 m_offset;
};

// src: Havok 2013.2 hkRelArrayUtil.h
namespace hkRelArrayUtil
{
    enum { RELARRAY_ALIGNMENT = 16 };
}

// src: Havok 2013.2 hkOArchive.h (the methods this function calls)
class hkOArchive : public hkReferencedObject
{
public:
    void write8u(hkUchar u);
    void writeArrayGeneric(const void* buf, int sizeelem, int nelem);
    int writeRaw(const void* buf, int nbytes);
    hkStreamWriter* getStreamWriter();
};

// hkClassMember::getEnumClass
const hkClassEnum& hkClassMember_getEnumClass(const hkClassMember* member);
// hkClassMember::getEnumValue
int hkClassMember_getEnumValue(const hkClassMember* member, const void* memberAddress);
// hkOArchive::write16
void hkOArchive_write16(hkOArchive* archive, hkInt16 i);
// hkOArchive::write16u
void hkOArchive_write16u(hkOArchive* archive, hkUint16 u);
// hkOArchive::write32
void hkOArchive_write32(hkOArchive* archive, hkInt32 i);

// src: Havok 2013.2 hkStructureLayout.h
class hkStructureLayout
{
public:
    struct LayoutRules
    {
        hkUint8 m_bytesInPointer;
        hkUint8 m_littleEndian;
        hkUint8 m_reusePaddingOptimization;
        hkUint8 m_emptyBaseClassOptimization;
    };
    const LayoutRules& getRules() const
    {
        return m_rules;
    }
    LayoutRules m_rules;
};

// src: Havok 2013.2 hkObjectCopier.h
class hkObjectCopier : public hkReferencedObject
{
public:
    enum ObjectCopierFlagBits
    {
        FLAG_NONE = 0x0,
        FLAG_APPLY_DEFAULT_IF_SERIALIZE_IGNORED = 0x1,
        FLAG_RESPECT_SERIALIZE_IGNORED = 0x2,
    };
    typedef hkFlags<ObjectCopierFlagBits, hkUint32> ObjectCopierFlags;

    virtual ~hkObjectCopier();
    virtual hkResult copyObject(const void* dataIn, const hkClass& klassIn,
        hkStreamWriter* dataOut, const hkClass& klassOut, hkRelocationInfo& reloc);

protected:
    virtual hkBool32 areMembersCompatible(const hkClassMember& src, const hkClassMember& dst);

private:
    virtual const hkClass* lookupClass(const hkClass& klass);

    void writeZero(hkOArchive& oa, const hkClassMember& memberOut, hkLocalArray<char>& zeroArray);
    void saveBody(const void* dataIn, const hkClass& klassIn, hkOArchive& dataOut, const hkClass& klassOut, hkLocalArray<char>& zeroArray);

protected:
    hkStructureLayout m_layoutIn;
    hkStructureLayout m_layoutOut;
    ObjectCopierFlags m_flags;
    hkBool m_byteSwap;
};

// src: Havok 2013.2 hkObjectCopier.cpp (file-local helpers of the same unit)
// Q14: the source declares these static; they are declared here without a body, so they take external linkage,
// with the parameter types the PDB names give (objectCopier_calcCArraySize takes a pointer there).
void objectCopierPadUp(hkStreamWriter* w, int pad);
int objectCopier_calcCArraySize(const hkClassMember* member);
void writePodArray(hkOArchive& oa, const hkClassMember::Type mtype, int elemsize, int nelem, const void* startAddress);
hkResult applyDefaultsFor(const hkClass& klass, const hkClassMember& mem, int memberIndex, hkStreamWriter* writer);
// writeZeros
int writeZeros(hkOArchive& oa, int numZeros, hkLocalArray<char>& zeroArray);
// writeUlongArray
void writeUlongArray(hkOArchive& oa, int elemsize, int nelem, const void* startAddress);
// hkError::messageWarning
int hkError_messageWarning(int id, const char* description, const char* file, int line);
// `anonymous namespace'::min2<int>
int min2_int(int a, int b);

namespace
{
    typedef hkArray<char> hkAnyArray;

    template <typename T>
    struct ObjectCopier_DummyArray
    {
        T* data;
        int size;
        int capAndFlags;
    };

    struct ObjectCopier_DummyHomogeneousArray
    {
        hkClass* klass;
        void* data;
        int size;
    };

    struct RelArrayFixup
    {
        const hkClassMember* memberIn;
        const hkClassMember* memberOut;
        int position;
        const void* pointer;
        hkUint16 size;
    };
}

// src: Havok 2013.2 hkObjectCopier.cpp:306
void hkObjectCopier::saveBody(
    const void* dataIn,
    const hkClass& klassIn,
    hkOArchive& dataOut,
    const hkClass& klassOut,
    hkLocalArray<char>& zeroArray
)
{
    int bodyStart = dataOut.getStreamWriter()->tell();

    hkArray<struct RelArrayFixup>::Temp fixupRelArrays;

    for( int memberIdx = 0, memberNum = klassOut.getNumMembers(); memberIdx < memberNum; ++memberIdx )
    {
        const hkClassMember& memberOut = klassOut.getMember( memberIdx );
        writeZeros(dataOut, memberOut.getOffset() - (dataOut.getStreamWriter()->tell() - bodyStart), zeroArray);

        if( memberOut.getFlags().get(hkClassMember::SERIALIZE_IGNORED))
        {
            if( m_flags.get(FLAG_RESPECT_SERIALIZE_IGNORED) )
            {
                writeZero( dataOut, memberOut, zeroArray );
                continue;
            }
            else if( m_flags.get(FLAG_APPLY_DEFAULT_IF_SERIALIZE_IGNORED) )
            {
                applyDefaultsFor(klassOut, memberOut, memberIdx, dataOut.getStreamWriter());  // try to get default
                continue;
            }
        }

        if( const hkClassMember* memberInPtr = (&klassIn==&klassOut) ? &memberOut : klassIn.getMemberByName( memberOut.getName() ) )
        {
            const hkClassMember& memberIn = *memberInPtr;
            if( areMembersCompatible(memberIn, memberOut) )
            {
                const void* addressIn = static_cast<const char*>(dataIn) + memberIn.getOffset();

                switch( memberOut.getType() )
                {
                    case hkClassMember::TYPE_BOOL:
                    case hkClassMember::TYPE_CHAR:
                    case hkClassMember::TYPE_INT8:
                    case hkClassMember::TYPE_UINT8:
                    case hkClassMember::TYPE_INT16:
                    case hkClassMember::TYPE_UINT16:
                    case hkClassMember::TYPE_INT32:
                    case hkClassMember::TYPE_UINT32:
                    case hkClassMember::TYPE_INT64:
                    case hkClassMember::TYPE_UINT64:
                    case hkClassMember::TYPE_REAL:
                    case hkClassMember::TYPE_HALF:
                    case hkClassMember::TYPE_VECTOR4:
                    case hkClassMember::TYPE_QUATERNION:
                    case hkClassMember::TYPE_MATRIX3:
                    case hkClassMember::TYPE_ROTATION:
                    case hkClassMember::TYPE_QSTRANSFORM:
                    case hkClassMember::TYPE_MATRIX4:
                    case hkClassMember::TYPE_TRANSFORM:
                    {
                        int nelemIn = objectCopier_calcCArraySize( &memberIn );
                        int nelemOut = objectCopier_calcCArraySize( &memberOut );
                        // Q14: realSize is read before nelem (source order is nelem, realSize); the game calls getSizeInBytes first
                        int realSize = memberOut.getSizeInBytes();
                        int nelem = min2_int(nelemIn, nelemOut);
                        writePodArray( dataOut, memberOut.getType(),
                                        realSize / nelemOut, nelem, addressIn );
                        break;
                    }
                    case hkClassMember::TYPE_ULONG:
                    {
                        int nelemIn = objectCopier_calcCArraySize( &memberIn );
                        int nelemOut = objectCopier_calcCArraySize( &memberOut );
                        int nelem = min2_int(nelemIn, nelemOut);
                        writeUlongArray( dataOut, m_layoutOut.getRules().m_bytesInPointer, nelem, addressIn );
                        break;
                    }
                    case hkClassMember::TYPE_ENUM:
                    {
                        if ( !memberIn.hasEnumClass() || !memberOut.hasEnumClass() )
                        {
                            break;
                        }

                        int nelemIn = objectCopier_calcCArraySize( &memberIn );
                        int nelemOut = objectCopier_calcCArraySize( &memberOut );
                        int nelem = min2_int(nelemIn, nelemOut);
                        const hkClassEnum& enumIn = hkClassMember_getEnumClass(&memberIn);
                        const hkClassEnum& enumOut = hkClassMember_getEnumClass(&memberOut);
                        int enumBytes = memberIn.getSizeInBytes() / nelemIn;
                        const void* enumInPtr = addressIn;
                        for( int i = 0; i < nelem; ++i )
                        {
                            int valueIn = hkClassMember_getEnumValue(&memberIn, enumInPtr);
                            int valueOut = 0;
                            const char* nameIn;
                            if ( enumIn.getNameOfValue(valueIn, &nameIn) == HK_SUCCESS )
                            {
                                if ( enumOut.getValueOfName( nameIn, &valueOut ) == HK_SUCCESS )
                                {
                                    // HK_WARN(0x337d3f12) in the else branch: compiled out in release
                                }
                            }
                            switch( enumBytes )
                            {
                                // Q14: the game calls the folded write8/write8u body, bound as write8u
                                case 1: dataOut.write8u( hkUchar(valueOut) ); break;
                                case 2: hkOArchive_write16( &dataOut, hkInt16(valueOut) ); break;
                                case 4: hkOArchive_write32( &dataOut, hkInt32(valueOut) ); break;
                            }
                            enumInPtr = hkAddByteOffsetConst(enumInPtr, enumBytes);
                        }
                        break;
                    }
                    case hkClassMember::TYPE_ZERO:
                    {
                        // HK_ASSERT2(0x5e995008): deprecated type, compiled out in release
                        break;
                    }
                    case hkClassMember::TYPE_CSTRING:
                    case hkClassMember::TYPE_STRINGPTR:
                    case hkClassMember::TYPE_POINTER:
                    case hkClassMember::TYPE_FUNCTIONPOINTER:
                    {
                        int nelem = objectCopier_calcCArraySize( &memberOut );
                        hkUint64 zero = 0;
                        for( int j = 0; j < nelem; ++j )
                        {
                            dataOut.writeRaw( &zero, m_layoutOut.getRules().m_bytesInPointer );
                        }
                        break;
                    }
                    case hkClassMember::TYPE_ARRAY:
                    case hkClassMember::TYPE_SIMPLEARRAY:
                    case hkClassMember::TYPE_HOMOGENEOUSARRAY:
                    {
                        int arraySize = -1;
                        if( memberOut.getType() == hkClassMember::TYPE_HOMOGENEOUSARRAY )
                        {
                            hkUint64 aid = 0; // class pointer
                            dataOut.writeArrayGeneric( &aid, m_layoutOut.getRules().m_bytesInPointer, 1 );
                            if( static_cast<const ObjectCopier_DummyHomogeneousArray*>( addressIn )->klass )
                            {
                                arraySize = static_cast<const ObjectCopier_DummyHomogeneousArray*>( addressIn )->size;
                            }
                            else
                            {
                                {   // HK_WARN_ALWAYS
                                    char assertBuf[512];
                                    hkErrStream ostr(assertBuf, sizeof(assertBuf));
                                    ostr << "Can't copy homogeneous array. No hkClass for " << klassIn.getName() << "::" << memberIn.getName() << ".";
                                    hkError_messageWarning(0xabba5a55, assertBuf, "Copier\\hkObjectCopier.cpp", 462);
                                }
                                arraySize = 0; // no class info, can't copy it
                            }
                        }
                        else if( memberOut.getSubType() == hkClassMember::TYPE_VOID )
                        {
                            arraySize = 0; // nonreflected array, can't copy it
                        }
                        else
                        {
                            arraySize = static_cast<const ObjectCopier_DummyArray<char>*>( addressIn )->size;
                        }

                        hkUint64 aid = 0; // data pointer
                        dataOut.writeArrayGeneric( &aid, m_layoutOut.getRules().m_bytesInPointer, 1 );
                        hkOArchive_write32( &dataOut, arraySize ); // size
                        if( memberOut.getType() == hkClassMember::TYPE_ARRAY )
                        {
                            int capAndFlags = arraySize | hkAnyArray::DONT_DEALLOCATE_FLAG;
                            hkOArchive_write32( &dataOut, capAndFlags );
                        }
                        break;
                    }
                    case hkClassMember::TYPE_RELARRAY:
                    {
                        const hkRelArray<char>* arr = static_cast<const hkRelArray<char>*>(addressIn);
                        RelArrayFixup raf;
                        raf.memberIn = memberInPtr;
                        raf.memberOut = &memberOut;
                        raf.position = dataOut.getStreamWriter()->tell() - bodyStart;
                        raf.pointer = arr->begin();
                        raf.size = arr->getSize();
                        hkOArchive_write16u(&dataOut, 0); // size will be written later as well
                        hkOArchive_write16u(&dataOut, 0); // needs to be fixed up later
                        fixupRelArrays.pushBack(raf);
                        break;
                    }
                    case hkClassMember::TYPE_STRUCT: // single struct
                    {
                        const hkClass* structIn = memberIn.getClass();
                        const hkClass* structOut = memberOut.getClass();
                        if( structIn && structOut )
                        {
                            int nelem = min2_int( objectCopier_calcCArraySize( &memberIn ), objectCopier_calcCArraySize( &memberOut ) );
                            for( int i = 0 ; i < nelem; ++i)
                            {
                                const void* din = static_cast<const char*>(addressIn)+i*structIn->getObjectSize();
                                saveBody( din, *structIn, dataOut, *structOut, zeroArray );
                            }
                        }

                        break;
                    }
                    case hkClassMember::TYPE_VARIANT:
                    {
                        hkUint64 aid[2] = {0,0}; // data, class pointer
                        int nelem = min2_int( objectCopier_calcCArraySize( &memberIn ), objectCopier_calcCArraySize( &memberOut ) );
                        for( int i = 0; i < nelem; ++i )
                        {
                            dataOut.writeArrayGeneric( aid, m_layoutOut.getRules().m_bytesInPointer, 2 );
                        }
                        break;
                    }
                    case hkClassMember::TYPE_FLAGS:
                    {
                        if ( !memberIn.hasEnumClass() || !memberOut.hasEnumClass() )
                        {
                            break;
                        }

                        int nelemIn = objectCopier_calcCArraySize( &memberIn );
                        int nelemOut = objectCopier_calcCArraySize( &memberOut );
                        int nelem = min2_int(nelemIn, nelemOut);
                        const hkClassEnum& enumIn = hkClassMember_getEnumClass(&memberIn);
                        const hkClassEnum& enumOut = hkClassMember_getEnumClass(&memberOut);
                        int flagBytes = memberIn.getSizeInBytes() / nelemIn;
                        const void* flagInPtr = addressIn;
                        for( int arrayIndex = 0; arrayIndex < nelem; ++arrayIndex )
                        {
                            int valueIn = hkClassMember_getEnumValue(&memberIn, flagInPtr);
                            hkArray<const char*> bitNames;
                            int oldBitsUnknown = 0;
                            enumIn.decomposeFlags( valueIn, bitNames, oldBitsUnknown );
                            int valueOut = 0;
                            for( int i = 0; i < bitNames.getSize(); ++i )
                            {
                                int val;
                                if( enumOut.getValueOfName( bitNames[i], &val ) == HK_SUCCESS )
                                {
                                    valueOut |= val;
                                }
                                else
                                {
                                    oldBitsUnknown |= val;
                                }
                            }
                            // try to carry across unknown bits which don't conflict
                            if( oldBitsUnknown )
                            {
                                int newBitsUnknown = 0;
                                enumOut.decomposeFlags( oldBitsUnknown, bitNames, newBitsUnknown );
                                valueOut |= newBitsUnknown;
                            }

                            switch( flagBytes )
                            {
                                // Q14: the game calls the folded write8/write8u body, bound as write8u
                                case 1: dataOut.write8u( hkUchar(valueOut) ); break;
                                case 2: hkOArchive_write16( &dataOut, hkInt16(valueOut) ); break;
                                case 4: hkOArchive_write32( &dataOut, hkInt32(valueOut) ); break;
                            }
                            flagInPtr = hkAddByteOffsetConst(flagInPtr, flagBytes);
                        }
                        break;
                    }
                    case hkClassMember::TYPE_INPLACEARRAY:
                    default:
                    {
                        char assertBuf[512];
                        hkErrStream ostr(assertBuf, sizeof(assertBuf));
                        ostr << "Unknown class member found during write of data.";
                        if ( hkError::messageError(0x641e3e03, assertBuf, "Copier\\hkObjectCopier.cpp", 585) )
                        {
                            __debugbreak();
                        }
                    }
                }
                continue; // successful copy
            }
        }
        applyDefaultsFor(klassOut, memberOut, memberIdx, dataOut.getStreamWriter()); // not copied, try to get default
    }

    // skip possible end padding
    writeZeros(dataOut, klassOut.getObjectSize() - (dataOut.getStreamWriter()->tell() - bodyStart), zeroArray);

    for(int fixup=0;fixup<fixupRelArrays.getSize();fixup++)
    {
        const hkClassMember* memberIn = fixupRelArrays[fixup].memberIn;
        const hkClassMember* memberOut = fixupRelArrays[fixup].memberOut;
        const void* pointer = fixupRelArrays[fixup].pointer;
        hkUint16 size = fixupRelArrays[fixup].size;

        // Leave padding to always have RELARRAY_ALIGNMENT on hkRelArray data.
        // We assume that the object start is always aligned to RELARRAY_ALIGNMENT.
        objectCopierPadUp(dataOut.getStreamWriter(), hkRelArrayUtil::RELARRAY_ALIGNMENT);

        int relArrayPos = fixupRelArrays[fixup].position;
        int curPos = dataOut.getStreamWriter()->tell() - bodyStart;
        dataOut.getStreamWriter()->seek(relArrayPos, hkStreamWriter::STREAM_SET);
        hkOArchive_write16u(&dataOut, size);
        hkOArchive_write16u(&dataOut, static_cast<hkUint16>(curPos-relArrayPos));
        dataOut.getStreamWriter()->seek(0, hkStreamWriter::STREAM_END);

        // Need to copy out size, member.getType()'s from pointer
        if( size )
        {
            if( memberOut->getSubType() == hkClassMember::TYPE_VOID )
            {
            }
            else if( memberOut->getSubType() == hkClassMember::TYPE_POINTER ) // array of pointer
            {
                // HK_ASSERT2(0x4765fb5e): compiled out in release
            }
            else if( memberOut->getSubType() == hkClassMember::TYPE_CSTRING ) // array of c-strings
            {
                // HK_ASSERT2(0x4765fb5e): compiled out in release
            }
            else if( memberOut->getSubType() == hkClassMember::TYPE_STRINGPTR ) // array of c-string ptrs
            {
                // HK_ASSERT2(0x4765fb5e): compiled out in release
            }
            else if( memberOut->getSubType() == hkClassMember::TYPE_STRUCT ) // array of struct
            {
                const hkClass* sin = memberIn->getClass();
                const hkClass* sout = memberOut->getClass();
                if( sin && sout )
                {
                    const char* cur = static_cast<const char*>(pointer);
                    for( int i = 0; i < size; ++i )
                    {
                        saveBody(cur + i*sin->getObjectSize(), *sin, dataOut, *sout, zeroArray );
                    }
                }
            }
            else if( memberOut->getSubType() == hkClassMember::TYPE_VARIANT )
            {
                // HK_ASSERT2(0x4765fb5e): compiled out in release
            }
            else
            {
                if( memberOut->getSubType() == hkClassMember::TYPE_ULONG ) // array of Ulong type
                {
                    writeUlongArray( dataOut, m_layoutOut.getRules().m_bytesInPointer, size, pointer );
                }
                else // array of POD type
                {
                    writePodArray( dataOut, memberOut->getSubType(), memberOut->getArrayMemberSize(), size, pointer );
                }
            }
        }
    }
}
