#pragma once

#include <string>
#include <iostream>
#include <vector>

class Twelve{

    public:
    Twelve();
     // Конструктор с заполнением (размер + значение по умолчанию)
    Twelve(const size_t& size, unsigned char defaultValue = 0);
    
    // Конструктор из списка инициализации (C++11)
    Twelve(const std::initializer_list<unsigned char>& initialValues);
    
    // Конструктор из строки
    Twelve(const std::string& sourceString);
    //конструктор копирования и перемешения
    Twelve(const Twelve& other);
    Twelve(Twelve&& other)noexcept;

    virtual ~Twelve() noexcept;



    Twelve add(const Twelve& other)const;
    Twelve substract(const Twelve& other)const;
    Twelve copy(const Twelve& other)const;

    Twelve add_assig(const Twelve& other)const;
    Twelve substract_assig(const Twelve& other)const;

    bool equal(const Twelve& other)const;
    bool less(const Twelve& other)const;
    bool more(const Twelve& other)const;

    std::string print_num_str()const;

    private:
        unsigned char charToDigit(char c) const;
        std::vector<unsigned char> numbs;
        unsigned char get_number(size_t i) const;
        void delete_zeros();
        
};