#include "filter.hpp"
#include "image.hpp"
#include "color.hpp"
#include <algorithm>
#include <utility>

// ============================================================================
// Практика 13. Четыре фильтра теперь НЕ содержат собственных циклов:
// каждый выражен лямбдой, переданной в единственный обход mapped().
//
// Лямбда без захвата (invert, grayscale) эквивалентна обычной функции и
// не создаёт объект с полями. Лямбда с захватом (brightness, contrast)
// создаёт объект-замыкание, хранящий параметр; захват ТОЛЬКО по значению,
// чтобы лямбда не зависела от времени жизни локальной переменной.
//
// Вывод (п.5): раньше четыре фильтра несли по собственному циклу обхода
// (~10 строк каждый); теперь обход один, а фильтры — лямбды в 1–4 строки.
// ============================================================================

void InvertFilter::apply(Image& image) const {
    image = mapped(image, [](const Color& c) { return c.inverted(); });
}

const char* InvertFilter::name() const {
    return "Invert";
}

void GrayscaleFilter::apply(Image& image) const {
    image = mapped(image, [](const Color& c) { return c.to_gray(); });
}

const char* GrayscaleFilter::name() const {
    return "Grayscale";
}

BrightnessFilter::BrightnessFilter(int delta) : delta_(delta) {}

void BrightnessFilter::apply(Image& image) const {
    image = mapped(image, [delta = delta_](const Color& c) {
        Color result = c;
        result.brighten(delta);
        return result;
    });
}

const char* BrightnessFilter::name() const {
    return "Brightness";
}

ContrastFilter::ContrastFilter(int factor) : factor_(factor) {}

void ContrastFilter::apply(Image& image) const {
    image = mapped(image, [factor = factor_](const Color& c) {
        const int r = (static_cast<int>(c.red()) - 128) * factor / 100 + 128;
        const int g = (static_cast<int>(c.green()) - 128) * factor / 100 + 128;
        const int b = (static_cast<int>(c.blue()) - 128) * factor / 100 + 128;
        return Color::from_rgb(Color::clamp(r), Color::clamp(g), Color::clamp(b));
    });
}

const char* ContrastFilter::name() const {
    return "Contrast";
}

// ============================================================================
// Blur НЕ выражается через mapped(): результат пикселя зависит от СОСЕДЕЙ,
// а операция над пикселем видит только свой цвет. Размытию нужен другой вид
// обхода — с доступом к окрестности, поэтому у него собственный цикл и
// временный буфер (писать в тот же буфер нельзя: обработанные пиксели
// стали бы исходными для следующих).
// ============================================================================
void BlurFilter::apply(Image& image) const {
    int width = image.width();
    int height = image.height();
    Image result(width, height);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int sum_r = 0, sum_g = 0, sum_b = 0;
            int count = 0;
            for (int dy = -1; dy <= 1; ++dy) {
                for (int dx = -1; dx <= 1; ++dx) {
                    int nx = x + dx;
                    int ny = y + dy;
                    if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                        Color c = image.pixel(nx, ny);
                        sum_r += c.red();
                        sum_g += c.green();
                        sum_b += c.blue();
                        ++count;
                    }
                }
            }
            result.set_pixel(x, y, Color::from_rgb(
                static_cast<std::uint8_t>(sum_r / count),
                static_cast<std::uint8_t>(sum_g / count),
                static_cast<std::uint8_t>(sum_b / count)));
        }
    }
    image = std::move(result);
}

const char* BlurFilter::name() const {
    return "Blur";
}