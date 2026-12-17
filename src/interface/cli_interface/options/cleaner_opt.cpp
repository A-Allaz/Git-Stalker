#include <string>
#include <filesystem>
#include <vector>

#include <cli_utils/checker.hpp>
#include <repository/repository.hpp>
#include <utils/finder.hpp>
#include <utils/logger.hpp>
#include <storage/storage_handler.hpp>
#include <storage/cleaner.hpp>

using namespace std;
namespace fs=filesystem;

int drop(string repository_name){
    if(get_confirmation()){
        const fs::path origin_path = fs::absolute(repository_name).lexically_normal();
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