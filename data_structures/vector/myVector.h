#ifndef MYVECTOR_H
#define MYVECTOR_H

#include <cstddef>
using std::size_t;

template <typename T>
class myVector
{
private:
    T *data;
    size_t capacity;
    size_t currentAmount;
    void shiftLeft(size_t i);
    void shiftRight(size_t i, const T& thing);

public:
    void resize(); 
    void shrinkToSize();
    void pushBack(const T& thing); 
    T popBack();
    
    void remove(int i);
    void clear();
    
    bool empty();
    T& atIndex(int x);
    void insert(int x, const T& thing);
    
    myVector();
    myVector(int x);
    ~myVector();
    myVector(const myVector& other);
    myVector& operator=(const myVector& other);
    myVector(myVector&& other);
    myVector& operator=(myVector&& other);

    static size_t insertChecker(size_t currentAmount, int i);
    static size_t rightSize(int x);
    static size_t boundChecker(size_t currentAmount, int x);
};

#include "myVector.tpp"
#endif


