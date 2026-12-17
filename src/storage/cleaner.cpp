#include <storage/cleaner.hpp>
#include <utils/logger.hpp>

void clean_mapping(Repository* repository){
    log("Deleting all mappings linked to " + repository->get_name());

    string user = getenv("USERNAME") ? getenv("USERNAME") : getenv("USER");
    const fs::path root_dir = fs::path("/home/") / user;
    const fs::path storage = root_dir / ".gitstalker/gitstalker_mappings";

    const std::string prefix = repository->get_name();

    if (!prefix.empty() && fs::is_directory(storage)) {
        for (const auto& entry : fs::directory_iterator(storage)) {
            const auto filename = entry.path().filename().string();

            if (entry.is_regular_file() && filename.compare(0, prefix.size(), prefix) == 0) {
                fs::remove(entry.path());
            }
        }
    }

    repository->set_mapped_to(nullptr);

    return;
}

void clean_all_mappings(){
    log("Deleting all mappings");

    string user = getenv("USERNAME") ? getenv("USERNAME") : getenv("USER");
    const fs::path root_dir = fs::path("/home/") / user;
    const fs::path storage = root_dir / ".gitstalker/gitstalker_mappings";

    fs::remove_all(storage);

    return;
}
