#include "EmailAddress.hpp"

namespace email_service::common {

bool EmailAddress::validate(const std::string &address) {
  // TODO add real validation
  if(address.empty())
    return false;
  return true;
}

EmailAddress::EmailAddress(const std::string &address)
    : address_(address), is_valid_(validate(address)) {}

bool EmailAddress::isValid() const { return is_valid_; }

std::string EmailAddress::toString() const { return address_; }

} // namespace email_service::common