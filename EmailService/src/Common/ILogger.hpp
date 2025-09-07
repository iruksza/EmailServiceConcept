#pragma once

#include "IEmailAddress.hpp"
#include <string_view>

namespace email_service::common {

class ILogger {
public:
  virtual void log(std::string_view record) = 0;

  virtual ~ILogger() = default;
};

} // namespace email_service::common