#pragma once;

#include <cstdint>
#include <string>
#include <vector>

#pragma pack(push, 1)

struct BMPFileHeader {
    uint16_t file_type = 0x4D42; 
    uint32_t file_size = 0;      
    uint16_t reserved1 = 0;      
    uint16_t reserved2 = 0;      
    uint32_t offset_data = 0;
};

struct BMPInfoHeader {
    uint32_t size = 40;      
    int32_t width = 0;  
    int32_t height = 0; 
    uint16_t planes = 1;
    uint16_t bit_count = 24;
    uint32_t compression = 0;
    uint32_t size_image = 0; 
    int32_t x_pixels_per_meter = 0;
    int32_t y_pixels_per_meter = 0;
    uint32_t colors_used = 0;     
    uint32_t colors_important = 0;
};

#pragma pack(pop)

struct Pixel {
    uint8_t blue = 0;
    uint8_t green = 0;
    uint8_t red = 0;
};

class ImageBMP {
public:
    bool save(const std::string& output) const;

    bool load(const std::string& input);

    int32_t getWidth() const;

    int32_t getHeight() const;

    Pixel getPixel(int32_t x, int32_t y) const;

    void setPixel(int32_t x, int32_t y, const Pixel& color);
private:
    BMPFileHeader file_header_;
    BMPInfoHeader info_header_;
    std::vector<std::vector<Pixel>> pixels_;
    int padding_;
};