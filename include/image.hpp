#pragma once
#include <string>
#include "color.hpp"
#include <functional>



enum class ImageStatus { ok, cannot_open, bad_format, corrupt, too_large, bad_argument, write_failed };
enum class PpmFormat { text, binary };

struct FillReport {
    int filled = 0;
    int max_stack = 0;
};

class Image {
public:
    static constexpr int MAX_SIDE = 8192;
    static const char* status_text(ImageStatus status);
    
    Image();
    Image(int width, int height);
    Image(const Image& other);
    Image& operator=(const Image& other);
    Image(Image&& other) noexcept;
    Image& operator=(Image&& other) noexcept;
    ~Image();
    
    static ImageStatus check_size(int width, int height);
    [[nodiscard]] bool empty() const { return pixels_ == nullptr; }
    [[nodiscard]] int width() const { return width_; }
    [[nodiscard]] int height() const { return height_; }
    [[nodiscard]] bool inside(int x, int y) const { return x >= 0 && y >= 0 && x < width_ && y < height_; }
    
    [[nodiscard]] Color pixel(int x, int y) const;
    bool set_pixel(int x, int y, Color color);
    
    void fill_gradient();
    void fill_checker(int cell);
    void fill_stripes(int count);
    void invert();
    void brighten(int delta);
    bool min_max(int& darkest, int& brightest) const;
    FillReport flood_fill(int x, int y, Color color);
    
    ImageStatus crop(int x, int y, int width, int height);
    ImageStatus rotate(int angle);
    ImageStatus scale(int width, int height);
    
    void print_short() const;
    
    static int live_count() { return live_count_; }
    static bool trace;
    
private:
    [[nodiscard]] int offset(int x, int y) const { return y * width_ + x; }
    [[nodiscard]] std::size_t count() const {
        return static_cast<std::size_t>(width_) * static_cast<std::size_t>(height_);
    }
    void take_from(Image& other);
    void release();
    
    int width_ = 0;
    int height_ = 0;
    Color* pixels_ = nullptr;
    int id_;
    static int live_count_;
    static int next_id_;
};

// ============================================================================
// Практика 13: операция над пикселем как значение.
//
// Тип операции (п.1 задания): принимает ИСХОДНЫЙ цвет пикселя и возвращает
// НОВЫЙ цвет. Операция чистая: не меняет изображение на месте и не читает
// соседей. Именно поэтому её можно передавать как обычное значение.
using PixelOp = std::function<Color(const Color&)>;
// Та же операция, но ей дополнительно передаются координаты пикселя.
using CoordPixelOp = std::function<Color(int x, int y, const Color&)>;

// Единственный в проекте цикл обхода «применить операцию ко всем пикселям».
// Результат строится в новом изображении, исходное не меняется.
Image mapped(const Image& source, const PixelOp& operation);
// Второй обход: операция получает ещё и координаты (на нём живёт виньетка).
Image mapped_xy(const Image& source, const CoordPixelOp& operation);
// ============================================================================

#ifndef PROG_IMAGE_HPP
#define PROG_IMAGE_HPP
#endif //PROG_IMAGE_HPP