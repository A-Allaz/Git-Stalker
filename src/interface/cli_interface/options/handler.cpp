#include <options/handler.hpp>

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <streambuf>
#include <string>
#include <string_view>
#include <vector>

#include <storage/storage_handler.hpp>
#include <storage/cleaner.hpp>
#include <utils/logger.hpp>
#include <cli_utils/checker.hpp>
#include <options/logs_manager.hpp>
#include <options/helper.hpp>
#include <options/getter.hpp>
#include <options/cleaner_opt.hpp>

using namespace std;
namespace fs=filesystem;

// Retrun values
// 0: Head-mode option like '--verbose', potentially continue afterwards
// 1: Head-less-mode, stops afterwards
// 2: Error
int redirect_option(int argc, const char * argv[]){
    int return_value = 0;
//-------------------------------------------------------------------------------------------------
// Log Dumping option handling and Logfile initialization
//-------------------------------------------------------------------------------------------------

    // Handle --show-logs option
    for(int i = 1; i < argc; i++){
        if(string_view(argv[i]) == "--show-logs"){
            show_logs();

            return_value = 1;
        }
    }

//-------------------------------------------------------------------------------------------------
// No-Head mode & Options of Git-Stalker
//-------------------------------------------------------------------------------------------------

    // Handle --verbose option
    for(int i = 1; i < argc; i++){
        if(string_view(argv[i]) == "--verbose"){
            if(i > argc - 2){
                log("[ERROR] Value must be provided for verbose");
                return 2;
            }

            const int value = atoi(argv[i + 1]);
            
            if(value >= 0 && value < 3){
                verbose = value;
            } else {
                log("[ERROR] Invalid value for '--verbose'. Must be between 0 and 2");
                return 2;
            }

            break;
        }
    }

    // Handle other git-stalker's options
    for(int i = 1; i < argc; i++){
        if(string_view(argv[i]) == "--help" || string_view(argv[i]) == "-h"){
            print_help();

            return 1;
        }
        else if(string_view(argv[i]) == "--clean-logs"){
            if(get_confirmation()){
                clean_logs();
            } else {
                log ("Log cleaning canceled");
            }

            return_value = 1;
        }
        else if(string_view(argv[i]) == "--get-target"){
            if(i > argc - 2){
                log("[ERROR] Must specify a target type (r=repository, F=file, f=function)");
                return 2;
            }
            else if(i > argc - 3){
                log("[ERROR] Must specify a target path");
                return 2;
            }
            
            return get_target(i, argc, argv);
        }
        else if(string_view(argv[i]) == "--drop"){
            if(i > argc -2){
                log("[ERROR] Must specify a repository");
                return 2;
            } else {
                drop(argv[i + 1]);

                return_value = 1;
            }
        }
        else if(string_view(argv[i]) == "--drop-all"){
            if(get_confirmation()){
                clean_all_mappings();
            } else {
                log("Drop canceled");
            }
            
            return_value = 1;
        } else {
            log(string{"[WARNING] Unknown option: "} + argv[i] + string{" will be ignored"});
        }
    }

    return return_value;
}