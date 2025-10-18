#include <gtest/gtest.h>
#include <stdexcept>
#include "../include/twelve.hpp"

//КОНСТРУКТРЫ
TEST(Twelve, Constructors){
    Twelve empty;
    EXPECT_EQ(empty.print_num_str(),"0");

    Twelve sized(4,5);
    EXPECT_EQ(sized.print_num_str(),"5555");

    Twelve lis({1, 10, 5});
    EXPECT_EQ(lis.print_num_str(),"1A5");

    Twelve stri("B4");
    EXPECT_EQ(stri.print_num_str(),"B4");

    Twelve cop(lis);
    EXPECT_EQ(cop.print_num_str(),"1A5");
    EXPECT_TRUE(cop.equal(lis));
}

TEST(TwelveTest, ConstructorExc){
    EXPECT_THROW((Twelve{15, 2, 3}), std::invalid_argument);
    EXPECT_THROW((Twelve(3,15)), std::invalid_argument);
    EXPECT_THROW((Twelve("")), std::invalid_argument);
    EXPECT_THROW((Twelve("1Z5")), std::invalid_argument);
}


TEST(TwelveTest, ArithmeticOperations) {
    Twelve a("1A5");  // 269 в decimal
    Twelve b("B4");   // 136 в decimal
    
    Twelve sum = a.add(b);
    EXPECT_EQ(sum.print_num_str(), "299");  // 269 + 136 = 405 = 299 в 12-ричной
    
    Twelve diff = a.substract(b);
    EXPECT_EQ(diff.print_num_str(), "B1");  // 269 - 136 = 133 = B1 в 12-ричной
    
    Twelve add_assign = a.add_assig(b);
    EXPECT_EQ(add_assign.print_num_str(), "299");

    Twelve sub_assign = a.substract_assig(b);
    EXPECT_EQ(sub_assign.print_num_str(), "B1");
}

// Тестирование вычитания с отрицательным результатом
TEST(TwelveTest, SubtractionExceptions) {
    Twelve small("12");
    Twelve large("B4");
    
    EXPECT_THROW(small.substract(large), std::logic_error);
    EXPECT_THROW(small.substract_assig(large), std::logic_error);
}

// Тестирование операций сравнения
TEST(TwelveTest, ComparisonOperations) {
    Twelve a("45");   // 53 в decimal
    Twelve b("B4");   // 136 в decimal
    Twelve c("45");   // такой же как a
    
    // Равенство
    EXPECT_TRUE(a.equal(c));
    EXPECT_FALSE(a.equal(b));
    
    // Меньше
    EXPECT_TRUE(a.less(b));
    EXPECT_FALSE(b.less(a));
    EXPECT_FALSE(a.less(c));
    
    // Больше
    EXPECT_TRUE(b.more(a));
    EXPECT_FALSE(a.more(b));
    EXPECT_FALSE(a.more(c));
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}