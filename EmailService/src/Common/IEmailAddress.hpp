#pragma once

#include <string>

namespace email_service::common {

class IEmailAddress {

public:
  virtual bool isValid() const = 0;

  virtual std::string toString() const = 0;

  virtual ~IEmailAddress() = default;
};

} // namespace email_service::common