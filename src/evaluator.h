#pragma once

#include <string>
#include <set>
#include <map>
#include <vector>

enum class Operator {
    NOT, AND, OR, IMPL, EQUIV
};

struct Token {
    bool is_var = false;
    char var = 0;
    bool is_const = false;
    bool value = false;
    Operator op = Operator::AND; // dummy
};


bool is_valid_expression(const std::string& expr);

std::set<char> extract_variables(const std::string& expr);

std::string infix_to_postfix(const std::string& expr);

bool evaluate_postfix(
    const std::string& postfix,
    const std::map<char, bool>& assignment
);

bool evaluate_numeric_expression(const std::string& expr);


std::vector<bool> generate_truth_table(
    const std::string& expr,
    std::ostream& out = std::cout
);