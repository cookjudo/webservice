#ifndef __USER_H_
#define __USER_H_

#include <pqxx/pqxx>
#include "httplib.h"

class User {
    private:
        std::string username;
        std::string password;
        std::string user_id;
        pqxx::connection conn{"dbname=db user=user password=password hostaddr=127.0.0.1 port=5432"};
    public:
        User(const httplib::Request& req, const bool create_new = false);
        User(const std::string session_id);
        bool checkPassword();
        const std::string& getUserID() const {
            return user_id;
        }
};

#endif