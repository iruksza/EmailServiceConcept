#pragma once

#include "EmailAccount.hpp"
#include "ILogger.hpp"

namespace email_service::accounts {

class EmailAccountFactory {
public:
  std::unique_ptr<IEmailAccount>
  createUserAccount(std::unique_ptr<common::ILogger> logger,
                    std::unique_ptr<common::IContactBook> contact_book,
                    std::unique_ptr<common::INetworkSender> network_connector,
                    std::unique_ptr<messages::IEmailAnalyser> email_analyser);

  std::unique_ptr<IEmailAccount> createSecurityAccount(
      std::unique_ptr<common::ILogger> logger,
      std::unique_ptr<common::IContactBook> contact_book,
      std::unique_ptr<common::INetworkSender> network_connector,
      std::unique_ptr<messages::IEmailAnalyser> email_analyser);

protected:
  template <typename... Args>
  std::unique_ptr<IEmailAccount> createUserAccountGen(
      std::unique_ptr<common::IContactBook> contact_book,
      std::unique_ptr<common::INetworkSender> network_connector,
      std::unique_ptr<messages::IEmailAnalyser> email_analyser,
      Args &&... args) {
    return std::make_unique<EmailAccount>(
        std::move(contact_book), std::move(network_connector),
        std::move(email_analyser), std::forward<Args>(args)...);
  }
};

} // namespace email_service::accounts