#ifndef __WEBSERVICE_H_
#define __WEBSERVICE_H_

#include "httplib.h"

class WebService {
    private:
        std::string read(const std::string& filename);
        void signUp(const httplib::Request& req, httplib::Response& res);
        void signIn(const httplib::Request& req, httplib::Response& res);
        void listFiles(const httplib::Request& req, httplib::Response& res);
        void upload(const httplib::Request& req, httplib::Response& res);
        void download(const httplib::Request& req, httplib::Response& res);
        void deleteFile(const httplib::Request& req, httplib::Response& res);
        void signOut(const httplib::Request& req, httplib::Response& res);
    public:
        void run();
};

#endif