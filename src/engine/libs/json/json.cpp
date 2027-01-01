#include "os/csysstring.h"
#include "resource/cresource.h"
#include "resource/cresourceinstance.h"
#include "runtime/cpassthroughresource.h"
#include "animation/cskeletonresource.h"
#include "gs/cgtexturestreamingresource.h"
#include "gs/cgstandaloneshader.h"
#include "gs/cgfseffectsresource.h"
#include "gs/cgmeshlistresource.h"
#include "gs/cgvisibilityresource.h"
#include "engine/libs/simd/intrin_x86.h"
#include "engine/libs/presence/cpresencefactory.h"
#include "engine/libs/essentials/ccomputesizestream.h"
#include "engine/libs/io/serializers.h"
#include "animation/canimsetresource.h"
#include "runtime/cquantizerresource.h"
#include "archive/carchiveresource.h"
#include "essentials/callocator.h"
#include "essentials/celephantallocator.h"
#include "error/cerrmsg.h"
#include "containers/cfastallocator.h"
#include "io/cfilesp.h"
#include "io/cfiletypes.h"
#include "containers/cfixedstring.h"
#include "essentials/cglobal.h"
#include "json/json.h"
#include "containers/cmemparms.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "audio/symbols/csoundsymbol.h"
#include "containers/cstring.h"
#include "essentials/csymbol64.h"
#include "os/csystime.h"
#include "essentials/cmemoryelephant.h"
#include "containers/cflags.h"
#include "essentials/callocatorselect.h"
#include "containers/ctable.h"
#include "containers/chashtable.h"
#include <jansson.h>
#include "error/cerrordb.h"
#include "io/cfile.h"
#include "essentials/csymbol.h"
#include <stdlib.h>
#include "os/csysfile.h"
#include "error/errormacros.h"

namespace NRadEngine {
typedef CHashTable<void *, unsigned __int64, &CastHashKey<unsigned __int64> > CJsonCache;

inline unsigned int CJson::ToolMode() { return mmode == 0; }
#define JSON_SCOPE CAllocatorSelect sel_(CJson::GetAllocator())

}
namespace NRadEngine {
static void StripComments(char *buffer, unsigned __int64 &len) {
    unsigned __int64 count = len;
    if (!count) return;
    unsigned char quote = 0;
    unsigned char comment = 0;
    unsigned __int64 j = 0;
    for (unsigned __int64 i = 0; i < count; ++i) {
        switch (buffer[i]) {
        case '\\':
            if (!comment) {
                buffer[j++] = buffer[i++];
                buffer[j++] = buffer[i]; }
            break;
        case '"': case '\'':
            if (!comment) {
                buffer[j++] = buffer[i];
                if (!quote) quote = buffer[i];
                else if (quote == buffer[i]) quote = 0; }
            break;
        case '/':
            if (!quote) {
                if (buffer[i + 1] == '/') {
                    buffer[j++] = '\n';
                    while (buffer[++i] != '\n' && buffer[i]) {}
                } else if (buffer[i + 1] == '*') {
                    comment = 1;
                    i++;
                } else if (!comment) buffer[j++] = buffer[i];
            } else buffer[j++] = buffer[i];
            break;
        case '*':
            if (!quote && comment) {
                if (buffer[i + 1] == '/') {
                    comment = 0;
                    i++; }
            } else buffer[j++] = buffer[i];
            break;
        case '\n':
            buffer[j++] = buffer[i];
            break;
        default:
            if (!comment)
                buffer[j++] = buffer[i];
            break; } }
    unsigned __int64 lastcomma = (unsigned __int64)-1;
    for (unsigned __int64 i = 0; i < j; ++i) {
        switch (buffer[i]) {
        case ',':
            lastcomma = i;
            break;
        case ']': case '}':
            if (lastcomma != (unsigned __int64)-1)
                buffer[lastcomma] = ' ';
            break;
        default:
            if (!CSysString::IsWhiteSpace(buffer[i]))
                lastcomma = (unsigned __int64)-1;
            break; } }
    buffer[j] = 0;
    len = j; }
}
namespace NRadEngine {
static void *JsonMalloc_(size_t size) { CAllocator *falloc = CJson::GetAllocator(); return falloc->Alloc(size); }
}
namespace NRadEngine {
static void JsonFree_(void *mem) { CAllocator *falloc = CJson::GetAllocator(); falloc->Free(mem); }
}
namespace NRadEngine {
static void ReportJsonError_(const char *msg) {
    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "\n"); } while (0);
    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "%s", msg); } while (0);
    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "\n"); } while (0);
}
}
namespace NRadEngine {
static const char *Context(const char *ctx) { return ctx && ctx[0] ? ctx : "<unknown>"; }
}
namespace NRadEngine {
static json_t *InArray(json_t *array, const char *ctx, unsigned __int64 i, unsigned int report) {
    json_t *j = 0;
    if (array && array->type == JSON_ARRAY)
        j = json_array_get(array, i);
    if (report && !j) {
        CFixedStringT<1024> error;
        error.SPrintF("$ json path: index %llu not found in %s.", i, Context(ctx));
        ReportJsonError_(error.Ascii()); }
    return j; }
}
namespace NRadEngine {
static json_t *InObject(json_t *object, const char *ctx, const char *key, unsigned int report) {
    json_t *j = 0;
    if (object && object->type == JSON_OBJECT && key && key[0])
        j = json_object_get(object, key);
    if (report && !j) {
        CFixedStringT<1024> error;
        error.SPrintF("$ json path: %s: { %s } not found.", Context(ctx), key);
        ReportJsonError_(error.Ascii()); }
    return j; }
}
namespace NRadEngine {
static json_t *AddObjectToObject(json_t *parent, const char *ctx, const char *key) {
    if (!key || key[0] == 0) {
        CFixedStringT<1024> error;
        error.SPrintF("$ json path: adding an object to %s requires a key.", Context(ctx));
        ReportJsonError_(error.Ascii());
        return 0; }
    json_t *object = json_object_get(parent, key);
    if (object && json_is_null(object))
        object = 0;
    if (object) {
        if (json_is_object(object))
            return object;
        CFixedStringT<1024> error;
        error.SPrintF("$ json path: cannot change type of %s: { %s }", Context(ctx), key);
        ReportJsonError_(error.Ascii());
        return 0; }
    if (json_object_set_new(parent, key, json_object())) {
        CFixedStringT<1024> error;
        error.SPrintF("$ json path: error adding object %s: { %s }", Context(ctx), key);
        ReportJsonError_(error.Ascii());
        return 0; }
    return json_object_get(parent, key); }
}
namespace NRadEngine {
static json_t *AddArrayToObject(json_t *parent, const char *ctx, const char *key) {
    if (!key || key[0] == 0) {
        CFixedStringT<1024> error;
        error.SPrintF("$ json path: adding an array to %s requires a key.", Context(ctx));
        ReportJsonError_(error.Ascii());
        return 0; }
    json_t *array = json_object_get(parent, key);
    if (array && json_is_null(array))
        array = 0;
    if (array) {
        if (json_is_array(array))
            return array;
        CFixedStringT<1024> error;
        error.SPrintF("$ json path: cannot change type of %s: { %s }", Context(ctx), key);
        ReportJsonError_(error.Ascii());
        return 0; }
    if (json_object_set_new(parent, key, json_array())) {
        CFixedStringT<1024> error;
        error.SPrintF("$ json path: error adding array %s: { %s }", Context(ctx), key);
        ReportJsonError_(error.Ascii());
        return 0; }
    return json_object_get(parent, key); }
}
namespace NRadEngine {
static json_t *AddObjectToArray(json_t *parent, const char *ctx, unsigned __int64 index) {
    json_t *object = json_array_get(parent, index);
    if (object && !json_is_null(object)) {
        if (json_is_object(object))
            return object;
        CFixedStringT<1024> error;
        error.SPrintF("$ json path: cannot change type of %s..[%llu]", Context(ctx), index);
        ReportJsonError_(error.Ascii());
        return 0; }
    if (!object) {
        const unsigned __int64 count = json_array_size(parent);
        for (unsigned __int64 i = 0, toadd = index + 1 - count; i < toadd; ++i)
            json_array_append_new(parent, json_null());
        object = json_array_get(parent, index); }
    if (json_array_set_new(parent, index, json_object())) {
        CFixedStringT<1024> error;
        error.SPrintF("$ json path: error adding object at %s..[%llu]", Context(ctx), index);
        ReportJsonError_(error.Ascii());
        return 0; }
    return json_array_get(parent, index); }
}
namespace NRadEngine {
static json_t *AddArrayToArray(json_t *parent, const char *ctx, unsigned __int64 index) {
    json_t *array = json_array_get(parent, index);
    if (array && !json_is_null(array)) {
        if (json_is_array(array))
            return array;
        CFixedStringT<1024> error;
        error.SPrintF("$ json path: cannot change type of %s..[%llu]", Context(ctx), index);
        ReportJsonError_(error.Ascii());
        return 0; }
    if (!array) {
        const unsigned __int64 count = json_array_size(parent);
        for (unsigned __int64 i = 0, toadd = index + 1 - count; i < toadd; ++i)
            json_array_append_new(parent, json_null());
        array = json_array_get(parent, index); }
    if (json_array_set_new(parent, index, json_array())) {
        CFixedStringT<1024> error;
        error.SPrintF("$ json path: error adding array at %s..[%llu]", Context(ctx), index);
        ReportJsonError_(error.Ascii());
        return 0; }
    return json_array_get(parent, index); }
}
namespace NRadEngine {
static void SetStringInObject(json_t *object, const char *key, const char *value, const char *path) {
    json_t *j = json_object_get(object, key);
    if (j && json_is_null(j) == 0 && json_is_string(j) == 0) {
        CFixedStringT<1024> error;
        error.SPrintF("$ json path: cannot change type of [%s] to string", path);
        ReportJsonError_(error.Ascii());
        return; }
    json_object_del(object, key);
    json_object_set_new(object, key, json_string(value)); }
}
namespace NRadEngine {
static void SetStringInArray(json_t *array, unsigned __int64 index, const char *value, const char *path) {
    json_t *j = json_array_get(array, index);
    if (json_is_null(j) == 0 && json_is_string(j) == 0) {
        CFixedStringT<1024> error;
        error.SPrintF("$ json path: cannot change type of [%s] to string", path);
        ReportJsonError_(error.Ascii());
        return; }
    json_array_set_new(array, index, json_string(value)); }
}
namespace NRadEngine {
static void SetIntInObject(json_t *object, const char *key, __int64 value, const char *path) {
    json_t *j = json_object_get(object, key);
    if (j && json_is_null(j) == 0 && json_is_integer(j) == 0) {
        CFixedStringT<1024> error;
        error.SPrintF("$ json path: cannot change type of [%s] to integer", path);
        ReportJsonError_(error.Ascii());
        return; }
    json_object_del(object, key);
    json_object_set_new(object, key, json_integer(value)); }
}
namespace NRadEngine {
static void SetIntInArray(json_t *array, unsigned __int64 index, __int64 value, const char *path) {
    json_t *j = json_array_get(array, index);
    if (json_is_null(j) == 0 && json_is_integer(j) == 0) {
        CFixedStringT<1024> error;
        error.SPrintF("$ json path: cannot change type of [%s] to integer", path);
        ReportJsonError_(error.Ascii());
        return; }
    json_array_set_new(array, index, json_integer(value)); }
}
namespace NRadEngine {
static void SetRealInObject(json_t *object, const char *key, double value, const char *path) {
    json_t *j = json_object_get(object, key);
    if (j && json_is_null(j) == 0 && json_is_real(j) == 0 && json_is_integer(j) == 0) {
        CFixedStringT<1024> error;
        error.SPrintF("$ json path: cannot change type of [%s] to real", path);
        ReportJsonError_(error.Ascii());
        return; }
    json_object_del(object, key);
    json_object_set_new(object, key, json_real(value)); }
}
namespace NRadEngine {
static void SetRealInArray(json_t *array, unsigned __int64 index, double value, const char *path) {
    json_t *j = json_array_get(array, index);
    if (json_is_null(j) == 0 && json_is_real(j) == 0 && json_is_integer(j) == 0) {
        CFixedStringT<1024> error;
        error.SPrintF("$ json path: cannot change type of [%s] to real", path);
        ReportJsonError_(error.Ascii());
        return; }
    json_array_set_new(array, index, json_real(value)); }
}
namespace NRadEngine {
static void SetBooleanInObject(json_t *object, const char *key, unsigned int value, const char *path) {
    json_t *j = json_object_get(object, key);
    if (j && json_is_null(j) == 0 && json_is_boolean(j) == 0) {
        CFixedStringT<1024> error;
        error.SPrintF("$ json path: cannot change type of [%s] to boolean", path);
        ReportJsonError_(error.Ascii());
        return; }
    json_object_del(object, key);
    json_object_set_new(object, key, value ? json_true() : json_false()); }
}
namespace NRadEngine {
static void SetBooleanInArray(json_t *array, unsigned __int64 index, unsigned int value, const char *path) {
    json_t *j = json_array_get(array, index);
    if (json_is_null(j) == 0 && json_is_boolean(j) == 0) {
        CFixedStringT<1024> error;
        error.SPrintF("$ json path: cannot change type of [%s] to boolean", path);
        ReportJsonError_(error.Ascii());
        return; }
    json_array_set_new(array, index, value ? json_true() : json_false()); }
}
namespace NRadEngine {
static const char *NextKey_(const char *path, CFixedStringT<1024> &key) {
    unsigned __int64 j = 0;
    while (*path && *path != '|' && *path != '[')
        key[j++] = *path++;
    key[j] = 0;
    return path; }
static const char *NextClosedSquare_(const char *path, CFixedStringT<1024> &key) {
    unsigned __int64 j = 0;
    while (*path && *path != ']')
        key[j++] = *path++;
    key[j] = 0;
    return path; }
static const char *NextExpected_(const char *path, CJson::EJsonType &expected) {
    if (*path == '|') { expected = CJson::eObject; return path + 1; }
    if (*path == '[') { expected = CJson::eArray; return path + 1; }
    expected = CJson::eNull;
    return 0; }
static const char *NextKey(const char *path, CFixedStringT<1024> &key, CJson::EJsonType &expected) {
    return NextExpected_(NextKey_(path, key), expected); }
}
namespace NRadEngine {
static const char *NextIndex(const char *path, unsigned __int64 &index, CJson::EJsonType &expected) {
    index = (unsigned __int64)-1;
    CFixedStringT<1024> key;
    path = NextClosedSquare_(path, key);
    if (*path != ']' || !CSysString::IsUInt64(key.Ascii(), 10))
        return 0;
    path++;
    if (*path && *path != '[' && *path != '|')
        return 0;
    index = CSysString::ToUInt64(key.Ascii(), 10);
    return NextExpected_(path, expected); }
}
namespace NRadEngine {
static json_t *FindInArray(const char *path, json_t *current, const char *ctx, unsigned int report);
}
namespace NRadEngine {
static json_t *FindInObject(const char *path, json_t *current, const char *ctx, unsigned int report) {
    if (!current || !json_is_object(current)) {
        if (report) {
            CFixedStringT<1024> error;
            error.SPrintF("$ json path: %s is not an object.", Context(ctx));
            ReportJsonError_(error.Ascii()); }
        return 0; }
    CFixedStringT<1024> key;
    CJson::EJsonType expected;
    const char *path_ = NextKey(path, key, expected);
    switch (expected) {
    case CJson::eObject: {
        json_t *object = InObject(current, ctx, key.Ascii(), report);
        return object ? FindInObject(path_, object, key.Ascii(), report) : 0; }
    case CJson::eArray: {
        json_t *array = InObject(current, ctx, key.Ascii(), report);
        return array ? FindInArray(path_, array, key.Ascii(), report) : 0; }
    }
    return InObject(current, ctx, key.Ascii(), report); }
}
namespace NRadEngine {
static json_t *FindInArray(const char *path, json_t *current, const char *ctx, unsigned int report) {
    if (!current || !json_is_array(current)) {
        if (report) {
            CFixedStringT<1024> error;
            error.SPrintF("$ json path: %s is not an array.", Context(ctx));
            ReportJsonError_(error.Ascii()); }
        return 0; }
    unsigned __int64 index;
    CJson::EJsonType expected;
    const char *path_ = NextIndex(path, index, expected);
    if (index == (unsigned __int64)-1) {
        if (report) {
            CFixedStringT<1024> error;
            error.SPrintF("$ json path: invalid index for array %s.", Context(ctx));
            ReportJsonError_(error.Ascii()); }
        return 0; }
    switch (expected) {
    case CJson::eObject: {
        json_t *object = InArray(current, ctx, index, report);
        return object ? FindInObject(path_, object, ctx, report) : 0; }
    case CJson::eArray: {
        json_t *array = InArray(current, ctx, index, report);
        return array ? FindInArray(path_, array, ctx, report) : 0; }
    }
    return InArray(current, ctx, index, report); }
}
namespace NRadEngine {
static json_t *Cached_(CSymbol64 key, CJsonCache *cache) {
    if (!cache) { ReportJsonError_("$ json: invalid cached query."); return 0; }
    void **j = cache->Resolve((unsigned __int64)key.value);
    return j ? (json_t *)*j : 0; }
}
namespace NRadEngine {
static json_t *Resolve(const char *path, json_t *root, unsigned int report, CJsonCache *cache) {
    if (!path) { if (report) ReportJsonError_("$ json path: invalid path."); return 0; }
    if (*path == '|' || *path == '[') path++;
    if (!*path) return root;
    int isObj = json_is_object(root), isArr = json_is_array(root);
    if (!isObj && !isArr) { if (report) ReportJsonError_("$ json path: invalid root."); return 0; }
    if (cache) {
        unsigned __int64 key = CSymbol64::CalculateSymbolValue(path, -1, 0, (unsigned __int64)-1, 1);
        void **p = cache->Resolve(key);
        json_t *j = 0;
        if (report && !p) { CFixedStringT<1024> m; m.SPrintF("$ json path: %s: not found in cache.", path); ReportJsonError_(m.Ascii()); }
        else if (p) j = (json_t *)*p;
        return j; }
    if (isArr) return FindInArray(path, root, "<root>", report);
    return FindInObject(path, root, "<root>", report); }
}
namespace NRadEngine {
static json_t *CreateInArray(const char *path, json_t *current, const char *ctx, const char *&path_, unsigned __int64 &index_);
}
namespace NRadEngine {
static json_t *CreateInObject(const char *path, json_t *current, const char *ctx, const char *&path_, unsigned __int64 &index_) {
    if (!current || !json_is_object(current)) {
        CFixedStringT<1024> error;
        error.SPrintF("$ json path: %s is not an object.", Context(ctx));
        ReportJsonError_(error.Ascii());
        return 0; }
    CFixedStringT<1024> key;
    CJson::EJsonType expected;
    path_ = NextKey(path, key, expected);
    switch (expected) {
    case CJson::eObject: {
        json_t *object = AddObjectToObject(current, ctx, key.Ascii());
        return object ? CreateInObject(path_, object, key.Ascii(), path_, index_) : 0; }
    case CJson::eArray: {
        json_t *array = AddArrayToObject(current, ctx, key.Ascii());
        return array ? CreateInArray(path_, array, key.Ascii(), path_, index_) : 0; }
    }
    path_ = path;
    return current; }
}
namespace NRadEngine {
static json_t *CreateInArray(const char *path, json_t *current, const char *ctx, const char *&path_, unsigned __int64 &index_) {
    if (!current || !json_is_array(current)) {
        CFixedStringT<1024> error;
        error.SPrintF("$ json path: %s is not an array.", Context(ctx));
        ReportJsonError_(error.Ascii());
        return 0; }
    CJson::EJsonType expected;
    path_ = NextIndex(path, index_, expected);
    if (index_ == (unsigned __int64)-1) {
        CFixedStringT<1024> error;
        error.SPrintF("$ json path: invalid index for array %s.", Context(ctx));
        ReportJsonError_(error.Ascii());
        return 0; }
    switch (expected) {
    case CJson::eObject: {
        json_t *object = AddObjectToArray(current, ctx, index_);
        return object ? CreateInObject(path_, object, ctx, path_, index_) : 0; }
    case CJson::eArray: {
        json_t *array = AddArrayToArray(current, ctx, index_);
        return array ? CreateInArray(path_, array, ctx, path_, index_) : 0; }
    }
    path_ = path;
    const unsigned __int64 count = json_array_size(current);
    if (index_ >= count) {
        for (unsigned __int64 i = 0, toadd = index_ + 1 - count; i < toadd; ++i)
            json_array_append_new(current, json_null()); }
    return current; }
}
namespace NRadEngine {
static json_t *Create(const char *path, json_t **root, const char *&path_, unsigned __int64 &index_) {
    if (!path) { ReportJsonError_("$ json path: invalid path."); return 0; }
    if (*path == '|') path++;
    else if (*path == '[') { path++; if (!*root) *root = json_array(); }
    if (!*root) *root = json_object();
    const unsigned int isobject = json_is_object(*root), isarray = json_is_array(*root);
    if (!isobject && !isarray) { ReportJsonError_("$ json path: invalid root type."); return 0; }
    if (isarray) return CreateInArray(path, *root, "<root>", path_, index_);
    return CreateInObject(path, *root, "<root>", path_, index_); }
}
namespace NRadEngine {
static void ClearInArray(const char *path, json_t *current, const char *ctx, unsigned int report);
}
namespace NRadEngine {
static void ClearInObject(const char *path, json_t *current, const char *ctx, unsigned int report) {
    if (!current || !json_is_object(current)) {
        if (report) {
            CFixedStringT<1024> error;
            error.SPrintF("$ json path: %s is not an object.", Context(ctx));
            ReportJsonError_(error.Ascii()); }
        return; }
    CFixedStringT<1024> key;
    CJson::EJsonType expected;
    const char *path_ = NextKey(path, key, expected);
    switch (expected) {
    case CJson::eObject: {
        json_t *object = InObject(current, ctx, key.Ascii(), report);
        if (object)
            ClearInObject(path_, object, key.Ascii(), report);
        return; }
    case CJson::eArray: {
        json_t *array = InObject(current, ctx, key.Ascii(), report);
        if (array)
            ClearInArray(path_, array, key.Ascii(), report);
        return; }
    }
    json_t *found = InObject(current, ctx, key.Ascii(), report);
    if (found)
        json_object_del(current, key.Ascii()); }
}
namespace NRadEngine {
static void ClearInArray(const char *path, json_t *current, const char *ctx, unsigned int report) {
    if (!current || !json_is_array(current)) {
        if (report) {
            CFixedStringT<1024> error;
            error.SPrintF("$ json path: %s is not an array.", Context(ctx));
            ReportJsonError_(error.Ascii()); }
        return; }
    unsigned __int64 index;
    CJson::EJsonType expected;
    const char *path_ = NextIndex(path, index, expected);
    if (index == (unsigned __int64)-1) {
        if (report) {
            CFixedStringT<1024> error;
            error.SPrintF("$ json path: invalid index for array %s.", Context(ctx));
            ReportJsonError_(error.Ascii()); }
        return; }
    switch (expected) {
    case CJson::eObject: {
        json_t *object = InArray(current, ctx, index, report);
        if (object)
            ClearInObject(path_, object, ctx, report);
        return; }
    case CJson::eArray: {
        json_t *array = InArray(current, ctx, index, report);
        if (array)
            ClearInArray(path_, array, ctx, report);
        return; }
    }
    json_t *found = InArray(current, ctx, index, report);
    if (found)
        json_array_set_new(current, index, json_null()); }
}
namespace NRadEngine {
static void ClearPath(const char *path, json_t **root, unsigned int report) {
    if (!path) { if (report) ReportJsonError_("$ json path: invalid path."); return; }
    if (*path == '|') path++;
    if (!*path) { json_decref(*root); *root = 0; return; }
    const unsigned int isobject = json_is_object(*root), isarray = json_is_array(*root);
    if (!isobject && !isarray) { if (report) ReportJsonError_("$ json path: invalid root."); return; }
    if (isarray) ClearInArray(path, *root, "<root>", report);
    else ClearInObject(path, *root, "<root>", report); }
}
namespace NRadEngine {
static CJson::EJsonType JsonTypeOf_(json_t *j) {
    if (j) switch (j->type) { case JSON_OBJECT: return CJson::eObject; case JSON_ARRAY: return CJson::eArray; case JSON_STRING: return CJson::eString;
        case JSON_INTEGER: return CJson::eInt; case JSON_REAL: return CJson::eReal; case JSON_TRUE: case JSON_FALSE: return CJson::eBoolean; }
    return CJson::eNull; }

}
namespace NRadEngine {
void CJson::PopulateCache(const char *path, CJsonCache *cache_) {
    json_t *j = Resolve(path, (json_t *)root, 1, 0);
    if (path[0] == '|') path++;
    else if (path[0] == '[') path++;
    CSymbol64 key = TmpSym(path[0] ? path : "|");
    cache_->FindOrCreate(key.value) = j;
    EJsonType type = JsonTypeOf_(j);
    if (type == eObject) {
        for (void *iter = Next(path); iter; iter = Next(path, iter)) {
            const char *name = NameAt(iter);
            PopulateCache(MakeTStrPrintF<512>("%s|%s", path, name), cache_); } }
    else if (type == eArray) {
        const unsigned __int64 count = Count(path);
        for (unsigned __int64 i = 0; i < count; ++i)
            PopulateCache(MakeTStrPrintF<512>("%s[%llu]", path, i), cache_); } }
}
namespace NRadEngine {
void CJson::Initialize(__int64 mode, unsigned __int64 pagesize, unsigned __int64 numpages, const unsigned __int64 (&blocksizes)[24], CAllocator *allocator,
    unsigned int threadsafe) {
    if (mode == 1) {
        mmode = mode;
        mspace = RAD_NEW(CFastAllocator);
        mspace->Setup(allocator, "Json Fast Heap", pagesize, numpages, blocksizes);
        json_set_alloc_funcs(JsonMalloc_, JsonFree_);
        mspace->SetThreadSafe(threadsafe ? 1 : 0); }
    else
        mmode = mode; }
}
namespace NRadEngine {
void CJson::Terminate() {
    if (mspace) {
        json_set_alloc_funcs(0, 0);
        RAD_DELETE((CAllocator *)mspace);
        mspace = 0; }
    mmode = 0; }
}
namespace NRadEngine {
CJson::CJson() : root(0), cache(0) {}
}
namespace NRadEngine {
CJson::~CJson() { ResetCache(); Clear("", 1); }
}
namespace NRadEngine {
inline CAllocator *CJson::GetAllocator() { if (GameMode()) return (CAllocator *)mspace; return &CMemoryContext::Current(); }
}
namespace NRadEngine {
unsigned int CJson::Valid(const char *name) const { JSON_SCOPE; return Resolve(name, (json_t *)root, 0, cache) != 0; }
unsigned int CJson::Valid(CSymbol64 key) const { return Cached_(key, cache) != 0; }
unsigned int CJson::InvalidOrNull(const char *path) const { JSON_SCOPE; json_t *value = Resolve(path, (json_t *)root, 0, cache); return !value || value->type == 7; }
unsigned int CJson::IsString(const char *name) const { JSON_SCOPE; json_t *j = Resolve(name, (json_t *)root, 0, cache); return json_is_string(j); }
unsigned int CJson::IsInt(const char *name) const { JSON_SCOPE; json_t *j = Resolve(name, (json_t *)root, 0, cache); return json_is_integer(j); }
unsigned int CJson::IsBoolean(const char *name) const { JSON_SCOPE; json_t *j = Resolve(name, (json_t *)root, 0, cache); return json_is_boolean(j); }
unsigned int CJson::IsReal(const char *name) const { JSON_SCOPE; json_t *j = Resolve(name, (json_t *)root, 0, cache); return json_is_number(j); }
unsigned int CJson::IsSymbol(const char *name) const { JSON_SCOPE; json_t *j = Resolve(name, (json_t *)root, 0, cache); return json_is_string(j) || json_is_integer(j); }
const char *CJson::TString(const char *name, const char *def, unsigned int report) const { JSON_SCOPE;
    json_t *j = Resolve(name, (json_t *)root, report, cache);
    if (j && j->type == 2) return json_string_value(j);
    if (report) { CFixedStringT<1024> error; error.SPrintF("$ json path: [%s] not found or not a string.", name); ReportJsonError_(error.Ascii()); }
    return def; }
CSymbol64 CJson::Symbol(const char *name, CSymbol64 def, unsigned int report) const { JSON_SCOPE;
    json_t *j = Resolve(name, (json_t *)root, report, cache);
    EJsonType type = JsonTypeOf_(j);
    if (type == eString) return LocalSym(json_string_value(j));
    else if (type == eInt) return CSymbol64(json_integer_value(j));
    else return def; }
__int64 CJson::Int(const char *name, __int64 def, unsigned int report) const { JSON_SCOPE;
    json_t *j = Resolve(name, (json_t *)root, report, cache);
    if (j && j->type == 3) return json_integer_value(j);
    if (report) { CFixedStringT<1024> error; error.SPrintF("$ json path: [%s] not found or not an integer.", name); ReportJsonError_(error.Ascii()); }
    return def; }
double CJson::LReal(const char *name, double def, unsigned int report) const { JSON_SCOPE;
    json_t *j = Resolve(name, (json_t *)root, report, cache);
    if (!j) { if (report) { CFixedStringT<1024> error; error.SPrintF("$ json path: [%s] not found.", name); ReportJsonError_(error.Ascii()); } return def; }
    if (j->type == 4) return json_real_value(j);
    if (j->type == 3) return (double)json_integer_value(j);
    if (report) { CFixedStringT<1024> error; error.SPrintF("$ json path: [%s] not a real.", name); ReportJsonError_(error.Ascii()); }
    return def; }
float CJson::Real(const char *name, float def, unsigned int flags) const { return (float)LReal(name, def, flags); }
unsigned int CJson::Boolean(const char *name, unsigned int def, unsigned int report) const { JSON_SCOPE;
    json_t *j = Resolve(name, (json_t *)root, report, cache);
    if (j && (j->type == 5 || j->type == 6)) return j->type == 5;
    if (report) { CFixedStringT<1024> error; error.SPrintF("$ json path: [%s] not found or not a boolean.", name); ReportJsonError_(error.Ascii()); }
    return def; }
CJson::EJsonType CJson::TypeOf(const char *name) const { JSON_SCOPE; json_t *j = Resolve(name, (json_t *)root, 0, cache);
    return JsonTypeOf_(j); }
}
namespace NRadEngine {
unsigned __int64 CJson::Count(const char *name) const { JSON_SCOPE; json_t *j = Resolve(name, (json_t *)root, 0, cache);
    if (j) { if (j->type == 0) return json_object_size(j); if (j->type == 1) return json_array_size(j); }
    return 0; }
}
namespace NRadEngine {
unsigned int CJson::IsString(CSymbol64 key) const { json_t *j = Cached_(key, cache); return j && j->type == 2; }
unsigned int CJson::IsInt(CSymbol64 key) const { json_t *j = Cached_(key, cache); return j && j->type == 3; }
unsigned int CJson::IsBoolean(CSymbol64 key) const { json_t *j = Cached_(key, cache); return j && (j->type == 5 || j->type == 6); }
unsigned int CJson::IsReal(CSymbol64 key) const { json_t *j = Cached_(key, cache); return j && (j->type == 3 || j->type == 4); }
unsigned int CJson::IsSymbol(CSymbol64 key) const { json_t *j = Cached_(key, cache); return j && (j->type == 2 || j->type == 3); }
const char *CJson::TString(CSymbol64 key, const char *def) const { json_t *j = Cached_(key, cache); if (j && j->type == 2) return json_string_value(j); return def; }
CSymbol64 CJson::Symbol(CSymbol64 key, CSymbol64 def) const {
    EJsonType t = TypeOf(key);
    return t == eString ? LocalSym(TString(key, ""))
         : t == eInt ? CSymbol64(Int(key, 0)) : def; }
__int64 CJson::Int(CSymbol64 key, __int64 def) const { json_t *j = Cached_(key, cache); if (j && j->type == 3) return json_integer_value(j); return def; }
double CJson::LReal(CSymbol64 key, double def) const { json_t *j = Cached_(key, cache); if (j) { if (j->type == 4) return json_real_value(j); if (j->type == 3) return (double)json_integer_value(j); } return def; }
float CJson::Real(CSymbol64 key, float def) const { return (float)LReal(key, def); }
unsigned int CJson::Boolean(CSymbol64 key, unsigned int def) const { json_t *j = Cached_(key, cache); if (json_is_boolean(j)) return json_is_true(j); return def; }
CJson::EJsonType CJson::TypeOf(CSymbol64 key) const { json_t *j = Cached_(key, cache);
    if (j) { switch (j->type) { case 0: return eObject; case 1: return eArray; case 2: return eString; case 3: return eInt;
        case 4: return eReal; case 5: case 6: return eBoolean; } }
    return eNull; }
}
namespace NRadEngine {
void *CJson::Next(const char *name, void *it) const { JSON_SCOPE; json_t *j = Resolve(name, (json_t *)root, 0, cache);
    if (j && j->type == 0) { if (it) return json_object_iter_next(j, it); return json_object_iter(j); }
    return 0; }
}
namespace NRadEngine {
const char *CJson::NameAt(void *it) const { JSON_SCOPE; return it ? json_object_iter_key(it) : 0; }
}
namespace NRadEngine {
void CJson::SetString(const char *name, const char *v) {
    if (Cached()) { ReportJsonError_(MakeTStrPrintF<512>("$ json path: %s: ERROR, json db is cached, read only.", name).Ascii()); return; }
    JSON_SCOPE; const char *rest; unsigned __int64 index;
    json_t *n = Create(name, (json_t **)&root, rest, index);
    if (n) { if (json_is_object(n)) SetStringInObject(n, rest, v, name); else SetStringInArray(n, index, v, name); } }
}
namespace NRadEngine {
void CJson::SetSymbol(const char *name, CSymbol64 v) { SetInt(name, v.value); }
}
namespace NRadEngine {
void CJson::SetInt(const char *name, __int64 v) {
    if (Cached()) { ReportJsonError_(MakeTStrPrintF<512>("$ json path: %s: ERROR, json db is cached, read only.", name).Ascii()); return; }
    JSON_SCOPE; const char *rest; unsigned __int64 index;
    json_t *n = Create(name, (json_t **)&root, rest, index);
    if (n) { if (json_is_object(n)) SetIntInObject(n, rest, v, name); else SetIntInArray(n, index, v, name); } }
}
namespace NRadEngine {
void CJson::SetLReal(const char *name, double v) {
    if (Cached()) { ReportJsonError_(MakeTStrPrintF<512>("$ json path: %s: ERROR, json db is cached, read only.", name).Ascii()); return; }
    JSON_SCOPE; const char *rest; unsigned __int64 index;
    json_t *n = Create(name, (json_t **)&root, rest, index);
    if (n) { if (json_is_object(n)) SetRealInObject(n, rest, v, name); else SetRealInArray(n, index, v, name); } }
}
namespace NRadEngine {
void CJson::SetReal(const char *name, float v) { SetLReal(name, v); }
}
namespace NRadEngine {
void CJson::SetBoolean(const char *name, unsigned int v) {
    if (Cached()) { ReportJsonError_(MakeTStrPrintF<512>("$ json path: %s: ERROR, json db is cached, read only.", name).Ascii()); return; }
    JSON_SCOPE; const char *rest; unsigned __int64 index;
    json_t *n = Create(name, (json_t **)&root, rest, index);
    if (n) { if (json_is_object(n)) SetBooleanInObject(n, rest, v, name); else SetBooleanInArray(n, index, v, name); } }
}
namespace NRadEngine {
void CJson::SetNull(const char *name) {
    if (Cached()) { ReportJsonError_(MakeTStrPrintF<512>("$ json path: %s: ERROR, json db is cached, read only.", name).Ascii()); return; }
    JSON_SCOPE; const char *rest; unsigned __int64 index;
    json_t *n = Create(name, (json_t **)&root, rest, index);
    if (n) { if (n->type == 0) { const char *k = rest; json_object_del(n, k); json_object_set_new(n, k, json_null()); }
        else { unsigned __int64 i = index; json_array_set_new(n, i, json_null()); } } }
}
namespace NRadEngine {
void CJson::Clear(const char *name, unsigned int report) {
    if (Cached()) { ReportJsonError_(MakeTStrPrintF<512>("$ json path: %s: ERROR, json db is cached, read only.", name).Ascii()); return; }
    JSON_SCOPE; ClearPath(name, (json_t **)&root, report); }
}
namespace NRadEngine {
void CJson::Remove(const char *name, unsigned __int64 index, unsigned int report) {
    if (Cached()) { ReportJsonError_(MakeTStrPrintF<512>("$ json path: %s: ERROR, json db is cached, read only.", name).Ascii()); return; }
    JSON_SCOPE;
    json_t *j = Resolve(name, (json_t *)root, report, cache);
    if (json_is_array(j)) {
        if (json_array_remove(j, index) && report) { CFixedStringT<1024> m; m.SPrintF("$ json path: invalid index for array %s.", "<root>");
            ReportJsonError_(m.Ascii()); } }
    else if (report) { CFixedStringT<1024> error; error.SPrintF("$ json path: [%s] not found or not an array.", name); ReportJsonError_(error.Ascii()); } }
}
namespace NRadEngine {
void CJson::EncodeTo(CString &buffer, unsigned int sortbykey, unsigned int pretty, unsigned int padded) const {
    JSON_SCOPE;
    size_t opts = (pretty ? JSON_INDENT(4) : JSON_COMPACT) | (sortbykey ? JSON_SORT_KEYS : 0) | JSON_REAL_PRECISION(8);
    char *json = json_dumps((json_t *)root, opts);
    if (json) {
        if (pretty || !padded) buffer = json;
        else {
            buffer = "";
            const char *begin = json; unsigned __int64 linecount = 0; unsigned int escaped = 0; unsigned int inquote = 0;
            for (unsigned __int64 i = 0; ; ++i) {
                if (json[i] == '"' && (!inquote || !escaped))
                    inquote = !inquote;
                escaped = json[i] == '\\';
                ++linecount;
                if (json[i] == 0 || (!inquote && json[i] == ',')) {
                    buffer.Append(begin, linecount);
                    if (json[i] == 0) break;
                    while (linecount & 7) { buffer.Append(' '); ++linecount; }
                    linecount = 0;
                    begin = json + i + 1; } } }
        if (ToolMode()) free(json);
        else JsonFree_(json); }
    else buffer = "{}"; }
int CJson::DecodeFrom(const char *s, unsigned __int64 n) { JSON_SCOPE;
    ResetCache();
    if (s && n) { json_error_t e; json_t *j = json_loadb(s, n, JSON_REJECT_DUPLICATES, &e);
        if (!j) return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/json/json.cpp", 0x6c3, RAD_SYM("Json Format Error"),
            "Json Format Error: %s - [%s] line: %llu column: %llu", e.text, e.source, (unsigned __int64)e.line, (unsigned __int64)e.column));
        Clear("", 0); root = j; return 0; }
    Clear("", 0); return 0; }
int CJson::DecodeFrom(char *s, unsigned __int64 size, unsigned int strip) {
    unsigned __int64 n = size; JSON_SCOPE;
    if (strip) { StripComments(s, size); n = size; }
    return DecodeFrom((const char *)s, n); }
inline int CJson::DecodeFrom(CString &buffer, unsigned int stripcomments) { return DecodeFrom(buffer.GetString(), buffer.Length(), stripcomments); }
int CJson::EncodeTo(const CFileSp &fspec, unsigned int sortbykey, unsigned int pretty) const { JSON_SCOPE;
    CString buffer((CMemParmsT<unsigned __int64>()));
    EncodeTo(buffer, sortbykey, pretty, 0);
    RAD_CHECK_RETURN(WriteFileFromString(buffer, fspec.Path().Ascii()));
    return 0; }
int CJson::DecodeFrom(const CFileSp &fspec, unsigned int stripcomments) { JSON_SCOPE;
    CString buffer((CMemParmsT<unsigned __int64>()));
    RAD_CHECK_RETURN(ReadFileIntoString(buffer, fspec.Path().Ascii()));
    RAD_CHECK_RETURN(DecodeFrom(buffer, stripcomments));
    return 0; }
}

namespace NRadEngine {
unsigned int CJson::Cached() const { return cache != 0; }
}
namespace NRadEngine {
void CJson::EnableCache() {
    ResetCache();
    JSON_SCOPE;
    CJsonCache *c = RAD_NEW(CJsonCache)(CMemParmsT<unsigned __int64>(0, 0x100));
    PopulateCache("", c);
    cache = c; }
}
namespace NRadEngine {
void CJson::ResetCache() {
    if (cache) { JSON_SCOPE; RAD_DELETE(cache); cache = 0; } }
}

namespace NRadEngine {
int CJson::LoadFromSourceDb(CJson &json, const CFixedStringT<512> &pathfromsourcedb)
{
    CFixedStringT<512> path;
    path.SPrintF("%s|%s", CGlobal<CFileTypes, 0>::Instance()->GetSourceDbDirectory(), pathfromsourcedb.Ascii());
    return json.DecodeFrom(CFileSp(path), 1);
}
}

namespace NRadEngine {
extern const unsigned __int64 kJsonFastAllocatorFromPow2 = 5;
extern const unsigned __int64 kJsonFastAllocatorToPow2 = 10;
extern const unsigned __int64 kJsonFastAllocatorPools[24] = {120000, 64000, 16000, 4096, 2048, 1024};
CFastAllocator * CJson::mspace;
__int64 CJson::mmode;
}
namespace NRadEngine {
const char *StandIn_json(int on) { return on ? "\"" : "\\\""; }
}
