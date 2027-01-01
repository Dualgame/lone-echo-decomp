#include "gs/svertextypes.h"
#include "gs/data/cgvertexformat.h"

namespace NRadEngine {
CGVertexFormat SPosTex::VertexFormat()
{
    CGVertexFormat format(1);
    format.AppendElement(CGVertexFormat::ePosition, CGVertexFormat::eF32, 3, 0, 0, 0);
    format.AppendElement(CGVertexFormat::eTexCoord, CGVertexFormat::eF32, 2, 0, 0, 0);
    return format;
}
}
