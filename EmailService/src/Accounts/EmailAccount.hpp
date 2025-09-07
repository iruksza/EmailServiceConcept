#pragma once

#include "BaseAccount.hpp"
#include "EmailAddress.hpp"
#include "IEmailAccount.hpp"
#include "IEmailAnalyser.hpp"
#include "IEmailHandler.hpp"
#include <memory>

namespace email_service::accounts {

class EmailAccount : public IEmailAccount {
public:
  template <class... Ts>
  EmailAccount(std::unique_ptr<common::IContactBook> contact_book,
               std::unique_ptr<common::INetworkSender> network_connector,
               std::unique_ptr<messages::IEmailAnalyser> email_analyser,
               std::unique_ptr<Ts>... email_handlers)
      : base_(std::make_unique<BaseAccount>(std::move(contact_book),
                                            std::move(network_connector))),
        email_analyser_(std::move(email_analyser)) {
    (email_handlers_.emplace_back(std::move(email_handlers)), ...);
  }

  virtual const common::IContactBook &getContactBook() const override;

  virtual void send(const common::IEmailAddress &to,
                    const messages::IEmailMessage &message) override;

  virtual void forward(const common::IEmailAddress &to,
                       const common::IEmailAddress &from,
                       const messages::IEmailMessage &message) override;

  virtual void receive(const common::IEmailAddress &from,
                       const messages::IEmailMessage &msg) override;

  virtual void set_blocked(bool on) override;

  virtual ~EmailAccount() = default;

protected:
  std::unique_ptr<BaseAccount> base_;

  std::unique_ptr<messages::IEmailAnalyser> email_analyser_;

  std::vector<std::unique_ptr<IEmailHandler>> email_handlers_;
};

} // namespace email_service::accounts