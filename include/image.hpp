#pragma once
#include <string>
#include "color.hpp"

// ============================================================================
// Инвариант класса Image:
// - width_ >= 0 && height_ >= 0
// - pixels_ != nullptr <=> изображение не пустое (width_ > 0 && height_ > 0)
// - pixels_ указывает на буфер размером width_ * height_ элементов Color
// - Каждый пиксель в буфере — корректный Color (каналы в [0, 255])
// - id_ уникален для каждого объекта
// - live_count_ точно отражает количество объектов, владеющих буфером
//
// Почему нельзя отдавать указатель на внутренний буфер:
// - Через указатель можно записать данные напрямую, минуя проверки границ
//   (inside/set_pixel) и насыщения каналов (clamp).
// - Можно получить доступ к памяти за пределами буфера.
// - Инвариант класса становится недоказуемым: любой внешний код может
//   испортить состояние объекта.
// - Поэтому класс предоставляет только методы pixel() и set_pixel(),
//   которые проверяют границы и поддерживают инвариант.
// ============================================================================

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

#ifndef PROG_IMAGE_HPP
#define PROG_IMAGE_HPP
#endif //PROG_IMAGE_HPP