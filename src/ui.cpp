#include "ui.h"
#include <iostream>
#include <fstream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void print_centered(const std::string& text, int width) {
    int pad = (width - static_cast<int>(text.length())) / 2;
    if (pad > 0) std::cout << std::string(pad, ' ');
    std::cout << text << "\n";
}

void print_header(int width) {
    print_centered("========================================", width);
    print_centered("   Truth Table Generator & Evaluator   ", width);
    print_centered("        Boolean Algebra Tool           ", width);
    print_centered("========================================", width);
    print_centered(" ", width);
}

void print_main_menu(int width) {
    print_centered("Main Menu:", width);
    print_centered("1. View theory", width);
    print_centered("2. Generate truth table", width);
    print_centered("3. Evaluate expression (0/1)", width);
    print_centered("4. Exit", width);
}

void print_theory_menu(int width) {
    print_centered("Theory:", width);
    print_centered("1. What is Boolean algebra", width);
    print_centered("2. Basic operations", width);
    print_centered("3. Properties of Boolean functions", width);
    print_centered("4. Theorems and laws", width);
    print_centered("5. Back", width);
}

void display_text_file(const std::string& filename, int width) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Cannot open file: " << filename << "\n";
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        // Очень простой перенос — можно улучшить
        if (line.length() > static_cast<size_t>(width)) {
            std::cout << line.substr(0, width) << "\n";
            std::cout << line.substr(width) << "\n";
        } else {
            std::cout << line << "\n";
        }
    }
}