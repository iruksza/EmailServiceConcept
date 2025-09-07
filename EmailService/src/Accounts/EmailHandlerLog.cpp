#include "EmailHandlerLog.hpp"

namespace email_service::accounts {

EmailHandlerLog::EmailHandlerLog(
    std::unique_ptr<common::ILogger> logger,
    messages::IEmailAnalyser::AnalysisResult target)
    : logger_(std::move(logger)), target_(target) {}

void EmailHandlerLog::handleEmail(
    const messages::IEmailMessage &message,
    messages::IEmailAnalyser::AnalysisResult message_type,
    const common::IEmailAddress &sender, IEmailAccount &acc) {
  if (message_type != target_)
    return;
  logger_->log(message.getRecepient());
  logger_->log(message.getContent());
}

} // namespace email_service::accounts