#ifndef __FILES_TEST_H_
#define __FILES_TEST_H_

#include <cppunit/extensions/HelperMacros.h>
#include <cppunit/ui/text/TestRunner.h>

#include "files.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <unistd.h>

class FilesTest : public CppUnit::TestFixture {
    CPPUNIT_TEST_SUITE(FilesTest);
    CPPUNIT_TEST(testNewFiles);
    CPPUNIT_TEST_SUITE_END();

public:
    void setUp() override {
        Files user_one("012345", true);
        for (const auto& str : user_one.list_files()) {
            user_one.delete_file(str);
        }
        CPPUNIT_ASSERT_EQUAL(true, user_one.list_files().empty());
    }

    void tearDown() override {

    }
    void testNewFiles() {
        httplib::Request req;
        Files user_one("012345", true);
        CPPUNIT_ASSERT_EQUAL(true, user_one.list_files().empty());

        const std::string file_content = "adgiouwgdaudg";
        const httplib::MultipartFormDataMap items = {
            {"uploaded_file", { "uploaded_file", file_content, "example.txt", "text/plain" }}
        };
        req.files = items;
        user_one.upload_file(req);
        CPPUNIT_ASSERT_EQUAL(file_content, user_one.download_file("example.txt"));

        std::list<std::string> flist;
        flist.push_back("example.txt");
        CPPUNIT_ASSERT(flist == user_one.list_files());

        const std::string file_content2 = "ioagwdvaihdv";
        const httplib::MultipartFormDataMap items2 = {
            {"uploaded_file", { "uploaded_file", file_content2, "example2.txt", "text/plain" }}
        };
        req.files = items2;
        user_one.upload_file(req);
        CPPUNIT_ASSERT_EQUAL(file_content2, user_one.download_file("example2.txt"));
        flist.push_front("example2.txt");
        CPPUNIT_ASSERT(flist == user_one.list_files());
    }
};

#endif