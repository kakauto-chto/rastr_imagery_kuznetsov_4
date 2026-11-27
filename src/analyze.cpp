#include "analyze.hpp"
#include <unordered_map>

namespace {
struct ColorCounts {
    std::unordered_map<int, int> counts;
    int best_packed = 0;
    int best_count = 0;
};
} // namespace

std::vector<Color> filter_pixels(const Image& image, const PixelPredicate& predicate) {
    std::vector<Color> selected;
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            const Color c = image.pixel(x, y);
            if (predicate(c)) {
                selected.push_back(c);
            }
        }
    }
    return selected;
}

std::vector<int> map_to_values(const Image& image, const ValueTransform& transform) {
    std::vector<int> values;
    values.reserve(static_cast<std::size_t>(image.width()) * image.height());
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            values.push_back(transform(image.pixel(x, y)));
        }
    }
    return values;
}

double average_brightness(const Image& image) {
    const std::vector<int> lum =
        map_to_values(image, [](const Color& c) { return c.luminance(); });
    if (lum.empty()) {
        return 0.0;
    }
    const long long sum = reduce(lum, 0LL, [](long long& acc, int v) { acc += v; });
    // Деление в double: целочисленное потеряло бы дробную часть.
    return static_cast<double>(sum) / static_cast<double>(lum.size());
}

Histogram channel_histogram(const Image& image) {
    const std::vector<int> packed =
        map_to_values(image, [](const Color& c) { return static_cast<int>(c.packed()); });
    // Один проход по изображению (map), свёртка идёт уже по набору чисел.
    return reduce(packed, Histogram{}, [](Histogram& acc, int v) {
        ++acc[0][(v >> 16) & 0xFF];
        ++acc[1][(v >> 8) & 0xFF];
        ++acc[2][v & 0xFF];
    });
}

double dark_fraction(const Image& image, int threshold) {
    const std::vector<Color> dark = filter_pixels(
        image, [threshold](const Color& c) { return c.luminance() < threshold; });
    const long long total = static_cast<long long>(image.width()) * image.height();
    if (total == 0) {
        return 0.0;
    }
    return static_cast<double>(dark.size()) / static_cast<double>(total);
}

CommonColor most_common_color(const Image& image) {
    const std::vector<int> packed =
        map_to_values(image, [](const Color& c) { return static_cast<int>(c.packed()); });
    const ColorCounts counts = reduce(packed, ColorCounts{}, [](ColorCounts& acc, int v) {
        const int n = ++acc.counts[v];
        if (n > acc.best_count) {
            acc.best_count = n;
            acc.best_packed = v;
        }
    });
    CommonColor result;
    result.color = Color::from_packed(static_cast<std::uint32_t>(counts.best_packed));
    result.count = counts.best_count;
    return result;
}

BrightnessRange brightness_range(const Image& image) {
    const std::vector<int> lum =
        map_to_values(image, [](const Color& c) { return c.luminance(); });
    // Начальное значение {255, 0} — корректно для min/max на любом изображении.
    return reduce(lum, BrightnessRange{}, [](BrightnessRange& acc, int v) {
        if (v < acc.darkest) acc.darkest = v;
        if (v > acc.brightest) acc.brightest = v;
    });
}

Image equalize_levels(const Image& image) {
    if (image.empty()) {
        return Image();
    }
    const Histogram h = channel_histogram(image);   // гистограмма один раз
    std::array<int, 3> lo{};
    std::array<int, 3> hi{};
    for (int c = 0; c < 3; ++c) {
        int first = -1;
        int last = -1;
        for (int v = 0; v < 256; ++v) {
            if (h[c][v] > 0) {
                if (first < 0) first = v;
                last = v;
            }
        }
        lo[c] = first >= 0 ? first : 0;
        hi[c] = last >= 0 ? last : 255;
    }
    // Растяжение — обычная операция над пикселем из практики 13.
    // Захват lo/hi по значению.
    return mapped(image, [lo, hi](const Color& c) {
        const int src[3] = { c.red(), c.green(), c.blue() };
        int out[3];
        for (int i = 0; i < 3; ++i) {
            out[i] = hi[i] > lo[i] ? (src[i] - lo[i]) * 255 / (hi[i] - lo[i]) : src[i];
        }
        return Color::from_rgb(Color::clamp(out[0]), Color::clamp(out[1]), Color::clamp(out[2]));
    });
}