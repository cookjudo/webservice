#include <iostream>
#include <fstream>
#include <string>
#include <list>
#include <filesystem>
#include <stdexcept>
#include <dirent.h>

#include "files.h"

Files::Files(const std::string user_id, const bool create_new)
:   user_id(user_id) {
    if (create_new) {
        std::filesystem::create_directory("./userimages/" + user_id);
    }
}

std::list<std::string> Files::list_files() {
    std::list<std::string> flist;
    const std::string userDirPath = "./userimages/" + user_id;
    DIR *dir = opendir(userDirPath.c_str());
    if (dir == NULL) {
        throw std::runtime_error("Failed to open user dir.");
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] == '.' &&
           (entry->d_name[1] == '\0' || (entry->d_name[1] == '.' && entry->d_name[2] == '\0'))) {
            continue;
        }
        flist.push_back(entry->d_name);
    }

    closedir(dir);

    return flist;
}

void Files::upload_file(const httplib::Request& req) {
    if (!req.has_file("uploaded_file")) {
        throw std::runtime_error("No file uploaded.");
    }
    bool overwrite = req.has_file("overwrite");
    const auto& file = req.get_file_value("uploaded_file");
    std::filesystem::path p = file.filename;
    if (p.filename().string() != file.filename) throw std::runtime_error("Relative paths not allowed.");
    const std::string fpath = "./userimages/" + user_id + "/" + file.filename;
    if (std::filesystem::exists(fpath) && !overwrite) throw std::runtime_error("File with same name exists.");
    std::ofstream ofs(fpath, std::ios::binary);
    ofs.write(file.content.data(), file.content.size());
    ofs.close();
}

std::string Files::download_file(const std::string& fname) {
    std::filesystem::path p = fname;
    std::ifstream file("./userimages/" + user_id + "/" + p.filename().string(), std::ios::binary | std::ios::ate);
    if (!file) throw std::runtime_error("Failed to get file.");

    std::streamsize size = file.tellg();
    if (size < 0) throw std::runtime_error("File has no content.");

    file.seekg(0, std::ios::beg);

    std::string content(size, '\0');
    if (!file.read(&content[0], size)) {
        throw std::runtime_error("Failed to read.");
    }

    return content;
}

void Files::update_file() {

}

void Files::delete_file(const std::string& fname) {
    std::filesystem::path p = fname;
    if (p.filename().string() != fname) throw std::runtime_error("Relative paths not allowed.");
    std::filesystem::path file_path = "./userimages/" + user_id + "/" + fname;

    try {
        if (!std::filesystem::remove(file_path)) {
            throw std::runtime_error("File not found.");
        }
    } catch (const std::filesystem::filesystem_error& e) {
        throw std::runtime_error(std::string("Error: ") + e.what());
    }
}