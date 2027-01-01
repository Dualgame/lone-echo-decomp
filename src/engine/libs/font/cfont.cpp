#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/ccomputesizestream.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/io/cmemstream.h"
#include "engine/libs/io/serializers.h"
#include "font/cfont.h"
#include "font/cfontresource.h"

namespace NRadEngine {
static void AddGlyph(CMap<unsigned int, SFontGlyph> &map, unsigned int ch, float w, float u1, float v1, float u2, float v2) {
    if (w < FLT_EPSILON)
        return;
    SFontGlyph glyph;
    glyph.width = w;
    glyph.uv = CQuad(C2Vector(u1, v1), C2Vector(u2, v2));
    map.AddKey(ch, glyph);
}
static void AddGlyph(CMap<unsigned int, SFontGlyph> &map, unsigned int ch, float w, unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2,
                     unsigned int texwidth, unsigned int texheight) {
    AddGlyph(map, ch, w, (float)x1 / (float)texwidth, (float)y1 / (float)texheight, (float)x2 / (float)texwidth, (float)y2 / (float)texheight);
}
}

namespace NRadEngine {
static int WriteGameFontFile(CStream &stream) {
    CMap<unsigned int, SFontGlyph> map;
    CMap<CPair<unsigned int, unsigned int>, float> kernings;
    AddGlyph(map, 32, 6.0f, 4, 4, 10, 16, 128, 128);
    AddGlyph(map, 33, 6.0f, 14, 4, 20, 16, 128, 128);
    AddGlyph(map, 34, 6.0f, 24, 4, 30, 16, 128, 128);
    AddGlyph(map, 35, 6.0f, 34, 4, 40, 16, 128, 128);
    AddGlyph(map, 36, 6.0f, 44, 4, 50, 16, 128, 128);
    AddGlyph(map, 37, 6.0f, 54, 4, 60, 16, 128, 128);
    AddGlyph(map, 38, 6.0f, 64, 4, 70, 16, 128, 128);
    AddGlyph(map, 39, 6.0f, 74, 4, 80, 16, 128, 128);
    AddGlyph(map, 40, 6.0f, 84, 4, 90, 16, 128, 128);
    AddGlyph(map, 41, 6.0f, 94, 4, 100, 16, 128, 128);
    AddGlyph(map, 42, 6.0f, 104, 4, 110, 16, 128, 128);
    AddGlyph(map, 43, 6.0f, 114, 4, 120, 16, 128, 128);
    AddGlyph(map, 44, 6.0f, 4, 20, 10, 32, 128, 128);
    AddGlyph(map, 45, 6.0f, 14, 20, 20, 32, 128, 128);
    AddGlyph(map, 46, 6.0f, 24, 20, 30, 32, 128, 128);
    AddGlyph(map, 47, 6.0f, 34, 20, 40, 32, 128, 128);
    AddGlyph(map, 48, 6.0f, 44, 20, 50, 32, 128, 128);
    AddGlyph(map, 49, 6.0f, 54, 20, 60, 32, 128, 128);
    AddGlyph(map, 50, 6.0f, 64, 20, 70, 32, 128, 128);
    AddGlyph(map, 51, 6.0f, 74, 20, 80, 32, 128, 128);
    AddGlyph(map, 52, 6.0f, 84, 20, 90, 32, 128, 128);
    AddGlyph(map, 53, 6.0f, 94, 20, 100, 32, 128, 128);
    AddGlyph(map, 54, 6.0f, 104, 20, 110, 32, 128, 128);
    AddGlyph(map, 55, 6.0f, 114, 20, 120, 32, 128, 128);
    AddGlyph(map, 56, 6.0f, 4, 36, 10, 48, 128, 128);
    AddGlyph(map, 57, 6.0f, 14, 36, 20, 48, 128, 128);
    AddGlyph(map, 58, 6.0f, 24, 36, 30, 48, 128, 128);
    AddGlyph(map, 59, 6.0f, 34, 36, 40, 48, 128, 128);
    AddGlyph(map, 60, 6.0f, 44, 36, 50, 48, 128, 128);
    AddGlyph(map, 61, 6.0f, 54, 36, 60, 48, 128, 128);
    AddGlyph(map, 62, 6.0f, 64, 36, 70, 48, 128, 128);
    AddGlyph(map, 63, 6.0f, 74, 36, 80, 48, 128, 128);
    AddGlyph(map, 64, 6.0f, 84, 36, 90, 48, 128, 128);
    AddGlyph(map, 65, 6.0f, 94, 36, 100, 48, 128, 128);
    AddGlyph(map, 66, 6.0f, 104, 36, 110, 48, 128, 128);
    AddGlyph(map, 67, 6.0f, 114, 36, 120, 48, 128, 128);
    AddGlyph(map, 68, 6.0f, 4, 52, 10, 64, 128, 128);
    AddGlyph(map, 69, 6.0f, 14, 52, 20, 64, 128, 128);
    AddGlyph(map, 70, 6.0f, 24, 52, 30, 64, 128, 128);
    AddGlyph(map, 71, 6.0f, 34, 52, 40, 64, 128, 128);
    AddGlyph(map, 72, 6.0f, 44, 52, 50, 64, 128, 128);
    AddGlyph(map, 73, 6.0f, 54, 52, 60, 64, 128, 128);
    AddGlyph(map, 74, 6.0f, 64, 52, 70, 64, 128, 128);
    AddGlyph(map, 75, 6.0f, 74, 52, 80, 64, 128, 128);
    AddGlyph(map, 76, 6.0f, 84, 52, 90, 64, 128, 128);
    AddGlyph(map, 77, 6.0f, 94, 52, 100, 64, 128, 128);
    AddGlyph(map, 78, 6.0f, 104, 52, 110, 64, 128, 128);
    AddGlyph(map, 79, 6.0f, 114, 52, 120, 64, 128, 128);
    AddGlyph(map, 80, 6.0f, 4, 68, 10, 80, 128, 128);
    AddGlyph(map, 81, 6.0f, 14, 68, 20, 80, 128, 128);
    AddGlyph(map, 82, 6.0f, 24, 68, 30, 80, 128, 128);
    AddGlyph(map, 83, 6.0f, 34, 68, 40, 80, 128, 128);
    AddGlyph(map, 84, 6.0f, 44, 68, 50, 80, 128, 128);
    AddGlyph(map, 85, 6.0f, 54, 68, 60, 80, 128, 128);
    AddGlyph(map, 86, 6.0f, 64, 68, 70, 80, 128, 128);
    AddGlyph(map, 87, 6.0f, 74, 68, 80, 80, 128, 128);
    AddGlyph(map, 88, 6.0f, 84, 68, 90, 80, 128, 128);
    AddGlyph(map, 89, 6.0f, 94, 68, 100, 80, 128, 128);
    AddGlyph(map, 90, 6.0f, 104, 68, 110, 80, 128, 128);
    AddGlyph(map, 91, 6.0f, 114, 68, 120, 80, 128, 128);
    AddGlyph(map, 92, 6.0f, 4, 84, 10, 96, 128, 128);
    AddGlyph(map, 93, 6.0f, 14, 84, 20, 96, 128, 128);
    AddGlyph(map, 94, 6.0f, 24, 84, 30, 96, 128, 128);
    AddGlyph(map, 95, 6.0f, 34, 84, 40, 96, 128, 128);
    AddGlyph(map, 96, 6.0f, 44, 84, 50, 96, 128, 128);
    AddGlyph(map, 97, 6.0f, 54, 84, 60, 96, 128, 128);
    AddGlyph(map, 98, 6.0f, 64, 84, 70, 96, 128, 128);
    AddGlyph(map, 99, 6.0f, 74, 84, 80, 96, 128, 128);
    AddGlyph(map, 100, 6.0f, 84, 84, 90, 96, 128, 128);
    AddGlyph(map, 101, 6.0f, 94, 84, 100, 96, 128, 128);
    AddGlyph(map, 102, 6.0f, 104, 84, 110, 96, 128, 128);
    AddGlyph(map, 103, 6.0f, 114, 84, 120, 96, 128, 128);
    AddGlyph(map, 104, 6.0f, 4, 100, 10, 112, 128, 128);
    AddGlyph(map, 105, 6.0f, 14, 100, 20, 112, 128, 128);
    AddGlyph(map, 106, 6.0f, 24, 100, 30, 112, 128, 128);
    AddGlyph(map, 107, 6.0f, 34, 100, 40, 112, 128, 128);
    AddGlyph(map, 108, 6.0f, 44, 100, 50, 112, 128, 128);
    AddGlyph(map, 109, 6.0f, 54, 100, 60, 112, 128, 128);
    AddGlyph(map, 110, 6.0f, 64, 100, 70, 112, 128, 128);
    AddGlyph(map, 111, 6.0f, 74, 100, 80, 112, 128, 128);
    AddGlyph(map, 112, 6.0f, 84, 100, 90, 112, 128, 128);
    AddGlyph(map, 113, 6.0f, 94, 100, 100, 112, 128, 128);
    AddGlyph(map, 114, 6.0f, 104, 100, 110, 112, 128, 128);
    AddGlyph(map, 115, 6.0f, 114, 100, 120, 112, 128, 128);
    AddGlyph(map, 116, 6.0f, 4, 116, 10, 128, 128, 128);
    AddGlyph(map, 117, 6.0f, 14, 116, 20, 128, 128, 128);
    AddGlyph(map, 118, 6.0f, 24, 116, 30, 128, 128, 128);
    AddGlyph(map, 119, 6.0f, 34, 116, 40, 128, 128, 128);
    AddGlyph(map, 120, 6.0f, 44, 116, 50, 128, 128, 128);
    AddGlyph(map, 121, 6.0f, 54, 116, 60, 128, 128, 128);
    AddGlyph(map, 122, 6.0f, 64, 116, 70, 128, 128, 128);
    AddGlyph(map, 123, 6.0f, 74, 116, 80, 128, 128, 128);
    AddGlyph(map, 124, 6.0f, 84, 116, 90, 128, 128, 128);
    AddGlyph(map, 125, 6.0f, 94, 116, 100, 128, 128, 128);
    AddGlyph(map, 126, 6.0f, 104, 116, 110, 128, 128, 128);
    AddGlyph(map, 127, 6.0f, 114, 116, 120, 128, 128, 128);
    map.Prepare();
    kernings.Prepare();
    const CSymbol64 matid = RAD_SYM("font_default");
    const float lineheight = 12.0f;
    const unsigned int defglyph = 126;
    RAD_RETURN_ON_ERROR(WriteToStream(stream, CFontResource::kHeader));
    RAD_RETURN_ON_ERROR(WriteToStream(stream, map));
    RAD_RETURN_ON_ERROR(WriteToStream(stream, kernings));
    RAD_RETURN_ON_ERROR(WriteToStream(stream, matid));
    RAD_RETURN_ON_ERROR(WriteToStream(stream, lineheight));
    RAD_RETURN_ON_ERROR(WriteToStream(stream, defglyph));
    RAD_RETURN_ON_ERROR(WriteToStream(stream, CFontResource::kFooter));
    return 0;
}
}

namespace NRadEngine {
static int LoadGameFont(CFontResource *&resource) {
    resource = RAD_NEW(CFontResource)(CFontResource::DefaultInit());
    CComputeSizeStream csize;
    RAD_RETURN_ON_ERROR(WriteGameFontFile(csize));
    CMemBlock mblock(csize.Size());
    SResourceLoadContext context;
    CMemStream &stream = context.data[0];
    stream.SetReadWriteMemory(mblock.GetString(), mblock.Size());
    RAD_RETURN_ON_ERROR(WriteGameFontFile(stream));
    RAD_RETURN_ON_ERROR(stream.SetPos(CStream::eFromStart, 0));
    RAD_RETURN_ON_ERROR(resource->Load(context));
    return 0;
}
}

namespace NRadEngine {
int CFont::LoadFont(CSymbol64 name) {
    int result = LoadGameFont(resource);
    resource->SetName(name);
    RAD_RETURN_ON_ERROR(texture.Load(RAD_SYM("font_default"), 1));
    return result;
}
}

namespace NRadEngine {
CFont::CFont() : resource(0) {
}
}

namespace NRadEngine {
CFont::~CFont() {
    OutputError(Shutdown(), NWriteLog::eError);
    OutputError(Unload(1), NWriteLog::eError);
}
}

namespace NRadEngine {
int CFont::Load(CSymbol64 name, unsigned int recursiveload) {
    RAD_RETURN_ON_ERROR(Unload(1));
    RAD_RETURN_ON_ERROR(LoadFont(name));
    if (recursiveload)
        RAD_RETURN_ON_ERROR(material.Load(resource->Data().material, 1));
    return CResourceInstance::Load(name, recursiveload);
}
}

namespace NRadEngine {
int CFont::Unload(unsigned int recursive) {
    if (!resource)
        return 0;
    if (recursive) {
        int erval = material.Unload(recursive);
        if (erval)
            return erval;
        erval = texture.Unload(recursive);
        if (erval)
            return erval;
    }
    resource->Reset();
    RAD_DELETE(resource);
    resource = 0;
    return CResourceInstance::Unload(recursive);
}
}

namespace NRadEngine {
int CFont::Initialize() {
    if (!material.Initialized())
        RAD_RETURN_ON_ERROR(material.Initialize());
    return CResourceInstance::Initialize();
}
}

namespace NRadEngine {
int CFont::Shutdown() {
    if (material.Initialized())
        RAD_RETURN_ON_ERROR(material.Shutdown());
    if (texture.Initialized())
        RAD_RETURN_ON_ERROR(texture.Shutdown());
    if (Loaded() && Initialized())
        return CResourceInstance::Shutdown();
    return 0;
}
}
