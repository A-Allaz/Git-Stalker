#include <filesystem>

#include <utils/logger.hpp>

namespace fs=filesystem;

void show_logs(){
    fs::path latest_logs = get_latest_log_file();

    print_logs(latest_logs);

    return;
}
