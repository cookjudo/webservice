#ifndef __FILES_H_
#define __FILES_H_

#include <pqxx/pqxx>
#include "httplib.h"

class Files {
    private:
        const std::string user_id;
    public:
        Files(const std::string user_id, const bool create_new = false);
        std::list<std::string> list_files();
        void upload_file(const httplib::Request& req);
        std::string download_file(const std::string& fname);
        void update_file();
        void delete_file(const std::string& fname);
};

#endif