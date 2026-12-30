// Functions of bnet/UgcEditRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include "shared/CbBase.h"

// @f4 0x14262d400
namespace bnet_std { struct void_t; }
extern const void *bnet_UgcEditRequest_ENDPOINT;
extern void *bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity, bnet_Logger_s_maxDetail;
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int logLevel, char const *format, ...);
extern size_t bnet_impl_StringUtil_CodePointLength_char(const char *text);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator : public std::allocator<T> {
public:
    template<class U> struct rebind { typedef StdAllocator<U> other; };
    StdAllocator() {}
    template<class U> StdAllocator(const StdAllocator<U> &) {}
    T *allocate(size_t count);
    void deallocate(T *p, size_t) { bnet_impl_detail_ToValue_ctor_helper(p); }
};

template<unsigned N, bool Grow = true, bool Warn = true> class FixedString {
public:
    std::vector<char, StdAllocator<char> > m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];
    bool hasHeapStorage() const { return m_dynamicBuffer.capacity() > 0; }
    const char *data() const { return hasHeapStorage() ? m_dynamicBuffer.data() : m_buffer; }
};

template<class T, unsigned N> class FixedVector : private std::vector<T, StdAllocator<T> > {
    typedef std::vector<T, StdAllocator<T> > Base;
public:
    size_t m_size;
    unsigned char m_buffer[sizeof(T) * N];
    const T *buffer() const { return reinterpret_cast<const T *>(m_buffer); }
    const T *begin() const { return !Base::empty() ? Base::data() : buffer(); }
    const T *end() const { return !Base::empty() ? Base::data() + m_size : buffer() + m_size; }
};
}

template<class T, bool Copyable = true> struct Optional {
    T m_data;
    bool m_hasData;
};

using _impl::FixedString;
using _impl::FixedVector;
enum Platform { Android, XboxOne, PlayStation4, Windows, IOS, Linux, BNet, NintendoNetwork };
class UgcEditInfo {
public:
    FixedString<128> m_title;
    bool m_titleSet;
    FixedString<512, true, false> m_description;
    bool m_descriptionSet;
    FixedVector<FixedString<64>, 40> m_categories;
    bool m_categoriesSet;
    FixedString<50> m_language;
    bool m_languageSet;
    bool m_isPublic, m_isPublicSet;
    bool m_isPublished, m_isPublishedSet;
    FixedVector<FixedString<10>, 16> m_requiredMods;
    bool m_requiredModsSet;
    FixedVector<FixedString<128>, 16> m_requiredDlc;
    bool m_requiredDlcSet;
    FixedVector<Platform, 10> m_publicPlatforms;
    bool m_publicPlatformsSet;
    FixedVector<Platform, 10> m_privatePlatforms;
    bool m_privatePlatformsSet;
    Optional<bool> m_wip;
};

namespace _impl {
namespace _detail {
class ToValue {
    FixedString<1800, true, false> m_str;
public:
    explicit ToValue(char *text);
    const char *data() const { return m_str.data(); }
};
}
class JsonBuilder {
    FixedString<4096> m_json;
    enum Mode { Object, Array };
    struct LevelData { Mode mode; bool needSeparator; };
    FixedVector<LevelData, 6> m_editionStack;
public:
    void AddSeparator();
};
}
}

using bnet::_impl::JsonBuilder;
using bnet::_impl::_detail::ToValue;

// Boolean conversion constructs a temporary in the caller and returns its address.
extern ToValue bnet_impl_detail_ToValue_ctor_bool(bool value);
extern void bnet_impl_JsonBuilder_AddKeyValue_char(JsonBuilder *json, const char *key, const char *value);
extern void bnet_impl_JsonBuilder_ArrayBegin_char(JsonBuilder *json, const char *key);
extern void bnet_impl_JsonBuilder_Push_char(JsonBuilder *json, const char *value);
extern void bnet_impl_JsonBuilder_ArrayEnd(JsonBuilder *json);
extern void bnet_impl_detail_FixedString_Append_4096_uint64(JsonBuilder *json, const char *value, size_t size);
extern void bnet_impl_JsonBuilder_AddKey(JsonBuilder *json, const char *key);
extern void bnet_impl_JsonBuilder_ObjectEnd(JsonBuilder *json);

inline bool LogWarnings() {
    return bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0;
}

class JsonWriter : public JsonBuilder {
public:
    void BeginObject();
    void Append(const char *text) {
        if (!text) {
            if (LogWarnings())
                bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
            return;
        }
        bnet_impl_detail_FixedString_Append_4096_uint64(this, text, bnet_impl_StringUtil_CodePointLength_char(text));
    }

    void Write(const char *value) {
        AddSeparator();
        Append(ToValue(const_cast<char *>(value)).data());
    }

    void Write(const char *key, const char *value) {
        AddSeparator();
        bnet_impl_JsonBuilder_AddKey(this, key);
        Append(ToValue(const_cast<char *>(value)).data());
    }

    void Write(const char *key, bool value) {
        AddSeparator();
        bnet_impl_JsonBuilder_AddKey(this, key);
        Append(bnet_impl_detail_ToValue_ctor_bool(value).data());
    }
};

extern void bnet_BaseHttpRequest_AddBNETKey(void *request);
extern void bnet_BaseHttpRequest_AddFingerprint(void *request);
extern void bnet_BaseHttpRequest_AddUserToken_User_bool(void *request, const void *auth, bool enabled);
extern void bnet_BaseHttpRequest_AddContentType(void *request, const char *contentType);

namespace bnet {
class User;
class GlobalInfo;
class HttpResponseInfo;
template<class T, class Info> class Callback : public CbBase {};
typedef Callback<bnet_std::void_t, HttpResponseInfo> EditCallback;
template<class CallbackType> class HttpRequest {
public:
    // The base receives a reference to the callback after the method argument.
    HttpRequest(unsigned kind, const void *context, const void *endpoint, unsigned method,
                const CbBase &callback, bool retry);
    virtual ~HttpRequest();
    char requestState[0x215d0];
    JsonWriter json;
};
typedef HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> > EditRequest;

class UgcEditRequest : public EditRequest {
public:
    UgcEditRequest(const User &user, const GlobalInfo &context, const char *contentId,
                   const UgcEditInfo &info, const EditCallback &callback);
    virtual ~UgcEditRequest();
};

inline const char *PlatformName(Platform platform) {
    switch (platform) {
    case Android: return "ANDROID";
    case XboxOne: return "XB1";
    case PlayStation4: return "PS4";
    case Windows: return "WINDOWS";
    case IOS: return "iOS";
    case Linux: return "LINUX";
    case BNet: return "BNET";
    case NintendoNetwork: return "NINTENDONETWORK";
    default: return "";
    }
}

// src: PDB 1.10.155
UgcEditRequest::UgcEditRequest(const User &user, const GlobalInfo &context, const char *contentId,
                               const UgcEditInfo &info, const EditCallback &callback)
    : EditRequest(6, &context, bnet_UgcEditRequest_ENDPOINT, 2, callback, false) {
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken_User_bool(this, &user, true);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
    json.BeginObject();
    bnet_impl_JsonBuilder_AddKeyValue_char(&json, "content_id", contentId);
    if (info.m_titleSet)
        bnet_impl_JsonBuilder_AddKeyValue_char(&json, "title", info.m_title.data());
    if (info.m_descriptionSet)
        bnet_impl_JsonBuilder_AddKeyValue_char(&json, "description", info.m_description.data());
    if (info.m_categoriesSet) {
        bnet_impl_JsonBuilder_ArrayBegin_char(&json, "categories");
        for (const auto &category : info.m_categories)
            bnet_impl_JsonBuilder_Push_char(&json, category.data());
        bnet_impl_JsonBuilder_ArrayEnd(&json);
    }
    if (info.m_requiredModsSet) {
        bnet_impl_JsonBuilder_ArrayBegin_char(&json, "required_mods");
        for (const auto &mod : info.m_requiredMods)
            json.Write(mod.data());
        bnet_impl_JsonBuilder_ArrayEnd(&json);
    }
    if (info.m_requiredDlcSet) {
        bnet_impl_JsonBuilder_ArrayBegin_char(&json, "required_dlc");
        for (const auto &dlc : info.m_requiredDlc)
            json.Write(dlc.data());
        bnet_impl_JsonBuilder_ArrayEnd(&json);
    }
    if (info.m_publicPlatformsSet) {
        bnet_impl_JsonBuilder_ArrayBegin_char(&json, "public_platforms");
        for (Platform platform : info.m_publicPlatforms)
            json.Write(PlatformName(platform));
        bnet_impl_JsonBuilder_ArrayEnd(&json);
    }
    if (info.m_privatePlatformsSet) {
        bnet_impl_JsonBuilder_ArrayBegin_char(&json, "private_platforms");
        for (Platform platform : info.m_privatePlatforms)
            json.Write(PlatformName(platform));
        bnet_impl_JsonBuilder_ArrayEnd(&json);
    }
    if (info.m_isPublicSet)
        json.Write("is_public", info.m_isPublic);
    if (info.m_isPublishedSet)
        json.Write("is_published", info.m_isPublished);
    if (info.m_languageSet)
        json.Write("lang", info.m_language.data());
    if (info.m_wip.m_hasData)
        json.Write("wip", info.m_wip.m_data);
    bnet_impl_JsonBuilder_ObjectEnd(&json);
}
}
