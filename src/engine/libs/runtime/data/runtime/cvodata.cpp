#include "essentials/cstream.h"
#include "error/errormacros.h"
#include "containers/ctablext.h"
#include "runtime/data/cvodata.h"
#include "audio/symbols/csoundsymbol.h"

namespace NRadEngine {
SVoiceOverAnim::SVoiceOverAnim() {
    name = kEmptySymbol;
    animset = kEmptySymbol;
    layer = kEmptySymbol;
    model = kEmptySymbol;
}

SVoiceOver::SVoiceOver() {
    switchname = kEmptySymbol;
    soundid = CSoundSymbol(0);
    subtitleid = kEmptySymbol;
    faceanim = SVoiceOverAnim();
}
}

namespace NRadEngine {
int SVoiceOver::AttachToStream(CStream &stream)
{
    RAD_RETURN_ON_ERROR(stream.Read(1, &switchname));
    RAD_RETURN_ON_ERROR(stream.Read(1, &soundid));
    RAD_RETURN_ON_ERROR(stream.Read(1, &subtitleid));
    RAD_RETURN_ON_ERROR(stream.Read(1, &faceanim));
    RAD_RETURN_ON_ERROR(stream.Read(1, &pad));
    return 0;
}
}

namespace NRadEngine {
SVoiceOverVariation::SVoiceOverVariation()
    : switches()
{
    name = kEmptySymbol;
}
}

namespace NRadEngine {
int SVoiceOverVariation::AttachToStream(CStream &stream)
{
    RAD_RETURN_ON_ERROR(stream.Read(1, &name));
    RAD_RETURN_ON_ERROR(switches.AttachElementsToStream(stream));
    return 0;
}
}

namespace NRadEngine {
SVoiceOverSwitchGroup::SVoiceOverSwitchGroup() : variations(CMemParmsT<unsigned __int64>(0, 0x20)) {
    name = kEmptySymbol;
}
}

namespace NRadEngine {
int SVoiceOverSwitchGroup::AttachToStream(CStream &stream)
{
    RAD_RETURN_ON_ERROR(stream.Read(1, &name));
    RAD_RETURN_ON_ERROR(variations.AttachElementsToStream(stream));
    return 0;
}
}

namespace NRadEngine {
SVoiceOverEvent::SVoiceOverEvent()
    : flags(0)
    , id()
    , tag()
    , bodyanim()
    , groups(CMemParmsT<unsigned __int64>(0, 0x20)) {
    flagformat = 0;
    flags = 0;
    id = kEmptySymbol;
    tag = kEmptySymbol;
    priority = 0;
    range = -1.0f;
    bodyanim = SVoiceOverAnim();
}
}

namespace NRadEngine {
int SVoiceOverEvent::AttachToStream(CStream &stream)
{
    RAD_RETURN_ON_ERROR(stream.Read(1, &flagformat));
    RAD_RETURN_ON_ERROR(stream.Read(1, &flags));
    RAD_RETURN_ON_ERROR(stream.Read(1, &id));
    RAD_RETURN_ON_ERROR(stream.Read(1, &tag));
    RAD_RETURN_ON_ERROR(stream.Read(1, &priority));
    RAD_RETURN_ON_ERROR(stream.Read(1, &range));
    RAD_RETURN_ON_ERROR(stream.Read(1, &bodyanim));
    return groups.AttachElementsToStream(stream);
}
}

namespace NRadEngine {
int CVOData::AttachToStream(CStream &stream) {
    RAD_RETURN_ON_ERROR(events.AttachElementsToStream(stream));
    return 0;
}
}

namespace NRadEngine {
void CVOData::Detach() {}
}
