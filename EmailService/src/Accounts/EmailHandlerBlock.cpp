#include "EmailHandlerBlock.hpp"
#include "EmailMetaLabels.hpp"

namespace email_service::accounts {

void EmailHandlerBlock::handleEmail(
    const messages::IEmailMessage &message,
    messages::IEmailAnalyser::AnalysisResult message_type,
    const common::IEmailAddress &sender, IEmailAccount &acc) {

  if (message_type != messages::IEmailAnalyser::AnalysisResult::Normal)
    return;
  auto security_contact = acc.getContactBook().getSecurityContact();
  if (sender.toString() != security_contact)
    return;

  std::string meta_patern = std::string(EmailMetaLabels::getTypeKey()) +
                            EmailMetaLabels::getSuspiciousBlockValue();
  std::string metadata = std::string(message.getMetadata());

  if (metadata.find(meta_patern) == std::string::npos)
    return;

  acc.set_blocked(true);
}

} // namespace email_service::accounts