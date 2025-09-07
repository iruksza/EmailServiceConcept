#include "EmailHandlerReport.hpp"
#include "EmailMetaLabels.hpp"
#include "EmailMessage.hpp"
#include "EmailAddress.hpp"

namespace email_service::accounts {

void EmailHandlerReport::handleEmail(
    const messages::IEmailMessage &message,
    messages::IEmailAnalyser::AnalysisResult message_type,
    const common::IEmailAddress &sender, IEmailAccount &acc) {

  if (message_type != messages::IEmailAnalyser::AnalysisResult::Suspicious)
    return;

  std::string meta_patern = std::string(EmailMetaLabels::getTypeKey()) +
                            EmailMetaLabels::getSuspiciousReportValue();
  std::string metadata = std::string(message.getMetadata());
  if (metadata.find(meta_patern) == std::string::npos)
    return;

  std::string meta_content_key = std::string(EmailMetaLabels::getContentKey());
  auto content_pos = metadata.find(meta_content_key);
  if(content_pos == std::string::npos)
    return;

  std::string malware_sender_str = metadata.substr(content_pos);
  std::string metadata_block = std::string(EmailMetaLabels::getTypeKey()) +
                         EmailMetaLabels::getSuspiciousBlockValue();
  messages::EmailMessage block_message{malware_sender_str, "", metadata_block};
  common::EmailAddress malware_address{malware_sender_str};

  acc.send(malware_address, block_message);
}

} // namespace email_service::accounts