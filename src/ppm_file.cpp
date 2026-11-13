#include "C:\Users\user\Desktop\prog\include\ppm_file.hpp"
#include "C:\Users\user\Desktop\prog\include\image.hpp"
#include "C:\Users\user\Desktop\prog\include\color.hpp"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <stdexcept>

// ============================================================================
// Инвариант класса PpmFile:
// - Класс не хранит состояния, все методы статические.
// - Метод load() читает во временное изображение и перемещает его в целевое
//   только при успешном чтении всего файла — оборванный файл не портит
//   открытое изображение.
// - Метод save() проверяет, что изображение не пустое, и явно закрывает файл
//   для обнаружения ошибок записи.
// ============================================================================

namespace {

constexpr long PPM_NUMBER_MAX = 1000000;

void skip_spaces_and_comments(std::istream& file) {
    int c = file.get();
    while (c == '#' || (c != EOF && std::isspace(c))) {
        if (c == '#') {
            while (c != EOF && c != '\n') {
                c = file.get();
            }
        }
        c = file.get();
    }
    if (c != EOF) {
        file.unget();
    }
}

bool read_number(std::istream& file, int& out) {
    skip_spaces_and_comments(file);
    long value = 0;
    int digits = 0;
    bool too_big = false;
    int c = file.get();
    while (c != EOF && std::isdigit(c) && !too_big) {
        value = value * 10 + (c - '0');
        too_big = value > PPM_NUMBER_MAX;
        ++digits;
        c = file.get();
    }
    if (c != EOF) {
        file.unget();
    }
    if (digits == 0 || too_big) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool read_channels(std::istream& file, PpmFormat format, int channels[3]) {
    if (format == PpmFormat::text) {
        return read_number(file, channels[0]) && read_number(file, channels[1])
               && read_number(file, channels[2]);
    }
    char bytes[3];
    if (!file.read(bytes, 3)) {
        return false;
    }
    for (int i = 0; i < 3; ++i) {
        channels[i] = static_cast<unsigned char>(bytes[i]);
    }
    return true;
}

std::uint8_t scale_channel(int value, int maximum) {
    if (maximum != Color::CHANNEL_MAX) {
        value = value * Color::CHANNEL_MAX / maximum;
    }
    return Color::clamp(value);
}

ImageStatus read_header(std::istream& file, PpmFormat& format, int& width, int& height, int& maximum) {
    skip_spaces_and_comments(file);
    char signature[2] = { 0, 0 };
    if (!file.get(signature[0]) || !file.get(signature[1]) || signature[0] != 'P'
        || (signature[1] != '3' && signature[1] != '6')) {
        return ImageStatus::bad_format;
    }
    format = signature[1] == '6' ? PpmFormat::binary : PpmFormat::text;
    if (!read_number(file, width) || !read_number(file, height) || !read_number(file, maximum)) {
        return ImageStatus::bad_format;
    }
    if (width <= 0 || height <= 0 || maximum <= 0 || maximum > 65535) {
        return ImageStatus::bad_format;
    }
    if (format == PpmFormat::binary && maximum > Color::CHANNEL_MAX) {
        return ImageStatus::bad_format;
    }
    if (width > Image::MAX_SIDE || height > Image::MAX_SIDE) {
        return ImageStatus::too_large;
    }
    if (format == PpmFormat::binary && file.get() == EOF) {
        return ImageStatus::corrupt;
    }
    return ImageStatus::ok;
}

} // namespace

ImageStatus PpmFile::load(const std::string& path, Image& image, PpmFormat& format) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        return ImageStatus::cannot_open;
    }

    int width = 0;
    int height = 0;
    int maximum = 0;
    PpmFormat read_format = PpmFormat::text;

    ImageStatus status = read_header(file, read_format, width, height, maximum);
    if (status != ImageStatus::ok) {
        return status;
    }

    Image loaded(width, height);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int c[3];
            if (!read_channels(file, read_format, c)
                || c[0] > maximum || c[1] > maximum || c[2] > maximum) {
                return ImageStatus::corrupt;
            }
            loaded.set_pixel(x, y, Color::from_rgb(scale_channel(c[0], maximum),
                                                    scale_channel(c[1], maximum),
                                                    scale_channel(c[2], maximum)));
        }
    }

    image = std::move(loaded);
    format = read_format;
    return ImageStatus::ok;
}

ImageStatus PpmFile::save(const std::string& path, const Image& image, PpmFormat format) {
    if (image.empty()) {
        return ImageStatus::bad_argument;
    }

    std::ofstream file(path, std::ios::binary);
    if (!file) {
        return ImageStatus::cannot_open;
    }

    file << 'P' << (format == PpmFormat::binary ? '6' : '3') << '\n'
         << image.width() << ' ' << image.height() << '\n'
         << Color::CHANNEL_MAX << '\n';

    for (int y = 0; y < image.height() && file; ++y) {
        for (int x = 0; x < image.width() && file; ++x) {
            Color c = image.pixel(x, y);
            if (format == PpmFormat::text) {
                file << static_cast<int>(c.red()) << ' '
                     << static_cast<int>(c.green()) << ' '
                     << static_cast<int>(c.blue()) << ' ';
            } else {
                file.put(static_cast<char>(c.red()));
                file.put(static_cast<char>(c.green()));
                file.put(static_cast<char>(c.blue()));
            }
        }
        if (format == PpmFormat::text) {
            file << '\n';
        }
    }

    file.close();
    return file ? ImageStatus::ok : ImageStatus::write_failed;
}