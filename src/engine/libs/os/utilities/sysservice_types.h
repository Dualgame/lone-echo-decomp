#pragma once

namespace NRadEngine {
struct _es_EAppTrialStatus { enum EAppTrialStatus : unsigned int { eExpired = 0, eTrial = 1, eFull = 2 }; };
typedef _es_EAppTrialStatus::EAppTrialStatus EAppTrialStatus;
}
