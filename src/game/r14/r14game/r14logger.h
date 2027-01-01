#pragma once

namespace NRadEngine { namespace NRadGame {
enum EVerbosityLevels : int { eErrors = 0, eWarnings = 1, eInfo = 2, eVerboseInfo = 3 };
}}

namespace NRadEngine { namespace NRadGame { namespace NR14Logger { unsigned __int64 LoggingLevel(); }}}

namespace NRadEngine { class CEngineConfig; }
namespace NRadEngine { namespace NRadGame { namespace NR14Logger { void Initialize(CEngineConfig &, const char *, const char *); void Shutdown(); }}}
