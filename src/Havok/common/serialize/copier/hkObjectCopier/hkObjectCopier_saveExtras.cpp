// src: PC_PDB_2019 0x1419c9fa0
// src: Havok 2013.2 hkObjectCopier.cpp:681, hkObjectCopier.h, hkError.h
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkClass.h"

template <typename T> class hkLocalArray;
class hkRelocationInfo;


// src: Havok 2013.2 hkRelocationInfo.h
class hkRelocationInfo
{
public:
    struct Local
    {
        int m_fromOffset;
        int m_toOffset;
    };

    struct Global
    {
        int m_fromOffset;
        void* m_toAddress;
        const hkClass* m_toClass;
        hkBool32 m_related;
    };

    struct Finish
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
        Finish(int f, const char* k) : m_fromOffset(f), m_className(k) {}

        int m_fromOffset;
        const char* m_className;
    };

    void addLocal(int fromOffset, int toOffset);
    void addGlobal(int fromOffset, void* toAddr, const hkClass* klass, hkBool32 related = false);
    void addFinish(int fromOffset, const char* klassName)
    {
        m_finish.pushBack(Finish(fromOffset, klassName));
    }

    hkArray<Local> m_local;
    hkArray<Global> m_global;
    hkArray<Finish> m_finish;
};
// src: Havok 2013.2 hkOArchive.h (the methods this function calls)
class hkOArchive : public hkReferencedObject
{
public:
    void writeArrayGeneric(const void* buf, int sizeelem, int nelem);
    int writeRaw(const void* buf, int nbytes);
    hkStreamWriter* getStreamWriter();
};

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

    void saveExtras(const void* dataIn, const hkClass& klassIn, hkOArchive& dataOut, const hkClass& klassOut,
        int classStart, int extrasStart, hkRelocationInfo& fixups, hkLocalArray<char>& zeroArray, int level);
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
void objectCopierPadUp(hkStreamWriter* w, int pad = 16);
int objectCopier_calcCArraySize(const hkClassMember* member);
void writePodArray(hkOArchive& oa, const hkClassMember::Type mtype, int elemsize, int nelem, const void* startAddress);
// saveCstring
hkResult saveCstring(const char* dataIn, int klassMemOffset, int extrasStart, hkOArchive& dataOut, hkRelocationInfo& fixups);
// writeUlongArray
void writeUlongArray(hkOArchive& oa, int elemsize, int nelem, const void* startAddress);
// min2<int>
int min2_int(int a, int b);

// hkClassClass
extern const hkClass hkClassClass;

namespace
{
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
}

// src: Havok 2013.2 hkObjectCopier.cpp:681
void hkObjectCopier::saveExtras(
    const void* dataIn,
    const hkClass& klassIn,
    hkOArchive& dataOut,
    const hkClass& klassOut,
    int classStart, // offset of where dataIn is stored
    int extrasStart,
    hkRelocationInfo& fixups, // fixups to apply on load
    hkLocalArray<char>& zeroArray,
    int level
)
{
    if ( level == 0 )
    {
        // assumes vtable is at start
        fixups.addFinish( classStart, klassOut.getName() );
    }
    ++level;

    for( int memberIdx = 0, numMembers = klassOut.getNumMembers(); memberIdx < numMembers; ++memberIdx )
    {
        const hkClassMember& memberOut = klassOut.getMember(memberIdx);

        if( const hkClassMember* memberInPtr = (&klassIn==&klassOut) ? &memberOut : klassIn.getMemberByName( memberOut.getName() ) )
        {
            const hkClassMember& memberIn = *memberInPtr;
            const void* addressIn = static_cast<const char*>(dataIn) + memberIn.getOffset();

            if( !areMembersCompatible(memberIn, memberOut) )
            {
                continue;
            }
            if( m_flags.get(FLAG_RESPECT_SERIALIZE_IGNORED) && memberOut.getFlags().get(hkClassMember::SERIALIZE_IGNORED))
            {
                continue;
            }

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
                case hkClassMember::TYPE_ULONG:
                case hkClassMember::TYPE_REAL:
                case hkClassMember::TYPE_HALF:
                case hkClassMember::TYPE_VECTOR4:
                case hkClassMember::TYPE_QUATERNION:
                case hkClassMember::TYPE_MATRIX3:
                case hkClassMember::TYPE_ROTATION:
                case hkClassMember::TYPE_QSTRANSFORM:
                case hkClassMember::TYPE_MATRIX4:
                case hkClassMember::TYPE_TRANSFORM:
                case hkClassMember::TYPE_ENUM:
                case hkClassMember::TYPE_FLAGS:
                case hkClassMember::TYPE_RELARRAY:
                {
                    break; // nothing extra for these
                }
                case hkClassMember::TYPE_CSTRING:
                {
                    const char* ptrTo = *static_cast<const char*const*>(addressIn);
                    if( ptrTo != 0 )
                    {
                        saveCstring(ptrTo, classStart + memberOut.getOffset(), extrasStart, dataOut, fixups);
                    }
                    break;
                }
                case hkClassMember::TYPE_STRINGPTR:
                {
                    const hkStringPtr& ptrTo = *static_cast<const hkStringPtr*>(addressIn);
                    if( ptrTo.cString() != 0 )
                    {
                        saveCstring(ptrTo, classStart + memberOut.getOffset(), extrasStart, dataOut, fixups);
                    }
                    break;
                }
                case hkClassMember::TYPE_POINTER:
                {
                    int nelem = min2_int( objectCopier_calcCArraySize(&memberIn), objectCopier_calcCArraySize(&memberOut) );
                    // Q14: evaluate the array count before the byte size, as in the original call order.
                    const int nelemIn = objectCopier_calcCArraySize(&memberIn);
                    int memberInSize = memberIn.getSizeInBytes() / nelemIn;
                    for( int i = 0; i < nelem; ++i )
                    {
                        const void* ptrFrom = static_cast<const char*>(addressIn) + i * memberInSize;
                        const void* ptrTo = *static_cast<const void*const*>(ptrFrom);
                        if( ptrTo != 0 )
                        {
                            int memOffsetOut = memberOut.getOffset() + i * m_layoutOut.getRules().m_bytesInPointer;
                            if( memberOut.getSubType() == hkClassMember::TYPE_CHAR )
                            {
                                saveCstring(static_cast<const char*>(ptrTo), classStart + memOffsetOut, extrasStart, dataOut, fixups);
                            }
                            else
                            {
                                if(memberOut.getSubType() != hkClassMember::TYPE_VOID)
                                {
                                    fixups.addGlobal( classStart + memOffsetOut, const_cast<void*>(ptrTo), memberIn.getClass() );
                                }
                            }
                        }
                    }
                    break;
                }
                case hkClassMember::TYPE_FUNCTIONPOINTER:
                {
                    break;
                }
                case hkClassMember::TYPE_ARRAY:
                case hkClassMember::TYPE_INPLACEARRAY:
                case hkClassMember::TYPE_SIMPLEARRAY:
                {
                    const ObjectCopier_DummyArray<char>* carray = static_cast<const ObjectCopier_DummyArray<char>*>(addressIn);

                    if( carray->size )
                    {
                        if( memberOut.getSubType() == hkClassMember::TYPE_VOID )
                        {
                            // array of unknown types, skip
                        }
                        else if( memberOut.getSubType() == hkClassMember::TYPE_POINTER ) // array of pointer
                        {
                            fixups.addLocal( classStart + memberOut.getOffset(), extrasStart + dataOut.getStreamWriter()->tell() );
                            hkUint64 zero = 0;
                            int memberInElementSize = memberIn.getArrayMemberSize();
                            const ObjectCopier_DummyArray<char>* rawarray = static_cast<const ObjectCopier_DummyArray<char>*>(addressIn);
                            for( int i = 0; i < rawarray->size; ++i )
                            {
                                void* p = *reinterpret_cast<void**>(rawarray->data + i*memberInElementSize);
                                if( p )
                                {
                                    if(memberOut.getSubType() != hkClassMember::TYPE_VOID)
                                    {
                                        fixups.addGlobal(
                                            extrasStart + dataOut.getStreamWriter()->tell(),
                                            p,
                                            memberIn.getClass() );
                                    }
                                }
                                dataOut.writeRaw( &zero, m_layoutOut.getRules().m_bytesInPointer );
                            }
                        }
                        else if( memberOut.getSubType() == hkClassMember::TYPE_CSTRING ) // array of c-strings
                        {
                            fixups.addLocal( classStart + memberOut.getOffset(), extrasStart + dataOut.getStreamWriter()->tell() );

                            hkUint64 zero = 0;
                            const ObjectCopier_DummyArray<char*>* cstringArray = static_cast<const ObjectCopier_DummyArray<char*>*>(addressIn);

                            int arrayStart = extrasStart + dataOut.getStreamWriter()->tell();
                            for( int i = 0; i < cstringArray->size; ++i )
                            {
                                dataOut.writeRaw( &zero, m_layoutOut.getRules().m_bytesInPointer );
                            }

                            for( int i = 0; i < cstringArray->size; ++i)
                            {
                                if ( cstringArray->data[i] != 0 )
                                {
                                    saveCstring(cstringArray->data[i], arrayStart + i * m_layoutOut.getRules().m_bytesInPointer, extrasStart, dataOut, fixups);
                                }
                            }
                        }
                        else if( memberOut.getSubType() == hkClassMember::TYPE_STRINGPTR ) // array of c-string ptrs
                        {
                            fixups.addLocal( classStart + memberOut.getOffset(), extrasStart + dataOut.getStreamWriter()->tell() );

                            hkUint64 zero = 0;
                            const ObjectCopier_DummyArray<hkStringPtr>* stringPtrArray = static_cast<const ObjectCopier_DummyArray<hkStringPtr>*>(addressIn);

                            int arrayStart = extrasStart + dataOut.getStreamWriter()->tell();
                            for( int i = 0; i < stringPtrArray->size; ++i )
                            {
                                dataOut.writeRaw( &zero, m_layoutOut.getRules().m_bytesInPointer );
                            }

                            for( int i = 0; i < stringPtrArray->size; ++i)
                            {
                                if ( stringPtrArray->data[i].cString() != 0 )
                                {
                                    saveCstring(stringPtrArray->data[i], arrayStart + i * m_layoutOut.getRules().m_bytesInPointer, extrasStart, dataOut, fixups);
                                }
                            }
                        }
                        else if( memberOut.getSubType() == hkClassMember::TYPE_STRUCT ) // array of struct
                        {
                            int structStart = extrasStart + dataOut.getStreamWriter()->tell();
                            fixups.addLocal( classStart + memberOut.getOffset(), structStart );
                            const hkClass* sin = memberIn.getClass();
                            const hkClass* sout = memberOut.getClass();
                            if( sin && sout )
                            {
                                const char* cur = carray->data;
                                for( int i = 0; i < carray->size; ++i )
                                {
                                    saveBody(cur + i*sin->getObjectSize(), *sin, dataOut, *sout, zeroArray);
                                }
                                for( int j = 0; j < carray->size; ++j )
                                {
                                    saveExtras(cur + j*sin->getObjectSize(), *sin,
                                        dataOut, *sout,
                                        structStart+j*sout->getObjectSize(), extrasStart, fixups, zeroArray, level);
                                }
                            }
                        }
                        else if( memberOut.getSubType() == hkClassMember::TYPE_VARIANT )
                        {
                            int arrayStart = extrasStart + dataOut.getStreamWriter()->tell();
                            fixups.addLocal( classStart + memberOut.getOffset(), arrayStart );

                            const ObjectCopier_DummyArray<hkVariant>* varray = static_cast<const ObjectCopier_DummyArray<hkVariant>*>(addressIn);

                            for( int i = 0; i < varray->size; ++i )
                            {
                                hkUint64 aid[2] = {0,0}; // data, class pointer
                                dataOut.writeArrayGeneric( aid, m_layoutOut.getRules().m_bytesInPointer, 2 );
                            }
                            for( int j = 0; j < varray->size; ++j )
                            {
                                int vstart = (2*j)*m_layoutOut.getRules().m_bytesInPointer;
                                if( varray->data[j].m_object )
                                {
                                    fixups.addGlobal(
                                        arrayStart + vstart,
                                        varray->data[j].m_object,
                                        varray->data[j].m_class );
                                }
                                if( varray->data[j].m_class )
                                {
                                    fixups.addGlobal(
                                        arrayStart + vstart + m_layoutOut.getRules().m_bytesInPointer,
                                        const_cast<hkClass*>(varray->data[j].m_class),
                                        &hkClassClass );
                                }
                            }
                        }
                        else
                        {
                            fixups.addLocal( classStart + memberOut.getOffset(), extrasStart + dataOut.getStreamWriter()->tell() );
                            if( memberOut.getSubType() == hkClassMember::TYPE_ULONG ) // array of Ulong type
                            {
                                writeUlongArray( dataOut,
                                                m_layoutOut.getRules().m_bytesInPointer,
                                                carray->size, carray->data );
                            }
                            else // array of POD type
                            {
                                writePodArray(dataOut, memberOut.getSubType(),
                                                memberOut.getArrayMemberSize(),
                                                carray->size, carray->data );
                            }
                        }
                    }
                    break;
                }
                case hkClassMember::TYPE_HOMOGENEOUSARRAY:
                {
                    // class ptr, data ptr, size
                    const ObjectCopier_DummyHomogeneousArray* darray = (const ObjectCopier_DummyHomogeneousArray*)addressIn;
                    if( darray->klass )
                    {
                        const hkClass& sin = *(darray->klass);
                        // Save the class pointer
                        fixups.addGlobal(
                            classStart + memberOut.getOffset(),
                            darray->klass,
                            &hkClassClass, true );

                        int arrayStart = extrasStart + dataOut.getStreamWriter()->tell();

                        // data pointer
                        fixups.addLocal(
                            classStart + memberOut.getOffset() + m_layoutOut.getRules().m_bytesInPointer,
                            arrayStart );

                        const char* cur = reinterpret_cast<const char*>( darray->data );
                        const hkClass& sout = sin;
                        for( int i = 0; i < darray->size; ++i )
                        {
                            saveBody(cur + i*sin.getObjectSize(), sin, dataOut, sout, zeroArray );
                        }
                        for( int j = 0; j < darray->size; ++j )
                        {
                            saveExtras(cur + j*sin.getObjectSize(), sin,
                                dataOut, sout,
                                arrayStart+j*sout.getObjectSize(), extrasStart, fixups, zeroArray, level);
                        }
                    }
                    break;
                }
                case hkClassMember::TYPE_STRUCT:
                {
                    const hkClass* sin = memberIn.getClass();
                    const hkClass* sout = memberOut.getClass();
                    if( sin && sout )
                    {
                        int structStart = classStart + memberOut.getOffset();
                        int nelemIn = objectCopier_calcCArraySize(&memberIn );
                        int nelemOut = objectCopier_calcCArraySize(&memberOut );
                        int nelem = min2_int(nelemIn, nelemOut);

                        for( int i = 0 ; i < nelem; ++i )
                        {
                            const void* din = static_cast<const char*>(addressIn) + i * sin->getObjectSize();
                            saveExtras( din, *sin, dataOut, *sout,
                                structStart + i * sout->getObjectSize(), extrasStart, fixups, zeroArray, level);
                        }
                    }

                    break;
                }
                case hkClassMember::TYPE_VARIANT:
                {
                    int nelemIn = objectCopier_calcCArraySize(&memberIn );
                    int nelemOut = objectCopier_calcCArraySize(&memberOut );
                    int nelem = min2_int(nelemIn, nelemOut);

                    for( int i = 0; i < nelem; ++i )
                    {
                        const void* vobject = static_cast<const char*>(addressIn) + (i*2  )*m_layoutIn.getRules().m_bytesInPointer;
                        const void* vclass  = static_cast<const char*>(addressIn) + (i*2+1)*m_layoutIn.getRules().m_bytesInPointer;
                        vobject = *static_cast<const void*const*>(vobject);
                        vclass  = *static_cast<const void*const*>(vclass);
                        if( vobject )
                        {
                            fixups.addGlobal(
                                classStart + memberOut.getOffset() + (2*i  )*m_layoutOut.getRules().m_bytesInPointer,
                                const_cast<void*>(vobject),
                                static_cast<const hkClass*>(vclass) );
                        }
                        if( vclass )
                        {
                            fixups.addGlobal(
                                classStart + memberOut.getOffset() + (2*i+1)*m_layoutOut.getRules().m_bytesInPointer,
                                const_cast<void*>(vclass),
                                &hkClassClass );
                        }
                    }

                    break;
                }
                case hkClassMember::TYPE_ZERO:
                {
                    char assertBuf[512];
                    hkErrStream ostr(assertBuf, sizeof(assertBuf));
                    ostr << "TYPE_ZERO should not occur.";
                    if (hkError::messageError(0x641e3e05, assertBuf, "Copier\\hkObjectCopier.cpp", 1047))
                    {
                        __debugbreak();
                    }
                    break;
                }
                default:
                {
                    char assertBuf[512];
                    hkErrStream ostr(assertBuf, sizeof(assertBuf));
                    ostr << "Unknown class member found during write of data.";
                    if (hkError::messageError(0x641e3e05, assertBuf, "Copier\\hkObjectCopier.cpp", 1052))
                    {
                        __debugbreak();
                    }
                }
            }
            objectCopierPadUp(dataOut.getStreamWriter());
        }
    }
}
