#pragma once
#include "image.hpp"


class Filter {
public:
    virtual ~Filter() = default;
    virtual void apply(Image& image) const = 0;
    [[nodiscard]] virtual const char* name() const = 0;
};

class InvertFilter : public Filter {
public:
    void apply(Image& image) const override;
    [[nodiscard]] const char* name() const override;
};

class GrayscaleFilter : public Filter {
public:
    void apply(Image& image) const override;
    [[nodiscard]] const char* name() const override;
};

class BrightnessFilter : public Filter {
public:
    explicit BrightnessFilter(int delta);
    void apply(Image& image) const override;
    [[nodiscard]] const char* name() const override;
private:
    int delta_;
};

class ContrastFilter : public Filter {
public:
    explicit ContrastFilter(int factor);
    void apply(Image& image) const override;
    [[nodiscard]] const char* name() const override;
private:
    int factor_;
};

class BlurFilter : public Filter {
public:
    void apply(Image& image) const override;
    [[nodiscard]] const char* name() const override;
};

#ifndef PROG_FILTER_HPP
#define PROG_FILTER_HPP
#endif //PROG_FILTER_HPP