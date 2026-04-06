#include <iostream>
#include <utility>
#include <vector>
#include <string>
#include <windows.h>

using namespace std;

struct Node {
    string value;
    vector<Node*> children;

    explicit Node(string v) : value( std::move(v) ) {}
};

string input;
int pos = 0;

void Espacios() {
    while (pos < input.size() && input[pos] == ' ')
        pos++;
}

bool match(const string& token) {
    Espacios();
    if (input.substr(pos, token.size()) == token) {
        pos += token.size();
        return true;
    }
    return false;
}


Node* expr();
Node* term();
Node* factor();

// <ident>
Node* ident() {
    Espacios();
    int start = pos;

    if (match("suma") || match("total") || match("resta")) {
        return new Node(input.substr(start, pos - start));
    }

    pos = start;
    return nullptr;
}

// <numero>
Node* numero() {
    Espacios();
    int start = pos;

    for (int i = 10; i >= 0; i--) {
        if (string num = to_string(i); input.substr(pos, num.size()) == num) {
            pos += num.size();
            return new Node(num);
        }
    }

    pos = start;
    return nullptr;
}

// <factor>
Node* factor() {
    Espacios();
    int start = pos;

    Node* node = new Node("<factor>");

    if (Node* id = ident()) {
        node->children.push_back(id);
        return node;
    }

    if (Node* num = numero()) {
        node->children.push_back(num);
        return node;
    }

    if (match("(")) {
        node->children.push_back(new Node("("));

        Node* e = expr();
        if (!e) { delete node; return nullptr; }

        node->children.push_back(e);

        if (!match(")")) { delete node; return nullptr; }

        node->children.push_back(new Node(")"));
        return node;
    }

    pos = start;
    delete node;
    return nullptr;
}

// <term>
Node* term() {
    Espacios();
    int start = pos;
    Node* node = new Node("<term>");

    Node* left = factor();
    if (!left) { delete node; return nullptr; }

    node->children.push_back(left);

    int save = pos;

    if (match("*") || match("/")) {
        string op = input.substr(pos - 1, 1);
        node->children.push_back(new Node(op));

        Node* right = factor();
        if (!right) { delete node; return nullptr; }

        node->children.push_back(right);
        return node;
    }

    pos = save;
    return node;
}

// <expr>
Node* expr() {
    Espacios();
    int start = pos;

    Node* node = new Node("<expr>");

    Node* left = term();
    if (!left) { delete node; return nullptr; }

    node->children.push_back(left);

    int save = pos;

    if (match("+") || match("-")) {
        string op = input.substr(pos - 1, 1);
        node->children.push_back(new Node(op));

        Node* right = term();
        if (!right) { delete node; return nullptr; }

        node->children.push_back(right);
        return node;
    }

    pos = save;
    return node;
}


void printTree(Node* node, string prefix = "", bool isLast = true) {
    if (!node) return;

    cout << prefix;

    cout << (isLast ? "└── " : "├── ");
    cout << node->value << endl;

    for (int i = 0; i < node->children.size(); i++) {
        printTree(node->children[i],
                  prefix + (isLast ? "    " : "│   "),
                  i == node->children.size() - 1);
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    cout << "Ingresa una expresion: ";
    getline(cin, input);

    pos = 0;
    Node* root = expr();

    Espacios();

    cout << "\n-Resultado\n";

    if (root && pos == input.size()) {
        cout << "ACEPTADA\n\n";
        cout << "-Parse Tree\n";
        printTree(root);
    } else {
        cout << "RECHAZADA\n";
    }

    return 0;
}