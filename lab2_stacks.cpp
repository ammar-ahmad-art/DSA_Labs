#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

// Array-based Stack
template <class T>
class ArrayStack {
private:
    T* arr;
    int capacity;
    int topIndex;

    void resize() {
        capacity = capacity * 2;
        T* newArr = new T[capacity];

        for (int i = 0; i <= topIndex; i++)
            newArr[i] = arr[i];

        delete[] arr;
        arr = newArr;
    }

public:
    ArrayStack() {
        capacity = 5;
        topIndex = -1;
        arr = new T[capacity];
    }

    ~ArrayStack() {
        delete[] arr;
    }

    void push(T value) {
        if (topIndex == capacity - 1)
            resize();

        arr[++topIndex] = value;
    }

    void pop() {
        if (isEmpty()) {
            cout << "Stack is empty.\n";
            return;
        }

        topIndex--;
    }

    T top() {
        return arr[topIndex];
    }

    bool isEmpty() {
        return topIndex == -1;
    }

    int size() {
        return topIndex + 1;
    }
};

// Linked-list-based Stack
template <class T>
class LinkedStack {
private:
    struct Node {
        T data;
        Node* next;

        Node(T value) {
            data = value;
            next = NULL;
        }
    };

    Node* head;
    int count;

public:
    LinkedStack() {
        head = NULL;
        count = 0;
    }

    ~LinkedStack() {
        while (!isEmpty())
            pop();
    }

    void push(T value) {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
        count++;
    }

    void pop() {
        if (isEmpty()) {
            cout << "Stack is empty.\n";
            return;
        }

        Node* temp = head;
        head = head->next;
        delete temp;
        count--;
    }

    T top() {
        return head->data;
    }

    bool isEmpty() {
        return head == NULL;
    }

    int size() {
        return count;
    }
};

// Check whether brackets are balanced
bool isBalanced(string expression) {
    ArrayStack<char> st;

    for (int i = 0; i < expression.length(); i++) {
        char c = expression[i];

        if (c == '(' || c == '{' || c == '[') {
            st.push(c);
        }
        else if (c == ')' || c == '}' || c == ']') {
            if (st.isEmpty())
                return false;

            char opening = st.top();
            st.pop();

            if ((c == ')' && opening != '(') ||
                (c == '}' && opening != '{') ||
                (c == ']' && opening != '['))
                return false;
        }
    }

    return st.isEmpty();
}

// Return operator precedence
int precedence(char op) {
    if (op == '+' || op == '-')
        return 1;

    if (op == '*' || op == '/')
        return 2;

    return 0;
}

// Convert infix expression into postfix expression
string infixToPostfix(string infix) {
    ArrayStack<char> operators;
    string postfix = "";

    for (int i = 0; i < infix.length(); i++) {
        char c = infix[i];

        if (c == ' ')
            continue;

        if (isdigit(c)) {
            while (i < infix.length() && isdigit(infix[i])) {
                postfix += infix[i];
                i++;
            }

            postfix += ' ';
            i--;
        }
        else if (c == '(') {
            operators.push(c);
        }
        else if (c == ')') {
            while (!operators.isEmpty() && operators.top() != '(') {
                postfix += operators.top();
                postfix += ' ';
                operators.pop();
            }

            if (!operators.isEmpty())
                operators.pop();
        }
        else {
            while (!operators.isEmpty() &&
                   precedence(operators.top()) >= precedence(c)) {
                postfix += operators.top();
                postfix += ' ';
                operators.pop();
            }

            operators.push(c);
        }
    }

    while (!operators.isEmpty()) {
        postfix += operators.top();
        postfix += ' ';
        operators.pop();
    }

    return postfix;
}

// Evaluate postfix expression
int evaluatePostfix(string postfix) {
    ArrayStack<int> values;

    for (int i = 0; i < postfix.length(); i++) {
        char c = postfix[i];

        if (c == ' ')
            continue;

        if (isdigit(c)) {
            int number = 0;

            while (i < postfix.length() && isdigit(postfix[i])) {
                number = number * 10 + (postfix[i] - '0');
                i++;
            }

            values.push(number);
            i--;
        }
        else {
            int second = values.top();
            values.pop();

            int first = values.top();
            values.pop();

            int answer = 0;

            if (c == '+')
                answer = first + second;
            else if (c == '-')
                answer = first - second;
            else if (c == '*')
                answer = first * second;
            else if (c == '/') {
                if (second == 0) {
                    cout << "Error: Division by zero.\n";
                    return 0;
                }
                answer = first / second;
            }

            values.push(answer);
        }
    }

    return values.top();
}

// Demonstrate and compare both stack implementations
void compareStacks() {
    cout << "\n--- Array Stack ---\n";

    ArrayStack<int> arrayStack;
    arrayStack.push(10);
    arrayStack.push(20);
    arrayStack.push(30);

    cout << "Top element: " << arrayStack.top() << endl;
    cout << "Number of elements: " << arrayStack.size() << endl;

    arrayStack.pop();
    cout << "Top after pop: " << arrayStack.top() << endl;

    cout << "\n--- Linked Stack ---\n";

    LinkedStack<int> linkedStack;
    linkedStack.push(10);
    linkedStack.push(20);
    linkedStack.push(30);

    cout << "Top element: " << linkedStack.top() << endl;
    cout << "Number of elements: " << linkedStack.size() << endl;

    linkedStack.pop();
    cout << "Top after pop: " << linkedStack.top() << endl;

    cout << "\nBoth stacks follow LIFO (Last In, First Out).\n";
    cout << "Array Stack uses a resizable array.\n";
    cout << "Linked Stack uses nodes connected through pointers.\n";
}

// Simple text editor with undo feature
void textEditor() {
    LinkedStack<string> undoStack;
    string text = "";
    int choice;

    do {
        cout << "\n--- Simple Text Editor ---\n";
        cout << "1. Add text\n";
        cout << "2. Undo\n";
        cout << "3. Show text\n";
        cout << "0. Return to main menu\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            string newText;

            cout << "Enter text to add: ";
            getline(cin, newText);

            undoStack.push(text);
            text += newText;
        }
        else if (choice == 2) {
            if (undoStack.isEmpty()) {
                cout << "Nothing to undo.\n";
            }
            else {
                text = undoStack.top();
                undoStack.pop();
                cout << "Last change undone.\n";
            }
        }
        else if (choice == 3) {
            cout << "Current text: " << text << endl;
        }

    } while (choice != 0);
}

int main() {
    int choice;

    do {
        cout << "\n========== LAB 2: STACKS ==========\n";
        cout << "1. Implement and compare Array Stack and Linked Stack\n";
        cout << "2. Convert and evaluate five infix expressions\n";
        cout << "3. Check balanced brackets\n";
        cout << "4. Simple text editor with undo\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            compareStacks();
        }
        else if (choice == 2) {
            for (int i = 1; i <= 5; i++) {
                string expression;

                cout << "\nEnter infix expression " << i << ": ";
                getline(cin, expression);

                if (!isBalanced(expression)) {
                    cout << "Invalid expression: brackets are not balanced.\n";
                }
                else {
                    string postfix = infixToPostfix(expression);

                    cout << "Postfix: " << postfix << endl;
                    cout << "Result: " << evaluatePostfix(postfix) << endl;
                }
            }
        }
        else if (choice == 3) {
            string expression;

            cout << "Enter expression: ";
            getline(cin, expression);

            if (isBalanced(expression))
                cout << "Brackets are balanced.\n";
            else
                cout << "Brackets are not balanced.\n";
        }
        else if (choice == 4) {
            textEditor();
        }

    } while (choice != 0);

    cout << "Program ended.\n";
    return 0;
}
