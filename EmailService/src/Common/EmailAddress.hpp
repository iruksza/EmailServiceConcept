#pragma once

#include "IEmailAddress.hpp"

namespace email_service::common {

class EmailAddress : public IEmailAddress {

public:
  EmailAddress(const std::string &address = "");

  virtual bool isValid() const override;

  virtual std::string toString() const override;

protected:
  static bool validate(const std::string& address);

  const std::string address_;
  const bool is_valid_;
};

} // namespace email_service::common