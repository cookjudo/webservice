#include <iostream>
#include <string>
#include <stdexcept>

#include "session.h"

Session::Session(const std::string user_id, const double exp_time)
:   user_id(user_id), time_to_live_minutes(exp_time) {
    pqxx::work txn(conn);
    const auto session = txn.exec("INSERT INTO sessions (user_id) VALUES ($1) RETURNING session_id, EXTRACT(EPOCH FROM creation_timestamp)/60.0 AS elapsed_minutes;", pqxx::params{user_id});
    txn.commit();
    session_id = session[0]["session_id"].as<std::string>();
    creation_timestamp = session[0]["elapsed_minutes"].as<double>();
}

Session::Session(const httplib::Request& req, const double exp_time)
:  time_to_live_minutes(exp_time) {
    pqxx::work txn(conn);
    if (req.has_header("Cookie")) {
        std::string cookie_header = req.get_header_value("Cookie");
        std::string target = "SESSION_ID=";
        size_t start = cookie_header.find(target);
        if (start != std::string::npos) {
            start += target.length();
            size_t end = cookie_header.find(';', start);
            session_id = cookie_header.substr(start, end - start);
        }
    }
    const auto session = txn.exec("SELECT user_id, EXTRACT(EPOCH FROM creation_timestamp)/60.0 AS elapsed_minutes FROM sessions WHERE session_id = ($1);", pqxx::params{session_id});
    txn.commit();
    if (!session.empty()) {
        user_id = session[0]["user_id"].as<std::string>();
        creation_timestamp = session[0]["elapsed_minutes"].as<double>();
    } else {
        throw std::runtime_error("Invalid session id.");
    }

    if(checkIfExp()) {
        deleteSession();
        throw std::runtime_error("Session expired.");
    }
}

bool Session::checkIfExp() {
    using double_minutes = std::chrono::duration<double, std::chrono::minutes::period>;

    auto now = std::chrono::system_clock::now();
    double epoch_minutes = double_minutes(now.time_since_epoch()).count();

    double targetTime = creation_timestamp + time_to_live_minutes;
    return epoch_minutes > targetTime;
}

void Session::deleteSession() {
    pqxx::work txn(conn);
    txn.exec("DELETE FROM sessions WHERE session_id = ($1)", pqxx::params{session_id});
    txn.commit();
}