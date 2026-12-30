#include "f4_common.h"
#include "Scaleform_GFx_Value.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <string.h>

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned int UInt32;
    typedef unsigned short UInt16;
    typedef unsigned char UInt8;

    class MemoryHeap
    {
    public:
        virtual void Reserved00();
        virtual void Reserved08();
        virtual void Reserved10();
        virtual void Reserved18();
        virtual void Reserved20();
        virtual void Reserved28();
        virtual void Reserved30();
        virtual void Reserved38();
        virtual void Reserved40();
        virtual void Reserved48();
        virtual void Reserved50();
        virtual void Reserved58();
        virtual void Free(void* p);
    };

    class Memory
    {
    public:
        static MemoryHeap* pGlobalHeap;
    };

    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            long RefCount;
            char Data[1];

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Memory::pGlobalHeap->Free(this);
            }
        };

        String();
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }
        const char* ToCStr() const { return GetData()->Data; }

        UPInt HeapTypeBits;
    };

    class MsgFormat
    {
    public:
        class Sink
        {
        public:
            enum DataType { tStr = 0 };

            Sink(String& str) : Type(tStr) { SinkData.pStr = &str; }

            DataType Type;
            union
            {
                String* pStr;
                struct
                {
                    char* pStr;
                    UPInt Size;
                } DataPtr;
            } SinkData;
        };

        struct fmt_record
        {
            UPInt Kind;
            UPInt Arg;
            UPInt Formatter;
        };

        MsgFormat(const Sink& r);
        virtual ~MsgFormat();

        void Parse(const char* fmt);
        template <typename T> void FormatD1(const T& v);
        void FinishFormatD();

        UPInt FirstArgNum;
        UPInt NonPosParamNum;
        Sink Result;
        UPInt StrSize;
        fmt_record StaticRecords[39];
        UPInt RecordCount;
        UPInt RecordCapacity;
        fmt_record* pRecords;
        void* pHeap;
    };

    template <typename T1>
    void Format(const MsgFormat::Sink& result, const char* fmt, const T1& v1)
    {
        MsgFormat parsed_format(result);
        parsed_format.Parse(fmt);
        parsed_format.FormatD1(v1);
        parsed_format.FinishFormatD();
    }

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            UInt32 RefCount;
            UInt32 HashFlags;
            UInt32 Size;

            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* pstr);

            void* unk000;
            void* unk008;
            void* unk010;
            void* unk018;
            void* unk020;
            void* unk028;
            void* unk030;
            void* unk038;
            void* unk040;
            void* unk048;
            void* unk050;
            void* unk058;
            void* unk060;
            ASStringNode NullStringNode;
        };

        class ASConstString
        {
        public:
            ASConstString(ASStringNode* node) : pNode(node) {}
            ASStringNode* SubstringNode(int start, int end) const;
            ASStringNode* GetNode() const { return pNode; }
            UInt32 GetSize() const { return pNode->Size; }
            char operator[](UPInt index) const { return pNode->pData[index]; }

            ASStringNode* pNode;
        };

        class ASString : public ASConstString
        {
        public:
            ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
            ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
        };

        class DisplayObject;

        class DisplayList
        {
        public:
            DisplayObject* GetDisplayObjectByName(const ASString& name, bool searchFromBottom) const;
        };

        class AvmDisplayObjBase
        {
        public:
            virtual void Reserved00();
        };

        class DisplayObjectBase
        {
        public:
            virtual void Reserved00();

            bool IsDisplayObjContainer() const { return ((Flags >> 9) & 1) != 0; }
            AvmDisplayObjBase* GetAvmObjImpl() const { return (AvmDisplayObjBase*)((UInt8*)this + (UPInt)AvmObjOffset * 4); }

            void* unk008;
            void* unk010;
            void* unk018;
            void* unk020;
            void* unk028;
            void* unk030;
            void* unk038;
            void* unk040;
            void* unk048;
            void* unk050;
            void* unk058;
            void* unk060;
            UInt16 unk068;
            UInt16 Flags;
            UInt8 unk06c;
            UInt8 AvmObjOffset;
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        class DisplayObjContainer : public DisplayObject
        {
        public:
            const DisplayList& GetDisplayList() const { return mDisplayList; }

            void* unk070;
            void* unk078;
            void* unk080;
            void* unk088;
            void* unk090;
            void* unk098;
            void* unk0a0;
            void* unk0a8;
            void* unk0b0;
            void* unk0b8;
            void* unk0c0;
            void* unk0c8;
            void* unk0d0;
            DisplayList mDisplayList;
        };

        namespace AS3
        {
            class MovieRoot;
            class VM;
            class Traits;

            template <int Stat> class RefCountBaseGC
            {
            public:
                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= 0x8fbfffff;
                }
                void Release() const
                {
                    if ((RefCount & 0x3fffff) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

                virtual void Reserved00();

                void* unk008;
                void* unk010;
                void* unk018;
                mutable UInt32 RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            template <class T> class SPtr
            {
            public:
                SPtr(T* p) : pObject(p)
                {
                    if (p)
                        p->AddRef();
                }
                ~SPtr()
                {
                    if (pObject && !((UPInt)pObject & 1))
                        pObject->Release();
                }
                SPtr& SetPtr(T* p);
                operator T*() const { return pObject; }

                T* pObject;
            };

            class Value;
            class Multiname;

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                operator bool() const { return Result; }
                bool Result;
            };

            class Object : public GASRefCountBase
            {
            public:
                virtual void Reserved08();
                virtual void Reserved10();
                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);

                Traits& GetTraits() const { return *pTraits; }

                Traits* pTraits;
            };

            class Traits
            {
            public:
                virtual void Reserved00();
                bool IsInstanceTraits() const { return !((Flags >> 5) & 1); }

                void* unk008;
                void* unk010;
                void* unk018;
                void* unk020;
                void* unk028;
                void* unk030;
                void* unk038;
                void* unk040;
                void* unk048;
                void* unk050;
                void* unk058;
                void* unk060;
                void* unk068;
                UInt8 Flags;
                UInt32 unk074;
                int TraitsType;
            };

            enum BuiltinTraitsType
            {
                Traits_DisplayObjectContainer_Begin = 0x18,
                Traits_DisplayObjectContainer_End = 0x1d
            };

            inline bool IsDisplayObjectContainer(const Traits& tr)
            {
                return (UInt32)(tr.TraitsType - Traits_DisplayObjectContainer_Begin) < Traits_DisplayObjectContainer_End - Traits_DisplayObjectContainer_Begin && tr.IsInstanceTraits();
            }

            namespace Instances { namespace fl {
                class QName : public Object
                {
                public:
                    void* unk030;
                    void* unk038;
                    ASString LocalName;
                    GASRefCountBase* Ns;
                };
            } }

            namespace Instances { namespace fl_display {
                class DisplayObject : public Object
                {
                public:
                    void* unk030;
                    void* unk038;
                    void* unk040;
                    void* unk048;
                    void* unk050;
                    void* unk058;
                    GFx::DisplayObject* pDispObj;
                };
            } }

            class AvmDisplayObjContainerBase
            {
            public:
                virtual void Reserved00();
            };

            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                virtual void Reserved08();
                virtual void Reserved10();
                virtual void Reserved18();
                virtual void Reserved20();
                virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase();
                virtual void Reserved30();
                virtual void Reserved38();
                virtual void Reserved40();
                virtual void Reserved48();
                virtual void Reserved50();
                virtual void Reserved58();
                virtual void Reserved60();
                virtual void Reserved68();
                virtual void CreateASInstance(bool execute);

                Instances::fl_display::DisplayObject* GetAS3Obj() const
                {
                    UPInt p = pAS3Obj ? pAS3Obj : pAS3RawPtr;
                    if (p & 1)
                        --p;
                    return (Instances::fl_display::DisplayObject*)p;
                }
                GFx::DisplayObject* GetDispObj() const { return pDispObj; }

                UPInt pAS3RawPtr;
                UPInt pAS3Obj;
                GFx::DisplayObject* pDispObj;
            };

            class AvmInteractiveObj : public AvmDisplayObj
            {
            public:
                void* unk020;
                void* unk028;
                void* unk030;
                void* unk038;
                void* unk040;
            };

            class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
            {
            public:
                DisplayObjContainer* GetDisplayObjContainer() const { return static_cast<DisplayObjContainer*>(GetDispObj()); }
            };

            inline AvmDisplayObj* ToAvmDisplayObj(GFx::DisplayObject* d)
            {
                return static_cast<AvmDisplayObj*>(d->GetAvmObjImpl());
            }

            inline AvmDisplayObjContainer* ToAvmDisplayObjContainer(DisplayObjContainer* d)
            {
                return d ? static_cast<AvmDisplayObjContainer*>(ToAvmDisplayObj(d)->ToAvmDispContainerBase()) : 0;
            }

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kObject = 12,
                    kLastObject = 15,
                    kLastClosure = 17,
                    kKindMask = 0x1f,
                    kWeakRef = 0x200
                };

                union VU
                {
                    VU() {}
                    VU(ASStringNode* v) { VS._1.VStr = v; }
                    VU(Object* v) { VS._1.VObj = v; }

                    struct
                    {
                        union
                        {
                            ASStringNode* VStr;
                            Object* VObj;
                        } _1;
                        union
                        {
                            Object* VObj;
                        } _2;
                    } VS;
                };

                struct WeakProxy
                {
                    void AddRef() { ++RefCount; }
                    void Release()
                    {
                        if (--RefCount == 0)
                            Memory::pGlobalHeap->Free(this);
                    }

                    UInt32 RefCount;
                };

                Value() : Flags(0) { Bonus.pWeakProxy = 0; }
                Value(const ASString& v) : Flags(kString), value(v.GetNode())
                {
                    Bonus.pWeakProxy = 0;
                    if (v.GetNode() == &v.GetNode()->pManager->NullStringNode)
                        SetNull();
                    else
                        value.VS._1.VStr->AddRef();
                }
                ~Value() { Release(); }

                Value& operator=(const Value& other)
                {
                    if (&other != this)
                    {
                        Release();
                        AssignUnsafe(other);
                    }
                    return *this;
                }
                Value& operator=(const ASString& v)
                {
                    Assign(v);
                    return *this;
                }

                void Assign(const ASString& v);
                void AssignUnsafe(const Value& other)
                {
                    _mm_prefetch((const char*)&other, _MM_HINT_T1);
                    memcpy(this, &other, sizeof(Value));
                    AddRef();
                }

                KindType GetKind() const { return (KindType)(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
                bool IsString() const { return GetKind() == kString; }
                ASString AsString() const { return ASString(value.VS._1.VStr); }
                void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
                void SetNull()
                {
                    value = VU((Object*)0);
                    SetKind(kObject);
                }

                void AddRef() const
                {
                    if (!IsRefCounted())
                        return;
                    if (IsWeakRef())
                    {
                        Bonus.pWeakProxy->AddRef();
                        return;
                    }
                    switch (GetKind())
                    {
                    case kString:
                        value.VS._1.VStr->AddRef();
                        break;
                    case 11:
                    case kObject:
                    case 13:
                    case 14:
                    case kLastObject:
                        if (value.VS._1.VObj)
                            value.VS._1.VObj->AddRef();
                        break;
                    case 16:
                    case kLastClosure:
                        if (value.VS._2.VObj)
                            value.VS._2.VObj->AddRef();
                        break;
                    default:
                        break;
                    }
                }
                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                void ReleaseWeakRef()
                {
                    Bonus.pWeakProxy->Release();
                    SetKind(kUndefined);
                    Flags &= ~kWeakRef;
                    Bonus.pWeakProxy = 0;
                    value.VS._1.VObj = 0;
                    value.VS._2.VObj = 0;
                }

                UInt32 Flags;
                union
                {
                    WeakProxy* pWeakProxy;
                } Bonus;
                VU value;

            private:
                void ReleaseInternal();
            };

            class Multiname
            {
            public:
                enum { MN_QName = 0, MN_RTQName = 2, MN_RTQNameL = 4, MN_Attr = 8 };

                Multiname(GASRefCountBase& ns, const Value& name);

                void PostProcessName()
                {
                    if (Name.IsString())
                    {
                        ASString str = Name.AsString();
                        if (str.GetSize() != 0 && str[0] == '@')
                        {
                            Kind |= MN_Attr;
                            Name = str.Substring(1, str.GetSize());
                        }
                    }
                }

                UInt32 Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            class VM
            {
            public:
                void OutputAndIgnoreException();
                bool IsException() const { return HandleException; }
                GASRefCountBase& GetPublicNamespace() const { return *PublicNamespace; }

                unsigned __int64 unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048;
                unsigned __int64 unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0;
                bool HandleException;
                unsigned __int64 unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108;
                unsigned __int64 unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168;
                unsigned __int64 unk170, unk178, unk180, unk188, unk190, unk198, unk1a0;
                GASRefCountBase* PublicNamespace;
            };

            Multiname::Multiname(GASRefCountBase& ns, const Value& name)
                : Kind(MN_QName), Obj(&ns)
            {
                const Value::KindType kind = name.GetKind();
                Object* qn = name.value.VS._1.VObj;
                if ((UInt32)(kind - Value::kObject) <= 3 && qn && qn->GetTraits().TraitsType == 12 && qn->GetTraits().IsInstanceTraits())
                {
                    Instances::fl::QName* q = static_cast<Instances::fl::QName*>(qn);
                    Name.Assign(q->LocalName);
                    Obj.SetPtr(q->Ns);
                    Kind &= ~(MN_RTQName | MN_RTQNameL);
                }
                else
                {
                    Name.AssignUnsafe(name);
                    PostProcessName();
                }
            }

            class FlashUI
            {
            public:
                enum OutputMessageType { Output_Message = 0, Output_Warning = 1 };

                virtual ~FlashUI();
                virtual void Output(OutputMessageType type, const char* msg);
            };

            class ASMovieRootBase
            {
            public:
                virtual void Reserved00();

                void* unk008;
                void* unk010;
                void* unk018;
                void* unk020;
            };

            class MovieRoot : public ASMovieRootBase, public FlashUI
            {
            public:
                void GFxValue2ASValue(const GFx::Value& gfxVal, Value* pdestVal);
                ASStringManager* GetStringManager() const { return pStringManager; }
                VM* GetAVM() const { return pAVM; }

                unsigned __int64 unk030, unk038, unk040;
                VM* pAVM;
                unsigned __int64 unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8;
                unsigned __int64 unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108;
                unsigned __int64 unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168;
                unsigned __int64 unk170, unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8;
                unsigned __int64 unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228;
                unsigned __int64 unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288;
                unsigned __int64 unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8;
                unsigned __int64 unk2f0, unk2f8, unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338, unk340, unk348;
                unsigned __int64 unk350, unk358, unk360;
                ASStringManager* pStringManager;
            };
        }

        class MovieImpl
        {
        public:
            void* unk000;
            void* unk008;
            void* unk010;
            AS3::MovieRoot* pASMovieRoot;
        };
    }
}

extern "C" const char str_Property_0_already_exists_as_a_DisplayOb[];

class Scaleform::GFx::Value::ObjectInterface
{
public:
    virtual ~ObjectInterface();
    bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);

    MovieImpl* pMovieRoot;
};

using namespace Scaleform;
using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1420d05e0
bool Scaleform::GFx::Value::ObjectInterface::SetMember(void* pdata, const char* name, const Value& value, bool isdobj)
{
    AS3::Object* obj = static_cast<AS3::Object*>(pdata);
    AS3::MovieRoot* root = pMovieRoot->pASMovieRoot;
    // Q14: the string manager is read into a local before the VM pointer, and the name used in the warning is a
    // separate copy taken at entry (the formatter takes it by reference); both fix the entry load order and slots.
    ASStringManager* strings = root->GetStringManager();
    AS3::VM& vm = *root->GetAVM();
    const char* const memberName = name;

    AS3::Multiname mn(vm.GetPublicNamespace(), AS3::Value(ASString(strings->CreateStringNode(name))));
    if (AS3::IsDisplayObjectContainer(obj->GetTraits()))
    {
        GFx::DisplayObject* dobj = static_cast<AS3::Instances::fl_display::DisplayObject*>(obj)->pDispObj;
        DisplayObjContainer* container = dobj->IsDisplayObjContainer() ? static_cast<DisplayObjContainer*>(dobj) : 0;
        AS3::AvmDisplayObjContainer* avmContainer = AS3::ToAvmDisplayObjContainer(container);
        ASString propName(root->GetStringManager()->CreateStringNode(name));
        GFx::DisplayObject* child = avmContainer->GetDisplayObjContainer()->GetDisplayList().GetDisplayObjectByName(propName, true);
        if (child)
        {
            AS3::AvmDisplayObj* avmChild = AS3::ToAvmDisplayObj(child);
            avmChild->CreateASInstance(true);
            if (AS3::SPtr<AS3::Object>(avmChild->GetAS3Obj()))
            {
                String errMsg;
                Format(MsgFormat::Sink(errMsg), str_Property_0_already_exists_as_a_DisplayOb, memberName);
                root->Output(AS3::FlashUI::Output_Warning, errMsg.ToCStr());
                return false;
            }
        }
    }

    AS3::Value asval;
    root->GFxValue2ASValue(value, &asval);
    if (!obj->SetProperty(mn, asval))
    {
        if (vm.IsException())
            vm.OutputAndIgnoreException();
        return false;
    }
    return true;
}

// Q14: stand-in body of the library's out-of-line release, so the caller sees what it touches.
void AS3::Value::ReleaseInternal()
{
    switch (GetKind())
    {
    case kString:
        value.VS._1.VStr->Release();
        break;
    case 11:
        value.VS._1.VObj->Release();
        break;
    case kObject:
        if (value.VS._1.VObj)
            value.VS._1.VObj->Release();
        break;
    case 13:
        if (value.VS._1.VObj)
            value.VS._1.VObj->Release();
        break;
    case 14:
        if (value.VS._1.VObj)
            value.VS._1.VObj->Release();
        break;
    case kLastObject:
        if (value.VS._1.VObj)
            value.VS._1.VObj->Release();
        break;
    case 16:
        if (value.VS._2.VObj)
            value.VS._2.VObj->Release();
        break;
    case kLastClosure:
        if (value.VS._2.VObj)
            value.VS._2.VObj->Release();
        break;
    default:
        break;
    }
    Flags &= ~kKindMask;
    value.VS._1.VObj = 0;
    value.VS._2.VObj = 0;
}
// Q14: stand-in body of the library's string assignment, so the caller sees it only reads the string.
void AS3::Value::Assign(const ASString& v)
{
    Release();
    SetKind(kString);
    Flags &= ~kWeakRef;
    Bonus.pWeakProxy = 0;
    value = VU(v.GetNode());
    if (v.GetNode() == &v.GetNode()->pManager->NullStringNode)
        SetNull();
    else
        value.VS._1.VStr->AddRef();
}
