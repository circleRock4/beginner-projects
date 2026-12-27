#ifndef DATABASE_H
#define DATABASE_H

#include "user.h"
#include <functional> // for hashing
#include <ctime>
#include <random> // time() rand() pairing
#include <vector>
using std::ofstream;
using std::ifstream;
using std::ios;
class DataBase{
    private:
        string filename;
        ofstream writeFile;
        ifstream readFile;
    public:
        int userRegister(const string& fileName); // registers user.
        void readDataBase(const string& fileName); // reads the file
        void addToFile(User& container); 
};


#endif