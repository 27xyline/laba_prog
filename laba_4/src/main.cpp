#include "scenes.hpp"
#include <cmath>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {
std::string read(const std::string& prompt) { std::cout << prompt << std::flush; std::string s; if(!std::getline(std::cin,s)) throw std::runtime_error("Ввод завершён"); return s; }
double value(const std::string& prompt,double lo=-1000000,double hi=1000000) { for(;;) { std::string s=read(prompt); std::istringstream in(s); double x; char extra; if(in>>x && !(in>>extra) && std::isfinite(x) && x>=lo && x<=hi) return x; std::cout << "Ошибка: введите число от " << lo << " до " << hi << ".\n"; } }
int integer(const std::string& prompt,int lo,int hi) { for(;;) { double n=value(prompt,lo,hi); if(std::floor(n)==n) return static_cast<int>(n); std::cout<<"Ошибка: требуется целое число.\n"; } }
std::string color(const std::string& prompt) { for(;;) { auto s=read(prompt); if(svg::validColor(s)) return s; std::cout<<"Ошибка: используйте #RGB, #RRGGBB, rgb(r,g,b) или поддерживаемое имя цвета.\n"; } }
std::string filename() { for(;;) { auto s=read("Имя SVG-файла: "); if(!s.empty()) return s; std::cout<<"Имя не должно быть пустым.\n"; } }
void rectangle() {
    double w=value("Ширина холста: ",1,10000), h=value("Высота холста: ",1,10000);
    double vx=value("viewBox min-x: "),vy=value("viewBox min-y: "),vw=value("viewBox ширина: ",0.001),vh=value("viewBox высота: ",0.001);
    double cx=value("Центр x: "),cy=value("Центр y: "),rw=value("Ширина прямоугольника: ",0.001),rh=value("Высота прямоугольника: ",0.001),rx=value("Радиус rx: ",0),ry=value("Радиус ry: ",0),angle=value("Угол поворота: "),dx=value("Сдвиг x: "),dy=value("Сдвиг y: "),sx=value("Масштаб x (положительный): ",0.001),sy=value("Масштаб y (положительный): ",0.001);
    auto fill=color("Заливка: "),stroke=color("Контур: "); double sw=value("Толщина контура: ",0);
    auto rect=std::make_unique<svg::Rect>(cx-rw/2,cy-rh/2,rw,rh,rx,ry); rect->style.fill=fill;rect->style.stroke=stroke;rect->style.strokeWidth=sw;rect->style.transform=svg::translate(dx,dy)+" "+svg::rotate(angle,cx,cy)+" "+svg::translate(cx,cy)+" "+svg::scale(sx,sy)+" "+svg::translate(-cx,-cy);
    svg::SVGDocumentBuilder b(w,h); b.viewBox(vx,vy,vw,vh).add(std::move(rect)); auto f=filename(); b.build().save(f); std::cout<<"Сохранено: "<<f<<"\n";
}
void groups() {
    double w=value("Ширина холста: ",1,10000),h=value("Высота холста: ",1,10000); int n=integer("Количество уровней (2..20): ",2,20);
    double size=value("Сторона квадрата: ",0.001),step=value("Шаг сдвига: "),shrink=value("Масштаб дочерней группы (0.01..0.99): ",0.01,0.99),dx=value("Сдвиг главной группы x: "),dy=value("Сдвиг главной группы y: "),a=value("Поворот главной группы: ");
    svg::SVGDocumentBuilder b(w,h); auto gradient=std::make_unique<svg::LinearGradient>(); gradient->style.id="nested-gradient"; gradient->addStop(0,"#dbeafe"); gradient->addStop(0.5,"#93c5fd"); gradient->addStop(1,"#3b82f6"); b.define(std::move(gradient)).add(scenes::nested(n,size,step,shrink,dx,dy,a));auto f=filename();b.build().save(f);std::cout<<"Сохранено: "<<f<<"\n";
}
void path() {
    double w=value("Ширина холста: ",1,10000),h=value("Высота холста: ",1,10000); auto p=std::make_unique<svg::Path>();
    double x=value("Начало x: "),y=value("Начало y: ");p->moveTo(x,y);
    x=value("Линия: x: ");y=value("Линия: y: ");p->lineTo(x,y);
    double x1=value("Кубическая: управляющая 1 x: "),y1=value("Кубическая: управляющая 1 y: "),x2=value("Кубическая: управляющая 2 x: "),y2=value("Кубическая: управляющая 2 y: ");x=value("Кубическая: конец x: ");y=value("Кубическая: конец y: ");p->cubicTo(x1,y1,x2,y2,x,y);
    x1=value("Квадратичная: управляющая x: ");y1=value("Квадратичная: управляющая y: ");x=value("Квадратичная: конец x: ");y=value("Квадратичная: конец y: ");p->quadTo(x1,y1,x,y);
    if(integer("Замкнуть контур? (1 — да, 0 — нет): ",0,1)) p->closePath();
    p->style.fill=color("Заливка: ");p->style.stroke=color("Контур: ");p->style.strokeWidth=value("Толщина контура: ",0);
    double dash=value("Длина штриха (0 — сплошной): ",0); if(dash>0) p->style.dasharray=svg::number(dash)+" "+svg::number(dash);
    int cap=integer("Окончание линии (1 — butt, 2 — round, 3 — square): ",1,3),join=integer("Соединение (1 — miter, 2 — round, 3 — bevel): ",1,3);
    p->style.linecap=cap==1?"butt":cap==2?"round":"square";p->style.linejoin=join==1?"miter":join==2?"round":"bevel";
    svg::SVGDocumentBuilder b(w,h);b.add(std::move(p));auto f=filename();b.build().save(f);std::cout<<"Сохранено: "<<f<<"\n";
}
void chess() {
    double w=value("Ширина холста: ",1,10000),h=value("Высота холста: ",1,10000);int rows=integer("Количество строк (1..100): ",1,100),cols=integer("Количество столбцов (1..100): ",1,100);double size=value("Размер клетки: ",0.001,10000),x=value("Сдвиг доски x: "),y=value("Сдвиг доски y: "),angle=value("Локальный поворот клеток: ");auto light=color("Цвет светлых клеток: "),dark=color("Цвет тёмных клеток: ");
    svg::SVGDocumentBuilder b(w,h);scenes::chess(b,rows,cols,size,angle,light,dark,x,y);auto f=filename();b.build().save(f);std::cout<<"Сохранено: "<<f<<"\n";
}
}
int main() { std::cout<<"=== Генератор SVG (C++17) ===\n"; while(std::cin) { try { std::cout<<"\n1. Прямоугольник\n2. Вложенные группы\n3. Контур Безье\n4. Вариант 2: шахматная доска\n0. Выход\n";int choice=integer("Выберите пункт: ",0,4);if(choice==0) break;if(choice==1)rectangle();else if(choice==2)groups();else if(choice==3)path();else chess(); } catch(const std::exception& e) { if(!std::cin) break;std::cout<<"Ошибка: "<<e.what()<<"\n"; } } }
