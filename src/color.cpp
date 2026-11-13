#include "C:\Users\user\Desktop\prog\include\color.hpp"

// ============================================================================
// Инвариант класса Color:
// - Каждый канал (red_, green_, blue_) находится в диапазоне [0, 255].
// - Цвет всегда корректен: нет отрицательных значений или значений > 255.
// - Методы brighten()/darken() используют насыщение (clamp), чтобы
//   гарантировать соблюдение инварианта при любых входных значениях.
// - packed() и from_packed() взаимно обратны: каналы восстанавливаются точно.
// ============================================================================

namespace {
constexpr int RED_SHIFT = 16;
constexpr int GREEN_SHIFT = 8;
constexpr std::uint32_t CHANNEL_MASK = 0xFFu;
} // namespace

Color Color::from_rgb(std::uint8_t red, std::uint8_t green, std::uint8_t blue) {
    Color color;
    color.red_ = red;
    color.green_ = green;
    color.blue_ = blue;
    return color;
}

Color Color::from_packed(std::uint32_t packed) {
    return from_rgb(static_cast<std::uint8_t>((packed >> RED_SHIFT) & CHANNEL_MASK),
                    static_cast<std::uint8_t>((packed >> GREEN_SHIFT) & CHANNEL_MASK),
                    static_cast<std::uint8_t>(packed & CHANNEL_MASK));
}

std::uint32_t Color::packed() const {
    return (static_cast<std::uint32_t>(red_) << RED_SHIFT)
           | (static_cast<std::uint32_t>(green_) << GREEN_SHIFT) | blue_;
}

std::uint8_t Color::clamp(int value) {
    if (value < 0) {
        return 0;
    }
    if (value > CHANNEL_MAX) {
        return CHANNEL_MAX;
    }
    return static_cast<std::uint8_t>(value);
}

bool Color::same_as(Color other) const {
    return red_ == other.red_ && green_ == other.green_ && blue_ == other.blue_;
}

Color& Color::brighten(int amount) {
    this->red_ = clamp(this->red_ + amount);
    this->green_ = clamp(this->green_ + amount);
    this->blue_ = clamp(this->blue_ + amount);
    return *this;
}

Color& Color::darken(int amount) {
    return brighten(-amount);
}

std::uint8_t Color::luminance() const {
    return clamp((299 * red_ + 587 * green_ + 114 * blue_) / 1000);
}

Color Color::to_gray() const {
    std::uint8_t level = luminance();
    return from_rgb(level, level, level);
}

Color Color::inverted() const {
    return from_rgb(static_cast<std::uint8_t>(CHANNEL_MAX - red_),
                    static_cast<std::uint8_t>(CHANNEL_MAX - green_),
                    static_cast<std::uint8_t>(CHANNEL_MAX - blue_));
}