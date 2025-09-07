add_library(Messages SHARED EmailMessage.cpp EmailAnalyser.cpp
)

target_include_directories(Messages
  PUBLIC
  .
  Interfaces
)

target_link_libraries(Messages
  Common)

if(test)
  include(GoogleTest)
  add_executable(MessagesTests unit_tests.cpp
  )
  target_link_libraries(MessagesTests
    Messages
    gtest
    gtest_main
    pthread
  )
endif()
