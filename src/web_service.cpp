#include <iostream>
#include <string>
#include <pqxx/pqxx>

#include "httplib.h"

#include "web_service.h"
#include "user.h"
#include "session.h"
#include "files.h"

using namespace std;

std::string WebService::read(const std::string& filename) {
    std::ifstream file(filename);
    std:: ostringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

void WebService::signUp(const httplib::Request& req, httplib::Response& res) {
    User user(req, true);
    Files user_files(user.getUserID(), true);
    Session session(user.getUserID());
    res.set_header("Set-Cookie", "SESSION_ID=" + session.getSession() + "; Path=/; HttpOnly");
    res.set_redirect("/pages/files.html", 303);
}

void WebService::signIn(const httplib::Request& req, httplib::Response& res) {
    User user(req);
    Session session(user.getUserID());
    res.set_header("Set-Cookie", "SESSION_ID=" + session.getSession() + "; Path=/; HttpOnly");
    res.set_redirect("/pages/files.html", 303);
}

void WebService::listFiles(const httplib::Request& req, httplib::Response& res) {
    Session session(req);
    Files user_files(session.getUserID());

    std::list<std::string> flist = user_files.list_files();

    std::string str;
    str += "[";

    for (auto it = flist.begin(); it != flist.end(); ++it) {
        if (it != flist.begin()) {
            str += ", ";
        }
        str += "\"" + *it + "\"";
    }
    str += "]";

    res.set_content(str, "application/json");
}

void WebService::upload(const httplib::Request& req, httplib::Response& res) {
    Session session(req);
    Files user_files(session.getUserID());
    user_files.upload_file(req);
    res.set_redirect("/pages/files.html", 303);
}

void WebService::download(const httplib::Request& req, httplib::Response& res) {
    Session session(req);
    Files user_files(session.getUserID());
    if (!req.has_param("f")) {
        throw std::runtime_error("Missing filename parameter.");
    }
    const std::string filename = req.get_param_value("f");
    std::string filecontent = user_files.download_file(filename);
    res.set_header("Content-Disposition", "attachment; filename=\"" + filename + "\"");
    res.set_content(filecontent, "application/octet-stream");
}

void WebService::deleteFile(const httplib::Request& req, httplib::Response& res) {
    Session session(req);
    Files user_files(session.getUserID());
    if (!req.has_param("f")) {
        throw std::runtime_error("Missing filename parameter.");
    }
    const std::string filename = req.get_param_value("f");
    user_files.delete_file(filename);
    res.set_redirect("/pages/files.html", 303);
}

void WebService::signOut(const httplib::Request& req, httplib::Response& res) {
    Session session(req);
    session.deleteSession();
    res.set_header("Set-Cookie", "SESSION_ID=; Path=/; HttpOnly");
    res.set_redirect("/pages/home.html", 303);
}

void WebService::run() {
    pqxx::connection conn{"dbname=db user=user password=password hostaddr=127.0.0.1 port=5432"};
    pqxx::work txn(conn);
    txn.exec(read("database_schema_create.sql"));
    txn.commit();
    httplib::Server server;

    server.set_mount_point("/pages", "./pages");

    server.Post("/signup", (httplib::Server::Handler) std::bind(&WebService::signUp, this, std::placeholders::_1, std::placeholders::_2));
    server.Post("/signin", (httplib::Server::Handler) std::bind(&WebService::signIn, this, std::placeholders::_1, std::placeholders::_2));
    server.Get("/files", (httplib::Server::Handler) std::bind(&WebService::listFiles, this, std::placeholders::_1, std::placeholders::_2));
    server.Post("/upload", (httplib::Server::Handler) std::bind(&WebService::upload, this, std::placeholders::_1, std::placeholders::_2));
    server.Get("/download", (httplib::Server::Handler) std::bind(&WebService::download, this, std::placeholders::_1, std::placeholders::_2));
    server.Get("/delete", (httplib::Server::Handler) std::bind(&WebService::deleteFile, this, std::placeholders::_1, std::placeholders::_2));
    server.Get("/signout", (httplib::Server::Handler) std::bind(&WebService::signOut, this, std::placeholders::_1, std::placeholders::_2));

    server.listen("0.0.0.0", 3000);
}