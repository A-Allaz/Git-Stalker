#pragma once

#include <vector>
#include <iostream>
#include <filesystem>

#include <file/file.hpp>
#include <repository/repository.hpp>
#include <parser/typescript_parser/function_parser.hpp>

using namespace std;

vector<File*> parse_files(Repository* repository);
