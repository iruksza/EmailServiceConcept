#pragma once

#include "IBinaryMessage.hpp"
#include <string_view>

namespace email_service::messages {

class IEmailMessage : public IBinaryMessage {
public:
  virtual std::string_view getRecepient() const = 0;

  virtual std::string_view getMetadata() const = 0;

  virtual std::string_view getContent() const = 0;

  virtual ~IEmailMessage() = default;
};

} // namespace email_service::messages