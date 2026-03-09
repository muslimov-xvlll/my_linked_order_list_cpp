#include <iostream>
#include "/home/ramis/GitHub/lab2_linked_order/my_linked_order_list_cpp/include/linked_order.hpp"

int main()
{
    // LL<int> l1;
    // l1.insert(2);
    // l1.insert(4);
    // std::cout << "Добавили 2 и 4" << '\n';
    // l1.print();
    // l1.insert(1);
    // l1.insert(5);
    // std::cout << "Добавили 1 и 5" << '\n';
    // l1.print();

    // l1.insert(5);
    // std::cout << "Пытаемся добавить 5 еще раз -" << '\n';
    // l1.print();

    // std::cout << "Есть ли 8? - ";
    // std::cout << l1.search(8) << '\n';
    // std::cout << "Есть ли 2? - ";
    // std::cout << l1.search(2) << '\n';

    // std::cout << "Голова в данный момент - ";
    // std::cout << l1.head() << '\n';
    // l1.insert(0);
    // std::cout << "Голова в после добавления 0 - ";
    // std::cout << l1.head() << '\n';
    // std::cout << "Удалили голову - ";
    // l1.removHead();
    // std::cout << "Весь список - ";
    // l1.print();


    // std::cout << "Хвост в данный момент - ";
    // std::cout << l1.tail() << '\n';
    // std::cout << "Хвост после добавления 10 - ";
    // l1.insert(10);
    // std::cout << l1.tail() << '\n';

    // std::cout << "Весь список - ";
    // l1.print();
    // std::cout << "Размер - ";
    // std::cout << l1.size() << '\n';

    // std::cout << "Удалили голову - ";
    // l1.removHead();
    // l1.print();
    // std::cout << "Размер - ";
    // std::cout << l1.size() << '\n';

    // std::cout << "Список пуст? - ";
    // std::cout << l1.isEmpty() << '\n';

    // std::cout << '\n';
    // std::cout << '\n';
    // //  std::cout << "Список после очистки - ";
    // // l1.clear();
    // // l1.print();
    // // std::cout << "Список пуст? - ";
    // // std::cout << l1.isEmpty() << '\n';
    // // std::cout << "Размер - ";
    // // std::cout << l1.size() << '\n';

    // LL<int> l2;
    // std::cout << "Список l2 - ";
    // l2.print();
    // l2 = l1;
    // std::cout << "Список l2 после присваения ему l1 ";
    // l2.print();

    // LL<int> l3 = std::move(l2);
    // std::cout << "Список l3 - ";
    // l3.print();
    // std::cout << '\n';
    // std::cout << "Список l2 - " << '\n';
    // l2.print();
    // std::cout << '\n';
    // std::cout << '\n';

    // std::cout << "Список l3 - ";
    // l3.print();
    // l1.insert(999);
    // l3 = std::move(l1);
    // std::cout << "Список l3 - ";
    // l3.print();
    // std::cout << '\n';
    // std::cout << "Список l1 - ";
    // l1.print();
    // // l2 = l1;
    // // std::cout << "Список l2 после присваения ему l1 ";
    // // l2.print();



    std::cout << "=== Test 1: removeKey ===\n";
    LL<int> lst;
    lst.insert(1);
    lst.insert(2);
    lst.insert(3);
    lst.insert(4);

    std::cout << "Initial list for removeKey test: ";
    lst.print();

    bool removed = lst.removeKey(3);
    std::cout << "removeKey(3) returned: " << (removed ? "true" : "false") << '\n';
    std::cout << "List after removeKey(3): ";
    lst.print();

    bool removed2 = lst.removeKey(42);
    std::cout << "removeKey(42) (not present) returned: " << (removed2 ? "true" : "false") << '\n';
    std::cout << "List after removeKey(42): ";
    lst.print();

    std::cout << "----------------------------------------\n";



    std::cout << "=== Test 2: operator== ===\n";
    LL<int> a, b, c;
    a.insert(1); a.insert(2); a.insert(3);
    b.insert(1); b.insert(2); b.insert(3);
    c.insert(1); c.insert(2); c.insert(4);

    std::cout << "List a: ";
    a.print();
    std::cout << "List b: ";
    b.print();
    std::cout << "List c: ";
    c.print();

    std::cout << "a == b ? " << (a == b ? "true" : "false") << '\n';
    std::cout << "a == c ? " << (a == c ? "true" : "false") << '\n';
    std::cout << "----------------------------------------\n";



    std::cout << "=== Test 3: getIntersection ===\n";
    LL<int> x, y;
    x.insert(1); x.insert(2); x.insert(3); x.insert(5);
    y.insert(2); y.insert(3); y.insert(4); y.insert(5);

    std::cout << "List x: ";
    x.print();
    std::cout << "List y: ";
    y.print();

    LL<int> inter = getIntersection(x, y);
    std::cout << "Intersection of x and y: ";
    inter.print();

    std::cout << "----------------------------------------\n";



    std::cout << "=== Test 4: remove (удалить из первого элементы, встречающиеся во втором) ===\n";
    LL<int> p, q;
    p.insert(1); p.insert(2); p.insert(3); p.insert(4); p.insert(5);
    q.insert(2); q.insert(5);

    std::cout << "List p before remove: ";
    p.print();
    std::cout << "List q (elements to remove): ";
    q.print();

    p.remove(q); // удаляет из p все элементы, которые есть в q

    std::cout << "List p after p.remove(q): ";
    p.print();
    std::cout << "----------------------------------------\n";

    // volatile int* f = new int(42);
    // (void)f;
    


    return 0;
}
