#ifndef LL_HPP
#define LL_HPP

#include <cstddef>
#include <utility>
#include <type_traits>
#include <stdexcept>
#include <functional>
#include <iostream>
#include <ostream>

template<typename U>
class LL;

template<typename U>
LL<U> getIntersection(const LL<U>& a, const LL<U>& b);

template<typename T>
class LL {
    using value_type = T;
    using size_type = std::size_t;

public:

    // Конструктор по умолчанию:
    // Создаёт пустой список (head_ и tail_ = nullptr, size_ = 0).
    LL() noexcept : head_(nullptr), tail_(nullptr), size_(0) {}

    // Конструктор с одним значением:
    // Создаёт список из одного узла, содержащего value.
    explicit LL(const T& value);

    // Конструктор с rvalue-параметром:
    // Создаёт список из одного узла, перемещая value.
    explicit LL(T&& value) noexcept(std::is_nothrow_move_constructible<T>::value);

    // Конструктор копирования:
    // Выполняет глубокое копирование всех узлов other в новый список.
    // Обеспечивает откат при исключении (не оставляет утечек).
    LL(const LL& other);

    // Конструктор перемещения:
    // Переносит владение узлами из other в новый объект; other остаётся пустым.
    LL(LL&& other) noexcept;

    // Деструктор:
    // Освобождает все узлы списка.
    ~LL() noexcept;

    //Оператор копирующего присваивания: реализация через copy-and-swap для безопасности.
    LL& operator=(const LL& other);

    //Оператор перемещающего присваивания
    LL& operator=(LL&& other) noexcept;

    //Получение значения первого элемента
    T head() const;

    //Получение значения последнего элемента
    T tail() const;

    //Проверка наличия записи с указанным ключом
    bool search(const T& key) const;

    // Сравнивает два списка по элементам: возвращает true, если размеры равны и
    // все соответствующие элементы равны (сравнение через operator== для T).
    bool operator==(const LL& other) const;

    bool insert(const T & value);

    bool insert(T&& value);

    bool removHead() noexcept;

    void clear() noexcept;

    size_type size() const noexcept;
    
    bool isEmpty() const noexcept;

    //печать в std::cout с переводом строки
    void print() const;

    bool removeKey(const T& key) noexcept;
    void remove(const LL& other) noexcept;

    friend LL<T> getIntersection<>(const LL<T>& a, const LL<T>& b);


private:
    struct Node {
        T data_ = {};
        Node* next_ = nullptr;

        // Конструктор узла (копирование значения)
        // Инициализирует data_ и указатель next_.
        Node(const T& value, Node* next = nullptr)
            : data_(value), next_(next) {}

        // Конструктор узла (перемещение значения)
        // Инициализирует data_ перемещением и next_.
        Node(T&& value, Node* next = nullptr) noexcept(std::is_nothrow_move_constructible<T>::value)
            : data_(std::move(value)), next_(next) {}
    };

    // Вспомогательный метод очистки:
    // Удаляет все узлы, освобождая память; оставляет список пустым.
    void clear_nodes() noexcept;

    Node* head_;
    Node* tail_;
    size_type size_ = 0;
};

// ----------------- Реализации вне класса -----------------

// Реализация конструктора с lvalue-параметром:
// Создаёт первый узел и устанавливает head_ и tail_ на него.
template<typename T>
LL<T>::LL(const T& value)
    : head_(new Node(value)), tail_(head_), size_(1) {}

// Реализация конструктора с rvalue-параметром:
// Создаёт первый узел, перемещая значение, и устанавливает head_ и tail_.
template<typename T>
LL<T>::LL(T&& value) noexcept(std::is_nothrow_move_constructible<T>::value)
    : head_(new Node(std::move(value))), tail_(head_), size_(1) {}

// Реализация конструктора копирования:
// Проходит по узлам other и создаёт новые узлы с копиями данных.
// При исключении очищает уже созданные узлы и пробрасывает исключение дальше.
template<typename T>
LL<T>::LL(const LL& other)
    : head_(nullptr), tail_(nullptr), size_(0)
{
    Node* cur = other.head_;
    Node* prev = nullptr;
    try {
        while (cur) {
            Node* node = new Node(cur->data_);
            if (!head_) head_ = node;
            else prev->next_ = node;
            prev = node;
            cur = cur->next_;
            ++size_;
        }
        tail_ = prev;
    } catch (...) {
        clear_nodes();
        throw;
    }
}

// Реализация конструктора перемещения:
// Копирует указатели и размер из other, затем обнуляет other.
template<typename T>
LL<T>::LL(LL&& other) noexcept
    : head_(other.head_), tail_(other.tail_), size_(other.size_)
{
    other.head_ = nullptr;
    other.tail_ = nullptr;
    other.size_ = 0;
}

// Реализация деструктора:
// Вызывает clear_nodes для освобождения памяти.
template<typename T>
LL<T>::~LL() noexcept {
    clear_nodes();
}

// Реализация вспомогательного метода очистки:
// Проходит по всем узлам и удаляет их; восстанавливает инварианты пустого списка.
template<typename T>
void LL<T>::clear_nodes() noexcept {
    Node* cur = head_;
    while (cur) {
        Node* nx = cur->next_;
        delete cur;
        cur = nx;
    }
    head_ = tail_ = nullptr;
    size_ = 0;
}

// Оператор копирующего присваивания: copy-and-swap — безопасная идиома.
// Пояснение: создаём временную копию и меняемся с ней; при исключении исходный объект не портится.
template<typename T>
LL<T>& LL<T>::operator=(const LL& other){
    if (this == &other) return *this;
    LL tmp(other);
    using std::swap;
    swap(head_, tmp.head_);
    swap(tail_, tmp.tail_);
    swap(size_, tmp.size_);
    return *this;
}


// Оператор перемещающего присваивания: освобождаем текущие ресурсы и забираем у other.
template<typename T>
LL<T>& LL<T>::operator=(LL&& other) noexcept {
    if (this == &other) return *this;
    clear_nodes();
    head_ = other.head_;
    tail_ = other.tail_;
    size_ = other.size_;
    other.head_ = nullptr;
    other.tail_ = nullptr;
    other.size_ = 0;
    return *this;
}

//Получение значения первого элемента
template<typename T>
T LL<T>::head() const{
    if(!head_) throw std::out_of_range("LL::head(): list is empty");
    return head_->data_;
}

//Получение значения последнего элемента
template<typename T>
T LL<T>::tail() const{
    if(!tail_) throw std::out_of_range("LL::tail(): list is empty");
    return tail_->data_;
}


// Сравнивает два списка по элементам: возвращает true, если размеры равны и
// все соответствующие элементы равны (сравнение через operator== для T).
template<typename T>
bool LL<T>::operator==(const LL& other) const {
    if (this == &other) return true;
    if (size_ != other.size_) return false;

    Node* a = head_;
    Node* b = other.head_;
    while (a && b) {
        if (!(a->data_ == b->data_)) return false;
        a = a->next_;
        b = b->next_;
    }
    return true; // если размеры равны, оба указателя одновременно станут nullptr
}

// Проверяет наличие элемента с ключом key в упорядоченном списке.
// Использует ранний выход: если встретили элемент > key, дальше искать не нужно.
// для раннего выхода используется std::less<T>.
template<typename T>
bool LL<T>::search(const T& key) const {
    std::less<T> less;
    for (Node* cur = head_; cur; cur = cur->next_) {
        if (cur->data_ == key) return true;
        if (less(key, cur->data_)) return false; // key < cur->data_ => дальше элементов <= key не будет
    }
    return false;
}

// Вставка с копированием: вставляет value в упорядоченный список, если такого значения ещё нет.
// Возвращает true при успешной вставке, false при обнаружении дубликата.
template<typename T>
bool LL<T>::insert(const T& value) {
    std::less<T> less;
    Node* prev = nullptr;
    Node* cur = head_;

    // Найти позицию вставки: первый элемент, не меньший value
    while (cur && less(cur->data_, value)) {
        prev = cur;
        cur = cur->next_;
    }

    // Если найден элемент, равный value — дубликат, отклоняем вставку
    if (cur && cur->data_ == value) {
        return false;
    }

    // Создать узел только после проверки дубликата (strong exception safety)
    Node* node = new Node(value);

    if (!prev) {
        // Вставка в начало
        node->next_ = head_;
        head_ = node;
        if (!tail_) tail_ = node; // если список был пуст
    } else {
        // Вставка между prev и cur (cur может быть nullptr — вставка в конец)
        prev->next_ = node;
        node->next_ = cur;
        if (!cur) tail_ = node; // обновить tail_ при вставке в конец
    }

    ++size_;
    return true;
}

// Вставка с перемещением: вставляет value (перемещая) в упорядоченный список, если такого значения ещё нет.
// Возвращает true при успешной вставке, false при обнаружении дубликата.
template<typename T>
bool LL<T>::insert(T&& value) {
    std::less<T> less;
    Node* prev = nullptr;
    Node* cur = head_;

    // Найти позицию вставки: первый элемент, не меньший value
    while (cur && less(cur->data_, value)) {
        prev = cur;
        cur = cur->next_;
    }

    // Если найден элемент, равный value — дубликат, отклоняем вставку
    if (cur && cur->data_ == value) {
        return false;
    }

    // Создать узел перемещением значения (strong exception safety: создание до изменения указателей)
    Node* node = new Node(std::move(value));

    if (!prev) {
        // Вставка в начало
        node->next_ = head_;
        head_ = node;
        if (!tail_) tail_ = node; // если список был пуст
    } else {
        // Вставка между prev и cur (cur может быть nullptr — вставка в конец)
        prev->next_ = node;
        node->next_ = cur;
        if (!cur) tail_ = node; // обновить tail_ при вставке в конец
    }

    ++size_;
    return true;
}
template<typename T>
bool LL<T>::removHead() noexcept{
    if (head_ == nullptr) return false;

    Node* del = head_;
    head_ = head_->next_;
    delete del;

    if (head_ == nullptr) tail_ = nullptr;  //Если удаляется единственный элемент списка
    if (size_ > 0) --size_;
    return true; 
}

template<typename T>
void LL<T>::clear() noexcept{
    clear_nodes();
}

template<typename T>
typename LL<T>::size_type LL<T>::size() const noexcept{
    return size_;
}

template<typename T>
bool LL<T>::isEmpty() const noexcept{
    return head_ == nullptr;
}



template<typename T>
void LL<T>::print() const{
    Node* cur = head_;
    if (!cur) return; // если список пуст

    std::cout << cur->data_;
    cur = cur->next_;
    while (cur) {
        std::cout << ' ' << cur->data_;
        cur = cur->next_;
    }

    std::cout << "\n";
}

//удалить узел с ключом key
template<typename T>
bool LL<T>::removeKey(const T& key) noexcept {
    if (!head_) return false;

    //Удаление головы
    if (head_->data_ == key) {
        Node * del = head_;
        head_ = head_->next_;
        delete del;
        if(!head_) tail_ = nullptr;
        if(size_ > 0) --size_;
        return true;
    }

    Node * prev = head_;
    Node * cur = head_->next_;
    while (cur)
    {
        if(cur->data_ == key){
            prev->next_ = cur->next_;
            if(cur == tail_) tail_ = prev;
            delete cur;
            if (size_ > 0) --size_;
            return true;
        }
        prev = cur;
        cur = cur->next_;
    }
    return false;
    
}

//получить пересечение списков
template<typename T>
LL<T> getIntersection(const LL<T>& a, const LL<T>& b){
    LL<T> res;
    typename LL<T>::Node* pa = a.head_;
    typename LL<T>::Node* pb = b.head_;
    std::less<T> less;

    while(pa && pb) {
        if (pa->data_ == pb->data_){
            res.insert(pa->data_);
            pa = pa->next_;
            pb = pb->next_;
        } else if (less(pa->data_, pb->data_)){
            pa = pa->next_;
        } else{
            pb = pb->next_;
        }
    }

    return res;
}

//удалить элементЫ из списка
template<typename T>
void LL<T>::remove(const LL& other) noexcept {
    if(!head_ || !other.head_) return;

    std::less<T> less;
    typename LL<T>::Node* cur = head_;
    typename LL<T>::Node* prev = nullptr;
    typename LL<T>::Node* pb = other.head_;

    while(cur && pb){
        if(cur->data_ == pb->data_){
            //Удалить cur
            Node* to_del = cur;
            if(!prev) {
                //Удаляем голову 
                head_ = cur->next_;
                cur = head_;
            } else{
                prev->next_ = cur->next_;
                cur = prev->next_;
            }
            if(to_del == tail_){
                tail_ = prev;
            }
            delete to_del;

            if (size_ > 0) --size_;
            //Продвигаем  pb, т.к. совпадение обработано
            pb = pb->next_;
        }else if (less(cur->data_, pb->data_)){
            //текущий элемент меньше - он не в other, идем дальше по первому списку
            prev = cur;
            cur = cur->next_;
        } else{
            //cur->data_ > pb->data_ - продвигаемся по pb
            pb = pb->next_;
        }
    }

    //Если после удалений список пуст, то исправляем tail_
    if(!head_) tail_ = nullptr;
}



#endif // LL_HPP