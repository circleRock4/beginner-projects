#ifndef MYVECTOR_TPP
#define MYVECTOR_TPP
#include <iostream>
using std::cout;
using std::endl;

template <typename T>
class myVector
{
private:
    T *data;
    size_t capacity;
    size_t currentAmount;

public:
    void resize(){
        capacity *= 2;
        T *new_data = new T[capacity];
        for(int i = 0; i < currentAmount; i++){
            new_data[i] = data[i];
            data[i].~T();
        }
        delete[] data;
        data = new_data;
    } // doubles the capacity by making a new pointer that points to another 
    // memory block that is 2x longer than capacity. assigns old data to new
    // memory block, index by index, calling the destructor of each old thing
    // (if said thing is an object. doesn't affect primitives). called when
    // currentAmount == capacity.
    void shrinkToSize(){
        if(currentAmount > 0){
            new_capacity = currentAmount;
            T* new_data = new T[new_capacity];
            for(int i = 0; i < currentAmount; i++){
                new_data[i] = data[i];
                data[i].~T();
            }
            delete[] data;
            data = new_data;
        }
    } // only does something if currentAmount is greater than zero, since the
    // vector works in chunks of 10. 
    void pushBack(const T& thing){
        if(currentAmount == capacity){
            resize();
        }
        data[currentAmount] = thing;
        currentAmount++; 
    }
    T& atIndex(int x){
        x = boundChecker(currentAmount, x);
        return data[x];
    }
    T& popBack(){
        int x = currentAmount;
        x = boundChecker(currentAmount, x);
        if(currentAmount <= 0){
            currentAmount--;
        }
        return data[currentAmount];
        
    }
    myVector()
    {
        capacity = 10;
        currentAmount = 0;
        data = new T[capacity];
    }
    myVector(int x)
    {
        capacity = rightSize(x);
        currentAmount = 0;
        data = new T[capacity];
    }
    ~myVector(){
        delete[] data;
    }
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
        size_t checker = x;
        return checker;
    }
    static int boundChecker(int currentAmount, int x)
    {
        if(currentAmount == 0){
            cout << "BROTHER, there is NOTHING here." << endl;
        }else if(x != currentAmount){
            cout << "Brother, you are trying to check the vector at an invalid index. You are here: myVector" << "[" << currentAmount << "]" << endl; 
            cout << "Returning the thing at said index..." << endl;
            x = currentAmount;
        }
        return x;
    }
};

#endif