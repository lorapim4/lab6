#include "bmp.hpp"
#include <fstream>
#include <iostream>

bool ImageBMP::save(const std::string& output) const{
    // файла нет в структуре
    if (!file_header_.file_size){ 
        return false;
    }

    std::ofstream file(output, std::ios::binary);
    
    // файл не открылся
    if (!file.is_open()){
        return false;
    }

    // служебная информация
    file.write(reinterpret_cast<const char*>(&file_header_), sizeof(BMPFileHeader));
    file.write(reinterpret_cast<const char*>(&info_header_), sizeof(BMPInfoHeader));

    // сетка пикселей
    for (int32_t y = info_header_.height - 1; y >= 0; --y){
        file.write(reinterpret_cast<const char*>(pixels_[y].data()), sizeof(Pixel) * info_header_.width);
        const char empty[3]{};
        file.write(empty, padding_);
    }

    // проверка на ошибку при записи
    return !file.fail();
}

bool ImageBMP::load(const std::string& input){
    std::ifstream file(input, std::ios::binary);
    
    // файл не открылся
    if (!file.is_open()){
        return false;
    }

    // служебная информация
    file.read(reinterpret_cast<char*>(&file_header_), sizeof(BMPFileHeader));
    file.read(reinterpret_cast<char*>(&info_header_), sizeof(BMPInfoHeader));
    
    // проверка на корректность
    if (file_header_.file_type != 0x4D42 || info_header_.bit_count != 24 ||
        info_header_.compression != 0 ||
        info_header_.width <= 0 || info_header_.height <= 0 ||
        info_header_.size < 40){
            return false;
    }

    // смещение до пикселей
    file.seekg(file_header_.offset_data, std::ios::beg);

    // отступ до кратного 4 байтам (ширина должна быть кратна 4)
    padding_ = (4 - (info_header_.width * 3) % 4) % 4;

    // сетка пикселей
    pixels_.assign(info_header_.height, std::vector<Pixel>(info_header_.width));
    for (int32_t y = info_header_.height - 1; y >= 0; --y){
        file.read(reinterpret_cast<char*>(pixels_[y].data()), sizeof(Pixel) * info_header_.width);
        char empty[3];
        file.read(empty, padding_);
    }

    // изменение служебной информации до стандарта
    info_header_.size = 40;
    file_header_.offset_data = 54;
    info_header_.size_image = (info_header_.width * 3 + padding_) * info_header_.height;
    file_header_.file_size = 54 + info_header_.size_image;
    
    // проверка на ошибку при чтении
    return !file.fail();
}

int32_t ImageBMP::getWidth() const{ return info_header_.width; }

int32_t ImageBMP::getHeight() const{ return info_header_.height; }

Pixel ImageBMP::getPixel(int32_t x, int32_t y) const{
    // проверка на валидность координат
    if (x < 0 || x >= info_header_.width || y < 0 || y >= info_header_.height){
        std::cout << "incorrect index (out of range)!" << '\n';
        return Pixel();
    }

    return pixels_[y][x];
}

void ImageBMP::setPixel(int32_t x, int32_t y, const Pixel& color){
    // проверка на валидность координат
    if (x < 0 || x >= info_header_.width || y < 0 || y >= info_header_.height){
        std::cout << "incorrect index (out of range)!" << '\n';
        return;
    }
    
    pixels_[y][x] = color;
}
