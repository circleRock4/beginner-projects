#ifndef TEST_VECTOR_H
#define TEST_VECTOR_H

/* 

The real reason this exists is because I learned that the compiler
won't actually see test_vector.cpp when it compiles main, because compile -> link -> executable
This means
that the return type has to be stated in main, since it won't be declared.
Linking them does make test_vector work, but linking only happens after 
compilation, so if I don't want to write VOID test_vector() in main, then 
this h file is necessary to let the compiler know what the hell
test_vector is. When the files are linked, AFTER compilation, yes
test_vector() will be defined there from test_vector.o post compilation.

*/

void test_vector();

#endif