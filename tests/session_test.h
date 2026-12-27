#ifndef __SESSION_TEST_H_
#define __SESSION_TEST_H_

#include <cppunit/extensions/HelperMacros.h>
#include <cppunit/ui/text/TestRunner.h>

#include "session.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <unistd.h>

class SessionTest : public CppUnit::TestFixture {
    CPPUNIT_TEST_SUITE(SessionTest);
    CPPUNIT_TEST(testNewSession);
    CPPUNIT_TEST_SUITE_END();

public:
    std::string read(const std::string& filename) {
          std::ifstream file(filename);
          std:: ostringstream buffer;
          buffer << file.rdbuf();
          return buffer.str();
    }

    void setUp() override {
        // Initialize test resources
        pqxx::connection conn("dbname=db user=user password=password hostaddr=127.0.0.1 port=5432");
        pqxx::work txn(conn);

        txn.exec(read("database_schema_create.sql"));
        txn.commit();
    }

    void tearDown() override {
        // Clean up test resources
        pqxx::connection conn("dbname=db user=user password=password hostaddr=127.0.0.1 port=5432");
        pqxx::work txn(conn);

        txn.exec(read("database_schema_cleanup.sql"));
        txn.commit();
    }
    void testNewSession() {
        httplib::Request req;
        req.params = httplib::Params{
                         {"username", "jdoe"},
                         {"password", "secret123"}
                     };
        User user_one(req, true);
        Session session_one(user_one.getUserID(), .1);
        CPPUNIT_ASSERT_MESSAGE("Session one creation successful", true);
        req.set_header("Cookie", "SESSION_ID=" + session_one.getSession() + ";");
        Session session_two(req, .1);
        CPPUNIT_ASSERT_MESSAGE("Session two creation successful", true);

        sleep(5);
        Session session_three(req, .1);
        CPPUNIT_ASSERT_MESSAGE("Session three creation successful", true);
        try {
            sleep(2);
            Session session_four(req, .1);
            CPPUNIT_FAIL("Expired session created!!");
        } catch (const std::exception& e) {
            CPPUNIT_ASSERT_EQUAL(std::string("Session expired."), std::string(e.what()));
        }

        req.set_header("Cookie", "SESSION_ID=3d554e74-2dce-4d4e-9e12-62742e739f9b;");
        try {
            Session session_five(req, .1);
            CPPUNIT_FAIL("Invalid session created!!");
        } catch (const std::exception& e) {
            CPPUNIT_ASSERT_EQUAL(std::string("Invalid session id."), std::string(e.what()));
        }
    }
};

#endif