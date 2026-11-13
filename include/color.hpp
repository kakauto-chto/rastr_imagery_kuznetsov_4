#pragma once
#include <cstdint>

// ============================================================================
// Инвариант класса Color:
// - Каждый канал (red_, green_, blue_) находится в диапазоне [0, 255].
// - Цвет всегда корректен: нет отрицательных значений или значений > 255.
// - Методы brighten()/darken() используют насыщение (clamp), чтобы
//   гарантировать соблюдение инварианта при любых входных значениях.
// - packed() и from_packed() взаимно обратны: каналы восстанавливаются точно.
// ============================================================================

class Color {
public:
    static constexpr int CHANNEL_MAX = 255;
    
    static Color from_rgb(std::uint8_t red, std::uint8_t green, std::uint8_t blue);
    static Color from_packed(std::uint32_t packed);
    [[nodiscard]] std::uint32_t packed() const;
    static std::uint8_t clamp(int value);
    
    [[nodiscard]] std::uint8_t red() const { return red_; }
    [[nodiscard]] std::uint8_t green() const { return green_; }
    [[nodiscard]] std::uint8_t blue() const { return blue_; }
    
    [[nodiscard]] bool same_as(Color other) const;
    Color& brighten(int amount);
    Color& darken(int amount);
    [[nodiscard]] std::uint8_t luminance() const;
    [[nodiscard]] Color to_gray() const;
    [[nodiscard]] Color inverted() const;
    
private:
    std::uint8_t red_ = 0;
    std::uint8_t green_ = 0;
    std::uint8_t blue_ = 0;
};

#ifndef PROG_COLOR_H
#define PROG_COLOR_H
#endif //PROG_COLOR_H