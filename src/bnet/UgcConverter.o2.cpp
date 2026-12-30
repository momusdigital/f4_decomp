// Functions of bnet/UgcConverter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <stdint.h>

// @f4 0x1426af8c0
struct JsonObject;
struct EscapedStringView {
    const char *data;
    size_t size;
    EscapedStringView() : data(0), size(0) {}
};
template<unsigned N> struct UploadString {
    char *begin, *end, *heapEnd;
    size_t capacity;
    char local[N];
};
struct Upload {
    unsigned status;
    UploadString<40> startTime;
    unsigned __int64 size, bytesUploaded;
    UploadString<72> checksum;
    UploadString<256> filename;
    unsigned __int64 uploadId, numberOfParts, partSize;
    UploadString<16> contentId;
};
struct UploadError {
    size_t capacity, length;
    char text[1];
    void assign(const char *message);
};

extern int bnet_ElementNode_GetString(const JsonObject *, const char *, EscapedStringView *);
extern size_t bnet_impl_StringUtil_CodePointLength_char(const char *);
extern int bnet_impl_StringUtil_Compare_char_uint64(const char *, const char *, size_t);
extern void bnet_impl_detail_FixedString_Append_char_512_0_uint64(UploadError *, const char *, size_t);
extern int bnet_ElementNode_GetInteger(const JsonObject *, const char *, unsigned *);
extern int bnet_ElementNode_GetSizeType(const JsonObject *, const char *, unsigned __int64 *);
extern int bnet_ElementNode_GetUnsignedLongLong(const JsonObject *, const char *, unsigned __int64 *);
extern void bnet_JsonSubString_CopyTo_33_1(const EscapedStringView *, UploadString<40> *);
extern void bnet_JsonSubString_CopyTo_65_1(const EscapedStringView *, UploadString<72> *);
extern void bnet_JsonSubString_CopyTo_256_1(const EscapedStringView *, UploadString<256> *);
extern void bnet_JsonSubString_CopyTo_10_1(const EscapedStringView *, UploadString<16> *);
extern const char str_Content_upload_detail_converter_type_not[], str_Content_upload_detail_converter_status_n[], str_Content_upload_detail_converter_start_dt[],
    str_Content_upload_detail_converter_size_not[], str_Content_upload_detail_converter_filename[], str_Content_upload_detail_converter_upload_i[], str_Content_upload_detail_converter_content[];

inline void UploadError::assign(const char *message) {
    length = 0;
    text[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, message, bnet_impl_StringUtil_CodePointLength_char(message));
}

void bnet_UgcConverter_ConvertUploadDetails(const JsonObject *object, Upload *upload,
                   unsigned __int64 *result, UploadError *error) {
    *result = 0x2000000000005ULL;
    EscapedStringView type;
    if (bnet_ElementNode_GetString(object, "type", &type))
        return error->assign(str_Content_upload_detail_converter_type_not);
    bool multipart = type.size == bnet_impl_StringUtil_CodePointLength_char("multipart") &&
                     bnet_impl_StringUtil_Compare_char_uint64(type.data, "multipart", type.size) == 0;
    unsigned status;
    if (bnet_ElementNode_GetInteger(object, "status", &status))
        return error->assign(str_Content_upload_detail_converter_status_n);
    upload->status = status;
    EscapedStringView start;
    if (bnet_ElementNode_GetString(object, "start_dt_tm", &start))
        return error->assign(str_Content_upload_detail_converter_start_dt);
    bnet_JsonSubString_CopyTo_33_1(&start, &upload->startTime);
    unsigned __int64 size;
    if (bnet_ElementNode_GetSizeType(object, "size", &size))
        return error->assign(str_Content_upload_detail_converter_size_not);
    upload->size = size;
    EscapedStringView checksum;
    bnet_ElementNode_GetString(object, "checksum", &checksum);
    bnet_JsonSubString_CopyTo_65_1(&checksum, &upload->checksum);
    EscapedStringView filename;
    if (bnet_ElementNode_GetString(object, "filename", &filename))
        return error->assign(str_Content_upload_detail_converter_filename);
    bnet_JsonSubString_CopyTo_256_1(&filename, &upload->filename);
    if (bnet_ElementNode_GetUnsignedLongLong(object, "upload_id", &upload->uploadId))
        return error->assign(str_Content_upload_detail_converter_upload_i);
    EscapedStringView content;
    if (bnet_ElementNode_GetString(object, "content_id", &content))
        return error->assign(str_Content_upload_detail_converter_content);
    bnet_JsonSubString_CopyTo_10_1(&content, &upload->contentId);
    if (multipart) {
        unsigned __int64 bytesUploaded;
        bnet_ElementNode_GetUnsignedLongLong(object, "bytes_uploaded", &bytesUploaded);
        upload->bytesUploaded = bytesUploaded;
        unsigned __int64 numberOfParts;
        bnet_ElementNode_GetSizeType(object, "number_of_parts", &numberOfParts);
        upload->numberOfParts = numberOfParts;
    }
    *result = 0;
}
