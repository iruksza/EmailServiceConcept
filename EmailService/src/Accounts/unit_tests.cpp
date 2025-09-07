#include "EmailAccountFactory.hpp"
#include "EmailMessage.hpp"
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::InSequence;
using ::testing::Return;
using namespace email_service::common;
using namespace email_service::messages;
using namespace email_service::accounts;

class LoggerMock : public ILogger {
public:
  MOCK_METHOD(void, log, (std::string_view), (override));
};

class ContactBookMock : public IContactBook {
public:
  MOCK_METHOD(std::string, getSecurityContact, (), (const, override));

  MOCK_METHOD(std::string, getAdministratorContact, (), (const, override));

  MOCK_METHOD(std::vector<std::string>, getUserContacts, (), (const, override));
};

class EmailAnalyserMock : public IEmailAnalyser {
public:
  MOCK_METHOD(IEmailAnalyser::AnalysisResult, analyzeEmail,
              (const IEmailMessage &msg), (override));
};

class NetworkSenderMock : public INetworkSender {
public:
  MOCK_METHOD(void, send,
              (std::string endpoint, const std::vector<std::byte> &),
              (override));
};

class EmailAccountTest : public testing::Test {
protected:
  EmailAccountFactory email_account_factory_;
};

TEST_F(EmailAccountTest, SendMessage) {
  auto logger_mock = std::make_unique<LoggerMock>();
  auto network_sender_mock = std::make_unique<NetworkSenderMock>();
  auto contact_book_mock = std::make_unique<ContactBookMock>();
  auto email_analyser_mock = std::make_unique<EmailAnalyserMock>();

  auto network_sender_mock_ptr = network_sender_mock.get();

  auto email_account = email_account_factory_.createUserAccount(
      std::move(logger_mock), std::move(contact_book_mock),
      std::move(network_sender_mock), std::move(email_analyser_mock));

  EmailAddress email_address{"sample@gmail.com"};
  EmailMessage email_message{email_address.toString(), "Hello world"};

  EXPECT_CALL(*network_sender_mock_ptr,
              send(email_address.toString(), email_message.getByteData()));

  email_account->send(email_address, email_message);
}

TEST_F(EmailAccountTest, ForwardMessage) {
  auto logger_mock = std::make_unique<LoggerMock>();
  auto network_sender_mock = std::make_unique<NetworkSenderMock>();
  auto contact_book_mock = std::make_unique<ContactBookMock>();
  auto email_analyser_mock = std::make_unique<EmailAnalyserMock>();

  auto network_sender_mock_ptr = network_sender_mock.get();

  auto email_account = email_account_factory_.createUserAccount(
      std::move(logger_mock), std::move(contact_book_mock),
      std::move(network_sender_mock), std::move(email_analyser_mock));

  EmailAddress email_address_to{"to@gmail.com"};
  EmailAddress email_address_from{"from@gmail.com"};
  EmailMessage email_message{email_address_to.toString(), "Hello world"};

  EXPECT_CALL(*network_sender_mock_ptr, send(email_address_to.toString(), _));

  email_account->forward(email_address_to, email_address_from, email_message);
}

TEST_F(EmailAccountTest, ReceiveSpam) {
  auto logger_mock = std::make_unique<LoggerMock>();
  auto network_sender_mock = std::make_unique<NetworkSenderMock>();
  auto contact_book_mock = std::make_unique<ContactBookMock>();
  auto email_analyser_mock = std::make_unique<EmailAnalyserMock>();

  auto email_analyser_mock_ptr = email_analyser_mock.get();

  auto email_account = email_account_factory_.createUserAccount(
      std::move(logger_mock), std::move(contact_book_mock),
      std::move(network_sender_mock), std::move(email_analyser_mock));

  EmailAddress email_address{"from@gmail.com"};
  EmailMessage email_message{email_address.toString(), "Hello world"};

  EXPECT_CALL(*email_analyser_mock_ptr, analyzeEmail(_))
      .WillOnce(Return(IEmailAnalyser::AnalysisResult::Spam));

  email_account->receive(email_address, email_message);
}

TEST_F(EmailAccountTest, ReceiveNormal) {
  auto logger_mock = std::make_unique<LoggerMock>();
  auto network_sender_mock = std::make_unique<NetworkSenderMock>();
  auto contact_book_mock = std::make_unique<ContactBookMock>();
  auto email_analyser_mock = std::make_unique<EmailAnalyserMock>();

  auto logger_mock_ptr = logger_mock.get();
  auto email_analyser_mock_ptr = email_analyser_mock.get();
  auto contact_book_mock_ptr = contact_book_mock.get();

  auto email_account = email_account_factory_.createUserAccount(
      std::move(logger_mock), std::move(contact_book_mock),
      std::move(network_sender_mock), std::move(email_analyser_mock));

  EmailAddress email_address{"from@gmail.com"};
  EmailMessage email_message{email_address.toString(), "Hello world"};
  std::string address_security_str{"security@gmail.com"};

  {
    InSequence sq;
    EXPECT_CALL(*logger_mock_ptr, log(email_message.getRecepient()));
    EXPECT_CALL(*logger_mock_ptr, log(email_message.getContent()));
  }

  EXPECT_CALL(*email_analyser_mock_ptr, analyzeEmail(_))
      .WillOnce(Return(IEmailAnalyser::AnalysisResult::Normal));

  EXPECT_CALL(*contact_book_mock_ptr, getSecurityContact())
      .WillOnce(Return(address_security_str));

  email_account->receive(email_address, email_message);
}

TEST_F(EmailAccountTest, ReceiveSuspicious) {
  auto logger_mock = std::make_unique<LoggerMock>();
  auto network_sender_mock = std::make_unique<NetworkSenderMock>();
  auto contact_book_mock = std::make_unique<ContactBookMock>();
  auto email_analyser_mock = std::make_unique<EmailAnalyserMock>();

  auto email_analyser_mock_ptr = email_analyser_mock.get();
  auto contact_book_mock_ptr = contact_book_mock.get();
  auto network_sender_mock_ptr = network_sender_mock.get();

  auto email_account = email_account_factory_.createUserAccount(
      std::move(logger_mock), std::move(contact_book_mock),
      std::move(network_sender_mock), std::move(email_analyser_mock));

  EmailAddress email_address{"from@gmail.com"};
  EmailMessage email_message{email_address.toString(), "Hello world"};
  std::string address_security_str{"security@gmail.com"};

  EXPECT_CALL(*email_analyser_mock_ptr, analyzeEmail(_))
      .WillOnce(Return(IEmailAnalyser::AnalysisResult::Suspicious));

  EXPECT_CALL(*contact_book_mock_ptr, getSecurityContact())
      .WillOnce(Return(address_security_str));

  EXPECT_CALL(*network_sender_mock_ptr, send(address_security_str, _));

  email_account->receive(email_address, email_message);
}