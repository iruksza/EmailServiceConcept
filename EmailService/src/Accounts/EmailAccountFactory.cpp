#include "EmailAccountFactory.hpp"
#include "EmailHandlerBlock.hpp"
#include "EmailHandlerLog.hpp"
#include "EmailHandlerReport.hpp"
#include "EmailHandlerSuspicious.hpp"

namespace email_service::accounts {

std::unique_ptr<IEmailAccount> EmailAccountFactory::createUserAccount(
    std::unique_ptr<common::ILogger> logger,
    std::unique_ptr<common::IContactBook> contact_book,
    std::unique_ptr<common::INetworkSender> network_connector,
    std::unique_ptr<messages::IEmailAnalyser> email_analyser) {

  auto log_handler = std::make_unique<EmailHandlerLog>(std::move(logger));
  auto suspicious_handler = std::make_unique<EmailHandlerSuspicious>();
  auto block_handler = std::make_unique<EmailHandlerBlock>();
  return createUserAccountGen(
      std::move(contact_book), std::move(network_connector),
      std::move(email_analyser), std::move(log_handler),
      std::move(suspicious_handler), std::move(block_handler));
}

std::unique_ptr<IEmailAccount> EmailAccountFactory::createSecurityAccount(
    std::unique_ptr<common::ILogger> logger,
    std::unique_ptr<common::IContactBook> contact_book,
    std::unique_ptr<common::INetworkSender> network_connector,
    std::unique_ptr<messages::IEmailAnalyser> email_analyser) {

  auto log_handler = std::make_unique<EmailHandlerLog>(std::move(logger));
  auto suspicious_handler = std::make_unique<EmailHandlerSuspicious>();
  auto report_handler = std::make_unique<EmailHandlerReport>();
  return createUserAccountGen(
      std::move(contact_book), std::move(network_connector),
      std::move(email_analyser), std::move(log_handler),
      std::move(suspicious_handler), std::move(report_handler));
}

} // namespace email_service::accounts