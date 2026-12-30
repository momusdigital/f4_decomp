// Functions of Havok/behavior/behavior/generator/script/lua/hkbLuaBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkbContext.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkaRaycastInterface.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbSpatialQueryInterface.h"
#include "shared/hkbEvent.h"
#include "hkbGeneratorOutput.h"
#include "types/hkbProjectAssetManager.h"
#include "types/hkbDockingTarget.h"

// @f4 0x1419f8440  Havok/behavior/behavior/generator/script/lua/hkbLuaBase.cpp:529
namespace ns_hkbLuaBase_callLua {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x1419f8440; hkbLuaBase::LuaFileInfo layout from tools\pdb_types.py); no SDK source; string literals read from the game image

namespace hkbInternal {
    struct lua_State;
}
class hkbLuaBase;
class hkbNode;
class hkbLuaBase
{
public:
    struct LuaFileInfo
    {
        hkStringPtr m_fileName;   // 0x0
        int m_lineNumber;   // 0x8
    };
    class LuaOptions;
    class LuaOptions
    {
    public:
        bool isValid() const;   // callee 0x1419f8330
        hkbInternal::lua_State * getLuaState() const;   // callee 0x1419f8370
        const char* m_script;   // 0x0
        const char* m_rootPath;   // 0x8
        const hkbContext* m_context;   // 0x10
        hkbGeneratorOutput* m_output;   // 0x18
        const hkbEvent* m_event;   // 0x20
        hkbSpatialQueryInterface* m_queryInterface;   // 0x28
        float m_timestep;   // 0x30
        int m_refId;   // 0x34
        unsigned int m_internalData;   // 0x38
        const char* m_callerName;   // 0x40
    };
    static int callLua(hkbLuaBase::LuaOptions const * options, bool createRef, bool * returnValue);   // the target
    static void changeLuaPath(hkbInternal::lua_State * L, char const * path);   // callee 0x1419f8980
    static void hklua_setglobal(hkbInternal::lua_State * L, char const * k);   // callee 0x1419f8a00
private:
    static hkBool hkBool_check(hkbInternal::lua_State * L, int i);   // callee 0x1419fbdf0
public:
    static int getFileInfoFromFunction(void * vL, char const * functionName, hkbLuaBase::LuaFileInfo & result);   // callee 0x141a02b90
};
namespace hkString {
    int strCmp(char const * a, char const * b);   // callee 0x141654840
}
namespace hkbInternal {
    void lua_pushlightuserdata(hkbInternal::lua_State * s, void * p);   // callee 0x141a56110
    int lua_pcall(hkbInternal::lua_State * s, int nargs, int nresults, int errfunc);   // call site +0x162 (?lua_pcall@hkbInternal@@YAHPEAUlua_State@1@HHH@Z)
}
namespace hkString {
    char const * strStr(char const * haystack, char const * needle);   // callee 0x141654af0
}
namespace hkbInternal {
    int luaL_loadstring(hkbInternal::lua_State * s, char const * str);   // callee 0x141a0fe90
}
namespace hkbInternal {
    void lua_rawget(hkbInternal::lua_State * s, int index);   // callee 0x141a56460
}
namespace hkbInternal {
    void lua_rawgeti(hkbInternal::lua_State * s, int index, int n);   // callee 0x141a56490
}
namespace hkbInternal {
    char const * lua_pushvfstring(hkbInternal::lua_State * s, char const * fmt, char * argp);   // callee 0x141a033d0
}
namespace hkbInternal {
    char const * lua_tostring(hkbInternal::lua_State * s, int index);   // callee 0x141a56610
}
namespace hkbInternal {
    int lua_isboolean(hkbInternal::lua_State * s, int index);   // callee 0x141a55fe0
}
namespace hkbInternal {
    int lua_gettop(hkbInternal::lua_State * s);   // callee 0x141a55fc0
}
namespace hkbInternal {
    void lua_pop(hkbInternal::lua_State * s, int n);   // callee 0x141a560c0
}
extern "C" int hkbInternal_luaL_ref(hkbInternal::lua_State * s, int t);   // hkbInternal::luaL_ref (its decorated name ?luaL_ref@hkbInternal@@YAHPEAUlua_State@1@H@Z is not in the checker's symbol map, so the call binds by address)
extern "C" int hkError_messageWarning(int id, char const * description, char const * file, int line);   // hkError::messageAssert (its decorated name ?messageAssert@hkError@@SAHHPEBD0H@Z is not in the checker's symbol map, so the call binds by address)

int hkbLuaBase::callLua(const hkbLuaBase::LuaOptions* options, bool createRef, bool* returnValue)
{
    if (!options || !options->m_script || !options->m_rootPath || hkString::strCmp(options->m_script, "") == 0 || !options->isValid())
    {
        return -1;
    }
    hkbInternal::lua_State* L = options->getLuaState();
    changeLuaPath(L, options->m_rootPath);
    hkbInternal::lua_pushlightuserdata(L, (void*)options);
    hklua_setglobal(L, "hkbSelf");

    int ref = options->m_refId;
    if (ref == -1)
    {
        const char* script = options->m_script;
        hkStringPtr scriptStringWithReturn;
        if (returnValue && !hkString::strStr(script, "return"))
        {
            scriptStringWithReturn.printf("return %s", script);
            script = scriptStringWithReturn.cString();
        }
        hkbInternal::luaL_loadstring(L, script);
        if (createRef)
        {
            hkbInternal::lua_rawget(L, -1);
            ref = hkbInternal_luaL_ref(L, -10000);
        }
    }
    else
    {
        hkbInternal::lua_rawgeti(L, -10000, ref);
    }

    const int err = hkbInternal::lua_pcall(L, 0, returnValue != 0, 0);
    hkStringPtr msg;
    {

        if (err)
        {
            msg.printf("\t%s\n", hkbInternal::lua_tostring(L, -1));
            hkbInternal::lua_pop(L, 1);
        }
        else if (returnValue)
        {
            if (!hkbInternal::lua_isboolean(L, -1))
            {
                msg.printf("\tError: expecting boolean return value from conditional statement.\n");
                *returnValue = true;
            }
            else
            {
                *returnValue = hkBool_check(L, -1);
            }
            if (hkbInternal::lua_gettop(L))
            {
                hkbInternal::lua_pop(L, 1);
            }
        }
    }
    if (msg.cString())
    {
        hkStringBuf scriptFunction(options->m_script);
        hkStringBuf warningMessage;
        hkbLuaBase::LuaFileInfo fileInfo;
        scriptFunction.replace(" ", "", hkStringBuf::REPLACE_ALL);
        if (scriptFunction.endsWithCase("()"))
        {
            scriptFunction.chompEnd(2);
        }
        fileInfo.m_fileName.set("", -1);
        fileInfo.m_lineNumber = -1;
        const char* callerName = options->m_callerName ? options->m_callerName : "<unknown>";
        if (getFileInfoFromFunction(L, scriptFunction, fileInfo))
        {
            hkStringBuf fileName(fileInfo.m_fileName.cString());
            fileName.pathBasename();
            warningMessage.appendJoin("Warning in file ", fileName, "(", 0, 0, 0);
            warningMessage.appendPrintf("%d", fileInfo.m_lineNumber);
            warningMessage.appendJoin(") called from ", callerName, " : \n", msg, 0, 0);
        }
        else
        {
            warningMessage.appendJoin("Warning in script ", scriptFunction, " called from ", callerName, ": \n", msg);
        }
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << warningMessage.cString();
        hkError_messageWarning(0xabbab020, assertBuf, "Generator\\Script\\Lua\\hkbLuaBase.cpp", 666);
    }
    return ref;
}
}   // namespace ns_hkbLuaBase_callLua

// @f4 0x1419f99b0  Havok/behavior/behavior/generator/script/lua/hkbLuaBase.cpp:2265
namespace ns_hkbLuaBase_hklua_hkbPrint {
// src: PC_PDB_2019 0x1419f99b0 (hkbLuaBase::hklua_hkbPrint, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding for print(): converts every argument with the global tostring, joins them with tabs and reports the
// line through the Havok error/report stream.

namespace hkbInternal
{
    struct lua_State;

    int lua_gettop(lua_State* L);
    void lua_getglobal(lua_State* L, const char* name);
    void lua_rawget(lua_State* L, int index);
    const char* lua_tostring(lua_State* L, int index);
    void lua_pop(lua_State* L, int n);
}

// hkbInternal::lua_call (src: PC_PDB_2019), not bound in the shared symbol map.
void hkbInternal_lua_call(hkbInternal::lua_State* L, int numArgs, int numResults);

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// src: Havok (hkContainerTempAllocator)
struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

// hkContainerTempAllocator::s_alloc.  src: Havok (vtable ??_7Allocator@hkContainerTempAllocator@@6B@)
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerTempAllocator::get()
{
    return hkContainerTempAllocator_s_alloc;
}





// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
private:
    static int hklua_hkbPrint(hkbInternal::lua_State* L);

    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
};

int hkbLuaBase::hklua_hkbPrint(hkbInternal::lua_State* L)
{
    int numArgs = hkbInternal::lua_gettop(L);
    hkbInternal::lua_getglobal(L, "tostring");

    hkStringBuf out;
    for (int i = 1; i <= numArgs; i++)
    {
        hkbInternal::lua_rawget(L, -1);
        hkbInternal::lua_rawget(L, i);
        hkbInternal_lua_call(L, 1, 1);
        const char* s = hkbInternal::lua_tostring(L, -1);
        hklua_error(L, s != 0, "\"tostring\" must return a string to \"print\"");
        if (i > 1)
        {
            out += "\t";
        }
        out += s;
        hkbInternal::lua_pop(L, 1);
    }

    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, sizeof(reportBuf));
        ostr << out.cString();
        hkError::messageReport(-1, reportBuf, "Generator\\Script\\Lua\\hkbLuaBase.cpp", 2309);
    }
    return 0;
}
}   // namespace ns_hkbLuaBase_hklua_hkbPrint

// @f4 0x1419f9f30  Havok/behavior/behavior/generator/script/lua/hkbLuaBase.cpp:1978
namespace ns_hkbLuaBase_hklua_hkbLoadAnimationAssets {
namespace hkbInternal
{
struct lua_State;
const char* luaL_checklstring(lua_State* L, int narg, size_t* len);
int lua_gettop(lua_State* L);
}

class hkbCharacter;
template <typename V, typename Allocator> class hkStringMap;

class hkbProjectAssetManager
{
public:
    void loadAnimations(hkbCharacter& character, const hkArrayBase<const char*>* animationNames,
                        const hkStringMap<int, hkContainerHeapAllocator>* animationIndices,
                        const hkArrayBase<hkbCharacter*>* characters);
};

class hkbCharacter
{
public:
    char m_reserved[0xc8];
    hkbProjectAssetManager* m_assetManager;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkbLuaBase
{
public:
    class LuaOptions;

private:
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static bool isGenerating(const LuaOptions* options);
    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const LuaOptions* options);
    static int hklua_hkbLoadAnimationAssets(hkbInternal::lua_State* L);
};

extern const char str_You_cannot_load_animations_from_an_onGen[];

// src: PC_PDB_2019 0x1419f9f30
int hkbLuaBase::hklua_hkbLoadAnimationAssets(hkbInternal::lua_State* L)
{
    hklua_error(L, !isGenerating(getOptions(L)), str_You_cannot_load_animations_from_an_onGen);

    int numArgs = hkbInternal::lua_gettop(L);
    hkLocalArray<const char*> assetsToLoad(numArgs == 0 ? 1 : numArgs);
    for (int i = 0; i < numArgs; i++)
    {
        assetsToLoad.pushBack(hkbInternal::luaL_checklstring(L, i + 1, 0));
    }

    const hkbCharacter* character = accessCharacter(L, getOptions(L));
    hkbProjectAssetManager* manager = character->m_assetManager;
    if (manager)
    {
        if (assetsToLoad.getSize() > 0)
            manager->loadAnimations(const_cast<hkbCharacter&>(*character), &assetsToLoad, 0, 0);
        else if (numArgs == 0)
            manager->loadAnimations(const_cast<hkbCharacter&>(*character), 0, 0, 0);
    }
    return 0;
}
}   // namespace ns_hkbLuaBase_hklua_hkbLoadAnimationAssets

// @f4 0x1419fa140  Havok/behavior/behavior/generator/script/lua/hkbLuaBase.cpp:2016
namespace ns_hkbLuaBase_hklua_hkbUnloadAnimationAssets {
namespace hkbInternal
{
struct lua_State;
const char* luaL_checklstring(lua_State* L, int narg, size_t* len);
int lua_gettop(lua_State* L);
}

class hkbCharacter;
class hkbProjectAssetManager
{
public:
    void unloadAnimations(hkbCharacter& character, const hkArrayBase<const char*>* animationNames,
                          const hkArrayBase<hkbCharacter*>* characters);
};

class hkbCharacter
{
public:
    char m_reserved[0xc8];
    hkbProjectAssetManager* m_assetManager;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkbLuaBase
{
public:
    class LuaOptions;

private:
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static bool isGenerating(const LuaOptions* options);
    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const LuaOptions* options);
    static int hklua_hkbUnloadAnimationAssets(hkbInternal::lua_State* L);
};

extern const char str_You_cannot_unload_animations_from_an_onG[];

// src: PC_PDB_2019 0x1419fa140
int hkbLuaBase::hklua_hkbUnloadAnimationAssets(hkbInternal::lua_State* L)
{
    hklua_error(L, !isGenerating(getOptions(L)), str_You_cannot_unload_animations_from_an_onG);

    int numArgs = hkbInternal::lua_gettop(L);
    hkLocalArray<const char*> assetsToUnload(numArgs == 0 ? 1 : numArgs);
    for (int i = 0; i < numArgs; i++)
    {
        assetsToUnload.pushBack(hkbInternal::luaL_checklstring(L, i + 1, 0));
    }

    const hkbCharacter* character = accessCharacter(L, getOptions(L));
    hkbProjectAssetManager* manager = character->m_assetManager;
    if (manager)
    {
        if (assetsToUnload.getSize() > 0)
            manager->unloadAnimations(const_cast<hkbCharacter&>(*character), &assetsToUnload, 0);
        else if (numArgs == 0)
            manager->unloadAnimations(const_cast<hkbCharacter&>(*character), 0, 0);
    }
    return 0;
}
}   // namespace ns_hkbLuaBase_hklua_hkbUnloadAnimationAssets

// @f4 0x1419fa350  Havok/behavior/behavior/generator/script/lua/hkbLuaBase.cpp:2054
namespace ns_hkbLuaBase_hklua_hkbAssignLineDockingTarget {
// Assigns a line docking target built from two Lua vectors to the character's docking driver.
// hkbLuaBase::hklua_hkbAssignLineDockingTarget  // src: PC_PDB_2019 0x1419fa350

namespace hkbInternal {
struct lua_State;
}

struct hkVector4f {
    __m128 m_quad;
    hkVector4f& operator=(const hkVector4f& other)
    {
        m_quad = other.m_quad;
        return *this;
    }
};

struct hkQuaternionf {
    hkVector4f m_vec;
    hkQuaternionf& operator=(const hkQuaternionf& other)
    {
        m_vec = other.m_vec;
        return *this;
    }
};

struct hkQsTransformf {
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

struct hkbDockingDriver;

struct DriverRef {
    hkbDockingDriver* m_pntr;
    operator bool() const { return m_pntr != nullptr; }
};

struct __declspec(align(16)) hkbCharacter {
    char reserved[0x68];
    DriverRef m_dockingDriver;
};


struct hkBool {
    char m_bool;
};

struct hkbLineDockingTarget : hkbDockingTarget {
    hkBool m_active;
    hkBool m_constrainRotation;
    float m_lineParam;
    hkQsTransformf m_endPointA;
    hkQsTransformf m_endPointB;

    hkbLineDockingTarget();
};

struct hkbDockingDriver {
    char reserved[0x10];
    hkbDockingTarget* m_dockingTarget;
};

extern const char str_Cannot_set_the_docking_target_of_a_chara[];

extern hkVector4f* hkbLuaBase_hkVector4_check(hkbInternal::lua_State* L, int index);
extern hkQuaternionf* hkbLuaBase_hkQuaternion_check(hkbInternal::lua_State* L, int index);
extern int hkbInternal_lua_gettop(hkbInternal::lua_State* L);
extern const void* hkbLuaBase_getOptions(hkbInternal::lua_State* L);
extern const void* hkbLuaBase_accessContext(hkbInternal::lua_State* L, const void* options);
extern const hkbCharacter* hkbLuaBase_accessCharacter_hkbContext(hkbInternal::lua_State* L, const void* behavior);
extern int hkbLuaBase_hklua_error(hkbInternal::lua_State* L, bool condition, const char* message, ...); // hklua_error is variadic

int hkbLuaBase_hklua_hkbAssignLineDockingTarget(hkbInternal::lua_State* L)
{
    hkVector4f* pointA = hkbLuaBase_hkVector4_check(L, 1);
    hkVector4f* pointB = hkbLuaBase_hkVector4_check(L, 2);

    hkbLineDockingTarget* target = new hkbLineDockingTarget;
    target->m_endPointA.m_translation = *pointA;
    target->m_endPointB.m_translation = *pointB;
    target->m_constrainRotation.m_bool = 0;

    if (hkbInternal_lua_gettop(L) == 3)
    {
        hkQuaternionf* rotation = hkbLuaBase_hkQuaternion_check(L, 3);
        target->m_endPointA.m_rotation = *rotation;
        target->m_endPointB.m_rotation = *rotation;
        target->m_constrainRotation.m_bool = 1;
    }

    const void* options = hkbLuaBase_getOptions(L);
    const void* behavior = hkbLuaBase_accessContext(L, options);
    const hkbCharacter* character = hkbLuaBase_accessCharacter_hkbContext(L, behavior);
    hkbLuaBase_hklua_error(L, character->m_dockingDriver.m_pntr != nullptr, str_Cannot_set_the_docking_target_of_a_chara);

    hkbDockingDriver* driver = character->m_dockingDriver.m_pntr;
    target->addReference();

    hkbDockingTarget* previous = driver->m_dockingTarget;
    if (previous != nullptr)
        previous->removeReference();

    driver->m_dockingTarget = target;
    target->removeReference();
    return 0;
}
}   // namespace ns_hkbLuaBase_hklua_hkbAssignLineDockingTarget

// @f4 0x1419fa4f0  Havok/behavior/behavior/generator/script/lua/hkbLuaBase.cpp:2096
namespace ns_hkbLuaBase_hklua_hkbAssignPlaneDockingTarget {
namespace hkbInternal
{
struct lua_State;
}



class hkbPlaneDockingTarget : public hkbDockingTarget
{
public:
    hkbPlaneDockingTarget(const hkVector4f& plane);

    hkVector4f m_plane;
    hkVector4f m_reserved;
};

class hkbDockingDriver : public hkReferencedObject
{
public:
    hkRefPtr<hkbDockingTarget> m_dockingTarget;
};

class hkbCharacter
{
public:
    char m_reserved[0x68];
    hkbDockingDriver* m_dockingDriver;
};

class hkbLuaBase
{
public:
    class LuaOptions;

private:
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const hkbContext* context);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hklua_hkbAssignPlaneDockingTarget(hkbInternal::lua_State* L);
};

const hkbContext* hkbLuaBase_accessContext(hkbInternal::lua_State* L, const hkbLuaBase::LuaOptions* options);

extern const char str_Cannot_set_the_docking_target_of_a_chara[];

// src: PC_PDB_2019 0x1419fa4f0
int hkbLuaBase::hklua_hkbAssignPlaneDockingTarget(hkbInternal::lua_State* L)
{
    hkVector4f& plane = hkVector4_check(L, 1);
    hkbPlaneDockingTarget* target = new hkbPlaneDockingTarget(plane);
    const hkbCharacter* character = accessCharacter(L, hkbLuaBase_accessContext(L, getOptions(L)));
    hklua_error(L, character->m_dockingDriver != 0, str_Cannot_set_the_docking_target_of_a_chara);
    hkbDockingDriver* driver = character->m_dockingDriver;
    driver->m_dockingTarget = target;
    target->removeReference();
    return 0;
}
}   // namespace ns_hkbLuaBase_hklua_hkbAssignPlaneDockingTarget

// @f4 0x1419fa740  Havok/behavior/behavior/generator/script/lua/hkbLuaBase.cpp:404
namespace ns_hkbLuaBase_loadFile {
extern char str_Script_could_not_be_compiled[];
extern char str_empty_62[];
extern char str_Script_could_not_be_executed[];

struct LuaOptions
{
    void* m0;
    const char* path;
};

struct Ostream
{
    void* a;
    void* b;
    void* c;
    void* d;
};

void hkError_messageWarning(uint32_t a1, uint64_t a2, uint64_t a3, uint32_t a4);
void* hkErrStream_ctor(void* ostr, void* buf, int bufSize);
void hkErrStream_dtor(void* ostr);
void* hkOstream_operator_shl_char_2(void* os, const char* text);
void* hkOstream_operator_shl_hkStringBuf(void* os, void* str);
void hkbProjectAssetManager_getFullNormalizedPath(const char* basePath, const char* filename, void* outPath);
void hkbLuaBase_changeLuaPath(void* state, const char* path);
void hkbLuaBase_hklua_setglobal(void* state, const char* name);
void* hkbLuaBase_convertToLuaState(void* vL);
int hkbInternal_lua_pcall(void* state, int nargs, int nresults, int errfunc);
int hkbInternal_luaL_loadfile(void* state, const char* filename);
int hkbInternal_lua_gettop(void* state);
void hkbInternal_lua_pop(void* state, int n);
void hkbInternal_lua_pushlightuserdata(void* state, const void* p);
char* hkbInternal_lua_tostring(void* state, int index);

int hkbLuaBase_loadFile(void* vL, const LuaOptions* options, const char* filename)
{
    void* luaState = hkbLuaBase_convertToLuaState(vL);
    hkStringBuf finalPath;
    hkbProjectAssetManager_getFullNormalizedPath(options->path, filename, &finalPath);
    hkbLuaBase_changeLuaPath(luaState, options->path);
    hkbInternal_lua_pushlightuserdata(luaState, options);
    hkbLuaBase_hklua_setglobal(luaState, "hkbSelf");
    if (hkbInternal_luaL_loadfile(luaState, finalPath.cString()) != 0)
    {
        const char* errString = hkbInternal_lua_tostring(luaState, -1);
        Ostream ostr;
        char assertBuf[0x200];
        hkErrStream_ctor(&ostr, assertBuf, 0x200);
        void* os = hkOstream_operator_shl_char_2(&ostr, str_Script_could_not_be_compiled);
        os = hkOstream_operator_shl_hkStringBuf(os, &finalPath);
        os = hkOstream_operator_shl_char_2(os, str_empty_62);
        hkOstream_operator_shl_char_2(os, errString);
        hkError_messageWarning(0xabbafe79, (uint64_t)assertBuf, (uint64_t)"Generator\\Script\\Lua\\hkbLuaBase.cpp", 426);
        hkErrStream_dtor(&ostr);
        hkbInternal_lua_pop(luaState, 1);
    }
    else
    {
        if (hkbInternal_lua_pcall(luaState, 0, -1, 0) != 0)
        {
            const char* errString = hkbInternal_lua_tostring(luaState, -1);
            Ostream ostr;
            char assertBuf[0x200];
            hkErrStream_ctor(&ostr, assertBuf, 0x200);
            void* os = hkOstream_operator_shl_char_2(&ostr, str_Script_could_not_be_executed);
            os = hkOstream_operator_shl_hkStringBuf(os, &finalPath);
            os = hkOstream_operator_shl_char_2(os, str_empty_62);
            hkOstream_operator_shl_char_2(os, errString);
            hkError_messageWarning(0xabbafe79, (uint64_t)assertBuf, (uint64_t)"Generator\\Script\\Lua\\hkbLuaBase.cpp", 434);
            hkErrStream_dtor(&ostr);
            hkbInternal_lua_pop(luaState, 1);
            return hkbInternal_lua_gettop(luaState);
        }
    }
    return hkbInternal_lua_gettop(luaState);
}
}   // namespace ns_hkbLuaBase_loadFile

// @f4 0x1419fa930  Havok/behavior/behavior/generator/script/lua/hkbLuaBase.cpp:447
namespace ns_hkbLuaBase_loadFileContents {
// src: PC_PDB_2019 0x1419fa930
// Runs a script held in memory. The options become the script's "hkbSelf"
// global, the buffer is loaded as a Lua chunk under the path resolved against
// the behavior's root, and a compile or run error is reported on the Havok
// error stream. Returns the number of values the chunk left on the stack.

namespace hkbInternal
{
    struct lua_State;

    int luaL_loadbuffer(lua_State* L, const char* buff, unsigned __int64 size, const char* name);
    const char* lua_tostring(lua_State* L, int idx);
    void lua_pop(lua_State* L, int n);
    void lua_pushlightuserdata(lua_State* L, void* p);
    int lua_gettop(lua_State* L);
    int lua_pcall(lua_State* L, int nargs, int nresults, int errfunc);
}

class hkbContext;
class hkbGeneratorOutput;
class hkbEvent;
class hkbSpatialQueryInterface;

class hkbLuaBase
{
public:
    class LuaOptions
    {
    public:
        const char* m_script;
        const char* m_rootPath;
        const hkbContext* m_context;
        hkbGeneratorOutput* m_output;
        const hkbEvent* m_event;
        hkbSpatialQueryInterface* m_queryInterface;
        float m_timestep;
        int m_refId;
        unsigned int m_internalData;
        const char* m_callerName;
    };

    static hkbInternal::lua_State* convertToLuaState(void* vL);
    static void changeLuaPath(hkbInternal::lua_State* L, const char* rootPath);
    static void hklua_setglobal(hkbInternal::lua_State* L, const char* name);

    static int loadFileContents(void* vL, LuaOptions const* options,
                                hkArray<char, hkContainerHeapAllocator> const* fileContents,
                                char const* filepath);
};

// hkError::messageWarning; identical-code folding put it at PC_PDB_2019 0x1416ddfb0 under the name
// hkError::messageAssert, and the symbol map has no name there, so it is called by its address name
int hkError_messageWarning(int id, const char* description, const char* file, int line);

class hkbProjectAssetManager
{
public:
    static void getFullNormalizedPath(const char* rootPath, const char* path, hkStringBuf& result);
};

int hkbLuaBase::loadFileContents(void* vL, LuaOptions const* options,
                                 hkArray<char, hkContainerHeapAllocator> const* fileContents,
                                 char const* filepath)
{
    hkbInternal::lua_State* L = convertToLuaState(vL);
    hkStringBuf finalPath;
    hkbProjectAssetManager::getFullNormalizedPath(options->m_rootPath, filepath, finalPath);
    hkbLuaBase::changeLuaPath(L, options->m_rootPath);
    hkbInternal::lua_pushlightuserdata(L, (void*)options);
    hkbLuaBase::hklua_setglobal(L, "hkbSelf");
    if (hkbInternal::luaL_loadbuffer(L, fileContents->begin(), fileContents->getSize(), finalPath.cString()) != 0)
    {
        // the warning macro's own scope: the message buffer and stream live only inside it
        {
            const char* err = hkbInternal::lua_tostring(L, -1);
            char assertBuf[512];
            hkErrStream ostr(assertBuf, 512);
            ostr << "Script could not be compiled: \n\t" << finalPath << ":\n\t\t" << err;
            hkError_messageWarning(0x3b51aa2d, assertBuf, "Generator\\Script\\Lua\\hkbLuaBase.cpp", 469);
        }
        hkbInternal::lua_pop(L, 1);
    }
    else if (hkbInternal::lua_pcall(L, 0, -1, 0) != 0)
    {
        // the warning macro's own scope: the message buffer and stream live only inside it
        {
            const char* err = hkbInternal::lua_tostring(L, -1);
            char assertBuf[512];
            hkErrStream ostr(assertBuf, 512);
            ostr << "Script could not be executed: \n\t" << finalPath << ":\n\t\t" << err;
            hkError_messageWarning(0xabbafe79, assertBuf, "Generator\\Script\\Lua\\hkbLuaBase.cpp", 477);
        }
        hkbInternal::lua_pop(L, 1);
        // Q14: the run-error path returns here, as in the verified sibling loader 0x1419fa740 (the shared return gives another epilogue)
        return hkbInternal::lua_gettop(L);
    }
    return hkbInternal::lua_gettop(L);
}
}   // namespace ns_hkbLuaBase_loadFileContents

// @f4 0x1419face0  Havok/behavior/behavior/generator/script/lua/hkbLuaBase.cpp:327
// src: PC_PDB_2019 0x1419face0 (function name and the locals)
// src: PDB 1.10.155 (namespace, class, struct, member, method and parameter names, the layouts of the stand-in
// types; untouched ranges are gaps named by their offset)

namespace hkbInternal
{
    // src: PDB 1.10.155 (struct, used only through a pointer here)
    struct lua_State;

    int lua_gettop(lua_State* s);
    const char* luaL_checklstring(lua_State* s, int narg, unsigned __int64* l);
    void lua_settop(lua_State* s, int index);
    void lua_getglobal(lua_State* s, const char* k);
    void lua_pop(lua_State* s, int n);
    int lua_pcall(lua_State* s, int nargs, int nresults, int errfunc);
    const char* lua_tostring(lua_State* s, int index);

    // hkbInternal::luaL_loadfile (src: PDB 1.10.155): the shared map has no name at this address
    int hkbInternal_luaL_loadfile(lua_State* s, const char* filename);
}

// hkStringBuf::compareToIgnoreCase (src: PDB 1.10.155): the shared map has no name at this address
int hkStringBuf_compareToIgnoreCase(const hkStringBuf* buffer, const char* other);

// hkError::messageWarning (src: PDB 1.10.155): the shared map has no name at this address
int hkError_messageWarning(int id, const char* description, const char* file, int line);

// a .rdata string with no name in the shared map
extern const char str_havok_lua_path[];
// a .rdata string with no name in the shared map
extern const char str_nil[];
// a .rdata string with no name in the shared map
extern const char str_Script_could_not_be_compiled[];
// a .rdata string with no name in the shared map
extern const char str_empty_62[];
// a .rdata string with no name in the shared map
extern const char str_Generator_Script_Lua_hkbLuaBase_cpp[];


// src: PDB 1.10.155 (class and the static member)
class hkbLuaBase
{
private:
    static int hklua_dofile(hkbInternal::lua_State* L);
};

int hkbLuaBase::hklua_dofile(hkbInternal::lua_State* L)
{
    using namespace hkbInternal;

    hkStringBuf scriptPath;
    if (lua_gettop(L) > 0)
    {
        scriptPath = luaL_checklstring(L, 1, 0);
        lua_settop(L, 0);
    }

    lua_getglobal(L, str_havok_lua_path);
    hkStringBuf rootPath(luaL_checklstring(L, 1, 0));
    hkStringBuf finalPath(scriptPath);
    if (hkStringBuf_compareToIgnoreCase(&rootPath, str_nil) != 0)
    {
        hkbProjectAssetManager::getFullNormalizedPath(rootPath.cString(), scriptPath.cString(), finalPath);
    }
    lua_pop(L, 1);

    if (hkbInternal_luaL_loadfile(L, finalPath.cString()) == 0 && lua_pcall(L, 0, -1, 0) == 0)
    {
        return lua_gettop(L);
    }

    const char* errorText = lua_tostring(L, -1);
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, 512);
        ostr << str_Script_could_not_be_compiled << finalPath << str_empty_62 << errorText;
        hkError_messageWarning(0xabbafe79, assertBuf, str_Generator_Script_Lua_hkbLuaBase_cpp, 354);
    }
    lua_pop(L, 1);

    return lua_gettop(L);
}

// @f4 0x141a01fb0  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_char_ctor_hkbLuaBase {
// Havok array with an initial buffer taken from the thread's stack allocator: construction takes room for
// the requested capacity from the stack allocator (none for a capacity of zero).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Takes room for n elements from the thread's stack allocator.
template <class T>
inline T* hkAllocateStack(int n)
{
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(stack.fastBlockAlloc((sizeof(T) * n + 127) & ~127));
}

// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}


template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x141a01fb0
template <>
hkLocalArray<const char*>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    m_data = capacity ? hkAllocateStack<const char*>(capacity) : 0;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
    m_localMemory = m_data;
}
}   // namespace ns_hkLocalArray_char_ctor_hkbLuaBase

// @f4 0x141a02040  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_char_dtor_hkbLuaBase {
// Havok array with an initial buffer taken from the thread's stack allocator: on destruction the local
// buffer goes back to the stack allocator, then the heap buffer (if the array grew) is freed.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}


template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x141a02040
template <>
hkLocalArray<const char*>::~hkLocalArray()
{
    if (m_localMemory == m_data)
        m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_char_dtor_hkbLuaBase
