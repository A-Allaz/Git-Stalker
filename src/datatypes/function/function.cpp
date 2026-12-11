#include <cstddef>
#include <string>

#include <file/file.hpp>
#include <function/function.hpp>
#include <repository/repository.hpp>

using namespace std;

Function::Function(File* file, string name, size_t starting_line, size_t ending_line){
    this->file = file;
    this->function_name = name;
    this->starting_line = starting_line;
    this->ending_line = ending_line;
};

Function::~Function(){
    // Theorically nothing to free, "File* file" is freed by the repo.
};
