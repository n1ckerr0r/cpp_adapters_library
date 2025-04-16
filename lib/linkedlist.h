#include <memory>
#include <iostream>
#include <stdexcept>

#ifndef LINKEDLIST_H
#define LINKEDLIST_H

template<typename T>
struct Node {
    T data;
    std::shared_ptr<Node> next;
    std::weak_ptr<Node> prev;

    explicit Node(T data) : data(std::move(data)), next(nullptr) {}
};

template<typename T>
class linkedlist {
private:
    std::shared_ptr<Node<T>> head;
    std::shared_ptr<Node<T>> tail;
    size_t size = 0;

public:
    using value_type = T;

    class Iterator {
        std::shared_ptr<Node<T>> current;
    public:
        explicit Iterator(std::shared_ptr<Node<T>> node) : current(node) {}

        T& operator*() const {
            if (!current) throw std::runtime_error("Dereferencing end iterator");
            return current->data;
        }

        Iterator& operator++() {
            if (current) current = current->next;
            return *this;
        }

        Iterator operator++(int) {
            Iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        bool operator!=(const Iterator& other) const {
            return current != other.current;
        }

        std::shared_ptr<Node<T>> get_node() const { return current; }
    };

    linkedlist() = default;
    ~linkedlist() = default;

    linkedlist(const linkedlist& other) {
        for (auto it = other.begin(); it != other.end(); ++it) {
            push_back(*it);
        }
    }

    linkedlist& operator=(const linkedlist& other) {
        if (this != &other) {
            clear();
            for (auto it = other.begin(); it != other.end(); ++it) {
                push_back(*it);
            }
        }
        return *this;
    }

    linkedlist(linkedlist&& other) noexcept
        : head(std::move(other.head)), tail(std::move(other.tail)), size(other.size) {
        other.size = 0;
    }

    linkedlist& operator=(linkedlist&& other) noexcept {
        if (this != &other) {
            clear();
            head = std::move(other.head);
            tail = std::move(other.tail);
            size = other.size;
            other.size = 0;
        }
        return *this;
    }

    void clear() {
        head.reset();
        tail.reset();
        size = 0;
    }

    void push_back(T data) {
        auto new_node = std::make_shared<Node<T>>(std::move(data));
        if (!tail) {
            head = tail = new_node;
        } else {
            new_node->prev = tail;
            tail->next = new_node;
            tail = new_node;
        }
        size++;
    }

    Iterator begin() const { return Iterator(head); }
    Iterator end() const { return Iterator(nullptr); }

    void erase(Iterator it) {
        auto node = it.get_node();
        if (!node) return;

        if (node == head) {
            head = node->next;
            if (head) head->prev.reset();
            else tail.reset();
        } else if (node == tail) {
            tail = node->prev.lock();
            if (tail) tail->next.reset();
            else head.reset();
        } else {
            auto prev = node->prev.lock();
            auto next = node->next;
            if (prev) prev->next = next;
            if (next) next->prev = prev;
        }
        size--;
    }

    size_t get_size() const { return size; }

    void print() const {
        for (auto it = begin(); it != end(); ++it) {
            std::cout << *it << " ";
        }
        std::cout << std::endl;
    }
};

#endif
