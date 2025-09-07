#pragma once

#include "IEmailAccount.hpp"
#include "IEmailAnalyser.hpp"
#include "IEmailAddress.hpp"

namespace email_service::accounts {

class IEmailHandler {
public:
  virtual void
  handleEmail(const messages::IEmailMessage &message,
              messages::IEmailAnalyser::AnalysisResult message_type,
              const common::IEmailAddress &sender, IEmailAccount &acc) = 0;
  virtual ~IEmailHandler() = default;
};

} // namespace email_service::accounts