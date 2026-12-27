#ifndef __SESSION_H_
#define __SESSION_H_

#include <pqxx/pqxx>
#include <chrono>
#include "httplib.h"

class Session {
    private:
        std::string user_id;
        std::string session_id;
        double creation_timestamp;
        const double time_to_live_minutes;
        pqxx::connection conn{"dbname=db user=user password=password hostaddr=127.0.0.1 port=5432"};
    public:
        Session(const std::string user_id, const double exp_time = 60);
        Session(const httplib::Request& req, const double exp_time = 60);
        bool checkIfExp();
        void deleteSession();
        const std::string& getSession() const {
            return session_id;
        }
        const std::string& getUserID() const {
            return user_id;
        }
};

#endif