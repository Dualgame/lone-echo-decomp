#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/components/scriptnodes/ctranslatetextexpression.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/game/cncagamespace.h"
namespace NRadEngine {
const char *TranslateText(const char *);

void CTranslateTextExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = TranslateText(original.Ascii());
}
}
