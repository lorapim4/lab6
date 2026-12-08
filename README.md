# lab6: водяной знак на BMP

![CI](https://github.com/lorapim4/lab6/actions/workflows/ci.yml/badge.svg)

Программа на C++17 накладывает водяной знак на изображение и сохраняет результат в новый файл.
Поддерживается только несжатый 24-битный BMP.

## Структура

- `lib/bmp.*`: чтение и запись BMP
- `lib/watermark.*`: наложение водяного знака
- `src/main.cpp`: запуск программы
- `tests/`: тесты на GoogleTest
- `examples/`: примеры изображений

## Сборка и тесты

Нужны CMake 3.16+ и компилятор C++17.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Запуск

```bash
./build/watermark <base.bmp> <watermark.bmp> <output.bmp> [alpha] [topleft|center|bottomright]
./build/watermark examples/original.bmp examples/watermark.bmp result.bmp 0.4 bottomright
```

## Алгоритм

`new = orig * (1 - alpha) + mark * alpha`, по умолчанию alpha = 0.4.

## Результат

Оригинал, водяной знак и результат:

![original](examples/original.bmp)
![watermark](examples/watermark.bmp)
![result](examples/result.bmp)

## Тесты

Проверяются смешивание цветов, размещение знака, неизменность оригинала,
слишком большой знак и повторная загрузка файла.

## Команда

- Родион Варлаков: класс BMP
- Денис Браев: наложение водяного знака и тесты
- Волощук Марк: интеграция, CMake, CI, документация

## Что можно улучшить

Поддержка 32-битных BMP и масштабирование водяного знака.