#ifndef MYVECTOR_H
#define MYVECTOR_H

template <typename T>
class myVector
{
private:
    T *data;
    size_t capacity;
    size_t currentAmount;

public:
    void resize(); // called if full
    void pushBack(T thing); // adds to the end of vector
    T& popBack();
    void clear();
    bool empty();
    T& atIndex(int x);
    void shrinkToSize();

    myVector();
    myVector(int x);
    ~myVector();
    static size_t rightSize(int x);
    static int boundChecker(int currentAmount, int x);
};

#endif
#include "myVector.tpp"