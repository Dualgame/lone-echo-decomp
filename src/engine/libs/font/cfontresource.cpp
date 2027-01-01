#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/font/cfontresource.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
const CSymbol64 CFontResource::kHeader = RAD_SYM("fontresource_header");
const CSymbol64 CFontResource::kFooter = RAD_SYM("fontresource_footer");
}
#include "engine/libs/font/cfontresource.h"
#include "engine/libs/resource/cresource.h"
#include "engine/libs/io/serializers.h"
#include "engine/libs/io/cmemstream.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/error/cerrordb.h"

namespace NRadEngine {
void CFontResource::Reset() {}
}

namespace NRadEngine {
int CFontResource::Load(SResourceLoadContext &context)
{
    CSymbol64 header = kEmptySymbol;
    CSymbol64 footer = kEmptySymbol;
    CStream &stream = context.data[0];
    RAD_RETURN_ON_ERROR(ReadFromStream(stream, header, 0));
    RAD_RETURN_ON_ERROR(ReadFromStream(stream, data.glyphs, 0));
    RAD_RETURN_ON_ERROR(ReadFromStream(stream, data.kernings, 0));
    RAD_RETURN_ON_ERROR(ReadFromStream(stream, data.material, 0));
    RAD_RETURN_ON_ERROR(ReadFromStream(stream, data.lineheight, 0));
    RAD_RETURN_ON_ERROR(ReadFromStream(stream, data.defglyph, 0));
    RAD_RETURN_ON_ERROR(ReadFromStream(stream, footer, 0));
    if (header != kHeader)
        return AddErrorImpl(CBasicErr(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/font/cfontresource.cpp", 43, RAD_SYM("Font: invalid header/corrupt stream")));
    if (footer != kFooter)
        return AddErrorImpl(CBasicErr(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/font/cfontresource.cpp", 44, RAD_SYM("Font: invalid footer/corrupt stream")));
    return 0;
}
}
