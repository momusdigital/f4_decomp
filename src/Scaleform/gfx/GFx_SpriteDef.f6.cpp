// Functions of Scaleform/gfx/GFx_SpriteDef in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <limits.h>
#include <intrin.h>

// @f4 0x142315960  Scaleform/gfx/GFx_SpriteDef.cpp:1108
#pragma push_macro("SF_MAX_UINT")
namespace ns_Scaleform_GFx_PlaceObject3Tag_Execute {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp, PlaceObject3Tag::Execute
// src: PC_PDB_2019 0x142315960

namespace Scaleform {

typedef unsigned int  UInt32;
typedef unsigned short UInt16;
typedef unsigned char UInt8;
typedef unsigned __int64 UPInt;

#define SF_MAX_UINT 0xFFFFFFFFu

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    void Scaleform_RefCountImpl_Release();
    void Release() { Scaleform_RefCountImpl_Release(); }
};

template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
};

namespace Render {

class FilterSet : public RefCountVImpl {};

class __declspec(align(16)) Cxform
{
public:
    float M[2][4];
    Cxform();
};

class __declspec(align(16)) Matrix2F
{
public:
    float M[2][4];
    Matrix2F() { SetIdentity(); }
    void SetIdentity()
    {
        M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
        M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0;
    }
};

} // Render

namespace GFx {

struct ResourceId
{
    UInt32 Id;
    ResourceId() : Id(0x40000) {}
};

struct CharPosInfoFlags
{
    UInt16 Flags;
    CharPosInfoFlags() : Flags(0) {}
};

class CharPosInfo
{
public:
    Render::Cxform          ColorTransform;
    Render::Matrix2F        Matrix_1;
    Ptr<Render::FilterSet>  pFilters;
    float                   Ratio;
    int                     Depth;
    ResourceId              CharacterId;
    const char*             ClassName;
    UInt16                  ClipDepth;
    CharPosInfoFlags        Flags;
    UInt8                   BlendMode;
    UInt8                   Visible;

    CharPosInfo()
    {
        Ratio       = 0.0f;
        Depth       = 0;
        ClipDepth   = 0;
        BlendMode   = 0;
        ClassName   = 0;
        Visible     = 1;
    }
};

struct ASStringManager;

struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    ASStringNode*       pLower;
    UInt32              RefCount;
    UInt32              HashFlags;
    unsigned            Size;

    void AddRef() { RefCount++; }
    void Release()
    {
        if (--RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode();
    }
    void Scaleform_GFx_ASStringNode_ReleaseNode();
};

struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0) : pNode(pnode) {}
    ASStringNodeHolder(const ASStringNodeHolder& other) : pNode(other.pNode) {}
    ASStringNode* pNode;
};

class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* pnode) : ASStringNodeHolder(pnode) {}
    ASConstString(const ASConstString& other) : ASStringNodeHolder(other) {}
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode) : ASConstString(pnode)
    {
        pNode->AddRef();
    }
    explicit ASString(const ASConstString& src) : ASConstString(src)
    {
        pNode->AddRef();
    }
    ASString(const ASString& src) : ASConstString(src)
    {
        pNode->AddRef();
    }
    ~ASString()
    {
        pNode->Release();
    }
};

struct ASStringManager
{
    char         pad[0x40];
    ASStringNode EmptyStringNode;

    ASStringNode* Scaleform_GFx_ASStringManager_CreateStringNode_char(const char* pstr);

    ASStringNode* GetEmptyStringNode()
    {
        return &EmptyStringNode;
    }
    ASString CreateEmptyString()
    {
        return ASString(GetEmptyStringNode());
    }
    ASString CreateString(const char* pstr)
    {
        return ASString(Scaleform_GFx_ASStringManager_CreateStringNode_char(pstr));
    }
};

class DisplayObjectBase;
class SwfEvent;
template<class T> class ArrayLH { public: T* Data; UPInt Size; };
class CharacterCreateInfo;

class InteractiveObject
{
public:
    virtual ~InteractiveObject();
    ASStringManager* Scaleform_GFx_InteractiveObject_GetStringManager() const;
    ASStringManager* GetStringManager() const { return Scaleform_GFx_InteractiveObject_GetStringManager(); }
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual DisplayObjectBase* AddDisplayObject(
        const CharPosInfo& pos,
        const ASString& name,
        const ArrayLH<SwfEvent*>* peventHandlers,
        const void* pinitSource,
        unsigned createFrame = SF_MAX_UINT,
        UInt32 addFlags = 0,
        CharacterCreateInfo* pcharCreateOverride = 0,
        InteractiveObject* origChar = 0);
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void CreateAndReplaceDisplayObject(const CharPosInfo& pos, const ASString& name, DisplayObjectBase** newChar);
};

class DisplayObjContainer : public InteractiveObject
{
public:
    void Scaleform_GFx_DisplayObjContainer_MoveDisplayObject(const CharPosInfo& pos);
    void MoveDisplayObject(const CharPosInfo& pos) { Scaleform_GFx_DisplayObjContainer_MoveDisplayObject(pos); }
};

class ExecuteTag
{
public:
    virtual ~ExecuteTag();
    virtual void e1();
    virtual void e2();
    virtual void e3();
    virtual void e4();
    virtual void e5();
    virtual void e6();
    virtual void e7();
};

class GFxPlaceObjectBase : public ExecuteTag
{
public:
    typedef ArrayLH<SwfEvent*> EventArrayType;

    enum PlaceActionType
    {
        Place_Add       = 0x00,
        Place_Move      = 0x01,
        Place_Replace   = 0x02
    };

    struct UnpackedData
    {
        CharPosInfo         Pos;
        EventArrayType*     pEventHandlers;
        const char*         Name;
        PlaceActionType     PlaceType;
    };

    virtual void Unpack(UnpackedData& data) = 0;
};

typedef GFxPlaceObjectBase PlaceObjectTag;

class PlaceObject3Tag : public GFxPlaceObjectBase
{
    UInt8* pData;
public:
    virtual void Unpack(PlaceObjectTag::UnpackedData& data);
    virtual void Execute(DisplayObjContainer* m);
};

void PlaceObject3Tag::Execute(DisplayObjContainer* m)
{
    PlaceObjectTag::UnpackedData data;
    Unpack(data);
    switch (data.PlaceType)
    {
    case PlaceObjectTag::Place_Add:
        {
            ASStringManager* psm = m->GetStringManager();
            ASString       sname((data.Name == 0) ?
                psm->CreateEmptyString() : psm->CreateString(data.Name));
            m->AddDisplayObject
                (data.Pos, sname, data.pEventHandlers, 0,
                 SF_MAX_UINT, 4);
        }
        break;

    case PlaceObjectTag::Place_Move:
        m->MoveDisplayObject(data.Pos);
        break;

    case PlaceObjectTag::Place_Replace:
        {
            ASStringManager* psm = m->GetStringManager();
            ASString       sname((data.Name == 0) ? psm->CreateEmptyString() : psm->CreateString(data.Name));
            DisplayObjectBase*  newChar;
            m->CreateAndReplaceDisplayObject(data.Pos, sname, &newChar);
        }
        break;
    }
}

}}
}   // namespace ns_Scaleform_GFx_PlaceObject3Tag_Execute
#pragma pop_macro("SF_MAX_UINT")

// @f4 0x142315bc0  Scaleform/gfx/GFx_SpriteDef.cpp:594
namespace ns_Scaleform_GFx_PlaceObjectTag_Execute {
// src: PC_PDB_2019 0x142315bc0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    class ArrayDefaultPolicy;
    template <class T, int Id, class Policy> class ArrayLH;

    // src: PDB 1.10.155 (slot 0, Release)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void Scaleform_RefCountImpl_Release();   // RefCountImpl::Release (src: PDB 1.10.155)

        uint8_t unknown008[0x8];
    };

    // src: PDB 1.10.155 (member, constructor, destructor)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Scaleform_RefCountImpl_Release();
            }
        }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enum value)
        enum BlendMode
        {
            Blend_None = 0
        };

        // src: PDB 1.10.155 (member, constructor)
        class Cxform
        {
        public:
            Cxform();

            float M[2][4];
        };

        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity)
        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
            }
        };

        // src: PDB 1.10.155 (base)
        class FilterSet : public RefCountImpl
        {
        };
    }

    namespace GFx
    {
        class SwfEvent;
        struct CharacterCreateInfo;
        class Sprite;
        class DisplayObjContainer;

        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            uint8_t unknown000[0x18];
            unsigned long RefCount;
            uint8_t unknown01c[0x8];
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, constructor, destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (member, GetEmptyStringNode, CreateEmptyString)
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
            ASString CreateEmptyString() { return ASString(GetEmptyStringNode()); }

            uint8_t unknown000[0x40];
            ASStringNode EmptyStringNode;
        };

        // src: PDB 1.10.155 (member, constructor, InvalidId)
        class ResourceId
        {
        public:
            enum IdTypeConstants
            {
                InvalidId = 0x40000
            };

            ResourceId() : Id(InvalidId) {}

            unsigned long Id;
        };

        // src: PDB 1.10.155 (member, constructor)
        struct CharPosInfoFlags
        {
            CharPosInfoFlags() : Flags(0) {}

            unsigned short Flags;
        };

        // src: PDB 1.10.155 (members, constructor)
        class CharPosInfo
        {
        public:
            CharPosInfo()
            {
                Ratio = 0.0f;
                Depth = 0;
                ClipDepth = 0;
                BlendMode = Render::Blend_None;
                ClassName = 0;
                Visible = 1;
            }

            Render::Cxform ColorTransform;
            Render::Matrix2x4<float> Matrix_1;
            Ptr<Render::FilterSet> pFilters;
            float Ratio;
            int Depth;
            ResourceId CharacterId;
            const char* ClassName;
            unsigned short ClipDepth;
            CharPosInfoFlags Flags;
            unsigned char BlendMode;
            unsigned char Visible;
        };

        // src: PDB 1.10.155 (slots, CharToSprite_Unsafe)
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();

            Sprite* CharToSprite_Unsafe();
        };

        // src: PDB 1.10.155 (base, slots)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
        };

        // src: PDB 1.10.155 (base, slots, GetStringManager)
        class InteractiveObject : public DisplayObject
        {
        public:
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual void unknown2c8();
            virtual void unknown2d0();
            virtual void unknown2d8();
            virtual void unknown2e0();
            virtual void unknown2e8();
            virtual void unknown2f0();
            virtual void unknown2f8();
            virtual void unknown300();
            virtual void unknown308();
            virtual void unknown310();
            virtual void unknown318();
            virtual void unknown320();
            virtual void unknown328();
            virtual void unknown330();
            virtual void unknown338();
            virtual void unknown340();
            virtual void unknown348();
            virtual void unknown350();
            virtual void unknown358();
            virtual void unknown360();
            virtual void unknown368();
            virtual void unknown370();
            virtual void unknown378();
            virtual void unknown380();
            virtual void unknown388();
            virtual void unknown390();
            virtual void unknown398();
            virtual void unknown3a0();
            virtual void unknown3a8();

            ASStringManager* GetStringManager() const;
        };

        // src: PDB 1.10.155 (base, slot 118)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            virtual DisplayObjectBase* AddDisplayObject(const CharPosInfo& pos, const ASString& name,
                                                        const ArrayLH<SwfEvent*, 260, ArrayDefaultPolicy>* eventHandlers,
                                                        const void* initSource, unsigned int createFrame = UINT_MAX,
                                                        unsigned long addFlags = 0, CharacterCreateInfo* pcharCreateOverride = 0,
                                                        InteractiveObject* origChar = 0);
        };

        // src: PDB 1.10.155 (base, AddDisplayObject)
        class Sprite : public DisplayObjContainer
        {
        public:
            virtual DisplayObjectBase* AddDisplayObject(const CharPosInfo& pos, const ASString& name,
                                                        const ArrayLH<SwfEvent*, 260, ArrayDefaultPolicy>* eventHandlers,
                                                        const void* initSource, unsigned int createFrame = UINT_MAX,
                                                        unsigned long addFlags = 0, CharacterCreateInfo* pcharCreateOverride = 0,
                                                        InteractiveObject* origChar = 0);
        };

        // the caller has checked that this is a sprite
        inline Sprite* DisplayObjectBase::CharToSprite_Unsafe()
        {
            return static_cast<Sprite*>(this);
        }

        // src: PDB 1.10.155 (slots, Execute)
        class ExecuteTag
        {
        public:
            virtual ~ExecuteTag();
            virtual void Execute(DisplayObjContainer* m);
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
        };

        // src: PDB 1.10.155 (base, UnpackedData, Unpack)
        class GFxPlaceObjectBase : public ExecuteTag
        {
        public:
            struct UnpackedData
            {
                CharPosInfo Pos;
                uint8_t unknown070[0x20];
            };

            virtual void Unpack(UnpackedData& data) = 0;
        };

        // src: PDB 1.10.155 (base, Execute, Unpack)
        class PlaceObjectTag : public GFxPlaceObjectBase
        {
        public:
            virtual void Execute(DisplayObjContainer* m);
            virtual void Unpack(UnpackedData& data);
        };

        void PlaceObjectTag::Execute(DisplayObjContainer* m)
        {
            UnpackedData data;
            Unpack(data);
            ASStringManager* stringManager = m->GetStringManager();
            // 4: the display list's place-object flag
            m->CharToSprite_Unsafe()->AddDisplayObject(data.Pos, stringManager->CreateEmptyString(), 0, 0, UINT_MAX, 4);
        }
    }
}
}   // namespace ns_Scaleform_GFx_PlaceObjectTag_Execute

// @f4 0x142315df0  Scaleform/gfx/GFx_SpriteDef.cpp:777
#pragma push_macro("SF_MAX_UINT")
namespace ns_Scaleform_GFx_PlaceObject2Tag_ExecuteBase {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp, PlaceObject2Tag::ExecuteBase
// src: PC_PDB_2019 0x142315df0

namespace Scaleform {

typedef unsigned int  UInt32;
typedef unsigned short UInt16;
typedef unsigned char UInt8;
typedef unsigned __int64 UPInt;

#define SF_MAX_UINT 0xFFFFFFFFu

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    void Scaleform_RefCountImpl_Release();
    void Release() { Scaleform_RefCountImpl_Release(); }
};

template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
};

namespace Render {

class FilterSet : public RefCountVImpl {};

class __declspec(align(16)) Cxform
{
public:
    float M[2][4];
    Cxform();
};

class __declspec(align(16)) Matrix2F
{
public:
    float M[2][4];
    Matrix2F() { SetIdentity(); }
    void SetIdentity()
    {
        M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
        M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0;
    }
};

} // Render

namespace GFx {

struct ResourceId
{
    UInt32 Id;
    ResourceId() : Id(0x40000) {}
};

struct CharPosInfoFlags
{
    UInt16 Flags;
    CharPosInfoFlags() : Flags(0) {}
};

class CharPosInfo
{
public:
    Render::Cxform          ColorTransform;
    Render::Matrix2F        Matrix_1;
    Ptr<Render::FilterSet>  pFilters;
    float                   Ratio;
    int                     Depth;
    ResourceId              CharacterId;
    const char*             ClassName;
    UInt16                  ClipDepth;
    CharPosInfoFlags        Flags;
    UInt8                   BlendMode;
    UInt8                   Visible;

    CharPosInfo()
    {
        Ratio       = 0.0f;
        Depth       = 0;
        ClipDepth   = 0;
        BlendMode   = 0;
        ClassName   = 0;
        Visible     = 1;
    }
};

struct ASStringManager;

struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    ASStringNode*       pLower;
    UInt32              RefCount;
    UInt32              HashFlags;
    unsigned            Size;

    void AddRef() { RefCount++; }
    void Release()
    {
        if (--RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode();
    }
    void Scaleform_GFx_ASStringNode_ReleaseNode();
};

struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0) : pNode(pnode) {}
    ASStringNodeHolder(const ASStringNodeHolder& other) : pNode(other.pNode) {}
    ASStringNode* pNode;
};

class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* pnode) : ASStringNodeHolder(pnode) {}
    ASConstString(const ASConstString& other) : ASStringNodeHolder(other) {}
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode) : ASConstString(pnode)
    {
        pNode->AddRef();
    }
    explicit ASString(const ASConstString& src) : ASConstString(src)
    {
        pNode->AddRef();
    }
    ASString(const ASString& src) : ASConstString(src)
    {
        pNode->AddRef();
    }
    ~ASString()
    {
        pNode->Release();
    }
};

struct ASStringManager
{
    char         pad[0x40];
    ASStringNode EmptyStringNode;

    ASStringNode* Scaleform_GFx_ASStringManager_CreateStringNode_char(const char* pstr);

    ASStringNode* GetEmptyStringNode()
    {
        return &EmptyStringNode;
    }
    ASString CreateEmptyString()
    {
        return ASString(GetEmptyStringNode());
    }
    ASString CreateString(const char* pstr)
    {
        return ASString(Scaleform_GFx_ASStringManager_CreateStringNode_char(pstr));
    }
};

class DisplayObjectBase;
class SwfEvent;
template<class T> class ArrayLH { public: T* Data; UPInt Size; };
class CharacterCreateInfo;

class InteractiveObject
{
public:
    virtual ~InteractiveObject();
    ASStringManager* Scaleform_GFx_InteractiveObject_GetStringManager() const;
    ASStringManager* GetStringManager() const { return Scaleform_GFx_InteractiveObject_GetStringManager(); }
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual DisplayObjectBase* AddDisplayObject(
        const CharPosInfo& pos,
        const ASString& name,
        const ArrayLH<SwfEvent*>* peventHandlers,
        const void* pinitSource,
        unsigned createFrame = SF_MAX_UINT,
        UInt32 addFlags = 0,
        CharacterCreateInfo* pcharCreateOverride = 0,
        InteractiveObject* origChar = 0);
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void CreateAndReplaceDisplayObject(const CharPosInfo& pos, const ASString& name, DisplayObjectBase** newChar);
};

class DisplayObjContainer : public InteractiveObject
{
public:
    void Scaleform_GFx_DisplayObjContainer_MoveDisplayObject(const CharPosInfo& pos);
    void MoveDisplayObject(const CharPosInfo& pos) { Scaleform_GFx_DisplayObjContainer_MoveDisplayObject(pos); }
};

class ExecuteTag
{
public:
    virtual ~ExecuteTag();
};

class GFxPlaceObjectBase : public ExecuteTag
{
public:
    typedef ArrayLH<SwfEvent*> EventArrayType;

    enum PlaceActionType
    {
        Place_Add       = 0x00,
        Place_Move      = 0x01,
        Place_Replace   = 0x02
    };

    struct UnpackedData
    {
        CharPosInfo         Pos;
        EventArrayType*     pEventHandlers;
        const char*         Name;
        PlaceActionType     PlaceType;
    };
};

typedef GFxPlaceObjectBase PlaceObjectTag;

class PlaceObject2Tag : public GFxPlaceObjectBase
{
    UInt8* pData;
protected:
    void Scaleform_GFx_PlaceObject2Tag_UnpackBase(PlaceObjectTag::UnpackedData& data, UInt8 version);
    void UnpackBase(PlaceObjectTag::UnpackedData& data, UInt8 version) { Scaleform_GFx_PlaceObject2Tag_UnpackBase(data, version); }
    void ExecuteBase(DisplayObjContainer* m, UInt8 version);
};

void PlaceObject2Tag::ExecuteBase(DisplayObjContainer* m, UInt8 version)
{
    PlaceObjectTag::UnpackedData data;
    UnpackBase(data, version);
    switch (data.PlaceType)
    {
    case PlaceObjectTag::Place_Add:
        {
            ASStringManager* psm = m->GetStringManager();
            ASString       sname((data.Name == 0) ?
                psm->CreateEmptyString() : psm->CreateString(data.Name));
            m->AddDisplayObject
                (data.Pos, sname, data.pEventHandlers, 0,
                 SF_MAX_UINT, 4);
        }
        break;

    case PlaceObjectTag::Place_Move:
        m->MoveDisplayObject(data.Pos);
        break;

    case PlaceObjectTag::Place_Replace:
        {
            ASStringManager* psm = m->GetStringManager();
            ASString       sname((data.Name == 0) ? psm->CreateEmptyString() : psm->CreateString(data.Name));
            DisplayObjectBase*  newChar;
            m->CreateAndReplaceDisplayObject(data.Pos, sname, &newChar);
        }
        break;
    }
}

}}


}   // namespace ns_Scaleform_GFx_PlaceObject2Tag_ExecuteBase
#pragma pop_macro("SF_MAX_UINT")

// @f4 0x142316030  Scaleform/gfx/GFx_SpriteDef.cpp:282
#pragma push_macro("SF_MAX_UINT")
namespace ns_Scaleform_GFx_TimelineSnapshot_ExecuteSnapshot {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp, TimelineSnapshot::ExecuteSnapshot
// src: PC_PDB_2019 0x142316030

namespace Scaleform {

typedef unsigned int  UInt32;
typedef unsigned short UInt16;
typedef unsigned char UInt8;
typedef unsigned __int64 UPInt;

#define SF_MAX_UINT 0xFFFFFFFFu

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    void Scaleform_RefCountImpl_Release();
    void Release() { Scaleform_RefCountImpl_Release(); }
};

template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
};

namespace Render {

class FilterSet : public RefCountVImpl {};

class __declspec(align(16)) Cxform
{
public:
    float M[2][4];
    Cxform();
};

class __declspec(align(16)) Matrix2F
{
public:
    float M[2][4];
    Matrix2F() { SetIdentity(); }
    void SetIdentity()
    {
        M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
        M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0;
    }
};

} // Render

namespace GFx {

class ResourceId
{
    UInt32 Id;
public:
    enum IdTypeConstants
    {
        IdType_Bit_TypeShift = 18,
        InvalidId            = (1 << IdType_Bit_TypeShift) | 0x00000
    };
    inline explicit ResourceId()                         { Id = InvalidId; }
    inline explicit ResourceId(UInt32 resId)             { Id = resId; }
    inline ResourceId(const ResourceId& src)             { Id = src.Id; }
    inline ResourceId operator = (const ResourceId& src) { Id = src.Id; return *this; }
};

struct CharPosInfoFlags
{
    UInt16 Flags;
    CharPosInfoFlags() : Flags(0) {}
};

class CharPosInfo
{
public:
    Render::Cxform          ColorTransform;
    Render::Matrix2F        Matrix_1;
    Ptr<Render::FilterSet>  pFilters;
    float                   Ratio;
    int                     Depth;
    ResourceId              CharacterId;
    const char*             ClassName;
    UInt16                  ClipDepth;
    CharPosInfoFlags        Flags;
    UInt8                   BlendMode;
    UInt8                   Visible;

    CharPosInfo()
    {
        Ratio       = 0.0f;
        Depth       = 0;
        ClipDepth   = 0;
        BlendMode   = 0;
        ClassName   = 0;
        Visible     = 1;
    }
};

struct ASStringManager;

struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    ASStringNode*       pLower;
    UInt32              RefCount;
    UInt32              HashFlags;
    unsigned            Size;

    void AddRef() { RefCount++; }
    void Release()
    {
        if (--RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode();
    }
    void Scaleform_GFx_ASStringNode_ReleaseNode();
};

struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0) : pNode(pnode) {}
    ASStringNodeHolder(const ASStringNodeHolder& other) : pNode(other.pNode) {}
    ASStringNode* pNode;
};

class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* pnode) : ASStringNodeHolder(pnode) {}
    ASConstString(const ASConstString& other) : ASStringNodeHolder(other) {}
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode) : ASConstString(pnode)
    {
        pNode->AddRef();
    }
    explicit ASString(const ASConstString& src) : ASConstString(src)
    {
        pNode->AddRef();
    }
    ASString(const ASString& src) : ASConstString(src)
    {
        pNode->AddRef();
    }
    ~ASString()
    {
        pNode->Release();
    }
};

struct ASStringManager
{
    char         pad[0x40];
    ASStringNode EmptyStringNode;

    ASStringNode* Scaleform_GFx_ASStringManager_CreateStringNode_char(const char* pstr);

    ASStringNode* GetEmptyStringNode()
    {
        return &EmptyStringNode;
    }
    ASString CreateEmptyString()
    {
        return ASString(GetEmptyStringNode());
    }
    ASString CreateString(const char* pstr)
    {
        return ASString(Scaleform_GFx_ASStringManager_CreateStringNode_char(pstr));
    }
};

class DisplayObjectBase;
class SwfEvent;
template<class T> class ArrayLH { public: T* Data; UPInt Size; };
class CharacterCreateInfo;

class InteractiveObject
{
public:
    virtual ~InteractiveObject();
    ASStringManager* Scaleform_GFx_InteractiveObject_GetStringManager() const;
    ASStringManager* GetStringManager() const { return Scaleform_GFx_InteractiveObject_GetStringManager(); }
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual DisplayObjectBase* AddDisplayObject(
        const CharPosInfo& pos,
        const ASString& name,
        const ArrayLH<SwfEvent*>* peventHandlers,
        const void* pinitSource,
        unsigned createFrame = SF_MAX_UINT,
        UInt32 addFlags = 0,
        CharacterCreateInfo* pcharCreateOverride = 0,
        InteractiveObject* origChar = 0);
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void CreateAndReplaceDisplayObject(const CharPosInfo& pos, const ASString& name, DisplayObjectBase** newChar);
};

class DisplayObjContainer : public InteractiveObject
{
public:
    void Scaleform_GFx_DisplayObjContainer_MoveDisplayObject(const CharPosInfo& pos);
    void MoveDisplayObject(const CharPosInfo& pos) { Scaleform_GFx_DisplayObjContainer_MoveDisplayObject(pos); }
    void RemoveDisplayObject(int depth, ResourceId id);
};

class ExecuteTag
{
public:
    virtual ~ExecuteTag();
    virtual void e1();
    virtual void e2();
    virtual void e3();
    virtual void e4();
    virtual void e5();
    virtual void e6();
    virtual void e7();
};

class GFxPlaceObjectBase : public ExecuteTag
{
public:
    typedef ArrayLH<SwfEvent*> EventArrayType;

    enum PlaceActionType
    {
        Place_Add       = 0x00,
        Place_Move      = 0x01,
        Place_Replace   = 0x02
    };

    struct UnpackedData
    {
        CharPosInfo         Pos;
        EventArrayType*     pEventHandlers;
        const char*         Name;
        PlaceActionType     PlaceType;
    };

    virtual void Unpack(UnpackedData& data) = 0;
};

typedef GFxPlaceObjectBase PlaceObjectTag;

class DisplayList
{
public:
    enum
    {
        Flags_DeadOnArrival = 0x2,
        Flags_PlaceObject   = 0x4
    };
};

template<class T> class ListNode
{
public:
    T* pPrev;
    T* pNext;
};

template<class T> class List
{
public:
    ListNode<T> Root;
    bool IsEmpty() const { return Root.pNext == (const T*)&Root; }
    bool IsFirst(const T* p) const { return p == Root.pNext; }
    bool IsLast(const T* p) const { return p == Root.pPrev; }
    const T* GetFirst() const { return Root.pNext; }
    const T* GetNext(const T* p) const { return p->pNext; }
};

class TimelineSnapshot
{
public:
    enum PlaceType
    {
        Place_Add       = PlaceObjectTag::Place_Add,
        Place_Move      = PlaceObjectTag::Place_Move,
        Place_Replace   = PlaceObjectTag::Place_Replace,
        Place_Remove,
        Place_RemoveAndAdd,

        Place_Unknown = 255
    };
    enum FlagsType
    {
        Flags_NoReplaceAllowed = 0x1,
        Flags_DeadOnArrival    = 0x2
    };
    struct SourceTags
    {
        GFxPlaceObjectBase*         pMainTag;
        GFxPlaceObjectBase*         pMatrixTag;
        GFxPlaceObjectBase*         pCxFormTag;
        GFxPlaceObjectBase*         pFiltersTag;
        GFxPlaceObjectBase*         pBlendModeTag;
        GFxPlaceObjectBase*         pDepthTag;
        GFxPlaceObjectBase*         pClipDepthTag;
        GFxPlaceObjectBase*         pRatioTag;
        GFxPlaceObjectBase*         pCharIdTag;
        GFxPlaceObjectBase*         pClassNameTag;
        void Scaleform_GFx_TimelineSnapshot_SourceTags_Unpack(GFxPlaceObjectBase::UnpackedData& data) const;
        void Unpack(GFxPlaceObjectBase::UnpackedData& data) const { Scaleform_GFx_TimelineSnapshot_SourceTags_Unpack(data); }
    };
    struct SnapshotElement : public ListNode<SnapshotElement>
    {
        unsigned                    CreateFrame;
        int                         Depth;
        SourceTags                  Tags;
        UInt8                       PlaceType;
        UInt8                       Flags;
    };

    char                                pad0[0x48];
    List<SnapshotElement>               SnapshotList;

    void ExecuteSnapshot(DisplayObjContainer* pdispObj);
};

void TimelineSnapshot::ExecuteSnapshot(DisplayObjContainer* pdispObj)
{
    if (!SnapshotList.IsEmpty())
    {
        const TimelineSnapshot::SnapshotElement* pe;
        for(pe = SnapshotList.GetFirst(); ;
            pe = SnapshotList.GetNext(pe))
        {
            const TimelineSnapshot::SnapshotElement& e = *pe;

            // [PPS] Place_Add/Move/Replace are always PlaceObject types?

            switch(e.PlaceType)
            {
            case TimelineSnapshot::Place_Add:
                {
                    GFxPlaceObjectBase::UnpackedData data;
                    e.Tags.Unpack(data);

                    ASStringManager *psm = pdispObj->GetStringManager();
                    ASString       sname((data.Name == NULL) ?
                        psm->CreateEmptyString() : psm->CreateString(data.Name));
                    UInt32 flags = DisplayList::Flags_PlaceObject;
                    if (e.Flags & TimelineSnapshot::Flags_DeadOnArrival)
                        flags |= DisplayList::Flags_DeadOnArrival;
                    pdispObj->AddDisplayObject(
                        data.Pos, sname, data.pEventHandlers, 0,
                        e.CreateFrame, flags);
                }
                break;
            case TimelineSnapshot::Place_Move:
                {
                    GFxPlaceObjectBase::UnpackedData data;
                    e.Tags.Unpack(data);

                    pdispObj->MoveDisplayObject(data.Pos);
                }
                break;
            case TimelineSnapshot::Place_Replace:
                {
                    GFxPlaceObjectBase::UnpackedData data;
                    e.Tags.Unpack(data);

                    ASStringManager *psm = pdispObj->GetStringManager();
                    ASString       sname((data.Name == NULL) ? psm->CreateEmptyString() : psm->CreateString(data.Name));
                    DisplayObjectBase*  newChar;
                    pdispObj->CreateAndReplaceDisplayObject(data.Pos, sname, &newChar);
                }
                break;
            case TimelineSnapshot::Place_Remove:
                {
                    //RemoveDisplayObject(e.Depth, pos.CharacterId);
                    pdispObj->RemoveDisplayObject(e.Depth, ResourceId());  // [PPS] RemoveObjectTag/2 does not store char id
                }
                break;
            }

            if (SnapshotList.IsLast(pe))
                break;
        }
    }
}

}}
}   // namespace ns_Scaleform_GFx_TimelineSnapshot_ExecuteSnapshot
#pragma pop_macro("SF_MAX_UINT")

// @f4 0x142316c90  Scaleform/gfx/GFx_SpriteDef.cpp:94
namespace ns_Scaleform_GFx_SpriteDef_Read {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp, SpriteDef::Read
// src: PC_PDB_2019 0x142316c90

namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char  UByte;
typedef unsigned short UInt16;
typedef unsigned int   UInt32;

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void  Slot1() {}
    virtual void  Slot2() {}
    virtual void  Slot3() {}
    virtual void  Slot4() {}
    virtual void  Slot5() {}
    virtual void  Slot6() {}
    virtual void  Slot7() {}
    virtual void  Slot8() {}
    virtual void  Slot9() {}
    virtual void* Alloc(size_t size, void* info);
    virtual void  Slot11() {}
    virtual void  Free(void* p);
};

class String
{
public:
    struct DataDesc
    {
        size_t Size;
        long   RefCount;
        char   Data[1];
    };
    String(const char* s);
    String(const String& src);
    ~String()
    {
        DataDesc* d = (DataDesc*)((UPInt)HeapTypeBits & ~(UPInt)3);
        if (_InterlockedDecrement(&d->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(d);
    }
    const char* ToCStr() const
    {
        return ((DataDesc*)((UPInt)HeapTypeBits & ~(UPInt)3))->Data;
    }
    UPInt HeapTypeBits;
};

struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorLH {};

template <class T, class A, class P>
class ArrayData
{
public:
    T*    Data;
    UPInt Size;
    UPInt Policy;
    void Resize(UPInt newSize);
};

template <class T, int SID, class P>
class ArrayLH
{
public:
    ArrayData<T, AllocatorLH<T, SID>, P> Data;
    UPInt GetSize() const { return Data.Size; }
    void Resize(UPInt newSize) { Data.Resize(newSize); }
};

namespace GFx {

enum TagType { Tag_EndFrame = 1 };

struct TagInfo
{
    TagType TagType;
    int     TagOffset;
    int     TagLength;
    int     TagDataOffset;
};

template<class T> class LogBase {
public:
    void LogParse(const char* pfmt, ...) const;
    void LogError(const char* pfmt, ...) const;
};

class LoadProcess;

class Stream : public LogBase<Stream>
{
public:
    char     pad0[0x29];
    UByte    UnusedBits;
    char     pad1[0x4c - 0x2a];
    unsigned Pos;
    unsigned DataSize;
    unsigned FilePos;
    char     pad2[4];
    UByte*   pBuffer;

    void Align() { UnusedBits = 0; }
private:
    bool PopulateBuffer(int size);
public:
    bool EnsureBufferSize(int size)
    {
        Align();
        if (((int)DataSize - (int)Pos) < size)
            return PopulateBuffer(size);
        return true;
    }
    UInt16 ReadU16()
    {
        EnsureBufferSize(sizeof(UInt16));
        UInt16 val = (UInt16(pBuffer[Pos])) | (UInt16(pBuffer[Pos + 1] << 8));
        Pos += sizeof(UInt16);
        return val;
    }
    int Tell() { return FilePos - DataSize + Pos; }
    int GetTagEndPosition();
    TagType OpenTag(TagInfo* ptagInfo);
    void CloseTag();
};

class ResourceId
{
    UInt32 Id;
public:
    ResourceId(const ResourceId& s) { Id = s.Id; }
    unsigned GetIdIndex() const { return Id & 0xFFFF; }
};

class ProgressHandler
{
public:
    struct TagInfo
    {
        String  FileUrl;
        int     TagType;
        int     TagOffset;
        int     TagLength;
        int     TagDataOffset;
        TagInfo(const String& fileUrl, int tagType, int tagOffset, int tagLength, int tagDataOffset)
            : FileUrl(fileUrl), TagType(tagType), TagOffset(tagOffset),
              TagLength(tagLength), TagDataOffset(tagDataOffset) {}
    };
    virtual ~ProgressHandler();
    virtual void ProgressUpdate(const void* info);
    virtual void LoadTagUpdate(const TagInfo& info, bool calledFromDefSprite);
};

template<class C> class Ptr
{
public:
    C* pObject;
    C* operator -> () const { return pObject; }
    operator C* () const { return pObject; }
};

struct LoadStates
{
    char pad[0x28];
    Ptr<ProgressHandler> pProgressHandler;
};

struct LoadTaskData
{
    char   pad[0x48];
    String FileURL;
    const char* GetFileURL() const { return FileURL.ToCStr(); }
};

typedef void (*TagLoaderFunctionType)(LoadProcess* p, const TagInfo& tagInfo);

extern TagLoaderFunctionType Scaleform_GFx_SWF_TagLoaderTable[];
extern TagLoaderFunctionType Scaleform_GFx_GFx_GFX_TagLoaderTable[];

enum { Tag_SWF_TagTableEnd = 92, Tag_GFX_TagTableBegin = 1000, Tag_GFX_TagTableEnd = 1010 };

class TimelineIODef;
class SpriteDef;

class LoadProcess
{
public:
    enum LoadStateType { LS_LoadingRoot = 0, LS_LoadingSprite = 1 };
    char     pad0[0x18];
    LoadStates* pLoadStates;
    char     pad1[0x38 - 0x20];
    LoadTaskData* pLoadData;
    char     pad2[0x50 - 0x40];
    char     ProcessInfoStream[0x3b8 - 0x50];
    LoadStateType LoadState;
    char     pad3[4];
    TimelineIODef* pTimelineDef;
    ArrayLH<void*, 32, ArrayDefaultPolicy> FrameTagsA[2];
    ArrayLH<void*, 32, ArrayDefaultPolicy> InitActionTags;
    char     pad4[0x418 - 0x410];
    Stream*  pAltStream;

    Stream* GetStream() { return !pAltStream ? reinterpret_cast<Stream*>(ProcessInfoStream) : pAltStream; }
    const char* GetFileURL() const { return pLoadData->GetFileURL(); }
    void EnterSpriteDef(TimelineIODef* psprite)
    {
        LoadState    = LS_LoadingSprite;
        pTimelineDef = psprite;
    }
    void LeaveSpriteDef()
    {
        LoadState    = LS_LoadingRoot;
        pTimelineDef = 0;
    }
    bool FrameTagsAvailable() const
    {
        return (FrameTagsA[LoadState].GetSize() > 0) ||
               ((LoadState == LS_LoadingRoot) && (InitActionTags.GetSize() > 0));
    }
    void CommitFrameTags();
    void ReportProgress(const String& fileURL, const TagInfo& tagInfo, bool calledFromDefSprite)
    {
        if (pLoadStates->pProgressHandler)
            pLoadStates->pProgressHandler->LoadTagUpdate(
                ProgressHandler::TagInfo(fileURL,tagInfo.TagType,tagInfo.TagOffset,
                                         tagInfo.TagLength, tagInfo.TagDataOffset),
                calledFromDefSprite);
    }
    typedef TagLoaderFunctionType LoaderFunction;
    static bool GetTagLoader(unsigned tagType, LoaderFunction* plf)
    {
        if (tagType < Tag_SWF_TagTableEnd)
            *plf = Scaleform_GFx_SWF_TagLoaderTable[tagType];
        else if ((tagType >= Tag_GFX_TagTableBegin) && (tagType < Tag_GFX_TagTableEnd))
            *plf = Scaleform_GFx_GFx_GFX_TagLoaderTable[tagType - Tag_GFX_TagTableBegin];
        else
            *plf = 0;
        return (*plf) ? 1 : 0;
    }
};

class TimelineDef
{
public:
    struct Frame { char pad[0x108]; };
};

class SpriteDef
{
public:
    char pad0[0x30];
    int  FrameCount;
    int  LoadingFrame;
    ArrayLH<TimelineDef::Frame, 264, ArrayDefaultPolicy> Playlist;
    void Read(LoadProcess* p, ResourceId charId);
};

void SpriteDef::Read(LoadProcess* p, ResourceId charId)
{
    Stream*  pin     = p->GetStream();
    UInt32      tagEnd = pin->GetTagEndPosition();

    p->EnterSpriteDef((TimelineIODef*)this);

    FrameCount = pin->ReadU16();
    if (FrameCount < 1)
        FrameCount = 1;
    Playlist.Resize(FrameCount);

    pin->LogParse("  frames = %d\n", FrameCount);

    LoadingFrame = 0;

    while ((UInt32) pin->Tell() < tagEnd)
    {
        TagInfo  tagInfo;
        TagType  tagType = pin->OpenTag(&tagInfo);
        LoadProcess::LoaderFunction lf = 0;

        p->ReportProgress(p->GetFileURL(), tagInfo, true);

        if (tagType == Tag_EndFrame)
        {
            if (LoadingFrame == (int)Playlist.GetSize())
            {
                Playlist.Resize(Playlist.GetSize()+1);
                pin->LogError("An extra frame is found for sprite id = %d, framecnt = %d, actual frames = %d",
                    (int)charId.GetIdIndex(), (int)FrameCount, (int)LoadingFrame+1);
            }

            p->CommitFrameTags();

            pin->LogParse("  ShowFrame (sprite, char id = %d)\n", charId.GetIdIndex());
            LoadingFrame++;
        }
        else if (LoadProcess::GetTagLoader(tagType, &lf))
        {
            (*lf)(p, tagInfo);
        }
        else
        {
            pin->LogParse("*** no tag loader for type %d\n", tagType);
        }

        pin->CloseTag();
    }

    if (p->FrameTagsAvailable())
    {
        if (LoadingFrame == (int)Playlist.GetSize())
        {
            Playlist.Resize(Playlist.GetSize()+1);
            pin->LogError("An extra frame is found for sprite id = %d, framecnt = %d, actual frames = %d",
                          (int)charId.GetIdIndex(), (int)FrameCount, (int)LoadingFrame+1);
        }

        p->CommitFrameTags();
    }

    p->LeaveSpriteDef();

    pin->LogParse("  -- sprite END, char id = %d --\n", charId.GetIdIndex());
}

}}
}   // namespace ns_Scaleform_GFx_SpriteDef_Read

// @f4 0x142317d10  Scaleform/gfx/GFx_SpriteDef.cpp:345
namespace ns_Scaleform_GFx_TimelineSnapshot_SourceTags_Unpack {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp, TimelineSnapshot::SourceTags::Unpack
// src: PC_PDB_2019 0x142317d10

namespace Scaleform {

typedef unsigned char  UInt8;
typedef unsigned short UInt16;
typedef unsigned int   UInt32;

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
};

template<class C> class Ptr
{
public:
    C* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
};

namespace Render {
class FilterSet : public RefCountVImpl {};
class __declspec(align(16)) Cxform
{
public:
    unsigned long long M[4];
    Cxform();
};
class __declspec(align(16)) Matrix2F
{
public:
    float M[2][4];
    Matrix2F()
    {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }
};
}

namespace GFx {

class ResourceId
{
public:
    UInt32 Id;
    ResourceId() : Id(0x40000) {}
};

struct CharPosInfoFlags
{
    UInt16 Flags;
    CharPosInfoFlags() : Flags(0) {}
};

__declspec(align(16)) class CharPosInfo
{
public:
    Render::Cxform      ColorTransform;
    Render::Matrix2F    Matrix_1;
    Ptr<Render::FilterSet> pFilters;
    float               Ratio;
    int                 Depth;
    ResourceId          CharacterId;
    const char*         ClassName;
    UInt16              ClipDepth;
    CharPosInfoFlags    Flags;
    UInt8               BlendMode;
    UInt8               Visible;

    CharPosInfo()
    {
        Ratio = 0.0f;
        Depth = 0;
        ClipDepth = 0;
        BlendMode = 0;
        ClassName = 0;
        Visible = 1;
    }
    void SetMatrixFlag()      { Flags.Flags |= 0x004; }
    void SetCxFormFlag()      { Flags.Flags |= 0x008; }
    void SetBlendModeFlag()   { Flags.Flags |= 0x080; }
    void SetFiltersFlag()     { Flags.Flags |= 0x020; }
    void SetDepthFlag()       { Flags.Flags |= 0x001; }
    void SetClipDepthFlag()   { Flags.Flags |= 0x040; }
    void SetRatioFlag()       { Flags.Flags |= 0x010; }
    void SetCharacterIdFlag() { Flags.Flags |= 0x002; }
    void SetClassNameFlag()   { Flags.Flags |= 0x100; }
};

class GFxPlaceObjectBase
{
public:
    struct UnpackedData
    {
        CharPosInfo Pos;
        void*       pEventHandlers;
        const char* Name;
        int         PlaceType;
    };
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void Unpack(UnpackedData& data);
};

struct TimelineSnapshot
{
    struct SourceTags
    {
        GFxPlaceObjectBase* pMainTag;
        GFxPlaceObjectBase* pMatrixTag;
        GFxPlaceObjectBase* pCxFormTag;
        GFxPlaceObjectBase* pFiltersTag;
        GFxPlaceObjectBase* pBlendModeTag;
        GFxPlaceObjectBase* pDepthTag;
        GFxPlaceObjectBase* pClipDepthTag;
        GFxPlaceObjectBase* pRatioTag;
        GFxPlaceObjectBase* pCharIdTag;
        GFxPlaceObjectBase* pClassNameTag;

        void Unpack(GFxPlaceObjectBase::UnpackedData& data) const;
    };
};

void TimelineSnapshot::SourceTags::Unpack(GFxPlaceObjectBase::UnpackedData& data) const
{
    pMainTag->Unpack(data);

    GFxPlaceObjectBase::UnpackedData unpackedData[9];

    size_t dataIdx;
    if (pDepthTag != pMainTag)
    {
        pDepthTag->Unpack(unpackedData[0]);
        data.Pos.Depth = unpackedData[0].Pos.Depth;
        data.Pos.SetDepthFlag();
    }
    if (pCharIdTag != pMainTag)
    {
        if (pDepthTag == pCharIdTag) dataIdx = 0;
        else { pCharIdTag->Unpack(unpackedData[1]); dataIdx = 1; }
        data.Pos.CharacterId = unpackedData[dataIdx].Pos.CharacterId;
        data.Pos.SetCharacterIdFlag();
    }
    if (pMatrixTag != pMainTag)
    {
        if (pDepthTag == pMatrixTag) dataIdx = 0;
        else if (pCharIdTag == pMatrixTag) dataIdx = 1;
        else { pMatrixTag->Unpack(unpackedData[2]); dataIdx = 2; }
        data.Pos.Matrix_1 = unpackedData[dataIdx].Pos.Matrix_1;
        data.Pos.SetMatrixFlag();
    }
    if (pClassNameTag != pMainTag)
    {
        if (pDepthTag == pClassNameTag) dataIdx = 0;
        else if (pCharIdTag == pClassNameTag) dataIdx = 1;
        else if (pMatrixTag == pClassNameTag) dataIdx = 2;
        else { pClassNameTag->Unpack(unpackedData[3]); dataIdx = 3; }
        data.Pos.ClassName = unpackedData[dataIdx].Pos.ClassName;
        data.Pos.SetClassNameFlag();
    }
    if (pCxFormTag != pMainTag)
    {
        if (pDepthTag == pCxFormTag) dataIdx = 0;
        else if (pCharIdTag == pCxFormTag) dataIdx = 1;
        else if (pMatrixTag == pCxFormTag) dataIdx = 2;
        else if (pClassNameTag == pCxFormTag) dataIdx = 3;
        else { pCxFormTag->Unpack(unpackedData[4]); dataIdx = 4; }
        data.Pos.ColorTransform = unpackedData[dataIdx].Pos.ColorTransform;
        data.Pos.SetCxFormFlag();
    }
    if (pBlendModeTag != pMainTag)
    {
        if (pDepthTag == pBlendModeTag) dataIdx = 0;
        else if (pCharIdTag == pBlendModeTag) dataIdx = 1;
        else if (pMatrixTag == pBlendModeTag) dataIdx = 2;
        else if (pClassNameTag == pBlendModeTag) dataIdx = 3;
        else if (pCxFormTag == pBlendModeTag) dataIdx = 4;
        else { pBlendModeTag->Unpack(unpackedData[5]); dataIdx = 5; }
        data.Pos.BlendMode = unpackedData[dataIdx].Pos.BlendMode;
        data.Pos.SetBlendModeFlag();
    }
    if (pClipDepthTag != pMainTag)
    {
        if (pDepthTag == pClipDepthTag) dataIdx = 0;
        else if (pCharIdTag == pClipDepthTag) dataIdx = 1;
        else if (pMatrixTag == pClipDepthTag) dataIdx = 2;
        else if (pClassNameTag == pClipDepthTag) dataIdx = 3;
        else if (pCxFormTag == pClipDepthTag) dataIdx = 4;
        else if (pBlendModeTag == pClipDepthTag) dataIdx = 5;
        else { pClipDepthTag->Unpack(unpackedData[6]); dataIdx = 6; }
        data.Pos.ClipDepth = unpackedData[dataIdx].Pos.ClipDepth;
        data.Pos.SetClipDepthFlag();
    }
    if (pRatioTag != pMainTag)
    {
        if (pDepthTag == pRatioTag) dataIdx = 0;
        else if (pCharIdTag == pRatioTag) dataIdx = 1;
        else if (pMatrixTag == pRatioTag) dataIdx = 2;
        else if (pClassNameTag == pRatioTag) dataIdx = 3;
        else if (pCxFormTag == pRatioTag) dataIdx = 4;
        else if (pBlendModeTag == pRatioTag) dataIdx = 5;
        else if (pClipDepthTag == pRatioTag) dataIdx = 6;
        else { pRatioTag->Unpack(unpackedData[7]); dataIdx = 7; }
        data.Pos.Ratio = unpackedData[dataIdx].Pos.Ratio;
        data.Pos.SetRatioFlag();
    }
    if (pFiltersTag != pMainTag)
    {
        if (pDepthTag == pFiltersTag) dataIdx = 0;
        else if (pCharIdTag == pFiltersTag) dataIdx = 1;
        else if (pMatrixTag == pFiltersTag) dataIdx = 2;
        else if (pClassNameTag == pFiltersTag) dataIdx = 3;
        else if (pCxFormTag == pFiltersTag) dataIdx = 4;
        else if (pBlendModeTag == pFiltersTag) dataIdx = 5;
        else if (pClipDepthTag == pFiltersTag) dataIdx = 6;
        else if (pRatioTag == pFiltersTag) dataIdx = 7;
        else { pFiltersTag->Unpack(unpackedData[8]); dataIdx = 8; }
        data.Pos.pFilters = unpackedData[dataIdx].Pos.pFilters;
        data.Pos.SetFiltersFlag();
    }
}

}}
}   // namespace ns_Scaleform_GFx_TimelineSnapshot_SourceTags_Unpack
