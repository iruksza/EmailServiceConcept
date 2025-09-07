#pragma once

#include "IBaseAccount.hpp"
#include "INetworkSender.hpp"
#include <memory>

namespace email_service::accounts {

class BaseAccount : public IBaseAccount {
public:
  BaseAccount(std::unique_ptr<common::IContactBook> contact_book,
              std::unique_ptr<common::INetworkSender> network_connector);

  virtual const common::IContactBook &getContactBook() const override;

  virtual void send(const common::IEmailAddress &to,
                    const messages::IEmailMessage &message) override;

  virtual void forward(const common::IEmailAddress &to,
                       const common::IEmailAddress &from,
                       const messages::IEmailMessage &message) override;

  virtual void set_blocked(bool on) override;

  virtual ~BaseAccount() = default;

protected:
  std::unique_ptr<common::IContactBook> contact_book_;

  std::unique_ptr<common::INetworkSender> network_connector_;

  bool blocked_;
};

} // namespace email_service::accounts