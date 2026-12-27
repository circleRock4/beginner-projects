# What I learned from my generic "myVector" implementation:

## RAW UNINITIALIZED MEMORY
The first thing I want to note is that there is a specific way to allocate memory within the constructor.
I could do something like:
    *(assuming data is a T ptr within myVector)*
```cpp
    data = new T[size];
```
The thing with this is that it, yes, it allocated memory for T, size amount of, "things," but it also
calls the T constructor for all those things. So, not only is memory allocated, but the T constructor
is called size times as well. There's a way to allocate memory without actually calling the constructor:
    *(assuming there is a T ptr within data)*
```cpp
    T* data;

    void* raw = ::operator new(sizeof(T) * size);
    data = static_cast<T*>(raw);
```
"::operator new" is NOT the same as "new", as ::operator new is used to simply allocate memory WITHOUT
calling any constructor. The last c++ line makes data point to that new allocated memory block, which is
within raw, which had to be converted to a T ptr. To actually call a constructor within a slot inside of
this memory block, use:
    *(new (where) type(argument)) and that type(argument) is just a constructor*
```cpp
    new (&data[i]) T(argument);
```
This c++ line actually creates a T object within a slot inside the newly allocated memory block that
data points to. It does this by calling the constructor T(argument), so it could just be T(), or T(4),
or T(myVector). The argument is obviously dependent on what the object T is. This also means that
T(argument) could be referencing a copy constructor or move constructor with T(std::move(old_data[i])).
The point of RAW UNITIALIZED MEMORY is so that we can CONTROL each object's lifetime by separating 
"having memory" from "having objects." It can also be wasteful to have unused objects. Keep in mind,
that T's constructor gets used, not necessarily the myVector's, unless it's a myVector of myVectors.

## MOVE CONSTRUCTOR VS COPY CONSTRUCTOR VS MOVE ASSIGNMENT VS COPY ASSIGNMENT
This is something I didn't really pay attention to when I took Data Structures, but it's this:
    *copy constructor*
```cpp
    myVector b = a;
    myVector(const myVector& other){}
```
Let's say we have two object, b and a. If b does NOT already exist, then the copy constructor will be
called. The copy constructor will reference an object of the same class, it'll be const, since we won't
be modifying it. Why pass a reference within the parameter? Well, the point is really because if we pass
a value, well a copy of other is made for the scope of the copy constructor. Then another object will be 
made "in the image of" other, and b will be assigned to the newly constructed object. If we pass a
reference, a copy won't be made just for the scope of the copy constructor. Without reference: other + 
copy of other + newly constructed object. *other can also be seen as a.* With reference: other +
newly constructed object. It seems small, but something worth considering. 
    *copy assignment*
```cpp
    b = a;
    myVector& operator=(const myVector& other){}
```
This is copy assignment. Think of it as a function for the literal operator "=", and so this isn't a 
constructor. The parameter is the same for the same reasons. The thing that you NEED to know, is that
this will be called when b ALREADY EXISTS, so nothing is newly constructed. Thus, that's why myVector is
returned, specifically a reference for basically the same reason as to why we pass a reference into it.
Since b already exists, it'll be cleared and whatever is within other will be copied and assigned into b.
b is "this", the object itself calling it's own copy assignment function, and thus, at the end of this
function, "*this" is returned, which "this" a pointer to itself. The reason the return type
is a reference is because *this (which is an object, as it's dereferenced) will be copied. If the return
type is NOT a reference, it's kinda stupid since we can just return the already changed b, rather 
than changing it, then making an unecessary temporary copy to return it.
    *move constructor*
```cpp
    myVector b = std::move(a);
    myVector(myVector&& other){}
```
The same thing about copy constructor/assignment applies to move, the move constructor is called if b does
NOT already exist. The "std::move" also let's the compiler know that we would like to use one of the move's.