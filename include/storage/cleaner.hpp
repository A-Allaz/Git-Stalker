#pragma once

#include <repository/repository.hpp>

vector<Repository*> retrieve_data();

void clean_mapping(Repository* repository);

void clean_all_mappings();