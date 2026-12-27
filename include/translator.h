#pragma once

#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <string>

template <typename T>
class Vector {
public:
    Vector() noexcept;
    Vector(std::initializer_list<T> init);
    Vector(const Vector& other);
    Vector& operator=(const Vector& other);
    ~Vector();

    void push_back(const T& value);
    void pop_back();

    T& operator[](std::size_t index) noexcept;
    const T& operator[](std::size_t index) const noexcept;
    T& at(std::size_t index);
    const T& at(std::size_t index) const;

    T& front();
    const T& front() const;
    T& back();
    const T& back() const;

    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;
    bool empty() const noexcept;
    void clear() noexcept;
    void reserve(std::size_t newCapacity);

    T* begin() noexcept;
    T* end() noexcept;
    const T* begin() const noexcept;
    const T* end() const noexcept;
    const T* cbegin() const noexcept;
    const T* cend() const noexcept;

private:
    T* data_;
    std::size_t size_;
    std::size_t capacity_;
};

template <typename T>
class Stack {
public:
    Stack() = default;

    void push(const T& value);
    void pop();

    T& top();
    const T& top() const;
    T& peek();
    const T& peek() const;

    bool empty() const noexcept;
    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;
    void clear() noexcept;

private:
    Vector<T> data_;
};

template <typename T>
class Queue {
public:
    Queue() noexcept;
    Queue(const Queue& other);
    Queue& operator=(const Queue& other);
    ~Queue();

    void push(const T& value);
    void pop();

    T& front();
    const T& front() const;
    T& back();
    const T& back() const;

    void enqueue(const T& value);
    void dequeue();

    bool empty() const noexcept;
    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;
    void clear() noexcept;

private:
    void grow();

    T* data_;
    std::size_t capacity_;
    std::size_t head_;
    std::size_t size_;
};

struct Token {
    enum class Kind { Number, Operator, LParen, RParen };

    Kind kind = Kind::Number;
    double value = 0.0;
    char op = '\0';

    static Token number(double v);
    static Token oper(char o);
    static Token lparen();
    static Token rparen();
    std::string text() const;
};

class TranslatorError : public std::runtime_error {
public:
    explicit TranslatorError(const std::string& message);
};

class Translator {
public:
    static Vector<Token> tokenize(const std::string& expression);

    static Vector<Token> toRPN(const Vector<Token>& tokens);
    static Vector<Token> toRPN(const std::string& expression);

    static std::string toPostfix(const std::string& expression);

    static double evaluateRPN(const Vector<Token>& rpn);

    static double evaluate(const std::string& expression);

private:
    static int precedence(char op);
};
