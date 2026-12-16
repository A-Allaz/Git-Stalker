#include <iostream>
#include <filesystem>

#include <repository/repository.hpp>
#include <function/function.hpp>
#include <file/file.hpp>
#include <utils/finder.hpp>
#include <utils/logger.hpp>
#include <storage/get_handler.hpp>

using namespace std;
namespace fs=filesystem;

int get_target(int i, int argc, const char * argv[]){
    if(string_view(argv[i + 1]) == "r"){ // Repository
        const fs::path origin_path = fs::absolute(argv[i + 2]).lexically_normal();
        string target_output = get_repository_target(origin_path);

        if(target_output == "NULL"){
            cout << "Did not found any mapping target for " << argv[i + 2] << endl;
        } else {
            cout << argv[i + 2] << " is mapped to:" << endl;
            cout << "\t" << target_output << endl;
        }
    }
    else if(string_view(argv[i + 1]) == "F"){ // File
        const fs::path origin_path = fs::absolute(argv[i + 2]).lexically_normal();
        const vector<string> targets = get_file_target(origin_path.string());

        if(!targets.size()){
            cout << "Did not found any mapping target for " << argv[i + 2] << endl;
        } else {
            cout << argv[i + 2] << " is mapped to:" << endl;

            for(const auto& target: targets){
                cout << "\t" << target << endl;
            }
        }
    }
    else if(string_view(argv[i + 1]) == "f"){ // Function
        if(i > argc - 4){
            log("[ERROR] Must specify a target function name");
            
            return 1;
        }

        const fs::path origin_file_path = fs::absolute(argv[i + 2]).lexically_normal();
        const string origin_function_name = argv[i + 3];

        const vector<string> targets = get_function_target(origin_file_path.string(), origin_function_name);

        if(!targets.size()){
            cout << "Did not found any mapping target for " << argv[i + 3] << " at " << argv[i + 2] << endl;
        } else {
            cout << argv[i + 3] << " is mapped to:" << endl;

            for(const auto& target: targets){
                cout << "\t" << target << endl;
            }
        }
    } else {
        log("[ERROR] Invalid target type. Must be 'r', 'F' or 'f'");
        return 1;
    }

    return 0;
}