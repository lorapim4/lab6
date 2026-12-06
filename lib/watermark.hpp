#pragma once

#include "bmp.hpp"

// Куда помещать водяной знак, если он меньше основного изображения
enum class WatermarkPosition {
    TopLeft,
    Center,
    BottomRight
};

// Смешивает два пикселя: orig * (1 - alpha) + mark * alpha.
// alpha ограничивается диапазоном [0, 1].
Pixel BlendPixels(const Pixel& orig, const Pixel& mark, double alpha);

// Накладывает mark на копию base и кладёт её в result.
// Возвращает false, если mark больше base хотя бы по одной стороне.
// base при этом не изменяется.
bool ApplyWatermark(const ImageBMP& base, const ImageBMP& mark, ImageBMP& result,
                    double alpha = 0.4,
                    WatermarkPosition position = WatermarkPosition::BottomRight);