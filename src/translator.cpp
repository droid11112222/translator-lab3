#include "translator.h"

#include <cctype>
#include <cfloat>
#include <cstdio>

namespace {

std::string numberOfText(std::size_t value) {
    char digits[32];
    std::size_t length = 0;
    do {
        digits[length] = static_cast<char>('0' + value % 10);
        ++length;
        value /= 10;
    } while (value > 0 && length < sizeof(digits));

    std::string result;
    for (std::size_t i = length; i > 0; --i) {
        result += digits[i - 1];
    }
    return result;
}

std::string positionMessage(const std::string& message, std::size_t position) {
    return message + " at position " + numberOfText(position);
}

}


template <typename T>
Vector<T>::Vector() noexcept : data_(nullptr), size_(0), capacity_(0) {}

template <typename T>
Vector<T>::Vector(std::initializer_list<T> init) : data_(nullptr), size_(0), capacity_(0) {
    reserve(init.size());
    for (const T& item : init) {
        push_back(item);
    }
}

template <typename T>
Vector<T>::Vector(const Vector& other) : data_(nullptr), size_(0), capacity_(0) {
    if (other.size_ > 0) {
        data_ = new T[other.size_];
        for (std::size_t i = 0; i < other.size_; ++i) {
            data_[i] = other.data_[i];
        }
        size_ = other.size_;
        capacity_ = other.size_;
    }
}

template <typename T>
Vector<T>& Vector<T>::operator=(const Vector& other) {
    if (this != &other) {
        delete[] data_;
        data_ = nullptr;
        size_ = 0;
        capacity_ = 0;
        if (other.size_ > 0) {
            data_ = new T[other.size_];
            capacity_ = other.size_;
            for (std::size_t i = 0; i < other.size_; ++i) {
                data_[i] = other.data_[i];
            }
            size_ = other.size_;
        }
    }
    return *this;
}

template <typename T>
Vector<T>::~Vector() {
    delete[] data_;
}

template <typename T>
void Vector<T>::push_back(const T& value) {
    if (size_ < capacity_) {
        data_[size_] = value;
        ++size_;
        return;
    }
    std::size_t newCapacity = capacity_ == 0 ? 1 : capacity_ * 2;
    T* buffer = new T[newCapacity];
    for (std::size_t i = 0; i < size_; ++i) {
        buffer[i] = data_[i];
    }
    buffer[size_] = value;
    delete[] data_;
    data_ = buffer;
    capacity_ = newCapacity;
    ++size_;
}

template <typename T>
void Vector<T>::pop_back() {
    if (size_ == 0) {
        throw std::out_of_range("Vector::pop_back: vector is empty");
    }
    --size_;
}

template <typename T>
T& Vector<T>::operator[](std::size_t index) noexcept {
    return data_[index];
}

template <typename T>
const T& Vector<T>::operator[](std::size_t index) const noexcept {
    return data_[index];
}

template <typename T>
T& Vector<T>::at(std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Vector::at: index out of range");
    }
    return data_[index];
}

template <typename T>
const T& Vector<T>::at(std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Vector::at: index out of range");
    }
    return data_[index];
}

template <typename T>
T& Vector<T>::front() {
    if (size_ == 0) {
        throw std::out_of_range("Vector::front: vector is empty");
    }
    return data_[0];
}

template <typename T>
const T& Vector<T>::front() const {
    if (size_ == 0) {
        throw std::out_of_range("Vector::front: vector is empty");
    }
    return data_[0];
}

template <typename T>
T& Vector<T>::back() {
    if (size_ == 0) {
        throw std::out_of_range("Vector::back: vector is empty");
    }
    return data_[size_ - 1];
}

template <typename T>
const T& Vector<T>::back() const {
    if (size_ == 0) {
        throw std::out_of_range("Vector::back: vector is empty");
    }
    return data_[size_ - 1];
}

template <typename T>
std::size_t Vector<T>::size() const noexcept {
    return size_;
}

template <typename T>
std::size_t Vector<T>::capacity() const noexcept {
    return capacity_;
}

template <typename T>
bool Vector<T>::empty() const noexcept {
    return size_ == 0;
}

template <typename T>
void Vector<T>::clear() noexcept {
    size_ = 0;
}

template <typename T>
void Vector<T>::reserve(std::size_t newCapacity) {
    if (newCapacity <= capacity_) {
        return;
    }
    T* buffer = new T[newCapacity];
    for (std::size_t i = 0; i < size_; ++i) {
        buffer[i] = data_[i];
    }
    delete[] data_;
    data_ = buffer;
    capacity_ = newCapacity;
}

template <typename T>
T* Vector<T>::begin() noexcept {
    return data_;
}

template <typename T>
T* Vector<T>::end() noexcept {
    return data_ + size_;
}

template <typename T>
const T* Vector<T>::begin() const noexcept {
    return data_;
}

template <typename T>
const T* Vector<T>::end() const noexcept {
    return data_ + size_;
}

template <typename T>
const T* Vector<T>::cbegin() const noexcept {
    return data_;
}

template <typename T>
const T* Vector<T>::cend() const noexcept {
    return data_ + size_;
}


template <typename T>
void Stack<T>::push(const T& value) {
    data_.push_back(value);
}

template <typename T>
void Stack<T>::pop() {
    if (data_.empty()) {
        throw std::out_of_range("Stack::pop: stack is empty");
    }
    data_.pop_back();
}

template <typename T>
T& Stack<T>::top() {
    if (data_.empty()) {
        throw std::out_of_range("Stack::top: stack is empty");
    }
    return data_.back();
}

template <typename T>
const T& Stack<T>::top() const {
    if (data_.empty()) {
        throw std::out_of_range("Stack::top: stack is empty");
    }
    return data_.back();
}

template <typename T>
T& Stack<T>::peek() {
    return top();
}

template <typename T>
const T& Stack<T>::peek() const {
    return top();
}

template <typename T>
bool Stack<T>::empty() const noexcept {
    return data_.empty();
}

template <typename T>
std::size_t Stack<T>::size() const noexcept {
    return data_.size();
}

template <typename T>
std::size_t Stack<T>::capacity() const noexcept {
    return data_.capacity();
}

template <typename T>
void Stack<T>::clear() noexcept {
    data_.clear();
}


template <typename T>
Queue<T>::Queue() noexcept : data_(nullptr), capacity_(0), head_(0), size_(0) {}

template <typename T>
Queue<T>::Queue(const Queue& other) : data_(nullptr), capacity_(0), head_(0), size_(0) {
    if (other.size_ > 0) {
        data_ = new T[other.size_];
        for (std::size_t i = 0; i < other.size_; ++i) {
            data_[i] = other.data_[(other.head_ + i) % other.capacity_];
        }
        capacity_ = other.size_;
        size_ = other.size_;
        head_ = 0;
    }
}

template <typename T>
Queue<T>& Queue<T>::operator=(const Queue& other) {
    if (this != &other) {
        delete[] data_;
        data_ = nullptr;
        capacity_ = 0;
        head_ = 0;
        size_ = 0;
        if (other.size_ > 0) {
            data_ = new T[other.size_];
            capacity_ = other.size_;
            for (std::size_t i = 0; i < other.size_; ++i) {
                data_[i] = other.data_[(other.head_ + i) % other.capacity_];
            }
            size_ = other.size_;
        }
    }
    return *this;
}

template <typename T>
Queue<T>::~Queue() {
    delete[] data_;
}

template <typename T>
void Queue<T>::push(const T& value) {
    if (size_ == capacity_) {
        grow();
    }
    data_[(head_ + size_) % capacity_] = value;
    ++size_;
}

template <typename T>
void Queue<T>::pop() {
    if (size_ == 0) {
        throw std::out_of_range("Queue::pop: queue is empty");
    }
    head_ = (head_ + 1) % capacity_;
    --size_;
}

template <typename T>
T& Queue<T>::front() {
    if (size_ == 0) {
        throw std::out_of_range("Queue::front: queue is empty");
    }
    return data_[head_];
}

template <typename T>
const T& Queue<T>::front() const {
    if (size_ == 0) {
        throw std::out_of_range("Queue::front: queue is empty");
    }
    return data_[head_];
}

template <typename T>
T& Queue<T>::back() {
    if (size_ == 0) {
        throw std::out_of_range("Queue::back: queue is empty");
    }
    return data_[(head_ + size_ - 1) % capacity_];
}

template <typename T>
const T& Queue<T>::back() const {
    if (size_ == 0) {
        throw std::out_of_range("Queue::back: queue is empty");
    }
    return data_[(head_ + size_ - 1) % capacity_];
}

template <typename T>
void Queue<T>::enqueue(const T& value) {
    push(value);
}

template <typename T>
void Queue<T>::dequeue() {
    pop();
}

template <typename T>
bool Queue<T>::empty() const noexcept {
    return size_ == 0;
}

template <typename T>
std::size_t Queue<T>::size() const noexcept {
    return size_;
}

template <typename T>
std::size_t Queue<T>::capacity() const noexcept {
    return capacity_;
}

template <typename T>
void Queue<T>::clear() noexcept {
    head_ = 0;
    size_ = 0;
}

template <typename T>
void Queue<T>::grow() {
    std::size_t newCapacity = capacity_ == 0 ? 1 : capacity_ * 2;
    T* buffer = new T[newCapacity];
    for (std::size_t i = 0; i < size_; ++i) {
        buffer[i] = data_[(head_ + i) % capacity_];
    }
    delete[] data_;
    data_ = buffer;
    capacity_ = newCapacity;
    head_ = 0;
}


Token Token::number(double v) {
    Token token;
    token.kind = Kind::Number;
    token.value = v;
    return token;
}

Token Token::oper(char o) {
    Token token;
    token.kind = Kind::Operator;
    token.op = o;
    return token;
}

Token Token::lparen() {
    Token token;
    token.kind = Kind::LParen;
    return token;
}

Token Token::rparen() {
    Token token;
    token.kind = Kind::RParen;
    return token;
}

std::string Token::text() const {
    if (kind == Kind::Number) {
        char buffer[64];
        std::snprintf(buffer, sizeof(buffer), "%.15g", value);
        return std::string(buffer);
    }
    if (kind == Kind::Operator) {
        if (op == 'u') {
            return "u-";
        }
        return std::string(1, op);
    }
    if (kind == Kind::LParen) {
        return "(";
    }
    return ")";
}


TranslatorError::TranslatorError(const std::string& message) : std::runtime_error(message) {}


Vector<Token> Translator::tokenize(const std::string& expression) {
    Vector<Token> tokens;
    const std::size_t n = expression.size();
    std::size_t i = 0;
    bool expectOperand = true;

    while (i < n) {
        unsigned char uc = static_cast<unsigned char>(expression[i]);
        if (std::isspace(uc) != 0) {
            ++i;
            continue;
        }
        char c = expression[i];

        if (std::isdigit(uc) != 0 || c == '.') {
            std::size_t start = i;
            bool hasDigits = false;
            bool hasDot = false;
            bool inFraction = false;
            double mantissa = 0.0;
            int fractionDigits = 0;
            while (i < n) {
                char d = expression[i];
                if (std::isdigit(static_cast<unsigned char>(d)) != 0) {
                    hasDigits = true;
                    mantissa = mantissa * 10.0 + static_cast<double>(d - '0');
                    if (inFraction) {
                        ++fractionDigits;
                    }
                    ++i;
                } else if (d == '.' && !hasDot) {
                    hasDot = true;
                    inFraction = true;
                    ++i;
                } else {
                    break;
                }
            }
            if (!hasDigits) {
                throw TranslatorError(positionMessage("invalid number", start));
            }
            double scale = 1.0;
            for (int k = 0; k < fractionDigits; ++k) {
                scale *= 10.0;
            }
            double value = mantissa / scale;
            if (!(value <= DBL_MAX)) {
                throw TranslatorError(positionMessage("number out of range", start));
            }
            tokens.push_back(Token::number(value));
            expectOperand = false;
        } else if (c == '+' || c == '-' || c == '*' || c == '/') {
            if (expectOperand) {
                if (c == '-') {
                    tokens.push_back(Token::oper('u'));
                } else if (c == '+') {
                } else {
                    throw TranslatorError(std::string("unexpected operator '") + c + "'" +
                                          positionMessage("", i));
                }
            } else {
                tokens.push_back(Token::oper(c));
                expectOperand = true;
            }
            ++i;
        } else if (c == '(') {
            if (!expectOperand) {
                throw TranslatorError(positionMessage("missing operator before '('", i));
            }
            tokens.push_back(Token::lparen());
            expectOperand = true;
            ++i;
        } else if (c == ')') {
            if (expectOperand) {
                throw TranslatorError(positionMessage("unexpected ')'", i));
            }
            tokens.push_back(Token::rparen());
            expectOperand = false;
            ++i;
        } else {
            throw TranslatorError(std::string("invalid character '") + c + "'" +
                                  positionMessage("", i));
        }
    }

    if (tokens.empty()) {
        throw TranslatorError("empty expression");
    }
    if (expectOperand) {
        throw TranslatorError("unexpected end of expression");
    }
    return tokens;
}

Vector<Token> Translator::toRPN(const Vector<Token>& tokens) {
    if (tokens.empty()) {
        throw TranslatorError("empty expression");
    }
    Queue<Token> output;
    Stack<Token> operators;
    bool expectOperand = true;

    for (std::size_t i = 0; i < tokens.size(); ++i) {
        const Token& token = tokens[i];
        switch (token.kind) {
            case Token::Kind::Number:
                if (!expectOperand) {
                    throw TranslatorError("missing operator between operands");
                }
                output.push(token);
                expectOperand = false;
                break;
            case Token::Kind::LParen:
                if (!expectOperand) {
                    throw TranslatorError("missing operator before '('");
                }
                operators.push(token);
                expectOperand = true;
                break;
            case Token::Kind::RParen:
                if (expectOperand) {
                    throw TranslatorError("empty parentheses or unexpected ')'");
                }
                while (!operators.empty() && operators.top().kind != Token::Kind::LParen) {
                    output.push(operators.top());
                    operators.pop();
                }
                if (operators.empty()) {
                    throw TranslatorError("unbalanced parentheses: missing '('");
                }
                operators.pop();
                expectOperand = false;
                break;
            case Token::Kind::Operator:
                if (token.op == 'u') {
                    if (!expectOperand) {
                        throw TranslatorError("unexpected unary operator");
                    }
                    operators.push(token);
                    expectOperand = true;
                } else {
                    if (expectOperand) {
                        throw TranslatorError("unexpected operator");
                    }
                    while (!operators.empty() &&
                           operators.top().kind == Token::Kind::Operator &&
                           precedence(operators.top().op) >= precedence(token.op)) {
                        output.push(operators.top());
                        operators.pop();
                    }
                    operators.push(token);
                    expectOperand = true;
                }
                break;
        }
    }

    if (expectOperand) {
        throw TranslatorError("incomplete expression");
    }
    while (!operators.empty()) {
        if (operators.top().kind == Token::Kind::LParen) {
            throw TranslatorError("unbalanced parentheses: missing ')'");
        }
        output.push(operators.top());
        operators.pop();
    }
    if (output.empty()) {
        throw TranslatorError("empty expression");
    }

    Vector<Token> result;
    result.reserve(output.size());
    while (!output.empty()) {
        result.push_back(output.front());
        output.pop();
    }
    return result;
}

Vector<Token> Translator::toRPN(const std::string& expression) {
    return toRPN(tokenize(expression));
}

std::string Translator::toPostfix(const std::string& expression) {
    Vector<Token> rpn = toRPN(expression);
    std::string result;
    for (std::size_t i = 0; i < rpn.size(); ++i) {
        if (i > 0) {
            result += ' ';
        }
        result += rpn[i].text();
    }
    return result;
}

double Translator::evaluateRPN(const Vector<Token>& rpn) {
    if (rpn.empty()) {
        throw TranslatorError("empty expression");
    }
    Stack<double> stack;
    for (std::size_t i = 0; i < rpn.size(); ++i) {
        const Token& token = rpn[i];
        if (token.kind == Token::Kind::Number) {
            stack.push(token.value);
        } else if (token.kind == Token::Kind::Operator) {
            if (token.op == 'u') {
                if (stack.empty()) {
                    throw TranslatorError("invalid expression");
                }
                double a = stack.top();
                stack.pop();
                stack.push(-a);
            } else {
                if (stack.size() < 2) {
                    throw TranslatorError("invalid expression");
                }
                double b = stack.top();
                stack.pop();
                double a = stack.top();
                stack.pop();
                double result = 0.0;
                switch (token.op) {
                    case '+':
                        result = a + b;
                        break;
                    case '-':
                        result = a - b;
                        break;
                    case '*':
                        result = a * b;
                        break;
                    case '/':
                        if (b == 0.0) {
                            throw TranslatorError("division by zero");
                        }
                        result = a / b;
                        break;
                    default:
                        throw TranslatorError("unknown operator");
                }
                stack.push(result);
            }
        } else {
            throw TranslatorError("invalid expression");
        }
    }
    if (stack.size() != 1) {
        throw TranslatorError("invalid expression");
    }
    return stack.top();
}

double Translator::evaluate(const std::string& expression) {
    return evaluateRPN(toRPN(expression));
}

int Translator::precedence(char op) {
    switch (op) {
        case 'u':
            return 3;
        case '*':
        case '/':
            return 2;
        case '+':
        case '-':
            return 1;
        default:
            return 0;
    }
}


template class Vector<int>;
template class Vector<double>;
template class Vector<std::string>;
template class Vector<Token>;

template class Stack<int>;
template class Stack<double>;
template class Stack<std::string>;
template class Stack<Token>;

template class Queue<int>;
template class Queue<double>;
template class Queue<std::string>;
template class Queue<Token>;
