#ifndef LIST_HPP
#define LIST_HPP
#include "../h/MemoryAllocator.hpp"

template<typename T>
class List
{
private:
    struct Elem
    {
        T *data;
        Elem *next;

        Elem(T *data, Elem *next) : data(data), next(next) {}

        void* operator new(size_t size){
            return MemoryAllocator::getInstance().mem_alloc(size);
        }

        void* operator new[](size_t size){
            return MemoryAllocator::getInstance().mem_alloc(size);
        }

        void operator delete(void* ptr) noexcept{
            MemoryAllocator::getInstance().mem_free(ptr);
        }

        void operator delete[] (void* ptr) noexcept{
            MemoryAllocator::getInstance().mem_free(ptr);
        }
    };

    Elem *head, *tail;

public:
    List() : head(0), tail(0) {}

    List(const List<T> &) = delete;

    List<T> &operator=(const List<T> &) = delete;

    void addFirst(T *data)
    {
        Elem *elem = new Elem(data, head);
        head = elem;
        if (!tail) { tail = head; }
    }

    void addLast(T *data)
    {
        Elem *elem = new Elem(data, 0);
        if (tail)
        {
            tail->next = elem;
            tail = elem;
        } else
        {
            head = tail = elem;
        }
    }

    T *removeFirst()
    {
        if (!head) { return 0; }

        Elem *elem = head;
        head = head->next;
        if (!head) { tail = 0; }

        T *ret = elem->data;
        delete elem;
        return ret;
    }

    T *removeLast()
    {
        if (!head) { return 0; }

        Elem *prev = 0;
        for (Elem *curr = head; curr && curr != tail; curr = curr->next)
        {
            prev = curr;
        }

        Elem *elem = tail;
        if (prev) { prev->next = 0; }
        else { head = 0; }
        tail = prev;

        T *ret = elem->data;
        delete elem;
        return ret;
    }

    bool is_empty(){
        return head == nullptr;
    }

    T *peekFirst()
    {
        if (!head) { return 0; }
        return head->data;
    }

    T *peekLast()
    {
        if (!tail) { return 0; }
        return tail->data;
    }

    T* obrisi(T* current)
    {
        if (!head) return nullptr;

        Elem* prev = nullptr;
        Elem* curr = head;

        while (curr) {
            if (curr->data == current) {
                // Ako brišemo prvi
                if (curr == head) {
                    head = head->next;
                    if (!head) tail = nullptr; // ako je lista ostala prazna
                }
                    // Ako brišemo srednji ili poslednji
                else {
                    prev->next = curr->next;
                    if (curr == tail) tail = prev; // ažuriraj tail ako brišeš poslednji
                }

                T* ret = curr->data;
                delete curr;
                return ret;
            }
            prev = curr;
            curr = curr->next;
        }

        return nullptr; // ako nije nađen
    }


    int duzina(){
        if (!head) { return 0; }

        int broj=0;
        for (Elem *curr = head; curr && curr != tail; curr = curr->next){
            ++broj;
        }

        return broj;
    }

    T* sledeci(T* current) {
        for (Elem* e = head; e; e = e->next) {
            if (e->data == current) {
                return e->next ? e->next->data : nullptr;
            }
        }
        return nullptr;
    }
};


#endif //OS_PROJEKAT_LIST_HPP
