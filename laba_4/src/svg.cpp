#include "svg.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace svg {
void finite(double x) { if (!std::isfinite(x) || std::abs(x) > 1000000) throw std::invalid_argument("Число должно быть конечным и по модулю не больше 1000000"); }
void positive(double x) { finite(x); if (x <= 0) throw std::invalid_argument("Значение должно быть положительным"); }
std::string number(double x) { finite(x); std::ostringstream s; s << std::setprecision(10) << x; return s.str(); }
std::string escape(const std::string& s) { std::string r; for (char c : s) { if (c == '&') r += "&amp;"; else if (c == '<') r += "&lt;"; else if (c == '>') r += "&gt;"; else if (c == '"') r += "&quot;"; else if (c == '\'') r += "&apos;"; else r += c; } return r; }
bool validColor(const std::string& s) {
    static const std::regex hex("#([0-9a-fA-F]{3}|[0-9a-fA-F]{6})");
    static const std::regex rgb(R"(rgb\(\s*([0-9]{1,3})\s*,\s*([0-9]{1,3})\s*,\s*([0-9]{1,3})\s*\))");
    static const std::vector<std::string> names = {"none","black","white","red","green","blue","yellow","orange","purple","gray","grey","cyan","magenta","navy","teal","silver","maroon","olive","lime","aqua","fuchsia"};
    std::smatch m; if (std::regex_match(s, hex)) return true;
    if (std::regex_match(s,m,rgb)) return std::stoi(m[1]) <= 255 && std::stoi(m[2]) <= 255 && std::stoi(m[3]) <= 255;
    return std::find(names.begin(), names.end(), s) != names.end();
}
std::string Style::attributes() const {
    std::string r;
    auto attr = [&](const char* n, const std::string& v) { if (!v.empty()) r += " " + std::string(n) + "=\"" + escape(v) + "\""; };
    attr("id",id); attr("class",cssClass); attr("fill",fill); attr("stroke",stroke); attr("transform",transform); attr("stroke-dasharray",dasharray); attr("stroke-linecap",linecap); attr("stroke-linejoin",linejoin);
    if (strokeWidth >= 0) attr("stroke-width", number(strokeWidth));
    if (opacity >= 0) { if (opacity > 1) throw std::invalid_argument("opacity вне диапазона 0..1"); attr("opacity",number(opacity)); }
    return r;
}
static std::string pad(std::size_t n) { return std::string(n,' '); }
static std::string a(const char* key, double val) { return " " + std::string(key) + "=\"" + number(val) + "\""; }
Rect::Rect(double x,double y,double w,double h,double rx,double ry):x_(x),y_(y),w_(w),h_(h),rx_(rx),ry_(ry) { finite(x); finite(y); positive(w); positive(h); finite(rx); finite(ry); if(rx<0 || ry<0) throw std::invalid_argument("Радиус не может быть отрицательным"); }
std::string Rect::render(std::size_t i) const { return pad(i)+"<rect"+a("x",x_)+a("y",y_)+a("width",w_)+a("height",h_)+a("rx",rx_)+a("ry",ry_)+style.attributes()+"/>\n"; }
Circle::Circle(double x,double y,double r):x_(x),y_(y),r_(r) { finite(x);finite(y);positive(r); }
std::string Circle::render(std::size_t i) const { return pad(i)+"<circle"+a("cx",x_)+a("cy",y_)+a("r",r_)+style.attributes()+"/>\n"; }
Line::Line(double x1,double y1,double x2,double y2):x1_(x1),y1_(y1),x2_(x2),y2_(y2) { finite(x1);finite(y1);finite(x2);finite(y2); }
std::string Line::render(std::size_t i) const { return pad(i)+"<line"+a("x1",x1_)+a("y1",y1_)+a("x2",x2_)+a("y2",y2_)+style.attributes()+"/>\n"; }
void Polyline::add(double x,double y) { finite(x);finite(y);points_.emplace_back(x,y); }
std::string Polyline::render(std::size_t i) const { std::string p; for(auto [x,y]:points_) p+=number(x)+","+number(y)+" "; return pad(i)+"<polyline points=\""+p+"\""+style.attributes()+"/>\n"; }
Path& Path::moveTo(double x,double y) { d_ += "M "+number(x)+" "+number(y)+" "; return *this; }
Path& Path::lineTo(double x,double y) { d_ += "L "+number(x)+" "+number(y)+" "; return *this; }
Path& Path::cubicTo(double x1,double y1,double x2,double y2,double x,double y) { d_ += "C "+number(x1)+" "+number(y1)+" "+number(x2)+" "+number(y2)+" "+number(x)+" "+number(y)+" "; return *this; }
Path& Path::quadTo(double x1,double y1,double x,double y) { d_ += "Q "+number(x1)+" "+number(y1)+" "+number(x)+" "+number(y)+" "; return *this; }
Path& Path::closePath() { d_ += "Z"; return *this; }
std::string Path::render(std::size_t i) const { return pad(i)+"<path d=\""+d_+"\""+style.attributes()+"/>\n"; }
void LinearGradient::addStop(double offset,const std::string& color,double opacity) {
    finite(offset); finite(opacity);
    if(offset<0 || offset>1 || opacity<0 || opacity>1 || !validColor(color) || (!stops_.empty() && offset<stops_.back().offset)) throw std::invalid_argument("Некорректная остановка градиента");
    stops_.push_back({offset,color,opacity});
}
std::string LinearGradient::render(std::size_t i) const {
    if(style.id.empty() || stops_.size()<2) throw std::invalid_argument("Градиенту нужны id и минимум две остановки");
    std::string s=pad(i)+"<linearGradient x1=\"0%\" y1=\"0%\" x2=\"100%\" y2=\"100%\""+style.attributes()+">\n";
    for(const auto& stop:stops_) s+=pad(i+2)+"<stop"+a("offset",stop.offset)+" stop-color=\""+escape(stop.color)+"\""+a("stop-opacity",stop.opacity)+"/>\n";
    return s+pad(i)+"</linearGradient>\n";
}
Use::Use(std::string id,double x,double y):id_(std::move(id)),x_(x),y_(y) { finite(x);finite(y); }
std::string Use::render(std::size_t i) const { return pad(i)+"<use href=\"#"+escape(id_)+"\""+a("x",x_)+a("y",y_)+style.attributes()+"/>\n"; }
void Group::add(std::unique_ptr<SVGElement> p) { if (!p) throw std::invalid_argument("Пустой элемент"); children_.push_back(std::move(p)); }
std::string Group::render(std::size_t i) const { std::string s=pad(i)+"<g"+style.attributes()+">\n"; for(const auto& p:children_) s+=p->render(i+2); return s+pad(i)+"</g>\n"; }
SVGDocument::SVGDocument(double w,double h):width_(w),height_(h),vx_(0),vy_(0),vw_(w),vh_(h) { positive(w);positive(h); }
void SVGDocument::save(const std::string& filename) const { std::ofstream out(filename); if(!out) throw std::runtime_error("Не удалось открыть файл для записи"); out << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << number(width_) << "\" height=\"" << number(height_) << "\" viewBox=\"" << number(vx_) << " " << number(vy_) << " " << number(vw_) << " " << number(vh_) << "\">\n"; if (!defs_.empty()) { out << "  <defs>\n"; for(const auto& p:defs_) out << p->render(4); out << "  </defs>\n"; } for(const auto& p:elements_) out << p->render(2); out << "</svg>\n"; out.close(); if(!out) throw std::runtime_error("Ошибка записи файла"); }
SVGDocumentBuilder::SVGDocumentBuilder(double w,double h):document_(w,h) {}
SVGDocumentBuilder& SVGDocumentBuilder::viewBox(double x,double y,double w,double h) { finite(x);finite(y);positive(w);positive(h);document_.vx_=x;document_.vy_=y;document_.vw_=w;document_.vh_=h;return *this; }
SVGDocumentBuilder& SVGDocumentBuilder::add(std::unique_ptr<SVGElement> p) { if(!p) throw std::invalid_argument("Пустой элемент");document_.elements_.push_back(std::move(p));return *this; }
SVGDocumentBuilder& SVGDocumentBuilder::define(std::unique_ptr<SVGElement> p) { if(!p) throw std::invalid_argument("Пустой элемент");document_.defs_.push_back(std::move(p));return *this; }
SVGDocument SVGDocumentBuilder::build() { return std::move(document_); }
std::string translate(double x,double y) { return "translate("+number(x)+" "+number(y)+")"; }
std::string rotate(double angle,double x,double y) { return "rotate("+number(angle)+" "+number(x)+" "+number(y)+")"; }
std::string scale(double x,double y) { finite(x);finite(y);if(x==0 || y==0) throw std::invalid_argument("Масштаб не может быть нулевым");return "scale("+number(x)+" "+number(y)+")"; }
std::string matrix(double a,double b,double c,double d,double e,double f) { if(!std::isfinite(a*d-b*c) || a*d-b*c==0) throw std::invalid_argument("Вырожденная матрица");return "matrix("+number(a)+" "+number(b)+" "+number(c)+" "+number(d)+" "+number(e)+" "+number(f)+")"; }
}
