#include "EmailAnalyser.hpp"
#include "EmailMessage.hpp"
#include <gtest/gtest.h>

using namespace email_service::messages;

TEST(EmailMessageTest, StoreEmpty) {
  EmailMessage email_message("", "", "");
  EXPECT_EQ(email_message.getRecepient().size(), 0);
  EXPECT_EQ(email_message.getMetadata().size(), 0);
  EXPECT_EQ(email_message.getContent().size(), 0);
  EXPECT_EQ(email_message.getByteData().size(), 2);
}
TEST(EmailMessageTest, StoreAdress) {
  std::string recepient = "recepient";
  EmailMessage email_message(recepient, "");
  EXPECT_EQ(email_message.getRecepient(), recepient);
  EXPECT_EQ(email_message.getMetadata().size(), 0);
  EXPECT_EQ(email_message.getContent().size(), 0);
  EXPECT_EQ(email_message.getByteData().size(), recepient.size() + 2);
}
TEST(EmailMessageTest, StoreContent) {
  std::string content = "content";
  EmailMessage email_message("", content);
  EXPECT_EQ(email_message.getRecepient().size(), 0);
  EXPECT_EQ(email_message.getMetadata().size(), 0);
  EXPECT_EQ(email_message.getContent(), content);
  EXPECT_EQ(email_message.getByteData().size(), content.size() + 2);
}
TEST(EmailMessageTest, StoreMeta) {
  std::string meta = "metamagic";
  EmailMessage email_message("", "", meta);
  EXPECT_EQ(email_message.getRecepient().size(), 0);
  EXPECT_EQ(email_message.getContent().size(), 0);
  EXPECT_EQ(email_message.getMetadata(), meta);
  EXPECT_EQ(email_message.getByteData().size(), meta.size() + 2);
}
TEST(EmailMessageTest, StoreRecepientContent) {
  std::string recepient = "hello@gmail.com";
  std::string content = "Hello there!\nJust checking my email.\nBye!";
  EmailMessage email_message(recepient, content);
  EXPECT_EQ(email_message.getRecepient(), recepient);
  EXPECT_EQ(email_message.getContent(), content);
  EXPECT_EQ(email_message.getByteData().size(),
            content.size() + recepient.size() + 2);
}

class EmailAnalyserTest : public testing::Test {
protected:
  EmailAnalyser email_analyser;
};
TEST_F(EmailAnalyserTest, AnalyseNormal) {
  std::vector<std::byte> malware_pattern{std::byte{0x2A}, std::byte{0x3A},
                                         std::byte{0x22}, std::byte{0x81}};

  std::string address = "Ignacy.Ruksza@gmail.com!";
  std::string message = "Hello, you are hired!";
  EmailMessage email(address, message);

  email_analyser.setMalwarePattern(malware_pattern);
  EXPECT_EQ(email_analyser.analyzeEmail(email),
            EmailAnalyser::AnalysisResult::Normal);
}
TEST_F(EmailAnalyserTest, AnalyseMalware) {

  std::vector<std::byte> malware_pattern{std::byte{0x6A}, std::byte{0x32},
                                         std::byte{0x85}};
  email_analyser.setMalwarePattern(malware_pattern);

  std::string address = "\x3c";
  std::string message = "\x1f\x21\x6A\x32\x85\x21\x57\x9c";

  EmailMessage email(address, message);
  EXPECT_EQ(email_analyser.analyzeEmail(email),
            EmailAnalyser::AnalysisResult::Suspicious);

  std::string message_masked = message;
  for (int i = 0; i < message_masked.size(); i++)
    message_masked[i] = message_masked[i] ^ 0x42;
  EmailMessage email_masked(address, message_masked);
  EXPECT_EQ(email_analyser.analyzeEmail(email_masked),
            EmailAnalyser::AnalysisResult::Suspicious);
}
TEST_F(EmailAnalyserTest, AnalyseSpam) {
  std::string address = "Winnner!";
  std::string message = "Conggratulacion you won a 100% DiScOunt!";

  EmailMessage email(address, message);
  EXPECT_EQ(email_analyser.analyzeEmail(email),
            EmailAnalyser::AnalysisResult::Spam);
}