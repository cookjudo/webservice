#include "user_test.h"
#include "session_test.h"
#include "files_test.h"
#include "web_service_test.h"

int main() {
    CppUnit::TextUi::TestRunner runner;
    runner.addTest(UserTest::suite());
    runner.addTest(SessionTest::suite());
    runner.addTest(FilesTest::suite());
    runner.addTest(WebServiceTest::suite());
    bool wasSuccessful = runner.run();
    return wasSuccessful ? 0 : 1;
}