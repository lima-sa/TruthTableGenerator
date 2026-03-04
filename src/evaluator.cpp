#include "evaluator.h"
#include <stack>
#include <cctype>
#include <algorithm>
#include <cmath>
#include <iostream>

namespace {

int get_priority(char c) {
    switch (c) {
        case '!': return 5;
        case '&': return 4;
        case '|': return 3;
        case '>': return 2; // ->
        case '=': return 1; // <->
        default:  return 0;
    }
}

bool is_operator(char c) {
    return c == '!' || c == '&' || c == '|' || c == '>' || c == '=';
}

bool is_valid_char(char c) {
    return std::isupper(c) || is_operator(c) || c == '(' || c == ')';
}

} // namespace

bool is_valid_expression(const std::string& expr) {
    if (expr.empty()) return false;

    int paren = 0;
    bool last_was_operand = false;

    for (size_t i = 0; i < expr.size(); ++i) {
        char c = expr[i];
        if (!is_valid_char(c)) return false;

        if (c == '(') paren++;
        else if (c == ')') {
            if (--paren < 0) return false;
        }
        else if (std::isupper(c)) {
            last_was_operand = true;
        }
        else if (is_operator(c)) {
            if (c != '!' && !last_was_operand) return false;
            last_was_operand = false;
        }
    }

    return paren == 0 && last_was_operand;
}

std::set<char> extract_variables(const std::string& expr) {
    std::set<char> vars;
    for (char c : expr) {
        if (std::isupper(c)) vars.insert(c);
    }
    return vars;
}

std::string infix_to_postfix(const std::string& expr) {
    std::string postfix;
    std::stack<char> st;

    for (size_t i = 0; i < expr.size(); ++i) {
        char c = expr[i];

        if (std::isupper(c)) {
            postfix += c;
        }
        else if (c == '(') {
            st.push(c);
        }
        else if (c == ')') {
            while (!st.empty() && st.top() != '(') {
                postfix += st.top(); st.pop();
            }
            if (!st.empty()) st.pop();
        }
        else if (is_operator(c)) {
            while (!st.empty() && st.top() != '(' &&
                   get_priority(c) <= get_priority(st.top())) {
                postfix += st.top(); st.pop();
            }
            st.push(c);
        }
    }

    while (!st.empty()) {
        postfix += st.top(); st.pop();
    }

    return postfix;
}

bool evaluate_postfix(
    const std::string& postfix,
    const std::map<char, bool>& assignment
) {
    std::stack<bool> st;

    for (char c : postfix) {
        if (std::isupper(c)) {
            auto it = assignment.find(c);
            if (it == assignment.end()) throw std::runtime_error("Missing variable");
            st.push(it->second);
        }
        else {
            bool b = st.top(); st.pop();

            if (c == '!') {
                st.push(!b);
            }
            else {
                bool a = st.top(); st.pop();

                switch (c) {
                    case '&': st.push(a && b); break;
                    case '|': st.push(a || b); break;
                    case '>': st.push(!a || b); break;  // ->
                    case '=': st.push(a == b); break;   // <->
                    default: throw std::runtime_error("Unknown operator");
                }
            }
        }
    }

    return st.top();
}

std::vector<bool> generate_truth_table(
    const std::string& expr,
    std::ostream& out
) {
    if (!is_valid_expression(expr)) {
        out << "Invalid expression!\n";
        return {};
    }

    auto vars = extract_variables(expr);
    if (vars.empty()) {
        out << "No variables found.\n";
        return {};
    }

    std::vector<char> var_list(vars.begin(), vars.end());
    int n = static_cast<int>(var_list.size());
    int rows = 1 << n;

    std::vector<bool> results;
    results.reserve(rows);

    // Header
    for (char v : var_list) out << v << "\t";
    out << expr << "\n";

    for (int i = 0; i < rows; ++i) {
        std::map<char, bool> assignment;

        for (int j = 0; j < n; ++j) {
            bool val = (i & (1 << (n - 1 - j))) != 0;
            assignment[var_list[j]] = val;
            out << val << "\t";
        }

        std::string postfix = infix_to_postfix(expr);
        bool res = evaluate_postfix(postfix, assignment);
        results.push_back(res);

        out << res << "\n";
    }

    return results;
}
bool evaluate_numeric_expression(const std::string& expr) {
    if (!is_valid_expression(expr)) {
        throw std::runtime_error("Invalid expression");
    }

    std::string postfix = infix_to_postfix(expr);

    std::stack<bool> st;

    for (char c : postfix) {
        if (c == '0') {
            st.push(false);
        }
        else if (c == '1') {
            st.push(true);
        }
        else if (c == '!') {
            bool b = st.top(); st.pop();
            st.push(!b);
        }
        else {
            bool b = st.top(); st.pop();
            bool a = st.top(); st.pop();

            switch (c) {
                case '&': st.push(a && b); break;
                case '|': st.push(a || b); break;
                case '>': st.push(!a || b); break;  // ->
                case '=': st.push(a == b); break;   // <->
                default:
                    throw std::runtime_error("Unknown operator in numeric eval");
            }
        }
    }

    if (st.size() != 1) {
        throw std::runtime_error("Invalid postfix evaluation");
    }

    return st.top();
}