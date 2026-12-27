#ifndef __USER_TEST_H_
#define __USER_TEST_H_

#include <cppunit/extensions/HelperMacros.h>
#include <cppunit/ui/text/TestRunner.h>

#include "user.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <unistd.h>

class UserTest : public CppUnit::TestFixture {
    CPPUNIT_TEST_SUITE(UserTest);
    CPPUNIT_TEST(testNewUser);
    CPPUNIT_TEST_SUITE_END();

public:
    std::string read(const std::string& filename) {
          std::ifstream file(filename);
          std::ostringstream buffer;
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

    void testNewUser() {
        httplib::Request req;
        req.params = httplib::Params{
                         {"username", "jdoe"},
                         {"password", "secret123"}
                     };
        User user_one(req, true);
        CPPUNIT_ASSERT_MESSAGE("New user creation successful", true);
        try {
            User user_two(req, true);
            CPPUNIT_FAIL("Duplicate user created!!");
        } catch (const std::exception& e) {
            CPPUNIT_ASSERT_EQUAL(std::string("Failed to create new user."), std::string(e.what()));
        }
    }
};


#endif