#pragma once
#include <array>
#include <functional>
#include <vector>
#include "image.hpp"

// ============================================================================
// Практика 14: три примитива filter / map / reduce.
// Пять аналитических запросов собираются из них, а не из ручных циклов
// со счётчиками. Циклы по изображению живут только здесь, в примитивах.
// ============================================================================

// Предикат — чистая функция: без печати и без изменения пикселей.
using PixelPredicate = std::function<bool(const Color&)>;
// Преобразование пикселя в число.
using ValueTransform = std::function<int(const Color&)>;
// Гистограмма: три канала по 256 уровней.
using Histogram = std::array<std::array<int, 256>, 3>;

struct BrightnessRange {
    // Начальное значение минимума — МАКСИМУМ диапазона, не ноль:
    // иначе «минимум» навсегда остался бы нулём.
    int darkest = Color::CHANNEL_MAX;
    int brightest = 0;
};

struct CommonColor {
    Color color;
    int count = 0;
};

// 1. filter: выборка пикселей по предикату.
std::vector<Color> filter_pixels(const Image& image, const PixelPredicate& predicate);
// 2. map: изображение -> набор чисел.
std::vector<int> map_to_values(const Image& image, const ValueTransform& transform);

// 3. reduce: свёртка набора в одно значение произвольной операцией
// накопления. combine(acc, value) обновляет acc; начальное значение
// задаёт вызывающий (0 для суммы, {255,0} для min/max и т.д.).
template <typename Accumulator, typename Value, typename Combine>
Accumulator reduce(const std::vector<Value>& values, Accumulator initial, Combine combine) {
    Accumulator accumulator = initial;
    for (const Value& value : values) {
        combine(accumulator, value);
    }
    return accumulator;
}

// Пять запросов как комбинации примитивов.
double average_brightness(const Image& image);          // map + reduce(сумма) / count
Histogram channel_histogram(const Image& image);        // map + reduce, один проход
double dark_fraction(const Image& image, int threshold);// filter + size / total
CommonColor most_common_color(const Image& image);      // map + reduce(счётчики)
BrightnessRange brightness_range(const Image& image);   // map + reduce(min/max)

// Выравнивание уровней на основе гистограммы: растянуть диапазон на 0..255.
Image equalize_levels(const Image& image);