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
#include <options/handler.hpp>
#include <utils/finder.hpp>
#include <file/file.hpp>
#include <repository/repository.hpp>

using namespace std;
namespace fs = filesystem;

int main(int argc, const char * argv[]){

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

    int return_value = redirect_option(argc, argv);
    if(return_value){ // if != 0 -> stop program here
        return (return_value - 1); // Gives 0 if no error, 1 otherwise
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
