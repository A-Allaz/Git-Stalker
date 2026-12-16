#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <streambuf>
#include <string>
#include <string_view>
#include <vector>

#include <ftxui/component/app.hpp>

#include <typescript_parser/repository_parser.hpp>
#include <typescript_parser/file_parser.hpp>
#include <typescript_parser/function_parser.hpp>
#include <tui_selectors/repository_selector.hpp>
#include <tui_selectors/mapping_selector.hpp>
#include <storage/get_handler.hpp>
#include <storage/storage_handler.hpp>
#include <storage/cleaner.hpp>
#include <utils/logger.hpp>
#include <cli_utils/checker.hpp>
#include <utils/finder.hpp>
#include <file/file.hpp>
#include <repository/repository.hpp>

using namespace std;
namespace fs = filesystem;

int main(int argc, const char * argv[]){
//-------------------------------------------------------------------------------------------------
// Log Dumping option handling and Logfile initialization
//-------------------------------------------------------------------------------------------------

    // Handle --show-logs option
    for(int i = 1; i < argc; i++){
        if(string_view(argv[i]) == "--show-logs"){
            fs::path latest_logs = get_latest_log_file();

            print_logs(latest_logs);

            return 0;
        }
    }

    // Log file initialization
    const ofstream logfile = init_logfile();
    streambuf* std_cerr = cerr.rdbuf(logfile.rdbuf());
    
    // Implement auto-dump on exit for warnings and errors.
    struct LogCleanup {
       streambuf* original_buffer;

       ~LogCleanup() noexcept {
           try {
               cerr.flush();
           } catch (...) {
               // Still restore cerr if flushing fails.
           }

           cerr.rdbuf(this->original_buffer);

           try {
               fs::path logs = get_latest_log_file();
               dump_logs(logs);
           } catch (...) {
               // Do not let log-dumping failures escape during cleanup.
           }
       }
   };

   LogCleanup log_cleanup{std_cerr};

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
            cout << endl << "Welcome to the helper for [Git-Stalker]. You will find the available flags and their description as well as some usage examples for [Git-Stalker]" << endl << endl;
            cout << "\t--get-target\t" << "[r/F/f] [<origin>] Gives the mapping target of the <origin> repository (r), file (F) or function (f). "<< endl;
            cout << "\t            \t" << "Repository take the relative access path to the origin." << endl;
            cout << "\t            \t" << "File, the relative path to the origin file." << endl;
            cout << "\t            \t" << "Function takes the file path and origin function name." << endl;
            cout << "\t--help, -h  \t" << "Displays this helper." << endl;
            cout << "\t--verbose X \t" << "Set the verbosity for the logs. X must be between 0 and 2." << endl;
            cout << "\t--clean-logs\t" << "Clean the logs created by Git-Stalker" << endl;
            cout << "\t--drop      \t" << "[<repo>] Delete the current mappings of 'repo'." << endl;
            cout << "\t--drop-all  \t" << "Drop all the mappings saved on the machine." << endl;

            return 0;
        }
        else if(string_view(argv[i]) == "--clean-logs"){
            clean_logs();

            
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
        else if(string_view(argv[i]) == "--drop"){
            if(i > argc -2){
                log("[ERROR] Must specify a repository");
                return 1;
            } else {
                if(get_confirmation()){
                    const fs::path origin_path = fs::absolute(argv[i + 1]).lexically_normal();
                    vector<Repository*> available_repositories = retrieve_data();

                    Repository* origin = find_repository_by_location(available_repositories, origin_path);

                    if(!origin){
                        log("[WARNING] Repository " + origin_path.string() + " was not found in memory system");
                        
                        return 1;
                    }

                    clean_mapping(origin);
                } else {
                    log("Drop canceled");
                }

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

//-------------------------------------------------------------------------------------------------
// TUI mode of Git-Stalker
//-------------------------------------------------------------------------------------------------

    // Init the log file and overwrite the std::cerr to it
    string user = getenv("USERNAME") ? getenv("USERNAME") : getenv("USER");
    fs::path root_dir = fs::path("/home/") / user;

    fs::create_directories(root_dir / ".gitstalker");

    // Search for available repositories
    vector<Repository*> available_repositories = parse_repositories();
    vector<Repository*> loaded_repositories = {};

    if(!(fs::create_directories(root_dir / ".gitstalker/gitstalker_mappings"))){
        // Stored mapping should exist
    
        // Retrieve & load saved repositories
        vector<Repository*> loaded_repositories = retrieve_data();
        load_repositories(available_repositories, loaded_repositories);
    }

    ftxui::App screen = ftxui::App::Fullscreen();
    int map_return_code = 0;

    do{
        // Init repositories & selectors lists
        vector<vector<Repository*>> repo_list = {available_repositories, available_repositories};
        vector<int> selectors;
        for(size_t i = 0; i < repo_list.size(); i++) {
            selectors.push_back(0);
        }

        // TUI repository selector
        vector<Repository*> selected_repositories = select_repositories(repo_list, screen, selectors);
        
        // Only parse the files and functions for the selected repositories
        for(auto& repository: selected_repositories){
            vector<File*> files = parse_files(repository);
            repository->set_file_list(files);
        }
        
        // TUI mapper for selected repositories
        map_return_code = map_file_and_functions(selected_repositories[0], selected_repositories[1], screen);
        
        save_repositories(selected_repositories);
    } while(map_return_code);

    // Files and functions are handled inside the repository destructor
    for(auto repository: available_repositories){
        delete repository;
    }

    return 0;
};
