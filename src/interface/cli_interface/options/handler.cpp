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
#include <options/cleaner.hpp>

using namespace std;
namespace fs=filesystem;


int redirect_option(int argc, const char * argv[]){
//-------------------------------------------------------------------------------------------------
// Log Dumping option handling and Logfile initialization
//-------------------------------------------------------------------------------------------------

    // Handle --show-logs option
    for(int i = 1; i < argc; i++){
        if(string_view(argv[i]) == "--show-logs"){
            show_logs();

            return 0;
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
                return 1;
            }

            const int value = atoi(argv[i + 1]);
            
            if(value >= 0 && value < 3){
                verbose = value;
            } else {
                log("[ERROR] Invalid value for '--verbose'. Must be between 0 and 2");
                return 1;
            }

            break;
        }
    }

    // Handle other git-stalker's options
    for(int i = 1; i < argc; i++){
        if(string_view(argv[i]) == "--help" || string_view(argv[i]) == "-h"){
            print_help();

            return 0;
        }
        else if(string_view(argv[i]) == "--clean-logs"){
            if(get_confirmation()){
                clean_logs();
            } else {
                log ("Log cleaning canceled");
            }

            return 0;
        }
        else if(string_view(argv[i]) == "--get-target"){
            if(i > argc - 2){
                log("[ERROR] Must specify a target type (r=repository, F=file, f=function)");
                return 1;
            }
            else if(i > argc - 3){
                log("[ERROR] Must specify a target path");
                return 1;
            }
            
            return get_target(i, argc, argv);
        }
        else if(string_view(argv[i]) == "--drop"){
            if(i > argc -2){
                log("[ERROR] Must specify a repository");
                return 1;
            } else {
                drop(argv[i + 1]);

                return 0;
            }
        }
        else if(string_view(argv[i]) == "--drop-all"){
            if(get_confirmation()){
                clean_all_mappings();
            } else {
                log("Drop canceled");
            }
            
            
            return 0;
        } else {
            log(string{"[WARNING] Unknown option: "} + argv[i] + string{" will be ignored"});
        }
    }

    return 0;
}