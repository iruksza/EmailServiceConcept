#include "EmailAccount.hpp"
#include "EmailMessage.hpp"

namespace email_service::accounts {

const common::IContactBook &EmailAccount::getContactBook() const {
  return base_->getContactBook();
}

void EmailAccount::send(const common::IEmailAddress &to,
                        const messages::IEmailMessage &message) {
  base_->send(to, message);
}

void EmailAccount::forward(const common::IEmailAddress &to,
                           const common::IEmailAddress &from,
                           const messages::IEmailMessage &message) {
  base_->forward(to, from, message);
}

void EmailAccount::receive(const common::IEmailAddress &from,
                           const messages::IEmailMessage &msg) {
  auto analysis_result = email_analyser_->analyzeEmail(msg);

  for (std::unique_ptr<IEmailHandler> &handler : email_handlers_)
    handler->handleEmail(msg, analysis_result, from, *this);
}

void EmailAccount::set_blocked(bool on) { base_->set_blocked(on); }

} // namespace email_service::accounts