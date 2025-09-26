#include <iostream>
#include <string>
using namespace std;

template <typename T>
class Stack {
private:
    T *arr;
    int top;
    int capacity;

public:
    Stack() {
        arr = nullptr;
        top = 0;
        capacity = 0;
    }

    Stack(int c) {
        if (c <= 0) {
            cout << "Invalid size";
            exit(0);
        }
        capacity = c;
        top = 0;
        arr = new T[capacity];
    }

    Stack(const Stack &ref) {
        capacity = ref.capacity;
        top = ref.top;
        arr = new T[capacity];
        for (int i = 0; i < capacity; i++) {
            arr[i] = ref.arr[i];
        }
    }

    bool isFull() {
        return (top == capacity);
    }

    bool isEmpty() {
        return (top == 0);
    }

    void push(T a) {
        if (isFull()) {
            cout << "Stack is full" << endl;
            exit(0);
        }
        arr[top++] = a;
    }

    T pop() {
        if (isEmpty()) {
            cout << "Stack is empty" << endl;
            exit(0);
        }
        return arr[--top];
    }

    Stack& operator=(const Stack &ref) {
        if (this == &ref) return *this;

        delete[] arr;
        capacity = ref.capacity;
        top = ref.top;
        arr = new T[capacity];
        for (int i = 0; i < capacity; i++) {
            arr[i] = ref.arr[i];
        }
        return *this;
    }

    int getTop() { return top; }

    T getStackTop() {
        if (isEmpty()) {
            cout << "Stack is empty!" << endl;
            exit(0);
        }
        return arr[top - 1];
    }

    ~Stack() {
        delete[] arr;
    }
};

// ================== Utility Functions ==================

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0;
}

bool isMatching(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '{' && close == '}') ||
           (open == '[' && close == ']');
}

bool isAlphaNum(char c) {
    return (c >= '0' && c <= '9') ||
           (c >= 'A' && c <= 'Z') ||
           (c >= 'a' && c <= 'z');
}

string manualReverse(string s) {
    string rev = "";
    for (int i = s.size() - 1; i >= 0; i--) {
        rev += s[i];
    }
    return rev;
}

// ================== Tasks ==================

// 1. Homogeneous Brackets
bool homogeneousValid(string expr) {
    Stack<char> st(expr.size());
    for (int i = 0; i < expr.size(); i++) {
        char c = expr[i];
        if (c == '(') st.push(c);
        else if (c == ')') {
            if (st.isEmpty() || st.pop() != '(') return false;
        }
    }
    return st.isEmpty();
}

// 2. Heterogeneous Brackets
bool heterogeneousValid(string expr) {
    Stack<char> st(expr.size());
    for (int i = 0; i < expr.size(); i++) {
        char c = expr[i];
        if (c == '(' || c == '{' || c == '[') st.push(c);
        else if (c == ')' || c == '}' || c == ']') {
            if (st.isEmpty() || !isMatching(st.pop(), c)) return false;
        }
    }
    return st.isEmpty();
}

// 3. Infix → Postfix
string infixToPostfix(string infix) {
    Stack<char> st(infix.size());
    string postfix = "";
    for (int i = 0; i < infix.size(); i++) {
        char c = infix[i];
        if (isAlphaNum(c)) postfix += c;
        else if (c == '(') st.push(c);
        else if (c == ')') {
            while (!st.isEmpty() && st.getStackTop() != '(') {
                postfix += st.pop();
            }
            if (!st.isEmpty()) st.pop();
        } else {
            while (!st.isEmpty() && precedence(st.getStackTop()) >= precedence(c)) {
                postfix += st.pop();
            }
            st.push(c);
        }
    }
    while (!st.isEmpty()) postfix += st.pop();
    return postfix;
}

// 4. Postfix Evaluation
int evalPostfix(string postfix) {
    Stack<int> st(postfix.size());
    for (int i = 0; i < postfix.size(); i++) {
        char c = postfix[i];
        if (c >= '0' && c <= '9') st.push(c - '0');
        else {
            int b = st.pop();
            int a = st.pop();
            switch (c) {
                case '+': st.push(a + b); break;
                case '-': st.push(a - b); break;
                case '*': st.push(a * b); break;
                case '/': st.push(a / b); break;
            }
        }
    }
    return st.pop();
}

// 5. Infix → Prefix
string infixToPrefix(string infix) {
    infix = manualReverse(infix);
    for (int i = 0; i < infix.size(); i++) {
        if (infix[i] == '(') infix[i] = ')';
        else if (infix[i] == ')') infix[i] = '(';
    }
    string postfix = infixToPostfix(infix);
    return manualReverse(postfix);
}

// 6. Prefix Evaluation
int evalPrefix(string prefix) {
    Stack<int> st(prefix.size());
    for (int i = prefix.size() - 1; i >= 0; i--) {
        char c = prefix[i];
        if (c >= '0' && c <= '9') st.push(c - '0');
        else {
            int a = st.pop();
            int b = st.pop();
            switch (c) {
                case '+': st.push(a + b); break;
                case '-': st.push(a - b); break;
                case '*': st.push(a * b); break;
                case '/': st.push(a / b); break;
            }
        }
    }
    return st.pop();
}

// ================== MAIN ==================
int main() {
    int choice;
    string expr;
    cout << "Stack Expression Operations\n";
    cout << "1. Homogeneous Brackets Check\n";
    cout << "2. Heterogeneous Brackets Check\n";
    cout << "3. Infix to Postfix\n";
    cout << "4. Evaluate Postfix\n";
    cout << "5. Infix to Prefix\n";
    cout << "6. Evaluate Prefix\n";
    cout << "Enter choice: ";
    cin >> choice;
    cout << "Enter expression: ";
    cin >> expr;

    switch (choice) {
        case 1: cout << (homogeneousValid(expr) ? "Valid" : "Invalid") << endl; break;
        case 2: cout << (heterogeneousValid(expr) ? "Valid" : "Invalid") << endl; break;
        case 3: cout << "Postfix: " << infixToPostfix(expr) << endl; break;
        case 4: cout << "Result: " << evalPostfix(expr) << endl; break;
        case 5: cout << "Prefix: " << infixToPrefix(expr) << endl; break;
        case 6: cout << "Result: " << evalPrefix(expr) << endl; break;
        default: cout << "Invalid Choice" << endl;
    }
    return 0;
}
