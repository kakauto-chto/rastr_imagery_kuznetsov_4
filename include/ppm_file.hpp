#pragma once
#include <string>
#include "image.hpp"



class PpmFile {
public:
    static ImageStatus load(const std::string& path, Image& image, PpmFormat& format);
    static ImageStatus save(const std::string& path, const Image& image, PpmFormat format);
};

#ifndef PROG_PPM_FILE_HPP
#define PROG_PPM_FILE_HPP
#endif //PROG_PPM_FILE_HPP