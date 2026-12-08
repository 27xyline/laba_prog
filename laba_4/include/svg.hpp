#pragma once
#include <memory>
#include <string>
#include <vector>

namespace svg {
std::string number(double value);
std::string escape(const std::string& value);
bool validColor(const std::string& color);
void finite(double value);
void positive(double value);

struct Style {
    std::string id, cssClass, fill, stroke, transform, dasharray, linecap, linejoin;
    double strokeWidth = -1, opacity = -1;
    std::string attributes() const;
};
class SVGElement {
public:
    Style style;
    virtual ~SVGElement() = default;
    virtual std::string render(std::size_t indent = 0) const = 0;
};
class Rect : public SVGElement {
    double x_, y_, w_, h_, rx_, ry_;
public:
    Rect(double x, double y, double w, double h, double rx = 0, double ry = 0);
    std::string render(std::size_t indent = 0) const override;
};
class Circle : public SVGElement {
    double x_, y_, r_;
public:
    Circle(double x, double y, double r);
    std::string render(std::size_t indent = 0) const override;
};
class Line : public SVGElement {
    double x1_, y1_, x2_, y2_;
public:
    Line(double x1, double y1, double x2, double y2);
    std::string render(std::size_t indent = 0) const override;
};
class Polyline : public SVGElement {
    std::vector<std::pair<double,double>> points_;
public:
    void add(double x, double y);
    std::string render(std::size_t indent = 0) const override;
};
class Path : public SVGElement {
    std::string d_;
public:
    Path& moveTo(double x, double y);
    Path& lineTo(double x, double y);
    Path& cubicTo(double x1,double y1,double x2,double y2,double x,double y);
    Path& quadTo(double x1,double y1,double x,double y);
    Path& closePath();
    std::string render(std::size_t indent = 0) const override;
};
struct GradientStop { double offset; std::string color; double opacity = 1; };
class LinearGradient : public SVGElement {
    std::vector<GradientStop> stops_;
public:
    void addStop(double offset, const std::string& color, double opacity = 1);
    std::string render(std::size_t indent = 0) const override;
};
class Use : public SVGElement {
    std::string id_; double x_, y_;
public:
    Use(std::string id, double x, double y);
    std::string render(std::size_t indent = 0) const override;
};
class Group : public SVGElement {
    std::vector<std::unique_ptr<SVGElement>> children_;
public:
    void add(std::unique_ptr<SVGElement> element);
    std::string render(std::size_t indent = 0) const override;
};
class SVGDocument {
    double width_, height_, vx_, vy_, vw_, vh_;
    std::vector<std::unique_ptr<SVGElement>> defs_, elements_;
    friend class SVGDocumentBuilder;
public:
    SVGDocument(double width, double height);
    void save(const std::string& filename) const;
};
class SVGDocumentBuilder {
    SVGDocument document_;
public:
    SVGDocumentBuilder(double width, double height);
    SVGDocumentBuilder& viewBox(double x, double y, double w, double h);
    SVGDocumentBuilder& add(std::unique_ptr<SVGElement> element);
    SVGDocumentBuilder& define(std::unique_ptr<SVGElement> element);
    SVGDocument build();
};
std::string translate(double x, double y);
std::string rotate(double angle, double x = 0, double y = 0);
std::string scale(double x, double y);
std::string matrix(double a,double b,double c,double d,double e,double f);
}
