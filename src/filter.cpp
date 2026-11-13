#include "C:\Users\user\Desktop\prog\include\filter.hpp"
#include "C:\Users\user\Desktop\prog\include\image.hpp"
#include "C:\Users\user\Desktop\prog\include\color.hpp"
#include <algorithm>

// ============================================================================
// Инвариант базового класса Filter:
// - Объект фильтра всегда готов к применению.
// - Деструктор виртуальный: без него удаление через указатель на базовый
//   класс hвызовет только деструктор базы, а не наследника — ресурсы
//   наследника не освободятся.
// - Метод apply() принимает изображение по неконстантной ссылке и может
//   изменять его пиксели.
// ============================================================================

// ============================================================================
// InvertFilter — инверсия цветов
// Инвариант: фильтр не хранит состояния, всегда готов к применению.
// ============================================================================

void InvertFilter::apply(Image& image) const {
    image.invert();
}

const char* InvertFilter::name() const {
    return "Invert";
}

// ============================================================================
// GrayscaleFilter — оттенки серого
// Инвариант: фильтр не хранит состояния.
// ============================================================================

void GrayscaleFilter::apply(Image& image) const {
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            Color c = image.pixel(x, y);
            image.set_pixel(x, y, c.to_gray());
        }
    }
}

const char* GrayscaleFilter::name() const {
    return "Grayscale";
}

// ============================================================================
// BrightnessFilter — изменение яркости
// Инвариант: delta_ — целое число; положительное осветляет, отрицательное
// затемняет. Насыщение каналов гарантируется методом Color::brighten().
// ============================================================================

BrightnessFilter::BrightnessFilter(int delta) : delta_(delta) {}

void BrightnessFilter::apply(Image& image) const {
    image.brighten(delta_);
}

const char* BrightnessFilter::name() const {
    return "Brightness";
}

// ============================================================================
// ContrastFilter — контраст
// Инвариант: factor_ — целое число; 100 — без изменений, >100 — увеличение,
// <100 — уменьшение. Формула: new = (old - 128) * factor / 100 + 128.
// Насыщение гарантируется Color::clamp().
// ============================================================================

ContrastFilter::ContrastFilter(int factor) : factor_(factor) {}

void ContrastFilter::apply(Image& image) const {
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            Color c = image.pixel(x, y);
            int r = (static_cast<int>(c.red()) - 128) * factor_ / 100 + 128;
            int g = (static_cast<int>(c.green()) - 128) * factor_ / 100 + 128;
            int b = (static_cast<int>(c.blue()) - 128) * factor_ / 100 + 128;
            image.set_pixel(x, y, Color::from_rgb(Color::clamp(r),
                                                   Color::clamp(g),
                                                   Color::clamp(b)));
        }
    }
}

const char* ContrastFilter::name() const {
    return "Contrast";
}

// ============================================================================
// BlurFilter — размытие (box blur 3x3)
// Инвариант: фильтр не хранит состояния. Результат для каждого пикселя
// вычисляется на основе ИСХОДНОГО изображения, поэтому используется
// временный буфер result. Писать в тот же буфер нельзя: обработанные
// пиксели использовались бы как исходные для следующих, и картинка
// «смазывалась» бы в одну сторону.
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
                static_cast<std::uint8_t>(sum_b / count)
            ));
        }
    }

    image = std::move(result);
}

const char* BlurFilter::name() const {
    return "Blur";
}

// ============================================================================
// Вопрос: поворот на 90 градусов — это фильтр или отдельная сущность?
//
// Ответ: Поворот на 90 градусов — это ОТДЕЛЬНАЯ СУЩНОСТЬ, а не фильтр.
//
// Обоснование через принцип подстановки Лисков:
// - Фильтры предполагают, что размеры изображения не меняются. Метод
//   apply() модифицирует пиксели, сохраняя геометрию (ширину и высоту).
// - Поворот на 90° меняет ширину и высоту местами. Это нарушает инвариант
//   фильтра о неизменности размеров.
// - Если бы поворот был фильтром, код, ожидающий неизменности размеров
//   после применения фильтра (например, цикл по исходным координатам),
//   сломался бы — принцип подстановки нарушен.
//
// Поэтому поворот — это операция геометрической трансформации, а не фильтр.
// ============================================================================