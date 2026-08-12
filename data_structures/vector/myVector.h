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
    void shiftLeft(int i);

public:
    void resize(); // called if full
    void shrinkToSize();
    void pushBack(T thing); // adds to the end of vector
    T& popBack();
    
    void remove(int i);
    void clear();
    
    bool empty();
    T& atIndex(int x);
    

    myVector();
    myVector(int x);
    ~myVector();
    static size_t rightSize(int x);
    static int boundChecker(int currentAmount, int x);
};

#endif
#include "myVector.tpp"

/*

Why #include "myVector.tpp" at the bototm? Why not have a myVector.cpp? Well the thing is
that this vector implementation is generic. What this means is that the vector will not know 
what type it is, which would be initialized within main or whatever file uses it. Why is this a problem? 
Well, think of generic types as essentially "placeholder" types. The compiler will not provide anything
specific (it has a general idea as to what is being asked, but...) when it comes across the generic 
functions, since the type is not known, the concrete instantiation won't happen, so the .o file
resulting from the compilation of a generic .cpp file can kinda be useless when linking happens 
(strong emphasis on "kinda"). Implementation is best included in a template file, which gets included 
at the bottom of this header file because it compiles with whatever is including this .h file, which probably 
uses this generic vector. This matter because then, at the time of compilation, the type will be known, 
as this vector will be compiled along with main, which will initialize whatever type this vector is. As you
probably should know, type dictates memory since different types have different sizes (VERY IMPORTANT).

*/