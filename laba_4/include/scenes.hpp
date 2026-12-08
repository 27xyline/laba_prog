#pragma once
#include "svg.hpp"
#include <memory>
namespace scenes {
std::unique_ptr<svg::Group> nested(int levels, double size, double step, double shrink, double dx, double dy, double angle);
void chess(svg::SVGDocumentBuilder& builder, int rows, int cols, double cell, double angle, const std::string& light, const std::string& dark, double x, double y);
}
