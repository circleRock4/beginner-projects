#ifndef MYVECTOR_TPP
#define MYVECTOR_TPP

#include <iostream>
#include <stdexcept>
#include <string>
#include <new>
#include <cstddef>

using std::cout;
using std::endl;
using std::out_of_range;
using std::to_string;

template <typename T>
void myVector<T>::shiftLeft(size_t i){

        for(size_t index = i; index < currentAmount-1; index++){
            new (&data[index]) T(data[index + 1]);
            data[index+1].~T();
        }
        currentAmount--;
    }

template <typename T>
void myVector<T>::shiftRight(size_t i, const T& thing){

        for(size_t index = currentAmount; index > i ; index--){
            new (&data[index]) T(data[index - 1]);
            data[index-1].~T();
        }
        new (&data[i]) T(thing);
        currentAmount++;
    }

template <typename T>
void myVector<T>::resize(){

        // new memory block
        size_t new_capacity = (capacity == 0) ? 10 : capacity * 2;
        void* raw = ::operator new(sizeof(T) * new_capacity); 
        T* new_data = static_cast<T*>(raw);
        size_t i = 0;
        try{
            for(; i < currentAmount; i++){
                new (&new_data[i]) T(data[i]);
            }
        }catch(...){
            for(size_t index = 0; index < i; index++ ){
                new_data[index].~T();
            }

            ::operator delete(new_data);
            throw;
        }

        // handling old raw memory block
        for(size_t index = 0; index < currentAmount; index++){
            data[index].~T();
        }
        ::operator delete(data);

        // finalization
        capacity = new_capacity;
        data = new_data;
    }

template <typename T>
void myVector<T>::shrinkToSize(){

        if(currentAmount > 0 && currentAmount < capacity){
            size_t new_capacity = currentAmount;
            void* raw = ::operator new(sizeof(T) * new_capacity);
            T* new_data = static_cast<T*>(raw);

            size_t i = 0;
            try{
                
                for(; i < currentAmount; i++){
                    new (&new_data[i]) T(data[i]);
                }

            }catch(...){
                
                for(size_t index = 0; index < i; index++){
                    new_data[index].~T();
                }
                
                ::operator delete(new_data);
                throw;
            }

            for(size_t index = 0; index < currentAmount; index++){
                data[index].~T();
            }
            ::operator delete(data);

            capacity = new_capacity;
            data = new_data;

        }
    }
    
template <typename T>
void myVector<T>::pushBack(const T& thing){

        if(currentAmount == capacity){
            resize();
        }
        new (&data[currentAmount]) T(thing);
        currentAmount++;
    }   

template <typename T>
T myVector<T>::popBack(){

        if(currentAmount == 0){
            throw out_of_range("myVector has NOTHING.");
        }

        size_t latestEntryIndex = currentAmount - 1;
        T thing = data[latestEntryIndex];
        data[latestEntryIndex].~T();
        currentAmount--;
        
        return thing;
    }

template <typename T>
T& myVector<T>::atIndex(int x){

        size_t index = boundChecker(currentAmount, x);
        return data[index];
    }

template <typename T>
void myVector<T>::remove(int i){

        size_t index = boundChecker(currentAmount, i);
        data[index].~T();
        shiftLeft(index);
    }

template <typename T>
void myVector<T>::clear(){

        if(currentAmount > 0 && currentAmount <= capacity){
            for(size_t i = 0; i < currentAmount; i++){
                data[i].~T();
            }
            currentAmount = 0;
        }
    }

template <typename T>
bool myVector<T>::empty(){

        return currentAmount == 0;
    }

template <typename T>
void myVector<T>::insert(int x, const T& thing){

        if(currentAmount == capacity){
            resize();
        }
        size_t index = insertChecker(currentAmount, x);
        shiftRight(index, thing);
    }
    

template <typename T>
myVector<T>::myVector(){

        capacity = 10;
        currentAmount = 0;

        void* raw = ::operator new(sizeof(T) * capacity);
        data = static_cast<T*>(raw);
    }
template <typename T>
myVector<T>::myVector(int x){

        capacity = rightSize(x);
        currentAmount = 0;

        void* raw = ::operator new(sizeof(T) * capacity);
        data = static_cast<T*>(raw);
    }
template <typename T>
myVector<T>::~myVector(){

        if(currentAmount > 0){
            for(size_t i = 0; i < currentAmount; i++){
                data[i].~T();
            }
        }
        ::operator delete(data);
    }
    // copy & moves
template <typename T>
myVector<T>::myVector(const myVector& other){

        void* raw = ::operator new(sizeof(T) * other.capacity);
        capacity = other.capacity;
        currentAmount = 0;
        data = static_cast<T*>(raw);

        try{
            for(size_t i = 0; i < other.currentAmount; i++){
                pushBack((other.data)[i]);
            }
        }catch(...){
            for(size_t i = 0; i < currentAmount; i++){
                data[i].~T();
            }

            ::operator delete(data);
            throw;
        }
    }
template <typename T>
myVector<T>& myVector<T>::operator=(const myVector& other){

        if(this == &other){
            return *this;
        }

        clear();
        ::operator delete(data);

        void* raw = ::operator new(sizeof(T) * other.capacity);
        capacity = other.capacity;
        currentAmount = 0;
        data = static_cast<T*>(raw);

        for(size_t i = 0; i < other.currentAmount; i++){
            pushBack((other.data)[i]);
        }

        return *this;
    }
template <typename T>
myVector<T>::myVector(myVector&& other){

        capacity = other.capacity;
        currentAmount = other.currentAmount;
        data = other.data;

        other.data = nullptr;
        other.capacity = 0;
        other.currentAmount = 0;
    }
template <typename T>
myVector<T>& myVector<T>::operator=(myVector&& other){

        if(this == &other){
            return *this;
        }
        
        clear();
        ::operator delete(data);

        currentAmount = other.currentAmount;
        capacity = other.capacity;
        data = other.data;
        
        other.data = nullptr;
        other.currentAmount = 0;
        other.capacity = 0;

        return *this;
    }


template <typename T>
size_t myVector<T>::insertChecker(size_t currentAmount, int i){

        if(i < 0 || static_cast<size_t>(i) > currentAmount){
            throw out_of_range("You are trying to insert in an invalid ahh place. Latest Empty Spot: myVector[" + to_string(currentAmount) + "]");
        }
        return static_cast<size_t>(i);
    }
template <typename T>
size_t myVector<T>::rightSize(int x){

        if(x < 0){
            cout << "You tried to enter a negative value for a myVector size. I made it 10...just for you!" << endl;
            x =10;
        }
        if(x == 0){
            x = 10;
        }
        return static_cast<size_t>(x);
    }
template <typename T>
size_t myVector<T>::boundChecker(size_t currentAmount, int x){

        if(currentAmount == 0){
            throw out_of_range("BROTHER, there is NOTHING here.");
        }else if(x < 0 || static_cast<size_t>(x) >= currentAmount){
            throw out_of_range("Brother, you are trying to check the vector at an invalid index. Latest empty spot is: myVector[" + to_string(currentAmount) + "]");
        }
        return static_cast<size_t>(x);
    }

#endif