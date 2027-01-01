#include "engine/libs/script/nodes/cactivelanguageidexpression.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
unsigned __int64 ActiveLanguage();

CActiveLanguageIDExpression::CActiveLanguageIDExpression() {}

void CActiveLanguageIDExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = ActiveLanguage();
}
}
