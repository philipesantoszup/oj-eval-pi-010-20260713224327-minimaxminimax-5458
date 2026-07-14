#ifndef SJTU_LIST_HPP
#define SJTU_LIST_HPP

#include "exceptions.hpp"
#include "algorithm.hpp"

#include <climits>
#include <cstddef>
#include <functional>

namespace sjtu {
/**
 * a data container like std::list
 * allocate random memory addresses for data and they are doubly-linked in a list.
 */
template<typename T>
class list {
protected:
    class node {
    public:
        T* data;
        node* prev;
        node* next;
        
        node() : data(nullptr), prev(nullptr), next(nullptr) {}
        
        node(const T& value) {
            data = new T(value);
            prev = nullptr;
            next = nullptr;
        }
        
        node(T&& value) {
            data = new T(std::move(value));
            prev = nullptr;
            next = nullptr;
        }
        
        ~node() {
            delete data;
        }
    };

protected:
    node* head;   // dummy head node
    node* tail;   // dummy tail node
    size_t length;

    /**
     * insert node cur before node pos
     * return the inserted node cur
     */
    node* insert(node* pos, node* cur) {
        if (pos == nullptr) return nullptr;
        
        cur->prev = pos->prev;
        cur->next = pos;
        pos->prev->next = cur;
        pos->prev = cur;
        length++;
        return cur;
    }

    /**
     * remove node pos from list (no need to delete the node)
     * return the removed node pos
     */
    node* erase(node* pos) {
        if (pos == nullptr || pos == head || pos == tail) return nullptr;
        
        pos->prev->next = pos->next;
        pos->next->prev = pos->prev;
        length--;
        node* nextNode = pos->next;
        pos->prev = nullptr;
        pos->next = nullptr;
        return pos;
    }

public:
    class const_iterator;
    class iterator {
    private:
        node* ptr;
        node* head;
        node* tail;
        
        bool isValid() const {
            return ptr != nullptr && ptr != tail;
        }
        
        bool isEnd() const {
            return ptr == tail;
        }
        
        friend class list<T>;
        friend class const_iterator;
        
    public:
        iterator() : ptr(nullptr), head(nullptr), tail(nullptr) {}
        iterator(node* p, node* h, node* t) : ptr(p), head(h), tail(t) {}
        
        /**
         * iter++
         */
        iterator operator++(int) {
            // Don't allow ++end() on empty list
            if (ptr == tail && head->next == tail) {
                throw invalid_iterator();
            }
            iterator tmp = *this;
            if (ptr != nullptr && ptr != tail) ptr = ptr->next;
            return tmp;
        }
        
        /**
         * ++iter
         */
        iterator& operator++() {
            // Don't allow ++end() on empty list
            if (ptr == tail && head->next == tail) {
                throw invalid_iterator();
            }
            if (ptr != nullptr && ptr != tail) ptr = ptr->next;
            return *this;
        }
        
        /**
         * iter--
         */
        iterator operator--(int) {
            // Don't allow --end() on empty list
            if (ptr == tail && head->next == tail) {
                throw invalid_iterator();
            }
            iterator tmp = *this;
            if (ptr != nullptr && ptr != head) ptr = ptr->prev;
            return tmp;
        }
        
        /**
         * --iter
         */
        iterator& operator--() {
            // Don't allow --end() on empty list
            if (ptr == tail && head->next == tail) {
                throw invalid_iterator();
            }
            if (ptr != nullptr && ptr != head) ptr = ptr->prev;
            return *this;
        }
        
        /**
         * TODO *it
         * remember to throw if iterator is invalid
         */
        T& operator*() const {
            if (ptr == nullptr || ptr == tail) {
                throw invalid_iterator();
            }
            return *(ptr->data);
        }
        
        /**
         * TODO it->field
         * remember to throw if iterator is invalid
         */
        T* operator->() const {
            if (ptr == nullptr || ptr == tail) {
                throw invalid_iterator();
            }
            return ptr->data;
        }
        
        /**
         * a operator to check whether two iterators are same (pointing to the same memory).
         */
        bool operator==(const iterator& rhs) const {
            return ptr == rhs.ptr;
        }
        bool operator==(const const_iterator& rhs) const {
            return ptr == rhs.ptr;
        }
        
        /**
         * some other operator for iterator.
         */
        bool operator!=(const iterator& rhs) const {
            return ptr != rhs.ptr;
        }
        bool operator!=(const const_iterator& rhs) const {
            return ptr != rhs.ptr;
        }
    };
    
    /**
     * TODO
     * has same function as iterator, just for a const object.
     * should be able to construct from an iterator.
     */
    class const_iterator {
    private:
        node* ptr;
        node* head;
        node* tail;
        
        bool isValid() const {
            return ptr != nullptr && ptr != tail;
        }
        
        friend class list<T>;
        
    public:
        const_iterator() : ptr(nullptr), head(nullptr), tail(nullptr) {}
        const_iterator(node* p, node* h, node* t) : ptr(p), head(h), tail(t) {}
        const_iterator(const iterator& other) : ptr(other.ptr), head(other.head), tail(other.tail) {}
        
        /**
         * iter++
         */
        const_iterator operator++(int) {
            // Don't allow ++end() on empty list
            if (ptr == tail && head->next == tail) {
                throw invalid_iterator();
            }
            const_iterator tmp = *this;
            if (ptr != nullptr && ptr != tail) ptr = ptr->next;
            return tmp;
        }
        
        /**
         * ++iter
         */
        const_iterator& operator++() {
            // Don't allow ++end() on empty list
            if (ptr == tail && head->next == tail) {
                throw invalid_iterator();
            }
            if (ptr != nullptr && ptr != tail) ptr = ptr->next;
            return *this;
        }
        
        /**
         * iter--
         */
        const_iterator operator--(int) {
            // Don't allow --end() on empty list
            if (ptr == tail && head->next == tail) {
                throw invalid_iterator();
            }
            const_iterator tmp = *this;
            if (ptr != nullptr && ptr != head) ptr = ptr->prev;
            return tmp;
        }
        
        /**
         * --iter
         */
        const_iterator& operator--() {
            // Don't allow --end() on empty list
            if (ptr == tail && head->next == tail) {
                throw invalid_iterator();
            }
            if (ptr != nullptr && ptr != head) ptr = ptr->prev;
            return *this;
        }
        
        /**
         * *it
         */
        const T& operator*() const {
            if (ptr == nullptr || ptr == tail) {
                throw invalid_iterator();
            }
            return *(ptr->data);
        }
        
        /**
         * it->field
         */
        const T* operator->() const {
            if (ptr == nullptr || ptr == tail) {
                throw invalid_iterator();
            }
            return ptr->data;
        }
        
        /**
         * a operator to check whether two iterators are same (pointing to the same memory).
         */
        bool operator==(const iterator& rhs) const {
            return ptr == rhs.ptr;
        }
        bool operator==(const const_iterator& rhs) const {
            return ptr == rhs.ptr;
        }
        
        /**
         * some other operator for iterator.
         */
        bool operator!=(const iterator& rhs) const {
            return ptr != rhs.ptr;
        }
        bool operator!=(const const_iterator& rhs) const {
            return ptr != rhs.ptr;
        }
    };
    
    /**
     * TODO Constructs
     * Atleast two: default constructor, copy constructor
     */
    list() {
        head = new node();
        tail = new node();
        head->next = tail;
        tail->prev = head;
        length = 0;
    }
    
    list(const list& other) {
        head = new node();
        tail = new node();
        head->next = tail;
        tail->prev = head;
        length = 0;
        
        node* cur = other.head->next;
        while (cur != other.tail) {
            push_back(*(cur->data));
            cur = cur->next;
        }
    }
    
    /**
     * TODO Destructor
     */
    virtual ~list() {
        clear();
        delete head;
        delete tail;
    }
    
    /**
     * TODO Assignment operator
     */
    list& operator=(const list& other) {
        if (this == &other) return *this;
        
        clear();
        
        node* cur = other.head->next;
        while (cur != other.tail) {
            push_back(*(cur->data));
            cur = cur->next;
        }
        
        return *this;
    }
    
    /**
     * access the first / last element
     * throw container_is_empty when the container is empty.
     */
    const T& front() const {
        if (empty()) {
            throw container_is_empty();
        }
        return *(head->next->data);
    }
    
    const T& back() const {
        if (empty()) {
            throw container_is_empty();
        }
        return *(tail->prev->data);
    }
    
    /**
     * returns an iterator to the beginning.
     */
    iterator begin() {
        return iterator(head->next, head, tail);
    }
    
    const_iterator cbegin() const {
        return const_iterator(head->next, head, tail);
    }
    
    /**
     * returns an iterator to the end.
     */
    iterator end() {
        return iterator(tail, head, tail);
    }
    
    const_iterator cend() const {
        return const_iterator(tail, head, tail);
    }
    
    /**
     * checks whether the container is empty.
     */
    virtual bool empty() const {
        return length == 0;
    }
    
    /**
     * returns the number of elements
     */
    virtual size_t size() const {
        return length;
    }

    /**
     * clears the contents
     */
    virtual void clear() {
        node* cur = head->next;
        while (cur != tail) {
            node* next = cur->next;
            cur->prev = nullptr;
            cur->next = nullptr;
            delete cur;
            cur = next;
        }
        head->next = tail;
        tail->prev = head;
        length = 0;
    }
    
    /**
     * insert value before pos (pos may be the end() iterator)
     * return an iterator pointing to the inserted value
     * throw if the iterator is invalid
     */
    virtual iterator insert(iterator pos, const T& value) {
        // Validate iterator
        if (pos.head != head || pos.tail != tail) {
            throw invalid_iterator();
        }
        
        node* cur = new node(value);
        node* insertPos = pos.ptr;
        
        insert(insertPos, cur);
        
        return iterator(cur, head, tail);
    }
    
    /**
     * remove the element at pos (the end() iterator is invalid)
     * returns an iterator pointing to the following element, if pos pointing to the last element, end() will be returned.
     * throw if the container is empty, the iterator is invalid
     */
    virtual iterator erase(iterator pos) {
        // Validate container not empty
        if (empty()) {
            throw container_is_empty();
        }
        
        // Validate iterator
        if (pos.head != head || pos.tail != tail) {
            throw invalid_iterator();
        }
        
        if (pos.ptr == tail) {
            throw invalid_iterator();
        }
        
        node* toErase = pos.ptr;
        node* nextNode = toErase->next;
        
        erase(toErase);
        delete toErase;
        
        return iterator(nextNode, head, tail);
    }
    
    /**
     * adds an element to the end
     */
    void push_back(const T& value) {
        node* cur = new node(value);
        insert(tail, cur);
    }
    
    /**
     * removes the last element
     * throw when the container is empty.
     */
    void pop_back() {
        if (empty()) {
            throw container_is_empty();
        }
        node* toErase = tail->prev;
        erase(toErase);
        delete toErase;
    }
    
    /**
     * inserts an element to the beginning.
     */
    void push_front(const T& value) {
        node* cur = new node(value);
        insert(head->next, cur);
    }
    
    /**
     * removes the first element.
     * throw when the container is empty.
     */
    void pop_front() {
        if (empty()) {
            throw container_is_empty();
        }
        node* toErase = head->next;
        erase(toErase);
        delete toErase;
    }
    
    /**
     * sort the values in ascending order with operator< of T
     */
    void sort() {
        if (length <= 1) return;
        
        // Extract all data to an array using malloc and placement new
        char* buffer = (char*)malloc(sizeof(T) * length);
        size_t i = 0;
        node* cur = head->next;
        while (cur != tail) {
            new (buffer + sizeof(T) * i) T(*(cur->data));
            i++;
            cur = cur->next;
        }
        
        // Clear the list (but don't delete the data we already copied)
        cur = head->next;
        while (cur != tail) {
            node* next = cur->next;
            cur->prev = nullptr;
            cur->next = nullptr;
            delete cur;
            cur = next;
        }
        head->next = tail;
        tail->prev = head;
        length = 0;
        
        // Sort using the provided algorithm
        T* arr = (T*)buffer;
        std::function<bool(const T&, const T&)> cmp = [](const T& a, const T& b) {
            return a < b;
        };
        sjtu::sort(arr, arr + i, cmp);
        
        // Rebuild the list
        for (size_t j = 0; j < i; ++j) {
            push_back(arr[j]);
            arr[j].~T();  // Destroy the copy
        }
        
        free(buffer);
    }
    
    /**
     * merge two sorted lists into one (both in ascending order)
     * compare with operator< of T
     * container other becomes empty after the operation
     * for equivalent elements in the two lists, the elements from *this shall always precede the elements from other
     * the order of equivalent elements of *this and other does not change.
     * no elements are copied or moved
     */
    void merge(list& other) {
        if (this == &other) return;
        if (other.empty()) return;
        
        node* thisPos = head->next;
        node* otherPos = other.head->next;
        
        while (otherPos != other.tail) {
            node* nextOther = otherPos->next;
            
            // Find position to insert in this list
            while (thisPos != tail && *(thisPos->data) < *(otherPos->data)) {
                thisPos = thisPos->next;
            }
            
            // Remove from other list
            otherPos->prev->next = otherPos->next;
            otherPos->next->prev = otherPos->prev;
            
            // Insert into this list before thisPos
            otherPos->prev = thisPos->prev;
            otherPos->next = thisPos;
            thisPos->prev->next = otherPos;
            thisPos->prev = otherPos;
            
            length++;
            other.length--;
            
            otherPos = nextOther;
        }
        
        // Fix up other's head and tail
        other.head->next = other.tail;
        other.tail->prev = other.head;
    }
    
    /**
     * reverse the order of the elements
     * no elements are copied or moved
     */
    void reverse() {
        if (length <= 1) return;
        
        // Swap prev/next pointers for each data node
        node* cur = head->next;
        while (cur != tail) {
            node* tmp = cur->prev;
            cur->prev = cur->next;
            cur->next = tmp;
            cur = cur->prev;
        }
        
        // Swap head->next and tail->prev
        node* newFirst = tail->prev;  // old last node
        node* newLast = head->next;   // old first node
        
        head->next = newFirst;
        tail->prev = newLast;
        
        // Fix connections
        newFirst->prev = head;
        newLast->next = tail;
    }
    
    /**
     * remove all consecutive duplicate elements from the container
     * only the first element in each group of equal elements is left
     * use operator== of T to compare the elements.
     */
    void unique() {
        if (length <= 1) return;
        
        node* cur = head->next;
        while (cur != tail && cur->next != tail) {
            node* next = cur->next;
            if (*(cur->data) == *(next->data)) {
                // Remove next node
                erase(next);
                delete next;
            } else {
                cur = cur->next;
            }
        }
    }
};

}

#endif //SJTU_LIST_HPP