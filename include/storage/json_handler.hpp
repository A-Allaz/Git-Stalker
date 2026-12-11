#pragma once

#include <vector>

#include <nlohmann/json.hpp>

#include <file/file.hpp>
#include <function/function.hpp>
#include <repository/repository.hpp>
#include <mapping/mapped_type.hpp>

using json = nlohmann::json;

json function_to_json(Function& function);

json file_to_json(File& file);

json repository_to_json(Repository& repository);

json mapped_to_json(vector<MappedType> mapped_to_list);

Function* json_to_function(json json, File* file);

File* json_to_file(json json, Repository* repository);

Repository* json_to_repository(json json);
