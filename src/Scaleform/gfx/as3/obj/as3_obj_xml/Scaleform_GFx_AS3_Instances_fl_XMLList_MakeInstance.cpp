#include "f4_common.h"
#include <new>

// Scaleform::GFx::AS3::Instances::fl::XMLList vftable (unnamed in the symbol map)
extern const void* const Scaleform_GFx_AS3_Instances_fl_XMLList_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* GetNode() const { return pNode; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASString GetNullString() { return ASString(&NullStringNode); }

            void* unk00[8];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };
    }

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        ArrayData() : ArrayDataBase<T, Allocator, SizePolicy>() {}

        void Append(const T* const other, UPInt count);
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        const T* GetDataPtr() const { return Data.Data; }
        void Append(const T* other, UPInt count) { Data.Append(other, count); }

        ArrayLH() : Data() {}

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    namespace GFx
    {
        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

                void Release()
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                const void* const* vfptr;
                void* unk08[3];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* p);
                SPtr& operator=(const Pickable<T>& v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();
                        pObject = v.GetPtr();
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class Value
            {
            public:
                unsigned GetKind() const { return Flags & 0x1F; }
                bool IsUndefined() const { return GetKind() == 0; }
                bool IsString() const { return GetKind() == 10; }
                const ASString& AsString() const { return reinterpret_cast<const ASString&>(p1); }

                unsigned Flags;
                void* Bonus;
                void* p1;
                void* p2;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            class Multiname
            {
            public:
                const Value& GetName() const { return Name; }
                int GetNsKind() const { return Kind & 3; }
                enum NsType { NS_Qualified = 0, NS_Runtime = 1, NS_Multi = 2, NS_Mask = 3 };
                NsType GetNsType() const { return static_cast<NsType>(Kind & NS_Mask); }
                bool IsQName() const
                {
                    switch (GetNsType())
                    {
                    case NS_Qualified:
                    case NS_Runtime:
                        return true;
                    default:
                        return false;
                    }
                }
                // GetNamespace: out of line and unnamed in the symbol map
                Instances::fl::Namespace& GetNamespace() const;

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            class StringManager
            {
            public:
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the URI and the prefix are reached here
                    class Namespace : public RefCountBaseGC<328>
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }
                        const Value& GetPrefix() const { return Prefix; }

                        void* unk28[2];
                        ASString Uri;
                        void* unk40;
                        Value Prefix;
                    };
                }
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            // stand-in: class traits keep the instance traits at 0xc8
            class ClassTraitsXMLList
            {
            public:
                InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                void* unk00[25];
                InstanceTraits::Traits* ITraits;
            };

            class XMLSupport
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void vf20();
                virtual void vf28();
                virtual void vf30();
                virtual void vf38();
                virtual void vf40();
                virtual void vf48();
                virtual void vf50();
                virtual void vf58();
                virtual ClassTraitsXMLList& GetClassTraitsXMLList() const;
                InstanceTraits::Traits& GetITraitsXMLList() const { return GetClassTraitsXMLList().GetInstanceTraits(); }
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                XMLSupport& GetXMLSupport() const { return *pXMLSupport; }
                Instances::fl::Namespace* GetDefXMLNamespace() const { return DefXMLNamespace.pObject; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* pXMLSupport;
                void* unk40[45];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                void* unk1b0[26];
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
            };

            // stand-in: traits keep the VM pointer at 0x80
            class Traits
            {
            public:
                void* Alloc() const;
                VM& GetVM() const { return *pVM; }

                void* unk00[16];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            // stand-in: the instance base; its constructor is out of line and the
            // derived constructor stores its own vftable by hand
            class Instance : public RefCountBaseGC<328>
            {
            public:
                Instance(InstanceTraits::Traits& t);

                InstanceTraits::Traits& GetInstanceTraits() const { return *pTraits; }
                VM& GetVM() const { return pTraits->GetVM(); }

                InstanceTraits::Traits* pTraits;
                void* unk30[2];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    public:
                        Object(InstanceTraits::Traits& t) : Instance(t) {}
                        // the derived class passes its vftable (unnamed in the symbol map)
                        Object(InstanceTraits::Traits& t, const void* const* vt) : Instance(t) { vfptr = vt; }
                    };

                    class XMLList;

                    // stand-in: vtable slot 26 returns the node kind
                    class XML
                    {
                    public:
                        enum Kind
                        {
                            kElement = 1
                        };

                        virtual void vf000();
                        virtual void vf008();
                        virtual void vf010();
                        virtual void vf018();
                        virtual void vf020();
                        virtual void vf028();
                        virtual void vf030();
                        virtual void vf038();
                        virtual void vf040();
                        virtual void vf048();
                        virtual void vf050();
                        virtual void vf058();
                        virtual void vf060();
                        virtual void vf068();
                        virtual void vf070();
                        virtual void vf078();
                        virtual void vf080();
                        virtual void vf088();
                        virtual void vf090();
                        virtual void vf098();
                        virtual void vf0a0();
                        virtual void vf0a8();
                        virtual void vf0b0();
                        virtual void vf0b8();
                        virtual void vf0c0();
                        virtual void vf0c8();
                        virtual Kind GetKind() const;
                        virtual void vf0d8();
                        virtual void vf0e0();
                        virtual void vf0e8();
                        virtual void vf0f0();
                        virtual void vf0f8();
                        virtual void vf100();
                        virtual void vf108();
                        virtual void vf110();
                        virtual void vf118();
                        virtual void CollectChildren(XMLList* list, int kind, const ASString* name);
                        virtual void vf128();
                        virtual void vf130();
                        virtual void vf138();
                        virtual void vf140();
                        virtual void vf148();
                        virtual void vf150();
                        virtual void vf158();
                        virtual void CollectAttributes(XMLList* list);
                        virtual void vf168();
                        virtual void vf170();
                        virtual void vf178();
                        virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* stop);

                        VM& GetVM() const { return pTraits->GetVM(); }


                        void* unk08[4];
                        Traits* pTraits;

                    };

                    class XMLList : public Object
                    {
                    public:
                        XMLList(InstanceTraits::Traits& t) : Object(t, Scaleform_GFx_AS3_Instances_fl_XMLList_vftable), TargetProperty(0)
                        {
                        }

                        void SetTargetProperty(const ASString& tprop)
                        {
                            if (TargetProperty)
                                TargetProperty->Release();
                            TargetProperty = tprop.GetNode();
                            TargetProperty->AddRef();
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t, Object& tobj, const ASString& tprop, Namespace& tns)
                        {
                            XMLList* p = new (t.Alloc()) XMLList(t);
                            p->TargetObject.SetPtr(&tobj);
                            p->SetTargetProperty(tprop);
                            p->TargetNamespace.SetPtr(&tns);
                            return Pickable<XMLList>(p);
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t)
                        {
                            return Pickable<XMLList>(new (t.Alloc()) XMLList(t));
                        }


                        Pickable<XMLList> MakeInstance(const Multiname& mn);
                        Namespace* FindNamespaceByURI(const ASString& uri) const;

                        Pickable<XMLList> MakeListX(InstanceTraits::Traits& itr)
                        {
                            if (TargetNamespace.GetPtr() && TargetObject.GetPtr() && TargetProperty)
                                return MakeInstance(itr, *TargetObject.GetPtr(), ASString(TargetProperty), *TargetNamespace.GetPtr());
                            return MakeInstance(itr);
                        }

                        SPtr<Object> TargetObject;
                        ASStringNode* TargetProperty;
                        SPtr<Namespace> TargetNamespace;
                        ArrayLH<SPtr<XML> > List;
                    };

                    // src: PC_PDB_2019 0x142197840
                    Pickable<XMLList> XMLList::MakeInstance(const Multiname& mn)
                    {
                        Pickable<XMLList> result(0);
                        if (mn.GetName().IsString())
                        {
                            Namespace* ns;
                            if (mn.IsQName() && mn.Obj.GetPtr())
                            {
                                ns = &mn.GetNamespace();
                                if (ns->GetPrefix().IsUndefined())
                                {
                                    Namespace* found = FindNamespaceByURI(ns->GetUri());
                                    if (found)
                                        ns = found;
                                }
                            }
                            else
                            {
                                ns = GetVM().GetDefXMLNamespace();
                                if (ns == 0)
                                    ns = &GetVM().GetPublicNamespace();
                                else
                                {
                                    if (ns->GetPrefix().IsUndefined())
                                    {
                                        Namespace* found = FindNamespaceByURI(ns->GetUri());
                                        if (found)
                                            ns = found;
                                    }
                                }
                            }
                            result = MakeInstance(GetInstanceTraits(), *this, ASString(mn.GetName().AsString()), *ns);
                        }
                        else
                            result = MakeListX(GetInstanceTraits());
                        return result;
                    }
                }
            }
        }
    }
}
