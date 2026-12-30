#ifndef __WEBSERVICE_TEST_H_
#define __WEBSERVICE_TEST_H_

#include <cppunit/extensions/HelperMacros.h>
#include <cppunit/ui/text/TestRunner.h>

#include "web_service.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <unistd.h>
#include <nlohmann/json.hpp>

class WebServiceTest : public CppUnit::TestFixture {
    CPPUNIT_TEST_SUITE(WebServiceTest);
    CPPUNIT_TEST(testWebService);
    CPPUNIT_TEST_SUITE_END();

private:
    void checkFiles(httplib::Client& cli, httplib::Headers& headers, const std::vector<std::string>& expected) {
            if (auto res = cli.Get("/files", headers)) {
                    CPPUNIT_ASSERT_EQUAL(200, res->status);
                    try {
                        nlohmann::json data = nlohmann::json::parse(res->body);
                        std::vector<std::string> flist = data.get<std::vector<std::string>>();
                        CPPUNIT_ASSERT(flist == expected);
                    } catch (const nlohmann::json::parse_error& e) {
                        std::cerr << "JSON parse error: " << e.what() << std::endl;
                    }
                } else {
                    CPPUNIT_FAIL("Request failed: " + httplib::to_string(res.error()));
                }
    }

public:
    std::string read(const std::string& filename) {
          std::ifstream file(filename);
          std:: ostringstream buffer;
          buffer << file.rdbuf();
          return buffer.str();
    }

    void setUp() override {
        pqxx::connection conn("dbname=db user=user password=password hostaddr=127.0.0.1 port=5432");
        pqxx::work txn(conn);

        txn.exec(read("database_schema_create.sql"));
        txn.commit();
    }

    void tearDown() override {
        pqxx::connection conn("dbname=db user=user password=password hostaddr=127.0.0.1 port=5432");
        pqxx::work txn(conn);

        txn.exec(read("database_schema_cleanup.sql"));
        txn.commit();
    }

    void testWebService() {
        pid_t pid = fork();
        if(pid == 0) {
            WebService ser;
            ser.run();
        } else {
            sleep(2);
            httplib::Client cli("http://localhost:3000");
            httplib::Params params{
                {"username", "abc"},
                {"password", "123"}
            };
            std::string session_id;
            if (auto res = cli.Post("/signup", params)) {
                CPPUNIT_ASSERT_EQUAL(200, res->status);
                if (res->has_header("Set-Cookie")) {
                    std::string cookie_header = res->get_header_value("Set-Cookie");
                    std::string target = "SESSION_ID=";
                    size_t start = cookie_header.find(target);
                    if (start != std::string::npos) {
                        start += target.length();
                        size_t end = cookie_header.find(';', start);
                        session_id = cookie_header.substr(start, end - start);
                    }
                }
                CPPUNIT_ASSERT_EQUAL(false, session_id.empty());
            } else {
                CPPUNIT_FAIL("Sign up failed.");
            }
            std::string header = "SESSION_ID="+session_id+";";
            httplib::Headers headers = {
                { "Cookie", header }
            };

            const httplib::MultipartFormData data = { "uploaded_file", "abcd", "abcd.txt", "text/plain" };
            const httplib::MultipartFormDataItems items = {data};
            if (auto res = cli.Post("/upload", headers, items)) {
                CPPUNIT_ASSERT_EQUAL(200, res->status);
            } else {
                auto err = res.error();
                CPPUNIT_FAIL(httplib::to_string(err));
            }

            const httplib::MultipartFormData data3 = { "uploaded_file", "abcde", "abcde.txt", "text/plain" };
            const httplib::MultipartFormDataItems items3 = {data3};
            if (auto res = cli.Post("/upload", headers, items3)) {
                CPPUNIT_ASSERT_EQUAL(200, res->status);
            } else {
                auto err = res.error();
                CPPUNIT_FAIL(httplib::to_string(err));
            }

            std::vector<std::string> expected = {"abcd.txt", "abcde.txt"};
            checkFiles(cli, headers, expected);

            const httplib::MultipartFormData data4 = { "uploaded_file", "ZYX", "abcde.txt", "text/plain" };
            const httplib::MultipartFormData data5 = { "overwrite", "true", "", "" };
            const httplib::MultipartFormDataItems items4 = {data4, data5};
            if (auto res = cli.Post("/upload", headers, items4)) {
                CPPUNIT_ASSERT_EQUAL(200, res->status);
            } else {
                auto err = res.error();
                CPPUNIT_FAIL(httplib::to_string(err));
            }

            std::vector<std::string> expected3 = {"abcd.txt", "abcde.txt"};
            checkFiles(cli, headers, expected3);

            if (auto res = cli.Get("/download?f=abcde.txt", headers)) {
                CPPUNIT_ASSERT_EQUAL(200, res->status);
                CPPUNIT_ASSERT_EQUAL(std::string("ZYX"), std::string(res->body.data()));
            }

            const httplib::MultipartFormData data2 = { "uploaded_file", "abcd", "../../abcd.txt", "text/plain" };
            const httplib::MultipartFormDataItems items2 = {data2};
            if (auto res = cli.Post("/upload", headers, items2)) {
                CPPUNIT_ASSERT_EQUAL(500, res->status);
            } else {
                auto err = res.error();
                CPPUNIT_FAIL(httplib::to_string(err));
            }

            if (auto res = cli.Get("/download?f=abcd.txt", headers)) {
                CPPUNIT_ASSERT_EQUAL(200, res->status);
                CPPUNIT_ASSERT_EQUAL(std::string("abcd"), std::string(res->body.data()));
            }

            if (auto res = cli.Get("/download?f=../../Makefile", headers)) {
                CPPUNIT_ASSERT_EQUAL(500, res->status);
            }

            if (auto res = cli.Get("/delete?f=abcd.txt", headers)) {
                CPPUNIT_ASSERT_EQUAL(200, res->status);
            }

            std::vector<std::string> expected2 = { "abcde.txt"};
            checkFiles(cli, headers, expected2);

            if (auto res = cli.Get("/delete?f=../../Makefile", headers)) {
                CPPUNIT_ASSERT_EQUAL(500, res->status);
            }

            if (auto res = cli.Get("/signout", headers)) {
                CPPUNIT_ASSERT_EQUAL(200, res->status);
                std::string session_id;
                if (res->has_header("Set-Cookie")) {
                    std::string cookie_header = res->get_header_value("Set-Cookie");
                    std::string target = "SESSION_ID=";
                    size_t start = cookie_header.find(target);
                    if (start != std::string::npos) {
                        start += target.length();
                        size_t end = cookie_header.find(';', start);
                        session_id = cookie_header.substr(start, end - start);
                    }
                }
                CPPUNIT_ASSERT_EQUAL(true, session_id.empty());
            } else {
                CPPUNIT_FAIL("Sign out failed.");
            }
            if (auto res = cli.Post("/signin", params)) {
                CPPUNIT_ASSERT_EQUAL(200, res->status);
                if (res->has_header("Set-Cookie")) {
                    std::string cookie_header = res->get_header_value("Set-Cookie");
                    std::string target = "SESSION_ID=";
                    size_t start = cookie_header.find(target);
                    if (start != std::string::npos) {
                        start += target.length();
                        size_t end = cookie_header.find(';', start);
                        session_id = cookie_header.substr(start, end - start);
                    }
                }
                CPPUNIT_ASSERT_EQUAL(false, session_id.empty());
            } else {
                CPPUNIT_FAIL("Sign in failed.");
            }
            kill(pid, SIGTERM);
        }
    }
};

#endif