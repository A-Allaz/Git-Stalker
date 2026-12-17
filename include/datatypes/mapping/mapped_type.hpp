#pragma once

#include <variant>

using namespace std;

class File;
class Function;

using MappedType = variant<Function*, File*>;
