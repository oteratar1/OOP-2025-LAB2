#include "../include/twelve.hpp"
#include <cstddef>
#include <stdexcept>
//конструкторы деструкторы
Twelve::Twelve() = default;
Twelve::Twelve(const size_t& size, unsigned char defaultValue): numbs(size, defaultValue) {
    if(defaultValue > 11){
        throw std::invalid_argument("неверная цифра");
    }
}
//только для numbers
Twelve::Twelve(const std::initializer_list<unsigned char>& initialValues){
    for(auto it = initialValues.end(); it != initialValues.begin();){
       --it;
       if(*it >11){
        throw std::invalid_argument("неверная цифра");
       }

       numbs.push_back(*it);
       
    }
    delete_zeros();
}

Twelve::Twelve(const std::string& sourceString){
    if(sourceString.empty()){
    throw std::invalid_argument("Пустая строка");
    }
    for(auto it = sourceString.end(); it != sourceString.begin();){
        --it;
        numbs.push_back(charToDigit(*it));
    }
    delete_zeros();

}

Twelve::Twelve(const Twelve& other) = default;
Twelve::Twelve(Twelve&& other)noexcept = default;
Twelve::~Twelve() noexcept = default;

//вспомогательная
unsigned char Twelve::get_number(size_t i)const{
    return i <numbs.size()?numbs[i]:0;
}
//операции + - копия
Twelve Twelve:: add(const Twelve& other)const{
    Twelve result;
    size_t max_l = std::max(numbs.size(), other.numbs.size()); 
    int carry = 0;
    for (size_t i = 0; i < max_l || carry > 0;++i){
        unsigned char summ = get_number(i) + other.get_number(i) + carry;
        carry = summ/12;
        unsigned char dig = summ%12;
        result.numbs.push_back(dig);
    }
    return result;

}
Twelve Twelve::substract(const Twelve& other)const{
    if(less(other)){
        throw std::logic_error("Размер массива не может быть отрицательным");
    }
    Twelve result;
    int borrow = 0;
    size_t max_l = std::max(numbs.size(), other.numbs.size());
    for(size_t i = 0;i<max_l || borrow > 0;++i){
        int diff = get_number(i) - other.get_number(i) - borrow;
        if(diff < 0){
           diff+=12;
           borrow = 1;
        }
        else{ borrow = 0;}
        result.numbs.push_back(diff);
        
    }
    result.delete_zeros();
    return result;
     
}
Twelve Twelve::copy(const Twelve& other)const{
    return Twelve(other);
}

//операции сравнения
bool Twelve::equal(const Twelve& other)const{
    return numbs == other.numbs;
}

bool Twelve::less(const Twelve& other)const{
    if ( numbs.size() != other.numbs.size()){
        return numbs.size() < other.numbs.size();
    }
    for(int i = numbs.size()-1;i >= 0;--i){
        if (numbs[i]!=other.numbs[i]){
            return numbs[i]<other.numbs[i];
        }

    }
    return false;
}

bool Twelve::more(const Twelve& other)const{
    return !less(other) && !equal(other);
}

// операции += -=
Twelve Twelve::add_assig(const Twelve& other)const{
    return this->add(other);
}
Twelve Twelve::substract_assig(const Twelve& other)const{
    return this->substract(other);
}

//вспомогательная
unsigned char Twelve::charToDigit(char c) const{
    if (std::isdigit(c)) {
        return c - '0';
    }
    if (std::toupper(c) == 'A') {
        return 10;
    }
    if (std::toupper(c) == 'B') {
        return 11;
    }
    throw std::invalid_argument("Недопустимый символ");
}



std::string Twelve::print_num_str()const{
    std::string pr;
    if (numbs.size() == 0){
        return "0";
    }
    for(auto it = numbs.end(); it != numbs.begin();){
        --it;
        if(*it == 10){
            pr+= 'A';
        }
        else if(*it == 11){
            pr+= 'B';
        }
        
        else{
            pr += '0' +*it;
        }
    }
    return pr;
}

void Twelve::delete_zeros(){
    while(numbs.size()>1 && numbs.back() == 0){
        numbs.pop_back();
    }
}