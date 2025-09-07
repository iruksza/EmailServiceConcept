#pragma once

#include "IEmailHandler.hpp"
#include "ILogger.hpp"
#include <memory>

namespace email_service::accounts {

class EmailHandlerLog : public IEmailHandler {
public:
  EmailHandlerLog(std::unique_ptr<common::ILogger> logger,
                  messages::IEmailAnalyser::AnalysisResult target =
                      messages::IEmailAnalyser::AnalysisResult::Normal);

  virtual void
  handleEmail(const messages::IEmailMessage &message,
              messages::IEmailAnalyser::AnalysisResult message_type,
              const common::IEmailAddress &sender, IEmailAccount &acc) override;

protected:
  std::unique_ptr<common::ILogger> logger_;

  const messages::IEmailAnalyser::AnalysisResult target_;
};

} // namespace email_service::accounts