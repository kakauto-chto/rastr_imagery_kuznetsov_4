#pragma once
#include <string>
#include <vector>
#include "image.hpp"

// ============================================================================
// Инвариант класса Editor:
// - path_ — путь к файлу (может быть пустым, если файл не задан)
// - image_ — текущее изображение (может быть пустым, пока ничего не загружено)
// - Все команды проверяют наличие изображения через require_image() перед
//   выполнением операций, требующих изображение
// ============================================================================

class Editor {
public:
    bool execute(const std::vector<std::string>& words);
    void set_path(const std::string& path) { path_ = path; }
    [[nodiscard]] bool loaded() const { return !image_.empty(); }
    [[nodiscard]] ImageStatus save_to_path() const;
    [[nodiscard]] const std::string& path() const { return path_; }
    static void print_help();
    
private:
    [[nodiscard]] bool require_image() const;
    bool ensure_image(int width, int height);
    void print_info() const;
    
    void command_size(const std::vector<std::string>& words);
    void command_gen(const std::vector<std::string>& words);
    void command_invert();
    void command_bright(const std::vector<std::string>& words);
    void command_crop(const std::vector<std::string>& words);
    void command_rotate(const std::vector<std::string>& words);
    void command_scale(const std::vector<std::string>& words);
    void command_fill(const std::vector<std::string>& words);
    void command_filltest();
    void command_minmax() const;
    void command_load(const std::vector<std::string>& words);
    void command_save(const std::vector<std::string>& words);
    void command_filters();
    
    static void command_colors();
    static void command_demo();
    static void command_stress(const std::vector<std::string>& words);
    
    std::string path_;
    Image image_;
};

#ifndef PROG_EDITOR_HPP
#define PROG_EDITOR_HPP
#endif //PROG_EDITOR_HPP