#include <iostream>
#include <string>
#include <algorithm>

class AbstractSyntaxTree {
private:
    struct Node {
        char data;
        Node* left;
        Node* right;
    };
    Node* root;

public:
    AbstractSyntaxTree() : root(nullptr) {}
};

void safe_input(std::string& expr) {
    bool correct_expr;
    do {
        std::getline(std::cin, expr);
        if (expr == "exit") {
            return;
        }

        correct_expr = true;
        if (!std::all_of(expr.begin(), expr.end(), [](char c) { return std::string_view("abcABC&|~^()= ").find(c) != std::string_view::npos; })) {
            correct_expr = false;
            std::cout << "Error: invalid bool expression. Try again." << std::endl;
        }

    } while (!correct_expr);
}

//void print_truth_table() {
//
//}

//void shunting_yard_algorithm() {
//
//}

int main()
{
    std::cout << "available variables: A, B, C." << std::endl;
    std::cout << "available operators: AND(&), OR(|), XOR(^), NOT(~)." << std::endl;

    std::string bool_e;
    std::cout << "Enter a bool expression. Enter 'exit' to close the program: " << std::endl;
    safe_input(bool_e);

    return 0;
}