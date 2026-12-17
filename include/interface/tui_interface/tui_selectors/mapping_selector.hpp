#pragma once

#include <iostream>
#include <string>
#include <vector>

#include <ftxui/component/app.hpp>                // for App
#include <ftxui/component/captured_mouse.hpp>     // for ftxui
#include <ftxui/component/component.hpp>          // for Menu
#include <ftxui/component/component_options.hpp>  // for MenuOption
#include <ftxui/dom/elements.hpp>                 // for hbox

#include <file/file.hpp>
#include <function/function.hpp>
#include <repository/repository.hpp>
#include <utils/finder.hpp>
#include <mapper/mapper.hpp>

using namespace std;

vector<string> function_selector(vector<Function*> functions);

vector<ftxui::Component> file_selector(vector<File*> files, int &selected_function);

int map_file_and_functions(Repository* origin, Repository* target, ftxui::App &screen);
