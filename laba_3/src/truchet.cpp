#include "truchet.hpp"

#include <stdexcept>

TruchetBoard::TruchetBoard(int columns, int rows, Color first, Color second, int margin)
    : columns_(columns), rows_(rows), margin_(margin), first_(first), second_(second) {
    if (columns < 1 || rows < 1 || columns > 16384 || rows > 16384) {
        throw std::invalid_argument("Число клеток по каждой оси должно быть в диапазоне 1..16384.");
    }
}

void TruchetBoard::draw(Canvas& canvas) const {
    Image& image = canvas.image();
    if (margin_ < 0 || margin_ > image.width() / 2 || margin_ > image.height() / 2) {
        throw std::invalid_argument("Недопустимый отступ от краёв холста.");
    }
    const int width = image.width() - 2 * margin_;
    const int height = image.height() - 2 * margin_;
    if (columns_ > width || rows_ > height) {
        throw std::invalid_argument("Для такого числа клеток недостаточно места внутри отступов.");
    }
    for (int row = 0; row < rows_; ++row) {
        const int top = margin_ + row * height / rows_;
        const int bottom = margin_ + (row + 1) * height / rows_ - 1;
        for (int column = 0; column < columns_; ++column) {
            const int left = margin_ + column * width / columns_;
            const int right = margin_ + (column + 1) * width / columns_ - 1;
            const bool dark = (row + column) % 2 != 0;
            for (int y = top; y <= bottom; ++y) {
                for (int x = left; x <= right; ++x) {
                    image.at(x, y) = dark ? second_ : first_;
                }
            }
            canvas.setPen(dark ? first_ : second_);
            if ((row * column) % 2 == 0) {
                canvas.lineWu({static_cast<double>(left), static_cast<double>(top)},
                              {static_cast<double>(right), static_cast<double>(bottom)});
            } else {
                canvas.lineWu({static_cast<double>(right), static_cast<double>(top)},
                              {static_cast<double>(left), static_cast<double>(bottom)});
            }
        }
    }
}
