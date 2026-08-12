#ifndef MYVECTOR_TPP
#define MYVECTOR_TPP

#include <iostream>
#include <stdexcept>
#include <string>

using std::cout;
using std::endl;
using std::out_of_range;
using std::to_string;

template <typename T>
class myVector
{
private:
    T *data;
    size_t capacity;
    size_t currentAmount;
    
    void shiftLeft(int i){
        size_t index = boundChecker(currentAmount, i);
        for(; index < currentAmount-1; index++){
            data[index] = data[index+1];
        }
        currentAmount--;
    }

public:
    void resize(){
        capacity *= 2;
        T *new_data = new T[capacity];
        for(size_t i = 0; i < currentAmount; i++){
            new_data[i] = data[i];
        }
        delete[] data;
        data = new_data;
    } // doubles the capacity by making a new pointer that points to another 
    // memory block that is 2x longer than capacity. assigns old data to new
    // memory block, index by index, calling the destructor of each old thing
    // (if said thing is an object. doesn't affect primitives). called when
    // currentAmount == capacity. the old memory block is deleted and then data
    // points to the new memory block.

    void shrinkToSize(){
        if(currentAmount > 0){
            size_t new_capacity = currentAmount;
            T* new_data = new T[new_capacity];
            for(size_t i = 0; i < currentAmount; i++){
                new_data[i] = data[i];
            }
            delete[] data;
            data = new_data;
            capacity = new_capacity;
        }
    } // only does something if currentAmount is greater than zero, since the
    // vector works in chunks of 10. This function shrinks the memory size of 
    // of said data structures to house JUST the things that are currently in it.
    // it makes a new_capacity equal to the current amount, then it makes a 
    // chunk of memory that is just sufficient enough for the amount that is 
    // currently in there. the old stuff is copied into the new memory block and
    // the old stuff has its destructor called. then the old memory block
    // is deleted and data is then set to point to the new memory block.

    void pushBack(const T& thing){
        if(currentAmount == capacity){
            resize();
        }
        data[currentAmount] = thing;
        currentAmount++; 
    } // first, checks to see if currentAmount is the same as capacity. What
    // currentAmount represents is the current UNFILLED index. Why? because if I
    // place something within the first index, which is 0 index, there is one thing
    // in there, NOT zero. It's a qukck way to tell how much there is in there,
    // while at the same time keeping track of the current unfilled index.
    // if the currentAmount is not the limit, then the thing we are trying to 
    // place inside gets placed at that current unfilled index, which is the 
    // "end" of the array, currently. currentAmount then gets incremented to the 
    // next unfilled index.  

    T& atIndex(int x){
        size_t index = boundChecker(currentAmount, x);
        return data[index];
    } // All this does is return the thing at the requested index. First, however, it uses
    // the static function boundChecker(), which essentially takes the currentAmount
    // and the index the user is attempting to check and compares them. If there is no index 
    // violation x can be whatever it was requested to be and returns what is at the index.

    T popBack(){
        size_t index = boundChecker(currentAmount, static_cast<int>(currentAmount)-1);
        currentAmount--;
        return data[index];
        
    } // this is essentially pop(). The thing I don't like about this function is that
    // this is a vector, not Stack, so it's not obligated to be LIFO. It essentially creates an 
    // int to recieve the return of boundChecker. Originally that x is set to 1 less than the 
    // currentAmount since that is the latest index that currently holds something. boundChecker 
    // handles the rest. Not a reference returned because that's weird if it's "deleted" from
    // the array.

    void remove(int i){
        shiftLeft(i);
    }

    myVector()
    {
        capacity = 10;
        currentAmount = 0;
        data = new T[capacity];
    } // default constructor
    myVector(int x)
    {
        capacity = rightSize(x);
        currentAmount = 0;
        data = new T[capacity];
    } // constructor with specified length. uses a static function to ensure that length is not fucked.
    ~myVector(){
        delete[] data;
    } // destructor

    /*
    
    One thing I learned about static functions is that they cannot use non-static member
    variables and member functions. These functions belong to the class. One thing they
    are good for is the validation of certain inputs, especially if these inputs will 
    become member variables. So these bottom functions are really for input validation for
    my vector stuff. 

    */

    static size_t rightSize(int x)
    {
        if (x < 0)
        {
            x *= -1;
        }
        if (x == 0)
        {
            x = 10;
        }
        return static_cast<size_t>(x);
    } // this is specifically input validation for the constructor that has a specified size. It 
    // makes sure that the size isn't less than 0, and if it is, it just makes that size positive.
    // if that size is 0, which is not valid, then it takes on the default size of 10.
    static size_t boundChecker(size_t currentAmount, int x)
    {
        if(currentAmount == 0){
            throw out_of_range("BROTHER, there is NOTHING here.");
        }else if(x < 0 || static_cast<size_t>(x) >= currentAmount){
            throw out_of_range("Brother, you are trying to check the vector at an invalid index. Latest empty spot is: myVector[" + to_string(currentAmount) + "]");
        }
        return static_cast<size_t>(x);
    } // every throw needs a catch. the thrown thing will look everywhere for the catch. This is
    // somewhat exploited by me in the sense that everything that uses this boundChecker seemingly 
    // doesn't handle certain cases well. However, the throws in here prevent an invalid x from ever 
    // returning. If the vector is empty, denoted by currentAmount being 0, then the out_of_range 
    // exception gets thrown. if there is no catch anywhere, then the program is exited, so that
    // return x at the bottom never happens. Assuming the catch is outside of the thing that called it,
    // the program can continue, but it will continue from where that catch is, ignoring anything
    // past the throw. It's like the throw is a rabid dog looking for catch. So it negates anything
    // invalid from getting through lowkey. throw immediately stops the current function, it unwinds back
    // through the functions that called it, looking for the catch. If there's a catch, execution continues
    // after the catch block. if x is larger than or equal to the currentAmount that's invalid, as the
    // currentAmount is the latest UNFILLED index. 
};

#endif