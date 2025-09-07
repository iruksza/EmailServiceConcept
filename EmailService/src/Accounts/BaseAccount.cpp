#include "BaseAccount.hpp"
#include "EmailMessage.hpp"

namespace email_service::accounts {

BaseAccount::BaseAccount(
    std::unique_ptr<common::IContactBook> contact_book,
    std::unique_ptr<common::INetworkSender> network_connector)
    : contact_book_(std::move(contact_book)),
      network_connector_(std::move(network_connector)), blocked_(false) {}

const common::IContactBook &BaseAccount::getContactBook() const {
  return *contact_book_;
}

void BaseAccount::send(const common::IEmailAddress &to,
                       const messages::IEmailMessage &message) {
  if (!blocked_)
    network_connector_->send(to.toString(), message.getByteData());
}

void BaseAccount::forward(const common::IEmailAddress &to,
                          const common::IEmailAddress &from,
                          const messages::IEmailMessage &message) {
  auto content = message.getContent();
  std::string content_extended = std::string("forwarded from ") +
                                 from.toString() + std::string("\n") +
                                 std::string(content);
  messages::EmailMessage forward_message{to.toString(), content_extended};
  return send(to, forward_message);
}

void BaseAccount::set_blocked(bool on) { blocked_ = on; }

} // namespace email_service::accounts