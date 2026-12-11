#include <ostream>
#include <string>

#include <file/file.hpp>
#include <function/function.hpp>

using namespace std;

File::File(string name, Repository* repository){
    this->file_name = name;
    this->repository = repository;
};

File::~File(){
    if(this->get_function_list_length()){
        for(auto function: this->function_list){
            delete function;
        }
    }
};

ostream& operator<<(ostream& os, File* file) {
    os << file->get_name();

    return os;
};
