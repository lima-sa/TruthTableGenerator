#pragma once

#include <string>

void clear_screen();
void print_centered(const std::string& text, int width = 80);
void print_header(int width = 80);
void print_main_menu(int width = 80);
void print_theory_menu(int width = 80);
void display_text_file(const std::string& filename, int width = 80);