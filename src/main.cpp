#include <filesystem>
#include <iostream>
#include <string>

#include "bmp.hpp"
#include "watermark.hpp"

namespace {

void PrintUsage(const char* program) {
    std::cerr << "Usage: " << program
              << " <base.bmp> <watermark.bmp> <output.bmp> [alpha 0..1] [topleft|center|bottomright]\n";
}

// Загружает изображение и объясняет пользователю, что пошло не так
bool LoadImage(ImageBMP& image, const std::string& path) {
    if (!std::filesystem::exists(path)) {
        std::cerr << "Error: file not found: " << path << '\n';
        return false;
    }
    if (!image.load(path)) {
        std::cerr << "Error: cannot read " << path << " (only uncompressed 24-bit BMP is supported)\n";
        return false;
    }
    return true;
}

bool ParseAlpha(const std::string& text, double& alpha) {
    try {
        size_t used = 0;
        alpha = std::stod(text, &used);
        return used == text.size() && alpha >= 0.0 && alpha <= 1.0;
    } catch (const std::exception&) {
        return false;
    }
}

bool ParsePosition(const std::string& text, WatermarkPosition& position) {
    if (text == "topleft") {
        position = WatermarkPosition::TopLeft;
    } else if (text == "center") {
        position = WatermarkPosition::Center;
    } else if (text == "bottomright") {
        position = WatermarkPosition::BottomRight;
    } else {
        return false;
    }
    return true;
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc < 4 || argc > 6) {
        PrintUsage(argv[0]);
        return 1;
    }

    double alpha = 0.4;
    WatermarkPosition position = WatermarkPosition::BottomRight;
    if ((argc > 4 && !ParseAlpha(argv[4], alpha)) ||
        (argc > 5 && !ParsePosition(argv[5], position))) {
        PrintUsage(argv[0]);
        return 1;
    }

    std::cout << "Loading images...\n";
    ImageBMP base;
    ImageBMP mark;
    if (!LoadImage(base, argv[1]) || !LoadImage(mark, argv[2])) {
        return 1;
    }

    std::cout << "Applying watermark...\n";
    ImageBMP result;
    if (!ApplyWatermark(base, mark, result, alpha, position)) {
        return 1;
    }

    std::cout << "Saving result to " << argv[3] << "...\n";
    if (!result.save(argv[3])) {
        std::cerr << "Error: cannot save " << argv[3] << '\n';
        return 1;
    }

    std::cout << "Done.\n";
    return 0;
}