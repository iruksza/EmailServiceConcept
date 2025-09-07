add_library(Accounts SHARED
  EmailAccount.cpp BaseAccount.cpp
  EmailHandlerLog.cpp EmailHandlerSuspicious.cpp EmailHandlerReport.cpp EmailHandlerBlock.cpp
  EmailAccountFactory.cpp
)

target_include_directories(Accounts
  PUBLIC
  Interfaces
)

target_link_libraries(Accounts
  Messages
  Common)

if(test)
  include(GoogleTest)
  add_executable(AccountsTests unit_tests.cpp
  )
  target_link_libraries(AccountsTests
    Accounts    
    gtest_main
    gmock
    gtest
    pthread
  )
endif()