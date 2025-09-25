//
// Created by aldin on 18/03/2025.
//

#ifndef XORLINKEDLIST_TPP
#define XORLINKEDLIST_TPP

#include <cstdint>
#include <iterator>
#include <list>

/**
 * These methods are already implemented for you.
 */
template<typename Data>
Node<Data>* ptr_xor(Node<Data> *p, Node<Data> *q) {
    return reinterpret_cast<Node<Data>*>(reinterpret_cast<uintptr_t>(p) ^ reinterpret_cast<uintptr_t>(q));
}

template<typename Data>
Node<Data> *XorLinkedList<Data>::get_head() const {
    return head;
}

/**
 * Your implementations below this comment.
 */

template<typename Data>
XorLinkedList<Data>::~XorLinkedList() {
    // Clean all elements from the beginning
    while (size > 0) {
        remove_from_front();
    }
}

template<typename Data>
XorLinkedList<Data>::XorLinkedList(const XorLinkedList<Data> &src) {
    Node<Data>* node = src.head;
    Node<Data>* trail = nullptr;
    Node<Data>* bridge;

    while (node != nullptr) {
        add_to_back(node->data);
        bridge = ptr_xor(trail, node->both);
        trail = node;
        node = bridge;
    }
}

template<typename Data>
XorLinkedList<Data> &XorLinkedList<Data>::operator=(const XorLinkedList<Data> &src) {
    if (this == &src) {
        return *this;
    }

    while (size > 0) {
        remove_from_front();
    }

    Node<Data>* scanner = src.head;
    Node<Data>* trail = nullptr;
    Node<Data>* bridge;

    while (scanner != nullptr) {
        add_to_back(scanner->data);
        bridge = ptr_xor(trail, scanner->both);
        trail = scanner;
        scanner = bridge;
    }

    return *this;
}

template<typename Data>
XorLinkedList<Data>::XorLinkedList(XorLinkedList<Data> &&src) noexcept {
    head = src.head;
    size = src.size;

    src.head = nullptr;
    src.size = 0;
}

template<typename Data>
XorLinkedList<Data> &XorLinkedList<Data>::operator=(XorLinkedList<Data> &&src) noexcept {
    if (this == &src) {
        return *this;
    }

    while (size > 0) {
        remove_from_front();
    }

    head = src.head;
    size = src.size;

    src.head = nullptr;
    src.size = 0;

    return *this;
}

template<typename Data>
XorLinkedList<Data>::XorLinkedList(std::initializer_list<Data> list) {
    for (const auto& element : list) {
        add_to_back(element);
    }
}

template<typename Data>
void XorLinkedList<Data>::add_to_front(const Data &input) {
    auto* fresh = new Node<Data>{
        input, ptr_xor<Data>(nullptr, head)
    };

    if (head) {
        Node<Data>* nextNode = ptr_xor<Data>(nullptr, head->both);
        head->both = ptr_xor(fresh, nextNode);
    }

    head = fresh;
    ++size;
}

template<typename Data>
void XorLinkedList<Data>::add_to_back(const Data &input) {
    if (!head) {
        add_to_front(input);
        return;
    }

    Node<Data>* last = nullptr;
    Node<Data>* node = head;
    Node<Data>* jump;

    while ((jump = ptr_xor(last, node->both))) {
        last = node;
        node = jump;
    }

    auto* fresh = new Node<Data>{
        input, ptr_xor<Data>(node, nullptr)
    };
    node->both = ptr_xor(last, fresh);
    ++size;
}

template<typename Data>
void XorLinkedList<Data>::remove_from_front() {
    if (!head) {
        throw std::out_of_range("Cannot remove from an empty list");
    }

    Node<Data>* newHead = ptr_xor<Data>(nullptr, head->both);

    if (newHead) {
        newHead->both = ptr_xor(head, ptr_xor<Data>(nullptr, newHead->both));
    }

    delete head;
    head = newHead;
    --size;
}

template<typename Data>
void XorLinkedList<Data>::remove_from_back() {
    if (!head) {
        throw std::out_of_range("Cannot remove from an empty list");
    }

    if (!ptr_xor<Data>(nullptr, head->both)) {
        delete head;
        head = nullptr;
        size = 0;
        return;
    }

    Node<Data>* previous = nullptr;
    Node<Data>* node = head;
    Node<Data>* jump;

    while ((jump = ptr_xor(previous, node->both))) {
        previous = node;
        node = jump;
    }

    previous->both = ptr_xor<Data>(ptr_xor(previous->both, node), nullptr);
    delete node;
    --size;
}

template<typename Data>
Data &XorLinkedList<Data>::get(int index) {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Requested index is outside list range");
    }

    Node<Data>* previous = nullptr;
    Node<Data>* current = head;

    for (int counter = 0; counter < index; ++counter) {
        Node<Data>* jump = ptr_xor(previous, current->both);
        previous = current;
        current = jump;
    }

    return current->data;
}

template<typename Data>
int XorLinkedList<Data>::count() const {
    return size;
}

template<typename Data>
void XorLinkedList<Data>::reverse() {
    if (!head || !ptr_xor<Data>(nullptr, head->both)) {
        return;
    }

    Node<Data>* previous = nullptr;
    Node<Data>* current = head;
    Node<Data>* forward;

    while (current) {
        forward = ptr_xor(previous, current->both);
        std::swap(previous, current);
        current = forward;
    }

    head = previous;
}

template <typename Data>
class XorLinkedList<Data>::Iterator : public std::iterator<std::forward_iterator_tag, Data> {
private:
    Node<Data>* back;
    Node<Data>* focus;
public:
    explicit Iterator(Node<Data>* focus, Node<Data>* back = nullptr) : back(back), focus(focus) {}

    Data& operator*() {
        return focus->data;
    }
    Iterator& operator++() {
        Node<Data>* nextNode = ptr_xor(back, focus->both);
        back = focus;
        focus = nextNode;
        return *this;
    }

    Iterator operator++(int) {
        Iterator snap = *this;
        ++(*this);
        return snap;
    }

    bool operator==(const Iterator& other) const {
        return focus == other.focus;
    }

    bool operator!=(const Iterator& other) const {
        return !(*this == other);
    }
};

template<typename Data>
typename XorLinkedList<Data>::Iterator XorLinkedList<Data>::begin() {
    return Iterator(head, nullptr);
}

template<typename Data>
typename XorLinkedList<Data>::Iterator XorLinkedList<Data>::end() {
    return Iterator(nullptr, nullptr);
}

template<typename Data>
const Data& XorLinkedList<Data>::operator[](int index) const {
    return const_cast<XorLinkedList*>(this)->get(index);
}

template<typename Data>
Data& XorLinkedList<Data>::operator[](const int index) {
    return get(index);
}

#endif //XORLINKEDLIST_TPP
