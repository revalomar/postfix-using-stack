#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
using namespace std;
const int MAX = 100;
class StringStack {
public:
    string data[MAX];
    int top = -1;

    bool isEmpty() { return top == -1; }
    void push(string v) {
        if (top < MAX - 1)
            data[++top] = v;
    }
    void pop() { if (!isEmpty()) top--; }
    string peek() {
        if (!isEmpty()) return data[top];
        return "";
    }
};
class IntStack {
public:
    int data[MAX];
    int top = -1;

    bool isEmpty() { return top == -1; }
    void push(int v) {
        if (top < MAX - 1)
            data[++top] = v;
    }
    void pop() { if(!isEmpty())top--; }
    int peek() {
        if (!isEmpty()) return data[top];
        return 0;
    }
};
bool isOperator(char c) { return c == '+' || c == '-' || c == '*' || c == '/'; }
int precedence(char c) { return (c == '*' || c == '/') ? 2 : 1; }
int tokenize(string expr, string tokens[]) {
    int i = 0, n = 0;
    while (i < expr.size()) {
        if (isspace(expr[i])) {
            i++;
            continue;
        }
        if (isdigit(expr[i])) {
            string num = "";
            while (i < expr.size() && isdigit(expr[i])) num += expr[i++];
            tokens[n++] = num;
        }
        else {
            tokens[n++] = string(1, expr[i++]);
        }
    }
    return n;
}
int toPostfix(string in[], int n, string out[]) {
    StringStack st;
    int count = 0;
    for (int i = 0; i < n; i++) {
        string t = in[i];
        if (isdigit(t[0])) {
            out[count++] = t;
        }
        else if (t == "(") {
            st.push(t);
        }
        else if (t == ")") {
            while (!st.isEmpty() && st.peek() != "(") {
                out[count++] = st.peek();
                st.pop();                     
            }
            if (!st.isEmpty()) st.pop();      
        }
        else if (isOperator(t[0])) {
            while (!st.isEmpty() && isOperator(st.peek()[0]) && precedence(st.peek()[0]) >= precedence(t[0]))
            {
                out[count++] = st.peek();
                st.pop();
            }
            st.push(t);
        }
    }
    while (!st.isEmpty()) {
        out[count++] = st.peek();
        st.pop();
    }
    return count;
}
int evaluate(string p[], int n) {
    IntStack st;
    for (int i = 0; i < n; i++) {
        if (isdigit(p[i][0])) {
            st.push(stoi(p[i]));
        }
        else {
            if (st.isEmpty()) return 0;
            int b = st.peek(); st.pop();
            if (st.isEmpty()) return 0;
            int a = st.peek(); st.pop();
            if (p[i] == "+") st.push(a + b);
            else if (p[i] == "-") st.push(a - b);
            else if (p[i] == "*") st.push(a * b);
            else if (p[i] == "/") {
                if (b == 0) {
                    cout << "Error: Division by zero\n";
                    return 0;
                }
                st.push(a / b);
            }
        }
    }
    return st.peek();
}
int main() {
    ifstream file("C:\\Users\\EBDA3\\Desktop\\expression.txt");
    if (!file) {
        cout << "can not open file!\n";
        return 0;
    }
    string line;
    getline(file, line);
    file.close();
    string tokens[MAX], postfix[MAX];
    int n = tokenize(line, tokens);
    int m = toPostfix(tokens, n, postfix);

    cout << "Postfix: ";
    for (int i = 0; i < m; i++) cout << postfix[i] << " ";
    cout << "\nResult: " << evaluate(postfix, m) << endl;
}