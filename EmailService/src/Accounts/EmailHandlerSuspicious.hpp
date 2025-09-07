#pragma once

#include "IEmailHandler.hpp"
#include "ILogger.hpp"
#include <memory>

namespace email_service::accounts {

class EmailHandlerSuspicious : public IEmailHandler {
public:
  virtual void
  handleEmail(const messages::IEmailMessage &message,
              messages::IEmailAnalyser::AnalysisResult message_type,
              const common::IEmailAddress &sender, IEmailAccount &acc) override;
};

} // namespace email_service::accounts