#include "numerics/c2vector.h"
#include "font/cfont2resource.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "essentials/csymbol64.h"
#include "essentials/cmemorycontext.h"

namespace NRadEngine {
extern const unsigned __int64 kUIReportMissingTextCharacter;

}

namespace NRadEngine {
extern const unsigned __int64 kUIReportMissingTextCharacter;
}

#include "engine/libs/containers/cstring.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cstream.h"
#include "engine/libs/io/serializers.h"
#include "engine/libs/resource/cresource.h"

namespace NRadEngine {
void CFont2Resource::Reset() {}
}

namespace NRadEngine {
int CFont2Resource::Load(SResourceLoadContext &context)
{
    CStream &stream = context.data[0];
    unsigned char blocktype;
    unsigned int blocksize;
    SFontDescription description;

    RAD_RETURN_ON_ERROR(stream.SetPos(CStream::eFromStart, 8));
    RAD_RETURN_ON_ERROR(ReadFromStream(stream, blocktype, 0));
    RAD_RETURN_ON_ERROR(ReadFromStream(stream, blocksize, 0));
    RAD_RETURN_ON_ERROR(ReadFromStream(stream, description, 0));

    CString fontname;
    char tempvalue = 0;
    RAD_RETURN_ON_ERROR(ReadFromStream(stream, tempvalue, 0));
    while (tempvalue) {
        fontname.Append(tempvalue);
        RAD_RETURN_ON_ERROR(ReadFromStream(stream, tempvalue, 0));
    }

    RAD_RETURN_ON_ERROR(ReadFromStream(stream, blocktype, 0));
    RAD_RETURN_ON_ERROR(ReadFromStream(stream, blocksize, 0));
    unsigned __int64 currentpos = stream.GetPos();
    RAD_RETURN_ON_ERROR(ReadFromStream(stream, displayinfo, 0));
    RAD_RETURN_ON_ERROR(stream.SetPos(CStream::eFromStart, currentpos + blocksize));

    RAD_RETURN_ON_ERROR(ReadFromStream(stream, blocktype, 0));
    RAD_RETURN_ON_ERROR(ReadFromStream(stream, blocksize, 0));
    for (unsigned short i = 0; i < displayinfo.pages; i++) {
        CString pagename;
        RAD_RETURN_ON_ERROR(ReadFromStream(stream, tempvalue, 0));
        while (tempvalue) {
            pagename.Append(tempvalue);
            RAD_RETURN_ON_ERROR(ReadFromStream(stream, tempvalue, 0));
        }
    }

    RAD_RETURN_ON_ERROR(ReadFromStream(stream, blocktype, 0));
    RAD_RETURN_ON_ERROR(ReadFromStream(stream, blocksize, 0));
    unsigned __int64 charcount = blocksize / sizeof(SFontCharInfo);
    for (unsigned __int64 i = 0; i < charcount; i++) {
        SFontCharInfo charinfo;
        RAD_RETURN_ON_ERROR(ReadFromStream(stream, charinfo, 0));
        chars.Grow(charinfo);
    }
    chars.Sort(CompareSimpleTypes<SFontCharInfo, SFontCharInfo>::Compare);

    if (stream.GetPos() < stream.GetSize()) {
        RAD_RETURN_ON_ERROR(ReadFromStream(stream, blocktype, 0));
        RAD_RETURN_ON_ERROR(ReadFromStream(stream, blocksize, 0));
        unsigned __int64 kerncount = blocksize / sizeof(SFontKerningPairInfo);
        for (unsigned __int64 i = 0; i < kerncount; i++) {
            SFontKerningPairInfo kerninfo;
            RAD_RETURN_ON_ERROR(ReadFromStream(stream, kerninfo, 0));
            kerningpairs.Grow(kerninfo);
        }
    }
    return 0;
}
}

namespace NRadEngine {
extern const unsigned __int64 kUIReportMissingTextCharacter;

unsigned short CFont2Resource::CharDecimal(const unsigned char *text, unsigned int index, unsigned short &chardecimal) const {
    const unsigned char *scan = text + index;
    if (CSysString::IsUTF8ThreeByte(scan)) {
        chardecimal = CSysString::UTF8ThreeByteDecimal(text, index);
        return 3;
    }
    if (CSysString::IsUTF8TwoByte(scan)) {
        chardecimal = CSysString::UTF8TwoByteDecimal(text, index);
        return 2;
    }
    return 1;
}

const SFontCharInfo *CFont2Resource::CharInfo(unsigned int charid) const {
    unsigned __int64 index;
    if (chars.BinarySearch(charid, index))
        return &chars[index];
    if (chars.BinarySearch('?', index)) {
        if (kUIReportMissingTextCharacter)
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Failed to find character information for the character id %u for the font %s", charid, Name().String()); } while (0);
        return &chars[index];
    }
    if (kUIReportMissingTextCharacter)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Failed to find character information for the character %c with the id %u for the font %s", (char)charid, charid, Name().String()); } while (0);
    return 0;
}

CFont2Resource::STextInfo CFont2Resource::TextInfo(const unsigned char *start, const unsigned char *end, unsigned int singleline) const {
    STextInfo info; info.glyphs = 0;
    float linewidth = 0.0f;
    unsigned int widthset = 0;
    const unsigned char *scan = start;
    unsigned int index = 0;
    while (*scan && scan != end) {
        linewidth = 0.0f;
        while (*scan && *scan != '\n' && scan != end) {
            unsigned short chardecimal = *scan;
            unsigned int bytes = CharDecimal(start, index, chardecimal);
            index += bytes;
            scan += bytes;
            const SFontCharInfo *ch = CharInfo(chardecimal);
            if (ch) {
                linewidth += ch->advancex;
                ++info.glyphs;
            }
        }
        if (*scan == '\n') {
            ++scan;
            ++index;
            if (linewidth > info.dimensions.x) {
                info.dimensions.x = linewidth;
                widthset = 1;
            }
        }
        if (singleline)
            break;
    }
    if (!widthset || linewidth > info.dimensions.x)
        info.dimensions.x = linewidth;
    info.dimensions.y = displayinfo.lineheight;
    return info;
}
}

namespace NRadEngine {
const unsigned __int64 CFont2Resource::kDataVersion = 1473801413;
}
