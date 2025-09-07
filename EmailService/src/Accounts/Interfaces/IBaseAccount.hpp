#pragma once

#include "IContactBook.hpp"
#include "IEmailAddress.hpp"
#include "IEmailMessage.hpp"

namespace email_service::accounts {

class IBaseAccount {
public:
  virtual const common::IContactBook &getContactBook() const = 0;

  virtual void send(const common::IEmailAddress &to,
                    const messages::IEmailMessage &message) = 0;

  virtual void forward(const common::IEmailAddress &to,
                       const common::IEmailAddress &from,
                       const messages::IEmailMessage &message) = 0;
  
  virtual void set_blocked(bool on) = 0;

  virtual ~IBaseAccount() = default;
};

} // namespace email_service::accounts