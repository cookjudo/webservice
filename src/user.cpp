#include<iostream>
#include<string>
#include<stdexcept>

#include "user.h"

User::User(const httplib::Request& req, const bool create_new) {
    if (req.has_param("username") && req.has_param("password")) {
        username = req.get_param_value("username");
        password = req.get_param_value("password");
        pqxx::work txn(conn);
        if (create_new) {
            try {
                const auto user = txn.exec("INSERT INTO users (username, password) VALUES ($1, $2) ON CONFLICT (username) DO NOTHING RETURNING user_id;", pqxx::params(username, password));
                txn.commit();
                user_id = user[0]["user_id"].as<std::string>();
            } catch (const std::exception& e) {
                throw std::runtime_error("Failed to create new user.");
            }
        } else {
            const auto user = txn.exec("SELECT user_id FROM users WHERE username = ($1);", pqxx::params(username));
            txn.commit();
            if (!user.empty()) {
                if (checkPassword()) user_id = user[0]["user_id"].as<std::string>();
            } else {
                throw std::runtime_error("Username not found.");
            }
        }
    } else {
        throw std::runtime_error("Missing username or password.");
    }
}

User::User(const std::string session_id) {
    pqxx::work txn(conn);
    const auto user = txn.exec("SELECT sessions.user_id, users.username FROM sessions, users WHERE sessions.user_id = users.user_id AND session_id = ($1);", pqxx::params(session_id));
    txn.commit();
    if (!user.empty()) {
        user_id = user[0]["sessions.user_id"].as<std::string>();
        username = user[0]["users.username"].as<std::string>();
    } else {
        throw std::runtime_error("Session not found.");
    }
}

bool User::checkPassword() {
    pqxx::work txn(conn);
    const auto user = txn.exec("SELECT username, password FROM users WHERE username = ($1);", pqxx::params(username));
    if (!user.empty()) {
        if (username == user[0]["username"].as<std::string>() && password == user[0]["password"].as<std::string>()) {
            return true;
        } else {
            throw std::runtime_error("Wrong username or password.");
        }
    } else {
        throw std::runtime_error("User ID not found.");
    }
}