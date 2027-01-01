#pragma once

#include <stddef.h>
namespace NRadEngine { class CJson; }
namespace NRadEngine { namespace NRadJsonGui {
struct SCombo {
public:
    const ::NRadEngine::CJson * db;
    const char * arraypath;
    const char * memberpath;
    static bool Item(void *, int, const char * *);
};
}}
static_assert(sizeof(::NRadEngine::NRadJsonGui::SCombo) == 24, "sizeof NRadEngine::NRadJsonGui::SCombo");
static_assert(offsetof(::NRadEngine::NRadJsonGui::SCombo, db) == 0, "offsetof NRadEngine::NRadJsonGui::SCombo::db");
static_assert(offsetof(::NRadEngine::NRadJsonGui::SCombo, arraypath) == 8, "offsetof NRadEngine::NRadJsonGui::SCombo::arraypath");
static_assert(offsetof(::NRadEngine::NRadJsonGui::SCombo, memberpath) == 16, "offsetof NRadEngine::NRadJsonGui::SCombo::memberpath");
namespace NRadEngine { namespace NRadJsonGui {
struct SComboDf {
public:
    const ::NRadEngine::CJson * db;
    const char * defaultopt;
    const char * arraypath;
    const char * memberpath;
    static bool Item(void *, int, const char * *);
};
}}
static_assert(sizeof(::NRadEngine::NRadJsonGui::SComboDf) == 32, "sizeof NRadEngine::NRadJsonGui::SComboDf");
static_assert(offsetof(::NRadEngine::NRadJsonGui::SComboDf, db) == 0, "offsetof NRadEngine::NRadJsonGui::SComboDf::db");
static_assert(offsetof(::NRadEngine::NRadJsonGui::SComboDf, defaultopt) == 8, "offsetof NRadEngine::NRadJsonGui::SComboDf::defaultopt");
static_assert(offsetof(::NRadEngine::NRadJsonGui::SComboDf, arraypath) == 16, "offsetof NRadEngine::NRadJsonGui::SComboDf::arraypath");
static_assert(offsetof(::NRadEngine::NRadJsonGui::SComboDf, memberpath) == 24, "offsetof NRadEngine::NRadJsonGui::SComboDf::memberpath");
