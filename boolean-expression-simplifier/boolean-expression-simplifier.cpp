#include <iostream>
#include <algorithm>
#include <cctype>
#include <string>
#include <vector>
#include <stack>

class AbstractSyntaxTree {
public:
    struct Node {
        char data;
        Node* left;
        Node* right;
    };

private:
    Node* root;

    void postorder_delete_recursive(Node* current) {
        if (current == nullptr) {
            return;
        }
        postorder_delete_recursive(current->left);
        postorder_delete_recursive(current->right);
        delete current;
    }

public:
    AbstractSyntaxTree() : root(nullptr) {}
    AbstractSyntaxTree(Node* newTree) : root(newTree) {}

    ~AbstractSyntaxTree() {
        postorder_delete_recursive(root);
    }

    void set_root(Node* newRoot) {
        if (root != nullptr) {
            postorder_delete_recursive(root);
        }
        root = newRoot;
    }

    Node* get_root() const {
        return root;
    }
};
using Node = AbstractSyntaxTree::Node;

void safe_input(std::string& expr) {
    bool correct_expr;
    do {
        std::getline(std::cin, expr);
        if (expr == "exit") {
            return;
        }

        //correct_expr = true;

        correct_expr = !std::all_of(expr.begin(), expr.end(), [](char c) { 
            return std::string_view("&|~^()= ").find(c) != std::string_view::npos;
        }) && !std::all_of(expr.begin(), expr.end(), [expr](char c) {
            for (auto it = expr.begin(); it != expr.end(); ++it) {
                return std::isalpha(c);
            }
        });

        if (!correct_expr) {
            correct_expr = false;
            std::cout << "Error: invalid bool expression. Try again." << std::endl;
        }

    } while (!correct_expr);
}

bool bool_expression_validation(std::string_view expr) {
    int operators_count = 0;
    int operands_count = 0;
    int open_parentheses_count = 0;
    int close_parentheses_count = 0;

    for (auto it = expr.begin(); it != expr.end(); it++) {
        if (std::string_view("&|~^").find(*it) != std::string_view::npos) {
            if (*it == '~'
                &&
                (it == expr.begin() || std::string_view("&|^").find(*(std::prev(it))) != std::string_view::npos || *(std::prev(it)) == ' ' || *(std::prev(it)) == '(')) {
                continue;
            }
            operators_count++;
        }
        else if (std::string_view("()").find(*it) != std::string_view::npos) {
            if (std::string_view("(").find(*it) != std::string_view::npos) {
                open_parentheses_count++;
            }
            else if (std::string_view(")").find(*it) != std::string_view::npos) {
                close_parentheses_count++;
            }
        }
        else if (std::isalpha(static_cast<unsigned char>(*it))) {
            operands_count++;
        }
    }


    if (operands_count == 0) {
        return false;
    }
    else if (operands_count != operators_count + 1) {
        return false;
    }
    else if (open_parentheses_count != close_parentheses_count) {
        return false;
    }

    return true;
}

//void print_truth_table() {
//
//}

Node* shunting_yard_algorithm(std::string_view expr) {
    std::vector<char> output_arr;
    std::stack<char> operators_stack;

    for (auto it = expr.begin(); it != expr.end(); it++) {
        if (*it == ' ') continue;

        if (std::string_view("&|~^()").find(*it) != std::string_view::npos) {
            if (*it == ')') {
                while (!operators_stack.empty() && (operators_stack.top() != '(')) {
                    output_arr.push_back(operators_stack.top());
                    operators_stack.pop();
                }
                if (!operators_stack.empty()) {
                    operators_stack.pop();
                    continue;
                }
                else {
                    return {};
                }
            }
            else if (*it == '~') {
                if (it == expr.begin() || std::string_view("&|^(").find(*it) != std::string_view::npos) {
                    output_arr.push_back(*it);
                    continue;
                }
            }
            else if (*it == '^') {
                while (!operators_stack.empty() && operators_stack.top() == '^') {
                    output_arr.push_back(operators_stack.top());
                    operators_stack.pop();
                }
            }
            else if (*it == '|') {
                while (!operators_stack.empty() && operators_stack.top() != '(') {
                    output_arr.push_back(operators_stack.top());
                    operators_stack.pop();
                }
            }
            else if (*it == '=') {
                if (output_arr.empty()) {
                    return {};
                }
                output_arr.push_back('=');
                continue;
            }
            operators_stack.push(*it);
            continue;
        }
        else {
            output_arr.push_back(*it);
        }
    }

    while (!operators_stack.empty()) {
        output_arr.push_back(operators_stack.top());
        operators_stack.pop();
    }

    std::stack<Node*> build_tree;

    for (char c : output_arr) {
        if (std::isalpha(c)) {
            Node* newNode = new Node{ c, nullptr, nullptr };
            build_tree.push(newNode);
        }
        else {
            if (std::string_view("&|^").find(c) != std::string_view::npos){
                Node* b = build_tree.top();
                build_tree.pop();
                Node* a = build_tree.top();
                build_tree.pop();
                Node* newNode = new Node{ c, a, b };
                build_tree.push(newNode);
            }
            else if (c == '~') {
                Node* a = build_tree.top();
                build_tree.pop();
                Node* newNode_not = new Node{ c, nullptr, a };
                build_tree.push(newNode_not);
            }
        }
    }
    Node* new_root = (!build_tree.empty()) ? build_tree.top() : nullptr;
    return new_root;
}


void reverse_polish_notation_output(Node* current) {
    if (current == nullptr) return;

    reverse_polish_notation_output(current->left);
    reverse_polish_notation_output(current->right);
    std::cout << current->data << ". ";
}


int main()
{
    std::cout << "available variables: A, B, C." << std::endl;
    std::cout << "available operators: AND(&), OR(|), XOR(^), NOT(~).\n" << std::endl;

    std::string bool_e;

    bool is_running = true;
    while (is_running) {

        std::cout << "Enter a bool expression. Enter 'exit' to close the program: " << std::endl;

        bool correct_expr = false;
        while (!correct_expr) {


            // First level of protection: check for valid characters and empty input. Use custom safe_input function instead of std::cin.
            safe_input(bool_e);

            
            if (bool_e == "exit") {
                is_running = false;
                break;
            }


            // Second level of protection: check for boolean correctness (e.g. balance of operands/operators and parentheses).
            if (bool_expression_validation(bool_e)) {
                correct_expr = true;
            }
            else {
                std::cout << "Error: invalid bool expression. Try again." << std::endl;
            }
        }

        Node* AST = shunting_yard_algorithm(bool_e);

        std::cout << "reverse polish notation: ";
        reverse_polish_notation_output(AST);
        std::cout << '\n' << std::endl;

        AbstractSyntaxTree tree(AST);

        std::cout << "----------------------------------------------------------------------------------------------\n" << std::endl;
    }

    return 0;
}