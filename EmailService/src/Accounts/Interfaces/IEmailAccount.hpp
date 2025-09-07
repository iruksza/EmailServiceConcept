#pragma once

#include "IBaseAccount.hpp"
#include "IEmailAddress.hpp"
#include "IEmailMessage.hpp"

namespace email_service::accounts {

class IEmailAccount : public IBaseAccount {
public:
  virtual void receive(const common::IEmailAddress &from,
                       const messages::IEmailMessage &message) = 0;

  virtual ~IEmailAccount() = default;
};

} // namespace email_service::accounts