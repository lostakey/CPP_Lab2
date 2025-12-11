#ifndef SUBJECT_H
#define SUBJECT_H

#include <iostream>

class Subject {
public:
    int f1() {
        std::cout << "f1 called" << std::endl;
        return 1;
    }
    
    int f2(int a) {
        std::cout << "f2 called with " << a << std::endl;
        return a * 2;
    }
    
    int f3(int a, int b) {
        std::cout << "f3 called with " << a << ", " << b << std::endl;
        return a + b;
    }
};

#endif // SUBJECT_H