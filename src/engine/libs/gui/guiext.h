#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/cimvector.h"
#include <stddef.h>
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { namespace NRadGui {
struct SLineGraph {
public:
    ::NRadEngine::C2Vector graphsize;
    ::NRadEngine::CFixedStringT<32> title;
    ::NRadEngine::CFixedStringT<32> xlabel;
    ::NRadEngine::CImVector bordercolor;
    float borderthickness;
};
}}
static_assert(sizeof(::NRadEngine::NRadGui::SLineGraph) == 80, "sizeof NRadEngine::NRadGui::SLineGraph");
static_assert(offsetof(::NRadEngine::NRadGui::SLineGraph, graphsize) == 0, "offsetof NRadEngine::NRadGui::SLineGraph::graphsize");
static_assert(offsetof(::NRadEngine::NRadGui::SLineGraph, title) == 8, "offsetof NRadEngine::NRadGui::SLineGraph::title");
static_assert(offsetof(::NRadEngine::NRadGui::SLineGraph, xlabel) == 40, "offsetof NRadEngine::NRadGui::SLineGraph::xlabel");
static_assert(offsetof(::NRadEngine::NRadGui::SLineGraph, bordercolor) == 72, "offsetof NRadEngine::NRadGui::SLineGraph::bordercolor");
static_assert(offsetof(::NRadEngine::NRadGui::SLineGraph, borderthickness) == 76, "offsetof NRadEngine::NRadGui::SLineGraph::borderthickness");
namespace NRadEngine { namespace NRadGui {
struct SLineGraphLine {
public:
    ::NRadEngine::CTable<::NRadEngine::C2Vector> points;
    ::NRadEngine::CFixedStringT<32> label;
    ::NRadEngine::CImVector color;
    float thickness;
};
}}
static_assert(sizeof(::NRadEngine::NRadGui::SLineGraphLine) == 96, "sizeof NRadEngine::NRadGui::SLineGraphLine");
static_assert(offsetof(::NRadEngine::NRadGui::SLineGraphLine, points) == 0, "offsetof NRadEngine::NRadGui::SLineGraphLine::points");
static_assert(offsetof(::NRadEngine::NRadGui::SLineGraphLine, label) == 56, "offsetof NRadEngine::NRadGui::SLineGraphLine::label");
static_assert(offsetof(::NRadEngine::NRadGui::SLineGraphLine, color) == 88, "offsetof NRadEngine::NRadGui::SLineGraphLine::color");
static_assert(offsetof(::NRadEngine::NRadGui::SLineGraphLine, thickness) == 92, "offsetof NRadEngine::NRadGui::SLineGraphLine::thickness");

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c4vector.h"
namespace NRadEngine { namespace NRadGui {
void BeginPanel(const char *, const C2Vector &, const C2Vector &, const C4Vector &, CSymbol64, unsigned int, unsigned int, unsigned int, unsigned int);
void EndPanel();
}}
