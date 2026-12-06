#include "watermark.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>

namespace {

    // Смешение одного канала
    uint8_t blendChannel(uint8_t orig, uint8_t mark, double alpha) {
        double value = orig * (1.0 - alpha) + mark * alpha;

        return static_cast<uint8_t>(std::clamp(std::lround(value), 0L, 255L));
    }

}  // namespace

Pixel blendPixels(const Pixel& orig, const Pixel& mark, double alpha) {
    alpha = std::clamp(alpha, 0.0, 1.0);

    Pixel result;
    result.blue = blendChannel(orig.blue, mark.blue, alpha);
    result.green = blendChannel(orig.green, mark.green, alpha);
    result.red = blendChannel(orig.red, mark.red, alpha);
    return result;
}

bool applyWatermark(const ImageBMP& base, const ImageBMP& mark, ImageBMP& result,
                    double alpha, WatermarkPosition position) {
    const int32_t base_w = base.getWidth();
    const int32_t base_h = base.getHeight();
    const int32_t mark_w = mark.getWidth();
    const int32_t mark_h = mark.getHeight();

    // водяной знак не должен выходить за границы основного изображения
    if (mark_w > base_w || mark_h > base_h) {
        std::cerr << "Watermark is larger than the base image\n";
        return false;
    }

    // смещение левого верхнего угла водяного знака относительно основного изображения
    int32_t offset_x = 0;
    int32_t offset_y = 0;
    switch (position) {
        case WatermarkPosition::TopLeft:
            break;
        case WatermarkPosition::Center:
            offset_x = (base_w - mark_w) / 2;
            offset_y = (base_h - mark_h) / 2;
            break;
        case WatermarkPosition::BottomRight:
            offset_x = base_w - mark_w;
            offset_y = base_h - mark_h;
            break;
    }

    result = base;  // работаем с копией, оригинал не трогаем

    // меняем только область, которую покрывает водяной знак
    for (int32_t y = 0; y < mark_h; ++y) {
        for (int32_t x = 0; x < mark_w; ++x) {
            
            Pixel orig = base.getPixel(x + offset_x, y + offset_y);
            Pixel blended = blendPixels(orig, mark.getPixel(x, y), alpha);
            result.setPixel(x + offset_x, y + offset_y, blended);
        }
    }
    return true;
}