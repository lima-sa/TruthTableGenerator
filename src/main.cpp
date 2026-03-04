#include "evaluator.h"
#include "ui.h"
#include <iostream>
#include <string>
#include <limits>

int main() {
    const int WIDTH = 80;
    clear_screen();
    print_header(WIDTH);

    while (true) {
        print_main_menu(WIDTH);
        std::cout << "\nChoose (1-4): ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        clear_screen();

        if (choice == 1) {
            // Теория
            while (true) {
                print_theory_menu(WIDTH);
                std::cout << "\nChoose (1-5): ";
                int sub;
                std::cin >> sub;

                if (sub == 5) break;

                clear_screen();
                std::string file;

                if (sub == 1) file = "src/theory/boolean_algebra.txt";
                else if (sub == 2) file = "src/theory/boolean_operations.txt";
                else if (sub == 3) file = "src/theory/boolean_properties.txt";
                else if (sub == 4) file = "src/theory/boolean_theorems.txt";
                else continue;

                display_text_file(file, WIDTH);
                std::cout << "\nPress Enter to continue...";
                std::cin.ignore();
                std::cin.get();
                clear_screen();
            }
        }
        else if (choice == 2) {
            // Таблица истинности
            std::cout << "Enter expression (example: (A|B)&!(A&B))\n> ";
            std::string expr;
            std::cin.ignore();
            std::getline(std::cin, expr);

            clear_screen();
            generate_truth_table(expr, std::cout);

            std::cout << "\nPress Enter...";
            std::cin.get();
        }
        else if (choice == 3) {
    clear_screen();
    std::cout << "Evaluate expression with 0/1\n";
    std::cout << "Example: (1|0)&!(1&1)->(0|1)\n> ";

    std::string expr;
    std::cin.ignore();
    std::getline(std::cin, expr);

    if (expr.empty()) {
        std::cout << "Empty input.\n";
    }
    else {
        try {
            bool result = evaluate_numeric_expression(expr);
            std::cout << "\nResult: " << (result ? "1 (true)" : "0 (false)") << "\n\n";
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
            std::cout << "Check syntax. Supported: 0,1,!,&,|,->,<->,(,)\n";
        }
    }

    std::cout << "\nPress Enter to continue...";
    std::cin.get();
}
        else if (choice == 4) {
            std::cout << "Goodbye!\n";
            break;
        }

        clear_screen();
    }

    return 0;
}