#pragma once
#include <string>
#include "image.hpp"

// ============================================================================
// Инвариант класса PpmFile:
// - Класс не хранит состояния, все методы статические.
// - Метод load() читает во временное изображение и перемещает его в целевое
//   только при успешном чтении всего файла — оборванный файл не портит
//   открытое изображение.
// - Метод save() проверяет, что изображение не пустое, и явно закрывает файл
//   для обнаружения ошибок записи.
// ============================================================================

class PpmFile {
public:
    static ImageStatus load(const std::string& path, Image& image, PpmFormat& format);
    static ImageStatus save(const std::string& path, const Image& image, PpmFormat format);
};

#ifndef PROG_PPM_FILE_HPP
#define PROG_PPM_FILE_HPP
#endif //PROG_PPM_FILE_HPP