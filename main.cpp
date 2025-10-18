#include <iostream>
#include "include/twelve.hpp"
int main() {
    std::cout << "=== Лабораторная работа 2: Класс Twelve ===" << std::endl;
    // === ДЕМОНСТРАЦИЯ РАЗЛИЧНЫХ КОНСТРУКТОРОВ ===
    
    //конструктор по умолчанию
    Twelve empty;
    std::cout<<"Пустой объект "<<empty.print_num_str()<<std::endl;
    //конструктор с размером и значением
    Twelve num1(4,5);
    std::cout<<"Первый объект "<<num1.print_num_str()<<std::endl;
    // из списка инициализации
    Twelve num2({3,10,5});
    std::cout<<"Второй объект "<<num2.print_num_str()<<std::endl;
    //из строки
    Twelve num3("B5");
    std::cout<<"Третий объект "<<num3.print_num_str()<<std::endl;
    //конструктор копирования
    Twelve num4(num3);
    std::cout<<"Четвертый объект "<<num4.print_num_str()<<std::endl;
    //перемещения
    Twelve num5(std::move(num1));
    std::cout<<"Пятый объект "<<num5.print_num_str()<<std::endl;

    // === ДЕМОНСТРАЦИЯ АРИФМЕТИЧЕСКИХ ОПЕРАЦИЙ ===

    Twelve sum = num2.add(num3);
    std::cout<<"сумма "<<sum.print_num_str()<<std::endl;

    Twelve sub = num2.substract(num3);
    std::cout<<"разница "<<sub.print_num_str()<<std::endl;

    Twelve add_s = num2.add_assig(num3);
    std::cout<<"+= "<<add_s.print_num_str()<<std::endl;

    Twelve sub_s = num2.substract_assig(num3);
    std::cout<<"-= "<<sub_s.print_num_str()<<std::endl;

    Twelve cop = num2.copy(num3);
    std::cout<<"copy "<<cop.print_num_str()<<std::endl;

    // === ДЕМОНСТРАЦИЯ ОПЕРАЦИЙ СРАВНЕНИЯ ===

    std::cout << "num2 == num3? " << (num2.equal(num3) ? "true" : "false") << std::endl;
    std::cout << "num2 < num3? " << (num2.less(num3)  ? "true" : "false") << std::endl;
    std::cout << "num2 > num3? " << (num2.more(num3)  ? "true" : "false") << std::endl;

    // === ДЕМОНСТРАЦИЯ ОБРАБОТКИ ИСКЛЮЧЕНИЙ ===
    try{
        Twelve bad(2,12);
    } catch (std::exception& exception) {
        std::cerr << "Перехвачено исключение: " << exception.what() << std::endl;
    }

    try{
        Twelve negative = num3.substract(num2);
    }catch (std::exception& exception) {
        std::cerr << "Перехвачено исключение: " << exception.what() << std::endl;
    }
    return 0;
}