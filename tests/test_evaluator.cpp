#define CATCH_CONFIG_MAIN
#include <../catch_all.hpp>

#include "../src/evaluator.h"

TEST_CASE("Infix to Postfix conversion", "[postfix]") {
    REQUIRE(infix_to_postfix("A&B") == "AB&");
    REQUIRE(infix_to_postfix("A|B&C") == "ABC|&");
    REQUIRE(infix_to_postfix("!A&B") == "A!B&");
    REQUIRE(infix_to_postfix("(A|B)&C") == "AB|C&");
    REQUIRE(infix_to_postfix("A->B->C") == "ABC->->");
    REQUIRE(infix_to_postfix("A<->!B") == "AB! <->");   // пробел для читаемости, но в коде без пробела
}

TEST_CASE("Validity checks", "[validation]") {
    REQUIRE(is_valid_expression("A&B") == true);
    REQUIRE(is_valid_expression("(A|B)&C") == true);
    REQUIRE(is_valid_expression("!A->B") == true);
    REQUIRE(is_valid_expression("") == false);
    REQUIRE(is_valid_expression("A&B|") == false);
    REQUIRE(is_valid_expression("A))B") == false);
    REQUIRE(is_valid_expression("1&2") == false);     // цифры не разрешены в обычном режиме
}

TEST_CASE("Numeric expression evaluation (0/1)", "[numeric]") {
    REQUIRE(evaluate_numeric_expression("1") == true);
    REQUIRE(evaluate_numeric_expression("0") == false);
    REQUIRE(evaluate_numeric_expression("!0") == true);
    REQUIRE(evaluate_numeric_expression("!1") == false);
    REQUIRE(evaluate_numeric_expression("1&1") == true);
    REQUIRE(evaluate_numeric_expression("1&0") == false);
    REQUIRE(evaluate_numeric_expression("1|0") == true);
    REQUIRE(evaluate_numeric_expression("0|0") == false);
    REQUIRE(evaluate_numeric_expression("(1|0)&!1") == false);
    REQUIRE(evaluate_numeric_expression("1->0") == false);     // импликация
    REQUIRE(evaluate_numeric_expression("0->1") == true);
    REQUIRE(evaluate_numeric_expression("1<->1") == true);
    REQUIRE(evaluate_numeric_expression("1<->0") == false);
}

TEST_CASE("Variable-based evaluation", "[variables]") {
    std::map<char, bool> assign {{'A', true}, {'B', false}};

    REQUIRE(evaluate_postfix(infix_to_postfix("A&B"), assign) == false);
    REQUIRE(evaluate_postfix(infix_to_postfix("A|B"), assign) == true);
    REQUIRE(evaluate_postfix(infix_to_postfix("!A"), assign) == false);
    REQUIRE(evaluate_postfix(infix_to_postfix("A->B"), assign) == false);
}