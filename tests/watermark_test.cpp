#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>

#include "watermark.hpp"

namespace{
    const Pixel kRed{0, 0, 255};
    const Pixel kGreen{0, 255, 0};

    ImageBMP CreateSolidBmp(int32_t w, int32_t h, const Pixel& color){
        const int padding = (4 - (w * 3) % 4) % 4;

        BMPInfoHeader info;
        info.width = w;
        info.height = h;
        info.size_image = (w * 3 + padding) * h;

        BMPFileHeader file_header;
        file_header.offset_data = 54;
        file_header.file_size = 54 + info.size_image;

        const auto path = std::filesystem::temp_directory_path() / "wm_test_solid.bmp";
        
        std::ofstream out(path, std::ios::binary);
        out.write(reinterpret_cast<const char*>(&file_header), sizeof(file_header));
        out.write(reinterpret_cast<const char*>(&info), sizeof(info));
        const char zeros[3]{};
        for (int32_t y = 0; y < h; ++y) {
            for (int32_t x = 0; x < w; ++x) {
                out.write(reinterpret_cast<const char*>(&color), sizeof(Pixel));
            }
            out.write(zeros, padding);
        }
        out.close();

        ImageBMP img;
        EXPECT_TRUE(img.load(path.string()));
        std::filesystem::remove(path);
        return img;
    }

    void ExpectPixel(const Pixel& p, uint8_t r, uint8_t g, uint8_t b){
        EXPECT_EQ(p.red, r);
        EXPECT_EQ(p.green, g);
        EXPECT_EQ(p.blue, b);
    }
    
}

TEST(BlendPixels, HalfAlphaMixesColor){
    ExpectPixel(BlendPixels(kRed, kGreen, 0.5), 128, 128, 0);
}

TEST(BlendPixels, AlphaZeroKeepsOriginal) {
    ExpectPixel(BlendPixels(kRed, kGreen, 0.0), 255, 0, 0);
}

TEST(BlendPixels, AlphaOneGivesWatermark) {
    ExpectPixel(BlendPixels(kRed, kGreen, 1.0), 0, 255, 0);
}

TEST(BlendPixels, WhiteLightensBlackDarkens) {
    const Pixel white{255, 255, 255};
    const Pixel black{0, 0, 0};
    ExpectPixel(BlendPixels(black, white, 0.5), 128, 128, 128);
    ExpectPixel(BlendPixels(white, black, 0.5), 128, 128, 128);
}

TEST(BlendPixels, AlphaIsClamped) {
    ExpectPixel(BlendPixels(kRed, kGreen, 5.0), 0, 255, 0);
    ExpectPixel(BlendPixels(kRed, kGreen, -1.0), 255, 0, 0);
}

TEST(ApplyWatermark, BottomRightChangesOnlyItsArea) {
    ImageBMP base = CreateSolidBmp(10, 10, kRed);
    ImageBMP mark = CreateSolidBmp(4, 4, kGreen);
    ImageBMP result;

    ASSERT_TRUE(ApplyWatermark(base, mark, result, 0.5, WatermarkPosition::BottomRight));

    EXPECT_EQ(result.getWidth(), 10);
    EXPECT_EQ(result.getHeight(), 10);
    ExpectPixel(result.getPixel(0, 0), 255, 0, 0);    // вне области знака
    ExpectPixel(result.getPixel(5, 5), 255, 0, 0);    // граница: знак начинается с (6, 6)
    ExpectPixel(result.getPixel(6, 6), 128, 128, 0);  // левый верхний угол знака
    ExpectPixel(result.getPixel(9, 9), 128, 128, 0);  // правый нижний угол
}

TEST(ApplyWatermark, CenterPlacement) {
    ImageBMP base = CreateSolidBmp(10, 10, kRed);
    ImageBMP mark = CreateSolidBmp(4, 4, kGreen);
    ImageBMP result;

    ASSERT_TRUE(ApplyWatermark(base, mark, result, 0.5, WatermarkPosition::Center));

    ExpectPixel(result.getPixel(2, 2), 255, 0, 0);
    ExpectPixel(result.getPixel(3, 3), 128, 128, 0);
    ExpectPixel(result.getPixel(6, 6), 128, 128, 0);
    ExpectPixel(result.getPixel(7, 7), 255, 0, 0);
}

TEST(ApplyWatermark, BaseIsNotModified) {
    ImageBMP base = CreateSolidBmp(10, 10, kRed);
    ImageBMP mark = CreateSolidBmp(4, 4, kGreen);
    ImageBMP result;

    ASSERT_TRUE(ApplyWatermark(base, mark, result));
    ExpectPixel(base.getPixel(9, 9), 255, 0, 0);
}

TEST(ApplyWatermark, TooLargeWatermarkFails) {
    ImageBMP base = CreateSolidBmp(4, 4, kRed);
    ImageBMP mark = CreateSolidBmp(10, 4, kGreen);
    ImageBMP result;

    EXPECT_FALSE(ApplyWatermark(base, mark, result));
}

TEST(ApplyWatermark, SaveAndLoadRoundTrip) {
    ImageBMP base = CreateSolidBmp(5, 5, kRed);  
    ImageBMP mark = CreateSolidBmp(2, 2, kGreen);
    ImageBMP result;
    ASSERT_TRUE(ApplyWatermark(base, mark, result, 0.5));

    const auto path = std::filesystem::temp_directory_path() / "wm_test_result.bmp";
    ASSERT_TRUE(result.save(path.string()));

    ImageBMP loaded;
    ASSERT_TRUE(loaded.load(path.string()));
    std::filesystem::remove(path);

    EXPECT_EQ(loaded.getWidth(), 5);
    EXPECT_EQ(loaded.getHeight(), 5);
    ExpectPixel(loaded.getPixel(0, 0), 255, 0, 0);
    ExpectPixel(loaded.getPixel(4, 4), 128, 128, 0);
}

