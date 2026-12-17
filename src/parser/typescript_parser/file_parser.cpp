#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>

#include <parser/typescript_parser/file_parser.hpp>
#include <utils/finder.hpp>
#include <repository/repository.hpp>
#include <utils/logger.hpp>
#include <parser/typescript_parser/function_parser.hpp>

using namespace std;
namespace fs = filesystem;

vector<File*> parse_files(Repository* repository){
    vector<File*> files;
    fs::path root_dir = fs::path("/home") / (getenv("USERNAME") ? getenv("USERNAME") : getenv("USER"));
    fs::path root = root_dir / repository->get_name();

    for(auto iter = fs::recursive_directory_iterator(root); iter != fs::recursive_directory_iterator();){
        const string file_path = iter->path().string();
        const string entry_name = iter->path().filename().string();
        const string extension = iter->path().extension().string();
        const string relative_path = "/" + iter->path().lexically_relative(root).generic_string() + "/";
        if(
            relative_path.find("/node_modules/") != string::npos ||
            relative_path.find("/.git/") != string::npos ||
            relative_path.find("/dist/") != string::npos ||
            relative_path.find("/build/") != string::npos ||
            relative_path.find("/.cache/") != string::npos ||
            relative_path.find("/coverage/") != string::npos ||
            relative_path.find("/.vscode/") != string::npos ||
            relative_path.find("/.claude/") != string::npos ||
            relative_path.find("/.agents/") != string::npos ||
            relative_path.find("/.ansible/collections/") != string::npos ||
            relative_path.find("/__pycache__/") != string::npos ||
            relative_path.find("/.venv/") != string::npos ||
            relative_path.find("/.idea/") != string::npos ||
            entry_name == ".gitignore" ||
            entry_name == "package-lock.json" ||
            entry_name == "pnpm-lock.yaml" ||
            entry_name == ".env" ||
            entry_name == ".env.local" ||
            entry_name == "yarn.lock" ||
            entry_name == ".gitattributes" ||
            entry_name == ".gitkeep" ||
            entry_name == "CLAUDE.md" ||
            entry_name == "AGENTS.md" ||
            entry_name == "flake.lock" ||
            entry_name == "Pipfile.lock" ||
            entry_name == "id_ed25519" ||
            entry_name == "id_rsa" ||
            entry_name == "id_ecdsa" ||
            entry_name == "id_dsa" ||
            extension == ".log" ||
            extension == ".tsbuildinfo" ||
            extension == ".pyc" ||
            extension == ".swp" ||
            extension == ".pem" ||
            extension == ".key" ||
            extension == ".tfstate" ||
            extension == ".code-workspace" ||
            extension == ".p12" ||
            extension == ".pfx" ||
            (entry_name.size() >= 15 && entry_name.compare(entry_name.size() - 15, 15, ".tfstate.backup") == 0) ||
            (!entry_name.empty() && entry_name.back() == '~')
        ){
            // Ignore the current file
            if(iter->is_directory()){
                iter.disable_recursion_pending();
            }
            ++iter;
            continue;
        } else if(
            // parse functions in the current file
            iter->is_regular_file() &&
            extension == ".ts" &&
            iter->path().stem().extension() != ".d" &&
            iter->path().stem().extension() != ".test"
        ){
            File* file = new File(file_path, repository);
            File* tmp = find_file_by_name(repository->get_file_list(), file->get_name());

            if(tmp == nullptr){
                // File does not exist in prior parsing, add it to the list.
                if(verbose > 0)
                    log("File " + file_path + " does not exist in prior parsing, adding it to the repository.");

                files.push_back(file);
            } else {
                // File exist from prior parsing, just put it back.
                if(verbose > 0)
                    log("File " + file_path + " does exist in prior parsing, no changes done.");

                files.push_back(tmp);

                delete file;
                file = tmp;
            }

            // Parse the file functions
            visit_file(*file, file_path);
        } else {
            // Keep file but no parsing of its functions as no parser is implementd yet
            File* file = new File(file_path, repository);
            File* tmp = find_file_by_name(repository->get_file_list(), file->get_name());

            if(tmp == nullptr){
                // File does not exist in prior parsing, add it to the list.
                if(verbose > 0)
                    log("File " + file_path + " does not exist in prior parsing, adding it to the repository.");

                files.push_back(file);
            } else {
                // File exist from prior parsing, just put it back.
                if(verbose > 0)
                    log("File " + file_path + " does exist in prior parsing, no changes done.");

                files.push_back(tmp);

                delete file;
                file = tmp;
            }
        }

        iter++;
    }

    return files;
}
