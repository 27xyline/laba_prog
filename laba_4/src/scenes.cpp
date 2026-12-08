#include "scenes.hpp"
#include <stdexcept>
namespace scenes {
std::unique_ptr<svg::Group> nested(int levels,double size,double step,double shrink,double dx,double dy,double angle) {
    if(levels<2 || levels>20 || shrink<=0 || shrink>=1) throw std::invalid_argument("Уровни: 2..20, коэффициент масштаба: больше 0 и меньше 1");
    svg::positive(size); svg::finite(step);
    auto root=std::make_unique<svg::Group>(); root->style.transform=svg::translate(dx,dy)+" "+svg::rotate(angle);
    svg::Group* current=root.get();
    for(int i=0;i<levels;++i) {
        auto rect=std::make_unique<svg::Rect>(-size/2,-size/2,size,size);
        rect->style.fill=i%2 ? "#60a5fa" : "url(#nested-gradient)"; rect->style.stroke="#1e3a8a"; rect->style.strokeWidth=2;
        current->add(std::move(rect));
        auto circle=std::make_unique<svg::Circle>(0,0,size*0.3); circle->style.fill="none"; circle->style.stroke="#f97316"; circle->style.strokeWidth=2; current->add(std::move(circle));
        if(i+1<levels) { auto child=std::make_unique<svg::Group>(); child->style.transform=svg::translate(step,step)+" "+svg::scale(shrink,shrink); auto next=child.get(); current->add(std::move(child)); current=next; }
    }
    return root;
}
void chess(svg::SVGDocumentBuilder& builder,int rows,int cols,double cell,double angle,const std::string& light,const std::string& dark,double x,double y) {
    if(rows<1 || rows>100 || cols<1 || cols>100) throw std::invalid_argument("Число строк и столбцов должно быть от 1 до 100");
    svg::positive(cell); if(!svg::validColor(light)||!svg::validColor(dark)) throw std::invalid_argument("Некорректный цвет");
    auto prototype=std::make_unique<svg::Rect>(0,0,cell,cell); prototype->style.id="cell"; builder.define(std::move(prototype));
    auto board=std::make_unique<svg::Group>(); board->style.transform=svg::translate(x,y)+" "+svg::rotate(45)+" "+svg::scale(1,0.5);
    auto white=std::make_unique<svg::Group>(); white->style.fill=light;
    auto black=std::make_unique<svg::Group>(); black->style.fill=dark;
    for(int row=0;row<rows;++row) for(int col=0;col<cols;++col) {
        double cx=col*cell, cy=row*cell; auto use=std::make_unique<svg::Use>("cell",cx,cy);
        use->style.transform=svg::rotate(angle,cx+cell/2,cy+cell/2);
        ( (row+col)%2 ? black : white )->add(std::move(use));
    }
    board->add(std::move(white));board->add(std::move(black));builder.add(std::move(board));
}
}
