#include "EmailHandlerSuspicious.hpp"
#include "EmailAddress.hpp"
#include "EmailMetaLabels.hpp"

namespace email_service::accounts {

void EmailHandlerSuspicious::handleEmail(
    const messages::IEmailMessage &message,
    messages::IEmailAnalyser::AnalysisResult message_type,
    const common::IEmailAddress &sender, IEmailAccount &acc) {
  if (message_type != messages::IEmailAnalyser::AnalysisResult::Suspicious)
    return;

  auto recepient = message.getRecepient();
  auto content = message.getContent();
  std::string metadata = std::string(EmailMetaLabels::getTypeKey()) +
                         EmailMetaLabels::getSuspiciousReportValue() +
                         EmailMetaLabels::getSeparator() +
                         EmailMetaLabels::getContentKey() + sender.toString();

  auto security_contact =
      common::EmailAddress(acc.getContactBook().getSecurityContact());
  acc.forward(security_contact, sender, message);
}

} // namespace email_service::accounts