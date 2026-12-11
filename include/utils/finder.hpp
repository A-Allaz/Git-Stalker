#pragma once

#include <string>
#include <vector>

#include <file/file.hpp>
#include <function/function.hpp>
#include <repository/repository.hpp>

using namespace std;

Repository* find_repository_by_name(vector<Repository*> repositories, string name);

Repository* find_repository_by_location(vector<Repository*> repositories, string location);

File* find_file_by_name(vector<File*> files, string name);

Function* find_function_by_name(vector<Function*> functions, string name);
