#pragma once

#include "graphics.hpp"

class TruchetBoard : public IShape {
public:
    TruchetBoard(int columns, int rows, Color first, Color second, int margin = 0);
    void draw(Canvas& canvas) const override;

private:
    int columns_, rows_, margin_;
    Color first_, second_;
};
